Experimental release for test servers. [3.1.0](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v3.1.0) remains Stable.

### Changes since Beta 1

- Corpses now retain the selected death animation tracks when a player enters limbo. This addresses a sudden change of pose when the server substituted the default animation.
- During play, the scoreboard separates spectators with a neutral heading and reserves space for it when paging. Intermission behavior is unchanged.
- Lifetime leaderboard and PRZAC status reports retain player name colors and reset the color before numeric fields.
- Engineer sandbags have staggered courses, rounded ends and woven seams. Their collision, dimensions and gameplay settings are unchanged.

### Validation

[Multiplatform build, documentation and packages](https://github.com/gavrila/PARAZIT-Mod/actions/runs/50680886673) · [Native Linux tests](https://github.com/gavrila/PARAZIT-Mod/actions/runs/50680886702) · [Quick Linux build](https://github.com/gavrila/PARAZIT-Mod/actions/runs/50680886643)

Live checks are still needed for death and revive transitions, spectator paging, name colors, sandbag rendering and Tactical Ping visibility across teams. This release does not establish that the previously reported crashes are resolved.

Back up profiles, databases and configurations. Use **PARAZIT-Mod-3.2.3-Full.zip** for the complete package. Beta 1 and Beta 2 have matching filenames. Verify the downloads with this release's **SHA256SUMS.txt**.
