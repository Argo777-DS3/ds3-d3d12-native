# I-0149 DESIGN-T7: the medium on the paths (workstream 12.3, lane B)

Written 2026-12-07 (Paris) by lane B, read-only (no build, no run). Lane A owns the medium (D-0332, DESIGN §6): its answers are in
§6. Two fresh Opus design reviews before any code (the draft `b5ae22e8a`, the revision `0bed169a1`), their findings and answers in
§11; this text is the second revision. Statuses: READ (file:line), INFERRED, DECISION (this design's), LANE A (its answer), ASK
(open with lane A).

## 0. In short

- **Today** a mirror shows its hit fogged by DS3's forward formula with the authored, constant colour (`RtForwardFog`), the mirror's
  point taken as the eye: no shaft, no shadow, no lamp's glow and no mist bank in the fog a reflection shows, where the same fog seen
  directly has had them since D-0320 and D-0339. Diffuse and later legs are not fogged (R7a).
- **T7a**: the integrator's first reflected legs (its specular share, the glass pane's) keep DS3's amounts along the leg and take the
  medium's light for their colour, read from lane A's volume at points along the leg, each sun term's phase turned toward the leg;
  the matter (the mist, the banks, the dust) attenuates them and scatters into them from the same volume. Outside the volume,
  today's colour and no matter.
- **T7b**: the part of a leg outside the view volume gets one traced sun visibility (a shaft behind the camera in a mirror).
- **T7c**: the integrator's diffuse and later legs through the matter alone, its extinction and its in-scattering (high albedo: the
  two are of one order, §5); DS3's eye-distance amounts never on them.
- **T7d**: the water's mirror (R6c's t54, both levels), the estimator called from the water's programme: after T7a's sheet, its RT
  half put to Thomas (the RT level is the default).
- **The amendment of DESIGN §6** (the review's L4; a change of the tranche's scope, accepted as the coordinator's choice on Thomas's delegation for the night (2026-12-07 04:32 Paris), not his word, behind the flags; he is told on his return): « the PT level
  attenuates each leg by the medium » read as the matter's extinction on every leg and DS3's authored amounts on the eye's and the
  reflected legs only (they are the eye's distance law, tranche-5 F2; between two walls they veiled the GI, R7a).
- **A solid's inside as a medium** (DESIGN §5.2's « T7's »): out of T7a to T7d; where it goes (T7, T6c or later) is PENDING
  Thomas's word, a scope change (the integrity review's M1): T6c, D-0342, is skin's subsurface only, so it has no tranche until he says.
