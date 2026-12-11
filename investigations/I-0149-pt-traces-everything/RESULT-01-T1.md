# I-0149 result, part: T1, the integrator

One part of [I-0149's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane B): the conclusion, the
evidence, the uncertainty, the artifacts and « Next » stay in the index; the text below is moved unchanged.

## T1, the integrator (2026-12-04)

- What it is: DESIGN §4 as the review left it. `shaders/rt_path.hlsli` (included at the end of `rt_reflect.hlsl`, its code under
  `RT_PATHS`): the BSDF, NEE of the sun and one RIS local light at every vertex, two paths at the pixel (one a lobe), the cache at the
  last traced hit, the specular fogged along its first leg; `path_ser` (SER) or `path_trace` (pixel shader) into three scratch
  targets, `path_compose` into light targets 0 and 1 inside the local lights' pass, `path_distance` into RR's hit distance.
  `scene_pass_path.cpp` holds the passes; in `scene_pass_lighting.cpp` (lane A's, agreed by the coordinator, lane A told) six small
  hunks, about seven code lines: the GB2 read declared, the GI's served judge, the sun's pass skipped, the integrator's encode, its
  compose in `pt`'s place (`else if` before `pt`) and its result in `drawn`.
- Its switch: `rt-path.flag`, a bounded run at the PT level with `rt-fill-traced.flag` and `rt-cover-shadowed.flag` accepted (the
  sun's pass it skips draws the raster's fills); `native_rt_path` at startup (its refusal and why), `native_rt_path_state` at the
  collect's rows (frames, missed, SER dispatches, why it stopped). Its variants: `rt-path-one-colour.flag`,
  `rt-path-ds3-lobes.flag`, `rt-path-single.flag`.
- The white furnace (the review's M10, before any run; a Python mirror of the HLSL BSDF, a uniform quadrature of f·cos with
  2 000 000 directions, scripts in `evidence/I-0149/artifacts/furnace`, their outputs not saved): with RR's EnvBRDFApprox2 as the lobe's albedo, a dielectric
  (F0 0.04, white albedo) reflects 0.998 to 1.014 of the light, but a metal (F0 1) with roughness 0.8 to 1 reflects 0.94 at normal
  incidence and 1.11 to 1.26 at μ = 0.2: the fit is up to 25 % off this lobe's own single-scattering albedo there, and the
  compensation 1 / E_ss creates light. Replaced by a 16 x 16 table of this lobe's own albedo (S and Schlick's W, VNDF Monte Carlo,
  400 000 samples a cell), the diffuse share 1 − E·MS.
- Checked: dxc compiles every entry it touches; clangd without errors on the C++ units but the generated shader headers; the
  module's build with its unit tests (`build-t1b`, before the table: 186 PASS, 0 FAIL; `build-t1c` with it, `build-t1d` with the step review's fixes: each 186 PASS, 0 FAIL).

### T1's step review (a fresh Opus, 2026-12-04, `6a92a967c..bbea16ed1`, native/): 2 high, 4 medium, 5 low

- **H1** a stale `rt_path_drawn_now_` skipped the menu views' sun pass (they light before the main view): fixed, the hooks read
  `RtPathDrawn()` and `RtPathAsked()`, the main view alone.
- **H2** the plan key (bit 36, asked) did not decide the GI's graph pass, so a missed frame after drawn ones (or the reverse) would
  throw in the frame graph's executor: fixed, the GI is skipped on every asked frame; a missed one draws the sun's pass and `pt`
  without the GI and is judged unserved.
