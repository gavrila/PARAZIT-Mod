"""PARAZIT-Mod 3.7.0 Live Web Admin (stdlib HTTP server + RCON + SQLite).

Security model: local bind by default, server-side sessions, HttpOnly SameSite
cookies, per-session CSRF tokens, PBKDF2 password hashes, RBAC, per-IP rate
limiting, strict input validation, parameterized SQLite queries, HTML escaping,
security headers, private credential redaction, audited actions, and safe backup
and restore controls.
"""
from __future__ import annotations

import argparse
import collections
import hashlib
import hmac
import html
import json
import os
import re
import secrets
import shutil
import sqlite3
import ssl
import threading
import time
import urllib.parse
from http import cookies
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

from .config_validation import PRIVATE_KEYS, validate_cfg_text
from .rcon import RconClient, RconError

ROLE_LEVELS = {"viewer": 1, "moderator": 2, "admin": 3, "owner": 4}
SAFE_CVAR = re.compile(r"^(?:g_parazit[A-Za-z0-9_]+|g_[A-Za-z0-9_]+|sv_[A-Za-z0-9_]+|timelimit|fraglimit|map)$")
MAP_NAME = re.compile(r"^[A-Za-z0-9_-]{1,32}$")
BACKUP_NAME = re.compile(r"^backup-\d+\.sqlite$")
PBKDF2_ITERATIONS = 120000


def hash_password(password: str, salt: bytes | None = None, iterations: int = PBKDF2_ITERATIONS):
    if not isinstance(password, str) or not password:
        raise ValueError("password must not be empty")
    salt = salt if salt is not None else secrets.token_bytes(16)
    digest = hashlib.pbkdf2_hmac("sha256", password.encode("utf-8"), salt, int(iterations))
    return {"hash": digest.hex(), "salt": salt.hex(), "iterations": int(iterations)}


def verify_password(password: str, record: dict) -> bool:
    try:
        salt = bytes.fromhex(record["salt"])
        expected = bytes.fromhex(record["hash"])
        iterations = int(record.get("iterations", PBKDF2_ITERATIONS))
        actual = hashlib.pbkdf2_hmac("sha256", password.encode("utf-8"), salt, iterations)
        return hmac.compare_digest(actual, expected)
    except (KeyError, ValueError, TypeError):
        return False


def sanitize_text(value, limit: int = 160) -> str:
    text = "".join(ch for ch in str(value or "") if 32 <= ord(ch) < 127 and ch not in '"\\;')
    return text[:limit].strip()


class WebAdminConfig:
    def __init__(self, db_path: Path, backup_dir: Path, cfg_path: Path,
                 rcon_host: str = "127.0.0.1", rcon_port: int = 27960,
                 rcon_password: str = "", bind_host: str = "127.0.0.1",
                 bind_port: int = 8080, users: dict | None = None,
                 audit_path: Path | None = None, backup_retention: int = 10,
                 session_ttl: int = 1800, tls_cert: Path | None = None,
                 tls_key: Path | None = None, stats_file: Path | None = None,
                 stats_json_file: Path | None = None):
        self.db_path = Path(db_path)
        self.backup_dir = Path(backup_dir)
        self.cfg_path = Path(cfg_path)
        self.rcon_host = rcon_host
        self.rcon_port = int(rcon_port)
        self.rcon_password = rcon_password
        self.bind_host = bind_host
        self.bind_port = int(bind_port)
        self.users = users or {}
        self.audit_path = Path(audit_path) if audit_path else self.db_path.parent / "webadmin-audit.jsonl"
        self.backup_retention = max(1, min(int(backup_retention), 100))
        self.session_ttl = max(60, int(session_ttl))
        self.tls_cert = Path(tls_cert) if tls_cert else None
        self.tls_key = Path(tls_key) if tls_key else None
        self.stats_file = Path(stats_file) if stats_file else self.db_path.parent / "parazit-webstats.html"
        self.stats_json_file = Path(stats_json_file) if stats_json_file else self.db_path.parent / "parazit-webstats.json"

    @classmethod
    def from_env(cls, environ=None, base_dir: Path | None = None):
        env = os.environ if environ is None else environ
        base = Path(base_dir) if base_dir else Path(env.get("PARAZIT_MOD_DIR", "."))
        db_path = Path(env.get("PARAZIT_DB_PATH", base / "parazit.db"))
        backup_dir = Path(env.get("PARAZIT_BACKUP_DIR", base / "webadmin-backups"))
        cfg_path = Path(env.get("PARAZIT_CFG_PATH", base / "parazit.cfg"))
        users = {}
        raw_users = env.get("PARAZIT_WEBADMIN_USERS", "")
        if raw_users:
            try:
                parsed = json.loads(raw_users)
            except ValueError:
                parsed = {}
            if isinstance(parsed, dict):
                for username, entry in parsed.items():
                    if not isinstance(entry, dict) or not re.fullmatch(r"[A-Za-z0-9_.-]{1,32}", str(username)):
                        continue
                    role = str(entry.get("role", "viewer")).lower()
                    if role not in ROLE_LEVELS:
                        continue
                    if "password" in entry and entry["password"]:
                        record = hash_password(str(entry["password"]))
                    elif entry.get("hash") and entry.get("salt"):
                        record = {"hash": str(entry["hash"]), "salt": str(entry["salt"]),
                                  "iterations": int(entry.get("iterations", PBKDF2_ITERATIONS))}
                    else:
                        continue
                    users[str(username)] = {"role": role, **record}
        return cls(db_path=db_path, backup_dir=backup_dir, cfg_path=cfg_path,
                   rcon_host=env.get("PARAZIT_RCON_HOST", "127.0.0.1"),
                   rcon_port=int(env.get("PARAZIT_RCON_PORT", "27960") or 0),
                   rcon_password=env.get("PARAZIT_RCON_PASSWORD", ""),
                   bind_host=env.get("PARAZIT_WEBADMIN_HOST", "127.0.0.1"),
                   bind_port=int(env.get("PARAZIT_WEBADMIN_PORT", "8080") or 0),
                   users=users,
                   audit_path=Path(env.get("PARAZIT_WEBADMIN_AUDIT",
                                           base / "webadmin-audit.jsonl")),
                   backup_retention=int(env.get("PARAZIT_BACKUP_RETENTION", "10") or 10),
                   tls_cert=Path(env["PARAZIT_WEBADMIN_TLS_CERT"]) if env.get("PARAZIT_WEBADMIN_TLS_CERT") else None,
                   tls_key=Path(env["PARAZIT_WEBADMIN_TLS_KEY"]) if env.get("PARAZIT_WEBADMIN_TLS_KEY") else None,
                   stats_file=Path(env.get("PARAZIT_WEB_STATS_FILE", base / "parazit-webstats.html")),
                   stats_json_file=Path(env.get("PARAZIT_WEB_STATS_JSON", base / "parazit-webstats.json")))