- **Who writes what** (D-0332, the final review's M1): the fog's side (the three textures in `fog_solve`, `FogBankCell`'s split,
  `FogTermColours`, the constants row) is lane A's code, written in its lane; lane B writes `FogLeg` in its own block of the shared
  `rt_reflect.hlsl`, `rt_path_medium.h`, the plumbing in `scene_pass_path.cpp` and the unit tests (§6, §7).

## 1. What exists (READ)

- **The volume** (I-0144 tranche-5 DESIGN §3, §4; `rt_fog.h:93-137`): 160 x 96 x 64 view-aligned cells at 1920x1080, logarithmic
  slices from 0.5 m to 1,024 m (cells 0.38 m deep at the camera, 8.8 m at 100 m); the frustum cut by two depth planes, so convex.
  `fog_light` (`rt_reflect.hlsl:2204-2289`) writes per cell, at the cell's centre convention: `rgb` the ambient `A = L(w) Phi(w . v)`
  (one uniform direction a frame, a running mean of 16), `a` the sun's `S = share Phi(sun . v) / 4`, `v` from the eye to the cell
  (the light scattered toward the eye). A hidden cell keeps its value and loses one of its count (the value held, the count decays,
  `2282`); a cell of count 0 is written zero.
- **`fog_solve`** (`rt_reflect.hlsl:2420-2476`): per cell, `l.rgb += local_j` (the local lights x the shadow ratio x D-0336's dose;
  none in a cutscene's frame, LANE A); the means (far-face texels, `(slice - 0.5) / D`), counted cells only, renormalised. With the
  matter: each cell's extinction step (the dust's `FogDustSigma`, the mist's `FogMistSigma`, the banks' `FogBankCell` within their
  reaches; an uncounted cell adds its extinction and no light) and its light: `light_j = Col0_medium S + l.rgb` for the dust and the
  mist (the fog's phase toward the eye inside `S` and `A`), the banks' `J_b = Col0 S e^(-tau_sun) Phi_bank / Phi + A (up factor) + Loc`
  with their own two-lobe phase toward the eye (`FogBankPhase` `2139-2142`, `FogBankCell` `2143-2172`: Phi_bank about 0.54 to 5.9); the column's running optical
  depth in `dusts[cell].a`, its light the counted cells' weighted mean.
- **`FogEval`** (`rt_reflect.hlsl:1130-1205`): amounts `d`, `h` by DS3's law from the pixel's record, colours `rho x J` from the column
  means, two references under M2 (`ref_d`, `ref_h`, `1182-1185`), the bound (`1186-1188`), the level arm, the far light (a test flag),
  Contrast (F7, default, `L` the lit HDR's pixel from its copy `veil.z`); the matter in front: `(DS3's terms) x dust_t + dust.rgb x
  albedo x (1 - dust_t)`.
- **The paths**: `PathFollow` fogs every first hit of a path by `RtForwardFog` from the hit's set (`rt_path.hlsli:510-512`), the result
  used by the specular share alone (`specular += ws x seen`); `path_glass` its reflected leg alike (`740-741`); `path_water`,
  `path_crystal` take `FogEval` at the virtual point when `path[1].x` is set, else `RtForwardFog` (`676-684`, `821-823`). The water's mirror (`TraceRadiance`, `rt_reflect.hlsl:788-797`,
  its call at `908`) is `rt_reflect_water`, built with no defines (`Build-GameBootstrap.ps1:453`): no `RT_PATH_ROWS`, no `frame.path`
  (`rt_reflect.hlsl:386`, `2498`); `SpecularSample` (`855`), which both `trace_hit` builds call with `path = true`, reaches the same branch.
- **The order** (`scene_pass_lighting.cpp:402`, `439` → `599`, `450`): `EncodeRtFog` runs before the integrator and the water's mirror;
  `fog_serve && !rt_fog_composite_now_` (`410`) is known then; `rt_fog_apply_.ready` (`535`) and `rt_fog_applied_now_` (`760`) are
  not. `FogVolumeOf` reads `fog_previous`, this frame's camera only because `rt_fog_previous_` is overwritten after `EncodeFog`
  (`875`); `EncodeRtFog`'s block points `fog.y`, `fog.w` at the history slots (`789`), line 538 overrides them for `fog_apply`.
- **The constants**: every `frame.mode` bit is taken (`rt_scene.h`, up to `1u << 31`); `fog_dims.w`'s value 1 is free (`rt_fog.h:86`, its comment counting
  bits from 1; `kRtFogReset` is 2, lane A);
  every `fog_*` slot is used (`scene_pass_lighting.cpp:789-795`).

## 2. What T7 makes true

1. A first reflected leg ending on a surface is fogged with DS3's amounts along it (its transmittance today's without the matter) and
   with the medium's light along it; with the matter on, also attenuated by the matter's optical depth along it and lit by its
   scattered light, composed as `FogEval` composes the eye's.
2. Taps outside the volume or in uncounted cells take no light: the leg's light is the mean over its counted taps (`fog_solve`'s
   rule); only a leg whose counted taps weigh nothing (`sum c w` at most 1e-6, §3 step 4) takes the references (`rho x ref`, the authored colour where the bound does not clip `rho`).
   The matter's extinction counts at every tap inside the volume, its light over the counted ones (`fog_solve`'s). A hidden cell's
   value is held while its count decays (as `fog_apply` reads it).
3. **The controls** (DECISION, the reviews' M1, M4): (a) the reference arm `rt-path-medium-ref.flag` (a test tool) on a still view:
   the same legs with `K = 32` and one traced sun ray a tap with each medium's true phase toward the leg (T7b's ray), the light texture's
   `A` and `Loc` as T7a reads them; its difference with T7a on the mirror's pixels shows the turn's, the taps' and the hidden cells'
   error. (b) The eye arm `rt-path-medium-eye.flag`: the estimator along the eye's own ray against `FogEval` at that pixel, read with
   its known non-zero parts named (the column's set against the pixel's, Contrast's `L` (the integrator has no lit HDR: `L` from the
   path's arrived light), the mean of `e^(-tau)` over 6 taps against the 64-slice sum): a check of the plumbing, not of the turn.
   (c) The unit tests: the weights telescope; with `J` the reference everywhere, F7 on and `L` from `arrived`, the leg equals
   `RtForwardFog` (both `1 + C (L - 1)` with DS3's weights; F7's floor at 0 the one difference, `rt_material.hlsli:576-579`).
4. Nothing changes by default: T7a under `rt-path.flag` and `rt-path-medium.flag`; on a frame without `fog_serve &&
   !rt_fog_composite_now_`, today's fog, counted.

## 3. T7a, the estimator (DECISION)

For a first reflected leg from `O` (the mirror's point) to the hit `H`, unit direction `l`, the hit's set `s`, computed only where
the leg's result is used (`any(ws > 0)`):

1. **Amounts**: `d`, `h` as `RtForwardFog` takes them at `H` with `O` as the eye (the density factor in). The near medium and the
   matter's ratio (`FogAmounts`' eye-volume terms) stay out; the authored law only (under `rt-fog-uniform.flag`, a test tool, the eye's
   solve takes the uniform law and the legs keep the authored one: named).
2. **Taps**: `K` stratified distances `t_i = (i + u) / K x |H - O|`, `u` one random a leg; `K = 6` on a mirror-like leg, fewer with the
   roughness (the rule from the reference arm's comparison). DS3's weights: the differences of the authored transmittance over each
   stratum (`fog_solve`'s `wd`, `x` linear in `t`), the ramp's increments (`wh`), the density factor as `fog_solve`.
3. **The light at a tap** (the textures of §6 point 1, cell-centre convention, read at `VolumeOf(p_i)` with this frame's camera): the
   validity `c_i`, the cell's ambient `A_i`, its local lights `Loc_i` (apart: the banks' up factor dims `A` alone, the T7a step review's
   H1) and its sun visibility `V_i = S_i / (Phi(sun . v_i) / 4)` (the fog's
   phase taken out where `fog_solve` writes it, §6). `J_i = Col0(s) V_i Phi(sun . l) / 4 + A_i + Loc_i`. The turn is exact per sample and
   approximate on the stored 16-frame mean over moving cameras and jittered points, read trilinearly; `A` and `Loc` keep their phase
   toward the eye: an error ratio 0.30 to 3.37 on one direction at g 0.2 (`kRtFogG`, LANE A: it stays), less on the ambient's mean
   over directions (INFERRED); both measured by the reference arm.
4. **The colour**: a normalised convolution, `J_d = sum w_i J_i / sum c_i w_i`, `J_h` alike: the light textures' cells of count 0 hold
   0 (§6 point 1), so a tap's trilinear `J_i` is already `c_i` times its valid cells' light (the T7a third step review's M1); `c_i`
   not finite or at most 0: the tap skipped; above 1: 1; a sum `sum c_i w_i` at most 1e-6 (no counted tap, or counted taps of no
   weight, a leg inside `DistOffset`): `ref_d`, `ref_h`. `C_d`, `C_h` by lane A's
   colour law (`FogTermColours`, §6 point 2) with the far light's `r = |H - O|`; Contrast with `L` the luminance of `arrived`.
5. **The matter** (§6 point 1's matter texture): at each tap the extinctions of the two phase families, `sigma_f` (the dust and the
   mist: the fog's phase, or the dust's own where lane A's dust takes one) and `sigma_b` (the banks), the banks' sun visibility
   `V e^(-tau_sun)` and up factor. The leg's optical depth `tau = sum (sigma_f + sigma_b) dt`; each tap's scattered light
   `M_i = albedo_f sigma_f (Col0 V_i Phi_f(sun . l) / 4 + A_i + Loc_i) + albedo_b sigma_b (Col0 (V e^(-tau_sun))_i Phi_b(sun . l) / 4 +
   A_i up_i + Loc_i)` over `sigma_f + sigma_b` (`(V e^(-tau_sun))_i` the matter texture's one read, §6 point 1; `A up` its named limit), the albedos as `fog_solve` and `FogEval` take them (the banks' over the dust's); weights
   `w'_i = e^(-tau_<i) (1 - e^(-sigma_i dt))` at every tap, the light `Mbar = sum w'_i M_i / sum c_i w'_i` (step 4's normalised
   convolution); a leg of length 0, negative or not finite has no matter.
6. **Output**: `(arrived (1 - d)(1 - h) + C_d d (1 - h) + C_h h) e^(-tau) + Mbar (1 - e^(-tau))`, `FogEval`'s order.
7. **A miss** (the sky in a mirror): unchanged. **A later specular leg** (a mirror in a mirror): no in-scattering, named.

## 4. T7b, outside the volume (after T7a's sheet)

A leg starts at a visible point, inside the convex volume, so its outside part is one final interval. It gets one sun visibility at
one random point of it, a ray toward the sun as `fog_light`'s (`FogSunShare`, the card's share, the cone sample), `J = Col0 V
Phi(sun . l) / 4 + ref's ambient`; its weight the interval's share of the leg's DS3 weights; no matter there (a point extinction,
LANE A's `FogMatterSigma`, waits for `fog_roof` as a default). One shadow ray a leg that leaves the volume; `rt-path-medium-out.flag`.

## 5. T7c, the diffuse and later legs (after T7a; DECISION)

The integrator's legs past the first reflected one and its diffuse legs (the first diffuse leg `wd` reads `arrived` unfogged today):
the matter alone, its extinction and its in-scattering by §3 step 5 with `K = 2` (its albedo near 0.8 to 0.9: in-scattering and
out-scattering of one order, attenuation alone would darken the GI inside the banks; the review's M5). ReSTIR GI's paths and the cache's
update rays are not the integrator's (they go when the PT switch removes the chain it replaces, DESIGN « Next » 1): outside T7, named.
DS3's authored amounts never on these legs (§0). The motes (F6) and a solid's inside (§0, its place pending) stay out.

## 6. Lane A (its answers, 2026-12-07, to the draft and to the second revision)

1. **The textures: yes** (LANE A), in `fog_solve`, only under `rt-path-medium.flag`; lane A's offer was that lane B writes them and
   lane A reviews, but under D-0332 they are lane A's to write (« Who writes what », §0). The second review (H1, M2) makes them three,
   the layout agreed with lane A, then changed by T7a's step review (H1: `FogBankCell` puts its up factor on `A` alone, so `A` and
   `Loc` cannot be one sum; LANE A agreed, 2026-12-07 05:14): a light (rgb `A`, a `V` the sun's visibility with the fog's phase divided out:
   `S / (Phi(sun . v) / 4)`, `Phi` at least 1e-6), a local light (rgb `Loc` as `fog_solve` adds it, a the validity, count > 0: the
   separate R8 folded in, the reads unchanged), and with the matter a matter texture (`sigma_f`, `sigma_b`, the banks' sun visibility
   `V e^(-w tau_sun)` already multiplied out, `w` `FogBankCell`'s `outdoors (1 - FogMistOther())`, written `e^(-tau_sun)` for short in
   this document, and the up factor: `FogBankCell` to return them apart, a small change in its block; the T7a fourth step review's M1:
   two trilinear reads multiplied are not linear in the validity, one read is; LANE A agreed, 2026-12-07 05:41). In every counted cell
   both are computed whatever the cell's own banks (the fifth step review's M1: a cell where `FogBankCell` returns early, untraced, not
   outdoors, under a roof, no bank extinction, or past `RT_FOG_BANK_REACH`, writes `V e^(-w tau_sun)` with its `tau_sun` as the
   marching gives it, `V` where no march runs, and its up factor, 1 where none runs; a 0 there would darken every bank's edge by the
   bank's trilinear share, the same defect with the banks' presence as the factor; LANE A agreed, 05:50). A covered cell
   (`RT_FOG_ROOF_COVERED`): its sun factor marched from its own ground ray, its up factor 1 (LANE A's amendment, its commits `da3c3c202`
   to `5c79ed699`). The light's alpha `V` stays (lane A's question, 05:41): the means' `J` (§3 steps 3 and 4) and the matter's forward family
   (the dust and the mist, `J_f`, no bank attenuation) read it, and a frame without the matter has no matter texture. A cell of count 0, every
   texture written there each frame (never left from an earlier frame): validity 0; the light, the local light and the banks' sun
   visibility 0 (a trilinear read is then `c` times its valid cells', §3 step 4's normalised convolution); the extinctions kept (the
   leg's depth counts every tap); the up factor 1 (LANE A, 05:50: `A` is 0 there, so its up factor counts only at a border, the
   named limit's case). NAMED LIMIT: `A up` is a product of two textures' reads, not linear: inside the
   valid cells the trilinear `A` times the trilinear `up` differs from the cells' mean of `A up` where both vary across a cell (the
   ambient alone); with the up factor 1 at count 0, a border tap's `A up / c` also mixes the valid cells' mean up factor `upbar` with 1,
   the dimming short by `(1 - c)(1 - upbar)` of `Abar upbar`'s ambient. These rules, the counted cells' included, agreed by lane A
   (05:41 and 05:50); the
   motes' `direct` texture (`Col0 S + Loc`, the sun merged) not reused. On the second revision (LANE A): three textures yes, the
   phase turned toward the leg yes; `FogBankCell` returns `col0 sun_part e^(-w tau_sun) (FogBankPhase / FogPhase) + ambient
   (1 - K + K e^(-w tau_up)) + local`, its split a pure rearrangement that lane A rereads: the default path returns the same
   `float4`, checked by a control like `rt-fog-roof-check` or at least an A/B capture. The banks' and the mist's extinction is
   already 0 under a roof (`FogRoofOf`, `RT_FOG_ROOF_COVERED`, in its branch): taken as it is, the roof test not redone. A separate
   R8 validity: yes (superseded at 05:14: the validity in the local light's alpha, 0 or 1, exact in R16F, the R8 gone). `V`: `Phi` (HG, g 0.2) stays far from 0, the division safe; the case `S = 0` kept.
2. **`FogTermColours`** (LANE A): the colour block, returning `ref_d`, `ref_h` with the colours, after lane A's `claude/a-i144-split`
   merges; lane A offered lane B the hunk, under D-0332 it is lane A's (§0).
3. **A point extinction** (LANE A): `FogDustSigma(p, …)` already is; the mist and the banks hang on the roof test; `FogMatterSigma(p)`
   once `fog_roof` (`rt-fog-roof-cells`) is a default. T7a's taps use the solve's own per-cell values; T7b and T7c outside the volume
   would use it.
4. **Its plans** (LANE A): no move to `rt_fog.hlsli`; g stays 0.2; the far light a test flag; the place's rule open, a change behind a
   flag with a sheet.
5. **The constants** (LANE A, the second review's M1): the gate bit is `fog_dims.w`'s value 1 (`kRtFogPathMedium = 1u`; the value 2
   is `kRtFogReset`), read by every programme; one new row of the reflect constants (`RtReflectConstants`: the row at bytes 848 to 864,
   after `effects`, `path[2]` moved after it, the struct 880 to 896 bytes, `rt_scene.h:991`) for the three textures' UAVs and SRVs: lane A's struct, a small hunk lane A reviews, the `static_assert` and
   the HLSL mirror updated, the new slots set to 0 in the copies for `fog_apply` and the probes as `veil[0..1]` are
   (`scene_pass_lighting.cpp`, `EncodeRtFogProbes`).

## 7. Code shape (DECISION)

- `FogLeg(O, H, l, set, arrived, K, p, salt)` in `rt_reflect.hlsl` beside `FogEval`, gated by `fog_dims.w`'s value 1 and the row's
  first slot; inside `RT_PATH_ROWS` (its own block before `rt_path.hlsli`'s include) until T7d, which moves it out for the water's
  programme (T7a's step 2 review, L2). Each caller takes it in an `if` (not `?:`), `PathFollow`'s where `any(ws > 0)`: the default
  programmes hold it behind a dynamic branch (`[branch]`) they never take (its cost to them to be measured by block D, §9). Called by `PathFollow` and `path_glass`; T7d's hook in `TraceRadiance` taken only
  where `path` is false and the caller is the water's (`908`), never `SpecularSample`'s (`855`, `path = true`).
  As written (lane B's fifth thread): the block compiled in a water variant of its own, `rt_reflect_water_medium` (`RT_WATER_MEDIUM`),
  kind 2's programme under `rt-path-medium-water.flag`; `rt_reflect_water` keeps its lines (RESULT-08-T7).
- `scene_pass_path.cpp`'s `RtPathMediumRows`, under `rt-path-medium.flag`, on a frame whose volumes `fog_solve_medium` wrote
  (`RtFogPathMediumRead`'s two slots set) and not the composite's (`!rt_fog_composite_now_`): the rows `FogLeg` and what it calls read
  (`FogTermReferences`, `FogMediumCol0`, `FogPhase`), from `RtFogConstants`: `fog_dims` with `kRtFogPathMedium` set in its `.w`,
  `fog_misc`, `fog_slices` (g in its `.w`), `fog_medium.y`, and the `fog_path` row; `RtPathFogApplyRows` takes the row and the bit
  off the water's and crystal's copies.
- The three textures (lane A's side): created and recreated with the volume (`RtFogDimsOf`, a resolution change's reallocation
  as the volume's own, D-0151), UAVs in `fog_solve` inside `EncodeRtFog` (`scene_pass_lighting.cpp:402`), then transitioned to
  shader resources before the integrator (`599`) and, at T7d, the water's mirror (`450`) read them: the volume's own barrier extended
  to them (the frame-graph declarations not written: open, RESULT-08-T7), no read on a frame `fog_solve` did not write (the gate's predicate).
- A lane B header `rt_path_medium.h` (the weights, the turn, the matter's composition, the interval), its unit tests in
  `rt_scene_test.cpp`'s lane B block. Journal rows (`native_rt_path_state`): the frames whose integrator's constants carried the
  medium's rows (`medium_frames`; a frame the integrator then misses is in `missed` too) and the frames refused with the flag on (`medium_refused`); T7d's water mirror's the same two (`medium_water_frames`, `medium_water_refused`), T7c's frames with the matter's volume (`native_rt_fog_state`'s `path_matter_frames`); per-leg counts (legs fogged, taps uncounted, legs
  without a counted tap) not written (a GPU counter for the sheet if it needs one).
- NAMED LIMIT (T7a's step 2 review, L4): the effect cards on a medium leg (`EffectsComposed` after `FogLeg`) keep their own fog (the fog
  set's DS3 rows, `EffectCardMapOf`), not the medium; a card in a bank seen in a mirror is fogged as today, the surface behind it by
  the medium.

## 8. Witnesses and sheets

- **T7a**: a wet floor or puddle in fog (Firelink, the Cathedral, the High Wall in the morning), a glass pane in fog, a reflective
  floor under the Road's or Farron's banks; lane A's views and saves (`Run-I144Fog.ps1`). The water's mirror (the most visible) waits
  for T7d: T7a's sheet says so.
- **T7b**: a sunlit window over a reflective floor (Anor Londo's hall, the High Wall's chapel). **T7c**: a room inside the banks or
  the mist, the GI with and without.
- Each sheet: today's, T7a, the reference arm; the mirror's pixels' difference x 8; the cost.

## 9. Cost (INFERRED; measured in a whole-PC slot)

Measured (RESULT-08-T7 « Blocks G and D », 2026-12-08, m30, `K` = 6): the medium 0.45 to 0.67 ms on the integrator across the
windows read, 0.53 to 0.67 at matched serials; the default programmes 0.06 to 0.23 ms against T6's module, which differs by more than `FogLeg` (not attributed). The
estimate below stays as written.

Per first reflected leg, `K` taps x (three trilinear reads: light, local light with the validity, and the matter with the matter on) plus the phase
evaluations; one such leg a pixel under one path (`PathPixel`'s `RT_PATH_SINGLE` branch), still one under `rt-path-two.flag` (its diffuse path's
`PathFollow` passes `ws = 0`, so by §3's `any(ws > 0)` rule it takes none). About 18 to 24
texture reads a pixel at `K = 6`: perhaps 0.3 to 0.8 ms at 1920x1080; `K` by roughness the first lever; T7c `K = 2` a leg. The
default programmes (no flag) also hold `FogLeg` behind a branch they do not take: its register pressure may cost them; block D of
`Run-I149T7.ps1` measures the default integrator on the build before `FogLeg` against this one (T7a's step 2 review, L3).

## 10. Risks

- **RR**: the scattered light enters the specular signal, its guide the hit distance of the surface behind; a fog layer nearer than
  the hit may smear in motion (a capture with the camera moving past a wet floor).
- **Hidden cells**: a tap in a cell the eye does not see holds a value up to 16 frames old.
- **The phases kept toward the eye** on `A` and `Loc` (§3 step 3): measured by the reference arm.

## 11. The design reviews

**First** (a fresh Opus, 2026-12-07, `b5ae22e8a`): 2 high, 3 medium, 6 low. H1 the water's mirror hook (no `RT_PATHS`, `RT_PATH_ROWS`,
`frame.path` in its programme; under `RT_PATHS` the RT level's reflections): the estimator beside `FogEval`, the water's mirror T7d.
H2 the matter left out against D-0339's default banks: in T7a and T7c. M1 the identity control could not run: controls rewritten.
M2 two references: returned by `FogTermColours`. M3 the cost basis: `ws > 0` only, `K` by roughness, §9. Lows: the camera and history
slots, the phase's error ratio, the interval, « never stale », `rt_fog_composite_now_`, the count-0 cells.

**Second** (a fresh Opus, 2026-12-07, `0bed169a1`): 1 high, 5 medium, 5 low. H1 the matter's light carried the sun with each medium's
phase toward the eye (the banks' up to 11x on a back-lit view): the matter texture holds extinctions and the banks' shadow factors,
the sun's visibility apart, each phase applied toward the leg (§3 step 5, §6 point 1; since T7a's fourth step review the banks' sun
visibility multiplied out, §6 point 1). M1 no free `mode` bit nor fog slot: `fog_dims.w`
value 1 (not bit 1: lane A) and a new constants row, agreed (§6 point 5). M2 no channel for the validity: its own R8 texture, §9's reads (since T7a's step review, the local light's alpha). M3 invalid taps against
`fog_solve`'s renormalisation (a hidden bank cell a dark hole): the counted taps' mean, the references only without one (§2 point 2,
§3 steps 4 and 5). M4 the eye control tests no turn, no hidden cell, no fallback: the reference arm (§2 point 3 a), the eye arm kept as
a plumbing check with its known residuals named. M5 T7c without in-scattering unsupported, its scope unstated: both, the integrator's
legs only (§5). Lows: the usable predicate and the full rows (§1, §7), the identity test with F7 on (§2 point 3 c), the convexity
geometric and the texel conventions (§1), the closure as a proposed amendment and the later specular legs named (§0, §3 step 7), the
held value and decaying count (§1, §2, §10).
