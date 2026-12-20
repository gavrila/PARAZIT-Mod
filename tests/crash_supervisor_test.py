"""Offline service contract and generic SQLite crash fixture; no service start."""
from pathlib import Path
import configparser
import shutil
import sqlite3
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
unit = root / "pkg/linux/parazit-server@.service"
config = configparser.ConfigParser(interpolation=None)
config.read(unit)
assert config["Unit"]["StartLimitIntervalSec"] == "300"
assert config["Unit"]["StartLimitBurst"] == "5"
assert config["Service"]["Restart"] == "on-failure"
assert config["Service"]["RestartSec"] == "15s"
assert config["Service"]["KillMode"] == "control-group"
assert config["Service"]["User"] != "root"
assert "+set fs_homepath /home/etserver/%i" in config["Service"]["ExecStart"]

with tempfile.TemporaryDirectory() as temp:
    temp = Path(temp)
    # Verify an equivalent unit without assuming a real installed ET engine.
    verified = temp / "parazit-server@.service"
    source = unit.read_text()
    source = "\n".join(
        "ExecStart=/bin/true" if line.startswith("ExecStart=") else line
        for line in source.splitlines()
    ) + "\n"
    verified.write_text(source)
    # Unit syntax needs systemd; the SQLite fixture below is portable.
    if shutil.which("systemd-analyze"):
        subprocess.run(["systemd-analyze", "verify", str(verified)], check=True)
    else:
        print("systemd-analyze unavailable; unit syntax verification skipped.")
    db = temp / "fixture.sqlite"
    with sqlite3.connect(db) as connection:
        connection.execute("CREATE TABLE profiles(id TEXT PRIMARY KEY, score INTEGER)")
        connection.executemany("INSERT INTO profiles VALUES(?, ?)", [("a", 10), ("b", 20)])
    connection.close()
    child = (
        "import os, sqlite3, sys;"
        "c=sqlite3.connect(sys.argv[1]);"
        "c.execute('BEGIN IMMEDIATE');"
        "c.execute(\"UPDATE profiles SET score=999 WHERE id='a'\");"
        "os._exit(17)"
    )
    result = subprocess.run([sys.executable, "-c", child, str(db)])
    assert result.returncode == 17
    with sqlite3.connect(db) as connection:
        assert connection.execute("PRAGMA integrity_check").fetchone() == ("ok",)
        assert connection.execute("SELECT * FROM profiles ORDER BY id").fetchall() == [("a", 10), ("b", 20)]
    connection.close()
print("Supervisor syntax and isolated SQLite rollback fixture passed.")
