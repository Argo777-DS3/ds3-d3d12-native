# I-0149 result, part: T4, the dielectrics

One part of [I-0149's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane B): the conclusion, the
evidence, the uncertainty, the artifacts and « Next » stay in the index; the text below is moved unchanged.

## T4, the dielectrics (2026-12-05, branch `claude/b-i149-t4`)

- The design first (no code yet): DESIGN §5.1 rewritten from two Sonnet censuses (the materials': [t4/CENSUS-DIELECTRICS.md](t4/CENSUS-DIELECTRICS.md);
  the native forward path's, summarised in §5.1) and reviewed by a fresh Opus against the code (3 high, 8 medium, 4 low, each answered in
  §5.1's table). What the data say: no glass family refracts (glass is TrIbl blend 2, a lit alpha card reading t44, DS3's screen-space
  reflection, bound SYSTEX_ZERO natively: glass reflects nothing today); only the water (t55) and RecursiveCrystal (t45, c3100 and
  c6020) read a scene copy; `FC_IOR` is read by no programme. The design: on the integrator's frames the traced answers go into those
  screen reads (t55 written into C1 at its water pixels, t44 and t45 persistent main-view targets written every frame), the
  refracted hit read from the screen first and traced only off screen; DS3's programmes keep drawing (their look 13's).
- Cut in three tranches, in §5.1's order: T4a the water's refraction (t55), T4b the glass's and the crystals' reflection (t44), T4c the
  crystals' record and their refraction (t45). Lane A agreed to the hunks in the shared files (its own lines untouched, 2026-12-05).
- T4a's code (branch `claude/b-i149-t4`, after `main` `cada3c055` merged in): `path_water` (rt_path.hlsli, pipeline kind 21) between C1's
  copy and the surface rows, on the integrator's frames that draw water (`RtPathWaterFrame`, plan key bit 37): every texel of C1 into a
  persistent output, C1's own where its alpha is not 0, else the refracted ray's light (Snell 1.333, the total reflection a mirror; the
  surface and its geometric normal from the water slices' trace before t56's opaque depth), the hit read from C1 when it projects on
  screen and is not hidden (t56's distance within 2 %), else traced by `PathArrive` (the pixel paths' loop, split out of `PathFollow`) and
  fogged from the eye at a virtual point; the output copied back into C1 (`EncodeRtPathWater`, its GPU zone `rt_path_water`). A frame the
  integrator did not draw keeps DS3's C1 (counted missed); a failure turns the layer off alone. `rt-path-no-dielectric.flag` takes the
  dielectrics off (the « before » arm); the journal's `native_rt_path_state` has `water_frames`, `water_missed`, `water_why`.
- T4b's code (`e5e0725c9`): glass slices (`NativeGlassProgrammes`: the TrIbl family at blend 2) flagged `RtRecordDielectric`; `path_glass`
  (rt_path.hlsli, pipeline kind 22) at the forward block's start on the integrator's frames: the eye's ray to the nearest glass slice before
  the main depth (RtMaskForward's candidates, the dielectric flag, the texel's alpha), one GGX sample of its lobe, `PathArrive`'s light
  along it fogged along that leg (RtForwardFog), rgb and a = 1 into a persistent RGBA16F target (made by the collect, `RtGlassTarget`),
  0 elsewhere; bound as t44 to the main view's glass rows only (every other row and the offscreen views SYSTEX_ZERO), cleared on every
  frame its rows read it untraced after a traced one (`RtPathGlassFrame`, plan key bits 34 and 9; GPU zone `rt_path_glass`); the
  journal's `glass_frames`, `glass_cleared`, `glass_missed`, `glass_why`. `build-t4f` (with T4a's fourth fixes) 187 PASS, 0 FAIL.
  Block G (`Run-I149T4.ps1`): its sheet at m51's stained glass (the Ringed City save, the MSB's `c0000_0002` 10.5 m from 9 `m000274`
  pieces) and m37's glass (`c0000_0003`, 25 to 28 m from `m010060` and `m010085`), the teleport points read from the MSBs by a Sonnet
  worker (scratch tables, not kept).
- T4c (plan [t4/PLAN-T4C.md](t4/PLAN-T4C.md), the programmes `RecursiveCrystal_Gbuf.ppo` and `_Fwd.ppo` read for it): step 1 (`4af24e7f7`)
  the crystals' record (t4 albedo x color_0, t5 F0 x float_3_0, t3 the two-step normal and its gloss, t1 emission x color_1, float_2_0 kept;
  `RT_RECORD_CRYSTAL`, a dielectric) and t44 bound to their main-view rows; step 3 (`508447d9d`) t45: a crystal target in the copy's format
  (`RtCrystalTarget`), bound at slot 45 to the main view's crystal rows; every live target a forward row reads written before the 0x29
  rows (`RtPathCrystalFrame`, `EncodeRtPathCrystal`, right after C2 on a water frame, after C4 otherwise): copied from the copy, else
  cleared, the current one then traced by `path_crystal` (kind 23: in at 1.55, inside against the crystals' records, up to four inside
  reflections, out, screen first then `PathArrive`, the eye pixel found by inverting the programme's shift to first order); no plan-key bit
  is free, so its passes exist exactly when a target is declared in their role (`rt_path_crystal_cleared`, `_copied`, `_traced`); a
  target unread, not current and older than the collect's floor dropped (the 8 frames' rule replaced since, step 3's review); the journal's `crystal_frames`, `_copied`, `_cleared`, `_missed`, `_why`; GPU zone
  `rt_path_crystal`. `dxc` and clangd clean; `build-t4l` (four jobs).
- Block W and G's first slot (2026-12-05 18:31 to 18:54 Paris, build-t4h): W ran nothing (its run names were taken by an earlier slot:
  `-Tag` added); G's arms were not witnesses: Run-R7aGi's teleport at the load was undone by the save (the player back at bonfire 9500),
  its looks clicked a borderless window's title bar and were refused, and the `pt` arms closed at serial 2214 (`native_failure`: the debug
  layer refused a ClearRenderTargetView on the glass target made without a clear value, fixed in `2749b4081`). Block GA replaces G
  (Run-AlphaCast: the save continued, the teleport once in the world, the look sweep after it).
