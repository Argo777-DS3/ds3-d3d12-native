# The traced fog as a modern medium (12.1, D-0333, D-0334): study

Lane A, 2026-12-04. Thomas: no copy of the original's fog numbers; a better, more modern medium, the original's art direction kept
(D-0333); finished render proposals, dare (D-0334); look at recent games for references (07:05).

## What is wrong today (OBSERVED, I-0144 RESULT « 12.1 »)

- 34010010's nave: the traced fog scatters almost nothing; DS3's composite fog at the same frozen moment gives back +5 to +14 of luma
  and the original's bluish veil over the nave (`tranche-6/c34/sheet-c34-fog.png`).
- Archdragon Peak's bridge (`crop-bridge-br4.png`): Thomas finds the fog « moche » and the winged statues in the third plane stand out
  (INFERRED: too little medium or too little light in it at that distance; and D-0329's turned sun lights them from the front).

## Why, in the design (READ, tranche-5 DESIGN §4, §5.3)

The lit fog colour is `C = rho x J`, `J` the traced light at the cell (the sun's share, one ambient ray with its cache answer: the bounce
is in it), and `rho = FogCol / J_ref`, bounded to 1 (D-0320). `J_ref = Col0 / 4 + the reference sky` is an outdoor light. An interior's
authored `FogCol` was chosen by DS3's artists against the interior's own dim light, so divided by an outdoor `J_ref` it gives a small albedo,
then multiplied by the nave's dim `J`: twice small. The original's veil is its art; the native loses it there. Read in `i144-c34-s1`'s
journal (`native_rt_fog_rho`, `native_rt_fog_state`): nine sets, four records; the bound met by 5 sets (`FogCol`) and 6 (`HeightFogCol`);
record 1's `FogCol` (0.20, 0.23, 0.24) against `Col0` (1.0, 0.73, 0.52) gives rho (0.63, 1.13, 1.74), scaled by the bound to (0.36, 0.65,
1.0): a factor 1.7 lost on every channel; the reference sky (0.067, 0.022, 0.008) is a dim red sky. The rest of the loss is `J`, the nave's
own light against `J_ref` (not read: the volume's light is not journaled).

## What recent games do (references, visual and published; nothing downloaded or copied)

- Froxel volumes lit by every light, extinction and in-scattering integrated per cell, the indirect light on the medium from the probes
  (Frostbite, Hillaire, SIGGRAPH 2015: <https://www.slideshare.net/DICEStudio/physically-based-and-unified-volumetric-rendering-in-frostbite>;
  Wronski, SIGGRAPH 2014: <https://www.advances.realtimerendering.com/s2014/wronski/bwronski_volumetric_fog_siggraph2014.pdf>).
- Unreal Engine 5: every light has its own scattering intensity in the fog; Lumen gives the fog its (lower resolution) global
  illumination, emissive surfaces light it; the sky light's in-scattering colour can be overridden by the artist (« Fog Inscattering
  Color »), the art lever beside the physical light; low global density with a strong forward lobe for shafts, local volumes where a
  place wants thickness (<https://dev.epicgames.com/documentation/unreal-engine/volumetric-fog-in-unreal-engine>,
  <https://dev.epicgames.com/documentation/unreal-engine/environmental-light-with-fog-clouds-sky-and-atmosphere-in-unreal-engine>,
  <https://www.unrealengine.com/tech-blog/unreal-engine-5-goes-all-in-on-dynamic-global-illumination-with-lumen>).
- The Last of Us Part II: a view-frustum voxel grid composited with the world, artefacts of the grid kept down
  (<https://history.siggraph.org/learning/volumetric-effects-of-the-last-of-us-part-two-by-kovalovs>); Alan Wake 2: fog, particles
  and water in one transparency system, the fog carrying the mood (<https://remedygames.com/article/how-northlight-makes-alan-wake-2-shine>).

The common idea: the medium's light is physical (every light, the bounce), its colour and amount are art-directed per place.

## Proposals (the pilot's, to build and show on sheets)

- **M1, every light in the medium**: the local lights scatter by default (today `rt-fog-local.flag`, shadowed since 5b.2): candles and
  braziers get their halo, a nave its glow. Physical, no art lever.
- **M2, the place's own reference**: `J_ref` taken from the place's own traced light (the light volume's mean over the view, smoothed over
  seconds) instead of the outdoor reference, so `rho` is the artists' colour against the light they had: the nave's veil keeps DS3's hue
  and level on average, the physical light shapes it (bright by windows and flames, dark in corners). The art lever the references use,
  derived from DS3's own records.
- **M3, density**: DS3's authored amounts as the base; a place that wants more thickness (the Peak's far plane) through its record's
  density, judged on the sheets (the existing `rt-fog-density-*` flags first).
- **M4, the lobe**: g 0.2 today; a two-lobe phase (a forward lobe for shafts and halos, a back lobe for the veil's body) if the sheets ask.

## Exploration before code (existing flags, 34010010's four held moments, each beside DS3's fog by share bit 33554432)

`tranche-6/c34/run-c34-split.ps1 -Variants '33554432:1500 0:1500' -Flags <flag>`: `rt-fog-local`, `rt-fog-albedo-free`,
`rt-fog-density-200`, then the best together; then the Peak bridge (Read-I144Bridge's views). M2 needs code: built after the exploration
says how far M1 and M3 go.

Outcome (2026-12-04, RESULT « M2 on 34010010 »): M2 built and run; it brings the veil back within 0.4 to 3.7 luma of DS3's fog. M1 (the
local lights) draws the window's shaft but lifts the frame by 9 to 13 over M2; g 0.6 changes little. M3 not run yet (the bridge first).
