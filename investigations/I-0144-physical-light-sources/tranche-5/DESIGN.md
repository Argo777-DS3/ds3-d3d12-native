<!-- Fable 5.2 (subagent, D-0315), 2026-11-29: the design of I-0144 tranche 5, the traced volumetric fog. Nothing built, nothing run.
     Statuses: READ = read in this repository's code or records for this design (file:line given); OBSERVED = a study's or the
     census's observation, cited; INFERRED = reasoning, not read or measured; DECISION = this design's choice, the pilot's to
     accept; THOMAS = his to settle. Non-canonical until the pilot has checked the points it builds on. -->

# I-0144 tranche 5: the fog as a lit medium (design)

## 0. Answers first

1. **The volume carries light, not fog** (DECISION). A view-aligned grid (160 x 96 x 64 cells at 1920x1080) holds, a cell, the
   light a medium there would scatter toward the eye: the sun's part as a scalar (visibility x phase) and the ambient's part
   as a colour. No fog parameter enters it. So an area's fog change, a fade and several records in one frame need no reset and
   no « camera record ».
2. **The amounts stay DS3's own formula, evaluated per pixel from the pixel's own record** (DECISION, law « authored »). Only the
   fog's colour changes: `authored colour x (light the fog on this view path receives) / (the area's open-air reference light)`.
   The identity « reference light in, DS3's fog out » is then exact by construction (§9), the amount cannot band, the fog-free
   bubble and the distant scenery stay as authored, and the forward rows, the domes and the effects (5c) need only their colour
   rows rewritten. The study's law (uniform extinction `ln 2 / Dist`, the cap a clamp) is kept as a test flag for the sheets:
   it is not the same amount (finding F2 below) and Thomas has not seen that difference.
3. **Three findings against the brief** (§1): the height term is already anchored in the world and is a ramp in the pixel's
   height alone (F1); the uniform law with the cap as a clamp gives up to six times the original's fog at mid range (F2);
   `ToUpper` and `heightFogDensity` have no role in play (F3).
4. **Four compute or pixel programmes**, all new entry points of `rt_reflect.hlsl` on its root signature: `fog_light` (a sun ray
   and an ambient ray a cell a frame, the history), `fog_sky` (the reference sky, 64 fixed rays), `fog_solve` (the means along
   each column), `fog_apply` (one full-screen pass on the lit HDR right after `GXLightComposite`, whose own fog rows are bound
   to zeros on that frame).
5. **Behind `rt-fog.flag`**; without the flag no new pass runs and no existing binding changes (§10).
6. **Thomas's** (§14): the law (authored amounts or the uniform medium), the albedo above 1 (Irithyll's night is the likely
   case), the phase coefficient's effect on the open-air colour, the horizon seam until 5c.

## 1. What the reading changed (findings)

**F1. The height term is anchored in the world and has no path in it** (READ).
`h = sat(sat((p.y - camera_y + H.w - H.y) * H.z) * H.x)` (`native/renderer/shaders/rt_material.hlsli:548-554`,
`study/DS3-FOG-AND-LIGHT-CREATORS.md` §1.2). The record builder writes the camera's height into `H.w`
(`native/world/light_producers.cpp:554`, `o[15]=h`), so `camera_y` cancels: `h` depends on the pixel's world height above
`mapPos.y + HeightOffset` and on nothing else, not on the distance, not on the camera. STUDY §4.3's « a ramp that follows the
camera's height » and « a layer the player can walk out of » are wrong on the first point and need no change on the second.
Consequence: this term is not a medium along a path; it is a tint by height. The design lights it (§5.4) and keeps its amount.

**F2. The cap is a scale, not a clamp** (READ, arithmetic INFERRED). The original's amount is
`d = sat(a - a * 2^(-(x - DistOffset) / Dist))`: the whole curve is multiplied by `a`. A uniform medium of extinction
`ln 2 / Dist` clamped at `a` reaches the cap at `Dist * log2(1 / (1 - a))` from the camera:

| record (CENSUS-DS3-LIGHT-FOG §3.2, OBSERVED) | original at 30 m | original at 75 m | uniform law reaches the cap at |
|---|---|---|---|
| Firelink m40_00#0: a 0.256, Dist 60, offset 15 | 0.041 | 0.128 | 25.6 m (0.256 from there on) |
| Road of Sacrifices m33_00#0: a 0.35, Dist 30, offset 15 | 0.103 | 0.263 | 18.6 m |
| Irithyll m37_00#0: a 0.7, Dist 1,000, offset 0.5 | 0.014 | 0.035 | 1,737 m (denser than the original before it, by 1/a) |

The uniform law is never thinner than the original (`min(1 - P, a) >= a (1 - P)`), and D-0307's « opacity cap a clamp » as
STUDY §4.3 wrote it multiplies Firelink's fog at 30 m by six. Nothing in the study's
thread shows Thomas saw that figure (INFERRED from STUDY §7's wording). This design keeps the original's amount as the base
law and offers the uniform law on the same sheets (§5.2).

**F3. `ToUpper` and `heightFogDensity` are dead in play** (READ). `FogRecord` computes `f7 = +-1 / max(heightFogDensity, 0.1)`
(sign from `ToUpper`), then `if(flag) f7 = p6` (`light_producers.cpp:545-548`); the global byte is set for the whole session
(`DS3-FOG-AND-LIGHT-CREATORS.md` §1.1, OBSERVED). So `f7 = heightFogIntencity`, whose sign alone says whether the ramp rises
above the base (positive) or below it (negative), and whose value over `heightDist` is the slope a metre.

**F4. No native pass reads the set index from GB3.w** (READ: grep of `gb3` in `rt_reflect.hlsl`, `rt_lights.hlsl`). The index
conversion (rounded or truncated) is the composite's; the worker transcribes it from `GXLightComposite_ppo.asm` (the copy
`DS3-FOG-AND-LIGHT-CREATORS.md` §1.2 cites) before `fog_apply` indexes with it. INFERRED until then: `uint(w * 255 + 0.5)`.

**F5. The sets carry no « camera's set »** (READ, `frame/game_bootstrap/07_scene_lighting.inc:1463-1543`): the sets are the
drawn models' keys in registration order; the view context holds ShadowParam and post keys (`10_options_and_passes.inc:713`)
but no fog key. Choosing « the camera area's record » would need a new engine read. The design does not need one (§5.1).

**F6. « sun 0.8 » is a card's share**, not the sun's strength (READ, `rt_shadow.hlsl:84`): the sun's strength is cbLight's
`Col_0` as authored.

## 2. Vocabulary and units

- `Col0(set)`: cbLight row 4 of a set, `sets.Load4(288*set+64).rgb` (READ, `rt_reflect.hlsl:136,160`). A surface facing the sun
  shows `albedo x Col0` (`DirLights`), so the sun's irradiance is `pi x Col0` in the frame's radiance units.
- The medium's source `J = integral of L_i(w) p(w . v) dw` with the phase `p` normalised to 1 over the sphere. A uniform
  radiance `L` gives `J = L`. The unshadowed sun gives `J = Col0 x Phi(cos) / 4`, `Phi = 4 pi p`, `Phi`'s mean over directions 1.
- Phase (Henyey-Greenstein): `Phi(c) = (1 - g^2) / (1 + g^2 - 2 g c)^1.5`, `c = dot(toward the light, v)`, `v` the unit vector
  from the eye to the cell. `g = 0.2` (ER's value everywhere, STUDY §4.2): `Phi(1) = 1.875`, `Phi(0) = 0.905`, `Phi(-1) = 0.556`.
- The fog colours `FogCol.rgb` (row 1) and `HeightFogCol.rgb` (row 4) are in the lit HDR's units: the composite lerps the lit
  colour toward them before the exposure (READ, §1.2 of the creators' study; the post chain follows, CODE-MAP §1). The design
  multiplies them by a ratio of two lights in the same units, so no exposure or unit constant enters.

## 3. The volume

| | value | reason |
|---|---|---|
| width, height | `W = clamp(8 * ceil(RenderWidth / 96), 64, 256)`, `H = clamp(8 * ceil(RenderHeight / 96), 32, 144)` | a cell about 12 render pixels, multiples of 8 as ER's (STUDY §5.3); 1920x1080 gives 160 x 96, ER's upper end; 960x540 gives 80 x 48 |
| depth | `D = 64` slices | the amount no longer depends on the slices (§5), they resolve the light alone |
| slices | `z(k) = (zn + o) * R^(k / D) - o`, `R = (zf + o) / (zn + o)`, `zn = 0.5`, `zf = 1024`, `o = 4` metres of view depth | ER's logarithmic law with its near offset; cells 0.4 m thick at the camera, 1.2 m at 10 m, 8.8 m at 100 m, 85 m at 1,000 m; `z(32) = 64.0` |
| beyond `zf` | the last slice's means are held; the amounts are closed forms to any distance | nothing is cut at the far plane; what is lost is the light's variation past 1 km |
| `fog_light` pair | 2 x R16G16B16A16_FLOAT 3D: rgb the ambient part `A`, a the sun part `S` | history ping-pong |
| `fog_count` pair | 2 x R8_UNORM 3D: samples accumulated / 255 | a running mean and the hidden cells need a count a cell |
| `fog_mean_d`, `fog_mean_h` | 2 x R16G16B16A16_FLOAT 3D: rgb mean `A`, a mean `S` along the column up to the cell's far face, weighted by the distance fog's profile and by the height ramp's | §6 |
| `fog_sky` | a 16-byte raw buffer: the reference sky radiance, w = 1 once written | §5.3 |

Memory at 160 x 96 x 64: about 33 MB. The textures stay out of the frame graph, with their own transitions inside the two encode
functions, as the probes' buffers do (`scene_pass_lighting.cpp:690-693`, READ).

Cell geometry (one definition, used by every programme and by the C++ mirror):

```
CellPoint(x, y, k, f):  uv = ((x + f.x) / W, (y + f.y) / H);  ndc = (2 uv.x - 1, 1 - 2 uv.y)        // the camera rows' space, no TAA jitter
                        z = SliceZ(k + f.z);  c = (ndc.x / frame.forward.w, ndc.y / frame.position.w, 1)
                        P = frame.position.xyz + z * (c.x * right + c.y * up + c.z * forward)
