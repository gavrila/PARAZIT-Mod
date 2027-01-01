# SPDX-License-Identifier: GPL-3.0-or-later
import contextlib
import importlib.util
import io
import tempfile
import unittest
import zipfile
from pathlib import Path

spec = importlib.util.spec_from_file_location("validate_campaigns", Path(__file__).resolve().parents[1] / "build-tools/validate_campaigns.py")
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)


class CampaignInventoryTest(unittest.TestCase):
    def test_inventory(self):
        with tempfile.TemporaryDirectory() as work:
            root = Path(work)
            campaign = root / "rotation.pk3"
            with zipfile.ZipFile(campaign, "w") as archive:
                archive.writestr("scripts/a.campaign", '// note\n{ shortname "a" type "wolfmp" maps "one;two" mapTC 1 2 }')
            with zipfile.ZipFile(root / "maps.pk3", "w") as archive:
                archive.writestr("maps/one.bsp", b"fixture")
                archive.writestr("maps/TWO.bsp", b"fixture")
            with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()) as err:
                self.assertFalse(module.check(campaign, [root]))
                self.assertIn("case mismatch", err.getvalue())
            (root / "maps").mkdir()
            (root / "maps/two.bsp").write_bytes(b"fixture")
            with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
                self.assertTrue(module.check(campaign, [root]))
            (root / "maps/two.bsp").unlink()
            (root / "maps.pk3").unlink()
            with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()) as err:
                self.assertFalse(module.check(campaign, [root]))
                self.assertIn("missing maps/one.bsp", err.getvalue())

    def test_invalid_definitions(self):
        for maps in ["../bad", "one;;two", "a;b;c;d;e;f;g;h;i;j;k"]:
            with self.assertRaises(ValueError):
                list(module.definitions('{ shortname "a" type "wolfmp" maps "' + maps + '" }'))


if __name__ == "__main__":
    unittest.main()
