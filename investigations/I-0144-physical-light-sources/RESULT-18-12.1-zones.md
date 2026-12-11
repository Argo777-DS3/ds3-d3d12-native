# I-0144 result, part: 12.1 step 4's open rows, Irithyll, Snowfield and the Ariandel chapel by term

One part of [I-0144's RESULT](RESULT.md) (the index), lane A, branch `claude/a-i144-zones` from `main` `ea8ff814a` (D-0348 in); D-0350's code on
`claude/a-i144-place` (« D-0350's code and its control », the end).

The brief (the coordinator, 2026-12-08 22:08, ROADMAP 12.1 step 4): the zones still far from the original, the Ariandel chapel (step 4's
-12.7), Irithyll (`i144-r7`'s +12.4) and Snowfield (+14.3); first the level-1 mist's share (the Peak's lever under D-0348), then the lit
cumulus. The Peak bridge's base (D-0335, D-0329) is Thomas's and not touched.

Build `build-z1a` (this branch's tree, `native/` main's `ea8ff814a`; through `cache-h1`, 186 PASS, none FAIL). Figures `Read-I144Arms.py`
(RESULT-17's: each run's twelve steps of census96's ring, shot 1; the whole picture's PIL luma of 255 and its linear Rec. 709 luminance x 1000).
Sheets `evidence/I-0144/artifacts/s18-zones/` (`Make-I144ArmSheet.py`).

## The run `i144-z1` (part `zones113`, `build-z1a`), 2026-12-08 22:19 to 23:06

Thirteen launches on the ASUS borderless, census96's ring, EXIT 0, every restoration ok (`evidence/I-0144/artifacts/runs-z1.log`): Irithyll's
and Snowfield's starts (the runner's saves) and the Ariandel Chapel's bonfire (I-0139's Z60 save, added to the runner), each the original
(`113o`), the default (`113d`), without the mist (`113m`, `no-rt-fog-mist`) and without the traced fog (`113f`, `no-rt-fog`); the chapel also
with the local lights' casters as before D-0318 (`113l`, `no-rt-local-all`).

OBSERVED, the twelve steps' mean (luma / linear), the difference from the original in luma:

| place | original | default | no mist | no fog | no-rt-local-all |
|---|---|---|---|---|---|
| Irithyll | 77.7 / 105.1 | 86.8 / 123.5 (+9.0) | 82.9 / 116.8 (+5.2) | 82.9 / 116.6 (+5.2) | |
| Snowfield | 131.5 / 262.8 | 148.7 / 334.5 (+17.2) | 146.0 / 324.7 (+14.5) | 145.5 / 320.9 (+14.0) | |
| Ariandel chapel | 62.3 / 78.8 | 50.0 / 50.1 (-12.3) | 49.6 / 49.0 (-12.6) | 49.2 / 48.5 (-13.0) | 70.3 / 92.8 (+8.1) |

By step: Irithyll's default above the original at every step (+6.6 to +12.5), the mist's share 2.1 to 6.5 a step; Snowfield's +10.6 to +20.0,
the fog's share 0.9 to 5.1; the chapel's default under the original at every step (-5.9 to -20.8, steps 7 to 9 the widest), `113l` above it
at every step (+5.8 to +11.8).

The sheets (OBSERVED, by eye): the chapel (steps 3, 5, 9; the original, the default, `113l`): the default's walls and pillars by the fires
in hard shade, long dark wedges thrown up the walls from the floor (step 5: a painting's frame and the floor's debris), where the original's
and `113l`'s are lit warm and even; `113l` a little brighter than the original. Snowfield (steps 1, 5, 10; the original, the default,
`113f`): the native's snow and rocks brighter and bluer with or without the fog; the default adds bright patches of lit fog (step 5 the cave's
mouth, step 10 above the rocks) that `113f` has not.

So (INFERRED from one run an arm): the level-1 mist makes about 3.8 of Irithyll's +9.0 and 2.7 of Snowfield's +17.2 (the rest of the traced
fog 0 and 0.5); the rest is the surfaces' light, not the fog. The chapel's -12.3 is not the fog's: D-0318's casters (every surface occluding
the local lights) put the fire-lit walls in the shade, and the rule before it overshoots by 8.1.

## The run `i144-z2` (part `zones114`, `build-z1a`), 2026-12-08 23:09 to 23:45