class AdminStore:
    def __init__(self, config: WebAdminConfig):
        self.config = config
        self._lock = threading.Lock()

    def _ro(self):
        if not self.config.db_path.is_file():
            return None
        uri = "file:" + urllib.parse.quote(str(self.config.db_path.resolve())) + "?mode=ro"
        try:
            connection = sqlite3.connect(uri, uri=True, timeout=1.0)
            connection.row_factory = sqlite3.Row
            return connection
        except sqlite3.Error:
            return None

    def _rw(self):
        try:
            connection = sqlite3.connect(str(self.config.db_path), timeout=2.0)
            connection.row_factory = sqlite3.Row
            return connection
        except sqlite3.Error:
            return None

    def _query(self, sql, params=()):
        connection = self._ro()
        if connection is None:
            return []
        try:
            return [dict(row) for row in connection.execute(sql, params).fetchall()]
        except sqlite3.Error:
            return []
        finally:
            connection.close()

    def list_players(self, limit: int = 200):
        limit = max(1, min(int(limit), 500))
        return self._query(
            "SELECT u.id, u.name, u.level, u.lastSeen, u.muted, u.muteExpiry, "
            "COALESCE(s.kills,0) AS kills, COALESCE(s.deaths,0) AS deaths, "
            "COALESCE(s.headshots,0) AS headshots, COALESCE(s.xp,0) AS xp, "
            "COALESCE(e.elo,1000) AS elo, COALESCE(m.privacy_mask,0) AS privacy_mask "
            "FROM users u LEFT JOIN player_stats s ON s.user_id=u.id "
            "LEFT JOIN player_elo e ON e.user_id=u.id "
            "LEFT JOIN player_meta m ON m.user_id=u.id "
            "ORDER BY u.lastSeen DESC, u.id LIMIT ?", (limit,))

    def get_player(self, user_id: int):
        rows = self._query("SELECT id,name,level,lastSeen,muted,muteExpiry,title,guid FROM users WHERE id=?",
                           (int(user_id),))
        if not rows:
            return None
        player = rows[0]
        # Never expose the GUID or hardware id through the read API.
        player.pop("guid", None)
        player["stats"] = self._query(
            "SELECT kills,deaths,headshots,hits,shots,xp,play_ms,wins,losses,objectives "
            "FROM player_stats WHERE user_id=?", (int(user_id),))
        player["meta"] = self._query(
            "SELECT prestige,privacy_mask FROM player_meta WHERE user_id=?", (int(user_id),))
        player["records"] = self._query(
            "SELECT best_killstreak,best_match_kills,best_match_kd_x100,assists "
            "FROM player_records WHERE user_id=?", (int(user_id),))
        player["achievements"] = self._query(
            "SELECT achievement_id,unlocked_at FROM player_achievements WHERE user_id=? "
            "ORDER BY unlocked_at DESC", (int(user_id),))
        player["weapons"] = self._query(
            "SELECT weapon,kills,headshots,hits,shots FROM player_weapon_stats "
            "WHERE user_id=? ORDER BY kills DESC LIMIT 10", (int(user_id),))
        player["matches"] = self._query(
            "SELECT map,winning_team,player_team,kills,deaths,headshots,xp,objectives,ended_at "
            "FROM match_history WHERE user_id=? ORDER BY ended_at DESC LIMIT 10", (int(user_id),))
        player["elo"] = self._query("SELECT elo,matches FROM player_elo WHERE user_id=?", (int(user_id),))
        return player

    def get_history(self, limit: int = 100):
        limit = max(1, min(int(limit), 500))
        return self._query(
            "SELECT h.id, COALESCE(u.name,'') AS player, h.map, h.winning_team, h.player_team, "
            "h.kills, h.deaths, h.headshots, h.xp, h.objectives, h.duration_ms, h.ended_at "
            "FROM match_history h LEFT JOIN users u ON u.id=h.user_id "
            "ORDER BY h.ended_at DESC, h.id DESC LIMIT ?", (limit,))

    def get_bans(self, limit: int = 200):
        limit = max(1, min(int(limit), 500))
        return self._query(
            "SELECT id,name,guid,ip,banned_by,ban_date,expires,reason FROM bans "
            "ORDER BY id DESC LIMIT ?", (limit,))

    def get_audit(self, limit: int = 100):
        limit = max(1, min(int(limit), 500))
        return self._query(
            "SELECT id,actor,action,target,detail,created_at FROM admin_audit_log "
            "ORDER BY id DESC LIMIT ?", (limit,))

    def get_leaderboards(self):
        return {
            "elo": self._query(
                "SELECT COALESCE(u.name,'') AS name, e.elo, e.matches FROM player_elo e "
                "JOIN users u ON u.id=e.user_id ORDER BY e.elo DESC, e.matches DESC LIMIT 10"),
            "rated_maps": self._query(
                "SELECT map, ROUND(AVG(rating),2) AS average, COUNT(*) AS votes "
                "FROM map_ratings GROUP BY map ORDER BY average DESC, votes DESC, map LIMIT 10"),
            "clans": self._query(
                "SELECT clan,wins,losses,kills,deaths FROM clan_stats "
                "ORDER BY wins DESC, kills DESC LIMIT 10"),
        }

    def _backup_file(self, prefix: str, destination: Path):
        source = self._ro()
        if source is None:
            raise ValueError("database is unavailable")
        temp = destination.with_name(destination.name + ".partial")
        try:
            target = sqlite3.connect(str(temp))
            try:
                source.backup(target)
                row = target.execute("PRAGMA quick_check").fetchone()
                if not row or str(row[0]).lower() != "ok":
                    raise ValueError("backup verification failed")
            finally:
                target.close()
            os.replace(temp, destination)
        finally:
            source.close()
            if temp.exists():
                try:
                    temp.unlink()
                except OSError:
                    pass

    def _prune_backups(self):
        try:
            files = sorted([p for p in self.config.backup_dir.iterdir()
                            if p.is_file() and BACKUP_NAME.match(p.name)],
                           key=lambda p: (p.stat().st_mtime, p.name), reverse=True)
        except OSError:
            return
        for old in files[self.config.backup_retention:]:
            try:
                old.unlink()
            except OSError:
                pass

    def backup(self, reason: str = "manual") -> str:
        with self._lock:
            self.config.backup_dir.mkdir(parents=True, exist_ok=True)
            name = f"backup-{int(time.time() * 1000)}.sqlite"
            destination = self.config.backup_dir / name
            self._backup_file("backup", destination)
            self._prune_backups()
            return name

    def restore(self, name: str) -> str:
        with self._lock:
            if not BACKUP_NAME.match(str(name)):
                raise ValueError("invalid backup name")
            source = (self.config.backup_dir / name).resolve()
            if source.parent != self.config.backup_dir.resolve() or not source.is_file():
                raise ValueError("backup not found")
            check = sqlite3.connect("file:" + urllib.parse.quote(str(source)) + "?mode=ro", uri=True)
            try:
                row = check.execute("PRAGMA quick_check").fetchone()
                if not row or str(row[0]).lower() != "ok":
                    raise ValueError("backup failed integrity check")
            finally:
                check.close()
            self.config.backup_dir.mkdir(parents=True, exist_ok=True)
            safety_name = f"backup-{int(time.time() * 1000)}-pre-restore.sqlite"
            # Backup names are validated for automatic pruning/listing; the safety
            # copy uses a distinct name and is kept beside backups.
            self.config.backup_dir.joinpath(safety_name)
            if self.config.db_path.is_file():
                safety = self.config.backup_dir / safety_name
                self._backup_file("safety", safety)
            else:
                safety = None
            self.config.db_path.parent.mkdir(parents=True, exist_ok=True)
            temp = self.config.db_path.with_name(self.config.db_path.name + ".restore")
            shutil.copy2(source, temp)
            try:
                os.replace(temp, self.config.db_path)
                for suffix in ("-wal", "-shm"):
                    stale = self.config.db_path.with_name(self.config.db_path.name + suffix)
                    if stale.exists():
                        stale.unlink()
            except OSError:
                if temp.exists():
                    temp.unlink()
                if safety is not None and safety.is_file():
                    shutil.copy2(safety, self.config.db_path)
                raise
            return safety.name if safety is not None else ""

    def apply_ban(self, actor: str, guid: str, reason: str, minutes: int):
        connection = self._rw()
        if connection is None:
            raise ValueError("database is unavailable")
        try:
            guid = sanitize_text(guid, 64)
            if not guid:
                raise ValueError("guid is required")
            reason = sanitize_text(reason, 120) or "Banned by WebAdmin"
            minutes = max(0, min(int(minutes), 525600))
            expires = 0 if minutes == 0 else int(time.time()) + minutes * 60
            cursor = connection.execute(
                "INSERT INTO bans(guid,name,hwid,ip,banned_by,ban_date,expires,reason) "
                "VALUES(?,?,?,?,?,datetime('now'),?,?)",
                (guid, "", "", "", sanitize_text(actor, 32), expires, reason))
            connection.commit()
            return cursor.lastrowid
        finally:
            connection.close()

    def remove_ban(self, ban_id: int):
        connection = self._rw()
        if connection is None:
            raise ValueError("database is unavailable")
        try:
            cursor = connection.execute("DELETE FROM bans WHERE id=?", (int(ban_id),))
            connection.commit()
            return cursor.rowcount > 0
        finally:
            connection.close()