SliceW(z) = log((z + o) / (zn + o)) / log(R)                                                        // 0 at zn, 1 at zf
VolumeOf(P, camera rows): c = P - position; z = dot(c, forward); ndc = (dot(c, right) / z * forward.w, dot(c, up) / z * position.w)
                        uvw = ((ndc.x + 1) / 2, (1 - ndc.y) / 2, SliceW(z)); valid when z > zn / 2 and uvw inside [0, 1]^3
```

The conventions are `PixelSurface`'s (`rt_reflect.hlsl:471-478`, READ). A pixel maps to the volume by its own ndc with the
jitter removed (as `PixelSurface` does) and its view depth. The mean textures hold, at texel k, the value at the cell's far
face, so a pixel at the continuous slice coordinate `c = D * SliceW(z)` samples `w = clamp((c - 0.5) / D, 0.5 / D, 1 - 0.5 / D)`;
u and v are clamped the same way by half a texel, because the root's only sampler wraps (`rt_reflect.hlsl:129`, READ).

## 4. The light a cell (`fog_light`)

One compute thread a cell, `numthreads(4,4,4)`, `Dispatch(W/4, H/4, D/4)`.

1. **The sample point**: `f = frac(Halton_2,3,5(frame.seed & 63) + hash(cell))` (ER's bases, a per-cell offset so that
   neighbours do not share a pattern); `P = CellPoint(cell, f)`; `v = normalize(P - eye)`.
2. **The hidden cells** (step 5a.6): the depth at the pixel under `P`. If that pixel has a surface nearer than the cell's near
   face, the cell is hidden there this frame: write the reprojected history, the count minus one (at least 0), no ray. If the
   surface lies inside the cell, pull `P` to the surface's near side by the shadow rays' pull-back
   (`frame.offset.x + frame.offset.y * r`). Reason: a sample behind a wall brings the other side's light into the fog in
   front of the wall (the froxel leak), and the hidden cells are half the rays in a closed view.
3. **The sun** (with `RT_REFLECT_SUN`): one ray from `P` toward `frame.sun.xyz` (a point of its disc when `frame.cone > 0`, as
   `HitLight` does, `rt_reflect.hlsl:216-218`), TMin `frame.offset.z`, TMax 1e5, mask `RtMaskSunBits`, the alpha-tested casters
   letting a card's share through. `RtSunFoliage` lives in `rt_shadow.hlsl:85-97` on that file's constants; the worker
   **copies** it into the fog's section as `FogSunShare(ray, card)` and leaves `rt_shadow.hlsl` untouched (a default-path
   shader is not refactored under this tranche). `card` comes in the constants: 0.8, or what the sun pass's test flags say.
   `S = share x Phi(dot(frame.sun.xyz, v)) / 4`.
4. **The ambient**: one ray in a uniform direction `w` of the sphere, as the probes' kernel (`rt_reflect.hlsl:1063-1083`, READ):
   `TraceSurface`; a front-face hit gives `HitRadiance(h, row, w, p, RT_FOG_SALT + 0x10, t)` (the hit's direct light and its
   cache answer, unfogged); a miss gives `SkyRadiance x frame.sky_diffuse.x`; a back-face hit (the point inside a solid) makes
   the sample void (history kept, count unchanged); an unreadable hit counts 0. `A = min(RtFinite(L), RT_CACHE_SAMPLE_MAX) x
   Phi(dot(w, v))`. A cheaper sky-only term was weighed and refused: indoors the bounce is the whole ambient.
   `RT_FOG_SALT = 0x7000` (free between the AO's 0x6000 and the paths' 0x8000, `rt_ao.hlsl:44-47`, READ; the worker adds it to
   that list); the random pixel is `uint2(x + W * k, y)`.
5. **The history**: `Pc = CellPoint(cell, 0.5)` reprojected by `VolumeOf(Pc, previous camera rows)` into the previous light
   and count textures (trilinear). The medium is still in the world, so the camera rows alone are the motion. Invalid outside
   the previous volume or on a reset: count 0. `n = min(n_prev + 1, N)`, `value = lerp(previous, sample, 1 / n)`, `N = 16`
   (a feedback of 0.94 once full, inside the study's 0.9 to 0.95). A running mean converges a new cell in a few frames where a
   fixed feedback would show its first noisy sample for twenty.
6. **Reset** (all counts 0 for the frame): the first fog frame, a serial gap, `velocity->reset` (the cut rule,
   `world/yebis_blocks.cpp:174-178` through `model_frame.h:94`, CODE-MAP §7), a change of dimensions or of slice constants.
   **Not** on a fog record change: the volume holds no fog.
7. **The rate** (the first cost lever, 1 by default): a cell is traced when `(x + y + k + frame.seed) % rate == 0`, else it
   keeps its reprojected history and count.

Local lights are not in 5a (§12).

## 5. The medium from DS3's record

### 5.1 Which record: the pixel's own (DECISION, against the brief's « the camera area's »)

`fog_apply` reads the six rows of the pixel's set exactly as the composite does (`fogs`, 96 bytes a set, the index from GB3.w;
`sets` for `Col0`). The fade between two records is already inside each set's rows (`07_scene_lighting.inc:1539-1543`, READ).
So every pixel keeps its own authored amount and colour, whatever the number of records in the frame, and no pixel can be
fogged by another area's record. The one place a single record a column is needed is the weighting of the means (§6): the
column takes the record of the pixel at its centre. What is left to witness is therefore small: pixels whose record differs
from their column centre's (a diagnostic view, §10) and how many distinct records a frame holds (a journal row).

### 5.2 The distance term (rows 2 `E = (a, DistOffset, 1/Dist, f7)` and 1 `FogCol`)

- **Law « authored »** (the flag's base): `d = sat(E.x - E.x * exp2(-(x - E.y) * E.z))`, `x` the horizontal distance, the
  composite's expression copied from `RtForwardFog`. Read as a medium: a share `a` of the view is covered by wisps of
  extinction `ln 2 / Dist` that start `DistOffset` from the camera; the transmittance is `1 - d`. The cap is honoured in the
  strongest form (never more than `a`), the bubble and the horizontal metric are the original's.
- **Law « uniform »** (`rt-fog-uniform.flag`, STUDY §4.3's): `d = min(1 - exp2(-s * E.z), sat(E.x))`, `s` the distance along
  the ray: no bubble, the cap a clamp. The height term is unchanged under it.
- `Contrast` (rows 1.w and 4.w) is not applied: it brightened the fog by the pixel behind it, a stand-in for light (STUDY §4.3).
  `fog-no-contrast.flag` removes it from the original composite alone, so one sheet shows that removal by itself.

### 5.3 The albedo and the reference light

The authored colour is what the medium returned under the area's daylight (D-0307). For a pixel of set `s`:

```
J_ref(s) = Col0(s) / 4 + sky_ref                       // the unshadowed sun with the phase's mean, plus the open sky
rho      = FogCol.rgb / max(J_ref, 1e-6)               // per channel; bounded: if max3(rho) > bound, rho *= bound / max3(rho)
J_d      = Col0(s) * meanS_d + meanA_d                 // the light the fog on this path receives (§6)
C_d      = rho * J_d                                   // the lit fog colour, in place of FogCol.rgb
```

- `sky_ref` is measured, not typed: `fog_sky` (one group of 64 threads) calls `SkyRadiance` from the camera's position along
  64 fixed directions of the upper hemisphere (a Fibonacci spiral, uniform in solid angle), times `frame.sky_diffuse.x`;
  `sky_ref = 0.5 x their mean` (the lower hemisphere counted black), smoothed by `lerp(old, new, 1/16)`. `SkyRadiance` meets
  the forward instances alone (`rt_reflect.hlsl:286`, mask 0x10, READ), so this is the open sky wherever the camera stands.
  Fixed directions and the smoothing: no flicker (INFERRED; the clouds scroll slowly).
- `Col0(s)` is the pixel's set's own sun, as the surfaces take it: a set whose sun is off (an interior's) has the sky alone as
  its reference and receives no sun in its fog.
- **What it gives**: in the open, unshadowed, `J_d = Col0 Phi / 4 + sky + bounce`: the authored colour times `Phi`'s swing on the
  sun's part (toward the sun up to x1.88, away down to x0.56 at g 0.2) plus the ground's bounce, which the reference leaves out
  (INFERRED +10 to +30 % in a sunlit yard). Under cover the sun's part goes and the ambient falls: darker fog.
- **Night and places without daylight**: the same rule. Where the authored fog is brighter than its reference light
  (`max3(rho) > 1`; Irithyll's cyan under its moon is the likely case, INFERRED, to read in the journal row), the medium
  returns more than it receives. `bound = 16` by default (a numerical guard, journaled when met); `rt-fog-albedo-clamp.flag`
  sets it to 1 (a medium cannot return more than it gets: the fog darker than authored even in the open). THOMAS (§14).
  Where both the set's sun and the sky are zero (a cave's set), `J_ref` is 0 and the fog is black until 5b's local lights.

### 5.4 The height term (rows 3 `H` and 4 `HeightFogCol`)

Amount: `h = sat(sat((p.y - frame.position.y + H.w - H.y) * H.z) * H.x)`, the composite's. Colour:
`C_h = rho_h * (Col0(s) * meanS_h + meanA_h)`, `rho_h` from `HeightFogCol.rgb` as §5.3. The light is the mean over the part of
the path where the ramp grows (§6): the fog a pixel in a pit shows is the fog near that pixel. A layer with a true thickness
(more fog on a slanted path) was weighed and left out: it changes the amount, and F1 says the authors never saw a path there.

### 5.5 The output

`out = c (1 - d)(1 - h) + C_d d (1 - h) + C_h h`, the composite's two lerps in its order. `fog_apply` returns
`float4(C_d d (1 - h) + C_h h, (1 - d)(1 - h))` with the blend `ONE, SRC_ALPHA` on the lit HDR, write mask RGB: no copy of the
target. A pixel without a surface (depth 1) is fogged at the far plane, as the full-screen composite fogs it (§16; GXLightComposite_ppo.asm), its colour from the column's far-face means.

## 6. The means along a column (`fog_solve`)

One thread a column (`numthreads(8,8,1)`), a loop over the 64 slices, front to back. The column's ray is its centre's
(`CellPoint(x, y, ., 0.5)`); its record is the centre pixel's (`E`, `H` of the set GB3.w names; a column without a surface at
its centre takes set 0, which matters only in 5c).

```
x_j = z_j * length(wdir.xz);  y_j = eye.y + z_j * wdir.y;  s_j = z_j * length(wdir)            // at face j, z_j = SliceZ(j)
P(x)  = exp2(-max(x - E.y, 0) * E.z)
Td(j) = authored: max(P(x_j), 1 - 1 / max(E.x, 1))        uniform: max(exp2(-s_j * E.z), 1 - sat(E.x))
wd_j  = Td(j) - Td(j + 1)                                  // the share of this record's fog that lies in cell j
wh_j  = max(h(y_{j+1}) - h(y_j), 0), plus h(y_0) for cell 0
cell j with count 0: skipped (the running sums unchanged)
sumD += L_j * wd_j; wD += wd_j;  mean_d[j] = wD > 1e-6 ? sumD / wD : L_j                      // L_j = (A, S) of cell j
sumH, wH, mean_h[j] the same with wh_j
```

The weights are exact differences of the closed form, so they telescope: a constant light gives that constant, to rounding.
The cap `a` cancels in the authored law's mean (it scales every weight), so only `DistOffset` and `Dist` shape it. Under a density k ≠ 1 (`rt-fog-density-N`, 2026-11-30) it no
longer cancels: the weights are the differences of (a T + 1 − a)^k, the medium `fog_apply` composites (1 − d' = (1 − d)^k).

## 7. The application (`fog_apply`) and what else the frame keeps

- **Where** (READ, `scene_pass_lighting.cpp:483-504`): `EncodeRtFog` (light, sky, solve) right after `EncodeRtProbes`
  (line 368: the cache is resolved, the lights uploaded); the composite at line 485; `EncodeRtFogApply` after the judging
  block and before the lit HDR leaves RENDER_TARGET (line 503), so before Ray Reconstruction's copy (line 504), as today's
  fog is.
- **The composite's own fog off, main view, served frames only**: root CBV 3 (cbFog, b6; `scene_pass_lighting.cpp:311-314, 478`)
  is set to a zero buffer of 32 KiB just before `pass(3)`. With zero rows `d = sat(0 - 0 * 2^0) = 0` and `h = 0`: the colour is
  left (§1.2's formula; « a zero entry leaves c », `rt_material.hlsli:545`). `native_light_constants_[3]` itself is not
  touched: the rays' `fogs` (t6) keep the real rows (`rt_scene.cpp:1226`, READ), so the reflections' and the GI's legs keep
  DS3's formula, as the study asks.
- **A frame the fog cannot serve** (no top level, no traced sun, a failed encode): the zero buffer is not bound, the composite
  fogs as the original, the frame is counted missed. Such a frame is already judged unserved by the rays' own rule.
- **Ray Reconstruction and DLSS**: the fog is in RR's input colour and in the « before transparency » copy, as DS3's is today.
  It is a smooth layer (sixteen samples a cell, then a mean over the path); the guides are unchanged. The medium has no
  motion vector: a shaft moves on screen with the surface behind it, as any volumetric under DLSS (a risk, §13).
- **5a's visible mismatches** (to name on the sheets): the sky domes, the forward rows (hair, glass, some props), the water
  and the effects keep the authored constant colour. Expect a seam at the horizon where the lit fog on far terrain meets the
  dome's constant fog (strongest toward and away from the sun, by `Phi`), a forward object brighter than its neighbours in a
  dark place, smoke sprites pulled toward a colour the scenery no longer has.
- **Menus** (D-0301): `view_ == &main_view_` gates everything.

## 8. Constants, programmes, C++ shape

`RtReflectConstants` (`rt_scene.h:863-885`) and `struct Reflect` (`rt_reflect.hlsl:111-118`) get the same rows appended after
`ser` (432 becomes 592 bytes; every `rt_reflect` programme is recompiled with the longer block and reads none of it):

| offset | field | content |
|---|---|---|
| 432 | `uint4 fog` | light write UAV, light history SRV, count write UAV, count history SRV (bindless slots) |
| 448 | `uint4 fog_mean` | distance means UAV, height means UAV, distance means SRV, height means SRV |
| 464 | `uint4 fog_dims` | W, H, D, mode: 1 on, 2 reset, 4 uniform law, 8 identity, 16 no culling, bits 8-11 the view |
| 480 | `uint4 fog_misc` | the sky buffer's UAV slot, N (history), rate, 0 |
| 496 | `float4 fog_slices` | zn, zf, o, g |
| 512 | `float4 fog_medium` | the card's share, the albedo bound, 0, 0 |
| 528 | `float4 fog_previous[4]` | the last served fog frame's camera rows (right, up, forward, position, their w words) |

- `renderer/rt_fog.h` (new): the constants (`kRtFogNear` 0.5, `kRtFogFar` 1024, `kRtFogOffset` 4, `kRtFogSlices` 64,
  `kRtFogHistory` 16, `kRtFogG` 0.2, `kRtFogSalt` 0x7000, the mode bits), `RtFogDims`, `RtFogSliceZ`, `RtFogSliceW`,
  `RtFogHalton`, `RtFogPhase`, `RtFogDistance(law, E, x, s)`, `RtFogHeight(H, y, camera_y)`: the C++ mirror the tests run.
  The build's parity check (`Build-GameBootstrap.ps1` ~337-356) compares the `#define RT_FOG_*` values with them.
