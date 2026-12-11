# I-0148 step 2: the native passes' pipelines made at first use on an empty store (a census, unverified)

A Sonnet census (2026-12-04, read-only, the tree at `6b64de6d1`), not yet checked by the pilot: a starting map for CONTRACT step 2's
« the native passes' pipelines made at first use on an empty store » (I-0132 R12h step 2's final review M1). Rows marked « ? » were
inferred from a name alone. Paths under `native/`.

## R12d's warm-up as it is

- `StartNativeWarm(device,ser,fog)` (frame/game_bootstrap/01_state.inc:1192), called after `Pipelines().Open` and `Precompile`
  (20_startup_phases.inc:700-703); skipped under WARP, `no-native-warm.flag` or without the rays' scene. One below-normal worker:
  `RtReflections::Warm` (rt_scene.cpp:1306: graphics kinds 0 to `kWarmKinds`-1, 12 with SER, 13 and three fog computes with the fog;
  kind 14, the fog veil, not warmed), `RtLocalLights::Warm` (rt_scene.cpp:1015: RT and PT shade), `WarmSer` (rt_scene.cpp:1325).
  `StopNativeWarm` joins it before the store closes (02_frame_lifecycle.inc:1318). Same `Describe(...)` as the passes, so the render
  thread finds them in the store. Nothing outside the rays' passes is warmed.

## Made at first use, not warmed

| Group | Sites | What a warm-up would need |
|---|---|---|
| Fixed compute | TAA (taa_stage.cpp:43-46), auto exposure (auto_exposure.cpp:46-47), NRD (rt_denoise.cpp:89, at the first NRD frame), fog density (rt_scene.cpp:1216), RtView (rt_scene.cpp:742-744, direct `CreateComputePipelineState`, not the store), the cache (rt_scene.cpp:1397-1399), the probes (rt_scene.cpp:1431-1434), light organize (scene_pass_lighting.cpp:1542 ?), skinned geometry (rt_scene.cpp:333, direct ?) | each stage's root signature (built in its `Open`) and its blob, exposed to a warm function |
| Fixed-format graphics | offscreen and material composition (scene_pass.cpp:34-64), velocity resolve and half size (scene_pass_velocity.cpp:91, 105), cover scale (:125), velocity occlusion (:147), output-size depth (:322), effect layer (scene_pass_frame.cpp:284-292), display (display_stage.cpp:49), HDR10 output (output_stage.cpp:44), post tone (post_tone_stage.cpp:63-125), grading (grading_stage.cpp:64-66), glow (glow_stage.cpp:29), overlay (overlay_pass.cpp:67), RtSunShadow (rt_scene.cpp:814), RtOcclusion (rt_scene.cpp:918, a format argument), RtLocalLights fills (rt_scene.cpp:1059), RrGuides (rt_scene.cpp:1617), FaceGen (game_texture_ingress.cpp:147, 176), movie (scene_pass_views.cpp:444) | the root and the formats (`DisplayStage::Format()`, `OutputStage::SceneFormat()`, `ForwardTargetFormat()`, `FloatFinalFormat()`, `TargetFormat()`); some blobs are the game's (`display_blobs_`, `input.programs`, the native lighting's, scene_pass_lighting.cpp:105-291): only after the engine loaded them |
| Per draw, per material | model draw (model_draw.cpp:519), primitive pass (primitive_pass.cpp:279), effect stage (effect_stage.cpp:176, 601, 626), post draws (post_draws.cpp:64) | a key list: only the saved precompile list covers them |

## For the step

Which of these the empty store's 22 pipelines at the first world frame (`start-8898c03fd`, I-0132 R12h step 2) are was not logged:
a run on an empty store with the store's creations journalled by name comes first, then the fixed ones whose blobs exist at start-up
go into the warm-up through `Pipelines()`, with the same descriptions.
