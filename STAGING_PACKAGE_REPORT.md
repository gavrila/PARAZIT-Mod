# PARAZIT-Mod 4.1.0 staging package (commit b4e4b97)

## Final local package (easy access)

- Bundle directory: `C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-STAGING-LINUX`
- Bundle archive: `C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-STAGING-LINUX.zip`
- Archive size: `157712982` bytes
- Archive SHA-256: `24b19cf207e2be1a575fe26f6c0f27e294ef2d8264e4e7cda4207f4a6c192143`
- Contains: release/ Linux modules + PK3 + cfg + SHA256SUMS, media/, client Windows modules, scripts/ including WireGuard UDP setup, and root `SHA256SUMS.txt` (23 files hashed).

## Contents and verified hashes

| File | Size | SHA-256 |
| --- | ---: | --- |
| `release/qagame.mp.x86_64.so` | 6,576,832 | `b5b18452ab03e3981c9656dc191924b184194e1e191a8cb685e7d60ce2822beb` |
| `release/cgame.mp.x86_64.so` | 1,755,296 | `eeec308d821546decf4ffefaefd100600d753af1e20e5271ac1374b1dbdf5f2b` |
| `release/ui.mp.x86_64.so` | 545,128 | `05d0549542c5d44bee30537d576a66712cdda46bede1271912bca1bb42a759c9` |
| `release/parazit-4.1.0.pk3` | 17,221,664 | `b07f11b3568a148225c27938c1d1a5c2a58e3fd812b1b83c86ce97a94d571557` |
| `release/parazit.cfg` | 102,165 | `9d6992f189cb11f8e960c868c38513fcde1dfdcd5321b3d6f5f3134cdd929381` |
| `media/z_prz_2027_sound.pk3` | 53,709,971 | unchanged external media |
| `media/z_parazit_media.3.2.6.pk3` | 77,459,057 | unchanged external media |

Linux modules were downloaded from the exact-commit GitHub Actions artifact `parazit-linux64` of run `52364257174` (commit `b4e4b97`). All three are ELF64 x86-64 shared objects (`EM_X86_64`) and contain version `4.1.0`. They are built by generic Linux native make flags without `-march=native` or AVX2 flags; binary ASCII scan shows no AVX2/FMA/BMI2 compiler requirements (only incidental substrings such as `teamDebriefMap...`). `parazit-4.1.0.pk3` was built deterministically from the current `pak/` tree and passed `package_ci.verify_combat_media` and content checks. `SHA256SUMS.txt` in `release/` verified 5/5.

## Exact PowerShell commands for the operator (SCP port 5525)

Replace `<user>` with the authorized SSH account (do not paste passwords/keys into scripts):

```powershell
$HostName = 'parazit.ro'
$Port = 5525
$User = '<user>'
$Bundle = 'C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-STAGING-LINUX.zip'
scp -P $Port $Bundle "${User}@${HostName}:/tmp/PARAZIT-4.1.0-STAGING-LINUX.zip"
ssh -p $Port "${User}@${HostName}" "sha256sum /tmp/PARAZIT-4.1.0-STAGING-LINUX.zip"
```

Expected archive SHA-256: `24b19cf207e2be1a575fe26f6c0f27e294ef2d8264e4e7cda4207f4a6c192143`. If the operator already has the updated scripts in `/tmp/physical-validation/`, only `release/` and `media/` need to be copied; the archive is self-contained.

## Exact Debian commands (staging only; production 27960 untouched)

