# PARAZIT-Mod 4.2.1 — development validation

Not a release. The released version metadata remains unchanged.

## Results
- GCC C++17 syntax-only checks on eight affected game/client translation units: PASS.
- `python3 tests/parazit_421_campaign_test.py`: PASS, production helper code with simulated filesystem/cvars; ten map slots, missing BSP, invalid path, interrupted checkpoint write, one-shot restoration.
- `parazit_420_rules_test.cpp` compiled and executed: PASS.
- Full platform builds, exact candidate CI, actual ET:Legacy server/client gameplay, PRZAC network timing, AI load and latency measurements: NOT TESTED.
- No claim that the historical BeginIntermission SIGSEGV root cause is fixed. Guards and phase logging are preventative/diagnostic changes.

## Checkpoint configuration
The game records the current campaign/map one second after map creation. Two alternating
state files in the server home path allow recovery from a partial file write. Resume is
deliberate: add `set g_parazitCampaignResume "1"` to the server startup configuration
before its initial campaign launch (after defining rotation variables). It is consumed
once and is not a persistent gameplay toggle. Do not execute this startup configuration
on ordinary map changes. Removing the line disables restoration. A missing/stale record
falls back to the configured startup. Only normal `vstr name` nextcampaign syntax is
supported, not arbitrary scripts. The snapshot restores the current map, not the
whole match, scores or positions. Invalid configuration stops automatic transitions
rather than endlessly restarting; an administrator must correct the rotation.

## Remaining work
- Validate all actual rotation entries on staging and real client state.
- Measure network and CPU/SQLite impact under load, and investigate remaining hitches.
- PRZAC retries retain normal client heartbeat delivery; no active server re-request or
  confirmed-cheat policy change. Check late/no-response behavior with real clients.
- Existing multilingual AI content is retained; no new phrase bank or guarantees
  of LLM language fidelity. Test repeat rate, memory persistence and response latency.
- No new baseball bat or dual weapons. Preserve player shove/kick and stock loadouts.

## Optional levelshots package
- Cgame debriefing syntax check: PASS.
- Preview selection and archive validator tests with synthetic images: PASS.
- OpenCode archive received: 112 readable 512x512 JPEGs, 9,546,702 bytes.
  It covered 98/100 campaign maps; the two missing previews were identified
  as decoder_beta4 and mitchelldown. Their additional art is original
  illustrative imagery, not actual screenshots.
- To validate the assembled package, run `python3 build-tools/validate_levelshots.py PATH_TO_PK3 --campaign-pk3 PATH_TO_CAMPAIGN_PK3` (Pillow required). Keep the package separate from the core PK3 pending checks of asset rights and compatibility.
- The vote and campaign-debriefing previews prefer normal JPEG/levelshot names,
  then legacy command-map thumbnails. Actual limbo command map and automap
  shaders are untouched. Visual confirmation in ET:Legacy remains NOT TESTED.

- Completed archive: 114 JPEGs, 100/100 distinct campaign maps, CRC and
  payload hashes PASS. Original 112 JPEGs byte-identical with upload.

## Mission briefing (map and campaign loading)

- GCC C++ syntax validation of cg_loadpanel.cpp, cg_main.cpp and
  ui_loadpanel.cpp: PASS.
- `python3 tests/parazit_421_briefing_test.py`: PASS (layout at 4:3, 16:9
  and ultrawide; progress clamping; campaign bounds; safe map paths; texture
  integrity and source integration).
- `python3 tests/parazit_421_levelshots_test.py`: PASS.
- Initial connection/download retains actual engine messages. In cgame, single
  maps and campaign transitions share the dossier, and campaign progress is
  displayed only when the current map matches a valid campaign entry.
- Map descriptions and objective location names require available arena/server
  data; missing metadata falls back to a truthful generic briefing. Illustrative
  art is distinguished from actual command-map resources.
- Class icons are informative, not selectable before the client enters Limbo.
- In-game screenshots, real loading time, actual campaign transitions and
  complete multiplatform build are NOT TESTED for this exact revision.

### Dossier redesign follow-up

- New distressed dossier background and five class-card illustrations replace
  the flat panels. UI and cgame draw exclusively through the new render path,
  with neutral fallback if artwork is missing. Legacy loading controls, MOTD,
  filter icons and cursor are not drawn; download and connection status remain
  inside the new paper panel.
- Footer is enlarged and reads the compiled `PARAZIT_title` macro; it never
  hard-codes an unreleased version.
- GCC syntax checks (cgame and UI), layout/asset/overlay regression tests and
  levelshot validator tests: PASS. A local rendering preview uses sample runtime
  data and approximate fonts; this is not a screenshot of ET:Legacy.
