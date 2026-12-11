# I-0149 result, part: T3, the RT level's three sub-settings

One part of [I-0149's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane B): the conclusion, the
evidence, the uncertainty, the artifacts and « Next » stay in the index; the text below is moved unchanged.

## T3, the RT level's three sub-settings in the backend (2026-12-05, branch `claude/b-i149-t3`)

The backend of Thomas's three sub-settings at the RT level (ROADMAP 12.3, « comme Cyberpunk fait »), DESIGN §8 T3 and §9 decision 2:
the keys, the levels' levers, the readers (read every frame; no input changes them mid-session until workstream 15's rows: the file
and the test flags are read at the start; a change mid-run untested); no menu row (workstream 15, with the presets). Every level maps to levers the
renderer already had, nothing new is drawn: **High is today's frame, lever for lever** (the default; the unit test asserts it),
Medium and Low trade samples for time without a stand-in or a removed source (D-0262) and without a bias the rays answer (D-0249),
a shadow ray left out only where its light is then summed unshadowed (the water's rule since I-0144). Their values are provisional
until workstream 15's measure (each lever's cost and picture); at the PT level the three are not read (its own estimator).

| Sub-setting | High (today) | Medium | Low |
|---|---|---|---|
| `rt_lighting` | the occlusion term's 2 rays a pixel; the bounce hits' local light with its ray (D-0318) | 1 occlusion ray | 1 ray; the bounce hits' (the GI's, the cache's, the probes', the fog's) local lights summed unshadowed |
| `rt_shadows` | `shade` traces the 4 strongest unshadowed lights a pixel | 2 lights | 1 light |
| `rt_reflections` | the specular lobe's hits' local light with its ray | those hits' local lights summed unshadowed | as Medium (no other unbiased lever without a stand-in: 15's measure may add one) |

`rt_shadows` acts only on the frames Ray Reconstruction does not denoise (the TAA's, the default without DLSS): on RR's frames the RT
level's local lights are `pt`'s, one light and one ray a pixel already, and its three levels give the same frame (15 may find a lever
there). The sun's penumbra is not a lever (a sharp sun is another estimator, a bias). The GI's paths are the PT level's alone; the
specular's rays and size have no lever without a stand-in (DESIGN §8's list, as read before the code).

- **Code**: `rekindled_settings.h` (`Quality`, the keys `rt_lighting`, `rt_shadows`, `rt_reflections` = low, medium, high; Write,
  Available's `rt_quality` at the RT level alone and `rt_shadows` also not with DLSS and RR, Effective running them High there); new `rt_quality.h` (the levers and the pure
  mapping, constexpr); `01_state.inc` `NativeRtQualityRequested` (test flags `rt-<sub>-low.flag`, `rt-<sub>-medium.flag`, else the
  settings, read every frame) and the settings row; `15_cpu_service_and_input.inc` (the renderer's packed levels, a `native_rt_quality` row at each
  change); `scene_pass.h`, `scene_pass_frame.cpp` (the frame's levers latched with the level, High's on a PT frame); three one-line
  hooks in `scene_pass_lighting.cpp` (lane A's file: the occlusion rays, the reflections' mode bits, the cast count);
  `rt_scene.h` (`kRtReflectBounceLean` 2 and `kRtReflectSpecularLean` 32, the two free mode bits; `traced`'s bits 8 to 10 the cast
  count), `rt_scene.cpp` (the bits kept by Encode); `rt_lights.hlsl` (`shade`'s count); `rt_reflect.hlsl` (HitLight's lean rule, the
  specular lobe's hits told apart by SpecularSample's salt `RT_REFLECT_SALT`); `Run-StartupTrace.ps1` (the six flags in its pattern
  and its stale list).
- **Tests**: `rekindled_settings_test` (the defaults, the words and the refused ones, written and read back, 24 keys, Available and
  Effective at both levels; the mapping: High today's, each sub-setting moving its own levers alone, the levels' index); a
  static_assert in `scene_pass.h` on the cast count's bits (all four sent as 0, one limit in the three places). build-t3a (`8b442bb6f`,
  4 jobs, its own cache `cache-t3`): 186 PASS, 0 FAIL.

### T3's step review (a fresh Opus, 2026-12-05, `74e48af41..8b442bb6f`): 0 high, 2 medium, 5 low

