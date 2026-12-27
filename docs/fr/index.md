# Français — Premiers pas

4.1.0 AI: [Game Assistant](../AI_ASSISTANT.md) | [Ollama](../AI_OLLAMA.md) | [Human-like AI](../HUMAN_AI.md) | [Runtime](../AI_RUNTIME.md).


[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

Téléchargez les fichiers client et serveur de la même version dans Releases. Les joueurs utilisent PARAZIT Options. Les administrateurs modifient parazit.cfg pour le serveur et przac_forcecvar.cfg pour les valeurs client imposées.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

[Funny Bot 4.0.5 guide and 8 examples (EN)](../FUNNY_BOT.md)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 0
```

[Configuration reference (EN)](../CONFIGURATION_GUIDE.md) · [Server CVARs (EN)](../SERVER_CVARS.md) · [PRZAC (EN)](../PRZAC.md)

## Commandes du joueur et du serveur

Enregistrez vos préférences dans la console du jeu. Les règles du serveur peuvent les remplacer.

| Command | Description |
| --- | --- |
| `/reinfTimer 15` | Démarrer un compte à rebours répétitif |
| `/reinfTimer 0` | Arrêter le compte à rebours |
| `/seta cg_hitmarker 1` | Activer l’indicateur de touche |

Les administrateurs modifient parazit.cfg ; les valeurs client imposées figurent dans przac_forcecvar.cfg. Sauvegardez les fichiers avant modification.

```cfg
sv_cvar cg_fov IN 90 120
forcecvar cg_drawFireteamOverlay 2
```

## Paramètres client

Supprimez une règle forcecvar pour rendre le choix au joueur. Un tiret indique un exemple absent du modèle serveur, et non zéro.

| CVAR | Valeur imposée | Exemple du modèle |
| --- | --- | --- |
| `cg_pmColor` | 0 | — |
| `cg_liveStats` | 1 | 0 |
| `cg_compactSelector` | 1 | 0 |
| `cg_advancedHealthIndicator` | 1 | 0 |
| `cg_constructionProgress` | 1 | 0 |
| `cg_parazitObjectiveProgress` | 1 | 0 |
| `cg_bleedingIndicator` | 1 | 0 |
| `cg_hitmarker` | 0 | 0 |
| `cg_hitmarkerDuration` | 300 | 300 |
| `cg_hitmarkerPalette` | 1 | 0 |
| `cg_hitmarkerElimination` | 0 | 0 |
| `cg_hitmarkerEliminationSound` | 0 | 0 |
| `cg_damageIndicator` | 1 | 0 |
| `cg_damageIndicatorPalette` | 0 | 0 |
| `cg_damageIndicatorOpacity` | 80 | 80 |
| `cg_damageIndicatorDuration` | 650 | 650 |
| `cg_damageIndicatorIntensity` | 100 | 100 |
| `cg_shellShockEffects` | 7 | 7 |
| `cg_parazitSuppression` | 1 | 0 |
| `cg_parazitDisguiseStatus` | 1 | 0 |
| `cg_parazitWeaponRecoil` | 1 | 0 |
| `cg_parazitRecoilScale` | 100 | 100 |
| `cg_parazitRecoilRecovery` | 100 | 100 |
| `cg_parazitRecoilMaxAngle` | 12 | 12 |
| `cg_parazitWoundEffects` | 1 | 0 |
| `cg_parazitWoundIntensity` | 100 | 100 |
| `cg_parazitWoundMinInterval` | 80 | 80 |
| `cg_parazitMuzzleFlash` | 1 | 0 |
| `cg_parazitImpactEffects` | 1 | 0 |
| `cg_parazitSmokeDetail` | 1 | 0 |
| `cg_parazitAnnouncer` | 1 | 0 |
| `cg_parazitKillFeedAnim` | 1 | 0 |
| `cg_parazitKillFeedAnimTime` | 200 | 200 |
| `cg_parazitMissileCamTypes` | 47 | 47 |
| `cg_parazitKillCam` | 1 | 1 |
| `cg_parazitCinematicDeathCam` | 1 | 0 |
| `cg_parazitSupportCam` | 1 | 0 |
| `cg_parazitObjectiveCam` | 1 | 1 |
| `cg_parazitDynamiteVariant` | 0 | 0 |
| `cg_parazitExplosionDetail` | 1 | 0 |
| `cg_parazitKillDetails` | 1 | 0 |
| `cg_parazitHeadshotSound` | 1 | 0 |
| `cg_parazitScoreboardRoles` | 1 | 0 |
| `cg_parazitScoreboardIntegrity` | 1 | 0 |
| `cg_parazitScoreboardRank` | 1 | 0 |
| `cg_parazitArtilleryAlert` | 1 | 0 |
| `ui_parazitWelcomeAuto` | 1 | 0 |
| `ui_parazitAnimatedLogo` | 1 | 0 |
| `ui_parazitDynamicBackground` | 1 | 0 |
| `cg_drawFireteamOverlay` | 2 | — |
| `cg_obituaryLocation` | 2 | — |
| `cg_atmosphericEffects` | 1 | — |
| `cg_wolfparticles` | 1 | — |

## Paramètres serveur

Ces exemples commentés proviennent du modèle fourni et ne sont pas nécessairement les valeurs par défaut. Modifiez les lignes set actives dans parazit.cfg ; n’activez pas tous les exemples automatiquement.

| CVAR | Valeur d’exemple |
| --- | --- |
| `g_airstrikeCooldown` | `0` |
| `g_allowDropWeapon` | `0` |
| `g_allowShareClip` | `1` |
| `g_antirush` | `0` |
| `g_antirushTime` | `30` |
| `g_artilleryCooldown` | `0` |
| `g_canisterKick` | `0` |
| `g_canisterKickDistance` | `250` |
| `g_canisterKickOwner` | `0` |
| `g_customVotes` | `""` |
| `g_dragCorpse` | `0` |
| `g_dynamiteTime` | `30` |
| `g_mapRecords` | `1` |
| `g_missileCams` | `47` |
| `g_packLifetime` | `30` |
| `g_parazitAmmoDrop` | `0` |
| `g_parazitAmmoDropLifetime` | `15` |
| `g_parazitArmInjury` | `0` |
| `g_parazitArmSpreadPenalty` | `15` |
| `g_parazitBestKill` | `0` |
| `g_parazitBestKillCriteria` | `3` |
| `g_parazitBleedDamage` | `2` |
| `g_parazitBleedDuration` | `6000` |
| `g_parazitBleeding` | `0` |
| `g_parazitBleedInterval` | `1500` |
| `g_parazitBleedMaxDuration` | `12000` |
| `g_parazitBleedMinDamage` | `20` |
| `g_parazitBounty` | `0` |
| `g_parazitBountyMinStreak` | `5` |
| `g_parazitBountyXP` | `5` |
| `g_parazitCPR` | `0` |
| `g_parazitDynamicDeaths` | `0` |
| `g_parazitEvidenceDashboard` | `0` |
| `g_parazitExplosionSlowdown` | `0` |
| `g_parazitExplosionSlowDuration` | `4000` |
| `g_parazitExplosionSlowMaxDuration` | `12000` |
| `g_parazitExplosionSlowMinDamage` | `20` |
| `g_parazitExplosionSlowPercent` | `20` |
| `g_parazitFirstBlood` | `0` |
| `g_parazitGrenadeKickCooldown` | `500` |
| `g_parazitGrenadeThrowback` | `0` |
| `g_parazitInjuries` | `0` |
| `g_parazitInjuryDuration` | `10000` |
| `g_parazitInjuryMaxDuration` | `30000` |
| `g_parazitInjuryMinDamage` | `20` |
| `g_parazitKillCam` | `1` |
| `g_parazitLegInjury` | `0` |
| `g_parazitLegSpeedPenalty` | `15` |
| `g_parazitMultiView` | `0` |
| `g_parazitMultiViewAuto` | `0` |
| `g_parazitMVP` | `0` |
| `g_parazitNemesis` | `0` |
| `g_parazitNemesisKills` | `3` |
| `g_parazitNemesisXP` | `2` |
| `g_parazitObjectiveCam` | `1` |
| `g_parazitPlayerReports` | `0` |
| `g_parazitRandomEventDuration` | `30` |
| `g_parazitRandomEventInterval` | `180` |
| `g_parazitRandomEvents` | `0` |
| `g_parazitRandomEventTypes` | `1023` |
| `g_parazitRevengeXP` | `1` |
| `g_parazitShellShock` | `0` |
| `g_parazitShellShockDuration` | `3000` |
| `g_parazitShellShockIntensity` | `100` |
| `g_parazitShellShockMaxDuration` | `9000` |
| `g_parazitShellShockMinDamage` | `20` |
| `g_parazitSniperBreath` | `0` |
| `g_parazitSuspiciousStats` | `0` |
| `g_parazitWeaponMelee` | `0` |
| `g_revenge` | `0` |
| `g_weapons` | `13754367` |
| `team_maxTripmines` | `3` |
| `przac_antiTamper` | `1` |
| `przac_autoBan` | `0` |
| `przac_autoKick` | `1` |
| `przac_cheatCvarFile` | `przac/przac_cvarscan.cfg` |
| `przac_cheatDbFile` | `przac/przac_cheats.cfg` |
| `przac_cheatFile` | `przac/przac_cheats.cfg` |
| `przac_checkCvars` | `1` |
| `przac_checkSpeedhack` | `0` |
| `przac_checkWallhack` | `1` |
| `przac_cvarFile` | `przac/przac_cvars.cfg` |
| `przac_cvarScan` | `0` |
| `przac_cvarScanDelay` | `750` |
| `przac_cvarScanInterval` | `300000` |
| `przac_cvarScanMaxWarnings` | `1` |
| `przac_cvarScanWait` | `10000` |
| `przac_enable` | `1` |
| `przac_forceCvarFile` | `przac/przac_forcecvar.cfg` |
| `przac_heartbeatTimeout` | `60000` |
| `przac_logFile` | `przac/przac.log` |
| `przac_md5File` | `przac/przac_md5.cfg` |
| `przac_memoryScan` | `0` |
| `przac_moduleScan` | `1` |
| `przac_screenshotPath` | `przac/screenshots/` |
| `przac_screenshotQuality` | `85` |
| `g_vpnBlockerBanMessageBlacklist` | `""` |
| `g_vpnBlockerBanMessageVPN` | `VPN/proxy connections are not allowed on this server.` |
| `g_vpnBlockerDBPath` | `vpnblocker.sqlite` |
| `g_vpnBlockerEnabled` | `0` |
| `g_vpnBlockerMaxLevel` | `0` |
| `g_parazitMapVote` | `0` |
| `g_parazitMapVoteTime` | `25` |
| `g_parazitMapVoteMaxMaps` | `6` |
| `g_parazitMapVoteMinAge` | `3` |
| `g_parazitMapVoteMaps` | `""` |
| `g_parazitMapVoteExclude` | `""` |
| `g_parazitMapVoteResultTime` | `4` |
| `g_parazitMapVoteRandom` | `1` |
| `g_parazitMapVotePersistHistory` | `1` |
| `g_parazitRotation` | `0` |
| `g_parazitRotationThreshold` | `12` |
| `g_parazitRotationSmallMaps` | `""` |
| `g_parazitRotationLargeMaps` | `""` |
| `g_parazitRotationLimits` | `""` |
| `g_parazitRotationFilterVotes` | `0` |
| `g_parazitRotationHours` | `""` |
| `g_parazitRotationMinAge` | `0` |
| `g_parazitRotationWeights` | `""` |
| `g_parazitRotationPopularity` | `0` |
| `g_parazitBotTarget` | `0` |
| `g_parazitBotReserve` | `2` |
| `g_parazitBotDifficulty` | `0` |
| `g_parazitBotMaps` | `""` |
| `g_parazitTeamBalance` | `0` |
| `g_parazitBalanceCountBots` | `0` |
| `g_parazitBalanceThreshold` | `2` |
| `g_parazitBalanceSkill` | `0` |
| `g_parazitPersistentStats` | `0` |
| `g_parazitRankStep` | `100` |
| `g_parazitDailyGoal` | `10` |
| `g_parazitWeeklyGoal` | `40` |
| `g_parazitReconnectWindow` | `0` |
| `g_parazitBackupInterval` | `0` |
| `g_parazitBackupRetention` | `7` |

## Administration

- `!help` — Lister les commandes autorisées
- `!adminaudit` — Afficher les décisions d’autorisation récentes
- `!przac_status` — Afficher la couverture des analyses PRZAC
- `!przac_reload` — Recharger les fichiers de règles PRZAC

[PRZAC (EN)](../PRZAC.md)

## Commandes de jeu

- `/weaponmelee` — Attaque de mêlée avec une arme (activation serveur requise)
- `/cpr` — Réanimation par le médecin (activation serveur requise)
- `/hitregions` — Statistiques des zones touchées pendant la session
- `/smgranks` — Classement SMG de la session
- `/scorePage` — Changer de page du tableau des scores

## Apparence de la dynamite

0 : originale ; 1 : faisceau brun ; 2 : faisceau brun-rouge. Seule l’apparence de la dynamite non armée change.

```cfg
seta cg_parazitDynamiteVariant "0"
```

## Installation et mise à jour
Téléchargez les paquets officiels serveur et client de version identique pour votre plateforme. Vérifiez les archives à l'aide de SHA256SUMS.txt avant extraction. Sauvegardez tout le répertoire actuel du mod, notamment la base SQLite des joueurs, les paramètres privés du serveur et les données PRZAC. Installez d'abord dans un répertoire de test distinct en conservant les fichiers originaux du moteur. Actualisez ensemble le PK3 client et les modules serveur. Intégrez les nouveaux paramètres publics dans votre configuration, sans écraser la base ni les mots de passe.

## Configuration et PRZAC
`server.cfg` contient les paramètres de l'hôte, `parazit.cfg` ceux du jeu et `server-private.cfg` les secrets locaux. Une valeur enregistrée par le code peut différer de la valeur fournie dans le paquet. Les préférences personnelles appartiennent à la configuration du client; `przac/przac_forcecvar.cfg` définit la politique du serveur. Une valeur imposée remplace le choix du client; `sv_cvar NAME IN MIN MAX` limite la plage autorisée. Les administrateurs habilités rechargent les règles avec `!przac_reload`. Rapports, captures d'écran, identifiants et sauvegardes restent privés.

## Fonctionnalités et validation de la 3.1.0
Les effets de combat optionnels comprennent le saignement, les blessures aux bras et jambes, le ralentissement après explosion, la suppression, le choc, le corps à corps et les animations de mort standard existantes. L'interface propose en option les indicateurs de santé, d'objectifs, d'impacts et de dégâts, le fil d'éliminations animé, la caméra de mort, le MultiView spectateur, le menu d'accueil et des effets visuels et sonores locaux. Activez chaque option serveur ou client selon vos besoins; les fonctions désactivées par défaut préservent le jeu classique. Les signalements et le tableau d'éléments de preuve exigent une authentification et des autorisations distinctes de modération; les indicateurs ne prouvent pas la triche. Les armes retirées et l'intégration web sont exclues. Les tests interactifs ont fait l'objet d'une dérogation, ils n'ont pas été réussis.

## Référence complète et assistance

[Installation (EN)](../SERVER_SETUP.md) · [CVAR client (EN)](../CLIENT_CVARS.md) · [Historique des CVAR (EN)](../CVAR_HISTORY.md) · [CVAR serveur (EN)](../SERVER_CVARS.md) · [Administration (EN)](../PRZAC.md) · [Instructions de compilation (EN)](../BUILD_CURRENT.md) · [Notes de version](https://github.com/gavrila/PARAZIT-Mod/releases)


## 3.1.1 Beta 4 — MultiView

```text
set g_parazitMultiView "1"
set g_parazitMultiViewAuto "1"
```

Réglez les deux paramètres sur 1 dans la configuration serveur pour maintenir jusqu’à quatre caméras privées par spectateur libre autorisé, avec remplissage automatique des places. Auto 0 rétablit le contrôle manuel. Limite globale : 32 vues ; aucun forcecvar client ni B4 requis.

## Notes 3.2.6

- Les raccourcis de chat sont actives par defaut (`set g_shortcuts "0"` les desactive). Les onze raccourcis conservent les couleurs d'origine des pseudos ET, restaurent la couleur du chat et reinitialisent les references obsoletes apres deconnexion ou reutilisation d'emplacement.
- Le Molotov utilise desormais une meche et un enveloppement en tissu originaux, une flamme animee 1,75 fois plus grande que celle du fusible de la bombe du genie et une fumee discrete en vue subjective, exterieure et en vol.
- Les animations de mort normales se jouent entierement avant de figer la pose finale correspondante; les cadavres poursuivent une animation inachevee sans brusque inclinaison ni rotation.
- Les clients PRZAC mis a jour signalent des empreintes SHA-256 et un etat Windows Authenticode indicatif. La confiance declaree par le client ne contourne jamais les regles de refus ou d'autorisation du serveur.

## 3.4.0 Candidat de developpement (non publie)

Le candidat 3.4.0 restaure exactement les menus, polices, couleurs, arriere-plans, textures, disposition et image de marque PARAZIT-Clan de PARAZIT-Mod 3.2.6 Stable (source et PK3 3.2.6) ; les nouveaux ecrans et theme UI 3.4.0 ont ete supprimes. Toutes les ameliorations backend 3.4.0 sont conservees : stabilite serveur, transport NCS/RPCS/XCS et decoupage `tinfo2` avec repli legacy, protection contre le depassement des commandes fiables, corrections hitbox/antilag, stabilite Omni-Bot, optimisations SQLite, backend Persistance Profil 2.0 (armes, historique des parties, records, assists, succes, prestige, confidentialite), ameliorations de securite PRZAC et rapports CSV, interrupteurs de notifications et optimisations de performance. Il ne s'agit pas d'une version Stable publiee ; consultez les rapports de developpement pour l'etat de validation et les tests d'execution restants.