- Slot b (2026-12-05 19:43 to 20:18 Paris, build-t4l, `-Tag b`, blocks GA, W, C; twelve runs (GA 6, W 3, C 3), no crash, every save restored): not
  witnesses either. GA and C (Run-AlphaCast) ran without DLSS, so without RR: the integrator never drew (`native_rt_path_state` frames 0,
  left_no_rr 2441 at m37), each arm the PT level's fallback; the runner now adds `dlss-dlaa` at the PT level as Run-R7aGi does
  (`95bc0f4fd`). W's 16 pictures every 300 frames ended at serial 6000, before the teleport's hold released the player at the water (the
  bonfire's room in all three arms): W now takes the 32-frame burst 600 frames after the release. At m51 the teleport to `c0000_0002`
  (applied, released standing at (-393.0, -51.3, -253.7)) was followed by loading screens and a respawn at bonfire 9500 with 0 souls: the
  player died there (cause not established); only `teleported.png` (6 s after) shows the stained-glass hall. At m40 no crystal row was
  read in 240 s (crystal_copied 0, but the integrator was off too); block C now journals the characters' positions (chr-positions) to
  show whether the lizards are there.
- Slot c (2026-12-05 21:01 to 22:35 Paris, build-t4m, `-Tag c`; blocks GA, W, C, W6, WA, CF, WF, CR, then WG on the whole PC from
  22:25; no crash, every save restored): the integrator drew in every `pt` arm (`dlss-dlaa`). One `base` arm at m51 refused at its start
  (`native_scene_root_frame_foreign`, seen before on main's builds, i128-r8a1 and i144-vsh: not T4's). What the saves give:
  - Water: no view shows it. m30water's spot is the bonfire's room (WA's look sweep: no water in any direction), m33farron's save stands
    in the keep's ruins, m33lizard's on the ruined terrace; the water rows are drawn there (`water_frames` 774, 2782, 3382) but off
    screen: at m33farron at most 0.34 % of the pixels differ by more than 16 between the arms. The water's sheet waits for a save at
    visible water (Thomas's or a new teleport point).
  - Glass: m37's window (look 3, `t4/sheets/i149-t4gac-m37glass-crop-3.png`): its rose 12 % darker with the dielectrics (mean
    36.1/43.8/47.3 → 31.9/38.1/40.8), its panes 1.6 % darker, the pillar beside it unchanged (the control); the glass now reflects the
    dark nave and the programme's blend takes that share from the window's own light (an inference, refuted by the programme's own
    read since: TrIbl's t44.a only weighs its IBL term, zero natively when the material names no cube, and t44.rgb × spec is added; the darkening's cause is open, the
    final review's M2). m45's stained glass is not a TrIbl blend-2 card (EmiIbl, opaque: the census) and no glass witness; the glass
    rows traced at m45 (glass_frames 863) are not identified on its sheet (the final review's M3). m51: the player falls after the teleport, its pictures not comparable.
  - Crystals: no witness. m40's and m33's lizards are not in the saves (chr-positions), Sister Friede is not at m45 in the save; the
    crystal layer ran nowhere (`crystal_*` 0), so T4c's code is unverified live.
  - The cost (block WG on build-t4m, one repeat an arm, rt-gpu-measure without the debug layer, `ptnodielgpu` against `ptgpu`, seven
    windows kept after the first (serials 3600 to 7200), `Analyse-T4-Cost.py`, each zone's mean weighted by its windows' frames,
    `t4/cost-wg-weighted.txt`; `t4/cost-wg.txt` the unweighted first reading): `rt_path_water` 74 µs a frame it runs (m40, m45: the
    pass's fixed cost, no water on screen), `rt_path_glass` 361 µs a frame it runs (m45's frames with glass rows, one interior view),
    both 435 µs, under the 1 ms budget at those views. Not in the zones: the glass target's clear and its transitions (before
    `rt_path_glass`'s zone opens, `scene_pass_path.cpp`, 863 frames at m45), unmeasured. The frame's mean, `ptgpu` against
    `ptnodielgpu`: 13 884 against 14 050 µs at m40 (the windows' own range 13 170 to 15 639), 16 585 against 16 425 at m45 (+160 µs,
    about the two passes' cost spread over every frame, 146 µs): one repeat, no « no frame cost » claimed. The merged tree differs from
    build-t4m in path_water (`kRtPathWaterHalf`'s branch, the fog rows in one function), not measured again. A screen of water,
    outdoor cards or crystals unmeasured (the final review's M1); `rt_path_crystal` unmeasured (no crystal on screen).
- The optimisation pass (read, D-0227): path_water's and path_crystal's copies of fog_apply's rows made one function (`RtPathFogApplyRows`).
  Left: the two scans of the forward rows' views (glass and crystals, step 3's review L4): each runs only while its layer holds live
  targets and stops once all are found; one shared scan would split both latches (their targets queued under their own locks first);
  the crystal target's copy before its trace (a frame armed and not drawn keeps the copy) and the glass's clear on a traced frame (the
  same guarantee, T4b's step review L1).
- Slot d (2026-12-05 23:17 to 23:57 Paris, build-t4o, captures only; no crash, every save restored; log `runs-t4.log`): blocks
  WS at four m33 teleport points, then WH. m33swamp (`-Tag d`) is the save's own bonfire, no water in view; m33lake's teleport, onto
  the lake, was undone at the release (released at the save's place, (-68.55, -256.93, -490.72)); m33ledge (`-Tag e`, 120 s) closed
  inside the 20 s hold, its shots on ruins; m33crab (`-Tag f`, 120 s; a swamp crab's MSB spot in Farron Keep) shows the swamp's water
  during the hold: the water's sheet, `t4/sheets/i149-t4wsf-m33crab-sheet.png` (looks 1 and 2 only: the 120 s runs closed before
  looks 3 to 6, desktop shots or absent). Its region figures (`t4/swamp-meanY.txt`) are withdrawn: their box held the player, a crab and the HUD, and the
  arms' views do not align (look 2 another view in each arm; the step review of `25fd7e93e..e3af4786b`, M2); the sheet is for the
  eye only, no visible effect established. WH (`-Tag f`,
  180 s) took no burst: Run-AlphaCast closes the game about 10 s after the teleport, inside its hold (the sixth step review's H1, fixed
  since). Whether the game keeps the player at m33crab after the release is not yet seen.
- Slot e (2026-12-06 00:20 to 00:49 Paris, build-t4q, `-Tag g`, blocks WH (two repeats) and WM at m33crab, `-Turn m33crab=0`,
  captures only; no crash, every save restored): every run released at the crab's spot ((54.30, -279.50 to -278.51, -450.90)), every
  burst whole, every arm at 30 frames a second (unlock-30). `Analyse-T4-H6.py`, `t4/h6/` (`h6-m33crab.txt`, `h6-moving-m33crab.txt`,
  the trails), regions `waterleft` 480:640:360:130 and `water` 1100:740:480:220 (the swamp's surface left and right of the player):
  - Still (WH): each pixel's std of Y over the 32 frames, mean over the region, repeats 1 and 2: `waterleft` ptnodiel 0.710, 0.749;
    pt 0.816, 0.843; pthalf 1.036, 0.931. `water` 0.662, 0.650; 0.693, 0.657; 0.696, 0.659. The control region's spread across all
    runs 0.087; blocks beyond every repeat: 3 of 48 (ptnodiel against pt), 1 of 48 (pthalf against pt).
  - **H6**: path_water adds a small frame-to-frame noise after RR at the left water region (+0.1 of 255 levels, both repeats beyond
    both, by about the control's spread), none measured at the right one; the positive control (½ of path_water's texels, weighted 2)
    is seen at the same region only (+0.15), so the measure is weakly sensitive: the noise H6 feared stays under 1/255 there, not
    shown absent. Bounds (the integrity review's L3): the closer repeats differ by 0.067 (0.816 against 0.749), under the control's
    0.087, and the positive control's gap (0.088) sits at that threshold; the regions' boxes take some HUD and the player's arm, so the
    figures are region means diluted by what is not water, not a water texel's noise.
  - Moving (WM, -600 units over 10 s from about 90 frames before the burst; the watcher's end serials 4144, 4137, 4140): every burst
    moves throughout (its least edge step 4.98 against `--still` 0.5, WH's largest still step 0.308); the trails show no streak or
    grain on the water in any arm; the arms' framing differs (each turn's own start), so no number compares them.
- Not yet: a crystal witness (no save holds a crystal lizard or Friede: T4c unverified live), the glass's darkening at m37 explained,
  the cost with water, outdoor cards or crystals on screen.

### T4a's step review (a fresh Opus, 2026-12-05, `cada3c055..995f7399b`, native/ and the runners): 0 high, 2 medium, 7 low

- M1 (the refracted ray's lift could start it under a shallow shore's bottom: a fringe of sky or black): fixed, the lift at most half
  the water's thickness under the pixel along n, the ray's TMin no larger than the lift.
- M2 (the traced fallback fogged by DS3's forward fog while C1 carries the traced medium on its frames: a seam): fixed, on a frame
  fog_apply drew the pass takes its rows and fogs the traced texels with its FogEval at the virtual point (fog_apply's blend); DS3's
  forward fog on the others, as the composite's.
- L1 (a frame without WatDpt pays the pass): fixed, a WatDpt row required. L2 (the share variants' and the baked ambient's frames kept
  the bounce): fixed, the layer not armed there (DS3's C1, counted missed). L3 (an unread or skinned water slice refracted on the
  plane's normal; a candidate past its instance's records committed): fixed, no water there (C1's own texel), the candidate refused.
- L4 (PathWaterAt and PathEyeOf repeat WaterAt's and PixelSurface's code): left, those are lane A's and the shared file's functions;
  a later factoring when both lanes touch them. L5 (the screen-first tolerance a magic number): recorded in the code as a tuned
  tolerance (2 % + 5 cm), the sheet its check. L6 (comments: the veil's moved onto the new line, bit 37 listed as unused, the builds'
  count): fixed. L7: the barrier sites of scene_pass_path.cpp counted as their own file (7, the table 8 x 4096): fixed; the output and
  slots kept after a failure until Close (a slot released mid-frame could be reused by a frame in flight) and kind 21 made at the first
  water frame, not warmed (as T1's kinds): left.

### T4a's second step review (a fresh Opus, 2026-12-05, `995f7399b..54344bb4d`): 0 high, 3 medium, 3 low

- M1 (the lift bounded by the bottom where the eye's ray lands, not under the water point: a shore deepening away from the eye still
  started some refracted rays under its bottom): fixed, the origin moved along the eye's ray itself (forward through the surface by at
  most half the column the pixel sees, toward the eye by at most half the eye-to-water distance on a total reflection), a column that
  holds no other surface.
- M2 (the fallback's first leg re-traced with the default TMin, past a thin layer): fixed, PathArrive takes its first leg's TMin (the
  water's, the lift's; the pixel paths' the default). The same ray traced twice on a fallback texel (once for the screen, once in
  PathArrive): fixed at the third review (its L2).
- M3 (no build or picture behind the fixes): `54344bb4d` built as `build-t4c` (its tests 187 PASS, 0 FAIL), these fixes as `build-t4d`; the pictures are block W's.
- L1 (4800 frames standing in for the teleport's hold): fixed by a mechanism, `world-burst-after-release.flag` (the burst 600 frames
  after the witness teleport's release row), 4800 withdrawn. L2 (the whole fog_medium row copied): fixed, its `.y` alone (the card's
  share `.x` stays the integrator's). L3 (the fog's diagnostic views not carried into the traced texels): left, test tools only.

### T4a's third step review (a fresh Opus, 2026-12-05, `54344bb4d..803529627`): 1 high, 0 medium, 3 low

- H1 (the refracted ray's TMin, bounded along the eye's ray, is taken along the refracted direction: at a grazing view a bottom 1 cm
  deep or rising toward the ray lies nearer than it, a band of sky or nothing along shallow shores): fixed, the refracted ray's TMin 0
  in both traces (its origin lies off every surface the view's rays answer; the water slice it leaves is not one of them).
- L1 (the fog_medium comment named a reader path_water never reaches): fixed, the comment. L2 (the off-screen texels traced their
  refracted ray twice): fixed, PathArrive takes the caller's first hit (TraceSurface's result) instead of tracing it again. L3 (the
  burst row's `first_world` under the release flag): fixed, the row says `after_release`.
- `803529627` built as `build-t4d` (187 PASS, 0 FAIL); these fixes as `build-t4e`.

### T4a's fourth step review (a fresh Opus, 2026-12-05, `803529627..5658fd3ab`): 0 high, 2 medium, 1 low

- M1 (the lift `0.5*(opaque-tw)` keeps the origin above the bottom only while t56's depth error stays below the column: at a far
  shoreline the origin lands on or under the bottom, and with TMin 0 a one-pixel band of sky or underside follows): fixed, the origin
  moves into the column only where `opaque-tw` exceeds 0.2 % of `tw` (a tuned bound, not a depth-precision model); below it the
  origin stays on the eye's side of the water point, inside the clear eye-to-water segment. The comment states the precondition.
- M2 (the step's departures without a build count or a picture, D-0321): `build-t4e` (`5658fd3ab`) 187 PASS, 0 FAIL; the picture is block W's
  (the High Wall's water, raster against the traced arm, the shore at a grazing view), on the coordinator's slot.
- L1 (the burst row's trailing comment said « the first frame past the release »): fixed, « the first selected world frame on which
  the release was seen ».

### T4a's fifth step review (a fresh Opus, 2026-12-05, `5658fd3ab..6d407edff`): 0 high, 3 medium, 1 low

- M1 (the threshold `2e-3*tw` drops the rays' usual offset's 2 cm and, with the origin half the column in, tolerates about 0.1 % of
  `tw`: a near waterline at 5 m with a 1.5 cm column still lifts the origin under a bottom the BVH holds up to 3 cm nearer): fixed, the
  test keyed on the usual offset (`frame.offset`, PathPixel's bound): the origin enters the column by one offset only where the column
  exceeds two, else stays on the eye's side.
- M2 (the comment's precondition « thicker than the error » where the code needs « below the column minus the lift », and « tuned »
  unbacked): fixed, the comment states the needed precondition and calls the bound chosen.
- M3 (`6d407edff` neither built nor captured; `build-t4e` is its parent's): `6d407edff` with T4b's `e5e0725c9` built as `build-t4f`
  (187 PASS, 0 FAIL); these fixes (`28b9a6b60`) as `build-t4g` (187 PASS, 0 FAIL); the picture block W's on that build.
- L1 (the burst block's header kept the old wording): fixed.

### T4b's step review (a fresh Opus, 2026-12-05, `6d407edff..e5e0725c9`): 1 high, 2 medium, 5 low

- H1 (the UAV slot remade only on a traced frame while the view's target moved on every frame: after a new extent first seen untraced,
  path_glass writes the old target, then a freed one): fixed, the slot keeps its own target and is remade when it differs.
- M1 (rows still bound to the previous extent's target read its last traced picture until re-admitted): fixed, the replaced target kept
  as `previous`; a frame whose rows read it while it holds a picture clears it (one target a frame, the previous first; it is never
  traced). M2 (a failure to make the target threw through the admission, `ExitNative`): fixed, caught in `RtGlassTarget`, the layer off
  (`FailRtPathGlass`), the rows SYSTEX_ZERO; the record's view refusal stays the water's t56 rule (`NativeDecalSourceRecord`).
- L1 (the clear also runs on frames the pass overwrites): left, the plan key fixes the passes before EncodeRtPath arms the layer, and
  the clear is what gives zeros to a frame armed but not drawn; its cost is outside WG's zones (it runs before `rt_path_glass`'s zone opens: the integrity review's M2), unmeasured. L2 (the read scan every frame): left, a
  pointer comparison over the forward rows' views. L3 (glass records re-admitted twice at a target's creation): left, once per creation
  or extent. L4 (a new target read without a clear): fixed, a target not seen before is cleared first. L5 (the sample under the
  geometric plane; the vertex and instance alpha; no half-float clamp): the sample mirrored about the geometric normal when it dips under
  it, and the output clamped to 65504; the alpha left (the rays' alpha rule everywhere is the texel's).
- `28b9a6b60` (with T4a's fifth fixes) as `build-t4g` (187 PASS, 0 FAIL).

### The sixth step review, T4a's and T4b's fixes (a fresh Opus, 2026-12-05, `e5e0725c9..28b9a6b60`): 0 high, 2 medium, 5 low

- M1 (the replaced target held for the session, the rows' scan without its early exit after any extent change): fixed, a target neither
  current, nor read, nor holding a picture is dropped (rows that bind it later hold it themselves and read zeros); the scan stops once
  every live target is found.
- M2 (a target replaced before the render thread saw it never cleared; a frame whose rows read two targets cleared one): fixed, every
  target made is queued under the lock and drained by the render thread as holding a picture; every target holding a picture that is not
  the current one is cleared on the next lit main-view frame, read or not; the current one when traced, or read while it holds one; the
  frame's targets (all of them cleared, the traced one among them) declared and used by the rows' passes (the declarations complete the
  plan key, bits 34 and 9 the passes).
- L1 (the geometric mirror can fall under the shading plane): fixed, the sample, else the shading mirror, else the geometric one, else `v`,
  each kept only above both planes. L2 (the bottom's error bound at the water's distance): fixed, the offset at the opaque distance for the
  bottom. L3 (the water comment's wording): fixed. L4 (the record's view refusal and an allocation failure still end the admission):
  left, the water's t56 rule (`NativeDecalSourceRecord`), not a device-memory path. L5 (the view written before each clear): left, a CPU
  descriptor write, a few a frame at most.
- `b8fa98176` as `build-t4h` (187 PASS, 0 FAIL); blocks W and G ran on it (below).

### The seventh step review, T4b's lifetime and graph (a fresh Opus, 2026-12-05, `28b9a6b60..b8fa98176`): 0 high, 1 medium, 4 low

- M1 (both glass passes called Use before their hand-written transitions: the shadow records the hand-written state at Use, so every
  frame with a glass pass mismatched and never ran the executed plan; the pictures unaffected): fixed, all the cleared targets brought to
  RENDER_TARGET before the clear pass's uses, the depth and the target transitioned before path_glass's.
- L1 (targets the rows read while clean neither declared nor used): fixed, the frame's targets are the cleared ones and the read ones, in
  the live order. L2 (the UAV slot kept an older target alive; the current target and the bootstrap's view kept once the layer is off):
  fixed, the slot released with a target no longer live, the current target dropped by the latch and the cached view by the next epoch
  capture once the layer is off. L3 (a failure to make the clears' view heap left a new target bound uncleared): fixed, the heap made with
  the first target, under the lock, before the target is returned. L4 (comments): fixed.
- `e254deb79` as `build-t4i`: compiled; its tests stopped at the crash-dump and device-removal test (an empty output, run while block W's
  game ran on the same GPU), 41 PASS and 0 FAIL before it; built again after the slot (below).

### The eighth step review, T4b's graph by role (a fresh Opus, 2026-12-05, `b8fa98176..e254deb79`): 1 high, 0 medium, 4 low

- H1 (every glass target declared under one name while the clear pass touches a subset: two frames with the same key could clear different
  slots, and an executed plan would suppress a cleared target's hand-written transition, a clear in PIXEL_SHADER_RESOURCE): fixed, the
  targets declared by role, `rt_path_glass_cleared`, `rt_path_glass_traced`, `rt_path_glass_read` (the key holds the names).
- L1 (the off conditions read before the lock): fixed, read again under it. L2 (the bootstrap's view kept on an empty result with
  `make`): fixed, dropped on any empty result. L3 (with the layer off, releases waited for a lit frame with forward rows): fixed in part: the
  targets holding no picture released on those frames too; the last traced one and its UAV slot still wait (the ninth review's L1). L4 (a row still bound to a dropped target reads it undeclared,
  zeros): left, the window between an epoch capture and the drop is one collect, its texels zeros.
- These fixes, block G's clear value and the ninth review's comments as `build-t4k` (`fe4edc60c`, green: its 199 checks passed, as `build-t4h`'s; `build-t4j`, the same tree, stopped mid-build for lane A's slot and remade with four jobs).
- T4b's ninth step review (`e254deb79..0be606126`, Opus 5.5): no High, no Medium. L1 (the eighth review's L3 answered in part: with the
  layer off, the last traced target, which holds a picture, and its UAV slot wait for a lit frame with forward rows, one frame clears it,
  the next drops it; the RESULT said released): left, as the reviewer allows it (no wrong picture: a row still bound to it reads zeros or
  its picture, never a stale one; about 29 MB held until a lit frame), the comment and the line above corrected. L2 (the comment's
  « cleared alone »): fixed, « cleared and not traced (read or not) ». Comments only: no new review.

### T4c step 1's step review (a fresh Opus, 2026-12-05, `fe4edc60c..4af24e7f7`, native/): 1 high, 5 medium, 3 low

- H1 (the crystal material was not gated: the default RT picture changed, a crystal now lit and emitting for every ray): fixed, the
  decode only while the dielectrics are asked (`RtDielectricsAsked`: rt-path.flag without rt-path-no-dielectric); with them, at every
  level (a test flag).
- M1 (a white stand-in among the four textures taken as light; c3100 material 4's t1 `block2.png`, a developer's desktop path, may never
  arrive): fixed as Rock's and Interior's (no stand-in, the set pending while one waits); such a material then has no record: the
  original's own default for that texture is not established (D-0290), left for the sheet. M2 (the gloss below 0 where GB1 holds 0):
  fixed, saturated. M3 (path_glass's coverage test on t4.a, the crystal's transmission weight): fixed, none for crystals. M4 (a heap
  refusal kept a partial crystal): fixed, only whole. M5 (UV0 not required): fixed.
- L1 (a comment's « keeps DS3's t44 »: a refused crystal still binds the traced target): the comment fixed. L2 (two name tests):
  fixed, one exact case-folded test. L3 (no tally, no witness): fixed, `native_rt_crystal_shape` under rt-view.flag.
- These fixes in `508447d9d` with step 3; their review is step 3's.

### T4c step 3's step review (a fresh Opus, 2026-12-05, `4af24e7f7..508447d9d`, native/ and the runner): 0 high, 1 medium, 6 low

- M1 (the traced crystal texels took DS3's forward fog while the copy around them, on a frame fog_apply drew, holds the traced medium: a
  seam; the FogEval branch dead): fixed as path_water's, fog_apply's rows and FogEval on such a frame.
- L1 (a target dropped after 8 unread frames, a margin marked inferred): fixed by a guarantee, the targets numbered as made, the main
  collect reading the floor (`RtCrystalFloor`: the current target's number, else the next one's) before its record epochs, the frame
  input carrying it; a target below the frame's floor and not current is dropped (frames drawn in their collects' order). L3 (the decode's
  test on the programme path's stem, the admission's on the authored shader's family): fixed, the decode requires both. L5 (no cost
  measure of the crystal pass): block CG, `ptnodielgpu` and `ptgpu` at m40crystal with rt-gpu-measure (a whole-PC slot).
- L2 (the crystal witness's static mutex and set not in `thread-affinity-allow.json`): left, `NativeRtSliceMaterial` is outside
  Test-ThreadAffinity's scope (its named functions), the two are guarded by their mutex, as the function's earlier witnesses. L4 (two
  scans of the forward rows' views, a full copy before the trace, a copy on frames the integrator leaves): left for the optimisation
  pass; the copy before the trace keeps a frame armed and not drawn valid, the copy on other frames because the rows' binding is fixed
  at the collect. L6 (a distortion quad's CopyRect among the 0x29 statements would update the scene copy after the crystal target was
  taken): not established either way; the difference would be one quad's rectangle behind a crystal on that frame; left for block C's
  pictures.
- These fixes in `cf7f5abaf`; their step review follows.
- Their step review (a fresh Opus, `e334db2b9..cf7f5abaf`): 0 high, 1 medium, 2 low. M1 (block CG with the debug layer on, its cost
  not comparable with WG's): fixed, `Measure` and `NoDebugLayer` passed to Run-AlphaCast for a measured block. L1 (the floor's extent test:
  a current target at another extent gave the next number, while RtCrystalTarget may give it again once the extent comes back): fixed,
  the current target's number whatever its extent; a target read this frame is never dropped. L2 (the decode's gate missed the layers'
  failures): fixed, `RtCrystalLayers` (asked, neither layer failed); the comment says what stays apart (the offscreen views' rows, a
  record decoded before a failure).
- The third step review (a fresh Opus, `33207de08..e2b68bccd`): 0 high, 0 medium, 5 low. L1 (the floor a lower bound, not exact, after
  a failure): the comments say so (safe: a target kept one frame longer). L2 (the gate's other fallbacks: a closed renderer, an unsized
  presenter, a material naming its own t44 or t45): named in the comment. L3 (the comment's « the rows bind the copy » for a glass
  failure): fixed. L4 (path_crystal traced for nothing once the glass layer failed): fixed, the glass's failure turns the crystals' layer
  off too (RtCrystalTarget and RtPathCrystalFrame, as RtCrystalLayers). L5 (two stale comments): fixed.

### The optimisation pass's and the water views' step review (a fresh Opus, 2026-12-05, `1367ba1e1..5477af10b`): 0 high, 3 medium, 2 low

- M1 (WM's stepped turns would rarely overlap its burst: « moving » not supported): fixed, WM turns the camera at a constant rate from
  the burst's row (a watcher, as I-0132's Run-GiMotion), the analysis reporting each burst's motion. M2 (WH's still view had no facing:
  a teleport keeps the save's): fixed, one turn of -Turn units during the teleport's hold, read from WS's sheet; WH and WM refused
  without it. M3 (no positive control, DESIGN §7): fixed, `rt-path-water-half.flag` (the water layer's texels kept with probability ½,
  weighted 2), the arm `pthalf` in WH and WM. L1 (the fog comment credited the helper with the forward fog): fixed. L2 (a block's name
  plus a tag could equal another block's): fixed, such a tag refused. In `83a562145`; `build-t4o` 186 PASS, 0 FAIL; its step review follows.
- Their step review (a fresh Opus, `5477af10b..83a562145`): 1 high, 2 medium, 5 low. H1 (the `pthalf` arm refused by Run-StartupTrace's
  flag list, ending the slot): fixed, `rt-path-water-half` in its list and its stale-flag cleanup. M1 (one turn for two views): fixed,
  `-Turn 'view=units,...'`, a view without its turn skipped. M2 (WM's timing tied to no frame rate, its analysis' claims unbacked): fixed,
  WM held at 30 frames a second (unlock-30), the turn from 150 frames before the burst for 20 s; `Analyse-T4-H6.py --moving` marks a
  burst below a motion threshold INVALID and, instead of the still blocks (a moving burst's std is the picture's own change), puts each
  arm's frames 0, 15 and 31 over the water side by side for the eye. L1 (the control also on DS3's untouched texels): fixed, on
  path_water's own texels only (read from the screen or traced). L2 (a stale comment): fixed. L3 (names across blocks could still
  collide): fixed, every planned run's name checked before the slot. L4 (motion across a gap, the control box at one size): fixed,
  consecutive serials only, the box scaled. L5 (a watcher still running left no line): fixed. In `5f6b8e35a`; its step review follows.
- The third step review (a fresh Opus, `83a562145..5f6b8e35a`): 0 high, 1 medium, 3 low. M1 (WM's turn on a wall-clock delay while the
  burst counts frames; m33swamp's `base` ran near 21 frames a second during WS): fixed, the watcher starts the turn at the frame 30
  before the burst's first (the row names it; the frames read from `native_model_draw_submitted`'s serial), a shorter turn (-800 units
  over 8 s) so the water stays near the facing; the analysis reports each burst's frame rate. L1 (INVALID runs unmarked in the tables,
  a missing trail frame silent, `--still` uncalibrated): fixed, marked, logged, the still bursts' 0.08 to 0.14 named. L2 (« halved »):
  fixed. L3 (the names' check missed duplicates, checked skipped runs, threw outside the try): fixed, the planned list with the main
  loop's skips, inside the try.
- The fourth step review (a fresh Opus, `5f6b8e35a..e9cc6a18a`): 1 high, 2 medium, 2 low. H1 (a 30-frame lead under Pilot-Game's start of
  0.6 to 1.5 s: the turn would begin inside the burst, unflagged): fixed, a 90-frame lead (60 at least), and a burst valid only if its
  first three and last three steps move too. M1 (`--still` uncalibrated for the water views and `pthalf`'s own noise; the m30water
  figure not on file): the figure dropped, `--still` set from WH's still bursts at the same view and arms. M2 (the turn's rate on 4000
  units a turn, later readings 1440 to 1500): fixed, -300 units over 10 s (about 7 degrees a second), WM's facing set back by the
  turn's angle at the burst. L1 (the rate a window's mean, nan unexplained): the comment says so, nan named. L2 (the journal read twice):
  left, a test tool's cost.
- The fifth step review (a fresh Opus, `e9cc6a18a..b1e461c03`): 1 high, 3 medium, 4 low. H1 (the edges a mean of three steps: a
  turn starting at the burst's second frame passed; a burst with missing frames read other steps as its edges): fixed, each of the
  first three and last three steps must reach `--still`, and the burst must be whole. M1 (`--still` defaulting to 1.0, unprinted;
  WH uncapped while WM runs at 30): fixed, `--still` required with `--moving` and written in the output; set it from still bursts at
  the same frame cap. M2 (WM's facing « set back » only in a comment): fixed, WM's facing is WH's -Turn plus the sweep's units at the
  burst's middle (lead + 16 frames at 30 a second, less about 1 s of start), in 20-unit chunks. M3 (1 unit a frame at the sweep's
  resolution, the units-per-turn scale read with `look`): the default now -600 units over 10 s (2 a frame); the scale stays unmeasured
  for the sweep, said so. L1, L2 (the rate's and INVALID's wording): fixed. L3 (the defaults on views without water): fixed, `m33crab`
  (slot d). L4 (Pilot-Game's start figure unrecorded): the comment calls it an estimate; the watcher logs the serial at the turn's end.
  In `e93503922`, `824fe4bad`, `70f9daf67`; their step review follows.
- The sixth step review (a fresh Opus, `b1e461c03..70f9daf67`): 1 high, 3 medium, 5 low. H1 (WH and WM never reach the burst:
  Run-AlphaCast closes the game once its actions end, about 10 s after the teleport, inside its 20 s hold; slot d's WH had no
  release and no burst): fixed, WH and WM keep the game open -BurstHold s (60) after their turn. M1 (the views' comments claimed
  releases the 120 s runs never reached): fixed, they say the runs closed inside the hold; each cast run's release row is logged
  beside its target. M2 (`--still` « at the same frame cap » while WH ran uncapped): fixed, `unlock-30` in WH too. M3 (the largest
  step never printed): fixed, each run's and the still runs' largest. L1 (a gap reported as a missed turn): fixed. L2 (a short
  burst stopped the analysis): fixed, listed INVALID under `--moving`. L3 (the rate's wording in the output): fixed. L4 (the setback
  assumes 30 frames a second and a 1 s start; -Turn not a multiple of 20): -Turn refused unless a multiple of 20; the setback stays
  an estimate, the logged end serial lets it be checked. L5 (the end serial read after pwsh exits): left, a few frames late, said so.
  In the next commit; its step review follows.
- The seventh step review (a fresh Opus, `70f9daf67..c5090a95a`): 0 high, 2 medium, 6 low. M1 (a run without the burst window row
  still stopped the moving analysis): fixed, listed INVALID, « absent » in the tables. M2 (a short -Seconds would close the game inside
  the hold): fixed, WH and WM refuse -Seconds under 140 + -BurstHold before any launch. L1 (« 150 s » to the teleport; the journals
  give about 100 s): fixed. L2 (the release row read at the release's instant only; « closed inside the hold » named without
  evidence): fixed, the comment says so, the log says « no row » or « no teleport ». L3 (the release read could end the slot): fixed,
  caught. L4 (the tables positional, the docstring stale): fixed, every run listed in --runs order, « absent » when not analysed. L5
  (`--still` from one maximum including pthalf): fixed, the largest step per arm too. L6 (the -Turn read at WS's uncapped rate, WH
  now at 30): to check on WH's first shots before the analysis. In the next commit; no further review round (D-0283's « never run
  dry »: these are the tooling's last fixes before its runs; the final review reads the whole).

### T4's reviews at the merge

- The final review (a fresh Opus xhigh, `main...25fd7e93e`, `main` `541596aa4`): 1 high, 4 medium, 9 low. H1 (the goal not reached:
  H6 unanswered, T4c without a live witness, T4a without an established effect, the water and crystal sheets missing): H6 measured in
  slot e (above), weakly sensitive, the noise not shown absent, the water's sheet made (slot d); T4c and its sheet left open, no save holds a crystal: T4 merged as partial, its
  open points in the Conclusion and « Next » 2, no exit criterion claimed for them. M1 (the cost at views without water, one glass
  view, no crystal): the RESULT restated (the water's fixed cost, one interior view), the screens of water, cards and crystals in
  « Next ». M2 (the glass's darkening against the programme): the programme's read (`GXFlver_ColDifSpcBumpTrIbl_Fwd`, the census'
  asm: t44.a weighs the IBL term only, t30/t31 the neutral zero cube natively unless the material names them (`08_model_programmes.inc` `unnamed`, not checked for m37's glass), t44.rgb × spec added; path_glass alone reads the
  record's flag) refutes the RESULT's inference, now withdrawn; the cause is open (one repeat: two repeats first). M3 (m45 no glass
  witness): fixed in the RESULT; the cloud cards' sheet open. M4 (the crystal targets cleared to black when the copy is not at the
  render extent): left, a transient at a resolution change on the PT level, untestable without a crystal on screen; with T4c's witness.
  L1 (the dielectric bit set by default): fixed, only when the dielectrics are asked (`rt_path` set true at startup only, false
  by `FailRtPath`: below). L2 (« main's,
  byte for byte »): fixed. L3 (stale text: the 8 frames, the Conclusion, « Next », the builds and blocks, DESIGN's `path_layers`):
  fixed. L4 (the swamp sheet's dead looks, its figures without a script): the looks named, the script `Measure-T4-Region.py`; its
  figures withdrawn since (the step review's M2, below). L5 (« honours
  failure »): DESIGN says what was built. L6 (D-0332's scope: plumbing in other inc files, the plan key's shared line): the bits 9, 34,
  37 were free on main, the veil's and `rt_cutscene_hits` untouched; said here. L7 (optimisation: coverage marks to skip path_water
  and path_glass): left for the optimisation of a later tranche, not stacked here. L8 (the cost's unweighted mean): fixed,
  `t4/cost-wg-weighted.txt` (glass 361 µs). L9 (a non-cast block's unknown view reaches the game): left, the native refusals stop
  contradictory flag sets and no non-cast block is planned. In `0fec7ec52` and the next commit; L1's and L2's code built
  (`build-t4r`, 186 PASS, 0 FAIL).
- Their step review (a fresh Opus, `25fd7e93e..e3af4786b`): 0 high, 2 medium, 4 low. M1 (`RtDielectricsAsked()` can turn false at
  run time, the comment says « set once »): the comment corrected (true at startup only, false by `FailRtPath`, never back; a set
  encoded before keeps the bit, read by path_glass only, which is then off); left, recorded: after such a failure in an `rt-path.flag`
  session the crystal records decoded before it keep T4c's material until their slice is decoded again (`12_scene_collect.inc`'s own
  note), shaded so by the other rays' builds; never in a default session. M2 (the swamp box held the player, a crab and the HUD):
  the figures withdrawn (slot d above), the script's header says what its box must hold. L1 (the box unchecked, « mean Y » for a
  luma): fixed, refused when it does not fit, « luma Y′ ». L2 (the cost's filter checked the width only): fixed, the height too;
  its output unchanged. L3 (the cost's windows and frame figures): fixed (above). L4 (`Build-GameBootstrap.ps1`'s « every other
  is main's »): fixed, T4c's crystal branches named. In the next commit, comments and Python only: not rebuilt.
- The integrity review (a fresh Opus, `main...e3af4786b`, with this RESULT's T4 section): 0 high, 2 medium, 5 low. M1 (build-t4r and
  the step review claimed before they ended): their results above. M2 (the glass clear outside its zone): said (the cost line and
  T4b's L1). L1 (the cost on build-t4m, the tree changed since): said. L2 (the cost's wording: one repeat, seven windows, the frame
  delta at m45 about the passes' cost, mixed weighting): fixed (above). L3 (H6 weaker than « answered »): the bounds added, « measured,
  weakly sensitive ». L4 (slot b's twelve runs; W6's outcome): fixed; W6 (Run-R7aGi at m30water, two repeats) drew the water on 0 and
  8 frames of its `pt` arms: nothing measured there. L5 (the builds' 186 against 187 PASS lines): the count is the lines starting
  with PASS (186 in every T4 build; one more line holds PASS mid-text); build-t4k's « 199 checks » is the tests' own sum, 186 PASS
  lines too. Nothing weakened, no scene singled out, no work cut in a measure (its « what held »).

- Merged into `main` as `9efcea195` (2026-12-06 01:03 Paris); the launcher rebuilt from it (186 PASS, 0 FAIL,
  `evidence/I-0149/artifacts/launcher-9efcea195.log`); the start check `start-9efcea195` passed (01:18 to 01:19, restored); the disk
  rotation: 2200 raw frames older than 7 days deleted (19.5 GB), no build folder.

### The validated and fixed marks

No VALIDATED block changed (`Test-ValidatedMarks.ps1`: the 68 of `541596aa4` unchanged).

FIXED-TOUCHED(I-0140 t2 pass 0x21): In the forward_tail lambda's water block only two calls were added: path_water (T4a) between the water copy C1 and the surface, under the integrator's water frames (`rt_path_water_now_`, behind `rt-path.flag`), and the crystals' t45 targets (T4c) after C2, returning at once unless a crystal target is written this frame; without the PT level (the default) the rows, their order and C1, C2 are as before. No witness rerun.