- `RtReflections` (`rt_scene.h:901`): `EncodeFog(...)` (three compute pipelines, `Bind(..., true)`, three dispatches) and
  `EncodeFogApply(..., rtv)` (a graphics pipeline: `rt_reflect_vs`, `fog_apply`, R16G16B16A16_FLOAT, the blend of §5.5, no
  depth), modelled on `EncodeProbes` (`rt_scene.cpp:1288-1320`) and on the GI's draw into a light target.
- `SceneRenderer`: `rt_fog` and the option atomics; `RtFogFrame(slot)` (the gate: main view, the flag, heap open, top level,
  table and rows, `rt_sun_now_`, camera extent equal to the render extent; makes or remakes the six textures and the buffer,
  allocates their slots, as `RtAoFrame` `scene_pass_frame.cpp:1992`); `rt_fog_now_` latched at the frame's start; the plan
  key's bit 8 (free, `scene_pass_frame.cpp:692-698`); `lit_gb_read_` takes `kSerReadState` when `rt_fog_now_` as it does for
  SER (`scene_pass_lighting.cpp:327`: the compute passes read the depth and GB3); `EncodeRtFog`, `EncodeRtFogApply` with
  `graph->Pass("rt_fog_apply", Lighting)` and its uses (the lit HDR written, the depth and GB3 read); `FailRtFog` (off for the
  session, one journal row); `GpuZone::RtFog` and `RtFogApply` (`gpu_zones.h:16`).
