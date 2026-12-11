<!-- The pilot's design (Opus 5.5, 2026-11-30), I-0144 tranche 5m: the fog's matter. Nothing built, nothing run when written.
     Statuses as DESIGN.md's: READ, OBSERVED, INFERRED, DECISION (the pilot's), THOMAS (his to settle on the sheets). -->

# I-0144 tranche 5m: a fog with matter (design)

Thomas, 2026-11-30 05:40 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6WZy3N3vFxuohhMEx2sLZkm`): « L'aspect plat, la "matière", on sent que c'est
daté ». His reference place (05:44): the Painted World of Ariandel's first bonfire, Snowfield. His frame: the original's mood, no
artifice. Everything here is behind bounded-run test flags; the default frame is unchanged until he has judged the sheets.

## 0. Answers first

1. **Why the traced fog looks flat** (INFERRED from DESIGN §5 and the sheets): its amount depends on the pixel's distance alone
   (DS3's closed form, D-0320), so the medium is the same everywhere at a given distance; it does not move; nothing in it shades
   itself. The light in it is already traced (the sun's shafts, the dark fog under cover), so what is missing is the medium itself.
2. **The rule kept**: the authors' amount stays the mean. The matter redistributes the same medium in space (denser here, thinner
   there) and moves it; on a long path it averages back to the authored fog, so the far distance and the area's mood stay DS3's.
   The ground layer is the one exception: it adds fog below eye height, near the surfaces (§1).
   No new colour, no new light: the colour law (DESIGN §5.3) is unchanged.
3. **Three levers, each its own flag for the sheets** (DECISION): (a) the noise, a 3D density modulation of zero mean moved by a
   drift; (b) the ground layer, the same medium settling toward the surfaces below each cell (traced, the water included); (c) the
   self-shadow, the sun's share in a cell dimmed by the medium between it and the sun. `rt-fog-matter.flag` sets all three.
4. **The architecture is Elden Ring's** (D-0195, STUDY §5.3): ER injects its placed volumes' density into the cells (a Perlin noise
   that scrolls, `FogVolume Scroll Speed`, `PerlinNoise Frequency`/`Lacunarity`/`Gain`, ER-LIGHT-FOG-VALUES §4.2) before its
   solve. DS3 has no such data (its local mists are effect sprites, STUDY §4.3): the noise's octaves (3) and gain (0.5)
   are ER's; its wavelengths, lacunarity (2.7, ER's median 3.33) and drift (ER's median scroll 0) are the pilot's: a DECISION, not DS3 data. What the native does better: the medium's own shadow (ER has none on its global volume) and a
   ground layer met by rays rather than an authored height.

## 1. The density factor m (a new pass, `fog_density`)

One compute thread a cell (`numthreads(4,4,4)`), before `fog_light`, writing `fog_density` (a 3D R16_FLOAT texture, the volume's
size; no history: it is computed afresh each frame from the cell's centre, `FogCellPoint(cell, 0.5)`, so a still camera sees no flicker; a moving one resamples the world noise at its cells each frame, unsmoothed).
`m = clamp(m_noise x g, 0, 4)`; `m = 1` for a lever that is off.

**The noise** (lever a, mode bit `RT_FOG_NOISE`):
- One tileable 3D gradient (Perlin) noise texture, 64^3 R8_UNORM (stores `(n + 1) / 2`), a period of 8 lattice cells, made once on
  the CPU with a fixed seed at the fog's resource creation, shifted to a zero mean and scaled to `max |n| = 1` (both measured over
  the texture). Sampled through the root's wrapping sampler (DESIGN §3).
- Three octaves: lattice wavelength `lambda_o = 24 m / 2.7^o` (24, 8.9, 3.3 m; ER's lacunarity median 3.33, a non-integer ratio
  so the octaves never align), gains `0.5^o`, each octave's coordinates turned by its own fixed rotation and offset.
  `n = sum_o 0.5^o f_o N(R_o (P - W_o t) / (8 lambda_o)) / sum_o 0.5^o` (the texture spans 8 lattice cells; the features move along +W, the second review's M2).
- **LOD** (no aliasing in the far cells): `f_o = saturate((lambda_o / c - 2) / 2)`, `c` the cell's largest extent at its depth
  (width or slice thickness). The denominator keeps every octave, so a faded octave lowers the variance and never the mean: the
  far field converges to the authored uniform medium.
- `m_noise = 1 + A n`, `A = 0.8` (`rt-fog-noise-strong.flag`: 1.0): never negative, mean 1.
- **The drift** (the « wind »): `W_o = W x (1, 1.6, 2.4)` with `W` 0.8 m/s, horizontal, a fixed world direction, and octave 2 rising
  at 0.15 m/s; `t` the game's own clock (the same delta the frame's animated parts take; it never pauses in play, D-0309). DS3 has
  no wind for its fog (READ: no Fog parameter; the vegetation's wind block is per model, `VC_ForceParam`): a DECISION, named on the
  sheets. Reading the vegetation's wind at the camera is a later choice if Thomas wants the fog to follow the grass.

**The ground layer** (lever b, mode bit `RT_FOG_GROUND`):
- One ray a cell straight down from the cell's centre, TMax 12 m, the world's static and water surfaces (`RtMaskView`-class
  opaque geometry and `RtMaskWater`, the worker confirms the mask bits), closest hit, no shading: `y` its distance, 12 on a miss or on a face steeper than 45 degrees (below).
  Only cells nearer than 160 m of view depth and not hidden behind a surface (DESIGN §4 step 2's test) trace; the others take `g = 1`.
- `g = clamp(exp(-(y - 1) / H), 1, 2.5)`, `H = 1 / ln 2.5` (1.09 m): 2.5 times the authored density at the ground or the
  water, the authored density from 1 m up (DECISION, 2026-11-30: the first series' top, 1.7 m, a standing eye's height, held
  nearly every low view ray's path, the third-person camera riding about 2 m up, and whitened the whole low air). The step
  review's M3 (2026-11-30): the first law, `clamp(exp(-(y - 1.7) / 3), 0.5, 2.5)`, never reached 2.5 and halved the open air
  above 3.8 m, so it did not keep the authored mean; this lever adds fog in the band below 1 m, a departure from the mean
  that the sheets name; a limit (the final review's L3): an upward surface's own cell takes g = 2.5 over the cell's visible depth in
  front of it (the cell's centre less its near face: about 0.8 m at 15 m, 3.4 m at 75 m), roofs included (faces steeper than 45
  degrees no longer: the floor rule below).
- The hits are the world's static map geometry and the water, not the characters (the step review's M2); a static row's
  triangles beyond its records count as ground (opaque, as before the rays forced every triangle non-opaque: the third review's
  M2). The closest hit is ground only where its triangle is a floor, |n.y| >= cos 45 degrees; a steeper face reads as a miss and hides
  a floor under it (2026-11-30: rock faces read in bands in i144-gv1, the ray from the air beside them meeting their lower bulges,
  INFERRED; the rule ran in i144-st1. Passing steep candidates over, tried after the step review, let the ray go on under the
  terrain and take a back face or a buried ceiling for the floor: the final review's M1, not kept). The cell holding the visible surface (its centre behind it) starts from the pixel's surface point pushed off the surface
  along its geometric normal (turned to the eye's side) by the shadow rays' pull-back, and its `y` is the ray's distance less
  that push's height: a floor or a slope under 45 degrees reads 0 (a hit on the pixel's own plane; a steeper slope a miss: the step review's M2, a slope read
  `pull (1 / n.y - n.y)`, growing with the camera's distance), a wall its height above the floor below, a ceiling or an overhang the air under it
  (the RCA of 2026-11-30, the third review's H1: the earlier vertical lift put a ceiling's point into the ceiling, g = 2.5).
- Faded to 1 between 80 and 160 m of view depth: the far distance stays the authored medium.

## 2. The solve (`fog_solve`) and the application (`fog_apply`)

The amounts are DS3's per pixel (DESIGN §5.2); the matter enters as a ratio of optical depths, so `m = 1` everywhere gives DS3's fog
exactly (the identity of DESIGN §9 kept by construction).

- `Clear(z)` = the transmittance DS3's distance term leaves at view depth z along the column: authored `(a t + 1 - a)^k`, uniform
  `t^k` (`FogTransmittance`'s `t` and k, without its cap-cancelling shortcut); `tau(z) = -ln(max(Clear(z), 1e-6))`.
- Along the column, front to back: `tau'_(j+1) = tau'_j + m_j (tau(z_(j+1)) - tau(z_j))`, `T'_j = exp(-tau'_j)`. The distance means
  take the weights `wd_j = T'_j - T'_(j+1)` (a cell of count 0 still advances `tau'` and adds no light). At `m = 1` and
  k = 1, `T' = Clear = a t + 1 - a` and `wd_j = a (t_j - t_(j+1))`: today's weights times a, which the mean cancels (at k ≠ 1 the
  weights are today's already, DESIGN §6): the same means.
