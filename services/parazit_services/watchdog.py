"""Cross-platform crash recovery/health watchdog for PARAZIT-Mod servers."""
from __future__ import annotations

import argparse
import json
import os
import shlex
import signal
import subprocess
import time
from pathlib import Path


def rotate_file(path, max_bytes: int = 4 * 1024 * 1024, keep: int = 2):
    """Rotate path -> path.1 .. path.N when it exceeds max_bytes. Returns True if rotated."""
    path = Path(path)
    try:
        if not path.is_file() or path.stat().st_size <= max_bytes:
            return False
    except OSError:
        return False
    keep = max(1, int(keep))
    for index in range(keep, 0, -1):
        source = path.with_name(f"{path.name}.{index - 1}") if index > 1 else path
        target = path.with_name(f"{path.name}.{index}")
        try:
            if target.exists():
                target.unlink()
            if source.exists():
                source.rename(target)
        except OSError:
            return False
    return True


def rotate_backups(directory, keep: int = 7):
    """Delete oldest backup-* entries beyond keep."""
    directory = Path(directory)
    if not directory.is_dir():
        return []
    keep = max(1, int(keep))
    files = sorted([p for p in directory.iterdir() if p.is_file() and p.name.startswith("backup-")],
                   key=lambda p: (p.stat().st_mtime, p.name), reverse=True)
    removed = []
    for old in files[keep:]:
        try:
            old.unlink()
            removed.append(old.name)
        except OSError:
            pass
    return removed


class ServerWatchdog:
    def __init__(self, spawn, health_check=None, log_path=None, clock=time.monotonic,
                 sleep=time.sleep, backoff_base: float = 1.0, backoff_max: float = 60.0,
                 max_restarts: int = 5, window_seconds: float = 3600.0,
                 failure_threshold: int = 1, health_interval: float = 5.0):
        self.spawn = spawn
        self.health_check = health_check
        self.log_path = Path(log_path) if log_path else None
        self.clock = clock
        self.sleep = sleep
        self.backoff_base = max(0.01, float(backoff_base))
        self.backoff_max = max(self.backoff_base, float(backoff_max))
        self.max_restarts = max(0, int(max_restarts))
        self.window_seconds = max(1.0, float(window_seconds))
        self.failure_threshold = max(1, int(failure_threshold))
        self.health_interval = max(0.0, float(health_interval))
        self.process = None
        self.generation = 0
        self.consecutive_failures = 0
        self.next_restart_at = None
        self.restart_times = []
        self.last_health_at = 0.0
        self.health_failures = 0
        self.stopping = False

    def _log(self, event: str, **fields):
        record = {"ts": time.time(), "service": "watchdog", "event": event}
        record.update(fields)
        line = json.dumps(record, separators=(",", ":"), sort_keys=True)
        if not self.log_path:
            return
        try:
            self.log_path.parent.mkdir(parents=True, exist_ok=True)
            rotate_file(self.log_path, 2 * 1024 * 1024, 2)
            with self.log_path.open("a", encoding="utf-8", newline="\n") as handle:
                handle.write(line + "\n")
        except OSError:
            pass

    def _process_alive(self):
        if self.process is None:
            return False
        try:
            return self.process.poll() is None
        except Exception:
            return False

    def _terminate(self):
        process = self.process
        if process is None:
            return
        try:
            if process.poll() is None:
                process.terminate()
                deadline = self.clock() + 3.0
                while process.poll() is None and self.clock() < deadline:
                    self.sleep(0.05)
            if process.poll() is None:
                process.kill()
                wait = getattr(process, "wait", None)
                if callable(wait):
                    wait(timeout=3)
        except Exception:
            pass
        self.process = None

    def _prune_restarts(self):
        now = self.clock()
        self.restart_times = [t for t in self.restart_times if now - t <= self.window_seconds]

    def _start(self, reason: str):
        self.next_restart_at = None
        try:
            self.process = self.spawn(self.generation)
        except Exception as exc:
            self.process = None
            self._schedule_restart(f"spawn failed: {type(exc).__name__}")
            return "spawn_failed"
        self.generation += 1
        self.health_failures = 0
        self.last_health_at = self.clock()
        self._log("started" if reason == "initial" else "restarted",
                  generation=self.generation, reason=reason)
        return "started" if reason == "initial" else "restarted"

    def _schedule_restart(self, reason: str):
        now = self.clock()
        self._prune_restarts()
        if len(self.restart_times) >= self.max_restarts:
            self.next_restart_at = None
            self._log("rate_limited", reason=reason, restarts=len(self.restart_times),
                      window_seconds=self.window_seconds)
            return "rate_limited"
        delay = min(self.backoff_max, self.backoff_base * (2 ** min(self.consecutive_failures, 16)))
        self.consecutive_failures += 1
        self.restart_times.append(now)
        self.next_restart_at = now + delay
        self._log("restart_scheduled", reason=reason, delay_seconds=delay,
                  restarts_in_window=len(self.restart_times))
        return "scheduled"

    def tick(self):
        if self.stopping:
            return "stopped"
        now = self.clock()
        if self.process is None:
            if self.next_restart_at is not None:
                if now < self.next_restart_at:
                    return "backoff"
                return self._start("restart")
            if self.generation == 0:
                return self._start("initial")
            return "rate_limited"
        exit_code = None
        try:
            exit_code = self.process.poll()
        except Exception:
            exit_code = -1
        if exit_code is not None:
            self._log("process_exit", exit_code=exit_code, generation=self.generation)
            self.process = None
            return self._schedule_restart(f"exit code {exit_code}")
        if self.health_check is not None and now - self.last_health_at >= self.health_interval:
            self.last_health_at = now
            healthy = False
            try:
                healthy = bool(self.health_check())
            except Exception:
                healthy = False
            if healthy:
                self.health_failures = 0
                self.consecutive_failures = 0
            else:
                self.health_failures += 1
                self._log("health_failed", generation=self.generation,
                          failures=self.health_failures)
                if self.health_failures >= self.failure_threshold:
                    self._terminate()
                    return self._schedule_restart("health check failed")
        return "running"

    def run(self, iterations=None, poll_interval: float = 1.0):
        count = 0
        while not self.stopping and (iterations is None or count < iterations):
            self.tick()
            count += 1
            if iterations is None or count < iterations:
                if poll_interval > 0:
                    self.sleep(poll_interval)
        return count

    def stop(self):
        self.stopping = True
        self._terminate()
        self._log("stopped", generation=self.generation)


