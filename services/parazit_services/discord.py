"""PARAZIT-Mod 3.7.0 Discord webhook companion.

The game server exports JSONL events (parazit-events.jsonl) when g_parazitEventLog
is enabled, and can also post directly. This service tails event files, routes
events to channels/webhooks, suppresses mentions, rate-limits, retries with
exponential backoff, and never logs webhook URLs or credentials.
"""
from __future__ import annotations

import argparse
import json
import os
import queue
import threading
import time
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

EVENT_BITS = {
    "kill": 1,
    "join": 2,
    "leave": 4,
    "match_start": 8,
    "match_end": 16,
    "chat": 32,
    "audit": 64,
    "report": 64,
}

DISCORD_HOSTS = {"discord.com", "discordapp.com", "www.discord.com",
                 "canary.discord.com", "ptb.discord.com"}


def validate_webhook_url(url: str, allow_loopback_http: bool = True) -> bool:
    if not isinstance(url, str) or not (16 <= len(url) <= 512):
        return False
    if any(ord(c) <= 0x20 or ord(c) == 0x7F for c in url):
        return False
    try:
        parsed = urllib.parse.urlsplit(url)
    except ValueError:
        return False
    host = (parsed.hostname or "").lower()
    local = host in ("localhost", "127.0.0.1", "::1")
    if parsed.scheme == "https":
        if local:
            return bool(parsed.path)
        return host in DISCORD_HOSTS and parsed.path.startswith("/api/webhooks/")
    if parsed.scheme == "http":
        return allow_loopback_http and local and bool(parsed.path)
    return False


def _escape_json(value: str, limit: int = 1800) -> str:
    out = []
    size = 0
    for ch in str(value):
        code = ord(ch)
        if ch == '"':
            piece = '\\"'
        elif ch == "\\":
            piece = "\\\\"
        elif ch == "\n":
            piece = "\\n"
        elif ch == "\r":
            piece = "\\r"
        elif ch == "\t":
            piece = "\\t"
        elif code < 0x20 or code == 0x7F:
            piece = f"\\u{code:04x}"
        else:
            piece = ch
        if size + len(piece) > limit:
            break
        out.append(piece)
        size += len(piece)
    return "".join(out)


def build_payload(content: str, username: str = "PARAZIT-Mod", thread_name: str = "") -> str:
    payload = ('{"username":"' + _escape_json(username, 80) + '","content":"' +
               _escape_json(content) + '","allowed_mentions":{"parse":[]}')
    if thread_name:
        payload += ',"thread_name":"' + _escape_json(thread_name, 100) + '"'
    return payload + "}"


def build_message(kind: str, actor: str = "", detail: str = "") -> str:
    text = {
        "kill": f"**Kill** {actor} -> {detail}",
        "join": f"**Player joined** {actor} {detail}",
        "leave": f"**Player left** {actor} {detail}",
        "match_start": f"**Match started** {detail}",
        "match_end": f"**Match ended** {detail}",
        "audit": f"**Audit** {actor}: {detail}",
        "chat": f"**Chat** {actor}: {detail}",
    }.get(kind, f"**{kind}** {actor} {detail}")
    return text[:1800]


def backoff_seconds(attempt: int, base: float = 0.5, maximum: float = 30.0) -> float:
    base = max(0.01, float(base))
    maximum = max(base, float(maximum))
    delay = base * (2 ** max(0, min(int(attempt), 16)))
    return min(delay, maximum)


def should_retry(status: int) -> bool:
    return status == 0 or status == 429 or status >= 500


def parse_retry_after(value) -> float:
    if not value:
        return 0.0
    try:
        seconds = float(str(value).strip())
    except ValueError:
        return 0.0
    if seconds < 0:
        return 0.0
    return min(seconds, 60.0)


def _default_transport(url: str, body: str, timeout: float):
    request = urllib.request.Request(url, data=body.encode("utf-8"), method="POST", headers={
        "Content-Type": "application/json", "Accept": "application/json",
        "User-Agent": "Parazit/4.0 Discord Companion"})
    try:
        with urllib.request.urlopen(request, timeout=timeout) as response:
            return response.status, dict(response.headers.items()), ""
    except urllib.error.HTTPError as exc:
        headers = dict(exc.headers.items()) if exc.headers else {}
        return exc.code, headers, ""
    except Exception:
        return 0, {}, "webhook request failed"


