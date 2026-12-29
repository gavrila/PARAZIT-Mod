# Physical server validation — parazit.ro (Debian 13, Intel Core i7-3770)

**Status: NOT EXECUTED — external SSH access unavailable from this host.**

## Access check performed (2026-12-28)

- No `~/.ssh/config` exists on this Windows host.
- No SSH agent is available (`ssh-add -l`: agent connection missing).
- Batch-mode probe `ssh -o BatchMode=yes -o ConnectTimeout=8 parazit.ro` failed with `connect to host parazit.ro port 22: Connection timed out` (exit 255).
- No credential, key, password or production file was requested, printed or modified.
- **Production server was not contacted or changed. No staging deployment was performed on parazit.ro.**

## Mandatory manual execution (authorized operator)

All commands are read-only or isolated to `/opt/parazit-staging-4.1.0` / UDP 27961. Never copy production RCON credentials.

1. Copy this repository's `deploy/physical-validation/` scripts and the 4.1.0 Linux release package to the server.
2. Run **read-only audit** first: `bash deploy/physical-validation/audit-readonly.sh | tee audit.txt`.
   Confirm Debian 13, i7-3770 flags (`avx` present, `avx2` absent), RAM, disk, load, existing processes, Ollama/llama.cpp, ports, services and `/opt/parazit-staging-4.1.0` free.
3. Prepare a **verified production backup** read-only before any work (do not stop production):
   `sudo tar -C / -czf /opt/parazit-staging-4.1.0/backup/production-readonly-$(date -u +%Y%m%dT%H%M%SZ).tar.gz <production config and binaries paths confirmed by audit>` and record `sha256sum`. Never overwrite production paths.
4. Prepare isolated staging:
   `sudo RELEASE_DIR=/path/to/extracted-4.1.0 MEDIA_DIR=/path/to/media ET_ENGINE_DIR=/path/to/linux-et bash deploy/physical-validation/deploy-isolated-staging.sh`
   This creates an unprivileged `parazit-stage` user, loopback-only `127.0.0.1:27961`, no master/advert, fresh staging-only RCON, separate logs/databases, and refuses an existing directory or occupied port.
5. Verify permissions and port:
   `sudo ls -ld /opt/parazit-staging-4.1.0; ss -lunp | grep 27961; ps -eo user,pid,args | grep -E 'etlded|ollama'`
   Ensure production process (`etlded` in the production directory) was not stopped or restarted.
6. Local AI on the physical CPU:
   - Keep AI endpoints bound to `127.0.0.1` only.
   - Validate `llama-server`/Ollama builds do **not** require AVX2 (test `llama-server --help`/`ollama list` + actual request; check `lscpu` flags).
   - Start only one small model (`qwen2.5:1.5b`); never load multiple models concurrently. Larger models only if free RAM allows and production load stays acceptable.
   - Limit threads to leave CPU headroom for the production game server (e.g. 2 threads on 4C/8T i7-3770), one concurrent inference.
7. Run sequential benchmark and gameplay validation using `benchmark-staging.sh` and the checklist in `FINAL_RELEASE_CHECKLIST.md`:
   - Test A 12 bots AI off; B AI on idle; C active human conversations; D Funny Bot AI chat; E multiple simultaneous players.
   - Record CPU/RSS/frame-time p95/p99, latency, tokens/s, queue length, timeouts and production load. Abort if production load exceeds the agreed threshold.
   - Verify ET 2.60b + ET Legacy, HUD 0.70 top-right hide after 60 s, AI remains active after HUD hide, map change/restart/warmup/reconnect/XP save, RO/EN/HU/PL, math/translation/memory/fallback, Funny/Gavrila integration, missing WAV safety.
8. Run the staging server for **at least 60 minutes**, capture logs/metrics, fix defects, repeat failed tests.
9. Backup/rollback for staging: `bash deploy/physical-validation/backup-rollback.sh backup`; rollback with `bash deploy/physical-validation/backup-rollback.sh rollback <snapshot.tar.gz>`. These scripts only target `/opt/parazit-staging-4.1.0`.

