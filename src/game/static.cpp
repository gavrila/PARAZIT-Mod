/*
 * We must guarantee the order of initialization for certain static objects.
 * In order to do that, all objects with any such requirements are placed in
 * this central file.
 */

#include <bgame/impl.h>
#include <base/static.cpp.inc>

///////////////////////////////////////////////////////////////////////////////
//                       
//   _____   ____ _ _ __ 
//  / __\ \ / / _` | '__|
// | (__ \ V / (_| | |   
//  \___| \_/ \__,_|_|   
//                       
///////////////////////////////////////////////////////////////////////////////

namespace cvar {
    list<Cvar*> Cvar::REGISTRY;
    list<Cvar*> Cvar::UPDATE;

///////////////////////////////////////////////////////////////////////////////
//                                     _     _           _       
//   _____   ____ _ _ __   _ _    ___ | |__ (_) ___  ___| |_ ___ 
//  / __\ \ / / _` | '__| (_|_)  / _ \| '_ \| |/ _ \/ __| __/ __|
// | (__ \ V / (_| | |     _ _  | (_) | |_) | |  __/ (__| |_\__ |
//  \___| \_/ \__,_|_|    (_|_)  \___/|_.__// |\___|\___|\__|___/
//                                        |__/                   
///////////////////////////////////////////////////////////////////////////////

namespace objects {
    Cvar bg_cpu ( "sv_cpu", "", CVAR_ROM );

    Cvar bg_dynamiteTime    ( "g_dynamiteTime",   "30", CVAR_PARAZITINFO );
    Cvar bg_glow            ( "g_glow",           "0",  CVAR_PARAZITINFO );
    Cvar bg_misc            ( "g_misc",           "0",  CVAR_PARAZITINFO );
    Cvar bg_panzerWar       ( "g_panzerWar",      "0",  CVAR_PARAZITINFO );
    Cvar bg_poisonSyringes  ( "g_poisonSyringes", "0",  CVAR_PARAZITINFO );
    Cvar bg_skills          ( "g_skills",         "0",  CVAR_PARAZITINFO );
    Cvar bg_sniperWar       ( "g_sniperWar",      "0",  CVAR_PARAZITINFO );
    Cvar bg_weapons         ( "g_weapons",        "0",  CVAR_PARAZITINFO );
    Cvar bg_wolfrof         ( "g_wolfrof",        "0",  CVAR_PARAZITINFO );

    Cvar bg_maxEngineers    ( "team_maxEngineers","-1", CVAR_PARAZITINFO );
    Cvar bg_maxMedics       ( "team_maxMedics",   "-1", CVAR_PARAZITINFO );
    Cvar bg_maxFieldOps     ( "team_maxFieldOps", "-1", CVAR_PARAZITINFO );
    Cvar bg_maxCovertOps    ( "team_maxCovertOps","-1", CVAR_PARAZITINFO );

    Cvar bg_maxFlamers      ( "team_maxFlamers",  "-1", CVAR_PARAZITINFO );
    Cvar bg_maxPanzers      ( "team_maxPanzers",  "-1", CVAR_PARAZITINFO );
    Cvar bg_maxMG42s        ( "team_maxMG42s",    "-1", CVAR_PARAZITINFO );
    Cvar bg_maxMortars      ( "team_maxMortars",  "-1", CVAR_PARAZITINFO );
    Cvar bg_maxGrenLaunchers( "team_maxGrenLaunchers", "-1", CVAR_PARAZITINFO );
    Cvar bg_maxM97s         ( "team_maxM97s",     "-1", CVAR_PARAZITINFO );

    Cvar bg_sk5_battle    ( "g_sk5_battle",    "1",    CVAR_PARAZITINFO );
    Cvar bg_sk5_lightweap ( "g_sk5_lightweap", "1",    CVAR_PARAZITINFO );
    Cvar bg_sk5_cvops     ( "g_sk5_cvops",     "7",    CVAR_PARAZITINFO );
    Cvar bg_sk5_eng       ( "g_sk5_eng",       "127",  CVAR_PARAZITINFO );
    Cvar bg_sk5_fdops     ( "g_sk5_fdops",     "3",    CVAR_PARAZITINFO );
    Cvar bg_sk5_medic     ( "g_sk5_medic",     "243",  CVAR_PARAZITINFO );
    Cvar bg_sk5_soldier   ( "g_sk5_soldier",   "7",    CVAR_PARAZITINFO );