Ten launches, census96's ring, EXIT 0, every restoration ok (`runs-z2.log`): Snowfield and Irithyll without the cover (`114c`,
`no-rt-cover-light`), without the GI's sky (`114k`, `rt-gi-no-sky`), without the sun (`114s`, `no-sun`) and without the auto exposure (`114x`,
`no-auto-exposure`); the chapel with the effect lights on the original's casters (`114e`, `rt-local-noadded-effect`) and with the three
visible emitters' families there (`114n`, `-effect`, `-source`, `-atemitter`; their row `native_rt_local_noadded` in each journal).

OBSERVED, the mean (luma / linear) and the difference from the original: Snowfield `114c` 140.3 / 295.5 (+8.8), `114k` 142.4 / 305.3 (+10.9),
`114s` 119.4 / 210.3 (-12.1), `114x` 148.7 / 334.8 (+17.2, the default's); Irithyll `114c` 81.0 / 111.3 (+3.3), `114k` 85.6 / 120.6 (+7.9),
`114s` 61.7 / 66.6 (-16.1), `114x` 86.7 / 123.6 (+9.0); the chapel `114e` 67.6 / 87.1 (+5.4), `114n` 67.5 / 87.0 (+5.3). The auto exposure's
rows (`native_auto_exposure`) hold `log2_factor` 0 and `goal_log2` 0 through the default's runs at all three places: it does not act there.

So, each term's share of the default (one run an arm; the shares are not additive by construction, their sum close here): Snowfield's +17.2,
the cover (D-0328's dose 1) 8.4, the GI's sky (D-0316) 6.3, the mist 2.7; Irithyll's +9.0, the cover 5.8, the mist 3.8, the sky 1.2. The
chapel's -12.3 is the effect lights' (its floor fires') added casters alone (17.7 of the 20.4 `no-rt-local-all` gives back); the sources' and
the emitters' add nothing more.

## The run `i144-z3` (part `zones115`, `build-z1a`), 2026-12-08 23:47 to 23:54: the candidates

Two launches, EXIT 0, restorations ok (`runs-z3.log`): Irithyll and Snowfield without the mist and with the cover at half dose (`115p`,
`no-rt-fog-mist`, `rt-cover-light-50`; the cover row's `"dose":0.5`). OBSERVED: Irithyll 79.9 / 110.5 (+2.2, the default +9.0), Snowfield
141.6 / 303.9 (+10.1, the default +17.2). The sheet (by eye): Snowfield's snow less blue-white, the bright patches of lit fog (the cave's
mouth, above the rocks) kept: they are not the mist's but the rest of the traced fog's (gone in `113f` only).

## For Thomas (the sheets `s18-zones/sheet-*-candidate.jpg`; nothing changed in the defaults)

- The Ariandel chapel: the effect lights (the floor fires) on the original's casters, the others on D-0318's (`rt-local-noadded-effect` as
  the default, everywhere or at the chapel alone): -12.3 becomes +5.4; D-0318's rule is his.
- Irithyll and Snowfield: no mist (D-0348's row for their maps, m37 and m45) and the cover at half dose there: +9.0 to +2.2, +17.2 to +10.1;
  Snowfield's rest the GI's sky (D-0316's factor of one); D-0328's dose and D-0339's mist are his.
- Not measured: the effect lights' rule in the other zones (a global default would change every fire-lit place); the cover's half dose
  elsewhere; Snowfield's lit fog patches (the fog's place reference or its sun, not split). The lit cumulus not looked at (the next thread).

Thomas's answer (2026-12-09 05:06): the recommendation, D-0350. Snowfield and the chapel read one place key (145000000, m45_00, the
mist place rows of `i144-z1`): the rows apply to the whole Painted World, the chapel included; the control measures both.

## The lit cumulus (no run; 2026-12-09)

What it is (I-0125 STUDY-SKY-PROGRAMMES §5, R6-PLAN): the cumulus pieces (`M[A]_al`, `GXFlver_ColDif_Fwd`, blended, no depth write; m30_00
`901020`, `901030`, m30_01 and m46_00 the same set) are drawn forward and lit by their draw group's lights; R6d's traced sky in the reflections
transcribes the domes and the cloud sheets, not these pieces (« Not in R6d »), and no native file names them (`native/`, grep: none).

The direct view, OBSERVED on step 4's eclipse pairs (`evidence/I-0144/artifacts/step4/pairs/highwall.png`, `lothric.png`, `build-a4a`; each
tile's top 120 rows right of the HUD, Rec. 709 luma native / original): the High Wall 60.0/60.6, 39.7/40.1, 61.9/57.7, 72.9/70.6, 54.6/51.3;
Lothric Castle 61.7/59.5, 56.3/56.2, 68.1/71.1, 46.6/42.4, 60.1/59.1; by eye (`day/highwall.png`) the clouds' shape and colour alike. So the
cumulus seen directly is within about 4 luma of the original at both zones (their light the game's forward pass's, untouched by the rays).
Left: the cumulus in a traced reflection (a water view under m30_00's, m30_01's or m46_00's sky, against the original's), the reflections'
files lane B's (12.2); its lead, if missing there, a cloud entry for the forward `ColDif_Fwd` sky pieces beside R6d's sheets.

## D-0350's code and its control (2026-12-09, branch `claude/a-i144-place`)

The code (Thomas's « Je suis ta recommandation », 05:06, then « A pour l'instant », 05:27: the rows on the whole of m37_00 and m45_00, the
chapel not told from the rest of the Painted World by the keys, Anor Londo with Irithyll): `rt_fog.h`'s `kRtFogMistPlaces` lists m37_00 and
m45_00 at none (as the Peak); `place_rules.h` (new) holds the cover's factor by place (`kRtCoverPlaces`, 0.5 at both) and the local families on the
original's casters by place (`kRtLocalNoAddedPlaces`, m45_00's effect lights), read by the view's ShadowParam keys as the mist's (area A, then B).
The frame (`scene_pass_frame.cpp`) and the collect's forward rows take the same dose (`CoverDoseAt`); the light records' families are read once a
collect. A cutscene's frame keeps the defaults (D-0328's dose 1, D-0318's split): the frame's cutscene test (13b's `rt_cutscene`, the mist's and
the hits' sun's). The ways back, a bounded run's: `rt-fog-mist.flag` (level 1 everywhere), `rt-cover-light-100.flag` (the dose 1 everywhere, its
row's `test_full`), `no-rt-local-place.flag`. Rows: `native_rt_local_place`, `native_rt_cover_light`'s `by_place`, `native_place_rules` on each
change of the view's areas, the cover's state row's `by_place` and `place_dose`. A failure of the cover's scale pipeline at the default dose drops
the places (the cover at 1 everywhere), no longer the cover. Builds `build-p1a` to `build-p1d` (186 PASS each, none FAIL).

The control, run `i144-z4` (part `zones116`, `build-p1b`: `build-p1d`'s code but the cutscene test by the frame and the comments, which no frame of
census96's ring reaches), 2026-12-09 05:42 to 06:19, nine launches on the ASUS borderless, EXIT 0, every restoration ok (`runs-z4.log`): the
default (`116d`) and the three ways back together (`116b`) at Irithyll, Snowfield, the Ariandel chapel and Anor Londo (I-0139's Z40 save, added
to the runner), Anor Londo's original (`116o`); the other originals zones113's `113o`. The journal checks (new, `I144Fog-RunChecksB.ps1`; the cover's state and either-area checks added after the first three arms,
whose journals pass them read by hand): each
`116d` took the three rows at its map block (`native_place_rules` cover 0.5, families 64 in m45, 0 in m37; the mist's place row at 255; the cover's
last state row by place, no failure, frames scaled), each `116b` none of them.

OBSERVED, census96's ring, the mean (luma / linear) and the difference from the original:

| place | original | D-0350 (`116d`) | the ways back (`116b`) | the sheets |
|---|---|---|---|---|
| Irithyll | 77.7 / 105.1 | 80.0 / 110.6 (+2.2) | 86.7 / 123.7 (+9.0) | `115p` +2.2; `113d` +9.0 |
| Snowfield | 131.5 / 262.8 | 141.6 / 303.9 (+10.1) | 148.7 / 334.6 (+17.2) | `115p` +10.1; `113d` +17.2 |
| Ariandel chapel | 62.3 / 78.8 | 67.4 / 86.1 (+5.1) | 50.3 / 50.7 (-12.0) | `114e` +5.4; `113d` -12.3 |
| Anor Londo | 102.5 / 189.1 (`116o`) | 106.1 / 200.2 (+3.5) | 111.4 / 213.2 (+8.9) | not measured before |

So: the three rows together give each sheet's figure within 0.3 (the chapel's +5.4 to +5.1 within the spread of 0.3 between `116b` and `113d`, the same settings on two builds); the ways back give
the earlier default within 0.3 (`rt-fog-mist.flag` is level 1 everywhere: the earlier default in m37 and m45 only); Snowfield's effect lights change nothing measurable there. Anor Londo, which the rows reach unmeasured, goes from
+8.9 to +3.5. The sheets (`s18-zones/sheet-chapel-d0350.jpg`, steps 3, 6, 9; `sheet-anorlondo-d0350.jpg`, steps 1, 10, 12; the original,
D-0350, before), by eye: the chapel's walls and pillars lit warm by the fires as in the original, where before they stood in hard shade; but two hard
shadows the original lacks stay, a large one across the right pillars at step 6 and a long wedge up a pillar at step 9 (both in Thomas's candidate
`114e` too; INFERRED: casters the effect lights still meet, no run splits them); Anor Londo's snow and stone a little less white than before,
nearer the original. The cover's rows ran at the RT level only (every state row `"pt":false`): D-0350 at the PT level is not measured.

A check changed (stated as D-0268 asks): the roof pre-pass's check where every keyed place has no mist (D-0348's) refused
`i144-z4-snowfield-116d-turn`'s roof_frames 5. Those frames were drawn before the view was keyed (the load's 0xFFFFFFFF, no place row: the
default's level 1), all before the fog's first state row (80 frames) and constant after. The check now refuses a count that grows after the
first state row; the chain resumed with `-Only` (which now splits a comma list) for the six arms left.

Step reviews: the first 2/3/2 (H1, the effect rule's scope beyond the chapel: put to Thomas, his « A »; H2, the runner's pattern refused
`no-rt-local-place`: fixed, the preflight checks every arm's marks; M1 the statics reviewed; M2 Anor Londo: measured here; M3 a step at a seamless
border and in cutscenes: cutscenes keep the defaults, the border left; L1 the state row; L2 noted), the second 0/2/3 (M1 the rules through
cutscenes by the keys: withdrawn, the defaults there; M2 the border: left; L1 a failed pipeline drops the places only; L2 the checks; L3 the
citation), the third 0/2/4 (M1 a map-keyed cutscene: the frame's test; M2 the checks read the cover's state; L1 comments; L2 a play session's
drop has no row past the first eight state rows: left, the rows' cap by design; L3 a frame or two at the half dose after a drop: said in the
code; L4 the checks' place test).

Left: the chapel told from the rest of m45_00 (Thomas: « on verra plus tard si on peut isoler »); the chapel's two shadows (a split run: 116d
with `no-rt-local-split`); D-0350 at the PT level (a pair at Irithyll and the chapel); a step of the cover's dose, the mist and the effect rule
at a seamless border of m37_00 or m45_00 and at a cut, not seen (a walked border, a cut's capture; or a fade as the mist's); the Effect family's
added casters in other fire-lit places (a `114e`-style census).

Reviews at the merge: the final review (main...6ebe4f86c) 0/6/10: M1 the chapel's step-6 shadow and the cause: written above; M2 the PT level,
M3 the border and the cut, M6 the Effect family elsewhere: left, in « Left », STATE and ROADMAP (Thomas's stop for the week, 2026-12-09 05:17;
weekly limit 97 %); M4 « merged » before the merge: fixed; M5 the lit cumulus on `build-a4a` before D-0339's mist: ROADMAP names the build,
the item open; L1 the checks' order, L2 the mist's way back, L3 the spread: written above; L8, L9 fixed in part; L4 the place row's sentinel,
L5 a static_assert on the factors, L6 the cutscene gate's unit test, L7 the startup row's `test_full`, L10 the tables merged: left for the
next lane A thread (no default changes). The integrity review (main...83ac646f2) 0/0/3:
L1 the roof check: its cause INFERRED (the place row comes before the first state row, so frames in flight after the keys look the same);
the chapel's `116d` (roof_frames 6, constant from its first state row) passed only under the new check too; the check no longer sees a
dispatch confined to the frames before the first state row; L2 `build-p1b` was built from the working tree before `deddab886` was
committed (its content not in git; the paths changed after it are reached only in a cutscene or on a pipeline failure, none in these runs);
L3 the spread's source: named above.