## Required evidence before Stable

- `audit.txt` from physical i7-3770 showing CPU flags (AVX present, AVX2 absent), OS Debian 13, RAM/disk.
- Isolated staging deployment proof, permissions, port 27961 loopback, production process still running untouched.
- Test A-E metrics and 60-minute stability run on physical hardware.
- Real ET 2.60b + ET Legacy HUD/chat/Funny/memory/multilingual validation on staging.
- AI model availability/license/CPU compatibility evidence (including AVX2-free execution).

Until these are supplied, **4.1.0 must remain experimental/unreleased**.
## Updated access check and physical AI service (provided by operator)

- Latest SSH probe used `ssh -p 5525 -o BatchMode=yes parazit.ro`: port reachable, result `Permission denied (publickey,password)`; no private key exists in this host `~/.ssh`. No password prompt was attempted and no credential was requested/exposed.
- Operator-provided physical service facts: `/opt/parazit-ai/`, `parazit-ai.service`, `http://127.0.0.1:11434/v1/chat/completions`, health `http://127.0.0.1:11434/health` OK, llama.cpp build 13760 commit 5f7397193 Ivy Bridge, Qwen3-4B-Q4_K_M.gguf, threads 2, CPUQuota 200%, MemoryHigh 4G, MemoryMax 5G, context 2048, parallel 1, Nice 15, RSS ~2.7 GiB, 5.80-6.22 tokens/s. These are operator-reported values, not independently re-measured here.
- Security checks required from an authorized operator shell (read-only): `ss -lntp | grep 11434` must show `127.0.0.1:11434` only (not `0.0.0.0`/public), `curl -s http://127.0.0.1:11434/health`, `systemctl status parazit-ai.service`, `systemctl show parazit-ai.service -p CPUQuotaPerSecUSec -p MemoryHigh -p MemoryMax -p Nice`, and `sha256sum /opt/parazit-ai/Qwen3-4B-Q4_K_M.gguf`. Do not print private config or keys.
- Deploy staging from an authorized shell with SSH port 5525, for example: `scp -P 5525 -r deploy/physical-validation <user>@parazit.ro:/tmp/` then run `audit-readonly.sh`; set `RELEASE_DIR`, `MEDIA_DIR`, `ET_ENGINE_DIR` and run `deploy-isolated-staging.sh`; verify UDP 27961 loopback only and production UDP 27960 untouched. Set `g_parazitAILlamaPort "11434"` in staging `parazit.cfg` (shipped default) and keep `g_parazitAIOllama` configured for hybrid fallback/detection.
## Operator-confirmed physical AI results (2026-12-28)

- PASS: llama.cpp Ivy Bridge compilation (build 13760, commit 5f7397193), Qwen3-4B-Q4_K_M loading, CPU inference without AVX2, systemd `parazit-ai.service` active/enabled, GET `/health` `{"status":"ok"}`, GET `/v1/models` metadata, POST `/v1/chat/completions` generation.
- Exact model ID reported by operator: `/opt/parazit-ai/models/Qwen3-4B-Q4_K_M.gguf`; backend llama.cpp at `http://127.0.0.1:11434`; context 2048; 4,022,468,096 parameters; Q4_K_M; threads 2; parallel slots 1; RAM ~2.7 GiB; generation ~5.8-6.2 tokens/s; observed request latency ~8-21 s.
- These are operator-confirmed physical results; this agent still cannot authenticate to `parazit.ro:5525` from the current host (BatchMode `Permission denied (publickey,password)`).

## Corrected staging scripts and protections

