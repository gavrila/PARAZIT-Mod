# Chat shortcut and commands.db validation

Date: 2026-12-24 (isolated runtime finished 2026-12-25)
Branch: `parazit-3.4.0-development` (local only; no push/publication)
Status: **FIXED AND RUNTIME VALIDATED** (isolated local dedicated server + real ET:Legacy 2.86.2 client + Omni-Bot 0.93; production/3.2.6 Stable untouched)

## Defect root cause

Normal player chat, team chat and voice chat all use `G_ChatShortcuts()` in `src/game/g_parazit.cpp`, which collects the invoking player's live context and calls the shared header-only `parazit::ExpandChatShortcuts()` (`src/bgame/parazit_chat_shortcuts.h`). That implementation supports all eleven shortcuts (`[a]`, `[d]`, `[h]`, `[k]`, `[l]`, `[n]`, `[p]`, `[r]`, `[s]`, `[t]`, `[w]`), color restoration, non-recursive expansion and sanitization.

`commands.db` custom commands instead called `cmd::CustomCommand::substituteVariables()` (`src/game/cmd/CustomCommand.cpp`), a separate legacy implementation that only understood `[n]`, `[d]` (target-player argument placeholder) and `[1]`..`[9]`. Therefore:

- `[n]` worked because the legacy placeholder happened to match the chat shortcut.
- `[d]` expanded to an empty string because it was treated only as the legacy target-argument placeholder.
- `[a]`, `[h]`, `[k]`, `[l]`, `[p]`, `[r]`, `[s]`, `[t]`, `[w]` were never processed and stayed literal.

## Fix implemented

- Added `parazit::CustomCommandExpansion` and `parazit::ExpandCustomCommand()` to the shared header `src/bgame/parazit_chat_shortcuts.h`.
- Refactored `G_ChatShortcuts()` to use a shared `G_FillChatShortcutValues()` context collector; `CustomCommand::substituteVariables()` now calls the same collector and shared expansion when a connected player invokes the command with `g_shortcuts 1`.
- Single-pass expansion prevents recursive expansion of inserted names/arguments/template values.
- Output is bounded (1000 bytes) and never splits ET color codes or UTF-8 sequences.
- Inserted names/arguments preserve ET color codes but sanitize control characters, quotes, backslashes and semicolons (`;` -> space) so arguments/names cannot inject extra console commands or break quoting; template semicolons for multiple commands remain intact.
- `[n]` uses the invoking player's colored nickname in chat-shortcut mode and restores the surrounding template color after the name; the existing legacy netname substitution is preserved when `g_shortcuts 0`.
- `[d]` conflict rule: if the first argument resolves to a valid player (legacy custom-command target placeholder), `[d]` keeps the legacy target name; otherwise, when invoked by a player with `g_shortcuts 1`, `[d]` expands to the player chat shortcut "last killer". With `g_shortcuts 0` the legacy target/empty behavior is unchanged.
- RCON/server console invocation has no player context: legacy `[n]` -> `Server`, `[d]` -> legacy target/empty, `[1]`..`[9]` still expand (sanitized), and chat-only shortcuts remain literal without leaking any player's data.
- Existing `[1]`..`[9]` command arguments and semicolon-separated commands are preserved. `playsound` still works.
- Admin command permissions are unchanged; custom commands still require `levels` permission. `commands.db` files need no rewrite.
- Priority: when `[d]` target placeholder is active, it wins over the chat shortcut; to use the chat "last killer" value, invoke the command without a player target argument (or use `g_shortcuts 1` and no target arg).

## Additional fix: LAST STAND newline

`src/game/Client.cpp` sent the notification with a double-escaped newline (`\\n`), so the client displayed a literal `\n` at the end of `"LAST STAND - Get to cover!"`. It now sends an actual newline escape (`\n`) in the `cp` server command. Regression guard: `tests/parazit_production_fixes_test.py`.

## Automated regression tests

- `tests/parazit_custom_command_rules_test.cpp` — all 11 shortcuts combined, legacy [n]/[d]/[1..9], [d] target conflict, g_shortcuts disabled, RCON without context, injection sanitization, color restoration, non-recursion, bounded output/UTF-8.
- `tests/parazit_visual_rules_test.cpp` — existing normal-chat shortcut tests remain PASS.
- `tests/parazit_production_fixes_test.py` — source guards for shared expansion and LAST STAND newline.
- `tests/parazit_help_rules_test.cpp` — !help category/layout/filter/215+ command regression.

## Runtime validation (isolated)

Environment: `build/runtime-mandatory-340-fix`; ET:Legacy 2.86.2 dedicated server on loopback port 27991, real ET:Legacy graphical client (`net_port 27993`, `in_mouse 2`, name `^1PRZ^3Tester`), Omni-Bot 0.93 initialized, 229 commands loaded from commands.db (test4, test4s, 11 individual `t_*`, 215 `fun*` after reload) plus builtins. Evidence logs/screenshots in `build/runtime-mandatory-340-fix/evidence/` (`shortcut-help-server.log`, `shortcut-help-client.log`, `shortcut-help-runtime.log`, `commands.db`, `help-output-page*.png`).

