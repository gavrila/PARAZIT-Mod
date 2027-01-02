"""Regression checks for the vote/debriefing preview and optional PK3 validator."""
import io
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
import zipfile

ROOT = Path(__file__).resolve().parents[1]

class LevelshotTests(unittest.TestCase):
    def test_preview_fallback(self):
        src = (ROOT / "src/cgame/cg_debriefing.cpp").read_text()
        start = src.index("qhandle_t PMVLevelShot(")
        helper = src[start:src.index("bool PMVVisible()", start)]
        preamble = r'''
#include <cassert>
#include <bgame/parazit_briefing_layout.h>
#include <cstdio>
#include <cstring>
#include <cstdarg>
#include <string>
#include <vector>
#define MAX_QPATH 64
using qhandle_t=int;
std::vector<std::string> seen;
std::string available;
const char* va(const char* fmt,...) {
    static char buf[256]; va_list args; va_start(args,fmt);
    vsnprintf(buf,sizeof(buf),fmt,args); va_end(args); return buf;
}
qhandle_t trap_R_RegisterShaderNoMip(const char* path) {
    seen.emplace_back(path); return available == path ? 1 : 0;
}
'''
        case = r'''
int main() {
    available="gfx/parazit/levelshots/radar.jpg";
    assert(PMVLevelShot("RADAR")==1 && seen.size()==1);
    seen.clear(); available="levelshots/radar.jpg";
    assert(PMVLevelShot("radar")==1 && seen.size()==2);
    seen.clear(); available="levelshots/radar.tga";
    assert(PMVLevelShot("radar")==1 && seen.size()==3);
    seen.clear(); available="levelshots/radar_cc.tga";
    assert(PMVLevelShot("radar")==1 && seen.size()==6);
    seen.clear(); available="menu/art/unknownmap";
    assert(PMVLevelShot("../radar")==1 && seen.size()==2);
    seen.clear(); assert(PMVLevelShot("missing")==1 && seen.size()==8);
    seen.clear(); available="gfx/parazit/briefing/unknownmap.jpg";
    assert(PMVLevelShot("missing")==1 && seen.size()==7);
}
'''
        with tempfile.TemporaryDirectory() as work:
            cpp = Path(work) / "preview.cpp"
            exe = Path(work) / "preview"
            cpp.write_text(preamble + helper + case)
            subprocess.run(["g++", "-std=c++17", "-I", str(ROOT / "src"), str(cpp), "-o", str(exe)], check=True)
            subprocess.run([str(exe)], check=True)

    def test_archive_validation(self):
        try:
            from PIL import Image
        except ImportError:
            self.skipTest("Pillow required for optional asset validation")
        with tempfile.TemporaryDirectory() as work:
            pk3 = Path(work) / "photos.pk3"
            campaign = Path(work) / "campaign.pk3"
            data = io.BytesIO()
            Image.new("RGB", (512, 512), (40, 50, 60)).save(data, format="JPEG")
            with zipfile.ZipFile(campaign, "w") as archive:
                archive.writestr("scripts/test.campaign", 'maps "radar"')
            with zipfile.ZipFile(pk3, "w") as archive:
                archive.writestr("gfx/parazit/levelshots/radar.jpg", data.getvalue())
            cmd = [sys.executable, str(ROOT / "build-tools/validate_levelshots.py"), str(pk3),
                   "--expected-count", "1", "--campaign-pk3", str(campaign)]
            self.assertEqual(subprocess.run(cmd, capture_output=True).returncode, 0)
            with zipfile.ZipFile(pk3, "w") as archive:
                archive.writestr("levelshots/other.jpg", data.getvalue())
            self.assertNotEqual(subprocess.run(cmd, capture_output=True).returncode, 0)
            with zipfile.ZipFile(pk3, "w") as archive:
                archive.writestr("../radar.jpg", data.getvalue())
            self.assertNotEqual(subprocess.run(cmd, capture_output=True).returncode, 0)

if __name__ == "__main__":
    unittest.main()
