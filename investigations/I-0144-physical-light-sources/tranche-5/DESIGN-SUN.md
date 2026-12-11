<!-- The pilot's design (Opus 5.5, 2026-11-30), I-0144 after tranche 5d: the sun's place, Thomas's option 3 behind a test flag.
     Statuses as DESIGN.md's: READ, OBSERVED, INFERRED, DECISION (the pilot's), THOMAS (his to settle on the sheets). -->

# I-0144: the sun's place, option 3 behind `rt-sun-light.flag` (design)

**The question** (asked of Thomas 2026-11-30 14:11, `cmsg_01WS3kM3ZoUH1zM6HanT1et6WvS7wDkvVdqpYjW53A86is`, not answered when written):
where the sun's light comes from. DS3's authors drew the sun (the eclipse, the moon) at the light shafts' direction and lit the zone
from another, higher one (RESULT « Tranche 2 », step 3's census and step 8's picture check; « Tranche 5d »: the High Wall's disc 17° up
against the lighting's 44°, 44° apart in azimuth; Snowfield 9° against 45°). D-0316's default lights from the drawn place, so these
scenes are backlit. His three options: 1 the lighting's direction everywhere (`no-rt-sun-shaft.flag` gave it then; the default since D-0324); 2 by case; 3,
recommended by the thread, the lighting's direction and the drawn disc and its shafts moved onto it. The coordinator agreed with 3,
with one reserve: moving the High Wall's eclipse touches a famous picture. The default stayed D-0316's until Thomas judged the sheets: C since 2026-12-01 (D-0324), option 3 a test tool.

## 1. What the flag does (DECISION)

`rt-sun-light.flag`, a bounded run's test tool with the rays usable (the startup row `native_rt_sun_shaft`'s `"light"`):

1. **The light**: the traced sun at the light sets' own direction, as under `no-rt-sun-shaft.flag` (D-0316's placement off; the
   shadow rays, light 0 of the records, the traced fog's sun: one direction).
2. **The turn**: `ApplyNativeSunShaft` runs its per-area reading unchanged (each map area's direction from its own LightShaft end,
   held when the end is not read, slewed at 20°/s within a run), but moves no sun; the view's first acting key end gives the
   turn `q` carrying that direction (the drawn place) onto its area's lighting sun (light 0 of its set 0), the shortest arc, about the
   camera's position (`native_sun_disc`; rows `native_rt_sun_light`: the area, both directions, their elevations, the turn's angle). No
   acting end (an area whose shafts were never read, a menu, a cutscene, an act's override): no turn, the disc and the shafts as drawn.
3. **The screen shafts**: `AppendNativeShafts` aims the shafts where the disc was turned (`to`; §2) and writes the angles into its
   copy of the globals (`ShaftAnglesOf`, the inverse of `DriverSlot`'s direction, checked by `yebis_shafts_test` for both signs of
   the distance). The frame's kept block is not touched: the per-area reading still sees the authored angles.
4. **The drawn disc**: the sky models' sun, moon and eclipse meshes are carried onto `to` about the camera (§2). Everything else of the
   sky stays (the clouds, the glow painted into the dome).

The traced fog's shafts follow the traced sun by construction (5d's near medium stays its own test flag).

## 2. The disc

