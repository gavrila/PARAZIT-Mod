#!/usr/bin/env python3
"""Microbenchmark the Profile 2.0 SQLite access patterns.

Run: python build-tools/benchmark_sqlite.py --output PARAZIT-3.4.0-Development-Reports/performance/sqlite_benchmark.json
This measures the database layer only, not full game frame time.
"""
import argparse
import json
from pathlib import Path
import sqlite3
import statistics
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]
SCHEMA = """
CREATE TABLE users (id INTEGER PRIMARY KEY, guid TEXT UNIQUE NOT NULL, name TEXT);
CREATE TABLE player_stats (user_id INTEGER PRIMARY KEY, kills INTEGER NOT NULL, deaths INTEGER NOT NULL,
 headshots INTEGER NOT NULL, hits INTEGER NOT NULL, shots INTEGER NOT NULL, xp INTEGER NOT NULL,
 play_ms INTEGER NOT NULL, wins INTEGER NOT NULL, losses INTEGER NOT NULL, objectives INTEGER NOT NULL);
CREATE TABLE player_progress (player INTEGER PRIMARY KEY, kills INTEGER NOT NULL, day INTEGER NOT NULL,
 daily INTEGER NOT NULL, week INTEGER NOT NULL, weekly INTEGER NOT NULL);
CREATE TABLE player_meta (user_id INTEGER PRIMARY KEY, prestige INTEGER NOT NULL DEFAULT 0,
 privacy_mask INTEGER NOT NULL DEFAULT 0, updated_at INTEGER NOT NULL DEFAULT 0);
CREATE TABLE player_records (user_id INTEGER PRIMARY KEY, best_killstreak INTEGER NOT NULL DEFAULT 0,
 best_match_kills INTEGER NOT NULL DEFAULT 0, best_match_kd_x100 INTEGER NOT NULL DEFAULT 0,
 assists INTEGER NOT NULL DEFAULT 0, updated_at INTEGER NOT NULL DEFAULT 0);
CREATE TABLE player_weapon_stats (user_id INTEGER NOT NULL, weapon TEXT NOT NULL,
 kills INTEGER NOT NULL DEFAULT 0, headshots INTEGER NOT NULL DEFAULT 0,
 hits INTEGER NOT NULL DEFAULT 0, shots INTEGER NOT NULL DEFAULT 0, PRIMARY KEY(user_id, weapon));
CREATE TABLE match_history (id INTEGER PRIMARY KEY AUTOINCREMENT, user_id INTEGER NOT NULL,
 map TEXT NOT NULL, winning_team INTEGER NOT NULL, player_team INTEGER NOT NULL,
 kills INTEGER NOT NULL DEFAULT 0, deaths INTEGER NOT NULL DEFAULT 0, headshots INTEGER NOT NULL DEFAULT 0,
 xp INTEGER NOT NULL DEFAULT 0, objectives INTEGER NOT NULL DEFAULT 0,
 duration_ms INTEGER NOT NULL DEFAULT 0, ended_at INTEGER NOT NULL);
CREATE TABLE player_achievements (user_id INTEGER NOT NULL, achievement_id TEXT NOT NULL,
 unlocked_at INTEGER NOT NULL, PRIMARY KEY(user_id, achievement_id));
"""
INDEXES = """
CREATE INDEX idx_player_stats_leaders ON player_stats(kills DESC, deaths ASC, user_id);
CREATE INDEX idx_player_stats_xp ON player_stats(xp DESC, user_id);
CREATE INDEX idx_match_history_user ON match_history(user_id, ended_at DESC);
CREATE INDEX idx_match_history_ended ON match_history(ended_at);
CREATE INDEX idx_weapon_stats_kills ON player_weapon_stats(weapon, kills DESC);
CREATE INDEX idx_player_achievements_user ON player_achievements(user_id);
"""

LEADER_QUERY = (
    "SELECT COALESCE(users.name,''),player_stats.kills,COALESCE(p.kills,0) FROM player_stats "
    "JOIN users ON users.id=player_stats.user_id LEFT JOIN player_progress p ON p.player=users.id "
    "LEFT JOIN player_meta meta ON meta.user_id=users.id "
    "WHERE player_stats.kills>0 AND (COALESCE(meta.privacy_mask,0) & 1)=0 "
    "ORDER BY player_stats.kills DESC,player_stats.deaths,users.id LIMIT 10"
)


