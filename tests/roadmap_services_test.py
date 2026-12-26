"""Tests for PARAZIT 3.7.0 companion services: Web Admin, Discord, RCON, watchdog."""
from pathlib import Path
import http.client
import http.server
import json
import os
import shutil
import socket
import sqlite3
import ssl
import subprocess
import sys
import tempfile
import threading
from concurrent.futures import ThreadPoolExecutor
import time
import unittest
import urllib.parse

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "services"))

from parazit_services import config_validation, discord, rcon, watchdog, webadmin


class RconTests(unittest.TestCase):
    def test_udp_command_and_injection_guard(self):
        received = []
        sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        sock.bind(("127.0.0.1", 0))
        sock.settimeout(0.2)
        port = sock.getsockname()[1]
        stop = threading.Event()

        def serve():
            while not stop.is_set():
                try:
                    data, addr = sock.recvfrom(4096)
                except socket.timeout:
                    continue
                received.append(data)
                text = data[4:].decode()
                self.assertTrue(text.startswith("rcon secret "))
                reply = b"\xff\xff\xff\xffprint\n" + text.split(" ", 2)[2].upper().encode()
                sock.sendto(reply, addr)

        thread = threading.Thread(target=serve, daemon=True)
        thread.start()
        try:
            client = rcon.RconClient("127.0.0.1", port, "secret", timeout=0.5)
            self.assertEqual(client.command("status"), "STATUS")
            self.assertNotIn("secret", repr(client))
            with self.assertRaises(rcon.RconError):
                client.command("status\nquit")
            with self.assertRaises(rcon.RconError):
                client.command("")
            bad = rcon.RconClient("127.0.0.1", port, "", timeout=0.1)
            with self.assertRaises(rcon.RconError):
                bad.command("status")
        finally:
            stop.set()
            thread.join(timeout=1)
            sock.close()

    def test_timeout_raises(self):
        sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        sock.bind(("127.0.0.1", 0))
        port = sock.getsockname()[1]
        try:
            client = rcon.RconClient("127.0.0.1", port, "secret", timeout=0.05)
            with self.assertRaises(rcon.RconError):
                client.command("status")
        finally:
            sock.close()


class ConfigValidationTests(unittest.TestCase):
    def test_ranges_and_private_values(self):
        issues = config_validation.validate_cfg_text(
            'set g_parazitSeasonDays "30"\nset g_parazitWeather "1"\nset sv_maxclients "64"\n')
        self.assertEqual(issues, [])
        issues = config_validation.validate_cfg_text(
            'set g_parazitSeasonDays "0"\nset g_parazitWeather "9"\n'
            'set g_parazitDiscordWebhook "https://evil.example/hook"\nset sv_maxclients "65"\n')
        self.assertEqual(len(issues), 4)
        server = 'set sv_maxclients "64"\n'
        parazit = 'set g_parazitSeasonDays "30"\n'
        private = 'set rconpassword ""\nset g_parazitDiscordWebhook ""\n'
        self.assertEqual(config_validation.validate_templates(server, parazit, private), [])
        broken = config_validation.validate_templates(
            server + 'set rconpassword "leak"\n', parazit + 'set sv_maxclients "10"\n',
            'set rconpassword "notblank"\n')
        self.assertTrue(any("duplicate" in issue for issue in broken))
        self.assertTrue(any("must not be active" in issue for issue in broken))
        self.assertTrue(any("must be empty" in issue for issue in broken))

    def test_repository_templates(self):
        server = (ROOT / "pkg/server.cfg.m4").read_text(encoding="utf-8-sig")
        parazit = (ROOT / "pkg/parazit.cfg.m4").read_text(encoding="utf-8-sig")
        private = (ROOT / "pkg/server-private.cfg.m4").read_text(encoding="utf-8-sig")
        # Templates contain m4 directives; active set lines must still be unique
        # and private values blank.
        settings, duplicates = config_validation.parse_settings(private)
        self.assertEqual(duplicates, [])
        self.assertEqual(settings["g_parazitdiscordwebhook"][1], "")
        self.assertEqual(settings["rconpassword"][1], "")


