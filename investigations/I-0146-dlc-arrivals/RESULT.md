# I-0146 result: the DLC arrivals

## Conclusion

Complete (tranche 1, 2026-11-27). OBSERVED: at the DLC arrivals the black frames are DS3's own loading screen, up in both modes;
the map is drawn at the first world frame after the load in both modes (Rope Bridge Cave, Ringed Inner Wall). The native's arrival
rule timed out during DS3's load (2.1 to 2.3 s before its end, map 0): its clock started at the arrival's fourth judged frame,
which came early, and ran while DS3's world update gate was not called. Fixed: the timeout counts only the time the gate is called
(« The fix »). With the reviewed form (`r146g`, run `i146-c`) the two arrivals the tour had timed out (Z66 in the Dreg Heap, Z68 in
the Ringed City), Vordt's bonfire and the Pit of Hollows are all released `ready` with their map (525 to 3,794 map instances) 250 to 313 ms after the load's end; with the
first form (`r146b`) Rope Bridge Cave and Abyss Watchers likewise (359 and 282 ms). H1 (a null hit) and H2 (the native admission)
refuted, H3 not needed: the native followed DS3; only its rule's clock did not. Abyss Watchers' room past the arch is not an
arrival matter: its geometry is there natively, unlit (workstream 12's ambient; gap list row 4).

## Evidence

- **The old journals, read again** (`i132-r11b8-ariandel-travel`, `i132-r11b8-ringed-travel`, `i139-t1-z57`, `z23`, `z66`): during
  the hold the rays' walk refuses the map pieces at gate 3, DS3's visibility words (D03050, 64F000 on E+0x39C, 619800; the
  DispGroups): Ariandel 683 pieces, the Ringed City 1,815 (`native_rt_walk` call 5400, `gates {"3": ...}`), against gate 0 (passed)
  before and after. The « 700 objects, 7 model intents » of the main walk at Ariandel are the same refusals (the walk counts the
  visited entities, gate 3 included). Not the native admission (H2 refuted).
- **Run `i146-a`** (2026-11-27 05:18 onward, the ASUS, offline, Eta's copy restored by hash, build `r146a` = `f866817ee` with the
  `player_hit_change` witness and the arrival row's `tick_ms`; `evidence/I-0146/runs-a.log`; films `travel.mp4` at 30 frames/s):
  - Rope Bridge Cave natively: arrival 2 from tick 14,730,437 (its row's tick less its `ms`), `timeout` at 14,737,218 (6,781 ms,
    map 0, 298 frames held in this arrival: the row's `held_total` is cumulative, less the first arrival's); `game_step_resumed`
    (the gate back after a 9,291 ms gap) at 14,739,500, **2.3 s after the timeout**. The gate stopped 228 ms before the arrival
    began (0.22 to 0.25 s on all eight loads timed in `i146-a` to `c`). The original: the same load, 9,201 ms.
  - The films aligned on the load's end (the game's own event, D-0299). The journal's `tick_ms` is GetTickCount64 and
    `travel.clock.json`'s `qpc_ms` the performance counter; GetTickCount64 runs 446 to 459 ms behind it on this PC
    (`clock-check/clocks-output.txt`, the same boot as the runs: −446 ms at 07:50), and gdigrab's first frame
    comes 69 to 85 ms after `qpc_ms` (its `travel.ffmpeg.txt`): the load ends 23.94 s into the native film, 23.83 s into the
    original's (the final review's measure, `evidence/I-0146/clock-check/`). Both films show DS3's loading screen (an item's
    description) up to its fade, then the cave with its map at the first world frame (`sheets/z57-{nat,orig}-t18.4/18.5.png`,
    `z57-{nat,orig}-fine.png`); the fade-out to fade-in spacing is the same in both (0.43 to 0.47 s, the films' mean level).
  - `player_hit_change`: the player and its hit (P+0x1AC8, written only by `SetChrCurrentHit_14088f870`) present at every world
    step from the first, in both modes (the witness samples inside the gate, so not during the load): H1's mechanism (a null hit at
    the world's return) refuted; the DispGroups stay zero while the gate is stopped (INFERRED: not sampled during the load).
- **The Ringed City** (Ringed Inner Wall, same run): natively `timeout` at 15,113,187 (6,703 ms, map 0, 5 frames held in this
  arrival), `game_step_resumed` 2,063 ms later (a 9,006 ms gap), then a second, 1,115 ms gap right after (15,116,515); the
  original's load 8,951 ms, one gap. Both films (`sheets/z69-nat-fine.png`, `z69-nat-after.png`, `z69-orig-after.png`): the loading
  screen, its fade, the hall with its map at the first world frame. The native's loading screen stays about 1 s longer after the
  gate resumes (the second gap): seen, not opened.
- **The tour's loads** (`game_step_resumed` in the 55 `i139-t1-z*-nat` journals): the twelve timed-out arrivals loaded in 6,870 to
  9,463 ms (Ariandel's seven, Z66, Z68, Z69, Z71, Z23); of the other 43, seven loaded as long (Z29 7,201, Z34 7,484, Z36 7,080,
  Z38 9,022, Z39 7,662, Z40 9,655, Z41 9,588) and were released `ready` about 255 to 470 ms after their load's end (their `ms`
  against the gap and the 0.23 s order), holding 9 to 15 frames each. Among the twelve, seven held about 300 frames in the
  arrival (main-view frames judged under the loading screen) and five, Z60, Z61, Z68, Z69 and Z71, 5 to 10: their clock started on
  the frames in flight at the arrival and ran through the load all the same. Why the seven long loads' clocks did not start early
  (no per-frame row in those journals) was not read; the fix makes the rule indifferent to both cases.