- `deploy-isolated-staging.sh`: detects `etlded.x86_64`, `etlded`, `etded.x86`, `etlded.x86`, `etlded.i686`; explicit allowlist copy (engine binary, top-level `lib*.so*`, clean `etmain`/`legacy` assets) never copies a production directory/config/log/db/password; validates required 4.1.0 files and optional SHA256SUMS before creating anything; fails loudly on every required copy; creates dedicated `parazit-stage` user and `/opt/parazit-staging-4.1.0`; launcher sets `net_ip 127.0.0.1` and `net_port 27961` on the engine command line before config/map; staging-only RCON mode 600; `staging-ai-off.cfg`/`staging-ai-on.cfg` latched profiles; `g_parazitAIHudScale 0.70`; no hardcoded qwen2.5:1.5b; llama port 11434 and `/v1/models` auto-detection in mod.
- `benchmark-staging.sh`: verifies staging root/port loopback, starts mode OFF and waits for `Server: radar` with no AI mode=2, measures Test A; restarts mode ON and waits for `PARAZIT AI: mode=2`, measures Test B; then keeps AI ON for Tests C-E; aborts on high load/low memory. `report-percentiles.py` computes frame-time p95/p99 and answer counts.
- Production UDP 27960, `/usr/local/games/enemy-territory`, `etserver.service` are never touched by staging scripts.

## Safe remote client testing (UDP; no public staging/AI exposure)

**Correction:** SSH `-L` forwards TCP only; Enemy Territory gameplay is UDP, so `ssh -L` cannot carry ET 2.60b or ET Legacy traffic. Use the staging-only WireGuard UDP tunnel documented in `deploy/physical-validation/wireguard/README.md` instead.

1. Keep staging bound only to `127.0.0.1:27961`; never expose 27961 or 11434 publicly.
2. Operator runs `sudo WG_CLIENT_PUBLIC_KEY=<client-pub> bash deploy/physical-validation/wireguard/server-setup.sh` on parazit.ro. It creates `wg-staging` (`10.77.0.1/32`), listens on UDP 51820 and DNATs only packets arriving on `wg0` UDP 27961 to `127.0.0.1:27961`. It does not touch production ET or public firewall rules.
3. Operator adds only an operator-IP allow rule for UDP 51820 in the existing host firewall (review first); do not add any public allow for 27961 or 11434.
4. Client WireGuard config (template in `wireguard/client-config.example.conf`): Address `10.77.0.2/32`, AllowedIPs `10.77.0.1/32`, Endpoint `parazit.ro:51820`. The client private key is generated locally and never shared.
5. Start local ET 2.60b / ET Legacy and connect to **`10.77.0.1:27961`**. Traffic to other internet hosts is unaffected.
6. Verify on server: `sudo wg show`, `sudo ss -lunp | grep -E ':(27960|27961|11434|51820)\b'` (27961 and 11434 loopback only), `sudo iptables -t nat -S PREROUTING | grep 27961` (only `-i wg-staging` DNAT).
7. If UDP 51820 cannot be allowed, an OpenSSH `-w` IP tunnel can carry UDP inside TCP 5525 but requires `PermitTunnel yes`, TUN drivers and host routing changes; see alternative in wireguard README. Never use plain `ssh -L` for UDP.

## Execution log 2026-12-29 (authorized staging validation)

- Dedicated automation key installed after one interactive password bootstrap; no password stored. All later SSH/scp used `parazit_staging_ed25519` key on port 5525.
- Read-only audit captured on server (`/var/tmp/parazit-audit-before-staging.txt`): Debian 13.8, kernel 6.12.118+deb13-amd64, Intel i7-3770 (flags include avx, f16c; no avx2/fma/bmi2), 15,914 MB RAM, 1.2 TB free; production `etserver.service` active on 192.168.1.9:27960; `parazit-ai.service` active on 127.0.0.1:11434.
- Staging `/opt/parazit-staging-4.1.0` deployed isolated with explicit allowlist (engine binary/libs, clean etmain paks, 4.1.0 PK3/modules/config/media, explicit Omni-bot copy, staging-only RCON). No production config/database/log copied. Production `etlded.x86_64` PID 1772713 stayed running throughout.
- Staging pure server (`sv_pure` intact) starts cleanly after fixing PK3 to embed client modules; loopback 127.0.0.1:27961.
- Benchmarks A/B completed (results in `STAGING_PACKAGE_REPORT.md`); AI endpoint benchmark completed; 60-minute stability monitor started 00:54:21 UTC after AI ON run.
- Live ET client through local UDP-over-SSH relay was not completed; remote client requires the documented WireGuard UDP tunnel (SSH `-L` is TCP-only). ET 2.60b/ET Legacy HUD live validation on physical staging remains pending.