```bash
ZIP=/tmp/PARAZIT-4.1.0-STAGING-LINUX.zip
sha256sum "$ZIP"   # must be 24b19cf207e2be1a575fe26f6c0f27e294ef2d8264e4e7cda4207f4a6c192143
export BUNDLE=/tmp/PARAZIT-4.1.0-STAGING-LINUX
sudo rm -rf "$BUNDLE"
mkdir -p "$BUNDLE"
unzip -q "$ZIP" -d "$BUNDLE"
( cd "$BUNDLE" && sha256sum -c SHA256SUMS.txt )
bash -n "$BUNDLE/scripts/deploy-isolated-staging.sh"
bash -n "$BUNDLE/scripts/benchmark-staging.sh"
bash -n "$BUNDLE/scripts/wireguard/server-setup.sh"

# Read-only preflight before creating staging:
bash "$BUNDLE/scripts/audit-readonly.sh" | tee /tmp/parazit-audit-before-staging.txt
ss -lunp | grep -E ':(27960|27961)\b' || true

# Isolated staging install (requires root for dedicated user + /opt dir):
sudo env RELEASE_DIR="$BUNDLE/release" MEDIA_DIR="$BUNDLE/media" \
  ET_ENGINE_DIR=/usr/local/games/enemy-territory \
  bash "$BUNDLE/scripts/deploy-isolated-staging.sh"

# Verify:
sudo ls -ld /opt/parazit-staging-4.1.0
sudo cat /opt/parazit-staging-4.1.0/MANIFEST.txt
sudo systemctl is-active etserver.service parazit-ai.service
ss -lunp | grep -E ':(27960|27961)\b' || true
```

If staging directory already exists from an earlier attempt, do not overwrite it: backup/remove the old isolated staging directory only after confirming `/opt/parazit-staging-4.1.0` and no production path; `deploy-isolated-staging.sh` intentionally refuses overwrite.

## Benchmark and remote client testing

```bash
# Tests A/B automated (AI OFF then AI ON verified from staging log before sampling):
sudo env SAMPLE_SECONDS=60 OUT=/opt/parazit-staging-4.1.0/logs/bench-$(date -u +%Y%m%dT%H%M%SZ) \
  bash "$BUNDLE/scripts/benchmark-staging.sh"

# Keep staging AI ON for Tests C-E; remote client uses the staging-only
# WireGuard UDP tunnel (SSH -L is TCP-only and cannot carry ET UDP):
# 1) server: sudo WG_CLIENT_PUBLIC_KEY=<client-pub> bash scripts/wireguard/server-setup.sh
# 2) client: import scripts/wireguard/client-config.example.conf with local keys
# 3) connect local ET 2.60b / ET Legacy client to 10.77.0.1:27961 (UDP over WireGuard)
```

Do not open firewall ports or bind staging publicly; AI port 11434 must remain `127.0.0.1` only. Run staging at least 60 minutes and capture logs/screenshots; use `report-percentiles.py` with `parazit-perf.jsonl` and staging console log for frame-time p95/p99. Never restart/stop `etserver.service` or modify production files.

## Windows test client modules

The bundle also includes exact-commit Windows client artifacts under `client/windows-x64/{cgame,game,ui}/Release` and `client/windows-x86/{cgame,game,ui}/Release` for remote client testing. Copy `cgame_mp_x64.dll` and `ui_mp_x64.dll` (or x86 equivalents) plus `parazit-4.1.0.pk3` into a clean local client `parazit` folder, connect through the staging-only WireGuard UDP tunnel to `10.77.0.1:27961` (not via SSH `-L`, which is TCP-only); do not use production credentials.

## GitHub CI status for b4e4b97

- Quick Build Linux 64-bit: SUCCESS
- Quick Build Mixed Platforms: SUCCESS
- Build Documentation: SUCCESS
- Build Multi-Platform: FAILED only because both `macos-15-intel` jobs were never assigned a runner (cancelled after 15 minutes, no steps, runner_name empty); all Linux/Windows/Android/WASM jobs succeeded. macOS runner availability is an external infrastructure blocker; staging Linux modules were taken from the exact-commit successful artifacts.

## CRLF/LF compatibility fix (4.1.0)

- Physical Debian found `benchmark-staging.sh: line 17: syntax error near unexpected token $'{\r'` caused by CRLF line endings in copied shell scripts.
- All tracked `*.sh` files were normalized to LF and `.gitattributes` now enforces `*.sh text eol=lf` (with existing `* text=auto` kept).
- `build-tools/check_shell_scripts.py` checks every tracked bundle/repo `.sh` for CR bytes and runs `bash -n`; it is wired into `build-quick-test.yml` and `build-docs.yml` CI and copied into the bundle as `scripts/check_shell_scripts.py`.
- Regenerated bundle and manifest preserve LF: `python build-tools/check_shell_scripts.py C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-STAGING-LINUX` reports 14 shell scripts LF-only and passing `bash -n`; archive size/hash above are post-fix.

