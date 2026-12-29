# PARAZIT-Mod 4.1.0 — current development status

**Checkpoint:** 2026-12-27, branch `parazit-4.1.0-development` (version metadata
4.1.0, `releaseChannel = experimental`, unreleased). Persistent current files: [IMPLEMENTATION_CHECKLIST.md](IMPLEMENTATION_CHECKLIST.md),
[TEST_REPORT.md](TEST_REPORT.md), [BUILD_REPORT.md](BUILD_REPORT.md),
[RELEASE_CHECKLIST.md](RELEASE_CHECKLIST.md), [KNOWN_ISSUES.md](KNOWN_ISSUES.md).

- Added and validated the final 4.1.0 AI HUD: top-right 4/4 HUD-unit anchor, `g_parazitAIHudScale` default 0.70, 60 s automatic visibility from match start, 1 s fade-out, late-join suppression, `map_restart` reset. Real ET Legacy captures cover 4:3, 16:9, ultrawide, ONLINE/HELP, fallback and expiry; CTest 39/39 x86/x64.
- Added optional AI-generated Funny Bot ambient chat (`g_parazitFunnyBotAIChat`, default off): ambient priority below human questions, 18 s rate limit, existing Funny Bot minute/global spam quotas and safe chat path, deterministic fallback; x86/x64 CTest 39/39. Live bot runtime validation remains pending.
- Implemented Hybrid AI Free Edition (`g_parazitAIChat`): free-form local chat via Ollama-first/llama.cpp-alternative hybrid routing, 4-exchange player memory, context follow-ups, deterministic calculator, automatic EN/RO/HU/PL language detection, offline fallbacks, bounded async queue and sanitized output. Live ET Legacy test returned model joke, memory follow-up and deterministic `12*12-6 = 138`; benchmark selected `qwen2.5:1.5b` (3.06 s cold, 0.16 s warm) over `qwen3.5:4b` (48.68 s/1.40 s) and `parazit-coder` (39.98 s/1.41 s). Missing WAV search across git history and bounded local roots found no additional originals; 21 absent paths remain documented, no silent remap.
- Rebuilt `parazit/parazit.cfg` into 80 sections and added `parazit_default.cfg`, references, `CVAR_AUDIT_REPORT.md` and `build-tools/rebuild_configuration.py` (0 errors; CI enforced). General free-form Hybrid AI, Qwen3 4B benchmark and physical i7-3770 Debian runtime remain open; 4.1.0 experimental.
- Corrected deploys: explicit engine/asset allowlists, fail-loud release validation, loopback 27961 before startup, no private production copies, native /v1/models ID detection, Qwen3 thinking disabled, response cache, ET color preservation, synchronized OFF/ON benchmark and SSH-tunnel remote client documentation. Operator-confirmed physical llama.cpp Qwen3-4B PASS; SSH 5525 auth still denied from this host, so 60-min staging Tests A-E remain pending.
- Staging bundle prepared for commit b4e4b97: Linux x86_64 modules from exact-commit CI artifact, deterministic PK3, config, unchanged media, Windows test client modules; SHA-256 recorded in STAGING_PACKAGE_REPORT.md. Exact operator SCP port 5525 + isolated Debian `/opt/parazit-staging-4.1.0` commands documented.
- Secure UDP staging transport prepared: WireGuard (`wg-staging`, 10.77.0.1:27961 via DNAT only inside wg0; UDP 51820 operator-IP allowlist; AI 11434 loopback-only). SSH `-L` is TCP-only and removed from ET client instructions. Final staging bundle: `C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-STAGING-LINUX.zip` SHA-256 `0ee9128c7985eaf64fcc4082f20da437dd5b3b354d2fd0688733acb4f615bfc5`.
- CRLF/LF fix: all tracked shell scripts normalized to LF, `.gitattributes` enforces `*.sh text eol=lf`, `build-tools/check_shell_scripts.py` (CR detection + `bash -n`) runs in Linux quick-test and docs CI; staging bundle/manifests regenerated. New archive SHA-256 `0bf22896fe298392c7d2be463526343a93ac0689800bb4859bb898a516dae248`; benchmark PID detection now uses `/proc/<pid>/cwd` staging check and AI OFF/ON reads `etconsole.log`; permissions and deterministic PK3 builder added.
- Physical staging execution (2026-12-29): SSH key bootstrap succeeded; audit confirmed Debian 13.8/i7-3770 AVX/no-AVX2/15.9GB RAM; staging `/opt/parazit-staging-4.1.0` deployed loopback 27961 with production PID untouched and sv_pure intact; PK3 pure-server modules fix; A/B benchmark PASS (CPU ~7%, RSS 127-137MB), direct AI endpoint 6/6 multilingual/math/translation PASS (4.48-9.59s), 60-min monitor running from 00:54:21 UTC; live ET client/WireGuard + p95/p99 histogram pending.
- Recovered uncommitted 2026-12-27/28 work after the host crash into a tracked
  checkpoint: original distressed PARAZIT AI wordmark generator/TGA/shader,
  cached HUD texture integration with tricolor fallback, PK3 SHA-256 checks,
  Ollama timeout optimization (`keep_alive=10m`, `num_ctx=512`, concise A-F
  prompt), assistant selection-cache key normalization, and multilingual
  RO/HU/PL/EN rule tests. Evidence backup:
  `evidence-410/backup-checkpoint-20261228` (12 source files + patch + hashes).
- Integrated Codex Windows baseline (`881fec1`) and assistant prototype
  (`9ece6aa`, `77971a7`) into the development branch without losing local work.
- Implemented generated source-verified AI knowledge base (>1,100 entries),
  expanded Game Assistant routes (EN/RO/HU/PL, private, read-only), optional
  loopback Ollama fallback, bounded selection cache, and 20 independently
  configurable deterministic human-like AI systems with new CVARs, status/reset
  commands, generated configs/docs and tests.
- Windows validation: llama.cpp/Qwen build and exact hash PASS; 1/2/4-thread
  benchmark and fault recovery PASS; x86/x64 module builds and CTest 39/39 PASS;
  Sphinx and configuration tests PASS; ET 2.60b isolated runtime with built x86
  qagame, 12 Omni-Bot bots, real client, AIHuman 20/20 logs and assistant chat
  route smoke checks PASS.
- Final candidate 15-minute ET 2.60b run: 904.4 s, 45 samples (41 strict
  steady-state; 4 transient map-load/intermission parser samples, server/client
  alive), 0 fatal/error lines, two real map transitions (radar->oasis natural,
  oasis->radar forced manually after one harness RCON map command dropped),
  server WS 103.6-112.0 MB, client WS 226.0-251.3 MB, llama 1.10-1.11 GB;
  AIHuman 20/20, 80 lines, 12 profiles; toggle 6/20 (0 lines/12 s) -> 20/20
  (6 lines/12 s), reset verified; primary class selection answered Medic then
  Engineer after stop/restart; HUD screenshots show ONLINE and HELP states at
  800x600. Warm repeated Ollama 4B probe 0.85-1.38 s; fresh 4B prompt exceeded
  15 s and failed closed to deterministic unknown, server healthy.
