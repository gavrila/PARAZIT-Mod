"""Regression cases for the first-person throwing-knife media set.

The PARAZIT knife throw (ARMING + THROW 0-9 animations) needs a hand model
and weapon.cfg whose frame ranges cover frames 16-24. Shipping those files
at the stock-shared paths (models/multiplayer/knife/...) lets unrelated
media packs that also ship those paths (e.g. z_parazit_media.b4.pk3, whose
knife weapon.cfg uses a different animation table and a 50-frame hand)
silently override them, leaving the first-person arm detached after a throw.
The throw set therefore lives under a PARAZIT-private path.
"""

import struct
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PAK = ROOT / "pak"
PRIVATE_PREFIX = "models/multiplayer/knife_parazit/"


def md3_header(data):
    if data[:4] != b"IDP3":
        raise AssertionError("not an MD3 file")
    (_ver, _name, _flags, frames, tags, surfaces, _skins,
     _ofs_frames, ofs_tags, ofs_surfaces, _eof) = struct.unpack_from("<i64s9i", data, 4)
    return frames, tags, surfaces, ofs_tags, ofs_surfaces


def md3_tag_names_and_origins(data, frames, tags, ofs_tags):
    result = []
    for index in range(frames * tags):
        off = ofs_tags + index * 112
        name = data[off:off + 64].split(b"\0")[0].decode()
        origin = struct.unpack_from("<3f", data, off + 64)
        result.append((name, origin))
    return result


class KnifeWeaponMediaTest(unittest.TestCase):
    def test_weapon_references_private_throw_media(self):
        weap = (PAK / "weapons/knife.weap").read_text(encoding="utf-8")
        self.assertIn(f'weaponConfig\t\t"{PRIVATE_PREFIX}weapon.cfg"', weap)
        self.assertIn(f'handsModel\t\t\t"{PRIVATE_PREFIX}v_knife_hand.md3"', weap)
        # First-person knife and skins remain the shared stock paths.
        self.assertIn('model\t\t"models/multiplayer/knife/v_knife.md3"', weap)
        self.assertIn('model\t"models/multiplayer/knife/v_knife_barrel.md3"', weap)
        self.assertIn('"models/multiplayer/knife/knife_axis.skin"', weap)
        self.assertIn('"models/multiplayer/knife/knife_allied.skin"', weap)

    def test_no_override_prone_shared_paths_ship(self):
        self.assertFalse((PAK / "models/multiplayer/knife/v_knife_hand.md3").exists())
        self.assertFalse((PAK / "models/multiplayer/knife/weapon.cfg").exists())
        self.assertTrue((PAK / PRIVATE_PREFIX / "v_knife_hand.md3").exists())
        self.assertTrue((PAK / PRIVATE_PREFIX / "weapon.cfg").exists())

    def test_hand_model_covers_throw_frames_with_tags(self):
        data = (PAK / PRIVATE_PREFIX / "v_knife_hand.md3").read_bytes()
        frames, tags, surfaces, ofs_tags, ofs_surfaces = md3_header(data)
        # ARMING starts at 16 and THROW uses 19-24, so 25 frames minimum.
        self.assertGreaterEqual(frames, 25)
        # Hands models are tag-only by design in ET (the arm mesh lives in
        # v_knife.md3); surfaces must still be a sane value.
        self.assertEqual(surfaces, 0)
        entries = md3_tag_names_and_origins(data, frames, tags, ofs_tags)
        self.assertEqual(len(entries), frames * tags)
        self.assertEqual((ofs_surfaces - ofs_tags) % 112, 0)
        self.assertEqual((ofs_surfaces - ofs_tags) // 112, frames * tags)
        for frame in (0, 16, 19, 24):
            names = [name for name, _ in entries[frame * tags:(frame + 1) * tags]]
            self.assertIn("tag_weapon", names)
            self.assertIn("tag_barrel", names)
        idle_origin = entries[0][1]
        throw_origin = entries[19 * tags][1]
        self.assertNotEqual(idle_origin, throw_origin)

    def test_weapon_cfg_rows_cover_arming_and_throws(self):
        rows = []
        for line in (PAK / PRIVATE_PREFIX / "weapon.cfg").read_text(encoding="utf-8").splitlines():
            parts = line.split("//")[0].split()
            if len(parts) == 7 and all(p.lstrip("-").isdigit() for p in parts):
                rows.append([int(p) for p in parts])
        # Enum order: ... ALTSWITCHFROM(10), ALTSWITCHTO(11), DROP2(12),
        # ARMING(13), THROW 0-9 (14-23).
        self.assertGreaterEqual(len(rows), 24)
        self.assertEqual(rows[13][:2], [16, 3])
        for row in rows[14:24]:
            self.assertEqual(row[:2], [19, 6])


if __name__ == "__main__":
    unittest.main()