class DiscordTests(unittest.TestCase):
    def test_validation_payload_and_retry(self):
        self.assertTrue(discord.validate_webhook_url("https://discord.com/api/webhooks/1/token"))
        self.assertTrue(discord.validate_webhook_url("http://127.0.0.1:8080/hook"))
        self.assertFalse(discord.validate_webhook_url("http://discord.com/api/webhooks/1/x"))
        self.assertFalse(discord.validate_webhook_url("https://evil.example/api/webhooks/1/x"))
        payload = discord.build_payload('hello "x" @everyone')
        self.assertIn('"allowed_mentions":{"parse":[]}', payload)
        self.assertIn('\\"x\\"', payload)
        self.assertEqual(discord.backoff_seconds(0, 0.5, 30), 0.5)
        self.assertEqual(discord.backoff_seconds(10, 0.5, 30), 30)
        self.assertTrue(discord.should_retry(429) and discord.should_retry(503))
        self.assertFalse(discord.should_retry(400))
        self.assertEqual(discord.parse_retry_after("1.5"), 1.5)
        self.assertEqual(discord.parse_retry_after(" 0.2 "), 0.2)
        self.assertEqual(discord.parse_retry_after("120"), 60.0)
        self.assertEqual(discord.parse_retry_after("bad"), 0.0)
        self.assertEqual(discord.parse_retry_after("-1"), 0.0)
        self.assertEqual(discord.parse_retry_after(""), 0.0)
        long_payload = json.loads(discord.build_payload("a" * 1700 + "\u2713" * 100))
        self.assertTrue(long_payload["content"])
        self.assertLessEqual(len(long_payload["content"]), 1800)
        forum_payload = json.loads(discord.build_payload("msg", thread_name="[PARAZIT]"))
        self.assertEqual(forum_payload["thread_name"], "[PARAZIT]")

    def test_notifier_retry_limit_bounded_queue_and_stop(self):
        attempts = []
        notifier = discord.DiscordNotifier(
            default_url="https://discord.com/api/webhooks/1/token",
            max_retries=2, min_interval=0.0, base_backoff=0.01,
            transport=lambda url, body, timeout: (attempts.append(1) or (500, {}, "fail")))
        try:
            self.assertTrue(notifier.notify("kill", "A", "B"))
            deadline = time.time() + 2
            while not notifier.results() and time.time() < deadline:
                time.sleep(0.01)
            results = notifier.results()
            self.assertEqual(len(results), 1)
            self.assertFalse(results[0]["ok"])
            self.assertEqual(results[0]["attempts"], 3)
            self.assertEqual(len(attempts), 3)
        finally:
            notifier.stop()
        release = threading.Event()
        started = threading.Event()
        def slow(url, body, timeout):
            started.set()
            release.wait(2.0)
            return 204, {}, ""
        notifier = discord.DiscordNotifier(
            default_url="https://discord.com/api/webhooks/1/token",
            max_retries=0, min_interval=0.0, transport=slow)
        try:
            self.assertTrue(notifier.notify("kill", "A", "B"))
            self.assertTrue(started.wait(1.0))
            accepted = 1
            for i in range(140):
                if notifier.notify("kill", f"A{i}", "B"):
                    accepted += 1
            self.assertEqual(accepted, 129)
        finally:
            release.set()
            notifier.stop()

    def test_notifier_routes_retries_and_hides_urls(self):
        calls = []
        logs = []
        responses = [
            (500, {}, "fail"),
            (429, {"Retry-After": "0.02"}, "slow down"),
            (204, {}, ""),
        ]

        def transport(url, body, timeout):
            calls.append((url, body))
            return responses[len(calls) - 1]

        notifier = discord.DiscordNotifier(
            default_url="https://discord.com/api/webhooks/1/default-token",
            channels={"kill": "http://127.0.0.1:9999/kill"},
            event_mask=discord.EVENT_BITS["kill"] | discord.EVENT_BITS["join"],
            max_retries=3, min_interval=0.0, base_backoff=0.01,
            transport=transport, log=lambda level, msg: logs.append(msg))
        try:
            self.assertTrue(notifier.notify("kill", "A", "B"))
            self.assertFalse(notifier.notify("leave", "A", "B"))  # disabled bit
            self.assertTrue(notifier.wait_idle(2.0))
            deadline = time.time() + 2
            while len(notifier.results()) < 1 and time.time() < deadline:
                time.sleep(0.01)
            results = notifier.results()
            self.assertEqual(len(results), 1)
            self.assertTrue(results[0]["ok"])
            self.assertEqual(results[0]["attempts"], 3)
            self.assertEqual(calls[0][0], "http://127.0.0.1:9999/kill")
            self.assertIn("**Kill** A -> B", calls[0][1])
            for level, message in logs:
                self.assertNotIn("token", message)
                self.assertNotIn("9999", message)
        finally:
            notifier.stop()

    def test_local_http_mock_endpoint_and_event_tailer(self):
        received = []

        class Handler(http.server.BaseHTTPRequestHandler):
            def log_message(self, *args):
                pass

            def do_POST(self):
                length = int(self.headers.get("Content-Length", "0"))
                body = self.rfile.read(length).decode()
                received.append((self.path, body, dict(self.headers)))
                if len(received) == 1:
                    self.send_response(429)
                    self.send_header("Retry-After", "0.02")
                else:
                    self.send_response(204)
                self.send_header("Content-Length", "0")
                self.end_headers()

        server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()
        try:
            port = server.server_address[1]
            url = f"http://127.0.0.1:{port}/webhook"
            notifier = discord.DiscordNotifier(default_url=url, max_retries=2,
                                               min_interval=0.0, base_backoff=0.01, timeout=2.0)
            unicode_payload = discord.build_payload("^1PA^3RAZ^4IT^2 știință ✓ @everyone")
            self.assertEqual(json.loads(unicode_payload)["allowed_mentions"], {"parse": []})
            self.assertIn("știință ✓", json.loads(unicode_payload)["content"])
            self.assertIn("^1PA^3RAZ^4IT^2", json.loads(unicode_payload)["content"])
            with tempfile.TemporaryDirectory() as temp:
                events = Path(temp) / "events.jsonl"
                events.write_text(json.dumps({"kind": "kill", "actor": "A", "detail": "B"}) + "\n" +
                                  json.dumps({"kind": "chat", "actor": "A", "detail": "hi"})[:10],
                                  encoding="utf-8")
                tailer = discord.EventTailer(events, notifier)
                self.assertEqual(tailer.poll_once(), 1)
                with events.open("a", encoding="utf-8") as handle:
                    handle.write('chat", "actor": "A", "detail": "tail"}\n')
                    # Native integration already queued this line: companion must skip it.
                    handle.write(json.dumps({"kind": "kill", "actor": "Native", "detail": "Queued",
                                             "nativeDiscord": True}) + "\n")
                self.assertEqual(tailer.poll_once(), 1)
                self.assertTrue(notifier.wait_idle(3.0))
                deadline = time.time() + 3
                while (len(notifier.results()) < 2) and time.time() < deadline:
                    time.sleep(0.02)
                results = notifier.results()
                self.assertEqual(len(results), 2)
                self.assertTrue(results[0]["ok"] and results[0]["attempts"] == 2)
                self.assertTrue(results[1]["ok"])
                notifier.stop()
            self.assertEqual(len(received), 3)
            self.assertEqual(received[0][0], "/webhook")
            payload = json.loads(received[0][1])
            self.assertIn("content", payload)
            self.assertEqual(payload["allowed_mentions"], {"parse": []})
            self.assertEqual(received[0][2].get("Content-Type"), "application/json")
        finally:
            server.shutdown()
            server.server_close()

    def test_cli_once_drains_queued_delivery(self):
        received = []

        class Handler(http.server.BaseHTTPRequestHandler):
            def log_message(self, *args):
                pass

            def do_POST(self):
                length = int(self.headers.get("Content-Length", "0"))
                body = self.rfile.read(length).decode()
                received.append((self.path, json.loads(body)))
                if len(received) == 1:
                    self.send_response(429)
                    self.send_header("Retry-After", "0.05")
                else:
                    self.send_response(204)
                self.send_header("Content-Length", "0")
                self.end_headers()

        server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()
        try:
            port = server.server_address[1]
            with tempfile.TemporaryDirectory() as temp:
                events = Path(temp) / "parazit-events.jsonl"
                events.write_text(
                    json.dumps({"kind": "kill", "actor": "A", "detail": "B"}) + "\n" +
                    json.dumps({"kind": "join", "actor": "C", "detail": "Allies"}) + "\n" +
                    json.dumps({"kind": "kill", "actor": "Native", "detail": "Skipped",
                                "nativeDiscord": True}) + "\n",
                    encoding="utf-8")
                env = dict(os.environ)
                env.update({
                    "PYTHONPATH": str(ROOT),
                    "PARAZIT_DISCORD_WEBHOOK": f"http://127.0.0.1:{port}/webhook-secret-token",
                    "PARAZIT_DISCORD_RATE_LIMIT_MS": "10",
                    "PARAZIT_DISCORD_MAX_RETRIES": "2",
                })
                proc = subprocess.run(
                    [sys.executable, "-m", "services.parazit_services.discord",
                     "--events", str(events), "--once", "--poll", "0.1"],
                    cwd=str(ROOT), env=env, capture_output=True, text=True, timeout=20)
            self.assertEqual(proc.returncode, 0, proc.stderr)
            self.assertNotIn("webhook-secret-token", proc.stdout + proc.stderr)
            self.assertEqual(len(received), 3)
            contents = [payload.get("content") for _, payload in received]
            self.assertIn("**Kill** A -> B", contents)
            self.assertIn("**Player joined** C Allies", contents)
            self.assertFalse(any("Skipped" in str(content) for content in contents))
            self.assertTrue(all(payload.get("allowed_mentions") == {"parse": []}
                                for _, payload in received))
        finally:
            server.shutdown()
            server.server_close()


