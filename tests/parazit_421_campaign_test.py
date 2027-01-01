"""Compile the production campaign helpers against a deterministic engine stub."""
import pathlib
import subprocess
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]

class CampaignRecoveryTest(unittest.TestCase):
    def test_rotation_and_checkpoint(self):
        src = (ROOT / "src/game/g_utils.cpp").read_text()
        helpers = src[src.index("bool G_CampaignMapAvailable("):src.index("// Parse into a temporary entry")]
        parser = src[src.index("static bool CampaignMapToken421"):src.index("qboolean G_MapIsValidCampaignStartMap")]
        slots = src[src.index("static int G_ResolveCampaignSlot421"):src.index("extern char bigTextBuffer", src.index("static int G_ResolveCampaignSlot421"))]
        recovery = (ROOT / "src/game/parazit_campaign_recovery.inc").read_text()
        console = (ROOT / "src/game/g_svcmds.cpp").read_text()
        diag = console[console.index("static void Svcmd_ParazitCampaignCheck("):console.index("// ydnar: modified from maddoc sp func", console.index("static void Svcmd_ParazitCampaignCheck("))]
        stub = r'''
#include <cassert>
#include <cstdio>
#include <cstring>
#include <strings.h>
#include <cstdarg>
#include <map>
#include <vector>
#include <string>
#define MAX_QPATH 64
#define MAX_TOKEN_CHARS 1024
#define MAX_MAPS_PER_CAMPAIGN 10
#define MAX_CAMPAIGNS 64
#define MAX_STRING_CHARS 1024
using fileHandle_t=int;
enum { FS_READ, FS_WRITE, EXEC_APPEND, GT_WOLF_CAMPAIGN, qtrue, GT_SINGLE_PLAYER, GT_COOP, GT_WOLF, GT_WOLF_STOPWATCH, GT_WOLF_LMS };
struct g_campaignInfo_t { int current, mapCount, typeBits; char shortname[256], next[256], mapnames[10][64]; };
g_campaignInfo_t g_campaigns[64]{};
struct { int currentCampaign, campaignCount, parazitExitQueued; char rawmapname[64]; } level{};
struct { int integer=GT_WOLF_CAMPAIGN; } g_gametype;
std::map<std::string,std::string> files, cvars;
std::string openFile, queued;
struct pc_token_t { char string[MAX_TOKEN_CHARS]; };
std::vector<std::string> tokens;
size_t tokenCursor;
int trap_PC_LoadSource(const char*) { tokenCursor=0; return 1; }
int trap_PC_ReadToken(int,pc_token_t* t) {
 if(tokenCursor==tokens.size()) return 0;
 snprintf(t->string,sizeof(t->string),"%s",tokens[tokenCursor++].c_str()); return 1;
}
void trap_PC_FreeSource(int) {}
char *va(const char *fmt,...) { static char b[2048]; va_list a; va_start(a,fmt); vsnprintf(b,sizeof b,fmt,a);va_end(a);return b; }
int trap_FS_FOpenFile(const char *name,int *f,int mode) {
  openFile=name; if(mode==FS_WRITE) {files[name]="";*f=1;return 0;}
  if(!files.count(name)){*f=0;return -1;} *f=1;return files[name].size();
}
void trap_FS_FCloseFile(int) {}
void trap_FS_Read(void *dst,int n,int) {memcpy(dst,files[openFile].data(),n);}
int trap_FS_Write(const void *src,int n,int) {files[openFile].assign((const char*)src,n);return n;}
std::string logOutput;
void G_Printf(const char* fmt,...) {char buf[4096]; va_list a; va_start(a,fmt); vsnprintf(buf,sizeof buf,fmt,a);va_end(a);logOutput+=buf;}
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
 c.typeBits=1<<GT_WOLF;
 for(int i=0;i<10;i++) assert(G_CampaignPlayableMap(&c,i)==i);
 Svcmd_ParazitCampaignCheck("");
 assert(logOutput.find("playable=10/10")!=std::string::npos);
 assert(logOutput.find("nextcampaign=EMPTY")!=std::string::npos);
 assert(logOutput.find("result=BSP_AVAILABLE")!=std::string::npos);
 logOutput.clear();
 Svcmd_ParazitCampaignCheck("unknown");
 assert(logOutput.find("result=CHECK_REQUIRED")!=std::string::npos);
 logOutput.clear();
 files.erase("maps/map4.bsp"); assert(G_CampaignPlayableMap(&c,4)==5);
 Svcmd_ParazitCampaignCheck("TEST");
 assert(logOutput.find("missing_or_invalid_bsp=map4")!=std::string::npos);
 assert(logOutput.find("playable=9/10")!=std::string::npos);
 assert(logOutput.find("result=CHECK_REQUIRED")!=std::string::npos);
 assert(queued.empty());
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
 level.campaignCount=0;
 tokens={"{","shortname","bad","maps","a;b;c;d;e;f;g;h;i;j;k","type","wolfmp","}",
 "{","maps","map0;map1;map3","type","wolfmp","shortname","valid","mapTC","1","2","}",
 "{","shortname","VALID","maps","other","type","wolfmp","}",
 "{","shortname","unfinished","maps","map3"};
 assert(G_LoadCampaignsFromFile("scripts/test.campaign"));
 assert(level.campaignCount==1 && !strcmp(g_campaigns[0].shortname,"valid"));
 assert(g_campaigns[0].mapCount==3);
 assert(G_ResolveCampaignSlot421(g_campaigns[0],"map1",0)==1);
 assert(G_ResolveCampaignSlot421(g_campaigns[0],"map9",0)==-1);
 strcpy(g_campaigns[0].mapnames[2],"map1");
 assert(G_ResolveCampaignSlot421(g_campaigns[0],"map1",0)==-1);
 assert(G_ResolveCampaignSlot421(g_campaigns[0],"map1",2)==2);
 tokens={"{","shortname","unsafe","maps","../map","type","wolfmp","}"};
 assert(!G_LoadCampaignsFromFile("scripts/test.campaign") && level.campaignCount==1);
 tokens={"{","shortname","badTC","maps","map0","mapTC","1","}"};
 assert(!G_LoadCampaignsFromFile("scripts/test.campaign") && level.campaignCount==1);
}
'''
        with tempfile.TemporaryDirectory() as work:
            cpp = pathlib.Path(work) / "test.cpp"
            exe = pathlib.Path(work) / "test"
            cpp.write_text(stub + helpers + parser + slots + recovery + diag + test)
            subprocess.run(["g++", "-std=c++17", str(cpp), "-o", str(exe)], check=True)
            subprocess.run([str(exe)], check=True)

if __name__ == "__main__":
    unittest.main()
