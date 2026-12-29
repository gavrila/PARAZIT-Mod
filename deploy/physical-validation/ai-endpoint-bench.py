#!/usr/bin/env python3
"""Sequential loopback llama.cpp benchmark for PARAZIT staging validation.

Run on parazit.ro: python3 ai-endpoint-bench.py --out /opt/parazit-staging-4.1.0/logs/ai-endpoint.json
Uses GET /v1/models to detect the real model ID, disables Qwen thinking, and
never prints credentials or contacts non-loopback hosts.
"""
import argparse
import json
import pathlib
import time
import urllib.request

BASE = "http://127.0.0.1:11434"
PROMPTS = [
    ("en", "Answer in under 20 words: What is the capital of France?"),
    ("ro", "Raspunde in maxim 20 de cuvinte: Ce face medicul in Enemy Territory?"),
    ("hu", "Valaszolj legfeljebb 20 szoban: Mi a magyar valasz erre: hello?"),
    ("pl", "Odpowiedz w maksymalnie 20 slowach: Jak dziala pole silowe?"),
    ("math", "What is 17 * 6 + 4? Reply with the calculation and result."),
    ("translate", "Translate to Romanian: The engineer repairs the bridge."),
]


def request(path, payload=None, timeout=60):
    data = None if payload is None else json.dumps(payload).encode()
    req = urllib.request.Request(BASE + path, data=data, headers={"Content-Type": "application/json"})
    start = time.monotonic()
    with urllib.request.urlopen(req, timeout=timeout) as response:
        body = json.loads(response.read().decode("utf-8"))
    return body, time.monotonic() - start


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--out", type=pathlib.Path, required=True)
    parser.add_argument("--max-tokens", type=int, default=64)
    args = parser.parse_args()
    models, health = None, None
    try:
        models, _ = request("/v1/models", timeout=5)
    except Exception as exc:
        print("models_error", exc)
    try:
        health, _ = request("/health", timeout=5)
    except Exception as exc:
        print("health_error", exc)
    model_id = ""
    if models and models.get("data"):
        model_id = models["data"][0].get("id", "")
    rows = []
    for lens, prompt in PROMPTS:
        payload = {
            "model": model_id,
            "messages": [
                {"role": "system", "content": "You are PARAZIT AI, a concise helpful game teammate. Answer briefly; no Markdown, no commands."},
                {"role": "user", "content": prompt},
            ],
            "max_tokens": args.max_tokens,
            "temperature": 0.2,
            "stream": False,
            "chat_template_kwargs": {"enable_thinking": False},
        }
        try:
            body, elapsed = request("/v1/chat/completions", payload)
            choice = (body.get("choices") or [{}])[0]
            content = (choice.get("message") or {}).get("content", "")
            usage = body.get("usage") or {}
            tokens = usage.get("completion_tokens") or 0
            rows.append({"lang": lens, "prompt": prompt, "response": content, "latency_s": round(elapsed, 3),
                         "completion_tokens": tokens, "tokens_per_s": round(tokens / elapsed, 2) if elapsed > 0 else None,
                         "usage": usage, "finish_reason": choice.get("finish_reason"), "ok": bool(content)})
        except Exception as exc:
            rows.append({"lang": lens, "prompt": prompt, "ok": False, "error": str(exc)})
        print(json.dumps(rows[-1], ensure_ascii=True), flush=True)
    result = {"endpoint": BASE, "model_id": model_id, "health": health, "max_tokens": args.max_tokens, "results": rows}
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(result, indent=2, ensure_ascii=True) + "\n", encoding="utf-8")
    print("WROTE", args.out)


if __name__ == "__main__":
    main()