The discs are their own FLVER meshes in the sky objects (`sky-domes/forward-models.tsv`, OBSERVED): `蝕の太陽` (the eclipse) in
o008960 (m30_00, m30_01, m31_00, m33_00, m35_00) and o008961 (m37_00, m39_00); `s_sun`, `s_sun_add`, `s_sun_bg_add` in o008950 and
o008940; `moon` in o008930 (m30_02, m39_00) and o311810; `m32_00_sky_sun` and `m32_00_sky_moon` in o328120, o329000 and o531000;
`Test_sun` in o419000, o419001 and the map piece m50_00_00_00_090002. A model's palette is one row vector for all its meshes
(`ComposeNativeModelPose`, 05; the rays' skinned instances read the same rows, 12:1532), so a disc moves alone only if its vertices
read rows no other mesh of the model reads.

**The meshes' rows** (a Sonnet worker's offline FLVER reading, `evidence/I-0144/artifacts/tranche-5/sun-disc-meshes/REPORT.md`,
OBSERVED unless said): every mesh's bone list is empty; a rigid vertex names its model row in `NORMAL.w`, equal to its mesh's default
bone. o008960: row 1 (たいよう) is read by the small disc, the eclipse and its drip, and by nothing else (the eclipse and the drip
hold no bone byte and take their default bone 1, INFERRED); the dome reads row 0. o008961: row 0, the same three meshes. o008950:
rows 6, 7, 9, one each for s_sun, s_sun_add, s_sun_bg_add. o008940: row 5, s_sun and s_sun_add. o008930 and o311810: row 1, the
moon alone. o329000: row 1 the sun, row 2 the moon. o419000, o419001: row 0, Test_sun alone (one mesh). o328120 and o531000: sun,
moon and a lower dome share row 0 (since 2026-12-01, step reviews 24 and 25: listed as `yaw` skies, the row turned about the vertical
through its own origin, the light's azimuth alone). The map piece is placed, not posed
(left out). The discs are not all centred on their bone (the moons are; o329000's bones sit at the model's origin, o419000's about 135°
from its disc; the step review's M1): each listed row carries its disc's centroid in the bone's space (`meshes.tsv`), and the disc's
centre is the row applied to that centroid.

**The hook** (DECISION): `UpdateNativeModelPose` turns the listed rows of a copy of the engine's current rows before
`ComposeNativeModelPose` (`TurnNativeSunDiscRows`, 05): only the palettes (the raster's and the rays' rows) take the moved disc;
the engine's ring and the native snapshot keep the engine's rows, so no engine reader sees it, no turn compounds (the step review's
M2) and row 0, an instance's object rows, stays the engine's (step review 2's M3). A composed (cloth) model is never turned. The
first listed row with a centre (the table lists a sun before its moon) gives the model's one rotation (the 20° gate on the shafts'
direction first written here is gone: at the High Wall the eclipse stands 64° from it, both 17° up; `i144-sl5-highwall-light`, the
picture showing the disc where its rows place it, OBSERVED; tranche 2's « drawn at the shafts' direction » held at Irithyll and the
Peak, not there), the shortest arc from that centre's direction onto the lighting's sun
(`to`), about the camera; every listed row whose centre lies within 30° of it takes the same rotation, so a disc's layers keep their
layout (o008950's backdrop 12.6° below its sun) and a second disc far from it stays (o329000's moon, 131° from its sun) (step review
2's M1). The pose snapshot carries where its disc stands (`sun_disc_to`); the screen shafts of a frame aim at the turned disc of that
frame's selected scene (the snapshot whose palettes it draws) and keep the authored angles when the scene draws none (a sky not
listed, a turn not yet applied by a pose update): the shafts follow the drawn disc, never the turn alone (step reviews 2's H1, 3's M1).
The engine poses a sky once (i144-sl3: o008960 one update, at the title menu), so `RefreshNativeSunDiscPoses` turns a listed sky's current
and previous pose versions again whenever the turn moves (on, off, the area, `to` beyond 0.5°, the camera beyond 15 m); the traced light
turns at once. A turned sky casts no shadow (the final review's H1: its disc, on the sun's direction, stopped every sun shadow ray):
since 5f every sky loses the sun's and the local lights' bits by default, turned or not (the sky's rule, 01's `kNativeSkyExtent`, row `native_rt_sky_uncast`; 5e's flag-only uncast replaced). Rows `native_rt_sun_disc` (the model, its updates, the
rows turned, each listed row's angle to the drawn place and whether it moved) say whether the engine updates a sky model's rows each
frame; the runner requires a row turned after the first update.

**Not moved**: the glow painted into the domes' textures (a dome's own row moves the whole sky).