- Build: four entries added to the `rt_reflect` list (`Build-GameBootstrap.ps1:372-373`): `cs_6_6 fog_light`, `fog_sky`,
  `fog_solve`, `ps_6_6 fog_apply`; their `.dxil.h` included in `rt_scene.cpp`.

## 9. The identity and the tests without the game

**The identity.** If every cell holds `S = 1/4` and `A = sky_ref`, then `meanS = 1/4` and `meanA = sky_ref` (§6: exact to
rounding), `J_d = J_h = J_ref`, `C_d = FogCol.rgb`, `C_h = HeightFogCol.rgb` (the bound not met), and §5.5 is the composite's
formula with `Contrast = 0`, the amounts being the same expressions on the same inputs. Tolerance, derived: the means pass
through half floats (11 bits: 2.4e-4 relative each, two of them in the ratio), the lit colour is rounded to half once before
the blend and once after: `|out - DS3| <= 1e-3 x (C_d d + C_h h) + 1e-3 x |out|` a channel. Under `rt-fog-identity.flag` the
means are replaced by the reference inside `fog_apply`: the first term goes, two half-float steps of the output remain.

**`Fog()` in `frame/rt_scene_test.cpp`** (CPU, no device):

- layout: the offsets of §8 and `sizeof == 592`; the existing asserts (`sky_diffuse == 176`, `sun == 192`) unchanged;
- dimensions: 1920x1080 gives 160 x 96; 960x540 gives 80 x 48; 2560x1440 gives 216 x 120; 3840x2160 gives 256 x 144;
- slices: `z(0) = 0.5`, `z(1) = 0.899`, `z(32) = 64.01`, `z(48) = 260.4`, `z(64) = 1024`; `SliceW(z(k)) = k / 64` to 1e-5;
- phase: `Phi(1) = 1.875`, `Phi(-1) = 0.5556`, `Phi(0) = 0.9052`; its mean over 4,096 uniform directions 1 within 1 %;
- authored law: Firelink `E = (0.256, 15, 1/60)`: `d(15) = 0`, `d(75) = 0.128`, `d(135) = 0.192`, `d(1e6) = 0.256`; Road of
  Sacrifices `(0.35, 15, 1/30)`: `d(45) = 0.175`, `d(75) = 0.2625`; Irithyll `(0.7, 0.5, 1/1000)`: `d(1000.5) = 0.35`;
