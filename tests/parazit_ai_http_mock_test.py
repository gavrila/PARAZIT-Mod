"""Run native HTTP probe against a loopback mock; no model/network required."""
import argparse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
import os
from pathlib import Path
import subprocess
import threading
import time


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *_):
        pass

    def do_POST(self):
        data = json.loads(self.rfile.read(int(self.headers["Content-Length"])))
        self.server.requests.append((self.path, data))
        status, response, delay = self.server.scenario
        time.sleep(delay)
        if isinstance(response, dict):
            response = json.dumps(response).encode()
        self.send_response(status)
        self.send_header("Content-Type", "application/json")
        if status == 302:
            self.send_header("Location", "http://127.0.0.1:1/forbidden")
        self.send_header("Content-Length", str(len(response)))
        self.end_headers()
        try:
            self.wfile.write(response)
        except (BrokenPipeError, ConnectionResetError):
            pass


def run(probe):
    server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
    server.requests = []
    thread = threading.Thread(target=server.serve_forever)
    thread.start()
    env = dict(os.environ, HTTP_PROXY="http://127.0.0.1:1", http_proxy="http://127.0.0.1:1",
               ALL_PROXY="http://127.0.0.1:1", NO_PROXY="", no_proxy="")
    good = {"choices": [{"message": {"content": "Medic please!"}, "finish_reason": "stop"}],
            "usage": {"completion_tokens": 4}}

    def check(scenario, should_pass=False, budget=1500):
        server.scenario = scenario
        result = subprocess.run([str(probe), str(server.server_port), str(budget)],
                                env=env, capture_output=True, timeout=5)
        assert (result.returncode == 0) == should_pass, (scenario[0], result.stderr)
        if should_pass:
            assert result.stdout.strip() == b"Medic please!"

    try:
        check((200, good, 0), True)
        path, data = server.requests[0]
        assert path == "/v1/chat/completions" and data["model"] == "parazit-qwen"
        assert not data["stream"] and data["max_tokens"] == 24
        server.scenario = (200, {"choices": [{"message": {"content": "A"}, "finish_reason": "stop"}],
                                  "usage": {"completion_tokens": 1}}, 0)
        selection = subprocess.run([str(probe), str(server.server_port), "1500", "select"],
                                   env=env, capture_output=True, timeout=5)
        assert selection.returncode == 0 and selection.stdout.strip() == b"A"
        data = server.requests[-1][1]
        assert data["max_tokens"] == 4 and data["temperature"] == 0
        assert data["grammar"] == 'root ::= "A" | "B" | "C" | "D" | "E" | "F"'
        # Optional Ollama adapter: constrained selection only, loopback
        # /api/generate, strict single A-F response, malformed/offline reject.
        def ollama(scenario, should_pass=False, budget=1500):
            server.scenario = scenario
            result = subprocess.run([str(probe), str(server.server_port), str(budget), "ollama"],
                                    env=env, capture_output=True, timeout=5)
            assert (result.returncode == 0) == should_pass, (scenario[0], result.stderr)
            if should_pass:
                assert result.stdout.strip() == b"B"
        ollama((200, {"response": "B", "done": True}, 0), True)
        path, data = server.requests[-1]
        assert path == "/api/generate" and data["model"] == "test-model"
        assert data["stream"] is False and data["options"]["num_predict"] == 4
        assert data["options"]["temperature"] == 0
        assert data["options"]["num_ctx"] == 512
        assert data["think"] is False and data["keep_alive"] == "10m"
        assert data["prompt"].startswith("Reply with exactly one letter A-F. ")
        assert "Who revives teammates?" in data["prompt"]
        ollama((200, {"response": "B\n", "done": True}, 0), True)
        ollama((200, {"response": "AB", "done": True}, 0))
        ollama((200, {"response": "!rcon", "done": True}, 0))
        ollama((200, {"response": "B", "done": False}, 0))
        ollama((503, {}, 0))
        ollama((200, {"response": "B", "done": True}, 0.6), budget=100)
        # Free-form Ollama chat: natural answer, bounded options and sanitized output.
        def ollama_chat(scenario, should_pass=False, budget=1500):
            server.scenario = scenario
            result = subprocess.run([str(probe), str(server.server_port), str(budget), "ollama-chat", "test-model"],
                                    env=env, capture_output=True, timeout=5)
            assert (result.returncode == 0) == should_pass, (scenario[0], result.stderr)
            if should_pass:
                assert result.stdout.strip() == b"Hello friend, you can do it!"
        ollama_chat((200, {"response": "Hello friend, you can do it!\n", "done": True}, 0), True)
        path, data = server.requests[-1]
        assert path == "/api/generate" and data["model"] == "test-model"
        assert data["stream"] is False and data["keep_alive"] == "10m" and data["think"] is False
        assert data["prompt"] == "Tell me a joke" and data["system"].startswith("You are PARAZIT AI")
        assert data["options"]["num_predict"] == 24 and data["options"]["num_ctx"] == 512
        assert data["options"]["temperature"] == 0.4
        ollama_chat((200, {"response": "!rcon", "done": True}, 0), False)
        ollama_chat((200, {"response": "Hello", "done": False}, 0), False)
        check((302, {}, 0))
        check((503, {}, 0))
        check((200, b'not-json', 0))
        check((200, b'x' * 65537, 0))
        check((200, {"choices": [{"message": {"content": "!rcon"}, "finish_reason": "stop"}],
                     "usage": {"completion_tokens": 4}}, 0))
        check((200, {"choices": [{"message": {"content": "Medic please!"}, "finish_reason": "length"}],
                     "usage": {"completion_tokens": 24}}, 0), True)
        check((200, {"choices": [{"message": {"content": "Medic please!"}, "finish_reason": "length"}],
                     "usage": {"completion_tokens": 25}}, 0))
        check((200, good, 0.6), budget=100)
        print("PASS: native loopback HTTP, no proxy/redirects, size, malformed JSON, unsafe text, expiry")
    finally:
        server.shutdown()
        thread.join()
        server.server_close()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("probe", type=Path)
    run(parser.parse_args().probe.resolve())
