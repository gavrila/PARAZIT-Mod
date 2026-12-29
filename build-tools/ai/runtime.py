#!/usr/bin/env python3
"""Install, run and benchmark the pinned local PARAZIT AI runtime (Python 3.9+)."""
import argparse
import hashlib
import http.client
import json
import os
from pathlib import Path
import statistics
import subprocess
import sys
import time
import urllib.request

LLAMA_TAG = "b6000"
LLAMA_COMMIT = "4762ad7316dcdec20016ab5985fb46a27902204d"
MODEL_REV = "91cad51170dc346986eccefdc2dd33a9da36ead9"
MODEL_FILE = "qwen2.5-1.5b-instruct-q4_k_m.gguf"
MODEL_SHA = "6a1a2eb6d15622bf3c96857206351ba97e1af16c30d7a74ee38970e434e9407e"
MODEL_SIZE = 1117320736
MODEL_URL = f"https://huggingface.co/Qwen/Qwen2.5-1.5B-Instruct-GGUF/resolve/{MODEL_REV}/{MODEL_FILE}"
ALIAS = "parazit-qwen"
HOST = "127.0.0.1"
LIMIT = 65536
BUILD_OPTIONS = [
    "-DCMAKE_BUILD_TYPE=Release", "-DBUILD_SHARED_LIBS=OFF",
    "-DGGML_NATIVE=OFF", "-DGGML_AVX=ON", "-DGGML_AVX2=OFF",
    "-DGGML_AVX512=OFF", "-DGGML_FMA=OFF", "-DGGML_F16C=OFF",
    "-DGGML_BMI2=OFF", "-DGGML_CUDA=OFF", "-DGGML_BLAS=OFF",
    "-DLLAMA_CURL=OFF", "-DLLAMA_BUILD_TESTS=OFF",
    "-DLLAMA_BUILD_EXAMPLES=OFF", "-DLLAMA_BUILD_SERVER=ON",
]
QUESTIONS = {
    "en": "Say in English that you need a medic. One short sentence.",
    "ro": "Spune in romana ca ai nevoie de medic. O propozitie scurta.",
    "hu": "Magyarul mondd, hogy orvosra van szukseged. Egy rovid mondat.",
    "pl": "Powiedz po polsku, ze potrzebujesz medyka. Jedno krotkie zdanie.",
}


def verified_model(path):
    if not path.is_file() or path.stat().st_size != MODEL_SIZE:
        return False
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest() == MODEL_SHA


def download_model(root):
    root.mkdir(parents=True, exist_ok=True)
    target = root / MODEL_FILE
    if verified_model(target):
        return target
    if target.exists():
        raise RuntimeError(f"Unverified model at {target}; move it aside before retrying.")
    temp = root / (MODEL_FILE + ".part")
    if temp.exists():
        raise RuntimeError(f"Partial download at {temp}; move it aside before retrying.")
    # Only the official pinned file is retrieved; its hash and exact size
    # are verified before it can replace the temporary filename. On failure,
    # preserve the partial download for inspection and never use it as a model.
    with urllib.request.urlopen(MODEL_URL, timeout=60) as response, temp.open("xb") as out:
        size = 0
        while True:
            block = response.read(1024 * 1024)
            if not block:
                break
            size += len(block)
            if size > MODEL_SIZE:
                raise RuntimeError("Model exceeds pinned size")
            out.write(block)
    if not verified_model(temp):
        raise RuntimeError("Model SHA-256 or size mismatch")
    temp.replace(target)
    return target


def binary(root):
    name = "llama-server.exe" if os.name == "nt" else "llama-server"
    for path in (root / "build" / "bin" / "Release" / name,
                 root / "build" / "bin" / name):
        if path.is_file():
            return path
    raise RuntimeError("llama-server is not built; run build first.")


def generator_for_version(version):
    major = version.strip().split(".", 1)[0]
    return {"17": "Visual Studio 17 2022", "18": "Visual Studio 18 2026"}.get(
        major, "Visual Studio 17 2022")


