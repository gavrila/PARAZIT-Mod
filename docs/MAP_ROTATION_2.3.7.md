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
