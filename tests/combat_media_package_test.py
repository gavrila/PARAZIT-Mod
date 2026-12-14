"""Regression cases for required combat assets in a release PK3."""

import io
from pathlib import Path
import re
import struct
import sys
import tempfile
import unittest
import wave
import zipfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "build-tools"))
from check_generated_combat_media import ASSETS, IMPORTED_ASSETS
from package_ci import verify_combat_media


class CombatMediaPackageTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        paths = [asset for group in ASSETS.values() for asset in group]
        paths.extend(IMPORTED_ASSETS)
        paths.append("pak/scripts/parazit_charges.shader")
        cls.payloads = {path.removeprefix("pak/"): (ROOT / path).read_bytes() for path in paths}

    def verify_payloads(self, payloads):
        with tempfile.TemporaryDirectory() as directory:
            target = Path(directory) / "combat.pk3"
            with zipfile.ZipFile(target, "w") as archive:
                for path, data in payloads.items():
                    archive.writestr(path, data)
            verify_combat_media(target)

    def test_arsenal_registry_has_complete_media(self):
        registry = (ROOT / "src/bgame/parazit_arsenal.h").read_text()
        stems = re.findall(r'\{ArsenalWeapon::\w+, TEAM_\w+, PC_\w+, ArsenalFamily::\w+, "[^"]+", "([^"]+)"\}', registry)
        self.assertEqual(stems, ["bar", "bazooka_m1", "stg44", "mp34"])
        self.assertEqual(len(set(stems)), len(stems))
        for stem in stems:
            if stem != "bazooka_m1":
                with self.subTest(weapon=stem):
                    script = self.payloads[f"weapons/{stem}.weap"].decode("ascii")
                    references = re.findall(r'"((?:models|sound)/parazit/arsenal/[^"]+)"', script)
                    self.assertGreater(len(references), 9)
                    for reference in references:
                        self.assertTrue(reference in self.payloads, reference)
                    self.assertTrue(f"models/parazit/arsenal/{stem}_card.tga" in self.payloads)
                continue
            with self.subTest(weapon=stem):
                base = f"models/parazit/arsenal/{stem}"
                script = self.payloads[f"weapons/{stem}.weap"].decode("ascii")
                for suffix in (".md3", "_view.md3", "_hands.md3", "_icon.tga", "_anim.cfg"):
                    self.assertIn(f"{base}{suffix}", self.payloads)
                    self.assertIn(f"{base}{suffix}", script)
                self.assertNotRegex(script, r'v_m1_garand_barrel[35][.]md3')
                card = self.payloads[f"{base}_card.tga"]
                self.assertEqual(struct.unpack_from("<HHBB", card, 12), (256, 64, 32, 40))
                colors = {tuple(card[i:i + 3]) for i in range(18, len(card), 4) if card[i + 3]}
                self.assertGreater(len(colors), 4)
                self.assertNotIn((255, 255, 255), colors)
                for reference in re.findall(r'"((?:models|sound)/parazit/arsenal/[^"]+)"', script):
                    self.assertIn(reference, self.payloads)
                cfg = self.payloads[f"{base}_anim.cfg"].decode("ascii").splitlines()
                self.assertEqual(cfg[0], "newfmt")
                self.assertEqual(len(cfg) - 1, 24)
                hand = self.payloads[f"{base}_hands.md3"]
                header = struct.unpack_from("<4si64s9i", hand)
                self.assertEqual(header[:2], (b"IDP3", 15))
                frames, tags, surfaces = header[4:7]
                self.assertEqual((tags, surfaces), (2, 0))
                hand_tags = {
                    struct.unpack_from("<64s", hand, header[9] + index * 112)[0].split(b"\0")[0]
                    for index in range(tags)
                }
                self.assertEqual(hand_tags, {b"tag_weapon", b"tag_barrel"})
                for row in cfg[1:]:
                    start, length, fps, loop, *_ = map(int, row.split())
                    self.assertGreater(length, 0)
                    self.assertGreater(fps, 0)
                    self.assertLessEqual(loop, length)
                    self.assertLessEqual(start + length, frames)
                self.assertEqual(header[-1], len(hand))

    def test_launcher_md3_surfaces_and_tags_are_consistent(self):
        for stem in ("bazooka_m1",):
            for suffix in ("", "_view", "_hands", "_projectile", "_flash", "_gloves", "_pickup", "_stand"):
                name = f"models/parazit/arsenal/{stem}{suffix}.md3"
                with self.subTest(asset=name):
                    data = self.payloads[name]
                    header = struct.unpack_from("<4si64s9i", data)
                    self.assertEqual(header[:2], (b"IDP3", 15))
                    frames, tags, surfaces = header[4:7]
                    frame_start, tag_start, surface_start, end = header[8:12]
                    self.assertEqual(frame_start, 108)
                    self.assertEqual(tag_start, frame_start + frames * 56)
                    self.assertEqual(surface_start, tag_start + frames * tags * 112)
                    self.assertEqual(end, len(data))
                    self.assertGreater(frames, 0)
                    self.assertEqual(surfaces == 0, suffix == "_hands")
                    offset = surface_start
                    for _ in range(surfaces):
                        surface = struct.unpack_from("<4s64s10i", data, offset)
                        self.assertEqual(surface[0], b"IDP3")
                        surface_frames, shaders, vertices, triangles = surface[3:7]
                        tri_start, shader_start, uv_start, point_start, surface_end = surface[7:12]
                        self.assertEqual(surface_frames, frames)
                        sections = sorted((
                            (tri_start, triangles * 12),
                            (shader_start, shaders * 68),
                            (uv_start, vertices * 8),
                            (point_start, vertices * frames * 8),
                        ))
                        next_offset = 108
                        for section_start, section_size in sections:
                            self.assertEqual(section_start, next_offset)
                            next_offset += section_size
                        self.assertEqual(surface_end, next_offset)
                        self.assertLessEqual(offset + surface_end, len(data))
                        for i in range(triangles):
                            indices = struct.unpack_from("<3i", data, offset + tri_start + i * 12)
                            self.assertTrue(all(0 <= index < vertices for index in indices))
                        offset += surface_end
                    self.assertEqual(offset, end)

    def test_imported_bazooka_models_reference_available_textures(self):
        stock_textures = {
            "models/ammo/rocket/rockfls2.jpg",
            "models/ammo/rocket/rockflar.jpg",
            "models/weapons2/mp40/hand16.jpg",
            "models/weapons2/knife/arm2.jpg",
            "models/weapons2/arms/arm_allied.jpg",
        }
        for path, model in self.payloads.items():
            if f"pak/{path}" not in IMPORTED_ASSETS or not path.endswith(".md3"):
                continue
            with self.subTest(path=path):
                _, _, _, _, _, _, surfaces, _, _, _, offset, _ = struct.unpack_from("<4si64s9i", model)
                for _ in range(surfaces):
                    surface = struct.unpack_from("<4s64s10i", model, offset)
                    for index in range(surface[4]):
                        shader = struct.unpack_from("<64s", model, offset + surface[8] + index * 68)[0]
                        texture = shader.split(b"\0", 1)[0].decode("ascii")
                        self.assertTrue(texture in self.payloads or texture in stock_textures, texture)
                    offset += surface[11]

    def test_launcher_projectile_models_match_their_weapon_scripts(self):
        for stem in ("bazooka_m1",):
            with self.subTest(weapon=stem):
                model_path = f"models/parazit/arsenal/{stem}_projectile.md3"
                script = self.payloads[f"weapons/{stem}.weap"].decode("ascii")
                self.assertIn(f'missileModel "{model_path}"', script)
                self.assertIn('missileTrailFunc "RocketTrail"', script)
                model = self.payloads[model_path]
                header = struct.unpack_from("<4si64s9i", model)
                self.assertEqual(header[:2], (b"IDP3", 15))
                self.assertGreater(header[6], 0)
                self.assertEqual(header[-1], len(model))

    def test_rejects_retired_combat_resources(self):
        for path in (
            "weapons/panzerschreck.weap",
            "models/parazit/charges/alarm.md3",
            "sound/parazit/alarm_trap.wav",
            "sprites/parazit_alarm_hint.tga",
            "sound/parazit/bulletwhizz1.wav",
            "ui/bangalore_cam.menu",
            "ui/landmine_cam.menu",
            "ui/gungame.menu",
            "ui/zombie_mode.menu",
        ):
            with self.subTest(path=path):
                with self.assertRaisesRegex(ValueError, "Retired combat resource"):
                    self.verify_payloads({**self.payloads, path: b"retired"})

    def test_player_profile_navigation_targets_are_registered(self):
        ui = ROOT / "pak/ui"
        manifest = (ui / "menus.txt").read_text()
        names = re.findall(r'loadMenu\s*\{\s*"([^"]+)"', manifest)
        for filename in ("ui/parazit_playerprofile.menu", "ui/parazit_leaderboard.menu"):
            self.assertEqual(names.count(filename), 1, filename)
        profile = (ui / "parazit_playerprofile.menu").read_text()
        leaderboard = (ui / "parazit_leaderboard.menu").read_text()
        registered = set(re.findall(r'menuDef\s*\{\s*name\s*"([^"]+)"', profile + "\n" + leaderboard))
        required = {"parazit_playerprofile", "parazit_ranks", "parazit_challenges",
                    "parazit_achievements", "parazit_profilecustomize", "parazit_leaderboard"}
        self.assertTrue(required <= registered, required - registered)
        for source, target in re.findall(r'uiScript\s+parazitProfileNavigate\s+(\w+)\s+(\w+)', profile):
            self.assertIn(source, registered)
            self.assertIn(target, registered)

    def test_display_speed_modes_and_refresh_range(self):
        menu = (ROOT / "pak/ui/parazit_display.menu").read_text()
        row = next(line for line in menu.splitlines() if '"cg_drawSpeed"' in line)
        choices = re.findall(r'"[^"]+"\s+(\d+)\b', row.split("cvarFloatList", 1)[1])
        self.assertEqual(list(map(int, choices)), list(range(7)))
        self.assertRegex(menu, r'"cg_speedRefresh"\s+25\s+0\s+1000\b')

    def test_misc_controls_expose_existing_commands_once(self):
        menu = (ROOT / "pak/ui/parazit_misc.menu").read_text()
        registry = (ROOT / "src/ui/ui_shared.cpp").read_text()
        registry = registry.split("static bind_t g_bindings[] = {", 1)[1].split("/*", 1)[0]
        for command in ("+attack2", "messagemode4", "playdead", "dropobj",
                        "dropweapon", "shareclip", "cpr", "scorePage"):
            rows = [line for line in menu.splitlines()
                    if line.lstrip().startswith("BIND(") and f'"{command}"' in line]
            self.assertEqual(len(rows), 1, command)
            self.assertEqual(len(re.findall(r'\{\s*"' + re.escape(command) + r'"\s*,', registry)), 1, command)

    def test_accepts_complete_pk3(self):
        self.verify_payloads(self.payloads)

    def test_rejects_missing_shader(self):
        payloads = {p: d for p, d in self.payloads.items() if not p.endswith(".shader")}
        with self.assertRaisesRegex(ValueError, "missing combat media"):
            self.verify_payloads(payloads)

    def test_rejects_missing_bazooka_model(self):
        payloads = dict(self.payloads)
        del payloads["models/parazit/arsenal/bazooka_m1.md3"]
        with self.assertRaisesRegex(ValueError, "missing combat media models/parazit/arsenal/bazooka_m1"):
            self.verify_payloads(payloads)

    def test_rejects_changed_sound(self):
        payloads = dict(self.payloads)
        payloads["sound/parazit/explosion_tail.wav"] = b"changed"
        with self.assertRaisesRegex(ValueError, "unexpected bytes"):
            self.verify_payloads(payloads)


if __name__ == "__main__":
    unittest.main()