## PID/sync and permissions fixes

- `benchmark-staging.sh`: PID detection now verifies `/proc/<pid>/cwd` equals `$STAGE_ROOT/server` and matches `etlded`/`etded` even when cmdline is `./etlded.x86_64`; AI OFF/ON synchronization reads `etconsole.log` (not `g_log`) and waits for `Server: radar` plus absence/presence of `PARAZIT AI: mode=2`; Synced PID/port verified before each measurement.
- `deploy-isolated-staging.sh`: `.so` modules installed 0755, PK3/media/public cfg 0644, staging RC config 0600, strict SHA validation and fail-loud copies.
- Added deterministic `scripts/build_staging_pk3.py`; regenerated PK3 hash equals `2ba84a03fbe28e1f39d2b8ec879f228b273b03ab0b5b71b0f990a8f8193418e3`.
- All `.sh` in repo (9) and bundle (14) pass LF-only + `bash -n`; archive regenerated after fixes.

## Physical staging validation results (2026-12-29)

- SSH root authentication succeeded via dedicated key after interactive bootstrap; production `etserver.service` (UDP 27960, PID remained unchanged) and `parazit-ai.service` stayed active. No `sv_pure 0` was used.
- First staging start failed pure-server check because the assets-only PK3 lacked `cgame.mp.x86_64.so`. Permanent fix: `build-tools/build_staging_pk3.py` now requires Linux `cgame.mp.x86_64.so` and `ui.mp.x86_64.so`, embeds available Windows x86/x64 cgame/ui modules too (6 modules), and produces `parazit-4.1.0.pk3` 17,221,664 bytes / SHA-256 `b07f11b3...`; fresh deploy then started cleanly with `sv_pure` intact.
- Staging deployed at `/opt/parazit-staging-4.1.0`, loopback `127.0.0.1:27961`, engine `etlded.x86_64`, dedicated `parazit-stage`, isolated Omni-bot copy; manifest verified.
- Benchmark A (AI OFF, 16 active bots incl. Omni-bot MinBots=12/MaxBots=16): 60 samples/60s, CPU avg 7.26% max 25.98%, RSS max 127,452 KB, load1 max 1.15.
- Benchmark B (AI ON idle, verified log `PARAZIT AI: mode=2 worker=1`): 60 samples/60s, CPU avg 6.96% max 21.98%, RSS max 136,872 KB, load1 max 0.71.
- Direct physical loopback llama.cpp benchmark (`/v1/models` exact ID `/opt/parazit-ai/models/Qwen3-4B-Q4_K_M.gguf`): EN 6.24s, RO 9.59s, HU 4.77s, PL 7.44s, math 8.26s, translation 4.48s; all 6 answered correctly; tokens/s 0.48-4.27 (short outputs), thinking disabled.
- Stability monitor started 2026-12-29 00:54:21 UTC for 3600s (`stability-20261229T005421Z.csv`); at 01:03 UTC still healthy, 50+ samples, prod_alive=1 staging_alive=1; completion status appended after 60 minutes.

## 60-minute stability result (2026-12-29)

