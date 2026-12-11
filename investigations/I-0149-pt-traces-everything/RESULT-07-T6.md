# I-0149 result, part: T6, translucency

One part of [I-0149's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane B): the conclusion, the
evidence, the uncertainty, the artifacts and « Next » stay in the index; the text below is moved unchanged,
but « T6's sheet », written after the split.

## T6, translucency (2026-12-06, lane B, branch `claude/b-i149-t6`, from `main` `542277163`)

- The census before the design ([t6/CENSUS-TRANSLUCENT.md](t6/CENSUS-TRANSLUCENT.md)): 136 G-buffer programmes write GB1.y = 0.1 ×
  GX05 × a vertex colour's green; the files' census (45 356 materials) took that colour as COLOR1, which the programmes confirm (a
  second reading: the vertex programme passes COLOR1 to the pixel's v3.y; Firelink's visible brick, `o329210_brick`, has green 0 on
  every vertex, hence its GB1.y 0; FC_TranslucencyScale 0 without GX05; the objects' candle candidates GX05 5); the runtime GB1.y of T2's and T4's runs gives the witnesses: Firelink's candles (t 0.49,
  thick wax) and the High Wall's banners (t 0.098, cloth back-lit by the sun); m37's hall 0; the faces about 0, so skin is T6c's SSS,
  not translucency.
- The design (DESIGN §5.2, rewritten): DS3's sun back-light made a transmission lobe of the BSDF on the far side of the pixel's plane
  g, (10 t / π) sat(l·−v)^32 b² |N·l| A S(v), its albedo τ 0.589 t at N·v 1 and at most (20/33) t, the diffuse reflection × (1 −
  (20/33) t) wherever it is evaluated or drawn; g decides the side everywhere, N only the cosines; the far side's rays from
  PathFarSide's point (a probe along −g: the back face of the pixel's own solid met within 1 m, its exit point; else just past the
  sheet); NEE through it shadowed (DS3's is not), the local lights' wrapped diffuse and back-light under option b; a third lobe in
  the paths (a Phong-32 draw about −v); the control `rt-path-ds3-lobes` DS3's terms with t, unshadowed, its paths with t 0; three test
  tools (path[0].w 512 `rt-path-no-translucency`, 1024 `rt-path-translucency-open`, 2048 `rt-path-translucency-diffuse`, refused
  together with the control or open/diffuse with no-translucency). T6b (the hits' t: GX05, the family rule, the colour's green,
  PathFarSide at a hit, HitLight under the control) and T6c (skin's traced subsurface) after it; **the default switch waits for T6b**.
- The design review (a fresh Opus, before the code's first build): 1 high, 6 medium, 7 low, its reading of the DXBC confirmed (the
  back-light takes r6.x alone, unshadowed, no (1 − F0)); every finding answered in the design and the code (DESIGN §5.2's table:
  H1 the probe and the solids, M1 the plane deciding the side, M3 the three lobes' probabilities and PathReflectShare, M4 the control
  with t 0 on its paths, M5 the census written, M6 the default after T6b).
- The code (T6a, `4e76836f0`): `rt_path.hlsli` (PathTransmit, PathTransmitSun, PathTransmitSample and Pdf, PathReflectShare,
  PathFarSide, the third lobe in PathBsdf, PathLobeWeights, PathPdf and PathSample, the sun's and the local lights' NEE, PathDirectDs3,
  PathArrive and PathFollow from the far side), `rt_reflect.hlsl` (RtFirstInstance; TraceSurface's `only`), `rt_scene.h`
  and `20_startup_phases.inc` (the three flags and their refusals), Run-StartupTrace's flag list. The shader library compiled clean
  with dxc 10.0.28000.0 (lib_6_9) for every entry before each build; `build-t6a1`, `build-t6a2` (the first step review's answers), `build-t6a3` (the second's), `build-t6a4` (the third's), `build-t6a5` (the fourth's).
- The lobe's furnace through the shader's sampler (`t6/furnace_t6.py`, `evidence/I-0149/artifacts/t6/furnace_t6.txt`): τ / t
  0.5882 at N·v 1 against `lobe.txt`'s 0.5893 (the Phong-32 draw and its density unbiased within the Monte Carlo's noise); the
  Lambertian variant 0.6061 = 20/33 at every view (N = g). A tilted N checked apart (a scratch Monte Carlo, not kept): the folded
  Lambertian draw of the first review's answer gave 0.970, 0.883 and 0.750 of the exact integral at 20°, 40° and 60°, the bias the
  second review found (its M-a below).
- The slots' runner `Run-I149T6.ps1` (blocks S: chain, pt0, pt, ptopen; S2: ptdiff, ptds3; G: the cost pair ptgpu0, ptgpu at m30,
  the whole PC, two repeats; `m40chair` and `m30`, `-Still`, borderless, GB1.y pictures) and the sheets' reader `Analyse-T6.py` (the
  display's mean inside the GB1.y > 0 mask and whole, the crops and wholes side by side).

### T6a's step review (a fresh Opus, 2026-12-06, `d0a334332..59d132ab9`, native/ and the runner): 0 high, 4 medium, 7 low

- **M1** (the control's chosen local light shadowed from the eye's side where RtRayOrigin moves a back-lit translucent surface's ray
  to the light's side: the control off `pt` at a candle): its ray now from RtRayOrigin's side (the shading normal, the light's side,
  the offset frame.offset.x + frame.offset.y × distance).
- **M2** (the sun's lobe on the unit L0 where DS3's power takes Vec_0 as the set gives it): PathTransmitSun, dp3_sat(Vec_0, −V)^32
  with Vec_0 as given, its colour unscaled, the cosine on the unit direction; equal at |Vec_0| 1 (its length never read in
  evidence: T1's L1).
- **M3** (the Lambertian test lobe drawn about −N, its draws in front of the plane lost where N and g differ: biased low): first
  answered by a fold (a draw with g·l > 0 mirrored in g), wrong (the second review's M-a); its final answer there.
- **M4** (the probe's exit point taken from any solid's back face: a sheet against a board would let the light beyond the board
  through): the exit only where the back face is the pixel's own instance's (a first ray from the eye's side through the pixel
  names it, `met_instance`).
- **L1** option b's local back-light gated by the plane (g·l < 0); **L2** the translucency tools refused with the control; **L3** the
  comments' 20/33 and 3.5 %; **L5** a translucent vertex whose Vec_0 is behind its plane never takes the sun's reflection; **L7** the
  runner refuses an unknown `-Arms` name and logs no ERROR on a dry run. Left: **L4** (the probe through TraceSurface, a material
  read per probe: the facing needs the vertex normal as RtMaterialAt decides it; its cost measured in block G) and **L6**
  (PATH_THICK_MOST 1 m a chosen bound: a solid deeper than that keeps its far side's rays just past its face, its own back occluding
  them; under `open` unshadowed as DS3).

### T6a's second step review (a fresh Opus, 2026-12-06, `ec79c7f15..3caab69a8`): 0 high, 2 medium, 3 low

- **M-a** (the Lambertian lobe's value |N·l| on the whole far side, its draw about −N never reaching the wedge g·l < 0 < N·l where
  the bump tilts N: about 6.7 % of its energy missed by the paths at 30°, NEE still adding it): its value max(−N·l, 0), the cosine
  draw's own support, draws on the eye's side lost (value zero there: no bias); the fold removed; its energy (20/33) t where N = g,
  less where N tilts (rt_scene.h's comment says so).
- **M-b** (the probe's first hit another instance's back face or a front face inside the solid: the far side's rays then from inside
  the pixel's own solid; the own-instance ray missing where the ray geometry lies past its 2 offsets): the probe commits only the
  pixel's own instance's candidates (TraceSurface's `only`), the bare ray reaches 8 offsets past the pixel, and where it meets
  nothing the probe takes any instance's back face (the first rule); the comment narrowed (a sheet on a board of its own instance
  still exits past the board).
- **L-a** (L5's guard unreachable in T6a): named T6b's in its comment. **L-b** (the Lambertian sun no longer scaled by |Vec_0|):
  scaled as the sun's reflection. **L-c** (a full material read and a reorder to name the instance): `RtFirstInstance`, a bare ray
  with TraceSurface's candidate rules; `met_instance` removed. Answered in `5d49ede5d`, compiled clean (dxc 10.0.28000.0, every
  entry).

### T6a's third step review (a fresh Opus, 2026-12-06, `3caab69a8..5d49ede5d`): 1 high, 0 medium, 2 low

- **H1** (the probe's `only` filter on non-opaque candidates alone: the bottom levels are built opaque, so every ordinary instance's
  triangle was committed by the hardware unseen, the probe still meeting a wick, a holder or a fused candle, and with the instance
  check of the first answer removed a foreign back face lent its exit): under `only` the ray makes every triangle a candidate
  (RAY_FLAG_FORCE_NON_OPAQUE, as FogGroundDistance), other instances passed, the instance's triangles beyond its records committed.
- **L1** (the Lambertian's header comment and DESIGN item 6 still |N·l|): rewritten. **L2** (the instance named from the pixel's
  origin, one offset before the depth, so ray geometry standing further before it was passed): named from the eye, up to r + 8
  offsets. Answered in `fa67a3805`, compiled clean; `build-t6a4`; a fourth step review on it.

### T6a's fourth step review (a fresh Opus, 2026-12-06, `5d49ede5d..fa67a3805`): 0 high, 1 medium, 3 low

- **M1** (the instance named by the first surface from the eye: an occluder the raster did not draw at the pixel, a near-plane
  clip, a dithered fade, an alpha texel kept at another mip, named instead of the candle, the probe then missing its exit): the bare
  ray over the pixel's distance r plus or minus 8 offsets only. **L1** (DESIGN item 2 silent on the instance rule): rewritten. **L2** (RESULT
  short of the third review): written in `ff47c5fbf`. **L3** (a sheet on a board of its own instance exits past the board): a known
  limit, stated in the code and DESIGN. Answered in the commit after `da9230c51`, compiled clean; `build-t6a5`; a fifth step review on it.

### T6a's fifth step review (a fresh Opus, 2026-12-06, `fa67a3805..650cb9150`): 0 high, 0 medium, 4 low

- **L1** (an occluder the raster did not draw, within 8 offsets before the pixel, still named): stated in the code's comment and
  DESIGN as a known limit (conservative: the far side then just past the sheet). **L2** (the code bullet still naming `met_instance`):
  rewritten. **L3** (« depth » where the code centres the window on the distance r): rewritten. **L4** (the census's brick figures and
  byte order from dump outputs not kept): the census says so, those figures the reading's report to rerun before a decision rests on
  them, « mostly » dropped. Documentation only; `build-t6a5` stands for the code (the comment changed after it).

### Block S (2026-12-06, 18:37 to 18:52 Paris, `build-t6a5`, `Run-I149T6.ps1 -Blocks S`, log `runs-t6.log`)

- Eight runs, no error, the witness teleport applied in each. The readings (`Analyse-T6.py`, `evidence/I-0149/artifacts/t6/s/`:
  `readings-t6s.txt`, the sheets, `crop-m30-3000.png`, `crop-m40chair-candles.png`).
- `m30`, the High Wall's yard (the camera still: the GB1.y mask 0.73 to 0.74 % in every arm, the tattered cloth and the palisade
  against the sky): the display's mean inside the mask chain 81.0, pt0 81.1, pt 79.3, ptopen 79.6; whole 72.4 to 72.9. chain and pt0
  read alike, but they differ in every term, so this does not isolate DS3's back-light (the sun is not behind the cloth from this
  view, its lobe a power of 32: little to see either way). pt reads 2 % below pt0, as T6's reflection share would make it (1 − (20/33)
  t, t 0.098: about 6 % off the diffuse, where DS3 adds its back-light on top of an untouched diffuse); the share, the shadowed far
  side and option b's wrap are not separated here (S2's `ptphys` arms: the final review's L6). To show on the sheet.
- `m40chair`, Firelink's candles: the camera moves through the runs (the mask's overlap between arms 0.33 to 0.71 at the last frames,
  the chain's run facing the bonfire), so no mean is compared. At frame 3600 (pt0, pt) the candles' wax glows through with T6
  (inside pt0's mask 175.6 against 202.5, the overlap 0.71), the wax lit through its body by its own flame where pt0 lights its front
  alone (`crop-m40chair-candles.png`); ptopen's frames do not align. A still candle view is still to be made (a runner whose camera
  settles, or a camera lock) before a cost or a sheet for Thomas. The final review recomputed 175.6 and 202.5 and the overlap 0.71
  from the kept pictures (the overlap's reader not kept); 16 % of pt0's mask lies outside pt's at that frame, and option b's wrapped
  diffuse (DESIGN item 1, « Option b's departure ») brightens a translucent vertex as well: « lit through its body by its own flame »
  is an inference, not a measure, until S2's `ptphys` and `ptphys0` at `m40` (the still chair view, not `m40chair`) separate them.

### T6b, the hits (`c9732bb9a`, DESIGN « T6b, the hits »)

- The material records carry t's inputs where the G-buffer programme writes GB1.y (240 bytes: the scale 0.1 × FC_TranslucencyScale
  and COLOR1's element), by a predicate on the programmes' reflection (CENSUS-TRANSLUCENT « The hits' predicate »); RtMaterialAt's
  t; PathArrive's hits take the lobe, their far side probed in their own instance (TraceSurface's `met_instance`, handed in by the
  water's and the crystal's layers too); the control's hits and the RT level read no t. `native_rt_materials` journals
  « translucent », the material records carrying t. Compiled clean (dxc 10.0.28000.0, every entry); `build-t6b1` on `c9732bb9a`,
  `build-t6b2` on `609885a5e`, `build-t6b3` on `936b485a3`, `build-t6b4` (interrupted by lane A's measure, not used) and
  `build-t6b5` on `905229286`, the final code's module (the build's unit tests passed, `rt_scene_test`'s record asserts among them).
  None of the T6b builds has run live (« T6's state » below).

### T6b's first step review (a fresh Opus, 2026-12-06, `0e6eff8f5..c9732bb9a`): 0 high, 1 medium, 7 low

- **M1** (the predicate « reads COLOR1's y » misses the writers whose GB1.y does not read it: HairIbl2 writes the bare constant,
  Veill_Curtain a generated factor): HairIbl2's constant form added (the record's scale with no colour format); Veill_Curtain named.
- **L1** (the counter counted slices without a material record): counted after `out.material`. **L2** (DESIGN « T6b » written before
  the code): rewritten as built (`44419e9ec`). **L3** (the test's comment still 224 bytes): `sizeof`, 240. **L4** (the colour
  helper's comment above the wrong function): moved. **L5** (a first hit handed in by the water's or the crystal's layer probed in
  any instance): their `met_instance` handed in. **L6** (COLOR1 taken without the vertex programme passing it): the vertex programme's
  COLOR1 required. **L7** (a forward slice's own flag where its class decides): `forward_class`. Answered in `609885a5e`.

### T6b's second step review (a fresh Opus, 2026-12-06, `c9732bb9a..609885a5e`): 0 high, 2 medium, 3 low

- **M1** (Veill_Curtain, with no COLOR1 at all, took the constant form, hidden only by its slices having no material record, and
  the record copied t without the material flag): the constant form needs COLOR1 declared by the pixel programme (HairIbl2 reads
  its z and w; Veill_Curtain has none); a slice without a material record resets its t, and the record copies t for a material only.
- **M2** (the vertex programme's COLOR1 accepted without its y read or its output, and the copy read for DOL and TrIbl alone): the
  394 vertex programmes of the 136 bodies read (CENSUS-TRANSLUCENT « The hits' predicate »): 362 copy COLOR1.y straight, 20 have
  none (Veill_Curtain), 12 PN forms pass none; the predicate now asks COLOR1's y read and COLOR1 written by the vertex programme.
- **L1** (the water interaction floor's GB1.y not named): named, no t (no FC_TranslucencyScale). **L2** (the comment's « v3.y » and
  family list): rewritten as COLOR1.y, the list examples. **L3** (no test of the record's t): the Materials test's records, the
  green form's scale and element on the material slice, none on the slice without a material; RtMaterialAt's two branches not read
  back on the GPU (the probe's answers carry no t), checked by reading. Answered in `936b485a3`, `build-t6b3`; a third step review on it.

### T6b's third step review (a fresh Opus, 2026-12-06, `609885a5e..936b485a3`): 0 high, 1 medium, 4 low

- **M1** (the PN forms said excluded, yet the native reads the flat recipe's programmes and the tessellation stages were not read):
  the PN bodies' hull and domain programmes read (CENSUS-TRANSLUCENT « The hits' predicate », `PnColour1.py`): COLOR1 copied
  straight through the hull and interpolated by the patch's barycentrics in the domain, so a PN slice's GB1.y is the flat form's;
  the code, the census, DESIGN and this record say the flat recipe is read and a PN slice takes its t.
- **L1** (HairSSSIbl_Bloody_Cm's vertex programme not among the 394, the list without a generator): named (no vertex programme of its
  own: the recipe's, if any, read; none: no t); `MakeVertexList.py` added, its list equal to the kept one; `VertexColour1.py` lists
  a mixed form's programmes too. **L2** (the test's offset 0, the default): 4, asserted. **L3** (the vertex output by semantic only):
  COLOR1's y declared asked. **L4** (a comment moved onto the new line): put back. Answered in `b7f303376`; a fourth step review on it.

### T6b's fourth step review (a fresh Opus, 2026-12-06, `936b485a3..b7f303376`): 0 high, 1 medium, 4 low

- **M1** (`PnColour1.py` read only the domain's last line and took any `mov` for the hull's copy): it now checks the vertex copy
  (one identity `mov`, nothing else writing that output), the hull's (the same, into the register the domain reads) and the
  domain's whole chain (three terms of three distinct control points, each weighted by a distinct vDomain component), printing
  FAIL otherwise; every check passed (`tess-colour1.txt`). The census's conclusion unchanged (the reviewer read the 11 listings).
- **L1** (HairSSSIbl_Bloody_Cm described as lent a vertex programme): no vertex programme by the recipe's name, so no G-buffer
  record and no t; no material of the census uses it. **L2** (« writes » where the code checks the declared y): reworded, the write
  shown in all 362. **L3** (the 12 PN vertex forms' TEXCOORD6 copy without a kept output): `PnColour1.py` reports every PN vertex
  listing. **L4** (« eleven bodies »): ten bodies and Slime's displacement form. Comments, documentation and an evidence tool:
  no change to the module's code, so no fifth step review; the final review reads the whole branch.

### Slot 2 and the cost G (2026-12-07, 00:50 to 01:20 and 01:21 to 01:28 Paris, `build-t6b7`, the final tree `d978ea5b7`)

- `Run-I149T6.ps1 -Blocks S,S2 -Tag b -Views m40,m30`, then `-Blocks G -Tag b`, on Thomas's « Go T6 » (00:21) and the coordinator's
  slot; log `runs-t6.log`, runs `evidence/I-0066/artifacts/i149-t6sbr1-*`, `i149-t6s2br1-*`, `i149-t6gbr1-*`, `i149-t6gbr2-*`. 19 runs
  exit 0, the chain at `m40` 0xD3126612 (the controller closing the game, I-0124's code; its world reached late, its first picture a
  loading screen), none with a fault row, all restored by hash (the integrity review's F1); every integrator arm journals `native_rt_path` on with its expected flags and
  its last two state rows on, frames growing, nothing left to the chain (the runner's check, `PATH` lines in the log; those rows end at
  call 2400 to 3000, the pictures read run to 3900: the integrator on after the last row inferred, the integrity review's F5). T6b's tree
  live: `native_rt_materials` journals « translucent » 948 slices at Firelink (of 1,269) and 2,580 at the High Wall (of 4,729): the
  material records carrying t's inputs (a scale; the vertices' green may still be 0, as Firelink's brick).
- The readings (`Analyse-T6.py`, now leaving out a loading screen: the chain's frame 3900 at `m40`; `evidence/I-0149/artifacts/t6/s2b/`,
  `readings-t6sb.txt`, `readings-t6s2b.txt`, the sheets; `s/sheet-t6sb-m40-3900.png` is stale, made before the loading screen's
  exclusion, its chain panel that screen: no frame is common to chain (4200 to 5100) and pt (to 3900) at `m40`, so no still shows the
  two together and their means come from different frames of the same still view, the mask overlapping 0.92 between them, as
  within one run: the integrity review's F2). The display's mean on 255 inside the GB1.y mask / whole picture, one repeat:
  - `m40`, the save's bonfire view (the mask 4.77 %: the candle wall and floor pieces near the bonfire; the camera still, each arm's
    frames within 0.8 inside): chain 64.9 / 40.7, pt0 62.9 / 38.9, **pt 64.9 / 40.7**, ptopen 64.5 / 40.6, ptdiff 65.0 / 40.7, the
    control ptds3 65.0 / 40.4, ptphys 64.0 / 39.6, ptphys0 64.6 / 39.3. Read: with T6 the integrator gives DS3's chain at this view
    (pt = chain to 0.1, inside and whole), where without it (pt0) it is 3 % darker inside and 4 % whole; the control is within 0.2 %
    of the chain inside (H5 holds on the mask here). Under option a T6 changes little (ptphys against ptphys0: −0.6 inside, +0.3
    whole, their frames' ranges just touching): the gain under option b is mostly its wrapped diffuse (DS3's own local light with t,
    at the pixel and at the hits: the whole picture moves more than the mask), not the transmission. The back-light's shadow ray
    changes 0.4 inside (ptopen).
  - `m30`, the High Wall's yard (the mask 0.73 %, the banners): inside 79.8 to 82.3 across the arms, but each arm's frames span about 71
    to 91 inside (the cloth moves, the clouds pass): nothing read at this view from one repeat.
- The cost (block G, `m30` alone, the High Wall's yard, 0.73 % translucent pixels; the candles' view not measured; the whole PC, two repeats, the frame-weighted mean of the `native_rt_gpu` windows after the first): the GPU
  frame 19,219 and 19,204 µs without T6 (`ptgpu0`), 20,251 and 20,052 µs with it (`ptgpu`): **+1.03 and +0.85 ms**, all of it in
  `rt_reflect` (+1.05, +0.93 ms), the integrator's zone; the other zones within about 0.1 ms (`rt_fog` 0.104 once). Both arms carry the 240-byte table (L8 of the
  second pass). Not split between the far side's eager probes (every translucent pixel and hit), the hits' t reads and the third lobe.

### T6's state (2026-12-07): code-complete, run; its sheet and departures open

- DESIGN « Its exit » asks for the sheets; a first one from the kept pictures since (« T6's sheet » below). T6 is code-complete (T6a and T6b written, step-reviewed, compiled, unit
  tested) and ran on its final tree (slot 2 and G above): DS3's look at the candles' view, a cost of about 1 ms at the High Wall's yard (the candles' view unmeasured); not shown to Thomas. T6c deferred (DESIGN « T6c, what it would change »: the coordinator on Thomas's delegation for the night,
  19:41 Paris, confirmed by Thomas 00:23, D-0342). The items still open, all before the PT default switch (« Next » 1):
  - Done in slot 2 and G (above): T6b's tree live, S2's control and option a arms, the cost. Left from them: the cost made lazy
    (the far side probed only where a ray uses it, no reorder inside the probe: the final review's L5), measured against these
    1 ms; a repeat at a still outdoor view for the banners (`m30` moves too much).
  - A still back-lit view: the High Wall's banners with the sun behind them, one oblique, `chain` / `pt` / `ptopen`, for the three
    departures below; the candles at `m40` (its camera holds still); a leaf, if one is found (DESIGN « Its exit »; none in the census's
    witnesses).
  - The sheet for Thomas (D-0334): a first one from the kept pictures (« T6's sheet »); the back-lit view's still to make.
- Departures from DS3's back-light in the integrator, open, none captured (the final review's M3; D-0321):
  - the plane g decides the side, so a light just in front of the sheet's plane gives no back-light even where l·(−v) > 0 (a view
    85° off a banner: DS3 about 0.3 of its peak, the integrator 0), for the sun and the local lights;
  - the lobe's |N·l| makes an oblique sheet glow less than DS3's, which has no cosine on its back-light;
  - the back-light is shadowed (the far side's ray), DS3's is not;
  - the reflection share (1 − (20/33) t) darkens the front diffuse where DS3 leaves it whole: about −30 % on the candles' (t 0.49),
    −6 % on the banners' (t 0.098), for the sun, the GI, the sky and the cache;
  - at a translucent last vertex the cache's ambient takes the share and no transmission: (20/33) t of it lost (light lost, none
    made; the merged tree's final review L6);
  - option b's local specular of a light behind the plane: kept at any t (the gates as without T6: the merged tree's final review
    M1a, M1b and its step review M1), but traced from the sheet's far side at t > 0 and from the eye's side at t = 0, so its
    visibility steps at t = 0+ (a grazing highlight unshadowed by its own sheet), as `pt`'s RtRayOrigin does (the second step
    review's M1).
- Option b's wrapped diffuse beside the lobe (DESIGN item 1, « Option b's departure »): above the bound, as DS3 lights it.

*After the merge* (`c0b33182c`, 2026-12-07 02:12 to 02:23 Paris): the launcher rebuilt (EXIT 0, 188 PASS lines), the start check
`start-c0b33182c` passed (restored, ready in 3.3 s, no failure); `Clear-DiskCache -Apply` after lane A's build: 2 build folders older
than 48 h and 189 raw frames, 2.1 GB, 115.1 GB free on C:.

### T6's sheet (2026-12-07, lane B, branch `claude/b-i149-split`, from the slots' kept pictures, no new run)

- [Make-I149T6Sheet.py](Make-I149T6Sheet.py) over `evidence/I-0066/artifacts`: `evidence/I-0149/artifacts/t6/sheet/sheet-t6-thomas.png`
  (its frames, overlaps and means in `sheet-t6-thomas.txt`), the display pictures (lossless readbacks), three rows of the same crop in
  four arms, each panel's label the frame, the overlap of its GB1.y mask with `pt`'s over the whole frame (the frames' alignment) and
  the display's mean on 255 inside its mask within the crop (the figures below: inside the mask / the whole crop):
  - Firelink's candles by the Shrine Handmaid (`m40chair`, slot 1, `build-t6a5`: T6a alone, before T6b and the merge's fixes): `chain`
    4200 (overlap 0.63), `pt0` 3000 (0.93), `pt` 3300, `ptopen` 3900 (0.71), the frames chosen by hand as the best overlap with `pt`
    3300 (the camera drifts in these runs): 216.6 / 73.1, 180.3 / 69.8, 218.5 / 75.7, 215.8 / 78.4. The wax brighter with T6, near the
    chain's; whether by the transmission or by option b's wrapped diffuse is not separated at this view (slot 2 found the wrap the
    larger part at `m40`; Block S's inference stands as one).
  - The bonfire view's candle wall (`m40`, slot 2, `build-t6b7`, the final tree, the camera still; 7 % of the view's mask in the crop):
    `chain` 4500, `pt0`, `pt`, `ptdiff` 3900: 151.4 / 50.1, 100.5 / 39.3, 153.8 / 49.9, 154.7 / 50.6. Without T6 the candles' wax a
    third darker; with T6 at the chain's level (slot 2's whole-mask means over each arm's frames, 64.9, 62.9, 64.9, 65.0 in « Slot 2 and the cost G », dilute it in the floor
    pieces; at the sheet's single frames 64.6, 62.5, 64.5, 64.6, the integrity review's recompute).
  - The High Wall's tattered cloth against the sky (`m30`, slot 2): 75.9 / 90.8, 72.3 / 91.7, 80.0 / 95.6, 76.7 / 94.7; the cloth and
    clouds move between frames, the sun is not behind the cloth from this view: nothing read.
- What the sheet does not show: a back-lit cloth with the sun behind it, the departures (« T6's state »), a still candle view in all
  arms at one frame, the cost made lazy. No default changes on it: T6 is behind `rt-path.flag` until the PT level's switch (« Next » 1),
  whose own sheet carries the rest.

### Reviews at the split's merge (2026-12-07, `main...claude/b-i149-split`, doc and gate scripts, no native code)

- The final review (a fresh Opus, xhigh): 0 high, 4 medium, 7 low. Answered (`6e09314c9`): M1 the candle wall's row read « alike »
  where its crop shows `pt0` a third darker (the crop's own means now on the sheet and above); M2 the candles' row stated the glow
  through the body as fact (retitled, its build on the sheet, the wrap not separated); M3 STATE's « Next action » over 150 words; M4
  Test-ValidatedMarks read answers in `RESULT.md` alone, so a split's parts would fail the merge gate falsely (widened, below). The
  lows: the index's « unchanged » claim made exact (two pointers, the conclusion's « below »), the stale « no sheet » lines (here,
  the index, ROADMAP), STATE's parenthesis, Block S's figures replaced by the sheet's own, the overlap labelled as the whole frame's,
  Test-Project's D-0343 warning added (lane A's hunk, identical, so the first split to merge carries it).
- The step review of the gate change (a fresh Opus, high): 0 high, 1 medium, 2 low; the integrity review: 1 high, 1 low, the same
  defect as the step review's medium: with the wider path, every old trace a split moves into a new part counted as a line the
  branch added, so a moved `VALIDATED-RERUN(<key>)` would answer a new touch of that block without a rerun (lane A's split of
  I-0144 holds three). Fixed: an added line counts only if no RESULT file holds its exact text at the merge base, the paths taken by
  `:(glob)` (`RESULT.md` and `RESULT-<nn>-*.md`, not `RESULT-HISTORY.md` or nested files), a negative fixture case
  (`split-moves-old-answer`) beside the positive one (`answered-in-part`); the fixture 65 of 65. Left: Test-Project's `ls-files`
  without `core.quotePath=false` (no non-ASCII tracked path today; lane A's hunk, kept identical). The integrity review's low (the
  whole-mask means not in the sheet's output) answered above.
- The fix's step review (a fresh Opus, high): 0 high, 1 medium, 3 low. M1 the merge base's grep took no `--no-color` nor
  `color.ui=never` (a colour or line-number setting would hide every old trace): both added with `--no-line-number --no-column`, a
  case `split-moves-old-answer-colour`; the lows: an ordinal set, a moved line compared without its indentation, list marker or
  trailing space, a case `answer-not-a-part` (`RESULT-HISTORY.md` and a nested part refused); CRLF has no case (the fixture writes
  LF; the gate trims both sides). The fixture 67 of 67.
- Its re-review (a fresh Opus, high): 0 high, 1 medium, 3 low. M1 a re-wrapped, quoted or table-held old trace still counted as
  new: a line now compares from its token on, spaces collapsed, and is old when it agrees with a merge base's trace over the shorter
  of the two and at least 16 characters past the key's colon (a new answer differing in its first words counts); a case
  `split-rewraps-old-answer`. Left: `answer-not-a-part` tests the earlier step's paths; `grep.lineNumber` has no case (the
  reviewer's manual run printed plain text); an answer written as a `+` bullet is refused (pre-existing, fails closed; counted since « Next » 5, below). The
  fixture 68 of 68.
- Its third review (a fresh Opus, high): 1 high, 2 medium. H1 `Invoke-Git`'s array went down the pipeline as one object, so the
  merge base's traces were one joined string and only the first was compared (the earlier exact-text set had the same flaw); M1 a
  wrap early in the body missed; M2 a short new FIXED answer could be refused. Rewritten: an added trace line is old when its text
  from the token, spaces collapsed, lies anywhere in the merge base's RESULT text joined with its spaces collapsed (the base's lines
  read into a variable first); a line short enough to be a piece of an old trace is refused (fails closed; the comment says to write
  the answer whole on its line); a case `split-moves-two-old-answers` (two base traces, the second touched, re-wrapped). The
  fixture 69 of 69.
- Its fourth review (a fresh Opus, high): 0 high, 1 medium, 1 low. Left, recorded: M1 a base trace inside a blockquote whose
  continuation lines start with `>` keeps that marker in the joined text, so the trace re-wrapped by a split would count as new (no
  RESULT holds a quoted trace today: latent; the fix: « Next » 5, below); L1 an old trace edited by the split counts as new. What held: every base line in
  the joined text, the two-trace case discriminating, ordinal, no exception on an empty base, 5.3 MB of RESULT text acceptable.

### « Next » 5: the quoted old trace (2026-12-07, `claude/b-i149-next5`, gate scripts, no native code)

- **The defect** (the fourth review's M1 above): an old trace inside a blockquote at the merge base, re-wrapped by a split,
  counted as a new answer. **The gate now** (`Test-ValidatedMarks.ps1`, `85423f258`): an added trace line is old when the merge
  base's RESULT text holds it as written (spaces collapsed, the earlier comparison), or when both, with every `>`, `*`, `_`,
  backtick, backslash and whitespace deleted, still hold it as a contiguous run (a quote's markers kept, dropped, glued, respaced
  or renested; emphasis, code ticks or an escape added or dropped). The test is an OR on the earlier one, so no line old before
  reads as new. The diff's prefixes are set on the command (`a/`, `b/`), a quoted header (`+++ "b/`) and `+++ /dev/null` are
  filtered, and an answer written as a `+` list item counts. The fixture 85 of 85; 16 new cases: 14 targeting a defect, each failing on the gate
  before the commit that added it (`split-unquotes-*`, `split-joins-*`, `split-respaces-*`, `split-unnests-*`, `split-quotes-*`,
  `split-glues-*`, `split-bolds-*`, `split-ticks-*`, `split-unbolds-*`, `split-unescapes-*`, `new-answer-plus-item`;
  `split-joins-quoted-old-answer` passes main's gate and guards against `9ae617935`'s regression only), and 2 guards against
  refusing a new answer, passing every gate (`quoted-base-new-answer`, `-gt`). The integrity review's runs: 13 of 85 fail on
  main's gate, 12 on `9ae617935`'s, 11 on `0fedd505f`'s, 7 on `bae2b13b9`'s, 4 on `1be377c11`'s, 0 on `bfa8fd75f`'s.
- **Step reviews** (a fresh Opus, high, each on its commit):
  - `9ae617935` (markers stripped from the base): 1 high, 0 medium, 1 low. H1 stripping alone lost what the unstripped base held
    (a quote joined with its markers kept read as new): both comparisons kept, an OR (`0fedd505f`). L1 no case for a new answer beside a quoted base trace: `quoted-base-new-answer` (a guard).
  - `0fedd505f`: 0 high, 1 medium, 2 low. M1 partial, respaced or renested markers still new: markers removed on both sides
    (`bae2b13b9`). Lows: two comment sentences overstated, reworded.
  - `bae2b13b9`: 0 high, 1 medium, 3 low. M1 a marker glued to the previous word: signs read as spaces (`1be377c11`). L1 a `>`
    inside a new answer: case `quoted-base-new-answer-gt`. L2 an old trace edited on its line: left, named in the comment. L3 a `+`
    item never counted: counted. (Commit `1be377c11`'s « L2 » for the emphasised token misnames this review's findings: the token
    was the same commit's own case.)
  - `1be377c11`: 1 high, 0 medium, 4 low. H1 emphasis next to punctuation still new: the signs, backslashes and all whitespace
    deleted (`bfa8fd75f`). L1 the header filter hung on the diff configuration: prefixes set. L2 escapes: deleted. L3 the comment
    a description now. L4 this RESULT's stale lines: fixed here.
  - `bfa8fd75f`: 0 high, 0 medium, 3 low. L1 a quoted header: filtered (`85423f258`). L2 a reflow that pulls the base's next line
    (a list item) or a table's pipe onto the trace's line reads as new: left, named in the comment (no RESULT does this today; a
    split that reflows a trace with its neighbours must keep it on its own line). L3 the fixture thinner than the goal's list (an
    escape added, `_` emphasis, ticks dropped, the prefixes): left, their code paths shared with the cases that exist.
- **Not covered** (named in the gate's comment): an old trace edited, or with words added after its token on its line, its own or
  the base's next lines' pulled up by a reflow when a list marker or a table's pipe stands between them (neither is deleted); a line
  holding two tokens judged from the first (a new answer and an old trace reflowed onto one line: the old one answers; as at main).
- **The final review** (final-reviewer, a fresh Opus xhigh, `main...d1e41c18c`, main `f7e6de719`): 0 high, 2 medium, 9 low. M1
  T7's plan had lane B write the fog's side in lane A's code (the textures in `fog_solve`, `FogTermColours`, `FogBankCell`'s split,
  the constants row) against D-0332's « one-line hooks in lane A's »: DESIGN-T7 « Who writes what » gives them to lane A, in its lane,
  lane B keeping `FogLeg` (its block of the shared `rt_reflect.hlsl`), `rt_path_medium.h`, the plumbing and the tests. M2 DESIGN.md
  contradicted DESIGN-T7 and its closure change was presented as decided: DESIGN §6, its T6 lines and its T7 row amended, the
  reading of « each leg » marked pending Thomas's word (a scope change). Lows: L1 the first comparison is implied by the second
  (deleting characters keeps a substring): left (the code's result is the second's; the comment now says so), the 2.2 s on lane A's
  split acceptable; L2 the comments overclaimed (a quoted re-wrap; words before the token; two tokens on a line judged from the
  first): reworded and named, here too, as at main; L3 the reflow limit could be closed by deleting list markers and pipes from the
  base: left, named (no RESULT reflows that way today, and it would want its own review round); L4 this section's « Not covered »
  lost its qualifier: restored; L5 stale pointers: ROADMAP's lane B row, « Next » 2's « T5 to T9 », and T7 now « Next » 6 (5 the
  closed gate item); L6 DESIGN-T7's READ slips (one leg under `rt-path-two.flag`, `FogBankCell`'s lines, the water's and crystal's
  `FogEval` only with `path[1].x`, line 855 `SpecularSample`'s): fixed; L7 an ASK left open: closed; L8 the textures' barriers,
  declarations and resize: named in DESIGN-T7 §7; L9 the fixture's gaps (a diff configuration, an added escape, `_`, dropped ticks):
  left, as the fifth step review's L3. The comment-only gate edit kept the fixture at 85 of 85; no new review round (the lesson of
  five rounds: a comment finding answered and recorded).
- **The integrity review** (integrity-reviewer, `main...2f41bdd0e`): 0 high, 1 medium, 3 low; nothing points to a weakened gate or
  test, the fixture only gained cases, no Expect changed. M1 a solid's inside as a medium moved to T6c and recorded as settled:
  put back as T7's in DESIGN, DESIGN-T7 leaving it out with its place pending Thomas's word, « Next » 6 saying so. L1 « each case
  failed on the previous gate » overstated: the 14 defect cases and the 2 guards told apart above, with the review's counts. L2
  the review records unkept (their reports are in the session, not in `evidence/`: these severities rest on them, as are the
  final review's 2.2 s) and a commit message's misnamed « L2 »: noted above. L3 commit `d1e41c18c` says « FogBankCell's split a
  pure rearrangement checked A/B »: the check is to come (lane A's, « Next » 6), the history not rewritten. Since: the « each
  leg » reading accepted by the coordinator on Thomas's delegation for the night (04:32), recorded as that, not as his word.

### T6's reviews at the merge

- The final review (final-reviewer, `main...61b79d44e`, `main` `542277163`): no High, three Medium, ten Low.
  - **M1** (« T6 closes » while DESIGN's exit and the switch's gate are not met: T6b never ran live, S2 and G not run, no sheet;
    « Next » and « Uncertainty » stale): T6 recorded as code-complete, its exit not met, the open items in « T6's state » above and
    « Next » 1; the Uncertainty line and « Next » 4 rewritten. The merge waits for slot 2's runs on the final tree.
  - **M2** (option b's wrapped diffuse at a translucent vertex, without the share: its cosine-weighted albedo 40 t / (1 + 20 t) for
    t ≥ 0.1, 1.33 at t 0.1, 1.81 at the candles' 0.49; the candles' gain not attributable to the transmission): stated as option b's departure
    from item 1 (DESIGN, above), as DS3 lights it; the runner's `ptphys` and `ptphys0` arms (option a, with T6 and without) separate
    the transmission from the wrap. Not bounded: option b is DS3's own local light by choice (T2).
  - **M3** (three departures from DS3's back-light without a capture): listed in « T6's state » as open, a still back-lit view
    before the switch.
  - **L1** (stale documentation: DESIGN lines 27, 323, 337, 414 and the §8 row; `rt_path.hlsli`'s « 0 at the hits until T6b »;
    `rt_material.hlsli`'s sizes; `rt_reflect.hlsl`'s « the rays' materials read none »; ROADMAP « next T6 »; STATE's Active row; T6c not
    in the LOG): fixed, T6c's deferral D-0342, the STATE row at the merge's cleanup. **L2** (the final code's build and T6's artifacts
    unrecorded): `build-t6b5` named above, T6's line in « Artifacts ». **L3** (« the solid never shadows itself »: a light between the
    solid's planes, a candle's own flame, sends the ray back in; only the luminaire rule keeps candles from casting): the claim
    narrowed in `rt_path.hlsli` and DESIGN. **L6** (Block S's interpretations past the numbers): reworded above. **L7** (the census
    runner read and wrote a session folder): `$PSScriptRoot` and the evidence path. **L8** (the diffuse tool under option b mixes two
    lobes): stated in DESIGN item 6.
  - Left, each with its reason. **L4** (the through-leg ends at any instance's back face, not only the sheet's own): it ends with
    nothing, light lost, none made (a single-sided piece seen from behind; a double-sided cloth's duplicate), a noise to look for at
    the back-lit still, not a bias upward. **L5** (the far side computed eagerly, the reorder inside the probe): G measures it first,
    above. **L9** (the water's interaction floor: t at the pixel, none at its hits): as DS3 reads it at the pixel, its hits' material
    has no FC_TranslucencyScale; named. **L10** (the constant form and RtMaterialAt untested): the constant form is the same
    four-field copy in `rt_scene.cpp` with RtAlphaColourNone and offset 0 (the second record's assert covers only a slice without
    a material, no t); not tested apart. RtMaterialAt's read waits for slot 2's `translucent` count and pictures.
- The final review's second pass (final-reviewer, `61b79d44e..b186cc452`, the merge of main `c7b5c6ebf` included, the whole branch
  where a criterion needed it; `build-t6b6` on `b186cc452`, EXIT 0, its 186 unit tests passed): one High, two Medium, nine Low.
  - **H1** (`ptphys` and `ptphys0` asked `rt-path-ds3-specular` with `rt-path-physical-specular`, a pair the startup refuses: the
    arms would have recorded today's chain under option a's name, silently): option a's own base (`rt-path,rt-path-single,
    rt-path-physical-specular`, as T2's runner), and every arm's `native_rt_path` row checked after its run against its expected
    flags (on; 132, 644, 1156, 2180, 134, 4, 516), the slot stopped otherwise (the check tried on block S's journals: accepted
    where they match, refused on a wrong arm or a missing row).
  - **M1** (open items not named: (a) the pixel's sun reflection dropped by the plane at any t > 0, a step at t = 0+; (b) option b's
    local specular dropped at the pixel for a light behind the plane; (c) the reflection share as a departure; (d) the leaf): (a) and
    (b) fixed, the reflections keeping their gates as without T6 (`rt_path.hlsli`); (c) and (d) listed in « T6's state ».
  - **M2** (STATE's and ROADMAP's lane B pointers sent to « Next » 4, now T6c): rewritten to T6's runs and merge.
  - **L1** (the wrap's albedo formula valid only for 10 t ≥ 1): both pieces given (DESIGN item 1). **L2** (the recorded command,
    without `-Tag`, refused by the existence check): `-Tag b`. **L3** (D-0342's chronology: Thomas's 18:06 delegation before lane
    B's 19:41 question): the entry says what he delegated and that its reach over the later question is the coordinator's reading.
    **L4** (the census's `Summarize.py` reads `rows.pkl` and `gbuf_o1y.tsv`'s producer, neither kept): stated in CENSUS-TRANSLUCENT
    and « Artifacts »; the census reproducible up to `materials.tsv`. **L5** (two comments past the code: t 0 also where the
    predicate leaves a writer out; the luminaire rule is not a flame rule): reworded. **L6** (the cache's ambient at a translucent
    last vertex): listed above. **L7** (a far point computed for opaque hits and never read; RtFirstInstance's filter copied from
    TraceSurface's): the point dropped, a « change both » note; `PathTransmitSun` kept apart (|Vec_0| inside its power, not
    PathTransmitLobe's unit direction); the far side's eager probes wait for G. **L8** (G's pair carries the table either way):
    stated in « T6's state ». **L9** (`build-t6b6` unrecorded): recorded above and in « Artifacts ».
- The pixel fix's step review (a fresh Opus, `b186cc452..7163b6340`): 0 high, 4 medium, 4 low. **M1** (at a hit the plane still dropped the
  local specular and, Vec_0 behind with the cone sample in front, the sun's reflection, which HitLight keeps: the same step at t =
  0+): the gates as without T6 at hits too. **M2** (« as without T6 » while the diffuse takes the share): the comment and DESIGN
  say so. **M3** (`-Views m40,m30` not slot 1's `m40chair`): deliberate, stated above. **M4** (D-0342's body rewritten without his
  words): left; the entry is this branch's, unmerged, and cites the same message by id; the change states the chronology only.
  **L1** (the runner checked the startup row alone): the last `native_rt_path_state` row too (on, no why, frames, flags). **L2**
  (the local specular's ray from the far side, the sun's from the eye's side): named in the comment. **L3** (the luminaire rule
  understated): its whole condition. **L4** (STATE's lane A text stale): rewritten.
- Its second step review (a fresh Opus, `7163b6340..8b80ea28c`): 0 high, 1 medium, 3 low. **M1** (« no step at t = 0+ » while the
  local specular of a light behind the plane is traced from the far side at t > 0 and from the eye's side at t = 0): the comment,
  DESIGN and « T6's state » say it, an open departure as `pt`'s own (two rays, one a side, not added: a cost for a grazing
  highlight). **L1** (the sun's gate change reaches option a too): said in DESIGN. **L2** (the state check on the last row alone:
  frames cumulative, a run handing its frames to the chain passed): the last two rows, `frames` growing, `missed` and the `left_*`
  counts unchanged between them. **L3** (the recipe's check, this bullet's place, the « no step » line among the departures):
  rewritten. Comments, documentation and a test runner's check: no third step review (the check tried on block S's journals).
- The integrity review (integrity-reviewer, `main...61cdfb170`, the RESULT's T6 lines, the evidence): nothing points to reward
  hacking, every recomputed figure matches (slot 2's readings, the cost's windows, the « translucent » counts, slot 1, the furnace);
  five Low, each answered in the text above: **F1** (« all 20 runs exit 0 »: the chain at `m40` closed by the controller) stated;
  **F2** (the stale `m40` sheet, no common frame of chain and pt) stated; **F3** (the `m30` range) corrected; **F4** (the cost given
  without its view) its view named; **F5** (the state rows end before the pictures read) stated.
