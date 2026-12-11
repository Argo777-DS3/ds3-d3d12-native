# I-0144 result, part: tranche 6, its rest, the cutscenes' fills, the bridge, 32000010's hold 9

One part of [I-0144's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane A): the conclusion, the
evidence, the uncertainty and the artifacts stay in the index; the text below is moved unchanged.

## Tranche 6 and tranche 5's rests (2026-12-01, branch `claude/zealous-kapitsa-51353d` restarted from `main` `ab3107b0d`, then `claude/nostalgic-chaplygin-d2e683`)

**m32's slot-0 shafts under PT** (the CONTRACT's tranche 5 item, I-0138 RCA-SHAPE3 §5). `i144-pp1` (18:25 to 18:36, `build-5vm` =
main's code, the ASUS, not a measure; Archdragon Peak's bonfire, the bell not rung; the runner's part `peakpt`; 4 runs, 4
restorations; `evidence/I-0144/artifacts/tranche-5/peakpt/peakpt-sheet.png`). OBSERVED: the PT level taken (`native_rt_level` pt, 4
bounces); the screen shafts' pass issued the same 39 draws (alpha 1) at the RT and PT levels and without the traced fog (`native_yebis_shafts`),
what they add to the picture not measured (the pass draws even at weight 0; RCA-SHAPE3 §3 had the same row from Thomas's session); at the
bonfire's view no streak shows in the original nor in the native runs' four stills. The native runs had the Peak's default turn (D-0326,
the sun and the disc turned 120 degrees, the shafts aiming at the turned disc) against the original's authored sun: not a like-for-like pair
for the shafts (the final review's H1; the part now runs its natives under `no-rt-sun-zones`). Luma, the client area from (8, 31), ffmpeg
signalstats YAVG, holds 1 to 3 (`tranche-5/peakpt/yavg-client.tsv`): the original 100.0, RT (DLAA) 98.7 (95.8 to 101.1), PT 100.0, PT without
the traced fog 105.6 (a first correction measured the whole capture, its caption white in the original and dark natively: wrong, kept as
`yavg-whole-capture.tsv`; the final review's H3). Not closed: the rays Thomas saw face the low sun from the bridge mark (-94.96, 55.92,
221.38): a run there needs a teleport step (a T step, as « Next » 13's) and RCA-SHAPE3 §5's own test (the original with
`yebis-draws-capture` and `shaft-observe`, the native with the screen shafts on and off, `no-yebis-shafts`, the difference by region; the
final review's M1). The screen shafts still draw at the Peak although D-0323 retires them where the traced ones show: whether the traced
shafts show there is what that run reads.

**D-0328 (Thomas, 2026-12-01 18:42, his « 1. Oui 2. Oui 3. Oui » to the coordinator's three questions, `cmsg_01WS3kM3ZoUH1zM6HanT1et6G9Enhn2LvzZiAGdJtsxE1k`).**
(1) 5j's cover at dose 1 is the default with the rays, play sessions included, at the RT level alone for now (the pilot's provisional scope,
not Thomas's words: the cover was never measured at the PT level, its step review's M3; to put to him with a PT pair; at the PT level too since `i144-cp1`, « The cover at the PT level » below) (`20_startup_phases.inc`; `no-rt-cover-light.flag` the way back,
`rt-cover-light-50.flag` the half dose, both a bounded run's; the row `native_rt_cover_light` now `"default":true` with its dose). (2) The Peak's
120 degrees confirmed (D-0326, nothing to build). (3) A `yaw` sky's disc is turned after its azimuth about the horizontal through its row's
origin until it stands on the light as seen from the camera (`05_selected_scene.inc`, `TurnNativeSunDiscRows`; first aimed from the origin, see below); the row's lower dome and moon tilt with it;
`rt-sun-disc-yaw-only.flag` keeps DS3's own elevation. The cutscenes' provisional fills (D-0279, D-0282; this tranche's first item): with
the map sets' fills back at dose 1 on every traced main-view frame, a cut's own sets keeping theirs is no longer an exception but the
default's rule at the RT level (the pilot's reading); at the PT level and under `no-rt-cover-light` the exception still holds: the item stays
open for the PT level (the final review's M3; « The cover at the PT level » below).

**Relief and contrast under the cover** (Thomas, 18:47: « Tant que ce n'est pas plat de toute façon, car pour moi le plus important c'est le
relief et le contraste »). `Read-I144Contrast.py` on 5j's series (`i144-cv1`, holds 1 to 3, the client area from (8, 31), one run a variant; the
originals `i144-f5b-*-orig`, the High Wall's `i144-sk1-highwall-orig`; `tranche-6/contrast/cv1-*.tsv`): the local contrast (the RMS of luma
minus its box mean of radius 8 pixels, screen levels), without the cover / dose 1 / original: the Road 10.1 / 12.1 / 14.7, the Cathedral
11.0 / 11.4 / 12.6, Firelink 10.5 / 11.1 / 12.0, the High Wall 14.1 / 13.5 / 14.1 (radius 32 alike); the luma's standard deviation
barely moves (the Road 33.0 / 31.8 / 33.8). OBSERVED: the absolute local contrast rises with the level at three places of four and stays
under the original's everywhere (the High Wall about 4 % lower); the relative one (over the level, `rel8`) falls by 15 to 40 % at all four,
toward the original's (the Road 0.35 / 0.25 / 0.25, the Cathedral 0.68 / 0.41 / 0.36), the shade lifted (the Road's p5 5.1 to 14.1).
Whether that is « flat » is an INTERPRETATION: the pilot's: the relative relief falls toward the original's and passes under it at Firelink (0.253 against 0.263) and the High Wall (0.201 against 0.214), and at the Peak (0.174 against 0.194, `i144-d328b`) (the last final review's M2); 5h's reading (the
fills, unshadowed, lower the relative relief) stands (the integrity review's M1).

**The shadowed variant and the witness `i144-d328`** (Thomas 18:50, unshadowed light is « de la lumière magique »; the coordinator asked a
shadowed variant beside the default). `rt-cover-shadowed.flag` with `rt-fill-traced.flag` (a bounded run): GB4's baked ambient at dose 1, the fills
out of the raster's lighting and the forward rows, drawn by 5h's pass with one ray each (`renderer.cover_fills`). Step review (`c61d331fe..`):
H1 the runner's 5j checks stopped every native run on the new default (fixed), M1 the disc's pitch journalled (`pitch_deg`) and `d328`'s checks
(fixed), M2 the lower dome's tilt (the sheet's), M3 the cover at the PT level never measured: the cover now at the RT level alone (the pilot's scope, not D-0328's words: its LOG entry stays Thomas's text, D-0309),
L1 a share variant skips a frame, not the session (fixed), L2 the comments (fixed). The series (`build-6a3` = `bd34762a2`, 19:02 to 19:24, 8 runs,
8 restorations, no fault; `tranche-6/runs-d328.log`; the originals `i144-f5b-*-orig`; `tranche-6/contrast/d328-*.tsv`, client area, holds 1 to 3):
YAVG / local contrast (radius 8), original, the default (cover), without it, the shadowed variant: the Road 59.3 / 14.7, 48.3 / 12.1, 29.2 / 10.1,
38.5 / 10.7; the Cathedral 34.6 / 12.6, 27.6 / 11.4, 16.0 / 11.0, 16.2 / 11.0. OBSERVED: shadowed, the fills give back almost nothing under the
cover (5h's finding: a directional ray is cut by the canopy or the roof); what returns is, by INTERPRETATION, GB4's baked ambient (the Road +9.3, the
Cathedral +0.2; not separated by a run: no arm has GB4 alone; the integrity review's L2); the relief follows the level. INTERPRETATION: the fills are the authors' stand-in for the sky's and the bounce's light under a cover; a
ray to infinity is the wrong test for them; a short ray (contact shadows, a few metres) would keep their relief and remove the light where an
object stands close (not built; for Thomas). The Peak (`raised`): `pitch_deg` 12.4, the disc aimed from the row's origin, about 1,100 units under
the camera, so still under its light seen from the camera: the aim is now the camera's (`05_selected_scene.inc`, the sphere's point along `to`).

**The Peak, aimed from the camera** (`build-6a4` = `7490d4d0c`'s native tree, `i144-d328b`, 19:28 to 19:34, 2 runs, restored, no fault;
`tranche-6/runs-d328b.log`, `sheet-peak-d328.png`, `contrast/d328-peak.tsv`): `pitch_deg` 22.0 by default, 0 under `rt-sun-disc-yaw-only`. The
bonfire's hold does not face the sun: the disc and the lower dome's tilt are not seen on these stills (a view toward the sun is left, M2).
YAVG (client area, holds 1 to 3): the original 100.2, raised 118.4, the old height 117.2 (hold 2 differs by 5 between the two, the rest within 1).
`i144-d328` (build-6a3, the disc aimed from the origin) gave 113.7 and 116.9: the spread between series (about 5) is as large as the two arms'
difference. OBSERVED: with the cover's default the Peak stands about 13 to 18 % above the original (113.7 / 100.2 to 118.4 / 100.2, the second integrity review's L1); no arm without the cover at 120 degrees
was run (D-0326's own record: about 99 at 120 degrees, another build), so the lift is about 15 to 19 and its split between the fills and
GB4 is unknown (the integrity review's L1); said to Thomas with the sheets (19:36, `cmsg_01WS3kM3ZoUH1zM6HanT1et6K7EFP8aaQua1HV3PZea4yL`, with the contact shadows' proposal). Outside `d328` the runner no longer checks the cover's dose on
the new builds; the `cover` part's « fog » arm and the `canopy` part's « dlaa » arm, which became the covered default, carry
`no-rt-cover-light` since `8474412a6`, so they keep their baselines (its L3; the second integrity review's L2).

**The final review of the D-0328 tree** (`main...9ab120154`). H1 the Peak's pitch never pictured (the arms facing the sun: `d328`'s `peak-raised-back`, `peak-yawonly-back`, run before the merge); H2 the Peak's overshoot (said to Thomas, above; `d328`'s `peak-nocover` arm); M1 STATE (rewritten); M2 the RT-level scope (the pilot's, above); M3 the cutscene item (open at the PT level, above); L2 the records (above); L3 the runner's baselines (`peakpt`'s and `fills`' arms without the cover); L4 `d328`'s Peak arms (added). Answered in code at `f5984addf`: L1 the comments (the camera's aim), L5 the cover's state row capped at 8 in a play session, L6 no scaling work at dose 1 (the copy is the block; the forward rows as read), L7 a dose of 0 clears the fill rows' w lanes too (the unit test), L8 a share-variant frame skips the cover with no failure recorded (its forward rows skip it too since `a124dc74f`). **M4, left for Thomas with the contact shadows**: under the cover the raster's lighting has the fills and GB4 while the rays' hits (`native_light_constants_[2]`, the fills zeroed, no GB4) do not, so a reflection under a canopy shows its surfaces at D-0262's level (the Road about 29) while they are seen directly at about 48 (INFERRED from the code, no reflection witness run); the original's reflections show the fill-lit surfaces. Dosing the hits' fill rows is the fix if a witness shows it; it waits on the cover's final form (contact shadows or not).

**The step review of the camera aim and the lows** (`7490d4d0c~1..f5984addf`, native): no High. M1 the `yaw` sky re-aimed in one jump at each 15 m refresh (about 0.18 degree of the dome, computed from `i144-d328b`'s rows), against step reviews 25 and 26's « no step »: the sky discs refresh at each metre while a `yaw` sky is listed, at 15 m otherwise (`10_options_and_passes.inc`, about 0.012 degree; a refresh composes the listed sky models' poses alone; its cost not measured). M2 a baked-ambient share frame's forward rows kept the cover: the collect now skips it on the same test. M3 a dose of 0 left -0 or NaN from a negative or non-finite source: the row's 16 bytes now cleared, the unit test with such sources. L1 the comments (fixed). L2 the silent fallbacks (no intersection: the aim stays `to`; the far root outside the sphere) and no `shown_to` in the row: left (the Peak's camera stays inside the disc's sphere, radius about 4,678). L3 `rel` computed twice and an 80 KB copy at dose 0 (a test tool's path): left. L4 `cover_rows` and `cover_collects` outside the thread-affinity list (atomic; outside its judge's scope): left. Built `build-6a6` (`a124dc74f`).

**The Peak facing the turned sun, `i144-d328c`** (`build-6a6` = `a124dc74f`, 20:08 to 20:19, 4 runs, 4 restorations, no fault; `tranche-6/runs-d328c.log`, `sheet-peak-d328c.png`, `contrast/d328c-peak.tsv`; client area, holds 1 to 3). YAVG / local contrast (radius 8): the original turned half a turn from the bonfire's hold 168.5 / 15.8, the default (`raised-back`) 169.5 / 16.9; the bonfire's hold without the cover 97.6 / 20.8, against the original's 100.2 / 19.4 (`i144-sk1`) and the default's 118.4 / 20.6 (`i144-d328b`). The « half turn » is the runner's name for 2000 units (`Run-AlphaCast.ps1`'s comment); d328e's stills give about 120 degrees
for 500 units, so the turn's true angle here is not known (the second integrity review's L4). `pitch_deg` 22.0 by default (21.99 to 22.04 as the camera turns), 0 under `rt-sun-disc-yaw-only`. OBSERVED: the half turn gives the same view in both (the original's own sun not turned); the disc stands at about 40 degrees of elevation (`to`'s y 0.643), above the frame's top (about 17 degrees): it is not on these stills, nor is the lower dome's rim distinguishable from the original's misty horizon; the two pictures are alike in level and relief. The `yawonly-back` arm's turn did not land on the same view (another direction, a tower and cliffs: `LookSweep` not repeatable here), so the tilt's own effect is not isolated (its YAVG 139.8 not comparable). The cover's lift at the bonfire's hold: 97.6 (`build-6a6`) to 118.4 (`build-6a4`, `i144-d328b`'s rows copied into `d328c-peak.tsv`), about +21 across two builds of the same cover code (the raise's re-aim of the screen shafts, `06_pass_programmes.inc`, not isolated); the original 100.2: the default about 18 % above it (the last final review's L2). Left: a view raised toward the disc (the runner has no vertical look) for the disc itself.

**The second step review** (`f5984addf..a124dc74f`, native): no High, no Medium. L1 the share bit read at two moments (collect and render: one frame apart on a test tool's switch; as `rt_pt`): left. L2 the 1 m refreshes spent the journal budgets: the metre cadence only while a `yaw` sky is listed, the camera's refreshes on a budget of their own (8) (`6d758c8b0`; `scripts/thread-affinity-allow.json` allows `05_selected_scene.inc|RefreshNativeSunDiscPoses|camera_rows`, an
atomic `fetch_add` under `model_pose_lock`, its only caller `PublishNativeSunDisc`: the second integrity review's H1). L3 dose 0 in
place untested: tested. L4 the records (fixed). Then C4459 (a local `journal` hid the global, `build-6a7` failed): renamed
(`67f567a95`); `build-6a8` (186 PASS, 0 FAIL).

**The raised disc pictured, `i144-d328d` and `i144-d328e`** (`build-6a8` = `67f567a95`, not the final tree: `8474412a6` then set `native_sun_disc_yaw_listed` under the lock and only with
disc rows (the last final review's L4) and added the cover row's `"pt"` field (L9); the Peak's dome has disc rows, so its cadence is
INFERRED unchanged, not run on `build-6a9`: the second integrity review's M2; 20:48 to 21:10, 8 runs, 8 restorations, no fault; `tranche-6/runs-d328d.log`, `runs-d328e.log`, `sheet-peak-d328d.png`, `sheet-peak-d328e.png`, `contrast/d328d-peak.tsv`; `LookSweep` gained a pitch on its first turn, `Run-AlphaCast.ps1`). d328d (the half turn raised by 180 units, about 16 degrees, and the bonfire's view lowered by 120): YAVG raised 92.4, yaw-only 92.3, the original 97.8 (up); raised 116.0, yaw-only 115.1 (down); no disc in frame, no band under the horizon seen (the lowered view shows the ground). d328e (eight turns of 500 units, about 120 degrees each, the camera raised by 420 units with the first; the views repeat every third turn): OBSERVED on `sweep-2-2` and `sweep-5-2`, the default's disc drawn whole in the open sky, above the grass, no seam or tilted dome seen; under `rt-sun-disc-yaw-only` and in the original (its sun not turned) no disc in those views. `pitch_deg` 21.98 to 22.02. The last final review's H2 answered by these pictures; the anti-sun horizon's band not seen (no view there shows sky under the horizon).

**The VALIDATED marks at this merge** (the last final review's M4): no marked block changed (`Test-ValidatedMarks.ps1`: 68 and 85 found unchanged), but the cover lifts the light around the Shrine Handmaid's chair (Firelink +23 %, `cv1`). The gate asks for no line (no marked block touched); the witness was not rerun. Thomas's waiver, in full (D-0321, 18:38,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6WuZ4xvZLjpkTbRMT4Rtd9h`): « Et pas besoin de vérifier la chaise en jeu avant chaque fusion, on connaît
la cause désormais », then « Non c'est bon, pas besoin de la revoir à chaque fois ». Its stated reason is the known cause of I-0140's
strength regression; D-0328's cover is a new cause on the same lights (the sets' fills), so the waiver is applied here beyond that
reason, and **the validated chair look is unverified under the cover** (no capture; Firelink's own view +23 %, `cv1`): open for
Thomas, in STATE (the second integrity review's M1).
`build-6a9` (`d072751ce`'s native tree, 186 PASS, 0 FAIL) is the final tree's build; `139515ce5` changes only comments after it.

**Reviews at the merge** (`main...2dfc4a7af`, then `139515ce5`). The third step review (`67f567a95..8474412a6`, native): no High,
no Medium; its Lows were comments in `12_scene_collect.inc` (fixed, `139515ce5`). The final review on the final tree: H1 the Peak's
overshoot, open for Thomas (asked 20:47; merged as an open departure, STATE); H2 answered by d328e; M1 the rays' block without the
cover, left (above, M4); M2, M3, M5 fixed (the relief claim, the shadowed variant's attribution and the RT scope the pilot's,
ROADMAP); M4 the chair witness, as above; L1 to L4 and L7 to L9 answered; L5 and L6 in part, left. The integrity review (Thomas's
« Guarding the judge »): no weakened test, no scene keyed beyond D-0328's dome models, no work cut during a measure, every number
re-derived matched; H1 the allow-list entry unrecorded, M1 the chair, M2 the runs' build, L1 to L4: recorded above, no code change.
L3: `investigations/I-0066-independent-native-startup/Run-StartupTrace.ps1` accepts and cleans up `no-rt-cover-light`,
`rt-sun-disc-yaw-only` and `rt-cover-shadowed`.

## Tranche 6's rest (2026-12-01 21:45 to 12-02, a fresh thread, branch `claude/fervent-robinson-785fce` from `main` `efdbef1fa`)

**The sky's view dosing withdrawn** (21:46, the pilot's objection, the coordinator agreeing; `cmsg_01WS3kM3ZoUH1zM6HanT1et6NwwFDCN2z2EM8yWo2EQLrM`).
The option asked at 20:47 rested on « without the cover the Peak meets the original: the traced GI replaces the fills in an open place ».
The Peak's match without the cover is by construction: its 120 degrees were chosen at Y 100 with no cover (`i144-p115`, 05:15, the cover's tool
came at 10:00); 5j's open views need the cover to meet the original (5j's figures, without / dose 1 / original: `i144-cv1` Firelink 35.6 / 44.0 / 45.8,
the High Wall 57.9 / 67.4 / 65.7; the Cemetery's slope 64.2 (`i144-sz1-cemetery-nat`) / 86.3 (`i144-cv1c100`) / 82.5, its black grass back
without it). A dose falling where the sky is seen
would take the cover from those views. INTERPRETATION (the pilot's), not built.

**Thomas's « Y 100 by the angle » with the cover on** (`Run-I144Fog.ps1 -Part peakcover`, `i144-pc1`, `build-6a9` = `main`'s native code,
the ASUS, 21:53 to 22:11, 7 runs, 7 restorations, no fault; `tranche-6/runs-pc1.log`; every native run's `native_rt_cover_light` on, each turn's
applied row at the Peak's area checked; `tranche-6/contrast/pc1-peak.tsv`, client area, holds 1 to 3). YAVG (holds) / relative relief `rel8`:
the original 99.5 (99.2, 100.6, 98.7) / 0.196; the default (120 degrees) 114.7 / 0.182; 30 degrees 80.0 / 0.186; 45 107.5 / 0.192; 60 108.7 / 0.189;
75 107.2 / 0.187; 90 108.3 / 0.182. OBSERVED: no angle gives Y 100 under the cover; 30 degrees puts the bonfire's view back in the building's
shade (as C), 45 to 90 sit at 107 to 109, the step between 30 and 45 a shadow's edge; at 45 to 90 the stairs stay darker than the ground as in the
original, at 120 they are in full sun (`sheet-peak-pc1.png`, `crop-peak-pc1.png`). Recommended to Thomas (08:51, `cmsg_01WS3kM3ZoUH1zM6HanT1et6ASCBMQ77ZPmAriHdg8FFiS`):
45 degrees (the level +8 % instead of +15 %, the relief 0.192 against 0.196); his choice, the default unchanged meanwhile. 45 to 90 cannot be
told apart by these measures (75 is nearest on Y by 0.3; 45's own holds span 104.8 to 110.6 and 0.185 to 0.199): 45 is the smallest turn with
the best relief, not a measured nearest level (the integrity review's L1).

**The chair under the cover** (`I-0113 gap 2`'s witness, `scripts/Invoke-ValidatedWitness.ps1`, `i144-pc1-chair`, `build-6a9`, 22:12, restored,
no fault): `chair_yavg` 46.6, PASS (the mark 39.1, its band 30 to 50, the original's walk-6 43.2); lighter than the validated look by about 19 %,
nearer the original, not toward the white state (79 and over); `sheet-chair-pc1.png` (the original, the validated, the default) to Thomas.

**D-0329 (Thomas, 2026-12-02 08:59, `cmsg_01WS3kM3ZoUH1zM6HanT1et615av5WBSfXdtCefrb3mE22`: « Va pour 45° vas y si c'est le plus proche de
l'original »)**, after « Je suis ta recommandation » (08:53, `cmsg_01WS3kM3ZoUH1zM6HanT1et6A97w65S7NTacAdgXTo8JRm`), « Perso je préfère les escaliers
au soleil » (08:55, `cmsg_01WS3kM3ZoUH1zM6HanT1et6CmRBkRWZHto54tZrRdEQz8`) and the thread's answer that the
stairs stand in full sun only at 120 (a box of the stairs, two rectangles y 360-470 x 700-880 and y 340-460 x 1060-1250 of holds 1 to 3: the original 92.7, 120 degrees 125.1,
45 to 90 108 to 113, 30 89.9; `tranche-6/contrast/pc1-stairs.tsv`): the
Peak's row of `kNativeSunZones` turned 45 degrees (`01_state.inc`). The runner's `peakzone` check now asks 45 degrees within half a degree instead
of 120 (D-0268: the row's own value, nothing loosened).

**The chair's relief** (Thomas 08:54, `cmsg_01WS3kM3ZoUH1zM6HanT1et6UKRab6ZT2qM25P5j8o3fS8`: « la chaise de la servante a plus de relief dans l'original »; measured on the walk pictures `i113-chair2-original/walk-6`,
`i140-chair7-e3b/walk-5`, `i144-pc1-chair/walk-5`, luma; `tranche-6/contrast/chair-relief.tsv`): on the chair's 70x150 crop (483, 420) the fine
relief (RMS of luma minus its box mean of radius 2) the original 11.2, the validated look 4.6, the default under the cover 5.2 (radius 8: 14.5,
7.8, 8.5); on the 400x360 region (308, 230), after a radius-3 smoothing, the coarse relief is alike (radius 32: 11.2, 10.4, 11.2) and the
highlights (p95) 100.1, 79.4, 82.6; on the chair's crop itself the coarse relief is lower too (10.4, 6.2, 6.9; a radius-32 box on a 70-pixel
crop, a rough figure) and its p95 76.7, 55.9, 68.1 (the final review's M4). OBSERVED: the chair has less relief at every scale and fewer
highlights than the original, the region around it only at the fine scale; both present before the cover. Causes not
tested (INTERPRETATION: the native anti-aliasing's softness, the candles' highlights): an E gap (`I-0113 gap 2`), passed to the coordinator for E.

**The bridge mark, a first try that failed its placement** (`Run-I144Fog.ps1 -Part bridge`, `i144-br1`, `build-6a9`, 09:01 to 09:14, the ASUS;
`tranche-6/runs-br1.log`, `sheet-bridge-br1.png`): the original, RT and RT under `no-yebis-shafts` (each under `no-rt-sun-zones` and
`shaft-observe`), then PT, which the runner stopped (« the PT level without Ray Reconstruction's frames »: the arm lacked `dlss-dlaa`, the pilot's
slip); the default's arm not run; 4 runs, 4 restorations, no fault. Every run journals `witness_teleport` applied at (-94.96, 55.92, 221.38), but
the player dies there in every arm (« YOU DIED » from the ring's third step): the mark is not a standing point (withdrawn 2026-12-02: the teleport fails, « The bridge's views, a second placement »; LIVE-RUN-NOTES: teleport to an
MSB player start or a SpawnPoint region), so the views are not the ones Thomas saw and the cross-run on-minus-off is noise (cells ±15). OBSERVED
from the rows alone: the original's slot (`reference_shaft_keeper`) is enabled with the colour (0.17, 0.24, 0.34) as the native's
(`native_shaft_slot`, enabled, the same colour); the enabled slots' blue peaks alike, 0.90 in both (the integrity review's L3: an earlier
« the original's blue reaches 1 » read a disabled row). Left: a standing point near the bridge (an
MSB read), the PT arm with `dlss-dlaa`, the default's arm.

**D-0329's step review** (`efdbef1fa..6cc81a2b6`; no High). M1 the bridge's PT arm without `dlss-dlaa`, M2 its « ring » of 250 units (about
22 degrees a step, 1000 a quarter turn: 135 degrees in all), M3 the mark that killed the player kept: fixed in the runner (`ab8b16560`: the PT arm
with `dlss-dlaa`, six steps of 667, a 90 s pin (L3), and the part refuses to run until a standing point replaces the mark). M4 the default's 45 degrees
had no capture (the turn tool's path differs from the zones'): the `peakzone` witness on `build-6b1` (`i144-pz3`, 09:28 to 09:33, the ASUS, 2 runs, 2 restorations,
no fault; `tranche-6/runs-pz3.log`): both runs journal the zones' row applied at the Peak (`turn` 45, `zones` true, the runner's 45-degree
check met), the zone run Y 106.4 / `rel8` 0.194 (holds 107.5, 105.2, 106.5; `tranche-6/contrast/pz3-peak.tsv`) against `i144-pc1`'s cover45
107.5 / 0.192, its stairs box 104.9 (`pc1-stairs.tsv`): the zones' path gives the turn tool's level (the integrity review's M1). L1 the `peakcover` comment (fixed); its
`zone` arm has no applied-row check (left: `peakzone` checks it). L2 no per-run checks for the bridge part (left: the part refuses to run). L4 three
native comments carry figures computed at 120 degrees (`05_selected_scene.inc` 0.012 degree a metre, `10_options_and_passes.inc` 0.18 degree a 15 m
step, `01_state.inc` 26 degrees under yaw-only): left, dated here to 120 degrees (a comment-only change would cost another complete build).
`build-6b1` (`3511016ed`'s native tree, 186 PASS, 0 FAIL) is the final native tree's build.

**The final reviews** (`main...f92aefc6c`, the integrity review then the final review; no High in either). The integrity review: M1 the zones'
path at 45 degrees unmeasured, answered by `i144-pz3` above; M2 the stairs box without a file, L2 the chair's figures without one, answered
(`contrast/pc1-stairs.tsv`, `contrast/chair-relief.tsv`, the crops named); L1 45 not measurably nearest, said above; L3 the shafts' blue,
corrected above. The final review: M1 the disc and the lower dome never pictured at 45 degrees: `i144-pd1` (`Run-I144Fog.ps1 -Part d328`,
`raised-ring-turn` and `raised-down-turn`, `build-6b1`, 09:42 to 09:47, the ASUS, 2 runs, 2 restorations, no fault; `tranche-6/runs-pd1.log`,
`sheet-peak-pd1.png`): `pitch_deg` 22.5 to 22.6 journaled; OBSERVED on the ring's eight views, the disc drawn whole in the open sky above the
building on the third and sixth (the views repeat every third), no seam or tilted dome seen, the figure's side toward the camera lit in the
views facing away from the disc and in shade facing it (the disc on the light's side, by eye: its screen position against the light's
projection not measured); the lowered view shows the ground, no band under the horizon seen (as `i144-d328d`). M2 STATE stale: rewritten at
this merge's checkpoint. M3 closed by `81f165c68` (the reviewer's own check). M4 the chair's coarse relief: corrected above. M5 the bridge
part's arms behind an unconditional refusal: left, the plan for the next thread, which replaces the mark with an MSB standing point (a
parameter would be a runner change for one part that does not run). M6 D-0329's condition (« si c'est le plus proche de l'original »): the
measures tie 45 to 90 on the level and the stairs (75 or 90 nearer by 0.3 to 2.5), 45 leads on the relief within its holds' spread; the merge
keeps 45 (Thomas's words, the relief) and the tie goes to Thomas with the merged checkpoint (a one-row change if he prefers 75). L1 native
comments at 120 degrees: left as the step review's L4 (a comment change after the reviewed build would make the merged tree differ from
`build-6b1`). L2 `peakcover`'s `zone` arm now repeats cover45, L3 `peakzone` has no build guard (an older build fails with « no applied row »):
left, recorded here. L4 Thomas's message ids added; L5 the Cemetery's runs named; L6 closed.

**The merge** (2026-12-02): `main` `045c9b35d`; the launcher rebuilt there (186 PASS, 0 FAIL); the start check passed (09:59, restored);
the disk rotation (`Clear-DiskCache.ps1 -Apply`): 24 build folders older than 48 h and 1153 raw frames, 12.3 GB; 368 GB free on C:.

## The cover at the PT level (2026-12-02, a fresh thread, branch `claude/agitated-tu-f590f9` from `main` `4772ac75b`)

**The change** (`2a2c2e043`): D-0328's cover (the sets' fills and GB4's baked ambient at dose 1) was held back at the PT level by the pilot
(its step review's M3: never measured there); at the PT level the frame kept D-0262's darker picture (the Road's bonfire 29.6, `i144-cn1`, against
48.3 at the RT level and the original's 59.3). The PT exclusion is removed at its two places, the renderer's latch (`scene_pass_frame.cpp`,
`cover_now_`) and the collect's forward rows (`12_scene_collect.inc`), so both levels compose the cover alike; `no-rt-cover-light` still
removes it at both. The cover's state row reports the configured dose at both levels (its `pt` field the level asked, not the frame's). The
cutscenes' item (the pilot's reading, as at the RT level): in the raster's lighting and the forward rows a cut's own sets keeping their fills is now
the default's rule at both levels; in the rays' hits (`native_light_constants_[2]`, read by the GI, the reflections and the PT's paths) the map sets'
fills stay zeroed and a cut's own sets keep theirs, at both levels and under `no-rt-cover-light`: D-0279's and D-0282's exception still lives
there, the item open (the final review's M4).

**The PT pair** (`Run-I144Fog.ps1 -Part coverpt`, `i144-cp1`, `build-6c1` = `2a2c2e043`, 186 tests PASS, 0 FAIL; the ASUS, 10:20 to 10:42, 8 runs,
8 restorations, no fault; `tranche-6/runs-cp1.log`; every PT arm's `native_rt_level` pt, 2 bounces, Ray Reconstruction's frames, the PT frames
counted (`pt_frames`, the Road's 2192 equal to the cover's state row's frames), none of the cover's under `no-rt-cover-light`). Read with `Read-I144Contrast.py`, the client area, holds 1 to 3
(`tranche-6/contrast/cp1-<place>.tsv`; the RT cover is `i144-cv1`'s dose-1 arm, `build-5j6`'s TAA, another build and another anti-aliasing;
the originals `i144-f5b-*-orig`, `i144-sk1-highwall-orig`). YAVG / local contrast (radius 8) / `rel8`:

| Place | Original | RT, cover | PT, cover (new default) | PT, without |
|---|---|---|---|---|
| The Road | 59.3 / 14.7 / 0.248 | 48.2 / 12.1 / 0.251 | 51.5 / 13.8 / 0.269 | 29.5 / 10.3 / 0.348 |
| The Cathedral | 34.6 / 12.6 / 0.363 | 27.7 / 11.4 / 0.412 | 28.7 / 12.2 / 0.425 | 16.2 / 11.2 / 0.694 |
| The High Wall | 65.7 / 14.1 / 0.214 | 67.4 / 13.5 / 0.201 | 68.9 / 14.6 / 0.213 | 59.9 / 15.1 / 0.253 |
| Firelink | 45.7 / 12.0 / 0.263 | 43.9 / 11.1 / 0.253 | 46.3 / 11.8 / 0.254 | 38.3 / 11.1 / 0.291 |

OBSERVED: at the PT level the cover brings the level from about half the original's under the canopy to the RT level's (+1 to +3 above it), the
absolute local contrast rises at three places of four (the High Wall falls 15.1 to 14.6), and against this table's RT arm (another build, TAA against DLAA with Ray Reconstruction: not a like-for-like pair, the
step review's L2) the PT level's relief looked at least equal: the same-build pair below reverses its relative part. Sheet `tranche-6/sheet-coverpt-cp1.png` (hold 2; the original, the RT cover, the PT cover, the PT
without).

**Step review** (`4772ac75b..2a2c2e043`). H1: at the PT level the occlusion term idles (`RtAoFrame`, D-0308: no separate occlusion at PT), so the
cover's fills, which the sun pass weights by the mask's x, come back without the traced occlusion they get at the RT level. Left as a measured departure
(D-0321): the same-build pair below shows the PT level's relative relief 0.5 to 4 % under the RT level's at all four, as H1 predicts, its absolute
relief equal or higher; running the term at PT would also lay it on the PT's traced lights, which D-0308 keeps without it; put to Thomas. M1: the comments named this section before it
existed: it exists now. M2: `canopy`'s and `peakpt`'s PT arms took the cover on a build from `2a2c2e043` while their RT arms carried
`no-rt-cover-light`: the PT arms now carry it too. M3: STATE and the records rewritten at this checkpoint. L1 (no build guard for `coverpt`;
the cover's state row then refuses the first run), L2 (no RT arm on the same build), L3 (the state row's dose is the configured one, as its
comment says), L4 (the collect's `rt_gi` against the renderer's `rt_asked` after a GI failure, older than this change): left.

**The RT level on the same build** (the final review's M1: `Run-I144Fog.ps1 -Part coverpt`'s `rt` arm, `i144-cp2`, `build-6c1`, DLAA as the PT arms,
the ASUS, 11:01 to 11:12, 4 runs, 4 restorations, no fault; `tranche-6/runs-cp2.log`, `contrast/cp2-<place>.tsv`). YAVG / local8 / `rel8`, RT then PT,
both with the cover: the Road 48.0 / 13.1 / 0.274 and 51.5 / 13.8 / 0.269; the Cathedral 27.6 / 11.9 / 0.433 and 28.7 / 12.2 / 0.425; the High Wall
67.2 / 14.4 / 0.214 and 68.9 / 14.6 / 0.213; Firelink 44.3 / 11.7 / 0.264 and 46.3 / 11.8 / 0.254. OBSERVED (one run a place and level): the PT level
2 to 7 % brighter than the RT level, its absolute relief equal or higher, its relative relief 0.5 to 4 % lower. Against the original the PT cover is
above it at the High Wall (68.9 against 65.7, +5 %) and Firelink (46.3 against 45.7, +1 %), below it under the canopy (the Road, the Cathedral);
the RT cover is above it at the High Wall too (67.2). INTERPRETATION (the pilot's): the missing occlusion on the fills at PT (the step review's H1)
is consistent with the PT level's small lift and its slightly lower relative relief; its size on these views is a few per cent, not a flat picture.

**The reviews at the merge.** The final review (`main...1aefdc993`; no High). M1 H1 answered on a confounded pair: the same-build RT arm above; the
departure (the fills without the traced occlusion at PT, D-0308 keeping the term off the PT's traced lights) left and put to Thomas with the
sheet (`sheet-coverpt-cp2.png`: the original, the RT and PT covers of `build-6c1`, the PT without; `sheet-coverpt-cp1.png`'s RT column was `i144-cv1`'s). M2 the CONTRACT, ROADMAP and RESULT lines still RT-only: rewritten. M3 `canopy`'s `giskip` and `allskip` took the cover on a build from
this branch: they carry `no-rt-cover-light` now (their `i144-cn1` baseline). M4 the cutscenes' item: rewritten above (the hits keep the
exception; open). M5 the Shrine Handmaid's chair (I-0113 gap 2, VALIDATED) unmeasured at the PT level: Firelink's view +21 % at PT with the cover
against without it, the chair's band 30 to 50 measured at RT alone (46.6, `i144-pc1-chair`); not rerun under Thomas's waiver (D-0321's last clause,
« pas besoin de la revoir à chaque fois »), so **the chair's look at the PT level is unverified**: open for Thomas. M6 the PT change not yet shown to
Thomas: the sheet goes to him with this merge's checkpoint, his eye final (D-0268); STATE's Thomas row carries it. L1 the evidence of PT
composition: `pt_frames`, above. L2 the overshoots: stated above; STATE's « about 8 % above the original » at the Peak is the RT level's. L3 the
shadowed variant (`rt-cover-shadowed` with `rt-fill-traced`) now keeps GB4 at the PT level too, as its definition says; not run at PT. The integrity review (no High): M1 the relief claims on the confounded pair, L1 a range, L2 the sheet's RT column: corrected above; L3 `build-6c1`'s commit inferred from its time (written 10:13 after `2a2c2e043` at 10:05:59) and the native tree unchanged since (`git diff 2a2c2e043 -- native` empty), not logged. L4 two
stale native comments (`scene_pass_lighting.cpp`'s « the cover, a test tool », `cover_light.h`'s « a bounded run's test tool »): left (a comment
change after the reviewed build would make the merged tree differ from `build-6c1`). L5 no build guard for `coverpt`: left (as the step review's L1).

**The merge** (2026-12-02): `main` `50d387d89`; the launcher rebuilt there (186 PASS, 0 FAIL); the start check passed (11:28, restored); the disk rotation: 4 build folders older than 48 h and 441 raw frames, 3.0 GB; 377.9 GB free on C:.

## The cutscenes' fills (tranche 6's first item; 2026-12-02, a fresh thread, branch `claude/beautiful-liskov-189d9d` from `main` `1a911b1c6`)

**The change** (`d7f61a5fa`, the step review's answers after it): D-0279's fill clause and D-0282 (a cutscene's own light sets, by a cut file's key
or a map key the act overrides by one, keep their lights 1 to 3 on a traced frame, provisional until workstream 12) are consumed: a cut's own sets
are treated as every set. In the raster's lighting and the forward rows their fills take the cover's dose (D-0328: dose 1 by default, so the
pixels' blocks are byte for byte as before; halved under `rt-cover-light-50`, gone under `no-rt-cover-light`); in the rays' hits
(`native_light_constants_[2]`: the GI, the reflections, the PT's paths) they are zeroed as the map sets' fills are. The per-set machinery is
removed (`NativeGparamRecords::Authored`, the light blocks' `authored`, `NativeLightingInput::authored_sets`, `Banks::AuthoredLightKey`,
`CutsceneLightSet`, their two unit tests, the test flags `no-cutscene-fill-lights` and `no-override-fill-lights`, refused by
`Run-StartupTrace.ps1`'s pattern and kept in its stale-flag cleanup). D-0279's sun clause (`CutsceneShadowLightSet`) stays. IN-FORCE: D-0262's
and D-0279's lines rewritten, D-0282 moved to the consumed table, « consumed in code » at the term the decisions set (workstream 12's light sources, D-0328); the LOG's entry and
WORKFLOW's line 151 await Thomas's own words (D-0309; the final review's M2).

**Two test tools redefined (D-0268, stated):** `rt-fill-witness.flag` kept every set's fills through `Authored`; it is now a renderer bit
(`fill_witness`) with the same meaning (every set's fills kept on the traced frames, the hits included; the cover and `rt-fill-traced` still
refused with it). The live share bit 1 (`witness-variant.txt`) took the cutscene sets' fills out of the rays' hits (alone under the cover's default, D-0328; the pixels' too before it); natively it now
takes **every set's** fills out of the main view's pixels on that frame (`kShareRendererNoFill`: the cover's dose 0, the witness's kept fills
zeroed, `rt-fill-traced`'s pass not drawn), latched once at the collect for the forward rows and the lighting input alike. The Reference side's
bit 1 is unchanged. So a tranche-26-style share sheet of bit 1 on a build from this branch measures all the fills, not the cut's.

**The measure** (`evidence/I-0144/artifacts/tranche-6/cutfill/`, `run-cs.ps1`: I-0141 tranche 35's clear part: 32000010's ten clear holds p5 to p95,
the world frozen, the sky's clock at 600, the ASUS window 1920x1080, Eta's save restored by hash; luma YAVG of the whole frame under the title
bar as tranche 35's `gaps.py`; `cs1-main-variants.tsv`, `cs-pair.tsv`, `gaps-cs1-main.tsv`). On `main`'s code (`build-6c1`), share bit 1
under the cover's default took the cut's own fills out of the rays' hits alone (the pixels' copy is the block at dose 1, the forward rows as
read): exactly this change, at the same held moment of one run (`i144-cs1-main`, 11:41 to 11:47, no fault, restored). YAVG base → bit 1, the
return to the base within 0.1 at every hold:

| Hold (cut, frame) | 0 (0, 69.8) | 1 (0, 209.4) | 2 (0, 349) | 3 (1, 128.6) | 4 (2, 68.2) | 5 (3, 51.8) | 6 (4, 81.4) | 7 (4, 221) | 8 (5, 0.6) | 9 (5, 140.2) |
|---|---|---|---|---|---|---|---|---|---|---|
| `main`, base | 105.4 | 96.2 | 97.0 | 133.7 | 84.4 | 142.1 | 155.1 | 152.5 | 106.4 | 126.4 |
| `main`, without the cut's fills in the hits | 104.7 | 95.2 | 96.1 | 132.9 | 81.6 | 142.1 | 155.0 | 152.5 | 106.4 | 126.1 |
| This branch (`build-6d1`, `i144-cs2-change`), base | 104.5 | 96.0 | 99.2 | 132.6 | 81.6 | 140.8 | 166.2 | 164.1 | 134.9 | 126.4 |
| The original (tranche 35's three runs) | 108.2 | 94.6 | 94.8 | 121.8 | 62.1 | 155.4 | 149.3 | 167.6 | 152.6 | 149.5 |

OBSERVED: the cut's fills at the hits weigh 0.7 to 2.8 levels at cuts 0 to 2 (the most at cut 2, the King's metal: the native's excess over the
original 22.3 → 19.5, as tranche 35 read cut 2's specular ambient as partly the fills reflected) and nothing at cuts 3 to 5 (0.3 at most). The
branch's own run (`build-6d1`, the step's first build, 11:55 to 12:01, no fault, restored) meets `main`'s bit-1 column within 0.4
at holds 0, 3, 4 and 9; holds 1 and 2 differ by 0.8 and 3.1, holds 5 to 8 by up to 28.5 between the two runs: cuts 3 to 5 are the scene's
run-to-run spread (tranche 35's natives: sd 3.7 to 16.9 at holds 5 to 8, `gaps-256.tsv`, the mist's particles, INFERRED), not this change,
which the same-run column measures; hold 2's 3.1 (three times the change's 0.9 there) is not explained, so cut 0's effect is read from the
same-run column alone.
Its bit 1 (the new meaning) takes 12 to 23 levels at cuts 0 to 2 and 10 at hold 9: the fills' whole share of the pixels there. Sheets
`sheet-cs-hold4.png` and `sheet-cs-hold1.png` (the original, `main`, the branch), `crop-cs-hold4.png` (`main` and the branch at full size).
39000020 (its characters lit by lights 1 to 3 alone, I-0141): by default the pixels' light blocks are unchanged (dose 1) and the hits lose the
fills, which reach the pixels through the GI, the reflections and the probes (the final review's M1: measured below); under `no-rt-cover-light` its characters lose their direct light, that flag's definition (D-0262's frame).

**Observed beside it, not this change:** hold 9 (cut 5, frame 140.2, the natives' sd 0.5 in tranche 35) stands 23 levels **under** the original on both
builds (126.4 against 149.5) where tranche 35's natives stood 17 above (166.8): the native's light at that cut fell by about 40 levels since
tranche 35's builds (workstream 12's sun, cover and sky changes, not separated); passed to the coordinator for I-0141's carried points.

**Step review** (`1a911b1c6..d7f61a5fa`; no High). M1 share bit 1 left `rt-fill-traced`'s copy drawing every fill into the pixels: under bit 1
the copy is no longer made (`rt_fill_sets_` 0 that frame). M2 the cutscenes' picture changed without a capture before IN-FORCE called the clauses
consumed: the same-run measure above (32000010); 39000020 not run (above). L1 bit 1 read at the collect for the forward rows and at the encode for
the pixels: latched once at the collect (`NativeSelectedScene::fill_off`, `NativeLightingInput::fill_off`). L2 two comments with bit 1's old
meaning (`04_updates_and_test_tools.inc`, `Run-AlphaCast.ps1`): rewritten. L3 the two retired flags dropped from `Run-StartupTrace.ps1`'s
stale-flag cleanup: kept there. With these, `cover_light.h`'s head comment (« a bounded run's test tool », the merge before's L4) names the
cover's default. The Low edits to `Run-AlphaCast.ps1` and `Run-StartupTrace.ps1` were written while `i144-cs2-change` ran (both scripts
already loaded, comments and the cleanup list only).

**The second step review** (`d7f61a5fa..2c7cc3210`, code; no High, no Medium). L1 a bit-1 frame under `rt-fill-traced` counted neither drawn nor
missed in `native_rt_fill_traced_state`: left (two test tools together, never run). L2 under `rt-fill-witness` bit 1 also zeroes the fills the hits
read (the witness's block is the hits' block): the comments say so now. L3 `cover_light.h`'s head comment: « the caller's dose » (0 under
`no-rt-cover-light`, the shadowed variant and bit 1). L4 bit 1's figures above are `build-6d1`'s (bit 1 then read at the encode, `rt-fill-traced`'s
copy still made); the latch at the collect and the skipped copy (`build-6d3`) are not run, nor `rt-fill-traced` with bit 1 at all.

**Reviews at the merge.** *The final review* (`main...2c7cc3210`, xhigh; no High). M1 the departure unmeasured at the PT level and in 39000020,
and « its pixels unchanged » an inference: the sentence reworded above, and both measured on `main`'s `build-6c1` the same way as `i144-cs1-main`
(base, bit 1 = this change, back; `run-cs3.ps1`, 12:17 to 12:29, the ASUS, 2 runs, 2 restorations, no fault; `runs-cs3.log`, `variants.py`).
39000020 at RT (`i144-cs3-c39`, `native_rt_level` rt, the cutscene handed): the whole frame -0.0 to -0.4 at its ten holds
(`cs3-c39-variants.tsv`), the most-darkened 64-pixel cell -3.9 to -6.4 at nine holds (-0.4 at hold 1), the return within 1.0 (`cells.py`, `cs3-c39-cells.tsv`): the player's figure and
the throne's figure lose part of their bounce light (by eye on the difference). 32000010 at PT (`i144-cs3-pt`, `native_rt_level` pt, 2 bounces, DLAA): the whole frame -0.9 to
-3.1 at cuts 0 to 2 (hold 4, the King's metal, -3.1), 0.0 to -0.3 after (`cs3-pt-variants.tsv`), the most-darkened cell -18.5 at hold 4, the return
within 2.5 (`cs3-pt-cells.tsv`). Sheet `sheet-cs3.png` (each: base, the change, the difference x8). OBSERVED: a small darkening in the reflections and the bounce,
the change D-0262 and D-0328 define (the cover in the pixels, none in the rays' hits); put to Thomas's eye with the sheets. M2 the decisions
declared consumed without Thomas's word: IN-FORCE now says « consumed in code » at the term D-0279 and D-0282 set (workstream 12's light
sources, D-0328), the LOG's entry and WORKFLOW's line 151 awaiting his own words (D-0309), the sheets in STATE's list for him. L1 bit 128
a no-op by default now: said in `01_state.inc` and `Run-AlphaCast.ps1`. L2 `DirLights` still evaluates lights 1 to 3 at every hit, their rows
zero by default: left (they carry `rt-fill-witness`'s fills, a test tool D-0268 keeps; a shader change and its build for two zero terms; for
workstream 13d, where the cover's fills get their traced occlusion). L3 four figures corrected above (within 0.4, 12 to 23 levels, tranche
35's sd 3.7 to 16.9, 166.8 and about 40). L4 the old bit 1's meaning (the hits alone under the cover's default): corrected above and in
`01_state.inc`. L5 I-0141's RESULT notes the flag retired. The tree merged differs from `build-6d3` by comments only. *The integrity review*
(`main...05721a58c`; no High, no Medium; no check weakened, no scene keyed, no work cut during a measure, the figures reproduced). L1 hold 9's sd
0.5, not 2: corrected. L2 the cell figures without a script, « darkest » ambiguous: `cells.py` and its tables added, « most-darkened ». L3 hold 2's
3.1 between the builds unexplained: said above. L4 STATE named the merge before it (its hash at the checkpoint after it) and IN-FORCE runs ahead
of the LOG: stated there, Thomas's word asked with the sheets.

**The merge** (`670c556a9`): the launcher rebuilt in the main checkout (186 tests PASS, none FAIL; `tranche-6/launcher-670c556a9.log`), the start
check passed at 12:49 (`tranche-6/startcheck-670c556a9.log`, restored), the disk rotation 1.5 GB (377.5 GB free on C:).

**Left of the item:** the shadow floor of Archdragon Peak's cutscenes (0.137, `native_rt_shadow_colour`) and the witness of `64bc0759c`
(« Next » 3 of tranche 4) not read here; with the cut's fills now under the cover as every set's, the fills' unshadowed share in a cut is the
cover's, so Thomas's contact-shadow question (the cover's final form) covers the cutscenes too.

## The bridge's views, a second placement (2026-12-02, branch `claude/ws12-t6-bridge` from `main` `3b8bc9a24`)

m32's MSB (SoulsFormats, `C:/Users/User/.codex/I0066-msb/map_MapStudio_m32_00_00_00.msb.dcx`; a Sonnet worker's dump,
`tranche-6/msb-bridge/m32-standing.csv` and its `Dump-Stand.ps1`: player parts `c0000_*`, SpawnPoint regions and bonfires `o000100` only) has 5
player starts, 5 SpawnPoint regions and 4 bonfires (the dump's fifteenth row, `c0000_0004`, is an enemy part), none near the bridge mark
(-94.96, 55.92, 221.38): the nearest 95 to 97 m away, by the Dragon-Kin Mausoleum's bonfire `o000100_5000` (I-0139 `zones-bonfires.md`, Z52;
reached there by travel, `803,191;400,313`). `Run-I144Fog.ps1 -Part bridge` teleported the player from the Peak's first bonfire to that
bonfire's player start `c0000_0005` (-21.80, 60.97, 157.70) with a 90 s pin (`i144-br2`, `build-6d3`, 12:52 to 13:09, the ASUS, 5 runs, 5
restorations, no fault; `tranche-6/runs-br2.log`, `sheet-bridge-br2.png`). Every run journals `witness_teleport` applied from (-92.20, 20.46,
119.38) (0.44 m from `c0000_0002`: the MSB frame is the teleport frame here too), no release row. OBSERVED on `teleported.png`: the camera at the
target, the Mausoleum's vaulted gallery (by eye against I-0139 Z52's sweeps), the player not in the frame, the HP bar at zero in all five runs
(« YOU DIED » shown in three); the ring's views then load screens, the respawn and a second death under the pin.

The mark itself is Thomas's journaled position, on the bridge by his word (I-0138 `m32-session-20261125/m32_marks.txt`, 09:36, « on the bridge, rays », one read): the
teleports fail, not the points, and the earlier « the mark is not a standing point » (« The bridge mark, a first try ») is withdrawn. The
teleports recorded at m32 (the final review's table, from the journals): I-0139 `i139-t2h-b17-wyvern` two hops of 74.7 m (+8.5 m) and 67.5 m
(+8 m), released standing; `i139-t2e-b17-wyvern` from `c0000_0005` 61.9 m (-32 m), failed (released at its start point, `teleported.png` a load screen); `i144-br2` 89.8 m (+40.5 m) and `i144-br1` 108 m
(+35.5 m), failed. The distance does not separate them; the height change does in these five (INFERRED), with the recorded mechanism
(NPC-FAMILIES-NATIVE « Witness teleport »: the target's collision not enabled while the player is airborne). Two placements failed, so no third
point: the part refuses (no point kept in it), and the next try is a chain that stands first, short hops at small height changes along Thomas's
journaled path (`m32_marks.txt`, `test-20261125-092308-rows.jsonl`: 09:30 (-79.7, 26.4, 169.3), 09:44 (-85.1, 58.1, 198.7) and the rows between),
or the Mausoleum's travel then one hop of 97 m at -5 m, with `chr-positions` to journal the height under the pin. The shafts' question stays open.

**Reviews.** *The final review* (`main...54935d07b`; no High). M1 « the camera still in the bonfire's hall »: the camera is at the target's
gallery, corrected above. M2 the distance as the cause: the recorded teleports and the height hypothesis above. M3 the bonfire misnamed (the
Mausoleum's, not the Great Belfry's): corrected, its travel cited. M4 « the mark is not a standing point »: withdrawn above and in the runner.
L1 the banner on three runs, HP zero on five; L2 the dump's count and filter; L3 the refused part no longer holds a killing point; L4 the RCA's
object aligned (the teleport, STATE and the runner); L5 STATE's branch row at the merge: all corrected. *The integrity review* (`main...4325ee6eb`;
no High, no Medium; the refusal intact, the figures reproduced): L1 the first try's sentence withdrawn in place; L2 « standing » now Thomas's word
and one read; L3 t2e's failure cited; L4 STATE's « merged » written for the merge commit that follows.

## The bridge by a chain of short hops; 32000010's hold 9 (2026-12-02, a fresh thread, branch `claude/competent-sutherland-341bdd` from `main` `d03c868d9`)

**The chain** (`Run-I144Fog.ps1 -Part bridge`): eight hops along Thomas's own path of 2026-11-25 (`test-20261125-092308-rows.jsonl`, his
`witness_player_position` rows at calls 22500, 31800, 33000, 40500, 41100, 41400, 41700 and 42600, the last the mark), 20.8 to 51.5 m horizontally and +1.2 to
+8.1 m each (the first from the Peak's first bonfire), 5 s pins (`-Teleport2`, `-KeySteps T1..T8`), `chr-positions` journaling the player, then six camera
steps (Run-AlphaCast's new `m<dx>` step: a mouse look, a shot 2 s after). The trial `i144-br3` (default arm, `build-6d3` = `main`'s native tree,
13:39 to 13:43, the ASUS, restored, no fault): every hop applied and released at its point (0.002 to 0.007 m), the player at the mark at every
position row to the end, HP full (`step-8.png`, `hold-3.png`). Its ring (six steps of 667) turned about 167 degrees a step (the recorded 0.2526
degree a unit, « Tranche 5e »): two clusters of views (the step review's H1); its orig arm ran (13:49 to 13:53) before the series was stopped after the RT
arm's START line, before its launch (no run folder; the save's SHA-256 read by hand after, AA199F1E..., the orig run's `restoration.json`). `i144-br4` (`build-6d3`, 13:53 to 14:14, the ASUS, 5 runs, 5 restorations, no fault;
`tranche-6/runs-br4.log`): the five arms (the default, the original, RT and RT without the screen shafts under the authored sun
(`no-rt-sun-zones`), PT with `dlss-dlaa`), the runner of the series (`36a8575e3`) checked eight hops applied and released at their points and the player at the mark at the end; the
position rows after the first release (8 to 18 a run, each within 0.007 m of the last point released) and each hop's `from` at the point released
before it (0.000 m) were read from the five journals after the series (`tranche-6/br4-chain-check.ps1`, `br4-chain-check.txt`); the runner checks both since. OBSERVED: the chain stands in
every arm, the original's included. So the earlier failures (`i144-br1` one hop of 108 m at +35.5 m with a 60 s pin, `i144-br2` 90 m at +40.5 m,
90 s, both by `-Teleport` with the camera ring run inside the pin) were not the points: the hop's length, its rise, the pin's length or the
placement mode, not separated (all changed here; the rise INFERRED the leading cause as before).

**The views** (`sheet-bridge-br4.png`, five arms by seven views; `crop-bridge-br4.png`, step 13's five arms at full size, the region x 720-1680, y 32-572
with the disc, labelled, top to bottom the original, the default, RT, RT without the screen shafts, PT (`tranche-6/Make-I144BridgeCrop.py`); `contrast/br4-views.tsv`,
`tranche-6/Read-I144Bridge.py`, a Sonnet worker's figures checked against the sheet): the ring makes a full turn now, the same views in every arm
(the default's at step 8 and 14 framed a little apart). Step 13 faces the sun (its disc drawn top right in the original, RT, RT without the
shafts and PT; the default's turned sun (D-0329) not in that view). YAVG (steps 8 to 14): the original 110.7, 170.5, 167.7, 149.2, 126.5, 119.8,
108.9; RT 118.0, 174.7, 172.7, 155.4, 134.7, 129.3, 116.9; RT without the screen shafts 115.0, 174.8, 172.7, 154.0, 130.0, 121.1, 115.5; PT 118.7,
177.8, 174.9, 158.7, 136.6, 127.5, 119.9; the default 132.6, 178.1, 166.0, 147.3, 130.8, 130.5, 130.3. The screen shafts' share (RT minus RT
without them, signed / absolute): step 13 +8.1 / 10.4, step 12 +4.7 / 6.8, the views away from the sun within 3.0 signed (step 8's +3.0, the shot 7 s after
the last hop); the absolute differences there (2.7 to 9.3) are mostly the camera's placement between runs: only step 13's +8.1 stands clearly
above that spread, step 12's +4.7 barely. The default (D-0329's turned sun)
stands above the original by 21.9 at step 8, 21.4 at step 14 and 10.7 at step 13 (RT under the authored sun +7.3 and +9.5) and draws neither the sun nor
the moon in its seven views (D-0325 to D-0327). The shafts' rows: the original's slot enabled (`reference_shaft_keeper`, 178 rows, the last colour (0.452, 0.627,
0.877), luminance 3), RT's (`native_shaft_slot`, 81 rows, (0.45, 0.63, 0.88), luminance 3) and PT's alike; under `no-yebis-shafts` no slot row
and the state row's `test_off`; the default's last enabled slot (0.03, 0.042, 0.058), its turned sun's. No traced beam seen at the sheet's scale
in any arm (by eye; not measured). Measured on step 13 (the integrity review): round the disc (radius 40 to 60) the original 162.4, RT 169.1, RT without the screen shafts
154.7, PT 171.5, the falloff to radius 120 alike (about 48); under the sun (y 300-560, x 1200-1680) the original 87.7 (sd 9.9), RT 96.6
(14.9), PT 94.8 (15.4): the original darker and flatter there, the halo's shape the same.
INTERPRETATION (the pilot's): the rays Thomas saw on the bridge are the screen shafts toward the authored sun, which the native draws as the
original does under `no-rt-sun-zones`; as played they aim at the turned sun; the bridge's open question for Thomas is his eye on `crop-bridge-br4.png`.

**32000010's hold 9** (I-0141's carried point; « The cutscenes' fills »: 126.4 on `main`'s builds against the original's 149.5, tranche 35's natives
166.8). `Run-I144Hold9.ps1` (run-cs.ps1's clear part, one run an arm, each arm one of workstream 12's defaults taken back, its startup row
checked), `i144-h9`, `build-6d3`, 14:14 to 14:33, the ASUS, 4 runs, 4 restorations, no fault; `tranche-6/hold9/runs-h9.log`, `h9-holds.tsv`
(`tranche-6/Read-I144Hold9.py`). Hold 9: the base 125.8, without the traced fog 126.9, without the cover 113.5, without every local light
casting 128.0. OBSERVED: none of these three defaults brings hold 9 back toward 166.8; the cover lifts it by 12. Holds 6 and 7 spread 24.7 and 27.3
across these arms (tranche 35's sd 3.7 to 16.9 at holds 5 to 8), so only hold 9 (sd 0.5 in tranche 35) is read. Left: the sky at x1
and the sun's baked mask (D-0316), the sun at the authored direction (D-0324), the rays' other changes since tranche 35's builds; their flags
(`rt-sky-diffuse-x2`, `rt-sun-shaft`, `rt-sun-masked`) to try in the same runner.

**Step reviews.** The first (`d03c868d9..da720e3ad`): H1 the ring of 667 (fixed: 238, sent as 240 by Pilot-Game's steps of 20, about 61 degrees);
M1 nothing checked the chain (fixed: the per-run checks above); M2 the shafts' setting and state checks not on the bridge (fixed); M3 Hold9 without
the clean summary and the flags' rows (fixed); L1 KeySteps passed without Teleport2, L2 the dry run's hops and steps, L3 Hold9's folders checked
before the first launch, L4 a comma-separated `-Arms`: fixed; L5 the film-length estimate of `-KeyStepsAfterCasts` counts an `m` step as a key's
(left, a film pad covers it); L6 five hop points are samples of Thomas walking, not stops (left: every hop released and stood in seven runs). The
second (`da720e3ad..36a8575e3`): M1 the release row is written at the pinned point whatever follows, so it proves no standing (fixed: the
position rows after the first release); M2 Hold9 did not check the game's own close (fixed), L1 its witness files and ten holds (fixed), L2 the
240 units (fixed), L4 positions in the invariant culture (fixed), L5 the arms trimmed (fixed); L3 the stale « about 4,000 a turn » and « 1000 a
quarter turn » in Run-AlphaCast's and this runner's comments: `i144-br4`'s ring is a measured turn (six looks of 240 brought step 14 back to
step 8's view, 1440 units, 0.2526 degree a unit as 5e); the older parts' comments left as their runs used them, the scale named here.

**Reviews at the merge.** *The final review* (`main...61ccc7720`; no High). M1 the per-row check attributed to the series' runner: corrected
above, the journals' reading stored; M2 STATE's « not moved by the cover »: corrected (the cover lifts hold 9 by 12); M3 the crop without the sun
or labels: remade with the disc and the arms named; L1 the gaps between hops: each hop's `from` checked against the point released before it;
L2 Hold9's flag named in its row: checked; L3 `$add`'s `-Teleport` path without caller: its comment corrected, kept; L4 the scale: above and
5e's name in the runner; L5 the hops' figures and seven runs, L6 hold 8's cross-build example, L7 the absolute shaft shares, L8 the causes
not separated, L9 the default's departure at the bridge: corrected above; L10 Read-I144Bridge's ffmpeg window: hidden (D-0199). *The step review of these fixes* (`61ccc7720..c40643684`): no High, no Medium; L1 the
default's tile has no disc (its sun turned): said in the crop's script and label; L2 Hold9's header names the flag check; L3 the same row read
twice: left (cheap). *The integrity review* (`main...c40643684`; no High): M1 the signed spread away from the sun 3.0, not 1.4, M2 the « veil »
seen by eye: both corrected above with its measure; L1 step 14's 21.4, L2 holds 5 to 8, L4 the stop's place and the hash check: corrected;
L3 Read-I144Bridge also wrote `crop-bridge-br4.png`: its crop renamed `crop-bridge-br4-maxdiff.png`. *The merge*: `596985d99` (no native or script
change since `670c556a9`: its launcher build and start check stand); the disk rotation (D-0260): 4 build folders older than 48 h and 244 runs'
raw frames older than 7 days, 2.8 GB, 378 GB free on C:.

## 32000010's hold 9, the second series: the sun's casters (2026-12-02, a fresh thread, branch `claude/gallant-edison-88a89d` from `main` `66088ddf1`)

**The runs** (`Run-I144Hold9.ps1`, its second series' arms added in `18efdb117`, each checked by its own startup row: `native_rt_sky_diffuse`'s
scale 2, `native_rt_sun_shaft`'s on, `native_sun_casters`' masked, `native_rt_sun_zones`' why `no-rt-sun-zones`; in the other arms the check as
run only refused the arm's value (in `i144-h9b-sunshaft` the zones' row read `on` false, `why` `rt-sun-shaft`, and passed: the final review's L3;
the runner now asks each row's default in every arm); `i144-h9b`, `build-6d3` = `main`'s native tree, the ASUS, 15:10 to 15:34, 5 runs, 5 clean
summary rows, 5 restorations, no fault; `tranche-6/hold9/runs-h9b.log`, `h9b-holds.tsv`, `Read-I144Hold9.py`). YAVG under the title bar; the
original's column is the mean of tranche 35's `i141-t35sky-orig1` to `-3`, the same reading (its natives `i141-t35sky-nat1` to `-3` read the same
way: hold 3 137.9, hold 4 70.1, hold 9 166.6; I-0141's five-run figure at hold 9 166.8):

| Hold (cut, frame) | Base | Sky x2 | Sun at D-0316's place (`rt-sun-shaft`) | The original's sun casters (`rt-sun-masked`) | The zones' turn back (`no-rt-sun-zones`) | Original (tranche 35) |
|---|---|---|---|---|---|---|
| 4 (2, 68.2) | 81.7 | 82.5 | 81.6 | 67.3 | 81.6 | 62.1 |
| 8 (5, 0.6) | 141.3 | 145.2 | 149.5 | 126.9 | 154.4 | 152.6 |
| 9 (5, 140.2) | 127.7 | 130.4 | 127.4 | **166.5** | 125.9 | 149.5 |

The other holds as `h9b-holds.tsv`; holds 5 to 8 spread 18 to 33 across the arms and are not read (tranche 35's run-to-run sd 3.7 to 16.9);
hold 9 (sd 0.5 in tranche 35) is read, holds 3 and 4 beside it (sd 0.2 and 0.1 there; two runs met within 0.4 at hold 4, « The cutscenes'
fills »). This base meets `i144-h9`'s within 1.9 at hold 9 (127.7 against 125.8).

OBSERVED: `rt-sun-masked` (the original's sun casters and the baked mask GB1.z on the traced sun, both: `12_scene_collect.inc`'s `sun_added`,
`01_state.inc`'s `NativeSunAllCasters`) brings hold 9 to tranche 35's natives' level (166.5 against 166.6), hold 3 too (138.6 against 137.9; the
base 132.5), and takes 14.4 off hold 4 (67.3: the original 62.1, tranche 35's natives 70.1). The sky x2 puts hold 9 at 130.4, 2.7 above the
highest of the four runs that were the base on today's tree (125.8 to 127.7; one run, not separated from that spread). Two arms did not act
at the holds: the zones' turn (`native_rt_sun_turn_applied`'s `reason` `cutscene`, `count` 0) and the sun at D-0316's place
(`native_rt_sun_shaft_state`'s `taken` false, `reason` `cutscene`, `records_moved_total` 0 in its rows through the holds, written every 600
calls; the step review's H1): neither applies while a cutscene runs, so both arms were the base again (127.4, 125.9) and test nothing; the
runner now refuses them. Sheets `tranche-6/hold9/sheet-h9b-hold9.png` (and `-hold4`, `-hold8`; `tranche-6/Make-I144Hold9Sheet.py`): the
original, tranche 35's native, the default, `rt-sun-masked`. On hold 9 (by eye): under the default the whole temple behind the Nameless King
is in shade, his figure lit; in the original, tranche 35's native and `rt-sun-masked` the temple stands in full sun.

INTERPRETATION (the pilot's): hold 9's fall since tranche 35 comes mostly from D-0316's default; the fog, the cover, the local casters
(`i144-h9`) and the sky (`i144-h9b`) do not bring it back. Not separated: D-0316's two parts (the added casters, the mask GB1.z, which can
only darken, so the lift at hold 9 is read as the casters', INFERRED; at hold 4 the arm darkens); the cover (D-0328, +12 at hold 9, absent at
tranche 35, when the cut's own fills were kept instead) and the rest since tranche 35; `rt-sun-masked` with `no-rt-cover-light` not run.

INTERPRETATION (the pilot's, not tested), the casters' part: an instance D-0316 adds to the sun's casters (an instance the view's or the local lights' rays
meet whose slices cast, `12_scene_collect.inc`, `sun_added`) stands between the cut's sun and the temple and not between it and the
King: a large piece beyond him (a distant map piece, the cut's cloud or mist cards, the dragon) or a piece the cut does not draw. Which one is
not read: `native_sun_all_casters` is written at the first walks only (its 101 added instances are the bonfire's, not the cut's), and
`rt-sun-caster-witness` codes a caster's distance up to 2 m and its alpha class, not its identity. A real piece casting the cut's sun is
« true » lighting (D-0249); a piece the cut does not draw, or a dome or card, casting it is an anomaly (D-0249's « light where none belongs »'s
mirror). Next: the caster's identity on hold 9 (a test tool naming the model of the instance the pixel's sun ray commits, or the caster
witness's alpha class and distance on the temple's pixels), then the rule; D-0316 itself is Thomas's.

**Step review** (`66088ddf1..68f8f3ddd`). H1 the sun's place untested at the holds, presented as excluded: corrected above, the arm and the
zones' arm refused by the runner. M1 the causal sentence filed as observed, hold 4 and the cover's share: moved to INTERPRETATION with tranche
35's natives and the untested combination named. M2 the zones' row not proved in the other arms: every arm now asks `on` true. L1 the sky's row
now absent outside skyx2; L2 the runner's header rewritten; L3 the 2.7 within the base runs' spread: said; L4 the original's column named.
The runner's new checks, read by hand against the startup rows of `i144-h9b`'s base, skyx2 and sunmasked journals (all pass) and sunshaft's (the zones' check fails, as wanted); no file holds that reading, it rests on those rows.
The second step review (`68f8f3ddd..d80a9282d`; no High, no Medium): L1 the header's « at all ten holds » (one change row at the cutscene's start,
none through the holds; the shaft state every 600 calls), L2 « on in the base » (on in every arm but its own), L3 the casters' field's type,
L4 the refused arms' dead flags and `$first`'s single row: all corrected in the runner and above.

**Reviews at the merge.** *The final review* (`main...5770de791`; no High). M1 STATE stated the causal reading as fact: its three sentences
now say `rt-sun-masked` takes back both D-0316's casters and its mask, the casters the likely cause (INFERRED), the commit titles as they
stand; M2 the Next action row over its size: shortened. L1 the sky's 2.7 « within » the spread: it lies above it, said; L2 tranche 35's natives
at hold 9 read 166.6 the same way (166.8 I-0141's five runs): both named; L3 the check as run let the sunshaft arm's zones row pass: said; L4 hold 3
closed by the same arm: said; L5 the sky's run named; L6 the sheet's labels name the mask too (sheets remade); L7 ROADMAP's « 32000010 brighter »:
rewritten. L8 the sky check's repeated line and the cover's dose unchecked: left (the launcher clears a stale dose flag). The fixes changed the
sheet script's labels and records only. *The integrity review* (`main...7cfae731b`; no High, no Medium; the judge's changes stated and stronger
than the checks as run, no scene special case, no work cut, every figure reproduced): L1 ROADMAP's line stated the cut 5 cause and cut 0 as
fact: rewritten (cuts 1 and 2 brighter, cut 5's frame 140.2 darker, the cause INFERRED); L2 the hand check of the runner's rows without a
file: said above. The merge carries no native or script change a build or the launcher uses: `670c556a9`'s launcher build and start check stand.

## 32000010's hold 9, the third series: the caster's identity (2026-12-02, a fresh thread, branch `claude/festive-pare-d361f4` from `main` `bc6f791ac`)

**The tools** (test tools, bounded runs only; `01_state.inc`'s `NativeSunAddedNames`, `NativeSunAddedSkip`, `12_scene_collect.inc`'s `mask_of`):
`rt-sun-added-names.flag` writes one `native_sun_added_model` row per model and cut that D-0316's rule adds to the sun's casters (the cut from
`cutscene_clock_tag`, -1 outside the cutscene's clock; its region box, the camera, `box_ok`; the first 1024 pairs); `rt-sun-added-skip.flag` with
`rt-sun-added-skip.txt` (model-name prefixes) keeps the named models out of the rule, a `native_sun_added_skipped` row once a model where the rule
would have added it. `Run-I144Hold9.ps1`'s arms `names` and `skip` (`-Skip`); the reader `tranche-6/Read-I144SunAdded.py`. Build `build-6e2`
(`5b28c8b90`'s native tree, 186 PASS, 0 FAIL).

**Step reviews.** The first (`372125e27..8799e7777`; no High): M1 the new statics not in `thread-affinity-allow.json`, M2 the box unguarded (JSON,
buffer), M3 the names rows not tied to the cutscene, M4 a stale skip file read by any later run; L1 the skip arm asking a model row, L2 a long
line's tail accepted, L3 the skipped row without the rule's outcome, L4 the file written outside its `try`: all fixed (`3a84a8808`; the skip file
now needs its flag). The second (`8799e7777..3a84a8808`; no High): M1 `box_ok` also false when the camera is replaced (comment and reader now
say so: such a row is not read; the code kept, a comment change after `build-6e2`), L1 the reader ignored `box_ok` (fixed), L4 the cut's label
stale up to about 1 s after the clock stops (said in the comments), L5 apostrophes (fixed); left: L2 a NUL byte in a hand-written skip file drops
the next line (fails safe, the runner writes ASCII), L3 the name read every walk under the skip tool (a bounded run's cost).

**The names run** (`i144-h9c-names`, `build-6e2`, the ASUS, 16:30 to 16:35, clean, restored, no fault; `tranche-6/hold9/runs-h9c.log`,
`h9c-sun-added.tsv`, `h9c-names-names.tsv`): the 1024 pairs were reached in cut 2 (557 rows before the cutscene, 226 at cut 0, 226 at cut 1, 15 at
cut 2): **cut 5 is not covered**, a limit of the tool as built: one cap for the whole process, and each cut logs again every model it adds (about
226 a cut), so cuts 0 to 4 alone would pass 1024 before cut 5 even with no row before the cutscene (the final review's M1; the runner's check
passed on the rows before the cutscene). OBSERVED among the models added at cuts 0 and 1 (`kind` 0, category 1, the view's alone, except `o324700`
and `o324011`, category 3, suppressed): m32's map pieces near the arena and far pieces, among them `m32_00_00_00_600000` (its box 5284 by 5289 m in
the cut -1 row, 2674 by 756 by 2676 m at cuts 0 and 1: a row carries the box of the first instance met, so one model's box differs from row to row),
`650500`, `650600`, `650700` (240 to 950 m), `910000` to `910006` (50 to 270 m high), `o329900` (about 185 m, at z 578), and two far below
(`960000`, `o009990`, y about -6000). The cut-5 names come from the `low` skip run's journal instead (1018 rows, under the cap; `h9c-low-sun-added.tsv`):
225 models added at cut 5, `m32_00_00_00_005xxx` 59, `006xxx` 63, `008xxx` 58, `020xxx` 2, `6xxxxx` 4, `9xxxxx` 9, `o` 27, `c` 3 (kind 2,
category 0x11); the `000` to `004` family, skipped in that run, is not named at cut 5. Left for a later use of the tool: key the rows by name, give
each cut its own cap, the runner asking a row at the last held cut (rows are keyed by the model's pointer: a name may repeat, and a row near a cut
change may carry the neighbouring cut, the walk lagging the newest frame; the final review's L5).

**The skip runs** (`i144-h9c-dist-skip`, `-nine-skip`, `-all-skip`, `build-6e2`, the ASUS, 16:42 to 16:56, 3 runs, clean, restored, no fault;
`runs-h9c.log`; hold 9 by `Read-I144Hold9.py`, `h9c-skip-<arm>.tsv`; one run an arm, hold 9's run-to-run spread about ±1, the default's earlier runs
125.8 to 127.7): hold 9 the names run (the default) 125.9; the distant pieces out (`m32_00_00_00_6`: `600000`, `650500`, `650600`, `650700`
skipped) 126.9; the 9xxxxx pieces, `o3299`, `o00999` out (11 models skipped) 128.5; **every added caster out (`m`, `o`, `c`) 171.4** (`rt-sun-masked`
166.5, tranche 35's natives 166.6, the original 149.5; the all run's journal holds only 7 added rows, the player's `FG_`/`FC_` parts at cut -1,
before the cutscene was handed: nothing added during it). OBSERVED: the casters D-0316's rule adds take hold 9 down by about 45; with them out and
the baked mask still off on the traced sun, hold 9 stands about 5 above `rt-sun-masked` (the mask GB1.z's part does not darken it). The distant and
the 9xxxxx pieces are within the spread or just above it. The bisection (`i144-h9c-low-skip`, `-high-skip`, `-objs-skip`, the same way, 17:02 to
17:16, 3 runs, clean, restored, no fault): hold 9 with `m32_00_00_00_000` to `004` out 129.7, with `005` to `008` out 141.2, with every `o` and `c`
model out 127.9. **The arena's map pieces alone** (`i144-h9c-maps-skip`, prefix `m32_00_00_00_0`: every `0xxxxx` piece, `000` to `008` and `020`;
the same way, 17:26 to 17:31, clean, restored, no fault; `h9c-skip-maps.tsv`): **hold 9 170.8**, every added caster out's value within the spread.
OBSERVED (measured): D-0316's added casters that shade the temple at hold 9 are m32's own `0xxxxx` map pieces; the `o` and `c` models, the distant
`6xxxxx` and the `9xxxxx` pieces are not needed for it. INFERRED: no family of them alone brings hold 9 back (`005` to `008` weigh most, +15.3),
because shadows overlap (a pixel shaded by two pieces stays shaded when one is taken out); `000` to `008` without `020` was not run alone.
INTERPRETATION (the pilot's): the
temple's shade at cut 5 is cast by the arena's own real map pieces, drawn in the cut, which the engine's category byte keeps out of the original's
sun casters (its lit temple the baked mask's and the cascades' choice, not the geometry's); under the cut's own sun direction (D-0279's sun clause)
that shade is the true answer (D-0249), not a piece « where none belongs ». No default changed; the choice (keep D-0316 at cut 5, or the original's
casters in cutscenes) is Thomas's, on `hold9/sheet-h9b-hold9.png` (the default against `rt-sun-masked`).

**The reviews before the merge.** The integrity review (no High): M the arena's pieces « together » an inference, no run taking them out alone:
answered by the `maps` run above; L the category claim (fixed above), L name the `Run-StartupTrace.ps1` change (it accepts `rt-sun-added-names` and
`rt-sun-added-skip` in its flag pattern and removes both flags as stale before a run), L the all run's journal check (cited above), L the spread
and one run an arm (stated above), L « the rest only together » under INFERRED (done). The final review (no High): M1 cut 5 not reachable by the
names tool (the cause corrected and the cut-5 names read from the `low` run above; the tool's fix left for a later use, it changes no default),
M2 an inference recorded as measured (the `maps` run measures it; STATE and ROADMAP say « m32's own `0xxxxx` map pieces »), L1 the category, L2
the box's cut, L3 the spread, L4 the folders' names (all fixed above), L5 rows keyed by pointer (stated above; the comments' « once a model »
means once a model pointer), L6 `rt-sun-added-skip.txt` not in `Run-StartupTrace.ps1`'s stale list and no row echoing the accepted prefixes
(left: the file is inert without its flag, which `Run-StartupTrace.ps1` removes as stale and only `Run-I144Hold9.ps1` writes with the file, inside
its `try`, refusing a file already there; the `maps` run's 64 skipped rows show its one prefix met), L7 the documents (STATE's row cleaned;
ROADMAP's size warning predates the branch and is answered at the checkpoint).

**The merge** (`0d1a56c56`, 2026-12-02 17:36 Paris): the launcher's module rebuilt from it (187 PASS, none FAIL), the start check
`start-0d1a56c56` passed (17:47 to 17:48, restored); the disk rotation deleted 4 build folders (1.3 GB; 377.8 GB free).

## Tranche 6's rest: `FogPass`, fog_apply's GPU test (2026-12-02, branch `claude/ws12-fogpass-test` from `main` `ba0fd68e4`)

Tranche 5's group A step review (M1) found no test exercising fog_apply. `rt_scene_test.cpp`'s `FogApplyPass` (run in `Hardware`, on the hardware
device) records fog_apply through `RtReflections::EncodeFogApply` (kind 13, blended ONE and SRC_ALPHA onto a lit R16G16B16A16_FLOAT target) over
synthetic inputs: a 4 x 4 view pitched 35 degrees down with a jitter (0.25, -0.25), 15 surfaces from 0.6 to 1500 m (the 0.6 m one with a height amount, so the slice's low clamp shows) and one pixel at depth 1 (far plane 2000 m), GB3.w
bytes 0 to 3 set by column and row for four sets (fogs at 96 bytes, Col0 at 288 bytes a set; set 3's two colours past the albedo bound, its height amount above 0.05 at three pixels), the sky's
buffer, two 2 x 2 x 64 means volumes linear in the column and the slice (both ends of FogClamp reached on each axis). Each pixel is compared with
the test's mirror of FogPixel, FogEval (view 0: no matter, near medium, uniform law or sky ray) and the blend, in the identity mode and in the
means mode, within 2e-4 + 1.5e-3 x the value (the half output, the filter's weights). Not exercised: fog_light, fog_sky and fog_solve (EncodeFog
needs a top level), the sky's ray, the views, SetRow's fallback, production's formats for the means and the depth (R32 here), the renderer's
assembly of the fog's constants (filled by hand), rounding against truncation in the set's byte.

**Step review** (`ba0fd68e4..8f924cd50`; no High): M1 the tolerance (2e-3 + 4e-3 x) too wide to catch a half-slice offset, a 3D distance or the far
plane's scale (the reviewer's mutation model); M2 FogClamp claimed but never reached; L1 the column mapping not exercised; L2 the set tied to x alone;
L3 the bound on HeightFogCol not exercised; L4 the density's factor 0 (production writes 1), SetRow's fallback not named; L5 fog_sky not named.
All fixed in `2d383468f`. The second (`8f924cd50..2d383468f`): H1 the bound on HeightFogCol still unseen (set 3's height amount 0 under a view
looking down), M1 the failure's printf swallowed by a comment on its line, M2 the lower y clamp only touched, L1 the far pixel's height amount capped
(the comment said not), L2 the tolerance's budget misstated, L3 gaps not named: all fixed in `4999a1f02` (sets 0 and 3's height slope -0.05, the count
of set 3's pixels tied to h > 0.05, jitter y -0.25, the worst share of the tolerance printed). Builds: `build-6f1` FAILED (the test's own debug-layer warning,
a buffer created in COPY_DEST); `build-6f2` (`8f924cd50`), `build-6f3` (`2d383468f`) and `build-6f4` (`4999a1f02`), cache `cache-6d`, 186 PASS, none
FAIL each; `build-6f4`'s run: `fog apply: 2 x 16 pixels within the mirror, worst relative error 0.00105, worst share of the tolerance 0.55`. The third
(`2d383468f..4999a1f02`; no High): M1 the budget's « 0.47 at worst » stale (its model now 0.54), L1 « the output's alpha » (the target's alpha
channel is what is not compared), L2 set 0's h not above 0 at 0.6 m: comments fixed in `9509d0e77`; its mutation model (a paper model, no mutated build run) catches the
changes the header names (the HeightFogCol bound 72 and 90 times the tolerance, FogClamp's y 3.4, the jitter in the column 1.9 to 2.2).

**The reviews before the merge.** The final review: H1 the slice's low clamp claimed but not observable (the 0.6 m pixel's amounts both 0),
M1 the low y clamp caught at 1.2 times the tolerance only, M2 the tolerance's model below its own run's share; L1 « `FogPass`, not built » left in
« Next » 12, L2 gaps not named (production's R16 means and D32S8 depth, the renderer's assembly of the constants, the set's byte). Fixed in
`1bed7a5b2`: the 0.6 m pixel on set 1 (h about 0.02), the means' y slope 0.1, the tolerance's model called a paper model below the measured share,
the gaps named, the line in « Next » 12; `build-6f5` (`1bed7a5b2`, cache `cache-6d`): 186 PASS, none FAIL, `fog apply: 2 x 16 pixels within the
mirror, worst relative error 0.00095, worst share of the tolerance 0.58`. The integrity review (no High, no Medium): L1 `build-6f1`'s failure written
as a pass, L2 the mutation margins a paper model, L3 the Fog() comment's « int(w*255) » without its caveat: all fixed (the records above, the comment). The
fixes' step review (`9509d0e77..1bed7a5b2`; no High, no Medium; its paper model: the slice's low clamp 93 times the tolerance, the low y clamp
3.4, the slimmest margin the x high clamp's 2.4 against the measured share 0.58): L1 the tolerance comment's budget and share stale, L2 the record
uncommitted: both fixed (`rt_scene_test.cpp`'s comment, this commit).

**The merge** (`31efd83af`, 2026-12-02 18:50 Paris): the launcher's module rebuilt from it (186 PASS, none FAIL), the start check
`start-31efd83af` passed (19:00 to 19:01, restored); the disk rotation deleted 5 build folders (1.6 GB; 376.9 GB free). OBSERVED: fog_apply's row offsets, the set from GB3 for the bytes 0 to 3, FogPixel, the
distance and height amounts, the slice law, the column, FogClamp, both bounds and the blend agree with the mirror on the device.

## Tranche 6's rest: t26.a again, the storm state, D-0330 and D-0331 (2026-12-02, branch `claude/ws12-t26a` from `main` `ea65ca80f`)

**t26.a in the clear state** (I-0141 tranche 30's variant 4096, a lightmapped hit's sun times its t26.a; OBSERVED, one run;
`i144-t26a-nat`, `build-6f5` (`main`'s tree), 19:12 to 19:17 Paris, the ASUS 1920x1080 window, offline, no measure, exit 0, no fault,
restored; `tranche-6/t26a/run-t26a.ps1`, `runs-t26a.log`, `t26a-variants.tsv` by `Compare-I141HoldVariants.py`; the world frozen in
each hold, base ranges 0.0 to 0.4; a first launch at 19:05 started before its announced slot by a wrong wait condition and was stopped
at 19:06 before the game started, the coordinator told). Variant 4096 against the bases' mean: holds 0 to 2, 4 and 8 within 0.2; hold 3
(cut 1, 128.6) -3.5 (base 132.8); hold 5 -2.3; holds 6 and 7 (cut 4) -5.3 and -5.1 (bases 156.9 and 144.5); hold 9 (cut 5, 140.2) -3.2
(base 126.1). The original by I-0141's `i141-t30st-orig` (121.8, 161.1, 172.0, 150.7 at holds 3, 6, 7, 9) or tranche 35's three-run mean
(149.3, 167.6, 149.5 at holds 6, 7, 9; its hold 6 spread 147.7 to 161.1): under the current defaults 4096 closes about a third of hold 3's
excess, takes holds 7 and 9 further below the original, and at hold 6 moves within the original's own spread.

**The storm state** (Thomas, 2026-12-02 19:13, the project chat, `cmsg_01WS3kM3ZoUH1zM6HanT1et62DaK5DaZiqmjq5yWMff9aH`: in the game the
weather turns stormy in this cutscene, in neither mode in our captures). Known since I-0141 tranche 2: Eta's save has the King defeated
(13200850), so the ceremony (event 13205441, « end if 13200850 ») ends at once and the Peak stays clear; 32000010 played by its id in
that state is one the player never sees. I-0141's storm protocol (the King revived by the test tools, flags 13200446, 13205852,
13205441, 13200445 cleared, the ceremony 32000000 at the arrival) gives the game's own state. Every clear run of this investigation's
hold 9 (`i144-h9b`, `i144-h9c`, the sheet `hold9/sheet-h9b-hold9.png`) and the t26.a run above are in the clear state.

**D-0330** (Thomas, 19:09, option 2 of the coordinator's 17:17 question on hold 9's shade; LOG): a view whose ShadowParam key A names a
cutscene file's area takes the original's sun casters (the engine's bits, GB1.z on the traced sun where it drew); the main view in play
and behind a menu keeps D-0316's rule. `NativeSelectedScene::cutscene_view` (set by `CollectNativeShadowState` from D-0279's test, before
the rays' walk is posted) and `NativeSunAllCastersAt` (01_state); share bit 32768 gives D-0316's rule back to such a view (the
comparison's « before »). Rows: `native_sun_casters` gains `cutscene` (the start's state), `native_sun_all_casters` gains
`cutscene_view` and a row at each switch of the pair. `Run-I144Hold9.ps1` refuses its `sunmasked`, `names` and `skip` arms (emptied by
D-0330 in 32000010's view) and any `-Skip`. No clear-state run of D-0330 was made (`d0330/run-d0330.ps1` written, not run; the sheet maker
that read it removed): its clear-state effect is INFERRED from `i144-h9b-sunmasked` (the same masks by its flag; hold 9 166.5, holds 6 and
7 174.0 and 185.3, above the original's 149.5, 149.3 and 167.6). Known transients, not measured: a skipped walk's reused scene keeps the other rule's masks up to 2 s at a
switch (the composite follows that scene's own state, never a mix), and the GI cache, probes and denoisers carry the other rule's light
for some frames after it (the first step review's L4; no capture across a switch; left in « Uncertainty »).

**D-0331** (Thomas, 19:13, the same message's first point, « Ok »): the cutscenes' fill lights follow the common rule; D-0279's fill
clause and D-0282 consumed (LOG, IN-FORCE; WORKFLOW's truth rule).

**Step reviews.** The first (`ea65ca80f..f104d42c4`; no High): M1 the startup row and `Run-I144Hold9.ps1` still claimed D-0316 for the
whole run (the row's field and the arms' refusal added), L1 the added-caster tools' comments, L2 the walk row's view, L3 the reuse at a
switch (stated), L4 the transients (stated above), L5 the LOG's « menus » (the Player menu views never took the rule; reworded, a
wording correction of D-0330's own record): all answered in `4d29e3af1`. The second (`f104d42c4..4d29e3af1`; no High): M1 the comments
claimed no caster added in a cutscene without the bit and rows at cut -1 (reworded), L2 the row's field a literal (computed), L3 the latch
on the pair, L4 the runner's order and dead branches, L5 the LOG line's wrap: answered in `0ae0b8487`. The third (`4d29e3af1..0ae0b8487`;
no High): M1 the startup row is the start's state before any share variant (said), L1 `all`/`masked` are every view not keyed on a
cutscene, L2 and L3 the cut's window not measured (claims removed), L4 and L5 the runner's header and its dead refusal, L6 the latch's
sentence, L7 the allow entry: answered in `09ef0215f` (comments and the runner only).

**The witness in the storm state** (OBSERVED, one run; `i144-storm-a`, `build-6g1` (`4d29e3af1`, 187 PASS, 0 FAIL; the later commits change
journal rows and comments only, the head's build is the merge's), 19:31 to 19:39 Paris,
the ASUS 1920x1080 window, offline, no measure, exit 0, no fault, restored, the test files removed; `tranche-6/storm/run-storm.ps1`,
`runs-storm.log`, `storm-a-variants.tsv`; holds '30000 p15 p35 p55 p75 p86 p90 p95 p99', the world frozen in each, base ranges 0.0).
The journal: `native_sun_all_casters` `on` false with `cutscene_view` true in the ceremony 32000000 and in 32000010, true in play
between them, and the variant 32768 turning it on in the cutscene's view at each hold; but inside the ceremony, between its cuts 20 and
35 (collect calls 6956 to 7184, about 6.4 s), its keys turned to the map's `132000000` while its act's overrides stood, and that window
took D-0316's rule (the final review's M1). A test on the act's record overrides (`Banks::AnyOverride`) was tried (`88ae488e5`) and
taken back: its step review found the overrides' table withdrawn with the Remo map holder after the first play frame's collect in this
run (journal lines 58331 and 58337), and a holder that never withdraws would leave play under the original's casters. Open: that window
needs a signal bound to the act's life (a per-update tick of its writer, or the handed clock), then a run; D-0330 covers the views keyed
on a cutscene file's area alone. The walk row is capped at 255 rows a session. Against the bases' mean: 32768 (D-0316's rule in
the cutscene) +3.2 at hold 1 (cut 1, 128.6), -0.7 at hold 6 (cut 5, 140.2), within 0.2 elsewhere; 4096 (t26.a) within 0.1 at every hold.
The bases (D-0330): 82.3, 82.1, 102.5, 132.4, 151.0, 113.8, 102.7, 23.4. Sheet `storm/sheet-storm-a.png`
(`tranche-6/Make-I144StormSheet.py`: holds 1, 4, 6; the original of I-0141's `i141-t23a-c32000010-orig`, its world not frozen in the
holds, 86.3, 98.7, 98.9 below the bar).
- OBSERVED: in the game's state the sun's casters move this cutscene by 3.2 at most: hold 1 85.2 under D-0316's rule, 82.1 under D-0330,
  the original 86.3; hold 6 (the clear state's « hold 9 ») 102.0 and 102.7, the original 98.9; within 0.2 elsewhere. So D-0330 brings no
  measured gain over D-0316 in the game's state (one run; the original's world not frozen, its own variability there not measured): the temple's
  shade that motivated it exists in the clear state alone. t26.a changes nothing there. INTERPRETATION (the pilot's): t26.a is closed with
  no change (4096 stays a test bit). D-0330 goes to `main` as Thomas chose it (a cutscene keeps the original's composition, every cutscene's
  view and not 32000010 alone); whether it stands now that its evidence is the clear state's is put to him with the storm sheet.
- OBSERVED (one run, the original's world moving): at hold 4 (cut 5, 14.56) the native lies under a pale veil (151.0 against 98.7),
  the King barely visible (split below, « Hold 4's veil in the storm state »); at holds 4 and 6 the original's blade carries its
  lightning, the native's not, an écart (E) (withdrawn 2026-12-04: the lightning comes and goes in both renderers, 12.1 step 1's
  « The blade across the runs »).

**The reviews before the merge.** The integrity review (no High): M1 the storm result framed as not contradicting D-0330 while it removes
its evidence, M2 D-0330's clear-state run never made (its sheet maker removed, the effect stated as INFERRED from `i144-h9b-sunmasked`),
L1 the originals unnamed in the t26.a paragraph, L2 the head's build: all answered above. The final review (no High): M1 the ceremony's
map-keyed window under D-0316's rule (stated above; a fix by the act's overrides tried and taken back after its step review: M1 the table
outlives the act into play's first frame, M2 a holder that never withdraws would reach play), M2 WORKFLOW's « without exception » (now
naming both cutscene rules), M3 the transients unmeasured (the fade sentence removed; « Uncertainty »), M4 the records' claims (answered
by `e8265b000`), L1 the runner's dead branches (its header says so; left to its next change), L2 the walk row capped at 255, L3 D-0316's
line in IN-FORCE, L4 ROADMAP's clear-state claim, L5 two phrasings: answered. The head's build `build-6g4` (`9a473d89d`'s native tree;
`build-6g3` discarded, the native tree edited during it).

**The merge** (`4a5716ce4`, 2026-12-02 20:10 Paris): the launcher's module rebuilt (187 PASS, 0 FAIL), the start check `start-4a5716ce4`
passed (20:24 to 20:25, restored); the disk rotation deleted 4 build folders (1.2 GB; 375.2 GB free).

FIXED-TOUCHED(I-0140 t7 cutscene sun): CollectNativeShadowState's block gains one line setting `cutscene_view` from the keys it already reads (D-0330); the keys' reading, the record and the cutscene sun are unchanged; witness: `i144-storm-a` plays 32000010 and the ceremony with the cut's sun (no rerun of the fix's own witness).

## Tranche 6's rest: hold 4's veil in the storm state (2026-12-02, branch `claude/interesting-mayer-3e178e` from `main` `8231a246a`)

Two runs, each `i144-storm-a`'s protocol and binary unchanged (`build-6g1`, the storm state, the eight holds, the world frozen, the same
share variants) with one flag added (OBSERVED, one run each; the ASUS 1920x1080 window, offline, no measure, exit 0, no fault, restored,
the test files removed; `tranche-6/storm/run-storm-nf.ps1` and `run-storm-nx.ps1`, `runs-storm.log`, `storm-nf-variants.tsv`,
`storm-nx-variants.tsv`; each flag in its `baseline.json`; `native_rt_fog` `on` false in the first's `startup.jsonl`, no `ffx` row in the second's): `i144-storm-nf` with `no-rt-fog`
(20:35 to 20:43 Paris; DS3's composite fog back) and `i144-storm-nx` with `no-ffx-draw` (20:50 to 20:58; the traced fog on, the effects
not drawn). Base shots, holds 0 to 7 (ranges 0.0 at every hold):

| Hold (cut, frame) | Original (`i141-t23a-c32000010-orig`, world not frozen) | Default (`i144-storm-a`) | `no-rt-fog` | `no-ffx-draw` |
|---|---|---|---|---|
| 0 (0, 209.4) | 82.3 | 82.3 | 86.3 | 84.2 |
| 1 (1, 128.6) | 86.3 | 82.1 | 81.1 | 81.8 |
| 2 (3, 51.8) | 96.0 | 102.5 | 84.5 | 93.4 |
| 3 (4, 221.0) | 123.7 | 132.4 | 93.7 | 96.9 |
| 4 (5, 14.56) | 98.7 | 151.0 | 133.4 | 110.0 |
| 5 (5, 70.4) | 104.9 | 113.8 | 106.4 | 99.0 |
| 6 (5, 140.2) | 98.9 | 102.7 | 95.7 | 100.1 |
| 7 (5, 196.04) | 20.0 | 23.4 | 21.7 | 22.0 |

Sheet `storm/sheet-storm-fog.png` (`tranche-6/Make-I144StormFogSheet.py`, holds 2, 3, 4, 6: the original, the default, `no-rt-fog`,
`no-ffx-draw`; each tile the hold's second shot, v0-1, its label that shot's luma, within 0.1 of the base; `storm/sheet-storm-nf.png`
is its first, three-column state, made before the second run).
- OBSERVED: hold 4's veil goes away with the effects' draws off (`no-ffx-draw`: the classic effects and the GPU particles, I-0141
  RESULT): the King stands clear, while under either fog with the effects drawn he is veiled (151.0 traced, 133.4 DS3's). The same flag
  removes the whole lower cloud layer at holds 2 to 4 (a flat grey plane below the horizon) and lights the King's armour (hold 4) and his
  blade (hold 6) a warm orange-gold, dark grey in the two other native runs: its 110.0 at hold 4 is not a measure of the King against
  the original. « Effect smoke » names the veil by eye.
- OBSERVED: the default minus `no-rt-fog` (the traced fog against DS3's own composite fog, not against no fog) is +17.6 at hold 4,
  +18.0 at hold 2, +38.7 at hold 3, one run each; the effects' phase differs between runs at the same frozen frame (hold 2's bolts differ
  between the default and `no-rt-fog`), so those differences mix the fog with the effects' state. At holds 2 and 3, where the original
  also shows its clouds, `no-rt-fog` lies far below the original (84.5 and 93.7 against 96.0 and 123.7), the default closer (102.5,
  132.4).
- Not separated: whether the original draws that veil at hold 4's frame (its world moves through the hold, its effects at another
  phase; one capture); the traced fog's own share on the storm's effects (no run with both flags, no toggle inside one run, no repeat);
  the warm light on the King and the blade with the effects off.
- INTERPRETATION (the pilot's): the veil is the storm's effects (their presence or light at that frame), E's with the blade's lightning
  and the warm light seen without them; the traced fog may brighten them (workstream 12's, its share to measure by an in-run toggle or
  repeats). No default changes (`no-rt-fog` takes holds 2 and 3 far below the original).

The reviews: the integrity review (no High; L1 the fog's record in `startup.jsonl`, L2 the 110.0 not the King against the original) and
the final review (no High; M1 the fog's share filed as OBSERVED across runs whose effects differ, M2 `no-ffx-draw`'s other changes
unreported, M3 the traced fog's share unowned, L1 the second shots in the table, L2 the earlier bullet appended to, L3 STATE's
« Last finished » chain, L4 the sheet maker a copy of `Make-I144StormSheet.py` (kept: a three-column maker its earlier sheet needs) and
`sheet-storm-nf.png` unnamed): all answered above and in STATE.
