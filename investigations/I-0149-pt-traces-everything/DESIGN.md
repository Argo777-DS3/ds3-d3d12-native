# I-0149 DESIGN: the PT traces everything (workstream 12.3)

Written 2026-12-04 (Paris) by lane B, read-only (no build, no run). Its facts carry file:line references or the record they come
from; what is not read is said so. The censuses behind §2 were made by Sonnet subagents and checked against the code where a
decision rests on them (§10 lists what was checked).

## 0. In short

- **What Thomas asked** (ROADMAP 12.3, 2026-11-26 01:58 to 05:09): « je veux tout tracer avec le PT »; the PT level a true path
  tracer, « not a modified RT »; at the RT level three sub-settings (lighting, shadows, reflections) « comme Cyberpunk fait »;
  (Thomas, 2026-12-08, D-0346: « Le PT n'a pas de niveau, que le RT, idem pour les 3 sous réglages », « Le PT c'est déjà le réglage
  Ultra en soit »: the PT one choice, the RT setting's Ultra, no Low, Medium or High and no sub-settings of its own; « the PT level »
  below names that choice);
  traced: reflections (water, metal, wet floors), refraction and transparency (glass, crystal, water in depth), light through skin,
  wax and leaves, caustics (water, glass), volumes with real shadows, particles and spells that light and reflect; the cover's
  fills occluded by the rays at the PT level (2026-12-02 11:50); his RT presets at the end (workstream 15).
