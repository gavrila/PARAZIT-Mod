# SPDX-License-Identifier: GPL-3.0-or-later
# PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
import hashlib
import importlib
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "build-tools"))
from distribution_licenses import stage_notices, NOTICES, ROOT
from check_license_compliance import check, check_package_manifest


class LicensingTests(unittest.TestCase):
    def test_policy(self):
        check()

    def test_local_notices_are_complete_and_not_certified(self):
        with tempfile.TemporaryDirectory() as d:
            paths = stage_notices(d)
            for name, path in NOTICES.items():
                self.assertEqual(paths[name].read_bytes(), (ROOT / path).read_bytes())
            self.assertIn("LOCAL DEVELOPMENT PACKAGE", paths["SOURCE-CODE.txt"].read_text())

    def test_release_manifest_checks_missing_and_corrupt_assets(self):
        with tempfile.TemporaryDirectory() as d:
            folder = Path(d)
            asset = folder / "sample.zip"
            asset.write_bytes(b"fixture")
            manifest = folder / "SHA256SUMS.txt"
            line = hashlib.sha256(b"fixture").hexdigest() + "  sample.zip\n"
            manifest.write_text(line)
            self.assertEqual(check_package_manifest(folder, {"sample.zip"}), {"sample.zip"})
            with self.assertRaises(SystemExit):
                check_package_manifest(folder, {"missing.zip"})
            asset.write_bytes(b"changed")
            with self.assertRaises(SystemExit):
                check_package_manifest(folder, {"sample.zip"})
            asset.write_bytes(b"fixture")
            (folder / "extra.pk3").write_bytes(b"unexpected")
            with self.assertRaises(SystemExit):
                check_package_manifest(folder, {"sample.zip"})

    def test_official_package_refuses_missing_source_archive(self):
        with tempfile.TemporaryDirectory() as d:
            with self.assertRaises(ValueError):
                stage_notices(d, official=True)


if __name__ == "__main__":
    unittest.main()