- Full build and live visual confirmation remain NOT TESTED.

## Campaign parser, intermission and load follow-up

- Production campaign helper regression test: PASS, including oversized
  lists, field ordering, duplicate campaign identifiers, unsafe map names,
  malformed mapTC/EOF, stale and ambiguous slots, missing BSPs and checkpoint
  recovery. The supplied campaign PK3 and rotation cfg contain 10 campaigns
  of 10 unique maps, all 10 next-campaign links form a cycle, and PK3 CRC
  checks pass. Only 3 of the 100 BSPs exist in the supplied local archives;
  installed custom-map BSPs on the public server were not checked.
- GCC syntax checks (g_utils, g_main, g_svcmds, Cvar, g_cmds, g_parazit,
  parazit_database): PASS. Integer CVAR updates no longer allocate a stream.
  Historical BeginIntermission/Cvar::set traces are not a reproduced root cause.
- Tactical rules regression test: PASS, including 500 ms position refresh,
  immediate membership-change eligibility and clock rollback.
  Markers are evaluated on the existing 250 ms server cycle; position-only
  updates may therefore be less frequent. Actual traffic and visual latency
  were not measured live.
- AI 4.1.1 rules, configuration release/knowledge-source checks, briefing
  and levelshot regression tests: PASS in the local test workspace.
  A direct SQLite in-memory harness of the production memory write/prune
  methods passed hourly throttling, retention changes, backward clock and
  failed-prune retry. No schema or CVAR additions.
- Real ET:Legacy sessions, Windows/x86 builds, full live map rotation,
  production load, and observed crash recurrence remain NOT TESTED for
  this change. GitHub CI must report against the new commit separately.
  No 100-restart stress test was performed.

## Mission briefing text and modern preview follow-up

- The maintainer's updated campaign archive contains 116 arena files and
  ten groups of ten maps. The 116 per-map scenario summaries are newly
  written English text derived from the supplied descriptions and public
  factual map metadata, not copies of third-party objective files.
- 115 maps have short mission goal summaries. Cherbourg's supplied arena
  and available public description do not specify exact objectives; for
  that map (and unlisted maps) the existing local .objdata is read before
  graphics registration, and unavailable information is labeled rather than
  fabricated. The full objective panel in Limbo is unchanged. LMS has its
  own briefing and does not display objective-mode targets.
- Display-only cleanup normalizes caret colour controls, stars, escaped
  newlines, control characters and repeated whitespace before line wrapping.
  The original PK3, mapping scripts, credits and gameplay are unchanged.
- Reference facts for incomplete map descriptions (paraphrased):
  https://etclan.de/map.php?m=mlb_daybreak
  https://etclan.de/map.php?m=mlb_egypt
  https://etclan.de/map.php?m=mlb_hotchkiss
  https://www.etclan.de/map.php?m=flame-guards
  https://www.etclan.de/map.php?m=lostchildren
  https://etclan.de/map.php?m=tram_et
  https://www.etclan.de/map.php?m=uje_01
  https://www.et.splatterladder.eu/?idx=17123&mod=mapinfo
  https://www.etclan.de/map.php?m=1944_huertgen_final2
  https://etclan.de/map.php?m=alps_trail
  https://splatterladder.eu/?idx=8942&mod=mapinfo
  https://www.etclan.de/map.php?m=river_port
  https://www.etclan.de/map.php?m=dingenskirchen_b2
  https://www.moddb.com/addons/blackmoon-raid-b1
  https://etclan.de/map.php?m=western
  https://www.et.splatterladder.eu/?idx=3034&mod=mapinfo
  https://fearless-assassins.com/files/file/1650-canyon-depths-final-canyon_depths_finalpk3-and-waypoints/
- Repackaged the original 114 validated JPEGs in
  `z.prz.levelshots.4x-briefing.pk3` under the dedicated lowercase
  `gfx/parazit/levelshots/` path. Campaign coverage: 100/100, all 114
  JPEGs 512x512 and SHA-256 payloads unchanged; CRC PASS. Two extra arenas
  (facility31_b1, praetoria_m2) outside the supplied 114-art set still use
  legacy fallback. The original OpenCode archive is unmodified.
- Cgame/UI/debriefing GCC syntax checks PASS; briefing and levelshot
  regression suites PASS, including lowercase lookup before legacy shaders.
  Real ET:Legacy renderer choice, local custom map objective text and
  screenshots remain NOT TESTED; verify on the new Windows build.
- The dossier footer still reports the actual compiled version; the
  development branch currently compiles as 4.2.0 until the version metadata
  is explicitly bumped for the 4.2.1 candidate.


