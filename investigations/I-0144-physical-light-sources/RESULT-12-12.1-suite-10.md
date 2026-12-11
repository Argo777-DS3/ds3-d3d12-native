# I-0144 result, part: 12.1 suite 10 (the walked border's darkening)

One part of [I-0144's RESULT](RESULT.md) (the index), lane A, branch `claude/a-i144-border` from `main` `a2d6275a3`, then
`claude/a-i144-snap` (rebased on `main` `6022e3144`).

## 12.1 suite 10: what darkens the frame at the Road's border into m31 (2026-12-07, lane A)

Suite 9's part `walkfade` (RESULT-11) found, on the walk from the Road's bonfire into m31 (the look 1040, two 3 s walks), the same
one-frame darkening of the whole frame (about 9.4 steps of 255, 43 to 34) with the mist's level stepped and faded. Two parts, the same
walk and film (`Read-I144WalkJump.py` reads them), the PC lent by the coordinator, offline, borderless on the ASUS, every save restored
by hash, no fault, EXIT 0:

- `walksnap` (`i144-ws1`, `build-s9g`, 11:25 to 11:33 Paris, one launch an arm; `evidence/I-0144/artifacts/s10-walksnap/`, its log
  `runs-ws1.log`; each run's check: a `native_shadow_state` row with the engine's area keys 131000000 both sides): OBSERVED, the same
  drop in every arm: the default (46.1 at 15 s, 32.5 at 16 s, during the second walk's start, so not caught by the still-camera filter),
  the traced fog off (`no-rt-fog`: 43.26 to 33.87 between two frames at 16.05 s, the camera still) and the fog's place reference off
  (`no-rt-fog-place`: 43.14 to 33.96 at 15.58 s). INFERRED: not the traced fog (neither its mist, its place reference nor the rest of it).
- `walkorig` (`i144-wo1`, the original renderer, `Reference`, 11:34 to 11:40, two launches; `s10-walkorig/`, `runs-wo1.log`): OBSERVED, no
  jump at a still camera in either launch (the largest 0.61 and 0.47); the whole frame goes down smoothly, about 59 at 12 s, 50.9 and
  50.6 at 14 s, 49.2 and 48.8 at 15 s, 47.2 and 46.2 at 16 s, 46.5 from 19 s on (`walkfade-curves.png`: one bright single frame near
  12 s in both, apart). INFERRED: the game blends this border's change over a few seconds (the engine's area keys A, B and their weight,
  `native_shadow_state`'s fifth value, growing from 0 after the change); the native renderer applies some term of the view's area at
  once, a defect of ours, uniform over the frame (the three thirds alike).

Read, not yet tested: the native exposure follows the blend (`native_auto_exposure`'s `area_exposure` 2.3, 2.217, 2.2; `native_yebis_tonemap`'s
exposure drifting by 0.001 a row): not it. Candidates where the view's keys are read with A alone or without the weight (to test one at a
time, each with its test flag or by reading the code): the traced sun's record (`10_options_and_passes.inc`, the shadow state's
`keys{key[0],key[1],key[0],key[1]}` for `ShadowSunDirection`), the scene's light sets (`07_scene_lighting.inc`: the registered sets'
entries keep one key each, the engine's blended entries being natively empty), the sets' fills and GB4's ambient under the cover (D-0328).

- `walkterms` (`build-s9g`, one candidate off an arm; `evidence/I-0144/artifacts/s10-walkterms/`, logs `runs-wt1.log`, `runs-wt2.log`):
  `i144-wt1` 11:42 to 11:45 (`no-sun`, then a refusal before the second launch: `no-ambient` and `no-light-fill` are no flag of the
  module, the arms rewritten), `i144-wt2` 11:46 to 11:57 (`rt-gi-no-ambient`, `rt-gi-no-sky`, `no-rt-cover-light`, `no-auto-exposure`), no
  fault, EXIT 0. OBSERVED, the whole frame at 15 s and 16 s (and 20 s): `no-sun` 30.0, 17.7 (17.5); `rt-gi-no-ambient` 44.5, 32.2 (30.8);
  `rt-gi-no-sky` 44.4, 32.6 (30.6); `no-rt-cover-light` 24.9, 9.5 (9.5); `no-auto-exposure` a jump of 9.08 between two frames at 14.85 s
  (42.9 to 34.1, then 31.8). INFERRED: none of the five is the term; the jump's share grows as light is removed (the one-frame jump over the level
  before it, the films' all-frames curves: 20 % in the default `i144-ws1`, 28 % without the sun, 29 % without the cover's light; the
  integrity review's L1, the first figures having mixed two measures), which fits a term that scales the whole picture, or the light left (the local
  lights, GB4's baked ambient, the emissive), rather than one light term. Next (a fresh thread): the post chain's and the area
  exposure's inputs per frame at the border (a journal row each frame for a few seconds around the place change: the tone map's
  keys and ratio, our chain's exposure, grading and its gparam keys), then the term's blend with the engine's weight behind a test
  flag, a sheet against `walkorig`.

