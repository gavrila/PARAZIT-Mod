"""Loading dossier contracts and pure layout regression checks."""
import pathlib
import subprocess
import tempfile
import unittest

from PIL import Image

ROOT = pathlib.Path(__file__).resolve().parents[1]


class BriefingTest(unittest.TestCase):
    def test_layout_and_campaign(self):
        code = r'''
#include <cassert>
#include <bgame/parazit_briefing_intel.h>
using namespace parazit_briefing;
int main() {
    for (float w : {480.f,640.f,853.333f,1024.f,1600.f}) {
        auto r=Fit(w);
        assert(r.x>=0 && r.width<=w && r.width<=1000);
        assert(r.leftWidth>r.rightWidth && r.rightWidth>=168);
        assert(r.rightX==r.x+r.leftWidth);
        assert(r.x+r.width<=w+.01f);
        assert(r.rightWidth-30>0);
    }
    assert(Progress(-1,20)==0 && Progress(10,0)==0);
    assert(Progress(5,20)==.25f && Progress(30,20)==1);
    assert(CampaignSlot(0,10,10) && CampaignSlot(9,10,10));
    assert(!CampaignSlot(10,10,10) && !CampaignSlot(0,11,10));
    assert(!CampaignSlot(-1,10,10) && !CampaignSlot(0,0,10));
    assert(SafeMap("goldrush-gals") && SafeMap("decoder_beta4"));
    assert(!SafeMap("../map") && !SafeMap("maps/foo") && !SafeMap(""));
    assert(!SafeMap(nullptr) && !SafeMap("bad\\name"));
    assert(sizeof(catalog)/sizeof(catalog[0])==116);
    int objectives=0;
    for(const auto &entry:catalog) {
        assert(SafeMap(entry.map) && FindIntel(entry.map)==&entry);
        assert(entry.description[0] && strlen(entry.description)<180);
        assert(!strchr(entry.description,'^') && !strchr(entry.objectives,'^'));
        if(*entry.objectives) ++objectives;
    }
    assert(objectives==115);
    assert(FindIntel("RADAR") && FindIntel("Alps_trail") && !FindIntel("../radar"));
    assert(strstr(FindIntel("radar")->objectives,"radar boards"));
    char text[]="^1Axis^7:  test**next ^3goal";
    CleanText(text); assert(!strcmp(text,"Axis: test next goal"));
    char mixed[]="First\\nsecond ^xthird";
    CleanText(mixed); assert(!strcmp(mixed,"First second third"));
    bool modern=false;
    assert(RegisterPreview("RADAR",[](const char *p){return !strcmp(p,"gfx/parazit/levelshots/radar.jpg")?5:0;},&modern)==5 && modern);

}
'''
        with tempfile.TemporaryDirectory() as tmp:
            src = pathlib.Path(tmp) / "layout.cpp"
            src.write_text("#include <initializer_list>\n" + code)
            binary = pathlib.Path(tmp) / "layout"
            subprocess.run(["c++", "-std=c++11", "-I", str(ROOT / "src"),
                            str(src), "-o", str(binary)], check=True)
            subprocess.run([str(binary)], check=True)

    def test_assets_and_integration(self):
        for name, dimensions in (("dossier", (2048,1024)), ("classes", (1024,256)), ("unknownmap", (1024,1024))):
            with Image.open(ROOT / f"pak/gfx/parazit/briefing/{name}.jpg") as im:
                self.assertEqual(im.size, dimensions)
                self.assertEqual(im.format, "JPEG")
                im.verify()
        self.assertTrue((ROOT / "pak/ui/przclean/logo.tga").is_file())
        for icon in ("soldier", "medic", "engineer", "field_ops", "covert_ops"):
            self.assertTrue((ROOT / f"pak/gfx/parazit/tactical/{icon}.tga").is_file())
        client = (ROOT / "src/cgame/cg_loadpanel.cpp").read_text()
        main = (ROOT / "src/cgame/cg_main.cpp").read_text()
        panel = (ROOT / "src/cgame/parazit_briefing.inc").read_text()
        ui = (ROOT / "src/ui/ui_loadpanel.cpp").read_text()
        self.assertIn("BriefDraw();", client)
        self.assertIn("CG_LocateCampaign();", main)
        self.assertIn("CG_LocateArena();", main.split("CG_LocateCampaign();", 1)[1].split("} else", 1)[0])
        for token in ("GT_WOLF_CAMPAIGN", "CampaignSlot(", "trap_GetHunkData", "cg.objDescription_Allied", "PARAZIT_title", "RegisterPreview", "ui/przclean/logo"):
            self.assertIn(token, panel)
        self.assertIn("UI_BriefingDraw();", ui)
        self.assertIn("RegisterPreview", ui)
        self.assertIn("CG_LoadObjectiveData();", main.split("CG_LocateCampaign();",1)[1].split("CG_ClearTrails();",1)[0])
        self.assertNotIn("Q_strlwr(cgs.rawmapname)", main)
        self.assertIn("PARAZIT_title", ui)
        self.assertNotIn("CS_CUSTMOTD", panel)
        self.assertNotIn("BG_PanelButtonsRender(", client.split("void CG_DrawConnectScreen(",1)[1].split("void CG_LoadPanel_RenderLoadingBar",1)[0])
        self.assertNotIn("BG_PanelButtonsRender(", ui.split("void UI_DrawLoadPanel(",1)[1].split("#define STARTANGLE",1)[0])
        self.assertIn("UI_LoadPanel_RenderLoadingText", ui)


if __name__ == "__main__":
    unittest.main()