## Current 4.2.1 development candidate

- Both remaining arena previews (Facility31 and Praetoria Mission Two) are
  original thematic illustrations based on the provided arena metadata.
  Previous 114 JPEG payloads are preserved. No authentic screenshot claim.
- The dossier art includes WW2 details and PARAZIT Clan tags. Unknown maps use
  their original JPEG/TGA/shader before the neutral fallback illustration.
- Version metadata now identifies 4.2.1 development; no Stable release.
- The public profile has 616 unique active settings, no comments, grouped by
  earliest observed release family. The five changed values are conversation
  chance 15 -> 14, conversation delay 2500 -> 2750 ms, global message interval
  5000 -> 5500 ms, legacy obscene chance 50 -> 100, legacy profanity mode
  0 -> 2. Level 4, scope 127 and chance 100 remain configured. The global
  cooldown allows approximately 9.1% fewer maximum messages; natural event
  rates vary. Existing opt-outs remain.
- Configuration, campaign, briefing, levelshot and Funny Bot documentation
  unit regression checks pass. Runtime visuals and full client/server
  sessions are NOT TESTED in this environment.

## CI regeneration correction (following commit 47e9f39)

- GitHub Actions Windows MSVC and Linux quick-build logs identified a stale
  AI knowledge include after the 4.2.1 version and public-profile changes.
  The include has been regenerated; its source consistency test passes.
- Documentation CI identified disagreement between the old section formatter
  and the new version-ordered public profile. The rebuild now delegates to the
  primary server generator; the profile and package copy remain unchanged.
  Regenerated the CVAR audit, compiled defaults and root references.
- Added a regression test for identical profiles from both generators and
  linked the new version-order reference into the Sphinx navigation.
- Local configuration, knowledge, generated-media and documentation
  preflight regression checks pass. The full Sphinx HTML build remains
  pending GitHub Actions (Sphinx is not installed in the local environment).


## Xmod-inspired stability checkpoint

- Linux x86_64 release make build of game, cgame, UI and dependencies: PASS
  after correcting incremental PCH dependencies.
- Standalone C++17 `parazit_xmod_stability_test` (signed XP boundaries, old
  snapshot fallback, warmup boundaries, exact private commands, download FPS
  policy and recovery values): PASS. Registered with CTest.
- Configuration generation and seven configuration regression tests: PASS.
- New server FPS cap default 500, client boost default 1 (up to 250 FPS).
  These are optional bounds, not a guarantee of higher transfer speed.
- Actual HTTP redirects, old/new mixed client snapshot compatibility, warning
  audio recipient and recovery, map/score packet rates, memory measurements,
  Windows/Android/macOS builds and live ET:Legacy are NOT TESTED.
- Full HUD editor, additional renderer optimization and Windows runtime
  protection are not part of this checkpoint. No Server & Clan Rules
  changes; no release or production deployment.


## Follow-up: editor and runtime guards

- Optional seven-category HUD message editor with temporary drafts, schematic
  preview and per-category Apply/Reset. Existing server policy and default
  layouts preserved. No new bind required.
- Client callback bounds/lifecycle guards, weapon frame timeline catch-up and
  constant-time weather wrapping. These are preventative changes; they do not
  prove a particular Windows engine DLL-unload crash fixed.
- Linux x86_64 game/cgame/UI release build and extended C++ regression test:
  PASS. Configuration, Funny Bot documentation, media, debriefing, profile,
  stability, Omni-Bot and hotpath suites: PASS locally.
- Prior CI failure identified as stale generated references (not a Windows
  compilation error); regenerated all configuration and AI references.
- Actual UI appearance, menu interaction, gameplay frame synchronization and
  platform-specific runtime validation remain NOT TESTED. Exact revision CI
  must be verified before stable publication.


## Follow-up: country flag and connection address robustness

- Local Linux x86_64 release game module rebuild: PASS.
- Standalone country lookup regression suite under undefined behavior sanitizer:
  PASS (IPv4, mapped IPv6, malformed addresses, private addresses, bounded trie,
  corrupt pointers and cycles).
- Connection announcement regression suite, seven configuration tests,
  AI knowledge check and licensing check: PASS locally.
- Native IPv6 country lookup is unsupported by the legacy IPv4 database;
  IPv6 addresses are preserved for identity checks and remain masked in
  announcements. No external address lookup was added.
- Actual GeoIP database, live ET:Legacy and exact-revision multiplatform CI:
  NOT TESTED at this checkpoint. Existing source provenance release blocker
  remains in effect.