## The term found: the colour grading's LUT at the fade's end (2026-12-07, lane A, branch `claude/a-i144-snap`)

- OBSERVED, the journals of the walks (`native_yebis_globals`, a row a collect; `Read-I144FadeTime.py <run>`, the mapping to the film
  by `native_frame_times`' `tick_ms` against `keys.clock.json`): the view's ColorGrading keys fade from 133000000 to
  131000000 over about 105 collects (the weight 0.009 a collect), and the jump of the whole frame comes at the fade's end in each run
  whose fade time differs: `i144-ws1` default fade 11.25 to 15.52 s, jump 15.02 s; `nofog` 13.06 to 16.18 s, jump 16.05 s; `noplace`
  12.26 to 15.74 s, jump 15.58 s; `i144-wt2` `no-auto-exposure` 11.27 to 15.37 s, jump 14.85 s (the mapping's offset 0.1 to
  0.6 s, INFERRED the film starting after its clock). The exposure follows the weight (2.3 to 2.2); the blended ColorGrading words are
  `[1, 2, 2, 1, w]` during the fade (word 1 m33's LutSourceId 2, word 2 the fade's « from » id, word 3 the « to » id, word 4 the
  weight), `[1, 1, 1, 1, 0]` after it.
- READ (GhidraMCP, 2026-12-07): `FUN_14021C150` writes those words and three names (A's prefix for words 1 and 2, B's for word 3);
  `FUN_1400E5110` copies the grading's volume from the frame block's textures `+0x358` and `+0x360` (either one standing for both when
  the other is null) with the compute at `post+0x2298` when `0 < [144962238] < 1`, `post+0x2288` otherwise, the weight at offset 48 of
  its constants; the programme cache's `gxposteffect__LutBlend2DTo3DCs` (disassembled with `Read-Dxbc.ps1`) loads t0 and t1 and
  stores `t0 + g_csBlend.x (t1 - t0)`. INFERRED (the copy of the block's two texture words into `+0x358` and `+0x360` not traced):
  the original blends m33's strip toward m31's over the fade; the native draws word 1's strip, m33's until the weight reaches 1, then
  m31's at once (W10-NATIVE-PASSES 12 « Not done » named it). INFERRED: this is the border's jump (its time, the whole frame alike,
  the share growing as light is removed: a LUT bends the picture after the light).
- Built behind `grading-lut-blend.flag` (12 `NativeGradingLutBlend`): the collect keeps both ends' bank sources, the prepare names
  word 2's strip with A's prefix and word 3's with B's and, while `0 < w < 1`, hands both and the weight to our pass, whose
  `cs_lut_blend` (post_tone.hlsl) writes `A + w (B - A)` into the volume (rows `native_grading_blend`, `native_grading_frame`'s
  `blends`). The unit test's case 1b: two weights against the CPU's `A + w (B - A)`, then a copy after the blend.
  The run and its sheet: below.

### Its step review and the blend run (part `walkblend`, 2026-12-07)

- Step review (`step-reviewer`, `7057ba211..9a12f6ea7`): High 1, Medium 3, Low 4, all fixed in one commit (I-0144 « the step review
  answered »): H1 the unit test's format string cut by a newline (the build would have failed); M1 either end of the fade now serves
  before word 1's lookup (a fade whose « from » strip is missing drew no grading); M2 the stage's views written again on a change of
  the pair, not of the weight (a heap a frame during the fade); M3 the run's check requires a row blending two distinct strips found
  at both ends, and a single end is now copied, not « blended » with itself; L1 a `native_grading_blends` row at the end of each
  stretch of blending frames (the periodic row's phase could miss them); L2 one bank lookup; L3 the row's statics named and listed in
  `thread-affinity-allow.json`; L4 the comment.
- Build `build-s10a` (complete, a new object cache `cache-s10`): the unit test's case 1b, the largest difference from
  `A + w (B - A)` 2.98e-08 at w = 0.25 and 3.33e-08 at 0.618, then the copy after the blend exact; every post tone stage case PASS.
- `walkblend` (`i144-wb1`, 12:33 to 12:45, before D-0344: « the default » below is the then-default, the LUT switch, now
  `no-grading-lut-blend`; « the flag » the opt-in blend, now play's default; alternated, two each; `evidence/I-0144/artifacts/s10-walkblend/`,
  `runs-wb1.log`), no fault, EXIT 0, each save restored by hash. OBSERVED: each flag arm a `native_grading_blend` row
  `m33_00_CGrading0002 > m31_00_CGrading0001` blended, found at both ends, 103 volumes; the default arms no row, no volume.
  The films (`Read-I144WalkJump.py`, `walkfade.json`): the default arms' largest still jump 9.30 (15.68 s) and 9.34 (17.50 s), the whole
  frame 43.0 to 33.7 between two frames as in suite 10's walks; the flag arms' 0.90 and 0.15 (the still jump; over every frame of 10 to 20 s, the camera walking: 0.74 and 0.66, against 9.30
  and 9.34), the whole frame going down over the
  fade (`lut-2`, fade 11.45 to 15.67 s: 46.6, 38.3, 36.0, 33.7, 31.6 at 12 to 16 s), as the original's (`walkorig`: 52.9, 50.9, 49.2,
  47.2 at 13 to 16 s). After the fade both arms settle at the same level (31.1 to 31.2 from 20 s).
- INFERRED: the border's one-frame darkening was the grading's LUT switch; with the blend it follows the engine's fade over about
  4 s, as in the original. Not this term: the original's frame stays brighter on both sides of the border (about 47 against 31 after
  it), in the default and the flag alike.
- The sheet (`Make-I144BlendSheet.py`): `s10-blend-sheet.jpg` (the first launches, 11.5 to 16.75 s) and `s10-blend-sheet2.jpg` (the
  second, 13 to 17.5 s): the default, the flag and the original, a frame every 0.75 s, under them the three whole-frame curves.
  Thomas, 12:50 (« Oui vas y », D-0344): the blend is play's default, `no-grading-lut-blend.flag` the way back (the LUT switch), the
  opt-in flag retired (refused with a row); part `walkblend` now runs the default against `no-grading-lut-blend`.

### The default (D-0344), its control run and the reviews at the merge (2026-12-07)

- D-0344 (Thomas, 12:50): the blend play's default, `no-grading-lut-blend.flag` the way back, `grading-lut-blend.flag` refused with a
  row at startup. Its step review (`step-reviewer`, `ec3ddd2ce..0e0b34f98`): Low 4 (a comment, the retired flag's row only when the
  grading was collected, this part's « default » of `i144-wb1`, STATE's « merged »), all fixed (`26dcc7c92`).
- Builds (complete): `build-s10b` (`0e0b34f98`), `build-s10c` (`26dcc7c92`), `build-s10d` (the final review's fixes), the unit tests
  PASS (case 1b 2.98e-08 and 3.33e-08 in each).
- `walkblend` on `build-s10c` (`i144-wb2`, 13:11 to 13:23, the default against `no-grading-lut-blend`, two each; `s10-walkblend/runs-wb2.log`,
  `s10-walkblend2/walkfade.json`), no fault, EXIT 0, each save restored by hash. OBSERVED: the default arms blended
  `m33_00_CGrading0002 > m31_00_CGrading0001` (100 volumes each), largest still jumps 0.15 and 0.26 (over every frame of 10 to 20 s: 0.92 and 1.06); the way-back arms no blend row,
  jumps 9.28 (15.93 s) and 9.21 (14.92 s), each at its fade's end (16.53 s and 15.45 s, `Read-I144FadeTime.py`, the offset as above).
- Final review (`final-reviewer`, `main...26dcc7c92`): High 0, Medium 1, Low 9. M1 (a blend after a frame without a LUT that wrote a
  fresh heap read an empty table: a black volume until the fade's end) fixed: the heap is written again when its table lacks the pair
  (`blend_table_`), a unit case (blend, a frame without a LUT moving the scene's generation, the same pair at a new weight). L1 STATE,
  L2 these records and the index, L3 IN-FORCE's size, L4 W10's « Not done », L5 and L9 comments, L6 the blend's views only when its
  pipeline is open, L7 the checks' comments, L8 `Read-I144FadeTime.py` (the grading word, no crash without a fade; its timings
  unchanged) fixed. Not changed: `no-grading-lut-blend.flag` read in play as in a bounded run (D-0344's way back, Thomas's to narrow).
  This part's first step review read `7057ba211..9a12f6ea7`, before the branch's rebase (`45aa1e7ec..4809e65a9` now).
- Integrity review (`integrity-reviewer`, `main...5c56882e9`): High 0, Medium 0, Low 4: L1 the shares by one measure, L2 the jumps
  over every frame besides the still ones, L3 the offset 0.1 to 0.6 s (its cause INFERRED), fixed above; L4 the final review's M1
  fix and its step review's L1 (`5c56882e9`) are unit-tested (`build-s10d`: the fresh-heap case 3.87e-08; `build-s10e`) but no walk ran
  on them before the merge; after it, below.
- Merged (`01a7a4f8e`, 13:50), `build-s10e` (`5c56882e9`) and the launcher's rebuild 186 PASS each, the start check passed (13:52).
  `walkblend` on the launcher's build (`i144-wb3`, 13:52 to 14:04, `s10-walkblend3/`), no fault, EXIT 0, each save restored: the default
  arms blended (101 and 99 volumes), the largest change between two frames over 10 to 20 s 0.78 and 0.89; the way-back arms 9.28 and 9.24.
- Disk rotation after the merge (D-0260): 2.0 GB removed (six build folders older than 48 h), 90.7 GB free on C: (under 100 GB: more is Thomas's call).