- M1 (`rt_shadows` changes nothing on RR's frames, `pt` there): stated in `rt_quality.h` and above; a lever there left to 15.
- M2 (Low's sharp sun: a bias, not shown cheaper; the hits' and the fog's sun too): the lever removed, the cone at every level.
- L1 (the water's mirror rays share the specular salt): its dependency on EncodeRtWater's clearing written in the three comments.
- L2 (the row's levers at the PT level, not applied there): the row gains `pt_asked` and is written again when the PT level is asked or left.
- L3 (the cast limit in three places): `kRtLightsCastMostAll` in `RtLightsCastMostBits`, a static_assert where both C++ headers meet,
  the shader's against them in the build (the second review's M1 below).
- L4 (DESIGN's T3 row): rewritten with the levers chosen and why the others went.
- L5 (no build recorded): build-t3a's line above; the fixes' (`3a0552fb2`, build-t3b, 4 jobs, `cache-t3`): 186 PASS, 0 FAIL.

### T3's second step review (a fresh Opus, 2026-12-05, `8b442bb6f..3a0552fb2`): 0 high, 1 medium, 6 low

- M1 (the shader's cast limit and shift not checked against C++): `Build-GameBootstrap.ps1` checks `RT_LIGHTS_CAST_MOST`,
  `RT_LIGHTS_CAST_MOST_SHIFT`, `RT_REFLECT_BOUNCE_LEAN` and `RT_REFLECT_SPECULAR_LEAN` against `rt_scene.h` (no build on a difference);
  the static_assert's message says what it checks.
- L1 (`rt_reflect.hlsl`'s mode comment: bits 1 and 5 « free »): every bit of the mode taken, 1 and 5 T3's.
- L2 (the mode bits' test without the two new bits): `rt_scene_test.cpp`'s list holds them.
- L3 (the fixes' build dangling): build-t3b's line above; the second fixes' build below.
- L4 (`rekindled_settings.h`: « Medium and Low cheaper »): `rt_shadows` only off RR's frames, said there.
- L5 (the PT level asked with DLSS on a frame RR does not denoise, before RR is ready or with RR refused, ran the file's Low or
  Medium while `Effective` says High): the frame's levers High whenever the PT level is asked and DLSS runs that frame (the
  renderer's `dlss_frame`, since the fourth review's L1); when DLSS does not run the frame is the RT level's and the levels are read
  (`Effective` differs there only when DLSS is asked and does not run).
- L6 (a live change of the lean bits blends the histories, the probes' ambient, the cache and the fog's, over a few frames): left on
  purpose, and new at the RT level (the third review's M1: the bounces and the GI's paths are the PT level's rows, the GI's paths no
  longer live): the PT level's bounces, changed live, restart only the bias check's sum, not NRD, RR, the cache or the probes; the
  lean bits do the same (the bias check's key holds them, the third review's L3). The probes' clearing is a diagnostic's rule (a
  hold's variants); a player's change of level converges in the histories' own time. Workstream 15 measures it with the menu row.

### T3's third step review (a fresh Opus, 2026-12-05, `3a0552fb2..e2d6d6f7e`): 0 high, 1 medium, 4 low

- M1 (L6's precedent false: the bounces and the GI's paths are PT rows, the GI's paths not live, the bounces restart the bias
  check): L6 rewritten above.
- L1 (« as Effective » not exact; no page rows): the comments and L5 say the rule the code runs (DLSS this frame) and where
  `Effective` differs; the page's rows dropped (no menu row yet).
- L2 (two stale comments; the row cannot tell the levers applied): both comments rewritten; the row's comment says High applies
  when `pt_asked` and DLSS runs, the journal's DLSS rows telling the second.
- L3 (the bias check's key without the lean bits): `bounce_hits_cast` and `specular_hits_cast` in its first word (32, 64).
- L4 (the mode comment's « 0 to 31 »; the bits' list incomplete; the three-bit field): the comment says 0 to 29 and the C++'s 30
  and 31; the test lists all 32 bits and requires every one named; the static_assert holds the mask's three bits.
- The second fixes' build (`e2d6d6f7e`, build-t3c, 4 jobs, `cache-t3`): 186 PASS, 0 FAIL; the third's below.

### T3's fourth step review (a fresh Opus, 2026-12-05, `e2d6d6f7e..ce4f73728`): 0 high, 0 medium, 3 low

- L1 (`input.dlss` the collect's decision, not whether DLSS runs: after a latch-off or without the velocity the levels ignored):
  the latch on `dlss_frame`, the renderer's own.
- L2 (the static_assert could not check the shader's `&7u`): `RT_LIGHTS_CAST_MOST_FIELD` in the shader, `kRtLightsCastMostField`
  in `rt_scene.h`, the build checks the pair; the assert's message says what it checks.
- L3 (no build of `ce4f73728` recorded; its commit cited build-t3c, the tree before): build-t3d (`ce4f73728`): 186 PASS, 0 FAIL; the fourth's
  fixes' build below.
- The fourth's fixes' build (`f0f97009d`, build-t3e, 4 jobs, `cache-t3`): 186 PASS, 0 FAIL.

### T3's fifth step review (a fresh Opus, 2026-12-05, `ce4f73728..f0f97009d`): 0 high, 0 medium, 1 low

- L1 (build-t3e not yet recorded when read): its line above.

### T3's witness run (2026-12-05 14:37 to 14:57 Paris, build-t3e, `Run-I149T3.ps1`, log `evidence/I-0149/artifacts/runs-t3.log`)

Before the reviews at the merge: the `rr` arms' frames before RR was ready ran `shade` at the file's cast count, which the latch
now runs High (below); no run has witnessed that latch.

Nine runs (block Q: `high`, `low`, `highrr`, `lowrr` at m30 and m40chair, `medium` at m40chair), the RT level, borderless
1920x1080 on the ASUS, offline, restored by hash; labels `i149-t3qr1-<arm>-<view>-gi` in `evidence/I-0066/artifacts/`, the sheet
`evidence/I-0149/t3/sheet-t3-witness.jpg` (each run's last world picture).

- Observation: every run closed cleanly (no fault, no crash, no dump), no magenta frame; each run's `native_rt_quality` row gives the
  levels asked and the levers of `rt_quality.h` (High: 0, true, 4, true; Medium: 1, true, 2, false; Low: 1, false, 1, false),
  `pt_asked` false; `native_dlss_option` active with mode quality on the `rr` arms, the TAA on the others.
- Observation (m40chair, picture 3600 of each run, luminance of the display picture, levels of 255; `Analyse-T3-Witness.py`, its
  regions and output in `evidence/I-0149/t3/witness-luma.txt`), mean differences (and mean |differences|): High against Low 0.47
  over the picture (4.44), near the candles +4.48 (14.3); High against Medium 0.63 (4.32), candles +4.85 (14.1); Low against
  Medium 0.16 (1.96), candles +0.37 (4.5); on RR's frames `highrr` against `lowrr` -0.18 (1.21), candles -0.50 (3.38). The control,
  each run's own pictures 3000, 3300, 3600: the picture's mean moves by up to 1.4 levels (High 28.52, 29.77, 29.93), the candles'
  mean by up to 18.5 (High 101.1, 117.1, 119.6; Medium 109.0, 112.3, 114.8; Low 110.2, 113.3, 115.2; `highrr` 90.6 to 97.3,
  `lowrr` 92.6 to 97.8); at picture 3000 High's candles are 8 to 9 below Medium's and Low's, at 3600 4.5 to 4.8 above.
- Interpretation: the levels are requested and mapped as the rows say (the hooks read in the code). Their effect on the picture is
  not measured: one picture an arm compared; High's own run drifts about three times the others' (the picture's mean 1.4 against
  0.2, the candles' 18.5 against 5 to 6), its candles below the others at 3000 and above at 3600; no change is shown or excluded
  (no repeat). m30's `high` run is not comparable (its camera turned: its pictures 3000 to 4800; `low`
  2400 to 4200, the `rr` arms 1500 to 3600).
  The cost and the picture each lever gives are workstream 15's measure, as planned (DESIGN §8).

### T3's reviews at the merge

- The optimisation pass, read: one relaxed load and a constexpr mapping a frame, the levers read where the passes already set their
  constants; nothing duplicated.
- The final review (a fresh Opus xhigh, `main...8df9c0c00`, main `9ae95c9ae`): 0 high, 2 medium, 7 low.
  - M1 (Available and Effective offered `rt_shadows` on RR's frames at the RT level, where `pt` makes it inert): `Available().rt_shadows`
    false with a DLSS mode and RR at the RT level, Effective runs it High there; unit-tested (RR on, off, no DLSS mode).
  - M2 (the witness' « within half a level » beyond one picture an arm; the candles' figures without a stored method): the
    interpretation rewritten (not measured), `Analyse-T3-Witness.py` and its output in `evidence/I-0149/t3/witness-luma.txt`; the
    commit `50c852822`'s « within the frames' own flicker » reads with this caution.
  - L1 (four hooks): three. L2 (the packed word written in three places): `RtQualityPack`, `RtQualityLevelAt`, `RtQualityOfPacked`,
    `kRtQualityPackedHigh` in `rt_quality.h`, the only writers and readers, unit-tested; the row's names `settings::Name`. L3 (the
    Conclusion stale; STATE's « Pilot branch » before the merge): the Conclusion rewritten; the row at the post-merge checkpoint.
    L4 (« live » unexercised): « read every frame », no input mid-session until 15's rows, a change mid-run untested. L5 (the runners'
    worktree path): both derive the checkout from `$PSScriptRoot`. L6 (`rt_reflections`' two lower steps one): said in
    `rekindled_settings.h` and « Next » 2. L7 (a DLSS mode asked that does not run runs the file's levels where Effective says
    High): a named limit in `rekindled_settings.h`.
  - The fixes' first build (build-t3f, `7de27054a`) failed: C4189 under /WX, an unused local in `NativeRtQualityRequested`; removed
    (`458e649b2`); the build of the tree after the integrity review below.
- The integrity review (a fresh Opus, `main...7de27054a`): 1 high, 0 medium, 3 low.
  - H1 (the head did not build; the fixes and their tests never ran; « T1 to T3 merged » in STATE, ROADMAP and the index before the
    merge): the build below; the documents describe the tree as it lands and the merge follows them.
  - L1 (Effective runs `rt_shadows` High with DLSS and RR at the RT level, the renderer only on RR's frames, `shade` the file's
    count before RR is ready): the latch runs the shadows High on every DLSS frame with RR asked at the RT level, as Effective.
  - L2 (m30's pictures misstated): corrected. L3 (« the levels run » from the row alone): « requested and mapped as the rows say;
    their effect on the frame not observed ».
- The step review of the final review's fixes (a fresh Opus, `8df9c0c00..7de27054a`): 1 high, 1 medium, 4 low.
  - H1 (the head did not build): `458e649b2`, the build below. M1 (the candles' figures against an unlike control; High's pattern
    unmentioned): `Analyse-T3-Witness.py` gives each run's candle means 3000 to 3600; the observation and interpretation rewritten
    with them (High below the others at 3000, above at 3600; one run's own change up to 18.5).
  - L1 (RR asked that does not run): in the named limit. L2 (the flags' own word): the comment narrowed. L3 (the enum cast
    unchecked): a static_assert in the unit test. L4 (the records' small slips: 3.38 a mean |difference|, the control's runs, the
    script's size comment, STATE's « no menu row » twice): corrected.
- The build of `5c0424c91` (build-t3i, 4 jobs, `cache-t3`, the edited sources touched after an interrupted build): 186 PASS, 0 FAIL.
- The step review of the integrity review's fixes (a fresh Opus, `7de27054a..5c0424c91`): 0 high, 1 medium, 4 low, comments and
  records only (answered without a new round).
  - M1 (the named limit: RR latched off or `no-rr.flag` clear the renderer's `rr`, so those frames run the file's shadows level):
    the limit and the latch's comment say so; the « as Effective » above holds while the renderer's RR is on.
  - L1 (the row's and `rt_quality_now_`'s comments stale): rewritten. L2 (the witness before the latch): said in the witness'
    section; the latch unwitnessed. L3 (« 4.5 above »; the control High's run alone): 4.5 to 4.8; High's run drifts about three
    times the others. L4 (no build of the head): build-t3i above; the comments' commit `e0df8f82b` built as build-t3j below.
- The final tree's build (`e0df8f82b`'s code, build-t3j, 4 jobs, `cache-t3`): 186 PASS, 0 FAIL; `Test-Project -MergeGate`
  passes (68 VALIDATED and 85 FIXED blocks unchanged).
- Merged into `main` as `6c7c4746f` (2026-12-05 16:05 Paris); the launcher rebuilt from it (186 PASS, 0 FAIL,
  `build-main-6c7c4746f.log`); the start check `start-6c7c4746f` (16:13 to 16:15 Paris) passed, restored by hash. The disk
  rotation (16:16, no game or build running): 2.9 GB deleted (raw frames older than 7 days), 271.8 GB free on C:.