## Follow-up: server callbacks, greetings and animation initialization

- Local Linux x86_64 release builds of qagame and cgame: PASS.
  Previous array-index, greeting `strncat`, and animation pointer-sized
  initialization compiler warnings no longer appear in the rebuilt files.
- Runtime safety regression test: PASS with AddressSanitizer and Undefined
  Behavior Sanitizer (local LeakSanitizer unavailable under process tracing;
  leak detection disabled for this local run). Registered with CTest and CI.
- Funny Bot rules, Funny Bot regression (6), hotpath regression (5),
  configuration regression (7), licensing check: PASS locally.
- Guard invalid client slots before engine callbacks, including binary
  message lengths before narrowing. Bound greeting expansion to the engine
  message budget; preserve ET colors and replace embedded quotes/control bytes.
- Initialize both animation condition words and all parsed command fields,
  regardless of pointer width. The original Wolf ET notice is restored in
  the inherited animation parser.
- Remaining compiler warnings, exact-candidate multiplatform CI, actual
  animation/greeting display, runtime compatibility, and live stability
  remain unverified. No source provenance clearance or public release.

## Follow-up: Omni-Bot bridge, performance, dependency and archive audit

- Local Linux x86_64 build (qagame, cgame, UI): PASS; previous Omni-Bot
  non-trivial object memset warnings no longer appear in the rebuilt files.
- Actual bridge loader linked with synthetic ABI fixtures: PASS under ASan/UBSan
  (local leak detection disabled due to process tracing). Invalid/missing
  exports rejected; 20 valid mock load/unload cycles; 1,000 repeated goal
  string updates, full table, empty strings, invalid keys/types/indices.
  These fixtures are **not** the real Omni-Bot runtime.
- Omni-Bot (6), hotpath (5), licensing (4) regression tests: PASS.
  Pending entity notification scan is skipped when the count is zero;
  no measured live FPS, memory or network improvement is claimed.
- Linux x64 local development package: PASS, three modules, PK3,
  blank private config and 30 loose Antirush map presets.
  ZIP CRC and embedded SHA256 manifest verified; SQLite notice present.
  Dirty local build explicitly marked non-release, not exact source evidence.
- Omni-Bot upstream license placeholder does not establish interface redistribution
  permission. Historical source provenance release gate correctly refuses
  clearance. Lua, JsonCpp and SQLite bundled notices reviewed.
- Real Windows/ET:Legacy/Omni-Bot 0.93, 12 bots, two map changes, 15-minute
  stability run, live CPU/RSS and exact-candidate CI/official archives remain
  NOT TESTED. Do not tag, merge, publish or deploy before gates are cleared.

## Follow-up: Windows build, 12-bot Omni-Bot stability and license-gate portability

- Windows x86 (MSVC 18, CMake 4.3.1) release build of `qagame`, `cgame` and `ui`
  after the last three hardening commits (0f28a21..1e6b6de): PASS. The three
  module DLLs were rebuilt from the exact HEAD and deployed to the isolated
  `fs_game parazit`. Windows x64 and every other platform are covered by the
  green Multi-Platform CI at the same HEAD.
- GitHub Actions at the exact HEAD (`1e6b6de`): Licensing, Quick Linux, Quick
  Mixed, Build Documentation and Build Multi-Platform all PASS.
- Isolated 12-bot Omni-Bot 0.93 stability run on a real ET:Legacy 2.86.2
  dedicated server plus a real client (loopback, `fs_game parazit`): 16 min
  26 s, 35 samples at 30 s, map changes `radar -> oasis -> goldrush`, plus a
  `map_restart` and a full server stop/restart. `omnibot_playing` remained 12
  at every sample; server and client stayed alive; `gamename=PARAZIT-Mod` and
  `mod_version=4.2.1`. The games log recorded 33 revive, 41 construct, 1
  repair, 9 plant, 4 dynamite, 29 objective and 19 capture bot events. SQLite
  `quick_check=ok` (schema v3, 24 tables, 13 users) was preserved across the
  restart; no crash or fatal error appeared in the server console. One benign
  startup line reports the Omni-Bot default Linux probe path failing before the
  Windows loader succeeds; bots load and play normally. Direct
  `omnibot_addbot`/`omnibot_removebot` RCON commands returned no explicit
  confirmation, so the 12-bot population is verified via the mod auto-target
  `g_parazitBotTarget 12` rather than those ad-hoc commands. Live CPU/RSS
  sampling was not captured in this run and no performance-modifying change was
  made (behavior preserved); optimisation claims remain unverified.
