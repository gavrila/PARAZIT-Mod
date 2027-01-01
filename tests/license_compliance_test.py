# SPDX-License-Identifier: GPL-3.0-or-later
# PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
import importlib
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "build-tools"))
from distribution_licenses import stage_notices, NOTICES, ROOT
from check_license_compliance import check


class LicensingTests(unittest.TestCase):
    def test_policy(self):
        check()

    def test_local_notices_are_complete_and_not_certified(self):
        with tempfile.TemporaryDirectory() as d:
            paths = stage_notices(d)
            for name, path in NOTICES.items():
                self.assertEqual(paths[name].read_bytes(), (ROOT / path).read_bytes())
            self.assertIn("LOCAL DEVELOPMENT PACKAGE", paths["SOURCE-CODE.txt"].read_text())

    def test_official_package_refuses_missing_source_archive(self):
        with tempfile.TemporaryDirectory() as d:
            with self.assertRaises(ValueError):
                stage_notices(d, official=True)


if __name__ == "__main__":
    unittest.main()