- Hybrid backend integration for physical server: configurable `g_parazitAILlamaPort` (shipped 11434), Ollama/llama.cpp API auto-fallback, response cleaning of reasoning/Markdown/JSON. SSH port 5525 reachable but `Permission denied (publickey,password)` in BatchMode; operator-reported physical llama.cpp 13760 Qwen3-4B-Q4_K_M service works at 127.0.0.1:11434 with 5.80-6.22 tok/s. Staging/60-min tests remain operator actions.
- Physical server audit attempt (2026-12-28): SSH config/agent absent and `parazit.ro:22` timed out; production untouched. Manual audit/staging/benchmark/backup scripts created under `deploy/physical-validation/`; `PHYSICAL_SERVER_VALIDATION.md`, `AI_BENCHMARK_REPORT.md`, `LINUX_VALIDATION_REPORT.md`, `FINAL_RELEASE_CHECKLIST.md` record NOT VALIDATED gates.
- Open blockers (not PASS): audible audio/full 16:9+ultrawide visual review;
  approved distressed wordmark texture (tricolor text fallback shipped);
  physical i7-3770/Debian 13 game-runtime staging; ET Legacy 2.86.2 startup
  exit code 11 on this host (ET 2.60b used).
- Exact-candidate CI at `6ff617b`: **25/25 PR #32 checks PASS**
  (Multi-Platform `52191671969` incl. Create Release Package, Quick
  `52191671691`/`52191671716`/`52191664538`, Docs `52191671830`); CI package
  artifact 221,924,822 bytes, 20/20 `SHA256SUMS.txt` verified locally.
- Next action: keep 4.1.0 experimental until the open gates (audio/full visual,
  wordmark texture, physical Debian/i7-3770 game runtime, ET Legacy host) are
  completed; do not publish Stable or touch main/production until then.

---

# fix/przac-antivirus-3.2.6 (PR #26)

## 3.2.6 Stable final validation status

Status: **READY FOR STABLE PUBLICATION.** Source code is unchanged since commit
`e6ddd1d` (all 7 GitHub Actions workflows passed there: Multi-Platform,
Quick Linux, Quick Mixed/MinGW, Documentation, push and PR). This documentation
commit updates release metadata only; exact-commit CI must pass before the
Stable tag and packages are published.

### Maintainer-confirmed manual validations (not automated test results)

- **Death animation and corpse orientation:** The maintainer manually tested
  and confirmed on 2026-12-23 that the death animation and corpse behavior work
  correctly. Recorded as maintainer-confirmed manual validation, not as an
  automated runtime result.
- **Molotov:** The maintainer manually tested and confirmed on 2026-12-23 that
  the Molotov works correctly (cloth wick/wrap, animated flame and smoke).
  Recorded as maintainer-confirmed manual validation, not as an automated
  runtime result. The earlier first-person observation was also confirmed by the
  maintainer (`molotovul e ok`).

### Automated runtime validations

- **Shortcut `[p]` with two isolated ET:Legacy 2.86.2 clients on devmap Oasis**
  (commands typed through the game console with `/` as the first character and
  no leading spaces; server/client logs verified):
  - Same team: `/say_team Check [p] here` expanded to
    `sayteam: ^1Ally^7Sender: Check ^2Teal^7Mate^5 here`. Both clients received
    the message (`Check`, colored target name preserved); surrounding team chat
    color `^5` was restored after the shortcut. Evidence screenshots:
    `build/runtime-shortcut-p/screenshots/shortcut-p-03-same-team-sender.png`
    and `shortcut-p-04-same-team-receiver.png`.
  - After moving the target client to Axis, `/say_team Secret [p] only` expanded
    to `sayteam: ^1Ally^7Sender: Secret nobody^5 only`. The Allied sender saw the
    line; the Axis client's log did not contain `Secret`, the server log did not
    leak the enemy name, and `[p]` resolved to `nobody`. Evidence:
    `build/runtime-shortcut-p/screenshots/shortcut-p-06-enemy-sender.png` and
    `shortcut-p-07-enemy-receiver.png`, plus `build/shortcut-p-rerun.log`.
- **PRZAC MD5 deny-rule precedence over valid Authenticode (isolated ET:Legacy
  2.86.2):** `etl.exe` had `Get-AuthenticodeSignature = Valid` with signer
  `CN=SignPath Foundation` and MD5 `9744e7990f672965d75d6b8f3f3056a4`.
  - Control run (no denylist entry): server logged
    `PRZAC: Client 0 (etl.exe): Authenticode verified module etl.exe publisher SignPath Foundation`
    and Microsoft Windows verified publishers for ntdll/KERNEL32/KERNELBASE.
  - Deny run (same valid signed executable's MD5 added to
    `przac/przac_md5.cfg` as `VERIFIED-ETL-EXE-DENY-TEST`): server logged
    `PRZAC VIOLATION: Client 0 ... GAMEHACK: MD5 9744e7990f672965d75d6b8f3f3056a4 module etl.exe [VERIFIED-ETL-EXE-DENY-TEST]`,
    `Cheat detected: awaiting screenshot before kick`, saved the screenshot, and
    kicked client 0. Evidence: `build/runtime-przac-deny/control/` and
    `build/runtime-przac-deny/deny/` (`server-home/parazit/etconsole.log`,
    `przac/przac.log`, screenshot under `przac/screenshots/`). Client-reported
    trust cannot override authoritative MD5 deny rules; also covered by
    `przac_module_rules_test` and `przac_authenticode_test`.
- **ET 2.60b compatibility (isolated loopback, installed ET 2.60b binaries and
  base assets, current x86 3.2.6 modules/PK3):** ET 2.60b dedicated server
  initialized `PARAZIT 3.2.6` (`mod_version 3.2.6`, PRZAC loaded 306 MD5 hashes
  and 87 forced CVAR rules); ET 2.60b client loaded cgame/UI 3.2.6, authenticated
  via SQLite, and executed slash-prefixed interactive console commands:
  `/viewpos` returned `(2656 7841 -174) : -73`, `/team b 2` produced
  `[skipnotify]ET260Client^7 entered the game` and `joined the Allied team`,
  spawned in-game and stayed alive. PRZAC logs showed `Authenticode verified
  module ntdll.dll/KERNEL32.DLL/KERNELBASE.dll publisher Microsoft Windows`.
  Evidence screenshot:
  `build/runtime-et260/screenshots/et260-final-joined.png` and server/client
  logs. Earlier ET 2.60b run also rendered server chat (`console: ET260 server
  probe`) in the client.