- License gate: the mechanical check now normalises CRLF before computing the
  `ET-COPYING.txt` blob hash, so it passes on a Windows checkout with
  `core.autocrlf` enabled; `--release` still correctly blocks on unresolved
  Omni-Bot provenance.
- Omni-Bot provenance: recorded verifiable evidence — upstream `License.txt`
  re-confirmed heading-only, the collaborator redistribution statement in
  issue #33, and the ET:Legacy GPLv3 interface lineage. Release provenance
  stays REVIEW REQUIRED, not CLEARED.
- Configuration generators (`--check`) PASS (no duplicate or nonexistent CVARs),
  and the approved Funny Bot settings are present in `parazit.cfg` (conversation
  chance 14, delay 2750 ms, global interval 5500 ms, profanity chance 100 /
  mode 2 / level 4 / scope 127, multilingual, memory, colored names).

## Follow-up: Goldrush/GALS campaign restart, warnings audit and memory sample

- Windows x86 (MSVC) clean rebuild of `qagame`, `cgame` and `ui` at the current
  HEAD: PASS with zero `warning C`/`warning LNK` lines. Windows x64 and all
  other platforms remain covered by the Multi-Platform CI at the exact HEAD.
- Campaign I (`cmpgn_prz1`) restart mechanism reproduced on an isolated
  loopback server with only the `goldrush-gals` BSP installed (extracted from
  a third-party map PK3 for local validation only; not distributed): the
  campaign started on `goldrush-gals` (slot 0, gametype 4), logged all nine
  remaining slots as missing/invalid, and after a forced win completed at
  intermission and restarted `goldrush-gals` instead of advancing. Root
  cause: stock ET campaign looping in `ExitLevel` — with `nextcampaign`
  empty, a finished campaign restarts at its first playable map. With nine
  BSPs missing this degenerates to replaying Goldrush/GALS forever; the
  production fix is installing all campaign BSPs and defining the prz1-prz10
  `nextcampaign` chain (documented in SERVER_SETUP). The wrap is now logged
  explicitly (`completed; no nextcampaign defined; restarting campaign at
  goldrush-gals`) instead of silently; vote-forced transitions already
  required `nextcampaign`. Semantics are otherwise unchanged, and the local
  A->B campaign cycle plus checkpoint resume retest PASS with the new binary.
- Server resource sample during the GALS retest (idle dedicated server, no
  clients): peak working set 100,126,720 bytes, rising only to 100,372,480
  bytes after the campaign map reload; CPU time advanced 1.08 s -> 1.14 s over
  31 s idle and spiked to 1.78 s during the reload. No memory growth was
  observed in this short idle run; loaded 12-bot CPU/RSS and network profiling
  remain NOT MEASURED for 4.2.1 (see KNOWN_ISSUES).
- Omni-Bot interface provenance follow-up: blob comparison of the 12 files in
  `src/omnibot/common/` against ET:Legacy master `3df26b9`
  (`vendor/Omnibot/Common/`) shows no identical file (line ratios 0.37-0.83,
  all local files shorter), so the ET:Legacy GPLv3 vendor copy does not cover
  these exact imports. Release provenance remains REVIEW REQUIRED, not
  CLEARED; the runtime stays a separate external dependency.
- Local Python suites that require a POSIX toolchain/g++ are NOT RUN on this
  Windows host (they pass in Linux CI); configuration, licensing, Funny Bot
  docs, hotpath, Omni-Bot stability and stability-audit suites PASS locally.

## Follow-up: campaign inventory, RSS and bot rotation

- Native Linux x64 game/cgame/UI build and local Linux-only staging ZIP: PASS.
  This is a development package, not a release or exact-source distribution.
- C++ AI420 rotation rules (including exhausted history and repeated selection),
  process diagnostics, and campaign/checkpoint engine stub tests: PASS.
- Offline campaign inventory fixtures cover missing files, case mismatch,
  malformed entries and positive inventory: PASS. The supplied campaign PK3
  has ten campaigns of ten slots; only 3 of 100 exact BSP names were present
  in that archive plus the supplied stock pak0. The remaining 97 require the
  actual installed map packages. This is not a scan of the public/test server.
- Existing profile values and all 616 CVARs are unchanged. Static config,
  briefing, levelshot, funny-bot, Omni-Bot, hotpath and license suites pass
  locally. Mock Omni-Bot bridge is tested with ASAN/UBSAN (leak detection
  disabled because the traced execution environment cannot run LeakSanitizer).
- Updated bot selection is bounded and retains the selected language and
  profanity level. When all candidates are recent, the least-recent candidate
  is used; this does not guarantee no repetition forever or live response
  latency. Peak RSS is instrumentation, not evidence that memory leaks are fixed.
