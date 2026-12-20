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
from check_generated_combat_media import ASSETS
from package_ci import WATERMARK_MEDIA, WATERMARK_SHA256, verify_combat_media


class CombatMediaPackageTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        paths = [asset for group in ASSETS.values() for asset in group]
        paths.append("pak/scripts/parazit_charges.shader")
        paths.extend(WATERMARK_MEDIA)
        cls.payloads = {path.removeprefix("pak/"): (ROOT / path).read_bytes() for path in paths}

    def verify_payloads(self, payloads):
        with tempfile.TemporaryDirectory() as directory:
            target = Path(directory) / "combat.pk3"
            with zipfile.ZipFile(target, "w") as archive:
                for path, data in payloads.items():
                    archive.writestr(path, data)
            verify_combat_media(target)

    def test_arsenal_registry_is_retired(self):
        registry = (ROOT / "src/bgame/parazit_arsenal.h").read_text()
        self.assertIn("std::array<ArsenalDefinition, 0>", registry)
        self.assertIn("BG_ArsenalCarrier(2) == WP_NONE", registry)
        self.assertIn("BG_ArsenalCarrier(8) == WP_NONE", registry)
        classes = (ROOT / "src/bgame/bg_classes.cpp").read_text()
        self.assertNotIn("WP_PPSH", classes)
        self.assertIn("WP_PANZERFAUST", classes)
        self.assertIn('"PANZER CAM"', (ROOT / "src/cgame/cg_draw.cpp").read_text())

    def test_generated_weapon_models_reference_packaged_textures(self):
        for path, model in self.payloads.items():
            if not path.endswith(".md3") or not model.startswith(b"IDP3"):
                continue
            with self.subTest(path=path):
                _, _, _, _, _, _, surfaces, _, _, _, offset, _ = struct.unpack_from("<4si64s9i", model)
                for _ in range(surfaces):
                    surface = struct.unpack_from("<4s64s10i", model, offset)
                    for index in range(surface[4]):
                        shader = struct.unpack_from("<64s", model, offset + surface[8] + index * 68)[0]
                        texture = shader.split(b"\0", 1)[0].decode("ascii")
                        self.assertIn(f"{texture}.tga", self.payloads, texture)
                    offset += surface[11]

    def test_original_charge_models_fit_legacy_md3_limits(self):
        for name in ("canvas", "waxed", "bomb_world", "bomb_held", "bomb_pickup"):
            with self.subTest(model=name):
                data = self.payloads[f"models/parazit/charges/{name}.md3"]
                header = struct.unpack_from("<4si64s9i", data)
                self.assertEqual(header[:2], (b"IDP3", 15))
                self.assertEqual(header[4:7], (1, 0, 1))
                self.assertEqual(header[-1], len(data))
                offset = header[10]
                surface = struct.unpack_from("<4s64s10i", data, offset)
                verts, triangles = surface[5:7]
                self.assertTrue(0 < verts <= 512)
                self.assertTrue(0 < triangles)
                self.assertEqual(offset + surface[-1], len(data))
                for i in range(triangles):
                    indices = struct.unpack_from("<3i", data, offset + surface[7] + i*12)
                    self.assertTrue(all(0 <= j < verts for j in indices))
                    self.assertEqual(len(set(indices)), 3)
                for i in range(verts):
                    uv = struct.unpack_from("<2f", data, offset + surface[9] + i*8)
                    self.assertTrue(all(0 <= v <= 1 for v in uv))
        def bounds(name):
            data = self.payloads[f"models/parazit/charges/{name}.md3"]
            header = struct.unpack_from("<4si64s9i", data)
            return struct.unpack_from("<6f", data, header[8])
        world = bounds("bomb_world")
        held = bounds("bomb_held")
        pickup = bounds("bomb_pickup")
        self.assertGreater(world[3]-world[0], 16)
        self.assertLess(held[3]-held[0], world[3]-world[0])
        self.assertLess(abs(pickup[2]), .1)

    def test_sandbag_mesh_is_smooth_and_matches_collision_bounds(self):
        data = self.payloads["models/parazit/sandbags/sandbags.md3"]
        texture = self.payloads["models/parazit/sandbags/sandbags.tga"]
        header = struct.unpack_from("<4si64s9i", data)
        self.assertEqual(header[:2], (b"IDP3", 15))
        self.assertEqual(header[4:7], (1, 0, 1))
        self.assertEqual(header[-1], len(data))
        offset = header[10]
        surface = struct.unpack_from("<4s64s10i", data, offset)
        verts, triangles = surface[5:7]
        self.assertEqual((verts, triangles), (480, 864))
        self.assertLessEqual(verts, 512)
        self.assertEqual(offset + surface[-1], len(data))
        points = []
        for i in range(verts):
            x, y, z, normal = struct.unpack_from("<3hH", data, offset + surface[10] + i*8)
            self.assertTrue(-31*64 <= x <= 31*64 and -31*64 <= y <= 31*64 and 0 <= z <= 32*64)
            points.append((x, y, z))
            uv = struct.unpack_from("<2f", data, offset + surface[9] + i*8)
            self.assertTrue(all(0 <= v <= 1 for v in uv))
        # Six separate sacks, three crossed layers, not a hollow cube.
        for layer in range(3):
            for bag in range(2):
                start = (layer*2+bag)*80
                local = points[start:start+80]
                self.assertEqual(len(local), 80)
                lo, hi = min(p[2] for p in local)/64, max(p[2] for p in local)/64
                self.assertLess(lo, layer*10.5 + 2.0)
                self.assertGreater(hi, (layer+1)*10.5 - 2.0)
        for i in range(triangles):
            face = struct.unpack_from("<3i", data, offset + surface[7] + i*12)
            self.assertEqual(len(set(face)), 3)
            self.assertTrue(all(0 <= j < verts for j in face))
            a, b, c = (points[j] for j in face)
            u = [b[j] - a[j] for j in range(3)]
            v = [c[j] - a[j] for j in range(3)]
            self.assertTrue(any((u[1]*v[2]-u[2]*v[1], u[2]*v[0]-u[0]*v[2], u[0]*v[1]-u[1]*v[0])))
        self.assertEqual(struct.unpack_from("<HHB", texture, 12), (1024, 256, 24))
        self.assertEqual(len(texture), 18 + 1024*256*3)

    def test_corpse_retains_selected_death_animation(self):
        client = (ROOT / "src/game/g_client.cpp").read_text(encoding="utf-8")
        corpse = client.split("void CopyToBodyQue( gentity_t *ent ) {", 1)[1].split(
            "SetClientViewAngle", 1
        )[0]
        self.assertIn("ent->client->ps.pm_type == PM_DEAD && animModel", corpse)
        self.assertIn("legsDeath < animModel->numAnimations", corpse)
        self.assertIn("torsoDeath < animModel->numAnimations", corpse)
        self.assertIn("body->s.legsAnim = ent->client->legsDeathAnim;", corpse)
        self.assertIn("body->s.torsoAnim = ent->client->torsoDeathAnim;", corpse)
        # The recorded pose is per life and is consumed exactly once.
        spawn = client.split("void ClientSpawn( gentity_t *ent, qboolean revived )", 1)[1].split(
            "G_UpdateSpawnCounts", 1
        )[0]
        self.assertIn("client->torsoDeathAnim = client->legsDeathAnim = -1;", spawn)
        self.assertIn("ent->client->torsoDeathAnim = ent->client->legsDeathAnim = -1;", corpse)
        combat = (ROOT / "src/game/g_combat.cpp").read_text(encoding="utf-8")
        self.assertIn("ps.pm_time >= 0 ? self->client->ps.torsoAnim : -1", combat)
        self.assertIn("ps.pm_time >= 0 ? self->client->ps.legsAnim : -1", combat)
        player = (ROOT / "src/cgame/cg_players.cpp").read_text(encoding="utf-8")
        terminal = player.split("// check for forcing last frame", 1)[1].split(
            "// if we have passed the current frame", 1
        )[0]
        self.assertIn("cent->currentState.eType == ET_CORPSE", terminal)
        self.assertIn("anim->flags & ANIMFL_REVERSED", terminal)

    def test_existing_bombs_use_matching_original_media(self):
        for name in ("bomb", "bombax"):
            weapon = (ROOT / f"pak/weapons/{name}.weap").read_text()
            with self.subTest(weapon=name):
                self.assertIn('missileModel\t\t"models/parazit/charges/bomb_world.md3"', weapon)
                self.assertIn('pickupModel\t\t"models/parazit/charges/bomb_pickup.md3"', weapon)
                self.assertEqual(weapon.count('"models/parazit/charges/bomb_held.md3"'), 2)
                self.assertEqual(weapon.count('"icons/parazit_bomb"'), 2)
                self.assertRegex(weapon, r'handsModel\s+"models/multiplayer/bomb2?/')
                self.assertIn('tag_barrel', weapon)
        shader = self.payloads["scripts/parazit_charges.shader"].decode()
        self.assertIn("map models/parazit/charges/bomb_metal.tga", shader)
        header = struct.unpack_from("<BBBHHBHHHHBB", self.payloads["icons/parazit_bomb.tga"])
        self.assertEqual(header[8:11], (64, 64, 32))

    def test_rejects_retired_combat_resources(self):
        for path in (
            "weapons/panzerschreck.weap",
            "weapons/bazooka_m1.weap",
            "weapons/bar.weap",
            "weapons/stg44.weap",
            "weapons/mp34.weap",
            "weapons/ppsh.weap",
            "weapons/panzerfaust.weap",
            "models/parazit/arsenal/panzerfaust_card.tga",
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
        # The frontend button is injected into the engine's stock main menu,
        # not a second PARAZIT menu definition. Check the manifest and the
        # actual guarded reparenting path rather than inventing a local menu.
        loader = (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8")
        self.assertEqual(names.count("ui/main.menu"), 1)
        self.assertIn('Menus_FindByName("main")', loader)
        self.assertIn('Menus_FindByName("parazit_frontend_items")', loader)
        self.assertIn("button->parent = main;", loader)
        self.assertIn("main->items[main->itemCount++] = button;", loader)
        self.assertIn("if (Menus_FindByName(target))", loader)
        self.assertIn("parazitProfileNavigate main parazit_playerprofile", profile)
        for source, target in re.findall(r'uiScript\s+parazitProfileNavigate\s+(\w+)\s+(\w+)', profile):
            self.assertIn(source, registered | {"main"})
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

    def test_original_watermark_uses_transparent_shader_and_default_registration(self):
        import hashlib
        logo = self.payloads["watermark/parazit.tga"]
        self.assertEqual(hashlib.sha256(logo).hexdigest(), WATERMARK_SHA256)
        self.assertEqual(struct.unpack_from("<HHB", logo, 12), (512, 512, 32))
        self.assertEqual(logo[2], 2)
        self.assertEqual(logo[17] & 15, 8)
        shade = self.payloads["scripts/parazit_watermark.shader"].decode()
        self.assertIn("clampmap watermark/parazit.tga", shade)
        self.assertIn("blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA", shade)
        self.assertIn("alphaGen vertex", shade)
        source = (ROOT / "src/cgame/cg_servercmds.cpp").read_text()
        self.assertIn('trap_R_RegisterShaderNoMip("watermark/parazit")', source)
        draw = (ROOT / "src/cgame/cg_draw.cpp").read_text()
        self.assertIn("cgs.media.brandedWatermark && !cgs.media.watermark", draw)
        self.verify_payloads(self.payloads)

    def test_release_rejects_missing_or_corrupted_watermark(self):
        for path in ("watermark/parazit.tga", "scripts/parazit_watermark.shader"):
            with self.subTest(path=path):
                without = dict(self.payloads)
                del without[path]
                with self.assertRaisesRegex(ValueError, "missing combat media"):
                    self.verify_payloads(without)
                with self.assertRaisesRegex(ValueError, "unexpected bytes"):
                    self.verify_payloads({**self.payloads, path: b"incorrect"})

    def test_rejects_missing_shader(self):
        payloads = {p: d for p, d in self.payloads.items() if not p.endswith(".shader")}
        with self.assertRaisesRegex(ValueError, "missing combat media"):
            self.verify_payloads(payloads)

    def test_rejects_changed_sound(self):
        payloads = dict(self.payloads)
        payloads["sound/parazit/explosion_tail.wav"] = b"changed"
        with self.assertRaisesRegex(ValueError, "unexpected bytes"):
            self.verify_payloads(payloads)


if __name__ == "__main__":
    unittest.main()
