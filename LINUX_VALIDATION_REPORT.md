# Linux validation report — PARAZIT-Mod 4.1.0

## Completed earlier baseline (virtualized Debian 13 QEMU, TCG, 4 vCPU, 4 GB)

- Linux `qagame.mp.x86_64.so` built from `d49620e`; ET Legacy Linux dedicated server ran with 12 Omni-Bot bots, AIHuman 20/20, 122 sounds and `qa410`.
- This was a **virtualized QEMU/TCG** environment, not physical i7-3770 validation.

## Current source status (a1df46f and later)

- GitHub CI workflows build Linux 64-bit, mixed platforms and multi-platform packages. A Linux-only C++ warning failure in `src/game/parazit_ai_chat_rules.h` (parentheses warning and unused parameter) was fixed after `a1df46f`; fresh CI must be checked for the fix commit.
- Local Windows clean/incremental x86 and x64 builds pass; CTest 39/39 both architectures; Python configuration/visual/media tests pass; Sphinx passes.
- A fresh local QEMU boot/deployment and 60-minute Linux staging stability run were **not completed in this session** because physical SSH access to parazit.ro was unavailable and the host was not subjected to another simultaneous QEMU/heavy workload.

## Required Linux validation (manual scripts provided)

Use `deploy/physical-validation/audit-readonly.sh`, `deploy-isolated-staging.sh`, `benchmark-staging.sh`, `backup-rollback.sh` and `PHYSICAL_SERVER_VALIDATION.md` on the target Debian 13 i7-3770 with production untouched:

- Verify fresh Linux module build from the release commit and package checksums.
- Verify loopback Ollama/llama.cpp and AVX2-free execution on i7-3770.
- Verify free-form AI, memory, multilingual RO/EN/HU/PL, math/translation, fallback, Funny Bot AI, HUD and AI after HUD hide.
- Run Tests A-E sequentially and 60-minute staging stability with frame-time/CPU/RAM logging.
- Confirm no missing-media crashes and production server unaffected.

**Physical Linux validation status: NOT VALIDATED. 4.1.0 remains experimental.**
## Physical AI service status (2026-12-28)

- Operator reports a working `parazit-ai.service` on Debian 13 i7-3770 (llama.cpp 13760/5f7397193, Qwen3-4B-Q4_K_M, 127.0.0.1:11434, 5.80-6.22 tok/s, RSS ~2.7 GiB, CPUQuota 200%, threads 2). This host could reach port 5525 but authentication was denied in BatchMode (`publickey,password`), so no independent Linux runtime validation or staging deployment was performed here. Use `deploy/physical-validation/` via authorized SSH port 5525.