- **Where the PT level is**: DS3's deferred lighting chain with traced terms inserted in it (§2): the sun lit by DS3's own deferred
  programme with a traced mask, the local lights by `pt` (one RIS light a pixel), the diffuse bounce by `gi` (one cosine path a
  pixel, ReSTIR GI), the specular ambient by `trace` (one GGX path a pixel), each with its own BRDF (DS3's Blinn-Phong for the
  direct light, Lambert for the bounce, DS3's environment term for the specular), composed by DS3's GXLightCmbAlbedo and
  GXLightComposite. Glass, water's depth, skin, leaves and particles are not in the rays' light transport at all. That is
  « a modified RT ».
- **The proposal**: one path integrator for the PT level (`rt_path.hlsli`, a new file: §4), from the G-buffer's surface as its first
  vertex, the same physically based BSDF at every vertex, next-event estimation of the sun and the local lights at every vertex (the
  cover's fills at the pixel alone, by the `fills` pass with their rays: D-0331), BSDF sampling for the rest (the sky, the emissive hits, the bounce), Russian roulette
  and the radiance cache to end the paths; its result written into the deferred targets DS3's composite already reads, so the
  composite, the forward rows, the fog's application and the post chain stay. Then, tranche by tranche: the dielectrics (glass,
  crystal, water seen in depth), skin and translucent leaves, the effects in the rays, the medium on the paths, caustics, and
  ReSTIR PT if the noise asks it.
- **Order** (§8): T1 the integrator, T2 its bias check and cost, T3 the RT level's three sub-settings in the backend, T4 the dielectrics, T5 the effects in the rays, T6
  translucency (DS3's back-light: banners, candles, leaves; skin's traced subsurface, T6c, deferred), T7 the medium on the paths, T8 caustics, T9 ReSTIR PT. Each picture change on before/after sheets (D-0268, D-0334).
- **Thomas's decisions** (§9): the BSDF's look at the PT level (DS3's lobes or one physical BSDF), who makes the three
  sub-settings' menu rows, and the PT level's frame budget: taken by the coordinator on his delegation (2026-12-04), settled by
  lane B under D-0334 (§9).
- **The review** (a fresh Opus, 2026-12-04, before any code): 5 high, 11 medium, 5 low findings, each answered in §4.5; T1 is written
  to those answers.

## 1. The frame challenge (METHOD « Architectural frame challenge »)

- **Recover or redesign.** Elden Ring has no path tracer to copy (I-0128 R8-PLAN §1); its RT is studied, not a model (D-0236).
  The design therefore follows the published real-time path tracers, read as general knowledge and from their documents: NVIDIA's
  RTX Path Tracing sample (RTXPT, from Falcor: one path a pixel from a raster or traced first hit, NEE with ReSTIR DI, SHaRC,
  nested dielectrics, volumes, RR; [RTX Path Tracing](https://developer.nvidia.com/rtx/path-tracing/)), the RTX Kit's ReSTIR PT
  ([RTX Kit](https://developer.nvidia.com/rtx-kit); present in the pinned RTXDI library, `third-party/rtxdi-library-f12037fa/Include/Rtxdi/PT/`),
  the real-time subsurface scattering of SIGGRAPH 2025's Advances course (ReSTIR path tracing with diffusion profiles,
  [slides](https://advances.realtimerendering.com/s2025/content/sss-siggraph-2025-advances-published.pdf)), ray-guided water caustics
  and photon caustics ([NVIDIA's water caustics](https://developer.nvidia.com/blog/working-with-ray-traced-water-caustics-in-dxr/),
  [Ray Tracing Gems II ch. 30](https://developer.download.nvidia.com/ray-tracing-gems/rtg2-chapter30-preprint.pdf)), RTX Remix's
  traced particles ([its release](https://www.nvidia.com/en-us/geforce/news/rtx-remix-advanced-particle-system-release/)). The
  shipping path-traced games keep a raster first hit (general knowledge; one forum source, not authoritative), as this design does.
- **What stays DS3's** (D-0195: the data DS3's): the G-buffer, the materials' textures and parameters as the records read them
  (`rt_material.hlsli`), the light list and its strengths (D-0293), the sky's forward slices, the fog's medium (lane A), the
  composite's emission and the forward rows, the post chain.
- **The defects not copied**: the split estimators' double counting risk and their four BRDFs (§2); the fixed dose cover
  without occlusion at the PT level (Thomas, 2026-12-02); a path that ends at glass.
- **Unknowns**: the noise of one path a pixel under RR against today's two (H1, §7), the cost of the dielectric layer at the first
  hit, the effects' geometry in the rays (their vertex data after the effect stage's compute: not read).

## 2. The PT level today

Sources: the census of the passes (Sonnet, §10), `native/renderer/scene_pass_lighting.cpp:370-560`, `shaders/rt_lights.hlsl`,
`shaders/rt_reflect.hlsl`, I-0128 and I-0148's RESULTs. The level is `rekindled-settings.ini`'s `level` (`Level::Rt` the default,
`rekindled_settings.h:33-46`); the PT runs only on the frames Ray Reconstruction denoises (D-0265; RR On and locked there).

| Order | Pass (file) | What it traces at the PT level | Where it lands |
|---|---|---|---|
| 0 | the sun's shadow (`rt_shadow.hlsl` `fill`, `trace`) | one ray a pixel toward the sun, in its cone on RR's frames | the mask DS3's sun programme reads (row 6) |
| 1 | the cache (`cache_update`, `cache_resolve`) | SHaRC's update paths, 3 bounces, one in 5x5 pixels | the hash grid the hits read |
| 2 | the probes (`probe`) | 128 rays a probe for the forward rows' and effects' ambient | their SH constants |
| 3 | the fog (`fog_light` ... `fog_solve`, lane A) | a sun ray and an ambient ray a cell, one local light a cell | the fog's means, applied after the composite |
| 4 | the specular (`trace_hit_path`, or `trace_hit_ser` with `ser_apply`) | one GGX sample a pixel, its path 2 vertices (`PathFrom`), each hit lit by `HitLight` (a sun ray, one local light's ray) | `SpecularAcc` (env target), read by GXLightDeferredAO; RR's specular hit distance |
| 5 | GXLightDeferredAO (DS3's) | none | the cover's GB4 ambient and the specular ambient into the light targets |
| 6 | the sun (DS3's DDirLightShadowed1) | the traced sun's mask (`rt_shadow.hlsl`) | the light targets |
| 7 | the local lights (`pt`) | one light a pixel by RIS over its tile, one ray to a point of its sphere | the light targets |
| 8 | GXLightCmbAlbedo (DS3's) | none | albedo x light into target 2 |
| 9 | the GI (`gi_temporal` or `gi_temporal_ser`, `gi_spatial`, `gi_shade`) | one cosine path a pixel (`gi_paths` 1), 2 vertices, ReSTIR GI's reuse | added into target 2 (GB2 x (1 - F0) x L) |
| 10 | the SSS (DS3's GXSssBlurX/Y) | none (screen space, on the irradiance) | target 2 |
| 11 | GXLightComposite (DS3's) | none | the lit HDR |
| 12 | the fog's application, RR's guides, the forward rows, the effects, the post chain, RR | none | RR takes the final HDR (forward rows and effects in it), its guides GB2, EnvBRDFApprox2, GB0 with the roughness, the specular hit distance alone (`streamline_host.h:94`) |

The traced occlusion (`rt_ao`) runs at the RT level only (D-0308: at the PT level each source's ray). Its costs (I-0148 step 2, `build-s7b`, before D-0335 and D-0336; 1280x720, RR, held still): the frame 14.7 ms at `m37hall`, 15.3 at
`m40chair`; the GI 7.4 to 8.1 ms; RR 1.6 ms; the RT level's whole frame 10.2 to 11.3 ms. At 1920x1080 with SER (I-0132 R11b, Firelink): the PT frame 18.8 ms, its specular 3.5,
its GI 8.3; the local lights 0.1 to 0.3 and the sun's shadow 0.1 to 0.2 (I-0128 R8a). The two paths a pixel are the PT level's cost.

What this is not: the direct light uses DS3's Blinn-Phong lobes with separate diffuse and specular light colours
(`rt_lights.hlsli:49-104`), the bounce Lambert, the specular ambient DS3's environment term `SpecularTerm`; the sun's light at the
first vertex is never traced as a light, only its mask; a path's hit gets no translucency and no transmission
(`rt_reflect.hlsl:341`); a transparent or forward slice is passed over by the view's rays and opaque to the casters' (the materials'
census: `RtSliceKeep`, `rt_scene.cpp:236-251`); the water's rays make only its reflection texture (R6c), its refraction is the raster's
screen copy; the effects and particles are not in the acceleration structure (the lights' census: no effect geometry in
`rt_scene.*`); the skin's SSS is DS3's screen-space blur of the irradiance; the cover's fills (D-0328, dose 1) light without a ray.

## 3. Principles

1. **One estimator a light path.** Every light reaching the eye through a surface is counted by exactly one technique: NEE for
   the sources a ray cannot hit (the sun's cone, the local lights' spheres, the fills), BSDF sampling for what a ray hits (the sky,
   emissive surfaces, other surfaces); MIS only where both can reach the same source (none in v1: the local lights and the sun are
   not geometry; the sky is sampled by the BSDF alone, its dome being forward slices).
2. **One BSDF.** The same material model at the first vertex and at every later one, evaluated and sampled by the same code;
   energy conserving; its inputs DS3's (albedo, F0, gloss, normal, translucency, the SSS id) as the records read them.
3. **The composite stays.** The integrator writes the deferred targets DS3's composite reads (the diffuse light before albedo, the
   specular), so emission, GB4's cover, the forward rows, the fog's application, the SSS where kept, the post chain and RR's guides
   keep their places; the passes it replaces are not drawn at the PT level (D-0251: removed where the traced equivalent is accepted).
4. **No cheat** (D-0262): no fill light, ambient or cube in place of a traced answer, but D-0328's cover, which the PT level gives
   its rays (Thomas, 2026-12-02).
5. **Budget first.** Each tranche states its cost at 1280x720 on the RTX 4070 Ti Super (the PT level's render size under DLSS
   Performance at 1440p) and is measured in a whole-PC slot before it becomes a default.
6. **Departures behind the PT setting.** The PT level is an option above the RT default (`rekindled_settings.h:33-46`); a strong
   look change lives there and is shown on sheets (D-0334: play freer, cutscenes faithful).

## 4. The integrator (T1)

### 4.1 The programme

A new `shaders/rt_path.hlsli`, included by one line at the end of `rt_reflect.hlsl`, so that it uses the hit functions already
there (TraceSurface, HitLight's parts, SkyRadiance, the cache's query, the light grid) without moving them: the only hunk in the
file both lanes touch (ROADMAP 12 « Two lanes »; a pure move of those functions was weighed and left: it would conflict with lane
A's hunks for nothing). Its entries are built from `rt_reflect.hlsl` like `trace_hit_ser`: a ray generation programme with shader
execution reordering (I-0132 R11b, `lib_6_9`, `RT_RAYGEN`) and a pixel-shader fallback, only for the PT level. Its outputs reach the
heap through slots in the constants (as `ser`'s), so `Reflect` takes at most one row more.

### 4.2 A pixel's path

1. **Vertex 0** from the G-buffer (depth, GB0 normal, GB1 gloss, GB2 albedo, GB3 F0 and the light set): a raster first hit, as
   today. Its diffuse albedo is taken as 1 in the BSDF (the estimate comes out demodulated by GB2), GB2 still weighing the lobes.
2. **NEE at every vertex**: the sun (one direction in its cone, `frame.cone`, through `RtMaskSun`; no shadow floor, D-0262) and one
   local light drawn by RIS over the vertex's cell of the light grid (its target, by default since T2, the diffuse's luminance times
   max(N·L, 0) plus DS3's specular's, the drawn light lit in DS3's terms (§4.3); under `rt-path-physical-specular.flag` the cheap
   luminance of its colours times max(N·L, 0), the BSDF evaluated for the drawn light alone), one ray to a point of its sphere (the twins of `rt_lights.hlsl`'s
   RtLightAim and RtLightSeen). The cover's fills are **not** in the integrator: D-0331 gives the rays' hits none, and at the pixel
   the existing `fills` pass (`rt-fill-traced.flag` with `rt-cover-shadowed.flag`) draws them in DS3's own terms with their rays,
   occluded as Thomas asked on 2026-12-02 (the review's H1 and M7). GB1.z's baked sun mask is not applied (M5: judged on the
   interior sheet, a test flag if the sun leaks).
3. **One path at the pixel** (the default since T2's sheet: H1 and H3, 15.7 ms against 23.4 at the High Wall on build-t2g, before
   option b, alike to the eye; RR's specular hit distance then only where the path drew the specular lobe, open in motion),
   its lobe drawn from the mixture. `rt-path-two.flag` (a test tool, T1's default) follows two, one a lobe: a cosine draw for the
   diffuse (weight 1 − E), a GGX visible-normals draw for the specular (weight F·G2/G1 times the multiple-scattering factor), today's
   two secondary rays, RR's specular hit distance on every pixel (M2).
4. **The later vertices**: TraceSurface through the view's mask; a miss takes the sky's forward slices (`SkyRadiance`), except
   within the sun's cone, which NEE already counts (H4); a hit adds its emission (`HitEmission`), then NEE and one BSDF sample drawn
   from the lobes' mixture (one-sample MIS between the lobes), Russian roulette from the second traced hit (R11a's rule). Vertices:
   `rt-bounces.txt` counts traced hits (D-0256, 2 by default; L1); the last takes the radiance cache's answer (`HitAmbient`).
5. **Fog**: the specular path's light is fogged along its first leg by `RtForwardFog` from the hit's set, as today's reflections
   are (L2); the diffuse's not (DS3's fog is the eye's, R7a). T7 replaces this with the medium.
6. **Outputs** (H3): three scratch targets (the diffuse, the specular, the specular's first-hit distance), then
   - the diffuse, divided by GB2 alone (its 1 − E kept), added to light target 0, which GXLightCmbAlbedo multiplies by GB2;
   - the specular, whole, added to light target 1, which the composite adds as it is;
   - both added inside the local lights' pass, after GXLightDeferredAO has overwritten the targets, with that pass's additive blend;
     SpecularAcc is cleared on those frames, so no ambient specular is counted twice;
   - RR's specular hit distance from the specular path's first hit; RR's albedo guides stay GB2 and EnvBRDFApprox2 (RR
     demodulates the specular by its guide and multiplies it back: a guide off the integrator's own E costs detail, not bias).

### 4.3 The BSDF

- **Specular**: GGX with the visible normals' sampling, α = r² from DS3's gloss (`RtRoughnessOf`, INFERRED mapping, I-0119),
  Schlick's Fresnel on F0 with DS3's grazing weight (its climb (1 − F0)(1 − c)⁵ times the gloss², as GXEnvMapRegion weighs its
  pre-integrated term at N·V, rt_reflect.hlsl's `SpecularTerm`; T2, the chair's sheen: the wall's 90th percentile 0.10 to 0.13
  under Schlick's whole climb, 0.02 to 0.05 weighted, DS3's lobes 0.01 to 0.02, RESULT), a height-correlated Smith term, the
  multiple-scattering compensation 1 + F0 (1 / E_ss − 1) (Fdez-Agüera's form of Kulla-Conty). E(F0) = F0 (S − w W) + w W (w the
  gloss²) from a 24 x 24 table of this lobe's own directional albedo on square-root axes (S at F = 1, W Schlick's share; by VNDF
  Monte Carlo, 360 000 samples a cell): RR's EnvBRDFApprox2 fit, tried first, is up to 25 % off
  this model at grazing rough angles and made a rough metal reflect 1.26 of the light in the furnace (RESULT « T1 »).
  The local lights' direct light is DS3's (option b, the default since T2's sheet; RESULT « The chair's grazing sheen »): its
  specular RtLocalLight's Blinn-Phong lobe × F0 (no 1 / N·V: the GGX lobe left a damp sheen twice DS3's on the rock at a grazing view,
  CHAIR), its diffuse Lambert × (1 − F0 / 2), the light drawn on both terms' luminance; the sun, the bounces and the emission keep
  the BSDF. `rt-path-physical-specular.flag` (a test tool) puts the GGX lobe back on them.
- **Diffuse**: Lambert times albedo times (1 − E·MS), what the specular lobe with its compensation does not reflect (energy
  conserving between the lobes); the local lights' direct diffuse, by default since T2, Lambert × (1 − F0 / 2), DS3's.
- **The units** (H2): DS3's direct light is Col × N·L × albedo with no 1/π, so DS3's colours are a radiance times π. The
  integrator's directional light is E = π·Col, a local light's intensity I = π·Col with DS3's falloff of its kind (the point's
  diffuse max(1/d² − 1/R², 0), its specular 1 − sat(d²/R²); the spot's cone and modes as `rt_lights.hlsli`): a white Lambert
  surface keeps DS3's brightness, and the direct light is in the bounce's, the sky's and the emission's unit.
- **The light's colours** (§9 decision 1): DS3 gives a light a diffuse and a specular colour. By default the specular lobe takes the
  specular colour as an artistic factor (b); `rt-path-one-colour.flag` takes the diffuse colour on both lobes (c, the purest);
  `rt-path-ds3-lobes.flag` puts DS3's own terms back for the sources (the positive control, M10).
- **What DS3's lobes become**: the Blinn-Phong exponents, the `N·L^0.1` factor, the legacy points' reflection lobe and the wrapped
  translucent diffuse are not reproduced by the integrator but on the local lights' direct light (DS3's own since T2, RT_PATH_DS3_SPECULAR) (their equivalents: the GGX lobe, the dielectric and the diffuse
  transmission lobes of §5). The RT level keeps DS3's. The translucency is missing until T6 (M4), so the default does not switch
  before T6.

### 4.4 What the PT level stops drawing

With `rt-path.flag` (a bounded run, the PT level, the fills traced and out of the raster): the sun's deferred pass, `pt`, the GI's
passes (`gi_temporal`, `gi_spatial`, `gi_shade`) and `trace_hit`, on the frames the integrator draws (a missed frame draws the
chain as before). ReSTIR GI stays the PT level's default (D-0265) until T2's sheet; no default switch before T6 (the coordinator on
Thomas's delegation, 2026-12-04). Only once Thomas accepts the switch do those passes leave the PT level (D-0251; ReSTIR GI's
entries, which run only there, then go, its reservoirs reused if T9 brings ReSTIR PT).

### 4.5 The review and its answers

A fresh Opus reviewed this design against the code before any code (2026-12-04 18:05). Each finding and what T1 does with it:

| Finding | Answer |
|---|---|
| H1 the fills at every vertex break D-0331 | The fills leave the integrator: the `fills` pass draws them at the pixel with their rays (§4.2 step 2). |
| H2 units and falloffs not stated | E = π·Col, I = π·Col with DS3's falloffs (§4.3); the DS3-lobes control (M10). |
| H3 factors lost or doubled in DS3's targets | Each output's target, blend, order and factor named (§4.2 step 6). |
| H4 double counts | The sky skipped within the sun's cone; the effects' emission (T5) seen by primary and specular legs only, or MIS, decided at T5 with their point lights; lane A's emitters that become lights leave HitEmission (agreed with lane A when they land). |
| H5 lane A's file | Four one-line hooks in `scene_pass_lighting.cpp` calling lane B's new `scene_pass_path.cpp` (the coordinator's agreement, lane A told). |
| M1 D-0265, D-0251 | ReSTIR GI stays the default; the switch judged at T2, not before T6 (§4.4). |
| M2 the cost claim | Two paths at the pixel (today's rays); RIS on a cheap target, the BSDF for the drawn light only; T2 measures one path against two at a fixed ReSTIR state, apart from ReSTIR on and off. |
| M3 the cache's estimator | T1's last vertex reads the cache as filled today (DS3's lobes, no fills); H2's long-path reference (no cache) shows the difference; `cache_update` rewritten if it is seen. |
| M4 translucency | No default switch before T6. |
| M5 GB1.z | Not applied; the interior sheet judges it, a test flag if the sun leaks. |
| M6 the unserved-frame rule | `gi_served` and cause 8 count the integrator's frames (EncodeRtLights' served). |
| M7 the fills' shape | Kept: DS3's terms in the `fills` pass (H1). |
| M8 no free mask bit | T4 and T5 filter record flags on the candidates (RtKeeps' way), tested in `rt_scene_test.cpp`. |
| M9 T4 not feasible as written | §5.1 rewritten at T4 (2026-12-05) from the programmes' census: the traced answers go into the screen reads DS3's own forward programmes make (t44, t45, t55), no second compose and no RR transparency layer (H6 its risk); thick dielectrics opaque to NEE (T8 carries that light). |
| M10 controls blind to shared errors | `rt-path-ds3-lobes.flag` (today's direct light within noise); the BSDF's white furnace computed before the first run (RESULT « T1 »: the table it asked for). |
| M11 cutscenes | Cutscenes take the DS3-lobes flag's terms when the switch comes (D-0334: faithful); T1 is a test tool. |
| L1 to L5 | Vertices count traced hits; the specular fogged; smoke as a caster put to Thomas at T5 (D-0318); one row in `Reflect` (`path`, 864 bytes); `rt_path.hlsli` guarded by `RT_PATHS`. |

## 5. The materials beyond opaque (T4, T6)

### 5.1 Dielectrics: glass, crystal, water in depth (T4)

Rewritten at T4's opening (2026-12-05, lane B), as the review's M9 asked, from two censuses (Sonnet, read-only; the materials' in
[t4/CENSUS-DIELECTRICS.md](t4/CENSUS-DIELECTRICS.md), the native path's summarised here with its file:line, rechecked by the pilot
where a choice rests on it). The first form (a transmission G-buffer, a second path at the pixel, the raster's draw of those slices
left out, RR's transparency layer) is withdrawn: the data do not ask for it and the way it needs into RR is research-only.

**What the game has** (OBSERVED, the census over the 664 forward programmes):

- **No glass family and no refraction but two.** Glass is `GXFlver_ColDifSpcBumpTrIbl` with blend 2 (`M[ARSN]_tr_al`, `_al_tr`;
  class 2): a lit alpha card, its alpha the texture's × the vertex's × the instance's, its tint the diffuse × FC_DifMapMulCol, no
  scene read; « Tr » is the translucency scale (the opaque `_tr` MTDs are candles and wax, T6's). Its reflection is
  `ibl × (1 − rlr.a) + rlr.rgb × spec` with t44 `g_RLRTexture`, DS3's screen-space reflection, which the native binds SYSTEX_ZERO
  (`08_model_programmes.inc:1245`) and whose IBL cubes D-0262 removed: **glass reflects nothing today**. Witnesses: m51_00's stained
  glass (7 pieces), m37_00's `Glass` and `ガラス2` (Irithyll); m37's lit windows are `Interior` emissive cards (no glass), the ice of
  m45 and m51 opaque. The family's members also hold cloud cards (`sky_cloud_*` in o008940, o008950): the rule is the family's
  (D-0150), the sheet shows what it does to them.
- **The crystals**: `RecursiveCrystal` (bit 0x200000, class 2; c3100's three materials, c6020's two): `lerp(lit × color_0,
  (1 − F) × t45(uv + float_2_0 × N.xy), t4.a × float_0_0)`, t45 the scene copy (`scene_pass.h:378-382`), a screen shift, not Snell;
  its reflection t44 as glass.
- **The water**: the five `GXFlver_Water*` families (I-0125 STUDY-WATER-FAMILIES): t54 the reflection (traced since R6c), t55
  `g_RefractionTexture` the scene copy C1 taken after the 0x1F rows (`scene_pass_frame.cpp:946`), read twice, the distorted read
  `u + dot(N, B) × FC_WaterFogParam0.w × 10 / (10 + depth)`, `lerp(t55, lit and fogged, the shore's mask)`.
- `FC_IOR` is declared by 592 programmes and read by none: the indices are ours (water 1.333, crystal 1.55: general knowledge).

**The design: the PT level traces what DS3's own programmes read from the screen** (D-0195: the game's architecture adapted; R6c
did it for t54). The forward programmes keep drawing glass, crystals and water (their look stays theirs and 13's; the composite, the
forward order, RR's ColorBeforeTransparency snapshot and the effects unchanged), and on the integrator's frames three traced
targets replace three screen reads:

1. **t55, the water's refraction**: per pixel, the eye's ray finds the nearest water slice before the opaque depth (WaterAt's mask,
   its triangle's geometric normal); there the ray refracts by Snell (1.333; total internal reflection takes the mirror direction)
   and the integrator's PathFollow gives the light arriving along it (the bottom lit by NEE, its bounces and the cache, fogged along
   its first leg as the specular's is). Pixels without water copy C1, so the programme's distorted read and its alpha test find
   the screen it expects; the programme then adds its own bump shift (small: × 10 / (10 + depth)), kept. The absorption by depth
   stays the programme's look (13a's: « the transparency by depth »), no Beer term added in T4 (none doubled).
2. **t44, the glass's and the crystals' reflection**: per pixel, the nearest dielectric slice (a new record flag on the TrIbl blend-2
   and RecursiveCrystal slices, filtered on RtMaskForward's candidates as RtKeeps does: no free mask bit, M8; a texel of alpha 0 passed
   over) before the opaque depth: its material at the hit (RtMaterialAt: its bumped normal), the mirror direction, PathFollow's light
   along it; rgb that light, a = 1, so that the programme's own `rlr.rgb × spec` weights it (DS3's specular colour and map; the cube's
   share 0). Elsewhere (0, 0, 0, 0), SYSTEX_ZERO's value. Bound only to the dielectric slices' draws (per programme set, as
   AdmitNativeWaterSlots binds t54 by its policy bits); every other forward draw keeps SYSTEX_ZERO, so hair or a cloud card in front
   of glass never reads the glass's reflection. One mirror ray (no mip: the programme's gloss-chosen level clamps to the top).
3. **t45, the crystals' refraction (thick)**: where the nearest dielectric is a crystal, the ray refracts in (1.55), is traced inside
   against the crystal's own slices (the dielectric records only) to its exit, refracts out (inside reflections up to four, a total
   internal reflection taking the mirror), then PathFollow; elsewhere the scene copy, as the programme's shifted read expects. Bound
   only to RecursiveCrystal's draws; t45 stays the copy for the effects' distortion (0x2D, 0x31). The programme's own (1 − F) and
   `float_2_0` shift kept.

As built (T4): three full-screen passes of the integrator's build, `path_water` (kind 21, after C1), `path_glass` (22, at the forward
block's start) and `path_crystal` (23, after C2 or C4), one a target; the design's single pass (`path_layers`) walked the eye's ray once (the nearest water,
glass and crystal candidates before the opaque depth), after C1 on a water frame, at the forward block's start otherwise
(`scene_pass_frame.cpp:946`, `:965`: the shared file's small hunks). Behind `rt-path.flag`'s frames (the integrator's lighting,
whose PathFollow it calls), on by default there, `rt-path-no-dielectric.flag` the way back (a test tool); nothing changes at the RT
level or outside the integrator's frames.

**What this does not trace, and where it goes**: the paths' later vertices still pass through glass and crystals unchanged (thin
glass's straight-through is the eye's blend; a path meeting a crystal or water from a hit: T8 with the caustics); the casters'
rays still stop at glass (stained glass casts a full shadow today, its coloured light T8's: « a window's light »); the water's
surface stays the raster's flat mesh (no wave displacement natively: the census, 13a's); RR sees these layers as today's water
reflection (H6). The original's shoreline fade and depth tint, the crystals' screen shift and the glass's alpha are kept as theirs.

**Its exit**: sheets at m51's stained glass, m37's glass, a crystal lizard (c3100) and the water at the High Wall and the Road of
Sacrifices, before and after, `-Still`; the pass's cost in the integrator's frame (`native_rt_gpu`, the whole PC) written on them.

**Its review** (a fresh Opus, 2026-12-05 17:30, read-only, against the code: 3 high, 8 medium, 4 low). The answers below amend
the three items above; where they differ, the answer holds.

| Finding | Answer |
|---|---|
| H1 the bindings are made at the collect and reused across collects (`08_model_programmes.inc:1219-1245`, `:1453-1476`), the integrator decided per frame on the render thread (`RtPathFrame`); offscreen collects share the admission | t55 needs no binding: the traced refraction is written **into C1 itself**, at its water pixels, between `scene_pass_frame.cpp:946` and `:947` (C2 overwrites the resource right after; nothing reads it between). t44 and t45: persistent targets bound once, main view only (offscreen keeps SYSTEX_ZERO and the copy, as `:1252` guards the light grid), written by the forward block on **every** main-view frame: traced on the integrator's frames, zeros (t44) or the copy (t45) on the others (cutscenes, frames without a traced sun, RR off), so a draw never reads a stale target. |
| H2 C1 carries the eye's fog (the composite's, lane A's medium applied at `scene_pass_lighting.cpp:566`); PathFollow fogs only the first leg from the water point | The refracted light is read from the screen first (H3's answer): a C1 texel carries its own fog from the eye. Where it must be traced, it is fogged as the composite fogs a pixel, from the eye over the eye-to-water plus the inside distance (RtForwardFog on that virtual point); lane A's traced medium is not applied to that fallback (recorded). |
| H3 a traced hit is lit unlike the pixel beside it (no fills, the rays' material, no decals) | **Screen first**: the refracted ray is traced to its hit (Snell, the geometry's own intersection), the hit projected into C1 and read there when it is on screen and not hidden (its depth against the t56 copy's); traced with PathFollow only off screen or hidden. The light at that point is then the integrator's own pixel estimate, decals and fills included; the cost falls (M7). The same for the crystals' exit point, in C2. |
| M1 RecursiveCrystal's G-buffer programme names its textures `RecursiveCrystal_snp_0_Texture2D_N`: no material record by role (`12_scene_collect.inc:2195-2199`) | T4 adds its body's decode (t4 albedo, t3 normal, t5 gloss and F0, `color_0`) to the collect and `rt_material.hlsli`, last of T4's steps; until then the crystals keep the copy (no traced t45 or t44 for them). |
| M2 the crystal programme shifts its read by `float_2_0 × N.xy`: double bending inside, the copy at the silhouette; crystals read C2 on a water frame | t45's crystal target is made after C2 (C2 then its crystal pixels traced), and each crystal pixel `q` is traced for the point `q − float_2_0 × N(q).xy` whose shifted read lands on `q` (the shift's inverse to first order); the silhouette's ring judged on the sheet. |
| M3 t44's one mirror ray drops the programme's blur by gloss (its level `min(6.5 − 0.0254 g, 6)`) | One GGX sample of the hit's lobe (`RtRoughnessOf`, the visible normals), not the mirror: rough glass stays rough. |
| M4 stacked dielectrics share one value a pixel | Recorded as a limit: the nearest layer's value; the family's cloud cards behind glass the sheet shows. |
| M5 the water's mask is C1's alpha 0 (written by WatDpt); the opaque depth the t56 copy's; a ray generation needs the copy outside PIXEL_SHADER_RESOURCE | The water pixels are C1's alpha-0 texels, kept 0; the opaque depth the t56 copy's (`:944`); the pass a full-screen pixel shader (`path_trace`'s form), so the copy's states stay the forward block's. |
| M6 H6 understated: t55 and t45 full-resolution paths, refraction off RR's guides | H6 amended (below): a still noise measure with its positive control and a moving refraction capture before the sheet; the screen-first read keeps most texels the composite's own. |
| M7 no cost, a full-screen walk of the forward mask (the sky's dome is on it) | Budget: the pass at most 1 ms at 1920x1080 on the integrator's frame (`native_rt_gpu`, the whole PC); measured first with the walk bounded by the t56 depth; a coverage mark (a free stencil bit, 0x20, from the dielectric slices' depth-tested pre-draw) if over. |
| M8 the 0x21 order runs C1 inside `forward_tail` among the effect stage's passes, with failure capture (`:929-933`, `:1093`) | The pass puts back the effect stage's bindings (through run_tail's rebind); as built it marks the frame missed on a range error and stops there (the final review's L5). |
| L1 PathFollow's salt leaves `path` 0 to 3, the pixel's 0 and 1 in use | The layers draw their own salt base. |
| L2 `08_model_programmes.inc` and `12_scene_collect.inc` are outside ROADMAP's shared list; the hooks sit by lane A's veil passes | Asked of the coordinator for lane A's agreement before the code (small hunks in lane B's own blocks). |
| L3 the census's Slime line rests on a mis-copied disassembly | Not load-bearing; noted in the census. |
| L4 water seen from below, total internal reflection | As written. |

### 5.2 Translucency: leaves, wax, cloth and skin (T6)

Rewritten at T6's opening (2026-12-06, lane B, the thread after T5b's merge) from DS3's light programmes and a census of the
materials ([t6/CENSUS-TRANSLUCENT.md](t6/CENSUS-TRANSLUCENT.md)); the first form above (a random walk for skin, a diffuse transmission
lobe for leaves) is replaced by what follows. Reviewed before code (the answers below the design).

**What DS3 has** (OBSERVED unless marked):

- **One translucency input**, GB1.y = t = 0.1 × FC_TranslucencyScale × COLOR1.y, written by the families that carry it (TrIbl and
  Slime, SSSIbl, the DOL « reference » form, Pom, SnowLt's second pass: GBUF-FAMILIES §0 to §18; 0 in Ibl, Grass, MultiBlend);
  FC_TranslucencyScale is the material's GX05 item (`18_resource_admission.inc:527`, 1.0 on the characters' SSS and translucent
  materials: NPC-FAMILIES-STATIC §2.2), COLOR1.y the vertex colour painted by the artists. Where it is non-zero: the census and the
  G-buffer's own GB1.y ([t6/CENSUS-TRANSLUCENT.md](t6/CENSUS-TRANSLUCENT.md): Firelink's candles 0.49, the High Wall's banners 0.1).
- **The sun** (GXLightAcc_DDirLightShadowed1, `evidence/I-0125/artifacts/dxbc/GXLightAcc_DDirLightShadowed1_ppo.asm:196-219`): its
  diffuse plain Lambert sat(N·L) whatever t, plus where t > 0 a back-light term into the diffuse target,
  10 t × Col_0 × w_0 × sat(L·(−V))^32 × ((max(V·N + 1, 0)) / 2)², **not shadowed**: the Lambert and the specular take r5.yzw (t32.z
  times the floor's lerp by t32.w, the mask's shadow: lines 177-181, 186, 221), this term r6.x alone (FC_SsaoWeight's lerp by t32.x,
  the occlusion: lines 182-184, 199); no (1 − F0). Light 1, a fill, the same (the `fills` pass keeps it: D-0331's cover).
- **The local lights** (`rt_lights.hlsli` RtLocalLight, from the GXLightAcc programmes): where t > 0 the diffuse wrapped,
  max(N·L + 10 t, 0) / (1 + 20 t), and a back-light term sat(L·(−V))^(32 TL.y) × back² × TL.x × Diff × 10 t (TL the light's
  TransLightParam), unshadowed (`pt` sums it over every light of the tile without a ray: `rt_lights.hlsl:241-287`).
- **Skin's subsurface**: DS3's screen-space blur (GXSssBlurX/Y, Jimenez's separable kernel of a five-Gaussian profile, its width and
  per-channel strength by FC_SSS_ID: `07_scene_lighting.inc:612-680`, `light_producers.cpp:612-660`) on light target 2 between
  GXLightCmbAlbedo and the composite, where the stencil bit 4 marks the SSS class; it runs on the integrator's frames too
  (`scene_pass_lighting.cpp:517`), so skin keeps DS3's softness at the PT level today. SSSIbl also writes t.
- **What the integrator did before T6**: t was never read (`rt_path.hlsli` PathDirect's `ls.translucency=0`; the sun's pass, which held
  the sun's back-light, is not drawn on its frames): every translucent surface loses its back-light at the PT level. That is T1's
  review M4 and the reason the default does not switch before T6.

**The design** (as the review below amended it). One estimator for the light through a translucent surface, a lobe of the BSDF on
the far side of its plane, fed by the same t, shadowed as every traced light is:

1. **The transmission lobe** (the light leaves on the eye's side, straight through, slightly spread). DS3's sun term made a lobe
   with its cosine: for l on the far side of the pixel's plane (g, the geometric normal turned toward the eye, g·l < 0),
   T(v, l) = f_t · |N·l| = (10 t / π) · sat(l·(−v))^32 · b(v)² · |N·l| · A · S(v), b(v) = max(N·v + 1, 0) / 2, A the albedo (1 at
   the pixel: demodulated by GXLightCmbAlbedo), S(v) the diffuse share 1 − E·MS at v (what leaves through the front interface).
   Under the sun (E = π Col) at normal incidence it gives DS3's 10 t Col × S (S about 0.96; DS3's occlusion weight w₀ is 1 at the
   PT level, where rt_ao does not run: D-0308); the cosine is the departure (a sheet crossed at a grazing angle receives less per
   area: an oblique banner glows less than DS3's). Its directional albedo τ(v) is 0.589 t at N·v = 1 with N = g (a Monte Carlo of
   the lobe, `evidence/I-0149/artifacts/t6/lobe.py`), at most (20/33) t whatever the bump, (20/33) t |N·v| b² within 3.5 % down to
   N·v = 0.3 (the lobe choice's weight), so the diffuse reflection takes (1 − (20/33) t) everywhere the BSDF is evaluated or sampled (energy
   kept, §3.2; at oblique views more is taken than the lobe sends: light lost, none made). **Option b's departure** (the final
   review's M2): the local lights' direct light at a translucent vertex keeps DS3's own wrapped diffuse (RtWrapped, max(N·L + 10 t, 0)
   / (1 + 20 t)) beside the back-light, without the share, as DS3 lights it; its cosine-weighted albedo is (1 + 10 t)² / (1 + 20 t) for t
   up to 0.1 and 40 t / (1 + 20 t) above (1.33 at t 0.1, 1.81 at the candles' 0.49), at least 1 for every t > 0: above the bound. Option a (`rt-path-physical-specular.flag`) keeps the bound; the runner's
   `ptphys` and `ptphys0` arms separate the transmission from the wrap. The transmitted light goes into the diffuse
   estimate (DS3 puts its term there: GB2 multiplies it).
2. **The side and the far side.** The plane g decides which side a light or a direction is on, everywhere (the choice between
   reflection and transmission, the lobe's support, the rays' origin); N enters the cosines alone. The far side's rays leave from
   PathFarSide's point: one closest-hit probe from just past the sheet along −g (up to 1 m); a back face of a surface that is not
   alpha-tested met first means the pixel closes a **solid** (a candle's wax: t 0.49 at Firelink), and the far side's rays leave
   from that exit point, moved off it, so that the solid does not shadow itself toward a light behind it and its far face's light does not come back through it (a
   light between its front and back planes, a candle's own flame, still sends the ray into it: the luminaire rule keeps that flame
   from casting; the final review's L3);
   else (a miss, a front face, an alpha-tested card) from just past the sheet. The probe meets the pixel's own instance alone (named
   by a bare ray along the eye's line over the pixel's distance r ± 8 offsets; every triangle of it a candidate, the bottom levels being
   opaque), so that another instance neither hides nor lends an exit; where that ray names none, any instance's back face (the step
   reviews' M4, M-b, H1, M1). Known limits: a sheet lying on a board of its own instance (a map piece's geometries) still exits past
   the board; an occluder the raster did not draw, within 8 offsets before the pixel, is still named (the far side then just past
   the sheet). The solid's inside is not traced (a medium, T7's; DESIGN-T7 leaves it out, its place pending Thomas's word): a
   solid is lit through its body as DS3 lights it, its other occluders kept.
3. **NEE through it.** The sun: where Vec_0 is behind the plane, the lobe at L0 with Col_0, its ray in frame.sun's cone from the far
   side where that direction is behind the plane too, else from the eye's side: PathPixelSun at a marked pixel (the foliage's share
   as the sun pass), 1 off the stencil bit 0x08 (the sun pass's `fill`), Occluded at a hit. One ray either way. The local lights
   under option b (the default since T2): RtLocalLight with t, its wrapped diffuse and its back-light (TL.x, TL.y) × (1 − F0 / 2) ×
   the albedo, its specular × F0, the wrapped diffuse and the back-light in the RIS target (RtWrapped's support, N·L > −10 t), the
   chosen light's terms × its ray from the far side where the light is behind the plane, else from the eye's side; a light behind
   the plane keeps its specular × that ray, as `pt` and HitLight keep it; the sun's reflection keeps its gate as without T6 (none at
   the pixel, the cone sample in front at a hit), its diffuse × the reflection share, the transmission added where both are taken
   (the merged tree's final review M1a, M1b and its step review M1); the gates at any t as without T6, but the local specular of a
   light behind the plane is traced from the far side at t > 0, from the eye's side at t = 0: its visibility steps at t = 0+, as
   `pt`'s does (an open departure, RESULT « T6's state »). The sun's gate change reaches option a too. **The back-light is shadowed** (DS3 leaves it unshadowed: a
   banner glows behind a wall, a candle through the next pillar). Under option a (`rt-path-physical-specular.flag`) the BSDF's lobe of
   item 1 with the light's diffuse colour, its target the lobe's luminance. t = 0: T2's terms, unchanged.
4. **Paths through it.** A third lobe in PathSample, the probabilities p_d, p_s, p_t from the three lobes' weights (p_t from τ's
   approximation × A × S): l drawn from a normalised Phong lobe of exponent 32 about −v (pdf 33 / (2π) cos³² α, the lobe's angular
   factor cancelling in f / pdf), kept where g·l < 0; the reflection draws kept only where g·l > 0 (as before), so the two sides'
   supports are disjoint and the density at l is its side's lobes' alone (p_t × the Phong's beyond the plane, p_d × cos / π +
   p_s × GGX's on the eye's side). The path continues from the far side; a transmission leg whose hit is the back face of a surface
   that is not alpha-tested ends with nothing (a solid the probe did not see: its far face's light not let through). The sky and the
   bounce behind a banner then reach it. `rt-path-two.flag` (T1's test tool) draws no transmission path (NEE only): one path and two
   differ in expectation at translucent pixels, H1 judged off them.
5. **The control** (`rt-path-ds3-lobes.flag`, T1's M10): DS3's terms with t, unshadowed (the sun's back-light; each local light's
   translucency summed over every light of the cell, as `pt`), its paths with t read as 0 (no transmission lobe, no reflection
   factor), so that it still equals today's chain; H5 judged on the GB1.y > 0 mask too.
6. **Its tools** (bounded runs, path[0].w bits 512, 1024, 2048): `rt-path-no-translucency.flag` (t read as 0: the integrator before
   T6, the way back), `rt-path-translucency-open.flag` (the back-light's NEE unshadowed: what the ray changes),
   `rt-path-translucency-diffuse.flag` (the lobe Lambertian, (20/33) t max(−N·l, 0) / π: the lobe's most energy at every view where
   N = g, less where the bump tilts N (the second step review's M-a), a sheet's diffuse transmission instead of DS3's glow toward the light; a proposal for the sheet, D-0334; under option b it changes
   the sun's lobe and the paths' only, the local lights keeping DS3's back-light: the final review's L8).

**T6b, the hits** (written as built, 2026-12-06). The material records carry t's inputs where the G-buffer programme writes GB1.y,
by a predicate on its reflection, checked against the 136 pixel programmes and the 394 vertex programmes of their bodies
([t6/CENSUS-TRANSLUCENT.md](t6/CENSUS-TRANSLUCENT.md) « The hits' predicate »): the pixel programme uses FC_TranslucencyScale and
declares COLOR1; its y read and the vertex programme reading COLOR1's y and writing COLOR1 (a straight copy in all 362 that do): the
green form (the flat G-buffer recipe read; a PN slice's tessellation carries COLOR1 straight and interpolates it linearly over the
triangle, the same t); its y unread: the constant form 0.1 × FC_TranslucencyScale (HairIbl2's); none for a forward class, a slice without a
material record, Veill_Curtain (no COLOR1, its generated factor not reproduced) and the water interaction floor (no
FC_TranslucencyScale). The record carries 0.1 × FC_TranslucencyScale (GX05's first word, 0 without the item, as the native's
producer) and COLOR1's element, 240 bytes; RtMaterialAt's t the scale × the interpolated green, or the scale alone. A banner or a candle met by a path takes the same lobe (NEE,
its sampling, the reflection guard, the far side probed in the hit's own instance, the leg's start there). The control's hits stay
today's chain's (HitLight without t: the control equals the chain, M4), and the RT level reads no t. **The default switch waits for
T6b's sheet.**

**T6c, skin's traced subsurface** (its own step, its review apart): at the SSS pixels the direct light gathered at points of DS3's
own profile (the five Gaussians at the material's width, per channel by its strength) found by probe rays on the skin's own surface,
in place of the screen blur for that term. Its open questions: the blur acts on light target 2 whole (`scene_pass_lighting.cpp:517`),
so replacing its direct term needs that term in a target of its own and a compose in lane A's file; the double count with the
back-light on thin parts (skin's t is about 0: the census); the probes' NEE budget; the cost.

**T6c, what it would change (a reading, 2026-12-06; the programmes' listings in `evidence/I-0149/artifacts/t6/t6c/`).** DS3's stage
is a separable screen-space blur (GXSssBlurX then GXSssBlurY, 17 taps each): at a pixel of the SSS class (stencil bit 4) the profile
is GB1.w × 255 (`cbSSS`'s `g_profileArray`, 0x120 bytes a profile: `sssWidth` and 17 `kernel` rows, the rows' rgb the weights and w
the offsets, computed by the engine from the profile's five Gaussians, Strength rgb and Width, and copied as they are by the
native), the step `sssWidth` × 1/(view depth) × the irradiance's alpha (the material's strength) / 3, each tap's colour pulled back
toward the centre's by saturate(300 × sssWidth × |depth difference|) (no bleeding across a depth step), the sum the kernel-weighted
taps. At the PT level the integrator's light (direct, bounce and ambient) is composed into light targets 0 and 1
(`EncodeRtPathCompose`), GXLightCmbAlbedo makes the irradiance from them, and DS3's blur then runs on that irradiance unchanged
(`scene_pass_lighting.cpp`, the SSS stage after the albedo): **skin already takes DS3's own profile over the traced light, direct and
indirect alike.** A traced gather would differ only where the screen gather is wrong: across a silhouette (the taps fall off the
skin and are pulled back to the centre, the profile clipped), at a disocclusion or a part hidden from the camera (an ear's back, a
neck under a collar), on thin parts lit from behind (DS3 gives skin t ≈ 0: no back-light either way), and at a distance where 17
taps under-sample a wide profile on a small face. Its cost: about eight surface probes and their NEE per SSS pixel per frame, plus
splitting the direct term from the irradiance before the blur (a target of its own and a compose change in the lighting pass,
which lane A also changes). **Recommended: T6 closes with T6a and T6b; T6c waits for the PT default switch (« Next » 1), and is
built only if a sheet of skin at the PT level (a still close-up, a silhouette lit from behind) shows the screen blur's errors.**
Decided so on 2026-12-06 at 19:41 Paris by the coordinator, on Thomas's delegation for the night (« Je vais dormir, choisis à ma
place », 18:06): T6 is T6a and T6b (D-0342; Thomas confirmed it, 2026-12-07 00:23: « T6c plus tard »); T6c moves to RESULT « Next » 4, after the PT default switch (« Next » 1).

**Not in T6**: a solid's inside as a medium (T7's; DESIGN-T7 leaves it out, its place pending Thomas's word), the grass's own translucency (0 in DS3: 13b's value, T6's transport), the RT
level (DS3's terms stay there).

**Its exit**: sheets, `-Still`, before (the integrator without T6, `rt-path-no-translucency`) and after, with the GB1.y > 0 mask,
at the census's witnesses: Firelink's candles (`m40chair`: the probe's solid), the High Wall's banners in the sun (`m30`), a leaf if
one is found; the back-light open against shadowed, the Lambertian proposal; the lobe's furnace (the shader's sampler against
`lobe.txt`'s τ(v)); the cost at the integrator's frame (`native_rt_gpu`, the whole PC) at the banners' view.

**Its review** (a fresh Opus, 2026-12-06, read-only, against the code and the DXBC before the design's code was compiled: 1 high,
6 medium, 7 low; its reading of the DXBC confirmed: the back-light takes r6.x alone, unshadowed, no (1 − F0)). The answers:

| Finding | Answer |
|---|---|
| H1 thick closed meshes (wax, a face): the far side's ray starts inside the solid (self-occlusion), its path reads the far face's light through the cache | Item 2's probe: a solid is lit through its body, its rays from its exit point; a transmission leg meeting a back face ends (item 4). The G-buffer shows it is the main case: Firelink's candles carry t 0.49; faces carry about 0 (their SSS is T6c's). |
| M1 three rules for the side (N·L0 for the sun, g for the lobe, ±N in RtRayOrigin) | g decides everywhere, N in the cosines alone (item 2); the integrator's twin of RtRayOrigin takes g. |
| M2 g from the depth is unreliable on narrow foliage cards | Kept: the integrator's plane at the pixel (ReflectPlaneNormal) for T6 too; the G-buffer's translucent pixels are candles and banners, wide surfaces; leaves carry t ≤ 0.1 where their colour allows, none seen yet. A primary ray for g if a leaf's sheet shows it. |
| M3 the three-lobe mixture unspecified; the reflection factor must sit where the share is | Item 4 states p_d, p_s, p_t and the disjoint supports; (1 − (20/33) t) in one function (PathReflectShare) used by the BSDF, the lobe weights, the horizon's and the last vertex's cache terms and the two-path diffuse weight. |
| M4 the control cannot equal today's chain | Item 5: its paths with t 0; the local translucency over every light of the cell; H5 judged on the GB1.y mask too. |
| M5 the census cited does not exist | Written: [t6/CENSUS-TRANSLUCENT.md](t6/CENSUS-TRANSLUCENT.md), with the G-buffer's own GB1.y (the file census's COLOR1 reading first called refuted by the brick, then confirmed by the programmes and the brick's own colour: the census's second reading). |
| M6 T6a alone breaks §3.2; T6b under-specified | The default switch waits for T6b; T6b's list completed (the hit's far side, HitLight under the control, GX05 and the family rule, the colour's green). |
| L1 the energy bound with a bump | t's factor (20/33), the lobe's whole integral; the loss at oblique views stated. |
| L2 « DS3's 10 t Col » not exact | Stated: × S(v), w₀ 1 at the PT level (D-0308), the cosine's departure; the sheets show the factors apart (open against shadowed, the Lambertian proposal, no translucency). |
| L3 the Lambertian « same energy » | Restated: the lobe's most energy at every view. |
| L4 `rt-path-two` draws no transmission | Stated (item 4); H1 judged off the translucent pixels. |
| L5 option b's gate and target must follow RtWrapped | Done in the code: the target takes RtLocalLight's terms with t, no N·L gate at t > 0. |
| L6 T6c's gaps | In T6c's open questions. |
| L7 code before the review | The flags' bits were written while the review ran; every finding was answered in the code before its first build. |

## 6. Sources, effects, media (T5, T7, T8)

- **The effects in the rays (T5)**: §6.1, rewritten at T5 (2026-12-06) from the effect programmes' census.
- **The medium on the paths (T7)**: today a path's leg is not fogged (R7a: DS3's fog is the eye's) and the reflections' hits take
  DS3's forward fog formula. With lane A's traced medium (D-0333 to D-0336) the PT level attenuates each leg by the medium's
  transmittance read from the fog's volume and adds its in-scattering on the specular legs (the fog seen in a mirror). Lane A owns
  the medium. Designed with lane A in [DESIGN-T7](DESIGN-T7.md) (2026-12-07, two design reviews, lane A's agreement): T7a to T7d;
  the fog's side (three textures in `fog_solve`, `FogBankCell`'s split, `FogTermColours`, a constants row) written by lane A, the
  legs' estimator by lane B; its reading of « each leg » (the matter's extinction on every leg, DS3's amounts on the eye's and the
  reflected legs only) the coordinator's choice on Thomas's delegation for the night (2026-12-07 04:32 Paris), not his word, behind the flags; he is told on his return.
- **Caustics (T8)**: NEE cannot find the sun through glass or water (a delta-like source behind a specular chain). A photon pass:
  rays from the sun's direction over the camera's surroundings that meet a dielectric or a mirror-like surface are traced through
  it to their first diffuse hit and splatted into a world hash grid (SHaRC's addressing), read by the integrator at diffuse vertices
  as an added term; the water's first, then glass (RTG II ch. 30's approach). Studied in [DESIGN-T8](DESIGN-T8.md) (2026-12-08): thin glass is a coloured transmittance on the shadow rays, not a caustic (T8a), the water's photons second (T8b). Budget 1 to 2 ms (NVIDIA's water caustics: 0.5 to 2 ms,
  their measure).
- **ReSTIR PT (T9)**: sampling, not denoising (Thomas, 2026-12-08: « Pour le debruitage on a le RR »: the denoiser is DLSS Ray
  Reconstruction; T9 would only feed it better paths, reused between pixels and frames): if one path a pixel leaves noise RR does not resolve (H1), the pinned RTXDI's ReSTIR PT (hybrid shift,
  reconnection) replaces ReSTIR GI's role for the whole path. Its integration is heavy (a path-tracer context the library calls
  back); a tranche of its own, measured.

### 6.1 The effects in the rays (T5)

Written 2026-12-06 (Paris) by lane B before any code, on the census of the effect programmes
([t5/CENSUS-EFFECT-PROGRAMMES.md](t5/CENSUS-EFFECT-PROGRAMMES.md), its tables in `evidence/I-0149/artifacts/t5/census/`) and the
effect stage's code; rewritten the same day after the design review (Opus, fresh: three high, seven medium and six low findings,
answered below and in the code). It replaces §6's first text (one bottom level « from the effect stage's own vertex output » under
a new mask), which did not hold: there is no vertex output to read (the effects' vertices exist only between their programmes,
inside the draw: the classic draws expand a point into a camera-facing quad in their VS, or in their tessellator, E07's in its GS),
and no mask bit is free (`rt_scene.h`: all eight taken).

**What the census says** (Sonnet, read-only, checked by the pilot on GXFfxtexture's VS and PS disassembly): 147 pixel programmes in
the drawing sets; 27 distinct output signatures of the stage before the pixel programme (24 grounded in the shader-set table, 3
from pairings inferred by name), every pairing register-compatible (342 of 342, a deliberate wrong pairing failing); no drawing
pixel programme reads SV_Position; 107 apply the fog themselves from `cbFog` (b6) and an eye-relative vector the VS or DS passes
(the vertex stages' own fog factor is read by none); in GXFfxtexture's PS the fog's amounts are `FC_ExtFogParam.x`,
`FC_HeightFogParam.x` and the scattering's `cb6[12].w`, all three zero in a zeroed block (no fog; the VFX programmes' scattering
block is T5b's to check); the soft programmes sample t3 at a projective coordinate their vertex stage computes; 2 discard (the
radial blurs, not carded); 67 write SV_Target1 (the glow); 73 zero their alpha under `g_ps_softSpriteParam.y` (an alpha test by
blend). The world draws' positions come from VSCommonBuffer's or DSCommonBuffer's view (offset 64) then projection (offset 128)
(read in GXFfxtexture's VS; one DS, `GXFfxtessellateSoftTexture_octed`, uses the view-projection at offset 0, the distortions the
world-view-projection); the screen draws (light shafts, radial blur) take theirs from their inputs alone; `GXFfxpointSprite` (two
table indices) is a VS then a GS. The tessellated families (one control point a patch, integer partitioning, quad domain, factors
up to 3) amplify in the tessellator, so the triangle count of a draw is not known on the CPU.

**The design: effect cards.** Each eligible classic effect draw is drawn a second time into a card atlas; the triangles it produces
are written in world space into one bottom level of their own; the rays read it, the texel they meet shaded by the effect's own
pixel programme. Behind `rt-effects.flag` at T5a (a test tool, bounded runs only); on by default at both levels since D-0341,
`no-rt-effects.flag` a bounded run's way back: off, nothing is made and nothing changes.

1. **The card draws** (`effect_cards.*`; the review's M4): a second loop at the end of `EffectStage::Record`, after its own and
   outside its FIXED regions, over the frame's draws of the passes the stage draws (0x21, 0x29, 0x2D, 0x31). A draw is carded when its last vertex
   stage's output is a census signature (the 20 classic world ones, L01 to L16, L21 to L23, L25), it draws triangles (no lines, no
   points, no hull with a line or point output), binds no geometry programme of its own, writes colour (mask 0 refused), draws
   into the scene or the 0x31 layer, and its view is the frame's own: its matrices from DS b0 when it has one, else VS b0 (the
   review's M5), an orthographic projection refused, a view whose eye lies more than 1 m from the camera's refused (the worst
   distance journalled). Its own programmes (VS, HS and DS when it has them, its PS) with a geometry programme of ours between the
   last of them and the PS, generated (`t5/Make-EffectCardShaders.py`, fxc gs_5_0 at build time; its input signature that stage's
   output and its output the PS's input, `effect_cards_test` comparing the compiled bytes with the census table). The draw's own
   root state but three things: t3 a 1x1 texture at the far depth (1.0, the depth's clear: the soft fade off), b6 the arena's
   zero block (the effect shaded unfogged: the ray fogs it, step 4), and the geometry programme's two root parameters, in a root of
   the cards' own (the stage's seven and 7, a root UAV, u0, and 8, 20 constants, b13; the stage's root unchanged). Blend off, no depth, no culling, one
   target: the atlas, RGBA16F, 4096x2048, **never cleared** (the review's L2): the read below only touches texels its triangle
   wrote this frame, and no carded pixel programme discards.
2. **The geometry programme**: per triangle, a slot in the card buffer (an atomic add; 16,384 a frame) and a tile from one of four
   size classes (8, 16, 32, 64 texels, about half the triangle's longest edge on the screen; a column of 1024 x 2048 texels a class:
   32,768, 8,192, 2,048 and 512 tiles; a full class gives the next smaller; none left, no slot or a vertex behind the eye's plane: counted as dropped); the three
   world positions (the clip position through the inverse of the draw's projection times view, computed on the CPU); its record,
   8 bytes: the tile's origin (x 12 bits, y 11) and three flags (the fog's multiplied mode from PS b0's `g_ps_FogMultMode`, the 0x31
   layer, alpha to coverage) in the first word, the class and the bank's RenderTarget[0] colour and alpha blends (5, 5 and 3 bits
   each; a part the write mask leaves out keeps its destination) in the second. The triangle is then drawn at its tile, its vertices
   at the tile's corners (0, 0), (S, 0), (0, S) with w 1, each attribute the barycentric combination of the triangle's (what
   perspective-correct interpolation gives on the screen; an integer the leading vertex's), the read's inner triangle 1.5 texels
   inside the drawn one, so a bilinear read there finds written texels only.
3. **The structures** (the review's M2, M6): before the effect block the card buffer is copied from its template (counters 0,
   positions NaN: inactive triangles); after it the bottom level is built over the whole capacity (a full build each frame, for fast traces,
   its geometry with NO_DUPLICATE_ANYHIT) and a top level of its own over one instance; the header is copied to a readback by frame
   slot (three) and journalled when the slot comes back. Not in the scene's top level: no mask bit is free, and the scene's own rays
   (shadows, GI, occlusion) never walk the cards. One set: every programme that reads the cards runs before the effect block (the
   lighting's reflections, water and paths), none between its copy and its build (the forward block's path_water, path_glass and
   path_crystal read none: their legs miss the cards, a named limit); outside the frame graph, as the scene's top level.
4. **The rays** (`shaders/rt_effects.hlsli`; the review's H1, H2, M1, M3): `EffectsOver` walks the cards' top level with a RayQuery
   that commits nothing, from the leg's origin up to its own hit (or its miss's far distance), at most 96 candidates. Each candidate's
   texel is read at its barycentrics in its tile and fogged from the leg's origin by DS3's forward fog of the pixel's light set (the
   multiplied mode scaling its alpha by the fog's transmittance, the other drawing its colour toward the fog's: what the programme
   does on the screen); its blend then becomes an affine map per channel on the stack (E, T), the light arriving being E + T x the
   leg's own: a full-size card blends over the whole (E' = a + p E, T' = p T, the destination alpha taken as 1); a layer card blends
   its colour and alpha on a stack of its own (Le, La), from (0, 1), the layer being cleared to (0, 0, 0, 1) and composited as
   L.rgb + scene x L.a over everything: E = Le + La E, T = La T (the step review's M2: one stack dimmed a full-size card's light behind
   a layer card by the layer's colour factor). MIN and MAX (none in the bank) and an identity are skipped; an alpha-to-coverage card counts where its alpha is 0.5 or more (one sample).
   The 8 nearest are composed from the farthest; the others are folded behind them in the order met. Read by the reflections'
   SpecularSample (trace, trace_hit, the `_path` builds, SER) and the water's mirror (weight 1, set 0), and at the PT level by
   PathFollow's specular share alone (H4), each over the leg's already fogged light, weighed by the surface's roughness:
   w = saturate((0.5 - r) / 0.3), the result (1 - w + w T) behind + w E (the review's M1: a rough lobe's one ray would draw a
   sharp spark the denoiser cannot spread).
5. **One frame late**: the effect block runs after the lighting, so frame N's rays read frame N - 1's cards (`EffectCards::Slots`,
   the slots only when the cards were built on the frame just before; zero otherwise: no card). A camera cut needs no clause: the
   cards are in world space, a frame stale. The alternative, the card draws moved before the lighting, is left until a sheet shows
   the lag.

**What is not carded, and why**: draws that read the scene copy or a half-size target as a source (distortion, radial blur, the
light shafts: a refraction of the screen means nothing in a reflection) and the screen programmes (L17 to L20: their position not
from the view and projection); lines and points (no area); classic draws that bind a geometry programme of their own (one geometry
stage a pipeline; counted, not assumed). E07's GPU particles (L24, L26, L27: their own GS, POINTLIST, an indirect draw) are T5b:
their GS's output written to a buffer by stream output, then drawn again through a pass-through VS, our geometry programme and
their PS (the review's M7: the VFX programmes' scattering block checked then). T5a (the classic draws) comes first and is shown alone.

**Named limits** (the review's L1, L3 to L6), on the sheet: the soft programmes' depth fade is off on a card, so its edges against
the world are hard where the screen's are soft (L3); a fade the vertex stage computes from the camera (near and far) is baked as
the camera saw it; an effect culled off the screen draws no card (no reflection of a fire behind the camera); the glow (SV_Target1)
is not carded; the texel is read at mip 0 whatever the ray's footprint (L4); RR's specular hit distance stays the surface's behind
the cards (L5); the stage's pipeline cache is invalidated once by the root's two new parameters (L6); the layer's colour blend takes
its destination alpha as 1 (no bank entry reads it) (L1).

**H4 (§4.5) answered**: the effects' emission enters the specular legs only. Their light on the world is their own point lights
(FFX 609, in the light list, D-0318), already at every vertex's next-event estimate; a diffuse leg meeting a card would count it
twice. On a glossy floor the point light's specular highlight and the card's reflected flame both show the fire: a small overlap
kept and named, judged on the sheet. Casting (smoke's shadows) stays an option, not in T5: the cards' top level is not in the
shadow rays.

**Budget and measure**: the card draws (about 70 draws a frame at a bonfire, I-0127) and the build at most 0.5 ms, the rays' walk
at most 0.5 ms, at 1920x1080 on the PT level; measured with the GPU zones in a whole-PC slot; the journal's `native_rt_effects_state`
counts the cards drawn, the refusals by reason, the triangles carded and dropped and each class's most tiles. Measured (RESULT
T5, 2026-12-06): about 38 draws and 3,450 triangles a frame at the High Wall's bonfire; the walk 1.8 to 2.1 ms, the draws and the build
0.2 to 0.5 ms, at both levels: the walk four times its budget, its cost the candidates' shading (a fast-trace build changed nothing).
Thomas (2026-12-06): the cost is not cut at the picture's expense; the budget is a target.

**Exit** (D-0268, D-0334): before and after sheets with `rt-effects.flag`, at both levels: a bonfire's flames and sparks on a wet
floor (the PT level with `rt-path.flag`, and the RT level), a spell seen in water; a still and a short film in motion (the lag);
the cost. Unit test `effect_cards_test`: the 20 compiled programmes' signatures against the census, the record's code, every bank
entry's composition (full-size and in the layer) against the blend done on the screen, the hulls' output primitive, the inverse.

**Files** (lane B's): new `effect_cards.h`, `effect_cards.cpp`, `effect_card_table.h` and `shaders/effect_card_gs.hlsl`
(generated), `shaders/rt_effects.hlsli`, `frame/effect_cards_test.cpp`; `effect_stage.*` (the root's two parameters, the second
loop: outside its FIXED regions); `scene_pass.h`, `scene_pass.cpp`, `scene_pass_path.cpp` and `scene_pass_frame.cpp` (the cards'
begin and end: small hunks); `rt_scene.h` and `rt_scene_test.cpp` (the slots at 832, every build's: the review's H3);
`rt_reflect.hlsl` (the include and two calls) and `rt_path.hlsli` (PathFollow's weight); `Build-GameBootstrap.ps1`; the journal's
rows in `20_startup_phases.inc` and `12_scene_collect.inc`; one line in lane A's `scene_pass_lighting.cpp` (the slots).

**T5b: E07's GPU particles, and T5a's named limits** (written 2026-12-06 by lane B with the code, on the census and the effect
stage's particle path; the step review's answers in RESULT « T5b »). The particle draws (an indirect DrawIndirect, POINTLIST, a VS
reading the particles from E07's structured buffers, the VFX GS expanding each point, the PS) are carded in three phases:

1. **Stream output, right after the screen's draw** (in `EffectStage::Record`'s particle branch, so its programmes read the
   particles the screen drew, never a later statement's state): the draw is carded when its GS's output (OSG5) is one of the VFX
   census signatures (L24, L26, L27: `effect_card_table.h`'s `vfx`), it draws into the pass's own target, its PS reads no scene
   copy, half-size target or effect record, its blend entry writes, its view is the frame's (GS b9's `gcbSceneParam`: the camera
   at 80 within 1 m of the frame's, `m_gViewProjMatrix` at 208 not orthographic) and fewer than 64 particle draws were carded this
   frame. The same draw again, its own VS and GS, its arguments, under the particle cards' root (the particle root's seven
   parameters, 7 u0 and 8 b13, stream output and the input layout allowed; the particle root's bytes unchanged), its output
   streamed into a region of a 32 MB ring (each element at its mask's width, packed in order: L24 148 bytes a vertex, L26 40, L27
   108; no rasterized stream). A region holds the draw's particles at most (the most elements of its VS's effect-record views)
   times its GS's `dcl_maxout` less 2 triangles (a strip, written as a list), at most 16,384 triangles; its filled size in a cell
   of 16 bytes, zeroed at the frame's first region. A region cut by the ring or its size cuts particles (journalled: the regions
   found full).
2. **Arguments**: D3D12 has no DrawAuto; after the effect block's statements a compute programme of ours
   (`shaders/effect_card_args.hlsl`) turns each cell into a DRAW command's arguments (the vertices a whole number of triangles).
3. **Cards**: each region drawn back by ExecuteIndirect through `pass_<Lxx>` (generated: the streamed vertex read as `CARDV<n>`,
   passed through), `card_<Lxx>` and the draw's PS, into the atlas as a classic draw's card (t3 the far depth, b6 the zero
   block, blend off). The VFX GS writes SV_Position's z by a rule of its own (GS_VFX_StandardParticle's pulled-forward depth), so
   its world position comes from clip x, y and w alone: the inverse's rows over (x, y, 1, w) (`EffectCardInverseXyw`).

**The review's M7, checked** (GXFfx PS_VFX_SoftTexture's disassembly, the census' `dis/`): with `cbFog` zero its height fog, its
exponential fog and its scattering are zero (the scattering's lerp factor `cb6[12].w` 0, no NaN), and its `g_ps_FogMultMode` is
PSCommonBuffer's at 444 as the classic draws'.

**T5a's named limits answered here**: a vertex behind or on the eye's plane no longer drops its triangle (about 600 a frame at the
bonfire): the class is sized from x and y over |w| (floored) and the world position needs no division by the clip w. The 32- and
64-texel classes past their room: the four columns are placed each frame from the classes' demand (a class's first choices: its
counter less what the class above sent down when full; the most of the frames read, decaying by 5 % a frame; each column's width the
share of its tiles' area, one unit of 64 texels at least), passed to the geometry programme in b13 (four more constants); T5a's
columns until a frame is read. The classic draws the screen skipped (a pipeline refused, a texture missing) are no longer carded.
Left named (the PT glass's leg, the two stacks' C++ mirror and the generator check answered at T5b): the walk re-reading kept cards,
the 8-texel tiles' coarseness for small triangles, the atlas too small for the bonfire's demand (RESULT, T5b's final review M1), the
stream draw running the particles' VS and GS twice (one pipeline streaming and rasterizing at once would save it, inside FIXED code:
not done).

## 7. What has to be shown (hypotheses)

- **H1, one path is enough under RR.** One path a pixel (`rt-path-single.flag`: lobe chosen by weight, NEE at each vertex) gives a
  picture RR resolves as steadily as two (T1's default, one a lobe) for less cost. Measured with I-0148's burst standard deviation, but only after a positive control
  shows the measure sees a known noise (I-0148's lesson: H1 there was not shown because the measure was not proven sensitive).
  Refuted if the control shows the measure sensitive and one path noisier: then two paths stay, or T9.
- **H2, unbiased.** The integrator's mean equals a long-path reference (8 vertices, no cache, no roulette: `rt-pt-no-cache`'s
  rule) within the noise at three views (I-0126's bias check, GiMean's accumulation).
- **H3, the budget.** T1's frame is no slower than today's PT frame, measured on the merged tree (D-0335 and D-0336 in it: 12.2's
  carried remeasure); T2 measured it at 1920x1080 borderless (D-0337), on build-t2g, before the chair's fixes.
- **H4, the look.** The PT level with one BSDF is read by Thomas as truer, not as a different game: sheets at four views (an
  interior with candles, Firelink, the High Wall in the sun, the Cathedral's fog), DS3's lobes against the physical BSDF.
- **H5, the control.** Under `rt-path-ds3-lobes.flag` the integrator's direct light equals today's sun and `pt` within the noise
  (the review's M10): refuted, a unit or factor error sits in the integrator before any look is judged.
- **H6, the layers under RR.** T4's traced t44, t45 and t55 enter the input colour through the forward rows, after RR's
  ColorBeforeTransparency snapshot, as the water's traced t54 does since R6c: RR resolves them without ghosting at a still view and in
  motion: a still burst's noise with a positive control (I-0148's lesson) and a capture with the camera moving past water and glass. Refuted if their noise or trail shows on the sheets: a temporal history of the layers (reprojected by the dielectric's own
  depth) before the forward rows read them, or RR's transparency layer (Streamline's `kBufferTypeTransparencyLayer`).

## 8. The tranches

| # | Content | Files (lane B's unless said) | Shown by | Size |
|---|---|---|---|---|
| T1 | The integrator at the PT level (§4), behind `rt-path.flag` (a test tool) | new `rt_path.hlsli` (one include line in `rt_reflect.hlsl`), new `scene_pass_path.cpp`, `rt_scene.*` (its constants and passes, shared: small hunks), `scene_pass_lighting.cpp` (lane A's: four one-line hooks, agreed), `scene_pass.h`, `scene_pass_frame.cpp`, `Build-GameBootstrap.ps1`, two journal rows | before/after stills, `-Still` | L |
| T2 | H1 (with its positive control), H2, H3, the DS3-lobes control (M10); the switch judged on Thomas's sheet, made not before T6 | runners `i149-` | the burst figure, the bias check, the GPU zones | M |
| T3 | The RT level's three sub-settings in the backend: `rt_lighting`, `rt_shadows`, `rt_reflections` keys (levels to be filled by 15's measure), each mapped to levers the renderer has, High today's (done 2026-12-05: the AO's rays and the bounce hits' shadow ray; `shade`'s cast count; the specular hits' shadow ray: RESULT « T3 »; the GI's paths are the PT level's, the sun's cone a bias, the specular's rays and size no lever without a stand-in) | `rekindled_settings.h`, new `rt_quality.h`, the level's readers | unit tests | S |
| T4 | The dielectrics (§5.1): the integrator's frames trace t55 (the water's refraction), t44 (glass's and crystals' reflection), t45 (crystals' refraction) | `rt_path.hlsli` (`path_water`, `path_glass`, `path_crystal`), `rt_scene.*` and the collect (a dielectric record flag), `scene_pass_path.cpp`, `scene_pass_frame.cpp` (shared: two hooks), `08_model_programmes.inc` (the slots by policy) | sheets: m51's stained glass, m37's glass, a crystal lizard, the water | L |
| T5 | The effects in the rays (§6.1): T5a the classic draws' cards, the cards' structure, the rays' reading behind `rt-effects.flag`; T5b E07's GPU particles (stream output) | new `effect_cards.*`, `shaders/rt_effects.hlsli`, `Make-EffectCardShaders.py`; `effect_stage.*`, `rt_scene.*`, `rt_path.hlsli`, `rt_reflect.hlsl` and `scene_pass_frame.cpp` (shared: small hunks) | sheets: a bonfire's flames and sparks on a wet floor, a spell in water; the cost | M |
| T6 | Translucency (§5.2): T6a, T6b; T6c, skin's traced subsurface, deferred | `rt_path.hlsli`, `rt_reflect.hlsl`, `rt_material.hlsli`, `rt_scene.*`, `12_scene_collect.inc` | sheets: the candles, the banners back-lit, a leaf if found; T6c a face | M |
| T7 | The medium on the paths, with lane A (§6, [DESIGN-T7](DESIGN-T7.md)) | lane B: `rt_path.hlsli`, `rt_reflect.hlsl` (`FogLeg`, its block), new `rt_path_medium.h`, `scene_pass_path.cpp`, `rt_scene.h`, `rt_scene_test.cpp`; lane A: `fog_solve`, `FogBankCell`, `FogEval`'s colour block, `rt_fog.h` | sheets: a fogged mirror, shafts through a window | M |
| T8 | Caustics (§6) | new `rt_caustics.hlsli` | sheets: a pool's floor, a window's light | M |
| T9 | ReSTIR PT if H1 asks | `rt_path.hlsli`, RTXDI's PT headers | the burst figure, cost | L |

12.2's rest (I-0148 « Next ») where it serves: the PT cost on the merged tree is H3's first measure; H1's positive control is T2's;
RELAX concerns the RT level's NRD frames and stays carried.

## 9. Thomas's decisions

Thomas delegated them on 2026-12-04 (« Prends les décisions à ma place », 13:51 Paris); the coordinator took them that evening on
this lane's recommendations, provisionally; lane B settled them as written on the coordinator's note of 2026-12-04 23:09 Paris
(D-0334's carte blanche): Thomas sees the finished renders on sheets and is asked only for a change of default.

1. **The PT level's BSDF** (this list's (b) and (c), not RESULT's chair options a and b): one physical BSDF at every vertex with DS3's
   specular colour as an artistic factor on the specular lobe (b) by default at the PT level, the local lights' direct light in DS3's
   own terms since T2; the purest, the diffuse colour alone (c), under `rt-path-one-colour.flag`; the RT level unchanged.
   T1's sheet puts DS3's lobes, (b) and (c) before Thomas's eye.
2. **The three sub-settings' menu rows**: the backend now (T3); the rows with the presets at workstream 15, by whichever lane runs
   then.
3. **The budget**: T1 at today's PT cost; each later item opt-in until measured; the defaults chosen on the sheets with their cost
   written on them.
4. **ReSTIR GI** (the review's M1, D-0265): stays the PT level's default; the integrator under its flag; the switch judged at T2 on
   a sheet, no default switch before T6.

## 10. Uncertainty and what was checked

- Checked by the pilot in the code: §2's pass order and targets (`scene_pass_lighting.cpp:370-560`), the `pt`, `shade` and `fills`
  estimators (`rt_lights.hlsl`), PathFrom, HitLight, TraceSurface (`rt_reflect.hlsl:328-571`), the settings' default level
  (`rekindled_settings.h:33-46`), Streamline's buffer types, the RTXDI library's PT headers' presence.
- From the censuses, not re-read: the materials' classes and masks, the SSS stage's inputs, the light list's sources and counts, the
  effects' absence from the acceleration structure, the RR guides' production.
- Not known: whether RR resolves T4's traced layers in motion (H6), the
  integrator's noise under RR (H1), the transmission layer's cost.
