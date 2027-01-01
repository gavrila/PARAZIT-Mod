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
CREATE TABLE player_cosmetics (player INTEGER PRIMARY KEY, avatar INTEGER NOT NULL, title TEXT NOT NULL);
CREATE TABLE progression_pairs (player INTEGER NOT NULL, victim INTEGER NOT NULL, day INTEGER NOT NULL,
 kills INTEGER NOT NULL, last_kill INTEGER NOT NULL, PRIMARY KEY(player, victim));
"""
INDEXES = """
CREATE INDEX idx_player_stats_leaders ON player_stats(kills DESC, deaths ASC, user_id);
CREATE INDEX idx_player_stats_xp ON player_stats(xp DESC, user_id);
CREATE INDEX idx_match_history_user_latest ON match_history(user_id, ended_at DESC, id DESC);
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


TOTALS_SQL = (
    "INSERT INTO player_stats SELECT id,?,?,?,?,?,?,?,?,?,? FROM users WHERE id=? "
    "ON CONFLICT(user_id) DO UPDATE SET kills=kills+excluded.kills,deaths=deaths+excluded.deaths,"
    "headshots=headshots+excluded.headshots,hits=hits+excluded.hits,shots=shots+excluded.shots,"
    "xp=xp+excluded.xp,play_ms=play_ms+excluded.play_ms,wins=wins+excluded.wins,"
    "losses=losses+excluded.losses,objectives=objectives+excluded.objectives"
)
MATCH_SQL = (
    "INSERT INTO match_history(user_id,map,winning_team,player_team,kills,deaths,"
    "headshots,xp,objectives,duration_ms,ended_at) VALUES(?,?,?,?,?,?,?,?,?,?,?)"
)
RECORDS_SQL = (
    "INSERT INTO player_records(user_id,best_killstreak,best_match_kills,best_match_kd_x100,updated_at) "
    "VALUES(?,?,?,?,?) ON CONFLICT(user_id) DO UPDATE SET "
    "best_killstreak=max(best_killstreak,excluded.best_killstreak),"
    "best_match_kills=max(best_match_kills,excluded.best_match_kills),"
    "best_match_kd_x100=max(best_match_kd_x100,excluded.best_match_kd_x100),"
    "updated_at=excluded.updated_at"
)
PRUNE_SQL = (
    "DELETE FROM match_history WHERE id IN "
    "(SELECT id FROM match_history WHERE user_id=? ORDER BY ended_at DESC, id DESC LIMIT -1 OFFSET ?)"
)
PAIR_SQL = (
    "INSERT INTO progression_pairs VALUES(?,?,?,1,?) "
    "ON CONFLICT(player,victim) DO UPDATE SET day=excluded.day,"
    "kills=CASE WHEN day=excluded.day THEN kills+1 ELSE 1 END,last_kill=excluded.last_kill "
    "WHERE excluded.day>=day AND excluded.last_kill>=last_kill+? "
    "AND (excluded.day>day OR kills<?)"
)
PROGRESS_SQL = (
    "INSERT INTO player_progress VALUES(?,1,?,1,?,1) ON CONFLICT(player) DO UPDATE SET "
    "kills=kills+1, daily=CASE WHEN day=excluded.day THEN daily+1 WHEN day<excluded.day THEN 1 ELSE daily END,"
    "day=max(day,excluded.day), weekly=CASE WHEN week=excluded.week THEN weekly+1 "
    "WHEN week<excluded.week THEN 1 ELSE weekly END,week=max(week,excluded.week)"
)
COSMETICS_SQL = (
    "INSERT INTO player_cosmetics VALUES(?,?,?) ON CONFLICT(player) "
    "DO UPDATE SET avatar=excluded.avatar,title=excluded.title"
)
META_SQL = (
    "INSERT INTO player_meta(user_id,prestige,privacy_mask,updated_at) VALUES(?,0,?,?) "
    "ON CONFLICT(user_id) DO UPDATE SET privacy_mask=excluded.privacy_mask,updated_at=excluded.updated_at"
)


def write_totals(db, start_user, count, transactional):
    if transactional:
        db.execute("BEGIN IMMEDIATE")
    for user in range(start_user, start_user + count):
        db.execute(TOTALS_SQL, (1, 0, 0, 0, 0, 10, 1000, 0, 0, 0, user))
    if transactional:
        db.execute("COMMIT")