def visual_studio_generator(vswhere=None):
    # Select the installed Visual Studio generator so VS 2022 and VS 2026
    # both work; vswhere ships with every Visual Studio installer.
    if vswhere is None:
        vswhere = Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / \
            "Microsoft Visual Studio" / "Installer" / "vswhere.exe"
    else:
        vswhere = Path(vswhere)
    version = ""
    if vswhere.is_file():
        try:
            version = subprocess.check_output(
                [str(vswhere), "-latest", "-products", "*", "-property",
                 "installationVersion"], text=True, timeout=30).strip()
        except (OSError, subprocess.SubprocessError):
            version = ""
    return generator_for_version(version)


def build(root, jobs):
    root.mkdir(parents=True, exist_ok=True)
    source = root / "source"
    if not source.exists():
        subprocess.run(["git", "clone", "--depth", "1", "--branch", LLAMA_TAG,
                        "https://github.com/ggml-org/llama.cpp.git", str(source)], check=True)
    head = subprocess.check_output(["git", "-C", str(source), "rev-parse", "HEAD"], text=True).strip()
    if head != LLAMA_COMMIT:
        raise RuntimeError(f"Unexpected llama.cpp revision: {head}")
    if subprocess.check_output(["git", "-C", str(source), "status", "--porcelain"], text=True).strip():
        raise RuntimeError("llama.cpp source directory is not clean")
    command = ["cmake", "-S", str(source), "-B", str(root / "build"), *BUILD_OPTIONS]
    if os.name == "nt":
        command += ["-G", visual_studio_generator(), "-A", "x64"]
    subprocess.run(command, check=True)
    subprocess.run(["cmake", "--build", str(root / "build"), "--config", "Release",
                    "--target", "llama-server", "--parallel", str(jobs)], check=True)
    print(binary(root))


def server_command(executable, model, port, threads):
    return [str(executable), "--model", str(model), "--host", HOST, "--port", str(port),
            "--alias", ALIAS, "--threads", str(threads), "--threads-batch", str(threads),
            "--ctx-size", "2048", "--parallel", "1", "--n-gpu-layers", "0",
            "--no-webui", "--log-disable", "--metrics"]


def start(root, port, threads):
    model = root / MODEL_FILE
    if not verified_model(model):
        raise RuntimeError("Missing or unverified GGUF; run download first")
    command = server_command(binary(root), model, port, threads)
    if os.name != "nt":
        # Replace this process so systemd tracks and stops llama-server directly.
        os.execv(command[0], command)
    return subprocess.call(command)


def request(port, path, body=None, timeout=15):
    # Numeric loopback only, no environment proxy, HTTP redirects or remote hosts.
    if path not in ("/health", "/v1/chat/completions"):
        raise ValueError("Unsupported local API path")
    conn = http.client.HTTPConnection(HOST, port, timeout=timeout)
    try:
        data = None if body is None else json.dumps(body, ensure_ascii=True).encode("ascii")
        conn.request("GET" if data is None else "POST", path, body=data,
                     headers={"Content-Type": "application/json"} if data is not None else {})
        response = conn.getresponse()
        payload = response.read(LIMIT + 1)
        if len(payload) > LIMIT:
            raise RuntimeError("Oversized API response")
        if response.status != 200:
            raise RuntimeError(f"Local backend HTTP {response.status}")
        value = json.loads(payload)
        if not isinstance(value, dict):
            raise RuntimeError("Invalid local API response")
        return value
    finally:
        conn.close()


def benchmark(port, rounds, timeout):
    if request(port, "/health", timeout=timeout).get("status") != "ok":
        raise RuntimeError("Local model not ready")
    rows = []
    for _ in range(rounds):
        for language, prompt in QUESTIONS.items():
            body = {"model": ALIAS, "stream": False, "max_tokens": 60,
                    "temperature": 0.2, "messages": [
                        {"role": "system", "content": "You are a friendly game teammate. Answer briefly."},
                        {"role": "user", "content": prompt}]}
            start_time = time.monotonic()
            result = request(port, "/v1/chat/completions", body, timeout)
            elapsed = time.monotonic() - start_time
            content = result["choices"][0]["message"]["content"]
            tokens = result["usage"]["completion_tokens"]
            if not isinstance(content, str) or not content.strip() or type(tokens) is not int or not 1 <= tokens <= 60:
                raise RuntimeError("Invalid completion")
            rows.append({"language": language, "seconds": round(elapsed, 3),
                         "completion_tokens": tokens, "tokens_per_wall_second": round(tokens / elapsed, 2),
                         "response": content.strip()})
    return {"requests": len(rows), "median_seconds": statistics.median(r["seconds"] for r in rows),
            "max_seconds": max(r["seconds"] for r in rows), "samples": rows}


