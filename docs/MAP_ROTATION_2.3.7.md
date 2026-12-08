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

## Planned

V2 per-map population limits; V3 dynamic bots; V4 team balance; V5 voting integration; V6 final validation.