    Cvar bg_bulletmode    ( "g_bulletmode",    "0",    CVAR_PARAZITINFO );
    Cvar bg_hitmode       ( "g_hitmode",       "0",    CVAR_PARAZITINFO );

    Cvar bg_ammoUnlimited      ( "g_ammoUnlimited",      "0", CVAR_PARAZITINFO );
    Cvar bg_ammoFireDelayNudge ( "g_ammoFireDelayNudge", "0", CVAR_PARAZITINFO );
    Cvar bg_ammoNextDelayNudge ( "g_ammoNextDelayNudge", "0", CVAR_PARAZITINFO );

    Cvar bg_covertops          ( "g_covertops",          "0", CVAR_ARCHIVE | CVAR_PARAZITINFO );

    Cvar bg_fixedphysics       ( "g_fixedphysics",        "1",   CVAR_PARAZITINFO );
    Cvar bg_fixedphysicsfps    ( "g_fixedphysicsfps",     "125", CVAR_PARAZITINFO );

    Cvar bg_proneDelay         ( "g_proneDelay",          "0",   CVAR_PARAZITINFO );

    Cvar bg_sniperBreath      ( "g_parazitSniperBreath", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO );
    Cvar bg_doubleJump         ( "g_doubleJump",          "0",   CVAR_PARAZITINFO );
    Cvar bg_djHeight           ( "g_djHeight",            "1.4", CVAR_PARAZITINFO );
    Cvar bg_weaponsenable      ( "g_weaponsenable",       "0",   CVAR_PARAZITINFO );

    // g_noReload and g_noCharge are synced via CVAR_PARAZITINFO for bgame use
    Cvar g_noReload            ( "g_noReload",            "0",   CVAR_PARAZITINFO );
    Cvar g_noCharge            ( "g_noCharge",            "0",   CVAR_PARAZITINFO );