- A new 3D R16_FLOAT texture `fog_tau`, texel j: `R_j = tau'_(j+1) / tau(z_(j+1))` (or `m_j` where `tau(z_(j+1)) < 1e-6`, the
  bubble before DistOffset).
- `fog_apply`: `d` as today; with any matter lever, `tau_pix = -ln(1 - d)`, `R` sampled at the pixel's uvw (the means' clamp),
  `d' = 1 - exp(-tau_pix R)`. Beyond 1,024 m the last slice's R is held. The height term (a tint by height, DESIGN F1) and its
  means are unchanged.
- Limits named: the reflections' and the water's forward fog (`RtForwardFog`) and DS3's forward rows, domes and effects keep the
  authored amount (5c's seam); inside DistOffset the authored law has no fog, so the ground layer shows only beyond it (Ariandel
  m45_00#0: 10 m, Firelink 15 m). Filling that bubble near the ground would add fog the authors did not draw: THOMAS, after the
  first sheets.

## 3. The self-shadow (lever c, mode bit `RT_FOG_SELF_SHADOW`, in `fog_light`)

The sun's share `S` of a cell is multiplied by `exp(-sigma sum_i (m_noise(P + s_i sun) - 1) ds_i)`, four samples at `s` 1.5, 4.5, 9
and 18 m (`ds` 3, 3, 6, 12: 24 m), `sigma` the authored medium's extinction a metre at the cell (`d tau / dz` of the column's record
at the cell's depth, over the column's `length(wdir)`). The noise only (the ground layer's rays are not repeated along the sun's
path: named); the ambient part is not dimmed by the medium (named). With the noise off the factor is 1.

