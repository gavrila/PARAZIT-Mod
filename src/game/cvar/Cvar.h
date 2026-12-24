#ifndef GAME_CVAR_CVAR_H
#define GAME_CVAR_CVAR_H

///////////////////////////////////////////////////////////////////////////////

namespace objects {
    extern Cvar g_admin;
    extern Cvar g_adminLog;

    extern Cvar g_bulletmodeDebug;
    extern Cvar g_bulletmodeReference;
    extern Cvar g_bulletmodeTrail;

    extern Cvar g_hitmodeAntilag;
    extern Cvar g_hitmodeAntilagLerp;
    extern Cvar g_hitmodeDebug;
    extern Cvar g_hitmodeFat;
    extern Cvar g_hitmodeGhosting;
    extern Cvar g_hitmodeReference;
    extern Cvar g_hitmodeZone;

    extern Cvar g_przacEnable;
    extern Cvar g_przacScreenshotQuality;
    extern Cvar g_przacScreenshotPath;
    extern Cvar g_przacCheckCvars;
    extern Cvar g_przacCheckWallhack;
    extern Cvar g_przacAutoBan;
    extern Cvar g_przacAutoKick;
    extern Cvar g_przacLogFile;
    extern Cvar g_przacHeartbeatTimeout;
    extern Cvar g_przacCvarFile;
    extern Cvar g_przacCheatFile;
    
    extern Cvar g_przacModuleScan;
    extern Cvar g_przacMemoryScan;
    extern Cvar g_przacAntiTamper;
    extern Cvar g_przacCheckSpeedhack;
    
    extern Cvar g_przacCvarScan;
    extern Cvar g_przacCvarScanWait;
    extern Cvar g_przacCvarScanDelay;
    extern Cvar g_przacCvarScanInterval;
    extern Cvar g_przacCvarScanMaxWarnings;
    
    extern Cvar g_przacForceCvarFile;
    extern Cvar g_przacCheatCvarFile;
    extern Cvar g_przacCheatDbFile;
    extern Cvar g_przacMd5File;
    extern Cvar g_przacLogRetentionDays;

    extern Cvar g_kickMessage;
    extern Cvar g_kickTime;
    extern Cvar g_protestMessage;

    extern Cvar g_maxLandmines;
    extern Cvar g_maxTripmines;
    extern Cvar g_snap;
    extern Cvar g_shutdownExit;
    extern Cvar g_warmup;

    extern Cvar sv_tempBanMessage;

    extern Cvar g_test; // TODO: nuke when done with scale testing
} // namespace objects

///////////////////////////////////////////////////////////////////////////////

#endif // GAME_CVAR_CVAR_H