class FakeProcess:
    def __init__(self, exit_on_poll=None):
        self.exit_on_poll = exit_on_poll
        self.polls = 0
        self.terminated = False
        self.killed = False

    def poll(self):
        self.polls += 1
        if self.terminated or self.killed:
            return 0
        if self.exit_on_poll is not None and self.polls >= self.exit_on_poll:
            return 1
        return None

    def terminate(self):
        self.terminated = True

    def kill(self):
        self.killed = True

    def wait(self, timeout=None):
        return 0


class WatchdogTests(unittest.TestCase):
    def test_crash_restart_backoff_and_rate_limit(self):
        now = [100.0]
        spawned = []

        def factory(generation):
            process = FakeProcess(exit_on_poll=1)
            spawned.append(process)
            return process

        with tempfile.TemporaryDirectory() as temp:
            log = Path(temp) / "watchdog.jsonl"
            wd = watchdog.ServerWatchdog(factory, log_path=log, clock=lambda: now[0],
                                         sleep=lambda s: now.__setitem__(0, now[0] + s),
                                         backoff_base=1.0, backoff_max=10.0, max_restarts=2)
            self.assertEqual(wd.tick(), "started")
            self.assertEqual(wd.tick(), "scheduled")
            self.assertEqual(wd.tick(), "backoff")
            now[0] += 1.1
            self.assertEqual(wd.tick(), "restarted")
            self.assertEqual(wd.tick(), "scheduled")
            now[0] += 2.1
            self.assertEqual(wd.tick(), "restarted")
            self.assertEqual(wd.tick(), "rate_limited")
            now[0] += 5
            self.assertEqual(wd.tick(), "rate_limited")
            lines = [json.loads(line) for line in log.read_text(encoding="utf-8").splitlines()]
            events = [line["event"] for line in lines]
            self.assertIn("started", events)
            self.assertIn("restart_scheduled", events)
            self.assertIn("restarted", events)
            self.assertIn("rate_limited", events)
            self.assertEqual(len(spawned), 3)

    def test_health_check_and_rotation(self):
        now = [10.0]
        spawned = []
        healthy = [False]

        def factory(generation):
            process = FakeProcess(exit_on_poll=None)
            spawned.append(process)
            return process

        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            wd = watchdog.ServerWatchdog(factory, health_check=lambda: healthy[0],
                                         log_path=root / "watchdog.jsonl",
                                         clock=lambda: now[0],
                                         sleep=lambda s: now.__setitem__(0, now[0] + s),
                                         backoff_base=1.0, failure_threshold=2,
                                         health_interval=5.0, max_restarts=3)
            self.assertEqual(wd.tick(), "started")
            now[0] += 5
            self.assertEqual(wd.tick(), "running")
            now[0] += 5
            self.assertEqual(wd.tick(), "scheduled")
            self.assertTrue(spawned[0].terminated)
            healthy[0] = True
            now[0] += 2
            self.assertEqual(wd.tick(), "restarted")
            now[0] += 5
            self.assertEqual(wd.tick(), "running")
            self.assertEqual(wd.health_failures, 0)
            log = root / "big.log"
            log.write_bytes(b"x" * 100)
            self.assertTrue(watchdog.rotate_file(log, max_bytes=10, keep=2))
            self.assertTrue((root / "big.log.1").exists())
            self.assertFalse(log.exists())
            backups = root / "backups"
            backups.mkdir()
            for index in range(4):
                path = backups / f"backup-{index}.sqlite"
                path.write_text(str(index))
                os.utime(path, (index, index))
            removed = watchdog.rotate_backups(backups, keep=2)
            self.assertEqual(len(removed), 2)
            self.assertFalse((backups / "backup-0.sqlite").exists())