- Live ET:Legacy and final exact-candidate platform matrix not yet verified.
  Distribution provenance is still REVIEW REQUIRED; no release was published.

## Follow-up: localized Funny Bot emphasis and console-safe diagnostics

- Localized the extended AI 4.2.0 level-opener emphasis. Previously a bot on a
  non-English locale still received an English `seriously.`/`again!` after its
  selected profanity; the opener now uses the matching Romanian/Hungarian/
  Polish/German/French/Italian/Spanish suffix. The pure-rules regression test in
  `tests/parazit_420_rules_test.cpp` asserts that no English adverb is injected
  for any non-English locale and checks the Romanian suffixes directly.
- Split the long Funny Bot status, AI status and `parazit_perf` report lines
  into individual console-safe lines. The ET engine truncates a single oversized
  `G_Printf`, which made the RCON `parazit_perf`/Funny Bot diagnostic output
  silently incomplete; each report line is now emitted separately and the
  stability-audit test guards the split format.
- Validation on Windows MSVC x64: clean increment of `qagame`/`cgame`/`ui`
  (the AI content header change rebuilt the game module) with no genuine
  `warning C`/`error` lines; CTest 45/45 PASS including `parazit_420_rules`;
  `tests/stability_audit_test.py` reports 35 stability/performance source
  guards. Windows x86 and other platforms remain covered by the exact-candidate
  Multi-Platform CI once pushed. No live ET:Legacy rerun was performed for these
  diagnostic/localization-only edits; distribution provenance stays
  REVIEW REQUIRED and no release is authorized.

## Follow-up: original Romanian EXTREME Funny Bot AI (applied complete RO-natural patch)

- Applied the supplied `PARAZIT-4.2.1-RO-Natural-Complete.patch` (from
  `PARAZIT-4.2.1-RO-Natural-Fix.zip`) on top of the localized-emphasis commit,
  merging the three hunks that touched already-edited code (`CHANGELOG.md`,
  `LevelOpener`, and the `parazit_420_rules_test.cpp` insertion point) manually
  while preserving the prior localization work. The separate
  `Romanian-Profanity-Fix.patch` was intentionally not applied — the Complete
  variant already contains it and the base was still unpatched.
- Romanian HEAVY/EXTREME now uses explicit full-word interjections on both
  dialogue lines, plain punctuation in the level opener, and never selects the
  light swear bank (`la naiba`, `fir-ar`) or injects English filler. EXTREME
  rotates 240 original contextual event replies (12 per event, 20 events) via
  `RomanianExtremeReply` and 50 matched two-speaker conversations (100 lines)
  via `RomanianExtremeConversation`; a shared strong-interjection bank
  (`RomanianStrongInterjection`) backs the 4.1.1 profanity decorator.
- The strong dictionary was expanded to 80 diacritic-free ASCII interjections
  (dick-, mother-directed, blasphemous, scatological, funeral and body curses) so the ET
  font renders every entry. Short contractions such as `ma-sa`/`ma-sii` were
  expanded to their full-word forms `mama lui`/`mamei lui`;
  `HasRomanianStrongProfanity` uses only unambiguous roots so clean text such as
  `curata` is never mis-detected as strong profanity. All eight languages were
  re-scanned for diacritics and abbreviated tokens: none remain (the only
  `plm`/`fmm`/`dpm`/`nush` hits are the `ContainsAbbreviatedOrCensored` check
  list itself).
- The legacy mild tier remains available (`SwearWord(RO, mild)` still yields
  `naiba`), and all other languages/catalog levels are unchanged.
- Validation: Windows MSVC x64 `parazit_420_rules_test` PASS (asserts 240
  distinct event lines, 100 distinct dialogue lines, 80 distinct openers, chat
  safety, and absence of weak/English tokens in HEAVY/EXTREME);
  `parazit_ai_411_test` PASS (Romanian STRONG decorator never falls back to a
  weak interjection); full CTest 45/45 on x64 and x86; `parazit_funny_docs_test`
  4/4, `regression` 6/6, `configuration_release_test` 7/7 PASS; license and
  configuration generators PASS. Power reference: `g_parazitAIProfanityLevel 4`,
  `g_parazitAIFullWords 1`, `g_parazitAIAntiRepeat 1`,
  `g_parazitFunnyBotLanguage 5` (multilingual), conversation chance 14 / delay
  2750 ms / global interval 5500 ms, profanity mode 2 / scope 127 / chance 100.
- Distribution provenance remains REVIEW REQUIRED; exact-candidate
  Multi-Platform CI and a real ET:Legacy Romanian EXTREME chat session are
  pending. No release is authorized.

