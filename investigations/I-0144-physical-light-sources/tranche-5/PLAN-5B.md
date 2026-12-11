# I-0144 tranche 5b: the pilot's specification (Opus 5.5, 2026-11-29; DESIGN §12 « 5b », settled here)

Written at 5a's merge for the thread that builds it; one worker a step on this text, a step review each (WORKFLOW).

5b.0 made the traced fog the default frame's (D-0320, merged 2026-11-29; `no-rt-fog.flag` a bounded run's way back); 5b.1 and 5b.2 work under it, their own flags test tools until Thomas settles their defaults.

## 5b.0 The traced fog made the default (Thomas, 2026-11-29 17:55 Paris, `cmsg_01WS3kM3ZoUH1zM6HanT1et6NnLGLPDU6DwJJ2spoxxq3X`, relayed by the coordinator with his words: « Oui le brouillard tracé par défaut puis volumétrique »; D-0320 to record with his words when the default lands)

- `rt-fog` becomes the default frame's (its flag retired from the patterns as D-0318's were; a way-back flag, `no-rt-fog.flag`, gives DS3's composite fog). Under it the pilot's recommendations below. Before the merge: the fog's first runs under DLSS Quality with Ray Reconstruction (M2 below) and a default witness pair against `main`.

### The recommendations, first applied inside the flag (the coordinator, 2026-11-29 17:24, citing Thomas's message `cmsg_01WS3kM3ZoUH1zM6HanT1et64Ba8SrQQiLn3P9cTxbBzaA` of 08:27 Paris: « Suivez votre recommandation pour pas bloquer le chantier comme cette nuit »; the default stays his, CONTRACT « Safety »)
- Under `rt-fog` the albedo bound is 1 (was 16). `rt-fog-albedo-free.flag` gives back 16 (the way back). `rt-fog-albedo-clamp.flag` retired
  (its name out of the code, Run-StartupTrace's pattern and stale list, Run-I144Fog.ps1's knobs part, the comments).
- rt_fog.h: `kRtFogAlbedoBound=1.0f`, `kRtFogAlbedoFree=16.0f`; the Fog() tests that use the bound follow.
- The law stays authored (uniform a flag), g 0.2 (g0 a flag), the seam: nothing changes.
- Journal: the startup row `native_rt_fog`'s `albedo_bound` 1 (16 with the free flag).
- 5a's final review, carried here: M1 the identity through the colour path (under `rt-fog-identity` J_d = J_h = J_ref with the rho and the bound kept, then the two check pairs again); M2 the first runs under DLSS Quality with Ray Reconstruction (the identity pair and one lit run at Firelink: served > 0, missed == 0, no `graph_barrier_mismatch`); L2 the runner checks `albedo_bound` and `g` for their flags and counts `graph_barrier_mismatch` rows (none allowed); L4 the apply's constants built before the composite's rows are zeroed; L5 the no-contrast copy from a CPU block, not read back from upload memory; L6 the zero buffer made under the flag; L7 the RT_FOG defines nothing reads removed or read.

Carried from 5b.0's reviews (2026-11-29): a bounded-run flag that makes the fog fail once (FailRtFog on its first frame), run with
5b.1's runs: the game closes after its message (`native_rt_fatal`, « volumetric fog: »); a fog miss that is not a latched failure (an
extent mismatch in RtFogFrame) shows DS3's fog without closing: to judge as an unserved cause if it can persist; the mode bit
`kRtFogOn`, set and read by nothing, settled with the new `RT_FOG_LOCAL` bit.

## 5b.1 The local lights in the medium, unshadowed (`rt-fog-local.flag`, under the default fog)
- Where: `fog_solve` (not `fog_light`: the light volume is the history; a local term written there would lag 16 frames and pollute it).
  For each cell (column id.xy, slice j) the cell's centre `FogCellPoint(uint3(id.xy,j),0.5)`; its local light, added to the cell's
  ambient part (l.rgb) before the weights, for a counted cell only (the test as now, `count > 0.5/255`: a cell of count 0, hidden
  behind a surface, void or not yet traced, stays skipped; a known limit: its glow is lost, as its sun and ambient are; the step review's L4).
- The term: for each light k of the point's cell in the light grid (`LightCell`; outside the grid: none, a named limit: the grid is
  256 x 128 x 256 m about the camera; without the grid, `no-rt-light-grid.flag`, the whole list as HitLight, that test tool's choice), `RtLocalLight(lights[k], s, dl, tl, sl)` with `s.position` = the point, `s.normal` = the unit
  vector toward the light, `s.eye` = v (camera to point, unit), gloss 0, translucency 0; take `max(dl,0)` x `FogPhase(dot(l, v))` x 0.25
  (the sun's convention in fog_light: share x Phi / 4, compared with Col0 / 4 in the reference). The distance is floored by the light's
  stop: when the point is nearer the light than `stop` (HitLight's expression: a flame's `to_light[0].y`, else
  `max(min(frame.sun.w*reach, RtLightRadiusMax), 0.1)`, reach as HitLight's), evaluate at `light.position - l*stop` instead.
- Mode bit: `RT_FOG_LOCAL 32` (kRtFogLocal) in fog_dims.w, set by `rt-fog-local.flag`; the startup row gains `"local":true|false`.
- No new diagnostic view: view 4 (the ambient's mean) then shows the ambient and the local lights together (said in its comment).
- Cost: one loop over the cell's lights per cell (160 x 96 x 64 cells); measured later (`rt-gpu-measure`), optimisation deferred.

## 5b.2 The local lights shadowed (`rt-fog-local` keeps its name; the shadow on by default under it, `rt-fog-local-unshadowed.flag` the way back)
- In `fog_light`, after the ambient: pick one light by its unshadowed strength at the cell's centre (the luminance of the term
  above over the lights `fog_solve` sums there; RIS as HitLight, its draws `RtRandom2(uint2(pix.x, pix.y+(k+1)*dims.y),
  frame.seed, RT_FOG_SALT+0x30)`: a pixel word no other draw of the pass takes, every other one's y being below dims.y),
  trace its shadow ray from the sample point (HitLight's mask `RtLightShadowMask`: the split rule, `RT_LIGHT_SHADOWED`,
  `RT_LIGHT_NO_ADDED` under `RT_REFLECT_ADDED_SPLIT`; its stop `RtLightStop`) and write the visibility (1 / 0) into a third
  running mean (a ratio texture pair, R16G16_FLOAT: the ratio and its count, ping-pong as the light pair, N = 8, reset with the
  volume, reprojected with the same weighted trilinear; no light lit at the centre: keep the history). The pair and its four
  slots are made only under the flag (a play session has none); `rt_fog.h`'s `RtFogRatioHistoryOf` and `RtFogRatioStep` mirror
  the read and the step, with tests.
- In `fog_solve`, the unshadowed sum of 5b.1 x the cell's ratio (the ratio 1 where its count is 0).
- Lag: a torch's brightness and place follow at once (the sum is fresh), its shadows trail by N = 8 traced draws (8 frames at
  the rate 1, more under a rate flag or where the cell is hidden, void or its centre lit by no light).