# This experimental probe maps a scenario to a vetted reply ID, not text.
# In-game event semantics should be deterministic; a future model selector
# can vary tone only within an independently eligible candidate pool.
SELECTION_CASES = (
    ("You are injured and need healing.", "A"),
    ("You have run out of ammunition.", "B"),
    ("You have reached the map objective.", "C"),
)


def benchmark_select(port, rounds, timeout):
    if request(port, "/health", timeout=timeout).get("status") != "ok":
        raise RuntimeError("Local model not ready")
    rows = []
    for _ in range(rounds):
        for scenario, expected in SELECTION_CASES:
            body = {"model": ALIAS, "stream": False, "max_tokens": 4,
                    "temperature": 0.0, "seed": 42,
                    "grammar": 'root ::= "A" | "B" | "C"',
                    "messages": [
                        {"role": "system", "content": "Select exactly one appropriate reply ID. "
                         "A: Ask for a medic. B: Ask for ammo. C: Announce objective reached."},
                        {"role": "user", "content": scenario}]}
            started = time.monotonic()
            result = request(port, "/v1/chat/completions", body, timeout)
            elapsed = time.monotonic() - started
            choice = result["choices"][0]["message"]["content"]
            if choice not in ("A", "B", "C"):
                raise RuntimeError("Model returned an ID outside the allowed set")
            rows.append({"scenario": scenario, "expected": expected,
                         "choice": choice, "correct": choice == expected,
                         "seconds": round(elapsed, 3)})
    return {"requests": len(rows), "correct": sum(row["correct"] for row in rows),
            "median_seconds": statistics.median(row["seconds"] for row in rows),
            "max_seconds": max(row["seconds"] for row in rows), "samples": rows}


def bounded(low, high):
    def parse(value):
        number = int(value)
        if not low <= number <= high:
            raise argparse.ArgumentTypeError(f"must be in {low}..{high}")
        return number
    return parse


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path.home() / "parazit-ai-runtime")
    parser.add_argument("--port", type=bounded(1024, 65535), default=8089)
    parser.add_argument("--threads", type=bounded(1, 8), default=2)
    sub = parser.add_subparsers(dest="action", required=True)
    sub.add_parser("download")
    compile_parser = sub.add_parser("build")
    compile_parser.add_argument("--jobs", type=bounded(1, 8), default=2)
    sub.add_parser("start")
    sub.add_parser("status")
    bench = sub.add_parser("benchmark")
    bench.add_argument("--rounds", type=bounded(1, 10), default=1)
    bench.add_argument("--timeout", type=bounded(1, 60), default=15)
    select = sub.add_parser("benchmark-select")
    select.add_argument("--rounds", type=bounded(1, 10), default=1)
    select.add_argument("--timeout", type=bounded(1, 60), default=15)
    args = parser.parse_args()
    root = args.root.expanduser().resolve()
    try:
        if args.action == "download":
            print(download_model(root))
        elif args.action == "build":
            build(root, args.jobs)
        elif args.action == "start":
            return start(root, args.port, args.threads)
        elif args.action == "status":
            print(json.dumps(request(args.port, "/health")))
        else:
            probe = benchmark_select if args.action == "benchmark-select" else benchmark
            # ASCII-escaped JSON is valid on every console code page (Windows
            # cp1250 consoles cannot encode Polish/Hungarian response letters).
            print(json.dumps(probe(args.port, args.rounds, args.timeout), ensure_ascii=True, indent=2))
    except (OSError, ValueError, RuntimeError, subprocess.SubprocessError, KeyError, IndexError) as error:
        print(f"PARAZIT AI: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
