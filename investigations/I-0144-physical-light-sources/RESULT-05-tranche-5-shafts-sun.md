# I-0144 result, part: tranche 5, the shafts, the sun and the sky (5c to 5j), the fog's cost

One part of [I-0144's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane A): the conclusion, the
evidence, the uncertainty and the artifacts stay in the index; the text below is moved unchanged.

## Tranche 5d: the traced shafts, the near medium (2026-11-30, a fresh thread, branch `claude/pensive-diffie-7e7562`)

**Goal** (Thomas, 11:29, `cmsg_01WS3kM3ZoUH1zM6HanT1et68k8qb972X82XjBUAh17W7c`): the shafts the traced fog draws, physical, no artifice;
design in [DESIGN-SHAFTS](tranche-5/DESIGN-SHAFTS.md). **Thomas before the sheets**: the traced shafts on by default and the Graphics
« Light shafts » row removed (12:45, `cmsg_01WS3kM3ZoUH1zM6HanT1et63DVsQHsjCpvS6EbboUq4Jc`, « Ok, on les active par défaut et on enlève l'option des menus »); x2 tried too (12:46); the
screen shafts and the FXR 10003 sprites removed where the traced ones show (12:47, « soit on les trace soit on retire si doublon », `cmsg_01WS3kM3ZoUH1zM6HanT1et6NzibNxhT3wMbDeja3EG5Xd`); fire
and blood remade by us after Elden Ring's look, no ER file (12:51 to 12:56, ROADMAP 13c). None of these is applied yet: the sheets
below show no shafts to put by default.

**Code** (`ff89078a6`; the reviews' fixes `6f08ddd77`, `f9fac4b38`, `eacaa7d7d`, `bfda90810` and the final review's commit; builds
`build-5d2` (the series), `build-5d3`, `build-5d4`, `build-5d5`, each 186 PASS, 0 FAIL; `build-5d1` failed the new continuity test at
n = 4, the x2 and x4 step at DistOffset being by design, and its first fix was to the test, later tied back to the code by the first
step review's L3): the near medium `T_near(s) = exp(-n max(a,0) ln2 (1/Dist) min(s, DistOffset))` along the 3D ray (a sphere; DS3's own
clear region is a vertical cylinder), in the column solve's weights and `fog_apply`'s amount, n = 1, 2, 4 by `rt-fog-near*.flag`,
refused under no-rt-fog, the uniform law, a matter lever or rt-fog-identity; `rt-fog-g6.flag` (g 0.6); the startup row's `near` (the
runner's density check now matches `[,}]` after it); a `native_yebis_shafts_state` startup row; Run-I144Fog's part `shafts`. The series
ran `build-5d2`, before `a` was unclamped: the series' records have a <= 0.864, so nothing measured changes.

**The series** `i144-sh1` (`build-5d2`, the ASUS 1920x1080, 13:03 to 14:08, 25 runs, 25 restorations; frame means of luma over
three holds, of 255, `Read-I144Stills.py`; sheets `evidence/I-0144/artifacts/tranche-5/sheets-5d1/`; the table OBSERVED, recomputed
by the integrity review):

| Place | original | default | screen shafts off | x1 | x2 | x4 | x4 g 0.6 | sun at the lighting angle |
|---|---|---|---|---|---|---|---|---|
| Snowfield | 152.3 | 135.3 | 135.2 | 147.6 | 156.8 | 168.2 | 203.1 | 157.3 |
| High Wall | 71.7 | 52.5 | 52.5 | 54.0 | 53.3 | 54.2 | 53.7 | 59.1 |
| Firelink | 51.8 | 35.8 | 35.9 | 36.1 | 36.7 | 37.1 | 36.6 | 35.9 |

- No shaft reads in the lit frame at these three front views, even at x4 (OBSERVED): the near medium adds a bluish veil over the
  scenery (chroma U up, V down from the screen shafts off to x4 at all three); the sky crop at Snowfield is unchanged at x1 and x4
  (186.6, 186.7), not with g 0.6 (188.9). That the ambient dominates the veil is INFERRED (no view 3 or 4 run). View 1 at Snowfield x4
  shows the character's volumetric shadow (`snowfield-v1-crop.png`): the tracing works, DS3's air is thin (INFERRED from the two views).
  At the High Wall x2 (53.3) is below x1 (54.0), beyond the runs' ranges (0.2): not explained.
- The screen shafts: drawn at the High Wall and Firelink (13b's `native_yebis_shafts` rows `"shafts":1`, draws 39 and 29, seven
  fewer in every run with `no-yebis-shafts`), not at Snowfield, where the area's LightShaft Enable is 0 at that view (`"refused":
  "disabled"`; the sheet's « screen shafts on » label is wrong there). Where drawn they change the frame by 0.2 at most: these two
  views do not decide the duplicates.
- **The near medium's cost** is not small everywhere (the final review's M2; DESIGN-SHAFTS §0.3): the High Wall's records 300 (DistOffset
  1500 m) and 310 (220 m) would be veiled 43.8 % and 20.9 % at x1 in air the authors kept clear, unmeasured. No default as written.
- **The sun.** The default's sun (D-0316, the drawn place; the shadow state rows' `sun_source` « blend ») against the light set's
  (`no-rt-sun-shaft`): Snowfield 9° up against 45°, 42° apart in azimuth; the High Wall 17° (the eclipse) against 44°, 44° apart;
  Firelink 36° against 33°. The High Wall's ground (1912x250 at y 830) 74.1 original, 43.7 default, 64.4 at the lighting angle.
  The backlight the coordinator and Thomas saw at Snowfield is the drawn place's (the control run i144-sh1-snowfield-sunangle).
- **Asked of Thomas** (14:10 and 14:11, `cmsg_01WS3kM3ZoUH1zM6HanT1et65kQAaa92WoNGbyqtfYfe77` and `cmsg_01WS3kM3ZoUH1zM6HanT1et6WvS7wDkvVdqpYjW53A86is`):
  the near medium's density (first recommended x1; withdrawn in an edit after the final review's M2: the near medium stays a test
  flag), and where the sun's light comes from (1 the lighting angle everywhere; 2 by case, the disc where it is seen; 3, recommended,
  the lighting angle and the disc and its shafts moved to it in workstream 13). The default is unchanged until he answers.
- Thomas's settlements of 12:45 to 12:56 written as D-0323 (not applied: no traced shaft shows yet).

**Reviews.** Step review 1 (`3bd149fa7..ff89078a6`): no High, no Medium, six Lows (the cap clamped, the k = 1 branch, tests weaker
than said, two flags unchecked, stale design and comments, identity not refused): fixed. Step review 2 (`ff89078a6..eacaa7d7d`): M1
the yebis row ignored the Graphics setting (the series' runs all had it on: `native_settings` `"shafts":true`), five Lows: fixed in
`bfda90810` (no new step review: the final review read it). Final review (`main...d5f51012c`): H1 the startup row's event name
`native_yebis_shafts` already used by 13b's rows, so the runner's new check would have stopped every Native run with the screen
shafts on (never run live): renamed `native_yebis_shafts_state`, checked offline on the 22 journals; M1 Snowfield's screen shafts
never drawn (above); M2 the large DistOffset records (above, DESIGN §0.3); Lows: the row's « on » now holds every startup gate, the
setting and yebis checks only in the part `shafts`, the cylinder wording, g6's refusal row under no-rt-fog, these records, D-0323.
The integrity review: no High, no Medium; its Lows (the density check's change, build-5d1's failure, the yebis evidence, build-5d4,
« nearer the original » true of the frame mean only) answered above. Step review 3 (`d5f51012c..55fe58982`, the final review's fixes): no High, no Medium; six Lows left to the next thread, all on test tools, none on the default frame: the yebis state row's « on » ignores the bloom strength 0 and the live setting; its comment omits the glare's and the tone map's runtime refusals; the runner should require the row's `test_off` under `no-yebis-shafts` and check the setting before the state row; `fog_g6` latches under no-rt-fog (no effect: read only by the traced fog's passes) and two comments omit that refusal; `rt_fog.h`'s continuity sentence holds on a horizontal ray only. **Merged** `cb29a7cf9` (2026-11-30 15:05): the launcher rebuilt (186 PASS, 0 FAIL), the start check passed (15:12, `startcheck-cb29a7cf9.log`), the disk rotation 0.6 GB (75 raw frames).

## Tranche 5e: the sun's place behind a flag, the shafts at openings, 5d's Lows (2026-11-30, a fresh thread, branch `claude/peaceful-ellis-9463c6`)

**Step review 3's six Lows** (all on test tools): the yebis state row's « on » now holds the bloom strength (0 refuses the shafts) and
the row prints it and the live setting; its comment names the glare's and the tone map's runtime refusals (L1, L2, `20_startup_phases`);
the runner checks the settings row before the state row and, under `no-yebis-shafts.flag`, requires the row's
`"test_off":"no-yebis-shafts.flag"` (L3, L4, `Run-I144Fog.ps1`); `fog_g6` is not latched under `no-rt-fog.flag` and the two comments
name that refusal (L5, `scene_pass.h`, `rt_fog.h`); `rt_fog.h`'s continuity sentence holds on a horizontal ray, and says what a
slanted ray does (L6).

**The sun's place, option 3 behind `rt-sun-light.flag`** ([DESIGN-SUN](tranche-5/DESIGN-SUN.md); the default unchanged, D-0316's,
until Thomas judges the sheets). The flag lights from the light sets' own direction (as `no-rt-sun-shaft.flag`) and turns the drawn
sun onto it: the screen shafts' block angles in the frame's copy (`ShaftAnglesOf`, `TurnBetween`, `TurnRowAbout`, tested in
`yebis_shafts_test`) and the sky models' disc rows (read offline from the FLVERs: `evidence/I-0144/artifacts/tranche-5/sun-disc-meshes/`).
The engine poses a sky once, so `RefreshNativeSunDiscPoses` turns the current and previous pose versions again when the turn moves
(on, off, the area, `to` beyond 0.5°, the camera beyond 15 m); a version carries the disc only when its palettes are gated, not fast
and not composed. Series `i144-sl5` (build-5e8) failed its check: a 20° gate on the disc's distance from the shafts' direction held
the High Wall's eclipse back, which stands 64° from it (az 282°, el 17° against az 349°, el 16.7°); the gate was removed (DESIGN-SUN
§2: the first listed row leads, the angle to `from` journalled only). `i144-sl6` ran on the wrong build (a stray waiter, the series
discarded). `i144-sl7` (build-5e11, 18:48 to 19:01; sheets `sunlight-stills/sheet-sl7-highwall.png`, `sheet-sl7-irithyll.png`, the
crop `crop-sl7-highwall-sky.png`). OBSERVED: at the High Wall the flag turns the sun from the shafts' target onto the light sets' direction (46.1°;
the eclipse itself 33.4°, az 282° to 305°, el 16.7° to 44.0°: the final review's L1; `native_rt_sun_disc_refresh` refreshed 1, failed 0): the eclipse leaves the classic front view, only the dome's painted glow
stays where it was, as the coordinator feared (the view is iconic). Snowfield's sky is a map piece (`m45_00_00_00_090000`) with no
disc, and Irithyll's moon is drawn by no listed model: neither has a disc to turn (the runner now requires a disc only where a listed
sky loaded). A Sonnet agent read the 583 map pieces and 77 objects placed in m37_00 (`sun-disc-meshes/irithyll/REPORT-irithyll.md`):
the texture `m37_00_moon_01_a` exists (a crescent, BC1 256x256) but no placed FLVER uses it; its owner (an effect, another area's model,
the draw parameters) is not found. Thomas judges the sheets before any default.

**The shafts at openings** (series `i144-op1` and `i144-op2`, build-5d5, 5d's last: the integrity review's M1; 5e's code is behind flags, the Road of Sacrifices' forest and the woods
before the Cathedral, two views each; the original, the traced default, without screen shafts (`no-yebis-shafts`), with the near
medium at x1 and x4; three stills a run, YAVG by region, `Read-I144Stills.py`, ranges at most 1.4; sheets and crops in
`evidence/I-0144/artifacts/tranche-5/op1-stills/`). OBSERVED: (1) the screen shafts change nothing at either place (default
against without: 0.16 or less on the frame); neither the original nor the default draws shafts in these views. (2) The near medium
at x4 draws the first traced beams seen, through the Road's canopy (the side view, frame 25.9 to 42.8); x1 adds 2 to 7 at the
Road, nothing at the Cathedral. (3) The traced default is 2.2 to 2.9 times darker than the original: the Road 24.3 and 25.9 against
70.0 and 63.9, the Cathedral's woods 21.1 and 21.5 against 48.2 and 47.1. Labels corrected: the camera turns 0.2526° a unit (op1's
Cathedral views were not those planned, op2 reran them); the Road's « sun » view looks away from the sun (camera azimuth 53°, the
sun at −54°), so neither Road view faces it; the « Cathedral » witness stands in the woods before it, not in a nave. D-0323's
removal by zone waits: no shafts to remove were seen here. The darkness: below.

**Where the woods' light is lost** (series `i144-wd1`, build-5e7, 17:27 to 17:55, the openings' sun views, one switch a run; frame
YAVG, the default 24.3 at the Road and 21.1 at the Cathedral (op1's, build-5d5; wd4's same-run default on build-5e13 24.1 and 21.1), the original 70.0 and 48.2; `op1-stills/summary-wd1.txt`). OBSERVED:
the sun at the lighting's direction (`no-rt-sun-shaft`) 24.2 and 23.7; without the traced fog 24.1 and 23.0; without the automatic
exposure 23.2 and 21.1; without the foliage's sun term 21.2 and 21.1; with the authored baked ambient (`rt-baked-ambient`) 38.0 and
20.7. So neither the backlit sun, the fog nor the exposure makes the gap; the baked ambient lifts the Road by 57 % and leaves the
Cathedral's woods where they were, and the frames stay far below the original. Tranche 2 (step 5) put the rest at the light sets'
fills (D-0262, D-0313): series `i144-wd2` checks it here.

**The woods' second series** (`i144-wd2`, build-5e8, 18:06 to 18:34, the same views; `op1-stills/summary-wd2.txt`). OBSERVED: the
light sets' fills kept (`rt-fill-witness`) 31.7 at the Road and 37.7 at the Cathedral; the fills with the baked ambient 44.6 and 37.1;
the sky x4 on the diffuse paths 24.7 and 21.2; three bounces 24.2 and 21.1 (void: the runs were at the RT level, where bounces do not apply; the
final review's M2); DS3's own probes (`no-rt-probes`) 24.3 and 21.1. Reading
(the pilot's): the fills that D-0262 removed make most of the Cathedral's gap (21 to 38 of 48); at the Road the fills and the authored
ambient together make 44.6 of 70, the rest unexplained; the traced sky brings nothing under the canopy (four times the sky moves the
frame by 0.4), which a forest whose leaves let the sky through should not do (the coordinator's remark): whether the diffuse rays miss
the sky or never reach it is the next question (`i144-wd3`, the sky's witness), a cause to find before any fill comes back (D-0262,
D-0313: Thomas's).

**The woods' third series** (`i144-wd3`, build-5e12, 19:01 to 19:07, the sun views with `rt-sky-witness`; the journal's
`native_rt_sky_witness_probes` rows, the last at call 3600). OBSERVED: at the Road 3.9 % of the probes' diffuse rays compose the sky
(groups 1.7 to 5.1 %), 3.7 % find no candidate and point downward (mean direction y −0.82: rays leaving under the ground, not the sky),
none meets a triangle without a usable layer; at the Cathedral's woods 0.7 to 1.3 % (the last row, call 3600, 0 of 404). In the Road's frame the
character's up-facing back shows the sky's colour; the view faces a rock wall. So under the canopy the diffuse rays nearly never see
the sky, which explains why four times the sky moves nothing; whether the leaves stop them as alpha-tested cut-outs or as opaque
plates is the next measure (`i144-wd4`, `rt-gi-skip-alpha`).

**The woods' fourth series** (`i144-wd4`, build-5e13, 19:23 to 19:40, the sun views beside a same-run default;
`op1-stills/summary-wd4.txt`). `rt-gi-skip-alpha` (a test tool, off by default) lets the GI's, NRD's specular and the cache's rays pass
every alpha-tested slice. OBSERVED: the frame goes from 24.1 to 24.7 at the Road and from 21.1 to 22.3 in the Cathedral's woods
(the original 70.0 and 48.2, the fills 31.7 and 37.7); the witness picture shows a little more sky reaching the Cathedral's trunks.
Reading (the pilot's): the foliage's occlusion of the GI's, the cache's and the specular's rays makes little of the gap; its shadowing of the sun (direct and at the indirect hits, whose shadow rays keep it by design) was not varied. The probes' rows did not see the skip on this build (step
review 9's H1: the probes' pass took only its own bits), fixed in build-5e14 with a hit witness (`rt-hit-witness`: what stops the
probes' rays, an alpha-tested slice, an opaque slice or a back face): series `i144-wd5`.

**The woods' fifth series** (`i144-wd5`, build-5e14, 19:53 to 20:15, the sun and side views; the journal's probe rows, the last
at call 3600). OBSERVED: what stops the probes' rays (`rt-hit-witness`): at the Road 8 to 10 % on alpha-tested slices, 74 % on
opaque slices (their mean direction level: up as much as down), 8 to 9 % on back faces, the rest misses; in the Cathedral's woods
16 to 18 % alpha-tested, 62 % opaque (mean direction down), 20 to 21 % back faces (mean direction up, y 0.46 to 0.54). With the rays
through the alpha-tested slices (`rt-gi-skip-alpha`, now on the probes too) the probes' sky share goes from 3.9 to 8.6 % at the Road's
sun view (10.0 to 10.8 % at its side view after the turn, 11.6 % at arrival) and in the Cathedral's woods from 0 to 1.3 % (by row) to 15.6 %. Reading (the pilot's): at the Cathedral the foliage
(its cards met from the front or the back) closes the sky; at the Road opaque geometry covers the upper half as much as the lower.
Yet the Cathedral's frame rose by 1.2 only with the foliage passed on the GI's, NRD's and the cache's rays (wd4, build-5e13;
no frame series ran with the full skip): the sky the GI then finds brings little light there.
Step review 10 (M1: a leaf card met from behind counted as a back face) is answered by `back_alpha` (build-5e16); the census of what
covers the sky above the camera (`native_rt_overhead`): series `i144-wd6`.

**The woods' sixth series** (`i144-wd6`, build-5e16, 20:21 to 20:38; the census at the first walk past 600, the camera where the save
loads it). OBSERVED: in the Cathedral's woods the probes' back faces are nearly all alpha-tested slices' (`back_alpha` 0.20 of 0.21
to 0.23): leaf cards met from behind, so the foliage stops about 40 % of the probes' rays (alpha 0.18 to 0.22 plus their backs), opaque
slices 54 to 60 % (mostly down); the side view's sky witness alone: 0 to 1.5 % sky. The census: every one of the 120 cells above 15 degrees
holds both opaque and alpha-tested samples, from the trees `o359015` (two slices each, one alpha-tested, one not; the nearest at 1.7 m,
its opaque slice in 70 cells and its alpha-tested one in 84). At the Road opaque samples fill 105 of the 120 cells and alpha-tested ones
60, mostly from opaque map pieces (`m33_00_00_00_003200`, `003001`, `003000`, `900400`; 3 to 40 m) and a few trees (`331003`,
`003002`); its side view's sky witness alone: 7.0 % sky (10.0 to 10.8 % with the foliage passed, after the turn). Limits (step review 11's H1, L1): build-5e16's census sampled
the placed instances alone (80 at the Road, 514 at the Cathedral), not the skinned ones (176 at the Road, 77 at the Cathedral), among
which the models the wind moves (the woods' trees and grass); and it is taken from the arrival camera, before the turn. The Road's
census is therefore not a census of its canopy: build-5e17 samples the wind's models at rest (series `i144-wd7`). Whether the trees' opaque slice is their
trunk and branches or leaves whose alpha test was not recognised: read from the FLVERs (a Sonnet agent, `evidence/I-0144/artifacts/tranche-5/woods-trees/REPORT.md`). OBSERVED from the bytes: `o359015`'s mesh 0 (our alpha-tested slice) is the leaf crown (MTD
`M[ARSN]_l_e`, a leaf atlas with 41 % of its texels' alpha under 128, two-sided); its mesh 1 (our opaque slice) is bark (`M[ARSN]_l`,
`m35_00_Tree_00_a`, alpha 255 on every texel), the trunk and spreading branches (box 18.8 x 22.1 x 18.6 m). The Road's pieces are
cliffs, rock, roots, terrain and masonry (mossy rock `o330002`, brick, ruin arches, flagstones, the six textures read opaque; `003002` has a ruin edge with 7 % of texels under 128 and a decal),
but `331003`, a
tree built the same way. So the leaves are not traced as opaque plates: the alpha test is recognised where the game has one. Reading
(the pilot's): under these canopies and between these cliffs the traced sky reaches little, and what it brings when the foliage is
passed is small; the authored fills (D-0262 removed them) give back a share of the gap, 16 % at the Road (with the baked ambient
44 %), the rest unexplained; whether they come back is Thomas's choice.

**The woods' seventh series** (`i144-wd7`, build-5e17, 21:15 to 21:21, the sun views; the census with the wind-moved models at
rest). OBSERVED: at the Road 13 wind-moved models sampled (2 and 1 alpha-tested cells up, 13 to 19 m), the union unchanged (opaque 105,
any 115 of 120; alpha 55, the slices the view's rays pass over now left out); 163 skinned instances not sampled (characters, cloth, and
the posed models the wind moves; build-5e18's `i144-wd8`, 21:36 to 21:39, counts none of these blowing: `skinned_wind` 0, so the 163 are
characters, cloth or posed wind models in calm air; 3 slices the view's rays pass over, no slice refused); at the Cathedral's woods 24 wind-moved models, every cell
held as before. Reading (the pilot's): the wind's trees and grass do not make the Road's cover; its map pieces (cliffs, rock) do.

**The High Wall on one build** (series `i144-sp1` stopped at its first run: the game closed by the controller's deadline while
the pilot's build ran, restored by hash; rerun as `i144-sp2`, build-5e17, 21:05 to 21:15; frame / character / ground YAVG, the original
`i144-sh1`'s; `sunlight-stills/sheet-sp2-highwall.png`, `crop-sp2-highwall-char.png`, `sheet-sp2-option3.png`). OBSERVED: the original
71.7 / 78.6 / 64.8; the traced default 52.7 / 56.0 / 41.1; the default with the light sets' fills (`rt-fill-witness`) 59.9 / 71.3 / 52.9,
the character's look the original's; the sun at the lighting's direction (`no-rt-sun-shaft`) 59.3 / 69.5 / 53.8, the ground lit, the
character dark; option 3 (`rt-sun-light`) 44.6 / 40.8 / 29.6, the whole scene in shadow as if the sun were stopped, though its light
records are not moved (as `no-rt-sun-shaft`) and the exposure is fixed in both (`log2_factor` 0). So the missing fill is not the woods'
alone (the coordinator's remark): the fills' question is the game's, put to Thomas as such. Option 3's darkness is a defect of the test
flag (the final review's H1): since D-0316's all casters the sky's disc slices answer the sun's rays (`o008960`'s instance masks
0x53 and 0x5B, its slices' keep 0xCF and 0x5E, `i144-wd3-road-skywit-sun-turn`), and the flag turned the disc onto the sun's
direction about the camera, where it stopped every sun shadow ray. i144-sl7's and sp2's option 3 frames show that defect, not the
option's light. Build-5e20 takes a turned sky's casters' bits away (`native_rt_sun_disc_uncast`, o008960 0x5B to 0x19).

**Option 3 fixed** (series `i144-sp3`, build-5e20, 22:20 to 22:25; `sunlight-stills/summary-sp3.txt`, `sheet-sp3-highwall.png`).
OBSERVED: option 3 59.2 / 68.9 / 53.3, the light sets' sun with the eclipse where authored (`no-rt-sun-shaft`, Thomas's option 1)
58.8 / 68.6 / 53.2, against the default's 52.7 / 56.0 / 41.1 and the original's 71.7 / 78.6 / 64.8. **Recommendation** (the pilot's,
replacing the one given on the defective sheets): option 1, the light sets' sun everywhere with the drawn sun left where it is, as the
original does. It lights as option 3, brings the character and the ground much nearer the original than D-0316's default, and keeps
the High Wall's eclipse in its front view; what it loses is the shadows' agreement with the drawn disc, which the original lacks too.
Option 3 would also need its per-sky table derived from the models' own data before any default (the final review's M1, D-0161).
Asked of Thomas at 22:30 (`cmsg_01WS3kM3ZoUH1zM6HanT1et67d3n9qqt7yKJUHwUsQRb9F`); the default unchanged until he answers.

**Step reviews** (`step-reviewer`, each on its commit range; every finding answered in code unless said). 1: M1 to M6, L1 to L8
(`054d2c92b`, the runner's M3, M5, L7, L8 in `cfea65bfb`). 2: H1, H2, M1, M3, L1, L3, L4, L6 (`48b949787`). 3: M1, M2, L1 to L4
(`f4666319e`); its six earlier Lows at the head of this tranche. 4: Lows (`cd54bfd71`). 5: M1, L1 to L5 (`80e7aee61`). 6: M1, M2, L1,
L2 (`3c698cfff`). 7: M1, L1 to L5, L5 noted only (a refresh's disc row precedes its compose; `c32102a0b`). 8: L1 to L7, L5 left with its
reason (`670e4d168`). 9: H1 (the skip did not reach the probes' pass), M1, M2, L1 to L5 (`8d63708f7`). 10: M1 (a leaf card met from
behind counted as a back face), M2 (the wd4 reading too wide), L1 to L6 (`a34d24984`). 11: H1 (the census left out the skinned
instances, the wind's trees among them), M1 (slices the view's rays pass over sampled), M2 (one `skipped` for two causes), L1 to L5
(the arrival camera unsaid, two stale comments on `blue.w`, finite guards, `RtSliceEligible`, the census's time): build-5e17. 12: M1 (the slices
and triangles left out not totalled), M2 (posed models the wind moves counted as characters), L1 (fields undescribed), L2
(`no_model` under `no_storage`; a short material set), L3 (the arrival camera claimed, not checked: the comment now says the turn is
not checked): build-5e18. 13: L1 to L5, the comments (`near` in a cell up, `skinned_wind` while the wind blows, `no_storage`'s and
`wind_skipped`'s causes, `model`, the runner's woods7 wording) answered in comments; L3 (no slice or triangle totals sampled to
divide the left-out by) left: the instance rows give their slices, and the left-out totals measured 3 slices and no triangle.

### Reviews at the merge (tranche 5e)

*Final review* (`final-reviewer`, main...800f74c47; 1 High, 5 Medium, 12 Low). **H1** option 3's darkness: the turned disc, a sun
caster since D-0316's all casters, stopped every sun shadow ray; fixed (build-5e20, `i144-sp3`), the wrong sentence of `15eda2ae0`
replaced. **M1** the per-sky table (`kNativeSunDiscModels`) is a per-asset list (D-0161): left for a test flag, a condition before any
default (above). **M2** the woods' tools not proved taken: each now required by its own row, rt-bounces refused at the RT level, wd2's
bounces marked void (the others were taken: their rows in the wd1 and wd2 journals). **M3** « the fills » made the cause: the records
now give the share (16 % of the Road's gap, 38 % of the High Wall's) and the rest unexplained. **M4** STATE's recommendation absent
from the RESULT: written above, after sp3. **M5** (on main, outside the diff) the sky's disc slices cast the sun's shadow by default
since D-0316: where the default sun stands on a drawn disc the scene may be self-shadowed; left to the next thread (5c's), the sky's
slices out of the shadow masks by family, measured at Irithyll and the Peak, Thomas's sheets before the default changes. Lows: L1, L2
figures corrected; L3 `summary-sp2.txt`, `summary-sp3.txt`; L4 the census stalls the collect once (0.5 to 1.9 s), a bounded run's
diagnostic, left; L5 the shader's default path gains a mode test and a store per non-opaque candidate, unmeasured, left (D-0227); L6
the dead quaternion removed; L7 rt-gi-skip-alpha and its siblings are not limited to bounded runs, as the earlier test flags, left; L8
`RtRestirOccluded` never ran (every 5e run at the RT level): its PT effect is unmeasured; L9 DESIGN-SUN updated; L10 the statics
declared apart, seen by the scanner; L11 the runner's comment; L12 `Test-Project` reports no size warning on this tree.
*Step review 14* (`step-reviewer`, 800f74c47..fd71450ba; 1 Medium, 4 Low): M1 a repeated candidate's joined mask gave the casters'
bits back: the uncast applied to the join too; L1 the lookup gated on the flag; L2 the caster tallies still count a turned sky, said;
L3 the row names the model; L4 the bounces asked checked at the PT level (build-5e21).
*Step review 15* (`step-reviewer`, fd71450ba..f2868f07c; 2 Low): L1 the pose read twice, not tied to the geometry's snapshot
(left: the refresh runs before the rays' collect, said in the comment); L2 the static and wind paths not uncast (said: their geometry
never carries the turned rows; a one-row sky posed there unverified).
*Integrity review* (`integrity-reviewer`, main...5b3f826fd; 1 Medium, 5 Low): M1 op1 and op2 ran on build-5d5, not 5e2 and
5e3: said; L1 the sky witness's rows chosen unevenly: ranges given; L2 wd4's skip partial: said where reused; L3 the uncertainty line
rewritten; L4 sl5's build (5e8) and the textures read; L5 the thread-affinity allow list gains 11 entries, each with its reason, and
the scanner sees more functions (stricter).
Merged into `main` `c6a9fd598` (2026-11-30 22:47); the launcher rebuilt (186 PASS); the start check passed (22:59, restored); the rotation
9.1 GB (`Clear-DiskCache -Apply`, 26 build folders, 104 raw frames).

## Tranche 5f: the sky casts nothing, the sky's property (2026-11-30 to 12-01, fresh threads, branches `claude/recursing-bell-d0bd20` then `claude/nice-colden-4e8079`)

5e's final review M5 (on `main`): since D-0316 every instance the view's rays meet casts the traced sun's shadow, the sky's
G-buffer slices included; where the default sun stands on a drawn disc the scene may be self-shadowed. Then Thomas's remark on the
eclipse (2026-11-30: under C, the sun at the lighting's direction, « elle est blanchie, le disque n'est plus totalement noir ») and his
answer (« ajouter des propriétés au disque noir, qu'il soit complètement transparent »).

**The rule (by family, D-0161).** `mask_of` (12_scene_collect.inc) takes as sky a classed instance with a slice that is not a
surface and a forward-only slice (class 0x80; the final review's M1, below) whose region box is finite, holds the camera on x and z and has a side longer than `kNativeSkyExtent` (4 km, 01_state.inc: the pilot's bound; the smallest dome mesh of `meshes.tsv` is o311810's, 4.08 km in model space, its region box not seen);
it loses every caster's bit (sun 0x02, local 0x04, local added 0x40), the engine's and those D-0316's and D-0318's rules add (taken off
after them; `2d2da043c`: build-5f2's row read the mask before those rules, a defect of the row, not of the masks); its id carries bit 22
(`kRtInstanceSky`, `916933ea5`). `rt-sky-casts.flag` (bounded runs) is the way back, both effects together. The row
`native_rt_sky_uncast` names the first 32 models (`mask_before`, `mask`, the box's side, the camera); `native_local_all_casters` counts
`sky_uncast`; `native_rt_sky_casts` says the flag at the start.

**What it takes, at the arrivals** (`i144-sk2`, build-5f3, the four default runs; `i144-sk1`, build-5f2, orig / rt-sky-casts /
default at the same places, 23:22 to 23:54, then sk2 00:11 to 00:21, the ASUS):

| place | model | box side | mask before | mask |
|---|---|---|---|---|
| Irithyll | m37_00_00_00_009000 | 18 965 m | 10 | 10 |
| Archdragon Peak | o328000, o328120 | 18 559, 20 300 m | 10 | 10 |
| High Wall | o008960 (the eclipse) | 26 590 m | 5B | 19 |
| High Wall | m30_00_00_00_901003 | 9 600 m | 53 | 11 |
| High Wall | m30_00_00_00_901030, 901020 | 5 835, 4 584 m | 10 | 10 |
| Road of Sacrifices | o008960 | 21 361 m | 53 | 11 |

So M5 did not occur where the census placed the default sun on a drawn disc (Irithyll's and the Peak's skies carried no caster's bit
on `main`); it occurred at the High Wall and the Road, where o008960 and one distant High Wall piece (901003, classes 3: a surface and
a non-surface slice) cast the sun's and the local lights' shadows. Frames (hold-3, rt-sky-casts against the default, `i144-sk1`): no
shadow shape changes; the differences follow the animated clouds and mist (Irithyll, the Peak) and the eclipse's rim (the High Wall);
the frame's YAVG 52.9 against 53.3 at the High Wall, 69.6 against 70.6 at the Peak, 76.0 against 76.3 at Irithyll (one run each:
the animated sky alone moves them by that much). Whether 901003's shadow was a real one: not seen on the arrival's frame (left to
Thomas's sheets).

**The eclipse's disc** (`i144-ec1`, build-5f2, the High Wall, 23:55 to 00:03; the disc's YAVG on 80 x 80 at its centre (1130, 140),
hold-1 to hold-3):

| run | disc | the sky beside it |
|---|---|---|
| original (`i144-sh1-highwall-orig`) | 36, 34, 34 | 77.5 |
| A, the default (`i144-sk1-highwall-fog`) | 39, 40, 39 | 77.5 |
| C, no-rt-sun-shaft (`i144-sp3-highwall-sunangle`; `i144-ec1-highwall-sunangle`) | 55, 52, 51; 54, 52, 52 | 77.4 |
| C with no-rt-fog | 34, 35, 33 | 77.3 |
| A with no-rt-fog | 34, 35, 33 | 77.3 |

The traced fog alone lightens it. The amount of fog on a pixel is DS3's (its distance and height terms, the same law as the
original's); the traced fog changes its colour, the light on the pixel's path (fog_solve's means), brighter toward the sun by the
phase (g 0.2): under C the sun stands about 33 degrees from the disc, under A about 64. The sky around it is drawn forward after the
composite and is not fogged; the disc (o008960's slice 0, a G-buffer surface about 2.6 km away, `sun-disc-meshes/meshes.tsv`) is, by
DS3 as here. **The property** (`916933ea5`): `fog_apply` traces, for a surface pixel past the volume (r > RT_FOG_FAR, 1024 m), the
view's ray in a shell of 3 % around r, the view's slices (below); a hit on an instance with bit 22 takes the identity's light J_ref for
its colours (DS3's veil, its amount unchanged). The disc on build-5f4 (`i144-sp4`): 43, 41, 40 under A and under C alike, the sky beside it 77.3; the frame's difference before and after the property (hold-3, `i144-sp3`/`i144-sk1` against `i144-sp4`): the disc alone, the rest the smoke's noise. The original's 34 keeps DS3's veil with its Contrast (rows 1.w and 4.w, the lit pixel's luminance: GXLightComposite_ppo.asm), which fog_apply cannot read (its blend writes the lit HDR): the identity's veil is 6 levels lighter. Step review 2's M1 (`322b21c59`, after the series): the test keeps the view's slices only, which narrows what is taken as sky, not the disc. Then Thomas's word (« complètement transparent », relayed 2026-12-01 01:13; his eye on the crops before any other change): a sky's surface is not fogged at all (`dca120250`, build-5f5): the disc 15, 10, 14 (`i144-ec2-highwall-sunangle`, 01:21 to 01:23, restored), darker than the original's veiled 34; the frame 59.1 against 59.0; crop `tranche-5/eclipse/crop-eclipse-5f5.png`.

**C as the default, the sheets** (`i144-sp4`, build-5f4, 00:29 to 01:11, 16 runs, restored; the originals from `i144-f5b`, `i144-sk1`, `i144-sh1`,
the same saves; the frame's YAVG below the title bar, hold-3, one run each):

| place | A (D-0316's placement) | C (no-rt-sun-shaft) |
|---|---|---|
| Firelink Shrine | 35.8 | 36.2 |
| Road of Sacrifices | 29.6 | 29.6 |
| Cathedral of the Deep | 16.0 | 16.6 |
| Farron Keep | 28.5 | 28.6 |
| Irithyll | 76.9 | 81.2 |
| High Wall | 53.6 | 59.9 |
| Archdragon Peak | 70.5 | 54.6 (the arrival in the authored sun's shade) |
| Snowfield | 138.4 | 161.2 (nearer the original) |

The sheets (`tranche-5/sunplace/sheet-*.png`) and the eclipse's crop (`tranche-5/eclipse/crop-eclipse-5f4.png`) to Thomas
2026-12-01 01:15; his answer at 01:28, C (D-0324, below).

*Step review 1* (`step-reviewer`, d469b119e..452e513e1; 3 Medium, 4 Low): M1 the allow list's three statics, the removed one said
(`688364a30`); M2 the runner required o008960's row with no caster's bit at the High Wall and the Road (`eefaf11a0`); M3 the measure
at the four places (sk1, sk2 above); L1, L2 the comment's sources and the two flags; L3 the native_rt_sky_casts row, checked both ways
(`eefaf11a0`); L4 DESIGN-SUN's line.
*Step review 2* (`step-reviewer`, 688364a30..371d2ec9a; 1 Medium, 2 Low): M1 the sky test took every triangle as opaque, a
sky's blended layer or cut-out could make the ground behind it sky: the view's filter (`322b21c59`); L1 the hue view strips the bit;
L2 no guard on an index reaching bit 22: left, the walks count thousands of instances.
*Step review 3* (`step-reviewer`, 371d2ec9a..322b21c59; 1 Medium, 1 Low): M1 RtKeeps cuts at the top mip where the raster takes a
coarser one, a cut-out's edge may answer otherwise: said in the comment, left (o008960's disc has no alpha; unmeasured on a cut-out
sky); L1 the filter differs from TraceSurface's by its test tool: said (`ac8de3072`).

*Step review 4* (`step-reviewer`, ac8de3072..dca120250, the sky's surface not fogged; 2 Medium, 2 Low): M1 the views 1 and 2 drew a sky's
surface fogged where view 0 applies nothing: they now show no in-scattering and a transmittance of 1, the header says it (`1252aa42c`); L1 the sky
test runs under views 0 to 2 alone; L2 `rt_fog.h`'s mirror says the case it does not mirror. M2 (D-0321: a departure measured at one place): the
census of the sky rule's rows at the four arrivals (`i144-sk2`) finds two sky models with a G-buffer surface slice (class bit 1), o008960 (the disc)
and the High Wall's `m30_00_00_00_901003` (classes 3, a 9.6 km box); the others (o328000, o328120, m37's 009000, 901020, 901030) have none, so
fog_apply's change cannot reach them. At the High Wall the frame before and after the change (`i144-sp4-highwall-sunangle` against
`i144-ec2-highwall-sunangle`, hold-3, the same C build line, |difference| x 4 not kept: the two frames are the evidence; their YAVG 59.07 and 59.00): the disc changes; the horizon, the distant
castles and the sky do not; the rest is the character, the bonfire and the smoke, as the RESULT said. 901003's surface, if seen there, is not
changed visibly. Left, unmeasured: the disc's rim under TAA (the crops give its inside), a sky model with a surface slice in a zone not run.

**C the default (D-0324)**: Thomas, 01:28 (« Oui C »; on the Peak, « tester plusieurs positions du Soleil » and « t'as une bâtisse en face du
feu »). The traced sun lights from the light sets' own direction by default; `rt-sun-shaft.flag` (a bounded run with the rays) gives D-0316's
placement back as a test tool, its startup row's `"test_on"` (`"default":false`; `no-rt-sun-shaft.flag` redundant, still its `"test_off"`);
`rt-sun-light.flag` wins over it. The runner checks the row both ways (`Run-I144Fog.ps1`); its `sunplace` part runs A under `rt-sun-shaft`.
D-0324's change alone leaves the frame as `no-rt-sun-shaft` made it (the same branch: `rt_sun_shaft_on` false, no other reader); the
sheets' C runs are build-5f4's, before the sky's surfaces lost their fog (`dca120250`: the High Wall's disc 40 to 43 there, 10 to 15 after). The Peak's arrival: a building facing the bonfire shades it under the authored direction (Thomas); several sun positions
there next, on sheets.
*Step review 5* (`step-reviewer`, dca120250..cb49802ae; 5 Low): L1 comments still naming D-0316's placement the default (`light_producers.cpp`,
`glow_bank_test.cpp`, the runner's sunplace and sunangle lines; a note heads the runner's older parts: their no-rt-sun-shaft arm equals their default
from D-0324 on); left: `10_options_and_passes.inc`'s call comment (« the play sun at the drawn sun's place »), inside the FIXED(I-0140 t7 cutscene
sun) block; L2 the runner expects the placement from the row's `"on"` whatever the build (rt-sun-shaft asked, or a build before D-0324 without
no-rt-sun-shaft and rt-sun-light); L3 no-rt-sun-shaft.flag refuses rt-sun-shaft.flag (`"on_refused":"no-rt-sun-shaft"`) and its `"off_refused"`
outside a bounded run is back; L4 `Run-I144Step10.ps1`'s D-0316 parts stop on a build from D-0324 on (their check assumes the old default);
L5 the shader's comments say « 3 and above ». Build-5f6 (cb49802ae, complete, its tests) passed before these fixes.
*Step review 6* (`step-reviewer`, cb49802ae..7b2c84074; 4 Low): L1 an rt-sun-shaft run without the startup row now fails; L2 the runner's stale
comment removed, its stale-flag message reworded; L3 Run-I144Step10's guard reads the sun row alone; L4 left: that guard fires after the part's first
run (a live slot spent), said in its comment; the outside Low, `01_state.inc`'s comment names no-rt-sun-shaft's refusal. Build-5f7 (7b2c84074, complete,
its tests) passed; the fixes after it are runner and comment lines.

### Reviews at the merge (tranche 5f)

*Final review* (`final-reviewer`, xhigh, main...6d9d31a41; 3 Medium, 9 Low). **M1** the sky's rule also took a distant map piece of
the High Wall (`m30_00_00_00_901003`, classes 3, a 9.6 km box): the rule now needs a forward-only slice (class 0x80, the dome the forward
rows draw): of the journals' rows 901003 (classes 3), 901020 and 901030 (classes 2) lose it; the sky objects (83, 82) and the sky map
pieces `m37_00_00_00_009000`, `m40_00_00_00_009000` (82) and `m45_00_00_00_090000` (80) keep it. **M2**
fog_apply's ray query ran on every far pixel whatever the scene: the collect counts the skies with a surface slice (`sky_surfaces`, its
walk row) and sets `NativeRtSceneInput::sky`, the frame's `kRtFogSky` (0x80 of `fog_dims.w`), without which the shader skips the query;
the zone's cost before and after not measured (D-0227: measures on Thomas's request). **M3** two defaults without Thomas's eye: (a) the
eclipse's disc, 10 to 15 against the original's 34 (`crop-eclipse-5f5.png` sent to him 2026-12-01 02:06): his answer « Le noir » (2026-12-01 02:14,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6PPRvGk5vVPXbhURNwfdik2`), the transparent kept; (b) 901003 casts and is fogged again with M1 (its default before 5f). Lows: L1 an instance with the sky's bit loses the casters' bits again after the joins (wind,
skinned); L2 rt-sky-casts.flag outside a bounded run said refused in its row; L3 no-rt-sun-shaft.flag kept as the refusal of
rt-sun-shaft (its row's `"on_refused"`), the older parts' runs with it run at C on a build from D-0324 on (step review 7's M1); L4 the sunplace
part refuses a build before D-0324 (the runner reads each build's module before any launch); L5 the stale lines (ROADMAP, DESIGN-SUN,
STATE's hash, this section's header; `10_options_and_passes.inc:761` left: inside its FIXED block, its behaviour unchanged); L6 the
sentence on what D-0324 changes rewritten; the new startup row checked on a real journal (the control runs, below); L7 the archive's cut sentence
completed; L8 the candidate filter's copy in fog_apply left (two loops of four lines; a shared helper would touch TraceSurface, the
rays' main path, for no behaviour), the sky bit's three copies checked equal by the build; L9 a raster piece missing from the TLAS
within 3 % in front of a sky surface leaves its pixels unfogged: left (rare, not seen).
*Step review 7* (`step-reviewer`, 6d9d31a41..eae4de124; 2 Medium, 6 Low): M1 the runner's skip left eclipse and woods without a run at
C: on a build from D-0324 on the no-rt-sun-shaft arms now run without the flag, left out only where their place plans the same flags and
view (eclipse's sunangle-nofog, shafts' and sunpair's sunangle); M2 the final code never ran: the control runs below; L1 ROADMAP named the
wrong tool (option 3 turns a disc); L2 « 40 to 43 »; L3 the rule's summary gains the forward-only slice; L4 the forward-only slice is a
draw property, not a sky's alone, and the rule is seen at the runs' views only: left, a limit (a census of the forward models with a box
over 4 km not made); L5 a wind candidate joined into a non-sky one is counted in `sky_surfaces`: the query on a frame without a sky
surface, cost only, left; L6 a dry run without the module no longer throws.
*Control runs* (`i144-sk3`, build-5f8 = eae4de124, 02:28 to 02:33, offline, restored by hash, the ASUS; `runs-sk3.log`): Irithyll, one sky
taken (`m37_00_00_00_009000`, classes 82, mask 10), `sky_surfaces` 0 (fog_apply's ray off); the High Wall, one sky taken (o008960, classes
83, mask 5B to 19), 901003 no longer taken, `sky_surfaces` 1; the disc's YAVG (80 x 80 centred on (1130, 140), hold-1 to 3) 14, 11, 11, the
transparent Thomas chose; the sun's startup row `"on":false,"default":false,"test_on":false` (C), `native_rt_sky_casts` `"on":false`.
*Step review 8* (`step-reviewer`, eae4de124..265b19109; 1 Medium, 6 Low): M1 ROADMAP's line on the dome: the painted glow, which nothing
in 12 moves; L1 the duplicate key gains the mode and the hold, the flags sorted; L2 an `-Only` naming only dropped arms throws; L3 a dry run
without the module says the era unknown; L4 the final review's L3 line reworded; L5 « centred on »; L6 the new sky checks are regression
guards (by construction they cannot fail on this code), not evidence of M1 or M2, which rest on the control runs' rows.
*Integrity review* (`integrity-reviewer`, main...265b19109; 1 Medium, 5 Low): M1 the 4 km bound's stated margin was wrong: the smallest
dome mesh of `meshes.tsv` is o311810's, 4.08 km in model space (o008940, o008950 5.06 km), its region box not seen; the comment and the rule's
line corrected, the bound the pilot's choice beside step review 7's L4; L1 on a D-0324 build the older parts no longer run A unless
`rt-sun-shaft` is added by hand (the runner's header says so); L2 « four arrivals »; L3 sk1 23:22 to 23:54; L4 the difference image not
kept, the two frames named as the evidence; L5 the Peak's sun positions (D-0324) to be checked against D-0161 when coded: they are a test
tool's sweep for Thomas's sheets, any per-zone setting after them his decision.
Merged into `main` `e93eb84fd` (2026-12-01 02:47); the launcher rebuilt (187 PASS); the start check passed (02:56, restored); the rotation
3.1 GB (`Clear-DiskCache -Apply`, 5 build folders, 192 raw frames).

## Tranche 5g: the Peak's sun at several positions (2026-12-01, branch `claude/nice-colden-4e8079`)

Thomas (2026-12-01 01:28, D-0324): « tester plusieurs positions du Soleil » at Archdragon Peak, whose arrival is shaded under C (« une
bâtisse en face du feu »). **The tool** (a test tool, a bounded run with the rays, not with `rt-sun-shaft` nor `rt-sun-light`):
`rt-sun-turn-<deg>.flag` (45 to 315 by 45; 5 to 355 by 5 from `50dff30dd`) turns the view's map areas' sun (light 0 of set 0) about the world's up, `rt-sun-high-<deg>.flag`
(10 to 80 by 10) sets its elevation; through D-0316's override (`ds3light::SetPlaySunAreas`: the lights' records and the sun's shadow),
the drawn disc and the shafts unchanged (since 5j they follow the turned sun, D-0327). Rows `native_rt_sun_turn` (startup), `native_rt_sun_turn_applied`, `native_rt_sun_turn_state`
(the records and the shadow moved); the runner's part `peaksun`. *Step review 9* (a981fb2f5; 1 High, 2 Medium, 3 Low): H1 a row's
literal broken by a line feed (no build): rejoined; M1 the applied row keyed on its content, the runner checks the Peak's area and a
direction; M2 the state row (records and shadow moved) required; L1 refused by the files; L2 no shafts read under the turn; L3 both ends.
*Step review 10* (db50e8152; 1 High, 3 Low): H1 an end zero both times counted as a change, the 48 rows spent in a second (the series'
journals: the turn applied, the rows not informative after arrival): fixed in `608096e03`, after the series; L1 the source « none »; L2
`sun2`; L3 the runner reads a state row while the turn stood. *Step review 11* (608096e03; no High or Medium, 1 Low): L1 the
runner's state row was not tied to the Peak: it must now follow the first applied row in the Peak's area. Build-5g2 (608096e03).
**The series** (`i144-ps1`, build-5g1 = db50e8152, 03:07 to 03:33, 10 runs, restored; `series-ps1.log`): every turn run's rows say the
Peak's area (132000000) turned (e.g. 45: sun (0.705, 0.643, 0.299) to (0.287, 0.643, 0.710)) and the records and the shadow moved
(source « blend »). The frame's YAVG (client area, hold-1 to 3): original (`i144-sk1-peak-orig`) 99 to 102; A (`i144-sp4-peak-fog`,
build-5f4) 70 to 72; C 53 to 56; turned 45 87 to 89, 90 90 to 93, 135 103 to 108, 180 142 to 143, 225 153 to 155, 270 134 to 135, 315
105 to 108; raised to 60° 99 to 101, to 80° 109 to 112. Sheets `tranche-5/peaksun/sheet-peak-sun.png` (the twelve) and
`crop-peak-sun.png` (full resolution: the original, C, 60°, 135°), sent to Thomas 03:40 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6NTMmYKsSEhCaCQDK3SYhm2`):
the thread recommends C raised to 60° (the authored azimuth, the original's level, its backlight), 135° the frontal alternative; his
choice asked. **Thomas's choice: 135°** (« 135 », 03:44; « Je choisis 135, on voit mieux le dos du personnage », 03:45; D-0325): by default
with the rays the Peak's map (areas 132xxxxxx) has its sun turned 135° at its own elevation, a zone's row in `kNativeSunZones` (data, a
setting of that source, D-0161 standing), `no-rt-sun-zones.flag` the way back; the runner's part `peakzone` (the default and the way back). *Step review 12*
(713465356..0f692bb57; no High, 2 Medium, 5 Low): M1 every frame of play read two light records outside the Peak: the zones now read and set
nothing outside a zone (a standing turn cleared once), in `1a04542cd`; M2 only the arrival seen: `peakzone` adds the view turned back, the rest of
the map left to Thomas's play (RETEST); L1 the `sky` and `sunplace` Peak arms under `no-rt-sun-zones` (`Run-I144Step10.ps1`'s older Peak plans show
the zone on a D-0325 build, not changed); L2 the other moves' files set the zones aside in a bounded run; L3 `peakzone` checks the vectors (135° ±
0.5 of azimuth, the same elevation); L4 `no-rt-sun-zones` checked taken; L5 the comment. *Step review 13* (0f692bb57..1a04542cd; no High, 2 Medium, 4 Low;
the fills' part answered in « Tranche 5h »): L2 only the turn files the tool honours set the zones aside: the turn loop now takes every 5° (Thomas's
115°, 04:07), and a name outside it is refused by the runner's pattern; L3 the zones' early return now comes before the override's query, in `50dff30dd`.
**The default in play** (`i144-pz1`, build-5g4 = 1a04542cd, 04:04 to 04:15, 4 runs, restored; `series-pz1.log`): at the arrival the zone's
applied row turns (0.705, 0.643, 0.299) to (-0.710, 0.643, 0.287), `zones` true, records and shadow moved; the view turned back too; none under
`no-rt-sun-zones`. YAVG and relief (`Read-I144Relief.py`, hold-1 to 3): the original 99.9 and 0.400; the default 104.5 and 0.397 (5g's 135° run:
106.3, 0.391); the way back 54.8 and 0.289 (C: 53.9, 0.291); the view turned back: 164.2 and 0.304 against 145.1 and 0.260 under the way back.
**Thomas's 115°** (« On peut tester 115° par rapport à l'original », 04:07; « Faut faire un calcul non? Pour arriver à Y 100 par rapport au degré »,
04:06): `i144-p115` (build-5g8 = f633be7a1, 05:15 to 05:23, 3 runs, restored; `series-p115.log`): every run's applied row turned at the Peak
(e.g. 115: (0.705, 0.643, 0.299) to (-0.569, 0.643, 0.513)), the vectors checked. YAVG of hold-1 (the 115 run's hold-2 and 3 were taken with
the camera raised into a bush, left out): 110° 93.8, 115° 94.9, 120° 100.4 (its three: 99.2), the original 98.6 (99.9), 135° 103.6 (104.5).
Y 100 falls at about 120°. Sheets `tranche-5/peaksun/sheet-peak-115.png` and `crop-peak-115.png` (the original, 115, 120, 135), sent to
Thomas 05:27 with 120° recommended; 135° stays the default until he chooses. **Thomas's choice: 120°** (« Oui 120° », 05:58; D-0326, D-0325's
135° superseded): the Peak's row of `kNativeSunZones` turns 120° (`79283d136`), the runner's `peakzone` checks 120°. **The default in play**
(`i144-pz2`, build-5c3 = 91cca13b8, 06:30 to 06:41, 4 runs, restored; `tranche-5/runs-pz2.log`): the applied row turns (0.705, 0.643, 0.299)
to (-0.612, 0.643, 0.461), `turn` 120, records and shadow moved; YAVG hold-1 to 3: 99.7, 98.7, 98.3 (the original 98.6, 99.5, 101.6); the way
back 56.5, 54.7, 57.8; the view turned back 167.9 to 167.5 (under the way back 145.4 to 146.0). Thomas also asked (05:58) that every zone's
sun be set the same way: « Tranche 5i » below.

## Tranche 5h: the light sets' fills as traced sources, a test tool (2026-12-01, branch `claude/nice-colden-4e8079`)

Thomas (2026-12-01 00:36): remove the flat look; the fills judged on sheets by relief and local contrast. **The bounce first**
(checked without a run): I-0128's bias check holds, the traced bounce's strength B = 2 within its floor, the RT level's one vertex 3 to 5 %
under; nothing to change there. **The ground** (CODE): D-0262 zeroes, on a traced frame, the cbLight rows 5 to 7 and 9 to 11 of every
set but the authored cutscene sets (lights 1 to 3, the fills); the original lights its fills unshadowed (DDirLightShadowed1). **The tool**
`rt-fill-traced.flag` (a bounded run with the rays; refused beside `rt-fill-witness`): those zeroed fills drawn again by
`rt_lights.hlsl`'s `fills` entry over the light accumulation, each with one ray (`RtMaskSun`, bit 2; from RtRayOrigin's point toward the
light, or L mirrored in the surface's geometric plane where L crosses it from that point), with
DDirLightShadowed1's terms (light 1 Lambert and its translucency, the translucency not rayed; lights 2 and 3 half-Lambert squared, gated by
row 16; the Blinn-Phong specular; (1 − F0); row 17's AO weight; the set from the G-buffer). Rows `native_rt_fill_traced` (startup) and
`native_rt_fill_traced_state` (frames, refused, missed, unshadowed, off); the runner's part `fills` (five places: none = the default,
`fillwit` = unshadowed as the original, `filltr` = traced) and `Read-I144Relief.py` (the stills' local contrast in stops: the RMS of
log2 of a pixel over its 33-pixel neighbourhood). *Step review 13* (0f692bb57..1a04542cd): M1 the wrap fills' ray along L entered the
pixel's own surface past the terminator, a hard line in the wrap: it now leaves along L brought onto the surface's plane (continuous at
N·L = 0); M2 a failure of the tool turned the local lights off: its own try, counted refused, the tool off; L1 frames taken out and not
drawn, and frames drawn without a top level, now counted; L4 the comment; in `50dff30dd`. *Step review 14* (1a04542cd..50dff30dd; no High, 3 Medium,
5 Low): M1 the lift was taken from the bump normal: now from the geometric plane (RtPlaneNormal), for all three fills, L1 continuous at it;
M2 the runner now judges the last state row (unshadowed 0, missed at most 1 %); M3 the runner's pattern and cleanup take the loop's multiples
of 5; L2 no block once the tool is off; L4 peak115 refused before launch without the 5-degree tool (`turn_step` in its startup row); L5 its
vectors checked; L3 (the failure's text) left: an off run is read from its journal's frames; in `cc78cc577`. *Step review 15* (no High,
1 Medium, 4 Low): M1 a ray 0.02 above the plane grazes it, and a back-lit translucent leaf was judged along its front: past the plane the ray
is now L mirrored in it, a back-lit translucent surface keeps L; L1 a refused PSO turns the tool off; L2 the plane read only where a ray is
traced; L3 the elevation over the sun's length; L4 the comment; in `a35b12b72`. *Step review 16* (no High, 1 Medium, 4 Low): M1 the side judged
by the shading normal, not by the ray's origin (a back-lit leaf with its normal turned, or a two-sided cloth, shadowed itself): the side is now
RtRayOrigin's point's, the back-lit exception gone; L1 the comment; L2 peakzone's elevation over the sun's length; L3 (the module's missing dll)
left: the runner already throws on a missing module before any launch; L4 the plane read once a lit fill on a traced frame. With them the
diagnostic `rt-fill-traced-open.flag` (the same pass, no ray: every frame counted unshadowed) and the part `fillopen`; in `f633be7a1`, build-5g8.
*Step review 17* (no High or Medium, 5 Low): L1 the plane computed per lit fill (up to three times a pixel) and L2 a fill row's length not
normalised before the ray (the rows read are unit) left for the tool's next code change; L3 and L4 the comments; L5 fillopen paired with
`fills -Only <place>-filltr` on the same build (series `i144-fl2`).
**The first series** (`i144-fl1`, build-5g4 = 1a04542cd, 04:15 to 04:56, 15 runs, restored; `series-fl1.log`; the traced arm before step reviews
14 to 16's ray rules, rerun on build-5g8 as `i144-fl2`). YAVG / relief (33-pixel box) / fine relief (7-pixel box), hold-1 to 3; the originals
`i144-f5b-*-orig`, `i144-sk1-*-orig`:

| place | original | default (no fills) | fills unshadowed (witness) | fills traced |
|---|---|---|---|---|
| Firelink | 46.0 / 0.424 / 0.263 | 35.4 / 0.338 / 0.202 | 44.6 / 0.360 / 0.224 | 35.4 / 0.337 / 0.201 |
| the Road | 59.6 / 0.456 / 0.304 | 29.3 / 0.534 / 0.321 | 41.0 / 0.504 / 0.311 | 29.4 / 0.546 / 0.329 |
| the Cathedral | 34.9 / 0.537 / 0.359 | 16.3 / 0.744 / 0.462 | 28.5 / 0.490 / 0.309 | 16.4 / 0.757 / 0.478 |
| the High Wall | 65.8 / 0.422 / 0.268 | 58.0 / 0.505 / 0.294 | 65.2 / 0.390 / 0.217 | 61.2 / 0.452 / 0.265 |
| the Peak | 99.9 / 0.400 / 0.249 | 104.3 / 0.395 / 0.234 | 112.6 / 0.370 / 0.220 | 110.4 / 0.385 / 0.229 |

OBSERVED: traced, the fills light the open places (the High Wall +3.2, the Peak +6.1 of YAVG, against +7.2 and +8.3 unshadowed) and almost nothing
where the view is enclosed (Firelink +0.0, the Road +0.1, the Cathedral +0.1: the traced and the default stills differ by about one unit a
pixel, 2 to 3 % of pixels by more than 4, against 69 % under the witness). INTERPRETATION (not checked by a run yet): the fills are the
original's stand-ins for the sky's and the bounce's light; as directional sources with an unbounded ray they are cut by any roof, canopy or
wall, so under a cover they vanish; the open variant (`i144-fo1`) tells the pass from the rays. The relief does not say « flat » where the
native is darker: its local contrast is at or above the original's everywhere but Firelink and the Peak; the fills, unshadowed, lower it.
**On build-5g8** (f633be7a1; 04:56 to 05:15, 7 runs, restored; `series-fl2.log`, `series-fo1.log`): traced (`i144-fl2-*-filltr`) Firelink 35.6,
the Road 29.4, the Cathedral 16.4, the High Wall 61.3, the Peak 110.0 (the new ray rules change nothing measurable); the open variant
(`i144-fo1-*-fillopen`, the same pass without rays, every frame unshadowed) Firelink 43.7 and the Road 39.9, against the witness's 44.6 and
41.0: the pass draws the fills (within about one unit of the original's terms), the rays take them out under a cover (OBSERVED: the
interpretation above stands for these two places). Sheets `tranche-5/fills/sheet-fills.png` (the five places: original, default, witness,
traced) and `crop-fills-road.png`, sent to Thomas 05:27 (`cmsg_01WS3kM3ZoUH1zM6HanT1et63c4TGon42bTUHMWLSRws2u`); no default changed: his
reading asked. Left for the tool's next code change: step review 17's L1 and L2. **Limits**: the GI's hits keep the zeroed sets
(a bounce sees no fill); the forward rows (the transparent and the fog) have no fills.

## Tranche 5c.1: the bounded forward rows' fog colour, a test tool (2026-12-01, branch `claude/nice-colden-4e8079`)

The plan: [tranche-5/PLAN-5C.md](tranche-5/PLAN-5C.md) (`b2cb2bff4`; 5c.2 the effects and 5c.3 the domes and the water named for later).
**The tool** (`rt-fog-forward.flag`, a bounded run with the traced fog and the probes; refused with `rt-fog-identity`): `fog_probe`
samples the traced fog's distance and height means at each probe request's box centre right after `fog_solve`, read back with the
probes (`kRtProbeFog`), averaged and settled per key in `RtProbeStates`; `ApplyNativeRtFogForward` (after the rays' forward blocks)
gives each forward model with a fog state its own cbFog record by `RtFogForwardEntry` (fog_apply's expression on the draw's own Col0,
rows 1 and 4's colour, Contrast zero). Rows `native_rt_fog_forward`, `native_rt_fog_forward_state`, `native_rt_fog_forward_failed`; the
runner's part `forward`. Commits `dd3489632` (the tool), `bfd1bb580`, `91cca13b8`, `936d0820b` (the reviews' fixes).
*Step review 18* (dd3489632; no High, 4 Medium, 6 Low): M1 a failure unjournalled and a run passing after it: the asked flag kept apart,
a failed row, the runner fails on it; M2 `Find` changed the effects' neighbour fallback: the fog asked apart (`fog`); M3 the memo never
hit (the source entries are new each collect): compared by content; M4 a clamp and a rounding fog_apply lacks: removed; L1 refused with
the identity; L3 the statics registered; L4, L5 fixed; L2 (the settle step mixes the means' units: 3 % of the largest term, kept, the
terms are of one scale at a probe) and L6 (left: a pipeline made mid-frame; done by review 19's L4) answered. *Step review 19*
(bfd1bb580; no High, 1 Medium, 8 Low): M1 a failed fog map silent: counted (`map_failed`), the runner fails on it; L1 the reason before
the store; L2 the eight bit sets tested; L3 the pending stamped with its frame; L4 the pipeline made before a frame; L5 inside the fog's
GPU zone; L6 refusals counted apart; L8 the plan and a comment; L7 (a `Find` and an entry a model a collect, the cell keys traced unread
until 5c.2) left: cheap, under the flag. *Step review 20* (91cca13b8; 1 High, 1 Medium, 3 Low): H1 review 19's L4 put fog_probe's
pipeline in the fog's own preparation, whose failure turns the fog off and closes the game: made apart (`PrepareFogProbes`), its
failure the tool's; M1 the bit-set test vacuous for the sun: sun rays, each case met; L1 the stamp `Numbered` (never reset); L2, L3.
*Step review 21* (936d0820b; no High or Medium, 2 Low): L1 EncodeFogProbes' contract comment, L2 the bit-set test checks the flags,
not the rows' and sun's values: both fixed in `44cb4e38c` (build-5c5: 186 unit tests passed, none failed).
**The series** (`i144-fw1`, build-5c2 = bfd1bb580, 06:05 to 06:22, 6 runs, restored; `tranche-5/runs-fw1.log`): every marked run took
the flag and patched (Firelink 10 of 14 forward models, the Road 4 of 6, the High Wall 4 of 8; the rest without a probe state; no
failure). The stills against the default's (`tranche-5/forward/diff-*.png`, hold-1 to 3): YAVG Firelink 35.6 to 35.3, the Road 29.4 to
29.3, the High Wall 57.8 to 58.0; pixels changed by more than 4 of 255: 4 to 5 % at Firelink (the same run's next hold: 2.7 to 2.9 %),
4 to 5 % at the Road (6 to 8 %), 14 to 16 % at the High Wall (13 to 19 %). OBSERVED: the changed pixels are the flames, the embers and the
bonfire (animated effects), none on a forward object; the bounded forward rows are few and near, where the fog's amount is small. Every patched row met the albedo bound (`bound_met` equal to
`patched`: Firelink 10 of 10, the High Wall 4 of 4, in `i144-fw1` and every fx run's fogfwd arm; the integrity review's L4).
INTERPRETATION: at these three places 5c.1 changes nothing measurable; no sheet for Thomas, no default proposed. The tool stays a test tool.

## The Road under its trees: three physical causes (2026-12-01, branch `claude/nice-colden-4e8079`)

Thomas (through the coordinator, 06:00; his « Bah les autres jeux font comment avec des arbres ? », « de mémoire la végétation translucide
était prévue »): the Road's bonfire view at 29 against the original's 60; three physical causes to check before any authored light comes
back. **Exposure** (no run; READ in `i144-fl1-road-fog`'s journal): the game's tone map record asks no automatic exposure there
(`native_yebis_auto` false), its exposure 2.3 (`native_yebis_tonemap`), the original's; the native's automatic exposure adds 0.07 stop
(`native_auto_exposure` log2_factor 0.067 to 0.070, the frame's mean 0.116 against its target 0.120). Ruled out. **The series**
(`i144-cn1`, build-5c3, 06:30 to 06:58, 4 runs, restored; `tranche-5/runs-cn1.log`, `runs-cn2.log`: the first stop was the runner's TAA
check refusing the DLAA run, fixed in `e253b182b`, the three others run after it). Every run's rows as marked (`native_rt_level` pt and 4
bounces, Ray Reconstruction's frames; `native_rt_gi_skip_alpha`; the sun's probe alpha true, foliage false). Frame YAVG, hold-1 to 3
(lower half, lower quartile): the original 59.5 (71.4, 34.5); the default 29.3 (27.8, 9.5); DLAA 29.3; the PT level with 4 vertices
under DLAA 29.6 (28.7, 10.0); the GI's rays through the alpha-tested leaves 29.5 (28.2, 10.8); the GI's and the sun's 32.2 (32.9, 10.5);
the fills unshadowed (`i144-fl1-road-fillwit`) 41.0 (45.4, 18.5). OBSERVED: neither the bounces nor the leaves' opacity makes the gap (at
most +2.9 with the leaves wholly passed, the translucency's upper bound); the trunk and the rocks the original lights stay black under the
default. With 5e's `i144-wd1`/`wd2` (another Road view: the baked ambient and the fills together 44.6 of 70), INTERPRETATION: under this
ravine's cover the original's level is its authored light (the fills unshadowed, the baked ambient), about a quarter unexplained still.
Sheets `tranche-5/canopy/sheet-canopy-road.png`, `crop-canopy-road.png`, sent to Thomas 06:54 with the three ways (keep the physical dark;
the authored light under cover behind a flag, sheets at three places; the missing quarter first, the original's specular ambient), the
second with the third recommended; his choice asked.

## Tranche 5i: each zone's sun against the original (2026-12-01, branch `claude/nice-colden-4e8079`)

Thomas (05:58, « ajuster la position du soleil pour chaque zone »): first each zone's sun as it stands, on sheets beside the original.
**The tour** (`i144-sz1`, I-0139's `Run-I139Tour.ps1`, build-5c3 = `91cca13b8`, `test-no-ai,rt-fail-magenta`, the Eta save's bonfires,
07:00 to 09:00:30, 32 runs, every one restored by hash, no fault; `tranche-5/runs-sz1.log`): 16 zones, each the native's arrival and four
look-sweep pictures, then the original's from the same bonfire. Anor Londo's native run stayed on the travel menu (the tab's click landed
on the High Wall's tab; its pictures are the menu): run again alone (`i144-sz2`, 09:05 to 09:10, restored; `runs-sz2.log`), arrived.
Frame YAVG over the client area, original / native (arrival; sweeps 1 to 4):

| Zone | arrival | sweep 1 | sweep 2 | sweep 3 | sweep 4 |
|---|---|---|---|---|---|
| Cemetery of Ash | 135.8/136.6 | 102.3/86.1 | 94.0/78.8 | 83.6/72.7 | 139.5/133.2 |
| High Wall of Lothric | 64.8/57.7 | 52.2/52.1 | 71.1/69.6 | 64.2/60.1 | 52.9/44.5 |
| Undead Settlement | 39.6/27.2 | 41.9/30.5 | 33.5/21.7 | 36.8/27.0 | 40.7/27.2 |
| Road of Sacrifices | 59.9/29.2 | 56.6/25.7 | 87.6/38.2 | 74.3/31.9 | 65.1/22.7 |
| Farron Keep | 32.6/27.6 | 40.4/29.5 | 32.8/22.8 | 32.3/28.5 | 24.6/21.9 |
| Cathedral of the Deep | 35.0/16.5 | 36.1/19.4 | 41.3/21.3 | 42.1/22.9 | 41.8/22.5 |
| Irithyll | 80.2/78.9 | 70.8/72.1 | 84.0/83.3 | 64.2/62.1 | 83.0/81.2 |
| Anor Londo (`sz2`) | 97.5/103.9 | 116.8/115.3 | 94.1/87.0 | 111.3/108.1 | 85.5/87.1 |
| Profaned Capital | 32.5/24.7 | 39.0/28.5 | 29.1/21.3 | 34.8/27.7 | 32.1/25.6 |
| Lothric Castle | 56.5/53.1 | 58.4/55.8 | 54.1/51.7 | 48.1/42.5 | 58.4/51.0 |
| Archdragon Peak | 102.1/102.4 | 154.3/134.5 | 154.5/136.7 | 165.4/165.8 | 118.0/134.4 |
| Kiln of the First Flame | 20.6/24.3 | 19.3/25.1 | 18.8/19.0 | 17.9/19.9 | 19.8/23.4 |
| Snowfield | 151.3/162.6 | 132.6/139.3 | 130.0/134.2 | 112.8/111.8 | 139.1/150.1 |
| The Dreg Heap | 41.5/33.1 | 36.2/30.5 | 38.0/30.7 | 37.9/29.9 | 43.9/34.7 |
| Mausoleum Lookout | 100.4/98.2 | 106.3/103.4 | 102.8/103.5 | 79.5/80.7 | 94.0/89.6 |
| Ringed City Streets | 36.7/27.8 | 33.9/25.0 | 42.5/30.8 | 42.6/29.0 | 33.5/21.6 |

OBSERVED (the sheets, `tranche-5/sunzones/sheet-sun-<zone>.png`, `sheet-sun-overview.png`): within about 10 % at Irithyll, Anor Londo,
Lothric, the Snowfield, the Lookout and the High Wall (its sweep 4 −16 %); outside it on some views the Kiln (the native 18 to 30 % brighter
at the arrival and sweeps 1 and 4) and the Peak (120°, D-0326: −13 % at sweeps 1 and 2, +14 % at sweep 4); 20 to 50 % darker at the
Settlement, the Road, Farron, the Cathedral, the Profaned Capital, the Dreg Heap and the Streets, all bonfires under a roof or trees,
where the character and the walls lack the light the original's fills give them (the Settlement's and the Dreg Heap's sheets: the
native's character lit by the bonfire alone). INTERPRETATION: there the gap is the authored light under cover (the Road's section
above), not the sun's direction. The Cemetery is the one open-sky zone darker (sweeps 1 to 3, about 15 %), its character against the
light where the original lights his back. Also seen at the Cemetery (the coordinator, 09:12): the grass's clumps drawn nearly black
(a defect, D-0321; its diagnostic below). Sheets sent to Thomas at 09:13 with the Cemetery recommended for other sun angles; his choice
of zones asked.

**The Road's sun turned** (Thomas, 09:08 through the coordinator: « Peut être que le degré de position du soleil peut régler ça »;
`Run-I144Fog.ps1 -Part roadsun`, `i144-rs1`, build-5c3, 09:11 to 09:27, 6 runs, each restored by hash, no fault; `tranche-5/runs-rs1.log`):
the Road's arrival, holds 1 to 3, YAVG over the client area (its lower half): the original (`i144-f5b-road-orig`) 59.5 (71.4); the
native by default 29.3 (27.8); the sun raised to 60° 33.0 (34.3), to 80° 34.1 (41.4); turned by 90° 28.1 (26.0), 180° 26.8 (27.6),
270° 27.2 (26.8). Each run's rows show the turn applied to the Road's area 133000000 (`native_rt_sun_turn_applied`, the records and the
sun's shadow moved: `native_rt_sun_turn_state`). OBSERVED: no angle closes the gap; the best, the sun at 80°, adds about 5 to the frame
against a gap of 30. INTERPRETATION: under the trees the sun's direction is not what is missing; the authored light under cover is (5j).

**The Cemetery's black grass** (D-0321, a defect; the coordinator, 09:12; `i144-cg1`, build-5c3, the tour's Cemetery row, 09:27 to 09:43,
4 runs, each restored by hash, no fault; `tranche-5/runs-cg1.log`): four arms against the default (`i144-sz1-cemetery-nat`) and the
original, the look sweep's pictures (`tranche-5/sunzones/check-cemetery-grass-arrive.png`, `-sweep-1-2.png`; YAVG of the frame and of
the grassy slope, client box x 100 to 560, y 380 to 600, sweep 1 / sweep 2): original 102.0 / 95.0 (slope 82.5 / 77.9); default 86.2 /
78.7 (64.2 / 61.7); the sun's foliage pass off (`no-rt-sun-foliage`, the cards cast whole) 85.5 / 77.5 (62.7 / 60.5); the GI's rays
through the alpha cards (`rt-gi-skip-alpha`) 90.0 / 81.2 (67.3 / 64.7); the traced occlusion off (`no-rt-ao`) 90.6 / 84.0 (69.4 /
67.0). The fourth arm, `rt-sun-skip-alpha`, was refused by the module with the foliage pass on (`native_rt_sun_probe` `alpha` false):
it is the default again (87.4 / 78.7). OBSERVED: in every arm the clumps stay nearly black where the original draws them pale and lit,
in the sun as in the shade; the occlusion and the GI's cards give back 3 to 5 of the slope's 18. INTERPRETATION, with the High Wall's
finding above (`i144-t4u`, the grass lit as the original's only with `rt-fill-witness`): the grass's light in the original is the light
sets' fills D-0262 removed; neither the sun's shadow of its cards nor the GI nor the occlusion is the cause. Its test: the cover tool's
doses at the Cemetery (`i144-cv1c50`, `-c100`), queued after the cover series.

## Tranche 5j: the authored light under cover at a dose, a test tool; the disc follows the sun; the day under the eclipse (2026-12-01, branch `claude/nice-colden-4e8079`)

Thomas, 09:05 (« D'accord », the authored light under cover behind a flag at doses 0, 50 and 100 %, beside the original, with a
Firelink control), 09:30 and 09:31 (the drawn sun or moon moves with the light; the eclipse never), 09:33 (the lens flare the sun's
alone: ROADMAP's line), 10:04 (« Oui une option de test », the eclipse maps by day).

**The cover tool** (`rt-cover-light-50.flag`, `-100.flag`, a bounded run with the rays; `a4431f591`, step reviews 22 and 23, fixes
`fcc366feb`, `a1c9c6b72`): on the main view's traced frames the light sets' fills (lights 1 to 3, `ScaleFillRows`) are added back at the
dose in a copy the raster's lighting passes alone bind (`native_light_raster_`; the rays keep the zeroed block) and in the forward rows,
and GB4's baked diffuse ambient is scaled by the dose (`cover_scale.hlsl`, a blend pass) instead of zeroed; the traced GI stays composed.
Refused with `rt-fill-witness`, `rt-baked-ambient`, `rt-fill-traced`, and off for the session under the share variant's baked ambient.
Rows `native_rt_cover_light` (the dose) and `native_rt_cover_light_state` every 600th collect. Step review 22: H1 (the state row lived in
the fog tool's function) and H2 (the rays took the scaled fills) fixed, L2 to L4 fixed, L1 (the forward rows read the live dose: only on
the failure path) and L5 (the share variant, rt-view diagnostic) left; step review 23: three Lows fixed (the counter atomic, two
comments, the share variant's case).

**The series** (`Run-I144Fog.ps1 -Part cover`, `i144-cv1`, build-5j6 = `f3e5769df`, 10:52 to 11:25, 12 runs, each restored by hash, no
fault; `tranche-5/runs-cv1.log`; the originals the earlier series', the same saves and holds): YAVG of holds 1 to 3, native now / dose
0.5 / dose 1 / original: the Road 29.3 / 40.4 / 48.4 / 59.5; the Cathedral 16.3 / 21.6 / 27.8 / 34.7; the High Wall 57.9 / 63.6 / 67.4 /
65.7; Firelink (open, the control) 35.6 / 40.2 / 44.0 / 45.8. The Cemetery by the tour (`i144-cv1c50`, `-c100`, 11:25 to 11:32): its
grassy slope (sweep 1) 64.2 by default, 76.2 at 0.5, 86.3 at 1, the original 82.5; the clumps lit again as the original's
(`tranche-5/sheets-1201/cemetery-grass-doses.png`). OBSERVED: dose 1 brings Firelink, the High Wall and the Cemetery within about 5 % of the original
(the last two just above it), and leaves the Road and the Cathedral about 20 % short; the Cemetery's black grass comes back with the tool,
which restores the fills and GB4's baked ambient together (not separated by this run; INTERPRETATION: the fills, as the High Wall's
`i144-t4u` showed them alone; its cause, D-0321). The Cemetery's default (64.2) is `i144-sz1-cemetery-nat`'s, build-5c3; its doses
build-5j6 (5c3's `i144-cg1s`: 64.4). INTERPRETATION: D-0262's premise (the
traced GI replaces the fills) does not hold on these views. Sheets to Thomas 12:15 (`tranche-5/sheets-1201/`), his choice asked: the
fills back by default at dose 1 (recommended), or not.

**The drawn disc follows the turned sun** (`a1c9c6b72`, then step reviews 24 to 27: `4f81b2671`, `7db6ce7f7`, `f3e5769df`,
`c38501157`): under the turn tool or the zones' turn the first acting end publishes `native_sun_disc` onto its turned light
(`PublishNativeSunDisc`), the listed sky models take their disc rows whenever option 3, the turn tool or the zones are on
(`NativeSunDiscFollows`), an eclipse sky (o008960, o008961) never; the screen shafts aim at the turned disc. Step review 24's H1: the
Peak's dome o328120 (and its copy o531000), whose sun, moon and lower dome share row 0, had been left out: now listed as a `yaw` sky,
the row turned about the vertical through its own origin (25's M1), by an angle from the disc's azimuth about that origin, fixed while
the camera moves (26's M1). Left: 24's L1 (the listed skies' rows copied on their updates by default, bounded), 26's L2 (a refresh
recomposes identical rows), 27's M1 (the drawn disc's parallax from the camera: not measured, no row journals the direction after the turn; the final review's M1). **The Peak** (`i144-pk2`, build-5j6,
10:41 to 10:52, 3 runs, restored, no fault): `native_rt_sun_disc_model` o328120 listed, `rows` 1; the turn applied (`turned` 1,
`turn_on` true); the drawn sun now turns with the light about the vertical (sweep 1, absent before; sweep 4's authored disc gone;
`tranche-5/sheets-1201/peak-disc.png`). OBSERVED (the run's rows): DS3's own disc does not stand at its light: the unturned disc's
centre [0.964, 0.236, 0.119] (13.7° high) is 29.8° from the unturned sun [0.705, 0.643, 0.299] (40° high). INFERRED (a turn about the
vertical keeps both elevations): at 120° the disc is drawn about 26° below the light that casts the shadows, as in the original's
unturned sky. Raising the disc to its light would be a default change, Thomas's eye (to ask in the next thread; the final review's M1).
The moon (Irithyll, Anor Londo): no listed mesh draws it (`tranche-5/sun-disc-meshes/irithyll/REPORT-irithyll.md`), so it does not
follow a turned light, and under the turn tool or option 3 there the sun's rows lead (the final review's L10); by default only the
Peak is turned. YAVG arrival / sweeps 1 to 4: the original 102/154/155/165/118; 120° before 102/135/137/166/134;
120° with the disc 101/145/137/165/129; 105° 92/145/138/167/123; 135° 108/147/140/162/137.

**The three zones' angles** (`i144-zs1`, build-5c3, 09:43 to 10:41, 15 runs, restored, no fault; `tranche-5/sheets-1201/angles-*.png`;
mean YAVG of the five views): the Cemetery original 111.0, now 101.5, 60° high 98.4, 80° 93.5, turned 90° 90.3, 180° 79.2, 270° 78.6;
the Settlement 38.5, 26.7, 26.2, 25.5, 26.5, 40.6, 22.2 (180° brightens the yard, not the character under the roof); Farron 32.5, 26.1,
26.1, 26.1, 25.8, 26.0, 26.5. OBSERVED: no angle does better than the default at the Cemetery and Farron; the Settlement's character stays
lit by the bonfire alone at every angle. Recommended to Thomas: these zones' angles as they are.

**The day under the eclipse** (`study/ECLIPSE-CEREMONY.md`, `study/CEREMONY-ENGINE.md`): the eclipse is map ceremony 10 on m30_00,
m30_01, m31_00, m33_00, m34_01, m35_00, set by common event 230 once Aldrich and Yhorm are dead; no script sets it back. The test tool
`day-ceremony.flag` (`c38501157`, step review 28: no High or Medium; L1 to L3 fixed `875a38bac`, L4 left as every test flag) detours the
CeremonyParam row lookup 140E27270 so those maps' rows 10 read as their row 0 and, since `83183fe24` (the final review's M4), m31's 30 (the eclipse's
distant view, layer 10, gparam 30) as its 20 (the first visit's, layer 0, gparam 20), its 20 untouched; dy1 ran before that fix, m31's 20
and 30 then read as row 0 (the Settlement seen from the High Wall). The map's own ceremony, the events and the save keep the game's
values: INFERRED (140486A20 stores GameMan+0x10 from a row's +0x08; caller 140845740 unread; no save compared after a run). **Its runs** (`i144-dy1`, build-5j8 = `875a38bac`, 12:17 to 12:40, 6 runs, restored by hash, no fault;
`tranche-5/runs-dy1.log`; against `i144-sz1`'s native and original, the same saves, under the eclipse): each run journals
`native_day_ceremony` on and its own map's rows remapped (the High Wall 30000010, Lothric 30010010, the Settlement 31000010 and
31000030, the Road and Farron 33000010, the Cathedral 35000010; m31's at every load), m31's rows first by the apply `140616D36`, each other map's own row first by
`140CE5F95` or `140CBA323`. YAVG arrival / sweeps 1 to 4, original (eclipse) / native (eclipse) / native with the tool: the High Wall 65/52/71/64/53,
58/52/70/60/44, 108/81/113/109/85; the Settlement 40/42/33/37/41, 27/31/22/27/27, 36/42/25/29/32; Lothric (indoors) 57/58/54/48/58,
53/56/52/43/51, 55/58/53/44/53; the Road 60/57/88/74/65, 29/26/38/32/23, 33/27/43/37/25; Farron 33/40/33/32/25, 28/29/23/29/22,
27/28/22/27/21; the Cathedral 35/36/41/42/42, 17/19/21/23/23, 18/19/22/25/23. OBSERVED (`tranche-5/sheets-1201/day-*.png`): the eclipse
and its red sky leave; the High Wall in a pale daylight, the Settlement's open views in a grey-blue day; the indoor and covered views
barely move. Sheets to Thomas 12:45.

## Tranche 5c.2: the effects' fog colour, a test tool that finds nothing to patch (2026-12-01, branch `claude/nice-colden-4e8079`)

The plan: [tranche-5/PLAN-5C.md](tranche-5/PLAN-5C.md) « 5c.2 » (its READ: 140264230 builds a draw context's cbFog at ctx+0x880 with
14014E900 and uploads it at once, Col0 at ctx+0x4D0 and the instance position at ctx+0xA10 written before; a Sonnet reading, the copies
at 140265B65..BB4 and the wrapper 141920300 checked by the pilot). **The tool** (`rt-fog-effects.flag`, a bounded run's, refused without
`rt-fog-forward`; `ebb870560`): effect_draw's `Update` offers a block of the cbFog's shape (`[src - 0x880 + 0x120] == dst`) to
`ApplyNativeRtFogEffect`, which gives it 5c.1's rows from the cell's fog state. *Step review 29* (ebb870560; no High, 1 Medium, 4 Low):
M1 the GPU particles' 263A60 blocks matched the shape with a Col0 and a position 263A60 never writes: only a block whose thread's last
probe query was made at its own ctx+0xA10 is patched (`unqueried` counted); L2 the thread-affinity scope and its row; L4 the plan;
L1 (the size guard 0x60: writes stay in the copy, and the gate makes the match a 264230 upload) and L3 (a second cell lookup: cheap,
kept as the fog-aware search) answered (`aa9956bac`). *Step review 30* (aa9956bac; no High, 1 Medium, 4 Low): M1 the runner's check
vacuous: a fogfx run needs a queried block; L1 the pointer cleared before each effects' execution; L2, L3 the comments and the plan
(`4424e688b`); L4 (a namespace-scope thread_local, as the file's others) left. *Step review 31* (4424e688b; no High, 1 Medium, 2 Low):
M1 the runner's build check names the reviewed tool's count; L1, L2 what is read and what inferred of 2A4EB0 (`7b55e62a5`, `696fc3ee7`).
**The series** (`Run-I144Fog.ps1 -Part effects`; `tranche-5/runs-fx1.log` to `runs-fx3.log`; each 2 runs at Firelink, restored by hash,
no fault; the runner stopped each at its check): `i144-fx1` (build-5k1, 12:58 to 13:03) offered 249,000 blocks, every one without a cell
state (the cells are requested only by the probe query); `i144-fx2` (build-5k3, 13:18 to 13:24) 238,800 offered, every one unqueried;
`i144-fx3` (build-5k4 = `696fc3ee7`, the queries counted, 13:33 to 13:38) 227,400 offered, 0 probe queries in the run, none elsewhere.
OBSERVED: at Firelink no effect draw queries a probe, so no effect has a cell state and the gate leaves every block as DS3 built it.
INTERPRETATION: Firelink's flames and embers are not lit by the probes; the effects' fog colour cannot come from the probes' cells there; the
unlit effects would need their own position and Col0 source read in 140264230 (what ctx+0xA10 and ctx+0x4D0 hold when the query is
skipped), not done. The tool stays a test tool, no default proposed; 5c.2 stops here (the Road and the High Wall not run). Since
`83183fe24` (the final review's L2) the query's pointer and count are kept only while the flag is on.

### Reviews at the merge (5g to 5c.2)

On `main...bb9a7a947` (main `37b6ecb2f`, build-5k5 EXIT0). *The final review* (no High, 4 Medium, 11 Low): M1 the Peak's disc follows
in azimuth only, about 26° below its light, and the record said it stood where the light comes from: the record corrected (5j: DS3's
own offset, INFERRED after the turn; raising it is Thomas's); M2 the decisions in force said the disc unchanged: D-0327 written from
Thomas's words of 09:30 and 09:31, D-0325's disc marked superseded; M3 the cover dose's sentence overstated: rewritten (as the
integrity review's M1); M4 day-ceremony mapped m31's distant views to row 0: 30 now reads as 20, 20 untouched (`83183fe24`);
L2 (the 5c.2 pointer and count only under the flag), L3 (rt-fill-traced-open reported without rt-fill-traced), L4 (« nothing
persists » INFERRED), L5 (the detour's bookkeeping cannot throw) fixed in `83183fe24`, *step review 32* (no High or Medium, 3 Low: the INFERRED claim's basis and its exception GameMan+0x10, event
232's 20/30 split cited, a refusal's wording; fixed in the next commit); L6 the stale records (STATE,
5g, PLAN-5C, the studies, this file's Evidence and Artifacts), L7 the Kiln, L8 the first callers, L9 an interpretation, L10 the moon:
corrected; L1 (the disc's rows and refresh in default play: bounded, the rows are the disc's witness) and L11 (the sky lists by name,
not from the meshes' bone sharing: data D-0161 allows, one row a sky) left. *The integrity review* (1 High, 1 Medium, 4 Low; no test
weakened, no special case, no work cut, every recomputed number exact): H1 the allow list's `PublishNativeSunDisc|rows` reason
rewritten without a word here: named below (Artifacts), its use widened to the sun's turn and the zones, still under
`native_sun_disc_lock`; M1 the dose sentence; L1 the 10 % group (the Kiln and the Peak named outside); L2 the Cemetery's cause (the
fills and the baked ambient together); L3 the Cemetery default's build; L4 5c.1's rows at the bound: all corrected in the text. Merged `703bc3265` (14:22); the launcher rebuilt (EXIT0, 199 PASS lines),
the start check passed (14:30 to 14:31, restored); the rotation deleted 8.3 GB (22 build folders, 149 raw frame folders), 355 GB free.

## Tranche 4's windows: closed on the evidence and the code (2026-12-01, branch `claude/zealous-kapitsa-51353d`)

The CONTRACT's last tranche-4 item, « the visible windows as emitters of the outside light ». **OBSERVED earlier**: the bank's lights
named windows change nothing when cut, seen from the Grand Archives' and the Ringed City's bonfires (tranche 3, `i144-t3i`: −0.00
and +0.01 stop), at Lothric (`i144-t3r`, 43 lights) and at Irithyll; Lothric's hall has closed bays and its rays already meet its two
openings (« Next » 8, second series). **OBSERVED in the code**: the GI's and the reflections' rays (`TraceSurface`, `rt_reflect.hlsl`)
and the AO's take `RtMaskViewBits` alone; an instance with no surface slice (glass, the sky's pieces: forward-only or transparent,
no depth write) has its view bit replaced by `RtMaskForward` (`RtInstanceMask`, `rt_scene.h`), so those rays cross the glass and
meet the sky or what lies beyond: the outside light through a window already reaches the room. A window drawn as a G-buffer surface
with an emissive texture is met by those rays, its emission counted in the GI's hits (the RT level's one bounce, the PT level's two;
« The emissive triangles as sources » above). **INTERPRETED**: a window as an emitter would count that light twice; nothing is
built. Left as a refinement, not a gap: the sun's rays stop at a transparent slice that casts (`RtSliceCasts`, class 2, as DS3's
cascades draw it), so a stained glass casts an untinted shadow, as the original's cascades are INFERRED to (a depth map holds no tint; not
witnessed on a sheet); and a stained glass drawn forward-only, emissive or tinted, gives the GI no light of its own (the rays cross
it to the untinted sky): which class the Ringed City's stained glass is was not read (the integrity review's L4). Tranche 4 is
complete but for these two refinements.

## Tranche 5c.3: the opaque sky's and the water's fog after their draw, two test tools (2026-12-01, branch `claude/zealous-kapitsa-51353d`)

**The tools** ([PLAN-5C](tranche-5/PLAN-5C.md) « 5c.3 », its design and its named departures (1) to (9)): `rt-fog-veil-sky.flag`
draws the sky models' 0x1F rows with a zeroed fog entry, then `fog_veil` (kind 14) fogs once, with the sky's record and the lit
colour, the pixels whose depth was 1 at the forward block's start and whose lit colour a 0x1F row changed; `rt-fog-veil-water.flag`
the same for the water models' 0x27 rows, after the surface, where it brought the depth nearer than t56. fog_apply and t45 as by
default; rows `native_rt_fog_veil`, `native_rt_fog_veil_state`, `native_rt_fog_veil_failed`. Commits `031ef6e3f`, `150cf212b`
(the runner's checks), `e5eed6856`, `64aac82b0`, `78b1983ab` (the step reviews' answers); `build-5v3` (`64aac82b0`, 187 PASS lines, 0 FAIL;
`78b1983ab` changes a guard that cannot trip and comments, compiled at the merge's complete build).

**Step reviews.** *Step review 33* (`a5152aa3e..031ef6e3f`): no High; three Mediums, six Lows. M1 the runner did not check that each
mode was taken and drawn (`150cf212b`); M2 C4 copied again after the sky's veil (`e5eed6856`, withdrawn in `64aac82b0`); M3, L1, L3, L4
named in PLAN-5C (departures (6) to (9)); L2 the sky groups built only under the veil; L5 two comments; L6 the water's witnesses.
*Step review 34* (`031ef6e3f..e5eed6856`): one High, three Mediums, four Lows. H1 the cost part asked the water's veil where this
runner's saves draw none: Firelink alone; M1 the first design left the background unfogged in fog_apply (a veil bit) so t45 read it
unfogged: the sky's pixels are now picked by the colour a 0x1F row changed, fog_apply unchanged, two HDR copies, the veil bit and the
re-copy withdrawn; M2, M3, L1, L2 the records; L3 the failed row per mode; L4. *Step review 35* (`e5eed6856..64aac82b0`): no High;
three Mediums, four Lows. M1 (a blended 0x1F row over the background), M2 (a sky the walk did not take, fogged twice), M3 (the
default's picture INFERRED unchanged, to compare with pre-5c.3 runs), L2 (the colour compared by value) the records; L3 the cost part's
veil not at the Road (no sky the walk takes at its view); L4 comments and the sky mode's slots checked by the guard; **L1 left**: one
failure string shared by both modes in the state row (each mode's own `native_rt_fog_veil_failed` row carries its mode).

**The sheets** (`i144-v1`, 15:55 to 16:49, `build-5v3`, the ASUS, not a measure; 20 runs, every check passed, 20 restorations;
`evidence/I-0144/artifacts/tranche-5/veil-v1/`: `veil-sky-sheet.png`, `veil-water-sheet.png`, the x4 difference pictures, `read.json`;
hold 3's still, the client area). OBSERVED, the last state rows: the sky's veil drew 1,974 to 3,373 frames a run at the High Wall
and Irithyll (one sky model, one 0x1F row at the High Wall, two at Irithyll), refused 2 frames for want of a record (the first
frames), no failure; the water's 1,975 to 4,078 frames at Farron, Firelink and Irithyll, one water model at Firelink and Irithyll,
12 at Farron with two distinct records (the first given to every pixel, departure (6)), refused 1 frame, no failure.

- **The sky** (frame-mean luma differences, 0 to 255, the top third in brackets): the veil against the default 4.9 (8.0) at the High
  Wall, 4.2 (3.4) behind it, 5.2 (8.4) at Irithyll. Against the original, the top third's mean colour: High Wall original (78.0, 54.7,
  47.8), default (77.0, 52.1, 44.9), veil (82.1, 60.1, 54.8): the veil lightens and greys the eclipse's sky, further from the original
  than the default (top third's difference 4.8 to 11.1); behind it (90.9, 64.1, 52.4), (91.5, 63.5, 51.5), (92.8, 65.1, 53.6): within 2; Irithyll (79.5, 100.9, 110.0), (82.2, 103.2, 111.5), (81.3, 102.3, 110.9): the veil a little nearer. No seam between the far
  terrain and the dome is seen on the default's stills at these views (the reason 5c.3 was planned, DESIGN §7). Irithyll's back view
  witnesses nothing: no sky in its frame, and `i144-v1-irithyll-fogvs-back`'s camera stands offset from the other two runs (the 28.4
  difference is the offset, not the veil).
- **The water**: at these three views the water drawn is off the frame or under a few pixels; the differences (0.8, 1.3, 2.7) are the
  flames and particles (the difference pictures). Not witnessed on a picture.
- **The default unchanged: INFERRED from the code, not measured** (step review 35's M3; the final review's M1). Without either flag
  every new path returns before any work and fog_apply computes the same expression (FogEval). The pictures do not settle it: the
  default's runs against the same views' runs of earlier builds read 2.41 at the High Wall, 0.98 at Firelink, 6.95 at Irithyll, 0.72 at
  Farron, 11.67 behind Irithyll (`i144-f5b-irithyll-fog-back`, against a default-to-original 7.98 there), and the « spreads » beside
  them (1.92, 1.04, 7.52) pair two different builds each (`build-5j6` and `build-5c2`, `build-5f4` and `build-5f8`), so they hold code
  changes, not one build's noise. A same-session pair of `b95a75881`'s build and this one was not run.

FIXED-TOUCHED(I-0140 t2 pass 0x21): the forward_tail lambda gained only the veil's split and passes under the two test flags; without them the rows, their order and C2 are unchanged (RETEST « Touched since the fix »); no witness rerun.

**Unmeasured departures** (the final review's M2, M3; PLAN-5C (6)): the sky mode fogs again every pixel of the background a 0x1F row
changed, sky or not: a non-sky 0x1F row (alpha-tested forward meshes), a sky model outside `rt_sky_groups` and one
`ApplyNativeRtFogVeil` skips are fogged twice; no row counts them (the High Wall's state rows read `sky_groups` 1 where 5f's census
lists four sky-rule instances, o008960, 901003, 901030 and 901020: whether the other three draw 0x1F rows is not read). The water mode
gives the first water model's record, in the collect's order, to every pixel the surfaces brought nearer (Farron: 12 models, 2
records), a record that can change when that order does. Both stay on the tools, which are not the default; a stencil mark of the
zeroed rows (or a record index) is the exact rule, for whoever takes the tools further.

**INTERPRETED**: the tools work as built, and the sky's veil does not bring the eclipse's sky nearer the original (DS3's own dome fog,
taken at its vertices, is what the original shows); the water's is not witnessed. Both stay test tools, the default unchanged; nothing
is put to Thomas. The horizon seam stays D-0320's named limit, unwitnessed.

## The traced fog's cost, a clean measure (« Next » 12; 2026-12-01, branch `claude/zealous-kapitsa-51353d`)

`i144-c1` (16:56 to 17:31, `build-5v3`, the PC entirely free, 11 runs, 11 restorations, every `baseline.json` measure true and debug
layer disabled; 1920x1080, TAA, a hold of 70 s with `test-freeze-ai` and a still every 30 s (every configuration alike: the absolute times are
those of a run with the AI frozen); medians of `native_rt_gpu`'s windows of 600 frames (the last one partial in some runs), the first
two dropped, 4 to 10 windows a run; `evidence/I-0144/artifacts/tranche-5/gpu-i144-c1.tsv`, `runs-c1-cost.log`). MEASURED, ms of GPU a frame:

| View | default: frame (rt_fog, fog_apply) | no-rt-fog | rt-fog-local (5b.2) | the veil (5c.3) |
|---|---|---|---|---|
| Firelink | 16.61 (0.59, 0.04) | 16.60 | 17.01 (rt_fog 0.73) | 17.07 (sky and water) |
| The Road | 29.75 (1.37, 0.04) | 28.28 | 29.91 (rt_fog 1.50) | not run (no sky the walk takes) |
| The High Wall | 24.46 (1.94, 0.04) | 22.48 | 24.75 (rt_fog 2.15) | 24.75 (sky) |

The fog's zones cost 0.6 to 2.0 ms (its volume pass; fog_apply 0.04); the frame rises by as much at the Road (+1.47) and the High
Wall (+1.98); at Firelink the frame does not move (16.60 to 16.61); `rt_reflect` there reads 11.19 to 11.81 ms across the four configurations
(the highest without the fog), one run each, so why the fog's 0.59 ms does not show is INFERRED (no repeat run measured one
configuration's noise). The shadowed variant adds 0.13 to 0.21 ms to `rt_fog`; the veil, whose passes and copies have no zone of
their own (departure (9)), raised the frame by 0.46 ms at Firelink (the sky and the water: above every other configuration there) and
0.29 ms at the High Wall (the sky; `rt_reflect` alone rose 0.15 of it), one run each, no repeat to separate it from noise. For workstream 15 (the
optimisation, D-0304): the volume pass's 1.4 to 2.0 ms outdoors.

### Reviews at the merge (tranche 4's windows, 5c.3, the cost)

*The final review* (a fresh Opus at xhigh, `main...1d8b63cfc`, the diff, the CONTRACT and six criteria): no High; criteria 1 to 4 held
by the code (no flag: every new path returns early, fog_apply's expression moved unchanged into FogEval; the zeroed rows, copies,
transitions and lifetimes; the rows and the runner's checks), the cost table and the sheets' colours recomputed equal, the FIXED
line true, the 68 VALIDATED blocks unaltered. Three Mediums, nine Lows. **Answered** (records, this commit): M1 the default's
unchanged picture was written OBSERVED on pairs of different builds and left out Irithyll's back pair: rewritten INFERRED from the
code, every pair given; M2 the sky mode's double fog and M3 the water's one record are unmeasured: « Unmeasured departures » above
and PLAN-5C (6), the tools left as they are (not the default); L1 the guard changed after `build-5v3` compiled in `build-5vm`
(`a7475a20b`, complete, the same 187 PASS lines, 0 FAIL), the veil's constants encoding left untested (inline, the offsets static-asserted);
L2 the veil's cost INFERRED; L3 the copies' overlap (the HDR copy as C4 on non-water frames, the depth as t56 on forward-depth frames)
and the constants' larger upload on every frame named in PLAN-5C (7) and (9); L4 the copies kept until Close, left (a test tool's);
L5 the state row's buffer (760 bytes, about 810 at the counters' theoretical maxima), left: unreachable with real counters, for the
next code change of the row; L6 tranche 5's CONTRACT item « m32's slot-0 shafts under PT » has no record: named left in STATE with
the `FogPass` test; L7 the Conclusion gained the day's paragraph; L8 ROADMAP's line shortened under its size; L9 the reading script
committed (`tranche-5/Read-I144Veil.py`). *The integrity review* (`main...a03f2a9c7`, the RESULT's sections): no High, no Medium;
no check weakened, no scene keyed, no work cut during the measure, every sampled number recomputed equal. Seven Lows, all answered
in the records (this commit): L1 the veil's cost given as measured, one run each; L2 Firelink's `rt_reflect` spread across
configurations, the frame's stillness INFERRED; L3 the Conclusion's Firelink; L4 a forward-drawn stained glass's own light, not read,
named beside the untinted shadow; L5 one counting rule for the PASS lines; L6 « within 2 »; L7 the cost runs' frozen AI, stills and
partial windows.

*After the merge* (`971bac92f`): the launcher rebuilt (187 PASS, 0 FAIL), the start check passed (18:15, restored), the rotation 1.8 GB
(and this branch's `cache-5v`, `build-5v1`, `build-5v2`, 1.3 GB).