def write_match(db, user, ended_at, history_limit=200, transactional=True):
    if transactional:
        db.execute("BEGIN IMMEDIATE")
    db.execute(MATCH_SQL, (user, "oasis", 2, 1, 12, 5, 2, 1200, 1, 900000, ended_at))
    db.execute(RECORDS_SQL, (user, 4, 12, 240, ended_at))
    db.execute(PRUNE_SQL, (user, history_limit))
    if transactional:
        db.execute("COMMIT")


def write_progress_kill(db, user, victim, now, transactional=True):
    if transactional:
        db.execute("BEGIN IMMEDIATE")
    day = now // 86400
    week = (day + 3) // 7
    db.execute(PAIR_SQL, (user, victim, day, now, 60, 3))
    if db.execute("SELECT changes()").fetchone()[0] == 1:
        db.execute(PROGRESS_SQL, (user, day, week))
    if transactional:
        db.execute("COMMIT")


def write_profile(db, user, avatar, title, privacy, now, transactional=True):
    if transactional:
        db.execute("BEGIN IMMEDIATE")
    db.execute(COSMETICS_SQL, (user, avatar, title))
    db.execute(META_SQL, (user, privacy, now))
    if transactional:
        db.execute("COMMIT")


def benchmark_writes():
    results = {}
    # Autocommit uses production defaults (rollback journal, synchronous=FULL)
    # and few iterations because every statement flushes to disk on Windows.
    for label, transactional, iterations in (
        ("with_new_indexes_and_transactions", True, (20, 40, 40, 40)),
        ("autocommit_baseline_without_transactions", False, (2, 6, 6, 6)),
    ):
        with tempfile.TemporaryDirectory() as directory:
            db = sqlite3.connect(str(Path(directory) / "writes.sqlite"))
            db.execute("PRAGMA synchronous=FULL")
            seed(db)
            db.executescript(INDEXES)
            db.commit()
            db.isolation_level = None
            counters = {"match": 0, "victim": 1000}
            db.execute("BEGIN IMMEDIATE")
            db.execute("DELETE FROM match_history WHERE user_id IN (42, 43)")
            db.execute("COMMIT")

            def do_totals():
                write_totals(db, 1, 64, transactional)

            def do_match():
                counters["match"] += 1
                write_match(db, 42 + counters["match"] % 2, 1766000000 + counters["match"], 200, transactional)

            def do_progress():
                counters["victim"] += 1
                write_progress_kill(db, 7, counters["victim"], 1766000000 + counters["victim"] * 86400, transactional)

            def do_profile():
                counters["match"] += 1
                write_profile(db, 5, counters["match"] % 16, "title", 1, 1766000000 + counters["match"], transactional)

            results[label] = {
                "save_player_totals_batch_64": time_ms(do_totals, iterations[0]),
                "record_match_with_history_prune": time_ms(do_match, iterations[1]),
                "record_progress_kill": time_ms(do_progress, iterations[2]),
                "set_player_profile": time_ms(do_profile, iterations[3]),
            }
            db.close()
    return results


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
    writes = benchmark_writes()
    report = {
        "scope": "SQLite Profile 2.0 queries and write transactions, 5000 users, 20000 match rows, "
                 "30000 weapon rows; median of repeated runs",
        "without_new_indexes": benchmark(False),
        "with_new_indexes": benchmark(True),
        "write_path": writes,
        "generated_by": "build-tools/benchmark_sqlite.py",
    }
    before = report["without_new_indexes"]["leaderboard_top10"]["median_ms"]
    after = report["with_new_indexes"]["leaderboard_top10"]["median_ms"]
    report["leaderboard_speedup_x"] = round(before / after, 2) if after > 0 else None
    tx = writes["with_new_indexes_and_transactions"]
    auto = writes["autocommit_baseline_without_transactions"]
    report["write_transaction_speedup_x"] = {
        name: round(auto[name]["median_ms"] / tx[name]["median_ms"], 2) if tx[name]["median_ms"] > 0 else None
        for name in tx
    }
    text = json.dumps(report, indent=2) + "\n"
    if args.output:
        target = Path(args.output)
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(text, encoding="utf-8")
    print(text)


if __name__ == "__main__":
    main()