class DiscordNotifier:
    """Bounded asynchronous webhook queue with channel routing and retries."""

    def __init__(self, default_url: str = "", channels: dict | None = None,
                 event_mask: int = 127, max_retries: int = 3,
                 min_interval: float = 1.2, timeout: float = 4.0,
                 base_backoff: float = 0.5, transport=None, log=None, thread_name: str = ""):
        self._default_url = default_url if validate_webhook_url(default_url) else ""
        self._channels = {}
        for kind, url in (channels or {}).items():
            if validate_webhook_url(url):
                self._channels[str(kind).lower()] = url
        self.event_mask = max(0, min(int(event_mask), 127))
        self.max_retries = max(0, min(int(max_retries), 10))
        self.min_interval = max(0.0, min(float(min_interval), 60.0))
        self.timeout = max(0.5, min(float(timeout), 15.0))
        self.base_backoff = max(0.01, float(base_backoff))
        self.thread_name = str(thread_name or "")[:100]
        self.transport = transport or _default_transport
        self.log = log or (lambda level, message: None)
        self._queue: "queue.Queue[dict]" = queue.Queue(maxsize=128)
        self._results = []
        self._inflight = 0
        self._lock = threading.Lock()
        self._last_send = 0.0
        self._stop = threading.Event()
        self._thread = threading.Thread(target=self._run, name="parazit-discord", daemon=True)
        self._thread.start()

    @classmethod
    def from_env(cls, environ=None, **kwargs):
        env = os.environ if environ is None else environ
        channels = {}
        raw_channels = env.get("PARAZIT_DISCORD_CHANNELS", "")
        if raw_channels:
            try:
                parsed = json.loads(raw_channels)
                if isinstance(parsed, dict):
                    channels = parsed
            except (ValueError, TypeError):
                pass
        return cls(default_url=env.get("PARAZIT_DISCORD_WEBHOOK", ""),
                   channels=channels,
                   event_mask=int(env.get("PARAZIT_DISCORD_EVENTS", "127") or 0),
                   max_retries=int(env.get("PARAZIT_DISCORD_MAX_RETRIES", "3") or 0),
                   min_interval=float(env.get("PARAZIT_DISCORD_RATE_LIMIT_MS", "1200") or 0) / 1000.0,
                   thread_name=env.get("PARAZIT_DISCORD_THREAD_NAME", ""),
                   **kwargs)

    def url_for(self, kind: str) -> str:
        return self._channels.get(kind.lower(), self._default_url)

    def event_enabled(self, kind: str) -> bool:
        bit = EVENT_BITS.get(kind.lower(), 0)
        return bit > 0 and (self.event_mask & bit) != 0

    def notify(self, kind: str, actor: str = "", detail: str = "") -> bool:
        kind = str(kind).lower()
        if not self.event_enabled(kind):
            return False
        url = self.url_for(kind)
        if not url:
            return False
        try:
            self._queue.put_nowait({"kind": kind, "url": url,
                                    "content": build_message(kind, actor, detail),
                                    "attempts": 0})
            return True
        except queue.Full:
            self.log("warning", f"discord queue full; dropped {kind} event")
            return False

    def _run(self):
        while not self._stop.is_set():
            try:
                item = self._queue.get(timeout=0.05)
            except queue.Empty:
                continue
            if item is None:
                break
            with self._lock:
                self._inflight += 1
            result = {"kind": item["kind"], "ok": False, "status": 0, "attempts": 0,
                      "diagnostic": "unexpected delivery error"}
            try:
                result = self._deliver(item)
            except Exception:
                self.log("warning", f"discord delivery crashed kind={item['kind']}")
            finally:
                with self._lock:
                    self._results.append(result)
                    if len(self._results) > 256:
                        self._results = self._results[-256:]
                    self._inflight -= 1

    def _deliver(self, item):
        payload = build_payload(item["content"], thread_name=self.thread_name)
        attempts = 0
        status = 0
        diagnostic = ""
        while not self._stop.is_set():
            wait = self.min_interval - (time.monotonic() - self._last_send)
            if wait > 0:
                self._stop.wait(wait)
                if self._stop.is_set():
                    break
            self._last_send = time.monotonic()
            try:
                status, headers, diag = self.transport(item["url"], payload, self.timeout)
                diagnostic = diag or ""
            except Exception:
                status, headers, diagnostic = 0, {}, "transport exception"
            attempts += 1
            if 200 <= status < 300:
                return {"kind": item["kind"], "ok": True, "status": status, "attempts": attempts}
            if not should_retry(status) or attempts > self.max_retries:
                break
            delay = backoff_seconds(attempts - 1, self.base_backoff)
            if status == 429:
                lowered = {str(k).lower(): v for k, v in (headers or {}).items()}
                delay = max(delay, parse_retry_after(lowered.get("retry-after")))
            self._stop.wait(delay)
        self.log("warning", f"discord delivery failed kind={item['kind']} status={status} attempts={attempts}")
        return {"kind": item["kind"], "ok": False, "status": status,
                "attempts": attempts, "diagnostic": diagnostic}

    def wait_idle(self, timeout: float = 5.0) -> bool:
        deadline = time.monotonic() + timeout
        while time.monotonic() < deadline:
            with self._lock:
                busy = self._inflight > 0 or not self._queue.empty()
            if not busy:
                return True
            time.sleep(0.01)
        return False

    def results(self):
        with self._lock:
            return list(self._results)

    def stop(self):
        self._stop.set()
        try:
            self._queue.put_nowait(None)
        except queue.Full:
            pass
        if self._thread.is_alive():
            self._thread.join(timeout=2.0)