def _rcon_health_factory(host: str, port: int, password: str, timeout: float):
    def check():
        if not password:
            return False
        from .rcon import RconClient
        client = RconClient(host, port, password, timeout=timeout)
        reply = client.command("status")
        return bool(reply.strip())
    return check


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--command", help="Server command line (shell-like string)")
    parser.add_argument("--rcon-host", default=os.environ.get("PARAZIT_RCON_HOST", "127.0.0.1"))
    parser.add_argument("--rcon-port", type=int,
                        default=int(os.environ.get("PARAZIT_RCON_PORT", "27960")))
    parser.add_argument("--health", action="store_true",
                        help="Use RCON status as the health check (password from PARAZIT_RCON_PASSWORD)")
    parser.add_argument("--log", type=Path, default=Path("parazit-watchdog.jsonl"))
    parser.add_argument("--backoff-base", type=float, default=1.0)
    parser.add_argument("--backoff-max", type=float, default=60.0)
    parser.add_argument("--max-restarts", type=int, default=5)
    parser.add_argument("--failure-threshold", type=int, default=3)
    parser.add_argument("--health-interval", type=float, default=10.0)
    parser.add_argument("--poll", type=float, default=1.0)
    args = parser.parse_args(argv)
    command = args.command or os.environ.get("PARAZIT_SERVER_COMMAND", "")
    if not command:
        parser.error("--command or PARAZIT_SERVER_COMMAND is required")
    argv_list = shlex.split(command, posix=(os.name != "nt"))
    def spawn(generation):
        return subprocess.Popen(argv_list)
    health = None
    if args.health:
        health = _rcon_health_factory(args.rcon_host, args.rcon_port,
                                      os.environ.get("PARAZIT_RCON_PASSWORD", ""), 1.5)
    watchdog = ServerWatchdog(spawn, health_check=health, log_path=args.log,
                              backoff_base=args.backoff_base, backoff_max=args.backoff_max,
                              max_restarts=args.max_restarts,
                              failure_threshold=args.failure_threshold,
                              health_interval=args.health_interval)
    def handle_signal(signum, frame):
        watchdog.stop()
    try:
        signal.signal(signal.SIGTERM, handle_signal)
        signal.signal(signal.SIGINT, handle_signal)
    except (ValueError, OSError):
        pass
    try:
        watchdog.run(poll_interval=args.poll)
    finally:
        watchdog.stop()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
