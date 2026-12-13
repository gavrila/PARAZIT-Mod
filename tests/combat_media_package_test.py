"""Regression cases for required combat assets in a release PK3."""

from pathlib import Path
import sys
import tempfile
import unittest
import zipfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "build-tools"))
from check_generated_combat_media import ASSETS
from package_ci import verify_combat_media


class CombatMediaPackageTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        paths = [asset for group in ASSETS.values() for asset in group]
        paths.append("pak/scripts/parazit_charges.shader")
        cls.payloads = {path.removeprefix("pak/"): (ROOT / path).read_bytes() for path in paths}

    def verify_payloads(self, payloads):
        with tempfile.TemporaryDirectory() as directory:
            target = Path(directory) / "combat.pk3"
            with zipfile.ZipFile(target, "w") as archive:
                for path, data in payloads.items():
                    archive.writestr(path, data)
            verify_combat_media(target)

    def test_accepts_complete_pk3(self):
        self.verify_payloads(self.payloads)

    def test_rejects_missing_shader(self):
        payloads = {p: d for p, d in self.payloads.items() if not p.endswith(".shader")}
        with self.assertRaisesRegex(ValueError, "missing combat media"):
            self.verify_payloads(payloads)

    def test_rejects_missing_carbine_model(self):
        payloads = dict(self.payloads)
        del payloads["models/parazit/arsenal/m1_carbine.md3"]
        with self.assertRaisesRegex(ValueError, "missing combat media models/parazit/arsenal/m1_carbine"):
            self.verify_payloads(payloads)

    def test_rejects_changed_sound(self):
        payloads = dict(self.payloads)
        payloads["sound/parazit/alarm_trap.wav"] = b"changed"
        with self.assertRaisesRegex(ValueError, "unexpected bytes"):
            self.verify_payloads(payloads)


if __name__ == "__main__":
    unittest.main()