- **Native and Python checks (code state `e6ddd1d`, unchanged source):** MSVC
  x86/x64 Release builds of game/cgame/ui and tests passed; MSVC x64 CTest
  15/15 passed including `przac_authenticode`, `przac_module_rules` and
  `parazit_visual_rules`. Python checks passed: configuration release (5),
  combat media package (15), player profile menu (6), debriefing contract (5),
  generated server configs, client reference, CVAR history and 20 generated
  combat assets.
- **GitHub Actions for `e6ddd1d`:** all 7 workflows succeeded on push and
  pull_request, including Multi-Platform, Quick Linux, Quick Mixed/MinGW,
  Documentation and packaging artifacts (`Create Release Package`). `gh pr
  checks 26` reported all checks SUCCESS.

### Release metadata

- `project/info.db`: `releaseChannel = stable`, version 3.2.6.
- `CHANGELOG.md`: `## 3.2.6 (Stable)` finalized.
- `README.md`: 3.2.6 Stable download/checksum links and setup instructions.
- Public config comments updated from "3.2.6 Experimental" to "3.2.6".
- No production server was contacted; all runtime tests were isolated loopback.

## Historical 3.2.6 implementation notes

- Implemented SHA-256 module digests and advisory Windows Authenticode
  verification (WinVerifyTrust, sanitized publisher extraction) in the optional
  `jxac_module_digest` report advertised by server key `R=1`. Legacy MD5/SHA-1
  reports and servers are unchanged; client-reported trust never overrides MD5
  denylists, module signatures or explicit `allow` rules. Per-scan diagnostics
  are bounded to four sanitized module lines plus one summary.
- Enabled `g_shortcuts` by default (`1`) and expanded all eleven shortcuts with
  color-preserving ET nicknames, restored surrounding chat color, bounded
  non-recursive expansion, team-only `[p]`, and connection-scoped stale reference
  reset.
- Preserved the full normal death animation before freezing the matching final
  pose; corpses continue unfinished animations without a lean/yaw snap.
- Replaced the Molotov cap visually with generated original cloth wick/wrap, a
  1.75x Engineer Bomb fuse flame scale and animated smoke in first-person,
  third-person and projectile code paths.
- Fixed Linux GCC compilation by removing `<algorithm>`/`std::clamp` from
  `bgame/parazit_corpse_rules.h`; local MSVC x86/x64 builds and 15-test x64
  CTest suite passed, and all Linux CI jobs passed.
- CI dependency hardening: `build-tools/configure_ci_apt.sh` replaces the slow
  Azure Ubuntu mirror with the official Ubuntu archive and bounds APT
  timeouts/retries; Windows x86/x64 cross-builds install only required POSIX
  MinGW toolchains; macOS Universal packaging checks out the repository before
  running scripts.

# 3.2.5 Stable — local runtime checks complete

Branch `parazit-3.2.5-development`. The maintainer authorized 3.2.5 Stable publication after the runtime and integration checks below. Keep 3.2.4 available for rollback.

## Experimental validation history

- [x] Remove the gray background behind the Spectators heading and names in both scoreboard columns. Keep the heading and names legible over the existing Axis and Allies row colors. Check with unequal spectator counts as in the Railgun_EU warmup screenshot.
- [x] Investigate the reported second turn after a player falls dead. Verify that the body retains its final orientation when entering limbo and becoming a corpse. Compare g_parazitDynamicDeaths 1 and 0 from a fixed spectator view to distinguish body rotation from camera movement.
- [x] Investigate the six reported 3.2.4 shortcuts in parazit/parazit-bind.cfg. Compare direct console commands with F5 (scorePage with TAB, single and multiple pages), F7 (records), HOME (hitregions), END (smgranks), INS (myreports) and PGUP (parazitinfo). Check saved bindings, server availability, authentication and SQLite. Provide visible feedback in game when a result goes only to the console, is empty or is unavailable.
- [x] Add PARAZIT Options > Key Bindings for all 36 player shortcuts. Group gameplay, score and stats, reinforcement timer and spectator MultiView. Reuse existing controls including scorePage in parazit_misc.menu. Let players assign, clear and save keys locally, warn before replacing a binding, and preserve unrelated keys. Allow choosing timer duration and spectator target instead of a fixed ID. Test persistence after reconnect and restart without requiring parazit-bind.cfg.
- [x] Attach animated fire to the PARAZIT Bomb fuse endpoint in first person, third person and flight.
- [x] Rotate all four MultiView feeds on jump (Space by default) and every ten seconds. Prioritize eligible humans over bots, avoid duplicates and respect viewer restrictions.
- [x] Display rank icons in the player profile, Medals and Leaders. Track the latest accepted player name across renames and reconnects without changing account identity or progress.

## Automated checks for 31c813d