def host_metrics():
    metrics = {"uptime": int(time.time()), "cpu_percent": None, "rss_mb": None}
    try:
        load = os.getloadavg()[0]
        metrics["cpu_percent"] = round(min(100.0, load * 100.0 / max(1, os.cpu_count() or 1)), 2)
    except (AttributeError, OSError):
        pass
    if os.name == "nt":
        try:
            import ctypes
            class MEMORYSTATUSEX(ctypes.Structure):
                _fields_ = [("dwLength", ctypes.c_ulong), ("dwMemoryLoad", ctypes.c_ulong),
                            ("ullTotalPhys", ctypes.c_ulonglong), ("ullAvailPhys", ctypes.c_ulonglong),
                            ("ullTotalPageFile", ctypes.c_ulonglong), ("ullAvailPageFile", ctypes.c_ulonglong),
                            ("ullTotalVirtual", ctypes.c_ulonglong), ("ullAvailVirtual", ctypes.c_ulonglong),
                            ("ullAvailExtendedVirtual", ctypes.c_ulonglong)]
            status = MEMORYSTATUSEX()
            status.dwLength = ctypes.sizeof(status)
            if ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(status)):
                metrics["memory_load_percent"] = status.dwMemoryLoad
        except Exception:
            pass
    return metrics


class AdminApp:
    def __init__(self, config: WebAdminConfig, rcon_factory=None):
        self.config = config
        self.store = AdminStore(config)
        self.sessions = {}
        self.login_tokens = {}
        self.rate_buckets = collections.defaultdict(collections.deque)
        self.lock = threading.Lock()
        self.rcon_factory = rcon_factory or (lambda: RconClient(
            config.rcon_host, config.rcon_port, config.rcon_password, timeout=1.5))

    def rate_limit(self, key: str, limit: int, window: float = 60.0) -> bool:
        now = time.monotonic()
        with self.lock:
            bucket = self.rate_buckets[key]
            while bucket and now - bucket[0] > window:
                bucket.popleft()
            if len(bucket) >= limit:
                return False
            bucket.append(now)
            return True

    def create_login_token(self):
        token = secrets.token_urlsafe(24)
        with self.lock:
            self.login_tokens[token] = time.monotonic() + 300
            while len(self.login_tokens) > 512:
                self.login_tokens.pop(next(iter(self.login_tokens)))
        return token

    def consume_login_token(self, token: str) -> bool:
        with self.lock:
            expiry = self.login_tokens.pop(token, None)
            return expiry is not None and expiry >= time.monotonic()

    def login(self, username: str, password: str, remote: str):
        key = f"login:{remote}"
        if not self.rate_limit(key, 10, 60.0):
            return None, "Too many login attempts. Try again later."
        record = self.config.users.get(username)
        if not record or not verify_password(password, record):
            return None, "Invalid username or password."
        token = secrets.token_urlsafe(32)
        csrf = secrets.token_urlsafe(24)
        with self.lock:
            self.sessions[token] = {"user": username, "role": record["role"], "csrf": csrf,
                                    "expires": time.monotonic() + self.config.session_ttl}
        return token, None

    def session(self, token: str | None):
        if not token:
            return None
        with self.lock:
            session = self.sessions.get(token)
            if not session:
                return None
            if session["expires"] < time.monotonic():
                self.sessions.pop(token, None)
                return None
            session["expires"] = time.monotonic() + self.config.session_ttl
            return dict(session, token=token)

    def logout(self, token: str | None):
        if token:
            with self.lock:
                self.sessions.pop(token, None)

    def audit(self, actor: str, action: str, target: str, detail: str, remote: str):
        record = {"ts": time.time(), "actor": sanitize_text(actor, 32), "action": sanitize_text(action, 40),
                  "target": sanitize_text(target, 80), "detail": sanitize_text(detail, 200),
                  "remote": sanitize_text(remote, 64)}
        path = self.config.audit_path
        try:
            path.parent.mkdir(parents=True, exist_ok=True)
            with self.lock:
                with path.open("a", encoding="utf-8", newline="\n") as handle:
                    handle.write(json.dumps(record, separators=(",", ":"), sort_keys=True) + "\n")
        except OSError:
            pass

    def rcon(self, command: str) -> str:
        client = self.rcon_factory()
        return client.command(command)

    def public_config(self):
        try:
            text = self.config.cfg_path.read_text(encoding="utf-8-sig")
        except OSError:
            return {"settings": {}, "issues": [f"configuration file unavailable"]}
        issues = validate_cfg_text(text)
        settings = {}
        for raw in text.splitlines():
            line = raw.strip()
            if not line or line.startswith("//"):
                continue
            match = re.match(r'^seta?\s+([A-Za-z0-9_]+)\s+"([^"\r\n]*)"\s*$', raw, re.I)
            if not match:
                continue
            name, value = match.group(1), match.group(2)
            if name.lower() in PRIVATE_KEYS or not SAFE_CVAR.match(name):
                continue
            settings[name] = value
        return {"settings": settings, "issues": issues}

    def overview(self):
        payload = {"ok": True, "metrics": host_metrics()}
        try:
            perf = self.rcon("parazit_perf")
            payload["perf"] = sanitize_perf(perf)
            match = re.search(r"bots=(\d+)", perf)
            payload["bot_count"] = int(match.group(1)) if match else None
        except RconError:
            payload["perf"] = "RCON unavailable"
            payload["bot_count"] = None
        payload["counts"] = {
            "players": len(self.store.list_players(500)),
            "bans": len(self.store.get_bans(500)),
        }
        return payload

    def execute_action(self, session: dict, data: dict, remote: str):
        action = sanitize_text(data.get("action"), 32).lower()
        role = session["role"]
        level = ROLE_LEVELS.get(role, 0)
        actor = session["user"]
        required = {
            "kick": 2, "mute": 2, "unmute": 2, "say": 2, "team": 2,
            "ban": 3, "unban": 3, "map": 3, "restart": 3, "config_set": 3, "backup": 3,
            "restore": 4,
        }.get(action)
        if required is None:
            return 400, {"ok": False, "error": "unknown action"}
        if level < required:
            return 403, {"ok": False, "error": "insufficient role"}
        if not self.rate_limit(f"action:{actor}:{remote}", 60, 60.0):
            return 429, {"ok": False, "error": "rate limit exceeded"}
        try:
            if action in ("kick", "mute", "unmute", "team"):
                slot = parse_slot(data.get("slot"))
                if slot is None:
                    return 400, {"ok": False, "error": "valid target slot required"}
                if action == "kick":
                    reason = sanitize_text(data.get("reason"), 120) or "Kicked by WebAdmin"
                    reply = self.rcon(f"parazit_web_kick {slot} {reason}")
                    target = f"slot={slot}"
                elif action == "mute":
                    minutes = max(1, min(int(data.get("minutes", 10) or 10), 10080))
                    reason = sanitize_text(data.get("reason"), 120) or "Muted by WebAdmin"
                    reply = self.rcon(f"parazit_web_mute {slot} {minutes} {reason}")
                    target = f"slot={slot}"
                elif action == "unmute":
                    reply = self.rcon(f"parazit_web_unmute {slot}")
                    target = f"slot={slot}"
                else:
                    team = sanitize_text(data.get("team"), 16).lower()
                    if team not in ("axis", "allies", "spectator"):
                        return 400, {"ok": False, "error": "team must be axis, allies or spectator"}
                    reply = self.rcon(f"parazit_web_team {slot} {team}")
                    target = f"slot={slot}"
                self.audit(actor, action, target, str(data.get("reason", "")), remote)
                return 200, {"ok": True, "command": action, "target": target,
                             "reply": sanitize_text(reply, 400)}
            if action == "say":
                message = sanitize_text(data.get("message"), 160)
                if not message:
                    return 400, {"ok": False, "error": "message required"}
                reply = self.rcon(f"parazit_web_say {message}")
                self.audit(actor, action, "", message, remote)
                return 200, {"ok": True, "reply": sanitize_text(reply, 400)}
            if action == "ban":
                user_id = parse_positive_int(data.get("user_id"))
                if user_id is None:
                    return 400, {"ok": False, "error": "valid user_id required"}
                player = self.store.get_player(user_id)
                rows = self.store._query("SELECT guid FROM users WHERE id=?", (user_id,))
                if not player or not rows:
                    return 404, {"ok": False, "error": "player not found"}
                reason = sanitize_text(data.get("reason"), 120) or "Banned by WebAdmin"
                minutes = max(0, min(int(data.get("minutes", 0) or 0), 525600))
                ban_id = self.store.apply_ban(actor, rows[0]["guid"], reason, minutes)
                self.audit(actor, action, f"user={user_id}", f"ban_id={ban_id} reason={reason}", remote)
                return 200, {"ok": True, "ban_id": ban_id}
            if action == "unban":
                ban_id = parse_positive_int(data.get("ban_id"))
                if ban_id is None:
                    return 400, {"ok": False, "error": "valid ban_id required"}
                removed = self.store.remove_ban(ban_id)
                self.audit(actor, action, f"ban={ban_id}", "", remote)
                return 200 if removed else 404, {"ok": removed}
            if action == "map":
                map_name = str(data.get("map", ""))
                if not MAP_NAME.match(map_name):
                    return 400, {"ok": False, "error": "invalid map name"}
                reply = self.rcon(f"map {map_name}")
                self.audit(actor, action, map_name, "", remote)
                return 200, {"ok": True, "reply": sanitize_text(reply, 400)}
            if action == "restart":
                reply = self.rcon("map_restart 0")
                self.audit(actor, action, "map_restart", "", remote)
                return 200, {"ok": True, "reply": sanitize_text(reply, 400)}
            if action == "config_set":
                name = str(data.get("name", ""))
                value = str(data.get("value", ""))
                if not SAFE_CVAR.match(name) or name.lower() in PRIVATE_KEYS or any(
                        bad in name.lower() for bad in ("password", "secret", "token", "webhook", "apikey")):
                    return 400, {"ok": False, "error": "setting is not editable through Web Admin"}
                if len(value) > 120 or any(ord(c) < 32 or c in '";\\\n\r' for c in value):
                    return 400, {"ok": False, "error": "invalid setting value"}
                issues = validate_cfg_text(f'set {name} "{value}"')
                if issues:
                    return 400, {"ok": False, "error": issues[0]}
                reply = self.rcon(f'set {name} "{value}"')
                self.audit(actor, "config_set", name, value, remote)
                return 200, {"ok": True, "reply": sanitize_text(reply, 400)}
            if action == "backup":
                name = self.store.backup()
                self.audit(actor, action, name, "", remote)
                return 200, {"ok": True, "backup": name}
            if action == "restore":
                if data.get("confirm") != "RESTORE":
                    return 400, {"ok": False, "error": "restore confirmation required"}
                name = str(data.get("name", ""))
                safety = self.store.restore(name)
                self.audit(actor, action, name, f"safety={safety}", remote)
                return 200, {"ok": True, "restored": name, "safety_backup": safety}
        except RconError:
            return 502, {"ok": False, "error": "RCON request failed"}
        except (ValueError, OSError, sqlite3.Error):
            return 400, {"ok": False, "error": "action could not be completed"}
        return 400, {"ok": False, "error": "unhandled action"}


