# PARAZIT 4.2.0 CVAR reference

Generated from 679 server registrations, 526 client registrations and 87 PRZAC policy entries.
Full descriptions and defaults are in `docs/SERVER_CVARS.md` and `docs/CLIENT_CVARS.md`.

## Public server CVARs

| CVAR | Compiled default | Shipped | Description |
| --- | --- | --- | --- |
| `fraglimit` | `0` | `0` | Kill limit for game modes that use it; 0 disables the limit. |
| `g_admin` | `` | `1` | Admin command system; set to 1 to enable (!help, !levedit, etc.). |
| `g_adminChat` | `1` | `1` | enables admin chat visibility for privileged players. |
| `g_adminLog` | `admin.log` | `admin.log` | set filename used for admin command logging. |
| `g_airstrikeCooldown` | `0` | `10` | Per-player delay in seconds between airstrike marker throws (0: disabled, maximum: 300). |
| `g_alliedmaxlives` | `0` | `0` | sets maximum number of lives for Allied players. |
| `g_allowDropWeapon` | `0` | `1` | allow players to drop their primary weapon. |
| `g_allowShareClip` | `1` | `1` | Allow players to share a full spare magazine with a nearby teammate who can use it (0: off, 1: on). |
| `g_altStopwatchMode` | `0` | `0` | enable/disable alternative stopwatch gametype. |
| `g_ammoFireDelayNudge` | `0` | `0` | adjusts the fire delay for weapons in milliseconds. |
| `g_ammoNextDelayNudge` | `0` | `0` | adjusts the next-shot delay for weapons in milliseconds. |
| `g_ammoRechargeTime` | `60000` | `10000` | set time interval between ammo-pack cabinet respawns. |
| `g_ammoUnlimited` | `0` | `0` | enables unlimited ammunition for all weapons. |
| `g_antirush` | `0` | `0` | 0 = off; 1 = legacy name rules; 2 = native Antirush. See ANTIRUSH.md. |
| `g_antirushTime` | `30` | `30` | Protection seconds for legacy mode 1 only. Mode 2 uses antirush/antirush.cfg. |
| `g_antiwarp` | `1` | `1` | enable/set bitflags for antiwarp functionality. |
| `g_artilleryCooldown` | `0` | `10` | Per-player delay in seconds between accepted artillery calls (0: disabled, maximum: 300). |
| `g_artilleryHints` | `1` | `1` | enable friendly artillery zone warnings. |
| `g_autoFireteams` | `1` | `1` | enables/disables automatic fireteam placement. |
| `g_axismaxlives` | `0` | `0` | sets maximum number of lives for Axis players. |
| `g_banIPs` | `` | `` | Legacy IP filter list. Keep local administrative values private. |
| `g_bannerLocation` | `0` | `1` | set banner location. |
| `g_banners` | `0` | `6` | set number of banners to display. |
| `g_bannerTime` | `5` | `25` | set the duration of display for each banner. |
| `g_bluelimbotime` | `30000` | `30000` | the amount of time between Allied team respawns. |
| `g_bulletmode` | `0` | `0` | set active bulletmode. |
| `g_bulletmodeDebug` | `0` | `0` | set bitflags for bulletmode debugging. |
| `g_bulletmodeReference` | `1` | `1` | set reference bulletmode for comparison. |
| `g_bulletmodeTrail` | `0` | `0` | set maximum number of bullet trails to render. |
| `g_campaignFile` | `` | `` | set campaign filename. |
| `g_canisterKick` | `0` | `1` | Enable kicking eligible grenades, loose dynamite, smoke/gas canisters, and bombs (0: off, 1: on). |
| `g_canisterKickDistance` | `250` | `250` | Projectile kick speed, clamped to 50-1000. |
| `g_canisterKickOwner` | `0` | `0` | Transfer eligible projectile ownership to the kicker (0: off, 1: on). Hand grenades always retain their original owner. |
| `g_censor` | `0` | `0` | enable/disable word-censor feature. |
| `g_censorPenalty` | `0` | `0` | set bitflags for censorship penalties. |
| `g_classChange` | `0` | `1` | enables/disables friendly corpse class tealing. |
| `g_classesMaxHP` | `0 0 0 0 0` | `0 0 0 0 0` | override maximum HP per player class. |
| `g_complaintlimit` | `6` | `6` | sets the maximum number of complaints a player can receive per map. |
| `g_countryflags` | `1` | `1` | enables country flag display next to player names. |
| `g_covertops` | `0` | `63` | set bitflags for covertops behavior. |
| `g_covertopsChargeTime` | `30000` | `30000` | set amount of time for covertops to recharge. |
| `g_customVotes` | `` | `` | Comma-separated preset names for /callvote custom NAME. Use lowercase letters, digits, underscores or hyphens (1-32 characters). Only allow trusted server files under votes/NAME.cfg. Empty disables custom presets. |
| `g_damageweapons` | `0` | `1` | controls weapon damage modifications. |
| `g_damagexp` | `0` | `0` | enables XP for weapons damage awarded based on damage inflicted. |
| `g_debugAlloc` | `0` | `0` | enables debugging of the game's server stack. |
| `g_debugMove` | `0` | `0` | enables debug information for player movement. |
| `g_debugSkills` | `0` | `0` | enables debugging of the skills system. |
| `g_defaultSkills` | `` | `0 0 0 0 0 0 0` | Optional starting skill levels; leave empty for the built-in defaults. |
| `g_disableComplaints` | `0` | `0` | disables fiendly death complaints for certain weapons. |
| `g_djHeight` | `1.4` | `1.4` | set double jump height multiplier. |
| `g_doubleJump` | `0` | `0` | toggle double jump. |
| `g_doWarmup` | `0` | `0` | Enable warmup handling before a match. |
| `g_dragCorpse` | `0` | `1` | enables corpse dragging. |
| `g_dropAmmo` | `0` | `5` | enables ammo crate drops on field ops death. |
| `g_dropHealth` | `0` | `5` | enables heath pack drops on medic death. |
| `g_dropObj` | `0` | `1` | set how many times per life a player can drop an objective. |
| `g_dualSMG` | `0` | `1` | enables dual SMG akimbo weapons. |
| `g_dynamiteTime` | `30` | `30` | sets the timer for dynamite in seconds. |
| `g_enforcemaxlives` | `1` | `1` | enables player tracking to enforce max lives between connects. |
| `g_engineerChargeTime` | `30000` | `30000` | set amount of time for engineer to recharge. |
| `g_engineers` | `0` | `63` | set bitflags for engineer behavior. |
| `g_fastres` | `0` | `0` | enables fast player revives. |
| `g_fear` | `0` | `0` | awards a kill to on attacker if their victim suicides. |
| `g_filterBan` | `1` | `1` | filters players joining the server. |
| `g_filtercams` | `0` | `0` | removes players from camera views. |
| `g_fixedphysics` | `1` | `1` | enable/disable physics corrections. |
| `g_fixedphysicsfps` | `125` | `125` | sets the emulated FPS used for fixed physics. |
| `g_forcerespawn` | `0` | `0` | forces a player to go into limbo after a specified amount of time. |
| `g_friendlyFire` | `1` | `1` | set bitflags for friendly fire behavior. |
| `g_gametype` | `4` | `4` | set general mode of gameplay. |
| `g_glow` | `0` | `0` | makes all players emit a colored glow. |
| `g_goomba` | `0` | `0` | enables damage from above. |
| `g_gravity` | `800` | `800` | sets the amount of gravity. |
| `g_headshot` | `0` | `0` | set bitflags for headshot beahvior. |
| `g_healthRechargeTime` | `10000` | `10000` | set time interval between ammo-pack cabinet respawns. |
| `g_heavyWeaponRestriction` | `100` | `100` | sets a limit of heavy weapons that can be used at once per team. |
| `g_hitmode` | `0` | `0` | set active hitmode. |
| `g_hitmodeAntilag` | `800` | `800` | set maximum amount of antilag in milliseconds. |
| `g_hitmodeAntilagLerp` | `1` | `1` | enable/disable antilag lerping. |
| `g_hitmodeDebug` | `0` | `0` | set bitflags for hitmode debugging. |
| `g_hitmodeFat` | `0` | `0` | set increased torso-box size in inches. |
| `g_hitmodeGhosting` | `0` | `0` | set lifetime of hit ghosting in milliseconds. |
| `g_hitmodeReference` | `1` | `1` | set reference hitmode for comparison. |
| `g_hitmodeZone` | `1` | `1` | set zone for debugging. |
| `g_hudAnnouncementAlignment` | `0` | `0` | 0 automatic, 1 left, 2 center, 3 right. |
| `g_hudAnnouncementDuration` | `0` | `0` | Advanced lifetime 0 original or 1-15000 ms. |
| `g_hudAnnouncementEnabled` | `1` | `1` | 1 visible, 0 hide category from HUD. |
| `g_hudAnnouncementLineSpacing` | `0` | `0` | Advanced row stride in virtual pixels, 0 automatic or 1-48. |
| `g_hudAnnouncementMaxLines` | `0` | `0` | Advanced maximum lines 0 original or 1-20. |
| `g_hudAnnouncementOpacity` | `100` | `100` | Advanced message alpha, 0-100 percent. |
| `g_hudAnnouncementPosition` | `0` | `0` | 0 original renderer; 1-9 screen anchors; 10 custom percentages. |
| `g_hudAnnouncementScale` | `100` | `100` | Advanced text and icon scale, 25-200 percent. |
| `g_hudAnnouncementX` | `50` | `50` | Custom horizontal anchor 0-100 percent. |
| `g_hudAnnouncementY` | `50` | `50` | Custom vertical anchor 0-100 percent. |
| `g_hudCenterPrintAlignment` | `0` | `0` | 0 automatic, 1 left, 2 center, 3 right. |
| `g_hudCenterPrintDuration` | `0` | `0` | Advanced lifetime 0 original or 1-15000 ms. |
| `g_hudCenterPrintEnabled` | `1` | `1` | 1 visible, 0 hide category from HUD. |
| `g_hudCenterPrintLineSpacing` | `0` | `0` | Advanced row stride in virtual pixels, 0 automatic or 1-48. |
| `g_hudCenterPrintMaxLines` | `0` | `0` | Advanced maximum lines 0 original or 1-20. |
| `g_hudCenterPrintOpacity` | `100` | `100` | Advanced message alpha, 0-100 percent. |
| `g_hudCenterPrintPosition` | `0` | `0` | 0 original renderer; 1-9 screen anchors; 10 custom percentages. |
| `g_hudCenterPrintScale` | `100` | `100` | Advanced text and icon scale, 25-200 percent. |
| `g_hudCenterPrintX` | `50` | `50` | Custom horizontal anchor 0-100 percent. |
| `g_hudCenterPrintY` | `50` | `50` | Custom vertical anchor 0-100 percent. |
| `g_hudChatAlignment` | `0` | `0` | 0 automatic, 1 left, 2 center, 3 right. |
| `g_hudChatDuration` | `0` | `0` | Advanced lifetime 0 original or 1-15000 ms. |
| `g_hudChatEnabled` | `1` | `1` | 1 visible, 0 hide category from HUD. |
| `g_hudChatLineSpacing` | `0` | `0` | Advanced row stride in virtual pixels, 0 automatic or 1-48. |
| `g_hudChatMaxLines` | `0` | `0` | Advanced maximum lines 0 original or 1-20. |
| `g_hudChatOpacity` | `100` | `100` | Advanced message alpha, 0-100 percent. |
| `g_hudChatPosition` | `0` | `0` | 0 original renderer; 1-9 screen anchors; 10 custom percentages. |
| `g_hudChatScale` | `100` | `100` | Advanced text and icon scale, 25-200 percent. |
| `g_hudChatX` | `50` | `50` | Custom horizontal anchor 0-100 percent. |
| `g_hudChatY` | `50` | `50` | Custom vertical anchor 0-100 percent. |
| `g_hudGameNotificationAlignment` | `0` | `0` | 0 automatic, 1 left, 2 center, 3 right. |
| `g_hudGameNotificationDuration` | `0` | `0` | Advanced lifetime 0 original or 1-15000 ms. |
| `g_hudGameNotificationEnabled` | `1` | `1` | 1 visible, 0 hide category from HUD. |
| `g_hudGameNotificationLineSpacing` | `0` | `0` | Advanced row stride in virtual pixels, 0 automatic or 1-48. |
| `g_hudGameNotificationMaxLines` | `0` | `0` | Advanced maximum lines 0 original or 1-20. |
| `g_hudGameNotificationOpacity` | `100` | `100` | Advanced message alpha, 0-100 percent. |
| `g_hudGameNotificationPosition` | `0` | `0` | 0 original renderer; 1-9 screen anchors; 10 custom percentages. |
| `g_hudGameNotificationScale` | `100` | `100` | Advanced text and icon scale, 25-200 percent. |
| `g_hudGameNotificationX` | `50` | `50` | Custom horizontal anchor 0-100 percent. |
| `g_hudGameNotificationY` | `50` | `50` | Custom vertical anchor 0-100 percent. |
| `g_hudKillFeedAlignment` | `0` | `0` | 0 automatic, 1 left, 2 center, 3 right. |
| `g_hudKillFeedDuration` | `0` | `0` | Advanced lifetime 0 original or 1-15000 ms. |
| `g_hudKillFeedEnabled` | `1` | `1` | 1 visible, 0 hide category from HUD. |
| `g_hudKillFeedLineSpacing` | `0` | `0` | Advanced row stride in virtual pixels, 0 automatic or 1-48. |
| `g_hudKillFeedMaxLines` | `0` | `0` | Advanced maximum lines 0 original or 1-20. |
| `g_hudKillFeedOpacity` | `100` | `100` | Advanced message alpha, 0-100 percent. |
| `g_hudKillFeedPosition` | `0` | `0` | 0 original renderer; 1-9 screen anchors; 10 custom percentages. |
| `g_hudKillFeedScale` | `100` | `100` | Advanced text and icon scale, 25-200 percent. |
| `g_hudKillFeedX` | `50` | `50` | Custom horizontal anchor 0-100 percent. |
| `g_hudKillFeedY` | `50` | `50` | Custom vertical anchor 0-100 percent. |
| `g_hudMessageMode` | `0` | `0` | 0 local/legacy, 1 server defaults with local preference, 2 enforce server layout. |
| `g_hudObjectiveAlignment` | `0` | `0` | 0 automatic, 1 left, 2 center, 3 right. |
| `g_hudObjectiveDuration` | `0` | `0` | Advanced lifetime 0 original or 1-15000 ms. |
| `g_hudObjectiveEnabled` | `1` | `1` | 1 visible, 0 hide category from HUD. |
| `g_hudObjectiveLineSpacing` | `0` | `0` | Advanced row stride in virtual pixels, 0 automatic or 1-48. |
| `g_hudObjectiveMaxLines` | `0` | `0` | Advanced maximum lines 0 original or 1-20. |
| `g_hudObjectiveOpacity` | `100` | `100` | Advanced message alpha, 0-100 percent. |
| `g_hudObjectivePosition` | `0` | `0` | 0 original renderer; 1-9 screen anchors; 10 custom percentages. |
| `g_hudObjectiveScale` | `100` | `100` | Advanced text and icon scale, 25-200 percent. |
| `g_hudObjectiveX` | `50` | `50` | Custom horizontal anchor 0-100 percent. |
| `g_hudObjectiveY` | `50` | `50` | Custom vertical anchor 0-100 percent. |
| `g_hudPersonalKillAlignment` | `0` | `0` | 0 automatic, 1 left, 2 center, 3 right. |
| `g_hudPersonalKillDuration` | `0` | `0` | Advanced lifetime 0 original or 1-15000 ms. |
| `g_hudPersonalKillEnabled` | `1` | `1` | 1 visible, 0 hide category from HUD. |
| `g_hudPersonalKillLineSpacing` | `0` | `0` | Advanced row stride in virtual pixels, 0 automatic or 1-48. |
| `g_hudPersonalKillMaxLines` | `0` | `0` | Advanced maximum lines 0 original or 1-20. |
| `g_hudPersonalKillOpacity` | `100` | `100` | Advanced message alpha, 0-100 percent. |
| `g_hudPersonalKillPosition` | `0` | `0` | 0 original renderer; 1-9 screen anchors; 10 custom percentages. |
| `g_hudPersonalKillScale` | `100` | `100` | Advanced text and icon scale, 25-200 percent. |
| `g_hudPersonalKillX` | `50` | `50` | Custom horizontal anchor 0-100 percent. |
| `g_hudPersonalKillY` | `50` | `50` | Custom vertical anchor 0-100 percent. |
| `g_inactivity` | `0` | `0` | set player inactivity limit. |
| `g_inactivityOptions` | `0` | `0` | set bitflags for inactivity behavior. |
| `g_instantJoinTeam` | `0` | `0` | bypass reinforcement wave wait when joining a team. |
| `g_instantSpawn` | `0` | `0` | enables instant spawning without waiting for the next spawn wave. |
| `g_intermissionReadyPercent` | `100` | `100` | sets the percentage of 'readied' players needed to end intermission. |
| `g_intermissionTime` | `60` | `60` | sets the intermission duration. |
| `g_ipcomplaintlimit` | `3` | `3` | set maximum number of unique complaints allowed for a player. |
| `g_kickMessage` | `You have been kicked for ^G$TIME^*.` | `You have been kicked for ^G$TIME^*.` | set kick message. |
| `g_kickTime` | `2m` | `2m` | set duration to ban kicked players. |
| `g_killAssistances` | `1` | `1` | enables kill assistance tracking and announcements. |
| `g_killingSpree` | `0` | `3` | set killing spree mode. |
| `g_killSpreeLevels` | `` | `` | Space-separated kill counts; empty uses built-in spree thresholds. |
| `g_knifeonly` | `0` | `0` | enable/disable knife-only game mode. |
| `g_knockback` | `1000` | `1000` | set knockback effect. |
| `g_landminetimeout` | `1` | `1` | enable/disable landmine and tripmine cleanup upon owner disconnect. |
| `g_levels_battlesense` | `` | `0 0 0 0 0` | graduated levels of battlesense XP. |
| `g_levels_covertops` | `` | `0 0 0 0 0` | graduated levels of covertops XP. |
| `g_levels_engineer` | `` | `0 0 0 0 0` | graduated levels of engineer XP. |
| `g_levels_fieldops` | `` | `0 0 0 0 0` | graduated levels of fieldops XP. |
| `g_levels_lightweapons` | `` | `0 0 0 0 0` | graduated levels of lightweapons XP. |
| `g_levels_medic` | `` | `0 0 0 0 0` | graduated levels of medic XP. |
| `g_levels_soldier` | `` | `0 0 0 0 0` | graduated levels of soldier XP. |
| `g_lms_followTeamOnly` | `1` | `1` | enable/disable same-team spectator restriction. |
| `g_lms_lockTeams` | `0` | `0` | enable/disable locked teams during match play. |
| `g_lms_matchlimit` | `2` | `2` | set maximum number of matches to play before nextmap. |
| `g_lms_roundlimit` | `3` | `3` | set maximum number of rounds to play before match ends. |
| `g_lms_teamForceBalance` | `1` | `1` | enable/disable passive team balancing. |
| `g_log` | `` | `games.log` | set game log output file. |
| `g_logOptions` | `0` | `33` | Flags: 1 = date/time, 2 = weapon stats, 4 = reserved, 8 = bans, 16 = legacy date/time, 32 = objectives. |
| `g_logSync` | `0` | `0` | enable/disable log file sync. |
| `g_loseSpreeLevels` | `` | `` | Space-separated death counts; empty uses built-in losing-spree thresholds. |
| `g_LTChargeTime` | `40000` | `40000` | set amount of time for fieldops to recharge. |
| `g_mapConfigs` | `` | `` | Optional directory for per-map cfg files; empty disables per-map overrides. |
| `g_mapRecords` | `1` | `1` | 0 = off; 1 = SQLite map records. Commands: !records and !stats. |
| `g_mapScriptDirectory` | `` | `mapscripts` | Loose map-script directory; the starter selects the supplied mapscripts folder. |
| `g_maxGameClients` | `0` | `0` | sets the maximum number of players that can be in the game at one time. |
| `g_maxlives` | `0` | `0` | sets maximum number of lives for all players. |
| `g_maxlivesRespawnPenalty` | `0` | `0` | sets the penalty for a player after their lives have run out. |
| `g_medicChargeTime` | `45000` | `45000` | set amount of time for medic to recharge. |
| `g_medics` | `0` | `72` | set bitflags for medic behavior. |
| `g_medicSelfHealDelay` | `0` | `0` | set self-healing delay for medic in milliseconds. |
| `g_minGameClients` | `8` | `0` | Minimum participating clients required by match-start checks. |
| `g_misc` | `0` | `1004` | set various bitflags. |
| `g_missileCams` | `47` | `47` | Server allow-list bitmask (0-63): 1 Panzer, 2 mortar, 4 rifle grenade, 8 hand grenade, 32 artillery. Bit 16 is ignored. Default: 47. Objective camera remains in the Limbo panel. |
| `g_missileSpeed` | `0` | `1400` | Panzerfaust rocket speed in game units per second; 0 uses 2500, or 300 in guided mode. Positive values are clamped to 100-5000, with a guided maximum of 300. |
| `g_moverScale` | `1.0` | `1.0` | adjusts the speed of movers. |
| `g_multiReviveTime` | `2000` | `2000` | sets the time window in milliseconds for counting consecutive revives as a multi-revive. |
| `g_muteTime` | `0` | `0` | specifies how long a mute should last. |
| `g_noAttackInvul` | `0` | `0` | prevents players from attacking while spawn-invulnerable. |
| `g_noCharge` | `0` | `0` | disables class ability charge bars, giving unlimited ability usage. |
| `g_noReload` | `0` | `0` | disables weapon reloading, giving unlimited clip ammunition. |
| `g_noTeamSwitching` | `0` | `0` | disables team switching during a match. |
| `g_oss` | `2047` | `2047` | Supported-client OS/architecture bitmask advertised to the server browser. |
| `g_packDistance` | `1` | `10` | sets the multiplier of throw distance for ammo and health packs. |
| `g_packLifetime` | `30` | `30` | Seconds before dropped health and ammo packs begin to sink (1 to 300, default: 30). |
| `g_panzerWar` | `0` | `0` | enable/disable panzer-war game mode. |
| `g_parazitAchAssists` | `25` | `25` | Profile 2.0 achievement threshold: recorded kill assists (1-1000000). |
| `g_parazitAchHeadshots` | `50` | `50` | Profile 2.0 achievement threshold: lifetime headshots (1-1000000). |
| `g_parazitAchKills1` | `100` | `100` | Profile 2.0 achievement threshold: eligible lifetime kills for bronze (1-1000000). |
| `g_parazitAchKills2` | `500` | `500` | Profile 2.0 achievement threshold: eligible lifetime kills for silver (1-1000000). |
| `g_parazitAchKills3` | `1000` | `1000` | Profile 2.0 achievement threshold: eligible lifetime kills for gold (1-1000000). |
| `g_parazitAchKillstreak` | `5` | `5` | Profile 2.0 achievement threshold: best single-match killstreak (1-1000). |
| `g_parazitAchPlaytimeHours` | `10` | `10` | Profile 2.0 achievement threshold: lifetime playtime hours (1-100000). |
| `g_parazitAchPrestige` | `1` | `1` | Profile 2.0 achievement threshold: claimed prestige levels (1-100). |
| `g_parazitAchWins` | `25` | `25` | Profile 2.0 achievement threshold: lifetime match wins (1-1000000). |
| `g_parazitAIAdmin` | `0` | `1` | Enable read-only AI status and reset console commands (0 off, 1 on); never model-issued commands. |
| `g_parazitAIAntiRepeat` | `1` | `1` | Enable local recent-reply anti-repetition for 4.2.0 AI replies and conversations (0 off, 1 on). |
| `g_parazitAIAntiRepeatHistory` | `200` | `200` | Recent reply history size used by 4.2.0 anti-repetition (20-512; bounded in memory, no SQLite polling). |
| `g_parazitAIArguments` | `0` | `1` | Enable rate-limited rival banter/drama reactions (0 off, 1 on). |
| `g_parazitAIAssistant` | `0` | `1` | Private Game Assistant: 0 off, 1 verified help, 2 experimental bounded local model selection (loopback only); map restart required. |
| `g_parazitAIChallenges` | `0` | `1` | Enable local dynamic challenges with progress only and no invented rewards (0 off, 1 on). |
| `g_parazitAIChat` | `0` | `1` | Enable free-form local conversational AI for general questions (0 off, 1 Ollama/llama.cpp hybrid). |
| `g_parazitAICommentator` | `0` | `1` | Enable concise rate-limited match commentary (0 off, 1 on). |
| `g_parazitAICommentatorComeback` | `1` | `1` | Enable comeback, close match and last-minute victory commentary based on real team scores (0 off, 1 on default). Range: 0-1. Dependencies: live commentator. |
| `g_parazitAICommentatorCooldown` | `8000` | `8000` | Minimum milliseconds between AI commentator lines (2000-60000; default 8000). Range: 2000-60000. Prevents chat spam and CPU overhead. |
| `g_parazitAICommentatorFails` | `1` | `1` | Enable Epic Fail / funny death / friendly fire commentary (0 off, 1 on default). Range: 0-1. Dependencies: live commentator. |
| `g_parazitAICommentatorHype` | `1` | `1` | Enable live hype commentary for First Blood, multikills, revenge and kill streaks (0 off, 1 on default). Range: 0-1. Dependencies: g_parazitAICommentator + g_parazitAICommentatorLive. |
| `g_parazitAICommentatorLive` | `0` | `0` | Enable advanced live AI commentator features together with g_parazitAICommentator (0 off default, 1 on). Range: 0-1. Uses actual server events/statistics only. Dependencies: g_parazitAICommentator. |
| `g_parazitAICommentatorPotm` | `1` | `1` | Announce the Player of the Match during intermission using real kills/objective statistics (0 off, 1 on default). Range: 0-1. Dependencies: live commentator. Chat only; never interrupts awards or replay cameras. |
| `g_parazitAICommentatorSummary` | `1` | `1` | Present a funny match summary and final result during intermission using real scores (0 off, 1 on default). Range: 0-1. Dependencies: live commentator. Chat only, spaced by cooldown. |
| `g_parazitAIDynamicSound` | `0` | `1` | Enable bounded allowlisted sound/command selection bias from bot traits (0 off, 1 on). |
| `g_parazitAIEmotionalVoice` | `0` | `0` | Bias existing Gavrila voice category selection by the speaking bot personality/emotion (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitFunnyBots custom sounds (32), g_parazitFunnyBotSounds, existing commands.db; never invents sound IDs. Performance: no extra audio requests. |
| `g_parazitAIEventBetrayal` | `0` | `0` | Enable AI Betrayal reaction on friendly fire / team kills (0 off default, 1 on). Range: 0-1. Never punishes players automatically. Dependencies: event chance/cooldown. |
| `g_parazitAIEventCamperHunter` | `0` | `0` | Enable AI Camper Hunter event when a Camper-personality bot is involved in a kill (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitFunnyBots LiveChat, event chance/cooldown. |
| `g_parazitAIEventCelebration` | `0` | `0` | Enable AI Celebration event on objective events or kill streaks (0 off default, 1 on). Range: 0-1. Dependencies: event chance/cooldown. |
| `g_parazitAIEventChance` | `25` | `25` | Chance percentage for each eligible Funny AI event (0-100; default 25). Range: 0-100. Dependencies: individual g_parazitAIEvent* switches. |
| `g_parazitAIEventCooldown` | `15000` | `15000` | Minimum cooldown in milliseconds per Funny AI event type (1000-300000; default 15000). Range: 1000-300000. Prevents excessive chat/sound spam. |
| `g_parazitAIEventLuckyKill` | `0` | `0` | Enable AI Lucky Kill event on headshot kills (0 off default, 1 on). Range: 0-1. Dependencies: event chance/cooldown. |
| `g_parazitAIEventNoobDetector` | `0` | `0` | Enable AI Noob Detector event when a Noob-personality bot dies (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitFunnyBots LiveChat, event chance/cooldown. |
| `g_parazitAIEventRageQuit` | `0` | `0` | Enable AI Rage Quit Simulation chat line after bot deaths (0 off default, 1 on). Range: 0-1. Text only: never disconnects players or removes bots, never changes gameplay balance. |
| `g_parazitAIEventRevenge` | `0` | `0` | Enable AI Revenge Talk contextual event when a rival kills (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitFunnyBots LiveChat, g_parazitAIEventChance/Cooldown. Performance: deterministic text only. |
| `g_parazitAIEventSoundReaction` | `0` | `0` | Enable AI Sound Reaction: a contextual line plus an existing registered public Funny/Gavrila sound when available (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitFunnyBotSounds, commands.db; never invents sound IDs. |
| `g_parazitAIFriendlyMode` | `0` | `0` | Chance percentage to force friendly style flavor (0-100; default 0 off). Range: 0-100. Dependencies: g_parazitAIPersonalities. Performance: local only. |
| `g_parazitAIFullWords` | `1` | `1` | Use complete natural words in AI catalog messages (1 on, 0 legacy selector) with no censored abbreviations or asterisks. |
| `g_parazitAIHabits` | `0` | `1` | Enable deterministic human-like habit variation in bot reactions (0 off, 1 on). |
| `g_parazitAIHud` | `0` | `1` | Enable or disable the automatic PARAZIT AI HUD panel (0 disabled, 1 enabled). |
| `g_parazitAIHudDuration` | `60` | `60` | HUD display duration in seconds (0 permanent, 1-86400; total visibility including fade-out). |
| `g_parazitAIHudFadeTime` | `1000` | `1000` | HUD fade-out duration in milliseconds (0 instant, 0-60000). |
| `g_parazitAIHudScale` | `0.70` | `0.70` | HUD panel and wordmark scale factor (0.50-1.50; default 0.70, i.e. 30% smaller). |
| `g_parazitAIHumanGameplay` | `0` | `1` | Enable bounded rule-driven human-like gameplay variation (0 off, 1 on); never changes navigation or aim. |
| `g_parazitAIHumanReactions` | `0` | `1` | Enable reactions to kills, deaths, medic, ammo and objective events (0 off, 1 on). |
| `g_parazitAIInstantAnswers` | `1` | `1` | Enable deterministic local instant answers for greetings, jokes, stats, rank, tactics, story, bot, match, about, calculator, maps, objectives, memory recall and verified facts before calling the local model (0 off, 1 on; default 1). Range: 0-1. Performance: saves CPU/LLM calls. |
| `g_parazitAIIntermission` | `0` | `1` | Enable extended intermission profile/show lines (0 off, 1 on). |
| `g_parazitAILanguageDetection` | `1` | `1` | Auto-detect the question language locally for !ai/!ask/!aijoke/!airoast/!aistats/!airank/!aitactic/!aistory/!aibot/!aimatch/!aiabout (0 off, 1 on; default 1). Values: 0-1. Dependencies: en/ro/hu/pl/de/fr/it/es local heuristics; no extra LLM request. Performance: negligible CPU, no network. |
| `g_parazitAILanguageFallback` | `2` | `2` | Fallback language when detection is ambiguous and the player has no remembered language (1 English, 2 Romanian, 3 Hungarian, 4 Polish, 5 German, 6 French, 7 Italian, 8 Spanish; default 2). Range: 1-8; invalid values fall back to English. Dependencies: g_parazitAILanguageDetection. Performance: none. |
| `g_parazitAILanguageMemory` | `1` | `1` | Remember each player's last confidently detected language independently per client slot and clear it on disconnect (0 off, 1 on; default 1). Short/ambiguous questions use the remembered language; explicit prefixes still override. Range: 0-1. Performance: negligible (bounded per-slot state). |
| `g_parazitAILearning` | `0` | `1` | Enable bounded local per-bot statistics adaptation; no upload or retraining (0 off, 1 on). |
| `g_parazitAILlamaPort` | `8089` | `11434` | Loopback port for llama.cpp OpenAI-compatible /v1/chat/completions endpoint (1024-65535; compiled default 8089, physical server shipped 11434; latched). |
| `g_parazitAILoadProtection` | `1` | `1` | Adaptive CPU/load protection: skip low-priority ambient bot AI chat while the single inference worker is busy or a player question is pending, keeping bounded queues and player priority (0 off, 1 on; default 1). Range: 0-1. Dependencies: worker mode 2. Performance: reduces queue contention; no extra threads. |
| `g_parazitAINaturalChat` | `0` | `1` | Enable short deterministic conversation prompts after events (0 off, 1 on); requires Funny Bot conversation. |
| `g_parazitAIOllama` | `0` | `0` | Optional Ollama fallback for constrained assistant selection (0 off, 1 loopback fallback after llama.cpp failure); latched. |
| `g_parazitAIOllamaModel` | `` | `` | Optional local Ollama model name (empty by default/shipped for llama.cpp-only hosts; set only when an Ollama service is actually available). |
| `g_parazitAIPersonalities` | `0` | `0` | Enable the ten conversational AI personalities for AIHuman/Funny AI output (Friendly, Aggressive, Sarcastic, Funny, Tactical, Nervous, Arrogant, Calm, Competitive, Raging): 0 off (default), 1 on. Range: 0-1. Dependencies: existing g_parazitFunnyBots/AIHuman systems. Performance: deterministic decoration, no LLM; emotional voice uses existing Gavrila sound packs only. |
| `g_parazitAIPersonalityEvolution` | `0` | `1` | Enable bounded resettable personality trait drift from gameplay (0 off, 1 on). |
| `g_parazitAIPersonalityRandomizer` | `0` | `0` | Randomize per-bot personality assignment per round seed instead of the stable slot persona (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitAIPersonalities. Performance: negligible. |
| `g_parazitAIPlayerMemory` | `1` | `1` | Enable verified-GUID SQLite player memory for 4.2.0 AI welcome and reactions (0 off, 1 on; never stores raw IP). |
| `g_parazitAIPlayerMemoryDays` | `30` | `30` | Retention in days for AI player memory records (1-3650). |
| `g_parazitAIPlayerMemoryEvents` | `16` | `16` | Maximum recent game interactions stored per player in AI memory (0-32; 0 disables event history). |
| `g_parazitAIProfanityChance` | `100` | `100` | Percentage of eligible conversational replies that must contain profanity when the unified mode is enabled (0-100; default 100). At 100 every eligible scoped reply contains at least one appropriate localized swear word. Range: 0-100. Dependencies: g_parazitAIProfanityMode > 0 and scope bits. |
| `g_parazitAIProfanityLevel` | `-1` | `4` | Explicit 4.2.0 vulgarity level: 0 CLEAN, 1 MILD, 2 VULGAR, 3 HEAVY, 4 EXTREME; -1 inherits legacy g_parazitAIProfanityMode without reinterpreting old values (new full-word catalog). |
| `g_parazitAIProfanityMode` | `0` | `0` | Unified profanity mode for g_parazitAIProfanityScope systems (0 disabled/clean default, 1 mild, 2 strong, 3 mixed mild and strong). Range: 0-3. Backward compatibility: mode 0 leaves legacy g_parazitFunnyBotProfanity behavior untouched; opt in by setting 1-3. Performance: deterministic local text only, no extra LLM call. |
| `g_parazitAIProfanityScope` | `127` | `127` | Bitmask selecting systems for unified profanity: 1 classic Funny Bot, 2 AI bot conversations, 4 AI Commentator, 8 AI Assistant/player questions, 16 kill/death/revenge/emotional reactions, 32 tactical/objective commentary, 64 end-game/intermission; 127 all (default). Range: 0-127. Dependencies: g_parazitAIProfanityMode. Literal commands, CVAR names, URLs and factual values are preserved. |
| `g_parazitAIProfile` | `0` | `1` | Enable local-only bot profile summaries in server status and intermission (0 off, 1 on). |
| `g_parazitAIRageMode` | `0` | `0` | Chance percentage to force aggressive/raging style flavor (0-100; default 0 off). Range: 0-100. Dependencies: g_parazitAIPersonalities. Never disconnects players or removes bots. Performance: local only. |
| `g_parazitAIRecognition` | `0` | `1` | Enable session-local human greeting without personal data (0 off, 1 on). |
| `g_parazitAIRivalryMemory` | `1` | `1` | Remember bot rivalry encounters in AI player memory (0 off, 1 on). |
| `g_parazitAISarcasm` | `0` | `0` | Chance percentage to add sarcastic style flavor to AIHuman lines when personalities are enabled (0-100; default 0 off). Range: 0-100. Dependencies: g_parazitAIPersonalities. Performance: local only. |
| `g_parazitAIStory` | `0` | `1` | Enable brief event-grounded match story summaries without fictional outcomes (0 off, 1 on). |
| `g_parazitAIStyle` | `0` | `0` | AI Assistant response style: 0 Normal (default), 1 Friendly, 2 Funny, 3 Sarcastic, 4 Tactical, 5 Aggressive. Range: 0-5; invalid values clamp. Included in the Smart Response Cache key and model prompt. Performance: compact prompt suffix, negligible. |
| `g_parazitAITacticalCommander` | `0` | `1` | Enable team-aware objective guidance from real map-script status (0 off, 1 on). |
| `g_parazitAIWelcome` | `1` | `1` | Enable the fast multilingual 4.2.0 AI player welcome system (0 off, 1 on). |
| `g_parazitAIWelcomeAutoLanguage` | `1` | `1` | Resolve welcome language from explicit preference, memory, recent messages, GeoIP and fallback (0 off, 1 on). |
| `g_parazitAIWelcomeColoredName` | `1` | `1` | Preserve original safe ET color codes in the welcomed player name and reset color afterwards (0 off, 1 on). |
| `g_parazitAIWelcomeCooldown` | `120` | `120` | Minimum seconds between welcome messages for the same verified player after reconnect spam (0-86400). |
| `g_parazitAIWelcomeDelay` | `3000` | `3000` | Welcome message delay in milliseconds after connection (0-60000), so greetings are fast without blocking the game thread. |
| `g_parazitAIWelcomeGeoIP` | `1` | `1` | Use the existing local GeoIP country flag database as a welcome language estimate (0 off, 1 on; no external service). |
| `g_parazitAIWelcomeLanguageFallback` | `1` | `1` | Fallback welcome language when no preference or confident estimate exists (1 English, 2 Romanian, 3 Hungarian, 4 Polish, 5 German, 6 French, 7 Italian, 8 Spanish). |
| `g_parazitAIWelcomeNewPlayer` | `1` | `1` | Welcome first-time players with verified or default language (0 off, 1 on). |
| `g_parazitAIWelcomeProfanity` | `1` | `1` | Allow configured vulgarity level in welcome messages (0 forces CLEAN welcome). |
| `g_parazitAIWelcomeReturningPlayer` | `1` | `1` | Welcome known returning players using bounded memory (0 off, 1 on). |
| `g_parazitAIWelcomeUseMemory` | `1` | `1` | Use stored player memory for personalized welcome messages (0 generic welcome, 1 memory-based). |
| `g_parazitAmmoDrop` | `0` | `1` | Permit players to drop a single spare magazine for compatible teammates during live play (0: off, 1: on). |
| `g_parazitAmmoDropLifetime` | `15` | `20` | Lifetime of a dropped player magazine in seconds (3-30). |
| `g_parazitArmInjury` | `0` | `1` | Enable bounded arm-accuracy penalties and Medic injury severity (0: off, 1: on); requires g_parazitInjuries. |
| `g_parazitArmSpreadPenalty` | `15` | `15` | Percent increase to bullet spread per arm-injury severity level (clamped to 0-50; total spread capped at 250%). |
| `g_parazitAssistXP` | `0` | `0` | Fixed assist XP reward (1-50); 0 keeps the historical +1/+2 damage-based reward. |
| `g_parazitAuditLog` | `0` | `0` | Append structured audit records to parazit-audit.jsonl and SQLite (0 off, 1 on). |
| `g_parazitBalanceMinPlayers` | `2` | `2` | Minimum human players before smart team balance acts (2-64). |
| `g_parazitBalanceUseElo` | `0` | `0` | Use ranked ELO instead of session K/D for warmup skill balance (0 off, 1 on). |
| `g_parazitBaseballBat` | `1` | `1` | Enable the Limbo-selectable PARAZIT baseball bat in the melee slot (0 off, 1 on); requires matching client media. |
| `g_parazitBaseballBatAttackSpeed` | `100` | `100` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBaseballBatBlood` | `1` | `1` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBaseballBatClasses` | `31` | `31` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBaseballBatCooldown` | `800` | `800` | Bat swing cooldown in milliseconds (400-3000). |
| `g_parazitBaseballBatDamage` | `45` | `35` | Base bat damage on a body hit (0-100). |
| `g_parazitBaseballBatFriendlyDamage` | `0` | `0` | Allow bat damage to teammates (0 off by default, 1 on). |
| `g_parazitBaseballBatHeadshotDamage` | `70` | `70` | Bat damage on a detected head hit (0-100). |
| `g_parazitBaseballBatKnockback` | `100` | `100` | Bat horizontal knockback velocity (0-200). |
| `g_parazitBaseballBatRange` | `72` | `72` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBaseballBatThrow` | `1` | `1` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBaseballBatThrowCooldown` | `2000` | `2000` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBaseballBatThrowDamage` | `60` | `60` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBaseballBatThrowFriendlyFire` | `0` | `0` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBaseballBatThrowLifetime` | `30` | `30` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBaseballBatThrowMax` | `3` | `3` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBaseballBatThrowPickup` | `1` | `1` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBaseballBatThrowRange` | `15` | `15` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitBestKill` | `0` | `1` | Enable the optional round-end Best Kill of the Match performance award (0: off, 1: on). Direct eligible human-vs-human firearm kills only; no XP or replay. |
| `g_parazitBestKillCriteria` | `3` | `3` | Best Kill score: 1 distance in approximate metres, 2 confirmed headshot (100 points), 3 both. Other values select no winner. Changing settings resets the highlight. |
| `g_parazitBleedDamage` | `2` | `2` | Health lost per bleeding tick (clamped to 1-10); ticks are processed on the server's one-second client timer. |
| `g_parazitBleedDuration` | `6000` | `6000` | Duration after a qualifying hit in milliseconds (clamped to 1000-15000). |
| `g_parazitBleeding` | `0` | `1` | Enable optional server-authoritative bleeding after qualifying enemy damage (0: off, 1: on). Off by default. |
| `g_parazitBleedInterval` | `1500` | `1500` | Bleeding tick interval in milliseconds (clamped to 1000-5000). |
| `g_parazitBleedMaxDuration` | `12000` | `12000` | Per-bleed maximum duration despite repeated hits (clamped to 1000-30000 and never below g_parazitBleedDuration). |
| `g_parazitBleedMinDamage` | `20` | `20` | Minimum post-mitigation hit damage that can start or refresh bleeding (clamped to 1-100). |
| `g_parazitBounty` | `0` | `1` | Optional live human kill-streak bounty announcements and rewards (0: off, 1: on). |
| `g_parazitBountyMinStreak` | `5` | `5` | Minimum human kill streak for becoming a bounty target (1-100). |
| `g_parazitBountyXP` | `5` | `5` | Battle Sense points for claiming a bounty (0-100). |
| `g_parazitClans` | `0` | `0` | Record clan tag match statistics for authenticated players (0 off, 1 on). |
| `g_parazitCPR` | `0` | `1` | Enable /cpr for Medics to revive eligible teammates at the cost of a full class charge (0: off, 1: on). |
| `g_parazitDailyReward` | `0` | `0` | Battle Sense XP reward for claiming a completed daily challenge (0-100). |
| `g_parazitDestructibles` | `0` | `0` | Enable/repair damage handling for compatible destructible map props (0 off, 1 on). |
| `g_parazitDiscordEvents` | `0` | `0` | Bitmask of events sent to the Discord webhook (1 kill, 2 join, 4 leave, 8 match start, 16 match end, 32 chat, 64 audit). |
| `g_parazitDiscordMaxRetries` | `3` | `3` | Maximum Discord webhook retries for rate limits and transient failures (0-10). |
| `g_parazitDiscordPrefix` | `` | `` | Optional text prefix prepended to Discord notification content (max 80 characters). |
| `g_parazitDiscordRateLimitMs` | `1200` | `1200` | Minimum milliseconds between Discord webhook requests (250-60000). |
| `g_parazitDiscordThreadName` | `` | `` | Optional forum-channel thread name; non-empty adds thread_name to webhook payloads (max 100 characters). |
| `g_parazitDualAllClasses` | `0` | `0` | Allow eligible dual variants for any living team class while keeping team rules, weapon caps and server authority (0 normal class lists default, 1 all classes). |
| `g_parazitDualAmmo` | `100` | `100` | Dual ammo percent scaling the shared reserve capacity and spawn ammunition (10-200, default 100). |
| `g_parazitDualClassMask` | `31` | `31` | Dual class bitmask (default 31): 1 Soldier, 2 Medic, 4 Engineer, 8 Field Ops, 16 Covert Ops; gates slot-2 cards and spawn grants. |
| `g_parazitDualDamage` | `100` | `100` | Dual weapon damage percent scaling bullets and rifle-grenade explosions (10-300, default 100). |
| `g_parazitDualDrop` | `1` | `1` | Allow dropping active dual weapons via /dropweapon and death drops (1 default, 0 blocks). |
| `g_parazitDualFireMode` | `0` | `0` | Dual trigger mode: 0 alternate hands (default), 1 simultaneous both hands, 2 independent (primary right hand, alternate attack left hand). |
| `g_parazitDualFriendlyFire` | `1` | `1` | Dual friendly fire: 1 respect g_friendlyFire (default), 0 active dual weapons never damage or knock back teammates. |
| `g_parazitDualPickup` | `1` | `1` | Allow picking up weapons while holding an active dual loadout (1 default, 0 blocks weapon pickup only). |
| `g_parazitDualRecoil` | `100` | `100` | Dual camera kick and prediction spread percent (0-200, default 100; 0 removes kick). |
| `g_parazitDualReload` | `100` | `100` | Dual reload duration percent (25-300, default 100; 50 is twice as fast). |
| `g_parazitDualTeamMode` | `0` | `0` | Dual team restriction: 0 variant stock team (default), 1 Axis only, 2 Allies only, 3 both teams. |
| `g_parazitDualWeapons` | `0` | `0` | Enable 4.2.0 Dual Weapons logical loadout variants in Limbo against existing base weapons (0 master off default, 1 on). Never adds wire weapon IDs. |
| `g_parazitDualWeaponTypes` | `31` | `31` | Dual variant bitmask: 1 Dual MP40, 2 Dual Thompson, 4 Dual Sten, 8 Dual Kar98 Rifle Grenade, 16 Dual Carbine Rifle Grenade (default 31). |
| `g_parazitDynamicDeaths` | `0` | `1` | Enable optional context-aware death animations using existing stock animations (0: off, 1: on). Off by default; custom models without a matching animation keep stock selection. |
| `g_parazitEloK` | `32` | `32` | ELO K-factor (1-128). |
| `g_parazitEventLog` | `0` | `0` | Append structured event records to parazit-events.jsonl (0 off, 1 on). |
| `g_parazitEvidenceDashboard` | `0` | `1` | Enable on-demand private moderator evidence dashboard (0: off, 1: on). Requires B/evidenceReview; report counts additionally require B/reportReview. |
| `g_parazitExplosionSlowdown` | `0` | `1` | Enable optional temporary movement slowdown after qualifying enemy explosion damage (0: off, 1: on). Off by default. |
| `g_parazitExplosionSlowDuration` | `4000` | `4000` | Mobility-penalty duration in milliseconds after a qualifying explosion (clamped to 1000-15000). |
| `g_parazitExplosionSlowMaxDuration` | `12000` | `12000` | Per-penalty maximum duration despite repeated explosions (clamped to 1000-30000 and never below g_parazitExplosionSlowDuration). |
| `g_parazitExplosionSlowMinDamage` | `20` | `20` | Minimum post-mitigation explosion damage that can trigger or refresh the mobility penalty (clamped to 1-100). |
| `g_parazitExplosionSlowPercent` | `20` | `20` | Percent reduction to base player speed per explosion-penalty severity level (clamped to 0-20; total reduction capped at 60%). |
| `g_parazitFirstBlood` | `0` | `1` | Optional first-blood announcement independent of legacy g_killingSpree (0: off, 1: on). |
| `g_parazitFunnyBotAIChat` | `0` | `0` | Optional AI-generated Funny Bot ambient chat in addition to deterministic Funny Bot AI (0 off, 1 enabled; ambient queue, human questions first, bounded interval/spam quota). |
| `g_parazitFunnyBotChance` | `25` | `25` | Base chance of an eligible live reaction, gesture, hop or event message, 0-100 percent; personalities may adjust chat chance. Does not limit the single round recap. |
| `g_parazitFunnyBotChatColors` | `1` | `1` | Keep ET color codes in bot chat names (0 strip colors, 1 keep colors). |
| `g_parazitFunnyBotCommandChance` | `25` | `25` | Funny command trigger chance 0-100 percent. |
| `g_parazitFunnyBotCommandInterval` | `15000` | `15000` | Global Funny command interval in milliseconds (1000-120000). |
| `g_parazitFunnyBotCommands` | `1` | `1` | Allow bots to use safe public Funny commands from commands.db (0 off, 1 on); admin commands are never executed. |
| `g_parazitFunnyBotConversation` | `1` | `1` | Enable short 2-3 line Funny Bot conversations (0 off, 1 on). |
| `g_parazitFunnyBotConversationChance` | `15` | `15` | Conversation trigger chance 0-100 percent. |
| `g_parazitFunnyBotConversationDelay` | `2500` | `2500` | Delay between conversation lines in milliseconds (500-30000). |
| `g_parazitFunnyBotDebug` | `0` | `0` | Funny Bot AI diagnostics: 0 off, 1 events and executed actions, 2 detailed probabilities, timers and skip reasons. Live status: parazit_funnybot_status. |
| `g_parazitFunnyBotEmotions` | `1` | `1` | Enable bot emotions (Neutral/Angry/Happy/Sad/Scared/Cocky) influencing reaction chance and occasional message category (0 off, 1 on); requires memory enabled. |
| `g_parazitFunnyBotGlobalInterval` | `5000` | `5000` | Minimum global interval between Funny chat messages in milliseconds (0 disables, maximum 60000). |
| `g_parazitFunnyBotInterval` | `20000` | `20000` | Per-bot live chat interval in milliseconds (1000-120000); the global message interval is g_parazitFunnyBotGlobalInterval. |
| `g_parazitFunnyBotLanguage` | `5` | `5` | Funny message language: 0 disabled, 1 English, 2 Romanian, 3 Hungarian, 4 Polish, 5 mixed languages with balanced selection. |
| `g_parazitFunnyBotMaxMessagesPerMinute` | `12` | `12` | Sliding one-minute cap on Funny messages (0 disables, 1-120; default 12). |
| `g_parazitFunnyBotMemory` | `1` | `1` | Enable individual bot memory and rivalries (0 off, 1 on); tracks recent victims/ killers, grudge hostility and RivalKill reactions within a map. |
| `g_parazitFunnyBotNames` | `1` | `1` | Assign unique colored Funny names from the 119-name pool to bots (0 keep Omni-Bot names, 1 enabled). |
| `g_parazitFunnyBotNoRepeat` | `50` | `50` | Global recent-message history size used by rotation to avoid repeats (0-2400). |
| `g_parazitFunnyBotPersonality` | `1` | `1` | Enable 16 Funny Bot personality profiles (0 off, 1 on); bit 8 of g_parazitFunnyBots must also be enabled. |
| `g_parazitFunnyBotPlayDead` | `1` | `1` | Allow bots to use the native Play Dead emote when g_playDead is enabled (0 off, 1 on). |
| `g_parazitFunnyBotPlayDeadChance` | `15` | `15` | Bot Play Dead trigger chance 0-100 percent. |
| `g_parazitFunnyBotProfanity` | `3` | `3` | Profanity filter: 0 clean only, 1 clean+mild, 2 clean+mild+strong, 3 mixed clean and obscene controlled by g_parazitFunnyBotProfanityChance. |
| `g_parazitFunnyBotProfanityChance` | `50` | `50` | Percentage of obscene messages in profanity mode 3 (0-100; 0 clean only, 100 obscene only). |
| `g_parazitFunnyBotRotation` | `1` | `1` | Shuffle bag message rotation: 1 no repeats until eligible pool exhausted, 0 random selection. |
| `g_parazitFunnyBots` | `0` | `63` | Optional Funny Bot AI flags: 1 intermission recap, 2 live chat, 4 idle hop, 8 personalities, 16 gestures/panic/play-dead, 32 public custom commands and sounds. 0 disables all; combine flags (63 all). Requires commands.db and external z_prz_2027_sound.pk3 for public audio. |
| `g_parazitFunnyBotSoundChance` | `30` | `30` | Funny sound trigger chance 0-100 percent. |
| `g_parazitFunnyBotSoundInterval` | `15000` | `15000` | Global Funny sound interval in milliseconds (1000-120000). |
| `g_parazitFunnyBotSounds` | `1` | `1` | Allow public Funny sound playback from registered commands (0 off, 1 on). |
| `g_parazitGrenadeKickCooldown` | `500` | `500` | Minimum milliseconds between kicks of the same hand grenade (0-5000). |
| `g_parazitGrenadeThrowback` | `0` | `1` | Enable the throwback command for live hand grenades in reach and line of sight. Requires g_canisterKick. |
| `g_parazitInjuries` | `0` | `1` | Master enable for optional arm/leg hit injuries (0: off, 1: on). Off by default. |
| `g_parazitInjuryDuration` | `10000` | `10000` | Body-injury duration in milliseconds (clamped to 1000-30000). |
| `g_parazitInjuryMaxDuration` | `30000` | `30000` | Per-injury maximum duration despite repeated hits (clamped to 1000-60000 and never below g_parazitInjuryDuration). |
| `g_parazitInjuryMinDamage` | `20` | `20` | Minimum post-mitigation direct arm/leg hit damage that can cause an injury (clamped to 1-100). |
| `g_parazitKillCam` | `1` | `1` | Enable a short private post-death camera from the attacker's client-visible snapshot (0: off, 1: on). No historic replay or spectator view is sent. |
| `g_parazitKillstreakEvery` | `5` | `5` | Killstreak interval for configured bonus XP (1-100). |
| `g_parazitKillstreakXP` | `0` | `0` | Bonus Battle Sense XP at each killstreak interval; 0 disables. |
| `g_parazitLastStand` | `0` | `1` | Optional once-per-spawn survival at 1 HP after an eligible lethal firearm body hit (0: off, 1: on). No invulnerability. |
| `g_parazitLastStandDuration` | `4000` | `4000` | Last Stand movement penalty in milliseconds (1000-10000); healing above 1 HP ends it early. |
| `g_parazitLegInjury` | `0` | `1` | Enable bounded leg-mobility penalties and Medic injury severity (0: off, 1: on); requires g_parazitInjuries. |
| `g_parazitLegSpeedPenalty` | `15` | `15` | Percent reduction to base player speed per leg-injury severity level (clamped to 0-20; total reduction capped at 60%). |
| `g_parazitLMSAnnounce` | `0` | `0` | Announce the Last Man Standing survivor and optionally reward XP (0 off, 1 on). |
| `g_parazitLMSRewardXP` | `5` | `5` | Battle Sense XP reward for surviving as Last Man Standing (0-100). |
| `g_parazitMapRating` | `0` | `0` | Enable per-player map ratings via rate/maprating commands (0 off, 1 on). |
| `g_parazitMatchHistoryLimit` | `200` | `200` | Maximum latest finished matches retained per authenticated account; nonpositive uses 200, clamped to 10-2000. |
| `g_parazitMultiView` | `0` | `1` | Enable optional private spectator MultiView (0: off, 1: on). Free spectators with permission to view both teams; maximum four views, slots 0-31. |
| `g_parazitMultiViewAuto` | `0` | `1` | Automatically maintain up to four private cameras for each authorized human free spectator (0: manual, 1: persistent automatic). Requires g_parazitMultiView 1. Refills vacant views once per second; global maximum 32; manual removal refills while enabled. |
| `g_parazitMVP` | `0` | `1` | Announce the highest-scoring human player at live match end (0: off, 1: on). |
| `g_parazitNemesis` | `0` | `1` | Optional repeated-opponent kill announcements and rewards (0: off, 1: on). |
| `g_parazitNemesisKills` | `3` | `3` | Human kills of the same opponent that trigger nemesis status (2-100 per map). |
| `g_parazitNemesisXP` | `2` | `2` | Battle Sense points for reaching the nemesis threshold (0-100). |
| `g_parazitNotifyAssist` | `1` | `1` | Show kill-assist notifications to eligible assistants while retaining XP and statistics (1: on, 0: notifications off). |
| `g_parazitNotifyFirstBlood` | `1` | `1` | Show the first-blood announcement/sound while retaining first-blood state (1: on, 0: announcement off). |
| `g_parazitNotifyMultikill` | `1` | `1` | Show existing multikill announcements/stats while retaining tracking (1: on, 0: announcement off). |
| `g_parazitNotifyStreak` | `1` | `1` | Show existing kill-streak announcements while retaining streak tracking and map records (1: on, 0: announcement off). |
| `g_parazitObjectiveCam` | `1` | `1` | Enable the native Limbo objective camera (0: off, 1: on). Clients also control this view with cg_parazitObjectiveCam. |
| `g_parazitPerfStats` | `0` | `0` | Write periodic process/server performance samples to parazit-perf.jsonl (0 off, 1 on). |
| `g_parazitPlayerKick` | `1` | `1` | Enable the dedicated parazit_playerkick action (0 off, 1 on). |
| `g_parazitPlayerKickCooldown` | `1500` | `1500` | Kick cooldown in milliseconds (500-5000). |
| `g_parazitPlayerKickDamage` | `15` | `15` | Kick damage applied to enemies when enabled (0-50; no direct teammate damage by default). |
| `g_parazitPlayerKickEnemy` | `1` | `1` | Allow parazit_playerkick to damage a nearby enemy (0 off, 1 on). |
| `g_parazitPlayerKickForce` | `100` | `100` | Kick horizontal push force in velocity units (0-200). |
| `g_parazitPlayerKickFriendlyDamage` | `0` | `0` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitPlayerKickRange` | `72` | `72` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitPlayerKickTeam` | `1` | `1` | Allow parazit_playerkick to push a nearby teammate without direct damage (0 off, 1 on). |
| `g_parazitPlayerReports` | `0` | `1` | Enable authenticated player reports with private review, persistent rate limits and 90-day history (0: off, 1: on). Grant B/reportReview only to trusted moderators. |
| `g_parazitPlayerShove` | `1` | `1` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitPlayerShoveCooldown` | `500` | `500` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitPlayerShoveForce` | `80` | `80` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitPlayerShoveRange` | `96` | `96` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitRandomEventDuration` | `30` | `30` | Duration of each random event in seconds, clamped to 5-300. |
| `g_parazitRandomEventInterval` | `180` | `180` | Seconds between random events, clamped to 60-3600. |
| `g_parazitRandomEvents` | `0` | `0` | Enable timed random events; 0 disables and 1 enables. |
| `g_parazitRandomEventTypes` | `1023` | `0` | Bitmask 1-1023: 1 low gravity, 2 speed, 4 combined, 8 knife party, 16 sniper war, 32 panzer madness, 64 unlimited ammo, 128 headshot only, 256 random weapon, 512 double XP; default 1023 enables all. |
| `g_parazitRanked` | `0` | `0` | Record ELO changes from completed matches for authenticated players (0 off, 1 on). |
| `g_parazitRevengeXP` | `1` | `1` | Battle Sense points for a revenge kill (0-100). |
| `g_parazitRotationUseRating` | `0` | `0` | Include player map ratings in weighted automatic rotation (0 off, 1 on). |
| `g_parazitSandbags` | `0` | `1` | Allow living Engineers to deploy limited temporary destructible sandbags on open ground (0: off, 1: on). |
| `g_parazitSeasonDays` | `30` | `30` | Competitive season length in days (1-3650). |
| `g_parazitShellShock` | `0` | `1` | Enable optional server-authoritative shell shock after qualifying enemy explosion damage (0: off, 1: on). Off by default; clients choose optional screen, camera and audio effects with cg_shellShockEffects. |
| `g_parazitShellShockDuration` | `3000` | `3000` | Shell-shock duration in milliseconds after a qualifying explosion (clamped to 1000-15000). |
| `g_parazitShellShockIntensity` | `100` | `100` | Client effect intensity percent supplied to opted-in clients (clamped to 0-200). |
| `g_parazitShellShockMaxDuration` | `9000` | `9000` | Per-shell-shock maximum duration despite repeated explosions (clamped to 1000-30000 and never below g_parazitShellShockDuration). |
| `g_parazitShellShockMinDamage` | `20` | `20` | Minimum post-mitigation explosion damage that can trigger or refresh shell shock (clamped to 1-100). |
| `g_parazitSniperBreath` | `0` | `1` | Enable optional stationary scoped breath control using Sprint and the existing stamina reservoir (0: off, 1: on). Faster stock spread recovery; no extra input binding. |
| `g_parazitSquadBonus` | `0` | `0` | Reward living nearby teammates when a player scores an enemy kill (0 off, 1 on). |
| `g_parazitSquadRadius` | `512` | `512` | Squad bonus proximity radius in game units (64-4096). |
| `g_parazitSquadXP` | `2` | `2` | Battle Sense XP awarded to nearby squadmates (0-100). |
| `g_parazitSuspiciousStats` | `0` | `1` | Enable private, non-punitive classic SMG review statistics (0: off, 1: on). Grant B/evidenceReview to trusted moderators; no automatic actions. |
| `g_parazitTacticalAutoStatus` | `0` | `0` | Allow automatic low-ammo, critical-health, revive, fire and best-player tactical markers (0 off, 1 on; default 0). |
| `g_parazitTacticalIconDuration` | `0` | `0` | Server CVAR documented in the generated PARAZIT CVAR reference. |
| `g_parazitTacticalIconRange` | `2048` | `2048` | Maximum distance in map units for tactical icon recipients (128-4096). |
| `g_parazitTacticalIcons` | `1` | `1` | Enable server-authoritative 4.2.0 tactical voice/event icons with bounded per-viewer markers (0 off, 1 on). |
| `g_parazitTacticalIconWall` | `1` | `1` | Allow authorized through-wall display for Medic/Ammo/health/revive aid icons (0 off, 1 on). |
| `g_parazitTacticalPing` | `0` | `1` | Enable team-only tactical pings from server-traced map surfaces using the voice chat system (0: off, 1: on). |
| `g_parazitWeaponMelee` | `0` | `1` | Enable optional close-range weapon melee for eligible classic primary weapons (0: off, 1: on). Enemy players only; legacy knife statistics. |
| `g_parazitWeather` | `0` | `0` | Broadcast dynamic weather to compatible maps (0 off, 1 rain, 2 snow). |
| `g_parazitWeeklyReward` | `0` | `0` | Battle Sense XP reward for claiming a completed weekly challenge (0-100). |
| `g_pickAnyWeapon` | `0` | `1` | allow players to pick up any weapon regardless of class. |
| `g_playDead` | `0` | `1` | enables players to play dead. |
| `g_poisonSyringes` | `0` | `1` | enables the use of poison syringes. |
| `g_privateMessages` | `0` | `0` | enables private messaging. |
| `g_proneDelay` | `0` | `0` | enable/disable extended prone dela. |
| `g_protestMessage` | `Visit ^/www.myserver.com^* to file a protest` | `Visit ^1www.^3parazit^4.ro^* to file a protest` | sets a short footer message for players disconnected as punishment. |
| `g_redlimbotime` | `30000` | `30000` | the amount of time between Axis team respawns. |
| `g_reflectFriendlyFire` | `100` | `100` | sets the percentage of friendly fire to reflect to the attacker. |
| `g_revenge` | `0` | `1` | enables the revenge feature which announces when a player kills someone who recently killed them. |
| `g_reviveSpreeOptions` | `1` | `1` | controls revive spree announcement options. |
| `g_rockets` | `0` | `0` | Panzerfaust behavior bitmask: 1 steer with the shooter's aim, 2 seek visible enemies ahead, 3 combine both. Default: 0. Guidance takes precedence over rocket gravity. |
| `g_saveCampaignStats` | `1` | `1` | enables persistent stats across all the maps in a campaign. |
| `g_shortcuts` | `1` | `1` | Enable chat text shortcuts such as [p], [n], [w], [t], [a], [d], [h], [k], [l], [r] and [s] (0: off, 1: on). Player names keep ET colors and restore the surrounding chat color. |
| `g_shove` | `0` | `80` | set player shoving distance. |
| `g_shoveNoZ` | `0` | `1` | enable/disable supression of Z-axis shoving. |
| `g_shutdownExit` | `0` | `0` | Nonzero process exit status on game shutdown; 0 keeps normal shutdown behavior. |
| `g_sk5_battle` | `1` | `1` | set bitflags for 5th-level battle-sense skill. |
| `g_sk5_cvops` | `7` | `7` | set bitflags for 5th-level covertops skill. |
| `g_sk5_eng` | `127` | `127` | set bitflags for 5th-level engineer skill. |
| `g_sk5_fdops` | `3` | `3` | set bitflags for 5th-level fieldops skill. |
| `g_sk5_lightweap` | `1` | `1` | set bitflags for 5th-level light-weapons skill. |
| `g_sk5_medic` | `243` | `3` | set bitflags for 5th-level medic skill. |
| `g_sk5_soldier` | `7` | `7` | set bitflags for 5th-level soldier skill. |
| `g_skills` | `0` | `15` | set bitflags for skills related behavior. |
| `g_slashKill` | `0` | `0` | set client /kill behavior mode. |
| `g_smoothClients` | `1` | `1` | enable/disable missed client frames smoothing. |
| `g_snap` | `7` | `7` | set bitflags for server floating point value snapping. |
| `g_sniperWar` | `0` | `0` | enable/disable sniper-war game mode. |
| `g_soldierChargeTime` | `20000` | `20000` | set amount of time for soldier to recharge. |
| `g_soldiers` | `0` | `0` | set bitflags for soldier behavior. |
| `g_spawnInvul` | `3` | `3` | sets spawn invulnerability period for players. |
| `g_spawnInvulNoClip` | `0` | `0` | enables noclip during spawn invulnerability, allowing players to pass through teammates. |
| `g_spectator` | `0` | `2` | set bitflags for spectator actions. |
| `g_spectatorInactivity` | `0` | `0` | set spectator inactivity limit. |
| `g_spectatorNames` | `1` | `1` | controls whether spectator names are visible to other players. |
| `g_speed` | `320` | `340` | set player baseline speed. |
| `g_teamChangeDelay` | `0` | `0` | sets the delay in seconds before a player can switch teams again. |
| `g_teamDamageMinHits` | `6` | `6` | set friendly-fire tolerance minimum hits. |
| `g_teamDamageRestriction` | `0` | `0` | set friendly-fire tolerance percentage. |
| `g_teamForceBalance` | `0` | `1` | force team balance. |
| `g_truePing` | `1` | `1` | enable/disable true ping calculation. |
| `g_userAlliedRespawnTime` | `0` | `0` | the amount of time between Allied team respawns. |
| `g_userAxisRespawnTime` | `0` | `0` | the amount of time between Axis team respawns. |
| `g_userConfig` | `parazit.db` | `parazit.db` | SQLite user database filename. Keep the existing database when updating. |
| `g_userTimeLimit` | `0` | `0` | Administrator override of map time limit in minutes; 0 uses the map default. |
| `g_voiceChatsAllowed` | `4` | `4` | set maximum number of voice chats per 30 second period. |
| `g_vpnBlockerBanMessageBlacklist` | `` | `` | Connection rejection message for manually blacklisted addresses; empty uses the built-in fallback. |
| `g_vpnBlockerBanMessageVPN` | `VPN/proxy connections are not allowed on this server.` | `VPN/proxy connections are not allowed on this server.` | Connection rejection message for detected VPN/proxy addresses. |
| `g_vpnBlockerDBPath` | `vpnblocker.sqlite` | `vpnblocker.sqlite` | Separate SQLite VPN database for IP allow/block lists and authenticated GUID exceptions; compatible with the old JAR schema. |
| `g_vpnBlockerEnabled` | `0` | `0` | 0 = off; 1 = asynchronous VPN/blacklist checks. See VPN_BLOCKER.md. |
| `g_vpnBlockerMaxLevel` | `0` | `0` | Authenticated admin levels ABOVE this value bypass VPN checks. |
| `g_warmup` | `60` | `60` | sets warmup period before match begins. |
| `g_warnBanLevel` | `100` | `100` | sets the warning level at which a player is automatically banned. |
| `g_warnDecay` | `1` | `1` | enables automatic decay of player warning levels over time. |
| `g_warnMuteLevel` | `50` | `50` | sets the warning level at which a player is automatically muted. |
| `g_watermark` | `parazit` | `parazit` | set server watermark used for client display. |
| `g_watermarkFadeAfter` | `60` | `60` | set amount of time before watermark begins to fade. |
| `g_watermarkFadeTime` | `60` | `60` | set amount of time to fade watermark. |
| `g_weapons` | `0` | `13754367` | Weapon bitmask. Add 128 for underwater syringes, 256 for underwater pliers, 16384 for helmet restoration from ammo packs or 4194304 to disable heat on all weapons including mounts. Add 8388608 to unlock level-four secondary choices without granting XP. Bits 1 and 2 independently disable Sten and mobile MG42 heat. |
| `g_weaponScriptsDir` | `` | `` | Custom weapon script directory. Must be distributed to clients; restart the map after changing. |
| `g_weaponsenable` | `0` | `63` | enable/disable special weapons. |
| `g_wolfrof` | `0` | `0` | enable/disable &rtcw:name; rate of fire. |
| `g_xpCap` | `0` | `0` | set XP-limit action. |
| `g_xpMax` | `0` | `0` | set XP-limit amount. |
| `g_xpSave` | `0` | `1` | enable/disable XP-save feature. |
| `g_xpSaveTimeout` | `1h` | `0` | set XP-save duration. |
| `match_latejoin` | `1` | `1` | enable/disable allowing players to join a match in progress. |
| `match_minplayers` | `4` | `0` | set minimum number of players required for match to begin. |
| `match_mutespecs` | `0` | `0` | enable/disable muting of spectators. |
| `match_readypercent` | `100` | `100` | set percentage of players required to be ready. |
| `match_timeoutcount` | `3` | `3` | set maximum number of times non-referees can pause the match. |
| `match_timeoutlength` | `180` | `180` | set duration of player-timeout. |
| `match_warmupDamage` | `1` | `1` | enable/disable damage during warmup. |
| `omnibot_enable` | `1` | `1` | Enable native Omni-bot support. Set omnibot_path to the matching bot installation. |
| `omnibot_flags` | `0` | `0` | Omni-Bot behavior flags; interpret using the installed matching Omni-Bot version. |
| `omnibot_path` | `` | `/usr/local/games/enemy-territory/parazit/omni-bot` | Directory containing the architecture-matched Omni-bot library. |
| `pmove_fixed` | `0` | `0` | Use fixed-step player movement; coordinate with matching clients. |
| `pmove_msec` | `8` | `8` | Fixed movement step duration in milliseconds when fixed movement is active. |
| `przac_antiTamper` | `1` | `1` | enables PRZAC anti-tamper protection to detect modifications to the client game module. |
| `przac_autoBan` | `0` | `0` | Permanent SQLite admin ban after cheat screenshot completes or fails. 0: GAMEHACK still kicks; 1: ban. Requires authenticated identity and writable database. |
| `przac_autoKick` | `1` | `1` | enables automatic kicking of players detected cheating by PRZAC. |
| `przac_cheatCvarFile` | `przac/przac_cvarscan.cfg` | `przac/przac_cvarscan.cfg` | sets the configuration file containing CVAR names to scan for on clients during CVAR scan cycles. |
| `przac_cheatDbFile` | `przac/przac_cheats.cfg` | `przac/przac_cheats.cfg` | sets the configuration file containing the cheat signature database for PRZAC module scanning. |
| `przac_cheatFile` | `przac/przac_cheats.cfg` | `przac/przac_cheats.cfg` | sets the configuration file containing cheat signature definitions for PRZAC detection. |
| `przac_checkCvars` | `1` | `0` | enables PRZAC CVAR checking to detect known cheat CVARs on clients. |
| `przac_checkSpeedhack` | `0` | `0` | enables PRZAC speedhack detection. |
| `przac_checkWallhack` | `1` | `0` | enables PRZAC wallhack detection. |
| `przac_cvarFile` | `przac/przac_cvars.cfg` | `przac/przac_cvars.cfg` | Optional legacy PRZAC cvar-list file. See PRZAC.md for current rule files. |
| `przac_cvarScan` | `0` | `0` | enables PRZAC CVAR scanning to detect cheat CVARs injected by external programs. |
| `przac_cvarScanDelay` | `750` | `750` | sets the delay in milliseconds between individual CVAR scan requests sent to the client. |
| `przac_cvarScanInterval` | `300000` | `300000` | sets the interval in milliseconds between complete CVAR scan cycles. |
| `przac_cvarScanMaxWarnings` | `1` | `1` | sets the maximum number of CVAR scan warnings before a player is kicked or banned. |
| `przac_cvarScanWait` | `10000` | `10000` | sets the initial wait time in milliseconds before PRZAC begins CVAR scanning after a client connects. |
| `przac_enable` | `1` | `1` | enables the PRZAC anticheat system. |
| `przac_forceCvarFile` | `przac/przac_forcecvar.cfg` | `przac/przac_forcecvar.cfg` | Forced client cvars; reload with !przac_reload after editing. |
| `przac_heartbeatTimeout` | `60000` | `60000` | sets the timeout in milliseconds for PRZAC client heartbeats. |
| `przac_logFile` | `przac/przac.log` | `przac/przac.log` | sets the filename for the PRZAC anticheat log. |
| `przac_logRetentionDays` | `30` | `30` | Days of structured PRZAC detection-log lines retained at initialization; 0 disables pruning, positive values are clamped to 1-3650. Unparseable lines are preserved. |
| `przac_md5File` | `przac/przac_md5.cfg` | `przac/przac_md5.cfg` | Local MD5 denylist; GAMEHACK screenshot then kick or przac_autoBan, no masterserver. Reload: !przac_reload. |
| `przac_memoryScan` | `0` | `0` | Opt-in Windows process-memory fingerprint scan (0 = disabled, 1 = enabled; default 0). |
| `przac_moduleScan` | `1` | `1` | Loaded-module hashes and SHA-1/MD5 reports. New clients also report SHA-256 and advisory Windows Authenticode status; never overrides server deny rules. !przac_status shows module scan coverage; see PRZAC.md. |
| `przac_screenshotPath` | `przac/screenshots/` | `przac/screenshots/` | sets the directory where PRZAC anticheat screenshots are saved. |
| `przac_screenshotQuality` | `85` | `85` | sets the JPEG quality for anticheat screenshots. |
| `server_motd0` | ` ^NEnemy Territory ^7MOTD ` | `<host/not in parazit.cfg>` | set server message-of-the-day. |
| `server_motd1` | `` | `<host/not in parazit.cfg>` | set server message-of-the-day. |
| `server_motd2` | `` | `<host/not in parazit.cfg>` | set server message-of-the-day. |
| `server_motd3` | `` | `<host/not in parazit.cfg>` | set server message-of-the-day. |
| `server_motd4` | `` | `<host/not in parazit.cfg>` | set server message-of-the-day. |
| `server_motd5` | `` | `<host/not in parazit.cfg>` | set server message-of-the-day. |
| `sv_fps` | `20` | `<host/not in parazit.cfg>` | set server frequency. |
| `sv_maxclients` | `20` | `<host/not in parazit.cfg>` | set maximum number of connected clients. |
| `sv_maxRate` | `90000` | `<host/not in parazit.cfg>` | set maximum network bandwidth per client. |
| `team_maxArtillery` | `6` | `6` | sets the maximum number of artillery or airstrikes per minute. |
| `team_maxCovertOps` | `-1` | `-1` | sets the maximum number of covert-ops per team. |
| `team_maxEngineers` | `-1` | `-1` | sets the maximum number of engineers per team. |
| `team_maxFieldOps` | `-1` | `-1` | sets the maximum number of field-ops per team. |
| `team_maxFlamers` | `-1` | `-1` | sets the maximum number of flamethrowers per team. |
| `team_maxGrenLaunchers` | `-1` | `-1` | sets the maximum number of grenade launchers per team. |
| `team_maxLandmines` | `10` | `50` | sets the maximum number of landmines per team. |
| `team_maxM97s` | `-1` | `-1` | sets the maximum number of M97s per team. |
| `team_maxMedics` | `-1` | `-1` | sets the maximum number of medics per team. |
| `team_maxMG42s` | `-1` | `-1` | sets the maximum number of MG42s per team. |
| `team_maxMortars` | `-1` | `-1` | sets the maximum number of mortars per team. |
| `team_maxPanzers` | `-1` | `-1` | sets maximum number of panzerfausts per team. |
| `team_maxplayers` | `0` | `0` | sets maximum number of players per team. |
| `team_maxTripmines` | `3` | `10` | sets the maximum number of tripmines per team. |
| `team_nocontrols` | `1` | `1` | enable/disable arbitrary control of teams. |
| `timelimit` | `0` | `0` | Map time limit in minutes (0 disables the time limit). |
| `URL` | `` | `<host/not in parazit.cfg>` | Public server website shown on the loading screen. Leave empty to hide. Use a short public address. |
| `vote_allow_balancedteams` | `1` | `1` | enable/disable balanced teams. |
| `vote_allow_comp` | `1` | `0` | enable/disable competition settings. |
| `vote_allow_friendlyfire` | `1` | `0` | enable/disable friendly-fire. |
| `vote_allow_gametype` | `1` | `0` | enable/disable gametype. |
| `vote_allow_generic` | `1` | `1` | enable/disable generic. |
| `vote_allow_kick` | `1` | `1` | enable/disable kick. |
| `vote_allow_map` | `1` | `0` | enable/disable map. |
| `vote_allow_matchreset` | `1` | `1` | enable/disable matchreset. |
| `vote_allow_matchrestart` | `1` | `1` | enable/disable matchrestart. |
| `vote_allow_mutespecs` | `1` | `1` | enable/disable mutespecs. |
| `vote_allow_muting` | `1` | `1` | enable/disable muting. |
| `vote_allow_nextmap` | `1` | `1` | enable/disable nextmap. |
| `vote_allow_pub` | `1` | `0` | enable/disable pub. |
| `vote_allow_referee` | `0` | `0` | enable/disable referee. |
| `vote_allow_shuffleteamsxp` | `1` | `1` | enable/disable shuffleteamsxp. |
| `vote_allow_startmatch` | `1` | `1` | allows players to call a vote to start the match. |
| `vote_allow_swapteams` | `1` | `1` | enable/disable swapteams. |
| `vote_allow_timelimit` | `0` | `0` | enable/disable timelimit. |
| `vote_allow_warmupdamage` | `1` | `1` | enable/disable warmupdamage. |
| `vote_limit` | `5` | `5` | set maximum number of times a vote may be called. |
| `vote_minPercent` | `0` | `0` | sets the minimum percentage of eligible voters that must vote for a vote to be valid. |
| `vote_percent` | `50` | `50` | set percentage of votes required for it to pass. |
| `vote_voteBased` | `0` | `0` | enables vote-based voting where votes are counted based on the total number of voters rather than total eligible players. |

## Client CVARs and policy

| CVAR | Default | Source |
| --- | --- | --- |
| `auth_rconPassword` | `` | `src/cgame/cg_main.cpp` |
| `auth_refereePassword` | `` | `src/cgame/cg_main.cpp` |
| `authLevel` | `0` | `src/cgame/cg_main.cpp` |
| `bot_enable` | `1` | `src/ui/ui_main.cpp` |
| `bot_minplayers` | `0` | `src/ui/ui_main.cpp` |
| `cf_wstats` | `1.2` | `src/cgame/cg_main.cpp` |
| `cf_wtopshots` | `1.0` | `src/cgame/cg_main.cpp` |
| `cg_advancedHealthIndicator` | `0` | `src/cgame/cg_main.cpp` |
| `cg_althud` | `1` | `src/cgame/cg_main.cpp` |
| `cg_ammoFireDelayNudge` | `0` | `src/cgame/static.cpp` |
| `cg_ammoNextDelayNudge` | `0` | `src/cgame/static.cpp` |
| `cg_ammoUnlimited` | `0` | `src/cgame/static.cpp` |
| `cg_animspeed` | `1` | `src/cgame/cg_main.cpp` |
| `cg_animState` | `0` | `src/cgame/cg_main.cpp` |
| `cg_announcer` | `1` | `src/cgame/cg_main.cpp` |
| `cg_announcer` | `1` | `src/ui/ui_main.cpp` |
| `cg_artilleryHints` | `1` | `src/cgame/cg_main.cpp` |
| `cg_atmosphericEffects` | `1` | `src/cgame/cg_main.cpp` |
| `cg_autoAction` | `0` | `src/cgame/cg_main.cpp` |
| `cg_autoactivate` | `1` | `src/cgame/cg_main.cpp` |
| `cg_autoactivate` | `1` | `src/ui/ui_main.cpp` |
| `cg_autoRate` | `1` | `src/cgame/cg_main.cpp` |
| `cg_autoReload` | `1` | `src/cgame/cg_main.cpp` |
| `cg_autoReload` | `1` | `src/ui/ui_main.cpp` |
| `cg_autoswitch` | `2` | `src/cgame/cg_main.cpp` |
| `cg_bleedingIndicator` | `0` | `src/cgame/cg_main.cpp` |
| `cg_blinktime` | `100` | `src/cgame/cg_main.cpp` |
| `cg_bloodDamageBlend` | `1.0` | `src/cgame/cg_main.cpp` |
| `cg_bloodFlash` | `1.0` | `src/cgame/cg_main.cpp` |
| `cg_bloodFlash` | `1.0` | `src/ui/ui_main.cpp` |
| `cg_bloodTime` | `120` | `src/cgame/cg_main.cpp` |
| `cg_bobpitch` | `0.002` | `src/cgame/cg_main.cpp` |
| `cg_bobroll` | `0.002` | `src/cgame/cg_main.cpp` |
| `cg_bobup` | `0.005` | `src/cgame/cg_main.cpp` |
| `cg_bobyaw` | `0.002` | `src/cgame/cg_main.cpp` |
| `cg_botMenuType` | `0` | `src/ui/ui_main.cpp` |
| `cg_brassTime` | `2500` | `src/cgame/cg_main.cpp` |
| `cg_brassTime` | `2500` | `src/ui/ui_main.cpp` |
| `cg_bulletmode` | `0` | `src/cgame/static.cpp` |
| `cg_cameraOrbit` | `0` | `src/cgame/cg_main.cpp` |
| `cg_cameraOrbitDelay` | `50` | `src/cgame/cg_main.cpp` |
| `cg_centertime` | `5` | `src/cgame/cg_main.cpp` |
| `cg_clipboardName` | `` | `src/ui/ui_main.cpp` |
| `cg_compactSelector` | `0` | `src/cgame/cg_main.cpp` |
| `cg_complaintPopUp` | `1` | `src/cgame/cg_main.cpp` |
| `cg_complaintPopUp` | `1` | `src/ui/ui_main.cpp` |
| `cg_console` | `0` | `src/cgame/cg_main.cpp` |
| `cg_consoleShadowed` | `1` | `src/cgame/cg_main.cpp` |
| `cg_constructionProgress` | `0` | `src/cgame/cg_main.cpp` |
| `cg_coronafardist` | `1536` | `src/cgame/cg_main.cpp` |
| `cg_coronafardist` | `1536` | `src/ui/ui_main.cpp` |
| `cg_coronas` | `1` | `src/cgame/cg_main.cpp` |
| `cg_countryflags` | `1` | `src/cgame/cg_main.cpp` |
| `cg_covertops` | `0` | `src/cgame/static.cpp` |
| `cg_crosshairAlpha` | `1.0` | `src/cgame/cg_main.cpp` |
| `cg_crosshairAlpha` | `1.0` | `src/ui/ui_main.cpp` |
| `cg_crosshairAlphaAlt` | `1.0` | `src/cgame/cg_main.cpp` |
| `cg_crosshairAlphaAlt` | `1.0` | `src/ui/ui_main.cpp` |
| `cg_crosshairColor` | `White` | `src/cgame/cg_main.cpp` |
| `cg_crosshairColor` | `White` | `src/ui/ui_main.cpp` |
| `cg_crosshairColorAlt` | `White` | `src/cgame/cg_main.cpp` |
| `cg_crosshairColorAlt` | `White` | `src/ui/ui_main.cpp` |
| `cg_crosshairHealth` | `0` | `src/cgame/cg_main.cpp` |
| `cg_crosshairPulse` | `1` | `src/cgame/cg_main.cpp` |
| `cg_crosshairPulse` | `1` | `src/ui/ui_main.cpp` |
| `cg_crosshairSize` | `48` | `src/cgame/cg_main.cpp` |
| `cg_crosshairSize` | `48` | `src/ui/ui_main.cpp` |
| `cg_crosshairX` | `0` | `src/cgame/cg_main.cpp` |
| `cg_crosshairY` | `0` | `src/cgame/cg_main.cpp` |
| `cg_cursorHints` | `1` | `src/cgame/cg_main.cpp` |
| `cg_cursorHints` | `1` | `src/ui/ui_main.cpp` |
| `cg_cycleAllWeaps` | `1` | `src/cgame/cg_main.cpp` |
| `cg_damageIndicator` | `0` | `src/cgame/cg_main.cpp` |
| `cg_damageIndicatorDuration` | `650` | `src/cgame/cg_main.cpp` |
| `cg_damageIndicatorIntensity` | `100` | `src/cgame/cg_main.cpp` |
| `cg_damageIndicatorOpacity` | `80` | `src/cgame/cg_main.cpp` |
| `cg_damageIndicatorPalette` | `0` | `src/cgame/cg_main.cpp` |
| `cg_debuganim` | `0` | `src/cgame/cg_main.cpp` |
| `cg_debugDelag` | `0` | `src/cgame/cg_main.cpp` |
| `cg_debugevents` | `0` | `src/cgame/cg_main.cpp` |
| `cg_debugposition` | `0` | `src/cgame/cg_main.cpp` |
| `cg_debugSkills` | `0` | `src/cgame/cg_main.cpp` |
| `cg_deferPlayers` | `1` | `src/cgame/cg_main.cpp` |
| `cg_delag` | `1` | `src/cgame/cg_main.cpp` |
| `cg_descriptiveText` | `1` | `src/cgame/cg_main.cpp` |
| `cg_djHeight` | `1.4` | `src/cgame/static.cpp` |
| `cg_doubleJump` | `0` | `src/cgame/static.cpp` |
| `cg_draw2D` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawBuddies` | `1` | `src/ui/ui_main.cpp` |
| `cg_drawCam` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawClock` | `0` | `src/cgame/cg_main.cpp` |
| `cg_drawCompass` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawCompass` | `1` | `src/ui/ui_main.cpp` |
| `cg_drawCrosshair` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawCrosshair` | `4` | `src/ui/ui_main.cpp` |
| `cg_drawCrosshairNames` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawCrosshairNames` | `1` | `src/ui/ui_main.cpp` |
| `cg_drawCrosshairPickups` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawCrosshairPickups` | `1` | `src/ui/ui_main.cpp` |
| `cg_drawDisconnectIcon` | `0` | `src/cgame/cg_main.cpp` |
| `cg_drawFireteamOverlay` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawFPS` | `0` | `src/cgame/cg_main.cpp` |
| `cg_drawGun` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawGun` | `1` | `src/ui/ui_main.cpp` |
| `cg_drawGunAlpha` | `128` | `src/cgame/cg_main.cpp` |
| `cg_drawKillNotifications` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawNotifyText` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawObjectiveIndicators` | `2` | `src/cgame/cg_main.cpp` |
| `cg_drawPing` | `0` | `src/cgame/cg_main.cpp` |
| `cg_drawReinforcementTime` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawReinforcementTime` | `1` | `src/ui/ui_main.cpp` |
| `cg_drawRoundTimer` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawRoundTimer` | `1` | `src/ui/ui_main.cpp` |
| `cg_drawSmallPopupIcons` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawSnapshot` | `0` | `src/cgame/cg_main.cpp` |
| `cg_drawSpawnShieldTimer` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawSpeed` | `0` | `src/cgame/cg_main.cpp` |
| `cg_drawSpreadScale` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawStatus` | `1` | `src/cgame/cg_main.cpp` |
| `cg_drawTeamOverlay` | `2` | `src/cgame/cg_main.cpp` |
| `cg_drawWeaponIconFlash` | `0` | `src/cgame/cg_main.cpp` |
| `cg_dynamiteTime` | `0` | `src/cgame/static.cpp` |
| `cg_enableBreath` | `1` | `src/cgame/cg_main.cpp` |
| `cg_errordecay` | `100` | `src/cgame/cg_main.cpp` |
| `cg_etVersion` | `` | `src/cgame/cg_main.cpp` |
| `cg_fastSolids` | `1` | `src/cgame/cg_main.cpp` |
| `cg_fixedphysics` | `1` | `src/cgame/static.cpp` |
| `cg_fixedphysicsfps` | `125` | `src/cgame/static.cpp` |
| `cg_footsteps` | `1` | `src/cgame/cg_main.cpp` |
| `cg_fov` | `90` | `src/cgame/cg_main.cpp` |
| `cg_gibs` | `1` | `src/cgame/cg_main.cpp` |
| `cg_glow` | `0` | `src/cgame/static.cpp` |
| `cg_gun_frame` | `0` | `src/cgame/cg_main.cpp` |
| `cg_gunX` | `0` | `src/cgame/cg_main.cpp` |
| `cg_gunY` | `0` | `src/cgame/cg_main.cpp` |
| `cg_gunZ` | `0` | `src/cgame/cg_main.cpp` |
| `cg_hitmarker` | `0` | `src/cgame/cg_main.cpp` |
| `cg_hitmarkerDuration` | `300` | `src/cgame/cg_main.cpp` |
| `cg_hitmarkerElimination` | `0` | `src/cgame/cg_main.cpp` |
| `cg_hitmarkerEliminationSound` | `0` | `src/cgame/cg_main.cpp` |
| `cg_hitmarkerPalette` | `0` | `src/cgame/cg_main.cpp` |
| `cg_hitmarkerSize` | `100` | `src/cgame/cg_main.cpp` |
| `cg_hitmarkerThickness` | `100` | `src/cgame/cg_main.cpp` |
| `cg_hitmode` | `0` | `src/cgame/static.cpp` |
| `cg_hitsounds` | `1` | `src/cgame/cg_main.cpp` |
| `cg_hudAlpha` | `1.0` | `src/cgame/cg_main.cpp` |
| `cg_hudAnnouncementLayout` | `` | `src/cgame/cg_main.cpp` |
| `cg_hudBackgroundColor` | `0.16 0.2 0.17 0.8` | `src/cgame/cg_main.cpp` |
| `cg_hudBorderColor` | `0.5 0.5 0.5 0.5` | `src/cgame/cg_main.cpp` |
| `cg_hudCenterPrintLayout` | `` | `src/cgame/cg_main.cpp` |
| `cg_hudChatLayout` | `` | `src/cgame/cg_main.cpp` |
| `cg_hudGameNotificationLayout` | `` | `src/cgame/cg_main.cpp` |
| `cg_hudKillFeedLayout` | `` | `src/cgame/cg_main.cpp` |
| `cg_hudObjectiveLayout` | `` | `src/cgame/cg_main.cpp` |
| `cg_hudPersonalKillLayout` | `` | `src/cgame/cg_main.cpp` |
| `cg_ignore` | `0` | `src/cgame/cg_main.cpp` |
| `cg_instanttapout` | `0` | `src/cgame/cg_main.cpp` |
| `cg_jaymiscflags` | `0` | `src/cgame/cg_main.cpp` |
| `cg_killspreesounds` | `1` | `src/cgame/cg_main.cpp` |
| `cg_lagometer` | `0` | `src/cgame/cg_main.cpp` |
| `cg_letterbox` | `0` | `src/cgame/cg_main.cpp` |
| `cg_liveStats` | `0` | `src/cgame/cg_main.cpp` |
| `cg_locationJustify` | `0` | `src/cgame/cg_main.cpp` |
| `cg_locationMaxChars` | `25` | `src/cgame/cg_main.cpp` |
| `cg_locationMode` | `0` | `src/cgame/cg_main.cpp` |
| `cg_mapZoom` | `5.159` | `src/cgame/cg_main.cpp` |
| `cg_marktime` | `20000` | `src/cgame/cg_main.cpp` |
| `cg_marktime` | `20000` | `src/ui/ui_main.cpp` |
| `cg_maxCovertOps` | `-1` | `src/cgame/static.cpp` |
| `cg_maxEngineers` | `-1` | `src/cgame/static.cpp` |
| `cg_maxFieldOps` | `-1` | `src/cgame/static.cpp` |
| `cg_maxFlamers` | `-1` | `src/cgame/static.cpp` |
| `cg_maxGrenLaunchers` | `-1` | `src/cgame/static.cpp` |
| `cg_maxM97s` | `-1` | `src/cgame/static.cpp` |
| `cg_maxMedics` | `-1` | `src/cgame/static.cpp` |
| `cg_maxMG42s` | `-1` | `src/cgame/static.cpp` |
| `cg_maxMortars` | `-1` | `src/cgame/static.cpp` |
| `cg_maxPanzers` | `-1` | `src/cgame/static.cpp` |
| `cg_message` | `1` | `src/cgame/cg_main.cpp` |
| `cg_messagePlayer` | `` | `src/cgame/cg_main.cpp` |
| `cg_messagePlayerName` | `` | `src/cgame/cg_main.cpp` |
| `cg_messageType` | `1` | `src/cgame/cg_main.cpp` |
| `cg_misc` | `0` | `src/cgame/static.cpp` |
| `cg_muzzleFlash` | `1` | `src/cgame/cg_main.cpp` |
| `cg_noAmmoAutoSwitch` | `1` | `src/cgame/cg_main.cpp` |
| `cg_noAmmoAutoSwitch` | `1` | `src/ui/ui_main.cpp` |
| `cg_noCharge` | `0` | `src/cgame/static.cpp` |
| `cg_noplayeranims` | `0` | `src/cgame/cg_main.cpp` |
| `cg_nopredict` | `0` | `src/cgame/cg_main.cpp` |
| `cg_noReload` | `0` | `src/cgame/static.cpp` |
| `cg_norender` | `0` | `src/cgame/cg_main.cpp` |
| `cg_noTaunt` | `0` | `src/cgame/cg_main.cpp` |
| `cg_noVoiceChats` | `0` | `src/cgame/cg_main.cpp` |
| `cg_noVoiceText` | `0` | `src/cgame/cg_main.cpp` |
| `cg_numPopups` | `10` | `src/cgame/cg_main.cpp` |
| `cg_obituaryFilter` | `0` | `src/cgame/cg_main.cpp` |
| `cg_obituaryLocation` | `0` | `src/cgame/cg_main.cpp` |
| `cg_objectiveIndicatorMaxDist` | `500` | `src/cgame/cg_main.cpp` |
| `cg_optimizePrediction` | `1` | `src/cgame/cg_main.cpp` |
| `cg_panzerWar` | `0` | `src/cgame/static.cpp` |
| `cg_parazit_buildTarget` | `<PARAZIT_buildTarget>` | `src/cgame/cg_main.cpp` |
| `cg_parazit_repoLCDate` | `<PARAZIT_repoLCDate>` | `src/cgame/cg_main.cpp` |
| `cg_parazit_repoLCRev` | `<PARAZIT_repoLCRev>` | `src/cgame/cg_main.cpp` |
| `cg_parazit_repoUUID` | `<PARAZIT_repoUUID>` | `src/cgame/cg_main.cpp` |
| `cg_parazitAIAssistantHUD` | `1` | `src/cgame/cg_main.cpp` |
| `cg_parazitAmmoInfo` | `1` | `src/cgame/cg_main.cpp` |
| `cg_parazitAnnouncer` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitArtilleryAlert` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitCinematicDeathCam` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitDisguiseStatus` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitDualAllClasses` | `0` | `src/cgame/static.cpp` |
| `cg_parazitDualAmmo` | `100` | `src/cgame/static.cpp` |
| `cg_parazitDualAmmoHUD` | `1` | `src/cgame/cg_main.cpp` |
| `cg_parazitDualClassMask` | `31` | `src/cgame/static.cpp` |
| `cg_parazitDualDamage` | `100` | `src/cgame/static.cpp` |
| `cg_parazitDualDrop` | `1` | `src/cgame/static.cpp` |
| `cg_parazitDualFireMode` | `0` | `src/cgame/static.cpp` |
| `cg_parazitDualFriendlyFire` | `1` | `src/cgame/static.cpp` |
| `cg_parazitDualHands` | `1` | `src/cgame/cg_main.cpp` |
| `cg_parazitDualPickup` | `1` | `src/cgame/static.cpp` |
| `cg_parazitDualRecoil` | `100` | `src/cgame/static.cpp` |
| `cg_parazitDualReload` | `100` | `src/cgame/static.cpp` |
| `cg_parazitDualTeamMode` | `0` | `src/cgame/static.cpp` |
| `cg_parazitDualWeapons` | `0` | `src/cgame/static.cpp` |
| `cg_parazitDualWeaponTypes` | `31` | `src/cgame/static.cpp` |
| `cg_parazitDynamiteVariant` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitExplosionDetail` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitHeadshotLabel` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitHeadshotSound` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitHelmetPhysics` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitImpactEffects` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitKillCam` | `1` | `src/cgame/cg_main.cpp` |
| `cg_parazitKillDetails` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitKillFeedAnim` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitKillFeedAnimTime` | `200` | `src/cgame/cg_main.cpp` |
| `cg_parazitMeleeChoice` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitMissileCamTypes` | `47` | `src/cgame/cg_main.cpp` |
| `cg_parazitMuzzleFlash` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitObjectiveCam` | `1` | `src/cgame/cg_main.cpp` |
| `cg_parazitObjectiveProgress` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitRecoilMaxAngle` | `12` | `src/cgame/cg_main.cpp` |
| `cg_parazitRecoilRecovery` | `100` | `src/cgame/cg_main.cpp` |
| `cg_parazitRecoilScale` | `100` | `src/cgame/cg_main.cpp` |
| `cg_parazitScoreboardIntegrity` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitScoreboardRank` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitScoreboardRoles` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitSmokeDetail` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitSniperBreath` | `0` | `src/cgame/static.cpp` |
| `cg_parazitSoundDebug` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitSpectatorInfo` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitSupportCam` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitSuppression` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitTacticalIcons` | `1` | `src/cgame/cg_main.cpp` |
| `cg_parazitTacticalIconSize` | `26` | `src/cgame/cg_main.cpp` |
| `cg_parazitTacticalPing` | `1` | `src/cgame/cg_main.cpp` |
| `cg_parazitTracerHD` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitWeaponRecoil` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitWoundEffects` | `0` | `src/cgame/cg_main.cpp` |
| `cg_parazitWoundIntensity` | `100` | `src/cgame/cg_main.cpp` |
| `cg_parazitWoundMinInterval` | `80` | `src/cgame/cg_main.cpp` |
| `cg_pmblock` | `0` | `src/cgame/cg_main.cpp` |
| `cg_pmsounds` | `1` | `src/cgame/cg_main.cpp` |
| `cg_poisonSyringes` | `0` | `src/cgame/static.cpp` |
| `cg_popupFadeTime` | `2500` | `src/cgame/cg_main.cpp` |
| `cg_popupLimboMenu` | `1` | `src/cgame/cg_main.cpp` |
| `cg_popupTime` | `0` | `src/cgame/cg_main.cpp` |
| `cg_popupWaitTime` | `5000` | `src/cgame/cg_main.cpp` |
| `cg_predictItems` | `1` | `src/cgame/cg_main.cpp` |
| `cg_printObjectiveInfo` | `1` | `src/cgame/cg_main.cpp` |
| `cg_printObjectiveInfo` | `1` | `src/ui/ui_main.cpp` |
| `cg_proneDelay` | `0` | `src/cgame/static.cpp` |
| `cg_przacAntiTamper` | `0` | `src/cgame/static.cpp` |
| `cg_przacEnabled` | `0` | `src/cgame/static.cpp` |
| `cg_przacMemoryScan` | `0` | `src/cgame/static.cpp` |
| `cg_przacModuleScan` | `0` | `src/cgame/static.cpp` |
| `cg_przacSpeedhack` | `0` | `src/cgame/static.cpp` |
| `cg_quickMessageAlt` | `0` | `src/cgame/cg_main.cpp` |
| `cg_railTrailTime` | `400` | `src/cgame/cg_main.cpp` |
| `cg_recording_statusline` | `9` | `src/cgame/cg_main.cpp` |
| `cg_runpitch` | `0.002` | `src/cgame/cg_main.cpp` |
| `cg_runroll` | `0.005` | `src/cgame/cg_main.cpp` |
| `cg_savedRate` | `0` | `src/cgame/cg_main.cpp` |
| `cg_selectedPlayer` | `0` | `src/ui/ui_main.cpp` |
| `cg_selectedPlayerName` | `` | `src/ui/ui_main.cpp` |
| `cg_shadows` | `1` | `src/cgame/cg_main.cpp` |
| `cg_shellShockEffects` | `7` | `src/cgame/cg_main.cpp` |
| `cg_showblood` | `1` | `src/cgame/cg_main.cpp` |
| `cg_showblood` | `1` | `src/ui/ui_main.cpp` |
| `cg_showmiss` | `0` | `src/cgame/cg_main.cpp` |
| `cg_sk5_battle` | `0` | `src/cgame/static.cpp` |
| `cg_sk5_cvops` | `0` | `src/cgame/static.cpp` |
| `cg_sk5_eng` | `0` | `src/cgame/static.cpp` |
| `cg_sk5_fdops` | `0` | `src/cgame/static.cpp` |
| `cg_sk5_lightweap` | `0` | `src/cgame/static.cpp` |
| `cg_sk5_medic` | `0` | `src/cgame/static.cpp` |
| `cg_sk5_soldier` | `0` | `src/cgame/static.cpp` |
| `cg_skills` | `0` | `src/cgame/static.cpp` |
| `cg_skybox` | `1` | `src/cgame/cg_main.cpp` |
| `cg_sniperWar` | `0` | `src/cgame/static.cpp` |
| `cg_spawnInvulNoClip` | `0` | `src/cgame/static.cpp` |
| `cg_specHelp` | `1` | `src/cgame/cg_main.cpp` |
| `cg_speedRefresh` | `100` | `src/cgame/cg_main.cpp` |
| `cg_stats` | `0` | `src/cgame/cg_main.cpp` |
| `cg_stereoSeparation` | `0.4` | `src/cgame/cg_main.cpp` |
| `cg_swingSpeed` | `0.1` | `src/cgame/cg_main.cpp` |
| `cg_teamChatHeight` | `8` | `src/cgame/cg_main.cpp` |
| `cg_teamChatsOnly` | `0` | `src/cgame/cg_main.cpp` |
| `cg_teamChatTime` | `8000` | `src/cgame/cg_main.cpp` |
| `cg_thirdPerson` | `0` | `src/cgame/cg_main.cpp` |
| `cg_thirdPersonAngle` | `0` | `src/cgame/cg_main.cpp` |
| `cg_thirdPersonRange` | `80` | `src/cgame/cg_main.cpp` |
| `cg_timescaleFadeEnd` | `1` | `src/cgame/cg_main.cpp` |
| `cg_timescaleFadeSpeed` | `0` | `src/cgame/cg_main.cpp` |
| `cg_tracerchance` | `0.4` | `src/cgame/cg_main.cpp` |
| `cg_tracerlength` | `160` | `src/cgame/cg_main.cpp` |
| `cg_tracerSpeed` | `4500` | `src/cgame/cg_main.cpp` |
| `cg_tracerwidth` | `0.8` | `src/cgame/cg_main.cpp` |
| `cg_uinfo` | `0` | `src/cgame/cg_main.cpp` |
| `cg_useScreenshotJPEG` | `1` | `src/cgame/cg_main.cpp` |
| `cg_useScreenshotJPEG` | `1` | `src/ui/ui_main.cpp` |
| `cg_useWeapsForZoom` | `1` | `src/cgame/cg_main.cpp` |
| `cg_useWeapsForZoom` | `1` | `src/ui/ui_main.cpp` |
| `cg_voiceSpriteTime` | `6000` | `src/cgame/cg_main.cpp` |
| `cg_voicespritetime` | `6000` | `src/ui/ui_main.cpp` |
| `cg_watermarkOpacity` | `1.0` | `src/cgame/cg_main.cpp` |
| `cg_weaponCycleDelay` | `150` | `src/cgame/cg_main.cpp` |
| `cg_weapons` | `0` | `src/cgame/static.cpp` |
| `cg_weaponsenable` | `0` | `src/cgame/static.cpp` |
| `cg_wolfparticles` | `1` | `src/cgame/cg_main.cpp` |
| `cg_wolfparticles` | `1` | `src/ui/ui_main.cpp` |
| `cg_wolfrof` | `0` | `src/cgame/static.cpp` |
| `cg_xmod_title` | `<PARAZIT_title>` | `src/cgame/cg_main.cpp` |
| `cg_zoomDefaultBinoc` | `22.5` | `src/cgame/cg_main.cpp` |
| `cg_zoomDefaultFG` | `55` | `src/cgame/cg_main.cpp` |
| `cg_zoomDefaultSniper` | `20` | `src/cgame/cg_main.cpp` |
| `cg_zoomDefaultSniper` | `20` | `src/ui/ui_main.cpp` |
| `cg_zoomDefaultSnooper` | `40` | `src/cgame/cg_main.cpp` |
| `cg_zoomfov` | `22.5` | `src/cgame/cg_main.cpp` |
| `cg_zoomStepBinoc` | `3` | `src/cgame/cg_main.cpp` |
| `cg_zoomStepFG` | `10` | `src/cgame/cg_main.cpp` |
| `cg_zoomStepSniper` | `2` | `src/cgame/cg_main.cpp` |
| `cg_zoomstepsniper` | `2` | `src/ui/ui_main.cpp` |
| `cg_zoomStepSnooper` | `5` | `src/cgame/cg_main.cpp` |
| `cl_bypassMouseInput` | `0` | `src/ui/ui_main.cpp` |
| `cl_cpu` | `` | `src/cgame/static.cpp` |
| `cl_defaultProfile` | `` | `src/ui/ui_main.cpp` |
| `cl_demofilename` | `` | `src/cgame/cg_main.cpp` |
| `cl_demooffset` | `0` | `src/cgame/cg_main.cpp` |
| `cl_demorecording` | `0` | `src/cgame/cg_main.cpp` |
| `cl_mac` | `` | `src/cgame/static.cpp` |
| `cl_maxpackets` | `30` | `src/cgame/static.cpp` |
| `cl_paused` | `0` | `src/cgame/cg_main.cpp` |
| `cl_profile` | `` | `src/ui/ui_main.cpp` |
| `cl_timeNudge` | `0` | `src/cgame/static.cpp` |
| `cl_wavefilename` | `` | `src/cgame/cg_main.cpp` |
| `cl_waveoffset` | `0` | `src/cgame/cg_main.cpp` |
| `cl_waverecording` | `0` | `src/cgame/cg_main.cpp` |
| `com_buildScript` | `0` | `src/cgame/cg_main.cpp` |
| `com_cameraMode` | `0` | `src/cgame/cg_main.cpp` |
| `debug_protocol` | `` | `src/ui/ui_main.cpp` |
| `demo_avifpsF1` | `0` | `src/cgame/cg_main.cpp` |
| `demo_avifpsF2` | `10` | `src/cgame/cg_main.cpp` |
| `demo_avifpsF3` | `15` | `src/cgame/cg_main.cpp` |
| `demo_avifpsF4` | `20` | `src/cgame/cg_main.cpp` |
| `demo_avifpsF5` | `24` | `src/cgame/cg_main.cpp` |
| `demo_drawTimeScale` | `1` | `src/cgame/cg_main.cpp` |
| `demo_infoWindow` | `1` | `src/cgame/cg_main.cpp` |
| `developer` | `0` | `src/cgame/cg_main.cpp` |
| `g_altStopwatchMode` | `0` | `src/ui/ui_main.cpp` |
| `g_antilag` | `1` | `src/cgame/cg_main.cpp` |
| `g_antilag` | `1` | `src/ui/ui_main.cpp` |
| `g_arenasFile` | `` | `src/ui/ui_main.cpp` |
| `g_botsFile` | `` | `src/ui/ui_main.cpp` |
| `g_complaintlimit` | `6` | `src/ui/ui_main.cpp` |
| `g_currentCampaign` | `` | `src/ui/ui_main.cpp` |
| `g_currentCampaignMap` | `0` | `src/ui/ui_main.cpp` |
| `g_doWarmup` | `0` | `src/ui/ui_main.cpp` |
| `g_friendlyFire` | `1` | `src/ui/ui_main.cpp` |
| `g_gametype` | `0` | `src/cgame/cg_main.cpp` |
| `g_gameType` | `4` | `src/ui/ui_main.cpp` |
| `g_heavyWeaponRestriction` | `100` | `src/ui/ui_main.cpp` |
| `g_inactivity` | `0` | `src/ui/ui_main.cpp` |
| `g_ipcomplaintlimit` | `3` | `src/ui/ui_main.cpp` |
| `g_lms_followTeamOnly` | `1` | `src/ui/ui_main.cpp` |
| `g_lms_matchlimit` | `2` | `src/ui/ui_main.cpp` |
| `g_lms_roundlimit` | `3` | `src/ui/ui_main.cpp` |
| `g_maxLives` | `0` | `src/ui/ui_main.cpp` |
| `g_movespeed` | `76` | `src/cgame/cg_main.cpp` |
| `g_oldCampaign` | `` | `src/ui/ui_main.cpp` |
| `g_password` | `none` | `src/ui/ui_main.cpp` |
| `g_spAwards` | `` | `src/ui/ui_main.cpp` |
| `g_spectatorInactivity` | `0` | `src/ui/ui_main.cpp` |
| `g_spScores1` | `` | `src/ui/ui_main.cpp` |
| `g_spScores2` | `` | `src/ui/ui_main.cpp` |
| `g_spScores3` | `` | `src/ui/ui_main.cpp` |
| `g_spScores4` | `` | `src/ui/ui_main.cpp` |
| `g_spScores5` | `` | `src/ui/ui_main.cpp` |
| `g_spSkill` | `2` | `src/ui/ui_main.cpp` |
| `g_spVideos` | `` | `src/ui/ui_main.cpp` |
| `g_teamForceBalance` | `0` | `src/ui/ui_main.cpp` |
| `g_warmup` | `60` | `src/ui/ui_main.cpp` |
| `gameState` | `-1` | `src/cgame/static.cpp` |
| `headModel` | `` | `src/ui/ui_main.cpp` |
| `m_pitch` | `0.022` | `src/cgame/cg_main.cpp` |
| `match_latejoin` | `1` | `src/ui/ui_main.cpp` |
| `match_minplayers` | `<MATCH_MINPLAYERS>` | `src/ui/ui_main.cpp` |
| `match_mutespecs` | `0` | `src/ui/ui_main.cpp` |
| `match_readypercent` | `100` | `src/ui/ui_main.cpp` |
| `match_timeoutcount` | `3` | `src/ui/ui_main.cpp` |
| `match_timeoutlength` | `180` | `src/ui/ui_main.cpp` |
| `match_warmupDamage` | `1` | `src/ui/ui_main.cpp` |
| `mv_sensitivity` | `20` | `src/cgame/cg_main.cpp` |
| `ncsproto` | `1` | `src/cgame/cg_main.cpp` |
| `parazit_dropack` | `1` | `src/cgame/cg_main.cpp` |
| `parazit_tinfo` | `1` | `src/cgame/cg_main.cpp` |
| `pmove_fixed` | `0` | `src/cgame/cg_main.cpp` |
| `pmove_msec` | `8` | `src/cgame/cg_main.cpp` |
| `rate` | `` | `src/cgame/static.cpp` |
| `refereePassword` | `none` | `src/ui/ui_main.cpp` |
| `sensitivity` | `5` | `src/cgame/cg_main.cpp` |
| `server1` | `` | `src/ui/ui_main.cpp` |
| `server10` | `` | `src/ui/ui_main.cpp` |
| `server11` | `` | `src/ui/ui_main.cpp` |
| `server12` | `` | `src/ui/ui_main.cpp` |
| `server13` | `` | `src/ui/ui_main.cpp` |
| `server14` | `` | `src/ui/ui_main.cpp` |
| `server15` | `` | `src/ui/ui_main.cpp` |
| `server16` | `` | `src/ui/ui_main.cpp` |
| `server2` | `` | `src/ui/ui_main.cpp` |
| `server3` | `` | `src/ui/ui_main.cpp` |
| `server4` | `` | `src/ui/ui_main.cpp` |
| `server5` | `` | `src/ui/ui_main.cpp` |
| `server6` | `` | `src/ui/ui_main.cpp` |
| `server7` | `` | `src/ui/ui_main.cpp` |
| `server8` | `` | `src/ui/ui_main.cpp` |
| `server9` | `` | `src/ui/ui_main.cpp` |
| `server_autoconfig` | `0` | `src/ui/ui_main.cpp` |
| `server_motd0` | ` ^NEnemy Territory ^7MOTD ` | `src/ui/ui_main.cpp` |
| `server_motd1` | `` | `src/ui/ui_main.cpp` |
| `server_motd2` | `` | `src/ui/ui_main.cpp` |
| `server_motd3` | `` | `src/ui/ui_main.cpp` |
| `server_motd4` | `` | `src/ui/ui_main.cpp` |
| `server_motd5` | `` | `src/ui/ui_main.cpp` |
| `snaps` | `` | `src/cgame/static.cpp` |
| `sv_fps` | `20` | `src/cgame/static.cpp` |
| `sv_maxRate` | `90000` | `src/cgame/static.cpp` |
| `sv_maxRate` | `0` | `src/ui/ui_main.cpp` |
| `team_maxPanzers` | `-1` | `src/ui/ui_main.cpp` |
| `team_maxplayers` | `0` | `src/ui/ui_main.cpp` |
| `team_nocontrols` | `0` | `src/ui/ui_main.cpp` |
| `timescale` | `1` | `src/cgame/cg_main.cpp` |
| `ui_autoredirect` | `0` | `src/ui/ui_main.cpp` |
| `ui_bigFont` | `0.4` | `src/cgame/cg_main.cpp` |
| `ui_blackout` | `0` | `src/cgame/cg_main.cpp` |
| `ui_blackout` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserGameType` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserMaster` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserShowAntilag` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserShowEmptyOrFull` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserShowFriendlyFire` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserShowMaxlives` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserShowParazitOnly` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserShowPasswordProtected` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserShowPunkBuster` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserShowTeamBalanced` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserShowWeaponsRestricted` | `0` | `src/ui/ui_main.cpp` |
| `ui_browserSortKey` | `4` | `src/ui/ui_main.cpp` |
| `ui_campaignIndex` | `0` | `src/ui/ui_main.cpp` |
| `ui_cdkeychecked` | `0` | `src/ui/ui_main.cpp` |
| `ui_class` | `Soldier` | `src/ui/ui_main.cpp` |
| `ui_cmd` | `` | `src/ui/ui_main.cpp` |
| `ui_ctf_capturelimit` | `8` | `src/ui/ui_main.cpp` |
| `ui_ctf_friendly` | `0` | `src/ui/ui_main.cpp` |
| `ui_ctf_timelimit` | `30` | `src/ui/ui_main.cpp` |
| `ui_currentCampaign` | `0` | `src/ui/ui_main.cpp` |
| `ui_currentCampaignCompleted` | `0` | `src/ui/ui_main.cpp` |
| `ui_currentMap` | `0` | `src/ui/ui_main.cpp` |
| `ui_currentNetCampaign` | `0` | `src/ui/ui_main.cpp` |
| `ui_currentNetMap` | `0` | `src/ui/ui_main.cpp` |
| `ui_dedicated` | `0` | `src/ui/ui_main.cpp` |
| `ui_ffa_fraglimit` | `20` | `src/ui/ui_main.cpp` |
| `ui_ffa_timelimit` | `0` | `src/ui/ui_main.cpp` |
| `ui_gametype` | `3` | `src/ui/ui_main.cpp` |
| `ui_glCustom` | `4` | `src/ui/ui_main.cpp` |
| `ui_handedness` | `` | `src/ui/ui_main.cpp` |
| `ui_isSpectator` | `1` | `src/ui/ui_main.cpp` |
| `ui_joinGametype` | `-1` | `src/ui/ui_main.cpp` |
| `ui_limboMode` | `0` | `src/ui/ui_main.cpp` |
| `ui_limboObjective` | `0` | `src/ui/ui_main.cpp` |
| `ui_limboOptions` | `0` | `src/ui/ui_main.cpp` |
| `ui_limboPrevOptions` | `0` | `src/ui/ui_main.cpp` |
| `ui_mapIndex` | `0` | `src/ui/ui_main.cpp` |
| `ui_master` | `0` | `src/ui/ui_main.cpp` |
| `ui_menuFiles` | `ui/menus.txt` | `src/ui/ui_main.cpp` |
| `ui_netGametype` | `4` | `src/ui/ui_main.cpp` |
| `ui_netSource` | `1` | `src/ui/ui_main.cpp` |
| `ui_notebookCurrentPage` | `1` | `src/ui/ui_main.cpp` |
| `ui_objective` | `` | `src/ui/ui_main.cpp` |
| `ui_parazit_buildTarget` | `<PARAZIT_buildTarget>` | `src/ui/ui_main.cpp` |
| `ui_parazit_repoLCDate` | `<PARAZIT_repoLCDate>` | `src/ui/ui_main.cpp` |
| `ui_parazit_repoLCRev` | `<PARAZIT_repoLCRev>` | `src/ui/ui_main.cpp` |
| `ui_parazit_repoUUID` | `<PARAZIT_repoUUID>` | `src/ui/ui_main.cpp` |
| `ui_parazit_title` | `<PARAZIT_title>` | `src/ui/ui_main.cpp` |
| `ui_parazitAnimatedLogo` | `0` | `src/ui/ui_main.cpp` |
| `ui_parazitDynamicBackground` | `0` | `src/ui/ui_main.cpp` |
| `ui_parazitEvidenceMP40` | `` | `src/ui/ui_main.cpp` |
| `ui_parazitEvidencePRZAC` | `` | `src/ui/ui_main.cpp` |
| `ui_parazitEvidenceReports` | `` | `src/ui/ui_main.cpp` |
| `ui_parazitEvidenceRequest` | `0` | `src/ui/ui_main.cpp` |
| `ui_parazitEvidenceStatus` | `` | `src/ui/ui_main.cpp` |
| `ui_parazitEvidenceSten` | `` | `src/ui/ui_main.cpp` |
| `ui_parazitEvidenceTarget` | `` | `src/ui/ui_main.cpp` |
| `ui_parazitEvidenceThompson` | `` | `src/ui/ui_main.cpp` |
| `ui_parazitReportCategory` | `1` | `src/ui/ui_main.cpp` |
| `ui_parazitReportDescription` | `` | `src/ui/ui_main.cpp` |
| `ui_parazitReportFeedback` | `` | `src/ui/ui_main.cpp` |
| `ui_parazitTargetSlot` | `3` | `src/ui/ui_main.cpp` |
| `ui_parazitTimerSeconds` | `15` | `src/ui/ui_main.cpp` |
| `ui_parazitWelcomeAuto` | `0` | `src/ui/ui_main.cpp` |
| `ui_parazitWelcomeSeen` | `0` | `src/ui/ui_main.cpp` |
| `ui_parazitWelcomeServer` | `` | `src/ui/ui_main.cpp` |
| `ui_prevClass` | `-1` | `src/ui/ui_main.cpp` |
| `ui_prevTeam` | `-1` | `src/ui/ui_main.cpp` |
| `ui_prevWeapon` | `-1` | `src/ui/ui_main.cpp` |
| `ui_profile` | `` | `src/ui/ui_main.cpp` |
| `ui_profile_mousePitch` | `` | `src/ui/ui_main.cpp` |
| `ui_Q3Model` | `1` | `src/ui/ui_main.cpp` |
| `ui_r_gamma` | `` | `src/ui/ui_main.cpp` |
| `ui_r_mode` | `` | `src/ui/ui_main.cpp` |
| `ui_rate` | `` | `src/ui/ui_main.cpp` |
| `ui_sensitivity` | `` | `src/ui/ui_main.cpp` |
| `ui_serverStatusTimeOut` | `7000` | `src/ui/ui_main.cpp` |
| `ui_showtooltips` | `1` | `src/ui/ui_main.cpp` |
| `ui_smallFont` | `0.25` | `src/cgame/cg_main.cpp` |
| `ui_spSelection` | `` | `src/ui/ui_main.cpp` |
| `ui_team` | `Axis` | `src/ui/ui_main.cpp` |
| `ui_team_fraglimit` | `0` | `src/ui/ui_main.cpp` |
| `ui_team_friendly` | `1` | `src/ui/ui_main.cpp` |
| `ui_team_timelimit` | `20` | `src/ui/ui_main.cpp` |
| `ui_teamArenaFirstRun` | `0` | `src/ui/ui_main.cpp` |
| `ui_userAlliedRespawnTime` | `0` | `src/ui/ui_main.cpp` |
| `ui_userAxisRespawnTime` | `0` | `src/ui/ui_main.cpp` |
| `ui_userTimeLimit` | `0` | `src/ui/ui_main.cpp` |
| `ui_weapon` | `MP 40` | `src/ui/ui_main.cpp` |
| `vote_allow_antilag` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_comp` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_friendlyfire` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_gametype` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_kick` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_map` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_mutespecs` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_muting` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_nextmap` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_pub` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_referee` | `0` | `src/ui/ui_main.cpp` |
| `vote_allow_shuffleteamsxp` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_swapteams` | `1` | `src/ui/ui_main.cpp` |
| `vote_allow_timelimit` | `0` | `src/ui/ui_main.cpp` |
| `vote_allow_warmupdamage` | `1` | `src/ui/ui_main.cpp` |
| `vote_limit` | `5` | `src/ui/ui_main.cpp` |
| `vote_percent` | `50` | `src/ui/ui_main.cpp` |
| `com_maxfps` | `30 .. 500` | PRZAC policy |
| `r_flares` | `0 .. 1` | PRZAC policy |
| `cl_maxpackets` | `30 .. 125` | PRZAC policy |
| `cl_bobup` | `0 .. 0.01` | PRZAC policy |
| `cg_fov` | `90 .. 120` | PRZAC policy |
| `rate` | `25000 .. 90000` | PRZAC policy |
| `r_subdivisions` | `1 .. 20` | PRZAC policy |
| `r_lodcurveerror` | `60 .. 500` | PRZAC policy |
| `r_picmip` | `0 .. 2` | PRZAC policy |
| `snaps` | `20` | PRZAC policy |
| `r_colorMipLevels` | `0` | PRZAC policy |
| `r_drawentities` | `1` | PRZAC policy |
| `r_drawworld` | `1` | PRZAC policy |
| `r_lightmap` | `0` | PRZAC policy |
| `r_showmodelbounds` | `0` | PRZAC policy |
| `r_shownormals` | `0` | PRZAC policy |
| `r_wolffog` | `1` | PRZAC policy |
| `r_zfar` | `0` | PRZAC policy |
| `r_showtris` | `0` | PRZAC policy |
| `r_znear` | `3` | PRZAC policy |
| `cl_freelook` | `1` | PRZAC policy |
| `cl_timenudge` | `0` | PRZAC policy |
| `cg_pmColor` | `0` | PRZAC policy |
| `cl_pitchspeed` | `140` | PRZAC policy |
| `cl_yawspeed` | `140` | PRZAC policy |
| `cg_atmosphericEffects` | `1` | PRZAC policy |
| `cg_wolfparticles` | `1` | PRZAC policy |
| `r_fastsky` | `0` | PRZAC policy |
| `cg_advancedHealthIndicator` | `1` | PRZAC policy |
| `cg_constructionProgress` | `1` | PRZAC policy |
| `cg_parazitObjectiveProgress` | `1` | PRZAC policy |
| `cg_bleedingIndicator` | `1` | PRZAC policy |
| `cg_parazitDisguiseStatus` | `1` | PRZAC policy |
| `cg_parazitArtilleryAlert` | `1` | PRZAC policy |
| `cg_liveStats` | `1` | PRZAC policy |
| `cg_compactSelector` | `1` | PRZAC policy |
| `cg_parazitKillDetails` | `1` | PRZAC policy |
| `cg_parazitScoreboardRoles` | `1` | PRZAC policy |
| `cg_parazitScoreboardIntegrity` | `1` | PRZAC policy |
| `cg_parazitScoreboardRank` | `1` | PRZAC policy |
| `cg_drawFireteamOverlay` | `2` | PRZAC policy |
| `cg_obituaryLocation` | `2` | PRZAC policy |
| `cg_hitmarker` | `0` | PRZAC policy |
| `cg_hitmarkerElimination` | `0` | PRZAC policy |
| `cg_hitmarkerEliminationSound` | `0` | PRZAC policy |
| `cg_damageIndicator` | `1` | PRZAC policy |
| `cg_parazitHeadshotSound` | `1` | PRZAC policy |
| `cg_parazitKillFeedAnim` | `1` | PRZAC policy |
| `cg_parazitWeaponRecoil` | `1` | PRZAC policy |
| `cg_parazitSuppression` | `1` | PRZAC policy |
| `cg_parazitWoundEffects` | `1` | PRZAC policy |
| `cg_parazitMuzzleFlash` | `1` | PRZAC policy |
| `cg_parazitImpactEffects` | `1` | PRZAC policy |
| `cg_parazitSmokeDetail` | `1` | PRZAC policy |
| `cg_parazitExplosionDetail` | `1` | PRZAC policy |
| `cg_parazitAnnouncer` | `1` | PRZAC policy |
| `cg_parazitKillCam` | `1` | PRZAC policy |
| `cg_parazitCinematicDeathCam` | `1` | PRZAC policy |
| `cg_parazitObjectiveCam` | `1` | PRZAC policy |
| `cg_parazitSupportCam` | `1` | PRZAC policy |
| `cg_parazitMissileCamTypes` | `47` | PRZAC policy |
| `ui_parazitAnimatedLogo` | `1` | PRZAC policy |
| `ui_parazitDynamicBackground` | `1` | PRZAC policy |
| `ui_parazitWelcomeAuto` | `1` | PRZAC policy |
| `cg_parazitDynamiteVariant` | `0` | PRZAC policy |
| `cg_shellShockEffects` | `7` | PRZAC policy |
| `cg_hitmarkerDuration` | `300` | PRZAC policy |
| `cg_hitmarkerPalette` | `1` | PRZAC policy |
| `cg_damageIndicatorDuration` | `650` | PRZAC policy |
| `cg_damageIndicatorPalette` | `0` | PRZAC policy |
| `cg_damageIndicatorOpacity` | `80` | PRZAC policy |
| `cg_damageIndicatorIntensity` | `100` | PRZAC policy |
| `cg_parazitRecoilScale` | `100` | PRZAC policy |
| `cg_parazitRecoilRecovery` | `100` | PRZAC policy |
| `cg_parazitRecoilMaxAngle` | `12` | PRZAC policy |
| `cg_parazitWoundIntensity` | `100` | PRZAC policy |
| `cg_parazitWoundMinInterval` | `80` | PRZAC policy |
| `cg_parazitKillFeedAnimTime` | `200` | PRZAC policy |
| `cg_draw2D` | `1` | PRZAC policy |
| `cg_drawCam` | `1` | PRZAC policy |
| `cg_announcer` | `1` | PRZAC policy |
| `cg_muzzleFlash` | `1` | PRZAC policy |
| `cg_showblood` | `1` | PRZAC policy |
| `cg_watermarkOpacity` | `1.0` | PRZAC policy |
| `cg_parazitHelmetPhysics` | `1` | PRZAC policy |
| `cg_parazitTracerHD` | `1` | PRZAC policy |
| `cg_parazitTacticalPing` | `1` | PRZAC policy |