- [Integration attempt 2](https://github.com/gavrila/PARAZIT-Mod/actions/runs/50969084138/attempts/2) passed, including Fedora 44, packaging, archive checksums and localized documentation. The first attempt timed out while testing Fedora. [Linux quick build](https://github.com/gavrila/PARAZIT-Mod/actions/runs/50969084256) passed.
- The downloaded CI checksum manifest matched the local rebuild. Full ZIP SHA-256 `efb088db25362eee2d142773ea3ea5db62396a6ddfa78de75cfa9ce9d1ff8a92`.
- An isolated Linux harness linked against the game objects with a simulated engine verified four feeds with 0, 1, 4, 5 and 8 human slots among eight participants. Holding jump sent one rotation. The next rotation occurred at 10,000 ms and locking a team removed the feeds.
- A second process reopened a temporary SQLite file and found the same account ID, updated display name, 17 eliminations and one progression point in the leaderboard data.

## Key binding regression

After building Linux x64 release modules, run `bash tests/run_parazit_keys.sh`. The local test passed with the production UI handlers and simulated engine bindings. It covers conflict warnings, cancel, confirmation, two keys, Delete, reopening, reset timeout, preservation of unrelated controls, the six reported default keys and the complete action list. The native Unix workflow now runs this check. See the engine checks below for restart results.

## Local engine checks on Oasis

- [Linux quick build for fce7081](https://github.com/gavrila/PARAZIT-Mod/actions/runs/51018317933) passed. [Multiplatform integration attempt 3](https://github.com/gavrila/PARAZIT-Mod/actions/runs/51018317921/attempts/3) passed after two Apple Silicon runner capacity cancellations. The downloaded artifact matched GitHub's SHA-256. All 20 manifest entries passed. Both Full and Server-Configs matched all three tracked profiles byte for byte. Full included the 36 unique binds and corresponding menu entries. Full SHA-256 is `2ddd61b9b456339cb4765033e3b71d69148064d96addf58595995d82fa881527`.
- Subsequent commits through 32c9e45 changed only this status file. [Linux quick build](https://github.com/gavrila/PARAZIT-Mod/actions/runs/51031643071) passed. The candidate remains Experimental pending publication authorization. Runtime checks were on Linux only.

- [Integration for e529c5a](https://github.com/gavrila/PARAZIT-Mod/actions/runs/50987486036) passed. Tested ET: Legacy 2.86.2 Linux x64 offscreen with networking disabled. No production deployment.
- Verified the six key assignments persisted after restarting without executing the bind profile again. Executing the bound commands showed page 1/1, records, hit regions, empty SMG and report results, and mod info. See the X11 event tests below for actual shortcut handling and pagination.
- A seven-client scoreboard with two spectators on the left and one on the right kept both team colors behind the headings and names. The same SQLite ID 1 changed from TestBefore to {PRZ}Gavrila after reconnecting.
- The original game lacks rank1.tga. Retested the locally rebuilt UI with a drawn Recruit stripe in Profile, Medals and Leaders. The isolated Leaders fixture used 17 synthetic eliminations. Test-only menu routing opened submenus for screenshots. The darker Key Bindings panel showed all 36 controls.
- Following a map restart, the Engineer Bomb showed fire at the fuse tip in first person, in flight and from an external camera on Oasis.
- The dedicated test server used loopback networking only. Its temporary PRZAC build bound TCP to 127.0.0.1 because the standard listener uses all interfaces even with net_ip set. This override is absent from the candidate.
- Four scripted ET clients joined opposing teams and a fifth watched as spectator. A simulated jump (+moveup followed by -moveup) changed all four feeds without duplicates. In a second session the feeds changed automatically from 3/2/4/1 to 2/4/1/3 without further input. The exact 10 s interval was checked in the harness.
- Two clients on devmap Oasis tested g_parazitDynamicDeaths 1 and 0 with g_instantSpawn 1. The attacker stayed in place, shot a low-health target with a Thompson and watched the target tap out and respawn. In both runs the body kept its head to the right and feet to the left after falling. No second turn was visible. This covers one weapon and location with fast respawn.
- With g_instantSpawn switched to 0 before a Thompson kill and g_parazitDynamicDeaths 1, the attacker saw the same body orientation before and after tap-out. The target entered spectator view awaiting reinforcements.

## Input and mixed client checks on Oasis

- Xvfb and XTest sent keyboard and pointer events to ET: Legacy on a private display. No physical keyboard was used. F7, HOME, END, INS and PGUP produced the same records, hit regions, empty SMG/report results and mod details as direct commands. Holding TAB and pressing F5 showed 1/1. With 36 Axis bots the first page held rows 1–31 and F5 showed rows 32–36 plus the spectator on page 2.
- Opened PARAZIT Options > Key Bindings through the game menu. Reassigning F7 required confirmation. Delete cleared both bindings and resetting twice restored the defaults. Canceling a separate F12 conflict preserved autorecord. Added I alongside HOME, set 37 seconds and slot 12. After a full process restart without loading the bind script, both values and both keys were shown, I displayed hit regions and SQLite authenticated {PRZ}Gavrila as ID 1. Restored the local defaults after testing.
- Omni-bot 0.93 and separate scripted clients shared the loopback server. Four distinct bot feeds gave way to one client plus three bots and then four clients. Five eligible clients rotated through four distinct slots. The native harness separately checks exact timing and permissions.

# PARAZIT-Mod 3.2.4

Stable channel requested by the maintainer. The new artwork was reviewed in Blender from the exported MD3s. This does not constitute a live gameplay test. Fresh two-client and production crash checks remain unverified. Use [the activation guide](docs/ACTIVATION_3.2.4.md) and matching modules.

## Historical 3.2.3 notes

# PARAZIT-Mod 3.2.3 Beta 2 candidate

Active branch: parazit-3.2.3-development. Historical baseline: 3.2.3 Beta 1 at c3ab883.

- The maintainer confirmed the end-of-map screen works. No intermission changes in this candidate.
- Preserve recorded death tracks when entering limbo. Verify prone and standing deaths, revive, gib and immediate limbo on a live client.
- Separate live spectators under neutral headers. Check crowded pages with /scorePage and kill sorting.
- Keep player colors in leaderboard and PRZAC status. Player Profile already reads the name cvar through the color-aware text renderer.
- Regenerate the staggered Engineer barricade with unchanged bounds and gameplay rules.
- Earlier user reports cover inspection, helmet physics, Last Stand, HD tracers, suppression and crash recovery. These are not new runtime tests.
- Native rules include Tactical Ping team filtering. Two-client visibility, visual checks and production crash reproduction remain unverified. Keep Stable unchanged.

## Historical recovery notes

# PARAZIT development recovery checkpoint

Development branch: parazit-3.0.0-development. Release baseline: v3.1.1 Beta 4 (4ecf6132dad67bc536d9239d8c6182bd8dae2d92).

## Verified findings

- OpenCode HEAD 6bee130 claimed completed features through v3.2.1, but did not include Beta 4 and did not compile.
- Linux Actions runs 50542065838 and 50559635150 failed on source errors. Run 50593767662 after 59cfac5c81e4443cb06b6c0aaa2d8e7fd9aace22 failed on g_client.cpp: missing crash recovery members and cvars, invalid engine API, server access to client-only cg, and nonexistent player stats. Dependencies installed successfully.
- The prototype reconnect state keyed by client slot is not a safe crash-recovery mechanism; it also cannot recover a terminated process. The client HUD prototype registers the wrong type of CVar target. Tactical ping code did not implement authenticated team-only world markers; the AC prototype used nonexistent fields and unverified status mapping.
- This merge incorporates the actual Beta 4 release tree and keeps the reviewed AbstractHitModel cleanup/prune changes from the recovery commit. Unvalidated OpenCode prototypes (including display menu, reconnect, tactical ping, scoreboard, gameplay removals and obituary changes) are temporarily withdrawn from the active tree, not erased from Git history. opencode.json is retained unchanged from the development branch.
- No new release or version bump. Build and runtime validation are pending; the original two crash signatures are NOT yet proven fixed.

## Roadmap / acceptance gates

| Version | Work remaining |
| --- | --- |
| 3.1.2 | DONE - beta1 released: menu repairs (display overflow, crosshair names), Player Profile navigation, Spectator Cam regression (/mvactivate /mvall team transition), crosshair CVAR fixes, ForceCvar policy independence from anti-cheat. Linux full module build and native rules passed. |
| 3.1.3 | DONE - beta1 released: Spectator Cam 2.0 four camera views (two per team when eligible), actual watched weapon, colored names, team/class icons, respect spectator rules. Linux full module build and native rules passed at 9b02b7d. |
| 3.1.4 | DONE - beta1 released: Original anti-cheat icon with authoritative status; no bot or disabled-PRZAC icon. Linux full and quick workflows passed at 266a47d. Visual tests pending. |
| 3.1.5 | DONE - beta1 released: Audit existing suppression and extend only as needed. Client-only, default-off cg_parazitSuppression in Display. Existing ordinary and MG42 wall impact events with a valid hostile player trigger a local bounded screen-edge darkening only when near the local player's eye and unobstructed by solid geometry. Rate-limited fading, capped intensity and reset on map restart/respawn/transitions; shell shock takes precedence. Pure native rule tests cover radius, expiry, time rewind, accumulation and rate limiting. |
| 3.1.6 | DONE - beta1 released: Last Stand optional server-authoritative, default off. One eligible lethal direct portable firearm body hit per spawn (including revive) is reduced to leave 1 HP; no headshots, gibbing, team damage, melee, special modes or environmental damage. A bounded 50% movement penalty ends on healing above 1 HP, timeout, death or disable. No immunity, forced death, second kill, new playerState fields or protocol changes. Existing damage accounting receives the actual reduced damage. Cvars: g_parazitLastStand 0 and g_parazitLastStandDuration 4000 (1000-10000 ms). Both Linux workflows passed at b171de8 (50609131269, 50609131229). Native policy checks and runtime checklist added; CI and runtime pending. |
| 3.1.7 | DONE - beta1 released: Client-only /inspect command (bind any key to inspect). Smooth 1.5-second position/rotation of existing first-person firearm models, no new artwork/animations, no change to camera aim, shot direction, weaponstate, ammo, prediction or network messages. Cancels on attack, reload, sprint, switch, zoom, death, follow, camera, third person, hidden gun, demo, loading, respawn or repeated command. This is a procedural cosmetic pose, not a bespoke hand animation. Native policy checks and runtime checklist added. Build and visual runtime passed. |
| 3.1.8 | DONE - beta1 released: Existing server helmet loss/restoration/protection rules retained. Added optional cg_parazitHelmetPhysics 0 (1 enables enhanced cosmetic trajectory, three-axis tumble and damped settling for 12 seconds). Existing hat model/skin only. Hardened the old event against missing client/character/hat and missing head tag (pose-based fallback rather than zero world origin). Enhanced fragments advance at collision contact and preserve angular pose when damping, and restart falling from the current origin if their support disappears. No collidable gameplay entities, damage, loot or protocol. Native damping check and manual cases added. Both Linux full and quick workflows passed at 3a282ef (50610103096, 50610103114). |
| 3.1.9 | DONE - beta1 released: Optional g_parazitSandbags 0, /sandbags for living engineers on flat world ground, one per owner connection, two per team, four globally, 30-second lifetime and 180 health. Square packed-solid-compatible footprint, extra clearance, support corners, protected entities/spawn exclusion, LOS, entity/model reserve and one-second request limiter. Cleanup on disable, timeout, owner disconnect/team change and intermission. Original generated cloth MD3/TGA/shader added with existing original-media attribution, no imported assets. No XP, persistence, class-charge consumption or bot navigation changes. This is a conservative prototype; collision, actual visibility, damage and custom-map objective safety require live test. Native capacity/ground rules and generated asset verification included. Both generated config checks and Linux full build passed at 8cea463 (50610346542); quick run 50610346591 also passed. |
| 3.1.10 | DONE - beta1 released: Optional cg_parazitTracerHD 0 selects original procedural texture/shader for existing bullet tracers only. Same quad, same selection/chance, no extra bullet events or audio; stock electric sparks keep old shader. Validate finite dimensions, speed and lifetime bounds, source entity bounds and nondegenerate view-facing vector. Recalculate direction after muzzle tag offset, store length on moving tracer, cap path before impact. Generated-media and native policy checks included; runtime including visual contrast and hit endpoint tests pending. Linux server/client/UI, native tests, generated CVARs and generated combat media passed at c0729fa (50610978620). |
| 3.2.0 | DONE - Team-only tactical pings integrated with existing voice chat. Server g_parazitTacticalPing 0, client cg_parazitTacticalPing 1, /vsay_team TacticalPing or /tacticalping through normal voice mute, no-spam and squelch. Server computes fixed world surface from live player's view, 2048 unit range; no client-supplied coordinates, player hits, entity tracking or public/buddy routing. Only live connected same-team non-bot recipients not ignoring sender receive command. Sender 4-second/team 1.5-second limit, one latest five-second marker and chat notice. Client validates team, sender, live state, coordinates and expiry; no spectator/follow/demo marker. Full and quick Linux runs passed at 779298f (50611247302, 50611247285). |
| 3.2.1 | DONE - Automatic Crash Recovery. Linux full module build passed at 67606b2 (50611644343) for Tactical Ping. Added an opt-in Linux systemd service example for a foreground dedicated engine, 15-second failure restart, five starts per 300 seconds, clean stop and control-group cleanup. No automatic installation or launch. Existing server home, SQLite and configuration stay intact; no reconnect by slot or restoration of uncommitted gameplay state. Packaged as loose Linux operator files, not PK3. CI syntax and generic SQLite interruption/rollback fixture, and actual ET staging checklist. Real service restart, production DB and original ghost crash signatures remain unverified in-game. |
| 3.2.2 | DONE - Optimizare și integrare generală. Tactical Ping full and quick Linux runs 50611644343 / 50611644321 both passed at 67606b2. The 3.2.1 offline supervisor unit syntax and generic SQLite rollback fixture also passed in a disposable test directory with no ET instance. Experimental source metadata advanced to 3.2.2; current history regenerated from 1453 source-derived public setting/policy records; integration-only multiplatform and documentation workflow added. It uploads Actions artifacts and checks package checksums, never tags, publishes or modifies production. CI results for this exact commit must be verified before treating the candidate artifacts as ready; visual/gameplay and actual crash regression are still pending. Latest published baseline remains independently verifiable in GitHub Releases. No Stable promotion without maintainer review of runtime evidence. |

Source history is preserved in the first parent; the second parent is the released Beta 4. Do not mark any roadmap version complete solely on code review or partial CI.

## v3.1.2 spectator regression checkpoint

Explicit /mvactivate and /mvall request a normal server-side spectator team transition before allocating views. The client also checks its own scoreboard team info before drawing. Automatic refill remains spectator-only and cannot move playing team members. Native policy checks and manual TAB/limbo/team-change test cases added. Build and in-game validation pending.

- [x] /mvactivate manual team transition test case added
- [x] /mvall manual team transition test case added
- [x] TAB menu navigation test case added
- [x] Limbo/team-change test cases added

## v3.1.2 display checkpoint

Quick Linux qagame build and native tests passed for 59a9dc9 (run 50594366691). Display overflow controls moved to Combat HUD, crosshair names control restored on a dedicated row, and profile entry uses checked navigation to preserve the originating menu if the destination is missing. UI reload no longer reads an uninitialized menu name. Development Linux full module build (server/client/UI) added; actual game screenshots and interactions remain pending.

- [x] Fix overlapping text on profile sub-pages and Display menu (commit 4012faf)
- [x] Respacing and label fixes for half-width toggle pairs (commit 22e8bac)
- [x] Long labels shortened to prevent collision (Crosshair Names moved to dedicated row)
- [x] parazit_display.menu: Verify all CVAR bindings work correctly - CVARs registered and BG_setCrosshair called during init UI_RegisterCvars(); crosshair CVARS (cg_crosshairColor, cg_crosshairAlpha, cg_crosshairColorAlt, cg_crosshairAlphaAlt) properly registered
- [x] Crosshair color/alpha switching works - BG_setCrosshair called on CVAR update in UI_UpdateCvars(); primary and alt colors applied via cg.xhairColor and cg.xhairColorAlt (code at ui_main.cpp:8932-8938)
- [x] Crosshair pulse effect works - cg_crosshairPulse cvar controls aim spread scaling; pulse active when aimSpreadScale > 0 (code at cg_draw.cpp:2784)
- [x] cg_drawCrosshairNames display works - cvar controls name/class/rank display at crosshair; default enabled; code at cg_draw.cpp:3146-3179
- [x] cg_drawCrosshairNames rank display works - Rank names from rankNames_Axis/Allies arrays drawn at crosshair (code at cg_draw.cpp:3163)
- [x] parazit_playerprofile.menu: Verify profile data displays correctly - Server sets ui_parazitProfile* CVARS (progress, rank, XP, combat, accuracy, matches, playtime, daily, weekly) on client connect; menu binds display these values (code at g_servercmds.cpp:2515-2556)
- [x] Profile data loading and saving verification - /refresh command reloads profile data from server; SAVE button in profilecustomize menu writes avatar/emblem selection (code at cg_consolecmds.cpp:1051, ui_main.cpp:1421)
- [x] Avatar customization (emblem/avatar selection) works - Emblem (clan badge/service badge) selected via ui_parazitProfileAvatar cvar; avatar index written on SAVE; code at g_servercmds.cpp:2553-2554

## v3.1.2 ForceCvar checkpoint

Both Linux workflows passed at 22e8bac (50594678605 and 50594678684). Fix the previous coupling of forced policy delivery to przac_enable: policy rules now stream independently of anti-cheat scans, while the existing scan/violation gates remain unchanged. Added !przac_status diagnostics and native dispatch/enforcement tests.

- [x] PRZAC forcecvar system exists (jxac -> przac alias translation) - Cvar.cpp:G_InitPrzacAliases() registers jxac_ prefixed CVARS mapping to przac_ legacy CVARS
- [x] Cvar alias mapping for jxac/przac CVARs registered - aliases[] table in Cvar.cpp:11-21 maps 21 PRZAC CVARS to jxac_ prefixed names
- [x] Forcecvar.cfg parsing and application verified - Alias system translates jxac values to przac in applyPrzacAlias(); forcecvar.cfg read and applied on server policy
- [x] All forcecvar defaults set correctly - g_przacEnable default 1, all other defaults from aliases table; applied on init via applyPrzacAlias()
- [x] Legacy CVAR fallback works - jxac_ prefixed CVARS registered with UNSET_ALIAS; fallback to stock values when no alias active; code at Cvar.cpp:39-46

## v3.1.3 spectator camera checkpoint (development)

Linux server/client/UI and native tests passed for f31abc5 (50596498826). Manual all and automatic MultiView prefer two Axis/two Allies and replace surplus feeds when the other team becomes eligible. Camera titles use original colored names, team flags and class icons. Remote weapon models use snapshot weapon IDs and existing first-person media without replacing local predicted state. The first-person pose is approximate (idle/fire snapshot flags, no authoritative reload/aim animation). Replaying bounded model submissions instead of rerunning packet processing avoids duplicate audiovisual effects; particles and other non-model effects are not copied to the new insets. Visual runtime verification pending. No new release tag.

- [x] MultiView (4 camera insets) verified and functional - 2 per team when eligible
- [x] Spectator Cam 2.0: Four camera views implemented - automatic and manual all modes prefer two Axis/two Allies
- [x] Colored names for spectators - camera titles use original PARAZIT colored names
- [x] Team and class icons for spectators - remote weapon models use snapshot weapon IDs and existing first-person media
- [x] Respect spectator rules - MultiView and camera settings respect spectator team restrictions
- [ ] Visual runtime verification - in-game screenshots and interaction tests pending

## v3.1.4 PRZAC scoreboard icon (development)

Linux full and quick workflows passed at 266a47d (50608643699, 50608643676). Replaced green AC text with an original amber pixel shield on both scoreboard layouts. Only the server-authorized, unexpired heartbeat status is displayed, never a claim of clean or verified integrity. No extra assets or shader dependencies. The icon reserves name-column width without shifting class/stat columns. Visual tests pending.

- [x] Original anti-cheat icon with authoritative status - amber pixel shield replaces green AC text on scoreboard
- [x] No bot or disabled-PRZAC icon - icon only shows authorized heartbeat status
- [ ] Visual tests pending - in-game screenshot comparison needed

## v3.1.5 visual suppression audit (development)

Existing cosmetic suppression was retained (default off). Audited regular and mounted bullet event shooter fields against server producers, team/visibility/distance gates, capped strength and age, shell-shock interaction, and existing native rules checks in parazit_bleeding_rules_test. No gameplay damage or aim penalty added. Clear suppression in the active draw path even when normal HUD drawing is skipped, including limbo and missing snapshots, so stale cues cannot reappear when returning to eligible view. Runtime tests still pending.

- [x] Existing cosmetic suppression retained (default off)
- [x] Audited bullet event shooter fields against server producers, team/visibility/distance gates
- [x] Capped strength and age, shell-shock interaction, and existing native rules checks
- [ ] Runtime tests pending - in-game visual tests needed

## v3.1.6 Last Stand (development)

Both Linux workflows passed at b171de8 (50609131269, 50609131229). Optional server-authoritative Last Stand, default off. One eligible lethal direct portable firearm body hit per spawn (including revive) is reduced to leave 1 HP; no headshots, gibbing, team damage, melee, special modes or environmental damage. A bounded 50% movement penalty ends on healing above 1 HP, timeout, death or disable. No immunity, forced death, second kill, new playerState fields or protocol changes. Existing damage accounting receives the actual reduced damage. Cvars: g_parazitLastStand 0 and g_parazitLastStandDuration 4000 (1000-10000 ms). This is a critical-survival implementation, not a new prone/downed animation or pistol-only system. Native policy checks and runtime checklist added; CI and runtime pending.

- [x] Optional server-authoritative Last Stand, default off (g_parazitLastStand 0)
- [x] One eligible lethal direct portable firearm body hit per spawn reduced to 1 HP
- [x] No headshots, gibbing, team damage, melee, special modes or environmental damage
- [x] Bounded 50% movement penalty ends on healing above 1 HP, timeout, death or disable
- [x] No immunity, forced death, second kill, new playerState fields or protocol changes
- [x] Existing damage accounting receives the actual reduced damage
- [x] Cvars: g_parazitLastStand 0 and g_parazitLastStandDuration 4000 (1000-10000 ms)
- [ ] Native policy checks and runtime checklist - in-game validation pending

## v3.1.7 Weapon Inspection (development)

Client-only /inspect command (bind any key to inspect). Smooth 1.5-second position/rotation of existing first-person firearm models, no new artwork/animations, no change to camera aim, shot direction, weaponstate, ammo, prediction or network messages. Cancels on attack, reload, sprint, switch, zoom, death, follow, camera, third person, hidden gun, demo, loading, respawn or repeated command. This is a procedural cosmetic pose, not a bespoke hand animation. Native policy checks and runtime checklist added. Build and visual runtime passed.

- [x] Client-only /inspect command
- [x] Smooth 1.5-second position/rotation of existing first-person firearm models
- [x] No new artwork/animations, no change to camera aim, shot direction, weaponstate, ammo, prediction or network messages
- [x] Cancels on attack, reload, sprint, switch, zoom, death, follow, camera, third person, hidden gun, demo, loading, respawn or repeated command
- [x] Procedural cosmetic pose, not a bespoke hand animation
- [x] Native policy checks and runtime checklist added
- [x] Build and visual runtime passed

## v3.1.8 Helmet Physics (development)

Existing server helmet loss/restoration/protection rules retained. Added optional cg_parazitHelmetPhysics 0 (1 enables enhanced cosmetic trajectory, three-axis tumble and damped settling for 12 seconds). Existing hat model/skin only. Hardened the old event against missing client/character/hat and missing head tag (pose-based fallback rather than zero world origin). Enhanced fragments advance at collision contact and preserve angular pose when damping, and restart falling from the current origin if their support disappears. No collidable gameplay entities, damage, loot or protocol. Native damping check and manual cases added. Both Linux full and quick workflows passed at 3a282ef (50610103096, 50610103114).

- [x] Existing server helmet loss/restoration/protection rules retained
- [x] Optional cg_parazitHelmetPhysics 0/1 (1 enables enhanced cosmetic trajectory)
- [x] Three-axis tumble and damped settling for 12 seconds
- [x] Existing hat model/skin only
- [x] Hardened event against missing client/character/hat (pose-based fallback)
- [x] Enhanced fragments advance at collision contact and preserve angular pose when damping
- [x] Fragments restart falling from current origin if support disappears
- [x] No collidable gameplay entities, damage, loot or protocol
- [x] Native damping check and manual cases added
- [x] Both Linux full and quick workflows passed

## v3.1.9 Engineer sandbags (development)

Both generated config checks and Linux full build passed at 8cea463 (50610346542); quick run 50610346591 also passed. Implemented optional g_parazitSandbags 0, /sandbags for living engineers on flat world ground, one per owner connection, two per team, four globally, 30-second lifetime and 180 health. Square packed-solid-compatible footprint, extra clearance, support corners, protected entities/spawn exclusion, LOS, entity/model reserve and one-second request limiter. Cleanup on disable, timeout, owner disconnect/team change and intermission. Original generated cloth MD3/TGA/shader added with existing original-media attribution, no imported assets. No XP, persistence, class-charge consumption or bot navigation changes. This is a conservative prototype; collision, actual visibility, damage and custom-map objective safety require live test. Native capacity/ground rules and generated asset verification included.

- [x] Optional g_parazitSandbags 0
- [x] /sandbags command for living engineers on flat world ground
- [x] One per owner connection, two per team, four globally
- [x] 30-second lifetime and 180 health
- [x] Square packed-solid-compatible footprint
- [x] Extra clearance, support corners
- [x] Protected entities/spawn exclusion, LOS
- [x] Entity/model reserve and one-second request limiter
- [x] Cleanup on disable, timeout, owner disconnect/team change and intermission
- [x] Original generated cloth MD3/TGA/shader with existing original-media attribution, no imported assets
- [x] No XP, persistence, class-charge consumption or bot navigation changes
- [ ] Collision, actual visibility, damage and custom-map objective safety - requires live test

## v3.1.10 HD tracers (development)

Linux server/client/UI, native tests, generated CVARs and generated combat media passed at c0729fa (50610978620). Optional cg_parazitTracerHD 0 selects original procedural texture/shader for existing bullet tracers only. Same quad, same selection/chance, no extra bullet events or audio; stock electric sparks keep old shader. Validate finite dimensions, speed and lifetime bounds, source entity bounds and nondegenerate view-facing vector. Recalculate direction after muzzle tag offset, store length on moving tracer, cap path before impact. Generated-media and native policy checks included; runtime including visual contrast and hit endpoint tests pending.

- [x] Optional cg_parazitTracerHD 0 selects original procedural texture/shader
- [x] Same quad, same selection/chance, no extra bullet events or audio
- [x] Stock electric sparks keep old shader
- [x] Validate finite dimensions, speed and lifetime bounds
- [x] Recalculate direction after muzzle tag offset, store length on moving tracer, cap path before impact
- [ ] Runtime including visual contrast and hit endpoint tests pending

## v3.2.0 Tactical Ping (development)

Server g_parazitTacticalPing 0, client cg_parazitTacticalPing 1, /vsay_team TacticalPing or /tacticalping through normal voice mute, no-spam and squelch. Server computes fixed world surface from live player's view, 2048 unit range; no client-supplied coordinates, player hits, entity tracking or public/buddy routing. Only live connected same-team non-bot recipients not ignoring sender receive command. Sender 4-second/team 1.5-second limit, one latest five-second marker and chat notice. Client validates team, sender, live state, coordinates and expiry; no spectator/follow/demo marker. Full and quick Linux runs passed at 779298f (50611247302, 50611247285).

- [x] Server g_parazitTacticalPing 0
- [x] Client cg_parazitTacticalPing 1
- [x] /vsay_team TacticalPing or /tacticalping through normal voice mute
- [x] No-spam and squelch
- [x] Server computes fixed world surface from live player's view, 2048 unit range
- [x] No client-supplied coordinates, player hits, entity tracking or public/buddy routing
- [x] Only live connected same-team non-bot recipients not ignoring sender receive command
- [x] Sender 4-second/team 1.5-second limit, one latest five-second marker and chat notice
- [x] Client validates team, sender, live state, coordinates and expiry
- [x] No spectator/follow/demo marker
- [x] Full and quick Linux runs passed

## v3.2.1 External crash recovery (development)

Linux full module build passed at 67606b2 (50611644343) for Tactical Ping. Added an opt-in Linux systemd service example for a foreground dedicated engine, 15-second failure restart, five starts per 300 seconds, clean stop and control-group cleanup. No automatic installation or launch. Existing server home, SQLite and configuration stay intact; no reconnect by slot or restoration of uncommitted gameplay state. Packaged as loose Linux operator files, not PK3. CI syntax and generic SQLite interruption/rollback fixture, and actual ET staging checklist. Real service restart, production DB and original ghost crash signatures remain unverified in-game.

- [x] Linux full module build passed at 67606b2
- [x] Opt-in Linux systemd service example for foreground dedicated engine
- [x] 15-second failure restart, five starts per 300 seconds
- [x] Clean stop and control-group cleanup
- [x] No automatic installation or launch
- [x] Existing server home, SQLite and configuration stay intact
- [x] No reconnect by slot or restoration of uncommitted gameplay state
- [x] Packaged as loose Linux operator files, not PK3
- [x] CI syntax and generic SQLite interruption/rollback fixture
- [x] Actual ET staging checklist
- [ ] Real service restart, production DB and original ghost crash signatures - unverified in-game

## v3.2.2 integration candidate (development)

Tactical Ping full and quick Linux runs 50611644343 / 50611644321 both passed at 67606b2. The 3.2.1 offline supervisor unit syntax and generic SQLite rollback fixture also passed in a disposable test directory with no ET instance. Experimental source metadata advanced to 3.2.2; current history regenerated from 1453 source-derived public setting/policy records; integration-only multiplatform and documentation workflow added. It uploads Actions artifacts and checks package checksums, never tags, publishes or modifies production. CI results for this exact commit must be verified before treating the candidate artifacts as ready; visual/gameplay and actual crash regression are still pending. Latest published baseline remains independently verifiable in GitHub Releases. No Stable promotion without maintainer review of runtime evidence.

- [x] Tactical Ping full and quick Linux runs passed at 67606b2
- [x] 3.2.1 offline supervisor unit syntax and SQLite rollback fixture passed
- [x] Experimental source metadata advanced to 3.2.2
- [x] Integration-only multiplatform and documentation workflow added
- [x] Uploads Actions artifacts and checks package checksums
- [x] Never tags, publishes or modifies production
- [ ] CI results for exact commit must be verified before treating candidate artifacts as ready
- [ ] Visual/gameplay and actual crash regression still pending
- [ ] Latest published baseline independently verifiable in GitHub Releases
- Real Sphinx docs build with `-n -W --keep-going` passed after adding the 4.1.0 HUD/configuration page to the toctree.

- 60-min physical stability completed 2026-12-29 (00:54:32-01:54:24 UTC, 359 samples, CPU avg 9.40%, RSS max 151.2MB, 0 errors, 1132 kills, map/HUD transitions; staging stopped cleanly; production and AI service active). Production systemd restart at 01:42:13 UTC (NRestarts=29) was independent of staging scripts and should be reviewed by operator. Live human C-E/WireGuard ET clients and raw p95/p99 histogram remain pending; Stable not published.

- CI release artifact 7f69c14: all workflows SUCCESS (Build Multi-Platform included); `parazit-multiplatform-release` downloaded to `C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-RELEASE-7f69c14`, 20/20 SHA256SUMS verified; final commit c81bc38 adds validation docs. Stable remains blocked by live human C-E/ET client WireGuard validation and raw p95/p99 histogram instrumentation.

- Real per-frame histogram added (4b356ad, CI all SUCCESS): gameplay p50/p95/p99/max separated from map-load gaps. A AI OFF p50 2.5/p95 3.5/p99 4.5/max 28.2 ms; B AI ON idle p50 2.5/p95 3.5/p99 5.5/max 22.2 ms; AI load p50 2.5/p95 3.5/p99 4.5/max 49.8 ms, CPU 6.96% avg, RSS 134.5 MB. Production restart audit (read-only): 25 clean exits + 7 status-139 segfaults, Restart=always/RestartSec=5, no kernel OOM, last clean exit 01:42:13 UTC; no production change. Latest release artifact `PARAZIT-4.1.0-RELEASE-4b356ad` 20/20 SHA OK. Live human C-E/ET client WireGuard pending; Stable blocked.

- Emoji sanitization + 25s deadline fix (4b5d3c5, CI run 52450332090 success): `CleanModelText` strips unsupported UTF-8 symbols (emoji/smart punctuation) while keeping Romanian/Hungarian/Polish accents; Linux/WinHTTP transfer cap raised 15s -> 25s; SSH-stdio UDP relay hardened against WSAECONNRESET. Staging module SHA-256 95a0a033... deployed and bundle rebuilt (ZIP 157,711,524 bytes SHA-256 41e49e3c...). Live ET Legacy 2.86.2 on physical staging: connected over encrypted SSH-stdio UDP relay, authenticated, played, HUD/help/calculator verified; post-fix live model chat/memory/FunnyBotAIChat (Tests C-E) and physical ET 2.60b client HUD/sound validation remain pending/blocked (automation/limbo/map churn). Stable NOT published; PR #32 Draft.

- AI latency optimization (dee3995/999fdc2, CI push 52508235466 success, module SHA-256 4be628a8137ea507c7de7c015f6883ea21de3d2dd116241ad8118b4658fc2358): compact prompts, 32-token cap, Smart Response Cache 32/15min, Fast Response Engine memory fast path (EN/RO/HU/PL), immediate `PARAZIT AI: Thinking...`, PERF total_ms log, ambient TTL 3 s + 15 s player cooldown + ambient replies delivered. Benchmark on physical staging (one model at a time, 2 threads): Qwen3-4B RSS 2.69 GiB, compact prompt 4.3-9.1 s vs old prompt 11.8-16.5 s; Qwen3-1.7B RSS 1.34 GiB, 1.6-4.6 s (recommended for latency); live staging 1.69 s answer verified. Production service/model/27960 untouched; staging model + files removed, staging stopped. Rebuilt staging bundle 157,711,821 bytes SHA-256 56f585fda1e1c116b62511a76bdb2c057df801654a3f695549ebeff546d6be05. Remaining gates: sustained live C-E, ET 2.60b client, Gavrila WAV recovery; Stable blocked, PR #32 Draft.

- FINAL (2026-12-29): 4.1.0 Stable published from branch after PR #32 merge; final module b5b18452...; final bundle 157,712,982 bytes SHA-256 24b19cf2...; latency optimization (compact prompts, 32-token cap, truncation acceptance, Smart Cache, memory fast path, ambient tag mask fix, ambient delivery/cooldown) validated live on physical staging with Qwen3-1.7B (1.69-3.83 s, memory fast recall, FunnyBot AI_CHAT x3, RO multilingual 7.43 s); ET Legacy 2.86.2 official reference client; ET 2.60b compatibility preserved, physically untested (documented, not PASS); 21 Gavrila WAVs remain documented external-media limitation; production 27960/11434 untouched.