def parse_slot(value):
    try:
        slot = int(value)
    except (TypeError, ValueError):
        return None
    return slot if 0 <= slot < 64 else None


def parse_positive_int(value):
    try:
        number = int(value)
    except (TypeError, ValueError):
        return None
    return number if number > 0 else None


def sanitize_perf(text: str) -> str:
    keep = []
    for line in str(text).splitlines():
        line = sanitize_text(line, 200)
        if any(key in line for key in ("map=", "clients=", "process_rss=", "server_fps=")):
            keep.append(line)
    return "\n".join(keep) or "performance data unavailable"


def render_login(error: str = "", csrf: str = "") -> str:
    error_html = f'<p class="error">{html.escape(error)}</p>' if error else ""
    return ("<!doctype html><html lang=\"en\"><head><meta charset=\"utf-8\">"
            "<title>PARAZIT Web Admin Login</title><link rel=\"stylesheet\" href=\"/style.css\">"
            "</head><body><main class=\"login\"><h1>PARAZIT Live Web Admin</h1>"
            f"{error_html}<form method=\"post\" action=\"/login\">"
            f"<input type=\"hidden\" name=\"csrf\" value=\"{html.escape(csrf)}\">"
            "<label>Username <input name=\"username\" autocomplete=\"username\" maxlength=\"32\" required></label>"
            "<label>Password <input type=\"password\" name=\"password\" autocomplete=\"current-password\" required></label>"
            "<button type=\"submit\">Sign in</button></form></main></body></html>")