## Follow-up: offline Linux validation and source lineage (2027-01-02)

- Compared the active PR #38 head `4f1b59d9010191359252e5df05c5fd9dd4171f7e` with the local development snapshot. The AI header, AI rules test and console diagnostics were synchronized from the pinned remote files; other inspected campaign, configuration, briefing, profanity and Omni-Bot files matched by blob SHA. This is a local development snapshot, not a fully materialized clean exact-head checkout.
- Linux x64 build (qagame, cgame, UI) PASS; standalone C++ 4.2.0 and 4.1.1 AI rules PASS. Existing compiler warnings were not represented as a clean warning-free build.
- Python unittest discovery: 122 tests PASS, including separately counted Linux bridge/sanitizer and service/SQLite fixtures. The 20 synthetic Omni-Bot load/unload cycles PASS with ASan/UBSan; LeakSanitizer cannot operate under the traced environment (explicitly disabled locally only; CI retains its normal sanitizer behavior).
- Converted the bridge and service fixtures from import-time execution to proper unittest cases; only genuinely Linux-specific cases are marked unsupported on other platforms. Asset validation uses the executing Python interpreter. Pillow was installed in this Linux environment.
- CVAR audit PASS: 649 static registrations = 575 public + 55 non-public/state/cheat + 19 separately configured host/private; 617 active public profile settings = 575 registered + 42 additional native/profile settings. No missing, duplicate or unknown settings. No public CVAR values changed.
- Local development PK3 (17,115,928 bytes, 393 unique entries) built using the Linux client modules; ZIP CRC and media verification PASS. This is not an official release or Corresponding Source archive.
- Optional briefing levelshots archive: 116 distinct 512x512 JPEGs, 100/100 campaign artwork entries PASS.
- Offline BSP inventory: 3/100 exact campaign BSP entries in supplied campaign archive plus stock pak0. Remaining 97 maps are not available in this workspace; the real server map inventory must be checked during the deferred live validation.
- Exact Xmod lineage: 14/17 Omni-Bot interface files match; 3 adapted. Upstream license clarification was attempted but the integration returned HTTP 403; nothing posted. The source provenance release gate remains REVIEW REQUIRED, not CLEARED.
- Previous exact-head GitHub Actions licensing, documentation, Quick Linux and Quick Mixed PASS; Multi-Platform was in progress when checked. Any new commit requires its own CI evidence.
- No live test was run here, no tag or release published, and no public server touched. The final package preflight remains gated by licensing and exact-source CI.

## 2027-01-02 exact-head live validation (b24010d)