- **Run `i146-b`** (05:35 to 05:46, build `r146b`, built at 05:35 from the first form, committed after as `671b47e3d`;
  `runs-b.log`; Rope Bridge Cave natively; Abyss Watchers in both modes with `-LookSweep 4,-300,2`): Rope Bridge Cave's arrival 2
  `ready`, 9,359 ms, 3,417 instances (3,423 map), `clock_restarts` 0, 0.36 s after `game_step_resumed` (a 9,246 ms gap); in its
  film the release falls inside the loading screen's fade-out (24.23 to 24.67 s, the release at 24.40 s; the final review's
  measure) and the cave appears as in `i146-a`: no black world frame added. Abyss Watchers natively `ready`, 8,188 ms, 1,037
  instances (1,041 map), 0.28 s after the gate resumed (8,139 ms gap); the original's load 7,283 ms.
- **Run `i146-c`** (07:06 to 07:19, build `r146g` = `b84e4cb64`, natively, `runs-c.log`): every arrival `ready`, `clock_pauses`
  0. Within the Earthen Peak Ruins (Z66, a tour timeout): 2,633 map instances, 250 ms after its 6,849 ms load; Mausoleum Lookout
  (Z68, a tour timeout, 14 frames held): 3,794, 297 ms after 8,677 ms; Vordt's bonfire: 744, 313 ms after 5,722 ms; the Pit of
  Hollows: 525, 265 ms after 3,227 ms; these four rows' `running_ms` 235 to 266 (the runs' first arrivals, at the save's load,
  110 to 438).
- **Abyss Watchers' room past the bonfire's arch** (`sheets/z23-arrive-pair.png`, `z23-arch-pair.png`, `z23-sweep.png`): natively
  dark on every shot of the 8 s sweep, its inner arches and the objects at its foot visible once the picture is brightened (the
  geometry drawn, unlit); the original shows it under a cool grey light, with grass tufts on the floor that the native lacks (seen
  on the sheets, not measured). The same cool light is missing at Rope Bridge Cave
  (the original's floor snow-white, natively dark rock) and Ringed Inner Wall: recorded in the gap list's row 4 (workstream 12,
  the ambient; I-0140 `STUDY-ALL-GAPS.md`), row 7 closed by this investigation.

## The fix (tranche 1)

`NativeRtArrivalStep` (`12_scene_collect.inc`): the timeout's 5 s (within one interval) count only the time DS3's world update
gate (8FA3E0, `world_gate_calls`, once a frame from MoveMapStep) is called: from the arrival's fourth judged frame, the sum of the
intervals of 1 s or less between walks that saw it called; a longer interval is a stop (`clock_pauses`; the row's `running_ms` the
sum). A `backstop` releases a lit arrival 60 s after both the gate's first call since the arrival and its first lit frame; before
that call the world is in DS3's load (on the eight loads timed, `i146-a` to `c`, the gate stopped 0.22 to 0.25 s before the
arrival began), held while that load lasts; `absolute` releases a lit arrival 300 s after it began and 5 s at least after its
first lit frame, whatever the gate does; frames never judged keep the fatal close
as before. The `ready` rule (served, steady, the map's pieces walked) is unchanged. Commits `671b47e3d` (`r146b`, run `i146-b`: a 250 ms running window, the clock restarted at a
stop, `clock_restarts` in its row), then the step reviews' answers (« Step review »).

## Step review

Fresh Opus, high, on `f866817ee^..671b47e3d` (the code only):
- **High H1**: the 60 s backstop from the arrival's start would release before the fatal close could fire (frames never judged:
  the world shown unlit for ever instead of the close). Fixed: the backstop needs a frame judged lit, the fatal close keeps the
  never-judged case.
