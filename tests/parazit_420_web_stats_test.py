"""Live Web Statistics 2.0 public read-only endpoint validation."""
from __future__ import annotations

import json
import sys
import tempfile
import threading
import unittest
import urllib.error
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "services"))
from parazit_services import webadmin  # noqa: E402


class WebStats20Test(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        base = Path(self.tmp.name)
        (base / "parazit.cfg").write_text('set g_parazitWebStatsAdvanced "1"\n', encoding="utf-8")
        self.html = base / "parazit-webstats.html"
        self.js = base / "parazit-webstats.json"
        self.html.write_text(
            "<!doctype html><html><head><meta http-equiv=\"refresh\" content=\"15\">"
            "<title>PARAZIT-Mod 4.2.0 Live Statistics</title></head><body>"
            "<h2>Live server statistics / radar / 2 connected</h2><table>"
            "<tr><th>Player</th></tr><tr><td>&lt;script&gt;x&lt;/script&gt;</td></tr></table></body></html>",
            encoding="utf-8")
        self.js.write_text(json.dumps({
            "version": "4.2.0", "map": "radar", "state": "live", "clients": 2,
            "players": [{"slot": 0, "name": "A", "kills": 1}], "leaders": [], "history": [],
        }), encoding="utf-8")
        self.config = webadmin.WebAdminConfig(
            db_path=base / "parazit.db", backup_dir=base / "backups",
            cfg_path=base / "parazit.cfg", bind_host="127.0.0.1", bind_port=0,
            stats_file=self.html, stats_json_file=self.js)
        self.server = webadmin.create_server(self.config, host="127.0.0.1", port=0)
        self.port = self.server.server_address[1]
        self.thread = threading.Thread(target=self.server.serve_forever, daemon=True)
        self.thread.start()

    def tearDown(self):
        self.server.shutdown()
        self.server.server_close()
        self.thread.join(timeout=3)
        self.tmp.cleanup()

    def _get(self, path):
        return urllib.request.urlopen(f"http://127.0.0.1:{self.port}{path}", timeout=5)

    def test_public_stats_html_and_json_without_auth(self):
        with self._get("/stats") as response:
            body = response.read().decode("utf-8")
            self.assertEqual(response.status, 200)
            self.assertIn("text/html", response.headers["Content-Type"])
            self.assertIn("PARAZIT-Mod 4.2.0 Live Statistics", body)
            self.assertIn("&lt;script&gt;x&lt;/script&gt;", body)
            self.assertNotIn("<script>x</script>", body)
            self.assertEqual(response.headers.get("Cache-Control"), "no-store")
            self.assertIn("style-src 'unsafe-inline'", response.headers.get("Content-Security-Policy", ""))
        with self._get("/stats.json") as response:
            data = json.loads(response.read().decode("utf-8"))
            self.assertEqual(response.status, 200)
            self.assertIn("application/json", response.headers["Content-Type"])
            self.assertEqual(data["version"], "4.2.0")
            self.assertEqual(data["map"], "radar")
            self.assertEqual(data["clients"], 2)
            self.assertIn("default-src 'none'", response.headers.get("Content-Security-Policy", ""))

    def test_missing_or_invalid_snapshot_fails_closed(self):
        self.js.write_text("not-json", encoding="utf-8")
        with self.assertRaises(urllib.error.HTTPError) as caught:
            self._get("/stats.json")
        self.assertEqual(caught.exception.code, 404)
        self.html.unlink()
        with self.assertRaises(urllib.error.HTTPError) as caught:
            self._get("/stats")
        self.assertEqual(caught.exception.code, 404)


if __name__ == "__main__":
    unittest.main()