def render_dashboard(username: str, role: str, csrf: str) -> str:
    return ("<!doctype html><html lang=\"en\"><head><meta charset=\"utf-8\">"
            "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
            "<title>PARAZIT Live Web Admin</title><link rel=\"stylesheet\" href=\"/style.css\">"
            "</head><body><header><h1>PARAZIT Live Web Admin</h1>"
            f"<span id=\"who\">{html.escape(username)} ({html.escape(role)})</span>"
            f"<button id=\"logout\" data-csrf=\"{html.escape(csrf)}\">Log out</button></header>"
            "<main id=\"app\" data-csrf=\"" + html.escape(csrf) + "\">"
            "<section><h2>Server overview</h2><div id=\"overview\">Loading…</div>"
            "<canvas id=\"chart\" width=\"640\" height=\"120\"></canvas></section>"
            "<section><h2>Players</h2><input id=\"playerSearch\" placeholder=\"Search\">"
            "<div id=\"players\"></div></section>"
            "<section><h2>Live actions</h2><div id=\"actions\">"
            "<input id=\"actionSlot\" type=\"number\" min=\"0\" max=\"63\" placeholder=\"Slot\">"
            "<input id=\"actionReason\" maxlength=\"120\" placeholder=\"Reason / message\">"
            "<button data-action=\"kick\">Kick</button><button data-action=\"mute\">Mute</button>"
            "<button data-action=\"unmute\">Unmute</button><button data-action=\"say\">Say</button>"
            "<button data-action=\"backup\">Backup</button></div><pre id=\"actionResult\"></pre></section>"
            "<section><h2>Configuration</h2><pre id=\"config\"></pre></section>"
            "</main><script src=\"/app.js\"></script></body></html>")