- **Low L1**: the backstop counted the load. Fixed: 60 s since the world last stepped (from the arrival only if it never did).
- **Low L2**: a restart threw the clock away, so repeated short stops could hold a late arrival up to the backstop; `kSteadyMs`
  reused for the running window. Fixed: the clock pauses and banks its time; `kRunningMs` of its own.
- **Low L3**: comments contradicted by the code or the run (the header's « at most 5 s », the fatal's « a loading screen never
  counts », the witness's null-hit mechanism stated as fact). Fixed.
- **Low L4**: the row's widest case above its 360 bytes. Fixed: 448.

Its re-review (fresh Opus, high, `671b47e3d..5a0385540`): no High.
- **Medium M1**: the backstop still counted a load from the arrival's start (the world stops about 0.2 s before an arrival
  begins), so a load of a minute or more with judged frames would be released with no map; the first answer's « L1 fixed » was
  not what the code did. Fixed: the backstop needs a step seen since the arrival; until then the world is in DS3's load and held.
- **Low L1**: each pause banked up to about 0.45 s of stopped time (the 250 ms window and a walk). Fixed: banked up to the last
  step seen.
- **Low L2**: a comment named `clock_pauses` as the banked time; the row could not show the counted time. Fixed: the comment,
  and `running_ms` in the row (buffer 512).
- **Low L3**: « the main view's frames go on being judged » under DS3's loading screen stated in general; « stepped within the
  last 250 ms » where it is a step seen by a walk. Fixed.
- **Low L4**: the answered code not run. Its run is run 2.

Its third review (fresh Opus, high, `5a0385540..dd11fb8c0`): no High or Medium.
- **L1**: the live count ran to now while a pause banked only to the last step (a timeout possible within 250 ms of a stop).
  **L2**: a lone step banked nothing and restarted the backstop, so steps 300 ms or more apart could hold a lit arrival without
  bound. **L3**: « until its first step the world is in DS3's load » rested on one timed load. **L4**: « first judged frame »
  where the code takes the fourth. **L5**: the RESULT behind the code. Fixed together: the clock rewritten as the sum of step
  intervals of 1 s or less (no window, no bank), the backstop 60 s after the first step since the arrival (bounded whatever the
  cadence), the stop-before-arrival order timed on four loads (above), the comments and this section rewritten.

Its fourth review (fresh Opus, high, `dd11fb8c0..67c8c6e91`): no High or Medium. **L1**: the counter counts the gate's calls,
whatever its `running` argument (cleared by DS3 in Remo cutscenes and event holds), not « the world update running »: the
comments now say so; whether an arrival straight into a cutscene or an event hold needs the `running` flag is left open
(« Uncertainty »). **L2**: lit set after the step accounting (up to 1 s before lit counted): no time before the lit walk is counted. **L3**: the header's « at most 5 s » (5 s within one interval) and « its steps' intervals » (between walks): reworded.
**L4**: the 1 s threshold 11 % under the Ringed City's 1.1 s stop: stated in the comment and « Uncertainty ». **L5**: the backstop
could fire on the first lit walk: now 60 s after both the first call and the first lit frame. **L6**: the conclusion ahead of the
code: rewritten (the current form runs on run 2).

Its fifth review (fresh Opus, high, `67c8c6e91..41679cf86`): no High or Medium. **L1**: moving the open interval's start to the
lit walk tested the 1 s stop on the trimmed span (a 1.6 s stop could count 0.8 s). Fixed: the interval is tested whole and counted
from the lit walk only. **L2**: « the first interval starts at the lit walk » is false when no call came before lit: reworded.

## Uncertainty / unresolved questions

- Ringed Inner Wall (Z69) not rerun with any fixed form: its 1.1 s stop after the load, the one the 1 s threshold was set against,
  is untested by the rule (Z68, in the Ringed City too, passed with `r146g`, `clock_pauses` 0). Rope Bridge Cave (Z57) ran with the
  first form only (`r146b`). The Shared Grave (Z71) and Ariandel's other six arrivals not rerun: the same family (a lit arrival
  whose clock ran through a long load), both of its cases covered by the rerun arrivals (Z66, about 300 frames held; Z68, 14).
- The merged form (`r146i`: the `absolute` bound, the `ReadAcquire64` read) was not run on an arrival series: its changes act only
  past 300 s or on the counter's read; the start check after the merge goes through one arrival with it.
- The rule counts the gate's calls, not its `running` argument: an arrival straight into a Remo cutscene or an event hold (the
  gate called, the update not armed) would count; not seen at the tour's arrivals, not tested.