**Relative, not absolute** (the RCA of 2026-11-30): the first series used `exp(-sigma sum_i m_noise ds_i)`, the authored medium's
own shadow included, and the three levers together turned the sunlit fog a dark grey (the frame 28 % under the default). DS3's fog
brightness is the authored medium's as its authors tuned it, its own shadow already in that tuning: counting it again halves the
sun's part. At Snowfield the record (`native_fog_set` entry 1 through GXLightComposite's builder `FUN_14014e900`: `a` 0.85,
DistOffset 5.8 m, Dist 26.4 m; OBSERVED in the journal, READ in the builder) gives `sigma` 0.022 a metre near the camera, so
`exp(-0.022 x 24)` = 0.59 at `m` = 1 (the design's « Ariandel `a` 0.5, Dist 60 m » was wrong). The relative form keeps the mean but
for Jensen's excess (about half the exponent's variance: under 1 % at Snowfield, more for a short Dist or a density factor): a cell
behind a dense wisp darkens, one behind thin air brightens (factors about 0.66 to 1.5 at `A` 0.8 at Snowfield), the factor capped at 2
(the step review's M1: unbounded above otherwise).

## 4. Flags, rows, views, tests

- Flags (bounded runs' test tools, refused in play like the other fog variants): `rt-fog-noise`, `rt-fog-noise-strong`,
  `rt-fog-ground`, `rt-fog-self-shadow`, `rt-fog-matter` (the three). None changes the default.
- `native_rt_fog_state`'s row names the matter's bits and constants (A, the wavelengths, W, the ground's TMax, H, bounds, fade).
- View 8 (`rt-fog-view-8.flag`): the pixel's cell's `m` in primaries: black under 0.95, blue to 1.05, green to 2, red from 2 (a grey went through the
  exposure and the tone curve: Firelink's mid-grey read near white, series i144-mz1). The pixel's own cell holds
  its surface, so the view shows the air at the surfaces (a floor's red, a wall's its height): not a picture of the medium (2026-11-30).
- CPU mirror and unit tests: the noise texture (tileable at its period, zero mean, `max |n| = 1`, the same bytes for the seed);
  `RtFogSolve` with m (m = 1: the means and R = 1 as today; a constant m = c: R = c + (1 - c) tau(z_0) / tau, the first 0.5 m authored; the optical depths telescope); `g(y)`.
- Cost (INFERRED): the down rays about 0.6 M short rays a frame, three noise samples a cell, twelve more with the self-shadow:
  0.3 to 0.6 ms at 1920x1080; measured in the cost measure (the PC entirely free).

## 5. The sheets (Snowfield)

Eta's save copy travelled to Snowfield (the Painted World tab; the row checked on `go-1.png` before any series), the AI frozen, the
ASUS window 1920x1080, two views (the arrival's and one turned to the open snowfield), three holds 10 s apart (the drift between
holds), offline, saves restored by hash: the original, the default, `rt-fog-noise`, `rt-fog-ground`, `rt-fog-matter`, and
`rt-fog-noise` with `rt-fog-ground` (the matter without its self-shadow, its control; the first series ran `rt-fog-matter` with view 8 instead). Each sheet: the original, the default and the variant side by side; frame and region means (linear
luma) by a worker. Thomas's eye judges (D-0268); the default changes only on his word.