Exact candidate HEAD: `b24010d32c945a52c8dde07c4743ab147b79ccac` on
`parazit-4.2.1-stability-development` (PR #38). The directive checkpoint
`7588991` is an ancestor of this head.

- Build: Windows x86 PASS, Windows x64 PASS (game/cgame/ui); ctest x86 45/45 PASS.
- CI (this exact head): Build Multi-Platform PASS, Quick Build Linux 64 PASS,
  Quick Build Mixed PASS, Build Documentation PASS, Licensing/Mod Identity PASS.
- Config/CVAR: 649 server cvars, 546 client registrations, 1965 history records,
  no drift (generators `--check`).
- Levelshots: 116 distinct JPEGs (`media/levelshots`, 100/100 campaign maps).
  Directive text said "114"; the assembled approved package contains 116.
- Baseball Bat / Dual Weapons: 0 source references (removed).
- Live 16-min isolated stability (12 Omni-Bots 6/6, real client `[PRZ]Tester`):
  radar -> goldrush-gals -> oasis with NO restart-loop, map_restart + clean
  server restart, bots persist (omnibot_playing=12). Server RSS ~104-110 MB,
  CPU 3-7%, 20 FPS, frame_over_budget 0, no crash / no SIGSEGV / no
  Connection Interrupted. Result: `build/runtime-421/evidence/final-421-stability-result.json`.
- Loading screen (WW2 Mission Briefing dossier): rendered at 1280x720 and
  1920x1080 for individual-map and campaign cases; paper-background detector
  0.47-0.56, frames captured under `build/runtime-421/burst/`.
- Feature probe: Kick PASS (2 server events), Funny Bot/AI active (168 lines),
  PRZAC loaded (1 CVAR rule, 87 forced, 31 cheat, 21 signatures, 306 hashes),
  no false positives. Shove NOT VERIFIED (bots out of melee range). Tactical
  icons NOT VERIFIED (single real client; recipient filtering needs a
  second client).
- XP retention: `xp_total=20.0` preserved across a clean server restart,
  SQLite `quick_check=ok`, decoded XP `crc_ok=true`.

Remaining before Stable: tactical-icon recipient filtering (visual,
multi-client), in-range shove confirmation, full campaign map inventory on a
staging host with all BSPs (locally only goldrush-gals + stock maps present),
and the Omni-Bot source-provenance license clearance. Release gate stays blocked.

## Campaign inventory (2027-01-02, local server)

`listcampaigns` reports 15 campaigns: 10 production `cmpgn_prz1..10` plus 3 local
test (`cmpgn_local_a/b/c`) plus 2 regional (`cmpgn_centraleurope`,
`cmpgn_northafrica`). `parazit_campaigncheck` parses every campaign and reports
per-slot BSP validity cleanly. Locally only `goldrush-gals` + stock maps have
BSPs, so playable counts (e.g. cmpgn_prz1 `playable=1/10`) reflect the local
map inventory, not production. Full 100-map availability requires the
staging/production map set (present on the public rotation, not on this host).
`goldrush-gals` restart-loop NOT reproduced: it occupies slot 0 and transitions
deterministically (observed in the stability run radar -> goldrush-gals -> oasis).

## Tactical icons — two-client probe (2027-01-02)

Live log on the isolated server (12 bots + real client) confirms the 28-icon
voice-macro mapping: `Medic -> icon=0` (90 events) and `HoldFire -> icon=10`
(42 events). Recipient gating is implemented in
`src/game/parazit_420_server.inc` (`Eligible420` -> `p420::recipientAllowed`,
role/team/wall/visibility), the same pure rule covered by
`parazit_tactical_icon_rules_test` (PASS). No `tactical marker` grant was
logged during the probe because no eligible Medic viewer was present in
visible range (bots spawn with random classes and the human client's forced
class did not land cleanly), which is consistent with the medic-only gate.
Positive visual confirmation (medic sees the icon, non-medic does not) remains
NOT VERIFIED: it needs two human clients holding Medic and non-Medic classes in
the same visible area; a single-machine drive of this setup was inconclusive.

## AI / Funny Bot live verification (2027-01-02)

On the isolated 12-bot server, `parazit_ai_status` and `parazit_funnybot_status`
report live state, and the game log records real event-driven output:

- AIHuman version 4.1.1, 20/20 features enabled, per-slot profiles with
  evolution/adaptation/personality metrics (aggression/sociability/caution/
  loyalty/humor/focus) plus per-slot kills/deaths/revives.
- FunnyBot: 2400 messages, 2000 obscene, 400 conversations, 4 languages,
  profanity EXTREME with full words; live events include kills=16 deaths=17
  revives=5 headshots streaks revenge serial-victims first-blood landmine,
  FakeDeath gestures, playdead state-cycle, bot-to-bot conversations and
  name assignment with ET color codes preserved (e.g. `^2Crispy^4Cabbage`).
- Multilingual: each message is single-language (RO/PL/DE/EN); welcome detects
  the player language (`LANG=EN` for the tester) and remembers returning
  players (`AI420_WELCOME SENT ... NEW=0 MEMORY=1 RIVAL=0`) with reconnect
  cooldown anti-spam (`REASON=reconnect_cooldown`).

Remaining: shove in melee range (bots out of range in probe), tactical-icon
positive visual (two clean human classes), full 100-map campaign walk on a host
with the complete map set.

## Clean-mod isolation run (2027-01-02, without z_parazit_media and external packs)

Ran the isolated server with only `parazit-4.2.1.pk3` + stock base (external
`z_parazit_media`, `z_prz_2027_sound`, campaign, levelshots and map packs moved
out). Result:

- Server boots with correct branding `v4.2.1`, 12 Omni-Bots, Funny Bot names/
  events/messages all active.
- Tactical icons are fully self-contained: the mod pk3 ships
  `gfx/parazit/tactical/*.tga` (28 icons) + `scripts/parazit_tactical_icons.shader`;
  the voice->icon mapping still fires and no icon asset is reported missing.
  `z_parazit_media` contains zero tactical icon entries (only two
  `maps/tactical_*_loc_override.dat` location files for a map literally named
  "tactical"), so there is no icon overlap.
- Missing without the external packs (correctly layered): custom sounds
  (`[PARAZIT-FUNNY] SOUNDS_PREPARED COUNT=0 ASSETS=0`), map levelshots (loading
  screen falls back to unknownmap), campaign definitions, custom map BSPs and
  extra weapon/landmine media.
- Pre-existing environment limits (not media-related): `GeoIP.dat not found`
  and ETLegacy pre-rendered fonts missing from the stripped runtime base.