### Shortcut results (player alive, health 100 / ammo 60 / thompson)

Command: `exec = chat ^7A=[a] D=[d] H=[h] K=[k] L=[l] N=[n] P=[p] R=[r] S=[s] T=[t] W=[w]`

- Normal chat (`t` chat mode): `A=nobody D=nobody H=nobody K=nobody L=H,1 N=^1PRZ^3Tester P=nobody R=nobody S=100 T=60 W=thompson` (names followed by restored green `^2`).
- `!test4` (`commands.db`): same values; names followed by restored template white `^7`; `N=^1PRZ^3Tester^7` preserves player name colors. **PASS**
- `!test4s` (same command plus `;playsound sound/chat/axis/26a.wav`): same expanded values; playsound executed with no error. **PASS**
- All 11 individual custom commands (`!t_a`, `!t_d`, ... `!t_w`) produced matching values (`A=nobody^7`, `D=nobody^7`, ..., `L=H,1`, `N=^1PRZ^3Tester^7`, `S=100`, `T=60`, `W=thompson`) and all 11 individual normal chats matched (`A=nobody^2`, etc.). **PASS**

### After `/kill` (live self-kill context: last killer = last victim = own colored name)

- Normal chat: `A=nobody^2 D=^1PRZ^3Tester^2 H=nobody^2 K=^1PRZ^3Tester^2 L=H,1 N=^1PRZ^3Tester^2 P=nobody^2 R=nobody^2 S=100 T=60 W=thompson`
- `!test4` / `!test4s`: same values with `^7` restoration; `D` and `K` both expanded to `^1PRZ^3Tester^7`. **PASS**
- Genuinely dead window immediately after `/kill` (fast helper): normal chat `S=0 T=0 W=nothing`; `!test4` and `!test4s` produced the same `S=0 T=0 W=nothing` values plus refreshed `D`/`K`. **PASS**
- Dead-window individual pairs, final repeat loop (`evidence/shortcut-dead-individual-server.log`): all 11 shortcuts tested one-by-one in normal chat and custom `!t_<letter>` with matching values: A=nobody, D=^1PRZ^3Tester, H=nobody, K=^1PRZ^3Tester, L=H,1, N=^1PRZ^3Tester, P=nobody, R=nobody, S=0, T=0, W=nothing (custom restores `^7`; normal chat restores `^2`). **PASS all 11 dead-state pairs.**

### Notes on context values

- `[n]` live coloured nickname; `[l]` live location `H,1`; `[s]` live health (100 alive / 0 dead); `[t]` live ammo (60 alive / 0 dead); `[w]` live weapon (`thompson` alive / `nothing` dead); `[d]`/`[k]` updated live after `/kill`; `[a]`/`[h]`/`[p]`/`[r]` resolved to `nobody` in this isolated capture because no ammo/health/revive/target event occurred. Populated values for those four are covered by the shared unit tests and use the identical `G_FillChatShortcutValues` path as normal chat.
- `playsound` and semicolon-separated console commands worked; no errors in server/client logs.

## Remaining limits

- Runtime capture used loopback ET:Legacy 2.86.2; ET 2.60b client shortcut capture was not repeated for this fix (protocol/command behavior unchanged; unit tests cover expansion).
- Live RCON invocation of a custom command with chat-only shortcuts was unit-tested for no player context; a live RCON command test was not performed.
- Production server and 3.2.6 Stable installation were not touched.

## 3.4.0 fix package

Regenerated locally under `build/release-3.4.0-fix` from branch `parazit-3.4.0-fix` (commit `f705196`, local tag `v3.4.0-rc2`, based on `v3.4.0-rc1`):

- `parazit-3.4.0.pk3` — 345 files, SHA-256 `158d2e417945158d232008018c3188fd90c4351fa65c298c8e3bf43ac49488b3`
- `parazit-3.4.0.zip` — SHA-256 `21a3af9ce97be3066c165f7f961f3c39cf0dc7a58ac3af9dc78da9bd9f6fea8f`
- `qagame_mp_x64.dll` SHA-256 `9acb6becac66ed1397c6d44338e69996af5e5bc4f831ec26ef7233a2fec7b747`
- `qagame_mp_x86.dll` SHA-256 `aa67a7fbb4fea14b5a5ff8e3c2caa00c36e25edfd80033b4857818d732f15136`
- Full module table: `PARAZIT-3.4.0-Development-Reports/PACKAGE_CHECKSUMS_FIX.md` on the fix branch.
- Original 3.2.6 UI 46/46 entries verified in the PK3; x64/x86 CTest 22/22 PASS. The 4.0.0 local integration package was also rebuilt with these fixes.