- **M1** a refused compose pipeline left a frame with no direct light, judged served: fixed, kinds 16 to 18 are made in MakePath
  before the frame commits; a compose failure is judged unserved (H2's rule).
- **M2** `path_ser` was in SER's one library and state object (a failure of it turned SER off with the flag off): fixed, its own
  library (`rt_path_ser.dxil.h`) and state object, made in MakePath on the first integrator frame SER reorders; a refusal is latched,
  the paths drawn by the pixel shader, journalled (`native_rt_path_state`'s `ser_refused`); SER's own library is main's again.
- **M3** a shading normal facing from the eye took no light: fixed, bent toward the eye (N·V 0.01, `PathFaceEye`) at the pixel and at
  every hit; the DS3-lobes control keeps GB0's normal (today's chain's).
- **M4** (a) RR's hit distance: now from the surface to the hit (the ray leaves moved toward the eye), far for a miss, as trace_hit's;
  0 where the specular draw goes under the surface (trace_hit's rule under rt-spec-horizon.flag; its default takes the mirror
  direction). (b) a diffuse draw under the geometric surface at a hit ends the path with the cache's answer over the diffuse lobe's
  probability (PathFrom's rule); at the pixel it brings nothing (no hit record there). (c) the GI's diagnostic bits passed to the
  integrator's rays. (d) not a defect: D-0308 never puts the occlusion term at the PT level (RtAoFrame); only `rt-ao.flag`'s test tool
  does, and the integrator, whose every source has its traced shadow, leaves it out (D-0308's PT rule).
- **L1** PathPixel's early return unsanitised: fixed in PathStore. **L5** the plan key's comment: fixed. **L2** fixed: a run without
  rays and the variants without `rt-path.flag` are journalled (`native_rt_path` refused). **L3** fixed: the reflections' pass off turns
  the integrator off (FailRtPath), so no frame is asked and never drawn. **L4** (the occlusion term and ReSTIR's buffers kept on drawn
  frames) open, small: T2's cost measure says whether it matters.
### The re-review (a fresh Opus, 2026-12-04, `bdd1949d3..0aa08510e`, native/): 0 high, 4 medium, 6 low

- M2, L3 held; M3 held but L-3. **M-A** a frame whose paths were drawn but whose compose did not run (the local lights' pass refused)
  was judged served and counted nowhere: fixed, `RtPathServed()` (drawn and composed, else missed and unserved) at the GI's hook.
  **M-B** a first hit without its records or material gave RR a hit distance (0 or t) where trace_hit writes far: fixed. **M-C** the
  cache's answer weighed by the albedo at the last vertex but by the diffuse share at a horizon end: fixed, the diffuse share (1 − E·MS)
  at both (the BSDF's energy; PathFrom keeps the albedo alone). **M-D** SER's library not shown byte for byte main's: the integrator's
  code was left out of it; its bytes were shown main's after the fourth and fifth reviews (below).
- **L-1** the variants alone in a run without rays: journalled with their flags. **L-2** a path_ser refusal before a MakePath throw:
  journalled. **L-3** GB0's normal turning the pixel's plane from the eye: the plane faces the eye for the integrator. **L-4** path_ser's
  state object made on the render thread at the first SER frame: its making time journalled (`ser_make_ms`), not warmed. **L-5** the row's
  buffer 576. **L-6** `rt-path.flag` with `rt-ao.flag` refused (D-0308's PT rule).
- These fixes: build `build-t1f` 186 PASS, 0 FAIL; not run.

### The third review (a fresh Opus, 2026-12-04, `0aa08510e..fb4a7281c`, native/): 0 high, 4 medium, 2 low

- **M1** the integrator covers the pixels whose G-buffer stencil bit 0x08 today's specular, RR distance and sun shadow leave alone
  (kinds 16 to 18 take no stencil test): **open**, an unmeasured departure; T2 settles it with a paired capture (the bit's pixels
  with and without the integrator), then gates it on the bit or records it as deliberate.
- **M2** the flag-off programmes are not main's bytes while the comments said « as before »: the comments now say what differs (the
  Reflect block's 32 bytes at its end, SER's define); no byte comparison is in evidence. **M3** `ser_make_ms` timed more than the
  state object and was lost when MakePath threw: timed inside MakePath, around the state object alone, on both outcomes. **M4** the
  share variants and the hit's sun witness bits did nothing in the integrator: a share variant now turns the integrator's own path
  off (no GI: its diffuse path; no specular: its specular path; the sources kept, as today's variants keep them), and PathDirect
  takes the hit's sun factor as HitLight does (`PathSunMask`).
- **L1** a compose failure was not counted as a local-lights miss: EncodeRtLights now returns the compose's result on an integrator
  frame (cause 8 set, the miss counted). **L2** the `env_regions` pass did not declare the integrator's GB2 read: declared when
  asked (its scratch targets are RtReflections' own, outside the frame graph as the GI's).
- The third review's fixes: build `build-t1h` 186 PASS, 0 FAIL (`build-t1g` before L1); not run.

### The fourth review (a fresh Opus, 2026-12-04, `fb4a7281c..66195bf14`, native/): 0 high, 4 medium, 4 low

- **M1** in single-path mode a share variant dropped the whole draw, and with it the other lobe's estimate through it: the draw is
  followed with the variant's lobe weight zeroed. **M2** the baked ambient's variant (GB4's in pass 0) left the integrator's bounce
  in: it now takes it out, as it takes the GI's. **M4** SER's own library was not main's bytes: it was made to declare main's Reflect
  block and include none of rt_path.hlsli; compiled from main (`6a92a967c`) and from the branch by the same dxc line,
  `rt_reflect_ser.dxil.h` was byte for byte main's and the launcher's (`evidence/I-0149/artifacts/sercmp/`, SHA-256 3d6b7f5d...); the
  fifth review widened this to every programme (below). **L1** the timing included the shader table: taken right after
  CreateStateObject. These fixes: build `build-t1i` 186 PASS, 0 FAIL, run in the third slot (below).
- **M3**, left with its reason: the GI's diagnostic and hit bits reach the integrator's specular path too, where today's RR frames give
  trace_hit only GiSkipAlpha. The integrator is one light transport: after its first vertex a specular path continues through the
  same BSDF and hits as a diffuse one, so the witness bits act on all of it; a share comparison between the two chains under a hit
  bit is not one T2 plans (T2 compares the chains with no bit; the bits compare a chain with itself). **L2**, stated: under the
  no-specular variant (two paths) RR's specular hit distance is 0 where today's chain still traces it (a variant run's guide only).
  **L3**: answered by the fifth review's M2 (below). **L4**, left: the hook in lane A's EncodeRtLights is two lines (the compose in `pt`'s place and its
  result in `drawn`); lane A's thread told (2026-12-04 21:40).

### The fifth review (a fresh Opus, 2026-12-04, `66195bf14..8bfc1635e`, native/): 0 high, 2 medium, 3 low

- **M1** with the flag off, every rt_reflect programme but SER's declared the 864-byte block, so their DXIL was not main's: only the
  integrator's four builds (path_trace, path_compose, path_distance, path_ser's library) now define `RT_PATH_ROWS`, which alone
  declares the `path` rows and includes rt_path.hlsli; SER's line is main's again. Build `build-t1j`: its 224 shader headers that
  main's launcher build also has are byte for byte the launcher's (`sercmp/build-t1j-vs-launcher.txt`; the launcher's SER library
  equals one compiled from `6a92a967c`, `sercmp/hashes.txt`), the four integrator headers new. Flag off, the programmes are main's.
- **M2** `rt-gi-no-glossy` did nothing in the integrator: the first hit's specular term is taken out of the diffuse estimate under
  it (the GI's first hit's glossy, HitRadiance's rule). **L3** the sky's test tool (`rt-sky-diffuse-x*`) scaled a single-path
  draw's specular estimate too: the first leg's sky is scaled in the diffuse estimate alone. **L1** a comment named the wrong
  readers of `path`: fixed. **L2** a refusal before CreateStateObject was timed as its making: `ser_make_ms` stays -1 there.
- These fixes: build `build-t1j` 186 PASS, 0 FAIL; not run.

### The sixth review (a fresh Opus, 2026-12-04, `8bfc1635e..557b94fee`, native/): 0 high, 0 medium, 2 low

- **L1** a comment said path_compose and path_distance were in every rt_reflect build: now the integrator's alone. **L2** a comment
  claimed the sky's tool never reaches a specular estimate, where a later diffuse leg's sky is scaled in both (as PathFrom does in
  trace_hit and the GI, kept for parity): the comment now says so. Comments only; build `build-t1k` 186 PASS, 0 FAIL, its 224 shared shader headers the launcher's again (`sercmp/build-t1k-vs-launcher.txt`).

### T1's first slot (2026-12-04, 19:40 to 20:02 Paris, build-t1d, `Run-I149T1.ps1`)

- Runs (`evidence/I-0066/artifacts/i149-t1-<arm>-<view>-gi`, log `evidence/I-0149/artifacts/runs-t1.log`): arms base, pathds3
  (`rt-path-ds3-lobes`), path (decision 1 (b)) at Firelink's chair (m40chair) and Anor Londo's hall (m37hall), 1280x720, -Still,
  rt-fill-traced and rt-cover-shadowed in every arm. pathone and m30 not run (time). The first pathds3 and path launches were refused by
  Run-StartupTrace's EffectFlags pattern (the rt-path flags missing): added to the pattern and to its stale-flag list, rerun.
- Observed: six runs, no fault or crash dump, restoration by hash ok; four exit 0, the two base runs closed by the controller
  (exit 0xD3126612, `closed` 1, about 22 s longer). `native_rt_path` on (flags 2 and 0); its state rows: every
  asked frame drawn, `missed` 0, as many SER dispatches as frames (pathds3 m40chair 2874 at call 3000, path m40chair 3477, m37hall
  3041 each at call 3600).
- H5's control (the last world picture of each run, sheets `evidence/I-0149/artifacts/t1/sheet-m40chair.png`, `sheet-m37hall.png`,
  base | pathds3 | path): mean luma (0-255) m40chair 30.49 | 29.18 | 32.64, m37hall 40.92 | 39.87 | 41.08; mean absolute difference to
  base 5.05 and 9.25 (pathds3), 5.46 and 10.49 (path), against 4.1 to 14.6 between a run's own successive pictures at the chair (at
  the hall base's own last pair differs by 0.95: the hall's 9.25 was a real difference, the step review's M3 defect, not noise). By
  eye: pathds3 close to today's picture at the chair; path (b) adds a glossy specular on the floors and doors and,
  at the chair, a bright grazing highlight on the right-hand wall by the candle, to judge at T2 (decision 1, M3, the specular colour as F0).
- Native frames: base 6170 and 6311 (runs about 22 s longer, closed by the controller), pathds3 4720 and 5085, path 5109 and 5102;
  with the same ending (the second slot's High Wall) base 4696, path 4650, pathds3 4663 (about 1 % apart). Nothing about cost follows
  from frame counts; H3 stays open.

### T1's second slot (2026-12-04, 20:25 to 20:41 Paris, build-t1e: the step review's fixes, `Run-I149T1b.ps1`, `Run-I149T1c.ps1`)

- Runs: pathds3 and pathone at the chair and the hall, base, path and pathds3 at the High Wall's bonfire (m30, no teleport); pathds3
  at the chair again under `i149-t1e-` (the runner refuses an existing label; the first slot's pathds3 hall run renamed
  `i149-t1-pathds3-m37hall-gi-slot1` before it). Seven runs (an eighth launch refused, « Run exists »), no fault; every asked frame drawn (`missed` 0), all through
  path_ser's own state object (dispatches = frames, `ser_refused` empty).
- H5 after M3 (each run's last world picture, sheets `t1/sheet2-<view>.png`): pathds3 against base, mean luma 28.95 / 30.49 (chair),
  40.51 / 40.92 (hall), 63.70 / 64.64 (High Wall), mean absolute difference 2.59, 1.60, 3.30 (about half the first slot's at the
  chair, a sixth at the hall). Closer than before M3; still whole pictures at different frames, not H5's direct light within a
  measured noise (DESIGN §7: T2). pathone (decision 1 (c), the light's diffuse colour on the specular): 31.63
  (chair) and 60.44 (hall, +48 %: the hall's floor and doors read as polished metal). path (b) at the High Wall 68.15 (+5 %, a brighter
  wet floor by the bonfire). The m30 views are not framed alike (no teleport: the camera's start differs a little).
### T1's third slot (2026-12-04, 21:35 to 21:39 Paris, build-t1i, `Run-I149T1d.ps1`)

- Runs `i149-t1i-pathds3-m40chair-gi` and `i149-t1i-path-m40chair-gi`: exit 0, no fault, restoration ok, `missed` 0, every frame
  through path_ser; but 1467 and 1705 `graph_barrier_mismatch` rows (the frame plan refused on integrator frames: the final
  review's H1, a regression of the third review's L2 fix; none in the earlier slots). **`ser_make_ms` 6506.5 and 6473.1**: path_ser's state object takes about 6.5 s to make, on the render thread at the
  first integrator frame (a stall then; to move off the render thread or before the first frame, T2 or T5).
- Pictures (`t1/sheet3-m40chair.png`: base, pathds3 t1e | pathds3 t1i, path t1i): luma 30.49 base, 29.91 pathds3 (−2 %), 32.87 path
  (+8 %); the pose and framing differ between slots by more than the arms do (pathds3 t1e against t1i 6.03 mean absolute difference),
  so the slots' differences are not compared. The bright grazing highlight on the right-hand wall at the chair stays in path (T2).

### T1's merge (2026-12-04)

- Optimisation pass, read: the integrator's frame takes the frame's cached uploads (UploadRtRegions and UploadRtLights return the
  frame's copy), its passes run once a frame, its scratch targets per slot; nothing duplicated found. Flag off, nothing to judge by eye
  (every programme main's byte for byte, above); the flag's sheets in `t1/` (H4 at T2).

- Merged into `main` as `cb7a3e083` (2026-12-04 23:18 Paris); the launcher rebuilt from it (186 PASS, 0 FAIL,
  `build-main-cb7a3e083.log`); the start check `start-cb7a3e083` (23:31 to 23:32 Paris, flag off) passed, restored by hash. The disk
  rotation stopped at once, 0 GB deleted (lane A's run had started DS3; 327.9 GB free): left for the next merge.

### Reviews at the merge

- **The final review** (a fresh Opus, xhigh, 2026-12-04, `main...41c271017`): 1 high, 4 medium, 6 low.
  - **H1** the `env_regions` pass declared the depth twice on integrator frames (DuplicateUse): the frame plan refused there, the
    executor and the shadow's check lost (the third slot's rows above): fixed, GB2's read alone; build `build-t1l`, run at the chair
    (2026-12-04 22:30 to 22:33 Paris, `Run-I149T1e.ps1`, `Run-I149T1f.ps1`): `i149-t1l2-path-m40chair-gi` exit 0,
    `graph_barrier_mismatch` 0, `missed` 0, `ser_make_ms` 6353.3. Its first launch (`i149-t1l-path-m40chair-gi`) faulted at the start,
    before any native frame (0xC0000005 in `effect_draw.cpp` ClearRtv from DS3's thread FUN_140EDAAE0, the window not placed):
    I-0100 RESULT §5's intermittent start-up fault, its second sighting (the first 2026-10-26), T1's code not reached; I-0100 asks
    for an RCA if it recurs: told to the coordinator.
  - **M1** kinds 16 to 18 take no stencil test (bit 0x08): open, T2's paired capture (as the third review's M1).
  - **M2** the integrator shaded the sun along `frame.sun` where DS3 shades each set's light 0 (Vec_0): fixed, shaded along Vec_0,
    frame.sun's cone for the shadow ray alone (pass 1's rule).
  - **M3** translucency and GB1.z's baked sun mask not carried (DESIGN's M4, M5): open, listed below; translucency T6's, GB1.z judged
    on T2's interior sheet.
  - **M4** the white furnace not shown for the table that ships: `furnace/furnace3.py` (the table read from rt_path.hlsli, its
    bilinear lookup, E_true by VNDF sampling; `furnace3.txt`): metal (F0 1) at most 1.010, mean 0.9999; F0 0.5 at most 0.888; a white
    dielectric (F0 0.04, albedo 1) at most 1.034, 5 of 1521 points above 1.01, all at N·V 0.05; the excess is the table's
    interpolation error (the lookup below the true albedo between nodes, at grazing and roughness 0.05 to 0.15), not sampling noise.
    Mapping N·V to the table's own first node (μ 0.02) does not remove it (`furnace3b.py`, `furnace3b.txt`: 1.021 at most on a finer
    grid there): the table's
    roughness axis is too coarse where α = r² bends. Open, the furnace criterion unmet at grazing by at most 3.4 % behind the flag:
    a table on α, finer near grazing, at T2.
  - **L1** the hooks' count understated: stated as they are (above). **L2** « nothing duplicated » overstated: PathLightSphere, Stop,
    Aim and Seen twin RtLight's (another constant read), the three passes upload the same 1024-byte constants, ReSTIR's buffers kept
    on drawn frames (the step review's L4): left for T2's cost measure. **L3** path_ser's 6.5 s making on the render thread: open
    (before the flag is a default). **L4** the GI's bits on the integrator's specular: left (the fourth review's M3). **L5** stale
    records: STATE, status.json, this RESULT's Evidence and Artifacts, rewritten. **L6** `rt-path.flag` accepted while RR does not
    denoise draws nothing (RtPathFrame gates on `rr_now_`): the state row's `frames` 0 shows it; a reason row left for T2.
- **The step review of these fixes** (a fresh Opus, `41c271017..5c1f1eee2`, native/): 0 high, 3 medium, 3 low. **M1** Vec_0 was
  normalised where DS3 takes dot(Vec_0, N) as it is, and a zero Vec_0 fell back to frame.sun: its length now scales the sun, a zero
  Vec_0 no sun. **M2** the shadow direction lost its plane gate: gated as HitLight's (`dot(toward, geometric) > 0`). **M3** the
  furnace criterion unmet at grazing: open, as M4 above. **L1** M4's « noise » restated (the table's error). **L2** the ds3-lobes
  control reads the pixel's plane before it is turned toward the eye: answered by the next review's M2 (the test dropped). **L3** integrator frames still make and hold SER's scratch and gate path_ser on SER's
  state object: left for T2's cost measure, with the final review's L2. These fixes: build `build-t1m` 186 PASS, 0 FAIL, its 224 shared shader headers the launcher's (`sercmp/build-t1m-vs-launcher.txt`); not run (the shading change is flag-on only).
- **Its fixes' step review** (a fresh Opus, `fd3e08cc4..83d6b19a4`, native/): 0 high, 2 medium, 1 low. **M1** PathBsdf's own plane
  test fell on Vec_0, which neither DS3 nor HitLight test: the plane tested on the shadow direction alone. **M2** the ds3-lobes
  control's pixel sun had a plane test today's pixel sun (rt_shadow.hlsl's trace) has not: dropped, so the control matches it (its
  earlier L2 with it). **L1** the specular's scaling by |Vec_0| is the integrator's convention (DS3's is not linear in it): said in
  the comment. These fixes: build `build-t1n` 186 PASS, 0 FAIL, its 224 shared shader headers the launcher's; not run (flag-on shading only).
- **The last step review** (a fresh Opus, `83d6b19a4..210c7cf49`, native/): 1 high, 1 medium, 1 low. **H1** the pixel's sun was
  binary where today's pixel sun lets D-0318's card share through each alpha-tested caster (rt_shadow.hlsl's RtSunFoliage, bits 8
  and 32 by default): the integrator's pixel sun and the ds3-lobes control now take PathPixelSun (FogSunShare, the fog's copy of it,
  with the sun pass's share written into the integrator's constants as RtFogConstants writes it); the sun pass's test bits 1, 2 and
  16 not mirrored, as the fog's. **M1** the pixel's shadow ray gated by the plane where today's pixel sun has none: dropped at the
  pixel, kept at the hits (HitLight's). **L1** |Vec_0|'s value not read in evidence: said in the comment. These fixes: build
  `build-t1o` 186 PASS, 0 FAIL, its 224 shared shader headers the launcher's (`sercmp/build-t1o-vs-launcher.txt`; the launcher's folder
  also holds two headers of 2026-11-09 main no longer builds); not run (flag-on shading only).
- **Its step review** (a fresh Opus, `210c7cf49..cc4cf4fc6`, native/): 0 high, 1 medium, 2 low. **M1** the comment called the
  pixel's sun today's, where the sun pass traces only the stencil bit 0x08's pixels: the departure stated in the code (the final
  review's M1, open for T2). **L1** the caster witness (bit 4) and the split (bit 16) not said unmirrored: said. **L2** the card share's
  formula written twice on the CPU: one helper, `RtSunCardShare` (scene_pass.h), for the fog's and the integrator's constants (a
  one-line change in lane A's file). These fixes: build `build-t1p` 186 PASS, 0 FAIL, its 224 shared shader headers the launcher's, path_trace's
  t1o's byte for byte (`sercmp/build-t1p-vs-launcher.txt`); not run.
- **Its step review** (a fresh Opus, `ca4c00359..b20e0545e`, native/): 0 high, 2 medium, 2 low. **M1** the integrator's pixel sun is
  traced where today's is not (the traced sun pass off for the session or refused on a frame, pass 1 then lighting from the raster
  mask; RtPathFrame not gated on it as the GI is): stated in the code, open for T2 (gate or keep, behind the flag). **M2**
  rt-shadow-witness.flag's 0.5 on surfaces turned from the sun not mirrored: stated. **L1** the one-line change in lane A's
  `RtFogConstants` (the same values through `RtSunCardShare`): kept, an exception recorded here, lane A paused at the merge. **L2**
  the startup row's `foliage_pass` is the sun pass's share, not the fog's and the integrator's under the caster witness: left for
  T2's reason rows. These answers are comments alone (no programme's bytes change); the merged tree's launcher build checks them.
- **The integrity review** (2026-12-04, `main...83d6b19a4` with this RESULT): 1 high (by the rule), 2 medium, 5 low; nothing weakened,
  no scene-specific case, no work cut during a measure. **H1** a unit test changed and unstated: `rt_scene_test.cpp`'s two size asserts
  832 → 864 for the integrator's `path` rows, one assert added (`path` at 832, 32 bytes, zero by default); every offset assert kept.
  **M1** the first slot's noise range was the chair's, applied to the hall: restated (the hall's difference was M3's defect). **M2**
  « 20 % fewer frames in the same run length » false (the base runs closed by the controller, 22 s longer): restated with the High
  Wall's 1 %. **L1** run counts and exit codes: corrected. **L2** the Conclusion's « no crash »: rewritten. **L3** furnace figures
  without output: `furnace3b` saved, the first furnace's marked unsaved. **L4** stale Artifacts: rewritten. **L5** « flag off, every
  programme main's byte for byte » is the shaders' (proven); the C++ flag-off path is inert on reading (the hooks false, bit 36 0, the
  864-byte upload's prefix read), the last flag-off run on build-t1e: the one-minute start check after the merge runs flag off.
