# Client-server compatibility and legacy protocol fallback - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Isolated server: final 3.4.0 package/PK3 + x86 modules, ET:Legacy 2.86.2 `etlded.exe`, port 27967, PRZAC/SQLite/Omni-Bot 0.93.
Evidence: `evidence/compat-*`, `evidence/compat-nocap-server.log`, `evidence/compat-nocap-client.log`, `evidence/compat-260-*`, `evidence/compat-modern-*`.

## Capability-less test client (test harness only, not shipped)

To exercise server legacy fallback live, a test-only cgame variant was built from the same 3.4.0 source with only the three capability userinfo defaults changed from `1` to `0` (`ncsproto`, `parazit_tinfo`, `parazit_dropack`). The original 3.4.0 PK3 stayed unmodified for pure checksum validation; ET:Legacy extracts its cgame from the PK3 into the home directory, so the variant DLL was placed locally read-only (`0x6983EE...`); ET logged `FS_CL_ExtractFromPakFile: failed to open cgame_mp_x86.dll`, then loaded the local variant (`Sys_LoadDll ... succeeded`). This is a test harness, not a release artifact.

## ET:Legacy capability-less client

Server userinfo logged `parazit_tinfo\0`, `parazit_dropack\0`, `ncsproto\0` while `cg_xmod_title` remained `PARAZIT-Mod 3.4.0`.

| Test | Result | Evidence |
| --- | --- | --- |
| Connect/auth/load final PK3, UI, cgame | **PASS** | Server `SQLite authenticated ... LegacyNoCapClient`; client log `CL_InitCGame: 6.46 seconds`; screenshot `compat-nocap-connected.png`. |
| Join team / in-game HUD | **PASS** | `/team b` joined Allies; screenshot `compat-nocap-63bots.png` shows in-game HUD and 63 Omni-Bot bots; no errors. |
| 63 Omni-Bot bots + 1 capability-less client | **PASS** | Status `bots=63 humans=1`; 0 bad lines, 0 `length exceeds 1022`, 0 reliable-command overflows. Legacy `tinfo` prefix bounded path active server-side. |
| `/vid_restart` under load | **PASS** | Client `vid_restart` reloaded PNG/cgame: `CL_InitCGame: 5.71 seconds`; local variant reloaded; client stayed connected; screenshot `compat-nocap-vidrestart.png`; 0 bad lines. |
| `map_restart` under load | **PASS** | 63 bots + client preserved; client re-authenticated existing SQLite user ID=1; screenshot `compat-nocap-after-maprestart.png`; 0 bad/overflow. |
| Client `/reconnect` | **PASS** | Client disconnected/reconnected; server authenticated existing user ID=1; capability-less userinfo preserved; 63 bots + 1 human; screenshot `compat-nocap-after-reconnect.png`; 0 bad/overflow. |
| Reliable command overflow protection | **PASS** | 0 `length exceeds 1022` / `reliable command was cycled` across 63-bot legacy test; CTest `parazit_tinfo_rules`, `parazit_ncs_transport` pass. |

## ET:Legacy modern client (capabilities advertised)

- Userinfo contained `parazit_tinfo\1`, `parazit_dropack\1`, `ncsproto\1`; connected/authenticated and joined Allies (`compat-modern-joined.png`, `compat-modern-server.log`). Earlier full modern-client stress, `vid_restart`, map changes and reconnect also PASS (`OMNIBOT_STRESS_TEST.md`, `ETLEGACY_COMPATIBILITY.md`).

## ET 2.60b capability-less client

Same test-only variant cgame + 3.4.0 UI module in isolated `compat2-260-legacy-home`; ET 2.60b `et.exe` port 27970, `com_hunkMegs 256`/`com_zoneMegs 64`.

| Test | Result | Evidence |
| --- | --- | --- |
| Connect/auth/load final PK3/cgame/UI | **PASS** | Server logged `ET260NoCapClient` new SQLite user ID=65, userinfo `parazit_tinfo\0`, `parazit_dropack\0`, `ncsproto\0`; client `CL_InitCGame: 4.47 seconds`; screenshot `compat-260-nocap-connected.png`. |
| Join Allies / Limbo render | **PASS** | `/team b` joined Allied team; restored 3.2.6 Limbo/Command Map rendered; screenshot `compat-260-nocap-joined.png`. |
| 8 Omni-Bot bots + server `map_restart` | **PASS** | 8 bots + 1 human preserved; client re-authenticated existing SQLite user ID=65; 0 bad lines/overflow (`compat-260-nocap-status-after-maprestart.txt`, `compat-260-nocap-server.log`). |
| Spawn to in-game HUD in capability-less ET260 run | **NOT TESTED** | Client stayed in Limbo (no automated class/spawn click in this run). Earlier ET 2.60b 3.4.0-module run spawned Allies with HUD and survived map_restart (`ET260B_COMPATIBILITY.md`, historical). |

## ET 2.60b modern client

- Connected/authenticated with `parazit_tinfo\1`, `parazit_dropack\1`, `ncsproto\1` (`compat-260-modern-server.log`, `compat-260-modern-connected.png`). Earlier spawned/HUD/map_restart PASS remains in `ET260B_COMPATIBILITY.md`.

## Real PARAZIT 3.2.6 Stable cgame/UI client

Loaded the actual 3.2.6 cgame/UI DLLs from installed `parazit-3.2.6.pk3` (read-only local override over the original 3.4.0 PK3 for pure validation). The client connected, authenticated and entered `ClientBegin`, then its own version guard fired:

```
ERROR: ^1PA^3RAZ^4IT^2-Mod ^3Version Mismatch
Client: PARAZIT-Mod 3.2.6
Server: PARAZIT-Mod 3.4.0
```

and the client disconnected ~50 ms after begin. Status: **FAIL (by design)** - 3.2.6 Stable cgame enforces `PARAZIT_title` version equality, so unmodified 3.2.6 clients cannot stay connected to a 3.4.0 server; live capability-less fallback is instead validated with the test harness above. This is a documented version guard, not an unexplained protocol crash. Stock ET 2.60b UI-only also cannot parse 3.4.0/restored menus without the mod UI/cgame package.

## NCS / RPCS / XCS / tinfo2

- Modern clients advertised `ncsproto=1`/`parazit_tinfo=1`/`parazit_dropack=1` and received server state; capability-less clients advertised 0 and server used paced legacy NCS/XCS fallback and bounded legacy `tinfo` prefix; HUD worked and no overflow/errors occurred. Unit tests cover bounded NCS payloads, ACK windows/retries, request ID wrap, XCS validation, and `tinfo2` 64-entry chunking (`parazit_ncs_transport`, `parazit_tinfo_rules`).
- Exact per-command (`ncsblock`/`ncsack`, chunk-by-chunk `tinfo2`) wire instrumentation and packet loss/reorder injection were NOT TESTED live; verified by unit tests + server userinfo paths + absence of overflow/errors.

## Discovered issue fixed

ET:Legacy default reliable-command flood protection (`sv_floodProtect 1`, 800 ms) can silently drop cgame-issued admin/report commands sent while PRZAC module scan commands are active. Fixed in cgame by queueing those commands until the existing 1 s quiet window (`CLIENT_COMMAND_FLOOD_FIX` details in `DATABASE_PRZAC_VALIDATION.md`); rebuilt x64/x86 cgame; live `/reportexport` verified with `sv_floodProtect 1`.
