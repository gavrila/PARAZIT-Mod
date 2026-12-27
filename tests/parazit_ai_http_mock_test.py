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
        check((302, {}, 0))
        check((503, {}, 0))
        check((200, b'not-json', 0))
        check((200, b'x' * 65537, 0))
        check((200, {"choices": [{"message": {"content": "!rcon"}, "finish_reason": "stop"}],
                     "usage": {"completion_tokens": 4}}, 0))
        check((200, {"choices": [{"message": {"content": "Medic please!"}, "finish_reason": "length"}],
                     "usage": {"completion_tokens": 24}}, 0))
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