APP_JS = r"""
(function () {
  const app = document.getElementById('app');
  if (!app) return;
  const csrf = app.dataset.csrf;
  const esc = (s) => String(s ?? '').replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
  async function api(path, options = {}) {
    options.headers = Object.assign({'Accept': 'application/json'}, options.headers || {});
    const response = await fetch(path, options);
    const data = await response.json().catch(() => ({}));
    if (!response.ok) throw new Error(data.error || ('HTTP ' + response.status));
    return data;
  }
  async function post(action, extra = {}) {
    const body = Object.assign({action}, extra);
    return api('/api/action', {method: 'POST', headers: {'Content-Type': 'application/json', 'X-CSRF-Token': csrf}, body: JSON.stringify(body)});
  }
  const overview = document.getElementById('overview');
  const chart = document.getElementById('chart');
  const samples = [];
  async function refresh() {
    try {
      const data = await api('/api/overview');
      const m = data.metrics || {};
      overview.innerHTML = '<div>Bot count: ' + esc(data.bot_count) + '</div><pre>' + esc(data.perf) + '</pre><div>RSS ' + esc(m.rss_mb) + ' MB · CPU ' + esc(m.cpu_percent) + '%</div>';
      samples.push(Number(data.bot_count || 0)); if (samples.length > 120) samples.shift();
      const ctx = chart.getContext('2d'); ctx.clearRect(0, 0, chart.width, chart.height);
      ctx.strokeStyle = '#5ad1ff'; ctx.beginPath();
      samples.forEach((v, i) => { const x = i * chart.width / Math.max(1, samples.length - 1); const y = chart.height - Math.min(chart.height - 4, v * 8); i ? ctx.lineTo(x, y) : ctx.moveTo(x, y); });
      ctx.stroke();
      const players = await api('/api/players');
      const q = (document.getElementById('playerSearch').value || '').toLowerCase();
      document.getElementById('players').innerHTML = '<table><tr><th>ID</th><th>Name</th><th>Kills</th><th>Deaths</th><th>ELO</th></tr>' +
        (players.players || []).filter(p => !q || String(p.name || '').toLowerCase().includes(q)).map(p =>
          '<tr><td>' + esc(p.id) + '</td><td>' + esc(p.name) + '</td><td>' + esc(p.kills) + '</td><td>' + esc(p.deaths) + '</td><td>' + esc(p.elo) + '</td></tr>').join('') + '</table>';
      const cfg = await api('/api/config');
      document.getElementById('config').textContent = JSON.stringify(cfg, null, 2);
    } catch (error) {
      overview.textContent = 'Error: ' + error.message;
    }
  }
  document.querySelectorAll('[data-action]').forEach(button => button.addEventListener('click', async () => {
    const action = button.dataset.action;
    const slot = Number(document.getElementById('actionSlot').value);
    const reason = document.getElementById('actionReason').value;
    const result = document.getElementById('actionResult');
    try {
      const data = await post(action, action === 'say' ? {message: reason} : {slot, reason});
      result.textContent = JSON.stringify(data, null, 2);
    } catch (error) { result.textContent = 'Error: ' + error.message; }
  }));
  const logout = document.getElementById('logout');
  if (logout) logout.addEventListener('click', async () => {
    await api('/api/logout', {method: 'POST', headers: {'X-CSRF-Token': csrf}}); location.href = '/login';
  });
  document.getElementById('playerSearch').addEventListener('input', refresh);
  refresh(); setInterval(refresh, 5000);
})();
"""

APP_CSS = """
body{font-family:system-ui,sans-serif;margin:0;background:#0c1116;color:#e6edf3}
header{display:flex;gap:1rem;align-items:center;padding:.75rem 1rem;background:#111a22;border-bottom:1px solid #223140}
header h1{font-size:1.1rem;margin:0;flex:1}
main{max-width:1100px;margin:0 auto;padding:1rem}
section{background:#111a22;border:1px solid #223140;border-radius:8px;padding:1rem;margin-bottom:1rem}
table{border-collapse:collapse;width:100%;font-size:.9rem}th,td{border-bottom:1px solid #223140;padding:.35rem;text-align:left}
button{background:#1f6feb;color:#fff;border:0;border-radius:6px;padding:.45rem .8rem;cursor:pointer}
input{background:#0c1116;color:#e6edf3;border:1px solid #2b3d4d;border-radius:6px;padding:.4rem;margin:.2rem}
pre{white-space:pre-wrap;background:#0c1116;padding:.6rem;border-radius:6px;overflow:auto}
.login{max-width:360px;margin:12vh auto}label{display:block;margin:.7rem 0}
.error{color:#ff7b72}
"""


