# Client CVAR reference

Generated from the current cgame/UI registration tables, static registrations, direct UI registrations and the shipped PRZAC force-CVAR file. Engine-owned defaults can differ; build-dependent macros are shown symbolically. This is a registration inventory, not a promise that every flag is player-configurable.

Use `/seta NAME VALUE` for personal archived preferences; use `forcecvar NAME VALUE` or `sv_cvar NAME IN MIN MAX` in the server's PRZAC policy only when the administrator intends to enforce a value. Removing a policy rule restores the ability to choose a value, not necessarily the previous setting. ROM, cheat, temporary and server-mirrored values are not normal player preferences. Do not copy private account or report data into a configuration.

| CVAR | Registered default | Flags | Source | Shipped policy | Guide |
| --- | --- | --- | --- | --- | --- |
| `auth_rconPassword` | `empty` | `CVAR_TEMP` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `auth_refereePassword` | `empty` | `CVAR_TEMP` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `authLevel` | `0` | `CVAR_TEMP \| CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `bot_enable` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `bot_minplayers` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cf_wstats` | `1.2` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cf_wtopshots` | `1.0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_advancedHealthIndicator` | `0` | `CVAR_ARCHIVE \| CVAR_USERINFO` | `src/cgame/cg_main.cpp` | `1` | Own HP/capacity and Medic teammate health/distance/injury detail. |
| `cg_althud` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_ammoFireDelayNudge` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_ammoNextDelayNudge` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_ammoUnlimited` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_animspeed` | `1` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_animState` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_announcer` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | See source and game options. |
| `cg_announcer` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `1` | See source and game options. |
| `cg_artilleryHints` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_atmosphericEffects` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | See source and game options. |
| `cg_autoAction` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_autoactivate` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_autoactivate` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_autoRate` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_autoReload` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_autoReload` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_autoswitch` | `2` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_bleedingIndicator` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Private bleeding HUD; requires server bleeding. |
| `cg_blinktime` | `100` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_bloodDamageBlend` | `1.0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_bloodFlash` | `1.0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_bloodFlash` | `1.0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_bloodTime` | `120` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_bobpitch` | `0.002` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_bobroll` | `0.002` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_bobup` | `0.005` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_bobyaw` | `0.002` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_botMenuType` | `0` | `CVAR_TEMP` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_brassTime` | `2500` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_brassTime` | `2500` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_bulletmode` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_cameraOrbit` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_cameraOrbitDelay` | `50` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_centertime` | `5` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_clipboardName` | `empty` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_compactSelector` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Compact weapon bank overlay. |
| `cg_complaintPopUp` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_complaintPopUp` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_console` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_consoleShadowed` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_constructionProgress` | `0` | `CVAR_ARCHIVE \| CVAR_USERINFO` | `src/cgame/cg_main.cpp` | `1` | Engineer construction/repair progress. |
| `cg_coronafardist` | `1536` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_coronafardist` | `1536` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_coronas` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_countryflags` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_covertops` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_crosshairAlpha` | `1.0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_crosshairAlpha` | `1.0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_crosshairAlphaAlt` | `1.0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_crosshairAlphaAlt` | `1.0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_crosshairColor` | `White` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_crosshairColor` | `White` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_crosshairColorAlt` | `White` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_crosshairColorAlt` | `White` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_crosshairHealth` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_crosshairPulse` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_crosshairPulse` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_crosshairSize` | `48` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_crosshairSize` | `48` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_crosshairX` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_crosshairY` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_cursorHints` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_cursorHints` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_cycleAllWeaps` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_damageIndicator` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Eight-sector damage indicator. |
| `cg_damageIndicatorDuration` | `650` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `650` | Damage indicator duration in ms. |
| `cg_damageIndicatorIntensity` | `100` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `100` | Damage indicator intensity percent. |
| `cg_damageIndicatorOpacity` | `80` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `80` | Damage indicator opacity percent. |
| `cg_damageIndicatorPalette` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `0` | Damage indicator color palette. |
| `cg_debuganim` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_debugDelag` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_debugevents` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_debugposition` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_debugSkills` | `0` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_deferPlayers` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_delag` | `1` | `CVAR_ARCHIVE \| CVAR_USERINFO` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_descriptiveText` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_djHeight` | `1.4` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_doubleJump` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_draw2D` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | See source and game options. |
| `cg_drawBuddies` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_drawCam` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | See source and game options. |
| `cg_drawClock` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawCompass` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawCompass` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_drawCrosshair` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawCrosshair` | `4` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_drawCrosshairNames` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawCrosshairNames` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_drawCrosshairPickups` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawCrosshairPickups` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_drawDisconnectIcon` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawFireteamOverlay` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `2` | See source and game options. |
| `cg_drawFPS` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawGun` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawGun` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_drawGunAlpha` | `128` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawKillNotifications` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawNotifyText` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawObjectiveIndicators` | `2` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawPing` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawReinforcementTime` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawReinforcementTime` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_drawRoundTimer` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawRoundTimer` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_drawSmallPopupIcons` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawSnapshot` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawSpawnShieldTimer` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawSpeed` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawSpreadScale` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawStatus` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawTeamOverlay` | `2` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_drawWeaponIconFlash` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_dynamiteTime` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_enableBreath` | `1` | `CVAR_SERVERINFO` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_errordecay` | `100` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_etVersion` | `empty` | `CVAR_USERINFO \| CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_fastSolids` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_fixedphysics` | `1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_fixedphysicsfps` | `125` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_footsteps` | `1` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_fov` | `90` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `90 .. 120` | See source and game options. |
| `cg_gibs` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_glow` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_gun_frame` | `0` | `CVAR_TEMP` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_gunX` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_gunY` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_gunZ` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_hitmarker` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `0` | Hitmarker body/head feedback. |
| `cg_hitmarkerDuration` | `300` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `300` | Hitmarker duration in ms. |
| `cg_hitmarkerElimination` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `0` | Confirmed elimination marker. |
| `cg_hitmarkerEliminationSound` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `0` | Independent elimination sound. |
| `cg_hitmarkerPalette` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Hitmarker palette (0 or 1). |
| `cg_hitmarkerSize` | `100` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Hitmarker overall size percent (50-200). |
| `cg_hitmarkerThickness` | `100` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Hitmarker line thickness percent (50-300). |
| `cg_hitmode` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_hitsounds` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_hudAlpha` | `1.0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_hudAnnouncementLayout` | `empty` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_hudBackgroundColor` | `0.16 0.2 0.17 0.8` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_hudBorderColor` | `0.5 0.5 0.5 0.5` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_hudCenterPrintLayout` | `empty` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_hudChatLayout` | `empty` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_hudGameNotificationLayout` | `empty` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_hudKillFeedLayout` | `empty` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_hudObjectiveLayout` | `empty` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_hudPersonalKillLayout` | `empty` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_ignore` | `0` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_instanttapout` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_jaymiscflags` | `0` | `CVAR_USERINFO\|CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_killspreesounds` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_lagometer` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_letterbox` | `0` | `CVAR_TEMP` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_liveStats` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Live kills, deaths and score. |
| `cg_locationJustify` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_locationMaxChars` | `25` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_locationMode` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_mapZoom` | `5.159` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_marktime` | `20000` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_marktime` | `20000` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_maxCovertOps` | `-1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_maxEngineers` | `-1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_maxFieldOps` | `-1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_maxFlamers` | `-1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_maxGrenLaunchers` | `-1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_maxM97s` | `-1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_maxMedics` | `-1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_maxMG42s` | `-1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_maxMortars` | `-1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_maxPanzers` | `-1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_message` | `1` | `CVAR_TEMP` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_messagePlayer` | `empty` | `CVAR_TEMP` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_messagePlayerName` | `empty` | `CVAR_TEMP` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_messageType` | `1` | `CVAR_TEMP` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_misc` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_muzzleFlash` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | See source and game options. |
| `cg_noAmmoAutoSwitch` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_noAmmoAutoSwitch` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_noCharge` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_noplayeranims` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_nopredict` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_noReload` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_norender` | `0` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_noTaunt` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_noVoiceChats` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_noVoiceText` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_numPopups` | `10` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_obituaryFilter` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_obituaryLocation` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `2` | See source and game options. |
| `cg_objectiveIndicatorMaxDist` | `500` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_optimizePrediction` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_panzerWar` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_parazit_buildTarget` | `<PARAZIT_buildTarget>` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_parazit_repoLCDate` | `<PARAZIT_repoLCDate>` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_parazit_repoLCRev` | `<PARAZIT_repoLCRev>` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_parazit_repoUUID` | `<PARAZIT_repoUUID>` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_parazitAdvancedScoreboard` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Enable graphical Advanced Scoreboard pages (use scoreboardPage to cycle). |
| `cg_parazitAIAssistantHUD` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Show the Game Assistant HUD when the server advertises availability; personal preference, not forced. |
| `cg_parazitAmmoInfo` | `1` | `CVAR_ROM \| CVAR_USERINFO` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_parazitAnnouncer` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Original round-ready announcer; requires announcer enabled. |
| `cg_parazitArtilleryAlert` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Friendly artillery warning banner. |
| `cg_parazitCinematicDeathCam` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Cinematic death camera styling. |
| `cg_parazitCrosshairDot` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Crosshair editor center dot (0/1). |
| `cg_parazitCrosshairEditor` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Enable procedural Advanced Crosshair Editor rendering and interactive editor (parazit_crosshairedit). |
| `cg_parazitCrosshairGap` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Crosshair editor center gap in HUD units (0-40). |
| `cg_parazitCrosshairOutline` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Crosshair editor outline; no aim assistance (0/1). |
| `cg_parazitCrosshairStyle` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Crosshair editor shape: 0 cross, 1 lines, 2 ring, 3 dot. |
| `cg_parazitCrosshairThickness` | `100` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Crosshair editor bar thickness percent (clamped 1-8 px). |
| `cg_parazitDamageDirectionFade` | `300` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Damage direction indicator fade duration in milliseconds (0-2000). |
| `cg_parazitDamageDirectionScale` | `1.0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Damage direction indicator scale (0.25-2.0). |
| `cg_parazitDamageDirectionStyle` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Damage direction indicator style: 2 off, 0 four-direction, 1 eight-direction. |
| `cg_parazitDisguiseStatus` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Own disguise active/lost label. |
| `cg_parazitDynamicBattlefieldQuality` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Dynamic battlefield particle quality: 0 low, 1 medium, 2 high. |
| `cg_parazitDynamiteVariant` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `0` | 0 stock, 1 brown bundle, 2 red-brown bundle; unarmed only. |
| `cg_parazitExplosionDetail` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Extra explosion detail. |
| `cg_parazitHeadshotLabel` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Show a text label on headshot hit markers (0 off, 1 on). |
| `cg_parazitHeadshotSound` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Headshot sound preference. |
| `cg_parazitHelmetPhysics` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Optional cosmetic helmet tumble and damped bounce (0: stock, 1: enhanced). |
| `cg_parazitHudEditor` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Interactive drag-and-drop HUD editor mode and 5% grid snapping (0/1). |
| `cg_parazitImpactEffects` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Extra bullet impact detail. |
| `cg_parazitKillCam` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Private death camera; server authorization required. |
| `cg_parazitKillCamCinematic` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Allow full-screen cinematic Kill Cam 3.0 rendering when server mode is 3 (0/1). |
| `cg_parazitKillCamExtended` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Show extended Kill Cam 3.0 metadata (weapon, hit location, distance, attacker HP). |
| `cg_parazitKillCamPerspective` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_parazitKillCamSkip` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | One-shot skip request used by parazit_killcam_skip (consumed automatically). |
| `cg_parazitKillCamSlowMo` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Client Kill Cam 3.0 slow-motion preference (0/1). |
| `cg_parazitKillDetails` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Kill details display. |
| `cg_parazitKillFeedAnim` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Animated kill feed. |
| `cg_parazitKillFeedAnimTime` | `200` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `200` | Kill feed animation duration in ms. |
| `cg_parazitMedicIndicators` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_parazitMissileCamTypes` | `47` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `47` | Projectile camera mask; server authorization required. |
| `cg_parazitMuzzleFlash` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Extra muzzle lighting. |
| `cg_parazitObjectiveCam` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Limbo objective camera; server authorization required. |
| `cg_parazitObjectiveProgress` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Own-team objective progress HUD. |
| `cg_parazitPotgCinematic` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Play the server-played Play of the Game cinematic replay at intermission (0/1). |
| `cg_parazitPotgSkip` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | One-shot skip request used by parazit_potg_skip (consumed automatically). |
| `cg_parazitRecoilMaxAngle` | `12` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `12` | Maximum recoil 4-25 degrees. |
| `cg_parazitRecoilRecovery` | `100` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `100` | Recovery 25-200 percent. |
| `cg_parazitRecoilScale` | `100` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `100` | Recoil scale 0-200 percent. |
| `cg_parazitScoreboardIntegrity` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Scoreboard integrity display. |
| `cg_parazitScoreboardRank` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Scoreboard rank display. |
| `cg_parazitScoreboardRoles` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Scoreboard role display. |
| `cg_parazitSmokeDetail` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Extra smoke density. |
| `cg_parazitSniperBreath` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_parazitSoundDebug` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_parazitSpectatorInfo` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Show followed-player information overlay while spectating (0 off, 1 on). |
| `cg_parazitSpectatorSmoothing` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_parazitSupportCam` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Support request inset. |
| `cg_parazitSuppression` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Visual suppression from nearby hostile impacts. |
| `cg_parazitSuppressionScale` | `100` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Visual suppression accessibility scale percent (25-150). |
| `cg_parazitTacticalPing` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Display authorized friendly tactical ping markers and their chat notices (0: off, 1: on). |
| `cg_parazitTracerHD` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Optional original high-definition tracer gradient; stock tracer visibility rules and dimensions remain unchanged. |
| `cg_parazitWeaponRecoil` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Enhanced local view recoil. |
| `cg_parazitWeaponStatsHUD` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Enable server-authoritative weapon statistics HUD overlay (0/1). |
| `cg_parazitWeaponStatsHUDAlign` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_parazitWeaponStatsHUDOpacity` | `85` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Weapon statistics HUD opacity percent (0-100). |
| `cg_parazitWeaponStatsHUDScale` | `1.0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Weapon statistics HUD scale (0.5-2.0). |
| `cg_parazitWeaponStatsHUDX` | `4` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Weapon statistics HUD horizontal position percent (0-100, default 4). |
| `cg_parazitWeaponStatsHUDY` | `62` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | Weapon statistics HUD vertical position percent (0-100, default 62). |
| `cg_parazitWoundEffects` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | Enhanced wound visuals; requires cg_showblood. |
| `cg_parazitWoundIntensity` | `100` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `100` | Wound intensity 25-200 percent. |
| `cg_parazitWoundMinInterval` | `80` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `80` | Wound throttle 40-500 ms. |
| `cg_pmblock` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_pmsounds` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_poisonSyringes` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_popupFadeTime` | `2500` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_popupLimboMenu` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_popupTime` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_popupWaitTime` | `5000` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_predictItems` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_printObjectiveInfo` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_printObjectiveInfo` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_proneDelay` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_przacAntiTamper` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_przacEnabled` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_przacMemoryScan` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_przacModuleScan` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_przacSpeedhack` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_quickMessageAlt` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_railTrailTime` | `400` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_recording_statusline` | `9` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_runpitch` | `0.002` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_runroll` | `0.005` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_savedRate` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_selectedPlayer` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_selectedPlayerName` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_shadows` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_shellShockEffects` | `7` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `7` | Mask: 1 screen, 2 camera, 4 audio; 0 off. |
| `cg_showblood` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | See source and game options. |
| `cg_showblood` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `1` | See source and game options. |
| `cg_showmiss` | `0` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_sk5_battle` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_sk5_cvops` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_sk5_eng` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_sk5_fdops` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_sk5_lightweap` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_sk5_medic` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_sk5_soldier` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_skills` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_skybox` | `1` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_sniperWar` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_spawnInvulNoClip` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_specHelp` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_speedRefresh` | `100` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_stats` | `0` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_stereoSeparation` | `0.4` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_swingSpeed` | `0.1` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_teamChatHeight` | `8` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_teamChatsOnly` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_teamChatTime` | `8000` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_thirdPerson` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_thirdPersonAngle` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_thirdPersonRange` | `80` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_timescaleFadeEnd` | `1` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_timescaleFadeSpeed` | `0` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_tracerchance` | `0.4` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_tracerlength` | `160` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_tracerSpeed` | `4500` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_tracerwidth` | `0.8` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_uinfo` | `0` | `CVAR_ROM \| CVAR_USERINFO` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_useScreenshotJPEG` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_useScreenshotJPEG` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_useWeapsForZoom` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_useWeapsForZoom` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_voiceSpriteTime` | `6000` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_voicespritetime` | `6000` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_watermarkOpacity` | `1.0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1.0` | See source and game options. |
| `cg_weaponCycleDelay` | `150` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_weapons` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_weaponsenable` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_wolfparticles` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `1` | See source and game options. |
| `cg_wolfparticles` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `1` | See source and game options. |
| `cg_wolfrof` | `0` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cg_xmod_title` | `<PARAZIT_title>` | `CVAR_ROM \| CVAR_USERINFO` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_zoomDefaultBinoc` | `22.5` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_zoomDefaultFG` | `55` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_zoomDefaultSniper` | `20` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_zoomDefaultSniper` | `20` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_zoomDefaultSnooper` | `40` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_zoomfov` | `22.5` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_zoomStepBinoc` | `3` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_zoomStepFG` | `10` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_zoomStepSniper` | `2` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cg_zoomstepsniper` | `2` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cg_zoomStepSnooper` | `5` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cl_bypassMouseInput` | `0` | `CVAR_TEMP` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cl_cpu` | `empty` | `CVAR_ROM \| CVAR_USERINFO` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cl_defaultProfile` | `empty` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cl_demofilename` | `empty` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cl_demooffset` | `0` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cl_demorecording` | `0` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cl_mac` | `empty` | `CVAR_ROM \| CVAR_USERINFO` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `cl_maxpackets` | `30` | `0` | `src/cgame/static.cpp` | `30 .. 125` | See source and game options. |
| `cl_paused` | `0` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cl_profile` | `empty` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `cl_timeNudge` | `0` | `0` | `src/cgame/static.cpp` | `0` | See source and game options. |
| `cl_wavefilename` | `empty` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cl_waveoffset` | `0` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `cl_waverecording` | `0` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `com_buildScript` | `0` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `com_cameraMode` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `debug_protocol` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `demo_avifpsF1` | `0` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `demo_avifpsF2` | `10` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `demo_avifpsF3` | `15` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `demo_avifpsF4` | `20` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `demo_avifpsF5` | `24` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `demo_drawTimeScale` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `demo_infoWindow` | `1` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `developer` | `0` | `CVAR_CHEAT` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `g_altStopwatchMode` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_antilag` | `1` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `g_antilag` | `1` | `CVAR_SERVERINFO \| CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_arenasFile` | `empty` | `CVAR_INIT\|CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_botsFile` | `empty` | `CVAR_INIT\|CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_complaintlimit` | `6` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_currentCampaign` | `empty` | `CVAR_WOLFINFO \| CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_currentCampaignMap` | `0` | `CVAR_WOLFINFO \| CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_doWarmup` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_friendlyFire` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_gametype` | `0` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `g_gameType` | `4` | `CVAR_SERVERINFO \| CVAR_LATCH` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_heavyWeaponRestriction` | `100` | `CVAR_ARCHIVE\|CVAR_SERVERINFO` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_inactivity` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_ipcomplaintlimit` | `3` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_lms_followTeamOnly` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_lms_matchlimit` | `2` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_lms_roundlimit` | `3` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_maxLives` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_movespeed` | `76` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `g_oldCampaign` | `empty` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_password` | `none` | `CVAR_TEMP` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_spAwards` | `empty` | `CVAR_ARCHIVE \| CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_spectatorInactivity` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_spScores1` | `empty` | `CVAR_ARCHIVE \| CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_spScores2` | `empty` | `CVAR_ARCHIVE \| CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_spScores3` | `empty` | `CVAR_ARCHIVE \| CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_spScores4` | `empty` | `CVAR_ARCHIVE \| CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_spScores5` | `empty` | `CVAR_ARCHIVE \| CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_spSkill` | `2` | `CVAR_ARCHIVE \| CVAR_LATCH` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_spVideos` | `empty` | `CVAR_ARCHIVE \| CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_teamForceBalance` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `g_warmup` | `60` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `gameState` | `-1` | `CVAR_ROM` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `headModel` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `m_pitch` | `0.022` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `match_latejoin` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `match_minplayers` | `<MATCH_MINPLAYERS>` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `match_mutespecs` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `match_readypercent` | `100` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `match_timeoutcount` | `3` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `match_timeoutlength` | `180` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `match_warmupDamage` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `mv_sensitivity` | `20` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `ncsproto` | `1` | `CVAR_ROM \| CVAR_USERINFO` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `parazit_dropack` | `1` | `CVAR_ROM \| CVAR_USERINFO` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `parazit_tinfo` | `1` | `CVAR_ROM \| CVAR_USERINFO` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `pmove_fixed` | `0` | `CVAR_USERINFO` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `pmove_msec` | `8` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `rate` | `empty` | `0` | `src/cgame/static.cpp` | `25000 .. 90000` | See source and game options. |
| `refereePassword` | `none` | `CVAR_TEMP` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `sensitivity` | `5` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `server1` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server10` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server11` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server12` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server13` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server14` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server15` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server16` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server2` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server3` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server4` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server5` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server6` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server7` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server8` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server9` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server_autoconfig` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server_motd0` | ` ^NEnemy Territory ^7MOTD ` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server_motd1` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server_motd2` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server_motd3` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server_motd4` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `server_motd5` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `snaps` | `empty` | `0` | `src/cgame/static.cpp` | `20` | See source and game options. |
| `sv_fps` | `20` | `0` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `sv_maxRate` | `90000` | `0` | `src/cgame/static.cpp` | `—` | See source and game options. |
| `sv_maxRate` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `team_maxPanzers` | `-1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `team_maxplayers` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `team_nocontrols` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `timescale` | `1` | `0` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `ui_autoredirect` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_bigFont` | `0.4` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `ui_blackout` | `0` | `CVAR_ROM` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `ui_blackout` | `0` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserGameType` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserMaster` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserShowAntilag` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserShowEmptyOrFull` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserShowFriendlyFire` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserShowMaxlives` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserShowParazitOnly` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserShowPasswordProtected` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserShowPunkBuster` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserShowTeamBalanced` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserShowWeaponsRestricted` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_browserSortKey` | `4` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_campaignIndex` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_cdkeychecked` | `0` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_class` | `Soldier` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_cmd` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_ctf_capturelimit` | `8` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_ctf_friendly` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_ctf_timelimit` | `30` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_currentCampaign` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_currentCampaignCompleted` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_currentMap` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_currentNetCampaign` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_currentNetMap` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_dedicated` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_ffa_fraglimit` | `20` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_ffa_timelimit` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_gametype` | `3` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_glCustom` | `4` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_handedness` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_isSpectator` | `1` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_joinGametype` | `-1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_limboMode` | `0` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_limboObjective` | `0` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_limboOptions` | `0` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_limboPrevOptions` | `0` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_mapIndex` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_master` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_menuFiles` | `ui/menus.txt` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_netGametype` | `4` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_netSource` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_notebookCurrentPage` | `1` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_objective` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazit_buildTarget` | `<PARAZIT_buildTarget>` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazit_repoLCDate` | `<PARAZIT_repoLCDate>` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazit_repoLCRev` | `<PARAZIT_repoLCRev>` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazit_repoUUID` | `<PARAZIT_repoUUID>` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazit_title` | `<PARAZIT_title>` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitAnimatedLogo` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `1` | Animated menu logo. |
| `ui_parazitDynamicBackground` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `1` | Animated menu background. |
| `ui_parazitEvidenceMP40` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitEvidencePRZAC` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitEvidenceReports` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitEvidenceRequest` | `0` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitEvidenceStatus` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitEvidenceSten` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitEvidenceTarget` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitEvidenceThompson` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitReportCategory` | `1` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitReportDescription` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitReportFeedback` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitTargetSlot` | `3` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitTimerSeconds` | `15` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_parazitWelcomeAuto` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `1` | Optional automatic welcome guide. |
| `ui_parazitWelcomeSeen` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | Welcome guide seen state; reset to 0 to clear. |
| `ui_parazitWelcomeServer` | `empty` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_prevClass` | `-1` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_prevTeam` | `-1` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_prevWeapon` | `-1` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_profile` | `empty` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_profile_mousePitch` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_Q3Model` | `1` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_r_gamma` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_r_mode` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_rate` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_sensitivity` | `empty` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_serverStatusTimeOut` | `7000` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_showtooltips` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_smallFont` | `0.25` | `CVAR_ARCHIVE` | `src/cgame/cg_main.cpp` | `—` | See source and game options. |
| `ui_spSelection` | `empty` | `CVAR_ROM` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_team` | `Axis` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_team_fraglimit` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_team_friendly` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_team_timelimit` | `20` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_teamArenaFirstRun` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_userAlliedRespawnTime` | `0` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_userAxisRespawnTime` | `0` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_userTimeLimit` | `0` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `ui_weapon` | `MP 40` | `0` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_antilag` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_comp` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_friendlyfire` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_gametype` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_kick` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_map` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_mutespecs` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_muting` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_nextmap` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_pub` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_referee` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_shuffleteamsxp` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_swapteams` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_timelimit` | `0` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_allow_warmupdamage` | `1` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_limit` | `5` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |
| `vote_percent` | `50` | `CVAR_ARCHIVE` | `src/ui/ui_main.cpp` | `—` | See source and game options. |

## Engine settings enforced by the shipped policy

The module registration inventory does not establish a default for these engine-owned settings. The policy specifies only the enforced value or allowed range.

| CVAR | Policy |
| --- | --- |
| `cg_pmColor` | `0` |
| `cl_bobup` | `0 .. 0.01` |
| `cl_freelook` | `1` |
| `cl_pitchspeed` | `140` |
| `cl_yawspeed` | `140` |
| `com_maxfps` | `30 .. 500` |
| `r_colorMipLevels` | `0` |
| `r_drawentities` | `1` |
| `r_drawworld` | `1` |
| `r_fastsky` | `0` |
| `r_flares` | `0 .. 1` |
| `r_lightmap` | `0` |
| `r_lodcurveerror` | `60 .. 500` |
| `r_picmip` | `0 .. 2` |
| `r_showmodelbounds` | `0` |
| `r_shownormals` | `0` |
| `r_showtris` | `0` |
| `r_subdivisions` | `1 .. 20` |
| `r_wolffog` | `1` |
| `r_zfar` | `0` |
| `r_znear` | `3` |
