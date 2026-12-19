Archived 2026-12-18 from .project/ROADMAP.md (workstream 12: 12.1's and 12.2's file lists, and « Two lanes without stepping on each other »), text as it stood.

- Its files: `rt_fog.h`, `place_rules.h`; in `shaders/rt_reflect.hlsl` the fog entries (`FogEval` to `fog_probe`, `fog_density` to `fog_solve`);
  `cover_light.h`, `shaders/cover_scale.hlsl`, `scene_pass_lighting.cpp`, `game_bootstrap/07_scene_lighting.inc`, the lights'
  and the sun's parts of `12_scene_collect.inc`, the bloom (`glare_stage.*`, `post_glare*`), I-0144's runners. Size L.

- Its files: `streamline_host.*`, `rt_denoise.*`, `shaders/rr_guides.hlsl`, `raytracing_base.*`, `rt_probes.h`,
  `shaders/rt_lights.hlsl` and `.hlsli` (the sampling), `upscaler.h`, frame generation in `backend.*` and
  `02_frame_lifecycle.inc`; in `rt_reflect.hlsl` the GI, NRD compose, cache and probe entries (`GiMean` to
  `spec_compose`, `cache_update` to `probe`; ReSTIR GI and the `_ser` entries removed by I-0149 tranche 10). Size M.

#### Two lanes without stepping on each other (D-0332)

- Each lane: its own worktree branch from `main` (STATE « Pilot branch », one entry a lane), its own build folder and object
  cache (`-Out`, `-Cache`), its own run labels (`i144-` for A, the new investigation's for B). Shared files (`rt_reflect.hlsl`
  outside both lists, `scene_pass_frame.cpp`, `scene_pass.h`, `rt_scene.*`, `01_state.inc`, `Build-GameBootstrap.ps1`,
  `rt_scene_test.cpp`): small hunks in a lane's own block, `main` merged into the branch before each merge, the second to merge
  resolves. If both must reshape `rt_reflect.hlsl` the same week, A first moves the fog's entries into `shaders/rt_fog.hlsli`
  (a pure move, merged alone).
- The PC: one game at a time, every slot through the coordinator; during a measuring run the other lane builds nothing (no
  Ghidra, no clangd, no heavy agent); one merge at a time, the merging lane's launcher rebuild and start check passed before
  the other merges. A has priority on the ASUS; B's OLED runs when Thomas is there, its cost measures in a whole-PC slot.
- At 50 % of the weekly limit no lane stops, exceptionally (Thomas, 2026-12-03 08:39; D-0248's 90 % and 99 % stand).
- **Lane A's brief** (D-0351): 12.1 and 12.2 (I-0144, I-0148) in the pilot's order; only their files.
- **Lane B's brief**: 12.3 (I-0149), its tranches in DESIGN §8's order (RESULT « Next »); only 12.3's files and one-line hooks
  in lane A's. Each lane: Opus 5.5 high, `resume-thread`, its own branch.


### 13. Materials and textures (T1)

- Thomas's own copy de-lit and upscaled; he publishes them himself, outside the installer.
- Steps: the replacement folder read by the renderer; the tool chain (chaiNNer, Real-ESRGAN, texconv) and a per-zone
  procedure; one pilot zone judged by Thomas; the rest of the game in batches; the real texture-quality row and the
  anisotropy apart ([wish](../../wishes/TEXTURE-QUALITY.md)); DirectStorage only if the loads ask for it.
- The characters first (Thomas, 2026-11-16): skin, hair and faces after Elden Ring's shaders and material settings, read
  read-only and remade as ours, its files local trials only (D-0279).
- The de-lighting is judged after 12.1; the tooling may be prepared before. The upscale holds the GPU: never during a measure.
  Pilot: Opus 5.5 high for the chain, Sonnet 5.5 for the batches. Size L.
- A dome's painted glow, which nothing in 12 moves (option 3, `rt-sun-light.flag`, turns only the disc meshes; DESIGN-SUN §4), is retouched here.
- After the pilot zone (Thomas, 2026-12-01 00:42 and 00:44): the normal maps redone or strengthened and DS3's specular and
  gloss maps taken up for the traced lighting; then the geometry improved without being redrawn (subdivision, displacement by
  family, sharp edges kept), its cost weighed in 15. Quotations and message ids in the [archive](../2026-12-03/ROADMAP.md).
- Open: the altar cloth (I-0144, D-0339 F2).
- 13a to 13c are the matter, what the rays do with it 12.3's (13d moved there, D-0332).


#### 12.3 The PT traces everything (opening bullets)

- Thomas, 2026-11-26 (« je veux tout tracer avec le PT »): a true path tracer, not a modified RT; three sub-settings at the RT
  level (lighting, shadows, reflections); traced: reflections, refraction and transparency, light through skin, wax and leaves,
  caustics, volumes with real shadows, particles and spells that light and reflect (13a to 13c's traced side).