    // 4.2.0 Dual Weapons policy (mirrored to prediction through PARAZITINFO2).
    Cvar parazitDualWeapons      ( "g_parazitDualWeapons",      "0",   CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualWeaponTypes  ( "g_parazitDualWeaponTypes",  "31",  CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualAllClasses   ( "g_parazitDualAllClasses",   "0",   CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualFireMode     ( "g_parazitDualFireMode",     "0",   CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualClassMask    ( "g_parazitDualClassMask",    "31",  CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualTeamMode     ( "g_parazitDualTeamMode",     "0",   CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualAmmo         ( "g_parazitDualAmmo",         "100", CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualDamage       ( "g_parazitDualDamage",       "100", CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualRecoil       ( "g_parazitDualRecoil",       "100", CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualReload       ( "g_parazitDualReload",       "100", CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualFriendlyFire ( "g_parazitDualFriendlyFire", "1",   CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualPickup       ( "g_parazitDualPickup",       "1",   CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );
    Cvar parazitDualDrop         ( "g_parazitDualDrop",         "1",   CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_PARAZITINFO );

    Cvar gameState( "gameState", "-1", CVAR_WOLFINFO | CVAR_ROM );

///////////////////////////////////////////////////////////////////////////////

    Cvar g_admin    ( "g_admin",    "", CVAR_ARCHIVE | CVAR_LATCH );
    Cvar g_adminLog ( "g_adminLog", "admin.log", CVAR_ARCHIVE, AdminLog::cvarCallback );

    Cvar g_bulletmodeDebug     ( "g_bulletmodeDebug",     "0", 0, NULL );
    Cvar g_bulletmodeReference ( "g_bulletmodeReference", "1", 0, NULL );
    Cvar g_bulletmodeTrail     ( "g_bulletmodeTrail",     "0", 0, AbstractBulletModel::cvarTrail );

    Cvar g_hitmodeAntilag      ( "g_hitmodeAntilag",     "800", 0, AbstractHitModel::cvarAntilag );
    Cvar g_hitmodeAntilagLerp  ( "g_hitmodeAntilagLerp",   "1", 0, AbstractHitModel::cvarAntilagLerp );
    Cvar g_hitmodeDebug        ( "g_hitmodeDebug",         "0", 0, NULL );
    Cvar g_hitmodeFat          ( "g_hitmodeFat",           "0", 0, AbstractHitModel::cvarFat );
    Cvar g_hitmodeGhosting     ( "g_hitmodeGhosting",      "0", 0, AbstractHitModel::cvarGhosting );
    Cvar g_hitmodeReference    ( "g_hitmodeReference",     "1", 0, NULL );
    Cvar g_hitmodeZone         ( "g_hitmodeZone",          "1", 0, AbstractHitModel::cvarZone );

    Cvar g_przacEnable             ( "przac_enable",             "1",              CVAR_ARCHIVE | CVAR_PARAZITINFO );
    Cvar g_przacScreenshotQuality  ( "przac_screenshotQuality",  "85",             CVAR_ARCHIVE );
    Cvar g_przacScreenshotPath     ( "przac_screenshotPath",     "przac/screenshots/", CVAR_ARCHIVE );
    Cvar g_przacCheckCvars         ( "przac_checkCvars",         "1",              CVAR_ARCHIVE );
    Cvar g_przacCheckWallhack      ( "przac_checkWallhack",      "1",              CVAR_ARCHIVE | CVAR_PARAZITINFO );
    Cvar g_przacAutoBan            ( "przac_autoBan",            "0",              CVAR_ARCHIVE );
    Cvar g_przacAutoKick           ( "przac_autoKick",           "1",              CVAR_ARCHIVE );
    Cvar g_przacLogFile            ( "przac_logFile",            "przac/przac.log",  CVAR_ARCHIVE );
    Cvar g_przacHeartbeatTimeout   ( "przac_heartbeatTimeout",   "60000",          CVAR_ARCHIVE );
    Cvar g_przacCvarFile           ( "przac_cvarFile",           "przac/przac_cvars.cfg", CVAR_ARCHIVE );
    Cvar g_przacCheatFile          ( "przac_cheatFile",          "przac/przac_cheats.cfg", CVAR_ARCHIVE );
    
    // PRZAC Feature toggles (synced to client so they don't send useless data)
    Cvar g_przacModuleScan         ( "przac_moduleScan",         "1",              CVAR_ARCHIVE | CVAR_PARAZITINFO );
    Cvar g_przacMemoryScan         ( "przac_memoryScan",         "0",              CVAR_ARCHIVE | CVAR_PARAZITINFO );
    Cvar g_przacAntiTamper         ( "przac_antiTamper",         "1",              CVAR_ARCHIVE | CVAR_PARAZITINFO );
    Cvar g_przacCheckSpeedhack     ( "przac_checkSpeedhack",     "0",              CVAR_ARCHIVE );
    
    // PRZAC CVAR Scanner CVARs
    Cvar g_przacCvarScan           ( "przac_cvarScan",           "0",              CVAR_ARCHIVE );
    Cvar g_przacCvarScanWait       ( "przac_cvarScanWait",       "10000",          CVAR_ARCHIVE );
    Cvar g_przacCvarScanDelay      ( "przac_cvarScanDelay",      "750",            CVAR_ARCHIVE );
    Cvar g_przacCvarScanInterval   ( "przac_cvarScanInterval",   "300000",         CVAR_ARCHIVE );
    Cvar g_przacCvarScanMaxWarnings( "przac_cvarScanMaxWarnings","1",              CVAR_ARCHIVE );
    
    // PRZAC Config Files
    Cvar g_przacForceCvarFile      ( "przac_forceCvarFile",      "przac/przac_forcecvar.cfg", CVAR_ARCHIVE );
    Cvar g_przacCheatCvarFile      ( "przac_cheatCvarFile",      "przac/przac_cvarscan.cfg",  CVAR_ARCHIVE );
    Cvar g_przacCheatDbFile        ( "przac_cheatDbFile",        "przac/przac_cheats.cfg",    CVAR_ARCHIVE );
    Cvar g_przacMd5File            ( "przac_md5File",            "przac/przac_md5.cfg",       CVAR_ARCHIVE );
    Cvar g_przacLogRetentionDays   ( "przac_logRetentionDays",   "30",                        CVAR_ARCHIVE );
    Cvar g_parazitNotifyAssist     ( "g_parazitNotifyAssist",     "1",                         CVAR_ARCHIVE );
    Cvar g_parazitNotifyMultikill  ( "g_parazitNotifyMultikill",  "1",                         CVAR_ARCHIVE );
    Cvar g_parazitNotifyStreak     ( "g_parazitNotifyStreak",     "1",                         CVAR_ARCHIVE );
    Cvar g_parazitNotifyFirstBlood ( "g_parazitNotifyFirstBlood", "1",                         CVAR_ARCHIVE );

    // Profile 2.0 persistent-statistics extensions (disabled unless g_parazitPersistentStats is enabled).
    Cvar g_parazitMatchHistoryLimit( "g_parazitMatchHistoryLimit", "200",                        CVAR_ARCHIVE );
    Cvar g_parazitAchKills1        ( "g_parazitAchKills1",         "100",                        CVAR_ARCHIVE );
    Cvar g_parazitAchKills2        ( "g_parazitAchKills2",         "500",                        CVAR_ARCHIVE );
    Cvar g_parazitAchKills3        ( "g_parazitAchKills3",         "1000",                       CVAR_ARCHIVE );
    Cvar g_parazitAchHeadshots     ( "g_parazitAchHeadshots",      "50",                         CVAR_ARCHIVE );
    Cvar g_parazitAchAssists       ( "g_parazitAchAssists",        "25",                         CVAR_ARCHIVE );
    Cvar g_parazitAchWins          ( "g_parazitAchWins",           "25",                         CVAR_ARCHIVE );
    Cvar g_parazitAchKillstreak    ( "g_parazitAchKillstreak",     "5",                          CVAR_ARCHIVE );
    Cvar g_parazitAchPlaytimeHours ( "g_parazitAchPlaytimeHours",  "10",                         CVAR_ARCHIVE );
    Cvar g_parazitAchPrestige      ( "g_parazitAchPrestige",       "1",                          CVAR_ARCHIVE );

    Cvar g_maxLandmines ( "team_maxLandmines", "10" );
    Cvar g_maxTripmines ( "team_maxTripmines", "3" );
    Cvar g_shutdownExit ( "g_shutdownExit",    "0" );
    Cvar g_snap         ( "g_snap",            "7" );
    Cvar g_warmup       ( "g_warmup",          "60", 0, cb_g_warmup );

    Cvar g_kickMessage    ( "g_kickMessage",    "You have been kicked for ^G$TIME^*." );
    Cvar g_kickTime       ( "g_kickTime",       "2m", CVAR_PARAZITCB_INIT, cb_g_kickTime );
    Cvar g_protestMessage ( "g_protestMessage", "Visit ^/www.myserver.com^* to file a protest" );

    Cvar sv_tempBanMessage( "sv_tempBanMessage", "", CVAR_ROM );

    Cvar g_test( "g_test", "0", 0, NULL );  // TODO: nuke when done with scale testing
} // namespace objects

///////////////////////////////////////////////////////////////////////////////

} // namespace cvar

///////////////////////////////////////////////////////////////////////////////
//  ____       _       _ _                 
// |  _ \ _ __(_)_   _(_) | ___  __ _  ___ 
// | |_) | '__| \ \ / / | |/ _ \/ _` |/ _ |
// |  __/| |  | |\ V /| | |  __/ (_| |  __/
// |_|   |_|  |_| \_/ |_|_|\___|\__, |\___|
//                              |___/      
///////////////////////////////////////////////////////////////////////////////

PrivilegeSet PrivilegeSet::REGISTRY;

namespace priv {
    namespace pseudo {
        const Privilege
            all       ( Privilege::TYPE_PSEUDO, "all" ),
            behaviors ( Privilege::TYPE_PSEUDO, "behaviors" ),
            commands  ( Privilege::TYPE_PSEUDO, "commands" );
    } // namespace pseudo

    namespace base {
        const Privilege 
            adminChat       ( Privilege::TYPE_BEHAVIORAL, "adminChat" ),
            reportReview    ( Privilege::TYPE_BEHAVIORAL, "reportReview" ),
            evidenceReview  ( Privilege::TYPE_BEHAVIORAL, "evidenceReview" ),
            balanceImmunity ( Privilege::TYPE_BEHAVIORAL, "balanceImmunity" ),
            banPermanent    ( Privilege::TYPE_BEHAVIORAL, "banPermanent" ), 
            censorImmunity  ( Privilege::TYPE_BEHAVIORAL, "censorImmunity" ),
            commandChat     ( Privilege::TYPE_BEHAVIORAL, "commandChat" ),
            commandSilent   ( Privilege::TYPE_BEHAVIORAL, "commandSilent" ),
            inactivity      ( Privilege::TYPE_BEHAVIORAL, "inactivity" ),
            reasonNone      ( Privilege::TYPE_BEHAVIORAL, "reasonNone" ),
            specChat        ( Privilege::TYPE_BEHAVIORAL, "specChat" ),
            voteAny         ( Privilege::TYPE_BEHAVIORAL, "voteAny" ),
            voteImmunity    ( Privilege::TYPE_BEHAVIORAL, "voteImmunity" );
    } // namespace base
} // namespace priv

///////////////////////////////////////////////////////////////////////////////
//                     _ 
//   ___ _ __ ___   __| |
//  / __| '_ ` _ \ / _` |
// | (__| | | | | | (_| |
//  \___|_| |_| |_|\__,_|
//                      
///////////////////////////////////////////////////////////////////////////////

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

InlineText AbstractCommand::_ovalue;

///////////////////////////////////////////////////////////////////////////////

namespace {
    // cross-platform compatible shared-library static init function
    class Init0 {
    public:
        Init0() {
            AbstractCommand::_ovalue = xcvalue;
            AbstractCommand::_ovalue.prefixOutside = '[';
            AbstractCommand::_ovalue.suffixOutside = ']';
        }
    } init0;
} // namespace anonymous

///////////////////////////////////////////////////////////////////////////////

Registry registry;

///////////////////////////////////////////////////////////////////////////////

namespace builtins {
    Aa               aa;
    AntiRush         antirush;
    Vpn              vpn;
    VpnCheck         vpnCheck;
    Whitelist        whitelist;
    Blacklist        blacklist;
    NguidList        nguidList;
    About            about;
    AddXp            addXp;
    AdminTest        adminTest;
    AdminAudit       adminAudit;
    Ban              ban;
    BanInfo          banInfo;
    BanList          banList;
    BanUser          banUser;
    CancelVote       cancelVote;
    Chicken          chicken;
    CrazyGravity     crazygravity;
    CryBaby          crybaby;
    DbLoad           dbLoad;
    DbSave           dbSave;
    Disorient        disorient;
    FTime            ftime;
    Finger           finger;
    Fling            fling;
    Flinga           flinga;
    Freeze           freeze;
    Glow             glow;
    Help             help;
    PrzacScreenshot   przacScreenshot;
    PrzacScreenshotAll przacScreenshotAll;
    PrzacStatus       przacStatus;
    PrzacReload       przacReload;
    Kick             kick;
    Launch           launch;
    Launcha          launcha;
    LevAdd           levAdd;
    LevDelete        levDelete;
    LevEdit          levEdit;
    LevInfo          levInfo;
    LevList          levList;
    ListPlayers      listPlayers;
    Lock             lock;
    Lol              lol;
    LsPlayers        lsPlayers;
    Mute             mute;
    News             news;
    NextMap          nextMap;
    Nospam           nospam;
    Orient           orient;
    Page             page;
    Pants            pants;
    PanzerWar        panzerwar;
    Pause            pause;
    Pip              pip;
    Pop              pop;
    PutTeam          putTeam;
    Rename           rename;
    Records          records;
    Reset            reset;
    ResetXp          resetXp;
    ResetmyXp        resetmyXp;
    Restart          restart;
    Revive           revive;
    Seen             seen;
    SetLevel         setLevel;
    SetXp            setXp;
    Shake            shake;
    Shuffle          shuffle;
    Slap             slap;
    Smite            smite;
    SniperWar        sniperwar;
    Spec             spec;
    Spec999          spec999;
    Splat            splat;
    Splata           splata;
    Stats            stats;
    Status           status;
    Swap             swap;
    Throw            throw_;
    Throwa           throwa;
    Time             time;
    Unban            unban;
    Unfreeze         unfreeze;
    Unlock           unlock;
    Unmute           unmute;
    Unnospam         unnospam;
    Unpause          unpause;
    Uptime           uptime;
    UserDelete       userDelete;
    UserEdit         userEdit;
    UserInfo         userInfo;
    UserList         userList;
} // namespace builtin

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd

///////////////////////////////////////////////////////////////////////////////

// Constructed after cmd::registry in this translation unit so the destructor
// runs before the registry map is destroyed during static destruction.
CustomCommandDB customCommandDB;
