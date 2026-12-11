# I-0149 result, part: T2, the measures

One part of [I-0149's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane B): the conclusion, the
evidence, the uncertainty, the artifacts and « Next » stay in the index; the text below is moved unchanged.

## T2, the measures (2026-12-05)

### Step A, the code the measures need (`68c21d317`, branch `claude/b-i149-t2`)

- **H1's positive control** `rt-path-half.flag`: the pixel's diffuse path kept with probability ½ (its own random number) and weighted 2;
  the specular path, RR's distance guide and the single-path mode unchanged.
- **H2**: on the integrator's frames the bias check's accumulation (`rt-gi-mean.flag`) takes its estimate GB2 × diffuse + specular
  (`PathStore`); it restarts when the estimator changes (bit 4: the integrator's frames) and on a missed, refused or unserved frame.
- **The stencil bit 0x08** (T1's final review M1): `path_mask`, two stencil-tested draws (kinds 19 EQUAL and 20 NOT_EQUAL, kind 0's test)
  through trace_hit's read-only depth view, writes the bit into the diffuse target's alpha; an unmarked pixel sees the sun whole
  without a ray (the sun pass's `fill`), takes no specular path, RR distance 0. `rt-path-stencil-all.flag` keeps T1's coverage (the
  paired capture).
- **The traced sun off and GB1.z** (M2, the facing witness): `RtPathFrame` asks the integrator only where the traced sun serves and the
  composite puts no GB1.z on the sun (play, D-0316); other frames draw today's chain, counted by reason in `native_rt_path_state`
  (`left_no_rr`, `left_no_sun`, `left_gb1z`: the reason row, T1's final review L6).
- **path_ser** (L3): its state object made by `std::async` off the render thread; frames before it is ready draw the pixel shader's
  paths; a failure still latches the refusal.
- **The furnace at grazing incidence**: the GGX albedo table 24 x 24 on √roughness and √N·V (a Sonnet search over 12 layouts,
  `evidence/I-0149/artifacts/furnace/t2/layouts.txt`): white metal 0.993 to 1.005, white dielectric 0.999 to 1.008 over 2500 points
  (`furnace_t2.txt`; T1's table up to 1.034). `furnace3.py` and `furnace3b.py` parse T1's 512-float table only.
- Build `build-t2a` (the code before the table): 186 PASS, 0 FAIL; `build-t2b` (with the table, `-NoControls`) for the H1 slot.

### Step A's step review (a fresh Opus, 2026-12-05, `5c6976cb9..68c21d317`, native/): 0 high, 1 medium, 4 low

- **M1** the bias check summed the share variants' and the baked-ambient witness's frames (their bounce or specular out) with full
  ones: fixed, those frames write no mean and restart it, as EncodeRtGi's (no T2 run takes a variant or the witness: H2's runs are
  unaffected). **L1** three stale comments: rewritten. **L2** rt-path-half silently nothing under rt-path-single: the pair refused.
  **L3** target 0 now loaded (path_mask's alpha) but only its typed store checked: the load required too. **L4** a non-standard
  exception could leave path_ser's task: `catch(...)`. Fixes `50708a20b`.

### The re-review (a fresh Opus, 2026-12-05, `68c21d317..50708a20b`, native/): 0 high, 1 medium, 2 low

- **M1** the bias check still summed frames of other estimators: the share variants' rays bits (`rt_gi_diagnostic`: the sky, the hits'
  sun, the masks) and the local lights' casting change live, and the GI's rule had the same gap (from before T2): fixed in
  `RtGiMeanFrame`'s key (the estimator bits, the diagnostic bits, the share variants' renderer bits, the witness), so a change restarts
  the GI's and the integrator's sums; the integrator's mean frames take the diagnostic bits latched with the key. **L1** the distance
  comment (stencil-all, the specular share variant): rewritten. **L2** two comments without the typed load: rewritten.

### The third review (a fresh Opus, 2026-12-05, `50708a20b..ecca9bb1d`, native/): 0 high, 2 medium, 3 low

- **M1** a variant's live bits stored between the key and a pass (the GI, the cache, NRD's signal) put one frame of the new estimator
  in the old sum; **M2** the radiance cache's history (10 frames and its bounces) carries the old variant into the restarted sum;
  **L2** the fill witness's bit read for the key one frame before the content: **left, stated as the tool's limit** (a variant switch
  costs the sum a short transient; the bias check is for runs without live variants, and H2's runs take none). **L1** the key held
  the picture cycle's probe bit (the probes' pass alone): masked. **L3** the live RT level, bounces and GI paths not in the key: added.
  These two small fixes (`7781f43fa`) go to the final review. Builds: `build-t2c` (`50708a20b`), `build-t2d` (`ecca9bb1d`) and
  `build-t2e` (`7781f43fa`), each 186 PASS, 0 FAIL.

### H1's slot (2026-12-05, 00:06 to 00:39 Paris, build-t2b, `Run-I149T2.ps1 -Blocks H1`)

- 18 runs of 18 (three repeats of `path`, `pathsingle`, `pathhalf` interleaved, at the chair m40chair and the High Wall m30), each
  served by the integrator (the chair's first run: 2876 integrator frames of 2876, none left by a reason, path_ser made in 6.8 s
  off the render thread), 0 fault, every save restored by hash. Log `evidence/I-0149/artifacts/runs-t2.log`.
- **The burst measure after RR (I-0148's, `Analyse-T2-H1.py`, `evidence/I-0149/artifacts/t2/h1/`) does not see the positive control**:
  the whole picture's mean per-pixel std of Y, path 0.58 / 0.82 / 0.73 against pathhalf 0.73 / 0.93 / 0.73 at the chair (1 of 48
  blocks apart), 1.13 / 1.08 / 1.00 against 1.04 / 0.95 / 1.05 at the High Wall (0 of 48); pathsingle 0 of 48 at both.
- **Before RR the control is seen** (`Analyse-T2-HdrNoise.py`: the lit HDR world pictures 300 frames apart, per-pixel std / mean; on
  the serials every run shares, 1800 to 3600, 7 pictures: `Analyse-T2-HdrNoiseCommon.py`, `t2/h1/hdrnoise-common-m30.txt`, the
  integrity review's M1): at the High Wall path 0.316 / 0.318 / 0.316, pathsingle 0.329 / 0.337 / 0.332, pathhalf 0.466 / 0.352 /
  0.350 (each half repeat above every path repeat; the first reading's 0.510 / 0.418 / 0.414 and pathsingle r3's 0.399 counted the
  unsettled serial 1500 the half runs and pathsingle r3 held alone); at the chair all three near 1.1-1.2 (the candles' flicker over 300 frames dominates: not a noise measure there).
- **Reading**: RR takes the half control's added input noise (+10 to 47 % at the High Wall) and one path's (+4 to 6 %) to the same
  output noise as two paths, within the repeats' spread. H1 is **not refuted**; in DESIGN §7's strict sense it is **not shown** either
  (the output measure is not sensitive to the control: it cannot tell a difference RR leaves from none). Two paths stay the default
  until H3's cost says whether one path's saving matters; one path's mean is checked against the reference in H2S (the chair's
  display mean was lower in two of its three repeats, 30.8 and 31.0 against 32.4-32.5: to settle, not read as a bias yet).

### H2S's slot (2026-12-05, 01:26 to 01:48 Paris, build-t2e, `-Blocks H2S`) and H5's (01:54 to 02:16)

- 12 runs of 12 each, 0 fault, every save restored by hash.
- **H2 at the High Wall (m30) holds**: the bias check's means at 3600 frames (`Compare-GiMean.py`, the reference first,
  `evidence/I-0149/artifacts/t2/h2/compare.txt`): two paths / reference 1.0001 over the whole picture (32x32 blocks p5 0.9950, median
  0.9999, p95 1.0079; 1795 and 1962 frames), one path 1.0000 (p5 0.9936, p95 1.0082): no bias at that view, one path's included.
- **The stencil bit at the High Wall**: every pixel marked (`pathall`) against the bit mirrored, 0.9998 (blocks p5 0.9954, p95 1.0041;
  computed from the gi-mean dumps, no saved file; the 6.9 % and 9.9 % of pixels beyond 5 % in no file either): within the means' own
  noise, at a view whose marked share is not measured (a view with unmarked pixels not compared). The departure T1
  left open is not seen there.
- **At the interior views (the chair m40chair, Anor Londo's hall m37hall) the bias check restarts**: the means hold 1 frame at most
  dumps (accumulations of 183 to 297 frames around frames 1800 to 2400, then 1 at every dump): not compared. The H5 sheets show why
  in part: the character moves in some runs (ghosted in the averaged pictures, `t2/h5/sheet-h5-*.png`). The restarts' reasons are
  journalled since `b101941af` (`native_rt_gi_mean_state`); H2 at the interiors is run again with it (block H2I).
- **H5** (`Analyse-T2-Mean.py`, each run's 6 to 8 lit HDR pictures averaged, `t2/h5/mean-*.txt`): the High Wall pathds3 / base 0.9935
  (blocks median 0.994, 20 of 48 beyond the repeats' spread, the largest 0.918 to 1.033); the chair 0.936 whole but blocks median
  1.000 (the candles' flicker and the moving character put the base's own repeats 2.2 apart at a block); the hall 1.162 against
  base repeats 1.27 apart (the first base run's character moving), pathds3's repeats 1.003 apart and 1.04 above the steady base
  repeat. **Reading**: at the still outdoor view DS3's terms through the integrator give today's light within about 1 % overall and
  8 % at the worst block (no unit or factor error of the integrator's: those would be 3.14 or 2); the interiors are not still enough
  to read H5 within the noise.

### H2I's slot (2026-12-05, 02:54 to 03:15 Paris, build-t2g: main `64f8b808c` merged at `9088a9bc5`, `-Blocks H2I`)

- 8 runs (the four bias arms at m40chair and m37hall), the first in a borderless window (D-0337: `borderless` with
  `ScreenMode=FULLSCREEN` at the ASUS's 1920x1080; the picture 1920x1080, `native_borderless_option` mode 1), 0 fault, every save
  restored by hash.
- **Why the interiors restart** (`native_rt_gi_mean_state`): the camera. Its restart count grows by about one a frame until late in
  every interior run (the hall's two-path run: 1550 restarts at its 2400th call, 1684 at its 3000th, then none to its 4800th; the
  chair's runs to 3000-3600 of 4200 calls), never the frame gap or the estimator. The hall's means, read from the dumps
  (`Analyse-T2-H2I.py`, `t2/h2/compare-h2i.txt`), hold 1 frame up to world frame 3300 and 7 at 3600, the pictures' last (8 at most):
  the camera settles there just before the last dump; the chair barely settles. Not compared (the whole-picture ratios of 7.4 compare
  a 375-frame reference with a 209-frame mean taken before the teleport). H2 at the hall is run again with 16 pictures (to serial 4800,
  `gbuffer-pictures`) and 300 s (block H2J); the chair is left (its camera does not hold still).

### H3's slot, the cost (2026-12-05, 03:40 to 04:07 Paris, build-t2g, `-Blocks H3`, the whole PC)

- 12 runs (`-Measure`: `baseline.json` measure true, the debug layer off; `rt-gpu-measure`), borderless 1920x1080 on the ASUS, the
  PT level with DLAA, 0 fault, every save restored by hash; `world-pictures` on in every arm (a dump every 300 frames inside the
  windows: in the absolute times, not in the arms' differences). Nothing else ran (no saved process list) but three idle ghidra-mcp bridges (1.0 to 1.1 s of CPU
  each since their start). `Analyse-T2-H3.py`, `evidence/I-0149/artifacts/t2/h3/cost.txt`: per run the `native_rt_gpu` windows of
  600 frames, the first dropped (4 to 7 kept), each zone's frame-weighted mean in µs.
- **The GPU frame**: today's chain (base) 29.4 / 28.8 ms at the chair and 27.8 / 28.0 at the High Wall; the integrator with two paths
  24.1 / 23.9 and 23.5 / 23.2; with one path 15.4 / 15.3 and 15.7 / 15.7 (repeat 1 / repeat 2; the windows' means within 2.2 ms of
  the run's). The integrator's zone (`rt_reflect`, its paths and their compose) 15.2 / 15.0 and 13.3 / 13.0 ms with two paths, 6.4 /
  6.3 and 5.3 / 5.3 with one, against today's GI (`rt_gi`, 15.2 / 14.6 and 13.6 / 13.8) plus its specular (`rt_reflect`, 5.1 / 5.0
  and 3.7 / 3.7). The cache, the sun, the scene and DLSS are the same in every arm (within 0.1 ms).
- **Reading**: the integrator costs less than the chain it replaces, about 5 ms (17 %) with two paths and 13 ms (45 %) with one at
  both views; one path saves 8.5 ms over two. The views are not the same picture between runs (the character and the camera settle
  differently, `t2/sheets/sheet-t2-cost.png` and `t2/sheets-r2/`): the High Wall's base and two-path runs of repeat 1 and the chair's
  two- and one-path runs are framed alike and keep the same order; the cost is read as the arms', not the framing's.

### H2J's slot, H2 at the hall (2026-12-05, 04:07 to 04:28 Paris, build-t2g, `-Blocks H2J`)

- 4 runs at m37hall, 300 s, `gbuffer-pictures` (16 pictures, to serial 6000 at the integrator's frame rate), borderless 1920x1080,
  0 fault, every save restored by hash. The camera settles about world frame 4000 (the means restart until then); the reference's
  last mean holds 2455 frames, the arms' 1988 (two paths), 1067 (one path) and 2005 (every pixel marked) (`t2/h2/compare-h2j.txt`).
- **H2 at the hall**: two paths / reference 0.9964 over the whole picture (32x32 blocks p5 0.967, median 0.994, p95 1.024), one path
  0.9950 (p5 0.939, p95 1.048). Two integrator runs against each other (every pixel marked / the bit mirrored) 1.0000 with blocks
  p5 0.997 and p95 1.003: the blocks' spread against the reference is the reference's own noise (eight vertices, no cache), and the
  whole picture's 0.4 to 0.5 % below it stands beyond that noise. **Reading**: a small deficit at the interior, none at the High Wall
  (1.0001); the likely share is the paths' truncated tail (two bounces and the radiance cache against eight vertices), not measured
  apart. At the hall a deficit of 0.4 to 0.5 % beyond that noise, one path's mean too, its cause not measured; DESIGN §7's « within
  the noise at three views » is not met there, and the chair was not compared (0 pixels in `compare.txt`): H2 partly shown.
- **The stencil bit at the hall**: every pixel marked against the bit mirrored, 1.0000 (above): no departure seen, the marked share
  not measured.

### The chair's grazing sheen (2026-12-05, WALL 05:13 to 05:23 Paris, WALL2 05:25 to 05:28, build-t2g)

- T1's open point (« the bright grazing highlight on the right-hand wall at the chair stays in path »): the rock wall right of the
  chair turns white like wet chrome under the integrator alone; today's chain and the integrator with DS3's lobes (`pathds3`) keep it
  dark at the same framing (`t2/wall/t1-base-path-pathds3-right.png`, T1's runs).
- WALL (4 runs at m40chair, `gbuffer-pictures`): the sheen stays without the sky on the integrator's rays (`rt-gi-no-sky`) and without
  the first glossy bounce (`rt-gi-no-glossy`); it goes with DS3's lobes (`t2/wall/wall-arms.png`). Its pixels 10 times DS3's lobes'
  HDR luminance (0.12 against 0.011), neutral white; their gloss 0.29 to 0.52 (roughness about 0.48), F0 0.038, the shadow mask lit
  everywhere. The physical lobe's albedo at grazing is today's term's order (0.23 against 0.19 at N·V 0.01, a white-furnace integral
  for that roughness): not the Fresnel weight.
- WALL2 (every pixel's sun traced, `rt-path-stencil-all`): the sheen stays (`t2/wall/wall2-path-pathall-pathds3.png`): not the
  stencil bit's unshadowed `fill`. It covers the wall's whole face evenly: a directional light, the set's light 0.
- WALL3 (build-t2h: light 0's lobe capped by its Vec.w, as DirSpecular caps it): the sheen unchanged (the wall's 90th percentile 0.12
  against 0.11, the frames facing it): not light 0's lobe; the cap reverted (`310199855`).
- DIAG (build-t2i, a temporary diagnostic build off the branch: the pixel's direct specular split): light 0's specular off, the sheen
  stays; the local light's specular off, the wall goes dark as DS3's lobes show it (`t2/wall/diag-all.png`, rows path, no light 0
  specular, no local specular). **The pixel's local light specular.**
- **Cause (inferred, WALL4 to confirm)**: PathLightIncident took DS3's split falloffs: for its point lights (and spots under
  trans.w) the specular's 1 − sat(d²/R²), no inverse square, its colour a radiance for DS3's own lobe × F0, beside the diffuse's
  1/d² − 1/R², its colour an intensity. Through the physical lobe the far lights' specular kept its full strength. DIAG shows only
  that the local specular carries the sheen.
- **Fix** (`6e2ecd9bd`, then three step reviews; build-t2m): the point and the spot under trans.w take the diffuse's falloff on the
  specular lobe, capped at 1/(10 cm)², their specular colour whole (decision 1 (b)): DS3's specular kept at 1 m, brighter nearer,
  dimmer beyond; the other kinds unchanged (one falloff already in DS3).
  The step reviews: of `6e2ecd9bd` (the falloff alone), H1 (the specular colour, a radiance, times 1/d²: a scale from the unit, not
  the art: kept, anchored at 1 m, WALL4 to judge), M1 (no cap near a light: answered), M2 (the comment's Fresnel cause contradicted
  by WALL: reworded, the cause inferred), L1 to L4 (wording: fixed). Of `7a9801322` (the diffuse's luminance on every kind with the
  specular hue): H1 (the specular-only lights, 19 to 23 in the hall by I-0132, gone), M1 (the kinds already on one falloff lost
  their specular strength), M2 (a 10 cm floor on the distance blacked lights under 10 cm and dimmed the diffuse). Of `c181eddfb`
  (the hue on the brighter luminance, the split kinds alone, the falloff capped on both lobes): M1 (a dimmed specular raised to the
  diffuse's luminance, a saturated hue up to 14 times), M2 (the cap darkened DS3's diffuse near a light), L1 (a NaN from the ratio).
  All three colour rules dropped for the whole colour on the shared falloff, the cap on the specular alone (`ed` as DS3's). M3 (the
  near specular above DS3's, no capture): WALL4, with m37hall (T1's glossy floors and doors under local lights).
  Of `06f19744b` (this rule): M1 (the specular 11 to 100 times DS3's within 30 cm, 1/9 at 3 m, unmeasured; WALL4 has no arm with
  the flat falloff: the comparison is WALL's and WALL3's `path` pictures at m40chair and m30, build-t2g's flat falloff at the same
  framing; at m37hall no aligned flat-falloff picture, the near highlights measured against `pathds3`), L1 (the 10 cm cap one
  bound for every light, not the light's sphere: recorded in DESIGN), L2 and L3 (DESIGN's units, the comment's « equal at 1 m »
  the falloff's alone: fixed, comments only, build-t2m's code unchanged), L4 (a stray line here: removed).
- **WALL4** (2026-12-05 10:05 to 10:19 Paris, build-t2m, 6 runs, restoration ok; `Analyse-T2-Wall4.py`, `t2/wall4/wall4.txt` and
  `wall4-*-3000.png`): **the fix fails**. At the chair the wall's 90th percentile, frames facing it (2400 to 3300), is 0.093 to
  0.130 under the fix against 0.089 to 0.131 under the flat falloff (WALL3) and 0.013 to 0.022 under DS3's lobes: unchanged. At
  m37hall the frame's p99.9 falls from DS3's 0.48 to 0.20 (the far lights' specular below DS3's), at m30 the medians hold within
  2 % (0.027 to 0.028). The falloff is not the sheen's carrier; the second failed fix (after light 0's cap): an RCA (WORKFLOW
  « Validation and RCA »), below.
- **RCA, DIAG2** (10:22 to 10:29 Paris, build-t2o, a temporary diagnostic build off the branch, never committed: the BSDF's Fresnel
  held at F0 under rt-path-one-colour, its N·V in G2 / 4 N·V floored at 0.2 under rt-path-half, both bits' own uses off; 3 runs at
  m40chair, restoration ok). The wall's 90th percentile, frames facing it: `path` 0.096 to 0.130, Fresnel at F0 0.024 to 0.034
  (DS3's lobes 0.013 to 0.023 in WALL4), N·V floored 0.077 to 0.116. **The carrier is Schlick's climb toward 1**: a local light
  beyond the wall's face lights it at grazing half-angles (v·h small), where F rises from F0 (0.038) to 1; DS3's direct lobe has
  F0 alone, and DS3's ambient specular weighs the same climb by the gloss² (`SpecularTerm`, rt_reflect.hlsl, GXEnvMapRegion's, at N·V on a pre-integrated term).
- **Fix** (build-t2p): `6e2ecd9bd` to `06f19744b`'s falloff reverted (not the carrier, and it dimmed the hall's far highlights);
  PathFresnel's climb weighted by the gloss², DS3's own weight, at every vertex (the pixel's GB1 gloss, a hit's material gloss), the
  lobe's albedo E = F0 (S − w W) + w W so the diffuse share still takes what the specular does not reflect.
- **WALL5** (10:31 to 10:45 Paris, build-t2p, 6 runs, restoration ok; `t2/wall5/wall5.txt`, `wall5-chair-crops.png`,
  `wall5-f0-g2-ds3.png`): the wall's 90th percentile, frames 2100 to 3300, 0.021 to 0.051 (0.035 to 0.051 on 2400 to 3300, the
  frames facing it, about 2.3 to 4 times DS3's; 0.096 to 0.130 before, DS3's lobes 0.009 to
  0.023 in the same block); the wall's gloss 0.27 to 0.51 (p10 to p90, median 0.38: w 0.07 to 0.26). The chrome is gone; a damp
  sheen stays, about twice DS3's, as with the Fresnel held at F0 (DIAG2, 0.024 to 0.034): the GGX lobe at a grazing view (its
  G2 / 4 N·V) against DS3's Blinn-Phong (no 1 / N·V), the physical BSDF's own (§9 decision 1), not a defect under D-0249. At
  m37hall the frame's p99.9 0.54 to 0.56 against DS3's 0.47 (the falloff's 0.20 gone back), at m30 the median 0.028 against
  0.028.
- **The step review of `17f1df576`**: M1 (the weight unmeasured, the comment's claim ahead of it: WALL5 above, the comment and DESIGN
  now citing it), L1 (the weight is GXEnvMapRegion's, not GXLightCmb's: fixed), L2 (DESIGN's table 24 x 24: fixed), L3 (« white »:
  the numbers instead).
- **The roughness read for the rock** (the coordinator's check before option b): the wall's GB1 gloss, 0.27 to 0.51 (p10 to p90,
  WALL5's gbuffer pictures), is the one DS3's own lobe reads at the same pixel (`pathds3` and today's chain take it through RtLobe):
  DS3's exponent n = 2^(13 g) 11 to 99, the integrator's roughness (2 / (n + 2))^¼ 0.62 to 0.37, α = r² 0.39 to 0.14 (median g
  0.38: n 31, α 0.25), the Beckmann width of DS3's Blinn-Phong (RtRoughnessOf, INFERRED). Not a mirror's roughness and not lower
  than DS3's own lobe: the cause is not the roughness read. What stays is the lobe's shape at a grazing view (GGX's 1 / N·V against
  DS3's implicit visibility), hence option b (below) as the test of DS3's lobe on the local lights' direct specular alone.
- **Option b** (`2cacbe127`, behind `rt-path-ds3-specular.flag`): the chosen local light's direct specular through RtLocalLight's
  lobe × F0 (DS3's Blinn-Phong, its colour and falloff), at every vertex; the sun and the bounces keep the GGX lobe.
- **CHAIR** (11:05 to 11:19 Paris, build-t2q, 6 runs at m40chair and m30, borderless, restoration ok; `Analyse-T2-Chair.py`,
  `t2/chair/chair.txt`). The wall's 90th percentile, frames facing it (2400 to 3300): today's chain 0.016 to 0.024, a (`path`) 0.034
  to 0.052, b (`pathds3spec`) 0.013 to 0.021: b is DS3's, a about twice. At m30 the frame's p99.9 1.05 today, 3.0 under a (the
  bonfire in the puddle burnt), 1.03 under b; the median 0.028 in all three. The sheet `t2/sheet-thomas/sheet-t2-thomas.png` (rows
  the High Wall and the chair: today | a | b; the cost: today 27.9 ms, two paths 23.4, one 15.7, H3's) and the chair's crop
  `crop-t2-thomas-chair.png`: under b the rock dry as DS3's, under a damp.
- **The choice** (the coordinator, 2026-12-05 11:20 Paris, the integrator's own setting behind its flag, so not Thomas's: « Va pour
  b, avec 1 chemin au niveau PT »): option b and one path a pixel are the integrator's defaults (kRtPathDs3Specular and kRtPathSingle
  set at the start); `rt-path-physical-specular.flag` (a, the GGX lobe on the local lights) and `rt-path-two.flag` (two paths) the
  test tools taking them off, startup-only bits; `rt-path-half.flag` now needs `rt-path-two.flag`; `Run-I149T2.ps1`'s arms keep the
  meaning their blocks ran with (`path` = two paths and a), `pt` the integrator as it now stands. No game default changes.
- **The step review of `2cacbe127`** (a fresh Opus, `2f43d9c32..2cacbe127`): 0 high, 2 medium, 4 low. M1 (the diffuse share
  the BSDF's 1 − E·MS, not DS3's 1 − F0 / 2, so the ratio not DS3's at grazing): fixed, under b the local lights' direct diffuse is
  Lambert × (1 − F0 / 2). M2 (the pick's target × N·L skips the lights under the horizon that DS3's lobe, without N·L, still sees)
  and L4 (the pick ignores the specular, fireflies): fixed, under b the target is the diffuse's luminance × N·L plus DS3's
  specular's. L1 (the gloss saturated, a hit's material gloss above 1 clamped where HitLight keeps it) and L2 (the eye-bent normal,
  GB0's except where N·V < 0.01): recorded in the code's comment, kept. L3 (the specular bit silently moot beside
  `rt-path-ds3-lobes`): `rt-path-physical-specular` with `rt-path-ds3-lobes` or `rt-path-ds3-specular` refused; the default bit
  beside the positive control is moot by design (PathDirectDs3 draws DS3's terms whole).
- **VERIFY** (11:26 to 11:39 Paris, build-t2r `e423cfc5b`, 6 runs, restoration ok, no fault; `Analyse-T2-Verify.py`,
  `t2/verify/verify.txt`, `verify-base-pt-crops.png`): the integrator as it now stands journalled `flags` 132 (one path, b). The
  chair's wall, frames facing it: today 0.014 to 0.024, the integrator 0.010 to 0.018, the revised b on two paths 0.013 to 0.022; at
  m30 the frame's median 0.028 and p99.9 1.06 to 1.08 against today's 0.028 and 1.03 to 1.42. The rock dry, the High Wall as today's.
- **The step review of `e423cfc5b`** (a fresh Opus, `2cacbe127..e423cfc5b`): 0 high, 3 medium, 4 low. M1 (the runner's arms leaned
  on the build's defaults, so an old build ran another arm under the same name) and M2 (`pathds3spec` called CHAIR's b, the bridge
  to the sheet, after the fixes changed it): fixed, every arm names its choices (`rt-path-single`, `rt-path-ds3-specular` kept
  accepted), the comments say which b each build has. M3 (`rt-path-one-colour` silently on the sun alone under b): refused at the
  start without `rt-path-physical-specular`. L1 (comments made false: the pixel's two paths, the pick's target, the lobes' shapes; the
  no-N·L claim true of the reflection lobe alone): rewritten. L2 (the journal's `flags` two encodings): `asked` and `flags` apart.
  L3 (b's diffuse gated on the BSDF's share, lost on a white metal): gated on N·L, N·V and the geometric normal. L4 (the GGX term in
  b's test, RtLocalLight evaluated twice): the pick's specular kept, the GGX term out. These fixes (no picture change but at a white
  metal's diffuse and a zero contribution's shadow ray) are in the merged tree's build, its start check the launch's proof.
- **The step review of `422c08f4e`** (a fresh Opus, `e423cfc5b..422c08f4e`): 0 high, 3 medium, 3 low. M1 (the diag arms leaned on
  the defaults, refused on a new build and run as today's chain under their labels): they name every choice (`path`'s of their
  builds). M2 (the no-rays row without the shader's bits): `asked` and `flags` there too. M3 (b's diffuse gate changed after
  VERIFY's build, unmeasured; the runner's comment gave one b from t2r on): the comment names each build's b; VERIFY run again on
  the merged tree's build (below). L1 (the spot with its ShadingMode, physical too, has the half-vector lobe with N·L): the comment
  fixed. L2 (the GGX lobe evaluated under b and thrown away): PathBsdf only off b. L3 (the file's header, `es`'s role): fixed.
  Outside the range: the build's check that the two copies of the path bits agree now covers DS3_SPECULAR. These fixes go to the
  final review with the whole diff.
- **VERIFY2** (11:57 to 12:05 Paris, build-t2s, the merged tree's with its unit tests, 4 runs, restoration ok, no fault;
  `Analyse-T2-Verify2.py`, `t2/verify/verify2.txt`): journalled `asked` 132, `flags` 132. The chair's wall, frames facing it: today
  0.016 to 0.024, the integrator 0.006 to 0.018 (VERIFY's 0.010 to 0.018); at m30 the median 0.0274 to 0.0283 and p99.9 1.07 to
  1.15 against today's 0.028 to 0.030 and 1.04 to 1.70. These front-facing views barely reach the diffuse gate's cases (N·V ≤ 0, the
  geometric normal away from the light): no change seen, not a test of the gate.

### Reviews at T2's merge
- **The final review** (a fresh Opus, xhigh, `main...a5d34f69c`, main `f003ff351` merged; build-t2s 186 PASS, 0 FAIL): 0 high, 5
  medium, 10 low. M1 (the GI's bias check's key and state row changed without `rt-path.flag`): accepted, a test tool's
  correctness, recorded in Uncertainty. M2 (the cost and H2 before option b, shown beside the new default): labelled by their build
  here, in DESIGN, STATE and the sheet; `ptgpu`'s measure in Next 1. M3 (the gloss² weight on the sun's direct specular, where DS3's
  DirSpecular keeps Schlick's whole climb): the sun's NEE put at w 1 (`cfc8d29c7`), then reverted after its step review (below);
  recorded as an open departure in Uncertainty, a back-lit capture before the switch. M4 (one path: RR's
  specular hit distance only where the specular was drawn, unmeasured in motion): recorded in Uncertainty, measured before the
  switch (Next 1). M5 (the switch asked now against DESIGN's « not before T6 »): the records say « not before T6 ». L1 (DESIGN's
  §4.2 step 2, §4.3, §9 decision 1, H3's size stale; « option b » two meanings): rewritten. L2 (ROADMAP, STATE's header, the
  investigations' index and status.json): updated. L3 (the runner's comments: its size, the diag arms, H3's arms; `ptgpu` unused):
  fixed, `ptgpu` kept for Next 1. L4 (the stencil's « no departure » with every pixel marked), L6 (the chair's lower one-path mean),
  L7 (H5 not borderless after D-0337): recorded in Uncertainty. L5 (the furnace at w 1): the linearity bound written there. L8
  (PathLightIncident and RtLocalLight evaluate the same falloffs; two constant blocks for path_mask; T1's L2 and L3, the SER
  scratch and the ReSTIR buffers on the integrator's frames): left for the switch's tranche, where the chain it replaces goes. L9
  (no unit test of the flag sets: the startup's lambdas): left, journalled at every start. L10 (VERIFY2's median, the gate not
  exercised): fixed.
- **The step review of `cfc8d29c7`** (the sun at w 1; a fresh Opus): 0 high, 1 medium, 2 low. M1 (GGX at a grazing view with
  Schlick's whole climb is the chair sheen's carrier, now on the sun, the brightest light, with no capture; DirSpecular's Fresnel is
  whole but on a bounded Blinn-Phong lobe): the change reverted, the sun back at the gloss² weight as VERIFY2's build had it (the
  shader's code now build-t2s's, comments aside); the final review's M3 kept open as a departure. L1 (the sun's diffuse share moved
  too), L2 (DESIGN and the summary without the exception): moot after the revert.
- **The integrity review** (a fresh Opus, `main...cfc8d29c7`): 0 high, 4 medium, 7 low. M1 (H1's before-RR figures on unequal
  picture sets): recomputed on the shared serials, `t2/h1/hdrnoise-common-m30.txt` (the control +10 to 47 %, one path +4 to 6 %).
  M2 (« H2 holds » beyond DESIGN §7's test: two views, a deficit beyond the noise at the hall): « partly shown ». M3 (the merged
  tree neither built nor run when written): the sun's change reverted, the final build named below. M4 (« every pixel marked »
  unevidenced, the stencil's test unable to fail there): reworded, « settled » dropped. L1 (H5 on the whole picture; 20 of 48
  blocks), L3 (the chair's camera in H1): in Uncertainty. L2 (WALL5's window): both windows given. L4 (two stencil figures in no
  file), L5 (world-pictures in H3's windows; no process list): said where they stand. L6 (the startup runner gains five flag names,
  none removed): listed here. L7 (`t2/wall4-dry/`): `Analyse-T2-Wall4.py`'s trial on the earlier blocks' pictures before WALL4 ran (its WALL
  and WALL3 rows only).
- **The final tree** (`fdc947f9b`, main `f003ff351` merged): build-t2u with its unit tests, 186 PASS, 0 FAIL; its shader code
  build-t2s's (VERIFY2's), comments aside; `Test-Project -MergeGate` passes (68 VALIDATED and 85 FIXED blocks unchanged).
- Merged into `main` as `d5db5a30f` (2026-12-05 14:26 Paris); the launcher rebuilt from it (186 PASS, 0 FAIL,
  `build-main-t2merge.log`); the start check `start-d5db5a30f` (14:37 Paris) passed, restored by hash. The disk rotation (14:58,
  no game or build running): 13.9 GB deleted (raw frames older than 7 days), 272.7 GB free on C:.
