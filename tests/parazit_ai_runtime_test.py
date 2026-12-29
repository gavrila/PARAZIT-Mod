"""Offline regression tests for the pinned local AI runtime."""
import contextlib
import hashlib
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import importlib.util
import json
from pathlib import Path
import tempfile
import threading
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location("ai_runtime", ROOT / "build-tools/ai/runtime.py")
runtime = importlib.util.module_from_spec(spec)
spec.loader.exec_module(runtime)


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *_):
        pass

    def send_json(self, status, value):
        data = json.dumps(value).encode()
        self.send_response(status)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        if self.path == "/health":
            self.send_json(self.server.status, {"status": "ok"})
        else:
            self.send_json(404, {})

    def do_POST(self):
        body = json.loads(self.rfile.read(int(self.headers["Content-Length"])))
        self.server.requests.append((self.path, body))
        self.send_json(self.server.status, self.server.reply)


@contextlib.contextmanager
def mock_server():
    server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
    server.status = 200
    server.requests = []
    server.reply = {"choices": [{"message": {"content": "Medic please!"}}],
                    "usage": {"completion_tokens": 4}}
    thread = threading.Thread(target=server.serve_forever)
    thread.start()
    try:
        yield server
    finally:
        server.shutdown()
        thread.join()
        server.server_close()


class RuntimeTest(unittest.TestCase):
    def test_cpu_args(self):
        cmd = runtime.server_command(Path("/server"), Path("/model"), 8089, 2)
        for flag, value in [("--host", "127.0.0.1"), ("--ctx-size", "2048"),
                            ("--parallel", "1"), ("--threads", "2"),
                            ("--threads-batch", "2"), ("--n-gpu-layers", "0")]:
            self.assertEqual(cmd[cmd.index(flag) + 1], value)
        self.assertIn("--no-webui", cmd)
        self.assertIn("--log-disable", cmd)
        for instruction in ("AVX2", "AVX512", "FMA", "F16C", "BMI2", "NATIVE", "CUDA"):
            self.assertIn(f"-DGGML_{instruction}=OFF", runtime.BUILD_OPTIONS)
        self.assertIn("-DGGML_AVX=ON", runtime.BUILD_OPTIONS)

    def test_windows_generator_selection(self):
        self.assertEqual(runtime.generator_for_version("17.14.36000.0"), "Visual Studio 17 2022")
        self.assertEqual(runtime.generator_for_version("18.13.12514.329"), "Visual Studio 18 2026")
        self.assertEqual(runtime.generator_for_version(""), "Visual Studio 17 2022")
        with tempfile.TemporaryDirectory() as temp:
            fake = Path(temp) / "vswhere.exe"
            fake.write_bytes(b"")
            with patch.object(runtime.subprocess, "check_output", return_value="18.13.12514.329\n"):
                self.assertEqual(runtime.visual_studio_generator(fake), "Visual Studio 18 2026")
            with patch.object(runtime.subprocess, "check_output", side_effect=OSError):
                self.assertEqual(runtime.visual_studio_generator(fake), "Visual Studio 17 2022")
            self.assertEqual(runtime.visual_studio_generator(Path(temp) / "missing.exe"),
                             "Visual Studio 17 2022")

    def test_hash_and_partial_rejection(self):
        data = b"example model data"
        with tempfile.TemporaryDirectory() as temp, patch.object(runtime, "MODEL_SIZE", len(data)), \
                patch.object(runtime, "MODEL_SHA", hashlib.sha256(data).hexdigest()):
            root = Path(temp)
            model = root / runtime.MODEL_FILE
            self.assertFalse(runtime.verified_model(model))
            model.write_bytes(data)
            self.assertTrue(runtime.verified_model(model))
            self.assertEqual(runtime.download_model(root), model)
            model.write_bytes(b"X" * len(data))
            self.assertFalse(runtime.verified_model(model))
            with self.assertRaises(RuntimeError):
                runtime.download_model(root)
            model.unlink()
            (root / (runtime.MODEL_FILE + ".part")).touch()
            with self.assertRaises(RuntimeError):
                runtime.download_model(root)

    def test_local_benchmark(self):
        with mock_server() as server, patch.dict("os.environ", {"HTTP_PROXY": "http://127.0.0.1:1"}):
            port = server.server_port
            report = runtime.benchmark(port, 2, 2)
            self.assertEqual(report["requests"], 8)
            self.assertEqual({row["language"] for row in report["samples"]}, {"en", "ro", "hu", "pl"})
            for path, body in server.requests:
                self.assertEqual(path, "/v1/chat/completions")
                self.assertEqual(body["model"], runtime.ALIAS)
                self.assertIs(body["stream"], False)
                self.assertEqual(body["max_tokens"], 60)

    def test_vetted_selector(self):
        with mock_server() as server:
            server.reply = {"choices": [{"message": {"content": "A"}}]}
            report = runtime.benchmark_select(server.server_port, 1, 2)
            self.assertEqual(report["requests"], 3)
            self.assertEqual(report["correct"], 1)
            for _, body in server.requests:
                self.assertEqual(body["grammar"], 'root ::= "A" | "B" | "C"')
                self.assertEqual(body["max_tokens"], 4)
            server.reply = {"choices": [{"message": {"content": "A;quit"}}]}
            with self.assertRaisesRegex(RuntimeError, "outside the allowed set"):
                runtime.benchmark_select(server.server_port, 1, 2)

    def test_errors_fail_closed(self):
        with mock_server() as server:
            port = server.server_port
            server.status = 503
            with self.assertRaisesRegex(RuntimeError, "503"):
                runtime.benchmark(port, 1, 2)
            server.status = 302
            with self.assertRaisesRegex(RuntimeError, "302"):
                runtime.request(port, "/health")
            server.status = 200
            server.reply = {"choices": [{"message": {"content": "x" * runtime.LIMIT}}],
                            "usage": {"completion_tokens": 4}}
            with self.assertRaisesRegex(RuntimeError, "Oversized"):
                runtime.benchmark(port, 1, 2)
            server.reply = {"choices": [{"message": {"content": ""}}],
                            "usage": {"completion_tokens": 0}}
            with self.assertRaisesRegex(RuntimeError, "Invalid completion"):
                runtime.benchmark(port, 1, 2)
            with self.assertRaises(ValueError):
                runtime.request(port, "https://example.com")


if __name__ == "__main__":
    unittest.main()
