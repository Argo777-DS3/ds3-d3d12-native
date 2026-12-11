// I-0125 R6b (R6-PLAN §3, on with the rays): the deferred surfaces' specular ambient traced. In place of the
// region draws (GXEnvMapRegion and _Pcc: one box a region blending cube(R, min(6.5 − 6.5 g, 6)) × E × g_envMapColorScale ×
// min(N·V + 1, 1)² with alpha smoothstep(fade / g_envMapFadeDistance) × g_envMapFadeRate into SpecularAcc, E = F0 + (1 − F0)
// (1 − sat(N·V))⁵ g²: R6-PLAN §1), one full-screen triangle over the same pixels (the G-buffer stencil bit 0x08) that walks the
// frame's regions in their order: where a ray is traced, its hit's radiance takes every region's cube sample's place (the regions'
// weights kept: the result times their coverage 1 − Π(1 − w)); where it misses without the forward sky, black. I-0132 R11d (D-0262: no
// lighting cheat): every surface's GGX lobe is sampled at both levels (R6b's roughness cut, the RT level's rough surfaces taking the
// cubes, is gone); a frame without a top level gives nothing (R11e: its cubes along R, the fallback, removed; it is not shown). The
// ray: one GGX sample of the surface's lobe (α = r², the RR guide's roughness; R itself for a mirror's sharp lobe), its noise left to
// Ray Reconstruction on the frames it denoises. The hit's radiance as DS3's deferred chain would give that surface: albedo × (its
// ambient (HitAmbient: the radiance cache's answer alone since I-0132 R11d; R6a's baked RtAmbientOf and R7b's seed removed)
// + its light set's directional lights + the local lights) + their specular; the set's first light (the sun) seen as `s`, one ray along
// the frame's sun (the traced shadow's direction; 1 on a frame without it; no FC_ShadowColor floor since R11d; step review M2); no AO and no mask's z (no screen-space term off screen: t32.x and t32.z
// taken 1), no translucency (the RT level's hits read none; the PT integrator's hits read their records' t, I-0149 T6b), I-0126 R7b its emission (g_EmissiveTexture × FC_EmissiveColor, GB5's), no fog, no specular ambient at the hit (one bounce). A hit on an instance without its records (its set not ready, a
// view refused) or on a record without its material is taken as a miss, not drawn grey (step review M4, the final review's H2:
// D-0197). (R4's "nothing traced where no region covers the pixel" is gone since I-0132 R11d.) The local lights: every light of the list
// (R4-PLAN §1: no frustum cull) unshadowed at the RT level; at the PT level one chosen in proportion to its unshadowed terms over
// them all (R4c's estimator) and its ray. R6c (R6-PLAN §6): on the frames RR denoises, `trace_hit` also writes the specular hit
// distance (its second target); `water` makes the water's g_ReflectionTexture (t54) by rays in place of the mirror view's draws.
// I-0126 R7a: `gi`, the diffuse ambient traced (at the end of this file). R7b: the hits' ambient from NVIDIA's radiance cache (SHaRC,
// `cache_update` and `cache_resolve`, at the end of this file) on the GI frames, and the hits' emission.
// Compiled by dxc at build time (Build-GameBootstrap.ps1, with 16-bit types and SHaRC's headers from third-party/, outside the
// repository: D-0252): vs_6_6 `vs`, ps_6_6 `trace`, `trace_hit`, `water`, `gi`, `nrd_signal`, `gi_compose`, `spec_compose` and `cache_update`
// (SHARC_UPDATE 1), cs_6_6 `cache_resolve`; I-0126 R7d: ps_6_6 `gi_temporal`, `gi_spatial`, `gi_shade`. This software contains source code
// provided by NVIDIA Corporation (SHaRC's headers, I-0126 R7c NRD's front end NRD.hlsli, R7d RTXDI's GI reservoirs, included).
#define ReflectRoot "RootFlags(CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED), CBV(b0), SRV(t0), SRV(t1), SRV(t2), SRV(t3), SRV(t4), SRV(t5), SRV(t6), "     "UAV(u0), UAV(u1), UAV(u2), UAV(u3), UAV(u4), SRV(t7), "     "StaticSampler(s0, filter=FILTER_MIN_MAG_MIP_LINEAR, addressU=TEXTURE_ADDRESS_WRAP, addressV=TEXTURE_ADDRESS_WRAP, addressW=TEXTURE_ADDRESS_WRAP)"
#include "rt_lights.hlsli"
#include "rt_material.hlsli"
// R7b (R7-PLAN §3): SHaRC 1.6.5, its update compiled with SHARC_UPDATE 1, the other programmes with 0. Its voxels hold a surface's
// ambient (its diffuse indirect light over its albedo: the material demodulation on, each path vertex's own direct light kept out of
// its voxel, given only to the vertices before it: cache_update), so a query is a hit's whole ambient (HitAmbient; R7b's baked
// RtAmbientOf, its seed, removed by I-0132 R11d).
#ifndef SHARC_UPDATE
#define SHARC_UPDATE 0
#endif
#define SHARC_ENABLE_64_BIT_ATOMICS 1
#define SHARC_MATERIAL_DEMODULATION 1
#include "SharcCommon.h"
RWStructuredBuffer<uint64_t> cache_keys:register(u0);                     // the hash entries
RWStructuredBuffer<SharcAccumulationData> cache_accumulated:register(u1);   // this frame's samples (the update's, cleared by the resolve)
RWStructuredBuffer<SharcPackedData> cache_resolved:register(u2);            // the cells' ambient across frames (the resolve's)
#define RtMaskViewBits 1u    // RtMaskView (rt_scene.h): what the eye sees (the control view's rays)
#define RtMaskSunBits 2u
#define RtMaskLocalBits 4u
#define RtMaskLocalAddedBits 0x40u   // I-0144 « Next » 4b: RtMaskLocalAdded (rt_lights.hlsl's: carried under the split alone and met there by every light's ray, the whole segment, but a kRtLightNoAdded one's; without the split the added surfaces are on RtMaskLocal)
#define RtMaskWaterBits 0x20u   // R6c: the water slices (rt_scene.h's RtMaskWater)
#define RtLightRadiusMax 0.5   // metres: a local light's sphere cap (rt_lights.hlsl's)
#define RT_REFLECT_SALT 0x1000u   // the pass's own draws (step review L3: apart from the lights' and the sun's salts)
#define RT_REFLECT_TRACED 1u   // a top level this frame
#define RT_REFLECT_PT 4u       // the PT level: the local lights sampled with their ray, the paths past their first hit (every surface traced at both levels since I-0132 R11d)
#define RT_REFLECT_SUN 8u      // the frame traces the sun's shadow (`sun` its direction)
#define RT_REFLECT_SKY_WITNESS 16u   // R6d (rt-sky-witness.flag, a diagnostic): the water's texels coloured by what their ray met (water()); I-0144 tranche 2 step 4 (a diagnostic, off by default): also the GI's diffuse rays and the probes' (one class a channel: R the sky composed, G no forward candidate, B a forward candidate without a usable opaque layer; a qualitative picture on the GI, the term still x the surface's albedo and added to the direct light, the specular and the fog; the GI's hits bring no ambient; the probes' mean per channel is the class's share, journaled; on such a frame the probes' results are the unit class colours (twice the GI's 0.5) or black where their rays hit, and they are still delivered: the forward rows (characters, props) and the effects take those colours as their ambient)
// I-0126 R7a's diagnostics (the rt-gi-no-ambient and rt-gi-no-local flags, and a bounded run's share bits 8 and 16): in the constants
// of the GI's rays, of the specular rays on NRD's frames (EncodeRtNrd's nrd_signal) and, R7b, of the cache's update; the probes' carry
// the share variant's ray bits under I-0141 tranche 34's share bit 65536, never the flags. The traced hits of those passes without
// their ambient, without the local lights (the sets' fill lights are removed on the GI frames, D-0262); no-local not at the PT level
// (HitLight's PT branch samples one local light whatever the bit), but honoured with RT_REFLECT_LOCAL_CAST at the RT level (I-0144).
#define RT_REFLECT_GI_NO_AMBIENT 64u
#define RT_REFLECT_GI_NO_LOCAL 128u
#define RT_REFLECT_CACHE 256u         // R7b: the cache updated and resolved this frame (a GI frame): the hits' ambient its own (HitAmbient)
#define RT_REFLECT_CACHE_CLEAR 512u   // R7b: cache_resolve zeroes every entry (the buffers' first frame)
#define RT_REFLECT_CACHE_WITNESS 2048u   // R7b's diagnostic (rt-cache-witness.flag; the GI's and NRD's frames' specular rays): a hit's ambient its cell's answer, red none to green full
#define RT_REFLECT_GI_NO_SKY 1024u    // R7b's diagnostic (rt-gi-no-sky.flag; the GI, NRD's frames' specular rays and the cache's update; the probes under share bit 65536's ray bits): a miss brings nothing (the misses' share)
#define RT_REFLECT_GI_MEAN 4096u      // I-0126 R7d's bias check (rt-gi-mean.flag; the GI's passes): the pixel's estimate added into `mean` (GiMean)
#define RT_REFLECT_GI_MEAN_RESTART 8192u   // its first frame (the camera's rows or the extent changed, a GI frame missed): written, not added
#define RT_REFLECT_GI_NO_GLOSSY 16384u   // R7d's diagnostic (rt-gi-no-glossy.flag): the GI's hits without their specular (HitRadiance)
#define RT_REFLECT_PATH_NO_CACHE 32768u  // I-0128 R8b's reference (rt-pt-no-cache.flag): the PT level's paths 8 vertices, no cache (PathVertices)
#define RT_REFLECT_LIGHT_GRID 65536u     // I-0128 R8c: the hits' local lights from their cell of the frame's grid (light_grid; no-rt-light-grid.flag off)
#define RT_REFLECT_ROULETTE 131072u      // I-0132 R11a: Russian roulette past a path's first vertex (PathFrom; the default, no-rt-roulette.flag off; never the reference)
#define RT_REFLECT_EMISSIVE_X4 262144u   // I-0132 R11d's test tools (Thomas's sheets): the hits' emission x4 (rt-emissive-x4.flag)
#define RT_REFLECT_EMISSIVE_X16 524288u  // and x16 (rt-emissive-x16.flag); neither: DS3's own
#define RT_REFLECT_HIT_NO_FILL 1048576u   // I-0141 tranche 28 (a bounded run's share variant, bit 128): the sets' lights 1 to 3 out of the hits' light
#define RT_REFLECT_HIT_NO_SUN 2097152u    // and bit 256: the set's light 0 (the sun) out of the hits' light; the pixels' own direct light kept
// I-0141 tranche 29 (a bounded run's share variant, bit 1024): the hit's sun (light 0, its ray and DS3's term) times the hit instance's
// ShLightMask.x (the row's `mask`, read where its SH rows were read: lit.x bit 0; else 1), as DS3's deferred chain gives a surface whose
// G-buffer stencil bit 0x10 is clear (the mask t32.z = GB1.z on the sun; the native writes no bit 0x10, so its pixels keep GB1.z on the
// sun under the traced shadow). A bit-0x10 surface takes GB1.z on its ambient (t32.y) and an unmasked sun instead: not modelled here
// (I-0141 tranche 29's final review H1). The original's `(s - 1) f + 1`: s q+0x16C, blended toward the nearest baked map probe's 13th
// short / 1024 (1 without a probe; 1AC840, 1400616E0), f the light set's LightMask Influence (+0x2C0; 0.96 at most of m32's sets
// in the original, natively the engine record's 1). No sun ray where the mask is 0. Applied to a hit whose surface's form is not
// RT_AMBIENT_DOL; a lightmapped slice whose lightmaps were read keeps 1 under this bit alone, on an instance whose SH rows were read too
// (a material set may hold both forms of slice: rt_scene.h's `dol`, `sh`): its t26.a, which DS3 carries as GB1.z for it, is
// RT_REFLECT_HIT_LIGHTMAP_MASK's (the integrity review's M1; tranche 30's third step review M1: the source chosen by the surface).
#define RT_REFLECT_HIT_SUN_MASK 4194304u
// I-0141 tranche 30 (share bit 4096): a lightmapped hit's sun (the hit slice's record lightmapped, its lightmaps read: RT_AMBIENT_DOL)
// times its t26.a at the hit (RtSurface::lightmap_sun), which DS3's lightmapped G-buffer programmes write as GB1.z (GBUF-FAMILIES §0,
// STUDY-R7-DS3-AMBIENT: o1.z = t26.a), the mask the composite puts on the sun of a class-0 pixel (t32.z = GB1.z; no class-0x10 pixel
// in the ten planes of tranche 30's Reference run of 32000010). With RT_REFLECT_HIT_SUN_MASK both of DS3's GB1.z sources at the hits,
// each surface taking its own form's. A lightmapped slice whose lightmaps were not read (RT_AMBIENT_MISSING) falls to the instance's.
#define RT_REFLECT_HIT_LIGHTMAP_MASK 8388608u
// I-0144 tranche 1 round 2 (LOCAL_CAST by default since D-0318, rt-local-cast.flag before; rt-spec-horizon.flag a test tool; each off this frame by its live variant bit):
// LOCAL_CAST, the hits' local lights by HitLight's PT branch at the RT level too (one light chosen in proportion to its unshadowed
// terms, its ray; under RT_REFLECT_GI_NO_LOCAL none at all, as without the flag: the third step review's L1); SPEC_HORIZON, a specular lobe sample that does not
// leave the pixel's geometric surface (its plane from the depth, ReflectPlaneNormal) bringing nothing (SpecularSample).
#define RT_REFLECT_LOCAL_CAST 16777216u
// I-0149 T3 (rt_scene.h kRtReflectBounceLean, kRtReflectSpecularLean; rt_quality.h): at the RT level, the bounce hits' (every HitLight but
// the specular lobe's) or the specular lobe's hits' (salt RT_REFLECT_SALT) local lights summed unshadowed, as without RT_REFLECT_LOCAL_CAST.
// The water's mirror rays share that salt but never carry RT_REFLECT_LOCAL_CAST (EncodeRtWater clears it): the bit cannot change them.
#define RT_REFLECT_BOUNCE_LEAN 2u
#define RT_REFLECT_SPECULAR_LEAN 32u
#define RT_REFLECT_SPEC_HORIZON 33554432u
#define RT_REFLECT_HIT_WITNESS 134217728u   // I-0144 5e (rt-hit-witness.flag with rt-sky-witness, a diagnostic): the probes' hits counted by class (probe(), rt_scene.h)
#define RT_REFLECT_GI_SKIP_ALPHA 67108864u   // I-0144 5e (rt-gi-skip-alpha.flag, a test tool): TraceSurface passes every alpha-tested slice's triangles through (rt_scene.h)
#define RT_REFLECT_ADDED_SPLIT 268435456u     // kRtReflectAddedSplit: the whole segment (rt_lights.hlsl's RT_LIGHTS_ADDED_SPLIT)
#ifndef RT_PROBE_INSIDE
#define RT_PROBE_INSIDE 0   // I-0148 H3's variant: 1 in rt_reflect_probe_inside alone (Build-GameBootstrap.ps1)
#endif
#ifndef RT_NRD_FLAT_NEAR
#define RT_NRD_FLAT_NEAR 0   // I-0148 H2's free lever: 1 in rt_reflect_nrd_signal_near alone (Build-GameBootstrap.ps1; rt_scene.h kRtReflectNrdFlatNear)
#endif
#define RT_REFLECT_GI_MEAN_OUT 536870912u     // kRtReflectGiMeanOut (I-0148 H2, rt-gi-mean-out.flag): on NRD's frames GiMean reads NRD's output in gi_compose, not its input in nrd_signal
// I-0144 tranche 5 (DESIGN §8): the traced fog's values, rt_fog.h's kRtFog* (the build compares them): the slices' near and far view
// depth and offset (metres), the slices, the random salt, the mode bits of fog_dims.w (only the values the shader reads are defined here: the history's N and the
// phase's g come in the constants; bit 1, 5a's on bit, set and read by nothing, removed in 5b.1).
#define RT_FOG_NEAR 0.5
#define RT_FOG_FAR 1024.0
#define RT_FOG_OFFSET 4.0
#define RT_FOG_SLICES 64
#define RT_FOG_SALT 0x7000
#define RT_FOG_PATH_MEDIUM 1   // I-0149 T7 (rt_fog.h's kRtFogPathMedium; rt-path-medium.flag): fog_solve_medium writes the paths' three volumes (fog_path), the paths' legs read them
#define RT_FOG_RESET 2
#define RT_FOG_UNIFORM 4
#define RT_FOG_IDENTITY 8
#define RT_INSTANCE_SKY 0x400000u   // I-0144 5f: rt_scene.h's kRtInstanceSky, bit 22 of an InstanceID: the collect's sky rule met (fog_apply)
#define RT_FOG_SKY_SHELL 0.03   // 5f: fog_apply's test, the sky's triangle within 3 % of the pixel's distance
#define RT_FOG_NO_CULL 16
#define RT_FOG_LOCAL 32   // I-0144 tranche 5b.1 (D-0336: by default in play): the local lights in the medium (fog_solve's FogLocal)
#define RT_FOG_SKY 128   // I-0144 5f (the final review's M2): a sky instance (the collect's rule met) has a surface slice, fog_apply's ray only then
#define RT_FOG_LOCAL_UNSHADOWED 64   // 5b.2 (rt-fog-local-unshadowed.flag, 5b.1's way back): no shadow ratio (fog_light draws none, fog_solve takes 1)
// I-0144 tranche 5m (DESIGN-MATTER, the fog's matter; rt_fog.h's kRtFog*, the build compares them): the matter's mode bits of fog_dims.w (rt-fog-noise, rt-fog-ground, rt-fog-self-shadow,
// rt-fog-noise-strong: bounded runs' test flags; the noise's amplitude A is fog_wind[3].x, the CPU's), the texture's period in lattice cells, the octaves, their gain and first wavelength and the ratio of
// the next, the ground ray's reach, the layer's top (RT_FOG_GROUND_EYE, 1 m; the journal's "ground_eye"), the density's e-folding (H = 1 / ln 2.5) and bounds (1 to 2.5), the view depths of its fade, the factor m's upper bound, the octaves' fixed
// rotations (three 3 x 3, row-major) and the self-shadow's steps and their widths (metres toward the sun).
#define RT_FOG_NOISE 0x1000
#define RT_FOG_GROUND 0x2000
#define RT_FOG_SELF_SHADOW 0x4000
#define RT_FOG_NOISE_STRONG 0x8000
#define RT_FOG_NOISE_PERIOD 8
#define RT_FOG_OCTAVES 3
#define RT_FOG_GAIN 0.5
#define RT_FOG_LAMBDA 24.0
#define RT_FOG_LACUNARITY 2.7
#define RT_FOG_GROUND_TMAX 12.0
#define RT_FOG_GROUND_FLOOR 0.7071   // 2026-11-30: a down ray's hit is ground where its triangle's |n.y| reaches cos 45 degrees (FogGroundDistance)
#define RT_FOG_GROUND_EYE 1.0
#define RT_FOG_GROUND_SCALE 1.091357
#define RT_FOG_GROUND_LOW 1.0
#define RT_FOG_GROUND_HIGH 2.5
#define RT_FOG_GROUND_FADE0 80.0
#define RT_FOG_GROUND_FADE1 160.0
#define RT_FOG_M_MAX 4.0
#define RT_FOG_SHADOW_STEPS 1.5,4.5,9,18
#define RT_FOG_SHADOW_WIDTHS 3,3,6,12
#define RT_FOG_ROT_NUMBERS 1.000000,0.000000,0.000000,0.000000,1.000000,0.000000,0.000000,0.000000,1.000000,0.745590,-0.133608,0.652874,0.561843,0.652874,-0.508025,-0.358368,0.745590,0.561843,0.213592,-0.866012,0.452107,0.620316,0.477747,0.622066,-0.754710,0.147581,0.639244
// Steps 5a.4 and 5a.5: the diagnostic view's bits of fog_dims.w (rt_fog.h's kRtFogViewShift and kRtFogViewMask), fog_sky's directions and its smoothing.
#define RT_FOG_VIEW_SHIFT 8
#define RT_FOG_VIEW_MASK 0xF00
#define RT_FOG_SKY_DIRECTIONS 64
#define RT_FOG_SKY_SMOOTH 16
// I-0144 12.1 step 3 (STUDY-MEDIUM's M2, D-0333; the default since D-0335, no-rt-fog-place.flag the way back): the place's own reference light. fog_place, after fog_solve, takes the mean (12.1: weighted by the fog seen, at fog_place) of the distance
// and height means at RT_FOG_PLACE_X x RT_FOG_PLACE_Y pixels of a grid over the view (each at its own depth, fog_apply's sampling) into the sky buffer's bytes 16 to 47 (rgb the ambient
// part A, a the sun part S), smoothed with the CPU's weight fog_misc.w (1 - exp(-dt / 1 s), the frame's time: the same in seconds at any frame rate), byte 48 1 once written; the
// buffer RT_FOG_SKY_BYTES (rt_fog.h's kRtFogSkyBytes, compared by the build); fog_apply then takes J_ref = Col0 S_place + A_place per term in place of Col0 / 4
// + the sky: the record's colour against the place's own light (the artists' level and hue on average), the traced light shaping it.
#define RT_FOG_PLACE 0x10000
#define RT_FOG_SKY_BYTES 96
#define RT_FOG_PLACE_D_BYTE 16
#define RT_FOG_PLACE_H_BYTE 32
#define RT_FOG_PLACE_WRITTEN_BYTE 48
#define RT_FOG_PLACE_MISSED_BYTE 52
#define RT_FOG_PLACE_SAMPLES_BYTE 56
#define RT_FOG_ALBEDO_BOUND 1.0   // D-0320's albedo bound (rt_fog.h's kRtFogAlbedoBound, compared by the build)
#define RT_FOG_PLACE_X 32
#define RT_FOG_PLACE_Y 18
// I-0144 12.1 (Farron's doorway): fog_place's floor on each sample's weight (rt_fog.h's kRtFogPlaceFloor): a view without fog gives the area mean of before.
#define RT_FOG_PLACE_FLOOR 0.0001
// I-0144 12.1 step 3 (D-0335, Thomas 2026-12-04 10:38: the local lights' shaft kept, their dose to find): the local lights' dose in the medium,
// 2^-k with k the mode's bits RT_FOG_LOCAL_DOSE_MASK >> RT_FOG_LOCAL_DOSE_SHIFT (0 the physical term, D-0336's default, 1 a half, 2 a quarter, 3 an eighth; rt-fog-local-100, -50, -25, -12.flag).
#define RT_FOG_LOCAL_DOSE_SHIFT 17
#define RT_FOG_LOCAL_DOSE_MASK 0x60000
// I-0144 12.1 (the level-only arm, rt-fog-place-level.flag, a test tool; rt_fog.h's kRtFogPlaceLevel): with RT_FOG_PLACE, the place's reference sets the level alone (its Rec. 709 luminance in every channel; fog_apply's and fog_veil's FogEval).
#define RT_FOG_PLACE_LEVEL 0x80000
// I-0144 12.1, D-0339 F5 (rt_fog.h's kRtFogDust*, kRtFogOpen*, compared by the build; rt-fog-dust, -2, -4: bounded runs' test flags): the dust of closed places, a medium of its own. The level
// (fog_dims.w & RT_FOG_DUST_MASK) >> RT_FOG_DUST_SHIFT (0 none; 1 to 3 the extinction RT_FOG_DUST_SIGMA x 1, 2, 4 a metre), the openness at the sky buffer's RT_FOG_OPEN_BYTE (fog_sky's share of
// its upward rays that reach the sky) and its bounds, the noise's amplitude and wavelength, the dust's albedo; its phase fog_wind[3].yzw (rt_fog.h's RtFogDustPhase), its texture fog_noise.y (UAV,
// fog_solve) and fog_noise.z (SRV, fog_apply): rgb the mean traced light over the dust's weights, a its optical depth, up to each cell's far face.
#define RT_FOG_DUST_SHIFT 20
#define RT_FOG_DUST_MASK 0x300000
#define RT_FOG_OPEN_BYTE 60
// D-0339 F3's RCA (rt_fog.h's kRtFogMediumCol0Byte): the medium's Col0, fog_sky's mean over the view, at this byte of the sky buffer (rgb, w 1 once written).
#define RT_FOG_MEDIUM_COL0_BYTE 64
// I-0144 12.1 suite 8 (rt_fog.h's kRtFogRoofCheckByte; rt-fog-roof-check.flag, the roof step review's M3/M4): fog_roof's value against fog_solve's own FogRoofOf, four uint
// counters from this byte (the buffer's creation zeroes them): the cells compared, those that differ, those whose kind differs (a cover, a miss, none or a distance), and the
// largest difference between two distances (a float's bits, InterlockedMax: positive floats order as their bits).
#define RT_FOG_ROOF_CHECK_BYTE 80
#define RT_FOG_DUST_SIGMA 0.006
#define RT_FOG_DUST_A 0.9
#define RT_FOG_DUST_LAMBDA 2.5
#define RT_FOG_OPEN_LO 0.02
#define RT_FOG_OPEN_HI 0.06
#define RT_FOG_DUST_ALBEDO 0.8
#define RT_FOG_DUST_REACH 40.0
#define RT_FOG_DUST_FADE 10.0
// I-0144 12.1, D-0339 F6 (rt_fog.h's kRtFogMote*, compared by the build; rt-fog-motes.flag, a bounded run's test flag): the dust's motes, fog_apply's walk through the world's cubes (FogMotes). The mode bit,
// the cube's side, the reach, the walk's bound, the share of cubes with a mote, the grain's size in pixels, its gain; the field's drift fog_wind[0..2].w (rt_fog.h's RtFogMoteDrift); the direct light
// a cell (fog_solve's, fog_ratio.w its UAV, fog_noise.w its SRV).
#define RT_FOG_MOTES 0x400000
#define RT_FOG_MOTE_STEPS 48
#define RT_FOG_MOTE_CELL 0.25
#define RT_FOG_MOTE_REACH 6.0
#define RT_FOG_MOTE_SHARE 0.05
#define RT_FOG_MOTE_SHARE_FINE 0.9
#define RT_FOG_MOTE_BEAM_LO 4.0   // the fine arm's beam gate (rt_fog.h's RtFogMoteBeam)
#define RT_FOG_MOTE_FINE_FLOOR 0.25   // the fine arm's mote (rt_fog.h's RtFogMoteFineBright, RtFogMoteFineTwinkle, RtFogMoteSwirl)
#define RT_FOG_MOTE_FINE_TOP 1.5
#define RT_FOG_MOTE_SIZE_FINE 0.7
#define RT_FOG_MOTE_SWIRL 0.025
#define RT_FOG_MOTE_HOME_LO 0.3
#define RT_FOG_MOTE_HOME_SPAN 0.4
#define RT_FOG_MOTE_DRIFT_FINE 10.0
#define RT_FOG_MOTE_TWINKLE_RATE 0.6
#define RT_FOG_MOTE_TWINKLE_SPREAD 1.0
#define RT_FOG_MOTE_TWINKLE_BASE 0.75
#define RT_FOG_MOTE_TWINKLE_RISE 0.5
#define RT_FOG_MOTE_OWN_X 7919
#define RT_FOG_MOTE_OWN_Y 104729
#define RT_FOG_MOTE_OWN_Z 1299709
#define RT_FOG_MOTE_SWIRL_K 2.1,1.7,1.9,4.65,4.05,3.45,1.3,1.1,1.5,2.85,3.15,2.55
#define RT_FOG_MOTE_STRICT 0x4000000   // rt-fog-motes-strict.flag: the fine arm's beam gate at RT_FOG_MOTE_BEAM_STRICT_LO..HI
#define RT_FOG_MOTE_BEAM_STRICT_LO 12.0
#define RT_FOG_MOTE_BEAM_STRICT_HI 48.0
static const float kFogMoteSwirlK[12]={RT_FOG_MOTE_SWIRL_K};
#define RT_FOG_MOTE_BEAM_HI 16.0
// I-0144 12.1, D-0339 F2 (rt_fog.h's kRtFogFarLight*, compared by the build; rt-fog-far-light.flag, a bounded run's test flag): FogEval's lit colour rho x J held to the luminance of rho x ref past a distance.
#define RT_FOG_FAR_LIGHT 0x2000000
#define RT_FOG_FAR_LIGHT_NEAR 40.0
#define RT_FOG_FAR_LIGHT_SPAN 80.0
// I-0144 12.1, D-0339 F7 (rt_fog.h's kRtFogContrast*, compared by the build; a default with the traced fog since 2026-12-06, no-rt-fog-contrast.flag the way back): DS3's Contrast, FogEval's colours x max(1 + Contrast (L - 1), 0), L the lit pixel's (veil.z, fog_apply's copy).
#define RT_FOG_CONTRAST 0x8000000
// I-0144 12.1, D-0339 F6, the swarm (rt_fog.h's kRtFogMoteCluster*, kRtFogMoteFade, RtFogMoteCluster, compared by the build): the fine arm's motes in clouds.
#define RT_FOG_MOTE_CLUSTER_CUBES 5.0
#define RT_FOG_MOTE_CLUSTER_LO 0.55
#define RT_FOG_MOTE_CLUSTER_HI 0.7
#define RT_FOG_MOTE_CLUSTER_RISE 0.08
#define RT_FOG_MOTE_FADE 0.35
#define RT_FOG_MOTE_CLUSTER_OFF_X 31337
#define RT_FOG_MOTE_CLUSTER_OFF_Y 7331
#define RT_FOG_MOTE_CLUSTER_OFF_Z 1013
// D-0339 F6, the grains v3 (rt_fog.h's RtFogMoteFineSize): a soft grain of RT_FOG_MOTE_SIZE_FINE pixels (its Gaussian's sigma), wider before RT_FOG_MOTE_FOCUS_NEAR metres (up to
// x (1 + RT_FOG_MOTE_DEFOCUS) at the eye), its peak x (RT_FOG_MOTE_SIZE_REF / size)^2 at most 1; one sharp tap since the grains v4 (v3's motion blur removed at 12.1's optimisation pass).
#define RT_FOG_MOTE_SIZE_REF 0.5   // the grains v6 (its step review's M1): 0.5 keeps an in-focus grain's energy (size^2 x peak, 0.25) at v5's with the size 0.7
#define RT_FOG_MOTE_DEFOCUS 1.0
#define RT_FOG_MOTE_FOCUS_NEAR 0.5
// D-0339 F6, the grains v4 (rt_fog.h's kRtFogMoteCellFine, kRtFogMoteReachFine, kRtFogMoteStepsFine): the fine arm's own cube, reach and walk's bound (no blur, a defocus within 0.5 m).
#define RT_FOG_MOTE_CELL_FINE 0.1
#define RT_FOG_MOTE_REACH_FINE 4.0
#define RT_FOG_MOTE_STEPS_FINE 128
#define RT_FOG_MOTE_CELL_FAR 0.2   // the grains v5: the fine arm's far band, cubes of 20 cm from RT_FOG_MOTE_REACH_FINE to RT_FOG_MOTE_REACH_FAR (rt_fog.h's kRtFogMoteCellFar)
#define RT_FOG_MOTE_REACH_FAR 10.0
#define RT_FOG_MOTE_STEPS_FAR 64
#define RT_FOG_MOTE_CUT 0.004   // a mote's weight below this (times its peak, the fine arm) not drawn: 3.32 sigmas (rt_fog.h's kRtFogMoteCut)
#define RT_FOG_MOTE_FOOTPRINT 3.4   // the grains v5: the neighbours' test's footprint in sigmas, past the cut's (rt_fog.h's kRtFogMoteFootprint)
#define RT_FOG_MOTE_SEAM 0.5   // the grains v5: half the width of the seam at RT_FOG_MOTE_REACH_FINE where the near band's motes the far band does not keep fade out (rt_fog.h's kRtFogMoteSeam)
#define RT_FOG_MOTE_FAR_X 92821   // the hash that picks the one 10 cm sub-cube a 20 cm cube keeps (rt_fog.h's kRtFogMoteFar*)
#define RT_FOG_MOTE_FAR_Y 68917
#define RT_FOG_MOTE_FAR_Z 40503
// I-0144 12.1, D-0339 (rt_fog.h's kRtFogCovered, kRtFogCoverReach; rt-fog-covered.flag): the dust and the fine motes only under a cover (the dust FogCovered, the motes FogMoteEnclosed since 12.1 suite 11: a cone of four tilted rays, then the roof rule).
#define RT_FOG_COVERED 0x10000000
#define RT_FOG_COVER_REACH 60.0   // also the mist's and the banks' roof test (FogCellCovered), a default since D-0339's mist by place
#define RT_FOG_COVER_CLEAR 1.0   // the roof test's least distance off the plane of the column's surface (FogCellCovered; rt_fog.h's kRtFogCoverClear)
#define RT_FOG_COVER_SPREAD 1.5   // the roof test's side points, metres off its point on each world axis, or RT_FOG_COVER_INSET short of a surface stopping the path (FogCellCovered; rt_fog.h's kRtFogCoverSpread)
#define RT_FOG_COVER_INSET 0.1   // a stopped side point's distance short of the stop, metres (FogCellCovered; rt_fog.h's kRtFogCoverInset)
#define RT_FOG_MOTE_CONE_SIN 0.5   // the grains' cone rays under rt-fog-covered: the sine of their tilt off straight up (30 degrees; FogMoteEnclosed; rt_fog.h's kRtFogMoteConeSin)
// I-0144 12.1, D-0339 F3 (rt_fog.h's kRtFogMist*; a default at kRtFogMistDefault and by place (kRtFogMistPlaces), rt-fog-mist.flag level 1 everywhere, rt-fog-mist-2.flag strong, none with no-rt-fog-mist.flag, rt-fog-identity.flag or in a cutscene's frame): the mist, a medium of its own in the dust's volume (FogMistSigma): a ground layer of scale
// height RT_FOG_MIST_H, its wisps two octaves of the noise texture at RT_FOG_MIST_LAMBDA drifting with the time, to RT_FOG_MIST_REACH metres.
#define RT_FOG_MIST 0x20000000
#define RT_FOG_MIST_STRONG 0x40000000
#define RT_FOG_MIST_SIGMA 0.03
#define RT_FOG_MIST_STRONG_K 2.5
#define RT_FOG_MIST_H 2.5
#define RT_FOG_MIST_FLOOR 0.1
#define RT_FOG_MIST_LO -0.1
#define RT_FOG_MIST_HI 0.35
#define RT_FOG_MIST_LAMBDA 6.0
#define RT_FOG_MIST_WIND_X 0.48
#define RT_FOG_MIST_WIND_Z 0.36
#define RT_FOG_MIST_RISE 0.05
#define RT_FOG_MIST_REACH 80.0
#define RT_FOG_MIST_FADE 20.0
// I-0144 12.1, D-0339 F3 v3, the mist's matter (rt_fog.h's kRtFogMistMatter, kRtFogMistBold, kRtFogBank*; rt-fog-mist-3.flag, rt-fog-mist-4.flag its bold arm; bounded runs' test flags, the matter a default in its places (rt_fog.h's kRtFogMistPlaces), none in
// a cutscene's frame): in place of the normal and strong mist's law, a medium of fog banks (FogBankSigma): a ground layer whose top rolls between RT_FOG_BANK_TOP0 and TOP0 + TOP1 metres
// (a slow wide noise), broken into banks and gaps, and sparse wisps above it, warped and flattened, hugging the ground; no uniform floor anywhere, so the far field holds no veil; lit with
// its own shadow toward the sun and under itself, a forward-scattering droplets' phase, its own albedo (FogBankCell); outdoors only (the place's openness).
#define RT_FOG_MIST_MATTER 0x60000000
#define RT_FOG_MIST_BOLD 0x80000000
#define RT_FOG_BANK_SIGMA 0.12
#define RT_FOG_BANK_TOP0 0.3
#define RT_FOG_BANK_TOP1 1.2
#define RT_FOG_BANK_EDGE 0.3
#define RT_FOG_BANK_LOW_LAMBDA 16.0
#define RT_FOG_BANK_LOW_Y 3.1
#define RT_FOG_BANK_BREAK_LAMBDA 12.0
#define RT_FOG_BANK_FINE_LAMBDA 4.0
#define RT_FOG_BANK_FINE_W 0.5
#define RT_FOG_BANK_BREAK_LO -0.1
#define RT_FOG_BANK_BREAK_HI 0.25
#define RT_FOG_BANK_WISP_SIGMA 0.25
#define RT_FOG_BANK_WARP_LAMBDA 10.0
#define RT_FOG_BANK_WARP 3.0
#define RT_FOG_BANK_WARP_Y 0.35
#define RT_FOG_BANK_WARP_SHIFT 17.3
#define RT_FOG_BANK_WARP_GRAD 2.0
#define RT_FOG_BANK_WISP_LAMBDA 12.0
#define RT_FOG_BANK_DETAIL_LAMBDA 4.0
#define RT_FOG_BANK_DETAIL_W 0.35
#define RT_FOG_BANK_FLAT 1.8
#define RT_FOG_BANK_WISP_LO 0.18
#define RT_FOG_BANK_WISP_HI 0.4
#define RT_FOG_BANK_WISP_H 3.0
#define RT_FOG_BANK_WISP_TOP 8.0
#define RT_FOG_BANK_WISP_CAP 4.0
#define RT_FOG_BANK_REACH 80.0
#define RT_FOG_BANK_FADE 30.0
#define RT_FOG_BANK_WISP_REACH 45.0
#define RT_FOG_BANK_WISP_FADE 15.0
#define RT_FOG_BANK_WISP_NEAR0 2.0
#define RT_FOG_BANK_WISP_NEAR1 8.0
#define RT_FOG_BANK_NEAR0 1.0
#define RT_FOG_BANK_NEAR1 5.0
#define RT_FOG_BANK_WIND_X 0.8
#define RT_FOG_BANK_WIND_Z 0.6
#define RT_FOG_BANK_DRIFT_LOW 0.25
#define RT_FOG_BANK_DRIFT_BREAK 0.4
#define RT_FOG_BANK_FINE_DRIFT 1.5
#define RT_FOG_BANK_DRIFT_WARP 0.3
#define RT_FOG_BANK_DRIFT_WISP 0.7
#define RT_FOG_BANK_ALBEDO 0.9
#define RT_FOG_BANK_G1 0.55
#define RT_FOG_BANK_G2 -0.15
#define RT_FOG_BANK_LOBE 0.75
#define RT_FOG_BANK_UP_K 0.5
#define RT_FOG_BANK_BOLD_K 1.8
#define RT_FOG_BANK_BOLD_TOP 1.4
#define RT_FOG_BANK_BOLD_LO 0.05
#define RT_FOG_BANK_SHADOW_STEPS 0.6,1.8,4.2
#define RT_FOG_BANK_SHADOW_WIDTHS 1.2,1.2,3.6
#define RT_FOG_BANK_UP_STEPS 0.8,2.4
#define RT_FOG_BANK_UP_WIDTHS 1.6,1.6
#define RT_FOG_CONTRAST_LUMA_R 0.29891
#define RT_FOG_CONTRAST_LUMA_G 0.58661
#define RT_FOG_CONTRAST_LUMA_B 0.11448
#define RT_FOG_MOTE_SIZE 0.6
#define RT_FOG_MOTE_GAIN 1.0
#define RT_FOG_MOTE_GAIN_SHIFT 23
#define RT_FOG_MOTE_GAIN_MASK 0x1800000
#define RT_GI_SALT 0x2000u   // the GI's ray's own random salt (`gi`, nrd_signal, ReSTIR's initial sample; HitRadiance's diagnostic)
#define RT_REFLECT_FAR 1.0e4   // R6c: the specular hit distance of a miss and of the cubes along R (their environment at infinity)
#define RT_DENOISE_SKY_Z 2.0e5   // R7c: a pixel without a surface, past NRD's range (rt_denoise.h's kRtDenoiseSkyZ, kRtDenoiseRange 1e5)
// RtReflectConstants (rt_scene.h): the camera as RtViewConstants' first rows, the extent, the slots of the depth (R32 of the D32S8),
// GB0, GB1, GB3; whether a material table is bound, the frame's seed, the regions', lights' and light sets' counts, the mode
// (RT_REFLECT_*: bits 0 to 29, every one taken: 1 BOUNCE_LEAN and 5 SPECULAR_LEAN I-0149 T3's; 30 and 31 the C++'s alone, kRtReflectProbeInside and kRtReflectNrdFlatNear; 24 LOCAL_CAST and 25 SPEC_HORIZON I-0144's), the raster's material samplers' anisotropy and mip bias, `gi_paths` (I-0132 R12g: the GI's paths a pixel at the PT level, 1 to 4;
// in the place of R6b's roughness cut, unused since I-0132 R11d, every surface traced), the sun's cone (cosine; 0 sharp), the shadow rays' offset (kRtShadowRayOffset), the frame's dominant rows and
// FC_ShadowColor (both unused by the shader since I-0132 R11d: RtAmbientOf and the sun's floor removed; I-0144 tranche 2: the second's x is now `sky_diffuse`, the diffuse paths' sky scale, 1 by default, a test tool); the frame's sun (toward it, world: the traced shadow's) and in its w a local light's sphere as a share of its range;
// R6c: the water's plane (n·X + w = 0, n the water's up) and the reflection target's extent (the `water` programme's); R7a: GB2's slot
// (the `gi` programme's); R7b: the camera's position at the cache's last resolve (`previous`, its xyz; cache_resolve's); R7c: the
// velocity target's slot, its rows' scale and the camera's current-to-previous screen rows (nrd_signal's motion, the velocity resolve's
// formula), the denoised radiance's slot (gi_compose's; spec_compose's the specular's, I-0132 R11), REBLUR's hit distance parameters; I-0128 R8b: the PT level's path vertices
// (`bounces`, PathVertices).
struct Reflect {float4 right;float4 up;float4 forward;float4 position;float4 jitter;uint width;uint height;uint depth;uint gb0;uint gb1;uint gb3;
    uint materials;uint seed;uint regions;uint lights;uint sets;uint mode;uint anisotropy;float texture_bias;uint gi_paths;float cone;float4 offset;
    float4 dominant;float4 sky_diffuse;float4 sun;float4 plane;uint water_width;uint water_height;float time;uint gb2;float4 previous;
    uint velocity;uint denoised;uint mean;uint bounces;float4 velocity_scale;float4 current_to_previous[4];float4 hit_distance;
    float4 eye_previous;uint4 restir;uint4 probe;   // I-0129 R9a: the probes' requests' and results' slots, their count (`probe`)
    uint4 ser;   // I-0132 R11b: the reordered programmes' outputs: the colour's and the distance's UAV slots, then their SRV slots (ser_apply)
    // I-0144 tranche 5 (DESIGN §8; rt_scene.h's RtReflectConstants, the same rows, 592 bytes before 5b.2's row): the traced fog's. fog: the light's write UAV,
    // history SRV, the count's write UAV, history SRV; fog_mean: the distance means' UAV, the height means' UAV, their SRVs; fog_dims: W, H,
    // D, the mode (RT_FOG_*); fog_misc: the sky buffer's UAV slot, N, the rate, fog_place's smoothing weight (a float's bits; 0 without RT_FOG_PLACE); fog_slices: zn, zf, o, g; fog_medium: the card's share, the
    // albedo bound, the density's factor (0 or 1: none; rt-fog-density-N.flag: fog_solve, fog_apply and the rays' forward fog read it), the near medium's factor n (.w; I-0144 tranche 5d, DESIGN-SHAFTS §1: 0 none, 1, 2 or 4 by rt-fog-near.flag, rt-fog-near-2.flag, rt-fog-near-4.flag (4 > 2 > 1); fog_solve's FogTransmittance and fog_apply's amount read it; FillRtReflectFrame's, every builder); fog_previous: the last encoded fog frame's camera rows. Read by: fog_light (it writes fog.x and fog.z, reads the history
    // fog.y and fog.w, fog_previous, fog_dims, fog_misc.y and .z, fog_slices.w, fog_medium.x, the depth; with RT_FOG_LOCAL and without RT_FOG_LOCAL_UNSHADOWED, 5b.2, also the lights, the light grid, the mode, sun.w and fog_ratio), fog_sky (fog_misc.x, the camera, sky_diffuse.x, offset.z, mode and materials: not fog_slices.w),
    // fog_solve (fog.y and fog.w rebound to this frame's light and count, fog_mean.x and .y, fog_dims, fog_medium.w, the depth and GB3; with RT_FOG_LOCAL, 5b.1, also the lights, the light grid, the mode, sun.w and fog_slices.w), fog_apply (fog_dims, fog.w for
    // view 6, fog_mean.z and .w, fog_misc.x and .y, fog_medium.y, .z and .w, the camera, the depth and GB3; fog_solve, SkyLayer and the mirror hits read fog_medium.z too, the density's factor, in every programme). Zero by default but fog_medium.z (FillRtReflectFrame's, every builder). fog_place (I-0144 12.1 step 3, 12.1's Farron weights) reads fog_mean.z and .w, fog_misc.x and .w, fog_dims, fog_slices, fog_medium.z and .w, fog_matter.w, the camera, the depth, GB3 and the records, scene, table and rows (FogAmounts, FogSkySurface). The other programmes' code names no other row.
    // I-0144 tranche 5b.2 (608 bytes): fog_ratio: the local lights' shadow ratio's write UAV, its history SRV (EncodeFog rebinds .y to this frame's for
    // fog_solve), its running mean's N (8), the motes' direct light's UAV (I-0144 12.1, D-0339 F6: fog_solve's .w with RT_FOG_MOTES). Read by fog_light (.x, .y, .z) and fog_solve (.y) with RT_FOG_LOCAL and without RT_FOG_LOCAL_UNSHADOWED.
        // I-0144 tranche 5m (704 bytes; DESIGN-MATTER): fog_matter: the density texture's write UAV and SRV, the optical-depth ratio texture's write UAV and SRV (fog_density writes the first, fog_solve the third;
    // fog_solve and view 8 read the second, fog_apply the fourth); fog_noise: the noise texture's SRV, the dust's UAV and SRV (D-0339 F5), the motes' direct light's SRV (F6, fog_apply's); fog_wind: the three octaves' phases in the texture's periods (xyz, the wind's drift at this
    // frame's time, the octave's offset included: rt_fog.h's RtFogWindPhase) and in their w the motes' drift (metres, F6), then (x) the noise's amplitude A and (yzw) the dust's phase (F5). Read by fog_density, fog_light (self-shadow), fog_solve and fog_apply with the matter's bits.
    uint4 fog;uint4 fog_mean;uint4 fog_dims;uint4 fog_misc;float4 fog_slices;float4 fog_medium;float4 fog_previous[4];uint4 fog_ratio;uint4 fog_matter;uint4 fog_noise;float4 fog_wind[4];
    // I-0144 5c.3 (832 bytes; rt_scene.h's RtReflectConstants, the same rows): the veil pass's record (fog_veil). veil: x the reference depth's SRV slot (the sky veil: the depth copied at the forward block's start; the water veil: the
    // readable depth t56 holds), y the mode (0 none, 1 the sky, 2 the water), z and w the sky's copies of the lit HDR (before the forward block, after its 0x1F rows); veil_col0: the record's Col0 (xyz; w 0 there; in fog_solve's frame w the place level's fade's normal-mist share, FogMistOther, D-0339); veil_fog: its six rows. Read by fog_veil alone (veil_col0.w by fog_solve).
    uint4 veil;float4 veil_col0;float4 veil_fog[6];
    uint4 effects;   // I-0149 T5 (848 bytes, every build's: the design review's H3; rt_scene.h's RtReflectConstants::effects): the effect cards' slots (rt_effects.hlsli), w 0: none
    // I-0149 T7 (864 bytes, every build's; rt_scene.h's RtReflectConstants::fog_path; DESIGN-T7 §6 point 5): the paths' medium volumes. In fog_solve's frame (fog_solve_medium) their UAVs,
    // in a reader's frame (the paths' legs) their SRVs: x the light (rgb A, a V), y the local light (rgb Loc, a the validity), z the matter (sigma_f, sigma_b, V exp(-w tau_sun), the up factor; 0 without
    // the medium), w 0 (a reader's frame under the medium reference arm: the fog's card share, asfloat, D-0348). Zero by default and in fog_apply's and the probes' copies.
    uint4 fog_path;
#if RT_PATH_ROWS   // I-0149 T1's fifth review M1: the integrator's builds alone (RT_PATH_ROWS 1); every other declares 864 bytes (the CPU block's prefix: main's 832, T5's `effects`, T7's `fog_path`)
    uint4 path[2];   // I-0149 T1 (896 bytes with T5's `effects` and T7's `fog_path`): the PT level's integrator's slots and flags (rt_scene.h's RtReflectConstants::path; rt_path.hlsli)
#endif
    };
ConstantBuffer<Reflect> frame:register(b0);
// I-0144 (Thomas, 2026-11-30: the fog's density by small factors, a test flag, the default unchanged): the medium k times as dense, fog_medium.z = k
// (0 or 1: DS3's own amounts): each amount a (DS3's d and h, whose complements the composite multiplies) becomes 1 - (1 - a)^k, so each transmittance
// 1 - a becomes (1 - a)^k: in fog_apply's terms, the rays' forward fog (RtForwardFog's k) and fog_solve's weights alike (FogTransmittance: T^k under the
// uniform law, where 1 - d is the shape T, and (a T + 1 - a)^k under the authored law, where the cap a no longer cancels; FogRamp's FogDense); DS3's own
// forward, water and effect draws keep their amounts (a named limit: their own programmes' fog); the means stay means.
float FogDensityOf(){return frame.fog_medium.z>0?frame.fog_medium.z:1.0;}
// D-0339 F5: the dust's level from the mode (rt_fog.h's RtFogDustLevel): 0, 1, 2, 4.
// The openness from its stored word (rt_fog.h's RtFogOpenRead): 1 + the share once written; unwritten (0) or not finite, 1 (open: no dust, no motes).
float FogOpenRead(float stored){return stored>=1 && stored<=2?stored-1:1;}
float FogDustLevel(){const uint k=(frame.fog_dims.w&RT_FOG_DUST_MASK)>>RT_FOG_DUST_SHIFT;return k?float(1u<<(k-1)):0.0;}
bool FogMistOn(){return (frame.fog_dims.w&(RT_FOG_MIST|RT_FOG_MIST_STRONG))!=0;}   // D-0339 F3: the mist, in the dust's volume
bool FogBankOn(){return (frame.fog_dims.w&RT_FOG_MIST_MATTER)==RT_FOG_MIST_MATTER;}   // D-0339 F3 v3: the mist's matter (both bits), FogBankSigma's law in place of FogMistSigma's
// D-0339, the place level's fade (rt_fog.h's RtFogMistFade): under the banks' bits, the normal mist's share beside them (veil_col0.w, the veil's record's spare lane; 0 outside a fade)
float FogMistOther(){return FogBankOn()?saturate(frame.veil_col0.w):0.0;}
bool FogMediumOn(){return FogDustLevel()>0 || FogMistOn();}   // the dust's volume written and applied: the dust, the mist or both
float FogDense(float amount){return RtFogDenseAmount(amount,FogDensityOf());}
// I-0144 tranche 5d (DESIGN-SHAFTS §1; rt_fog.h's RtFogNearTransmittance): the near medium, bounded runs' test flags rt-fog-near / -near-2 / -near-4 (fog_medium.w = n = 1, 2 or 4; 4 > 2 > 1; 0 none): the medium-free sphere of radius DistOffset that we add (measured along the 3D ray; DS3's own fog-free region is not a sphere: under DS3's horizontal metric it is a vertical cylinder of radius DistOffset)
// (e.y) filled with the record's own starting density sigma0 = n a ln2 / Dist (a = max(e.x, 0), not clamped to 1, e.z = 1 / Dist): T_near(s) = exp(-sigma0 min(s, max(e.y, 0))), s the distance along the ray. Off under the uniform
// law (it has no sphere) and n 0: the amounts are then DS3's, byte for byte.
bool FogNearOn(){return frame.fog_medium.w>0 && (frame.fog_dims.w&RT_FOG_UNIFORM)==0;}
float FogNearTransmittance(float4 e,float s){return exp(-frame.fog_medium.w*max(e.x,0)*0.69314718*e.z*min(s,max(e.y,0)));}
RaytracingAccelerationStructure scene:register(t0);
StructuredBuffer<RtMaterialRecord> table:register(t1);
ByteAddressBuffer rows:register(t2);       // RtInstanceRow by instance index, then each skinned instance's frames word and slice bases, then the forward blocks (RtForwardRow)
StructuredBuffer<RtLight> lights:register(t3);
ByteAddressBuffer regions:register(t4);    // a region every 416 bytes: CB_ENVMAP_REGION (400), its cube's slot, 1 when parallax-corrected
ByteAddressBuffer sets:register(t5);       // cbLight's FC_DirLight sets, 288 bytes a set (the light programmes' 18 rows)
ByteAddressBuffer fogs:register(t6);       // R6d: cbFog's FC_FogParamArray sets, 96 bytes a set (GXLightComposite's 6 rows), the same index
// I-0128 R8c (R8-PLAN §6, rt_light_grid.h): the frame's lights binned in a world grid about the camera, with RT_REFLECT_LIGHT_GRID:
// its header (the origin and the cell's size as floats, the cells along x, y, z and their count), each cell's {first word, count},
// the light indices (ascending in each cell).
ByteAddressBuffer light_grid:register(t7);
SamplerState wrap:register(s0);
#include "rt_effects.hlsli"   // I-0149 T5 (lane B): the effect cards in the rays (DESIGN §6.1), on frame.effects
struct Out {float4 position:SV_Position;};
[RootSignature(ReflectRoot)]
Out vs(uint id:SV_VertexID){Out o;const float2 uv=float2((id<<1)&2,id&2);o.position=float4(uv*float2(2,-2)+float2(-1,1),0,1);return o;}
// I-0132 R11e (D-0262, no fallback): the region cubes' sampling (RegionWeight, RegionCube, Coverage, Regions, Cubes), read only on a
// frame without a top level since R11d, removed: such a frame is never shown (its world black, magenta in the test runs).
// A set's row r (FC_DirLight[set], 18 rows: Vec_0..3, Col_0..3, Spc_0..3, AmbientSH[3], AmbientReflection, bLocalLight, FC_SsaoWeight).
float4 SetRow(uint set,uint r){return asfloat(sets.Load4(288*set+16*r));}
// One directional light's specular as GXLightAcc_DDirLightShadowed1 makes it: sat(N·H)^n' × (F0 + (1 − F0)(1 − sat(V·H))⁵) ×
// sat(N·L) / max(N·V, N·L, 1e-4) × (n' / 8 + 1 / 4), n' = max(1, n w / (0.01 n + w)), n = 2^(13 g), w the light's Vec.w.
float3 DirSpecular(float4 l,float3 n,float3 v,float3 f0,float g,float nl){
    const float3 h=normalize(v+l.xyz);const float e=exp2(13*g);const float lobe=max(e*l.w/(e*0.01+l.w),1);
    const float f=pow(1-saturate(dot(v,h)),5);
    return RtPow(saturate(dot(h,n)),lobe)*(f0+(1-f0)*f)*(saturate(nl)/max(max(dot(v,n),nl),0.0001))*(lobe*0.125+0.25);}
// The set's directional lights at a surface (DDirLightShadowed1's terms, its translucency left out, the SSAO weights at AO 1):
// `seen` the first light's mask term (`s`, the traced sun's visibility, times a lightmapped hit's t26.a under RT_REFLECT_HIT_LIGHTMAP_MASK, another hit's instance ShLightMask.x under RT_REFLECT_HIT_SUN_MASK; I-0132 R11d (D-0262): no lerp(1 − FC_ShadowColor, 1, s) floor).
// I-0141 tranche 28's share variant (test tooling; RT_REFLECT_HIT_NO_SUN also a cutscene frame's default, D-0338): RT_REFLECT_HIT_NO_SUN takes light 0, RT_REFLECT_HIT_NO_FILL lights 1 to 3, out of
// the hits' light (the passes the GI's diagnostic bits reach: the GI's rays, the specular rays on NRD's frames, the cache's update, the path integrator's (rt_path.hlsli);
// the probes too with tranche 34's share bit 65536).
void DirLights(uint set,float3 n,float3 v,float3 f0,float g,float3 seen,out float3 diffuse,out float3 specular){
    const float4 l0=SetRow(set,0),l1=SetRow(set,1);const float nl0=dot(l0.xyz,n),nl1=dot(l1.xyz,n);
    const float sun=(frame.mode&RT_REFLECT_HIT_NO_SUN)?0:1,fill=(frame.mode&RT_REFLECT_HIT_NO_FILL)?0:1;
    diffuse=sun*SetRow(set,4).rgb*seen*(1-f0)*saturate(nl0)+fill*SetRow(set,5).rgb*(1-f0)*saturate(nl1);
    specular=sun*SetRow(set,8).rgb*seen*DirSpecular(l0,n,v,f0,g,nl0)+fill*SetRow(set,9).rgb*DirSpecular(l1,n,v,f0,g,nl1);
    const uint2 local=asuint(SetRow(set,16).xy);
    [unroll]for(uint k=0;k<2;++k){if(!local[k] || !fill)continue;const float4 l=SetRow(set,2+k);const float nl=dot(l.xyz,n);
        diffuse+=SetRow(set,6+k).rgb*(1-f0)*min(pow(nl*0.5+0.5,2),1);specular+=SetRow(set,10+k).rgb*DirSpecular(l,n,v,f0,g,nl);}}
bool Occluded(uint mask,float3 origin,float3 dir,float far){
    RayDesc ray;ray.Origin=origin;ray.Direction=dir;ray.TMin=frame.offset.z;ray.TMax=far;
    return RtOccluded(scene,table,rows,frame.materials!=0,mask,ray,wrap);}
// R7b: the cache's grid (SHaRC's logarithmic levels about the camera: a cell 2^level / RT_CACHE_SCALE metres, the level log2 of its
// distance, at least 1: 4 cm within 2 m, 16 cm at 10 m, 1.3 m at 100 m; SHaRC's samples' scale), its 2^22 entries (kRtCacheEntries,
// 160 MiB: its guide's baseline), the radiance's fixed-point scale (1e4: the dim interiors' ambient a few thousandths, 4e5 a cell a
// frame before the 32-bit sums overflow), the frames a cell accumulates (10) and keeps without a sample (64: about a second).
#define RT_CACHE_SCALE 50.0
#define RT_CACHE_ENTRIES asuint(frame.previous.w)   // the C++ side's kRtCacheEntries (EncodeCache and Bind write it: one source; step review L3)
#define RT_CACHE_RADIANCE_SCALE 1.0e4
#define RT_CACHE_FRAMES 10u
#define RT_CACHE_STALE 64u
#define RT_CACHE_FILLED 4.0          // a cell's samples at which the cache witness reads full green (the diagnostic's only use since I-0132 R11d; R7b's seed fade removed)
#define RT_CACHE_ALBEDO_MIN 0.02     // the demodulation's floor (a black albedo's voxel: no division by zero)
#define RT_CACHE_SAMPLE_MAX 256.0    // a sample's radiance at most (the 32-bit sums of a cell's frame: 1,677 such samples; step review L4, L5)
// What a path gives the cells: finite, not negative (a float to uint conversion of either is undefined: step review L4), at most
// RT_CACHE_SAMPLE_MAX.
float3 CacheSample(float3 x){return all(isfinite(x))?clamp(x,0,RT_CACHE_SAMPLE_MAX):0;}
SharcParameters CacheParameters(){
    SharcParameters s;s.gridParameters.cameraPosition=frame.position.xyz;s.gridParameters.logarithmBase=SHARC_GRID_LOGARITHM_BASE;
    s.gridParameters.sceneScale=RT_CACHE_SCALE;s.gridParameters.levelBias=SHARC_GRID_LEVEL_BIAS;
    s.hashMapData.capacity=RT_CACHE_ENTRIES;s.hashMapData.hashEntriesBuffer=cache_keys;
    // No anti-firefly filter: the demodulated weights (1 / albedo) exceed its threshold by design, and the throughputs (albedos) never grow.
    s.radianceScale=RT_CACHE_RADIANCE_SCALE;s.enableAntiFireflyFilter=false;s.accumulationBuffer=cache_accumulated;s.resolvedBuffer=cache_resolved;
    return s;}
// A hit's ambient (its diffuse indirect light, before its albedo): its cell's answer in the radiance cache (its position and geometric
// normal) on the GI frames, nothing without the cache (no-rt-cache.flag: the hits get no ambient). I-0132 R11d (D-0262: no lighting
// cheat): DS3's baked ambient (RtAmbientOf: the lightmaps, the instances' SH) no longer seeds it (R7b's seed, removed), and the cell
// answers whatever the path's footprint (the `spread` rule went with the seed; a sharp reflection's hit reads its cell's answer):
// an empty cell answers 0 until the cache's paths fill it (SHaRC's own start). SHaRC's other rule kept (R11d's final review M5): a
// segment shorter than the cell (`segment`, the ray's distance to the hit: a corner, a contact) ramps the answer to 0 over one cell,
// so a cell straddling the corner neither leaks into it nor feeds itself. R7a's diagnostic rt-gi-no-ambient: none.
float3 HitAmbient(RtSurface h,float segment){
    if((frame.mode&RT_REFLECT_GI_NO_AMBIENT) || !(frame.mode&RT_REFLECT_CACHE))return 0;
    const SharcParameters s=CacheParameters();
    const SharcVoxelData cell=SharcGetVoxelData(s.resolvedBuffer,HashMapFindEntry(s.hashMapData,h.position,h.geometric,s.gridParameters));
#if !SHARC_UPDATE
    if(frame.mode&RT_REFLECT_CACHE_WITNESS)return lerp(float3(1,0,0),float3(0,1,0),saturate(cell.accumulatedSampleNum/RT_CACHE_FILLED));
#endif
    const float size=HashGridGetVoxelSize(HashGridGetLevel(h.position,s.gridParameters),s.gridParameters);
    return cell.accumulatedRadiance*saturate(segment/size);}
// I-0128 R8c: the cell of `p` in the frame's light grid (rt_light_grid.h's RtLightGridCellOf: floor((p − origin) / cell)), its first
// index word and its count; false without the grid or outside it (a value not finite included): the whole list then.
bool LightCell(float3 p,out uint first,out uint count){
    first=0;count=frame.lights;
    if(!(frame.mode&RT_REFLECT_LIGHT_GRID))return false;
    const float4 head=asfloat(light_grid.Load4(0));const uint4 dims=light_grid.Load4(16);
    const float3 c=floor((p-head.xyz)/head.w);
    if(!all(c>=0) || !all(c<float3(dims.xyz)))return false;
    const uint3 at=uint3(c);const uint2 range=light_grid.Load2(4*(8+2*((at.z*dims.y+at.y)*dims.x+at.x)));   // 8: kRtLightGridHeader (asserted there)
    first=range.x;count=range.y;return true;}
// RtReflectLightStop, a local light's stop for the rays' hits and the fog (not rt_lights.hlsl's RtLightStop, whose sphere is RR's frames' alone: the final
// review's L6, renamed apart) (metres): where its shadow rays stop short of it (R4c's rule: a share of its range, frame.sun.w, capped at
// RtLightRadiusMax, at least 0.1 m: its housing; a flame's, RT_LIGHT_FLAME, I-0144 tranche 4, by its fixture stop, to_light[0].y), and the
// distance floor of the fog's local term (I-0144 tranche 5b.1). The range: a physical light's (RT_LIGHT_PHYSICAL, f16 in kind's high half),
// a spot's position.w, a legacy point's 1 / sqrt(position.w) (I-0132 R11h: DS3's range).
// A local light's shadow ray's mask (HitLight's rule): under the split (RT_REFLECT_ADDED_SPLIT, D-0318's default) the added surfaces
// (RtMaskLocalAdded) for a visible emitter's light alone (not RT_LIGHT_NO_ADDED); without it, every light but a shadowed one meets them
// (I-0144 « Next » 4b: RtLightSeen's rule).
uint RtLightShadowMask(RtLight light){
    if(frame.mode&RT_REFLECT_ADDED_SPLIT)return (light.kind&RT_LIGHT_NO_ADDED)!=0?RtMaskLocalBits:RtMaskLocalBits|RtMaskLocalAddedBits;
    return (light.kind&RT_LIGHT_SHADOWED)!=0?RtMaskLocalBits:RtMaskLocalBits|RtMaskLocalAddedBits;}
float RtReflectLightStop(RtLight light){
    const float reach=(light.kind&RT_LIGHT_PHYSICAL)?f16tof32(light.kind>>16):(light.kind&RT_LIGHT_KIND)==RT_LIGHT_SPOT?light.position.w:rsqrt(max(light.position.w,1e-12));
    return (light.kind&RT_LIGHT_FLAME)!=0?light.to_light[0].y:max(min(frame.sun.w*reach,RtLightRadiusMax),0.1);}
// The hit's direct light: `diffuse` before its albedo (the set's directional lights with the traced sun, the local lights), `specular`
// toward the ray's origin.
void HitLight(RtSurface h,RtInstanceRow row,float3 dir,uint2 p,uint salt,out float3 direct,out float3 glossy){   // salt: the calling pass's (I-0126 R7a step review L2)
    const float3 v=-dir;const float3 origin=h.position+h.geometric*(frame.offset.x+frame.offset.y*length(h.position-frame.position.xyz));
    const uint set=row.lit.w<frame.sets?row.lit.w:0;
    float s=1;
    // I-0141 tranches 29 and 30 (saturate: a NaN 0): the surface's own form first (tranche 30's third step review M1).
    const float mask=h.ambient==RT_AMBIENT_DOL?((frame.mode&RT_REFLECT_HIT_LIGHTMAP_MASK)?saturate(h.lightmap_sun):1):
        (frame.mode&RT_REFLECT_HIT_SUN_MASK) && (row.lit.x&1u)!=0?saturate(row.mask.x):1;
    if((frame.mode&RT_REFLECT_SUN) && !(frame.mode&RT_REFLECT_HIT_NO_SUN) && mask>0){float3 toward=frame.sun.xyz;
        if(frame.cone>0)toward=RtConeSample(toward,frame.cone,RtRandom2(p,frame.seed,salt+2));
        s=dot(toward,h.geometric)>0 && !Occluded(RtMaskSunBits,origin,toward,1.0e5)?1:0;}
    const float3 seen=s*mask;   // I-0132 R11d (D-0262): no FC_ShadowColor floor under the traced sun (DS3's sky light faked in its shadows: the GI's)
    float3 diffuse,specular;DirLights(set,h.normal,v,h.f0,h.gloss,seen,diffuse,specular);
    // The local lights (rt_lights.hlsli's terms, their common factors: diffuse × (1 − F0 / 2), specular × F0).
    RtLitSurface ls;ls.position=h.position;ls.eye=dir;ls.normal=h.normal;ls.gloss=h.gloss;ls.translucency=0;
    float3 ld=0,lsp=0;
    // I-0128 R8c: the lights of the hit's cell (every light that can reach it, in the list's order), else the whole list; the draws
    // keyed by the light's index, so the sums and the choice are the whole list's with its zero terms left out.
    uint first=0,count=frame.lights;const bool cell=LightCell(h.position,first,count);
    // I-0144: LOCAL_CAST at the RT level too, except under GI_NO_LOCAL there (no local light at the hits, as without the flag; the
    // third step review's L1); the PT level samples its light whatever GI_NO_LOCAL says, as before.
    const bool no_local=(frame.mode&RT_REFLECT_GI_NO_LOCAL)!=0;
    // I-0149 T3: the RT level's lighting (bounce hits) or reflections (the specular lobe's: SpecularSample's salt) level leaves the hit's
    // shadow ray out, the cast's choice with it: the lights summed unshadowed below (the PT level's branch whatever the bits).
    const bool lean=(frame.mode&(salt==RT_REFLECT_SALT?RT_REFLECT_SPECULAR_LEAN:RT_REFLECT_BOUNCE_LEAN))!=0;
    if((frame.mode&RT_REFLECT_PT) || ((frame.mode&RT_REFLECT_LOCAL_CAST) && !lean && !no_local)){float sum=0,chosen=0;uint pick=0;float3 cd=0,cs=0;
        for(uint j=0;j<count;++j){const uint k=cell?light_grid.Load(4*(first+j)):j;float3 dl,tl,sl;RtLocalLight(lights[k],ls,dl,tl,sl);dl=max(dl,0)*(1-h.f0*0.5);sl=max(sl,0)*h.f0;
            const float target=dot(dl+sl,float3(0.2126,0.7152,0.0722));if(!(target>0))continue;
            sum+=target;if(RtRandom2(p,frame.seed,salt+0x100+k).x*sum<target){pick=k;chosen=target;cd=dl;cs=sl;}}
        if(sum>0){const float3 to=lights[pick].position.xyz-origin;const float d=length(to);
            // The ray stops short of the light by its stop (RtReflectLightStop: its sphere, a flame's fixture stop).
            const float stop=RtReflectLightStop(lights[pick]);
            // I-0144 « Next » 4b and the split (D-0318's default): RtLightShadowMask (the diagnostics' and the split's step reviews' M1).
            const bool hidden=d>stop && Occluded(RtLightShadowMask(lights[pick]),origin,to/d,d-stop);
            const float weight=hidden?0:sum/chosen;ld=cd*weight;lsp=cs*weight;}}
    else if(!no_local)for(uint j=0;j<count;++j){const uint k=cell?light_grid.Load(4*(first+j)):j;float3 dl,tl,sl;RtLocalLight(lights[k],ls,dl,tl,sl);ld+=max(dl,0)*(1-h.f0*0.5);lsp+=max(sl,0)*h.f0;}
    direct=diffuse+ld;glossy=specular+lsp;
}
// One GGX sample of the visible normals (Heitz 2018) around n for the view v (toward the eye), α the roughness squared.
float3 GgxNormal(float3 n,float3 v,float alpha,float2 u){
    float3 t,b;RtBasis(n,t,b);const float3 vl=normalize(float3(dot(v,t)*alpha,dot(v,b)*alpha,dot(v,n)));
    const float3 t1=vl.z<0.9999?normalize(cross(vl,float3(0,0,1))):float3(1,0,0);const float3 t2=cross(t1,vl);
    const float r=sqrt(u.x),phi=6.2831853*u.y;const float p1=r*cos(phi);float p2=r*sin(phi);const float sv=0.5*(1+vl.z);
    p2=(1-sv)*sqrt(1-p1*p1)+sv*p2;const float3 nh=p1*t1+p2*t2+sqrt(max(0,1-p1*p1-p2*p2))*vl;
    const float3 m=normalize(float3(alpha*nh.x,alpha*nh.y,max(0,nh.z)));return normalize(m.x*t+m.y*b+m.z*n);}
// I-0125 R6d (R6-PLAN §7): what a reflection ray that met no surface brings back from the forward slices (the sky's dome, its
// scrolling zenith and its cloud sheets: the forward records, RtForwardAt's three programmes): every forward candidate along `ray`
// (RtMaskForward; each one non-opaque, then RtKeeps' alpha test) as its programme draws it, fogged as the programme fogs it from the
// ray's origin (the reflecting point: the fog along the reflected leg, the first leg's the raster's own, the water's or the composite's),
// composed as the rows blend: the nearest opaque layer (blend ONE, ZERO), then the blended layers in front of it from far to near (the
// RT_SKY_LAYERS nearest). Two traversals (R6d's final review: no blended layer evaluated before the opaque one is known): the first
// finds the nearest opaque layer, the second, up to it, the blended ones, and only when a blended candidate lies in front of it
// (the final review's L5). False with no opaque layer (no dome there: the caller's cubes,
// the clouds left out). `cone` and `start` as TraceRadiance's.
#define RtMaskForwardBits 0x10u
#define RT_SKY_LAYERS 4
float3 SkyLayer(RtMaterialRecord record,RtInstanceRow row,uint geometry,float3x4 world,uint primitive,float2 bary,float width,float3 eye,out float alpha){
    float4 tint,fog[6];RtForwardRowOf(rows,row.forward,tint,fog);float3 at;
    const float4 c=RtForwardAt(table,record,row,rows,geometry,world,primitive,bary,tint,frame.time,width,wrap,at);alpha=c.a;
    return RtForwardFog(c.rgb,at,eye,frame.position.y,fog,FogDensityOf());}   // the density's factor (fog_medium.z; 1 by default)
float SkyFactor(uint factor,float alpha){return factor==RT_FACTOR_ONE?1:factor==RT_FACTOR_SRC_ALPHA?alpha:factor==RT_FACTOR_INV_SRC_ALPHA?1-alpha:0;}
// A forward record of an instance with its forward block (the step review's L1: an instance whose block was not made, its mulCol or its
// fog not read, is refused by the raster's forward rows; I-0144 tranche 2 step 5: a skinned or wind-moved forward instance has its block too, the
// collect listing it as a placed one, so an instance without one is passed over only for those unread inputs: no unfogged stand-in, D-0197).
bool SkyForward(RtMaterialRecord record,RtInstanceRow row){return (record.flags&RT_RECORD_FORWARD) && row.forward!=RT_NONE;}
// The witness (rt-sky-witness.flag, written on its frames only): what the last SkyRadiance met (1 a forward instance's candidate with
// records, 2 a forward record, 4 one with its forward block, 8 (I-0144 step 5) a forward-mask triangle whose geometry index is beyond the row's
// records, met before the others' bits; 0x80 not called).
// I-0144 tranche 2 step 4 (a diagnostic, off by default): GiRay's and RtRestirMissRadiance's misses and the probes' read it too (SkyWitnessColour: G when 0, B otherwise, bit 8 alone included).
static uint sky_seen=0x80;
bool SkyRadiance(RayDesc ray,float start,float cone,out float3 radiance){
    radiance=0;const float3 eye=ray.Origin;const bool witness=(frame.mode&RT_REFLECT_SKY_WITNESS)!=0;if(witness)sky_seen=0;
    // `blended`: the nearest blended forward candidate the first traversal met (every candidate nearer than the final opaque layer is
    // met there, its TMax only shrinking): none nearer than the opaque layer, no second traversal (R6d's final review, L5).
    float blended=ray.TMax;
    RayQuery<RAY_FLAG_FORCE_NON_OPAQUE> opaque;opaque.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskForwardBits,ray);
    while(opaque.Proceed()){
        const RtInstanceRow row=RtRowOf(rows,opaque.CandidateInstanceIndex());
        if(opaque.CandidateGeometryIndex()>=row.count){if(witness)sky_seen|=8u;continue;}   // an instance without records (its contribution names another's); the witness: a triangle met, beyond the records (bit 8)
        const RtMaterialRecord record=table[opaque.CandidateInstanceContributionToHitGroupIndex()+opaque.CandidateGeometryIndex()];
        if(witness)sky_seen|=1u|((record.flags&RT_RECORD_FORWARD)?2u:0u)|(SkyForward(record,row)?4u:0u);
        // Before the alpha test (L-a: cheaper): the opaque (ONE, ZERO) layers only, the nearest kept by the query.
        if(!SkyForward(record,row))continue;
        if((record.forward&0xFF)!=RT_FACTOR_ONE){blended=min(blended,opaque.CandidateTriangleRayT());continue;}
        if(RtKeeps(record,row.scroll,opaque.CandidatePrimitiveIndex(),opaque.CandidateTriangleBarycentrics(),wrap))opaque.CommitNonOpaqueTriangleHit();}
    if(opaque.CommittedStatus()!=COMMITTED_TRIANGLE_HIT)return false;
    const float far=opaque.CommittedRayT();float alpha;
    {const RtInstanceRow row=RtRowOf(rows,opaque.CommittedInstanceIndex());
        const RtMaterialRecord record=table[opaque.CommittedInstanceContributionToHitGroupIndex()+opaque.CommittedGeometryIndex()];
        radiance=SkyLayer(record,row,opaque.CommittedGeometryIndex(),opaque.CommittedObjectToWorld3x4(),opaque.CommittedPrimitiveIndex(),
            opaque.CommittedTriangleBarycentrics(),(start+far)*cone,eye,alpha);}
    if(!(blended<far))return true;
    // The blended layers in front of the opaque one.
    float near_t[RT_SKY_LAYERS];float4 near_c[RT_SKY_LAYERS];uint near_b[RT_SKY_LAYERS];uint3 near_id[RT_SKY_LAYERS];uint layers=0;
    RayDesc front=ray;front.TMax=far;
    RayQuery<RAY_FLAG_FORCE_NON_OPAQUE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskForwardBits,front);
    while(query.Proceed()){
        const RtInstanceRow row=RtRowOf(rows,query.CandidateInstanceIndex());
        if(query.CandidateGeometryIndex()>=row.count)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        const float t=query.CandidateTriangleRayT();
        if(!SkyForward(record,row) || (record.forward&0xFF)==RT_FACTOR_ONE || !(t<far) || (layers==RT_SKY_LAYERS && !(t<near_t[RT_SKY_LAYERS-1])) ||
           !RtKeeps(record,row.scroll,query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics(),wrap))continue;
        // The step review's M1: a triangle the traversal reports again (DXR may, the geometries not built NO_DUPLICATE_ANYHIT) is one layer.
        const uint3 id=uint3(query.CandidateInstanceIndex(),query.CandidateGeometryIndex(),query.CandidatePrimitiveIndex());bool again=false;
        for(uint j=0;j<layers;++j)again=again || all(near_id[j]==id);
        if(again)continue;
        const float3 c=SkyLayer(record,row,query.CandidateGeometryIndex(),query.CandidateObjectToWorld3x4(),query.CandidatePrimitiveIndex(),
            query.CandidateTriangleBarycentrics(),(start+t)*cone,eye,alpha);
        // Inserted by distance, nearest first (the farthest dropped when full).
        uint k=min(layers,RT_SKY_LAYERS-1);
        for(;k>0 && near_t[k-1]>t;--k){near_t[k]=near_t[k-1];near_c[k]=near_c[k-1];near_b[k]=near_b[k-1];near_id[k]=near_id[k-1];}
        near_t[k]=t;near_c[k]=float4(c,alpha);near_b[k]=record.forward;near_id[k]=id;layers=min(layers+1,RT_SKY_LAYERS);}
    for(uint k=layers;k>0;--k){const uint l=k-1;
        radiance=SkyFactor(near_b[l]&0xF,near_c[l].a)*near_c[l].rgb+SkyFactor((near_b[l]>>4)&0xF,near_c[l].a)*radiance;}
    return true;}
// I-0144 tranche 2 step 4 (a diagnostic, off by default): the witness's unit class colour for a SkyRadiance call that returned `composed`, one class a
// channel so that mixtures read as shares: R the sky composed, G no forward-mask triangle met (sky_seen is 0: SkyRadiance resets it itself on a witness
// frame), B a triangle met but no usable opaque layer (beyond the row's records, no forward record, no forward block, or no opaque layer). The water keeps
// its five colours. The GI's sites multiply it by RT_SKY_WITNESS_GI; the probes take it unscaled (their per-group mean is the share).
#define RT_SKY_WITNESS_GI 0.5
float3 SkyWitnessColour(bool composed){return composed?float3(1,0,0):sky_seen==0?float3(0,1,0):float3(0,0,1);}
// One ray's radiance along `ray` (the view's mask, the alpha-tested candidates kept as the raster keeps them, passed through under rt-gi-skip-alpha); false on a miss or on a
// hit without its records or material (no stand-in surface): the caller brings nothing (I-0132 R11d). `cone` the ray cone's spread a metre along
// the path, `start` the distance the path already covered, `t` the hit's distance along the ray. R6d: a miss takes the forward
// slices' sky (SkyRadiance, `t` then RT_REFLECT_FAR: the far distance for RR's hit distance); none there, false.
// R7b: the first surface along `ray` (the view's mask, the alpha-tested candidates kept as the raster keeps them, passed through under rt-gi-skip-alpha): RT_MET_SURFACE with
// its material in `h`, its row and distance; RT_MET_NOTHING a miss (`t` RT_REFLECT_FAR); RT_MET_UNREAD a hit without its records or
// material (no stand-in surface, D-0197). TraceRadiance's and the cache's update's.
#define RT_MET_NOTHING 0u
#define RT_MET_SURFACE 1u
#define RT_MET_UNREAD 2u
// I-0149 (path_ser's hang, RESULT-08-T7): RT_SER_REORDER 0 builds a ray generation library without the reorder (rt_path_ser_noreorder:
// path_ser dispatched as SER's but no MaybeReorderThread), rt-ser-no-reorder.flag's test tool; 1 everywhere else.
// RT_SER_REORDER 2 (rt_path_ser_sites, rt-ser-sites-N.flag's test tool, path_ser's hang's bisection): the reorder taken only at the sites
// whose bit is set in path[0].w's bits 24 to 28 (RT_SER_SITE_*, path_ser's dispatch alone sets them): `ser_site` names the caller
// (PathArrive sets 1 or 2, PathFarProbe 4, every other TraceSurface keeps 8); bit 16 makes the hint constant (0, one bit).
#ifndef RT_SER_REORDER
#define RT_SER_REORDER 1
#endif
#define RT_SER_SITE_FIRST 1u
#define RT_SER_SITE_LATER 2u
#define RT_SER_SITE_PROBE 4u
#define RT_SER_SITE_OTHER 8u
#define RT_SER_SITE_FLAT_HINT 16u
#ifndef RT_PATH_PROBE
#define RT_PATH_PROBE 0
#endif
#if RT_SER_REORDER==2 || RT_PATH_PROBE   // the probe library (RT_PATH_PROBE 1) names the sites too, for its words
static uint ser_site=RT_SER_SITE_OTHER;
#define RT_SER_SITE_SET(site) ser_site=(site);
#else
#define RT_SER_SITE_SET(site)   // the other builds' code unchanged (their DXIL byte for byte)
#endif
// I-0149 path_ser's hang, the probe (rt-path-probe.flag, a bounded run's test tool, refused beside rt-ser-sites-N.flag and rt-ser-no-reorder.flag; Thomas 2026-12-07: « une sonde et un journal
// pour repérer le moment où ça plante »): in the probe library alone (rt_path_ser_probe: the default library, RT_SER_REORDER 1, with RT_PATH_PROBE 1; the
// sites library, which never hung in block B, carries none), one pixel in each 16 x 16 block (x and y = 8 mod 16) writes its progress to a buffer
// in the CPU's memory (rt_scene.cpp's RtPathProbe: path[1].w its UAV slot in bits 0 to 19 and the dispatch's serial mod 4096 in bits 20 to 31; 0 off),
// one word a pixel, serial << 16 | stage << 8 | site (the ser_site of the TraceSurface the stage belongs to), each stage overwriting the last: so that,
// once the device is lost, the module reads where the hung dispatch's sampled threads stopped. Plain stores, no atomics (the stages a thread passes are
// in order); the other builds compile none of it.
#define RT_PROBE_ENTER 1u      // PathStore entered
#define RT_PROBE_TRACE 2u      // TraceSurface entered (before its traversal)
#define RT_PROBE_TRAVERSED 3u  // its traversal done (before the reorder)
#define RT_PROBE_REORDERED 4u  // past the reorder (taken or not)
#define RT_PROBE_MATERIAL 5u   // its material read (its last return)
#define RT_PROBE_PATHS 6u      // PathStore: the pixel's paths done (PathPixel returned)
#define RT_PROBE_DONE 7u       // PathStore: its targets written
#define RT_PROBE_RETURNED 8u   // TraceSurface returned without a material (a miss or an unread hit: the step review's L2)
#define RT_PROBE_HEADER 16u    // words before the pixels' (rt_scene.h's kRtPathProbeHeader)
#define RT_PROBE_PIXELS 16384u // the pixels' words (kRtPathProbePixels: 120 x 68 at 1920 x 1080 fits)
#if RT_PATH_PROBE && RT_RAYGEN
void RtProbe(uint stage){
    const uint w=frame.path[1].w;if(w==0)return;
    const uint2 p=DispatchRaysIndex().xy;if((p.x&15u)!=8u || (p.y&15u)!=8u)return;
    const uint index=(p.y>>4)*((frame.width+15u)>>4)+(p.x>>4);if(index>=RT_PROBE_PIXELS)return;
    globallycoherent RWByteAddressBuffer probe=ResourceDescriptorHeap[w&0xFFFFFu];
    probe.Store(4*(RT_PROBE_HEADER+index),((w>>20)<<16)|(stage<<8)|ser_site);}
#define RT_PROBE(stage) RtProbe(stage);
#else
#define RT_PROBE(stage)
#endif
static uint met_flags;   // I-0144 5e's hit witness: the flags of the record TraceSurface's last hit read (0 on a miss or an unread hit)
static uint met_instance;   // I-0149 T6b (rt_path.hlsli's PathArrive): the instance of TraceSurface's last hit (RT_NONE on a miss)
// I-0149 T6 (PathFarSide's probe): `only` an instance index, the candidates of other instances passed through (RT_NONE: every one).
// The bottom levels are built opaque, so under `only` every triangle is made a candidate (RAY_FLAG_FORCE_NON_OPAQUE, as
// FogGroundDistance: the third step review's H1, an opaque instance was otherwise committed by the hardware unseen); the instance's
// triangles beyond its records committed (opaque, as before the flag), its records by the rules below (RtAnswers and RtKeeps).
uint TraceSurface(RayDesc ray,float start,float cone,out RtSurface h,out RtInstanceRow row,out float t,uint only=RT_NONE){
    h=(RtSurface)0;row=(RtInstanceRow)0;t=0;met_flags=0;met_instance=RT_NONE;RT_PROBE(RT_PROBE_TRACE)
    RayQuery<RAY_FLAG_NONE> query;query.TraceRayInline(scene,only!=RT_NONE?RAY_FLAG_FORCE_NON_OPAQUE:RAY_FLAG_NONE,RtMaskViewBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        if(only!=RT_NONE){if(query.CandidateInstanceIndex()!=only)continue;
            if(query.CandidateGeometryIndex()>=RtRowOf(rows,only).count){query.CommitNonOpaqueTriangleHit();continue;}}
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if((frame.mode&RT_REFLECT_GI_SKIP_ALPHA) && (record.flags&RT_RECORD_ALPHA))continue;   // the test tool: an alpha-tested slice passed through
        if(RtAnswers(record,RtMaskViewBits) && RtKeeps(record,RtRowOf(rows,query.CandidateInstanceIndex()).scroll,query.CandidatePrimitiveIndex(),
            query.CandidateTriangleBarycentrics(),wrap))query.CommitNonOpaqueTriangleHit();}
    // I-0132 R11b (R11-PLAN §13): the committed hit read into registers, so that in the ray generation builds (RT_RAYGEN 1) the thread
    // can be reordered by its hit's record (shader execution reordering, shader model 6.9) before the material and the light, the work
    // the hits diverge on; the query itself is not kept across the reorder. A miss takes its own key (the sky's work after it).
    const bool met=query.CommittedStatus()==COMMITTED_TRIANGLE_HIT;RT_PROBE(RT_PROBE_TRAVERSED)
    uint instance=0,geometry=0,slot=0,primitive=0;float2 bary=0;float3x4 world=(float3x4)0;
    if(met){instance=query.CommittedInstanceIndex();geometry=query.CommittedGeometryIndex();slot=query.CommittedInstanceContributionToHitGroupIndex()+geometry;
        primitive=query.CommittedPrimitiveIndex();bary=query.CommittedTriangleBarycentrics();world=query.CommittedObjectToWorld3x4();t=query.CommittedRayT();}
#if RT_RAYGEN && RT_SER_REORDER==2
    {const uint sites=(frame.path[0].w>>24)&0x1Fu;
        if(sites&ser_site){if(sites&RT_SER_SITE_FLAT_HINT)dx::MaybeReorderThread(0u,1);else dx::MaybeReorderThread(met?(slot&0x7FFFu):0x8000u,16);}}
    RT_PROBE(RT_PROBE_REORDERED)
#elif RT_RAYGEN && RT_SER_REORDER
    dx::MaybeReorderThread(met?(slot&0x7FFFu):0x8000u,16);
    RT_PROBE(RT_PROBE_REORDERED)
#endif
    if(!met){t=RT_REFLECT_FAR;RT_PROBE(RT_PROBE_RETURNED)return RT_MET_NOTHING;}
    met_instance=instance;
    row=RtRowOf(rows,instance);
    if(geometry>=row.count){t=0;RT_PROBE(RT_PROBE_RETURNED)return RT_MET_UNREAD;}
    const RtMaterialRecord record=table[slot];
    h=RtMaterialAt(table,record,row,rows,geometry,world,primitive,bary,ray.Direction,(start+t)*cone,frame.anisotropy,frame.texture_bias,wrap,frame.time);
    if(h.material)met_flags=record.flags;RT_PROBE(RT_PROBE_MATERIAL)
    return h.material?RT_MET_SURFACE:RT_MET_UNREAD;}
// I-0149 T6 (PathFarSide, the second step review's L-c): the instance of the first surface TraceSurface would meet along `ray`, its
// candidates kept by the same rules, without the material read or the reorder; RT_NONE where it meets nothing. Its candidate filter
// copies TraceSurface's: a change to one changes both (the merged tree's final review L7).
uint RtFirstInstance(RayDesc ray){
    RayQuery<RAY_FLAG_NONE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskViewBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if((frame.mode&RT_REFLECT_GI_SKIP_ALPHA) && (record.flags&RT_RECORD_ALPHA))continue;
        if(RtAnswers(record,RtMaskViewBits) && RtKeeps(record,RtRowOf(rows,query.CandidateInstanceIndex()).scroll,query.CandidatePrimitiveIndex(),
            query.CandidateTriangleBarycentrics(),wrap))query.CommitNonOpaqueTriangleHit();}
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT?query.CommittedInstanceIndex():RT_NONE;}
// I-0132 R11d (D-0262): a ray that meets neither a surface nor the forward sky brings nothing (R7a's Unmet: the region cubes or the
// set's hemisphere rows, DS3's baked stand-ins, removed; R11e: the water's cubes on a frame without a top level too).
// One cosine-distributed direction about `n` (a unit normal) from the uniform pair `u`.
float3 Cosine(float3 n,float2 u){float3 t,b;RtBasis(n,t,b);const float s=sqrt(u.x),phi=6.2831853*u.y;
    return normalize(t*(s*cos(phi))+b*(s*sin(phi))+n*sqrt(max(0,1-u.x)));}
// I-0128 R8b (R8-PLAN §3): the PT level's paths past their first hit. The traced vertices of a path: frame.bounces (1 to 4,
// rt-bounces.txt) at the PT level, 8 without the cache for the bias check's reference (rt-pt-no-cache.flag), 1 off the PT level (the
// cache at the first hit, R7's paths). 4 is rt_scene.h's kRtPathVerticesMost (the C++ side clamps to it too).
// I-0128 R8d (R8's final review L8: compiled in, PathFrom cost the RT level 0.7 ms at Firelink 1920x1080, unused): only the programmes
// built with RT_PATHS 1 have it: trace_hit's and gi's `_path` builds, chosen by RtReflections when a frame's paths go past their first
// hit (rt_scene.h's RtPathsOf, this function's condition), and gi_temporal always (ReSTIR's frames are the PT level's; at one vertex
// PathFrom is compiled there unused: the step review's L2, not split); the others' paths stop at their first hit.
#ifndef RT_PATHS
#define RT_PATHS 0
#endif
uint PathVertices(){
    if(!RT_PATHS || !(frame.mode&RT_REFLECT_PT))return 1u;
    return (frame.mode&RT_REFLECT_PATH_NO_CACHE)?8u:clamp(frame.bounces,1u,4u);}
float RtLuma(float3 x){return dot(x,float3(0.2126,0.7152,0.0722));}
// A hit's emission as the rays take it (I-0132 R11d's test tools scale it; DS3's own by default).
float3 HitEmission(RtSurface h){return h.emissive*((frame.mode&RT_REFLECT_EMISSIVE_X16)?16.0:(frame.mode&RT_REFLECT_EMISSIVE_X4)?4.0:1.0);}
// The indirect light a path brings to its vertex `h` (met along the unit `dir`; its row `row`; `start` the distance the path covered
// to it, `cone` the path's spread a metre), from the vertices
// after it: at each vertex one direction drawn from its two lobes in proportion to their weights' luminances, the diffuse (cosine
// about the shading normal, weight albedo × (1 − F0): Lambert's cosine and π cancelled by the cosine draw, the cache update's
// throughput) or the glossy (one GGX sample of the visible normals, α = r², weight DS3's specular ambient term E = F0 + (1 − F0)
// (1 − sat(N·V))⁵ g², the primary surface's in Trace), the chosen weight over its probability (unbiased between the two); the next
// vertex lit as HitLight lights a hit (the sun with its ray, one local light with its ray, its emission), not fogged (R7a: DS3's fog
// is the eye's). The path's last vertex takes its ambient from the cache (HitAmbient: its cell's answer, I-0132 R11d) and no
// specular ambient; a vertex whose diffuse draw goes under its triangle's horizon ends the path there the same way (the cache
// update's rule), a glossy sample under the surface ends it with nothing; a miss brings the forward sky, else nothing (R11d); a hit without its records or material
// ends it with nothing (D-0197). Without the cache (the reference) the last vertex's ambient is 0: the energy left out is the product of
// its eight vertices' albedos. Each vertex's random numbers its own (`salt` the calling pass's: the GI's and the reflections' apart).
#define RT_PATH_SALT 0x8000u
#if RT_PATHS
float3 PathFrom(RtSurface h,RtInstanceRow row,float3 dir,uint2 p,uint salt,float segment,float start,float cone){
    const uint last=PathVertices();const bool cache=!(frame.mode&RT_REFLECT_PATH_NO_CACHE);
    float3 sum=0,through=1;
    [loop]for(uint k=1;k<last;++k){
        const float3 v=-dir;const float nv=saturate(dot(h.normal,v));
        const float3 wd=saturate(h.albedo)*(1-h.f0),ws=h.f0+(1-h.f0)*pow(1-nv,5)*h.gloss*h.gloss;
        const float ld=RtLuma(wd),ls=RtLuma(ws);
        if(!(ld+ls>0))return sum;   // a black vertex sends nothing further
        const uint vs=RT_PATH_SALT+(salt<<8)+(k<<16);   // HitLight's own draws at vs + 2 and vs + 0x100 + its lights (below 0xFF00 lights: the final review's L3)
        const bool diffuse=RtRandom2(p,frame.seed,vs+0x10).x*(ld+ls)<ld;
        const float2 u=RtRandom2(p,frame.seed,vs+0x11);
        float3 next;
        if(diffuse)next=Cosine(h.normal,u);
        else{const float a=h.roughness*h.roughness;const float3 m=GgxNormal(h.normal,v,a,u);next=2*dot(v,m)*m-v;}
        // The final review's L1: only the diffuse draw's horizon end takes the cache term (the cache update's rule); a glossy sample
        // under the surface brings nothing (its lobe's share lost there, as a microfacet sample's), so no diffuse ambient counted on it.
        if(!(dot(next,h.geometric)>0) || !(dot(next,h.normal)>0)){if(cache && diffuse)sum+=through*h.albedo*((ld+ls)/ld)*HitAmbient(h,segment);return sum;}   // over the diffuse draw's probability (its step review L1)
        through*=diffuse?wd*((ld+ls)/ld):ws*((ld+ls)/ls);
        // I-0132 R11a: Russian roulette, the path going on with the probability q of its throughput's largest channel (1 from 1 up),
        // its throughput divided by q, else ending with nothing: the same mean (unbiased), the trace and the vertex's light saved on
        // the dark paths. Its draw at vs + 0x12 (the lobe's at + 0x10 and + 0x11, HitLight's at + 2 and from + 0x100). Never on the
        // reference's paths (`cache` false; the step review's L2), whatever the mode says.
        if(cache && (frame.mode&RT_REFLECT_ROULETTE)){const float q=min(max(through.r,max(through.g,through.b)),1);
            if(!(RtRandom2(p,frame.seed,vs+0x12).x<q))return sum;
            through/=q;}
        RayDesc ray;ray.Origin=h.position+h.geometric*(frame.offset.x+frame.offset.y*length(h.position-frame.position.xyz));ray.Direction=next;
        ray.TMin=frame.offset.z;ray.TMax=1.0e5;
        RtSurface n;RtInstanceRow nrow;float t;
        const uint met=TraceSurface(ray,start,cone,n,nrow,t);
        if(met==RT_MET_NOTHING){float3 sky=0;if(!(frame.mode&RT_REFLECT_GI_NO_SKY))SkyRadiance(ray,start,cone,sky);
            if(diffuse)sky*=frame.sky_diffuse.x;   // I-0144 tranche 2 (a test tool, off by default): the sky's radiance on a diffuse leg only (rt-sky-diffuse-x2/x4/x8.flag)
            return sum+through*sky;}
        if(met!=RT_MET_SURFACE)return sum;
        start+=t;segment=t;
        float3 direct,glossy;HitLight(n,nrow,next,p,vs,direct,glossy);
        sum+=through*(n.albedo*direct+glossy+HitEmission(n));
        h=n;row=nrow;dir=next;}
    if(cache)sum+=through*h.albedo*HitAmbient(h,segment);
    return sum;}
#endif
// The radiance a ray brings back from its hit `h` (the ray's unit direction `dir`), the hit's instance row `row`: its direct light
// (HitLight), its ambient (HitAmbient) and R7b its emission (GB5's: g_EmissiveTexture × FC_EmissiveColor). I-0128 R8b: with `path`
// (the reflections' and the GI's rays, ReSTIR's initial sample; not the water's target, R8-PLAN §3) and more than one vertex, the hit's
// indirect light from its path (PathFrom, `start` the distance covered to the hit) in place of its cache term.
// I-0126 R7d's diagnostic rt-gi-no-glossy.flag: the GI's hits (salt RT_GI_SALT: `gi`, nrd_signal, ReSTIR's initial sample) without their
// specular toward the receiver (the specular a reused hit carries from the receiver that traced it: the miss fix's review M1).
float3 HitRadiance(RtSurface h,RtInstanceRow row,float3 dir,uint2 p,uint salt,float segment,bool path=false,float start=0,float cone=0){
    float3 direct,glossy;HitLight(h,row,dir,p,salt,direct,glossy);
    if((frame.mode&RT_REFLECT_GI_NO_GLOSSY) && (salt&0xFFFFFu)==RT_GI_SALT)glossy=0;   // R12g: every GI path's
#if RT_PATHS
    if(path && PathVertices()>1u)return h.albedo*direct+glossy+HitEmission(h)+PathFrom(h,row,dir,p,salt,segment,start,cone);
#endif
    return h.albedo*(HitAmbient(h,segment)+direct)+glossy+HitEmission(h);   // R7's form, unchanged (the step review's L1)
}
#if RT_WATER_MEDIUM
// I-0149 T7d (DESIGN-T7 §0, §7; rt-path-medium-water.flag with rt-path-medium): the water's mirror programme's variant (rt_reflect_water_medium, its own build; the default
// rt_reflect_water keeps its lines). FogLeg and FogLegOn are defined with T7a's block below (compiled here too); `medium` the water's call alone (water(), path false).
bool FogLegOn();
float3 FogLeg(float3 arrived,float3 origin,float3 hit,float4 fog[6],float3 col0,uint2 p,uint salt);
#define RT_WATER_MEDIUM_SALT 0x00800000u   // the water leg's taps (salt + this): above the hit's lights' draws (salt + 0x100 + the light's index; the step review's L6)
bool TraceRadiance(RayDesc ray,uint2 p,float start,float cone,out float3 radiance,out float t,uint salt=RT_REFLECT_SALT,bool fogged=true,bool path=false,bool medium=false){
#else
bool TraceRadiance(RayDesc ray,uint2 p,float start,float cone,out float3 radiance,out float t,uint salt=RT_REFLECT_SALT,bool fogged=true,bool path=false){
#endif
    radiance=0;RtSurface h;RtInstanceRow row;
    const uint met=TraceSurface(ray,start,cone,h,row,t);
    if(met==RT_MET_NOTHING)return (frame.mode&RT_REFLECT_GI_NO_SKY) || SkyRadiance(ray,start,cone,radiance);   // R7b's diagnostic: nothing
    if(met!=RT_MET_SURFACE)return false;
    // R6d: the hit fogged along the reflected leg (GXLightComposite_ppo.asm's fog, read 2026-11-06: the same distance and height fog as
    // GXFlver_Col_Fwd's, RtForwardFog, from the set's FC_FogParamArray entry, the index the hit's cbLight set takes), its origin the eye.
    // I-0126 R7a: `fogged` false would leave a hit unfogged, as the GI's diffuse ray does (its own hit and miss are in GiRay, which does not
    // call this; today TraceRadiance serves the specular lobe's ray and the water's mirror ray alone, both fogged): DS3's fog is the eye's
    // (the composite fogs the pixel once), and its colour added to every bounce leg veiled the GI's surfaces (RESULT « R7a »).
    radiance=HitRadiance(h,row,ray.Direction,p,salt,t,path,start+t,cone);if(!fogged)return true;
    const uint set=row.lit.w<frame.sets?row.lit.w:0;float4 fog[6];[unroll]for(uint k=0;k<6;++k)fog[k]=asfloat(fogs.Load4(96*set+16*k));
#if RT_WATER_MEDIUM
    // T7d: the water's reflected leg (its point to the hit) through the medium as the integrator's first reflected legs (FogLeg at T7a's K, the hit's fog set and Col0), where
    // the frame's constants carry the medium's rows (EncodeRtWater's RtPathMediumWaterRows); else DS3's forward fog below, as the default programme.
    [branch]if(medium && FogLegOn()){radiance=FogLeg(radiance,ray.Origin,h.position,fog,SetRow(set,4).rgb,p,salt+RT_WATER_MEDIUM_SALT);return true;}
#endif
    radiance=RtForwardFog(radiance,h.position,ray.Origin,frame.position.y,fog,FogDensityOf());return true;}   // the density's factor
// The pixel's surface as the light passes find it (the jitter undone, the raster depth's distance): the unit direction from the eye
// and the distance along it; false where the pixel has none (depth 1).
bool PixelSurface(uint2 p,out float3 eye,out float r){
    Texture2D<float> depth=ResourceDescriptorHeap[frame.depth];
    const float d=depth.Load(int3(p,0));eye=0;r=0;
    if(d>=1)return false;
    const float2 ndc=float2((p.x+0.5)*frame.jitter.z*2-1,1-(p.y+0.5)*frame.jitter.w*2)-frame.jitter.xy;
    const float3 c=float3(ndc.x/frame.forward.w,ndc.y/frame.position.w,1);const float scale=length(c);
    eye=(c.x*frame.right.xyz+c.y*frame.up.xyz+c.z*frame.forward.xyz)/scale;
    const float a=frame.up.w/(frame.up.w-frame.right.w);r=a*frame.right.w/(a-d)*scale;return true;}
// I-0144 tranche 1 round 2 (RT_REFLECT_SPEC_HORIZON): the surface's geometric normal from the depth at the pixel `p` (`surface` its
// point, `shading` its G-buffer normal): on each axis the neighbour nearer to the pixel's point (not across an edge), turned to the
// shading normal's side; the shading normal where none can be read. The twin of rt_lights.hlsl's RtPlaneNormal, on this pass's
// constants (PixelSurface).
float3 ReflectPlaneNormal(uint2 p,float3 surface,float3 shading){
    float3 edge[2];
    for(uint axis=0;axis<2;++axis){float best=1e30;edge[axis]=0;
        for(int side=-1;side<=1;side+=2){const int2 q=int2(p)+(axis==0?int2(side,0):int2(0,side));
            if(any(q<0) || q.x>=int(frame.width) || q.y>=int(frame.height))continue;
            float3 eye;float r;if(!PixelSurface(uint2(q),eye,r))continue;
            const float3 to=frame.position.xyz+eye*r-surface;
            if(dot(to,to)<best){best=dot(to,to);edge[axis]=to*side;}}}
    const float3 g=cross(edge[0],edge[1]);const float len=length(g);
    if(!(len>0))return shading;
    return dot(g,shading)<0?-g/len:g/len;
}
// The pixel's specular term as GXEnvMapRegion weights its cube sample (the programme's E and horizon term, R6-PLAN §1): the
// specular ambient is term × L, L the radiance the lobe's ray brings (I-0132 R11: NRD denoises L, spec_compose applies the term).
// The horizon factor's base saturated (the step review's L2: min(nv + 1, 1) below 0 by rounding would make pow NaN).
float3 SpecularTerm(float3 n,float3 v,float g,float3 f0){const float nv=dot(n,v);return (f0+(1-f0)*pow(1-saturate(nv),5)*g*g)*pow(saturate(nv+1),2);}
// The specular sample at the pixel `p`: false where the pixel has no surface (depth 1). Its unit direction from the eye and distance
// (`eye`, `r`), its normal (GB0), its linear roughness (GB1's gloss, RtRoughnessOf: the lobe's α = r², the RR and NRD guides'), its
// term (SpecularTerm), the radiance L its one lobe ray brings and, R6c, its specular hit distance (RR's and NRD's guide: the world
// distance from the surface to the reflection's hit; RT_REFLECT_FAR for a miss; 0 where nothing is traced: L 0 then).
bool SpecularSample(uint2 p,out float3 eye,out float r,out float3 n,out float roughness,out float3 term,out float3 radiance,out float distance){
    eye=0;r=0;n=float3(0,0,1);roughness=1;term=0;radiance=0;distance=0;
    if(!PixelSurface(p,eye,r))return false;
    const float3 surface=frame.position.xyz+eye*r;
    Texture2D<float4> gb0=ResourceDescriptorHeap[frame.gb0],gb1=ResourceDescriptorHeap[frame.gb1],gb3=ResourceDescriptorHeap[frame.gb3];
    n=normalize(gb0.Load(int3(p,0)).xyz*2-1);const float g=gb1.Load(int3(p,0)).x;const float3 f0=pow(gb3.Load(int3(p,0)).rgb,2);
    const float3 v=-eye;term=SpecularTerm(n,v,g,f0);
    const float3 mirror=2*dot(n,v)*n-v;
    roughness=RtRoughnessOf(g);
    // I-0132 R11d (D-0262): every surface traced at both levels, one sample of its lobe (the RT level's rough surfaces took the region
    // cubes along R, and the specular ambient stopped outside the regions: DS3's baked stand-ins, removed); its noise left to RR, or
    // to NRD on the frames RR does not denoise (I-0132 R11, D-0252).
    if(!(frame.mode&RT_REFLECT_TRACED) || !frame.materials)return true;   // a frame without a top level: nothing (I-0132 R11e: the cubes along R removed; the frame is not shown)
    const float3 m=GgxNormal(n,v,roughness*roughness,RtRandom2(p,frame.seed,RT_REFLECT_SALT+1));float3 dir=2*dot(v,m)*m-v;
    if(dot(dir,n)<=0)dir=mirror;
    // I-0144 tranche 1 round 2 (rt-spec-horizon.flag): a direction that does not leave the pixel's geometric surface (the bump map's
    // normal lets the lobe dip under it) brings nothing: the term x 0, the hit distance 0 as « nothing traced ». The plane only then.
    if((frame.mode&RT_REFLECT_SPEC_HORIZON) && !(dot(dir,ReflectPlaneNormal(p,surface,n))>0)){radiance=0;distance=0;return true;}
    // From the surface moved toward the eye by the shadow rays' offset (the depth's precision, the raster's LOD against the rays').
    RayDesc ray;ray.Origin=frame.position.xyz+eye*max(r-(frame.offset.x+frame.offset.y*r),0);ray.Direction=dir;ray.TMin=frame.offset.z;ray.TMax=1.0e5;
    // A miss without the forward sky, or a hit on an instance without its records (no stand-in surface): nothing. The cone: the pixel's
    // angle over the whole path (the mirror's; a sampled lobe's spread left to the denoiser).
    float t;
    if(!TraceRadiance(ray,p,r,2*frame.jitter.w/frame.position.w,radiance,t,RT_REFLECT_SALT,true,true)){radiance=0;distance=RT_REFLECT_FAR;return true;}
    // I-0149 T5 (the cards, D-0341): the effect cards in front of the leg's hit or miss, fogged by the pixel's set, weighed by its roughness
    // (the design review's M1); RR's distance stays the surface's (a named limit, L5).
    radiance=EffectsComposed(ray.Origin,dir,ray.TMin,min(t,RT_REFLECT_FAR),uint(int(gb3.Load(int3(p,0)).w*255)),EffectCardWeight(roughness),radiance);   // the pixel's set read as fog_apply and the PT level read it (the final review's low)
    distance=length(ray.Origin+dir*t-surface);
    return true;
}
// The specular ambient at the pixel `p` (term × L) and, R6c, its specular hit distance (SpecularSample's).
float4 Trace(uint2 p,out float distance){
    float3 eye,n,term,radiance;float r,roughness;
    if(!SpecularSample(p,eye,r,n,roughness,term,radiance,distance))return 0;
    return float4(radiance*term,1);
}
[RootSignature(ReflectRoot)]
float4 trace(Out i):SV_Target{float distance;return Trace(uint2(i.position.xy),distance);}
struct HitOut {float4 colour:SV_Target0;float distance:SV_Target1;};
[RootSignature(ReflectRoot)]
HitOut trace_hit(Out i){HitOut o;o.colour=Trace(uint2(i.position.xy),o.distance);return o;}
// R6c: the first water surface along `ray` (the water slices' records, RtMaskWater; none alpha-tested), its distance in `t`.
bool WaterAt(RayDesc ray,out float t){
    t=0;RayQuery<RAY_FLAG_NONE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskWaterBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        if(RtAnswers(table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()],RtMaskWaterBits))query.CommitNonOpaqueTriangleHit();}
    if(query.CommittedStatus()!=COMMITTED_TRIANGLE_HIT)return false;
    t=query.CommittedRayT();return true;}
// R6c (R6-PLAN §6): the water's g_ReflectionTexture, one ray a texel of the reflection target. The water samples t54 at (u, 1 − v) of
// its screen point (WaterBumpTriInteractionFloatObj_Fwd: SV_Position × the reciprocal extent, y flipped, x moved by its bump), so the
// texel (u, v) takes the main camera's ray through the screen point (u, 1 − v), without the jitter (the mirror view never jitters),
// up to the water's surface there (its slices in the rays: each piece seen, several pieces at different heights in one frame), else
// the collect's plane (WT-6's) when the eye is above it; from there the direction mirrored about the plane's normal (the water's up,
// as the mirror view's; the water's bump moves the lookup itself) is traced as R6b's rays and lit as their hits; on a traced frame a
// miss without the forward sky is black (I-0132 R11d, D-0262), and a frame without a top level gives black (R11e). Black where
// neither is ahead of the eye (nothing the water samples: the mirror view's clear).
[RootSignature(ReflectRoot)]
float4 water(Out i):SV_Target{
    const uint2 p=uint2(i.position.xy);
    const float2 uv=(float2(p)+0.5)/float2(frame.water_width,frame.water_height);
    const float2 ndc=uv*2-1;   // x as u; y the screen point 1 − v's NDC, 1 − 2 (1 − v) = 2 v − 1
    const float3 c=float3(ndc.x/frame.forward.w,ndc.y/frame.position.w,1);
    const float3 d=normalize(c.x*frame.right.xyz+c.y*frame.up.xyz+c.z*frame.forward.xyz);
    const float3 n=frame.plane.xyz;const float nd=dot(n,d);
    if(!(nd<-1e-5))return float4(0,0,0,1);   // the mirrored ray would go down: no water below the horizon's other side
    float t;bool found=false;
    if((frame.mode&RT_REFLECT_TRACED) && frame.materials){RayDesc eye;eye.Origin=frame.position.xyz;eye.Direction=d;eye.TMin=0;eye.TMax=1.0e5;found=WaterAt(eye,t);}
    if(!found){const float above=dot(n,frame.position.xyz)+frame.plane.w;if(!(above>0))return float4(0,0,0,1);t=-above/nd;}
    if((frame.mode&RT_REFLECT_SKY_WITNESS) && !found)return float4(1,1,1,1);   // the witness: the eye's ray met no water slice (the plane's point) white
    const float3 at=frame.position.xyz+d*t;const float3 dir=d-2*nd*n;
    if(!(frame.mode&RT_REFLECT_TRACED) || !frame.materials)return float4(0,0,0,1);   // no top level: nothing (I-0132 R11e: the cubes removed)
    RayDesc ray;ray.Origin=at+n*(frame.offset.x+frame.offset.y*t);ray.Direction=dir;ray.TMin=frame.offset.z;ray.TMax=1.0e5;
    // The cone: a texel's angle (two over the target's rows and the lens's vertical scale) over the whole path.
    float3 radiance;float hit;
    if(frame.mode&RT_REFLECT_SKY_WITNESS)sky_seen=0x80;
#if RT_WATER_MEDIUM
    if(!TraceRadiance(ray,p,t,2/(float(frame.water_height)*frame.position.w),radiance,hit,RT_REFLECT_SALT,true,false,true)){   // T7d: the leg through the medium (above)
#else
    if(!TraceRadiance(ray,p,t,2/(float(frame.water_height)*frame.position.w),radiance,hit)){
#endif
        // The witness: no forward candidate cyan (a ray whose only candidates were beyond the row's records now shows yellow where it showed cyan: bit 8), forward instances without a forward record yellow, forward records of instances
        // without their forward block (mulCol or fog not read) orange, with it but no opaque layer blue; a surface hit without its records
        // or material (SkyRadiance not called) green. Above: the plane's point (no water slice met) white; below: the forward sky magenta,
        // a surface hit red near to white at 100 m.
        if(frame.mode&RT_REFLECT_SKY_WITNESS)
            return float4(sky_seen==0x80?float3(0,1,0):sky_seen==0?float3(0,1,1):!(sky_seen&2)?float3(1,1,0):!(sky_seen&4)?float3(1,0.5,0):float3(0,0,1),1);
        return float4(0,0,0,1);}   // I-0132 R11d (D-0262): no region cubes as a stand-in
    if((frame.mode&RT_REFLECT_SKY_WITNESS) && hit>=RT_REFLECT_FAR)return float4(1,0,1,1);   // the forward sky composed: magenta
    if(frame.mode&RT_REFLECT_SKY_WITNESS)return float4(1,saturate(hit/100),saturate(hit/100),1);   // a surface hit: red near, white at 100 m
    return float4(EffectsComposed(ray.Origin,dir,ray.TMin,min(hit,RT_REFLECT_FAR),0,1,radiance),1);   // I-0149 T5: the effect cards in front (a mirror: weight 1; set 0)
}
// I-0126 R7a (R7-PLAN §1): the deferred surfaces' diffuse ambient traced, in place of pass 0's GB4 × t32.x t32.y (the lightmaps, the
// instance's SH, the decals' SH) and of the SSAO on it. One cosine-distributed ray a pixel about the G-buffer's shading normal (GB0),
// from the surface moved toward the eye by the shadow rays' offset, on the frames Ray Reconstruction denoises; its hit lit as R6b's
// hits are (HitRadiance: the hit's ambient (HitAmbient, the cache's answer alone; R7a's baked RtAmbientOf removed by I-0132 R11d), the
// set's directional lights with the traced sun, the local lights; not fogged along the bounce: the composite fogs the pixel for the eye);
// a miss the forward sky (SkyRadiance, in GiRay's own miss branch, x frame.sky_diffuse), else nothing (I-0132 R11d, D-0262: R7a's region cubes and the pixel's light
// set's hemisphere rows, AmbientSH, removed); a hit without its records or material brings nothing (no stand-in surface, D-0197). The
// result, GB2 × (1 − F0) × L (the cosine pdf cancels Lambert's cosine over π), is added into the CmbAlbedo target (R16G16B16A16),
// before the SSS and the composite; a pixel without a surface (depth 1) adds nothing. GB2 through its sRGB view (linear). Its misses'
// Cosine is above TraceRadiance (I-0128 R8b's paths use it).
// I-0128 R8d (R7d's final review L7: written once; one change for `gi`: a hit without its records or material at 1e4 m or more brings
// nothing, no longer Unmet's cubes, as ReSTIR's initial sample and D-0197 already had it): the GI's ray at `p` from `origin` (the receiver moved toward the eye by the shadow
// rays' offset), one cosine direction about `n`: what it met (RT_MET_*), its radiance L toward the receiver (the hit's, HitRadiance
// unfogged with its path; a miss the forward sky, else nothing (I-0132 R11d: no stand-in); a hit without its
// records or material nothing: no stand-in, D-0197), its distance `t` (TraceSurface's), the hit's position and geometric normal.
// `start` the eye's distance to the receiver. GiSample's (`gi`, nrd_signal) and ReSTIR's initial sample (RtRestirInitial).
// I-0132 R12g: the GI's paths a pixel at the PT level (frame.gi_paths, 1 off it), the j-th path's salt RT_GI_SALT with j in bits 20 and up
// (PathFrom's vertex salts shift it by 8: j lands in bits 28 and up, apart from every other pass's; HitLight's draws from salt + 0x100
// stay under bit 20 below 0xFDF00 lights).
uint GiPaths(){return clamp(frame.gi_paths,1u,4u);}
uint GiSalt(uint j){return RT_GI_SALT|(j<<20);}
// The GI's rays' origin for a pixel at distance `r` along the unit `eye`: the receiver moved toward the eye by the shadow rays' offset
// (GiSample's and the one-ray pass's extra paths, the second step review's L4: one formula).
float3 GiOrigin(float3 eye,float r){return frame.position.xyz+eye*max(r-(frame.offset.x+frame.offset.y*r),0);}
uint GiRay(uint2 p,float3 origin,float start,float3 n,out float3 dir,out float3 radiance,out float t,out float3 hit,out float3 geometric,uint salt){   // R12g: `salt` the path's (GiSalt)
    dir=Cosine(n,RtRandom2(p,frame.seed,salt));radiance=0;hit=0;geometric=0;
    RayDesc ray;ray.Origin=origin;ray.Direction=dir;ray.TMin=frame.offset.z;ray.TMax=1.0e5;
    const float cone=2*frame.jitter.w/frame.position.w;
    RtSurface h;RtInstanceRow row;
    const uint met=TraceSurface(ray,start,cone,h,row,t);
    // I-0144 tranche 2 step 4 (a diagnostic, off by default): on a witness frame (rt-sky-witness.flag) a hit brings no ambient and a miss its
    // SkyRadiance class colour x RT_SKY_WITNESS_GI (one class a channel, not x sky_diffuse, whatever RT_REFLECT_GI_NO_SKY says). The picture is qualitative:
    // the term is still multiplied by the surface's albedo and added to the direct light, the specular and the fog; at the PT level ReSTIR's resampling
    // by luminance makes the three channels unequal in noise (a witness for the RT level). The cache still takes the real sky; the probes' numbers are the journal's; on such a frame the probes' results are the unit class colours (twice the GI's 0.5) or black where their rays hit, and they are still delivered: the forward rows (characters, props) and the effects take those colours as their ambient.
    if(met==RT_MET_SURFACE){radiance=(frame.mode&RT_REFLECT_SKY_WITNESS)?float3(0,0,0):HitRadiance(h,row,dir,p,salt,t,true,start+t,cone);hit=h.position;geometric=h.geometric;}
    else if(met==RT_MET_NOTHING && (frame.mode&RT_REFLECT_SKY_WITNESS)){const bool composed=SkyRadiance(ray,start,cone,radiance);radiance=RT_SKY_WITNESS_GI*SkyWitnessColour(composed);}
    else if(met==RT_MET_NOTHING && !(frame.mode&RT_REFLECT_GI_NO_SKY)){SkyRadiance(ray,start,cone,radiance);   // R7b's diagnostic: nothing; R11d: no stand-in
        radiance*=frame.sky_diffuse.x;}   // I-0144 tranche 2 (a test tool, off by default): the GI's diffuse ray's sky x rt-sky-diffuse (RtRestirMissRadiance's copy: change both)
    return met;}
// The GI's ray at `p`: its radiance L and its distance (RT_REFLECT_FAR for a miss); false where the pixel has no surface (depth 1) or
// nothing is traced.
bool GiSample(uint2 p,out float3 eye,out float r,out float3 n,out float3 radiance,out float distance){   // the first path's (RT_GI_SALT)
    radiance=0;distance=RT_REFLECT_FAR;n=float3(0,0,1);eye=0;r=0;
    if(!(frame.mode&RT_REFLECT_TRACED) || !frame.materials || !PixelSurface(p,eye,r))return false;
    Texture2D<float4> gb0=ResourceDescriptorHeap[frame.gb0];
    n=normalize(gb0.Load(int3(p,0)).xyz*2-1);   // GB0 as the light passes read it (step review L1: no flip)
    float3 dir,hit,geometric;float t;
    const uint met=GiRay(p,GiOrigin(eye,r),r,n,dir,radiance,t,hit,geometric,RT_GI_SALT);
    distance=met==RT_MET_NOTHING || !(t>0)?RT_REFLECT_FAR:min(t,RT_REFLECT_FAR);   // a hit without its records or material: its distance, its radiance 0
    return true;
}
// I-0126 R7d (R7-PLAN §8), the bias check (rt-gi-mean.flag): the pixel's estimate of L (the demodulated radiance its GI adds, 0 where
// it adds none) added into the R32G32B32A32 accumulation `mean` (its frames in a), written instead on the check's first frame. One
// invocation a pixel a draw (the full-screen triangle), so no two writes meet.
void GiMean(uint2 p,float3 l){
    if(!(frame.mode&RT_REFLECT_GI_MEAN))return;
    RWTexture2D<float4> mean=ResourceDescriptorHeap[frame.mean];
    const float4 sample=float4(all(isfinite(l))?l:0,1);
    mean[p]=(frame.mode&RT_REFLECT_GI_MEAN_RESTART)!=0?sample:mean[p]+sample;}
// T7a's witness (its third step review M1): a frame whose light the sums do not take (PathStore, the medium refused) still keeps its restart,
// so that the next frame adds onto this view's sums, never the last view's: the sums emptied, no frame counted.
void GiMeanSkip(uint2 p){
    if(!(frame.mode&RT_REFLECT_GI_MEAN) || !(frame.mode&RT_REFLECT_GI_MEAN_RESTART))return;
    RWTexture2D<float4> mean=ResourceDescriptorHeap[frame.mean];
    mean[p]=0;}
[RootSignature(ReflectRoot)]
float4 gi(Out i):SV_Target{
    const uint2 p=uint2(i.position.xy);
    Texture2D<float4> gb2=ResourceDescriptorHeap[frame.gb2],gb3=ResourceDescriptorHeap[frame.gb3];
    const float3 albedo=gb2.Load(int3(p,0)).rgb;
    // No diffuse GI traced where GB2's albedo is 0 (its term is 0).
    float3 eye,n,radiance=0;float r,distance;
    const bool lit=any(albedo>0) && GiSample(p,eye,r,n,radiance,distance);
    // I-0132 R12g: at the PT level without ReSTIR (rt-gi-no-restir, a refused ReSTIR) the GI's paths a pixel averaged (each its own salt).
    // The optimisation pass (the step review's L4): the extra paths leave from the first's receiver, its surface read once.
    if(lit){const uint paths=GiPaths();const float3 origin=GiOrigin(eye,r);
        [loop]for(uint j=1;j<paths;++j){float3 dir,more,hit,geometric;float t;GiRay(p,origin,r,n,dir,more,t,hit,geometric,GiSalt(j));radiance+=more;}
        radiance/=float(paths);}
    GiMean(p,lit?radiance:0);
    if(!lit)return 0;
    const float3 f0=pow(gb3.Load(int3(p,0)).rgb,2);
    return float4(albedo*(1-f0)*radiance,0);
}
// I-0126 R7c (R7-PLAN §7), I-0132 R11 (D-0252, Thomas 2026-11-09 09:24: the specular through NRD too): on a GI frame RR does not
// denoise, NRD's inputs (REBLUR_DIFFUSE_SPECULAR; RtDenoiser's kRtDenoiseInputFormats) in place of gi's sum and trace's specular
// ambient, one draw over every pixel before GXLightDeferredAO: the GI ray's radiance L, demodulated (GB2 × (1 − F0) is applied after
// the denoiser, gi_compose), and the specular lobe ray's radiance L (its term applied after the denoiser, spec_compose), each with its
// hit distance normalized by REBLUR's parameters (the diffuse's at roughness 1, the specular's at the pixel's); the normal (GB0) and
// the linear roughness (GB1's gloss, RtRoughnessOf: the lobe's); the view Z (the distance along the camera's forward axis); the
// G-buffer surface's motion in pixels (previous minus current) by the velocity resolve's formula: a pixel a Velo row wrote (alpha 1,
// the rows drawn before the lighting) its rows' NDC delta, any other the camera motion of its depth through the current-to-previous
// rows. Every pixel with a surface is traced, an unlit body and a pixel outside the specular's stencil too (its neighbours' spatial
// filter reads it; the composes add nothing there); a pixel without one writes the sky's view Z (out of NRD's range).
#include "NRD.hlsli"
struct NrdSignal {float4 diffuse:SV_Target0;float4 normal_roughness:SV_Target1;float view_z:SV_Target2;float2 motion:SV_Target3;float4 specular:SV_Target4;};
[RootSignature(ReflectRoot)]
NrdSignal nrd_signal(Out i){
    const uint2 p=uint2(i.position.xy);
    NrdSignal o;o.diffuse=0;o.specular=0;o.normal_roughness=NRD_FrontEnd_PackNormalAndRoughness(float3(0,0,1),1,0);o.view_z=RT_DENOISE_SKY_Z;o.motion=0;
    float3 eye,n,radiance;float r,distance;
    const bool traced=GiSample(p,eye,r,n,radiance,distance);
    if(!(frame.mode&RT_REFLECT_GI_MEAN_OUT))GiMean(p,traced?radiance:0);   // R7d's bias check: the estimate NRD is given (before its filter; I-0148: gi_compose's output instead under RT_REFLECT_GI_MEAN_OUT)
    float3 term,specular;float roughness,specular_distance;
    if(!SpecularSample(p,eye,r,n,roughness,term,specular,specular_distance))return o;   // no surface: the sky's guides; a surface not traced (no top level) keeps its guides
    const float view_z=r*dot(eye,frame.forward.xyz);
    o.view_z=view_z;
    o.normal_roughness=NRD_FrontEnd_PackNormalAndRoughness(n,roughness,0);
#if RT_NRD_FLAT_NEAR
    // I-0148 « Next » 2 (H2's free lever, the variant pipeline alone): the diffuse hit distance flat at normalized 0.05 (the retired
    // tool's bit 4, `6fc5fd746`): REBLUR's hit distance weight tells no sample apart and its spatial passes keep their smallest radius.
    o.diffuse=REBLUR_FrontEnd_PackRadianceAndNormHitDist(radiance,0.05,true);
#else
    o.diffuse=REBLUR_FrontEnd_PackRadianceAndNormHitDist(radiance,REBLUR_FrontEnd_GetNormHitDist(distance,view_z,frame.hit_distance.xyz,1),true);
#endif
    o.specular=REBLUR_FrontEnd_PackRadianceAndNormHitDist(specular,REBLUR_FrontEnd_GetNormHitDist(specular_distance,view_z,frame.hit_distance.xyz,roughness),true);
    Texture2D<float4> velocity=ResourceDescriptorHeap[frame.velocity];Texture2D<float> depth=ResourceDescriptorHeap[frame.depth];
    const float4 encoded=velocity.Load(int3(p,0));
    const float2 uv=(float2(p)+0.5)/float2(frame.width,frame.height);
    float2 previous;
    if(encoded.w>0.5)previous=uv-float2(0.5,-0.5)*((encoded.xy-0.5)*2.0/frame.velocity_scale.xy);
    else{const float d=depth.Load(int3(p,0));
        const float4 h=uv.x*frame.current_to_previous[0]+uv.y*frame.current_to_previous[1]+d*frame.current_to_previous[2]+frame.current_to_previous[3];previous=h.xy/h.w;}
    o.motion=(previous-uv)*float2(frame.width,frame.height);
    return o;
}
// R7c: the denoised radiance (NRD's OUT_DIFF_RADIANCE_HITDIST, `denoised`) modulated back, GB2 × (1 − F0) × L, added into the CmbAlbedo
// target where gi adds on RR's frames (the same blend); nothing where the pixel has no surface or no albedo.
[RootSignature(ReflectRoot)]
float4 gi_compose(Out i):SV_Target{
    const uint2 p=uint2(i.position.xy);
    Texture2D<float> depth=ResourceDescriptorHeap[frame.depth];
    // I-0148 H2 (RT_REFLECT_GI_MEAN_OUT): the bias check takes NRD's output where nrd_signal took its input (0 without a surface, as
    // there), every pixel with a surface whatever its albedo, so that the two accumulations cover the same pixels.
    const bool output=(frame.mode&RT_REFLECT_GI_MEAN_OUT)!=0;
    if(depth.Load(int3(p,0))>=1){if(output)GiMean(p,0);return 0;}
    Texture2D<float4> gb2=ResourceDescriptorHeap[frame.gb2],gb3=ResourceDescriptorHeap[frame.gb3],denoised=ResourceDescriptorHeap[frame.denoised];
    if(output){const float3 seen=REBLUR_BackEnd_UnpackRadianceAndNormHitDist(denoised.Load(int3(p,0))).rgb;GiMean(p,max(seen,0));}   // the test tool's read alone (clamped as the compose adds it: the final review's L4)
    const float3 albedo=gb2.Load(int3(p,0)).rgb;
    if(!any(albedo>0))return 0;
    const float3 f0=pow(gb3.Load(int3(p,0)).rgb,2);
    const float3 l=REBLUR_BackEnd_UnpackRadianceAndNormHitDist(denoised.Load(int3(p,0))).rgb;
    return float4(albedo*(1-f0)*max(l,0),0);
}
// I-0132 R11 (D-0252): the denoised specular radiance (NRD's OUT_SPEC_RADIANCE_HITDIST, `denoised` for this draw) times the pixel's
// SpecularTerm, written into SpecularAcc where trace writes on RR's frames (the same pipeline state: the stencil bit 0x08, R11G11B10);
// the same value as trace's term × L with L denoised. Nothing where the pixel has no surface.
[RootSignature(ReflectRoot)]
float4 spec_compose(Out i):SV_Target{
    const uint2 p=uint2(i.position.xy);
    float3 eye;float r;
    if(!PixelSurface(p,eye,r))return 0;
    Texture2D<float4> gb0=ResourceDescriptorHeap[frame.gb0],gb1=ResourceDescriptorHeap[frame.gb1],gb3=ResourceDescriptorHeap[frame.gb3],denoised=ResourceDescriptorHeap[frame.denoised];
    const float3 n=normalize(gb0.Load(int3(p,0)).xyz*2-1);
    const float3 term=SpecularTerm(n,-eye,gb1.Load(int3(p,0)).x,pow(gb3.Load(int3(p,0)).rgb,2));
    const float3 l=REBLUR_BackEnd_UnpackRadianceAndNormHitDist(denoised.Load(int3(p,0))).rgb;
    return float4(term*max(l,0),1);
}
// I-0144 tranche 5 (DESIGN §5.5, §7, steps 5a.3 to 5a.7): the traced fog's application, one full-screen pass on the lit HDR right after GXLightComposite
// (whose own fog rows are bound to zeros on that frame), blended ONE, SRC_ALPHA with the write mask RGB: the pixel's set from GB3.w as the
// composite takes it (GXLightComposite_ppo.asm lines 130-132: mul 255, ftoi, truncated), its six rows from `fogs`, the world position as
// PixelSurface rebuilds it, then the composite's two lerps with Contrast 0: out = c (1 - d)(1 - h) + C_d d (1 - h) + C_h h, `d` the
// distance term (RtForwardFog's expression, the authored law; with RT_FOG_UNIFORM, rt-fog-uniform.flag, the uniform law: min(1 - 2^(-s / Dist), a), s
// the distance along the ray), `h` the height term. The colours C_d and C_h are rho x the light the fog on the pixel's path receives (DESIGN §5.3,
// §5.4): J_d = Col0 x meanS_d + meanA_d from the distance means and J_h from the height means (fog_solve), J_ref = Col0 / 4 + sky_ref (fog_sky's
// buffer), rho = the record's colour / J_ref per channel, its largest bounded by fog_medium.y; under RT_FOG_IDENTITY (rt-fog-identity.flag, read
// here from fog_dims.w) the reference light stands for the means: J_d = J_h = J_ref, the rho and the bound kept: DS3's fog less its Contrast where the bound is not met. The diagnostic
// views (fog_dims.w bits 8 to 11) replace the deferred pixels' lit HDR (alpha 0 under the same blend: src + dst x 0): 1 the in-scattering alone, 2 the
// transmittance, 3 the sun's mean x 4, 4 the ambient's mean (both the distance means; with RT_FOG_LOCAL the local lights' term in it, fog_solve), 5 red where the pixel's rows 2 and 3 differ from its column
// centre's, 6 the cell's count / N, 7 (5b.2, RT_FOG_LOCAL without RT_FOG_LOCAL_UNSHADOWED) the cell's shadow ratio (red) and its count / N (green), 8 the matter's factor m in primaries, 9 the Col0 of the column centre's set and 10 the medium's (FogMediumCol0), each x 0.5; a pixel without a surface keeps its colour under a view; a sky's surface (5f, below) shows no in-scattering under 1 and a
// transmittance of 1 under 2, the volume's values under 3 and above. A pixel without a surface (depth 1) is fogged as the
// composite fogs it (the asm fogs every pixel: its point is the far plane's, whose distance takes the cap), its colour from the column's far-face
// means (group A's step review, L8).
float FogSliceZ(float k){return (RT_FOG_NEAR+RT_FOG_OFFSET)*pow((RT_FOG_FAR+RT_FOG_OFFSET)/(RT_FOG_NEAR+RT_FOG_OFFSET),k/RT_FOG_SLICES)-RT_FOG_OFFSET;}
float FogSliceW(float z){return log((z+RT_FOG_OFFSET)/(RT_FOG_NEAR+RT_FOG_OFFSET))/log((RT_FOG_FAR+RT_FOG_OFFSET)/(RT_FOG_NEAR+RT_FOG_OFFSET));}
// A texture coordinate kept half a texel inside the volume (the root's only sampler wraps).
float3 FogClamp(float3 uvw){const float3 dims=float3(frame.fog_dims.xy,RT_FOG_SLICES);return clamp(uvw,0.5/dims,1-0.5/dims);}
// The set of a column (fog_solve's and view 5's): the set of the pixel at the column's centre, 0 without a surface there.
uint FogColumnSet(uint2 column){
    const uint2 centre=min(uint2((float2(column)+0.5)/float2(frame.fog_dims.xy)*float2(frame.width,frame.height)),uint2(frame.width-1,frame.height-1));
    Texture2D<float> depth=ResourceDescriptorHeap[frame.depth];uint set=0;
    if(depth.Load(int3(centre,0))<1){Texture2D<float4> gb3=ResourceDescriptorHeap[frame.gb3];set=uint(int(gb3.Load(int3(centre,0)).w*255));}
    return set;}
// D-0339 F3's RCA (runs fm5 to fm11, the strong mist's dark blocks by the High Wall's foliage; INFERRED, views 9 and 10 the test): the Col0 of the medium (the dust's, the mist's
// and the grains' direct light in fog_solve). Taken from each column's centre pixel, a column showing a surface of another set (a branch before a wall) gave its every cell another
// light, in blocks the size of a column. The air's Col0 is one for the view: fog_sky's mean of the Col0 over the view's surfaces (its grid), smoothed (RT_FOG_MEDIUM_COL0_BYTE);
// set 0's before its first write.
float3 FogMediumCol0(){
    RWByteAddressBuffer sky=ResourceDescriptorHeap[frame.fog_misc.x];const float4 stored=asfloat(sky.Load4(RT_FOG_MEDIUM_COL0_BYTE));
    return stored.w>0.5 && all(isfinite(stored.xyz))?stored.xyz:SetRow(0,4).rgb;}
// The pixel's ray (the jitter undone) and its distance along it: the surface's (PixelSurface), or at depth 1 the far plane's: view depth far, so the
// distance far x the ray's length scale (PixelSurface's formula at d = 1: a x near / (a - 1) = far); false at depth 1.
bool FogPixel(uint2 p,out float3 eye,out float r){
    if(PixelSurface(p,eye,r))return true;
    const float2 ndc=float2((p.x+0.5)*frame.jitter.z*2-1,1-(p.y+0.5)*frame.jitter.w*2)-frame.jitter.xy;
    const float3 c=float3(ndc.x/frame.forward.w,ndc.y/frame.position.w,1);const float scale=length(c);
    eye=(c.x*frame.right.xyz+c.y*frame.up.xyz+c.z*frame.forward.xyz)/scale;r=frame.up.w*scale;return false;}
// I-0144 5c.3 (PLAN-5C): fog_apply's expression for one pixel, factored out so that fog_veil computes exactly the same fog from another record: the amounts d (the distance term) and h
// (the height term) by DS3's law from the record's rows 2 and 3 (`fog`, six rows; the density, the near medium and the matter's factors as fog_apply reads them), the colours rho x J from
// the means at the pixel's depth (the record's FogCol and HeightFogCol over the reference light, the albedo bound; `col0` the record's light, row 4 of its set), `view` the diagnostic view (fog_apply's;
// fog_veil passes 0), `set` the pixel's set (view 5's comparison alone). The pixel's ray (`eye`, `r`, FogPixel's) given; the output is fog_apply's: rgb the in-scattering, alpha the transmittance.
// I-0144 12.1 (Farron's doorway): a pixel's fog amounts, x the distance term's d and y the height term's h: DS3's law from the record's rows 2 and 3 (`fog`), the near medium, FogDense
// and the matter's ratio R at the pixel's cell (`at_volume`, FogEval's sampling); FogEval's own expression, shared with fog_place, whose sample weights they give.
float2 FogAmounts(float3 at,float r,float4 fog[6],float3 at_volume){
    const float h=FogDense(saturate(saturate((at.y-frame.position.y+fog[3].w-fog[3].y)*fog[3].z)*fog[3].x));   // FogDense: the density's factor (1 by default)
    const float d_raw=((frame.fog_dims.w&RT_FOG_UNIFORM)!=0)?min(1-exp2(-r*fog[2].z),saturate(fog[2].x))
        :saturate(fog[2].x-fog[2].x*exp2(-(length(frame.position.xz-at.xz)-fog[2].y)*fog[2].z));
    // I-0144 tranche 5d (DESIGN-SHAFTS §1): with the near medium (fog_medium.w > 0, the uniform law off) the transmittance 1 - d is DS3's times T_near(r), r the pixel's distance along its ray, then FogDense as before.
    float d=FogNearOn()?FogDense(1-(1-d_raw)*FogNearTransmittance(fog[2],r)):FogDense(d_raw);
    // I-0144 tranche 5m (DESIGN-MATTER §2, RT_FOG_NOISE or RT_FOG_GROUND): the amount is DS3's per pixel, its optical depth tau_pix = -ln(1 - d) scaled by the ratio R of the matter's
    // optical depth to the authored one at the pixel's depth (fog_solve's texture, read as the means are: the same clamp): d' = 1 - exp(-tau_pix R).
    if((frame.fog_dims.w&(RT_FOG_NOISE|RT_FOG_GROUND))!=0){Texture3D<float> ratios=ResourceDescriptorHeap[frame.fog_matter.w];
        d=1-exp(-(-log(max(1-d,1e-6)))*ratios.SampleLevel(wrap,at_volume,0));}
    return float2(d,h);}
// D-0339 F7: the luma FogEval's Contrast takes, the lit colour's luminance with DS3's weights under RT_FOG_CONTRAST, else -1 (none); a non-finite colour: none.
// fog_apply passes its lit copy's pixel (RGBA16F), the path's water and glass layers (I-0149 T4, rt_path.hlsli) the colour arrived at their virtual point held to 65504 (the copy's range).
float FogContrastLuma(float3 c){return (frame.fog_dims.w&RT_FOG_CONTRAST) && all(isfinite(c))?max(dot(c,float3(RT_FOG_CONTRAST_LUMA_R,RT_FOG_CONTRAST_LUMA_G,RT_FOG_CONTRAST_LUMA_B)),0):-1;}
// I-0149 T7 (DESIGN-T7 §6 point 2, lane A's; FogEval's colour block, also the paths' legs' (lane B's FogLeg)): FogTermReferences, the terms' reference lights for the set's Col0 `col0`: j_ref the open
// sky's (fog_sky's mean and the sun with the phase's mean 1/4), ref_d and ref_h the place's own light once fog_place wrote it (else j_ref), the albedo's bound; FogTermColours, each term's colour
// from the caller's light J of that term (FogEval's means, or a leg's own): rho = the record's colour (rows 1 and 4) / ref, its largest channel bounded, colour = rho x J, then the far light at
// the term's distance `r` and Contrast (`luma` below 0: none). A caller without a light of its own for a term takes J = ref (DS3's authored colour where the bound does not clip rho).
struct FogTermRefs{float3 j_ref;float3 ref_d;float3 ref_h;float bound;};
FogTermRefs FogTermReferences(float3 col0){
    // §5.3: rho from the record's colours over the reference light (the open sky's mean and the set's sun with the phase's mean 1/4), the largest
    // channel bounded; the identity's J: J_ref.
    RWByteAddressBuffer sky=ResourceDescriptorHeap[frame.fog_misc.x];   // fog_sky's 16 bytes, fog_place's after them (the root's UAVs are the cache's: this one is by slot)
    const float3 sky_ref=asfloat(sky.Load3(0));
    FogTermRefs refs;refs.j_ref=max(col0*0.25+sky_ref,1e-6);
    // 12.1 step 3 (M2, RT_FOG_PLACE; refused with the identity at startup): each term's reference is the place's own light, fog_place's means (Col0 S + A), once written; before
    // (until a frame with a finite sample, and after a cut whose samples were all non-finite) D-0320's pair, the open sky's reference with its bound RT_FOG_ALBEDO_BOUND, never
    // the sky with the place's bound 16 (the final review's M1). Those frames are served (D-0262's no-fallback is for frames the rays do not serve). fog_place's byte 52 counts
    // every frame it wrote nothing (off a cut the previous place stays in force); the albedo sampling (a bounded run's) reads it back with place_valid, in play nothing does
    // (a limit recorded in I-0144 RESULT, « Reviews at the merge »).
    const bool place_on=(frame.fog_dims.w&RT_FOG_PLACE)!=0,placed=place_on && asfloat(sky.Load(RT_FOG_PLACE_WRITTEN_BYTE))>0.5;
    refs.bound=place_on && !placed?min(frame.fog_medium.y,RT_FOG_ALBEDO_BOUND):frame.fog_medium.y;
    refs.ref_d=refs.j_ref;refs.ref_h=refs.j_ref;
    if(placed){const float4 place_d=asfloat(sky.Load4(RT_FOG_PLACE_D_BYTE)),place_h=asfloat(sky.Load4(RT_FOG_PLACE_H_BYTE));
        refs.ref_d=max(col0*place_d.a+place_d.rgb,1e-6);refs.ref_h=max(col0*place_h.a+place_h.rgb,1e-6);
        // The level-only arm (RT_FOG_PLACE_LEVEL, rt_fog.h's RtFogPlaceReferenceLevel): the reference's luminance in every channel, the place's hue not divided out.
        if(frame.fog_dims.w&RT_FOG_PLACE_LEVEL){refs.ref_d=max(RtLuma(refs.ref_d),1e-6).xxx;refs.ref_h=max(RtLuma(refs.ref_h),1e-6).xxx;}}
    return refs;}
struct FogTerms{float3 colour_d;float3 colour_h;};
FogTerms FogTermColours(FogTermRefs refs,float4 fog[6],float r,float luma,float3 j_d,float3 j_h){
    const bool identity=(frame.fog_dims.w&RT_FOG_IDENTITY)!=0;
    float3 rho_d=fog[1].rgb/refs.ref_d,rho_h=fog[4].rgb/refs.ref_h;
    const float top_d=max(rho_d.r,max(rho_d.g,rho_d.b)),top_h=max(rho_h.r,max(rho_h.g,rho_h.b));
    rho_d*=top_d>refs.bound?refs.bound/top_d:1;rho_h*=top_h>refs.bound?refs.bound/top_h:1;
    FogTerms terms;terms.colour_d=rho_d*j_d;terms.colour_h=rho_h*j_h;
    // D-0339 F2 (RT_FOG_FAR_LIGHT, rt_fog.h's RtFogFarLight): past RT_FOG_FAR_LIGHT_NEAR metres each term's lit colour at most the luminance of rho x ref (DS3's veil), its hue kept.
    if((frame.fog_dims.w&RT_FOG_FAR_LIGHT) && !identity){const float s=saturate((r-RT_FOG_FAR_LIGHT_NEAR)/RT_FOG_FAR_LIGHT_SPAN);
        const float yd=RtLuma(terms.colour_d),yh=RtLuma(terms.colour_h),od=RtLuma(rho_d*refs.ref_d),oh=RtLuma(rho_h*refs.ref_h);
        terms.colour_d*=lerp(1,yd>od && yd>0?od/yd:1,s);terms.colour_h*=lerp(1,yh>oh && yh>0?oh/yh:1,s);}
    // D-0339 F7 (RT_FOG_CONTRAST, rt_fog.h's RtFogContrastFactor): DS3's Contrast, each term's colour times max(1 + Contrast (L - 1), 0), rows 1.w and 4.w, L the lit pixel's (identity included: DS3's composite then).
    if(luma>=0){terms.colour_d*=max(1+fog[1].w*(luma-1),0);terms.colour_h*=max(1+fog[4].w*(luma-1),0);}
    return terms;}
float4 FogEval(uint2 p,float3 eye,float r,uint view,uint set,float4 fog[6],float3 col0,float luma){   // luma: the lit pixel's (D-0339 F7, fog_apply's under RT_FOG_CONTRAST), below 0 none
    const float3 at=frame.position.xyz+eye*r;
    // The pixel in the volume: its own ndc with the jitter removed (PixelSurface's) and its view depth; the means hold at texel k the value at
    // the cell's far face, so a pixel at the continuous slice c samples (c - 0.5) / D (§3); past the far slice (depth 1) the last slice's.
    const float2 ndc=float2((p.x+0.5)*frame.jitter.z*2-1,1-(p.y+0.5)*frame.jitter.w*2)-frame.jitter.xy;
    const float slice=RT_FOG_SLICES*FogSliceW(dot(at-frame.position.xyz,frame.forward.xyz));
    const float2 uv=float2((ndc.x+1)*0.5,(1-ndc.y)*0.5);
    const float3 at_volume=FogClamp(float3(uv,(slice-0.5)/RT_FOG_SLICES));
    const float2 amounts=FogAmounts(at,r,fog,at_volume);const float d=amounts.x,h=amounts.y;
    const bool identity=(frame.fog_dims.w&RT_FOG_IDENTITY)!=0;
    float3 colour_d,colour_h;
    {
        Texture3D<float4> means_d=ResourceDescriptorHeap[frame.fog_mean.z];Texture3D<float4> means_h=ResourceDescriptorHeap[frame.fog_mean.w];
        const float4 mean=means_d.SampleLevel(wrap,at_volume,0),mean_h=means_h.SampleLevel(wrap,at_volume,0);   // rgb the ambient part A, a the sun part S
        // I-0144 tranche 5m (DESIGN-MATTER §2, RT_FOG_NOISE or RT_FOG_GROUND): the matter's amount is FogAmounts'. View 8 (rt-fog-view-8.flag): the
        // pixel's cell's factor m in three primaries (2026-11-30, series i144-mz1: a grey went through the exposure and the tone curve, Firelink's mid-grey read near white): blue for m < 1.05
        // (no layer), green for 1.05 to 2, red for 2 and above (the ground within about 0.25 m); black for m < 0.95 (the noise's thin air). A primary keeps its channel through both.
        const bool matter=(frame.fog_dims.w&(RT_FOG_NOISE|RT_FOG_GROUND))!=0;
        if(view==8){float m=1;
            if(matter){Texture3D<float> densities=ResourceDescriptorHeap[frame.fog_matter.y];
                const uint3 cell=min(uint3(uint2(uv*float2(frame.fog_dims.xy)),uint(max(slice,0))),uint3(frame.fog_dims.xy-1,RT_FOG_SLICES-1));m=densities.Load(int4(cell,0));}
            return float4(m<0.95?float3(0,0,0):m<1.05?float3(0,0,0.5):m<2?float3(0,0.5,0):float3(0.5,0,0),0);}
        if(view==3)return float4(mean.aaa*4,0);
        if(view==4)return float4(mean.rgb,0);
        if(view==5){const uint2 column=min(uint2(uv*float2(frame.fog_dims.xy)),frame.fog_dims.xy-1);const uint centre=FogColumnSet(column);
            const bool differs=any(fogs.Load4(96*set+32)!=fogs.Load4(96*centre+32)) || any(fogs.Load4(96*set+48)!=fogs.Load4(96*centre+48));
            return differs?float4(1,0,0,0):float4(0,0,0,1);}
        if(view==6){Texture3D<float> counts=ResourceDescriptorHeap[frame.fog.w];
            const uint3 cell=min(uint3(uint2(uv*float2(frame.fog_dims.xy)),uint(max(slice,0))),uint3(frame.fog_dims.xy-1,RT_FOG_SLICES-1));
            const float n=round(counts.Load(int4(cell,0))*255)/float(max(frame.fog_misc.y,1u));return float4(n,n,n,0);}
        // D-0339 F3's RCA: view 9 (rt-fog-view-9.flag) the Col0 of the column's centre pixel's set (what fog_solve took before), view 10 the medium's (FogMediumCol0), each x 0.5.
        if(view==9 || view==10){const uint2 column=min(uint2(uv*float2(frame.fog_dims.xy)),frame.fog_dims.xy-1);const uint centre=FogColumnSet(column);
            return float4((view==9?SetRow(centre<frame.sets?centre:0,4).rgb:FogMediumCol0())*0.5,0);}
        // I-0144 tranche 5b.2: view 7 (rt-fog-view-7.flag), the local lights' shadow ratio of the pixel's cell as fog_solve reads it (fog_ratio.y, this frame's):
        // red the ratio, green its count / N (yellow: drawn and seen, green alone: drawn and hidden, red alone: no draw, the ratio 1); black without the ratio's pair.
        if(view==7){if(!(frame.fog_dims.w&RT_FOG_LOCAL) || (frame.fog_dims.w&RT_FOG_LOCAL_UNSHADOWED))return float4(0,0,0,0);
            Texture3D<float2> ratios=ResourceDescriptorHeap[frame.fog_ratio.y];
            const uint3 cell=min(uint3(uint2(uv*float2(frame.fog_dims.xy)),uint(max(slice,0))),uint3(frame.fog_dims.xy-1,RT_FOG_SLICES-1));
            const float2 q=ratios.Load(int4(cell,0));return float4(saturate(q.x),saturate(q.y/float(max(frame.fog_ratio.z,1u))),0,0);}
        // §5.3: the light of the path J_d, the light of the height term's part of the path J_h (§5.4, the height means); the identity's: J_ref; the colours FogTermColours'.
        const FogTermRefs refs=FogTermReferences(col0);   // I-0144 5c.3: col0 is the caller's (fog_apply: the pixel's set's row 4; fog_veil: the record's)
        const float3 j_d=identity?refs.j_ref:col0*mean.a+mean.rgb,j_h=identity?refs.j_ref:col0*mean_h.a+mean_h.rgb;
        const FogTerms terms=FogTermColours(refs,fog,r,luma,j_d,j_h);colour_d=terms.colour_d;colour_h=terms.colour_h;}
    // D-0339 F5: the dust in front of DS3's medium (rt_fog.h's RtFogWithDust): its mean light and optical depth at the pixel's depth, sampled as the means are.
    // Without the dust's level the lines of before, unchanged (the step review's M2). D-0339 F3: the mist shares the volume (its light and depth summed with the dust's).
    if(FogMediumOn()){Texture3D<float4> dusts=ResourceDescriptorHeap[frame.fog_noise.z];const float4 dust=dusts.SampleLevel(wrap,at_volume,0);
        const float dust_t=exp(-max(dust.a,0)),dust_s=RT_FOG_DUST_ALBEDO*(1-dust_t);
        if(view==1)return float4((colour_d*(d*(1-h))+colour_h*h)*dust_t+dust.rgb*dust_s,0);
        if(view==2){const float t=(1-d)*(1-h)*dust_t;return float4(t,t,t,0);}
        return float4((colour_d*(d*(1-h))+colour_h*h)*dust_t+dust.rgb*dust_s,(1-d)*(1-h)*dust_t);}
    if(view==1)return float4(colour_d*(d*(1-h))+colour_h*h,0);
    if(view==2){const float t=(1-d)*(1-h);return float4(t,t,t,0);}
    return float4(colour_d*(d*(1-h))+colour_h*h,(1-d)*(1-h));
}
// D-0339 (rt_fog.h's kRtFogCovered): the point p is covered when the ray straight up from it meets, within RT_FOG_COVER_REACH, a surface the view keeps (RtKeeps for the cut-outs, fog_sky's
// walls query) that is not a sky's (a sky candidate passed over, the first kept surface ends the search: the roof step review's M3, the closest hit differing only for a sky below a roof);
// true where the rays are not traced (nothing to tell, the place's closedness alone). The skinned instances (characters, cloth, wind-moved foliage) are
// passed over as FogGroundDistance's (the step review's M1: a wind-moved canopy or a creature is no roof; a static canopy, arch or bridge within the reach still is), every triangle a candidate (RAY_FLAG_FORCE_NON_OPAQUE: the bottom levels are built opaque).
// `cutouts` false (FogPointRoofed: the mist's and the banks' roof test, FogCellCovered, and the grains' under rt-fog-covered): an alpha-tested material (RT_RECORD_ALPHA: static leaves, vines, grates) passed over too, only opaque surfaces a roof;
// its holes gave each froxel column under a canopy its own verdict, the Road's banks in vertical stripes (runs i144-mcr1, -rr1, -rr2 with rt-fog-no-cull: the stripes whatever the origin).
// FogStops: whether a candidate triangle stops the cover's rays (the rules above). FogCovered its ray straight up to RT_FOG_COVER_REACH (FogCoveredAlong's, any direction `d` to `reach`), the first kept surface ending the search; FogStopT
// the same test along any direction `d` to `reach` metres, the distance to the nearest surface that stops the ray (closest hit: a first hit may be a mesh's far face), -1 if none, 0
// where the rays are not traced (stopped at once; FogCellCovered's side paths).
bool FogStops(uint instance,uint id,uint geometry,uint contribution,uint primitive,float2 barycentrics,bool cutouts){
    const RtInstanceRow row=RtRowOf(rows,instance);
    if(row.positions!=RT_NONE || (id&RT_INSTANCE_SKY))return false;   // a skinned instance or a sky is no cover
    if(geometry>=row.count)return true;   // a static triangle beyond the records: opaque, as FogGroundDistance's
    const RtMaterialRecord record=table[contribution+geometry];
    if(!cutouts && (record.flags&RT_RECORD_ALPHA))return false;   // the roof test's: a cut-out (leaves, a grate, a hanging vine) is no roof
    return RtAnswers(record,RtMaskViewBits) && RtKeeps(record,row.scroll,primitive,barycentrics,wrap);}
bool FogCoveredAlong(float3 p,float3 d,float reach,bool cutouts){
    if(!((frame.mode&RT_REFLECT_TRACED) && frame.materials))return true;
    RayDesc ray;ray.Origin=p;ray.Direction=d;ray.TMin=frame.offset.z;ray.TMax=reach;
    RayQuery<RAY_FLAG_FORCE_NON_OPAQUE|RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskViewBits,ray);
    while(query.Proceed())
        if(FogStops(query.CandidateInstanceIndex(),query.CandidateInstanceID(),query.CandidateGeometryIndex(),query.CandidateInstanceContributionToHitGroupIndex(),
                    query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics(),cutouts))query.CommitNonOpaqueTriangleHit();
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT;}
bool FogCovered(float3 p,bool cutouts){return FogCoveredAlong(p,float3(0,1,0),RT_FOG_COVER_REACH,cutouts);}
float FogStopT(float3 p,float3 d,float reach,bool cutouts){
    if(!((frame.mode&RT_REFLECT_TRACED) && frame.materials))return 0;
    RayDesc ray;ray.Origin=p;ray.Direction=d;ray.TMin=frame.offset.z;ray.TMax=reach;
    RayQuery<RAY_FLAG_FORCE_NON_OPAQUE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskViewBits,ray);
    while(query.Proceed())
        if(FogStops(query.CandidateInstanceIndex(),query.CandidateInstanceID(),query.CandidateGeometryIndex(),query.CandidateInstanceContributionToHitGroupIndex(),
                    query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics(),cutouts))query.CommitNonOpaqueTriangleHit();   // the nearest kept (Proceed passes only nearer candidates)
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT?query.CommittedRayT():-1;}
// FogPointRoofed: the roof rule at the point `origin` (FogCellCovered's, below, after it has placed its point; factored out in 12.1 suite 11 for the grains): its ray straight up meets an
// opaque roof (FogCovered without its cut-outs), then on each world axis one of its two side points RT_FOG_COVER_SPREAD metres off it (east or west, north or south) under a cover, a side
// whose horizontal path from the point is stopped (a wall, a pillar, the slope uphill) tested RT_FOG_COVER_INSET short of the stop instead: a narrow strip (a branch, a beam, a rafter) does not
// cover (the Road's banks in narrow vertical bands under a tree's opaque limbs, run i144-rr3, build-a9r; the side rays' reviews: a cross turned by a hash still let a long beam cover
// one column in eleven), a porch along a wall does (the side rays' step review H2). The limits FogCellCovered's comment names past its origin's are this rule's.
bool FogPointRoofed(float3 origin){
    if(!FogCovered(origin,false))return false;
    [unroll]for(uint axis=0;axis<2;++axis){bool held=false;
        [unroll]for(uint k=0;k<2;++k){const float sign=k==0?1.0:-1.0;const float3 side=axis==0?float3(sign,0,0):float3(0,0,sign);
            if(held)break;
            const float stop=FogStopT(origin,side,RT_FOG_COVER_SPREAD,false);
            held=stop>=0 && stop<=RT_FOG_COVER_INSET?true:FogCovered(origin+side*(stop<0?RT_FOG_COVER_SPREAD:stop-RT_FOG_COVER_INSET),false);}   // a stop within the inset: the point's own ray
        if(!held)return false;}
    return true;}
// FogMoteEnclosed (12.1 suite 11, the grains under rt-fog-covered): four rays tilted RT_FOG_MOTE_CONE_SIN off straight up (30 degrees), at the azimuths 45, 135, 225 and 315 degrees,
// each meeting an opaque surface (FogCoveredAlong without the cut-outs) within the height RT_FOG_COVER_REACH, then the roof rule (FogPointRoofed). The roof rule alone let the
// grains into the Archives' courtyard under a cornice about 16 m up (runs i144-gs1-archives-hall-nat against i144-gs0's, trails 921 373 against 67 293 pixels): a roof over the
// point and its side points, the open sky beside it. The cone first (its four rays), then the roof rule's up ray as the fifth; in the open the first cone ray ends the test; one to thirteen rays. A wider cone closes
// the courtyard again (45 degrees: its rays meet the buildings round it, run i144-gs3, trails 849 465 at the hall against i144-gs2's 107 960 at 30).
bool FogMoteEnclosed(float3 at){
    const float c=sqrt(1-RT_FOG_MOTE_CONE_SIN*RT_FOG_MOTE_CONE_SIN),s=RT_FOG_MOTE_CONE_SIN*0.70710678;
    [unroll]for(uint k=0;k<4;++k){const float3 d=float3(k&1u?-s:s,c,k&2u?-s:s);
        if(!FogCoveredAlong(at,d,RT_FOG_COVER_REACH/c,false))return false;}
    return FogPointRoofed(at);}

// I-0144 5f (fog_apply's test, factored out for fog_place in 12.1): a surface at r past the volume (r > RT_FOG_FAR) that is a sky instance's (the nearest triangle within RT_FOG_SKY_SHELL of r
// that the view keeps, RtKeeps at the top mip; it carries RT_INSTANCE_SKY), only while RT_FOG_SKY says a sky instance has a surface slice: fog_apply leaves it unfogged.
bool FogSkySurface(float3 eye,float r){
    if(r<=RT_FOG_FAR || !(frame.fog_dims.w&RT_FOG_SKY))return false;
    RayDesc ray;ray.Origin=frame.position.xyz;ray.Direction=eye;ray.TMin=r*(1-RT_FOG_SKY_SHELL);ray.TMax=r*(1+RT_FOG_SKY_SHELL);
    RayQuery<RAY_FLAG_NONE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskViewBits,ray);   // the step review 2's M1: the view's slices only
    while(query.Proceed()){if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if(RtAnswers(record,RtMaskViewBits) && RtKeeps(record,RtRowOf(rows,query.CandidateInstanceIndex()).scroll,query.CandidatePrimitiveIndex(),
            query.CandidateTriangleBarycentrics(),wrap))query.CommitNonOpaqueTriangleHit();}
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT && (query.CommittedInstanceID()&RT_INSTANCE_SKY)!=0;}
// D-0339 F6 (rt_fog.h's RtFogMoteHash; RtFogMoteWeight for levels 0 to 2, the fine arm's one-tap weight (peak x the Gaussian of FogMoteFineSize) GPU only): the motes a pixel's ray (`eye`, unit, from the camera) meets before the distance `r`: the field shifted back by its drift (fog_wind[0..2].w),
// its cubes walked front to back (Amanatides and Woo) to RT_FOG_MOTE_REACH, at most RT_FOG_MOTE_STEPS (the fine arm: its own cubes of RT_FOG_MOTE_CELL_FINE to RT_FOG_MOTE_REACH_FINE + RT_FOG_MOTE_SEAM, at most RT_FOG_MOTE_STEPS_FINE, the grains v4; then cubes of RT_FOG_MOTE_CELL_FAR to RT_FOG_MOTE_REACH_FAR, at most RT_FOG_MOTE_STEPS_FAR, each keeping one of its sub-cubes' motes, the grains v5); a cube's mote (hash x below RT_FOG_MOTE_SHARE; at the gain level 3, the fine arm, below RT_FOG_MOTE_SHARE_FINE times its cloud's value, FogMoteCluster, its own brightness, twinkle, size and swirl, rt_fog.h's) at its hashed point plus a wobble of 2 cm,
// weighed by its distance q to the ray against the pixel's footprint at its distance, lit by the direct light of its fog cell (fog_solve's, sampled at the mote's volume coordinates: the
// volume's own camera, no jitter), the gain times the place's closedness, faded over the reach's last metre. rgb added to fog_apply's in-scattering.
uint3 FogMoteHash3(int3 c){uint3 v=uint3(c)*1664525u+1013904223u;v.x+=v.y*v.z;v.y+=v.z*v.x;v.z+=v.x*v.y;v^=v>>16;v.x+=v.y*v.z;v.y+=v.z*v.x;v.z+=v.x*v.y;return v;}
float4 FogMoteHash(int3 c){const uint3 v=FogMoteHash3(c);const uint w=v.x^v.y^v.z;return float4(uint4(v,w)>>8)/16777216.0;}
// D-0339 F6, the swarm (rt_fog.h's RtFogMoteCluster): the cloud's value at the cube `c` (the field's frame) and the time: a value noise on a lattice of RT_FOG_MOTE_CLUSTER_CUBES cubes sampled
// RT_FOG_MOTE_CLUSTER_RISE of a node a second higher (the clouds sink, about 4 cm/s in the field's frame: 0.08 of a 0.5 m node since the grains v6), each node the w of FogMoteHash at the node moved by RT_FOG_MOTE_CLUSTER_OFF_*, trilinear with smoothstep weights, through smoothstep(LO, HI).
float FogMoteCluster(int3 c){
    const float3 n=float3(c)/RT_FOG_MOTE_CLUSTER_CUBES+float3(0,frame.time*RT_FOG_MOTE_CLUSTER_RISE,0);const float3 fl=floor(n),t=n-fl,f=t*t*(3-2*t);const int3 b=int3(fl);
    float v=0;[unroll]for(uint corner=0;corner<8;++corner){const int3 o=int3(corner&1u,(corner>>1)&1u,(corner>>2)&1u);
        const float w=((corner&1u)?f.x:1-f.x)*(((corner>>1)&1u)?f.y:1-f.y)*(((corner>>2)&1u)?f.z:1-f.z);
        v+=w*FogMoteHash(b+o+int3(RT_FOG_MOTE_CLUSTER_OFF_X,RT_FOG_MOTE_CLUSTER_OFF_Y,RT_FOG_MOTE_CLUSTER_OFF_Z)).w;}
    return smoothstep(RT_FOG_MOTE_CLUSTER_LO,RT_FOG_MOTE_CLUSTER_HI,v);}
// The grains v5: the sub-cube (0 or 1 on each axis) of the 20 cm cube `parent` whose mote the far band keeps, the w of FogMoteHash at the cube moved by RT_FOG_MOTE_FAR_*.
int3 FogMoteKept(int3 parent){const uint chosen=min(uint(FogMoteHash(parent+int3(RT_FOG_MOTE_FAR_X,RT_FOG_MOTE_FAR_Y,RT_FOG_MOTE_FAR_Z)).w*8),7u);return int3(chosen&1u,(chosen>>1)&1u,(chosen>>2)&1u);}
// rt_fog.h's RtFogMoteSwirl: the fine arm's swirl of a mote at `home` at the time `time` (an ABC flow, within RT_FOG_MOTE_SWIRL on each axis).
float3 FogMoteSwirl(float3 home,float time){
    return RT_FOG_MOTE_SWIRL*0.5*(sin(home.yzx*float3(kFogMoteSwirlK[0],kFogMoteSwirlK[1],kFogMoteSwirlK[2])+time*float3(kFogMoteSwirlK[3],kFogMoteSwirlK[4],kFogMoteSwirlK[5]))
        +cos(home.zxy*float3(kFogMoteSwirlK[6],kFogMoteSwirlK[7],kFogMoteSwirlK[8])+time*float3(kFogMoteSwirlK[9],kFogMoteSwirlK[10],kFogMoteSwirlK[11])));}
// rt_fog.h's RtFogMoteFineSize: the fine grain's size in pixels at the distance tm (the grains v3: wider, defocused, near the eye).
float FogMoteFineSize(float tm){return RT_FOG_MOTE_SIZE_FINE*(1+RT_FOG_MOTE_DEFOCUS*saturate((RT_FOG_MOTE_FOCUS_NEAR-tm)/RT_FOG_MOTE_FOCUS_NEAR));}
float3 FogMotes(float3 eye,float r){
    RWByteAddressBuffer sky=ResourceDescriptorHeap[frame.fog_misc.x];const float open=FogOpenRead(asfloat(sky.Load(RT_FOG_OPEN_BYTE)));
    const float closed=saturate((RT_FOG_OPEN_HI-open)/(RT_FOG_OPEN_HI-RT_FOG_OPEN_LO));
    if(closed<=0)return 0;
    Texture3D<float4> direct=ResourceDescriptorHeap[frame.fog_noise.w];
    const float angle=2.0/(float(frame.height)*frame.position.w);
    const uint gain_level=(frame.fog_dims.w&RT_FOG_MOTE_GAIN_MASK)>>RT_FOG_MOTE_GAIN_SHIFT;   // rt_fog.h's RtFogMoteGainOf and RtFogMoteShareOf: x1, x4, x16; level 3 the fine arm, x64, a mote in up to RT_FOG_MOTE_SHARE_FINE of a cloud's cubes (test tools)
    const bool fine=gain_level==3;const float share=fine?RT_FOG_MOTE_SHARE_FINE:RT_FOG_MOTE_SHARE;
    const float3 drift=float3(frame.fog_wind[0].w,frame.fog_wind[1].w,frame.fog_wind[2].w)*(fine?RT_FOG_MOTE_DRIFT_FINE:1.0);   // the fine arm's field at RT_FOG_MOTE_DRIFT_FINE the drift (each axis's wrap, every 4.4 h and more, a jump of RT_FOG_MOTE_DRIFT_FINE times the wrap, 2560 m since the grains v6)
    float3 sum=0;
    // The grains v5 (Thomas 05:39, the Dungeon's flame 4 to 5 m away, past the near band): the fine arm walks two bands, its 10 cm cubes to RT_FOG_MOTE_REACH_FINE + RT_FOG_MOTE_SEAM,
    // then cubes of RT_FOG_MOTE_CELL_FAR (twice the fine cube) from RT_FOG_MOTE_REACH_FINE to RT_FOG_MOTE_REACH_FAR. The far field is a subset of the near one (the v5 review's M1): each 20 cm
    // cube keeps the mote of one of its eight 10 cm sub-cubes, picked by the hash of the 20 cm cube moved by RT_FOG_MOTE_FAR_*, the same mote (cell, hash, home, swirl) the near band draws;
    // a kept mote is the near band's to RT_FOG_MOTE_REACH_FINE and the far band's past it (no pop), the others fade out over RT_FOG_MOTE_REACH_FINE +- RT_FOG_MOTE_SEAM. Past the seam,
    // an eighth of the motes a cubic metre. Levels 0 to 2: one band, the walk of before.
    const uint bands=fine?2u:1u;
    [loop]for(uint band=0;band<bands;++band){
    const float cube=fine?(band==0?RT_FOG_MOTE_CELL_FINE:RT_FOG_MOTE_CELL_FAR):RT_FOG_MOTE_CELL,from=band==0?0.0:RT_FOG_MOTE_REACH_FINE;
    const float reach=min(r,fine?(band==0?RT_FOG_MOTE_REACH_FINE+RT_FOG_MOTE_SEAM:RT_FOG_MOTE_REACH_FAR):RT_FOG_MOTE_REACH);const uint steps=fine?(band==0?RT_FOG_MOTE_STEPS_FINE:RT_FOG_MOTE_STEPS_FAR):RT_FOG_MOTE_STEPS;   // each band's cube, reach and bound
    if(from>=reach)break;   // the surface before the far band
    const float3 origin=(frame.position.xyz+eye*from-drift)/cube;   // in cubes, the field's frame, from the band's start
    int3 cell=int3(floor(origin));const int3 stride=int3(sign(eye));
    const float3 delta=abs(1.0/max(abs(eye),1e-6))*cube;   // metres of ray a cube along each axis
    float3 next=((float3(cell)+max(float3(stride),0))-origin)/(eye/cube)+from;   // metres from the eye to the first face on each axis
    next=select(abs(eye)<1e-6,1e30,next);
    float t=from;
    [loop]for(uint k=0;k<steps && t<reach;++k){
        // The fine arm, both bands (the v5 reviews' M1, the fourth's H1 and M1, the fifth's M1): a swirled mote may come within RT_FOG_MOTE_HOME_LO x RT_FOG_MOTE_CELL_FINE - RT_FOG_MOTE_SWIRL
        // (5 mm) of its cube's faces, and a grain's footprint (RT_FOG_MOTE_FOOTPRINT sigmas, past the cut's 3.32) passes that from about 2.9 m at 1080p since the grains v6's 0.7 px (nearer at a lower height): where the
        // cube's widest footprint passes that margin, the cube visited also takes the motes of its neighbours on the sides of each axis the ray passes within the footprint of (both sides
        // of an axis tested; the distance to a face plane is least at an end of the ray's segment in the cube), the face, edge and corner neighbours those sides make; in either band a mote
        // counts only from the cube whose stretch of the walk, [t, leave), holds the distance of the ray's point nearest it (the walk's own partition of the ray: none counted twice, none
        // lost to a rounding at a face; within the margin, the mote's own; the sixth review's M1).
        uint3 sides=uint3(2,2,2);   // per axis, bit 0 the lower neighbour, bit 1 the cube, bit 2 the upper neighbour
        const float leave=min(next.x,min(next.y,next.z));   // where the ray leaves the cube
        if(fine){
            const float footprint=RT_FOG_MOTE_FOOTPRINT*FogMoteFineSize(leave)*leave*angle/cube,margin=(min(RT_FOG_MOTE_HOME_LO,1-RT_FOG_MOTE_HOME_LO-RT_FOG_MOTE_HOME_SPAN)*RT_FOG_MOTE_CELL_FINE-RT_FOG_MOTE_SWIRL)/cube;   // in cubes: the widest footprint in the cube (size x distance grows with the distance while the defocus is at most 1, rt_scene_test) and the motes' margin from their cube's faces (the far band's kept mote in a corner sub-cube)
            if(footprint>margin){const float3 p0=origin+eye*((t-from)/cube)-float3(cell),p1=origin+eye*((leave-from)/cube)-float3(cell);   // the segment's ends in the cube (0 to 1 on each axis)
                sides|=select(min(p0,p1)<footprint,uint3(1,1,1),uint3(0,0,0))|select(1-max(p0,p1)<footprint,uint3(4,4,4),uint3(0,0,0));}}
        const int3 low=select((sides&1u)!=0u,int3(-1,-1,-1),int3(0,0,0)),high=select((sides&4u)!=0u,int3(1,1,1),int3(0,0,0));   // the sides passed near, per axis (levels 0 to 2: the cube alone)
        [loop]for(int oz=low.z;oz<=high.z;++oz)[loop]for(int oy=low.y;oy<=high.y;++oy)[loop]for(int ox=low.x;ox<=high.x;++ox){   // the sixth review's L1: only the candidates kept; one cube each way, the footprint under a cube (at 1080p about 0.085 of a far cube at 10 m with v6's 0.7 px; the seventh review's L3)
        const int3 owner=cell+int3(ox,oy,oz);
        int3 mote=owner;bool kept=true;   // the mote's cell (the cube's own at levels 0 to 2 and in the near band; a 10 cm sub-cube in the far band) and whether the far band keeps it
        if(fine && band==1)mote=2*owner+FogMoteKept(owner);   // the far band: the sub-cube its 20 cm cube keeps
        const float4 h=FogMoteHash(mote);
        if(h.x<share){
            float3 at,home=0;
            if(!fine){const float wobble=0.02*sin(frame.time*0.7+h.w*6.2832);   // inside the cube's 3.75 cm margin (the step review's L3)
                at=(float3(cell)+0.15+0.7*h.yzw)*RT_FOG_MOTE_CELL+float3(wobble,0.5*wobble,-wobble)+float3(frame.fog_wind[0].w,frame.fog_wind[1].w,frame.fog_wind[2].w);}   // the world point
            else{home=(float3(mote)+RT_FOG_MOTE_HOME_LO+RT_FOG_MOTE_HOME_SPAN*h.yzw)*RT_FOG_MOTE_CELL_FINE;   // its 10 cm cell's middle 40 %: 3 cm of margin for the 2.5 cm swirl, in either band (the far band's mote in a sub-cube of its cube)
                at=home+FogMoteSwirl(home,frame.time)+drift;}
            const float3 c=at-frame.position.xyz;const float tm=dot(c,eye);
            if(fine && (tm<t || tm>=leave))continue;   // the fine arm: counted from the cube whose stretch of the walk holds its nearest ray point only (before its other draws, the fifth review's L4)
            if(fine && band==0){const int3 parent=int3(floor(float3(owner)*0.5));kept=all(owner-2*parent==FogMoteKept(parent));}   // the near band: whether its 20 cm cube keeps this one
            const float4 own=fine?FogMoteHash(mote+int3(RT_FOG_MOTE_OWN_X,RT_FOG_MOTE_OWN_Y,RT_FOG_MOTE_OWN_Z)):float4(0,0,0,0);   // the fine arm: the mote's own draws (twinkle's rate and phase), rt_fog.h's RtFogMoteFineOwn
            const float until=(fine && band==0 && kept)?min(reach,RT_FOG_MOTE_REACH_FINE):reach;   // a kept mote leaves the near band at RT_FOG_MOTE_REACH_FINE, where the far band takes it
            if(tm>max(0.05,from) && tm<until){   // the mote's own band (a kept mote counted by one band at a time, the others by the near band alone)
                float w;float cut=RT_FOG_MOTE_CUT;
                if(!fine){const float q=length(c-eye*tm),size=RT_FOG_MOTE_SIZE*tm*angle;w=exp(-0.5*(q/size)*(q/size));}   // levels 0 to 2: as before
                else{const float px=FogMoteFineSize(tm),size=px*tm*angle,peak=min((RT_FOG_MOTE_SIZE_REF/px)*(RT_FOG_MOTE_SIZE_REF/px),1.0),q=length(c-eye*tm);   // the grains v4: one sharp tap (no blur; the v4 review's L1)
                    // Its whole footprint drawn where it passes the motes' margin: the neighbours' test above.
                    w=peak*exp(-0.5*(q/size)*(q/size));cut*=peak;}
                if(w>cut){
                    const float z=dot(c,frame.forward.xyz);
                    const float2 ndc=float2(dot(c,frame.right.xyz)/z*frame.forward.w,dot(c,frame.up.xyz)/z*frame.position.w);
                    const float3 uvw=FogClamp(float3((ndc.x+1)*0.5,(1-ndc.y)*0.5,FogSliceW(z)));   // the cell-centre convention (fog_solve writes each cell's light at its centre; the step review's M1)
                    const float4 cell_light=direct.SampleLevel(wrap,uvw,0);const float3 lit=all(isfinite(cell_light.rgb))?max(cell_light.rgb,0):0;   // FogFinite's guard (defined below)
                    const float3 add=w*lit*(fine?1.0:saturate(RT_FOG_MOTE_REACH-tm));   // levels 0 to 2: the value of before (the step review's M1); the fine arm faded at its own far reach below (the grains v5: its far band passes RT_FOG_MOTE_REACH)
                    // the fine arm (level 3): kept to beams and flames, the direct light against the cell's ambient (.w; rt_fog.h's RtFogMoteBeam; a non-finite ambient: no grain),
                    // times the mote's brightness (u = h.x / share) and twinkle (rt_fog.h's RtFogMoteFineBright, RtFogMoteFineTwinkle)
                    if(fine){const float seam=kept?1.0:saturate((RT_FOG_MOTE_REACH_FINE+RT_FOG_MOTE_SEAM-tm)/(2*RT_FOG_MOTE_SEAM));   // a mote the far band does not keep, faded out across the seam
                        const float fade=seam*saturate((share*FogMoteCluster(mote)-h.x)/(RT_FOG_MOTE_FADE*share));   // the swarm: a mote in its cloud, faded in at its edge (rt_fog.h's RtFogMoteFade; here, after the footprint's test, the step review's L3)
                        const float u=h.x/share,u2=u*u,u4=u2*u2,b=0.5+0.5*sin(frame.time*(RT_FOG_MOTE_TWINKLE_RATE+RT_FOG_MOTE_TWINKLE_SPREAD*own.x)+6.2831853*own.y),b2=b*b;
                        const bool strict=(frame.fog_dims.w&RT_FOG_MOTE_STRICT)!=0;const float lo=strict?RT_FOG_MOTE_BEAM_STRICT_LO:RT_FOG_MOTE_BEAM_LO,hi=strict?RT_FOG_MOTE_BEAM_STRICT_HI:RT_FOG_MOTE_BEAM_HI;
                        const float3 grain=add*(isfinite(cell_light.w)?smoothstep(lo,hi,RtLuma(lit)/max(cell_light.w,1e-4)):0.0)
                            *(RT_FOG_MOTE_FINE_FLOOR+RT_FOG_MOTE_FINE_TOP*u4*u4*u4)*(RT_FOG_MOTE_TWINKLE_BASE+RT_FOG_MOTE_TWINKLE_RISE*b2)*fade*saturate(RT_FOG_MOTE_REACH_FAR-tm);   // faded over the far band's last metre
                        if(any(grain>0) && (!(frame.fog_dims.w&RT_FOG_COVERED) || FogMoteEnclosed(at)))sum+=grain;}   // rt-fog-covered: the grain only under a roof and a cone of cover above it (12.1 suite 11, FogMoteEnclosed; it was one ray up with the cut-outs a cover, run i144-fg12's grains in the courtyard, then the roof rule alone, i144-gs1's)
                    else sum+=add;}}}}
        // the next cube: the axis whose face comes first
        if(next.x<next.y && next.x<next.z){t=next.x;next.x+=delta.x;cell.x+=stride.x;}
        else if(next.y<next.z){t=next.y;next.y+=delta.y;cell.y+=stride.y;}
        else{t=next.z;next.z+=delta.z;cell.z+=stride.z;}}}
    return sum*RT_FOG_MOTE_GAIN*(gain_level==0?1.0:gain_level==1?4.0:gain_level==2?16.0:64.0)*closed;}
[RootSignature(ReflectRoot)]
float4 fog_apply(Out i):SV_Target{
    const uint2 p=uint2(i.position.xy);
    const uint view=(frame.fog_dims.w&RT_FOG_VIEW_MASK)>>RT_FOG_VIEW_SHIFT;
    float3 eye;float r;const bool surface=FogPixel(p,eye,r);
    if(!surface && view!=0)return float4(0,0,0,1);   // under a view the pixels without a surface keep their colour
    // I-0144 5f (Thomas 2026-11-30: the eclipse's disc transparent to the light and to the traced fog): a surface past the volume (r > RT_FOG_FAR)
    // that is a sky's (the nearest triangle within RT_FOG_SKY_SHELL of r that the view keeps: the slices the eye sees, the alpha-tested ones cut by RtKeeps
    // at the top mip, where the raster takes a coarser one: a cut-out's edge may answer otherwise (o008960's disc has no alpha); TraceSurface's filter
    // without its rt-gi-skip-alpha branch, the G-buffer being drawn with the cut; it carries RT_INSTANCE_SKY; none there: not a sky) is not fogged:
    // transparent to the medium as the sky drawn forward after the composite is (Thomas 2026-12-01, through the coordinator: « complètement transparent »;
    // DS3 veiled its discs, the original's 34 at the High Wall's disc, build-5f4's identity veil 40). Under rt-sky-casts.flag no instance carries the bit.
    const bool sky_surface=surface && view<=2 && FogSkySurface(eye,r);   // the views 3 and above read the volume, not the pixel's fog (step review 4's L1)
    if(sky_surface)return view==0?float4(0,0,0,1):view==1?float4(0,0,0,0):float4(1,1,1,0);   // the lit HDR kept (ONE, SRC_ALPHA: 0 + its colour x 1); under the
        // views (alpha 0) no in-scattering (1), the transmittance 1 (2): what view 0 applies (step review 4's M1)
    Texture2D<float4> gb3=ResourceDescriptorHeap[frame.gb3];
    const uint set=uint(int(gb3.Load(int3(p,0)).w*255));
    float4 fog[6];[unroll]for(uint k=0;k<6;++k)fog[k]=asfloat(fogs.Load4(96*set+16*k));
    float luma=-1;   // D-0339 F7: the lit pixel's luminance (DS3's weights) from the copy taken before this pass (veil.z: fog_apply's own slot use; fog_veil sets veil itself)
    if(frame.fog_dims.w&RT_FOG_CONTRAST){Texture2D<float4> lit=ResourceDescriptorHeap[frame.veil.z];luma=FogContrastLuma(lit.Load(int3(p,0)).rgb);}
    float4 applied=FogEval(p,eye,r,view,set,fog,SetRow(set<frame.sets?set:0,4).rgb,luma);
    if(view==0 && (frame.fog_dims.w&RT_FOG_MOTES))applied.rgb+=FogMotes(eye,surface?r:RT_FOG_MOTE_REACH_FAR);   // D-0339 F6: the grains in front of what the pixel shows
    return applied;
}
// I-0144 5c.3 (PLAN-5C; rt-fog-veil-sky.flag, rt-fog-veil-water.flag, bounded runs' test tools): the fog of a forward pixel moved after its draw. One full-screen pass blended as fog_apply
// (ONE, SRC_ALPHA, RGB) onto the lit HDR in the forward block: fog_apply's own per-pixel fog (FogEval), but with the record and Col0 the constants give (the sky's or the water's, DS3's
// 96 fog bytes and the Col0 of the first such row: the veil rows) in place of GB3.w's set. The sky mode (veil.y 1), drawn right after the 0x1F rows: a pixel whose depth before the forward block
// was 1 (the copy at veil.x) and whose lit colour a 0x1F row changed (the copies at veil.z, before the block, and veil.w, after its 0x1F rows: step review 34's M1), at its depth now (the far plane
// where the row wrote none); else (0, 0, 0, 1), the colour kept: the background fog_apply fogged and no row covered stays as it was. The water mode (veil.y 2), drawn right after the surface (0x27): a pixel whose depth now is nearer than the readable copy t56 (veil.x), the surface having written it, at its depth;
// else (0, 0, 0, 1). The diagnostic views keep their pixels (fog_apply's views fog nothing here). The rows the veil's pixels were drawn with have zero amounts (RtFogVeilRows), so the fog is applied once.
[RootSignature(ReflectRoot)]
float4 fog_veil(Out i):SV_Target{
    const uint2 p=uint2(i.position.xy);
    if(((frame.fog_dims.w&RT_FOG_VIEW_MASK)>>RT_FOG_VIEW_SHIFT)!=0 || frame.veil.y==0)return float4(0,0,0,1);
    float3 eye;float r;const bool surface=FogPixel(p,eye,r);
    Texture2D<float> reference=ResourceDescriptorHeap[frame.veil.x];
    const float before=reference.Load(int3(p,0));
    bool veiled;
    if(frame.veil.y==1){Texture2D<float4> was=ResourceDescriptorHeap[frame.veil.z],drawn=ResourceDescriptorHeap[frame.veil.w];   // step review 34's M1: the lit HDR before the forward block and after its 0x1F rows
        veiled=before>=1 && any(was.Load(int3(p,0))!=drawn.Load(int3(p,0)));}   // the sky: no surface before the block, a 0x1F row drew there (the background fog_apply fogged and no row covered is left)
    else{Texture2D<float> depth=ResourceDescriptorHeap[frame.depth];veiled=surface && depth.Load(int3(p,0))<before;}   // the water: the surface's depth write
    if(!veiled)return float4(0,0,0,1);
    float4 fog[6];[unroll]for(uint k=0;k<6;++k)fog[k]=frame.veil_fog[k];
    return FogEval(p,eye,r,0,0,fog,frame.veil_col0.xyz,-1);   // D-0339 F7: no Contrast on the veil (its pixels' lit value before the fog is not kept)
}
// I-0144 5c.1 (PLAN-5C): the traced fog's terms at each probe request's box centre, for the bounded forward rows (RtFogForwardEntry, rt_probes.h). One
// thread a request of this frame's probes (the same requests `probe` reads, frame.probe.x), run right after fog_solve in the frame that encoded the fog: the
// centre projected with the fog's own camera (fog_apply's unjittered ndc; FogPixel's inverse), its view depth z, the distance and height means of THIS frame's
// volume sampled there as fog_apply samples a pixel at that depth (FogClamp: a centre off screen takes the nearest edge column), and the reference sky
// (fog_sky's buffer). Written 48 bytes a request (RtFogProbeResult): mean_d (rgb the ambient part A, a the sun part S), mean_h, the sky with .w 1 when
// the centre is in front of the camera (z above RT_FOG_NEAR, finite) and the means finite, else 0 and all zero: nothing is delivered for that key.
[RootSignature(ReflectRoot)]
[numthreads(64,1,1)]
void fog_probe(uint3 id:SV_DispatchThreadID){
    const uint at=id.x;if(at>=frame.probe.z)return;
    ByteAddressBuffer requests=ResourceDescriptorHeap[frame.probe.x];RWByteAddressBuffer results=ResourceDescriptorHeap[frame.probe.y];
    const float4 a=asfloat(requests.Load4(32*at)),b=asfloat(requests.Load4(32*at+16));
    const float3 centre=(min(a.xyz,b.xyz)+max(a.xyz,b.xyz))*0.5,v=centre-frame.position.xyz;
    const float z=dot(v,frame.forward.xyz);
    RWByteAddressBuffer sky=ResourceDescriptorHeap[frame.fog_misc.x];const float3 sky_ref=asfloat(sky.Load3(0));
    float4 d=0,h=0;float valid=0;
    if(z>RT_FOG_NEAR && all(isfinite(centre))){
        const float2 ndc=float2(dot(v,frame.right.xyz)/z*frame.forward.w,dot(v,frame.up.xyz)/z*frame.position.w);
        const float2 uv=float2((ndc.x+1)*0.5,(1-ndc.y)*0.5);
        const float slice=RT_FOG_SLICES*FogSliceW(z);
        Texture3D<float4> means_d=ResourceDescriptorHeap[frame.fog_mean.z];Texture3D<float4> means_h=ResourceDescriptorHeap[frame.fog_mean.w];
        const float3 at_volume=FogClamp(float3(uv,(slice-0.5)/RT_FOG_SLICES));
        d=means_d.SampleLevel(wrap,at_volume,0);h=means_h.SampleLevel(wrap,at_volume,0);valid=1;
        if(!all(isfinite(d)) || !all(isfinite(h)) || !all(isfinite(sky_ref))){d=0;h=0;valid=0;}}
    results.Store4(48*at,asuint(d));results.Store4(48*at+16,asuint(h));results.Store4(48*at+32,asuint(float4(valid>0?sky_ref:float3(0,0,0),valid)));}
// I-0126 R7d (R7-PLAN §8): ReSTIR GI at the PT level (Ouyang et al. 2021), on NVIDIA's RTXDI library's GI reservoirs (commit f12037fa,
// v3.1.0's pin: their packing, storage and streaming combination; read by the build from its archive outside the repository,
// hash-pinned; this software contains source code provided by NVIDIA Corporation). The resampling is the native's own: RTXDI's
// temporal and spatial functions, measured on still views, brightened the GI by 0.3 to 5.5 % (RESULT « R7d »: their normalization
// counts a domain by its own sample, not the chosen one), so they were replaced by the unbiased form below. On a PT GI frame, in
// place of `gi`'s one draw, three draws over the render extent: `gi_temporal` (the pixel's surface kept for the next frame, the GI's
// ray as the initial sample, combined with the last frame's final reservoir: array 0), `gi_spatial` (array 0's neighbours: array 1,
// the next frame's history), `gi_shade` (GB2 × (1 − F0) × the final sample's estimate, added where `gi` adds).
// The estimator (Bitterli et al. 2020's 1/Z with the reconnection shift, Lin et al. 2022's GRIS; connaissance générale):
// - the target p̂_q(y) = luminance(L) × cos θ × V at the receiver q (the point the rays leave from), visibility included, so every
//   reservoir holds samples its own receiver sees (the initial sample by construction: its own ray's first surface);
// - a candidate y_j from domain j enters q's stream with p̂_q(y_j) × W_j × M_j × J_j, J_j the reconnection's Jacobian from j's receiver
//   to q's; a shift whose Jacobian falls outside the window is invalid (its candidate 0 and, for Z, that domain not counted);
// - W = Σ / (Z × p̂_q(y)), Z the M of the domains whose receiver could have produced the chosen y: its shift valid, above its horizon
//   and seen from it (one ray each), the chosen sample's own domain counted without a ray (its reservoir's sample is in its support);
// - the domains are chosen without looking at their samples (the reprojected pixel, R8d permuted, the neighbours' random offsets, the surface tests
//   on depth, normal and light set: the set is kept in the reservoir's misc bits as a similarity key, although a miss's radiance no
//   longer reads its receiver's set since I-0132 R11d (D-0262: Unmet's hemisphere removed));
//   no age cap, no neighbour search, no boiling filter (each a sample-dependent choice, a bias).
// Biases that stay: a reused hit keeps the radiance it was traced with (zero on still views for the temporal reuse; a reused miss takes
// q's own forward sky, else nothing: RtRestirMissRadiance): its specular toward the receiver that traced it (metres from q on a far
// surface: rt-gi-no-glossy.flag tells its share), the visibility tested in the current scene for last frame's domain, the visibility
// rays stopping short of the sample by 2 cm or 1 % (a thin occluder in that margin; the step review's L1), a domain counted in Z by
// q's miss radiance (where its own sky gives none). (R7d's cache ramp over the tracer's segment, removed by I-0132 R11d.) The motion: the camera's alone (the
// depth through the current-to-previous rows; a moving object's history fails the surface tests and is not reused).
#define RTXDI_GI_RESERVOIR_BUFFER gi_reservoirs
#include "Rtxdi/GI/ReSTIRGIParameters.h"
#include "Rtxdi/Utils/Math.hlsli"
#include "Rtxdi/Utils/Color.hlsli"
#include "Rtxdi/Utils/TypePacking.hlsli"
#include "Rtxdi/Utils/RandomSamplerState.hlsli"
RWStructuredBuffer<RTXDI_PackedGIReservoir> gi_reservoirs:register(u3);   // two arrays (frame.restir.y apart): the frame's, the final
RWStructuredBuffer<uint4> gi_surfaces:register(u4);   // two halves (frame.restir.w apart, by the serial's parity): xyz the surface's bits, w its normal (RTXDI's snorm 2x16); x 0xFFFFFFFF none (the step review's L2: no float path); I-0128 R8d, with a decorrelated share: a third part, the frame's initial estimates (xyz)
#include "Rtxdi/GI/Reservoir.hlsli"
#define RT_RESTIR_TEMPORAL 1u   // frame.restir.z's bits: the temporal resampling on (rt-gi-no-temporal.flag off)
#define RT_RESTIR_SPATIAL 2u    // the spatial resampling on (rt-gi-no-spatial.flag off)
#define RT_RESTIR_HISTORY 4u    // the last frame's reservoirs and surfaces are this extent's and the next serial's (else no temporal reuse)
#define RT_RESTIR_ODD 8u        // this frame's surfaces in the second half
#define RT_RESTIR_WIDE 16u      // the Jacobian's window [0.1, 10] (rt-gi-jacobian-wide.flag, the bias check's), else [0.5, 2]
// I-0128 R8d (R8-PLAN §2): ReSTIR GI's samples decorrelated in time for RR, each choice made without looking at the samples (so the
// 1/Z form below stays unbiased): the temporal neighbour permuted (RTXDI's permutation sampling: the reprojected pixel's 4 x 4 block
// mirrored about a frame's random offset, a bijection, so on a still camera no history feeds two pixels (a moving one's reprojection
// may still map two pixels to one) and a sample moves to another pixel each frame; the reprojected pixel itself where it leaves the screen;
// rt-restir-no-permute.flag R7d's form); the last frame's M capped (bits 8 to 15, rt-restir-history-N.flag; 0 RT_RESTIR_HISTORY_MAX; I-0132
// R12g: in frames, times the GI's paths a pixel);
// a share of the pixels (bits 16 to 23, in 255ths; 102 unless rt-restir-no-decorrelate.flag) shaded from their initial sample (the one ray's
// estimate, kept by gi_temporal in the surfaces' third part) in place of the resampled one, drawn per pixel and frame: a mixture of two
// unbiased estimators (RTXDI's ReSTIR PT « uniform » decorrelation, its stagnancy mode left out: the reservoirs' ages, smoothed over
// a neighbourhood and frames (its duplication map), drive it: a sample-dependent choice).
#define RT_RESTIR_PERMUTE 32u
#define RT_RESTIR_CAP(z) (((z)>>8)&0xFFu)
#define RT_RESTIR_SHARE(z) (float(((z)>>16)&0xFFu)/255.0)
#define RT_RESTIR_SALT 0x5000u   // the permutation's offset (pixel 0's draw: one a frame) and the decorrelation's draw
#define RT_RESTIR_HISTORY_MAX 8u   // the last frame's history at most by default, in frames (RTXDI's GI default M at one path; R12g: x the GI's paths)
#define RT_RESTIR_NEIGHBOURS 2u    // the spatial neighbours (RTXDI's GI default)
#define RT_RESTIR_RADIUS 32.0      // render pixels (RTXDI's GI default; its world footprint follows the render scale: the step review's L4, kept)
#define RT_RESTIR_DEPTH 0.1        // the surface tests: relative depth, normals' cosine (RTXDI's GI defaults)
#define RT_RESTIR_NORMAL 0.6
// A receiver: the G-buffer's position (its depth to its frame's eye, the surface tests'), its shading normal, the point its rays leave
// from (moved toward that eye by the shadow rays' offset, as the GI's ray): the target's, the Jacobian's and the visibility's point
// (the step review's M2).
struct RtRestirSurface {float3 position;float3 normal;float3 origin;float depth;bool valid;};
RtRestirSurface RtRestirNone(){return (RtRestirSurface)0;}
RtRestirSurface RtRestirAt(float3 position,float3 normal,float3 eye){
    RtRestirSurface s;s.position=position;s.normal=normal;s.depth=length(position-eye);s.valid=true;
    s.origin=position+(s.depth>0?(eye-position)/s.depth:0)*min(frame.offset.x+frame.offset.y*s.depth,s.depth);return s;}
uint RtRestirHalf(bool previous){return (((frame.restir.z&RT_RESTIR_ODD)!=0)!=previous)?frame.restir.w:0u;}
RtRestirSurface RtRestirStored(int2 p,bool previous){
    if(any(p<0) || p.x>=int(frame.width) || p.y>=int(frame.height))return RtRestirNone();
    const uint4 v=gi_surfaces[RtRestirHalf(previous)+uint(p.y)*frame.width+uint(p.x)];
    if(v.x==0xFFFFFFFFu)return RtRestirNone();
    return RtRestirAt(asfloat(v.xyz),RTXDI_DecodeNormalizedVectorFromSnorm2x16(v.w),previous?frame.eye_previous.xyz:frame.position.xyz);}
// The surface tests, without the samples: both receivers valid, their normals within RT_RESTIR_NORMAL, the other's depth within
// RT_RESTIR_DEPTH of the expected one.
bool RtRestirSimilar(RtRestirSurface a,RtRestirSurface b,float expected){
    return a.valid && b.valid && dot(a.normal,b.normal)>=RT_RESTIR_NORMAL && abs(expected-b.depth)<=RT_RESTIR_DEPTH*max(expected,b.depth);}
// The pixel's light set (GB3.w, the sets' index) as a reservoir's misc bits (RTXDI's 16 high bits), and back: kept as a similarity key
// (the surface tests' light set) although a miss no longer reads the set since I-0132 R11d (D-0262: Unmet's hemisphere removed).
uint RtRestirSetOf(uint2 p){Texture2D<float4> gb3=ResourceDescriptorHeap[frame.gb3];return min(uint(gb3.Load(int3(p,0)).w*255+0.5),max(frame.sets,1)-1);}
// The reuse's visibility under rt-gi-skip-alpha (I-0144 5e's test tool, step review 9's M1): the alpha-tested slices passed through as
// TraceSurface passes them; without the bit, Occluded (the alpha tests kept).
bool RtRestirOccluded(float3 origin,float3 dir,float far){
    if(!(frame.mode&RT_REFLECT_GI_SKIP_ALPHA))return Occluded(RtMaskViewBits,origin,dir,far);
    RayDesc ray;ray.Origin=origin;ray.Direction=dir;ray.TMin=frame.offset.z;ray.TMax=far;
    RayQuery<RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH> query;
    query.TraceRayInline(scene,frame.materials!=0?RAY_FLAG_NONE:RAY_FLAG_FORCE_OPAQUE,RtMaskViewBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if(RtAnswers(record,RtMaskViewBits) && !(record.flags&RT_RECORD_ALPHA))query.CommitNonOpaqueTriangleHit();}
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT;}
// Whether `s` sees the point `position` (the rays' view mask, the alpha-tested slices as the GI's ray treats them: kept by their
// alpha test, passed through under rt-gi-skip-alpha), the ray stopping short of it by 1 % of the distance, at least 2 cm (the
// sample lies on its triangle).
bool RtRestirSees(RtRestirSurface s,float3 position){
    const float3 d=position-s.origin;const float l=length(d);
    const float far=l-max(0.02,0.01*l);
    return !(far>frame.offset.z) || !RtRestirOccluded(s.origin,d/l,far);}
// The target without its visibility: luminance(L) × cos θ at `s`'s receiver.
float RtRestirUnseen(RtRestirSurface s,RTXDI_GIReservoir r){
    const float3 d=r.position-s.origin;const float l=length(d);
    return l>0?RTXDI_Luminance(max(r.radiance,0))*saturate(dot(s.normal,d/l)):0;}
// The reconnection's Jacobian of r's sample from `from`'s receiver to `to`'s (RTXDI_CalculateJacobian: the solid angles' ratio), and the
// window that makes a shift valid.
float RtRestirJacobian(RtRestirSurface to,RtRestirSurface from,RTXDI_GIReservoir r){return RTXDI_CalculateJacobian(to.origin,from.origin,r.position,r.normal);}
bool RtRestirValid(float j){return (frame.restir.z&RT_RESTIR_WIDE)!=0?j>=0.1 && j<=10:j>=0.5 && j<=2;}
// Whether domain `l` could have produced the sample `y` seen from `q`: the shift from l to q valid, y above l's horizon with light,
// and seen from l (one ray).
bool RtRestirSupports(RtRestirSurface l,RtRestirSurface q,RTXDI_GIReservoir y){
    return RtRestirValid(RtRestirJacobian(q,l,y)) && RtRestirUnseen(l,y)>0 && RtRestirSees(l,y.position);}
// A candidate's weight into q's stream (p̂_q × J, its W and M applied by RTXDI_CombineGIReservoirs), with the target it had there; 0
// for an invalid shift or a sample q does not see.
float3 RtFinite(float3 x){return all(isfinite(x))?max(x,0):0;}   // not CacheSample's clamp: the estimate `gi`'s, unbounded
// The second bias series (RESULT « R7d »): a miss's radiance is its receiver's (the forward sky fogged from it, else nothing since
// I-0132 R11d, D-0262: R7d's region cubes and set hemisphere removed), so a reused miss takes q's own along the direction from q to the sample (a point RT_REFLECT_FAR
// away): the integrand q's, whoever traced it.
float3 RtRestirMissRadiance(RtRestirSurface q,float3 position){   // a reused miss's (GiRay has the canonical miss's own copy, the same form and the same frame.sky_diffuse factor: change both)
    const float3 d=normalize(position-q.origin);float3 radiance=0;
    if(!(frame.mode&RT_REFLECT_SKY_WITNESS) && (frame.mode&RT_REFLECT_GI_NO_SKY))return 0;
    RayDesc ray;ray.Origin=q.origin;ray.Direction=d;ray.TMin=frame.offset.z;ray.TMax=1.0e5;
    if(frame.mode&RT_REFLECT_SKY_WITNESS){const bool composed=SkyRadiance(ray,q.depth,2*frame.jitter.w/frame.position.w,radiance);return RT_SKY_WITNESS_GI*SkyWitnessColour(composed);}   // I-0144 tranche 2 step 4 (a diagnostic, off by default): GiRay's class colour, the same x RT_SKY_WITNESS_GI
    SkyRadiance(ray,q.depth,2*frame.jitter.w/frame.position.w,radiance);   // I-0132 R11d: else nothing (no stand-in)
    radiance*=frame.sky_diffuse.x;   // I-0144 tranche 2 (a test tool, off by default): GiRay's factor, the same
    return RtFinite(radiance);}
#define RT_RESTIR_SET(misc) (((misc)>>16)&0xFFu)   // a reservoir's misc bits: its receiver's light set, whether its sample is a miss
#define RT_RESTIR_MISS(misc) ((((misc)>>24)&1u)!=0)
float RtRestirCandidate(RtRestirSurface q,RtRestirSurface from,inout RTXDI_GIReservoir r,bool miss,out float target){
    target=0;if(!RTXDI_IsValidGIReservoir(r) || !(r.weightSum>0))return 0;
    // The cheap tests first (the review's L2): the shift, q's horizon, its visibility, then a miss's radiance at q, the luminance.
    const float j=RtRestirJacobian(q,from,r);if(!RtRestirValid(j))return 0;
    if(!(dot(q.normal,r.position-q.origin)>0) || !RtRestirSees(q,r.position))return 0;
    if(miss)r.radiance=RtRestirMissRadiance(q,r.position);
    const float u=RtRestirUnseen(q,r);if(!(u>0))return 0;
    target=u;return u*j;}
RTXDI_ReservoirBufferParameters RtRestirBuffers(){RTXDI_ReservoirBufferParameters b;b.reservoirBlockRowPitch=frame.restir.x;b.reservoirArrayPitch=frame.restir.y;b.pad1=0;b.pad2=0;return b;}
// The pixel's receiver this frame (the light passes' position, GB0's normal), invalid where it has none or nothing is traced.
RtRestirSurface RtRestirPixel(uint2 p){
    float3 eye;float r;
    if(!(frame.mode&RT_REFLECT_TRACED) || !frame.materials || !PixelSurface(p,eye,r))return RtRestirNone();
    Texture2D<float4> gb0=ResourceDescriptorHeap[frame.gb0];
    return RtRestirAt(frame.position.xyz+eye*r,normalize(gb0.Load(int3(p,0)).xyz*2-1),frame.position.xyz);}
// The GI's ray (GiRay, `gi`'s) as the initial sample: its second vertex (the hit's position and geometric normal, toward the ray's
// origin; a miss a point RT_REFLECT_FAR along the ray facing back), the radiance it sends toward the pixel, its pdf cos θ / π.
RTXDI_GIReservoir RtRestirInitial(uint2 p,RtRestirSurface s,out bool miss,uint salt){
    float3 dir,radiance,hit,geometric;float t;
    const uint met=GiRay(p,s.origin,s.depth,s.normal,dir,radiance,t,hit,geometric,salt);
    const float pdf=saturate(dot(dir,s.normal))*0.31830989;
    miss=met==RT_MET_NOTHING;
    if(met==RT_MET_SURFACE)return RTXDI_MakeGIReservoir(hit,geometric,RtFinite(radiance),pdf);
    return RTXDI_MakeGIReservoir(s.origin+dir*(miss || !(t>0)?RT_REFLECT_FAR:t),-dir,RtFinite(radiance),pdf);}
// The stream's end: W = Σ / (Z × p̂_q(y)) (RTXDI_FinalizeGIResampling's form), 0 without a target or a domain.
void RtRestirFinish(inout RTXDI_GIReservoir r,float target,float z){RTXDI_FinalizeGIResampling(r,1,target*z);}
// I-0132 R11b: the body shared by the pixel shader and the ray generation build (gi_temporal_ser).
void GiTemporal(uint2 p){
    if(any(p>=uint2(frame.width,frame.height)))return;   // the step review's L3: the root UAVs are not bounds-checked
    const RtRestirSurface s=RtRestirPixel(p);
    gi_surfaces[RtRestirHalf(false)+p.y*frame.width+p.x]=s.valid?uint4(asuint(s.position),RTXDI_EncodeNormalizedVectorToSnorm2x16(s.normal)):uint4(0xFFFFFFFFu,0,0,0);
    RTXDI_GIReservoir r=RTXDI_EmptyGIReservoir();
    const uint set=RtRestirSetOf(p);
    bool miss=false;
    if(s.valid){
        // I-0132 R12g: the GI's paths a pixel (GiPaths, 1 off the PT level and by default) as the canonical domain's candidates, each its own
        // salt, streamed by RIS (Talbot et al. 2005; connaissance générale): the first combined as before (taken, its target the chosen one),
        // each other one taken in proportion to its weight (one of no weight never taken, its M counted, as the temporal candidate's). Their
        // M (1 each) all the canonical domain's in Z below. One path: R8d's form exactly.
        const uint paths=GiPaths();RTXDI_RandomSamplerState pick=RTXDI_InitRandomSampler(p,frame.seed,3);
        uint canonical=0;float3 estimate=0;float chosen=0;
        [loop]for(uint j=0;j<paths;++j){bool met_miss=false;const RTXDI_GIReservoir initial=RtRestirInitial(p,s,met_miss,GiSalt(j));
            canonical+=initial.M;estimate+=initial.radiance;
            // The canonical samples (each its own ray's first surface: seen, no ray).
            const float target=RtRestirUnseen(s,initial);
            if(j==0){RTXDI_CombineGIReservoirs(r,initial,0.5,target);chosen=target;miss=met_miss;}
            else if(target*initial.weightSum>0){if(RTXDI_CombineGIReservoirs(r,initial,RTXDI_GetNextRandom(pick),target)){chosen=target;miss=met_miss;}}
            else r.M+=initial.M;}
        // I-0128 R8d: the rays' estimate, L (the cosine pdf cancels cos θ / π; R12g: the paths' mean), for gi_shade's decorrelated pixels.
        if(RT_RESTIR_SHARE(frame.restir.z)>0)gi_surfaces[2*frame.restir.w+p.y*frame.width+p.x]=uint4(asuint(estimate/float(paths)),0);
        if((frame.restir.z&(RT_RESTIR_TEMPORAL|RT_RESTIR_HISTORY))==(RT_RESTIR_TEMPORAL|RT_RESTIR_HISTORY)){
            // Last frame's domain at the camera's reprojection of the pixel's depth (nrd_signal's formula without the Velo rows: they are not
            // drawn yet on RR's frames), its depth from the last frame's eye expected there.
            Texture2D<float> depth=ResourceDescriptorHeap[frame.depth];
            const float2 uv=(float2(p)+0.5)/float2(frame.width,frame.height);
            const float4 h=uv.x*frame.current_to_previous[0]+uv.y*frame.current_to_previous[1]+depth.Load(int3(p,0))*frame.current_to_previous[2]+frame.current_to_previous[3];
            const float2 at=h.xy/h.w*float2(frame.width,frame.height)-0.5;
            int2 last_at=all(isfinite(at))?int2(round(at)):int2(-1,-1);   // off screen: no surface
            // I-0128 R8d: permuted (RTXDI_ApplyPermutationSampling, one offset a frame); where that moves it off screen, the reprojected
            // pixel itself (the step review's L2: no border band without history; a choice by position alone, so no bias).
            if((frame.restir.z&RT_RESTIR_PERMUTE)!=0 && all(isfinite(at))){int2 permuted=last_at;
                RTXDI_ApplyPermutationSampling(permuted,uint(RtRandom2(uint2(0,0),frame.seed,RT_RESTIR_SALT).x*16));
                if(all(permuted>=0) && all(permuted<int2(frame.width,frame.height)))last_at=permuted;}
            const RtRestirSurface t=RtRestirStored(last_at,true);
            uint last_set=0;RTXDI_GIReservoir last=RTXDI_EmptyGIReservoir();
            if(RtRestirSimilar(s,t,length(s.position-frame.eye_previous.xyz)))last=RTXDI_LoadGIReservoir(RtRestirBuffers(),uint2(last_at),1,last_set);
            if(RtRestirSimilar(s,t,length(s.position-frame.eye_previous.xyz)) && RT_RESTIR_SET(last_set)==set){
                // I-0132 R12g (its step review's M2): the cap in frames, so times the GI's paths a pixel (each frame's canonical M), or
                // 4 paths' history would hold two frames and Ultra barely differ from Low on a still view; Z takes the same capped M.
                const uint cap=RT_RESTIR_CAP(frame.restir.z);last.M=min(last.M,(cap?cap:RT_RESTIR_HISTORY_MAX)*paths);
                RTXDI_RandomSamplerState rng=RTXDI_InitRandomSampler(p,frame.seed,1);
                float target;const float weight=RtRestirCandidate(s,t,last,RT_RESTIR_MISS(last_set),target);
                // The step review's L2: a candidate of no weight never taken (its M counted, as RTXDI's combination counts it).
                bool took=false;if(weight>0)took=RTXDI_CombineGIReservoirs(r,last,RTXDI_GetNextRandom(rng),weight);else r.M+=last.M;
                if(took){chosen=target;miss=RT_RESTIR_MISS(last_set);}
                // Z: the canonical domain always (the chosen sample is seen from q); last frame's when it could have produced the chosen one.
                const bool supports=took || RtRestirSupports(t,s,r);
                RtRestirFinish(r,chosen,canonical+(supports?last.M:0));}
            else RtRestirFinish(r,chosen,canonical);}
        else RtRestirFinish(r,chosen,canonical);}
    RTXDI_StoreGIReservoir(r,(set<<16)|(miss?1u<<24:0u),RtRestirBuffers(),p,0);
}
[RootSignature(ReflectRoot)]
void gi_temporal(Out i){GiTemporal(uint2(i.position.xy));}
[RootSignature(ReflectRoot)]
void gi_spatial(Out i){
    const uint2 p=uint2(i.position.xy);
    if(any(p>=uint2(frame.width,frame.height)))return;
    const RtRestirSurface s=RtRestirStored(int2(p),false);
    uint own_set=0;const RTXDI_GIReservoir own=RTXDI_LoadGIReservoir(RtRestirBuffers(),p,0,own_set);
    RTXDI_GIReservoir r=own;bool miss=RT_RESTIR_MISS(own_set);
    if(s.valid && RTXDI_IsValidGIReservoir(own) && (frame.restir.z&RT_RESTIR_SPATIAL)!=0){
        RTXDI_RandomSamplerState rng=RTXDI_InitRandomSampler(p,frame.seed,2);
        r=RTXDI_EmptyGIReservoir();
        float chosen=RtRestirUnseen(s,own);RTXDI_CombineGIReservoirs(r,own,0.5,chosen);   // its own sample: seen from q by construction
        // The neighbours: random offsets in the disc (a random turn of a golden-angle spiral), kept by the surface tests alone.
        const float turn=RTXDI_GetNextRandom(rng)*6.2831853;
        RtRestirSurface ns[RT_RESTIR_NEIGHBOURS];uint nm[RT_RESTIR_NEIGHBOURS];bool kept[RT_RESTIR_NEIGHBOURS];int took=-1;   // the step review's L3: read once
        [unroll]for(uint k=0;k<RT_RESTIR_NEIGHBOURS;++k){
            const float radius=RT_RESTIR_RADIUS*sqrt((float(k)+RTXDI_GetNextRandom(rng))/float(RT_RESTIR_NEIGHBOURS));const float a=turn+2.39996323*float(k);
            const int2 at=clamp(int2(p)+int2(round(float2(cos(a),sin(a))*radius)),int2(0,0),int2(frame.width,frame.height)-1);
            ns[k]=RtRestirStored(at,false);nm[k]=0;
            uint other_set=0;const RTXDI_GIReservoir other=RTXDI_LoadGIReservoir(RtRestirBuffers(),uint2(at),0,other_set);
            kept[k]=any(at!=int2(p)) && RtRestirSimilar(s,ns[k],s.depth) && RT_RESTIR_SET(other_set)==RT_RESTIR_SET(own_set);
            if(!kept[k])continue;
            nm[k]=other.M;
            RTXDI_GIReservoir shifted=other;float target;const float weight=RtRestirCandidate(s,ns[k],shifted,RT_RESTIR_MISS(other_set),target);
            if(weight>0){if(RTXDI_CombineGIReservoirs(r,shifted,RTXDI_GetNextRandom(rng),weight)){took=int(k);chosen=target;miss=RT_RESTIR_MISS(other_set);}}
            else r.M+=other.M;}   // the step review's L2
        // Z: the canonical domain (the chosen sample is seen from q), the chosen sample's own domain, and each other kept neighbour that
        // could have produced it.
        float z=own.M;
        [unroll]for(uint k=0;k<RT_RESTIR_NEIGHBOURS;++k){if(!kept[k])continue;
            if(int(k)==took || RtRestirSupports(ns[k],s,r))z+=nm[k];}
        RtRestirFinish(r,chosen,z);}
    RTXDI_StoreGIReservoir(r,(RT_RESTIR_SET(own_set)<<16)|(miss?1u<<24:0u),RtRestirBuffers(),p,1);
}
// The final sample's estimate of L at the pixel, L(y) cos θ / π × W (its visibility in the target: seen from q), as `gi` adds it:
// GB2 × (1 − F0) × L.
[RootSignature(ReflectRoot)]
float4 gi_shade(Out i):SV_Target{
    const uint2 p=uint2(i.position.xy);
    if(any(p>=uint2(frame.width,frame.height)))return 0;
    const RtRestirSurface s=RtRestirStored(int2(p),false);
    Texture2D<float4> gb2=ResourceDescriptorHeap[frame.gb2],gb3=ResourceDescriptorHeap[frame.gb3];
    const float3 albedo=gb2.Load(int3(p,0)).rgb;
    float3 l=0;
    // I-0128 R8d: a decorrelated pixel (its own draw, the share RT_RESTIR_SHARE) takes its initial sample's estimate.
    const float share=RT_RESTIR_SHARE(frame.restir.z);
    if(s.valid && any(albedo>0) && share>0 && RtRandom2(p,frame.seed,RT_RESTIR_SALT+1).x<share)l=asfloat(gi_surfaces[2*frame.restir.w+p.y*frame.width+p.x].xyz);
    else if(s.valid && any(albedo>0)){const RTXDI_GIReservoir r=RTXDI_LoadGIReservoir(RtRestirBuffers(),p,1);
        const float3 d=r.position-s.origin;const float len=length(d);
        if(RTXDI_IsValidGIReservoir(r) && r.weightSum>0 && len>0)l=r.radiance*saturate(dot(s.normal,d/len))*0.31830989*r.weightSum;}
    if(!all(isfinite(l)))l=0;
    GiMean(p,l);
    if(!any(albedo>0))return 0;
    const float3 f0=pow(gb3.Load(int3(p,0)).rgb,2);
    return float4(albedo*(1-f0)*l,0);
}
// I-0126 R7b (R7-PLAN §3, SHaRC's integration guide): the cache's update, one path a 5 x 5 block of pixels (the draw's grid, a pixel
// of the block drawn at random each frame, so the screen is covered over frames: the guide's 4 %), from the pixel's surface along a
// cosine direction as the GI's ray, then from each hit along a cosine direction about its shading normal, up to RT_CACHE_BOUNCES hits.
// Each hit's direct light (HitLight's diffuse times its albedo, its specular toward the vertex before it, its emission) is given to
// the vertices before it (SharcUpdateMiss: the vertices' weights their throughputs over their albedos), never to
// its own cell, which SharcUpdateHit inserts with no light of its own (its sample counted): a cell gathers its surface's indirect light
// over its albedo, the ambient HitAmbient reads. The throughput a leg carries: the vertex's albedo × (1 − F0) (Lambert's cosine and
// π cancelled by the cosine draw; the GI pass's own weighting). The last hit (RT_CACHE_BOUNCES) gives its direct light and its
// ambient (HitAmbient: the cache's answer, no baked seed since I-0132 R11d) and is not inserted; SHaRC's resampling ends a path early
// at a filled cell (its cached ambient times the albedo, its direct light given already). A miss gives the forward sky, else nothing
// (R11d: no stand-in); a hit without its records or material ends the path with nothing. The pixel's own surface is not a cell (the
// queries are at the rays' hits). The cells' normal: the hit's geometric one (toward the ray's origin: a wall's two sides apart).
#define RT_CACHE_BLOCK 5u
#define RT_CACHE_BOUNCES 3u
#define RT_CACHE_SALT 0x3000u
[RootSignature(ReflectRoot)]
void cache_update(Out i){
#if SHARC_UPDATE
    const uint2 cell=uint2(i.position.xy);
    const uint2 p=min(cell*RT_CACHE_BLOCK+uint2(RtRandom2(cell,frame.seed,RT_CACHE_SALT)*RT_CACHE_BLOCK),uint2(frame.width,frame.height)-1);
    float3 eye;float r;
    if(!(frame.mode&RT_REFLECT_TRACED) || !frame.materials || !PixelSurface(p,eye,r))return;
    Texture2D<float4> gb0=ResourceDescriptorHeap[frame.gb0];
    const float3 n=normalize(gb0.Load(int3(p,0)).xyz*2-1);
    const SharcParameters s=CacheParameters();SharcState state;SharcInit(state);
    RayDesc ray;ray.Origin=frame.position.xyz+eye*max(r-(frame.offset.x+frame.offset.y*r),0);ray.Direction=Cosine(n,RtRandom2(p,frame.seed,RT_CACHE_SALT+1));
    ray.TMin=frame.offset.z;ray.TMax=1.0e5;
    const float cone=2*frame.jitter.w/frame.position.w;float start=r;
    [loop]for(uint k=0;k<=RT_CACHE_BOUNCES;++k){
        RtSurface h;RtInstanceRow row;float t;
        const uint met=TraceSurface(ray,start,cone,h,row,t);
        if(met==RT_MET_NOTHING){float3 sky=0;if(!(frame.mode&RT_REFLECT_GI_NO_SKY))SkyRadiance(ray,start,cone,sky);
            sky*=frame.sky_diffuse.x;   // I-0144 tranche 2 (a test tool, off by default): the cache's miss sample before CacheSample
            SharcUpdateMiss(s,state,CacheSample(sky));break;}
        if(met!=RT_MET_SURFACE)break;
        float3 direct,glossy;HitLight(h,row,ray.Direction,p,RT_CACHE_SALT+0x400*(k+1),direct,glossy);
        // Its specular too (step review M1): toward the vertex before it, light that vertex receives, whatever the camera.
        const float3 albedo=saturate(h.albedo);   // one albedo for the vertex's light, its ambient, its throughput and demodulation (the fixes' step review L-2)
        const float3 own=albedo*direct+glossy+HitEmission(h);
        // The last hit, or one whose next leg would go past its triangle's horizon (its shading normal tilted: the final review's L1,
        // no cell counted unlit), ends the path: its direct light and its ambient to the vertices before it, no cell of its own.
        const float3 dir=Cosine(h.normal,RtRandom2(p,frame.seed,RT_CACHE_SALT+0x10+k));
        if(k==RT_CACHE_BOUNCES || !(dot(dir,h.geometric)>0)){SharcUpdateMiss(s,state,CacheSample(own+albedo*HitAmbient(h,t)));break;}
        SharcUpdateMiss(s,state,CacheSample(own));
        SharcHitData hit;hit.positionWorld=h.position;hit.normalWorld=h.geometric;hit.materialDemodulation=max(albedo,RT_CACHE_ALBEDO_MIN);
        if(!SharcUpdateHit(s,state,hit,0,RtRandom2(p,frame.seed,RT_CACHE_SALT+2+k).x))break;
        SharcSetThroughput(state,albedo*(1-h.f0));
        start+=t;
        ray.Origin=h.position+h.geometric*(frame.offset.x+frame.offset.y*length(h.position-frame.position.xyz));ray.Direction=dir;}
#endif
}
// R7b: SHaRC's resolve, one thread an entry (kRtCacheEntries / 256 groups): this frame's samples merged into the cells' history
// (RT_CACHE_FRAMES), the cells without a sample for RT_CACHE_STALE frames evicted, the accumulation cleared; with
// RT_REFLECT_CACHE_CLEAR, every entry zeroed instead (the buffers' first frame: SHaRC's guide asks them cleared).
[RootSignature(ReflectRoot)]
[numthreads(256,1,1)]
void cache_resolve(uint3 id:SV_DispatchThreadID){
    if(id.x>=RT_CACHE_ENTRIES)return;
    if(frame.mode&RT_REFLECT_CACHE_CLEAR){cache_keys[id.x]=HASH_GRID_INVALID_HASH_KEY;SharcAccumulationData a;a.data=0;cache_accumulated[id.x]=a;
        SharcPackedData z;z.radianceData=0;z.sampleData=0;z.sampleDataExt=0;cache_resolved[id.x]=z;return;}
    SharcResolveParameters r;r.cameraPositionPrev=frame.previous.xyz;r.accumulationFrameNum=RT_CACHE_FRAMES;r.staleFrameNumMax=RT_CACHE_STALE;r.frameIndex=frame.seed;
    SharcResolveEntry(id.x,CacheParameters(),r);
}
// I-0129 R9a (R9-PLAN §2): the traced probes, one group a request (rt_probes.h): RT_PROBE_RAYS rays, each a uniform direction w
// from a uniform point of the object's box moved along w to where it leaves the box (no ray meets the object itself), its radiance
// L as the GI's ray takes it (HitRadiance unfogged, the cache at the hit; a miss the forward sky, else nothing since I-0132 R11d);
// a ray that meets nothing readable or a triangle's back (the box inside a wall) is not counted. On the
// frames the cache is resolved (a GI frame) only. And one ray a thread toward the
// sun (its cone), from another point of the box, where the frame traces the sun and the request asks it (flags bit 0 clear), a shadowed
// ray counting 0 (no FC_ShadowColor floor since I-0132 R11d). The group's sums go to the results (rt_probes.h's
// RtProbeResult): {L, rays}, {L w red, the sun's visible rays}, {L w green, its traced rays}, {L w blue, 0}
// (I-0144 5e: under the hit witness, blue.w the rays meeting the back of an alpha-tested slice).
// I-0144 tranche 2 step 4 (a diagnostic, off by default): under the witness bit a hit counts 0 and a miss
// its unit class colour (SkyWitnessColour); on such a frame the probes' results are the unit class colours (twice the GI's 0.5) or black where their rays hit, and they are still delivered: the forward rows (characters, props) and the effects take those colours as their ambient.
#define RT_PROBE_RAYS 128u   // rt_probes.h's kRtProbeRays
#define RT_PROBE_SALT 0x4000u
groupshared float4 probe_sums[4][RT_PROBE_RAYS];
float3 ProbeExit(float3 p,float3 w,float3 lo,float3 hi){   // where the ray from p (inside the box) along w leaves it
    const float3 face=select(w>0,hi,lo);float t=1.0e30;
    [unroll]for(uint k=0;k<3;++k)if(abs(w[k])>1e-6)t=min(t,(face[k]-p[k])/w[k]);
    return p+w*max(t,0);}
[RootSignature(ReflectRoot)]
[numthreads(RT_PROBE_RAYS,1,1)]
void probe(uint3 group:SV_GroupID,uint k:SV_GroupIndex){
    ByteAddressBuffer requests=ResourceDescriptorHeap[frame.probe.x];
    const uint at=group.x;
    const float4 a=asfloat(requests.Load4(32*at)),b=asfloat(requests.Load4(32*at+16));
    const float3 lo=min(a.xyz,b.xyz),hi=max(a.xyz,b.xyz),centre=(lo+hi)*0.5;
    const uint2 p=uint2(at,k);
    const float start=length(centre-frame.position.xyz),cone=2*frame.jitter.w/frame.position.w;
    float4 sum=0,red=0,green=0,blue=0;
    const bool traced=(frame.mode&RT_REFLECT_TRACED) && frame.materials && at<frame.probe.z;
    if(traced && (frame.mode&RT_REFLECT_CACHE)){
        const float2 u=RtRandom2(p,frame.seed,RT_PROBE_SALT),v=RtRandom2(p,frame.seed,RT_PROBE_SALT+1);const float z=1-2*u.x,s=sqrt(max(0,1-z*z)),phi=6.2831853*u.y;
        const float3 w=float3(s*cos(phi),z,s*sin(phi));
        RayDesc ray;ray.Origin=ProbeExit(lo+(hi-lo)*float3(v,RtRandom2(p,frame.seed,RT_PROBE_SALT+2).x),w,lo,hi);ray.Direction=w;ray.TMin=frame.offset.z;ray.TMax=1.0e5;
        RtSurface h;RtInstanceRow row;float t;float3 l=0;bool counted=false;
#if RT_PROBE_INSIDE
        // I-0148 H3's variant (rt_reflect_probe_inside, the pipeline EncodeProbes takes under kRtReflectProbeInside, rt-probe-inside.flag or rt-probe-inside-cycle.flag,
        // a test tool; the default probe has none of it): the segment from the start back to the box's centre; its first surface met
        // from behind, when that surface is opaque and not rt_skin's (a rigid instance its transform moves counts: a door, a lift) (the
        // floor's underside, a wall's back: not a skinned instance nor an alpha-tested slice, the probed character's own cape or hair
        // cards), puts the start outside the room the object stands in: the ray is not counted. A static prop's own open or one-sided
        // mesh met from behind is not told apart (a limit).
        bool beyond=false;
        {RayDesc back;back.Origin=ray.Origin;back.Direction=centre-ray.Origin;const float d=length(back.Direction);
            if(d>frame.offset.z){back.Direction/=d;back.TMin=frame.offset.z;back.TMax=d;float tb;
                beyond=TraceSurface(back,start,cone,h,row,tb)==RT_MET_SURFACE && h.back && !h.skinned && !(met_flags&RT_RECORD_ALPHA);}}
        const uint met=beyond?RT_MET_UNREAD:TraceSurface(ray,start,cone,h,row,t);
#else
        const uint met=TraceSurface(ray,start,cone,h,row,t);
#endif
        if((frame.mode&RT_REFLECT_SKY_WITNESS) && (frame.mode&RT_REFLECT_HIT_WITNESS)){   // I-0144 5e's hit witness: a hit its class, a miss 0 (an unread hit not counted)
            if(met==RT_MET_SURFACE)l=h.back?float3(0,0,1):(met_flags&RT_RECORD_ALPHA)?float3(1,0,0):float3(0,1,0);counted=met!=RT_MET_UNREAD;
            if(met==RT_MET_SURFACE && h.back && (met_flags&RT_RECORD_ALPHA))blue.w=1;}   // step review 10's M1: an alpha-tested slice's back counted apart too (a leaf card's back)
        else if(met==RT_MET_SURFACE && !h.back){l=(frame.mode&RT_REFLECT_SKY_WITNESS)?float3(0,0,0):HitRadiance(h,row,w,p,RT_PROBE_SALT+0x10,t);counted=true;}   // I-0144 tranche 2 step 4 (a diagnostic, off by default): a witness frame's hit counts 0, its miss the unit class colour (the group's mean per channel the class's share)
        else if(met==RT_MET_NOTHING){if(frame.mode&RT_REFLECT_SKY_WITNESS){const bool composed=SkyRadiance(ray,start,cone,l);l=SkyWitnessColour(composed);}
            else if(!(frame.mode&RT_REFLECT_GI_NO_SKY)){SkyRadiance(ray,start,cone,l);l*=frame.sky_diffuse.x;}counted=true;}   // I-0144 tranche 2 (a test tool, off by default): the probe's sky x rt-sky-diffuse
        l=RtFinite(l);
        if(counted){sum=float4(l,1);red.xyz=l.r*w;green.xyz=l.g*w;blue.xyz=l.b*w;}}
    // The step review's H1: no sun rays for a request flagged so (rt_probes.h's kRtProbeRequestNoSun). M1: a ray the sun does not reach
    // counts 0, as HitLight's `seen` (I-0132 R11d, D-0262: no FC_ShadowColor floor any more).
    if(traced && (frame.mode&RT_REFLECT_SUN) && !(asuint(b.w)&1u)){float3 toward=frame.sun.xyz;
        if(frame.cone>0)toward=RtConeSample(toward,frame.cone,RtRandom2(p,frame.seed,RT_PROBE_SALT+3));
        const float3 q=lo+(hi-lo)*float3(RtRandom2(p,frame.seed,RT_PROBE_SALT+4),RtRandom2(p,frame.seed,RT_PROBE_SALT+5).x);
        red.w=Occluded(RtMaskSunBits,ProbeExit(q,toward,lo,hi),toward,1.0e5)?0:1;green.w=1;}
    probe_sums[0][k]=sum;probe_sums[1][k]=red;probe_sums[2][k]=green;probe_sums[3][k]=blue;
    GroupMemoryBarrierWithGroupSync();
    [unroll]for(uint step=RT_PROBE_RAYS/2;step>0;step>>=1){
        if(k<step)[unroll]for(uint c=0;c<4;++c)probe_sums[c][k]+=probe_sums[c][k+step];
        GroupMemoryBarrierWithGroupSync();}
    if(k!=0 || at>=frame.probe.z)return;
    RWByteAddressBuffer results=ResourceDescriptorHeap[frame.probe.y];
    [unroll]for(uint c=0;c<4;++c)results.Store4(64*at+16*c,asuint(probe_sums[c][0]));
}
// ---- I-0144 tranche 5 (DESIGN §3 to §6; steps 5a.4 and 5a.5): the traced fog's light volume. fog_light (a sun ray and an ambient ray a cell
// a frame into the history), fog_sky (the open sky's reference radiance), fog_solve (the distance means along each column); fog_apply (above)
// applies them. The cell geometry is rt_fog.h's RtFogCellPoint and RtFogVolumeOf (the tests run those): the volume's own camera rows are the
// frame's (right, up, forward, position, no jitter), the last encoded fog frame's in fog_previous.
float3 FogCellDirection(float2 xy){   // the offset a metre of view depth makes through the continuous cell coordinates xy
    const float2 uv=xy/float2(frame.fog_dims.xy);const float2 ndc=float2(2*uv.x-1,1-2*uv.y);
    return (ndc.x/frame.forward.w)*frame.right.xyz+(ndc.y/frame.position.w)*frame.up.xyz+frame.forward.xyz;}
float3 FogCellPoint(uint3 cell,float3 f){return frame.position.xyz+FogSliceZ(float(cell.z)+f.z)*FogCellDirection(float2(cell.xy)+f.xy);}
// The previous camera's volume coordinates of a world point; false outside it (behind the camera, or not inside [0, 1]^3).
bool FogVolumeOf(float3 world,out float3 uvw){
    const float3 c=world-frame.fog_previous[3].xyz;const float z=dot(c,frame.fog_previous[2].xyz);uvw=0;
    if(!(z>RT_FOG_NEAR*0.5))return false;
    const float2 ndc=float2(dot(c,frame.fog_previous[0].xyz)/z*frame.fog_previous[2].w,dot(c,frame.fog_previous[1].xyz)/z*frame.fog_previous[3].w);
    uvw=float3((ndc.x+1)*0.5,(1-ndc.y)*0.5,FogSliceW(z));
    return all(uvw>=0) && all(uvw<=1);}
// Henyey-Greenstein's phase normalised to a mean of 1 over the sphere (rt_fog.h's RtFogPhase); g is fog_slices.w.
float FogPhase(float c){const float g=frame.fog_slices.w;return (1-g*g)/pow(max(1+g*g-2*g*c,1e-6),1.5);}
float FogHalton(uint index,uint base){float result=0,fraction=1.0/base;for(uint i=index;i>0;i/=base){result+=fraction*float(i%base);fraction/=base;}return result;}
float3 FogFinite(float3 x){return all(isfinite(x))?max(x,0):0;}
// I-0144 tranche 5b.1 (FogLocal's, below; 5b.2's choice in fog_light): one light's term at a point `p` of the medium, `v` the unit vector from the eye:
// RtLocalLight's diffuse with the normal toward the light, gloss 0, no translucency, its distance floored by the light's stop, x Phi(dot(l, v)) / 4.
float3 FogLocalTerm(RtLight light,float3 p,float3 v){
    const float3 to=light.position.xyz-p;const float d=length(to);const float3 l=d>1e-6?to/d:float3(0,1,0);const float stop=RtReflectLightStop(light);
    RtLitSurface s;s.position=d<stop?light.position.xyz-l*stop:p;s.eye=v;s.normal=l;s.gloss=0;s.translucency=0;
    float3 dl,tl,sl;RtLocalLight(light,s,dl,tl,sl);
    return max(dl,0)*FogPhase(dot(l,v))*0.25;}
// The lights a point of the medium takes (FogLocal's and fog_light's ratio): its cell's in the light grid (true), none outside the grid (count 0), the
// whole list without the grid (false, count frame.lights; no-rt-light-grid.flag, as HitLight).
bool FogLightCell(float3 p,out uint first,out uint count){
    const bool cell=LightCell(p,first,count);
    if(!cell && (frame.mode&RT_REFLECT_LIGHT_GRID))count=0;   // outside the grid (or a point not finite)
    return cell;}
// 5b.2: the shadow ratio's history at a cell's centre reprojected (uvw, the previous volume's): fog_light's weighted trilinear over the 8 texels around
// it, each weight times (that texel's count, .y, > 0), renormalised; (ratio, count), (1, 0) without a valid texel.
float2 FogRatioHistory(float3 uvw,uint3 dims){
    Texture3D<float2> history=ResourceDescriptorHeap[frame.fog_ratio.y];
    const float3 coordinate=FogClamp(uvw)*float3(dims)-0.5;const int3 base=int3(floor(coordinate));const float3 t=coordinate-float3(base);
    float weight_sum=0;float2 sum=0;
    [unroll]for(uint corner=0;corner<8;++corner){
        const int3 texel=clamp(base+int3(corner&1u,(corner>>1)&1u,(corner>>2)&1u),int3(0,0,0),int3(dims)-1);
        const float2 value=history.Load(int4(texel,0));
        if(value.y>0 && all(isfinite(value))){const float weight=((corner&1u)?t.x:1-t.x)*(((corner>>1)&1u)?t.y:1-t.y)*(((corner>>2)&1u)?t.z:1-t.z);sum+=value*weight;weight_sum+=weight;}}
    return weight_sum>0?sum/weight_sum:float2(1,0);}
// The sun's visibility along `ray`, the traced sun pass's rule (rt_shadow.hlsl's RtSunFoliage, COPIED here: that file is not touched by the
// fog) with its own card share: each alpha-tested caster (RT_RECORD_ALPHA) answering the sun's mask and kept by its alpha test lets `card` of the light through (fog_medium.x:
// fog_light's 0 by default, D-0348, the cards stop the fog's sun (fog_solve and fog_solve_medium read its V), the sun pass's own value with rt-fog-sun-cards-pass.flag; the integrator's
// medium reference arm passes the same, fog_path.w), any other caster stops it. Its limit: with the sun pass's card share (the integrator's, or the flag) it mirrors probe bits 8 and 32 but
// not rt_shadow.hlsl's test bits 1 (TMin 0.5 m and the pull-back) and 2 (RtOccludedNoAlpha), so a run with those sun-pass test flags gets a fog sun that
// differs from the surfaces'.
float FogSunShare(RayDesc ray,float card){
    RayQuery<RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH> query;
    query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskSunBits,ray);
    float pass=1;
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if(!RtAnswers(record,RtMaskSunBits) || !RtKeeps(record,RtRowOf(rows,query.CandidateInstanceIndex()).scroll,query.CandidatePrimitiveIndex(),
            query.CandidateTriangleBarycentrics(),wrap))continue;
        if((record.flags&RT_RECORD_ALPHA)==0){query.CommitNonOpaqueTriangleHit();continue;}   // a caster that stops it: the search ends
        pass*=card;
        if(pass<0.5/255){pass=0;query.Abort();}}
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT?0:pass;}
// ---- I-0144 tranche 5m (DESIGN-MATTER, the fog's matter; bounded runs' test flags, none changes the default frame): the density factor m of each cell, the noise's and the ground
// layer's, its optical-depth ratio R (fog_solve, fog_apply) and the sun's self-shadow (fog_light).
static const float fog_rotation[27]={RT_FOG_ROT_NUMBERS};   // the octaves' fixed rotations, row-major (rt_fog.h's kRtFogRotNumbers)
// The cell's largest extent at its depth (the noise's LOD): its width or height at the view depth of its centre, or the slice's thickness along the ray.
float FogCellExtent(uint3 cell){
    const float z=FogSliceZ(float(cell.z)+0.5);
    const float width=z*(2.0/float(frame.fog_dims.x))/frame.forward.w,height=z*(2.0/float(frame.fog_dims.y))/frame.position.w;
    const float thickness=(FogSliceZ(float(cell.z)+1)-FogSliceZ(float(cell.z)))*length(FogCellDirection(float2(cell.xy)+0.5));
    return max(max(width,height),thickness);}
// DESIGN-MATTER §1: n in [-1, 1] (mean 0) at the world point `p`: three octaves of the one tileable texture, wavelengths 24 m / 2.7^o (lattice cells), gains 0.5^o, each octave's coordinates
// turned by its fixed rotation and moved by its wind phase (fog_wind, the CPU's), an octave faded out when its lattice cell is not twice the cell's extent `c` (f_o: the far field converges to the
// authored uniform medium; the denominator keeps every octave, so a faded octave lowers the variance and never the mean).
float FogNoiseValue(float3 p,float c){
    Texture3D<float> noise=ResourceDescriptorHeap[frame.fog_noise.x];
    float sum=0,weights=0,lambda=RT_FOG_LAMBDA;
    [unroll]for(uint o=0;o<RT_FOG_OCTAVES;++o){
        const uint b=9*o;const float weight=pow(RT_FOG_GAIN,float(o));
        const float3 q=float3(dot(float3(fog_rotation[b],fog_rotation[b+1],fog_rotation[b+2]),p),dot(float3(fog_rotation[b+3],fog_rotation[b+4],fog_rotation[b+5]),p),dot(float3(fog_rotation[b+6],fog_rotation[b+7],fog_rotation[b+8]),p));
        const float fade=saturate((lambda/c-2)/2);
        if(fade>0)sum+=weight*fade*(2*noise.SampleLevel(wrap,q/(RT_FOG_NOISE_PERIOD*lambda)+frame.fog_wind[o].xyz,0)-1);
        weights+=weight;lambda/=RT_FOG_LACUNARITY;}
    return sum/weights;}
// m_noise = 1 + A n, 1 without RT_FOG_NOISE.
float FogNoiseFactor(float3 p,float c){
    if(!(frame.fog_dims.w&RT_FOG_NOISE))return 1;
    return 1+frame.fog_wind[3].x*FogNoiseValue(p,c);}   // A (0.8, 1.0 with RT_FOG_NOISE_STRONG) is the CPU's, fog_wind[3].x
// D-0339 F5 (rt_fog.h's RtFogDustSigmaOf): the dust's extinction a metre at the world point `p` of a cell of extent `c`: the level x RT_FOG_DUST_SIGMA x the place's closedness (the openness
// `open`, fog_sky's) x max(0, 1 + A n), n one octave of the noise texture at RT_FOG_DUST_LAMBDA, moved by fog_wind[3].yzw, faded out (n 0) where its lattice cell is not twice the cell's extent.
float FogDustSigma(float3 p,float c,float open){
    const float level=FogDustLevel(),closed=saturate((RT_FOG_OPEN_HI-open)/(RT_FOG_OPEN_HI-RT_FOG_OPEN_LO));
    if(level<=0 || closed<=0)return 0;
    if((frame.fog_dims.w&RT_FOG_COVERED) && distance(p,frame.position.xyz)<RT_FOG_DUST_REACH && !FogCovered(p,true))return 0;   // rt-fog-covered: none under the open sky (a ray a cell within the reach)
    Texture3D<float> noise=ResourceDescriptorHeap[frame.fog_noise.x];
    const float fade=saturate((RT_FOG_DUST_LAMBDA/c-2)/2);
    const float n=fade>0?fade*(2*noise.SampleLevel(wrap,p/(RT_FOG_NOISE_PERIOD*RT_FOG_DUST_LAMBDA)+frame.fog_wind[3].yzw,0)-1):0;
    return level*RT_FOG_DUST_SIGMA*closed*max(1+RT_FOG_DUST_A*n,0);}
// DESIGN-MATTER §2: Clear(z), the transmittance DS3's distance term leaves along the column at the view depth z: (a t + 1 - a)^k authored, t^k uniform (FogTransmittance's t and k, without its
// cap-cancelling shortcut), and its optical depth tau(z) = -ln(max(Clear, 1e-6)).
float FogClearOf(float4 e,float z,float horizontal,float full){
    const float k=FogDensityOf();
    const bool uniform_law=(frame.fog_dims.w&RT_FOG_UNIFORM)!=0;
    const float t=uniform_law?max(exp2(-z*full*e.z),1-saturate(e.x)):max(exp2(-max(z*horizontal-e.y,0)*e.z),1-1/max(e.x,1));
    const float c=uniform_law?t:saturate(e.x*t+1-e.x);
    return k==1?c:pow(c,k);}
float FogTauOf(float4 e,float z,float horizontal,float full){return -log(max(FogClearOf(e,z,horizontal,full),1e-6));}
// exp(x) - 1 without the cancellation near 0 (HLSL has no expm1): its Taylor series to x^4 / 24 where |x| < 0.03 (the truncation about x^5 / 120, 7e-9 of x at 0.03, under a float's ulp), exp(x) - 1 beyond
// (the cancellation there costs at most log2(1 / 0.03) = 5 bits of 24). No log: the third review's M1 (Kahan's (u - 1) x / ln u needed an accurate GPU log near u = 1).
float FogExpm1(float x){return abs(x)<0.03?x*(1+x*(0.5+x*(1.0/6+x*(1.0/24)))):exp(x)-1;}
// §3: the sun's share in a cell dimmed by the noise's wisps between it and the sun, relative to the authored medium: exp(-sigma sum_i (m_noise(P + s_i sun) - 1) ds_i), s 1.5, 4.5, 9, 18 m,
// ds 3, 3, 6, 12, sigma the authored medium's extinction a metre at the cell (the slope of tau along the column's view depth over the cell, over the column's length(wdir)); 1 without RT_FOG_NOISE.
// Relative (the RCA of 2026-11-30, DESIGN-MATTER §3): DS3's fog brightness is the authored medium's, its own shadow included in the authors' tuning; the absolute form exp(-sigma sum m ds) took
// it a second time (at Snowfield sigma 0.022 a metre near the camera, the sun's share times 0.59 at m = 1). The relative form keeps the mean to Jensen's excess, about half the exponent's variance
// (under 1 % at Snowfield, more for a short Dist or a density factor), thinner air between the cell and the sun lighting it more; the factor capped at 2.
float FogSelfShadow(uint3 cell,float3 spot){
    if(!(frame.fog_dims.w&RT_FOG_NOISE))return 1;   // no wisps, no relative shadow (the final review's L2: no work)
    const uint set=FogColumnSet(cell.xy);const float4 e=asfloat(fogs.Load4(96*set+32));
    const float3 wdir=FogCellDirection(float2(cell.xy)+0.5);const float horizontal=length(wdir.xz),full=length(wdir);
    const float z0=FogSliceZ(float(cell.z)),z1=FogSliceZ(float(cell.z)+1);
    const float sigma=max(FogTauOf(e,z1,horizontal,full)-FogTauOf(e,z0,horizontal,full),0)/(z1-z0)/full;
    const float c=FogCellExtent(cell);float optical=0;
    const float steps[4]={RT_FOG_SHADOW_STEPS},widths[4]={RT_FOG_SHADOW_WIDTHS};
    [unroll]for(uint i=0;i<4;++i)optical+=(FogNoiseFactor(spot+steps[i]*frame.sun.xyz,c)-1)*widths[i];
    return min(exp(-sigma*optical),2.0);}   // bounded (the step review's M1: unbounded above for a short Dist or a density factor; at Snowfield 0.66 to 1.5)
// The distance down from `origin` to the closest surface of the world's placed instances (RtMaskView; the skinned ones, characters and cloth, passed over) or the water (RtMaskWater), their alpha tests kept, no
// shading: RT_FOG_GROUND_TMAX on a miss. Every triangle is a candidate (RAY_FLAG_FORCE_NON_OPAQUE, as SkyRadiance: the bottom levels are built opaque, so a skinned instance would otherwise stop the ray unseen),
// the ones of a skinned row (its positions are set) passed over, a static row's triangles beyond its records committed (opaque). `lift`: the height the origin stands above the surface it was
// pulled from (FogCellOrigin's, 0 from a cell's centre; FogMistSigma's, its cell's height from the cell's top): the distance returned is the ray's less the lift, at least 0.
// FogGroundRayT: the ray's own distance to that floor, -1 on a miss or a steep face (D-0339 F3 v3's step review M3: the banks need the floor inside a cell, not clamped to its bottom).
float FogGroundRayT(float3 origin,float lift){
    RayDesc ray;ray.Origin=origin;ray.Direction=float3(0,-1,0);ray.TMin=frame.offset.z;ray.TMax=RT_FOG_GROUND_TMAX+lift;
    RayQuery<RAY_FLAG_FORCE_NON_OPAQUE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskViewBits|RtMaskWaterBits,ray);
    while(query.Proceed()){
        const RtInstanceRow row=RtRowOf(rows,query.CandidateInstanceIndex());
        if(row.positions!=RT_NONE)continue;   // a skinned instance (a character, cloth, wind-moved foliage) is not the ground
        if(query.CandidateGeometryIndex()>=row.count){query.CommitNonOpaqueTriangleHit();continue;}   // a static triangle beyond the records (an instance whose contribution names another's): opaque ground, as before FORCE_NON_OPAQUE (the third review's M2)
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if(RtAnswers(record,RtMaskViewBits|RtMaskWaterBits) && RtKeeps(record,row.scroll,query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics(),wrap))query.CommitNonOpaqueTriangleHit();}
    if(query.CommittedStatus()!=COMMITTED_TRIANGLE_HIT)return -1;
    // 2026-11-30 (series i144-gv1, view 8 in primaries: rock and cliff faces in red, green and blue bands, the ray from the air beside a rough face meeting the same face's
    // lower bulges, INFERRED): the closest hit is ground only where its triangle is a floor, |n.y| >= RT_FOG_GROUND_FLOOR (45 degrees); a steeper face reads as a miss,
    // which also hides a floor under it (the step review's M1; passing steep candidates over instead let the ray go on under the terrain and take a back face or a buried
    // ceiling for the floor: the final review's M1; the matter stopped 2026-11-30, the form i144-st1 ran kept). A triangle beyond the records (no record to read it) stays ground.
    const RtInstanceRow hit=RtRowOf(rows,query.CommittedInstanceIndex());
    if(query.CommittedGeometryIndex()<hit.count){
        const RtMaterialRecord record=table[query.CommittedInstanceContributionToHitGroupIndex()+query.CommittedGeometryIndex()];
        if(record.buffer!=RT_NONE){ByteAddressBuffer buffer=ResourceDescriptorHeap[NonUniformResourceIndex(record.buffer)];
            const uint3 i=RtTriangle(buffer,record,query.CommittedPrimitiveIndex());const float3x4 world=query.CommittedObjectToWorld3x4();
            const float3 p0=mul(world,float4(asfloat(buffer.Load3(record.position_offset+i.x*record.position_stride)),1));
            const float3 p1=mul(world,float4(asfloat(buffer.Load3(record.position_offset+i.y*record.position_stride)),1));
            const float3 p2=mul(world,float4(asfloat(buffer.Load3(record.position_offset+i.z*record.position_stride)),1));
            const float3 edge=cross(p1-p0,p2-p0);const float area2=dot(edge,edge);
            if(area2>0 && abs(edge.y)<RT_FOG_GROUND_FLOOR*sqrt(area2))return -1;}}
    return query.CommittedRayT();}
float FogGroundDistance(float3 origin,float lift){const float t=FogGroundRayT(origin,lift);return t<0?RT_FOG_GROUND_TMAX:max(t-lift,0.0);}
// The ground ray's origin (a duplicate of fog_light's hidden-cell test, kept apart from its loop on purpose): false for a cell hidden behind the surface (a surface nearer than the cell's near face). A surface
// inside the cell and nearer than its centre (the centre lies behind it): the origin is the pixel's own surface point pushed off the surface along its geometric normal (ReflectPlaneNormal, turned to the
// eye's side) by `pull` = the shadow rays' pull-back (frame.offset.x + frame.offset.y x distance) + offset.z, at least 0.05 m, and `lift` = pull x max(n.y, 0), the height that push gave: a floor's cell
// reads y = 0 (g at its ceiling, the same from frame to frame), a wall's cell its height above the floor below, a ceiling's or an overhang's the air under it down to the floor. The RCA of 2026-11-30
// (the third review's H1): the earlier origin lifted the point vertically whatever the surface, so a ceiling's or an overhang's point went into the surface and its ray met that surface at once (g = 2.5);
// the normal puts the point in the air the cell holds. Otherwise the cell's centre, no lift. RT_FOG_NO_CULL (a test flag) returns the raw centre, whatever the surface.
bool FogCellOrigin(uint3 cell,out float3 origin,out float lift,out float4 plane){
    origin=FogCellPoint(cell,0.5);lift=0;plane=float4(0,0,0,-1);   // plane.w -1: none
    if(frame.fog_dims.w&RT_FOG_NO_CULL)return true;
    const float2 uv=(float2(cell.xy)+0.5)/float2(frame.fog_dims.xy);
    const uint2 pixel=min(uint2(uv*float2(frame.width,frame.height)),uint2(frame.width-1,frame.height-1));
    float3 eye;float surface_distance;
    if(!PixelSurface(pixel,eye,surface_distance))return true;
    const float surface_depth=surface_distance*dot(eye,frame.forward.xyz);
    if(surface_depth<FogSliceZ(float(cell.z)))return false;
    if(surface_depth<FogSliceZ(float(cell.z)+0.5)){
        Texture2D<float4> gb0=ResourceDescriptorHeap[frame.gb0];
        const float3 surface=frame.position.xyz+eye*surface_distance;
        float3 n=ReflectPlaneNormal(pixel,surface,normalize(gb0.Load(int3(pixel,0)).xyz*2-1));
        if(dot(n,eye)>0)n=-n;   // the side the eye sees
        const float pull=max(frame.offset.x+frame.offset.y*surface_distance+frame.offset.z,0.05);
        origin=surface+n*pull;lift=pull*max(n.y,0.0);plane=float4(n,pull);}   // the surface's normal and the push (FogOnOwnPlane)
    return true;}
// The step review's M2 (2026-11-30): a slope's down ray meets the pixel's own surface pull / n.y below the origin, so y = pull (1 / n.y - n.y) grew with the camera's distance (pull does): a hit on the
// pixel's own plane (within a quarter of the push of it) reads y = 0, as a floor's. `origin` and the ray's distance `t` (y + lift) give the hit; `plane` FogCellOrigin's (w < 0: none).
bool FogOnOwnPlane(float3 origin,float y,float lift,float4 plane){
    if(plane.w<0 || !(y<RT_FOG_GROUND_TMAX))return false;
    return abs(dot(float3(0,-(y+lift),0),plane.xyz)+plane.w)<0.25*plane.w;}   // the hit less the surface point along n: (origin - surface).n = pull, (hit - origin).n = -(y + lift) n.y
// The mist's and the banks' roof test (D-0339, Thomas 2026-12-06 18:06). FogSeen: the surface a froxel column's centre pixel sees (PixelSurface, the column's ray), its view depth and
// its geometric normal turned to the eye (ReflectPlaneNormal, as FogCellOrigin's), read once a column by fog_solve; none for a sky pixel or under RT_FOG_NO_CULL.
struct FogSeen{bool any;float depth;float3 surface;float3 n;};
FogSeen FogSeenOf(uint2 column){
    FogSeen seen;seen.any=false;seen.depth=0;seen.surface=0;seen.n=float3(0,1,0);
    if(frame.fog_dims.w&RT_FOG_NO_CULL)return seen;
    const float2 uv=(float2(column)+0.5)/float2(frame.fog_dims.xy);
    const uint2 pixel=min(uint2(uv*float2(frame.width,frame.height)),uint2(frame.width-1,frame.height-1));
    float3 eye;float surface_distance;
    if(!PixelSurface(pixel,eye,surface_distance))return seen;
    Texture2D<float4> gb0=ResourceDescriptorHeap[frame.gb0];
    seen.surface=frame.position.xyz+eye*surface_distance;seen.depth=surface_distance*dot(eye,frame.forward.xyz);
    seen.n=ReflectPlaneNormal(pixel,seen.surface,normalize(gb0.Load(int3(pixel,0)).xyz*2-1));
    if(dot(seen.n,eye)>0)seen.n=-seen.n;   // the side the eye sees
    seen.any=true;return seen;}
// FogCellCovered: FogCovered (its cut-outs passed over: only opaque surfaces a roof) from a point standing for the cell's air, for a cell the column sees (the surface not nearer than its
// near face; a hidden cell, a sky pixel and RT_FOG_NO_CULL keep FogCellPoint's centre): the centre, raised to the seen point's height when the surface lies in the cell's near half (the
// centre behind it and, on a descending ray, lower: under the ground at a rock's or a wall's foot), then moved, while it is nearer than RT_FOG_COVER_CLEAR to the plane of the seen face
// (its geometric normal n turned to the eye), to RT_FOG_COVER_CLEAR off that plane: along n, or horizontally along n's level part when n points down but is no ceiling's (n.y above
// -RT_FOG_GROUND_FLOOR: a noisy normal on clutter, a vault's or an arch's side), the move then the plane's distance over |n.xz| (at most 1.41 times it). A cell over a floor tests the
// air a metre over the floor, open ground the sky, a floor indoors the room, whatever the distance or the angle; a cell before a wall or a rock a metre in front of it; a cell under a
// ceiling seen from below a metre under it; a cell farther from the plane keeps its point (the centre, raised for the surface's cell). The roof step reviews' RCA: four origins from
// the cell's own geometry failed, each in one case (the centre under the terrain, the floor ray landing on a roof's top, a rock between the centre and the floor, a floor tilted away
// from the camera); what is covered is the part of the cell that is seen. The Road's banks in froxel-column stripes (the final review's H1, run i144-mcr1-road-place hold-2 against
// i144-mc1-road-bank, build-a9l) stayed with every origin, the centre's included (i144-rr1, build-a9p; i144-rr2 with rt-fog-no-cull, build-a9q): a static canopy's cut-out leaves,
// each column's up rays through a hole or a leaf; hence the cut-outs passed over. Limits: the pixel's tangent plane stands for the face, so a cell near a crest, a step or a corner
// tests off a plane the surface leaves; one pixel a column decides, so at a silhouette (a pillar's or a rock's top seen by the centre pixel, the ground far below by the others) the
// column's cells rise to that top and the jittered depth may move the plane from frame to frame; a hidden cell (behind the column's surface) takes the centre's ray, which under the
// terrain meets its underside (covered); a cover nearer than RT_FOG_COVER_CLEAR to the face (a deep overhang, a low branch, a ceiling under a metre over a floor) decides by what lies
// above it; a roof made of a cut-out, or an opaque roof or ceiling whose material is alpha-tested (RT_RECORD_ALPHA marks the programme, not the leaves), is no roof, nor a grate floor above, and a
// cut-out whose texture has not streamed in is opaque until it does; a point reads open when one of the world axes has neither side point under the cover: a level strip of roof far from a
// wall never covers below about 1.06 m across (at 45 degrees to the axes; 1.5 m along one), covers only in bands along its edges up to about 3 m across (2.1 m at 45 degrees), and a
// sloped strip that the side paths meet (a limb rising from its trunk, a narrow stair flight overhead, its underside within 1.5 m of the point on a side of each axis) covers the
// point by its own underside, whatever its width; a point near a broad
// roof's outer edge reads open where neither side of an axis reaches the cover; a side whose path is stopped (a wall, a pillar, a corridor's side, the slope uphill) reads the cover
// above the stop, RT_FOG_COVER_INSET short of it, so a porch, an eave or a gallery along a wall covers next to the wall, and so does a limb over a nook or a corridor when it reaches within
// RT_FOG_COVER_INSET of a wall on each axis (a cover held off the walls, on corbels or past a light-well, reads open there; a trunk under a branch counts as such a wall: the branch
// then covers by the trunk); and so do the stopping surface's own reliefs above it: a cliff or a rough wall leaning out by more than the
// inset anywhere within the reach, a cornice, a sill, a bracket, hold that axis (a cell at such a foot then needs the other axis's cover alone); the side paths pass cut-outs and skinned objects over (a side point beyond an alpha-tested fence or a grate, or inside a
// character, reads what is above it); an uphill side path is stopped beyond a slope of about 42 degrees along an axis, about 70 along a diagonal (the point a metre off the plane, the
// path 1.5 m); the world axes do not move with the camera; a broad opaque limb or leaf cluster over the point and a side point on each axis still covers. A cell whose ray misses pays one ray,
// one whose ray meets a cover three (its side paths stopped within the inset) to nine, whether it ends covered or open (indoors the mist's cells within its reach). Binary, a cell in or out.
bool FogCellCovered(uint3 cell,FogSeen seen){
    float3 origin=FogCellPoint(cell,0.5);
    if(seen.any && seen.depth>=FogSliceZ(float(cell.z))){
        if(seen.depth<FogSliceZ(float(cell.z)+0.5))origin.y=max(origin.y,seen.surface.y);   // the surface in the cell's near half: its centre not under the seen point
        float3 m=seen.n;if(m.y<0 && m.y>-RT_FOG_GROUND_FLOOR){m.y=0;m=dot(m.xz,m.xz)>1e-4?normalize(m):float3(0,1,0);}   // no move down off a face that is no ceiling
        const float off=dot(origin-seen.surface,seen.n),gain=max(dot(m,seen.n),0.5);   // the plane's distance; its growth a metre along m (1, or |n.xz| >= 0.707)
        if(off<RT_FOG_COVER_CLEAR)origin+=m*((RT_FOG_COVER_CLEAR-off)/gain);}
    // a roof spans the point both ways (FogPointRoofed, above: its ray, then a side point on each world axis under a cover)
    return FogPointRoofed(origin);}
// I-0144 12.1 suite 8: FogRoofOf's two values that are no ground ray's distance (below): a cell under a roof; a cell whose roof value fog_solve does not read.
#define RT_FOG_ROOF_COVERED (-2.0)
#define RT_FOG_ROOF_NONE (-3.0)
// The cell's vertical half-extent hv: the largest of its eight corners' heights over its centre (FogMistSigma's, FogBankCell's and FogRoofOf's ground ray from the cell's top).
float FogCellHalfHeight(uint3 cell){
    const float3 p=FogCellPoint(cell,0.5);float hv=0;
    [unroll]for(uint k=0;k<8;++k)hv=max(hv,abs(FogCellPoint(cell,float3(k&1,(k>>1)&1,(k>>2)&1)).y-p.y));
    return hv;}
// D-0339 F3 (rt_fog.h's RtFogMistShape, RtFogMistSigmaOf): the mist's extinction a metre in the cell `cell`: RT_FOG_MIST_SIGMA (x RT_FOG_MIST_STRONG_K strong) x exp(-above / RT_FOG_MIST_H),
// `above` the distance down to the ground from the cell's top (its centre raised by its vertical half-extent hv, the largest of its eight corners' heights over the centre), less 2 hv
// (a floor anywhere in the cell reads 0, a cell above the ground its lowest point's height; a surface above the cell is never its ground: the mist v2 review's H1, M1), whatever the column's
// visible surface (the mist v2, run fm2 at the High Wall: an origin taken from the centre pixel's surface gave each froxel column its own layer, steps along walls' edges), a cell hidden or
// not alike (one ground ray a cell within the reach), RT_FOG_GROUND_TMAX on a miss (nearly none over a drop), x (FLOOR + (1 - FLOOR) smoothstep(LO, HI, n)): n
// two octaves of the noise texture at the cell's centre (RT_FOG_MIST_LAMBDA and a 2.7th of it, the second on the swizzled point, weights 1 and 0.5), the point moved back by the wind
// (RT_FOG_MIST_WIND_X, RT_FOG_MIST_RISE, RT_FOG_MIST_WIND_Z metres a second x the frame's time, kRtFogWindDirection's direction; the second octave 1.6 times faster, the same direction:
// the step review's M1), an octave faded out where its lattice cell is not twice the cell's extent (the far field a uniform layer). The time is the frame's float: a session of many hours
// moves the wisps in steps (a test flag's limit). None where the rays are not traced.
float FogMistSigma(uint3 cell,float roof){
    if(!((frame.mode&RT_REFLECT_TRACED) && frame.materials))return 0;
    const float c=FogCellExtent(cell);const float3 p=FogCellPoint(cell,0.5);
    const float hv=FogCellHalfHeight(cell);   // the cell's vertical half-extent (a few cm to a metre; its depth along the view, up to 7 m, not counted)
    // none under a roof, as the banks (FogBankCell): the validated witness I-0113 gap 2 (Firelink Shrine's dark chair, band 30 to 50) read 52.3 with the mist, 47.5 without
    // (runs i144-wc1-def, -nomist, build-a9g), 46.5 to 49.3 under the earlier roof origins (i144-wc2-def to -wc5-def, builds a9h to a9l); this origin's run on its own build (RESULT). FogCellCovered: one ray a cell within RT_FOG_MIST_REACH, three to nine where that ray meets a cover, before the ground ray
    // 12.1 suite 8: the roof test and the ground ray are FogRoofOf's (`roof`: RT_FOG_ROOF_COVERED, or the ground ray's distance from the cell's top, -1 a miss), traced by fog_roof (one thread a cell) or by fog_solve itself
    if(roof==RT_FOG_ROOF_COVERED)return 0;
    const float hit=roof;
    const float above=hit<0?RT_FOG_GROUND_TMAX:max(hit-2*hv,0.0);   // FogGroundDistance's, from the cell's top less its height: a floor inside the cell met from above
    const float layer=exp(-above/RT_FOG_MIST_H);
    Texture3D<float> noise=ResourceDescriptorHeap[frame.fog_noise.x];
    const float3 wind=float3(RT_FOG_MIST_WIND_X,RT_FOG_MIST_RISE,RT_FOG_MIST_WIND_Z)*frame.time;
    float n=0;
    [unroll]for(uint o=0;o<2;++o){const float lambda=o==0?RT_FOG_MIST_LAMBDA:RT_FOG_MIST_LAMBDA/2.7,weight=o==0?1.0:0.5,fade=saturate((lambda/c-2)/2);
        const float3 q=o==0?p-wind:(p-1.6*wind).zxy;
        if(fade>0)n+=weight*fade*(2*noise.SampleLevel(wrap,q/(RT_FOG_NOISE_PERIOD*lambda),0)-1);}
    n/=1.5;
    const float strong=(frame.fog_dims.w&RT_FOG_MIST_MATTER)==RT_FOG_MIST_STRONG?RT_FOG_MIST_STRONG_K:1.0;   // level 2 alone: under the banks' bits (a level's fade, FogMistOther) the normal law
    return RT_FOG_MIST_SIGMA*strong*layer*(RT_FOG_MIST_FLOOR+(1-RT_FOG_MIST_FLOOR)*smoothstep(RT_FOG_MIST_LO,RT_FOG_MIST_HI,n));}
// D-0339 F3 v3 (rt_fog.h's RtFogBankSigmaOf, its CPU twin over the noise values): the fog banks' extinction a metre at the world point `p`, `above` its height over the ground under its cell (the cell's one
// ground ray, the ground taken flat across the cell and its shadow samples; a miss puts the ground RT_FOG_GROUND_TMAX under the cell's lowest point: no bank there), `c` the noise's LOD extent
// (FogBankExtent), `d` the cell's distance along the ray. The layer: SIGMA x (1 - smoothstep(top - EDGE, top + EDGE, above)) x smoothstep(BREAK_LO, BREAK_HI, nb), its top TOP0 + TOP1 saturate(0.5 + n_low)
// (n_low the noise on the horizontal plane y = LOW_Y at LOW_LAMBDA, drifting at DRIFT_LOW), nb the break-up's two octaves (BREAK_LAMBDA and FINE_LAMBDA, weights 1 and FINE_W, the second swizzled and
// FINE_DRIFT times faster), faded over its last FADE metres to REACH and in from NEAR0 to NEAR1 metres (none through the eye), its edge at least the cell's vertical half-extent `hv` and at most the top. The wisps: WISP_SIGMA x exp(-above / WISP_H) (1 - smoothstep(WISP_TOP - WISP_CAP, WISP_TOP, above)) x smoothstep(WISP_LO, WISP_HI, ns),
// ns two octaves (WISP_LAMBDA and DETAIL_LAMBDA, weights 1 and DETAIL_W) at the point warped by WARP metres (two octaves at WARP_LAMBDA, the second shifted and swizzled; y by WARP_Y of the first), its
// height stretched FLAT times (flat banks, not balls), drifting at DRIFT_WISP while the warp drifts at DRIFT_WARP (so the shapes change as they move), faded over WISP_FADE to WISP_REACH and in from WISP_NEAR0 to WISP_NEAR1 metres (a wisp passing through the eye would veil the whole picture). Every
// octave faded to 0 where its lattice cell is not twice `c` (FogNoiseValue's rule; the wisps' on their lattice squeezed FLAT x (1 + WARP x WARP_GRAD / WARP_LAMBDA), above the warp's measured squeeze): far away the layer keeps its mean, the wisps vanish (no uniform veil). The bold arm (RT_FOG_MIST_BOLD): the top x
// BOLD_TOP, the wisps from BOLD_LO (more of the field turns to wisps: a fuller arm, not a scale alone), both extinctions x BOLD_K. The wind's horizontal direction kRtFogWindDirection's (WIND_X, WIND_Z).
float FogBankNoise(float3 q,float lambda,float c,float squeeze){
    const float fade=saturate((lambda/(squeeze*c)-2)/2);if(!(fade>0))return 0;
    Texture3D<float> noise=ResourceDescriptorHeap[frame.fog_noise.x];
    return fade*(2*noise.SampleLevel(wrap,q/(RT_FOG_NOISE_PERIOD*lambda),0)-1);}
float FogBankSigma(float3 p,float above,float c,float d,float hv){
    const bool bold=(frame.fog_dims.w&RT_FOG_MIST_BOLD)!=0;
    const float3 wind=float3(RT_FOG_BANK_WIND_X,0,RT_FOG_BANK_WIND_Z)*frame.time;
    float layer=0,wisp=0;
    {const float low=FogBankNoise(float3(p.x,RT_FOG_BANK_LOW_Y,p.z)-RT_FOG_BANK_DRIFT_LOW*wind,RT_FOG_BANK_LOW_LAMBDA,c,1.0);
        const float top=(RT_FOG_BANK_TOP0+RT_FOG_BANK_TOP1*saturate(0.5+low))*(bold?RT_FOG_BANK_BOLD_TOP:1.0);
        const float edge=min(max(RT_FOG_BANK_EDGE,hv),top);   // the step review's L5: the top's edge no thinner than the cell's vertical half-extent hv, and at most the top (the column's mass, top, kept)
        const float profile=(1-smoothstep(top-edge,top+edge,above))*saturate((RT_FOG_BANK_REACH-d)/RT_FOG_BANK_FADE)*smoothstep(RT_FOG_BANK_NEAR0,RT_FOG_BANK_NEAR1,d);   // M4: none through the eye
        if(profile>0){const float nb=(FogBankNoise(p-RT_FOG_BANK_DRIFT_BREAK*wind,RT_FOG_BANK_BREAK_LAMBDA,c,1.0)
                +RT_FOG_BANK_FINE_W*FogBankNoise((p-RT_FOG_BANK_FINE_DRIFT*RT_FOG_BANK_DRIFT_BREAK*wind).zxy,RT_FOG_BANK_FINE_LAMBDA,c,1.0))/(1+RT_FOG_BANK_FINE_W);
            layer=RT_FOG_BANK_SIGMA*profile*smoothstep(RT_FOG_BANK_BREAK_LO,RT_FOG_BANK_BREAK_HI,nb);}}
    const float envelope=exp(-above/RT_FOG_BANK_WISP_H)*(1-smoothstep(RT_FOG_BANK_WISP_TOP-RT_FOG_BANK_WISP_CAP,RT_FOG_BANK_WISP_TOP,above))*saturate((RT_FOG_BANK_WISP_REACH-d)/RT_FOG_BANK_WISP_FADE)*smoothstep(RT_FOG_BANK_WISP_NEAR0,RT_FOG_BANK_WISP_NEAR1,d);
    if(envelope>0){const float3 w0=p-RT_FOG_BANK_DRIFT_WARP*wind;
        const float wx=FogBankNoise(w0,RT_FOG_BANK_WARP_LAMBDA,c,1.0),wz=FogBankNoise(w0.zxy+RT_FOG_BANK_WARP_SHIFT,RT_FOG_BANK_WARP_LAMBDA,c,1.0);
        // the step review's M2: the wisps' field is squeezed FLAT times in height and by the warp, about (1 + WARP x WARP_GRAD / WARP_LAMBDA) times (WARP_GRAD the noise's 99th-percentile per-axis
        // gradient a lattice cell, 1.82, its maximum 3.01; the warp's Jacobian measured at 2 million points: spectral norm max 2.59, height row max 2.36, under this 2.88; tranche-6/mist/mist-v3-jac.py): its octaves fade on that lattice
        const float squeeze=RT_FOG_BANK_FLAT*(1+RT_FOG_BANK_WARP*RT_FOG_BANK_WARP_GRAD/RT_FOG_BANK_WARP_LAMBDA);
        float3 q=p+RT_FOG_BANK_WARP*float3(wx,RT_FOG_BANK_WARP_Y*wx,wz)-RT_FOG_BANK_DRIFT_WISP*wind;q.y*=RT_FOG_BANK_FLAT;
        const float ns=(FogBankNoise(q,RT_FOG_BANK_WISP_LAMBDA,c,squeeze)+RT_FOG_BANK_DETAIL_W*FogBankNoise(q.zxy,RT_FOG_BANK_DETAIL_LAMBDA,c,squeeze))/(1+RT_FOG_BANK_DETAIL_W);
        wisp=RT_FOG_BANK_WISP_SIGMA*envelope*smoothstep(bold?RT_FOG_BANK_BOLD_LO:RT_FOG_BANK_WISP_LO,RT_FOG_BANK_WISP_HI,ns);}
    return (layer+wisp)*(bold?RT_FOG_BANK_BOLD_K:1.0);}
// The banks' LOD extent: the cell's width or height at its centre's view depth, or half the slice's thickness along the ray (FogBankCell samples each cell twice along it).
float FogBankExtent(uint3 cell){
    const float z=FogSliceZ(float(cell.z)+0.5);
    const float width=z*(2.0/float(frame.fog_dims.x))/frame.forward.w,height=z*(2.0/float(frame.fog_dims.y))/frame.position.w;
    const float thickness=(FogSliceZ(float(cell.z)+1)-FogSliceZ(float(cell.z)))*length(FogCellDirection(float2(cell.xy)+0.5));
    return max(max(width,height),0.5*thickness);}
// The droplets' phase (two Henyey-Greenstein lobes, G1 forward with the weight LOBE, G2 back), normalised to a mean of 1 as FogPhase.
float FogBankPhase(float c){
    const float g1=RT_FOG_BANK_G1,g2=RT_FOG_BANK_G2;
    return RT_FOG_BANK_LOBE*(1-g1*g1)/pow(max(1+g1*g1-2*g1*c,1e-6),1.5)+(1-RT_FOG_BANK_LOBE)*(1-g2*g2)/pow(max(1+g2*g2-2*g2*c,1e-6),1.5);}
// fog_solve's cell of the banks: rgb the light the banks scatter (RT_FOG_BANK_ALBEDO x J_b, J_b = col0 x S x exp(-tau_sun) x FogBankPhase / FogPhase + A x (1 - UP_K + UP_K exp(-tau_up)) + the local lights,
// S and A the cell's traced sun share and ambient (fog_light's, both with FogPhase), tau_sun the banks' optical depth toward the sun over RT_FOG_BANK_SHADOW_STEPS (widths SHADOW_WIDTHS; no sun, no
// shadow), tau_up the same straight up over UP_STEPS: a bank's top lit, its inside and underside dimmer), a its extinction a metre (the mean of two points at a quarter and three quarters of the cell's
// depth, its centre's column), times the place's openness share (outdoors only: none below RT_FOG_OPEN_LO, whole above RT_FOG_OPEN_HI, the dust's bounds the other way round; none in a cell under a roof, FogCellCovered, tested where the extinction is positive). `shade` false (a cell
// not counted): the extinction alone. None where the rays are not traced.
// The banks' ground under a cell: the floor's height from the cell's top's ground ray `hit` (the step review's M3: also inside the cell; a miss or a steep face, hit < 0: RT_FOG_GROUND_TMAX under its lowest point).
float FogBankBase(float3 p,float hv,float hit){return hit<0?p.y-hv-RT_FOG_GROUND_TMAX:p.y+hv-hit;}
// The banks' extinction a metre in a cell: the mean of two points at a quarter and three quarters of its depth, times the place's openness share (FogBankCell's, FogRoofOf's gate of the roof test).
float FogBankCellSigma(uint3 cell,float outdoors,float base,float c,float d,float hv){
    const float3 p0=FogCellPoint(cell,float3(0.5,0.5,0.25)),p1=FogCellPoint(cell,float3(0.5,0.5,0.75));
    return outdoors*0.5*(FogBankSigma(p0,max(p0.y-base,0),c,d,hv)+FogBankSigma(p1,max(p1.y-base,0),c,d,hv));}
// `known` (the roof step review's M1): the cell's extinction FogRoofOf already computed in this kernel (fog_solve's own path, the same inputs), negative when not computed.
// I-0149 T7 (DESIGN-T7 §6 point 1, lane A's): FogBankCell in two parts, for the medium on the paths' legs. FogBankCellParts: the cell's extinction a metre `sigma` and, where FogBankCell
// marches (`lit`: traced, outdoors, not under a roof, sigma > 0, `shade`), the banks' sun factor exp(-w tau_sun) and up factor 1 - UP_K + UP_K exp(-w tau_up); elsewhere both 1
// (fog_solve_medium's build: marched in every traced, outdoors, counted cell within the banks' reach, without banks too; a covered cell from its own ground ray (FogRoofOf's),
// its sun factor alone, its up factor 1 (its sky behind its cover); `lit` where shade and the cell's own drawn extinction, 0 under a roof, > 0). FogBankCompose:
// FogBankCell's float4 from them, FogBankCompose(FogBankCellParts(...), ...) (the same expressions, a pure rearrangement: the default programmes compile to the same operations, Compare-I144DxilOps.py at the split).
struct FogBankParts{float sigma;float sun;float up;bool lit;};
FogBankParts FogBankCellParts(uint3 cell,float sun_part,float open,bool shade,float roof,float known){
    FogBankParts parts;parts.sigma=0;parts.sun=1;parts.up=1;parts.lit=false;
    if(!((frame.mode&RT_REFLECT_TRACED) && frame.materials))return parts;
    // the place's openness is fog_sky's one value at the eye (the step review's L2): from an open court banks may form under a near arch, from a doorway none on the open ground outside
    const float outdoors=saturate((open-RT_FOG_OPEN_LO)/(RT_FOG_OPEN_HI-RT_FOG_OPEN_LO));if(!(outdoors>0))return parts;
    // 12.1 suite 8: `roof` FogRoofOf's: a cell under a roof holds no bank, whatever its extinction (before suite 8 the test ran after the extinction, where it was positive: the same cells)
#if !RT_FOG_PATH_MEDIUM_WRITE
    if(roof==RT_FOG_ROOF_COVERED)return parts;
#endif
    const float3 p=FogCellPoint(cell,0.5);
    const float hv=FogCellHalfHeight(cell);   // FogMistSigma's vertical half-extent
#if RT_FOG_PATH_MEDIUM_WRITE
    const bool covered=roof==RT_FOG_ROOF_COVERED;
    float base=FogBankBase(p,hv,roof);   // a covered cell's set after the shade gate below
#else
    const float base=FogBankBase(p,hv,roof);   // the ground ray's distance from the cell's top (FogRoofOf's, -1 a miss)
#endif
    const float c=FogBankExtent(cell),d=distance(p,frame.position.xyz);
#if RT_FOG_PATH_MEDIUM_WRITE
    const float sigma=covered?0.0:(known>=0?known:FogBankCellSigma(cell,outdoors,base,c,d,hv));   // a covered cell holds no bank (the third review's L1: not computed)
#else
    const float sigma=known>=0?known:FogBankCellSigma(cell,outdoors,base,c,d,hv);
#endif
    // the mist by place's runs (i144-mp5, Lothric Castle's hall and Ariandel's chapel: a great hall reads open at the eye, its banks drawn indoors): none under a roof (FogCellCovered: an opaque static
    // surface (no cut-out) within RT_FOG_COVER_REACH above the cell's seen air and over a side point on each world axis, not a sky's; a wind-moved canopy is no roof), tested only where the banks have matter (the roof step review's M3).
    // A named limit (its M4): the sun's self-shadow samples (tau_sun) do not take the test, a cell beside a porch darkened by banks not drawn under it
#if RT_FOG_PATH_MEDIUM_WRITE
    // I-0149 T7 (DESIGN-T7 §6 point 1, the step review's M1): fog_solve_medium marches the factors in every counted cell the banks reach, a cell under a roof or with no
    // bank extinction included (its own sigma 0, nothing drawn: `lit` false, FogBankCompose's float4 unchanged), so the paths' trilinear taps see the banks' shadow beyond them.
    // A covered cell (the second review's H1): the march from its own ground ray (FogRoofOf's), its sentinel no ground; its sun samples take no roof test (the named limit above)
    if(sigma>0)parts.sigma=sigma;
    if(!shade)return parts;
    if(covered)base=FogBankBase(p,hv,FogGroundRayT(p+float3(0,hv,0),2*hv));
#else
    if(!(sigma>0))return parts;
    parts.sigma=sigma;
    if(!shade)return parts;
#endif
    float tau_sun=0,tau_up=0;
    const float sun_steps[3]={RT_FOG_BANK_SHADOW_STEPS},sun_widths[3]={RT_FOG_BANK_SHADOW_WIDTHS},up_steps[2]={RT_FOG_BANK_UP_STEPS},up_widths[2]={RT_FOG_BANK_UP_WIDTHS};
    if(sun_part>0){[unroll]for(uint i=0;i<3;++i){const float3 q=p+sun_steps[i]*frame.sun.xyz;tau_sun+=FogBankSigma(q,max(q.y-base,0),c,d,hv)*sun_widths[i];}}
#if RT_FOG_PATH_MEDIUM_WRITE
    if(!covered)   // the third review's M1: a covered cell's sky is behind its cover, no bank overhead dims its ambient: its up factor 1 (the fourth review's L1: not marched)
#endif
    [unroll]for(uint i=0;i<2;++i){const float3 q=p+float3(0,up_steps[i],0);tau_up+=FogBankSigma(q,max(q.y-base,0),c,d,hv)*up_widths[i];}
    const float weight=outdoors*(1-FogMistOther());   // the place level's fade (the step review's M3): the banks' self-shadow at the density fog_solve draws them, (1 - FogMistOther()) of it
    parts.sun=exp(-weight*tau_sun);parts.up=1-RT_FOG_BANK_UP_K+RT_FOG_BANK_UP_K*exp(-weight*tau_up);
#if RT_FOG_PATH_MEDIUM_WRITE
    parts.lit=parts.sigma>0;   // drawn only where FogBankCell draws
#else
    parts.lit=true;
#endif
    return parts;}
float4 FogBankCompose(FogBankParts parts,float3 v,float sun_part,float3 ambient,float3 local,float3 col0){
    if(!parts.lit)return float4(0,0,0,parts.sigma);
    const float cosine=dot(frame.sun.xyz,v);
    const float3 j=col0*sun_part*parts.sun*(FogBankPhase(cosine)/max(FogPhase(cosine),1e-6))+ambient*parts.up+local;
    return float4(RT_FOG_BANK_ALBEDO*FogFinite(j),parts.sigma);}
// I-0144 12.1 suite 8 (the roof test one thread a cell): a cell's roof test and ground ray for the mist and the banks, FogRoofOf: RT_FOG_ROOF_COVERED when the roof test
// (FogCellCovered) ran and found a cover, else the ground ray's distance from the cell's top (FogGroundRayT, -1 a miss), RT_FOG_ROOF_NONE where fog_solve reads neither. The same
// predicates as fog_solve's calls: the banks (FogBankOn) within RT_FOG_BANK_REACH along the ray, outdoors (`open`, fog_sky's openness), the roof test only where their extinction
// is positive; the mist within RT_FOG_MIST_REACH, alone or (the place level's fade) with a share (FogMistOther), its roof test before its ground ray. A cover zeroes both media
// (the banks' extinction need not be known then), so one value serves both, and the fade's two media share one ground ray and one roof test. None where the rays are not traced.
// `bank_sigma`: the banks' extinction where FogRoofOf computed it (outdoors, within reach; FogBankCell's `known`), else -1.
float FogRoofOf(uint3 cell,FogSeen seen,float open,out float bank_sigma){
    bank_sigma=-1;
    if(!((frame.mode&RT_REFLECT_TRACED) && frame.materials) || !FogMistOn())return RT_FOG_ROOF_NONE;
    const float full=length(FogCellDirection(float2(cell.xy)+0.5)),along=0.5*(FogSliceZ(cell.z)+FogSliceZ(cell.z+1))*full;   // fog_solve's `along`
    const bool bank=FogBankOn() && along<RT_FOG_BANK_REACH,mist=along<RT_FOG_MIST_REACH && (!FogBankOn() || FogMistOther()>0);
    if(!bank && !mist)return RT_FOG_ROOF_NONE;
    const float3 p=FogCellPoint(cell,0.5);const float hv=FogCellHalfHeight(cell);
    float hit=RT_FOG_ROOF_NONE;bool tested=false;
    if(bank){const float outdoors=saturate((open-RT_FOG_OPEN_LO)/(RT_FOG_OPEN_HI-RT_FOG_OPEN_LO));
        if(outdoors>0){hit=FogGroundRayT(p+float3(0,hv,0),2*hv);
            bank_sigma=FogBankCellSigma(cell,outdoors,FogBankBase(p,hv,hit),FogBankExtent(cell),distance(p,frame.position.xyz),hv);
            if(bank_sigma>0){tested=true;if(FogCellCovered(cell,seen))return RT_FOG_ROOF_COVERED;}}}
    if(mist){if(!tested && FogCellCovered(cell,seen))return RT_FOG_ROOF_COVERED;
        if(hit==RT_FOG_ROOF_NONE)hit=FogGroundRayT(p+float3(0,hv,0),2*hv);}
    return hit;}
// fog_roof (play's default with the mist since 12.1 suite 9; no-rt-fog-roof-cells.flag, a bounded run's test tool, the per-ray test): FogRoofOf for every cell, one thread a cell (Dispatch(W / 4, H / 4, D / 4)), after fog_sky (the openness) and before
// fog_solve, which reads the value (veil.x, an R32_FLOAT volume's UAV, the veil's record's spare lane in the fog's frames) in place of tracing it along its column. Each group's
// sixteen columns read their seen surface (FogSeenOf) once a group, into group memory (16 groups along a column's 64 slices: 16 reads a column, fog_solve's one; the roof step review's L2).
groupshared FogSeen roof_seen[16];
// rt-fog-roof-check.flag (the roof step review's M3/M4): fog_solve's own value `mine` against fog_roof's `read` for one cell, into the sky buffer's counters (RT_FOG_ROOF_CHECK_BYTE).
uint FogRoofKind(float roof){return roof>=0?0u:roof==-1?1u:roof==RT_FOG_ROOF_COVERED?2u:roof==RT_FOG_ROOF_NONE?3u:4u;}
void FogRoofCheck(float mine,float read){
    RWByteAddressBuffer sky=ResourceDescriptorHeap[frame.fog_misc.x];uint was;
    sky.InterlockedAdd(RT_FOG_ROOF_CHECK_BYTE,1,was);
    if(asuint(mine)!=asuint(read)){sky.InterlockedAdd(RT_FOG_ROOF_CHECK_BYTE+4,1,was);
        if(FogRoofKind(mine)!=FogRoofKind(read))sky.InterlockedAdd(RT_FOG_ROOF_CHECK_BYTE+8,1,was);
        else if(mine>=0)sky.InterlockedMax(RT_FOG_ROOF_CHECK_BYTE+12,asuint(abs(mine-read)),was);}}
[RootSignature(ReflectRoot)]
[numthreads(4,4,4)]
void fog_roof(uint3 id:SV_DispatchThreadID,uint3 local:SV_GroupThreadID){
    const uint3 dims=uint3(frame.fog_dims.xy,RT_FOG_SLICES);
    if(local.z==0)roof_seen[local.y*4+local.x]=FogSeenOf(min(id.xy,dims.xy-1));
    GroupMemoryBarrierWithGroupSync();
    if(any(id>=dims))return;
    RWByteAddressBuffer sky=ResourceDescriptorHeap[frame.fog_misc.x];RWTexture3D<float> roofs=ResourceDescriptorHeap[frame.veil.x];
    float bank_sigma;roofs[id]=FogRoofOf(id,roof_seen[local.y*4+local.x],FogOpenRead(asfloat(sky.Load(RT_FOG_OPEN_BYTE))),bank_sigma);}
// DESIGN-MATTER §1: one thread a cell (Dispatch(W / 4, H / 4, D / 4)) before fog_light, with RT_FOG_NOISE or RT_FOG_GROUND: m = clamp(m_noise g, 0, 4) at the cell's centre, into fog_matter.x
// (R16_FLOAT, no history). g (RT_FOG_GROUND): one ray straight down from the centre (from the visible surface's own point pushed along its normal, where that surface lies inside the cell nearer than the centre; 0 on that surface's own plane), y its distance to the closest surface below, a face steeper than 45 degrees read as a miss (FogGroundDistance; 12 m on a miss),
// g = clamp(exp(-(y - 1) / H), 1, 2.5), H = 1 / ln 2.5 (the layer's top 1 m, 2026-11-30), faded to 1 between
// 80 and 160 m of view depth; none (g 1) for a cell beyond 160 m or hidden behind a surface.
[RootSignature(ReflectRoot)]
[numthreads(4,4,4)]
void fog_density(uint3 id:SV_DispatchThreadID){
    const uint3 dims=uint3(frame.fog_dims.xy,RT_FOG_SLICES);
    if(any(id>=dims))return;
    RWTexture3D<float> density=ResourceDescriptorHeap[frame.fog_matter.x];
    const float3 centre=FogCellPoint(id,0.5);
    float g=1;
    if((frame.fog_dims.w&RT_FOG_GROUND) && (frame.mode&RT_REFLECT_TRACED) && frame.materials){
        const float z=FogSliceZ(float(id.z)+0.5);
        float3 origin;float lift;float4 plane;
        if(z<RT_FOG_GROUND_FADE1 && FogCellOrigin(id,origin,lift,plane)){
            float y=FogGroundDistance(origin,lift);if(FogOnOwnPlane(origin,y,lift,plane))y=0;
            g=clamp(exp(-(y-RT_FOG_GROUND_EYE)/RT_FOG_GROUND_SCALE),RT_FOG_GROUND_LOW,RT_FOG_GROUND_HIGH);
            g=lerp(g,1,saturate((z-RT_FOG_GROUND_FADE0)/(RT_FOG_GROUND_FADE1-RT_FOG_GROUND_FADE0)));}}
    density[id]=clamp(FogNoiseFactor(centre,FogCellExtent(id))*g,0,RT_FOG_M_MAX);}
// §4: one thread a cell (Dispatch(W / 4, H / 4, D / 4)). Its sample point is a jittered point of the cell (Halton's 2, 3, 5 on the frame's seed
// plus a fixed per-cell offset); from it one ray toward the sun (S = the share x Phi / 4) and one in a uniform direction (the ambient A, the hit's
// radiance as the probes take it, the open sky on a miss, x Phi); a back-face hit voids the sample. The history: the cell's centre reprojected
// into the previous volume, read as a manual trilinear over the 8 texels around it, each weight multiplied by (that texel's count > 0) and
// renormalised by their sum, the previous count the same weighted mean (no valid neighbour: count 0; rt_fog.h's RtFogHistoryOf): a running mean
// of at most N samples: value = lerp(previous, sample, 1 / n), n = min(n_previous + 1, N). The hidden cells (step 5a.6, §4 point 2): the depth at the
// pixel under the sample point; a surface nearer than the cell's near face hides the cell this frame (its reprojected history, the count minus one,
// at least 0, no ray); a surface inside the cell, nearer than the sample point, pulls the point to the surface's near side by the shadow rays'
// pull-back (frame.offset.x + frame.offset.y x distance); RT_FOG_NO_CULL (rt-fog-no-cull.flag) traces them all.
// The reset (fog_dims.w) drops the history; a cell the rate skips, hides, or whose sample is void keeps its reprojected history.
[RootSignature(ReflectRoot)]
[numthreads(4,4,4)]
void fog_light(uint3 id:SV_DispatchThreadID){
    const uint3 dims=uint3(frame.fog_dims.xy,RT_FOG_SLICES);
    if(any(id>=dims))return;
    RWTexture3D<float4> light=ResourceDescriptorHeap[frame.fog.x];RWTexture3D<float> count=ResourceDescriptorHeap[frame.fog.z];
    const uint2 pix=uint2(id.x+dims.x*id.z,id.y);   // the random pixel
    const uint history_n=max(frame.fog_misc.y,1u),rate=max(frame.fog_misc.z,1u);
    // 5b.2: the local lights' shadow ratio (RT_FOG_LOCAL without RT_FOG_LOCAL_UNSHADOWED): its history (ratio, count) and this frame's visibility (-1: none drawn).
    const bool shadow=(frame.fog_dims.w&RT_FOG_LOCAL)!=0 && (frame.fog_dims.w&RT_FOG_LOCAL_UNSHADOWED)==0;float2 ratio_previous=float2(1,0);float seen=-1;
    // The history at the cell's centre.
    float4 previous=0;float previous_n=0;
    if(!(frame.fog_dims.w&RT_FOG_RESET)){float3 uvw;
        if(FogVolumeOf(FogCellPoint(id,0.5),uvw)){
            Texture3D<float4> history=ResourceDescriptorHeap[frame.fog.y];Texture3D<float> history_count=ResourceDescriptorHeap[frame.fog.w];
            const float3 coordinate=FogClamp(uvw)*float3(dims)-0.5;const int3 base=int3(floor(coordinate));const float3 t=coordinate-float3(base);
            float weight_sum=0;float4 value_sum=0;float count_sum=0;
            [unroll]for(uint corner=0;corner<8;++corner){
                const int3 texel=clamp(base+int3(corner&1u,(corner>>1)&1u,(corner>>2)&1u),int3(0,0,0),int3(dims)-1);
                const float texel_count=round(history_count.Load(int4(texel,0))*255);
                if(texel_count>0){const float weight=((corner&1u)?t.x:1-t.x)*(((corner>>1)&1u)?t.y:1-t.y)*(((corner>>2)&1u)?t.z:1-t.z);
                    const float4 value=history.Load(int4(texel,0));
                    if(all(isfinite(value))){value_sum+=value*weight;count_sum+=texel_count*weight;weight_sum+=weight;}}}
            if(weight_sum>0){previous=value_sum/weight_sum;previous_n=count_sum/weight_sum;}
            if(shadow)ratio_previous=FogRatioHistory(uvw,dims);}}
    float4 drawn=0;bool have=false,hidden=false;
    if((frame.mode&RT_REFLECT_TRACED) && frame.materials && (id.x+id.y+id.z+frame.seed)%rate==0){
        const uint index=frame.seed&63u;
        const float3 f=frac(float3(FogHalton(index,2),FogHalton(index,3),FogHalton(index,5))+float3(RtRandom2(pix,0,RT_FOG_SALT+0x20),RtRandom2(pix,0,RT_FOG_SALT+0x21).x));
        float3 spot=FogCellPoint(id,f);
        // The hidden cells (step 5a.6): the pixel under the sample point and its surface's view depth against the cell's near face and the point's own.
        if(!(frame.fog_dims.w&RT_FOG_NO_CULL)){
            const float2 uv=(float2(id.xy)+f.xy)/float2(frame.fog_dims.xy);
            const uint2 pixel=min(uint2(uv*float2(frame.width,frame.height)),uint2(frame.width-1,frame.height-1));
            float3 eye;float surface_distance;
            if(PixelSurface(pixel,eye,surface_distance)){
                const float surface_depth=surface_distance*dot(eye,frame.forward.xyz);   // the surface's view depth (the cell's z)
                if(surface_depth<FogSliceZ(float(id.z)))hidden=true;
                else if(surface_depth<FogSliceZ(float(id.z)+f.z)){
                    const float3 direction=FogCellDirection(float2(id.xy)+f.xy);   // the point at view depth z is position + z x direction
                    const float distance_to_surface=surface_depth*length(direction);
                    spot=frame.position.xyz+direction*surface_depth-normalize(direction)*(frame.offset.x+frame.offset.y*distance_to_surface);}}}
        if(!hidden){
        const float3 v=normalize(spot-frame.position.xyz);
        // The sun (5a.4).
        float sun=0;
        if(frame.mode&RT_REFLECT_SUN){
            float3 toward=frame.sun.xyz;if(frame.cone>0)toward=RtConeSample(toward,frame.cone,RtRandom2(pix,frame.seed,RT_FOG_SALT));
            RayDesc ray;ray.Origin=spot;ray.Direction=toward;ray.TMin=frame.offset.z;ray.TMax=1.0e5;
            sun=FogSunShare(ray,frame.fog_medium.x)*FogPhase(dot(frame.sun.xyz,v))*0.25;
            if((frame.fog_dims.w&RT_FOG_SELF_SHADOW) && sun>0)sun*=FogSelfShadow(id,spot);}   // I-0144 tranche 5m: the medium between the cell and the sun
        // The ambient (5a.5): the hit's radiance (HitRadiance, unfogged, the cache's answer at it), the open sky on a miss, nothing for an unreadable hit.
        float3 ambient=0;bool voided=false;
        {const float2 u=RtRandom2(pix,frame.seed,RT_FOG_SALT+1);const float z=1-2*u.x,s=sqrt(max(0,1-z*z)),phi=6.2831853*u.y;const float3 w=float3(s*cos(phi),z,s*sin(phi));
            RayDesc ray;ray.Origin=spot;ray.Direction=w;ray.TMin=frame.offset.z;ray.TMax=1.0e5;
            const float start=length(spot-frame.position.xyz),cone=2*frame.jitter.w/frame.position.w;
            RtSurface h;RtInstanceRow row;float t;float3 l=0;
            const uint met=TraceSurface(ray,start,cone,h,row,t);
            if(met==RT_MET_SURFACE){if(h.back)voided=true;else l=HitRadiance(h,row,w,pix,RT_FOG_SALT+0x10,t);}
            else if(met==RT_MET_NOTHING && !(frame.mode&RT_REFLECT_GI_NO_SKY)){SkyRadiance(ray,start,cone,l);l*=frame.sky_diffuse.x;}
            ambient=min(FogFinite(l),RT_CACHE_SAMPLE_MAX)*FogPhase(dot(w,v));}
        // 5b.2: one light picked in proportion to its unshadowed term's luminance at the cell's centre (FogLocalTerm over FogLightCell's lights there: the
        // point, the lights and the eye vector fog_solve's FogLocal sums, so that the ratio is taken over the quantity it scales; the step review's L1),
        // RIS as HitLight; its draws apart from every other draw of the pass by their pixel word (pix.y + (k + 1) x dims.y: every other draw here takes
        // pix, whose y is below dims.y: the three input words differ, and the hash is a bijection of them, so no draw repeats another's input), salt RT_FOG_SALT + 0x30 (the second step review's M1: a salt
        // or a seed offset alone does not keep the words apart); its shadow ray from the sample point (the cell's
        // spread) as HitLight's (RtLightShadowMask, stopping short of the light by RtReflectLightStop): seen 1 or 0. The ratio's mean of the picks is the
        // shadowed sum over the unshadowed one. No light lit at the centre: none drawn.
        if(shadow && !voided){const float3 centre=FogCellPoint(id,0.5),v_centre=normalize(centre-frame.position.xyz);
            uint first=0,lit_count=0;const bool cell=FogLightCell(centre,first,lit_count);float sum=0;uint pick=0;
            for(uint j=0;j<lit_count;++j){const uint k=cell?light_grid.Load(4*(first+j)):j;
                const float target=dot(FogLocalTerm(lights[k],centre,v_centre),float3(0.2126,0.7152,0.0722));if(!(target>0))continue;
                sum+=target;if(RtRandom2(uint2(pix.x,pix.y+(k+1)*dims.y),frame.seed,RT_FOG_SALT+0x30).x*sum<target)pick=k;}
            if(sum>0){const float3 to=lights[pick].position.xyz-spot;const float d=length(to);const float stop=RtReflectLightStop(lights[pick]);
                seen=d>stop && Occluded(RtLightShadowMask(lights[pick]),spot,to/d,d-stop)?0:1;}}
        if(!voided){drawn=float4(ambient,sun);have=true;}}}
    float4 value=previous;float n=previous_n;
    if(have){n=min(previous_n+1,float(history_n));value=lerp(previous,drawn,1/n);}
    else if(hidden)n=max(previous_n-1,0.0);
    light[id]=n>0?value:float4(0,0,0,0);count[id]=n/255.0;
    // 5b.2: the ratio's running mean of at most fog_ratio.z (8) picks, its count apart (a cell whose lights were all dark keeps its history); a hidden cell
    // keeps it with its count minus one, as the light's; (1, 0) once its count is 0.
    if(shadow){float2 r=ratio_previous;
        if(seen>=0){r.y=min(r.y+1,float(max(frame.fog_ratio.z,1u)));r.x=lerp(r.x,seen,1/r.y);}
        else if(hidden)r.y=max(r.y-1,0.0);
        RWTexture3D<float2> ratio=ResourceDescriptorHeap[frame.fog_ratio.x];ratio[id]=r.y>0?r:float2(1,0);}
}
// §5.3: the open sky's reference radiance, one group of 64 threads: SkyRadiance from the camera's position along the 64 Fibonacci directions of the
// upper hemisphere (rt_fog.h's RtFogSkyDirection) x frame.sky_diffuse.x, sky_ref = 0.5 x their mean (the lower hemisphere black), smoothed by
// 1 / RT_FOG_SKY_SMOOTH into the buffer's first 16 bytes (xyz, w = 1 once written; the first value taken as is); with the medium, the openness (RT_FOG_OPEN_BYTE) and the medium's Col0 (RT_FOG_MEDIUM_COL0_BYTE).
groupshared float3 fog_sky_sums[RT_FOG_SKY_DIRECTIONS];groupshared uint fog_sky_open[RT_FOG_SKY_DIRECTIONS];groupshared float4 fog_sky_col0[RT_FOG_SKY_DIRECTIONS];
[RootSignature(ReflectRoot)]
[numthreads(RT_FOG_SKY_DIRECTIONS,1,1)]
void fog_sky(uint k:SV_GroupIndex){
    float3 l=0;uint open=1;   // D-0339 F5: the ray leaves the place (no surface of the view before the sky; 1 where the rays are not traced: no dust)
    if((frame.mode&RT_REFLECT_TRACED) && frame.materials){
        const float y=(k+0.5)/RT_FOG_SKY_DIRECTIONS,r=sqrt(1-y*y),phi=k*2.399963229728653;
        RayDesc ray;ray.Origin=frame.position.xyz;ray.Direction=float3(r*cos(phi),y,r*sin(phi));ray.TMin=frame.offset.z;ray.TMax=1.0e5;
        if(SkyRadiance(ray,0,2*frame.jitter.w/frame.position.w,l))l=FogFinite(l)*frame.sky_diffuse.x;else l=0;
        // D-0339 F5: open where the ray meets no surface the view keeps before the sky (SkyRadiance traces the forward instances alone, the sky's: it finds the
        // sky through the walls and ceilings of an interior, so its answer cannot say whether the place is closed; i144-fs1 read 1 at every sample).
        if(frame.fog_dims.w&(RT_FOG_DUST_MASK|RT_FOG_MOTES)){
        RayQuery<RAY_FLAG_NONE> walls;walls.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskViewBits,ray);
        while(walls.Proceed()){if(walls.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
            const RtMaterialRecord record=table[walls.CandidateInstanceContributionToHitGroupIndex()+walls.CandidateGeometryIndex()];
            if(RtAnswers(record,RtMaskViewBits) && RtKeeps(record,RtRowOf(rows,walls.CandidateInstanceIndex()).scroll,walls.CandidatePrimitiveIndex(),
                walls.CandidateTriangleBarycentrics(),wrap))walls.CommitNonOpaqueTriangleHit();}
        open=walls.CommittedStatus()!=COMMITTED_TRIANGLE_HIT || (walls.CommittedInstanceID()&RT_INSTANCE_SKY)!=0?1u:0u;}}
    // D-0339 F3's RCA: the medium's Col0 (FogMediumCol0), with the dust, the mist or the grains: the mean Col0 of the surfaces at the centres of fog_place's grid (RT_FOG_PLACE_X x
    // RT_FOG_PLACE_Y over the view), each a pixel with a surface (depth below 1) of a known set; smoothed by 1 / RT_FOG_SKY_SMOOTH, taken whole on its first write and on a cut, kept on a frame without one.
    const bool medium=FogMediumOn() || (frame.fog_dims.w&RT_FOG_MOTES)!=0;float4 col0_sum=0;
    if(medium){Texture2D<float> depth=ResourceDescriptorHeap[frame.depth];Texture2D<float4> gb3=ResourceDescriptorHeap[frame.gb3];
        for(uint i=k;i<RT_FOG_PLACE_X*RT_FOG_PLACE_Y;i+=RT_FOG_SKY_DIRECTIONS){
            const uint2 p=min(uint2((float2(i%RT_FOG_PLACE_X,i/RT_FOG_PLACE_X)+0.5)/float2(RT_FOG_PLACE_X,RT_FOG_PLACE_Y)*float2(frame.width,frame.height)),uint2(frame.width-1,frame.height-1));
            if(depth.Load(int3(p,0))<1){const uint set=uint(int(gb3.Load(int3(p,0)).w*255));
                if(set<frame.sets){const float3 c=SetRow(set,4).rgb;if(all(isfinite(c)))col0_sum+=float4(c,1);}}}}
    fog_sky_sums[k]=l;fog_sky_open[k]=open;fog_sky_col0[k]=col0_sum;
    GroupMemoryBarrierWithGroupSync();
    if(k!=0)return;
    float3 mean=0;for(uint i=0;i<RT_FOG_SKY_DIRECTIONS;++i)mean+=fog_sky_sums[i];
    const float3 now=0.5*mean/RT_FOG_SKY_DIRECTIONS;
    RWByteAddressBuffer sky=ResourceDescriptorHeap[frame.fog_misc.x];
    const float4 old=asfloat(sky.Load4(0));
    if(frame.fog_dims.w&(RT_FOG_DUST_MASK|RT_FOG_MOTES)){   // D-0339 F5: the place's openness, smoothed as the sky, only with the dust or the motes (the step review's M2);
        // taken whole on the first write and on a cut (RT_FOG_RESET, the step review's L2: no fading in over 16 frames after a warp)
        uint misses=0;for(uint m=0;m<RT_FOG_SKY_DIRECTIONS;++m)misses+=fog_sky_open[m];
        const float open_now=float(misses)/RT_FOG_SKY_DIRECTIONS,stored=asfloat(sky.Load(RT_FOG_OPEN_BYTE));   // stored 1 + the openness: below 1 unwritten (the fix review's L1: the sky's flag is not the openness's)
        sky.Store(RT_FOG_OPEN_BYTE,asuint(1+(stored>=1 && stored<=2 && !(frame.fog_dims.w&RT_FOG_RESET)?lerp(stored-1,open_now,1.0/RT_FOG_SKY_SMOOTH):open_now)));}
    sky.Store4(0,asuint(float4(old.w>0.5 && all(isfinite(old.xyz))?lerp(old.xyz,now,1.0/RT_FOG_SKY_SMOOTH):now,1)));
    if(medium){float4 total=0;for(uint c=0;c<RT_FOG_SKY_DIRECTIONS;++c)total+=fog_sky_col0[c];
        const float4 stored=asfloat(sky.Load4(RT_FOG_MEDIUM_COL0_BYTE));const bool written=stored.w>0.5 && all(isfinite(stored.xyz)) && !(frame.fog_dims.w&RT_FOG_RESET);
        const float3 mean_col0=total.xyz/max(total.w,1.0),next=written?lerp(stored.xyz,mean_col0,1.0/RT_FOG_SKY_SMOOTH):mean_col0;
        if(total.w>0 && all(isfinite(next)))sky.Store4(RT_FOG_MEDIUM_COL0_BYTE,asuint(float4(next,1)));   // never a non-finite value (the second step review's L1)
        else if(frame.fog_dims.w&RT_FOG_RESET)sky.Store(RT_FOG_MEDIUM_COL0_BYTE+12,0);}   // a cut without a sample: the value of before not kept
    else if(frame.fog_dims.w&RT_FOG_RESET)sky.Store(RT_FOG_MEDIUM_COL0_BYTE+12,0);   // a cut with the medium off: no value from before it when the medium comes on (L2)
}
// I-0144 12.1 step 3 (M2, RT_FOG_PLACE): the place's reference light, one group of 64 threads after fog_solve (the means back in their read state): the distance and height
// means at the centres of an RT_FOG_PLACE_X x RT_FOG_PLACE_Y grid of the view's pixels, each sampled as fog_apply samples a pixel (FogPixel's ray and distance, the far plane's
// without a surface; the slice of its view depth, FogClamp), each weighted by its fog's share of the picture, FogEval's terms (FogAmounts with the pixel's record, fog_apply's):
// d (1 - h) for the distance mean, h for the height mean, each plus RT_FOG_PLACE_FLOOR; a sample whose traced fog the player does not see weighs the floor alone: no surface (the
// opaque sky's forward rows are drawn over it where a sky model has a 0x1F row that frame: a depth-1 pixel no row covers (no sky model, one not yet streamed) is still
// fogged by fog_apply but not weighed, a named limit (the second step review's M1); under the test tool rt-fog-veil-sky.flag fog_veil fogs the sky's pixels, not weighed here) and a sky instance's surface
// (FogSkySurface, fog_apply's own test). 12.1, Farron's doorway (i144-d35): the area mean of before let the dark walls of an interior, where the fog hardly shows, set the
// reference of the fog seen through its doorway, which came out bright and cyan. So the reference is the light where the fog is seen; for one record, at steady state and with
// these weights, the view's fog sums to the record's authored colour (sum over the samples of w rho J = FogCol sum of w, the albedo bound, the reference's 1e-6, the floor and the 32 x 18 sampling apart). A view
// without fog falls back to the area mean. The grid spans the view whatever its aspect, its spacing then unequal on the two axes (the step review's L2). Smoothed with weight fog_misc.w (the CPU's 1 - exp(-dt / 1 s)) into the sky buffer's bytes 16 (distance) and
// 32 (height), the flag word at byte 48 1 once written; the first value, and the value of a frame that resets the volume's history (RT_FOG_RESET: a cut), taken as is. A sample whose
// distance or height mean is not finite is left out on its own (the final review's M1), the mean over the finite ones, their count at byte 56; a frame with none (or a non-finite mean) writes
// nothing, counted at byte 52 (native_rt_fog_reference's place_missed), and on a cut clears the flag (no value from before the cut kept: FogEval then takes D-0320's pair).
groupshared float4 fog_place_d[64],fog_place_h[64];groupshared float2 fog_place_w[64];groupshared uint fog_place_n[64];
[RootSignature(ReflectRoot)]
[numthreads(64,1,1)]
void fog_place(uint k:SV_GroupIndex){
    float4 sum_d=0,sum_h=0;float2 sum_w=0;uint finite=0;
    Texture3D<float4> means_d=ResourceDescriptorHeap[frame.fog_mean.z];Texture3D<float4> means_h=ResourceDescriptorHeap[frame.fog_mean.w];
    Texture2D<float4> gb3=ResourceDescriptorHeap[frame.gb3];
    for(uint i=k;i<RT_FOG_PLACE_X*RT_FOG_PLACE_Y;i+=64){
        const uint2 p=min(uint2((float2(i%RT_FOG_PLACE_X,i/RT_FOG_PLACE_X)+0.5)/float2(RT_FOG_PLACE_X,RT_FOG_PLACE_Y)*float2(frame.width,frame.height)),uint2(frame.width-1,frame.height-1));
        float3 eye;float r;const bool surface=FogPixel(p,eye,r);
        const float3 at=frame.position.xyz+eye*r;
        const float2 ndc=float2((p.x+0.5)*frame.jitter.z*2-1,1-(p.y+0.5)*frame.jitter.w*2)-frame.jitter.xy;
        const float slice=RT_FOG_SLICES*FogSliceW(dot(at-frame.position.xyz,frame.forward.xyz));
        const float3 at_volume=FogClamp(float3((ndc.x+1)*0.5,(1-ndc.y)*0.5,(slice-0.5)/RT_FOG_SLICES));
        const float4 md=means_d.SampleLevel(wrap,at_volume,0),mh=means_h.SampleLevel(wrap,at_volume,0);
        const uint set=uint(int(gb3.Load(int3(p,0)).w*255));float4 fog[6];[unroll]for(uint q=0;q<6;++q)fog[q]=asfloat(fogs.Load4(96*set+16*q));   // fog_apply's record
        // the step review's M1: no surface (the opaque sky's forward rows drawn over fog_apply's fog) and a sky instance's surface (fog_apply's own) show no traced fog: the floor alone
        const float2 amounts=surface && !FogSkySurface(eye,r)?FogAmounts(at,r,fog,at_volume):float2(0,0);
        const float wd=amounts.x*(1-amounts.y)+RT_FOG_PLACE_FLOOR,wh=amounts.y+RT_FOG_PLACE_FLOOR;
        if(all(isfinite(md)) && all(isfinite(mh)) && isfinite(wd) && isfinite(wh)){sum_d+=md*wd;sum_h+=mh*wh;sum_w+=float2(wd,wh);++finite;}}
    fog_place_d[k]=sum_d;fog_place_h[k]=sum_h;fog_place_w[k]=sum_w;fog_place_n[k]=finite;
    GroupMemoryBarrierWithGroupSync();
    if(k!=0)return;
    float4 d=0,h=0;float2 w=0;uint n=0;for(uint j=0;j<64;++j){d+=fog_place_d[j];h+=fog_place_h[j];w+=fog_place_w[j];n+=fog_place_n[j];}
    d/=max(w.x,1e-30);h/=max(w.y,1e-30);   // n > 0 gives w >= n RT_FOG_PLACE_FLOOR
    RWByteAddressBuffer sky=ResourceDescriptorHeap[frame.fog_misc.x];sky.Store(RT_FOG_PLACE_SAMPLES_BYTE,n);
    if(n==0 || !all(isfinite(d)) || !all(isfinite(h))){sky.Store(RT_FOG_PLACE_MISSED_BYTE,sky.Load(RT_FOG_PLACE_MISSED_BYTE)+1);   // the final review's M1: counted
        if(frame.fog_dims.w&RT_FOG_RESET)sky.Store(RT_FOG_PLACE_WRITTEN_BYTE,0);return;}   // a cut's rejected mean: the value before the cut not kept (the second step review's L2)
    const bool written=asfloat(sky.Load(RT_FOG_PLACE_WRITTEN_BYTE))>0.5 && !(frame.fog_dims.w&RT_FOG_RESET);const float weight=saturate(asfloat(frame.fog_misc.w));
    const float4 old_d=asfloat(sky.Load4(RT_FOG_PLACE_D_BYTE)),old_h=asfloat(sky.Load4(RT_FOG_PLACE_H_BYTE));
    sky.Store4(RT_FOG_PLACE_D_BYTE,asuint(written?lerp(old_d,d,weight):d));sky.Store4(RT_FOG_PLACE_H_BYTE,asuint(written?lerp(old_h,h,weight):h));sky.Store(RT_FOG_PLACE_WRITTEN_BYTE,asuint(1.0));
}
// §6: the means along each column, one thread a column (Dispatch(W / 8, H / 8, 1)), front to back over the slices: the light (this frame's, through
// fog.y and fog.w) of each counted cell weighted by the share of the column's record whose fog lies in it (the closed form's difference between
// its two faces, rt_fog.h's RtFogSolve), texel j holding the mean up to the cell's far face: fog_mean.x the distance means (weight wd_j, the distance
// term's transmittance difference) and fog_mean.y the height means (weight wh_j = max(h(y_(j+1)) - h(y_j), 0), plus h(y_0) for cell 0: the part of the
// path where the height ramp grows; step 5a.6). The column's record is the set of the pixel at its centre (set 0 without a surface there).
float FogTransmittance(float4 e,float z,float horizontal,float full){
    const float k=FogDensityOf();
    const bool uniform_law=(frame.fog_dims.w&RT_FOG_UNIFORM)!=0;
    const float t=uniform_law?max(exp2(-z*full*e.z),1-saturate(e.x)):max(exp2(-max(z*horizontal-e.y,0)*e.z),1-1/max(e.x,1));
    // The density (k != 1): the medium fog_apply composites, 1 - d' = (1 - d)^k. Under the uniform law 1 - d is t itself; under the authored law
    // 1 - d = a t + 1 - a (the cap a scales the shape t, so it cancels from the weights at k = 1 alone): its k-th power, not t's (the final review's M1).
    // I-0144 tranche 5d (DESIGN-SHAFTS §1): with the near medium the full transmittance is (a t + 1 - a) T_near(z |wdir|), then ^k (fog_apply's amount: the same product); n 0 or the uniform law: the line below, unchanged.
    if(FogNearOn()){const float tt=saturate(e.x*t+1-e.x)*FogNearTransmittance(e,z*full);return k==1?tt:pow(tt,k);}
    return k==1?t:pow(uniform_law?t:saturate(e.x*t+1-e.x),k);}
// The height ramp at the height y: RtForwardFog's expression (the record's row 3: x, y the base, z the slope, w the camera's height at its build), denser by FogDense.
float FogRamp(float4 height,float y){return FogDense(saturate(saturate((y-frame.position.y+height.w-height.y)*height.z)*height.x));}
// I-0144 tranche 5b.1 (PLAN-5B, RT_FOG_LOCAL, rt-fog-local.flag): the local lights' light a point `p` of the medium receives, unshadowed (5b.2's shadow
// ratio multiplies it in fog_solve), `v` the unit vector from the eye to it: the sum of FogLocalTerm (above: RtLocalLight's diffuse with the normal
// toward the light, gloss 0, no translucency, its distance floored by the light's stop, x Phi(dot(l, v)) / 4, the sun's convention in fog_light: a
// small white sphere's mean cosine, S = share x Phi / 4 against Col0 / 4 in the reference) over FogLightCell's lights (the point's cell in the light
// grid, 256 x 128 x 256 m about the camera; none outside it, a named limit; without the grid, no-rt-light-grid.flag, the whole list as HitLight, that
// test tool's choice, the step review's L3). Finite, at most 6e4: a storage guard alone (the means are R16G16B16A16_FLOAT, whose largest value is
// 65504; the term nears it only within millimetres of a light's stop; the step review's M2: no lower clamp).
float3 FogLocal(float3 p,float3 v){
    uint first=0,count=0;const bool cell=FogLightCell(p,first,count);
    float3 sum=0;
    for(uint j=0;j<count;++j)sum+=FogLocalTerm(lights[cell?light_grid.Load(4*(first+j)):j],p,v);
    return min(FogFinite(sum),6.0e4);}
// 5b.1: with RT_FOG_LOCAL each counted cell's light gains, in its ambient part (rgb), FogLocal at the cell's centre (FogCellPoint(cell, 0.5)), computed
// here each frame (not in fog_light: the local term does not lag the history nor enter it); a cell of count 0 (hidden behind a surface for its
// frames, void, or not yet traced) stays skipped, its local light lost with its sun and ambient (a named limit). 5b.2: times the cell's shadow ratio (fog_ratio.y,
// this frame's, fog_light's running mean of a picked light's visibility; 1 where its count is 0), without RT_FOG_LOCAL_UNSHADOWED: the sum follows a light
// at once, its shadows trail by the ratio's N (8) traced draws: 8 frames at the rate 1, N x the rate under rt-fog-rate-N, more where the cell is hidden,
// void or its centre lit by no light (the step review's L4).
[RootSignature(ReflectRoot)]
[numthreads(8,8,1)]
void fog_solve(uint3 id:SV_DispatchThreadID){
    if(any(id.xy>=frame.fog_dims.xy))return;
    Texture3D<float4> light=ResourceDescriptorHeap[frame.fog.y];Texture3D<float> count=ResourceDescriptorHeap[frame.fog.w];
    RWTexture3D<float4> mean_d=ResourceDescriptorHeap[frame.fog_mean.x];RWTexture3D<float4> mean_h=ResourceDescriptorHeap[frame.fog_mean.y];
    const uint set=FogColumnSet(id.xy);
    const float4 e=asfloat(fogs.Load4(96*set+32)),height=asfloat(fogs.Load4(96*set+48));   // rows 2: (a, DistOffset, 1 / Dist, f7) and 3
    const float3 wdir=FogCellDirection(float2(id.xy)+0.5);const float horizontal=length(wdir.xz),full=length(wdir);
    const bool local=(frame.fog_dims.w&RT_FOG_LOCAL)!=0;const float3 v=wdir/full;   // 5b.1: the column's view direction (its cells' centres lie on it)
    const bool shadowed=local && (frame.fog_dims.w&RT_FOG_LOCAL_UNSHADOWED)==0;   // 5b.2: the sum times the cell's shadow ratio (fog_ratio.y: this frame's, fog_light's)
    const float dose=exp2(-float((frame.fog_dims.w&RT_FOG_LOCAL_DOSE_MASK)>>RT_FOG_LOCAL_DOSE_SHIFT));   // 12.1 step 3: the local lights' dose (1 without the bits)
    const bool matter=(frame.fog_dims.w&(RT_FOG_NOISE|RT_FOG_GROUND))!=0;   // I-0144 tranche 5m: the density's optical depth (tau', DESIGN-MATTER §2), none without a lever
    float tau_here=matter?FogTauOf(e,FogSliceZ(0),horizontal,full):0.0,tau_prime=tau_here;   // the first 0.5 m keep the authored amount (tau' starts at tau(z_0): m = 1 gives R = 1 under the uniform law too)
    float4 sum_d=0,sum_h=0;float weight_d=0,weight_h=0,t_now=matter?0.0:FogTransmittance(e,FogSliceZ(0),horizontal,full),ramp_now=FogRamp(height,frame.position.y+FogSliceZ(0)*wdir.y);
    // D-0339 F5 (rt_fog.h's RtFogDustSolve): the dust's optical depth and its light's sum over its weights; the openness fog_sky wrote this frame (EncodeFog's UAV barrier between them); the medium's Col0 (FogMediumCol0, fog_sky's mean over the view).
    // F6: with the motes the loop runs too (the dust's own extinction 0 without its level), writing each cell's direct light (the sun's share x Col0, the local lights; fog_ratio.w).
    const bool motes=(frame.fog_dims.w&RT_FOG_MOTES)!=0,dusty=FogMediumOn() || motes;float dust_tau=0,dust_weight=0;float3 dust_sum=0;float dust_open=1;float3 col0=0;
    if(dusty){RWByteAddressBuffer sky=ResourceDescriptorHeap[frame.fog_misc.x];dust_open=FogOpenRead(asfloat(sky.Load(RT_FOG_OPEN_BYTE)));col0=FogMediumCol0();}
    FogSeen seen;seen.any=false;seen.depth=0;seen.surface=0;seen.n=float3(0,1,0);   // D-0339: the column's seen surface for the mist's and the banks' roof test (FogCellCovered), read once
    // 12.1 suite 8's final review M1: the roof read and its check only in fog_solve_roof (RT_FOG_ROOF_READ 1, dispatched in place of fog_solve when fog_roof ran), so that fog_solve (without the pre-pass) holds
    // neither branch (no registers kept for them); its roof value FogRoofOf's, cell after cell along the column
#if RT_FOG_ROOF_READ
    const bool roof_cells=true;   // fog_roof traced each cell's roof value (the pre-pass, play's default; veil.x its volume)
    const bool roof_check=frame.veil.y!=0;   // rt-fog-roof-check.flag: fog_roof's value compared with this kernel's own FogRoofOf (RT_FOG_ROOF_CHECK_BYTE)
#else
    const bool roof_cells=false,roof_check=false;
#endif
    if((!roof_cells || roof_check) && FogMistOn() && (frame.mode&RT_REFLECT_TRACED) && frame.materials)seen=FogSeenOf(id.xy);
#if RT_FOG_PATH_MEDIUM_WRITE
    // I-0149 T7 (DESIGN-T7 §6 point 1, lane A's side; fog_solve_medium, kRtFogPathMedium): the paths' three volumes, every cell of the column each frame (fog_path's UAVs in this frame): the light (rgb the
    // ambient A before the local lights, a V = S / (Phi(sun . v) / 4), the fog's phase toward the eye divided out), the local light (rgb Loc, a the validity 1), and with the medium the matter (the
    // extinctions a metre sigma_f, the dust's and the normal mist's, and sigma_b, the banks'; the banks' sun visibility V exp(-w tau_sun); their up factor). A cell of count 0: the light, the local
    // light and the banks' sun visibility 0, the extinctions kept, the up factor 1 (a trilinear read is then c times its valid cells', the legs' normalised convolution).
    RWTexture3D<float4> path_light=ResourceDescriptorHeap[frame.fog_path.x];RWTexture3D<float4> path_local=ResourceDescriptorHeap[frame.fog_path.y];
    const bool path_matter=frame.fog_path.z!=0 && FogMediumOn();
    const float path_phase=max(FogPhase(dot(frame.sun.xyz,v)),1e-6)*0.25;   // the column's cells' centres lie on v (FogBankCell's cosine)
#endif   // the banks set the mist's bit too (FogBankOn); FogMistSigma and FogBankCell need the rays
    for(uint j=0;j<RT_FOG_SLICES;++j){
        const float z_next=FogSliceZ(j+1);
        const float t_next=matter?0.0:FogTransmittance(e,z_next,horizontal,full),ramp_next=FogRamp(height,frame.position.y+z_next*wdir.y);
        float wd_matter=0;
        if(matter){Texture3D<float> densities=ResourceDescriptorHeap[frame.fog_matter.y];RWTexture3D<float> taus=ResourceDescriptorHeap[frame.fog_matter.z];
            const float m=densities.Load(int4(id.xy,j,0)),tau_next=FogTauOf(e,z_next,horizontal,full),delta=m*(tau_next-tau_here),next=tau_prime+delta;   // a cell of count 0 still advances tau' and adds no light
            wd_matter=exp(-tau_prime)*-FogExpm1(-delta);   /* T'_j - T'_(j+1) = T'_j (1 - exp(-delta)), without the cancellation of two near exponentials */taus[uint3(id.xy,j)]=tau_next<1e-6?m:next/tau_next;tau_prime=next;tau_here=tau_next;}
        float4 l=light.Load(int4(id.xy,j,0));float3 local_j=0;const float3 ambient_j=l.rgb;   // the cell's ambient before the local lights (the motes' .w; the step review's L1)
        const bool counted=count.Load(int4(id.xy,j,0))>0.5/255;   // read once (12.1's optimisation pass): the light's, the medium's and the motes' test
        if(counted){   // a cell of count 0 is skipped
            if(local){float ratio=1;
                if(shadowed){Texture3D<float2> ratios=ResourceDescriptorHeap[frame.fog_ratio.y];const float2 r=ratios.Load(int4(id.xy,j,0));if(r.y>0)ratio=saturate(r.x);}
                local_j=FogLocal(FogCellPoint(uint3(id.xy,j),0.5),v)*ratio*dose;l.rgb+=local_j;}
            const float wd=matter?wd_matter:t_now-t_next,wh=max(ramp_next-ramp_now,0)+(j==0?ramp_now:0.0);
            sum_d+=l*wd;weight_d+=wd;sum_h+=l*wh;weight_h+=wh;}
#if RT_FOG_PATH_MEDIUM_WRITE
        const float path_v=counted && l.a>0 && isfinite(l.a)?l.a/path_phase:0.0;   // the sun's visibility V (S <= 0 or not finite: 0)
        path_light[uint3(id.xy,j)]=counted?float4(FogFinite(ambient_j),path_v):0;path_local[uint3(id.xy,j)]=counted?float4(local_j,1):0;
#endif
        mean_d[uint3(id.xy,j)]=weight_d>1e-6?sum_d/weight_d:l;mean_h[uint3(id.xy,j)]=weight_h>1e-6?sum_h/weight_h:l;
        if(dusty){const uint3 cell=uint3(id.xy,j);const float along=0.5*(FogSliceZ(j)+z_next)*full,length_j=(z_next-FogSliceZ(j))*full;
            const float dust_step=FogDustLevel()>0?FogDustSigma(FogCellPoint(cell,0.5),FogCellExtent(cell),dust_open)*(z_next-FogSliceZ(j))*full*saturate((RT_FOG_DUST_REACH-0.5*(FogSliceZ(j)+z_next)*full)/RT_FOG_DUST_FADE):0.0;   // the step review's M3: the dust confined to the place's reach (rt_fog.h's RtFogDustReach)
            const float3 light_j=FogFinite(col0*l.a+l.rgb);   // the cell's J (the local lights in l.rgb above); a cell not counted adds its extinction and no light
            // D-0339 F3: the mist's extinction added, to its own reach, lit by the cell's J; F3 v3 (FogBankOn): the banks' (FogBankCell), lit by their own J_b, their albedo over the dust's
            // (fog_apply multiplies the volume's light by RT_FOG_DUST_ALBEDO), so the cell's light is the extinctions' weighted mean of each medium's.
            float mist_step=0;float3 mist_light=light_j;
            float bank_step=0,forward_mist=0,bank_sun=1,bank_up=1;   // I-0149 T7: the banks' share of the step, the normal mist's in the fade (with the banks on; mist_step itself without them) and the banks' two factors (FogBankCellParts'), for the paths' matter volume (fog_solve_medium's alone)
            float roof=RT_FOG_ROOF_NONE,bank_sigma=-1;   // 12.1 suite 8: the cell's roof value (FogRoofOf), read or traced only where a medium needs it; traced here, the banks' extinction it computed kept for FogBankCell (the roof step review's M1)
            if(FogMistOn() && along<max(RT_FOG_BANK_REACH,RT_FOG_MIST_REACH)){if(roof_cells){RWTexture3D<float> roofs=ResourceDescriptorHeap[frame.veil.x];roof=roofs[cell];
                    if(roof_check){float unused;const float mine=FogRoofOf(cell,seen,dust_open,unused);FogRoofCheck(mine,roof);}}
                else roof=FogRoofOf(cell,seen,dust_open,bank_sigma);}
            if(FogBankOn()){if(along<RT_FOG_BANK_REACH){const FogBankParts parts=FogBankCellParts(cell,l.a,dust_open,counted,roof,bank_sigma);
                    const float4 bank=FogBankCompose(parts,v,l.a,ambient_j,local_j,col0);mist_step=bank.a*length_j;mist_light=bank.rgb/RT_FOG_DUST_ALBEDO;bank_step=mist_step;bank_sun=parts.sun;bank_up=parts.up;}
                // D-0339, the place level's fade (RtFogMistFade): the banks times 1 - other and the normal mist (FogMistSigma, lit by the cell's J) times other, their light the extinctions' mean
                const float other=FogMistOther();
                if(other>0){const float banks=(1-other)*mist_step,normal=along<RT_FOG_MIST_REACH?other*FogMistSigma(cell,roof)*length_j*saturate((RT_FOG_MIST_REACH-along)/RT_FOG_MIST_FADE):0.0;
                    mist_light=banks+normal>0?(banks*mist_light+normal*light_j)/(banks+normal):light_j;mist_step=banks+normal;bank_step=banks;forward_mist=normal;}}
            else if(FogMistOn() && along<RT_FOG_MIST_REACH)mist_step=FogMistSigma(cell,roof)*(z_next-FogSliceZ(j))*full*saturate((RT_FOG_MIST_REACH-0.5*(FogSliceZ(j)+z_next)*full)/RT_FOG_MIST_FADE);   // the step review's M1: f41e0543f's expressions, v1 and v2 unchanged
            const float step=dust_step+mist_step,w=exp(-dust_tau)*-FogExpm1(-step);
            const float3 cell_light=FogBankOn() && step>0?(dust_step*light_j+mist_step*mist_light)/step:light_j;   // the mean under the banks only (M1: light_j itself otherwise)
            if(counted){dust_sum+=cell_light*w;dust_weight+=w;}
            dust_tau+=step;
#if RT_FOG_PATH_MEDIUM_WRITE
            if(path_matter){RWTexture3D<float4> matters=ResourceDescriptorHeap[frame.fog_path.z];
                // the step review's L2: the forward family from its own parts (the dust and the normal mist), not the step less the banks (ulp(banks) / length_j of noise where the banks dominate)
                const float sigma_f=(dust_step+(FogBankOn()?forward_mist:mist_step))/length_j,sigma_b=bank_step/length_j;
                matters[cell]=float4(isfinite(sigma_f)?max(sigma_f,0):0.0,isfinite(sigma_b)?max(sigma_b,0):0.0,counted?path_v*bank_sun:0.0,counted?bank_up:1.0);}
#endif
            if(FogMediumOn()){RWTexture3D<float4> dusts=ResourceDescriptorHeap[frame.fog_noise.y];dusts[cell]=float4(dust_weight>1e-6?dust_sum/dust_weight:cell_light,dust_tau);}
            if(motes){RWTexture3D<float4> direct=ResourceDescriptorHeap[frame.fog_ratio.w];   // F6: a cell not counted holds no light (no grain lit there)
                // .w the cell's ambient luminance (the fine arm's beam gate; the openness is the sky buffer's)
                direct[cell]=float4(counted?FogFinite(col0*l.a+local_j):0,counted?RtLuma(FogFinite(ambient_j)):0);}}
        t_now=t_next;ramp_now=ramp_next;}
}
// I-0132 R11b (R11-PLAN §13): shader execution reordering on the PT level's paths. The ray generation builds (lib_6_9, RT_PATHS 1 and
// RT_RAYGEN 1: TraceSurface reorders each thread by its hit's record) of the two programmes the PT level's frames pay for: the
// reflections' lobe with its path (trace_hit's `_path` build) and ReSTIR GI's initial sample with its path (gi_temporal's). One thread a
// pixel over the extent (DispatchRays). trace_hit_ser writes its colour and its hit distance into the scratch targets (frame.ser.x, .y);
// ser_apply, drawn with trace_hit's pipeline state (its stencil test, its targets), copies them where trace_hit would have written:
// every pixel is traced (the stencil is not read here), the stencil's choice is the draw's. gi_temporal_ser writes the reservoirs as
// gi_temporal does (its UAVs only).
#if RT_RAYGEN
[shader("raygeneration")]
void trace_hit_ser(){
    const uint2 p=DispatchRaysIndex().xy;if(any(p>=uint2(frame.width,frame.height)))return;
    float distance;const float4 colour=Trace(p,distance);
    RWTexture2D<float4> c=ResourceDescriptorHeap[frame.ser.x];RWTexture2D<float> d=ResourceDescriptorHeap[frame.ser.y];
    c[p]=colour;d[p]=distance;}
[shader("raygeneration")]
void gi_temporal_ser(){GiTemporal(DispatchRaysIndex().xy);}
#endif
[RootSignature(ReflectRoot)]
HitOut ser_apply(Out i){
    const int3 p=int3(i.position.xy,0);Texture2D<float4> c=ResourceDescriptorHeap[frame.ser.z];Texture2D<float> d=ResourceDescriptorHeap[frame.ser.w];
    HitOut o;o.colour=c.Load(p);o.distance=d.Load(p);return o;}
#if RT_PATH_ROWS || RT_WATER_MEDIUM   // T7d: the water mirror's variant (rt_reflect_water_medium) compiles FogLeg too, without the arms (RT_PATH_MEDIUM_ARMS 0 there)
// ---- I-0149 T7a (lane B, D-0332; DESIGN-T7 §3, §6, §7; rt-path-medium.flag on rt-path.flag and the traced fog): FogLeg, the medium (I-0144's traced fog) on a reflected leg of
// the integrator, in place of DS3's forward fog there (RtForwardFog). rt_path_medium.h is its CPU mirror (its unit tests, PathMedium): the same taps, weights, means, matter and
// output. Read only where fog_path's light slot and RT_FOG_PATH_MEDIUM are both set (the integrator's rows, and T7d's water mirror's in rt_reflect_water_medium: RtPathMediumWaterRows; EncodeRtPath's RtPathMediumRows: on a frame whose fog_solve_medium wrote
// the volumes, not a composite frame); else today's forward fog, unchanged.
#define RT_PATH_MEDIUM_TAPS 6   // rt_path_medium.h's kRtPathMediumTaps (the build compares them): K taps for every leg until the reference arm gives the roughness's rule
// DESIGN-T7 §2.3 (a), the reference arm (rt-path-medium-ref.flag, a bounded run's test tool; path[0].w's RT_PATH_MEDIUM_REF, rt_scene.h's kRtPathMediumRef, the build compares
// them): K = RT_PATH_MEDIUM_REF_TAPS (rt_path_medium.h's kRtPathMediumRefTaps) and each tap's sun visibility traced (one FogSunShare ray toward a cone sample of the sun, fog_light's ray, times
// the tap's validity) in place of the cell's V, so the sun's term takes the leg's own phase on the tap's own visibility; A and Loc as T7a reads them. The banks' sun (lane B's third
// thread): the same traced visibility times the banks' self-shadow e^(-w tau_sun) read as m.z / a.a (both the same trilinear read of the same cells, path_v e^(-w tau_sun) and path_v: the
// cells' V-weighted mean of the factor), 1 where no cell under the tap sees the sun (a.a at most 1e-4: no factor known, the bound without self-shadow, a named limit). Named limits:
// that factor stays the matter texture's (the banks' self-shadow is not a ray), and the fog's self-shadow (RT_FOG_SELF_SHADOW, a test flag) is not traced.
#define RT_PATH_MEDIUM_REF 8192u
#define RT_PATH_MEDIUM_REF_TAPS 32
// The reference's cross arm (rt-path-medium-ref-sun.flag with the reference, a bounded run's test tool; RT_PATH_MEDIUM_REF_SUN, rt_scene.h's kRtPathMediumRefSun,
// the build compares them): the reference's traced sun at T7a's K (RT_PATH_MEDIUM_TAPS), so that T7a against the reference splits into the taps' share and the
// sun's visibility's share (RESULT-08-T7's red patch on m30's wet floor).
#define RT_PATH_MEDIUM_REF_SUN 32768u
// T7b (DESIGN-T7 §4; rt-path-medium-out.flag with rt-path-medium, a bounded run's test tool; RT_PATH_MEDIUM_OUT, rt_scene.h's kRtPathMediumOut, the build compares them):
// the part of a leg outside the view volume. The volume is convex and the leg starts at a visible point inside it, so from the first tap outside on every tap is outside:
// those strata's DS3 weights (wd, wh) take one light, J = Col0 V Phi(sun . l) / 4 + the reference's ambient (FogLegOutAmbient's amb_d, amb_h: FogTermReferences' without the sun, the open sky's mean, or
// the place's own once fog_place wrote it), V one FogSunShare ray toward a cone sample of the sun from one random point of the outside interval (the first outside tap's
// stratum's start to the hit: the span its weights cover, the step review's L1), its validity 1; no matter there (a point extinction waits for fog_roof as a default, LANE A). Without it (T7a) those strata carry no light and the
// normalised means give them the inside taps' mean. One shadow ray a leg that leaves the volume. Compiled in the arms' builds only (RT_PATH_MEDIUM_ARMS: the default
// programmes unchanged), so its runs are -NoSer; with the reference arm the reference's leg takes it too. Named limit: a leg whose origin lies outside the volume (nearer
// the camera than half the fog's near plane) has its first tap outside, and the interval then spans taps read inside too (their weights not counted twice: only the
// outside taps' strata take this light).
#define RT_PATH_MEDIUM_OUT 524288u
#define RT_PATH_MEDIUM_OUT_SALT 0x40u   // the outside point's draw (salt + this) and its cone sample (+ 1): past the reference's taps (salt + 1 to + 32)
// The reference and eye arms (the eye's in rt_path.hlsli) are compiled only where RT_PATH_MEDIUM_ARMS is 1: rt_reflect_path_trace_arms and
// rt_reflect_path_glass_arms (the glass pane's reflected leg, DESIGN-T7 §0), pixel shader builds of their own that kinds 16 and 22 take when either
// flag is accepted, or T7b's or T7c's (rt_scene.h's rt_path_medium_arms). Every other build keeps FogLeg's and PathPixel's lines as they
// were (their DXIL byte for byte the arms' parent's: the step reviews' H1 and M1, the default programmes and path_ser's hang compared on that form); so the
// arms run with no-rt-ser (Run-I149T7's block F under -NoSer).
#ifndef RT_PATH_MEDIUM_ARMS
#define RT_PATH_MEDIUM_ARMS 0
#endif
bool FogLegOn(){return frame.fog_path.x!=0 && (frame.fog_dims.w&RT_FOG_PATH_MEDIUM)!=0;}
#if RT_PATH_MEDIUM_ARMS
// T7b's outside light's ambient (above): FogTermReferences' references without their sun part, read here from the same buffer by the same rule (the open sky's mean
// sky_ref; once fog_place wrote, the place's own A of each term, place_d.rgb and place_h.rgb; their luminance under RT_FOG_PLACE_LEVEL), so that lane A's FogTermRefs and
// the default programmes stay as they were (their DXIL unchanged: a field added to that struct moved path_trace's).
void FogLegOutAmbient(out float3 amb_d,out float3 amb_h){
    RWByteAddressBuffer sky=ResourceDescriptorHeap[frame.fog_misc.x];amb_d=asfloat(sky.Load3(0));amb_h=amb_d;
    const bool placed=(frame.fog_dims.w&RT_FOG_PLACE)!=0 && asfloat(sky.Load(RT_FOG_PLACE_WRITTEN_BYTE))>0.5;
    if(placed){amb_d=asfloat(sky.Load4(RT_FOG_PLACE_D_BYTE)).rgb;amb_h=asfloat(sky.Load4(RT_FOG_PLACE_H_BYTE)).rgb;
        if(frame.fog_dims.w&RT_FOG_PLACE_LEVEL){amb_d=RtLuma(amb_d).xxx;amb_h=RtLuma(amb_h).xxx;}}}
#endif
// A world point's cell coordinates in this frame's volume (fog_solve_medium's cells: the frame's camera rows without the jitter, FogCellDirection's inverse; the cell-centre convention,
// the textures holding each cell's value at its centre); false outside it (behind the near plane's half, or past [0, 1]^3: no light and no extinction there, T7b's part).
bool FogLegVolume(float3 world,out float3 uvw){
    const float3 c=world-frame.position.xyz;const float z=dot(c,frame.forward.xyz);uvw=0;
    if(!(z>RT_FOG_NEAR*0.5))return false;
    const float2 ndc=float2(dot(c,frame.right.xyz)/z*frame.forward.w,dot(c,frame.up.xyz)/z*frame.position.w);
    uvw=float3((ndc.x+1)*0.5,(1-ndc.y)*0.5,FogSliceW(z));
    return all(uvw>=0) && all(uvw<=1);}
// DS3's two amounts at t metres along the leg from `origin` (RtForwardFog's d and h at that point, the density's factor k): the distance term over the horizontal metric from the
// reflecting point, the height term from the frame's camera height (GXFlver_Col_Fwd's).
float2 FogLegAmounts(float3 origin,float3 l,float t,float4 fog[6],float k){
    const float3 at=origin+l*t;
    return float2(RtFogDenseAmount(saturate(fog[2].x-fog[2].x*exp2(-(length(l.xz)*t-fog[2].y)*fog[2].z)),k),
        RtFogDenseAmount(saturate(saturate((at.y-frame.position.y+fog[3].w-fog[3].y)*fog[3].z)*fog[3].x),k));}
// The leg from `origin` to the hit `hit` (the light `arrived` there, unfogged), in the hit's fog set's rows `fog` with its Col0 `col0`: K taps at (i + u) / K of the leg (u one draw
// a leg, `salt`), each tap's light from the volumes turned toward the leg (J = Col0 V Phi(sun . l) / 4 + A + Loc), DS3's weights of its stratum (wd the authored transmittance's drop,
// wh the height ramp's rise, the first stratum also the ramp at the origin), the means a normalised convolution (sum w J / sum c w: a count-0 cell holds 0, so a trilinear J is already
// the validity c times its valid cells' light), the references where sum c w is at most 1e-6; the colours FogTermColours' (rho, the far light at the leg's length, Contrast on the
// arrived light). With the matter (fog_path.z): each tap's extinctions, the dust's and normal mist's (the fog's phase, RT_FOG_DUST_ALBEDO) and the banks' (FogBankPhase,
// RT_FOG_BANK_ALBEDO, their sun visibility V exp(-w tau_sun) and up factor read once), weights exp(-tau before) (1 - exp(-sigma dt)), the light sum w' M / sum c w', the extinction
// counted at every tap inside the volume. Output: (arrived (1 - d)(1 - h) + C_d d (1 - h) + C_h h) exp(-tau) + Mbar (1 - exp(-tau)), FogEval's order.
float3 FogLeg(float3 arrived,float3 origin,float3 hit,float4 fog[6],float3 col0,uint2 p,uint salt){
    const float3 span=hit-origin;const float len=length(span);const float k=FogDensityOf();
    if(!(len>0) || !all(isfinite(span)))return RtForwardFog(arrived,hit,origin,frame.position.y,fog,k);
#if RT_PATH_MEDIUM_ARMS
    const bool ref=(frame.path[0].w&RT_PATH_MEDIUM_REF)!=0;const uint taps=ref && !(frame.path[0].w&RT_PATH_MEDIUM_REF_SUN)?RT_PATH_MEDIUM_REF_TAPS:RT_PATH_MEDIUM_TAPS;   // the reference arm, its cross arm at T7a's K (above)
    const float3 l=span/len;const float dt=len/taps,u=RtRandom2(p,frame.seed,salt).x;
#else
    const float3 l=span/len;const float dt=len/RT_PATH_MEDIUM_TAPS,u=RtRandom2(p,frame.seed,salt).x;
#endif
    Texture3D<float4> lights=ResourceDescriptorHeap[frame.fog_path.x];Texture3D<float4> locals=ResourceDescriptorHeap[frame.fog_path.y];
    const bool matter=frame.fog_path.z!=0;const float3 col0_m=matter?FogMediumCol0():0;
    const float c_sun=dot(frame.sun.xyz,l),phi_f=FogPhase(c_sun)*0.25,phi_b=FogBankPhase(c_sun)*0.25;
    float3 sd=0,sh=0,ms=0;float wd=0,wh=0,mw=0,tau=0;
    float2 before=FogLegAmounts(origin,l,0,fog,k);const float ramp0=before.y;
#if RT_PATH_MEDIUM_ARMS
    const bool out_on=(frame.path[0].w&RT_PATH_MEDIUM_OUT)!=0;float out_d=0,out_h=0;int out_first=-1;   // T7b (above): the outside strata's weights, the first outside tap
    [loop]for(uint i=0;i<taps;++i){
#else
    [loop]for(uint i=0;i<RT_PATH_MEDIUM_TAPS;++i){
#endif
        const float2 after=FogLegAmounts(origin,l,float(i+1)*dt,fog,k);
        const float w_d=max(after.x-before.x,0),w_h=max(after.y-before.y,0)+(i==0?ramp0:0.0);before=after;   // (1 - d)^k's drop is d's rise
        float3 uvw;if(!FogLegVolume(origin+l*((float(i)+u)*dt),uvw)){
#if RT_PATH_MEDIUM_ARMS
            if(out_on){out_d+=w_d;out_h+=w_h;if(out_first<0)out_first=int(i);}
#endif
            continue;}
        uvw=FogClamp(uvw);
        const float4 a=lights.SampleLevel(wrap,uvw,0),loc=locals.SampleLevel(wrap,uvw,0);
        const float v=isfinite(loc.a)?min(loc.a,1):0;
#if RT_PATH_MEDIUM_ARMS
        float sun_v=a.a;   // the cell's V (c times its valid cells': the trilinear read), or the reference arm's traced visibility times the tap's validity
        [branch]if(ref && v>0){float traced=0;
            if(frame.mode&RT_REFLECT_SUN){float3 toward=frame.sun.xyz;if(frame.cone>0)toward=RtConeSample(toward,frame.cone,RtRandom2(p,frame.seed,salt+1+i));
                RayDesc ray;ray.Origin=origin+l*((float(i)+u)*dt);ray.Direction=toward;ray.TMin=frame.offset.z;ray.TMax=1.0e5;traced=FogSunShare(ray,asfloat(frame.fog_path.w));}   // D-0348's final review M1: the fog's own card share, as fog_light's V
            sun_v=v*traced;}
        if(v>0){const float3 j=FogFinite(col0*sun_v*phi_f+a.rgb+loc.rgb);sd+=j*w_d;sh+=j*w_h;wd+=v*w_d;wh+=v*w_h;}
#else
        if(v>0){const float3 j=FogFinite(col0*a.a*phi_f+a.rgb+loc.rgb);sd+=j*w_d;sh+=j*w_h;wd+=v*w_d;wh+=v*w_h;}
#endif
        if(matter){Texture3D<float4> matters=ResourceDescriptorHeap[frame.fog_path.z];const float4 m=matters.SampleLevel(wrap,uvw,0);
            const float sf=isfinite(m.x)?max(m.x,0):0,sb=isfinite(m.y)?max(m.y,0):0,sigma=sf+sb,w=exp(-tau)*-FogExpm1(-sigma*dt);
#if RT_PATH_MEDIUM_ARMS
            const float bank_v=ref?sun_v*(a.a>1e-4?saturate(m.z/a.a):1.0):m.z;   // the reference: its traced sun times the banks' self-shadow (above); T7a: the cells' V e^(-w tau_sun)
            if(v>0 && sigma>0){const float3 jf=FogFinite(col0_m*sun_v*phi_f+a.rgb+loc.rgb),jb=FogFinite(col0_m*bank_v*phi_b+a.rgb*m.w+loc.rgb);
#else
            if(v>0 && sigma>0){const float3 jf=FogFinite(col0_m*a.a*phi_f+a.rgb+loc.rgb),jb=FogFinite(col0_m*m.z*phi_b+a.rgb*m.w+loc.rgb);
#endif
                ms+=w*(RT_FOG_DUST_ALBEDO*sf*jf+RT_FOG_BANK_ALBEDO*sb*jb)/sigma;mw+=v*w;}
            tau+=sigma*dt;}}
#if RT_PATH_MEDIUM_ARMS
    [branch]if(out_first>=0 && out_d+out_h>0){   // T7b: the outside interval's light (above)
        const float t0=float(out_first)*dt,t_out=lerp(t0,len,RtRandom2(p,frame.seed,salt+RT_PATH_MEDIUM_OUT_SALT).x);
        float traced=0;
        if(frame.mode&RT_REFLECT_SUN){float3 toward=frame.sun.xyz;if(frame.cone>0)toward=RtConeSample(toward,frame.cone,RtRandom2(p,frame.seed,salt+RT_PATH_MEDIUM_OUT_SALT+1));
            RayDesc ray;ray.Origin=origin+l*t_out;ray.Direction=toward;ray.TMin=frame.offset.z;ray.TMax=1.0e5;traced=FogSunShare(ray,frame.fog_medium.x);}
        float3 amb_d,amb_h;FogLegOutAmbient(amb_d,amb_h);const float3 sun_out=col0*traced*phi_f;
        sd+=FogFinite(sun_out+amb_d)*out_d;sh+=FogFinite(sun_out+amb_h)*out_h;wd+=out_d;wh+=out_h;}
#endif
    const FogTermRefs refs=FogTermReferences(col0);const bool identity=(frame.fog_dims.w&RT_FOG_IDENTITY)!=0;
    const float3 j_d=identity?refs.j_ref:wd>1e-6?sd/wd:refs.ref_d,j_h=identity?refs.j_ref:wh>1e-6?sh/wh:refs.ref_h;
    const FogTerms terms=FogTermColours(refs,fog,len,FogContrastLuma(arrived),j_d,j_h);
    const float d=before.x,h=before.y;   // the amounts at the hit (RtForwardFog's)
    float3 composed=arrived*((1-d)*(1-h))+terms.colour_d*(d*(1-h))+terms.colour_h*h;
    if(matter){const float t=exp(-tau);composed=composed*t+(mw>1e-6?ms/mw:0)*(1-t);}
    return composed;}
#if RT_PATH_MEDIUM_ARMS
// T7c (DESIGN-T7 §5; rt-path-medium-legs.flag with rt-path-medium, a bounded run's test tool; RT_PATH_MEDIUM_LEGS, rt_scene.h's kRtPathMediumLegs, the build compares them):
// the matter alone on the integrator's diffuse legs and its legs past the first reflected one (rt_path.hlsli's PathArrive and PathFollow), never DS3's authored
// amounts (the eye's distance law). FogLeg's matter part, line for line but over the leg's part within the matter's reach (FogLegsSpan; FogLeg stratifies the whole leg, an open limit on its long legs), at K = RT_PATH_MEDIUM_LEGS_TAPS: each tap's extinctions (the dust's and mist's, the
// banks'), its scattered light from the same three volumes turned toward the leg, weights exp(-tau before) (1 - exp(-sigma dt)), the light the normalised
// convolution over the counted taps; returns (Mbar, tau), the caller composing value exp(-tau) + Mbar (1 - exp(-tau)). (0, 0) without the matter (fog_path.z
// 0), for a leg of length 0, negative or not finite, or wholly past the matter's reach (FogLegsSpan), and past the volume (no extinction there: FogLegVolume). A miss's leg is taken to the volume's far
// plane (fog_slices.y). Compiled in the arms' builds only (path_trace's and path_glass's: the water's and the crystal's programmes keep today's legs, a named
// limit), its runs -NoSer. The motes (F6) and a solid's inside stay out (DESIGN-T7 §5).
#define RT_PATH_MEDIUM_LEGS 1048576u
#define RT_PATH_MEDIUM_LEGS_TAPS 2
#define RT_PATH_MEDIUM_LEGS_SALT 0x50u   // the leg's jitter (its vertex's salt + this)
// The final review's H1: the matter lies within RT_PATH_MEDIUM_LEGS_REACH of the camera (the dust's, mist's and banks' reaches: their cells' sigma 0 past them; the trilinear sample's ramp past the last such cell, under a slice, is cut, not measured), so the
// taps stratify the leg's part inside that sphere, not the whole leg (a miss's 1024 m left 2 taps 512 m apart: tau sigma x 512 or 0). [t0, t1] on the leg; t1 <= t0 none.
#define RT_PATH_MEDIUM_LEGS_REACH max(RT_FOG_BANK_REACH,max(RT_FOG_MIST_REACH,RT_FOG_DUST_REACH))
float2 FogLegsSpan(float3 origin,float3 l,float len){const float3 oc=origin-frame.position.xyz;const float b=dot(oc,l),c=dot(oc,oc)-RT_PATH_MEDIUM_LEGS_REACH*RT_PATH_MEDIUM_LEGS_REACH,disc=b*b-c;
    if(!(disc>0))return 0;const float sq=sqrt(disc);return float2(max(-b-sq,0),min(-b+sq,len));}
bool FogLegsOn(){return FogLegOn() && frame.fog_path.z!=0 && (frame.path[0].w&RT_PATH_MEDIUM_LEGS)!=0;}
float4 FogLegMatter(float3 origin,float3 hit,uint2 p,uint salt){
    const float3 span=hit-origin;const float len=length(span);
    if(!FogLegsOn() || !(len>0) || !all(isfinite(span)))return 0;
    const float3 l=span/len;const float2 inside=FogLegsSpan(origin,l,len);if(!(inside.y>inside.x))return 0;
    const float dt=(inside.y-inside.x)/RT_PATH_MEDIUM_LEGS_TAPS,u=RtRandom2(p,frame.seed,salt+RT_PATH_MEDIUM_LEGS_SALT).x;
    Texture3D<float4> lights=ResourceDescriptorHeap[frame.fog_path.x];Texture3D<float4> locals=ResourceDescriptorHeap[frame.fog_path.y];Texture3D<float4> matters=ResourceDescriptorHeap[frame.fog_path.z];
    const float3 col0_m=FogMediumCol0();const float c_sun=dot(frame.sun.xyz,l),phi_f=FogPhase(c_sun)*0.25,phi_b=FogBankPhase(c_sun)*0.25;
    float3 ms=0;float mw=0,tau=0;
    [loop]for(uint i=0;i<RT_PATH_MEDIUM_LEGS_TAPS;++i){
        float3 uvw;if(!FogLegVolume(origin+l*(inside.x+(float(i)+u)*dt),uvw))continue;
        uvw=FogClamp(uvw);
        const float4 a=lights.SampleLevel(wrap,uvw,0),loc=locals.SampleLevel(wrap,uvw,0),m=matters.SampleLevel(wrap,uvw,0);
        const float v=isfinite(loc.a)?min(loc.a,1):0;
        const float sf=isfinite(m.x)?max(m.x,0):0,sb=isfinite(m.y)?max(m.y,0):0,sigma=sf+sb,w=exp(-tau)*-FogExpm1(-sigma*dt);
        if(v>0 && sigma>0){const float3 jf=FogFinite(col0_m*a.a*phi_f+a.rgb+loc.rgb),jb=FogFinite(col0_m*m.z*phi_b+a.rgb*m.w+loc.rgb);
            ms+=w*(RT_FOG_DUST_ALBEDO*sf*jf+RT_FOG_BANK_ALBEDO*sb*jb)/sigma;mw+=v*w;}
        tau+=sigma*dt;}
    return float4(mw>1e-6?ms/mw:0,tau);}
// The leg's value through the matter (FogEval's order): value exp(-tau) + Mbar (1 - exp(-tau)).
float3 FogLegMatterOn(float3 value,float4 m){const float t=exp(-m.w);return value*t+m.rgb*(1-t);}
#endif
// T7a's positive witness (rt-path-medium-witness.flag, rt_path.hlsli's RT_PATH_MEDIUM_WITNESS; a bounded run's test tool): a fogged leg drawn as what FogLeg changes on it
// against DS3's forward fog on the same leg (`forward`, RtForwardFog's), by the luma of the difference: red its rise x 8 where the medium's leg is the brighter, blue its
// drop x 8 where the darker (a change of hue at the same luma not seen); green the forward leg's luma / 4, so that a leg FogLeg ran on and left unchanged shows dim green,
// a leg it did not run on 0 (PathFollow, path_glass). Over a pixel's frames (the bias check's sums) (red - blue) / (32 green) is the mean signed change relative to DS3's
// leg (FogLeg's per-leg draw noise averaging down), (red + blue) / (32 green) the mean absolute one (that noise in it: the witness fixes' step review M2). A difference or a
// forward leg not finite: (1e6, 0, 1e6), red and blue together and so large that a pixel's sums still show it (the reader drops such pixels: M3). Its reading is the
// integrator's own target before the composite (rt-gi-mean.flag's sums: PathStore's GiMean takes the witness as the pixel's light); on screen the composite's other
// passes (the fills, DS3's fog on the eye's leg, the water's and crystal's layers, RR, the exposure) are added to it (T7a's witness step review H1, M2).
float3 PathMediumWitness(float3 medium,float3 forward){
    const float3 d=medium-forward;if(!all(isfinite(d)) || !all(isfinite(forward)))return float3(1e6,0,1e6);
    const float dl=RtLuma(d)*8;if(!isfinite(dl))return float3(1e6,0,1e6);   // a finite difference too large for x 8 (the third review's L7)
    return FogFinite(float3(max(dl,0),max(RtLuma(forward),0)*0.25,max(-dl,0)));}
#endif
#if RT_PATH_ROWS
#include "rt_path.hlsli"   // I-0149 T1 (lane B): the PT level's integrator, on this file's hit functions (DESIGN §4.1); its builds alone
#endif