class WebAdminHandler(BaseHTTPRequestHandler):
    server_version = "ParazitWebAdmin/4.0"
    protocol_version = "HTTP/1.1"

    @property
    def app(self) -> AdminApp:
        return self.server.app

    def log_message(self, fmt, *args):
        # Avoid printing cookies, query tokens or credentials.
        print(json.dumps({"service": "webadmin", "remote": self.client_address[0],
                          "message": fmt % args}), flush=True)

    def _headers(self, status: int, content_type: str, body: bytes, extra=None):
        self.send_response(status)
        self.send_header("Content-Type", content_type)
        self.send_header("Content-Length", str(len(body)))
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("X-Frame-Options", "DENY")
        self.send_header("Referrer-Policy", "no-referrer")
        extra_headers = dict(extra or {})
        if not any(key.lower() == "content-security-policy" for key in extra_headers):
            extra_headers["Content-Security-Policy"] = (
                "default-src 'self'; script-src 'self'; style-src 'self'; img-src 'self' data:; frame-ancestors 'none'")
        for key, value in extra_headers.items():
            self.send_header(key, value)
        self.end_headers()
        if self.command != "HEAD":
            self.wfile.write(body)

    def _json(self, status: int, payload, extra=None):
        body = json.dumps(payload, separators=(",", ":")).encode("utf-8")
        self._headers(status, "application/json; charset=utf-8", body, extra)

    def _html(self, status: int, text: str, extra=None):
        self._headers(status, "text/html; charset=utf-8", text.encode("utf-8"), extra)

    def _cookie(self, name: str):
        jar = cookies.SimpleCookie()
        try:
            jar.load(self.headers.get("Cookie", ""))
        except cookies.CookieError:
            return None
        return jar[name].value if name in jar else None

    def _session(self):
        token = self._cookie("parazit_admin_session")
        return self.app.session(token)

    def _client_ip(self):
        return self.client_address[0] if self.client_address else "unknown"

    def _read_body(self):
        try:
            length = int(self.headers.get("Content-Length", "0"))
        except ValueError:
            return None
        if length < 0 or length > 65536:
            return None
        return self.rfile.read(length) if length else b""

    def do_GET(self):
        parsed = urllib.parse.urlsplit(self.path)
        path = parsed.path
        query = urllib.parse.parse_qs(parsed.query)
        ip = self._client_ip()
        if not self.app.rate_limit(f"get:{ip}", 300, 60.0):
            self._json(429, {"ok": False, "error": "rate limit exceeded"})
            return
        if path == "/healthz":
            self._json(200, {"status": "ok"})
            return
        if path == "/stats":
            # Live Web Statistics 2.0: public, read-only snapshot escaped by the
            # game server (no session, no RCON, bounded size, no script allowed).
            try:
                stats_path = Path(self.app.config.stats_file)
                if not stats_path.is_file() or stats_path.stat().st_size > 2_000_000:
                    self._html(404, "<!doctype html><html><body><h1>Statistics unavailable</h1></body></html>")
                    return
                body = stats_path.read_bytes()
            except OSError:
                self._html(404, "<!doctype html><html><body><h1>Statistics unavailable</h1></body></html>")
                return
            self._headers(200, "text/html; charset=utf-8", body, {
                "Content-Security-Policy": "default-src 'none'; style-src 'unsafe-inline'; frame-ancestors 'none'",
                "Cache-Control": "no-store"})
            return
        if path == "/stats.json":
            # Live Web Statistics 2.0 JSON snapshot: public, read-only, escaped by
            # the game server, bounded size and strict no-script CSP.
            try:
                stats_path = Path(self.app.config.stats_json_file)
                if not stats_path.is_file() or stats_path.stat().st_size > 2_000_000:
                    self._json(404, {"ok": False, "error": "statistics unavailable"})
                    return
                body = stats_path.read_bytes()
                json.loads(body.decode("utf-8"))
            except (OSError, ValueError, UnicodeDecodeError):
                self._json(404, {"ok": False, "error": "statistics unavailable"})
                return
            self._headers(200, "application/json; charset=utf-8", body, {
                "Content-Security-Policy": "default-src 'none'; frame-ancestors 'none'",
                "Cache-Control": "no-store"})
            return
        if path in ("/login", "/"):
            if path == "/":
                session = self._session()
                if not session:
                    self.send_response(303)
                    self.send_header("Location", "/login")
                    self.send_header("Content-Length", "0")
                    self.end_headers()
                    return
                self._html(200, render_dashboard(session["user"], session["role"], session["csrf"]))
                return
            csrf = self.app.create_login_token()
            self._html(200, render_login("", csrf),
                       {"Set-Cookie": f"parazit_login_csrf={csrf}; HttpOnly; SameSite=Strict; Path=/login"})
            return
        if path == "/style.css":
            self._headers(200, "text/css; charset=utf-8", APP_CSS.encode("utf-8"))
            return
        if path == "/app.js":
            self._headers(200, "application/javascript; charset=utf-8", APP_JS.encode("utf-8"))
            return
        if path == "/api/session":
            session = self._session()
            if not session:
                self._json(401, {"ok": False, "error": "authentication required"})
                return
            self._json(200, {"ok": True, "user": session["user"], "role": session["role"],
                             "csrf": session["csrf"]})
            return
        if path.startswith("/api/"):
            session = self._session()
            if not session:
                self._json(401, {"ok": False, "error": "authentication required"})
                return
            level = ROLE_LEVELS.get(session["role"], 0)
            if path == "/api/overview":
                self._json(200, self.app.overview())
                return
            if path == "/api/players":
                self._json(200, {"ok": True, "players": self.app.store.list_players(200)})
                return
            if path == "/api/player":
                try:
                    user_id = int((query.get("id") or [""])[0])
                except ValueError:
                    user_id = 0
                if user_id <= 0:
                    self._json(400, {"ok": False, "error": "valid id required"})
                    return
                player = self.app.store.get_player(user_id)
                if not player:
                    self._json(404, {"ok": False, "error": "player not found"})
                    return
                self._json(200, {"ok": True, "player": player})
                return
            if path == "/api/history":
                try:
                    limit = max(1, min(int((query.get("limit") or ["100"])[0]), 500))
                except ValueError:
                    limit = 100
                self._json(200, {"ok": True, "history": self.app.store.get_history(limit)})
                return
            if path == "/api/bans":
                self._json(200, {"ok": True, "bans": self.app.store.get_bans(200)})
                return
            if path == "/api/audit":
                if level < 2:
                    self._json(403, {"ok": False, "error": "insufficient role"})
                    return
                self._json(200, {"ok": True, "audit": self.app.store.get_audit(100)})
                return
            if path == "/api/leaderboards":
                self._json(200, {"ok": True, **self.app.store.get_leaderboards()})
                return
            if path == "/api/config":
                self._json(200, {"ok": True, **self.app.public_config()})
                return
            if path == "/api/metrics":
                self._json(200, {"ok": True, "metrics": host_metrics(),
                                 "overview": self.app.overview()})
                return
            self._json(404, {"ok": False, "error": "not found"})
            return
        self._json(404, {"ok": False, "error": "not found"})

    def do_HEAD(self):
        self.do_GET()

    def do_POST(self):
        parsed = urllib.parse.urlsplit(self.path)
        path = parsed.path
        ip = self._client_ip()
        if not self.app.rate_limit(f"post:{ip}", 120, 60.0):
            self._json(429, {"ok": False, "error": "rate limit exceeded"})
            return
        body = self._read_body()
        if body is None:
            self._json(413, {"ok": False, "error": "request body too large"})
            return
        if path == "/login":
            form = urllib.parse.parse_qs(body.decode("utf-8", "replace"))
            username = (form.get("username") or [""])[0][:32]
            password = (form.get("password") or [""])[0]
            csrf = (form.get("csrf") or [""])[0]
            cookie = self._cookie("parazit_login_csrf")
            if not cookie or not hmac.compare_digest(cookie, csrf) or not self.app.consume_login_token(csrf):
                self._html(403, render_login("Invalid or expired login form. Reload and try again."))
                return
            token, error = self.app.login(username, password, ip)
            if error:
                new_csrf = self.app.create_login_token()
                status = 429 if error.startswith("Too many") else 401
                self._html(status, render_login(error, new_csrf),
                           {"Set-Cookie": f"parazit_login_csrf={new_csrf}; HttpOnly; SameSite=Strict; Path=/login"})
                return
            self.send_response(303)
            self.send_header("Location", "/")
            secure = "; Secure" if getattr(self.server, "tls_enabled", False) else ""
            self.send_header("Set-Cookie",
                             f"parazit_admin_session={token}; HttpOnly; SameSite=Strict; Path=/{secure}")
            self.send_header("Content-Length", "0")
            self.end_headers()
            return
        session = self._session()
        if not session:
            self._json(401, {"ok": False, "error": "authentication required"})
            return
        csrf = self.headers.get("X-CSRF-Token", "")
        if not csrf or not hmac.compare_digest(csrf, session["csrf"]):
            self._json(403, {"ok": False, "error": "invalid CSRF token"})
            return
        if path == "/api/logout":
            self.app.logout(session["token"])
            secure = "; Secure" if getattr(self.server, "tls_enabled", False) else ""
            self._json(200, {"ok": True},
                       {"Set-Cookie": f"parazit_admin_session=; HttpOnly; SameSite=Strict; Path=/; Max-Age=0{secure}"})
            return
        if path in ("/api/action", "/api/config/set", "/api/backup", "/api/restore"):
            try:
                data = json.loads(body.decode("utf-8") or "{}")
            except ValueError:
                self._json(400, {"ok": False, "error": "invalid JSON"})
                return
            if not isinstance(data, dict):
                self._json(400, {"ok": False, "error": "invalid request"})
                return
            if path == "/api/config/set":
                data = dict(data, action="config_set")
            elif path == "/api/backup":
                data = dict(data, action="backup")
            elif path == "/api/restore":
                data = dict(data, action="restore")
            status, payload = self.app.execute_action(session, data, ip)
            self._json(status, payload)
            return
        self._json(404, {"ok": False, "error": "not found"})