def seed(db, users=5000, matches=20000):
    db.executescript(SCHEMA)
    db.executemany("INSERT INTO users VALUES(?,?,?)", ((i, f"{i:040d}", f"Player{i}") for i in range(1, users + 1)))
    db.executemany(
        "INSERT INTO player_stats VALUES(?,?,?,?,?,?,?,?,?,?,?)",
        ((i, (i * 7919) % 5000, (i * 104729) % 900, i % 200, (i * 31) % 5000,
          (i * 37) % 9000, i * 17, i * 1234, i % 40, i % 35, i % 15) for i in range(1, users + 1)))
    db.executemany(
        "INSERT INTO player_progress VALUES(?,?,?,?,?,?)",
        ((i, i % 1000, 20700, i % 20, 2960, i % 60) for i in range(1, users + 1)))
    db.executemany(
        "INSERT INTO player_meta VALUES(?,?,?,?)",
        ((i, 0, 1 if i % 97 == 0 else 0, 1766000000) for i in range(1, users + 1)))
    db.executemany(
        "INSERT INTO match_history(user_id,map,winning_team,player_team,kills,deaths,headshots,xp,objectives,duration_ms,ended_at) "
        "VALUES(?,?,?,?,?,?,?,?,?,?,?)",
        ((1 + (m % users), "oasis", 2, 1 + (m % 2), m % 25, m % 18, m % 7, m % 9000, m % 4,
          900000, 1765000000 + m) for m in range(matches)))
    db.executemany(
        "INSERT INTO player_weapon_stats VALUES(?,?,?,?,?,?)",
        ((i, w, (i + len(w)) % 300, i % 80, i % 400, i % 1200)
         for i in range(1, users + 1)
         for w in ("MP40", "THOMPSON", "STEN", "K43", "GARAND", "PANZERFAUST")))


def time_ms(fn, iterations):
    samples = []
    for _ in range(iterations):
        start = time.perf_counter()
        fn()
        samples.append((time.perf_counter() - start) * 1000.0)
    return {"median_ms": round(statistics.median(samples), 4),
            "min_ms": round(min(samples), 4), "iterations": iterations}


def benchmark(with_indexes):
    with tempfile.TemporaryDirectory() as directory:
        db = sqlite3.connect(str(Path(directory) / "bench.sqlite"))
        seed(db)
        if with_indexes:
            db.executescript(INDEXES)
        db.commit()
        plan = db.execute("EXPLAIN QUERY PLAN " + LEADER_QUERY).fetchall()
        result = {
            "leaderboard_top10": time_ms(lambda: db.execute(LEADER_QUERY).fetchall(), 60),
            "match_history_last5": time_ms(
                lambda: db.execute(
                    "SELECT id,map,winning_team,player_team,kills,deaths,headshots,xp,objectives,duration_ms,ended_at "
                    "FROM match_history WHERE user_id=? ORDER BY ended_at DESC, id DESC LIMIT 5", (42,)).fetchall(), 100),
            "weapon_stats_top5": time_ms(
                lambda: db.execute(
                    "SELECT weapon,kills,headshots,hits,shots FROM player_weapon_stats WHERE user_id=? "
                    "ORDER BY kills DESC,headshots DESC,weapon ASC LIMIT 5", (42,)).fetchall(), 100),
            "query_plan": [row[3] for row in plan],
        }
        db.close()
        return result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--output")
    args = parser.parse_args()
    report = {
        "scope": "SQLite Profile 2.0 queries, 5000 users, 20000 match rows, 30000 weapon rows; median of repeated runs",
        "without_new_indexes": benchmark(False),
        "with_new_indexes": benchmark(True),
        "generated_by": "build-tools/benchmark_sqlite.py",
    }
    before = report["without_new_indexes"]["leaderboard_top10"]["median_ms"]
    after = report["with_new_indexes"]["leaderboard_top10"]["median_ms"]
    report["leaderboard_speedup_x"] = round(before / after, 2) if after > 0 else None
    text = json.dumps(report, indent=2) + "\n"
    if args.output:
        target = Path(args.output)
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(text, encoding="utf-8")
    print(text)


if __name__ == "__main__":
    main()