- uniform law: the cap met at 25.60 m (Firelink), 18.64 m (Road of Sacrifices), 1,737.0 m (Irithyll);
- colours: Firelink `(0.417, 0.459, 0.524)^2 = (0.174, 0.211, 0.275)`;
- height: `H = (1, -15, -0.01318 / 2, cam)` (Archdragon Peak's values): 0 at and above the base, 0.5 at 75.9 m below it, 1
  from 151.7 m below it; the same for two camera heights (F1);
- the solve's mirror over 64 slices with a constant light gives that constant within 1e-5 for the three records and both
  laws; with the light 1 in slices 0 to 31 and 0 beyond, Firelink's authored mean at the last face is
  `1 - 2^(-(64.01 - 15) / 60) = 0.432` on a horizontal ray;
- the identity on a grid of 1,000 (distance, height, colour) triples: the mirror of §5.5 with `J = J_ref` equals the
  transcription of `RtForwardFog` with rows 1.w and 4.w zero, within 1e-6.

**A GPU test** (`FogPass(gpu)`, only if the test executable can bind `ReflectRoot` without a top level, which `Bind` allows,
`rt_scene.cpp:1209`): a light volume cleared to `(sky, 1/4)`, a synthetic depth and GB3, one set; `fog_solve` then `fog_apply`
against the CPU mirror within the tolerance above. If that plumbing exceeds one step the pilot drops it and the in-game check
of step 5a.3 stands alone.

## 10. Flags, journal rows, diagnostics

Every name goes into `Run-StartupTrace.ps1`'s `-EffectFlags` pattern and its stale list (CODE-MAP §8). Read once at startup
(`20_startup_phases.inc`, beside `rt-sky-diffuse` at 503-505).

| flag | effect |
|---|---|
| `rt-fog.flag` | the volume, the lit fog on the deferred pixels, the composite's fog rows zero on served main-view frames |
| `rt-fog-uniform.flag` | the uniform law for the distance term (§5.2) |
| `rt-fog-albedo-clamp.flag` | the albedo bound 1 instead of 16 (§5.3) |
| `rt-fog-g0.flag` | g = 0 (isotropic: no swing with the sun's direction) |
| `rt-fog-history-8.flag`, `-32.flag` | N = 8 or 32 |
| `rt-fog-rate-2.flag`, `-4.flag` | a cell traced every second or fourth frame |
| `rt-fog-no-cull.flag` | the hidden cells traced too (the leak's A/B) |
| `rt-fog-identity.flag` | the means replaced by the reference light (§9) |
| `fog-no-contrast.flag` | the original composite's rows 1.w and 4.w zero on the main view (a copy of the block; independent of `rt-fog`) |
| `rt-fog-view-N.flag`, N = 1..6 (bounded runs only) | the lit HDR's deferred pixels replaced by: 1 the in-scattering alone, 2 the transmittance, 3 the sun's mean x 4 (1 = unshadowed, isotropic), 4 the ambient's mean, 5 red where the pixel's rows 2-3 differ from its column centre's, 6 the cell's count / N |

Journal rows:

- startup, with the flag: `{"event":"native_rt_fog","on":true,"test_on":"rt-fog.flag","law":"authored","g":0.2,"history":16,"rate":1,"albedo_bound":16,"view":0,"identity":false}`;
- every 600th frame and at the close: `{"event":"native_rt_fog_state","frames":..,"served":..,"missed":..,"resets":..,"dims":[160,96,64],"slices":[0.5,1024,4]}`: a series checks the first row and `served > 0`, `missed == 0`;
- every 600th frame (CPU, from the frame's fog block): `{"event":"native_rt_fog_sets","sets":..,"records":..}`, `records` the distinct 96-byte blocks: the study's « how many records a frame holds »;
- step 5a.7: `{"event":"native_rt_fog_reference","sky":[r,g,b]}` from a 16-byte readback (the probes' readback pattern), from which the sheets' script derives each witness's `rho`;
- a failure: `{"event":"native_rt_fog_failed","what":"..."}`.

The share of pixels whose record differs from their column's is read on view 5's still (its red share by `signalstats`), not
by a GPU counter.

## 11. Cost (INFERRED, to measure with `rt-gpu-measure.flag`)

| pass at 1920x1080 render | work | figure |
|---|---|---|
| `fog_light`, no culling | 983,040 cells: a sun ray, an ambient ray, at its hit a sun ray and one local light's ray: about 3.9 M segments, 0.6 of the GI pass's | 1.0 to 2.5 ms |
| `fog_light`, culled | about half the cells in a closed view, two thirds in the open | 0.6 to 1.5 ms |
| `fog_sky` | 64 rays | negligible |
| `fog_solve` | 15,360 columns x 64 cells, two reads and two writes | under 0.1 ms |
| `fog_apply` | a full-screen pass, two 3D samples, about ten loads | 0.15 to 0.3 ms |

What to cut first, in order: the rate 2, then 4 (the history then covers 32 or 64 frames of wall time: more lag); the cell 16
pixels (120 x 72); 48 slices; the ambient at its hit without the local light's ray. The optimisation is not this tranche's.

## 12. The later steps (plans)

**5b, the local lights.** (Built as [PLAN-5B](PLAN-5B.md) settles it, 2026-11-29, behind `rt-fog-local.flag`: the unshadowed sum in `fog_solve` at each counted cell's centre, each frame; the shadows' ratio in `fog_light`; the account in the RESULT.) The lights of the cell's entry in the world grid (`FogLightCell` over `light_grid`).
A medium's term from the existing kernel: `RtLocalLight` with the surface's normal set to the unit vector toward the light, no
translucency, gloss 0: its `diffuse` is the light's colour times its falloff, times `Phi / 4`. The distance to the light is
floored by the light's stop radius (`RtReflectLightStop`, HitLight's rule): the falloff is unbounded at the source.
First step unshadowed (to see the halos and the cost; the leak through walls shows and is named, ER's known defect). Second
step: one light chosen by its strength with its ray, masks and stop as `HitLight` (`RtLightShadowMask`, `RtReflectLightStop`). The lag: a
third pair holds the **ratio** shadowed / unshadowed with N = 8; each frame multiplies it by the unshadowed sum computed at
once at the cell's centre and adds the product to the ambient part. A torch's brightness and place follow without lag, only
its shadows trail by a tenth of a second. Open: a scattering scale by light family (ER's per-light field), 1 everywhere at
first; a sourceless fill glowing in fog shows itself, which is the families' judgment's business (D-0307).

**5c, the forward rows, the domes, the effects.** Under the authored law their programmes' amounts are already right; only
their colour rows are wrong. Plan: a compute pass after `fog_solve` takes the frame's forward and effect draws (a centre, a
set, the draw's 96-byte record), samples the means at the centre, and writes a patched record (rows 1.rgb and 4.rgb as §5.3,
rows 1.w and 4.w zero) into a GPU buffer the draws bind as their cbFog. One colour an object is right for bounded objects.
It is wrong for the domes and the water, which span the view: for the sky pixels the faithful route is their fog removed
from the dome draws (a zero record) and applied by a native pass on depth-1 pixels, the dome's point from one forward-mask
ray, the colour from the column's far-face mean. That part needs its own design, with 5a's horizon sheets in hand. Under the
uniform law the amounts would have to be rewritten too, which the original programmes cannot express: another reason for §0's
choice.

**5d, the shafts.** `rt-fog-no-screen-shafts.flag`: the LightShaft block's Enable cleared for the drawn pass when the fog is
on (`12_scene_collect.inc:70-78`), the sun's place still read from the block (D-0316). `no-ffx-lightshafts.flag` exists for
the effect shafts 10003 (`21_effects.inc:1690`). Sheets by zone with view 3 beside them (where the volume draws a shaft, the
sun's mean varies across the picture); Thomas's choices by area become a table of areas, a decision record, not a tuned value.

## 13. Witnesses, sheets, risks

Each pair: the same warp frame, AI frozen, the original, the native default, `rt-fog`; measured by region means before any
claim (the project's rule), with view 3 and the `native_rt_fog_reference` row beside.

| place | what the pair shows |
|---|---|
| Firelink, the shrine's interior and the yard (m40_00: a 0.256, Dist 60) | the « veil » over the dark interior gone or not; the open yard within the stated swing of its authored colour |
| The Road of Sacrifices (m33_00: Dist 30, a 0.35, a rising height term 0.245) | the sun's shafts through the trees, the fog under the canopy, the tree tops' tint; the uniform law's sheet here first (the cap at 18.6 m) |
| Farron Keep (m33_00's other ids) | a thick fog with water: the forward mismatch at its worst, for 5c |
| The Cathedral of the Deep (m35_00: Dist 30, a 0.245) | a covered place: darker fog, the windows' shafts; the leak with and without `rt-fog-no-cull` |
| Irithyll (m37_00: Dist 1,000, a 0.7, the moon) | the albedo's question: unbounded against the clamp; the far mountains; the horizon seam |
| The High Wall's arches, the Catacombs or Irithyll Dungeon | the shafts 5d would retire; a place without daylight (black fog until 5b) |

Risks, each with what answers it:

- **Looks worse in the open** by the phase's swing or the bounce: `rt-fog-g0`; the identity flag shows the plumbing is not the cause.
- **Black fog underground** until 5b: named on the sheets, not patched (D-0262).
- **A brighter fog than its light at night** (albedo above 1): the journal row names the areas; the clamp flag.
- **Lag**: sixteen frames on a change of light or after a fast turn (new cells converge by their count); N by flag.
- **Leaks**: cells across a wall (the culling step; the two-flag A/B), the cache's answers behind thin walls, a sun ray through open geometry (as on surfaces).
- **Banding**: none in the amount (per pixel); the light's means are 85 m thick at 1 km: far shafts are soft, not stepped (INFERRED).
- **Shafts trailing under DLSS** when the camera moves fast: the medium has no motion vector.
- **The automatic exposure**: darker fog in dark views lowers the mean it reads; it may lift those views (D-0280): measure with and without it.
- **Every `rt_reflect` programme recompiled** by the longer constants: the default frame's code paths are the same, but the review should confirm it on a default witness pair.
- **Not at risk under the authored law**: the fog-free bubble, the distant scenery. Both are at risk under `rt-fog-uniform`.

## 14. Open points

For the pilot:

1. §5.1 departs from the brief (the pixel's record, not the camera area's). If refused, a camera record needs an engine read (F5).
2. The set index's conversion (F4) and the composite's exact use of root CBV 3 on every lighting variant, before step 5a.3.
3. Appending to `RtReflectConstants` against a second constant buffer: the first is one line a programme, the second touches the root.
4. Whether a missed fog frame keeping the original's fog is acceptable under a test flag (§7), or should be judged unserved.

For Thomas, on the sheets:

5. The law: the authored amounts lit (this design) or the uniform medium (D-0307 as the study wrote it; F2's figures).
6. The albedo above 1 at night: unbounded (the authored colour kept in the open) or clamped (no medium returns more than it receives).
7. `g = 0.2` or 0.
8. The horizon seam and the forward mismatches until 5c: acceptable for a flag, not for a default.

## 15. Step 5a, in order (one worker and one build each)

| # | step | files | exit check |
|---|---|---|---|
| 1 | `rt_fog.h` and `Fog()` | `renderer/rt_fog.h` (new), `frame/rt_scene_test.cpp` | `rt-scene.txt` passes with §9's numbers; no runtime file touched |
| 2 | the constants' rows, `rt-fog.flag`, `fog-no-contrast.flag`, the gate without passes | `rt_scene.h`, `rt_reflect.hlsl` (struct only), `rt_scene_test.cpp` (layout), `scene_pass.h`, `scene_pass_frame.cpp`, `scene_pass_lighting.cpp` (the contrast copy), `20_startup_phases.inc`, `Run-StartupTrace.ps1` | the layout asserts; without a flag the start check and a default witness pair unchanged; with `fog-no-contrast` its journal row and a sheet against the default |
| 3 | `fog_apply` under `rt-fog-identity` and the zero rows | `rt_reflect.hlsl`, `rt_scene.cpp/.h`, `scene_pass_lighting.cpp`, `gpu_zones.h`, `Build-GameBootstrap.ps1` | `rt-fog` + `rt-fog-identity` against `fog-no-contrast` alone: region means of the lit HDR within 2 % at Firelink and the Road of Sacrifices (the frames are stochastic, a per-pixel compare is not possible); `served > 0`, `missed == 0`; no `graph_barrier_mismatch`; Ray Reconstruction on |
| 4 | the textures, the read state, `fog_light` with the sun alone, the history, `fog_solve` (distance means), views 3 and 6 | `rt_reflect.hlsl`, `rt_scene.cpp/.h`, `scene_pass_frame.cpp`, `scene_pass_lighting.cpp`, `Build-GameBootstrap.ps1` | view 3 at the Road of Sacrifices shows the trees' shafts, 1 in the open looking across the sun; a still camera's view 6 full after 16 frames; a cut resets (the `resets` count) |
| 5 | the ambient ray, `fog_sky`, the full ratio | `rt_reflect.hlsl`, `rt_scene.cpp` | view 4 dark in the Cathedral, sky-coloured in the open; the first lit sheet at Firelink |
| 6 | the hidden cells, the height means | `rt_reflect.hlsl` | `rt-fog-no-cull` against the default of the flag at the Cathedral: the wall's rim; the zone's GPU time down; the tree tops at the Road of Sacrifices |
| 7 | the remaining flags, views 1, 2, 5, the reference's readback and its journal row, `native_rt_fog_sets` | `rt_reflect.hlsl`, `rt_scene.cpp`, `scene_pass_lighting.cpp`, `20_startup_phases.inc`, `Run-StartupTrace.ps1` | each flag's startup row; the reference row at the six places |
| 8 | the sheets of §13 and the cost table measured | the investigation's scripts | Thomas's eye; §14's points 5 to 8 |

Each code step is followed by `review-step` (WORKFLOW). Nothing in 5a changes a default.

## 16. The pilot's settlement (Opus 5.5, 2026-11-29)

- §14.1 accepted: the pixel's own record (F5: the sets hold no camera record; the fade is already in each set's rows). Both
  laws stay behind flags; the base flag takes the authored amounts, the uniform law is `rt-fog-uniform.flag`, and F2's figures
  go on the sheets beside D-0307's wording so that Thomas chooses with them (no decision recorded before his choice).
- §14.2, F4 READ by the pilot: `GXLightComposite_ppo.asm` lines 130-132 (the study's copy,
  `C:/Users/User/Tools/DS3-Decompilation/study-ws12/ds3-code/`): `mul r1.y, r1.y, 255; ftoi r1.y, r1.y; imul r1.y, r1.y, 6`:
  the index is `int(w * 255)`, truncated, not rounded; `fog_apply` copies that expression exactly. The root CBV 3 binding on
  every lighting variant is the worker's to check at step 3 against `scene_pass_lighting.cpp` (the `pass()` helper).
- §14.3: appended to `RtReflectConstants` (one constant buffer); the default witness pair at the step reviews confirms the
  default frame unchanged.
- §14.4: under the test flag a missed fog frame keeps DS3's fog and is counted `missed`; a series requires `missed == 0`.
- The steps are grouped for the reviews: A = 5a.1 to 5a.3 (the mirror, the constants, the gate, the apply under the identity),
  B = 5a.4 to 5a.7 (the light, the history, the solve, the ambient, the culling, the remaining flags and rows), then the runs
  and sheets (5a.8) through the coordinator's slots. One `review-step` a group; one complete build a group, review fixes
  batched before it.