class EventTailer:
    """Incrementally reads JSONL event files and forwards events to a notifier."""

    def __init__(self, path, notifier: DiscordNotifier, skip_native_delivered: bool = True):
        self.path = Path(path)
        self.notifier = notifier
        self.skip_native_delivered = skip_native_delivered
        self.offset = 0
        self._buffer = ""

    def poll_once(self) -> int:
        if not self.path.exists():
            return 0
        size = self.path.stat().st_size
        if size < self.offset:
            self.offset = 0
            self._buffer = ""
        if size == self.offset:
            return 0
        with self.path.open("r", encoding="utf-8", errors="replace") as handle:
            handle.seek(self.offset)
            chunk = handle.read(65536)
            self.offset = handle.tell()
        data = self._buffer + chunk
        lines = data.split("\n")
        self._buffer = lines.pop()
        sent = 0
        for line in lines:
            line = line.strip()
            if not line:
                continue
            try:
                event = json.loads(line)
            except ValueError:
                continue
            if not isinstance(event, dict):
                continue
            # Native integration already queued this event: skip it so enabling
            # both native webhook and the Python companion never double-posts.
            if self.skip_native_delivered and event.get("nativeDiscord") is True:
                continue
            kind = str(event.get("kind", "")).lower()
            if self.notifier.notify(kind, str(event.get("actor", "")), str(event.get("detail", ""))):
                sent += 1
        return sent


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--events", type=Path,
                        default=Path(os.environ.get("PARAZIT_EVENTS_FILE", "parazit-events.jsonl")))
    parser.add_argument("--once", action="store_true")
    parser.add_argument("--poll", type=float, default=1.0)
    args = parser.parse_args(argv)
    notifier = DiscordNotifier.from_env(log=lambda level, msg: print(json.dumps({
        "service": "discord", "level": level, "message": msg}), flush=True))
    allow_duplicates = os.environ.get("PARAZIT_DISCORD_ALLOW_NATIVE_DUPLICATES", "0") in ("1", "true", "yes")
    tailer = EventTailer(args.events, notifier, skip_native_delivered=not allow_duplicates)
    try:
        while True:
            tailer.poll_once()
            if args.once:
                notifier.wait_idle(15.0)
                break
            time.sleep(max(0.1, args.poll))
    except KeyboardInterrupt:
        pass
    finally:
        notifier.wait_idle(10.0)
        notifier.stop()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