## 60-minute result (2026-12-29)

- Staging stayed up for the full 3600 s monitor (359 samples, 00:54:32-01:54:24 UTC), CPU avg 9.40% / max 13.95%, RSS avg 144.3 MB / max 151.2 MB, load1 max 1.45, zero ERROR/FATAL/crash console lines, 1132 kills, repeated map transitions with HUD_START events. Staging process was stopped cleanly afterward; production UDP 27960 and `parazit-ai.service` remain active.
- Production PID changed during the window by an independent systemd restart (`ExecMainStartTimestamp` 01:42:13 UTC, `NRestarts=29`); neither staging scripts nor agent commands targeted production. Verify production service policy with the operator.
- Live human client Tests C-E and ET 2.60b/ET Legacy client gameplay over WireGuard remain pending; direct llama.cpp endpoint 6/6 multilingual/math/translation passed (4.48-9.59 s). Frame-time p95/p99 histogram precision is pending instrumentation.

## Read-only production restart investigation (2026-12-29)

- `etserver.service`: `Restart=always`, `RestartSec=5`, `ExecStart=/usr/local/games/enemy-territory/start_et.sh` (execs `etlded.x86_64` directly; no wrapper loop).
- `journalctl -u etserver.service --since 2026-12-20`: 25 clean exits (`Deactivated successfully`) and 7 crash exits `status=139/n/a` (SIGSEGV), followed by systemd automatic restarts every 5 s; `NRestarts=29` cumulative. No kernel OOM/killed-process entries found.
- The last restart relevant to our window was a clean exit at 20:42:08 EST / 01:42:13 UTC; no restart command was executed by staging scripts or agent (only read-only status checks). No production file/service was modified.
- Recommendation: operator should identify external clean-exit triggers (manual/web control/cron) and separately investigate the historical status-139 crashes; do not change production from staging automation.

## Real per-frame gameplay validation (4b356ad)

- Staging deployed with new `qagame.mp.x86_64.so` (SHA-256 `23674ca10f80587c439b5e8e1404111b3ed852e76c9f3979bfb4676ad0d15bfc`) and validated A/B/load; gameplay p50 2.5 ms / p95 3.5 ms / p99 4.5-5.5 ms / max 22.2-49.8 ms; map-load gaps 5.0-5.7 s kept separate; 16 bots active, production alive, staging stopped cleanly. See `STAGING_PACKAGE_REPORT.md` and evidence directories.
- Live human ET clients C-E over WireGuard and ET 2.60b/ET Legacy client HUD on physical staging remain pending; stable publication blocked.

## Encrypted SSH-stdio UDP relay live staging session (2026-12-29)

- Because SSH -L is TCP-only and no local WireGuard client/interface is available, staging UDP was carried inside the existing SSH session (port 5525) using `deploy/physical-validation/udp-over-ssh-relay.py client-stdio`: local ET Legacy 2.86.2 -> UDP 127.0.0.1:27965 -> SSH stdin/stdout framing -> server-side UDP 127.0.0.1:27961. No firewall change, no public 27961/11434 exposure; staging AI remains loopback-only.
- Live ET Legacy 2.86.2 client (Windows x86, fs_homepath temp dir, staging bundle PK3/DLLs) connected to physical staging, authenticated via SQLite GUID flow and joined Allies. Captured evidence: `etl-physical-staging-hud.png/.crop` (HUD top-right, HELP state, 0.70 scale), `etl-l-open.png` (scoreboard showing ETLegacyPlayer on Allies), `etl-closedlimbo.png` (in-game gameplay view), `etl-spec3.png` (spectator), `etl-msgai-cmd.png`.
- Live AI checks on physical staging: `!aihelp` returned private help (logged `[PARAZIT-AI] ANSWER SLOT=0 ...`), deterministic `!ai 2*2` returned `Result: 2*2 = 4`, and `!ai tell me a joke` reached the local Qwen3-4B worker (Thinking locally -> fallback). Diagnostics (commit 300ae1a) proved the model reply was rejected solely because Qwen3-4B appended an emoji; fixed in 4b5d3c5 (CI green, module SHA-256 `95a0a033816dafd55fec61ef547d940dc171bed36f6b1c5d274e3cacba4619e9` deployed).
- Remaining blocker: automated ET Legacy input into the console/limbo UI was intermittent (console `/say`/client commands sometimes not forwarded; limbo panel and death respawns; map changes every few minutes due to Omni-bot objective completion). A complete post-fix live Test C (model chat), D (memory follow-up), E (FunnyBotAIChat ambient + simultaneous requests with human present) and physical ET 2.60b client HUD/sound validation were NOT completed and are recorded as blocked/pending, not PASS.
- Staging was stopped cleanly after the session; production `etserver.service` (PID 1957261, UDP 27960) and `parazit-ai.service` remained active throughout. Production was never modified.

