"""Protect the 4.0.0 visual documentation, benchmark charts and Wiki sync mapping."""
from pathlib import Path
import re
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "build-tools"))
import sync_wiki
from stage_server_files import stage


class VisualDocumentationTest(unittest.TestCase):
    def test_readme_contains_required_sections(self):
        readme = (ROOT / "README.md").read_text(encoding="utf-8")
        for heading in (
            "What's New in PARAZIT-Mod 4.0.0",
            "Performance & Stability",
            "Network Optimization",
            "Server Memory Stability",
            "Security & PRZAC Protection",
            "Gameplay Features",
            "Player Progression & Competitive Systems",
            "Discord Integration",
            "Live Web Admin",
            "In-game Screenshot Gallery",
            "Multi-Platform Compatibility",
            "Downloads & Documentation",
        ):
            self.assertIn(heading, readme)
        for badge in ("img.shields.io/github/v/release", "img.shields.io/github/actions/workflow/status",
                      "img.shields.io/badge/platform", "img.shields.io/badge/license", "img.shields.io/badge/download"):
            self.assertIn(badge, readme)

    def test_local_links_and_images_exist(self):
        for name in ("README.md", "docs/VISUAL_OVERVIEW_4_0_0.md", "docs/RELEASE_NOTES_4_0_0.md"):
            text = (ROOT / name).read_text(encoding="utf-8")
            for match in re.finditer(r'(?:src|href)="([^"]+)"|\]\(([^)]+)\)', text):
                target = match.group(1) or match.group(2)
                if target.startswith(("http://", "https://", "#", "mailto:")):
                    continue
                path = target.split("#", 1)[0]
                source = ROOT / name
                self.assertTrue((source.parent / path).resolve().exists(), f"{name}: missing local target {target}")

    def test_benchmark_assets_and_conditions(self):
        bench = ROOT / "docs/images/4.0.0/benchmarks"
        for chart in ("fps_frame_time.svg", "cpu_326_vs_340.svg", "memory_326_vs_340.svg",
                      "stress_400_scaling.svg", "network_traffic.svg", "memory_stability.svg",
                      "server_capacity.svg"):
            data = (bench / chart).read_text(encoding="utf-8")
            self.assertTrue(data.lstrip().startswith("<svg"), chart)
            self.assertIn("Conditions:", data)
        import json
        source = json.loads((bench / "source_data.json").read_text(encoding="utf-8"))
        for key in ("fps_frame_time", "cpu_memory_326_vs_340", "stress_400", "network",
                    "memory_stability", "server_capacity"):
            self.assertIn(key, source)
            self.assertIn("conditions", source[key])

    def test_screenshots_have_provenance_and_are_optimized(self):
        folder = ROOT / "docs/images/4.0.0/screenshots"
        images = [p for p in folder.iterdir() if p.suffix.lower() in (".jpg", ".jpeg", ".png")]
        self.assertGreaterEqual(len(images), 20)
        self.assertTrue((folder / "SOURCES.md").is_file())
        for image in images:
            self.assertLess(image.stat().st_size, 400_000, image.name)

    def test_wiki_render_rewrites_visual_pages_and_images(self):
        pages = sync_wiki.render("a" * 40)
        overview = pages["PARAZIT-4.0.0-Visual-Overview.md"]
        self.assertIn("https://raw.githubusercontent.com/gavrila/PARAZIT-Mod/" + "a" * 40 + "/docs/images/4.0.0/parazit-logo.png", overview)
        self.assertIn("/docs/images/4.0.0/benchmarks/fps_frame_time.svg", overview)
        self.assertIn("/docs/images/4.0.0/screenshots/04-hd-hitmarker-headshot.jpg", overview)
        self.assertNotIn('src="images/4.0.0/', overview)
        notes = pages["PARAZIT-Release-Notes-4.0.0.md"]
        self.assertIn("PARAZIT-4.0.0-Visual-Overview", notes)
        self.assertIn("raw.githubusercontent.com/gavrila/PARAZIT-Mod/" + "a" * 40 + "/docs/images/4.0.0/parazit-logo.png", notes)
        self.assertIn("docs/images/4.0.0/benchmarks/fps_frame_time.svg", notes)

    def test_ai_wordmark_media_and_hud_fallback(self):
        import hashlib
        import struct
        from package_ci import AI_WORDMARK_SHA256
        tga = (ROOT / "pak/gfx/parazit/ai_wordmark.tga").read_bytes()
        self.assertEqual(tga[2], 2)
        self.assertEqual(struct.unpack_from("<HH", tga, 12), (1024, 96))
        self.assertEqual(tga[16], 32)
        self.assertGreaterEqual(len(tga), 18 + tga[0] + 1024 * 96 * 4)
        self.assertEqual(hashlib.sha256(tga).hexdigest(), AI_WORDMARK_SHA256)
        shader = (ROOT / "pak/scripts/parazit_ai.shader").read_text(encoding="utf-8")
        self.assertIn("gfx/parazit/ai_wordmark", shader)
        self.assertIn("clampmap gfx/parazit/ai_wordmark.tga", shader)
        self.assertIn("blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA", shader)
        draw = (ROOT / "src/cgame/cg_draw.cpp").read_text(encoding="utf-8")
        self.assertIn('trap_R_RegisterShaderNoMip("gfx/parazit/ai_wordmark")', draw)
        self.assertIn('line("^1PA^3RAZ^4IT ^7AI", 15.f, .24f, title)', draw)
        self.assertIn("constexpr float kMargin = 4.f;", draw)
        self.assertIn("const float hudScale=ClampHudScaleMilli(hud.scaleMilli)/1000.f;", draw)
        self.assertIn("const float panelW=PanelWidth*hudScale;", draw)
        self.assertIn("const float panelH=PanelHeight*hudScale;", draw)
        self.assertIn("const float x=Ccg_WideX(SCREEN_WIDTH)-kMargin-panelW;", draw)
        self.assertIn("const float y=kMargin;", draw)
        self.assertIn("CG_DrawPic(x + pad, y + 4.f * hudScale, logoW, logoH, wordmark)", draw)
        self.assertIn("CG_DrawParazitAssistant();", draw)
        self.assertNotIn("CG_DrawParazitAssistant(y+2.f)", draw)
        self.assertIn('{ &g_parazitAIHudScale, "g_parazitAIHudScale", "0.70", CVAR_ARCHIVE }', (ROOT / "src/game/g_main.cpp").read_text(encoding="utf-8"))
        generator = (ROOT / "build-tools/generate_ai_wordmark.py").read_text(encoding="utf-8")
        for color in ("RED = (242, 33, 39)", "GOLD = (247, 198, 22)",
                      "BLUE = (28, 122, 240)", "ICE = (240, 250, 255)"):
            self.assertIn(color, generator)

    def test_release_staging_includes_visual_docs_and_images(self):
        with tempfile.TemporaryDirectory() as temp:
            dest = Path(temp)
            manifest = stage(dest, strict_private=True)
            for relative in (
                "docs/VISUAL_OVERVIEW_4_0_0.md",
                "docs/RELEASE_NOTES_4_0_0.md",
                "docs/images/4.0.0/benchmarks/fps_frame_time.svg",
                "docs/images/4.0.0/benchmarks/source_data.json",
                "docs/images/4.0.0/screenshots/04-hd-hitmarker-headshot.jpg",
                "docs/images/4.0.0/screenshots/SOURCES.md",
                "docs/images/4.0.0/parazit-logo.png",
            ):
                self.assertIn(dest / relative, manifest, relative)
                self.assertTrue((dest / relative).is_file(), relative)
            self.assertEqual(len(set(manifest)), len(manifest))


if __name__ == "__main__":
    unittest.main()