class WebAdminServer(ThreadingHTTPServer):
    daemon_threads = True
    allow_reuse_address = True

    def __init__(self, address, app: AdminApp):
        super().__init__(address, WebAdminHandler)
        self.app = app
        self.tls_enabled = False


def create_server(config: WebAdminConfig, host: str | None = None, port: int | None = None,
                  rcon_factory=None):
    if (config.tls_cert is None) != (config.tls_key is None):
        raise ValueError("TLS requires both PARAZIT_WEBADMIN_TLS_CERT and PARAZIT_WEBADMIN_TLS_KEY")
    app = AdminApp(config, rcon_factory=rcon_factory)
    server = WebAdminServer((host if host is not None else config.bind_host,
                             port if port is not None else config.bind_port), app)
    if config.tls_cert is not None:
        try:
            if not config.tls_cert.is_file() or not config.tls_key.is_file():
                raise FileNotFoundError("TLS certificate or key file is missing")
            context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
            if hasattr(ssl, "TLSVersion"):
                context.minimum_version = ssl.TLSVersion.TLSv1_2
            context.load_cert_chain(str(config.tls_cert), str(config.tls_key))
            server.socket = context.wrap_socket(server.socket, server_side=True)
            server.tls_enabled = True
        except Exception:
            server.server_close()
            raise
    return server


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check-config", action="store_true",
                        help="Validate parazit.cfg and exit without starting HTTP")
    parser.add_argument("--port", type=int)
    parser.add_argument("--host")
    parser.add_argument("--tls-cert", help="PEM certificate chain for HTTPS")
    parser.add_argument("--tls-key", help="PEM private key for HTTPS")
    args = parser.parse_args(argv)
    config = WebAdminConfig.from_env()
    if args.tls_cert or args.tls_key:
        config.tls_cert = Path(args.tls_cert) if args.tls_cert else None
        config.tls_key = Path(args.tls_key) if args.tls_key else None
    if args.check_config:
        issues = validate_cfg_text(config.cfg_path.read_text(encoding="utf-8-sig")) \
            if config.cfg_path.is_file() else ["configuration file unavailable"]
        print(json.dumps({"ok": not issues, "issues": issues}))
        return 0 if not issues else 1
    server = create_server(config, host=args.host, port=args.port)
    print(json.dumps({"service": "webadmin", "scheme": "https" if server.tls_enabled else "http",
                      "listen": server.server_address[:2],
                      "users": len(config.users)}), flush=True)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