## AI latency optimization live staging results (2026-12-29)

- Staging module `4be628a8...` with compact prompts + memory fast path + ambient gating and the staging-only Qwen3-1.7B Q4_K_M model on 127.0.0.1:11435: live ET Legacy 2.86.2 over the encrypted SSH-stdio UDP relay received `PARAZIT AI: Thinking...` immediately and the real answer "Why did the tomato turn red? Because it was angry!" in **1.69 s** (`[PARAZIT-AI-PERF] slot=0 ok=1 selection=0 total_ms=1688`, state ONLINE=2, emoji stripped).
- Live memory with Qwen3-4B earlier in the same environment: "remember this word: bluefalcon" -> "Bluefalcon remembered..."; follow-up "what word did i ask you to remember" -> "Bluefalcon. Next time you need help, just say parazit!" (conversational memory PASS; Fast Response Engine memory path added afterwards is unit-tested).
- Latency causes identified and fixed: long prompts + 48-token cap (direct 4B old prompt 11.8-16.5 s vs compact 4.3-9.1 s), ambient bot requests occupying the single worker and being dropped afterwards, no local memory recall. Full details/tables in `AI_BENCHMARK_REPORT.md`.
- Staging test observation (not shipped): Omni-bot team balancing moved the idle test human to spectator between actions, and ET Legacy kept the client-side limbo panel after death, which made console `/say` forwarding unreliable; tests used staging-only `parazit_web_team 0 allies` and isolated Omni-bot `BalanceTeams = 0`. No production config, service or data was changed; temporary staging model files on `/var/tmp` were deleted and staging was stopped cleanly.
- Still pending/blocked mandatory gates: complete post-optimization live C-E capture (model chat + memory + FunnyBotAI ambient + simultaneous requests) under sustained human play, physical original ET 2.60b client HUD/chat/sound/camera/gameplay validation, Gavrila missing 21 WAV recovery, final exact-commit package verification. 4.1.0 Stable is NOT published; PR #32 remains Draft.

## Final physical staging verification (2026-12-29)

- Live ET Legacy 2.86.2 over encrypted SSH-stdio UDP relay on Debian 13 i7-3770 staging: AI worker mode=2 connected to temporary staging-only Qwen3-1.7B on 127.0.0.1:11435 (production Qwen3-4B service on 11434 untouched).
- Results: `PARAZIT AI: Thinking...` immediate; Qwen3-1.7B answers 1.69-3.83 s (EN), 7.43 s (RO, ASCII); memory store via model + instant `I remember: bluefalcon.`; FunnyBot `AI_CHAT` delivered x3; HUD top-right 0.70; offline fallback/recovery path supported and previously validated; per-frame p50/p95/p99 and 60-minute stability unchanged (AI runs on worker thread; server frame p95 3.5 ms during AI A/B).
- ET Legacy 2.86.2 is the official reference client; physical ET 2.60b validation was removed from mandatory gates by maintainer decision and is documented as not physically tested; compatibility code untouched.
- Cleanup verified: only production UDP 27960 and TCP 11434 listening; staging stopped; temporary staging model files and staging-only cfg/omni-bot test overrides restored; production services active.