def create_test_db(path: Path):
    conn = sqlite3.connect(str(path))
    conn.executescript("""
    CREATE TABLE users(id INTEGER PRIMARY KEY, guid TEXT, name TEXT, level INTEGER DEFAULT 0,
                       lastSeen INTEGER, muted INTEGER DEFAULT 0, muteExpiry INTEGER DEFAULT 0, title TEXT);
    CREATE TABLE player_stats(user_id INTEGER PRIMARY KEY, kills INTEGER, deaths INTEGER,
                              headshots INTEGER, hits INTEGER, shots INTEGER, xp INTEGER,
                              play_ms INTEGER, wins INTEGER, losses INTEGER, objectives INTEGER);
    CREATE TABLE player_meta(user_id INTEGER PRIMARY KEY, prestige INTEGER, privacy_mask INTEGER);
    CREATE TABLE player_records(user_id INTEGER PRIMARY KEY, best_killstreak INTEGER,
                                best_match_kills INTEGER, best_match_kd_x100 INTEGER, assists INTEGER);
    CREATE TABLE player_achievements(user_id INTEGER, achievement_id TEXT, unlocked_at INTEGER);
    CREATE TABLE player_weapon_stats(user_id INTEGER, weapon TEXT, kills INTEGER, headshots INTEGER,
                                     hits INTEGER, shots INTEGER);
    CREATE TABLE match_history(id INTEGER PRIMARY KEY AUTOINCREMENT, user_id INTEGER, map TEXT,
                               winning_team INTEGER, player_team INTEGER, kills INTEGER, deaths INTEGER,
                               headshots INTEGER, xp INTEGER, objectives INTEGER, duration_ms INTEGER,
                               ended_at INTEGER);
    CREATE TABLE player_elo(user_id INTEGER PRIMARY KEY, elo INTEGER, matches INTEGER);
    CREATE TABLE bans(id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, guid TEXT NOT NULL, hwid TEXT,
                      ip TEXT, banned_by TEXT, ban_date TEXT, expires INTEGER, reason TEXT);
    CREATE TABLE admin_audit_log(id INTEGER PRIMARY KEY AUTOINCREMENT, actor TEXT, action TEXT,
                                 target TEXT, detail TEXT, created_at INTEGER);
    CREATE TABLE map_ratings(user_id INTEGER, map TEXT, rating INTEGER, updated_at INTEGER);
    CREATE TABLE clan_stats(clan TEXT PRIMARY KEY, wins INTEGER, losses INTEGER, kills INTEGER, deaths INTEGER);
    """)
    conn.execute("INSERT INTO users(id,guid,name,level,lastSeen) VALUES(1,'guid-1','[PRZ] <b>Tester</b>',2,1000)")
    conn.execute("INSERT INTO users(id,guid,name,level,lastSeen) VALUES(2,'guid-2','Other',0,900)")
    conn.execute("INSERT INTO player_stats VALUES(1,12,4,3,20,100,5000,60000,2,1,1)")
    conn.execute("INSERT INTO player_meta VALUES(1,1,0)")
    conn.execute("INSERT INTO player_records VALUES(1,6,12,300,4)")
    conn.execute("INSERT INTO player_achievements VALUES(1,'kills_bronze',100)")
    conn.execute("INSERT INTO player_weapon_stats VALUES(1,'MP40',6,2,20,100)")
    conn.execute("INSERT INTO match_history(user_id,map,winning_team,player_team,kills,deaths,headshots,xp,objectives,duration_ms,ended_at) "
                 "VALUES(1,'oasis',2,2,12,4,3,5000,1,60000,1000)")
    conn.execute("INSERT INTO player_elo VALUES(1,1040,3)")
    conn.execute("INSERT INTO bans(guid,name,banned_by,ban_date,expires,reason) "
                 "VALUES('guid-x','<script>alert(1)</script>','admin','2026-01-01',0,'<img src=x onerror=alert(1)>')")
    conn.commit()
    conn.close()