- The 1 s threshold between a slow frame and a stop rests on one measured stop (1.1 s); a stop of 1 s or less counts as running.
- The native's longer loading screen at the Ringed City (the second gap of 1.1 s after the load): not opened.

## Artifacts produced or modified

- `native/frame/game_bootstrap/04_updates_and_test_tools.inc`: `player_hit_change` (Reference mode, or `update-observe.flag`).
- `native/frame/game_bootstrap/12_scene_collect.inc`: the arrival rule's clock, `backstop` and `absolute`; the row's `tick_ms`,
  `running_ms`, `clock_pauses`.
- `Run-I146Arrivals.ps1`: the arrivals filmed in both modes.

## Reviews at the merge

Final review (fresh Opus, xhigh, `main...e4c61dede`): no High.
- **M1**: the films aligned on two clocks taken as one (GetTickCount64 against the performance counter, 446 to 459 ms apart on this
  PC, and gdigrab's start 69 to 85 ms later): the load-end times corrected (23.94 and 23.83 s); the fade measured on the films'
  mean level (`evidence/I-0146/clock-check/`); the conclusion holds.
- **M2**: `held_total` is cumulative, reported per arrival; five of the twelve timeouts held 5 to 10 frames (the clock started on
  the frames in flight): « Evidence » and the code's comments rewritten with both cases.
- **M3**: the gap list's row 7 still open and the side findings only in chat: row 7 closed, the unlit room and Z57's floor in
  row 4 (workstream 12).
- **L1**: a lit arrival whose gate is never called again was held without bound: a 300 s bound from the arrival added (code).
  **L2**: the hit not sampled during the load: said. **L3**: numbers (the tour's release delays, Z35 and Z37 not « as long »,
  313 ms, 3,417 instances): corrected. **L4**: I-0141's status: its `status.json` closed with the index. **L5**: STATE's branch
  and « Updated » lines: rewritten at the merge's checkpoint. **L6**: the counter read with `ReadAcquire64`; the header's broken
  line joined. **L7**: `r146b` built before `671b47e3d` was committed: said. **L8**: « held … in both modes »
  reworded; I-0145's heading date kept (the clips are of 2026-11-26 05:15, the line added on 11-27).

Its step review (fresh Opus, high, `e4c61dede..8d492b211`, the code): no High or Medium. **L1**: the 300 s bound counted from the
arrival, so an arrival first lit past 300 s was released at that frame with map 0. Fixed: 5 s at least after the first lit frame.
**L2**: the comment said a world whose gate is not called is in DS3's load, then gave the bound's reason as a stop for another
reason. Fixed: « has been, on every load timed », and L1's own wording. **L3**: both bounds logged `backstop`. Fixed: the 300 s
bound logs `absolute`. **L4**: « The fix » said four loads, 228 to 246 ms: now the eight, 0.22 to 0.25 s. **L5**: one plain
volatile read of the counter left for a log row (`02_frame_lifecycle.inc`): left, atomic on x64 MSVC and only logged. The fixes
built as `r146i` (exit 0, unit tests passed). Its review (fresh Opus, high, `8d492b211..8c8d02bfc`): no High or Medium. **L1**: the
header still said flatly that until the gate's first call the world is in DS3's load, against the body's hedged form and
`absolute`'s reason. Fixed: « on every load timed ». **L2**: « 5 s after its first lit frame » is from the first lit walk: reworded.
Both are comments only (the binary unchanged, clangd's check clean), not rebuilt.

Integrity review (fresh Opus, `main...8d492b211`, with this RESULT): no High; the judge untouched, no scene case, no work cut
during a measure, the RESULT's numbers recomputed from the journals. **Medium**: Z69 never run with a fixed form though its stop
set the 1 s threshold, and Z57 with the first form only: said in « Uncertainty ». **L1**: Z68 is a Ringed City arrival, not the
Dreg Heap's: corrected. **L2**: the merged form not run: said in « Uncertainty » (the start check runs it through one arrival).
**L3**: the clocks' offset not on file: `clock-check/clocks-output.txt` (GetTickCount64 446 ms behind the performance counter, the
sign the film times assume). **L4**: Abyss Watchers' YAVG figures without a measure: removed. **L5**: 1,041 is the `map` field
(1,037 instances); `running_ms` 235 to 266 for the second arrivals only: corrected. **L6**: the two load-order figures: one
statement now (the eight loads).

After the merge (`8f385cce3`, 2026-11-27 08:08 to 08:20): the launcher rebuilt (194 unit tests passed), the start check `passed`
(its arrival `ready` in 2,922 ms, the save restored; `evidence/I-0146/start-check-8f385cce3.log`); `Clear-DiskCache -Apply`: 999 files,
0.6 GB (three build folders older than 48 h), 455 GB free.
