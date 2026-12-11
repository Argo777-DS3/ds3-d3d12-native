# I-0146 - The DLC arrivals held black (ROADMAP 7 step 1)

Capability: C3. Workstream 7 (R), step 1. Opened 2026-11-27 after the weekly reset (the coordinator's spawn, R in full control).

## Question

Why do twelve of the tour's 55 arrivals (all of Ariandel's, the Dreg Heap's Z66 and Z68, the Ringed City's Z69 and Z71, the base
game's Abyss Watchers; I-0139 tranche 1) hold the world black natively until the rays' arrival rule times out (6.6 to 6.8 s, the
map's instances 0), and does the original show the map at those moments? If the native lags DS3, fix it by family (D-0150); if DS3
itself has no map yet, make the native's arrival follow DS3's own state.

## Scope

Included: the arrival rule (`NativeRtArrivalStep`, R11e), the main and rays' walks' gates on the map pieces at an arrival, the
player's current hit collision and DS3's DispGroups (the visibility gate), the native admission's share of the lag, the four
named places (Ariandel, the Dreg Heap, the Ringed City, the Abyss Watchers' room past the bonfire's arch); the Dreg Heap, Vordt's
bonfire and the Pit of Hollows revisited (ROADMAP's « not revisited »).

Excluded: the gaps and the menus (E's, Thomas 2026-11-25); the lighting's level (workstream 12); the snow and the cave's floor at
Z57, seen in passing (lighting or material: recorded, not opened here).

## Inputs

- The journals `i132-r11b8-ariandel-travel`, `i132-r11b8-ringed-travel` (I-0132), the tour's `i139-t1-z*` runs and
  `journals-t1a.md`, `journals-t1b.md` (I-0139).
- NPC-CHARACTERS « Native1184 » (the DispGroups chain: no hit, no groups, the same in both modes), COLLECT-ORIGINAL-STATIC §2.
- GhidraMCP on DS3 1.15.2: `SetChrCurrentHit_14088f870`, the only writer of P+0x1AC8.
- Tools: `Run-AlphaCast` (`-VideoTravel`), this folder's `Run-I146Arrivals.ps1`, the Eta zone save.

## Hypotheses

- H1: DS3's own state: the player has no hit collision for seconds after these warps, so its DispGroups are zero and the map
  pieces fail its visibility gate in both modes; the original shows no map then either (or its own fade).
- H2: the native's admission lags DS3 (the 700 objects against 7 model intents at Ariandel).
- H3: something the native does or skips delays the hit (a collision or a map resource whose readiness the native supplies).

## Expected evidence

The rays' walk's gates during the hold (gate 3, visibility, against the admission's codes); `player_hit_change` and
`game_step_resumed` on one clock in both modes, with the native arrival row's `tick_ms`; the arrival filmed in both modes, the
two films aligned on the load's end (the game's own event, D-0299).

## Exit conditions

- Success: the cause named with its evidence, the fix written by family and reviewed, or the native shown to follow DS3.
- Refuted: neither H1 nor H2 nor H3 holds: a new question.
- Insufficient information: what the films and witnesses cannot settle, named.
- Stagnation: no new discriminating evidence after two cycles.

## Safety and human interaction

Announced live runs on the ASUS through the coordinator's slot, offline, the Eta save copy restored by hash, nothing kept.