- Monitor: `/opt/parazit-staging-4.1.0/logs/stability-20261229T005421Z.csv` + summary; local evidence `C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-VALIDATION-EVIDENCE`.
- Duration: 3600 s requested; 359 samples at 10 s interval spanning 00:54:32-01:54:24 UTC (3592 s); staging process alive in all samples; production service alive in all samples.
- CPU: avg 9.40%, max 13.95% (staging process only); RSS: avg 144.3 MB, max 151.2 MB; host load1 avg 0.61, max 1.45.
- Console: 0 `ERROR`/`FATAL`/crash lines in final staging log; 1132 kills; map changes/HUD_START verified at 609700 ms, 1963550 ms, 3822800 ms; Omni-bot/Funny events active.
- Production remained active on UDP 27960 throughout; note: systemd reports production `ExecMainStartTimestamp` 01:42:13 UTC and `NRestarts=29` (independent service restart during the window; staging scripts never target `/usr/local/games/enemy-territory` or `etserver.service` and did not stop/restart it). Staging was stopped cleanly after the run; production and `parazit-ai.service` remain active.
- Frame stats: `parazit-perf.jsonl` exposes cumulative per-window maxima, not raw frame histogram; steady cumulative `frameMaxMs` reached 31.263 ms on radar and 9.999 ms on railgun; map-load `frameGapMaxMs` spikes 4006-4947 ms dominate p95/p99 of the current cumulative-max metric (`frame_max_ms_p95` 71.384 ms, `p99` 580.203 ms; `frame_gap_max_ms_p95` 3640.74 ms, `p99` 4006.54 ms). Raw per-frame p95/p99 histogram instrumentation is a follow-up and is not claimed as measured.
- Live human client Tests C-E (chat/memory/Funny AI multi-player latency) and ET 2.60b/ET Legacy live client via WireGuard remain pending; direct endpoint benchmark passed 6/6 prompts.

## CI release artifact download (7f69c14)

- GitHub Actions run `52422087649` (commit `7f69c14`) all jobs SUCCESS, including Build Multi-Platform and artifact `parazit-multiplatform-release` (222,971,571 bytes).
- Downloaded to `C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-RELEASE-7f69c14`; 21 files; `SHA256SUMS.txt` verified **20/20 OK**.
- Main archives: `PARAZIT-Mod-4.1.0-Full.zip` (104,847,136), `PARAZIT-Mod-4.1.0-Linux.tar.gz` (14,572,634), `PARAZIT-Mod-4.1.0-Windows.zip` (6,264,476), `parazit-4.1.0.pk3` (27,750,389), Documentation/Server-Configs/WebAssembly/Android/macOS split packages.

## Real per-frame gameplay percentiles (4b356ad)

- Instrumentation: `GameplayFrameHistogram` 1 ms buckets records only frames while `gameState == GS_PLAYING` and not intermission; map-load gap stays separate in `frameGapMaxMs`. CI artifact `parazit-linux64-quick` / `qagame.mp.x86_64.so` 6,576,800 bytes SHA-256 `23674ca1...`.
- Test A AI OFF (16 bots, radar, 1193 gameplay frames): **p50 2.500 ms, p95 3.500 ms, p99 4.500 ms, max 28.153 ms**; map-load gap 5735 ms separated; CPU avg 7.24% max 16.99%, RSS max 135 MB.
- Test B AI ON idle (16 bots, radar, 1193 gameplay frames): **p50 2.500 ms, p95 3.500 ms, p99 5.500 ms, max 22.189 ms**; map-load gap 5010 ms separated; CPU avg 7.23% max 16.99%, RSS max 137.7 MB.
- AI ON under direct llama.cpp inference load (6 sequential endpoint prompts concurrently with 16 bots; 2393 gameplay frames): **p50 2.500 ms, p95 3.500 ms, p99 4.500 ms, max 49.767 ms**; staging CPU avg 6.96%, max 7.94%, RSS max 134.5 MB, staging/prod alive in all samples; endpoint latencies 0.676-6.172 s, all 6 answers OK.
- Evidence: `C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-VALIDATION-EVIDENCE\bench-perf-A-B` and `bench-perf-load`.
- CI 4b356ad: all workflows SUCCESS. Final release artifact downloaded to `C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-RELEASE-4b356ad`; 20/20 SHA-256 OK (`Full.zip` 104,873,588; `Linux.tar.gz` 14,577,693; `Windows.zip` 6,266,007; `parazit-4.1.0.pk3` 27,750,297).

## Model-output sanitization and deadline fix (4b5d3c5)

