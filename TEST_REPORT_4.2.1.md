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