class FakeRcon:
    def __init__(self):
        self.commands = []

    def command(self, command):
        self.commands.append(command)
        if command == "parazit_perf":
            return "map=radar gametype=2 uptime=120s frames=2400 avg_game_fps=20.0\nclients=4 humans=1 bots=3 entities=50\nprocess_rss=42.00MB process_cpu=1.5%\nserver_fps=20 sv_maxclients=64"
        return "ok: " + command


class WebClient:
    def __init__(self, port, use_tls=False, context=None):
        self.port = port
        self.use_tls = use_tls
        self.context = context or ssl._create_unverified_context()
        self.cookies = {}

    def request(self, method, path, body=None, headers=None, content_type=None):
        if self.use_tls:
            connection = http.client.HTTPSConnection("127.0.0.1", self.port, timeout=5,
                                                     context=self.context)
        else:
            connection = http.client.HTTPConnection("127.0.0.1", self.port, timeout=5)
        headers = dict(headers or {})
        if self.cookies:
            headers["Cookie"] = "; ".join(f"{k}={v}" for k, v in self.cookies.items())
        if content_type:
            headers["Content-Type"] = content_type
        connection.request(method, path, body=body, headers=headers)
        response = connection.getresponse()
        text = response.read().decode("utf-8", "replace")
        for key, value in response.getheaders():
            if key.lower() == "set-cookie":
                pair = value.split(";", 1)[0]
                if "=" in pair:
                    name, val = pair.split("=", 1)
                    if val:
                        self.cookies[name] = val
                    else:
                        self.cookies.pop(name, None)
        status = response.status
        result_headers = dict(response.getheaders())
        connection.close()
        return status, result_headers, text

    def login(self, username, password):
        status, _, html = self.request("GET", "/login")
        assert status == 200
        import re
        match = re.search(r'name="csrf" value="([^"]+)"', html)
        assert match
        form = urllib.parse.urlencode({"username": username, "password": password, "csrf": match.group(1)})
        status, headers, text = self.request("POST", "/login", body=form,
                                             content_type="application/x-www-form-urlencoded")
        return status, headers, text

    def api(self, method, path, payload=None, csrf=None):
        headers = {}
        body = None
        if payload is not None:
            body = json.dumps(payload).encode()
            headers["Content-Type"] = "application/json"
        if csrf:
            headers["X-CSRF-Token"] = csrf
        status, response_headers, text = self.request(method, path, body=body, headers=headers)
        try:
            data = json.loads(text)
        except ValueError:
            data = text
        return status, response_headers, data


class WebAdminTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name)
        self.db_path = self.root / "parazit.db"
        create_test_db(self.db_path)
        self.cfg = self.root / "parazit.cfg"
        self.cfg.write_text(
            'set g_parazitSeasonDays "30"\n'
            'set g_parazitMapRating "1"\n'
            'set rconpassword "super-secret-rcon-password"\n'
            'set g_parazitDiscordWebhook "https://discord.com/api/webhooks/1/super-secret-webhook-token"\n',
            encoding="utf-8")
        users = {}
        for role in ("viewer", "moderator", "admin", "owner"):
            users[role] = {"role": role, **webadmin.hash_password(f"{role}-pass", iterations=1000)}
        self.config = webadmin.WebAdminConfig(
            db_path=self.db_path, backup_dir=self.root / "backups", cfg_path=self.cfg,
            rcon_host="127.0.0.1", rcon_port=27960, rcon_password="super-secret-rcon-password",
            users=users, audit_path=self.root / "audit.jsonl", backup_retention=3)
        self.fake_rcon = FakeRcon()
        self.server = webadmin.create_server(self.config, host="127.0.0.1", port=0,
                                             rcon_factory=lambda: self.fake_rcon)
        self.thread = threading.Thread(target=self.server.serve_forever, daemon=True)
        self.thread.start()
        self.port = self.server.server_address[1]

    def tearDown(self):
        self.server.shutdown()
        self.server.server_close()
        self.thread.join(timeout=2)
        self.temp.cleanup()

    def test_health_auth_csrf_and_session(self):
        client = WebClient(self.port)
        status, headers, text = client.request("GET", "/healthz")
        self.assertEqual(status, 200)
        self.assertEqual(json.loads(text)["status"], "ok")
        status, _, data = client.api("GET", "/api/players")
        self.assertEqual(status, 401)
        status, headers, text = client.login("viewer", "viewer-pass")
        self.assertIn(status, (200, 303))
        self.assertIn("parazit_admin_session", client.cookies)
        status, headers, data = client.api("GET", "/api/session")
        self.assertEqual(status, 200)
        self.assertEqual(data["role"], "viewer")
        csrf = data["csrf"]
        self.assertIn("X-Content-Type-Options", headers)
        # CSRF required on state-changing requests.
        status, _, data = client.api("POST", "/api/action", {"action": "backup"})
        self.assertEqual(status, 403)
        status, _, data = client.api("POST", "/api/action", {"action": "backup"}, csrf="wrong")
        self.assertEqual(status, 403)
        # Viewer cannot perform moderator actions.
        status, _, data = client.api("POST", "/api/action", {"action": "kick", "slot": 1}, csrf=csrf)
        self.assertEqual(status, 403)
        # Logout invalidates session.
        status, _, data = client.api("POST", "/api/logout", {}, csrf=csrf)
        self.assertEqual(status, 200)
        status, _, data = client.api("GET", "/api/session")
        self.assertEqual(status, 401)

    def test_bad_login_and_rate_limit(self):
        client = WebClient(self.port)
        status, _, text = client.login("viewer", "wrong")
        self.assertEqual(status, 401)
        self.assertNotIn("viewer-pass", text)
        messages = []
        for _ in range(12):
            status, _, text = client.login("viewer", "wrong")
            messages.append(text)
        self.assertTrue(any("Too many login attempts" in text for text in messages))

    def test_roles_actions_audit_and_rcon(self):
        client = WebClient(self.port)
        client.login("moderator", "moderator-pass")
        _, _, session = client.api("GET", "/api/session")
        csrf = session["csrf"]
        status, _, data = client.api("POST", "/api/action", {
            "action": "kick", "slot": 3, "reason": "test reason"}, csrf=csrf)
        self.assertEqual(status, 200)
        self.assertIn("parazit_web_kick 3 test reason", self.fake_rcon.commands)
        status, _, data = client.api("POST", "/api/action", {
            "action": "mute", "slot": 3, "minutes": 15, "reason": "spam"}, csrf=csrf)
        self.assertEqual(status, 200)
        self.assertIn("parazit_web_mute 3 15 spam", self.fake_rcon.commands)
        status, _, data = client.api("POST", "/api/action", {"action": "mute", "slot": 99}, csrf=csrf)
        self.assertEqual(status, 400)
        # Moderator cannot backup/ban.
        status, _, _ = client.api("POST", "/api/action", {"action": "backup"}, csrf=csrf)
        self.assertEqual(status, 403)
        status, _, _ = client.api("POST", "/api/action", {
            "action": "ban", "user_id": 1, "minutes": 5, "reason": "x"}, csrf=csrf)
        self.assertEqual(status, 403)
        # Audit log written for moderator action without secrets.
        audit = (self.root / "audit.jsonl").read_text(encoding="utf-8")
        self.assertIn('"action":"kick"', audit)
        self.assertIn("test reason", audit)
        self.assertNotIn("super-secret", audit)

    def test_admin_ban_unban_config_backup_restore_and_bot_count(self):
        client = WebClient(self.port)
        client.login("admin", "admin-pass")
        _, _, session = client.api("GET", "/api/session")
        csrf = session["csrf"]
        # Bot count comes from RCON parazit_perf and overview contains no secrets.
        status, _, overview = client.api("GET", "/api/overview")
        self.assertEqual(status, 200)
        self.assertEqual(overview["bot_count"], 3)
        self.assertNotIn("super-secret", json.dumps(overview))
        # Ban + unban.
        status, _, data = client.api("POST", "/api/action", {
            "action": "ban", "user_id": 1, "minutes": 30, "reason": "abuse"}, csrf=csrf)
        self.assertEqual(status, 200)
        ban_id = data["ban_id"]
        conn = sqlite3.connect(str(self.db_path))
        row = conn.execute("SELECT reason,expires FROM bans WHERE id=?", (ban_id,)).fetchone()
        conn.close()
        self.assertEqual(row[0], "abuse")
        self.assertGreater(row[1], int(time.time()))
        status, _, data = client.api("POST", "/api/action", {"action": "unban", "ban_id": ban_id}, csrf=csrf)
        self.assertEqual(status, 200)
        # Config set validation and safe public config redaction.
        status, _, cfg = client.api("GET", "/api/config")
        self.assertNotIn("rconpassword", cfg["settings"])
        self.assertNotIn("g_parazitDiscordWebhook", cfg["settings"])
        self.assertEqual(cfg["settings"]["g_parazitSeasonDays"], "30")
        status, _, _ = client.api("POST", "/api/action", {
            "action": "config_set", "name": "rconpassword", "value": "x"}, csrf=csrf)
        self.assertEqual(status, 400)
        status, _, _ = client.api("POST", "/api/action", {
            "action": "config_set", "name": "g_parazitSeasonDays", "value": "0"}, csrf=csrf)
        self.assertEqual(status, 400)
        status, _, _ = client.api("POST", "/api/action", {
            "action": "config_set", "name": "g_parazitSeasonDays", "value": "45"}, csrf=csrf)
        self.assertEqual(status, 200)
        self.assertIn('set g_parazitSeasonDays "45"', self.fake_rcon.commands)
        # SQLi / path traversal input validation.
        status, _, _ = client.api("GET", "/api/player?id=1%20OR%201=1")
        self.assertEqual(status, 400)
        status, _, _ = client.api("POST", "/api/action", {"action": "ban", "user_id": "' OR 1=1--"}, csrf=csrf)
        self.assertEqual(status, 400)
        status, _, _ = client.api("POST", "/api/action", {"action": "map", "map": "radar; quit"}, csrf=csrf)
        self.assertEqual(status, 400)
        # Backup, mutate, restore and verify.
        status, _, data = client.api("POST", "/api/action", {"action": "backup"}, csrf=csrf)
        self.assertEqual(status, 200)
        backup_name = data["backup"]
        self.assertTrue((self.root / "backups" / backup_name).is_file())
        status, _, _ = client.api("POST", "/api/action", {"action": "restore", "name": backup_name}, csrf=csrf)
        self.assertEqual(status, 403)  # admin is not owner
        conn = sqlite3.connect(str(self.db_path))
        conn.execute("INSERT INTO users(id,guid,name,level,lastSeen) VALUES(99,'guid-99','Temp',0,1)")
        conn.commit()
        conn.close()
        owner = WebClient(self.port)
        owner.login("owner", "owner-pass")
        _, _, owner_session = owner.api("GET", "/api/session")
        status, _, _ = owner.api("POST", "/api/action", {
            "action": "restore", "name": backup_name, "confirm": "RESTORE"}, csrf=owner_session["csrf"])
        self.assertEqual(status, 200)
        conn = sqlite3.connect(str(self.db_path))
        self.assertIsNone(conn.execute("SELECT id FROM users WHERE id=99").fetchone())
        self.assertIsNotNone(conn.execute("SELECT id FROM users WHERE id=1").fetchone())
        conn.close()
        status, _, _ = owner.api("POST", "/api/action", {
            "action": "restore", "name": "../parazit.db", "confirm": "RESTORE"}, csrf=owner_session["csrf"])
        self.assertEqual(status, 400)

    def test_https_tls_and_bounded_soak(self):
        openssl = shutil.which("openssl")
        if not openssl:
            for candidate in (r"C:\Program Files\Git\usr\bin\openssl.exe",
                              r"C:\Program Files\Git\mingw64\bin\openssl.exe"):
                if os.path.isfile(candidate):
                    openssl = candidate
                    break
        if not openssl:
            self.skipTest("openssl executable is not available for self-signed test certificate")
        cert = self.root / "test-cert.pem"
        key = self.root / "test-key.pem"
        result = subprocess.run(
            [openssl, "req", "-x509", "-newkey", "rsa:2048", "-nodes",
             "-keyout", str(key), "-out", str(cert), "-days", "1", "-subj", "/CN=127.0.0.1"],
            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=30)
        self.assertEqual(result.returncode, 0)
        tls_config = webadmin.WebAdminConfig(
            db_path=self.db_path, backup_dir=self.root / "backups-tls", cfg_path=self.cfg,
            rcon_host="127.0.0.1", rcon_port=27960, rcon_password="super-secret-rcon-password",
            users=self.config.users, audit_path=self.root / "audit-tls.jsonl",
            backup_retention=3, tls_cert=cert, tls_key=key)
        tls_server = webadmin.create_server(tls_config, host="127.0.0.1", port=0,
                                            rcon_factory=lambda: FakeRcon())
        tls_server.handle_error = lambda request, client_address: None
        tls_thread = threading.Thread(target=tls_server.serve_forever, daemon=True)
        tls_thread.start()
        try:
            self.assertTrue(tls_server.tls_enabled)
            tls_port = tls_server.server_address[1]
            client = WebClient(tls_port, use_tls=True)
            status, headers, _ = client.login("admin", "admin-pass")
            self.assertEqual(status, 303)
            self.assertIn("Secure", headers.get("Set-Cookie", ""))
            status, _, session = client.api("GET", "/api/session")
            self.assertEqual(status, 200)
            self.assertEqual(session["user"], "admin")
            status, _, overview = client.api("GET", "/api/overview")
            self.assertEqual(status, 200)
            self.assertNotIn("super-secret", json.dumps(overview))
            plain = http.client.HTTPConnection("127.0.0.1", tls_port, timeout=2)
            with self.assertRaises((OSError, http.client.HTTPException)):
                plain.request("GET", "/healthz")
                response = plain.getresponse()
                response.read()
            plain.close()
        finally:
            tls_server.shutdown()
            tls_server.server_close()
            tls_thread.join(timeout=2)
        invalid_config = webadmin.WebAdminConfig(
            db_path=self.db_path, backup_dir=self.root / "backups-bad", cfg_path=self.cfg,
            users=self.config.users, tls_cert=cert, tls_key=None)
        with self.assertRaises(ValueError):
            webadmin.create_server(invalid_config, host="127.0.0.1", port=0)
        missing_config = webadmin.WebAdminConfig(
            db_path=self.db_path, backup_dir=self.root / "backups-missing", cfg_path=self.cfg,
            users=self.config.users, tls_cert=self.root / "missing.pem", tls_key=key)
        with self.assertRaises(FileNotFoundError):
            webadmin.create_server(missing_config, host="127.0.0.1", port=0)

        def health_request(_):
            connection = http.client.HTTPConnection("127.0.0.1", self.port, timeout=5)
            try:
                connection.request("GET", "/healthz")
                response = connection.getresponse()
                response.read()
                return response.status
            finally:
                connection.close()

        with ThreadPoolExecutor(max_workers=8) as pool:
            statuses = list(pool.map(health_request, range(120)))
        self.assertTrue(all(status == 200 for status in statuses),
                        str({status: statuses.count(status) for status in set(statuses)}))
        client = WebClient(self.port)
        client.login("owner", "owner-pass")
        _, _, session = client.api("GET", "/api/session")
        for _ in range(25):
            status, _, overview = client.api("GET", "/api/overview")
            self.assertEqual(status, 200)
            self.assertEqual(overview["bot_count"], 3)

    def test_xss_escaping_and_player_data(self):
        client = WebClient(self.port)
        client.login("viewer", "viewer-pass")
        status, headers, data = client.api("GET", "/api/players")
        self.assertEqual(status, 200)
        self.assertEqual(headers.get("Content-Type"), "application/json; charset=utf-8")
        names = [p["name"] for p in data["players"]]
        self.assertIn("[PRZ] <b>Tester</b>", names)
        status, _, data = client.api("GET", "/api/player?id=1")
        self.assertEqual(status, 200)
        self.assertNotIn("guid", data["player"])
        self.assertEqual(data["player"]["stats"][0]["kills"], 12)
        self.assertEqual(data["player"]["elo"][0]["elo"], 1040)
        status, _, data = client.api("GET", "/api/bans")
        self.assertEqual(status, 200)
        self.assertIn("<img src=x onerror=alert(1)>", data["bans"][0]["reason"])
        self.assertIn("<script>alert(1)</script>", data["bans"][0]["name"])
        status, _, html = client.request("GET", "/")
        self.assertEqual(status, 200)
        self.assertIn("PARAZIT Live Web Admin", html)
        self.assertNotIn("super-secret", html)
        escaped = webadmin.render_dashboard('<script>alert(1)</script>', 'viewer', 'csrf"')
        self.assertNotIn("<script>alert(1)</script>", escaped)
        self.assertIn("&lt;script&gt;", escaped)
        login_html = webadmin.render_login('"><script>')
        self.assertNotIn("<script>", login_html)
        self.assertIn("&lt;script&gt;", login_html)


if __name__ == "__main__":
    unittest.main()
