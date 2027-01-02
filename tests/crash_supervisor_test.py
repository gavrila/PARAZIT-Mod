"""Offline service contract and generic SQLite crash fixture; no service start."""
from pathlib import Path
import configparser
import sqlite3
import subprocess
import sys
import unittest
import tempfile

root = Path(__file__).resolve().parents[1]
unit = root / "pkg/linux/parazit-server@.service"
class CrashSupervisorTest(unittest.TestCase):
    def test_unit_contract(self):
        config = configparser.ConfigParser(interpolation=None)
        config.read(unit)
        assert config["Unit"]["StartLimitIntervalSec"] == "300"
        assert config["Unit"]["StartLimitBurst"] == "5"
        assert config["Service"]["Restart"] == "on-failure"
        assert config["Service"]["RestartSec"] == "15s"
        assert config["Service"]["KillMode"] == "control-group"
        assert config["Service"]["User"] != "root"
        assert "+set fs_homepath /home/etserver/%i" in config["Service"]["ExecStart"]

    @unittest.skipUnless(sys.platform.startswith("linux"), "systemd unit verification requires Linux")
    def test_systemd_unit_syntax(self):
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
            subprocess.run(["systemd-analyze", "verify", str(verified)], check=True)

    def test_sqlite_crash_rollback(self):
        with tempfile.TemporaryDirectory() as temp:
            temp = Path(temp)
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


if __name__ == "__main__":
    unittest.main()
