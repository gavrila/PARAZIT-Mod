"""Compile the production campaign helpers against a deterministic engine stub."""
import pathlib
import subprocess
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]

class CampaignRecoveryTest(unittest.TestCase):
    def test_rotation_and_checkpoint(self):
        src = (ROOT / "src/game/g_utils.cpp").read_text()
        helpers = src[src.index("bool G_CampaignMapAvailable("):src.index("static qboolean G_LoadCampaignsFromFile(")]
        recovery = (ROOT / "src/game/parazit_campaign_recovery.inc").read_text()
        stub = r'''
#include <cassert>
#include <cstdio>
#include <cstring>
#include <strings.h>
#include <cstdarg>
#include <map>
#include <string>
#define MAX_QPATH 64
#define MAX_MAPS_PER_CAMPAIGN 10
#define MAX_CAMPAIGNS 64
#define MAX_STRING_CHARS 1024
using fileHandle_t=int;
enum { FS_READ, FS_WRITE, EXEC_APPEND, GT_WOLF_CAMPAIGN, qtrue };
struct g_campaignInfo_t { int current, mapCount; char shortname[256], mapnames[10][64]; };
g_campaignInfo_t g_campaigns[64]{};
struct { int currentCampaign, campaignCount, parazitExitQueued; char rawmapname[64]; } level{};
struct { int integer=GT_WOLF_CAMPAIGN; } g_gametype;
std::map<std::string,std::string> files, cvars;
std::string openFile, queued;
char *va(const char *fmt,...) { static char b[2048]; va_list a; va_start(a,fmt); vsnprintf(b,sizeof b,fmt,a);va_end(a);return b; }
int trap_FS_FOpenFile(const char *name,int *f,int mode) {
  openFile=name; if(mode==FS_WRITE) {files[name]="";*f=1;return 0;}
  if(!files.count(name)){*f=0;return -1;} *f=1;return files[name].size();
}
void trap_FS_FCloseFile(int) {}
void trap_FS_Read(void *dst,int n,int) {memcpy(dst,files[openFile].data(),n);}
int trap_FS_Write(const void *src,int n,int) {files[openFile].assign((const char*)src,n);return n;}
void G_Printf(const char*,...) {}
int Q_stricmp(const char*a,const char*b){return strcasecmp(a,b);}
void Q_strncpyz(char*d,const char*s,int n){snprintf(d,n,"%s",s);}
void Com_sprintf(char*d,int n,const char*f,...){va_list a;va_start(a,f);vsnprintf(d,n,f,a);va_end(a);}
void trap_Cvar_VariableStringBuffer(const char*k,char*d,int n){ Q_strncpyz(d,cvars[k].c_str(),n); }
int trap_Cvar_VariableIntegerValue(const char*k){return atoi(cvars[k].c_str());}
void trap_Cvar_Set(const char*k,const char*v){cvars[k]=v;}
void trap_SendConsoleCommand(int,const char*s){queued=s;}
'''
        test = r'''
int main(){
 auto &c=g_campaigns[0]; level.campaignCount=1; c.mapCount=10; strcpy(c.shortname,"test");
 for(int i=0;i<10;i++){snprintf(c.mapnames[i],64,"map%d",i);files[std::string("maps/")+c.mapnames[i]+".bsp"]="BSP";}
 for(int i=0;i<10;i++) assert(G_CampaignPlayableMap(&c,i)==i);
 files.erase("maps/map4.bsp"); assert(G_CampaignPlayableMap(&c,4)==5);
 assert(!G_CampaignMapAvailable("../map0") && !G_CampaignMapAvailable("map0;quit"));
 assert(G_CampaignPlayableMap(&c,10)==-1);
 cvars["nextcampaign"]="vstr rotation2"; cvars["rotation2"]="campaign next";
 c.current=2; strcpy(level.rawmapname,"map2"); SaveCampaignCheckpoint421();
 assert(LatestCampaignCheckpoint421().index==2);
 c.current=3; strcpy(level.rawmapname,"map3"); SaveCampaignCheckpoint421();
 assert(LatestCampaignCheckpoint421().index==3);
 files["parazit-campaign-0.state"]="truncated";
 assert(LatestCampaignCheckpoint421().index==2);
 c.current=0; strcpy(level.rawmapname,"map0"); cvars["g_parazitCampaignResume"]="1";
 assert(RestoreCampaignCheckpoint421());assert(queued=="map map2\n");assert(cvars["g_currentCampaignMap"]=="2");
 assert(cvars["nextcampaign"]=="vstr rotation2" && cvars["g_parazitCampaignResume"]=="0");
 assert(!RestoreCampaignCheckpoint421());
 files.erase("maps/map2.bsp");cvars["g_parazitCampaignResume"]="1";assert(!RestoreCampaignCheckpoint421());
}
'''
        with tempfile.TemporaryDirectory() as work:
            cpp = pathlib.Path(work) / "test.cpp"
            exe = pathlib.Path(work) / "test"
            cpp.write_text(stub + helpers + recovery + test)
            subprocess.run(["g++", "-std=c++17", str(cpp), "-o", str(exe)], check=True)
            subprocess.run([str(exe)], check=True)

if __name__ == "__main__":
    unittest.main()