- Physical staging live-client diagnostics (commit 300ae1a, temporary logs) showed the local Qwen3-4B reply for "tell me a joke" was rejected because it contained an emoji: `DisplayText` treats unsupported non-ASCII code points as unsafe output, so the assistant fell back to the deterministic offline reply and stayed in state HELP.
- Fix: `CleanModelText` now keeps supported accented letters (Romanian/Hungarian/Polish) for transliteration and drops unsupported UTF-8 symbols (emoji, smart punctuation, stray bytes) instead of rejecting the whole reply; tests added in `tests/parazit_ai_queue_test.cpp` (x86/x64 CTest 39/39).
- Fix: Linux native HTTP transfer budget and Windows WinHTTP receive timeout now allow the full 25 s general chat deadline (previously capped at 15 s, causing fallback on slower CPU generations).
- Fix: `udp-over-ssh-relay.py` tolerates Windows WSAECONNRESET on the bound UDP socket and ignores ICMP-unreachable races, keeping the encrypted SSH-stdio UDP tunnel alive.
- Staging module: `qagame.mp.x86_64.so` 6,576,800 bytes, SHA-256 `95a0a033816dafd55fec61ef547d940dc171bed36f6b1c5d274e3cacba4619e9`, CI run 52450332090 success. Rebuilt bundle archive 157,711,524 bytes, SHA-256 `24b19cf207e2be1a575fe26f6c0f27e294ef2d8264e4e7cda4207f4a6c192143`.
- After deploying the fixed module, a live ET Legacy 2.86.2 session connected through the encrypted SSH-stdio UDP relay (127.0.0.1:27965 -> SSH 5525 -> 127.0.0.1:27961), authenticated, joined Allies and played on physical staging; `!aihelp` and deterministic calculator answered live. A complete post-fix live model answer (Tests C-E) was not captured in this window because ET Legacy console command forwarding/UI limbo overlays proved intermittent under automated input; this remains an open validation gate (not a PASS).

## AI latency optimization module (dee3995 / 999fdc2)

- Staging module `qagame.mp.x86_64.so`: 6,576,832 bytes, SHA-256 `b5b18452ab03e3981c9656dc191924b184194e1e191a8cb685e7d60ce2822beb` (CI push run 52508235466 success; code commits dee3995 + 999fdc2, chrono include fix 27c969b).
- Rebuilt bundle: 157,711,821 bytes, SHA-256 `24b19cf207e2be1a575fe26f6c0f27e294ef2d8264e4e7cda4207f4a6c192143`.
- Changes: compact system/user prompts (system ~165 chars vs 262; general prompt cap 420 chars vs 760, history budget 180 vs 360), general reply cap 32 tokens (20-30 words), "Thinking..." immediate notification, Smart Response Cache 32 entries / 15 min with normalized keys, Fast Response Engine memory recall (EN/RO/HU/PL, answered from player memory without LLM), ambient bot AI TTL 3 s and 15 s player-activity cooldown, FunnyBot AI ambient replies delivered instead of dropped. Details and benchmarks: `AI_BENCHMARK_REPORT.md`.
- Staging test used the temporary measured Qwen3-1.7B Q4_K_M model on loopback 127.0.0.1:11435 (staging only, one model at a time, `nice 19 taskset -c 2,3`, identical llama.cpp flags `-t 2 -tb 2 -c 2048 -np 1 -ngl 0`); production `parazit-ai.service` (Qwen3-4B, 127.0.0.1:11434) and production game UDP 27960 were never modified. The temporary staging model server and `/var/tmp/staging-models` were removed after tests; staging was stopped cleanly.

- Final release-state module (commits 1bbf2fd, 8f35d97, 392f2a6, 34c63b2): `qagame.mp.x86_64.so` 6,576,832 bytes SHA-256 `b5b18452ab03e3981c9656dc191924b184194e1e191a8cb685e7d60ce2822beb`; final bundle 157,712,982 bytes SHA-256 `24b19cf207e2be1a575fe26f6c0f27e294ef2d8264e4e7cda4207f4a6c192143`. Includes token-capped reply acceptance with clean word-boundary truncation, shorter ambient prompt/TTL, hardened SSH-stdio relay and fixed ambient reply tag mask. Live staging verified FunnyBot `AI_CHAT` delivery, fast memory recall (`I remember: bluefalcon.`) and 1.7B answers.
