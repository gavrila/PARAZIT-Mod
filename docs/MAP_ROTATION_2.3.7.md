# Advanced Map Rotation 2.3.7

## V1 — Population-aware rotation

V1 adds opt-in objective-mode population-aware fallback rotation: count connected human Axis/Allies players at match exit, choose the small or large administrator map list, select the next valid map in list order (wrap to first), exclude current map and configured voting exclusions, validate BSPs, preserve a valid map-vote winner and fall back to original nextmap if no eligible map exists. Build and runtime validation pending.

## Configuration

```cfg
set g_parazitRotation "0"
set g_parazitRotationThreshold "12"
set g_parazitRotationSmallMaps ""
set g_parazitRotationLargeMaps ""
```

Set rotation to 1 and populate both whitespace-separated map lists with installed objective maps. Below threshold selects small maps; at or above selects large maps. Threshold is clamped to 1–MAX_CLIENTS. Bots, spectators and connecting clients are excluded. Lists are ordered; if current map is absent, the first valid map is selected. If current map is present, selection starts after it and wraps. Existing configurations remain disabled. The original nextmap is not rewritten. Campaign and LMS are unchanged. Voting candidates are not yet population-filtered; a valid vote winner takes priority.

## Validation checklist

Disabled behavior, below/equal/above threshold, bots and spectators, invalid and missing maps, current map, wrap, empty lists, vote winner priority, no-vote fallback, campaign and LMS, dedicated server and client testing.

## 2.4.0 population rules

Set `g_parazitRotationLimits` to space-separated `map:min-max` entries, such as
`oasis:0-16 goldrush:8-24`. Both bounds include connected human Axis and Allies
players. A map with no valid matching entry has no additional population limit.
The first valid entry for a map takes precedence.

Set `g_parazitRotationFilterVotes` to `1` to apply the limits and the selected
rotation pool when objective voting begins. The voting allowlist and exclusions
still apply. An empty rotation pool leaves the voting allowlist in use. If fewer
than two maps qualify, rotation handles the transition using the normal fallback.

## 2.4.1 dynamic bots and team balance

Set `g_parazitBotTarget` to the desired total number of playing clients in
objective mode. The server adds Omni-Bot players to the smaller team when
space permits. It removes its own `PRZ-Fill-00` through `PRZ-Fill-99` bots when
the target is exceeded or a reserved connection slot is needed. Keep that
name range for managed bots. Manual bots count toward the target.
`g_parazitBotReserve` sets the number of open connection slots to preserve.
Omni-Bot needs to be loaded, and `0` leaves bot management to the administrator.

Set `g_parazitTeamBalance` to `1` for warmup balancing or `2` to also consider
players already in limbo during a live match. The server moves at most one
eligible human per check when teams differ by at least two humans. It respects
target-team locks and balance immunity. Both controls default to off.

## 2.4.5 scheduling, popularity, and roster settings

| Setting | Default | Values |
| --- | --- | --- |
| `g_parazitRotationHours` | Empty | Space-separated `map:open-close`, using server-local hours `0`–`23`. Opening is inclusive and closing is exclusive. A range such as `18-06` wraps across midnight. Equal hours allow all day. |
| `g_parazitRotationMinAge` | `0` | `0`–`12` recent maps to exclude from automatic rotation. MapVote retains its own age setting. |
| `g_parazitRotationWeights` | Empty | Space-separated `map:weight` entries with weights `1`–`100`. A map without a configured weight starts at `1`. |
| `g_parazitRotationPopularity` | `0` | `1` adds up to 100 persisted MapVote ballots to each map's selection weight. |
| `g_parazitBotMaps` | Empty | Space-separated `map:target` or `map:target:difficulty` overrides. Targets use `0`–`64` and remain subject to human slot reservations. |
| `g_parazitBotDifficulty` | `0` | `0` leaves Omni-Bot settings as configured. `1`–`6` applies the Omni-Bot runtime difficulty command. |
| `g_parazitBalanceCountBots` | `0` | Use `1` to count bots in team populations. Only humans are candidates for an automatic team move. |
| `g_parazitBalanceThreshold` | `2` | Population difference required for a move, clamped to `2`–`64`. |
| `g_parazitBalanceSkill` | `0` | Warmup skill balancing threshold, `0`–`100`. A nonzero value enables a pair swap when two equally populated human teams can improve their average K/D score. Uses recorded lifetime kills and deaths when available, otherwise the round counters. |

Managed bots fill the least represented class on the selected team. When vote
filtering is enabled, the chosen population pool, per-map limits, and time
windows apply to the MapVote candidate list. A valid vote winner still takes
precedence over the automatic rotation. With no eligible map, the original
next-map command remains the fallback.
