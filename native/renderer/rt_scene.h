#pragma once
// I-0117 (R2 of RT-PT-PLAN, tranche T0; R2-PLAN §3): the ray-tracing scene's bottom levels. One BLAS a model storage, one
// triangle geometry a mesh slice (a ray query's GeometryIndex() is the slice's index), built from the storage's own buffer on an
// ingress list after that buffer's upload, compacted once its build completed, released with the storage. The rays' scene, always on since I-0132 R11e;
// the passes that trace it (RtSunShadow below and the others) draw in production (I-0120 F8: « nothing here draws » was stale).
#include "backend.h"
#include "content.h"
#include "raytracing_base.h"
#include "scene_view.h"
#include "rt_probes.h"
#include "rt_denoise.h"   // I-0132 R11: kRtDenoiseInputs (EncodeNrdSignal's targets)
#include "rt_fog.h"   // I-0144 tranche 5: the fog's constants (RtReflectConstants' rows, EncodeFogApply)
#include <algorithm>   // I-0149 T8a: RtPathGlassTransmit
#include <array>
#include <map>   // I-0149 T8v: RtSkinner's displacement slots
#include <cmath>   // I-0149 T8b: RtCausticWeight, RtCausticLevel
#include <cstddef>
#include <cstring>   // RtSunClass0Pair
#include <atomic>
#include <functional>
#include <future>
#include <initializer_list>
#include <memory>
#include <mutex>
#include <span>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace ds3native {

// I-0149 (path_ser's hang, RESULT-08-T7): rt-ser-no-reorder.flag, a test tool: path_ser's state object made from the library built
// without MaybeReorderThread (rt_path_ser_noreorder_dxil, RT_SER_REORDER 0), dispatched as SER's. Set at startup before rt_path can be set, so before MakePath starts path_ser's making (the step review's L6). A test tool,
// built into every module: removed at I-0149's close (L5).
inline std::atomic<bool> rt_path_ser_no_reorder{false};
// I-0149 T8u (RESULT-16's final review L2): rt-path-water-no-ser.flag, a bounded run's test tool: path_water_ser refused at its making (the water's pixel shader), path_ser kept as it is,
// so a hang diagnosis can tell the water's own SER dispatch from path_ser's; refused beside an accepted rt-path-water-identity.flag. Set at startup before the first frame. A test tool,
// built into every module: removed at I-0149's close.
inline std::atomic<bool> rt_path_water_no_ser{false};
// I-0149 (path_ser's hang, the RCA's lead 4, its bisection): rt-ser-sites-N.flag, a test tool: path_ser's state object made from the library
// whose reorder is taken only at the sites N names (rt_path_ser_sites_dxil, RT_SER_REORDER 2; rt_reflect.hlsl's RT_SER_SITE_*: 1 the path's
// first leg, 2 its later legs, 4 the far side's probe, 8 every other TraceSurface, 16 a constant hint), N sent in path[0].w's bits 24 to 28
// on path_ser's dispatch alone. -1 off (the default); set at startup after rt-path's decision, before the first frame (Start holds the game thread); removed at I-0149's close.
inline std::atomic<int> rt_path_ser_sites{-1};
// I-0149 (path_ser's hang, Thomas 2026-12-07: « mettre une sonde et un journal pour repérer le moment où ça plante »): rt-path-probe.flag,
// a test tool: path_ser's state object made from rt_path_ser_probe_dxil (the default library, the reorder everywhere, with RtProbe,
// rt_reflect.hlsl's RT_PATH_PROBE 1; refused beside rt-ser-no-reorder.flag or rt-ser-sites-N.flag): one pixel in each 16 x 16 block (the one at
// 8, 8) of path_ser's dispatch writes a progress word, serial << 16 | stage << 8 | site, into memory
// the process allocated itself (OpenExistingHeapFromAddress), so that ExitNative reads them after a hang whatever the device's state;
// with a ring of the last frames' inputs (RtPathProbeNote). Set at startup after rt-path's decision, before the first frame; removed at I-0149's close.
inline std::atomic<bool> rt_path_probe{false};
// I-0149 T7a (DESIGN-T7 §2.3 (a), (b)): rt-path-medium-ref.flag, -eye.flag, or T7b's -out.flag or T7c's -legs.flag accepted: kinds 16 (path_trace) and 22 (path_glass)
// made from their builds with the arms (RT_PATH_MEDIUM_ARMS 1); set at startup after rt-path's decision, before the first frame; the other kinds
// keep their programmes under it (path_water, path_caustics and the resolve: since T8b step 4 (D-0359) the caustics are every integrator build's).
// I-0149 T8a (the final review's M2): rt-path-glass-light.flag accepted (with SER off) sets it too: T8a's code is the arms' builds' alone
// (path_water and path_crystal, kinds 21 and 23, keep their default programmes under it).
inline std::atomic<bool> rt_path_medium_arms{false};
// I-0149 T8b: rt-path-caustics-witness.flag accepted (with the caustics on): the read's positive control (caustic_shape.z negative, rt_path.hlsli's CausticFactor;
// its green on found cells the sun leaves unlit, PathDirect's).
inline std::atomic<bool> rt_path_caustics_witness{false};
// I-0149 T8b « Next » 7: rt-path-caustics-dump.flag accepted (a bounded run's, with the caustics on): on a world picture's frame whose caustics ran,
// the maps' history beside the picture (SceneRenderer::RecordCausticDump), at most kRtCausticDumpsMost a run; the read's factor measured offline.
inline std::atomic<bool> rt_path_caustics_dump{false};
// I-0149 T8r (its final review's M1, D-0321): rt-path-water-identity.flag accepted (a bounded run's): on a world picture's frame whose water ran through SER,
// the pixel shader drawn after path_water_ser on the same frame and constants, with the caustics' box off (its own build, kind 25: RT_PATH_WATER_IDENTITY), each texel's two results kept
// (read back beside the picture by RecordPixels; the output, so the picture, path_water_ser's), at most kRtWaterIdentityMost a run: path_water_ser with the box against the pixel
// shader without it, compared offline (Analyse-T8Identity.py).
inline std::atomic<bool> rt_path_water_identity{false};
constexpr uint32_t kRtWaterIdentityMost=8;
// I-0149 T8b: rt-path-caustics-local-low.flag accepted (a bounded run's, with the caustics on): the local family's light-elevation cut and fade lowered from
// 20 and 30 degrees to 5 and 10 (RtReflectConstants::caustic_local.z's bit 1, set where the local family ran; rt_path.hlsli's CausticLocalLow), a test of DESIGN-T8 M5's fade.
inline std::atomic<bool> rt_path_caustics_local_low{false};
inline constexpr uint32_t kRtCausticDumpsMost=8;   // the runners take eight world pictures a run
// I-0149 T8b « Next » 7's diagnostic: rt-path-water-hidden.flag accepted (a bounded run's test tool, the integrator on, with or without the caustics):
// on the integrator's frames neither WatDpt's rows (0x24: its underwater tint blended into the HDR, its alpha 0 the refraction mask) nor the
// surface's (0x27) drawn, the bed under the water seen as the paths light it (with the caustics, their read at the pixel and its witness's
// colours); C1's copy, path_water (its output overwritten by C2's copy before any read) and the rest unchanged. SceneRenderer counts the
// frames it hid the water on whose paths were drawn.
inline std::atomic<bool> rt_path_water_hidden{false};
// I-0149 « Next » 7 (lane B's tenth thread): the water's words on the integrator's frames (SceneRenderer's water block: NativeModelConstantPatch on the
// water rows' cbMatDynParam, PS b2, and, with the surface word kRtWaterSurface, their cbMtdParam, PS b3; the material's own words and every other frame untouched). Test tools of a bounded run: kRtWaterSurfaceHidden
// (rt-path-water-surface-hidden.flag: the surface rows 0x27 not drawn, WatDpt's 0x24 drawn: its tint alone over the bed), kRtWaterNoTint
// (rt-path-water-no-tint.flag: WatDpt's FC_WaterFogParam1 (+0x150) 0, so its alpha 1 - 1 / (1 + d w) is 0: no tint, the ZERO / ZERO alpha
// blend still writing the refraction mask), kRtWaterFresnelZ0 (rt-path-water-fresnel-z0.flag: the surface's FC_WaterFresnel.z (+0x168) 0, no
// lerp toward its lit diffuse colour). The clear water kRtWaterClear (on by default on the integrator's frames (D-0359), its way back no-rt-path-water-clear.flag):
// the tint none and FC_WaterFresnel (1 - F0, F0, 0, its w kept), so the programme's F = (1 - |N.V|)^5 x + y is Schlick's for water
// (kRtWaterF0, from kRtWaterIor, PATH_WATER_IOR's: the build compares them): the refraction (the traced C1) weighed by 1 - F, the reflection by F
// and, with the specular lights, by FC_SpcMapMulCol x FC_GlobalSpecularMask (cbMtdParam +0x10, cbPerFrame; fwd_WaterBumpTri.asm 509 to 514,
// 580, 785 to 790); not changed: that product (where it is not 1 the split is not Schlick's), the specular lights' own Schlick on the specular
// map's F0, not weighed by F (505 to 508, 562 to 567, 763), the instance colour multiplying the sum's rgb and
// alpha (791), DS3's distance and height fog over it, the refracted C1 included (cbFog, 792 to 809), the shoreline's lerp back to the raw C1
// (its depth mask, unweighted, 810 to 819), the output's alpha (the diffuse map's, the vertex's and the instance's) mixing it with the bed
// already drawn; its absorption below (kRtWaterAbsorb). Applied only on frames path_water traces (scene_pass_frame.cpp's water block: else
// the water as DS3 draws it, WatDpt's rows of a frame whose path_water then failed left untinted).
// kRtWaterSurface (T8s, DESIGN-T8 « T8s »; on by default with the clear water (D-0363, Thomas's « Oui » to its x0.15 sheet, 2026-12-14); its way back no-rt-path-water-surface.flag, accepted in play: DS3's surface programme over the clear water, path_water refracting by the flat normal, s 1 for the photons, at every drawn water slice the records hold, photons-only sets included, not exactly the default before T8s (the final step review's M4); no-rt-path-water-clear.flag implies it): the water's surface at the PT level.
// On a frame path_water traced (the clear water's gate) the surface rows' (0x27) DS3 stand-ins are patched away, the five test tools of the tenth to thirteenth threads (fresnel-off, spec-off, no-distort, under and
// ripple: removed, they became the default's parts, PRINCIPLES 9): FC_WaterFresnel (0, 0, 0) (mask 7: t54 weighed 0, t55 whole), FC_WaterFogParam0.w (+0x14C: no screen offset of the t55 read, the register
// at 0x140 mask 8) 0, cbMtdParam b3's FC_SpcMapMulCol (+0x10, mask 7: no specular lights' loop); path_water itself shades the surface (rt_path.hlsli's PathWaterTexel: the rippled normal, the water's Fresnel, the traced
// refraction and reflection, the lights' glints) and its `under` pass (kind 24, C1's rgb into the lit HDR under WatDpt's mask) runs by default with it, so that the surface's alpha mixes C1 with itself. The bits 16, 32 and 64
// (kRtWaterNoDistort, FresnelOff, SpecOff) and the ripple bit of path[0].z are retired, never reused: a journal's old words keep their meaning.
// rt_scene.h's kRtWaterSlopeDefault and kRtWaterAlphaDefault are the slope scale s and the glints' micro-roughness alpha0 (a chosen value, the slot looks at it); the test tools rt-path-water-slope-1.flag (s 1), -slope-03.flag
// (s 0.3), -alpha-10.flag (alpha0 0.10) and -glint-off.flag (no glints) are a bounded run's, refused with no-rt-path-water-surface.flag.
inline constexpr uint32_t kRtWaterSurfaceHidden=1u,kRtWaterNoTint=2u,kRtWaterFresnelZ0=4u,kRtWaterClear=8u,kRtWaterSurface=128u;
inline constexpr float kRtWaterSlopeDefault=0.5f,kRtWaterAlphaDefault=0.05f;
// RtReflectConstants::water_surface.w's bits (rt_path.hlsli's RT_WATER_SURFACE_ON, RT_WATER_GLINT_OFF: the build compares them)
inline constexpr uint32_t kRtWaterSurfaceOn=1u,kRtWaterGlintOff=2u;
inline std::atomic<float> rt_path_water_slope{kRtWaterSlopeDefault},rt_path_water_alpha{kRtWaterAlphaDefault};
inline std::atomic<bool> rt_path_water_glint_off{false};
// I-0149 T8r (RESULT-16, the optimisation pass's measure; rt-path-water-cost-cycle.flag, a measuring run's test tool, with rt-gpu-measure and the surface and the caustics on): the frames
// cycle through kRtCostCycleSteps cuts, one a native_rt_gpu window (02_frame_lifecycle.inc advances rt_cost_cycle at each row and names the cut its window ran), so that one launch at a held
// view prices each part of path_water and of the caustics by its absence. The cuts' water bits, water_surface.w's bits 2 to 7 (rt_path.hlsli's RT_WATER_COST_*: the build compares them):
// the reflection R not traced (R 0), R's traced branch alone (an off-screen hit's PathArrive, with that hit's fog: R 0 there), the glints' widening by the footprint (`lost` 0), the fogs of C1
// (T's, R's, G's transmittance and the in-scatter's airT, one bit), the refraction T's traced branch (an off-screen hit's PathArrive, with that hit's absorption and fog: T 0 there), the rippled normal (the flat one; no `lost`).
// Cut 1 the caustics' read (the integrator's and path_water's constants without the maps: CausticRead 1, the photons cast); cut 2 the caustics whole (no photon, no read: the history cleared
// after it, RtCausticGap, so it is never followed by cut 0, the baseline: the step review's L2); cut 3 is rt-path-water-glint-off's bit. The picture of a cut is wrong on purpose: never a picture
// to look at, only its window's times.
inline constexpr uint32_t kRtWaterCostNoReflect=4u,kRtWaterCostNoReflectPath=8u,kRtWaterCostNoLost=16u,kRtWaterCostNoFog=32u,kRtWaterCostNoRefractPath=64u,kRtWaterCostNoNormal=128u;
inline constexpr uint32_t kRtCostCycleSteps=10,kRtCostCycleReadOff=1,kRtCostCycleCausticsOff=2,kRtCostCycleOff=UINT32_MAX;
inline constexpr uint32_t kRtCostCycleWater[kRtCostCycleSteps]{0u,0u,0u,kRtWaterGlintOff,kRtWaterCostNoReflect,kRtWaterCostNoReflectPath,kRtWaterCostNoLost,kRtWaterCostNoFog,kRtWaterCostNoRefractPath,kRtWaterCostNoNormal};
inline constexpr const char* kRtCostCycleNames[kRtCostCycleSteps]{"none","caustics_read","caustics","glints","reflect","reflect_path","lost","fog","refract_path","normal"};
inline std::atomic<uint32_t> rt_cost_cycle{kRtCostCycleOff};   // the cut the frames encoded now take (kRtCostCycleOff: the tool not on)
inline constexpr float kRtWaterIor=1.333f;   // rt_path.hlsli's PATH_WATER_IOR (the build compares them; the step review's L4 of 554bf0316)
inline constexpr float kRtWaterF0=((kRtWaterIor-1.f)/(kRtWaterIor+1.f))*((kRtWaterIor-1.f)/(kRtWaterIor+1.f));   // 0.0203732
inline std::atomic<uint32_t> rt_path_water_words{0};
// I-0149 T8t (the CONTRACT as amended 2026-12-14; Thomas, relayed: « l'eau on peut la mettre aussi en RT »): the new water at the RT level, by default (D-0369, Thomas 2026-12-15:
// « Oui pour l'eau »; its way back no-rt-water-surface.flag, accepted in play; rt-water-surface.flag, the option while it was off, retired): on an RT-level frame (the integrator not drawing it, the frame's water rows, its own camera at the render extent: scene_pass_frame.cpp's latch) path_water is drawn as on the integrator's, its words the same
// (rt_path_water_words: the clear water and the surface, kRtWaterSurface needed), its constants the RT level's (rt_path.hlsli's PathWaterBounce: an off-screen or hidden leg's hit lit by the RT level's one
// bounce, HitRadiance, not by the integrator's path), DS3's surface stand-ins patched away and t54's draw skipped as at the PT level; no caustics there (the integrator's photons). Off at startup
// with no-rt-water-surface.flag, with the surface off (its native_rt_path_water_surface row: the integrator off, no-rt-path-water-surface, no-rt-path-water-clear), and without rays (the no-rays list's row); a cutscene's frame keeps DS3's water and t54 (the latch, PRINCIPLES 3).
inline std::atomic<bool> rt_water_level{false};
// I-0149 « Next » 7 (the coordinator, 2026-12-13: the clear water without absorption reads as wet stone): with kRtWaterClear, path_water's
// texels (the bed seen through the water, on the screen or traced, wherever the refracted ray meets a surface, an opaque depth under the
// pixel or not) take pure water's absorption along the light's way under the water (rt_path.hlsli's PathWaterAbsorb: the refracted view leg
// and the sun's refracted leg down to the bed's depth). The surface's own alpha (its diffuse layers', its vertex colour's squared and its
// instance's, fwd_WaterBumpTri.asm 772 to 777, 791; blended SRC_ALPHA over the HDR target) lets 1 - alpha of the unrefracted bed under the
// pixel (along the eye's ray) through, untinted and unabsorbed (the final review's M2; not measured). Neither tint
// nor absorption on: a texel outside WatDpt's mask (C1's alpha not 0), a
// water slice the rays do not hold, the eye under the water, a frame whose rays have no scene or material table, a frame whose path_water
// draw was refused after WatDpt (kRtWaterClear's comment), a refracted ray meeting no surface (the sky's light as it arrives, unfogged with the surface off or the eye under the water, else fogged over tw (T8s); a
// hit without records black, D-0197; a non-finite result takes the fallback, absorbed along the eye's ray where an opaque depth lies under the pixel), a non-finite path on a pixel with no opaque depth under it
// (C1's texel). Left open: the ray meeting no surface (nothing in the view's rays tells unbounded water, black without the in-scatter,
// from a ray leaving the water again, the sky: the water's underside not in them; slot n1 found none at five waters, rt-path-water-miss-witness.flag below). The constants'
// path[0].z carries kRtWaterAbsorb and the coefficients' scale in bits 8 to 15 (EncodeRtPathWater). rt-path-water-turbid-10.flag (a bounded run's
// test tool, with the clear water accepted): ten times pure water's coefficients (a river's dissolved and suspended matter, for the sheet).
inline constexpr uint32_t kRtWaterAbsorb=1u,kRtWaterTurbidScale=10u;
inline std::atomic<uint32_t> rt_path_water_absorb_scale{1};
// I-0149 T8y (RESULT-22-T8y): the clear water's in-scatter, the sun's single scattering along the refracted leg (rt_path.hlsli's PathWaterInscatter), behind rt-path-water-inscatter.flag, -low.flag and -high.flag (a bounded run's test tools, with the clear
// water accepted, one at a time: more than one refused, none taken): the water's scattering s_s, spectrally flat, in thousandths per metre (0.05, 0.02, 0.15), carried in path[0].z's bits 16 to 23 (kRtWaterInscatterShift; 0: no in-scatter),
// set by EncodeRtPathWater with the clear water alone, so at the PT level and, the same path_water function, at T8t's RT level.
inline constexpr uint32_t kRtWaterInscatterShift=16u,kRtWaterInscatter=50u,kRtWaterInscatterLow=20u,kRtWaterInscatterHigh=150u;
static_assert(kRtWaterInscatterHigh<=255u && kRtWaterInscatterShift>=16u,"the in-scatter's byte must be above the absorption's (bit 0, the scale in bits 8 to 15) and the miss witness's (bit 1) in path[0].z");
inline std::atomic<uint32_t> rt_path_water_inscatter{0};
// « Next » 7's measure of the open case above (rt-path-water-miss-witness.flag, a bounded run's test tool): path_water's texels whose ray (refracted, or
// mirrored at a total internal reflection) returns no surface, written flat in its output (green on the water's upper side, magenta its underside, cyan a total internal reflection's ray, blue
// a hit without its records or material: rt_path.hlsli), so that their share of the water is read on a capture (the surface's rows still blend over
// them); path[0].z bit 1 (rt_path.hlsli's RT_WATER_MISS_WITNESS), the clear water or not.
inline constexpr uint32_t kRtWaterMissWitness=2u;
inline std::atomic<bool> rt_path_water_miss_witness{false};
// I-0149 T8w (rt-path-depth-witness.flag, a bounded run's test tool, the integrator's frames alone): every screen pixel with a raster surface written flat in the integrator's specular output (rt_path.hlsli's
// PathDepthWitness), by the eye's own ray against the raster's depth: green the rays' surface where the raster's is, red traced geometry in front of it, blue the raster's surface missing or recessed in the rays,
// yellow a hit without its records or material. RtReflectConstants::water_surface.w's bit 8 (rt_path.hlsli's RT_DEPTH_WITNESS; bits 2 to 7 are the cost cycle's cuts), set by EncodeRtPath on every integrator frame
// (the RT level's frames never carry it; path_water's copy of the integrator's constants does, and reads nothing of it).
inline constexpr uint32_t kRtDepthWitness=256u;
static_assert(kRtDepthWitness>kRtWaterCostNoNormal && !(kRtDepthWitness&(kRtWaterSurfaceOn|kRtWaterGlintOff)),"kRtDepthWitness must be free in water_surface.w");
inline std::atomic<bool> rt_path_depth_witness{false};
// I-0149 « Next » 7: rt-path-caustics-photons-4.flag accepted (a bounded run's test tool, with the caustics on): kRtCausticPhotonsMost photons a
// texel a frame (EncodeCaustics: each level's photon passes all cast first for its texels' nearest landings, then cast again with the same seeds
// and each splatted, so that every splat filters against all passes' nearest; each pass its own R2 offset and its sun's jitter), so that
// the maps' noise is read against one photon's (a count's noise falls as its square root, a caustic does not). The count rides on the
// frame's caustic_grid.z (bits 24 up) and the read scales its prior and floor by it (CausticRead: the same fractions of a texel's mean flux).
inline constexpr uint32_t kRtCausticPhotonsMost=4;
inline std::atomic<uint32_t> rt_path_caustics_photons{1};
// I-0149 T7d (DESIGN-T7 §0, §7): rt-path-medium-water.flag accepted: kind 2 (the water's mirror) made from rt_reflect_water_medium (RT_WATER_MEDIUM 1: its leg through FogLeg on a
// frame whose constants carry the medium's rows); set at startup after rt-path-medium's decision, before the first frame; rt_reflect_water otherwise, its lines unchanged.
inline std::atomic<bool> rt_path_medium_water{false};
// I-0149 T7d's positive witness (rt-path-medium-water-witness.flag, with rt-path-medium-water; the water repeat, RESULT-13-T7M): the water's mirror draws each
// leg FogLeg fogs as PathMediumWitness (its difference against DS3's forward fog on that leg: red brighter x 8, blue darker, green the forward leg / 4); the integrator untouched.
inline std::atomic<bool> rt_path_medium_water_witness{false};
inline std::atomic<uint32_t> rt_path_probe_instances{0};   // the collect's instances and skinned instances, as the probe's frames read them
inline constexpr uint32_t kRtPathProbeHeader=16,kRtPathProbePixels=16384,kRtPathProbeDone=7;   // one pixel a 16 x 16 block: 8160 at 1920 x 1080; past 16,384 blocks (3440 x 1440 already) the lower rows go unprobed, `truncated` in the rows   // rt_reflect.hlsl's RT_PROBE_HEADER, _PIXELS, _DONE
struct RtPathProbeFrame {uint64_t serial{};uint32_t width{},height{},flags{},lights{},tiles{},cells{},cell_most{},instances{};};
void RtPathProbeOpen(uint32_t* words) noexcept;   // MakePathProbe's words (never freed)
void RtPathProbeFailed(const char* why) noexcept;
uint64_t RtPathProbeSerial() noexcept;   // the serial of the last dispatch that carried the probe (0 none)
void RtPathProbeNote(const RtPathProbeFrame& frame) noexcept;   // a frame's inputs into the ring (the render thread, after EncodePath)
std::string RtPathProbeCheck();   // the periodic row (the words' state while the run is alive)
std::vector<std::string> RtPathProbeLoss();   // ExitNative's rows: the words of the last serials and the ring

// D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BYTE_ALIGNMENT.
constexpr uint64_t RtAlign(uint64_t bytes) noexcept {return (bytes+255)&~uint64_t(255);}
// A slice the BLAS takes: a triangle list (at least one triangle, a whole number of them), vertices of float3 at byte 0 with a
// 4-byte multiple stride, the vertex start 4-byte and the index start index-width aligned (DXR's address rules).
bool RtSliceEligible(const MeshSlice& slice) noexcept;
// Its geometry against the buffer's GPU address (opaque: an alpha-tested slice's instance is FORCE_NON_OPAQUE, T3).
D3D12_RAYTRACING_GEOMETRY_DESC RtSliceGeometry(D3D12_GPU_VIRTUAL_ADDRESS base,const MeshSlice& slice) noexcept;

// A model's BLAS through its life: building (its list recorded), built (its list completed: the compacted size readable),
// compacting (the copy recorded), ready (the compacted structure), failed (none: the model stays out of the rays).
// The BLAS alive now (T0 final review M1): counted when built, their placed bytes moved by the compaction, released when the
// model's BLAS goes.
struct RtLiveBlas {std::atomic<uint64_t> models{},placed_bytes{};};
// A structure's placed size: the pooled buffer heaps place at 64 KB (DeviceQueues::CreateStreamed).
constexpr uint64_t RtPlaced(uint64_t bytes) noexcept {return (bytes+65535)&~uint64_t(65535);}
struct RtModelBlas {
    enum class State : int {building,built,compacting,ready,failed};
    std::atomic<State> state{State::building};
    uint32_t postbuild_slot{UINT32_MAX};                 // its compacted size's slot (RtBlasRegistry::kPostbuildSlots)
    uint32_t geometries{},skipped{};uint64_t triangles{},built_bytes{},compacted_bytes{};
    // The structure the rays use, read by any thread (a frame's TLAS keeps the one it read until that frame completed): the built
    // one, swapped for the compacted one by the frame owner (T0 final review L4).
    Microsoft::WRL::ComPtr<ID3D12Resource> Structure() const {const std::lock_guard hold(structure_lock_);return structure_;}
    void SetStructure(Microsoft::WRL::ComPtr<ID3D12Resource> structure,uint64_t placed);
    RtModelBlas()=default;RtModelBlas(const RtModelBlas&)=delete;RtModelBlas& operator=(const RtModelBlas&)=delete;
    ~RtModelBlas();
private:
    friend class RtBlasRegistry;
    mutable std::mutex structure_lock_;Microsoft::WRL::ComPtr<ID3D12Resource> structure_;
    std::shared_ptr<RtLiveBlas> live_;uint64_t placed_{};   // counted in live_ once built
};

// What the registry has done (the native_rt_blas row). Since the start: models to pending; alive now: live_models, live_placed_bytes.
struct RtBlasCounters {
    // skipped: the ineligible slices (none in the game: ValidContent refuses such a model before its BLAS); compacted_bytes counts
    // the structures' 256-byte sizes, live_placed_bytes the 64 KB placed ranges they take; slots_free: the postbuild slots left.
    uint64_t models{},geometries{},skipped{},triangles{},built_bytes{},compacted_bytes{},ready{},failed{},pending{},slots_free{};
    uint64_t live_models{},live_placed_bytes{};
};

// The BLAS of every admitted model storage. Build: any thread (the storage queue); Advance: the frame owner, once a frame.
class RtBlasRegistry {
public:
    static constexpr uint32_t kPostbuildSlots=16384;   // models compacting at once
    // The model's BLAS recorded on its own ingress list (submitted ahead of the next frame list, after the buffer's upload, which
    // was committed earlier on the same queue). `buffer` must be in a state that includes NON_PIXEL_SHADER_RESOURCE. Null when no
    // slice is eligible; throws on a device failure.
    std::shared_ptr<RtModelBlas> Build(DeviceQueues& gpu,ID3D12Resource* buffer,std::span<const MeshSlice> meshes);
    // The compaction of at most `budget` BLAS whose build completed (one copy list for them; T0 final review M2: a zone's load
    // spread over frames), the large structures kept until that list completed; the compacted ones marked ready once their copy
    // completed. Returns how many advanced.
    static constexpr size_t kCompactionsPerAdvance=32;
    size_t Advance(DeviceQueues& gpu,size_t budget=kCompactionsPerAdvance);
    RtBlasCounters Counters() const;
    void Close() noexcept;   // drops the pending list and the postbuild buffers (after the queue's drain)
private:
    struct Postbuild;
    mutable std::mutex lock_;
    // Building or compacting, with its postbuild slot, given back when the model is reaped or was destroyed before that.
    // I-0120 F1: `built`, set when the build's list completed (or was dropped uncommitted): a destroyed model's slot is freed only then.
    struct Pending {std::weak_ptr<RtModelBlas> blas;uint32_t slot;std::shared_ptr<const std::atomic<bool>> built;};
    std::vector<Pending> pending_;
    std::shared_ptr<Postbuild> postbuild_;
    RtBlasCounters counters_{};
    std::shared_ptr<RtLiveBlas> live_=std::make_shared<RtLiveBlas>();
};

// I-0119 (R3a, R3-PLAN §3): one slice's material as its G-buffer programme writes it (rt_material.hlsli), with T3's alpha test
// (I-0117, R2-PLAN §3) as DS3's alpha-tested programmes make it. Its triangles: the indices (start in bytes, width) and the
// positions (float3 at byte 0 of slot 0) in the model storage's buffer; its UV0 element (first byte, stride, RtUv format); the
// NORMAL and TANGENT elements (R8G8B8A8_UINT, (v - 127) / 127, as the vertex programmes decode them; a stride 0: none). Its textures
// by role (the G-buffer programme's g_DiffuseTexture, g_SpecularTexture, g_BumpmapTexture, g_EmissiveTexture: the raster's CPU-only
// SRVs, kept by `textures`), each with its FC_TextureTilingScale row; FC_DifMapMulCol in `albedo` with the gloss scale
// (g_SpecularPower / 256)² in its w (I-0143: GXFlver_ColDif's FC_DynamicDiffuseColor whole, its w unread without a bump texture;
// the emission-only bodies' 0); the emissive colour. The alpha test (`alpha`): the diffuse texture's alpha when
// `alpha_texture`, times the vertex colour COLOR1.w where the DptA vertex programme reads it (T3 step review M1), against `ref`
// (FC_AlphaRef.x); none tested otherwise. `family`: the programme family's index (RtMaterialFamilies) for the control view's rows.
enum : uint32_t {RtUvSint16=0,RtUvFloat2=1,RtUvHalf2=2,RtUvFloat2Scaled=3,RtUvHalf2Scaled=4};   // 3, 4: x 1/2048 (a map blend's, R3c)
enum : uint32_t {RtAlphaColourNone=0,RtAlphaColourUnorm8=1,RtAlphaColourFloat4=2,RtAlphaColourBgra8=3};   // 3: B8G8R8A8_UNORM (its rgb read, R3c's face)
enum : uint32_t {RtTextureDiffuse=0,RtTextureSpecular=1,RtTextureBump=2,RtTextureEmissive=3,RtTextureRoles=4};
struct RtMaterialSlice {
    std::array<D3D12_CPU_DESCRIPTOR_HANDLE,RtTextureRoles> views{};std::array<std::shared_ptr<const void>,RtTextureRoles> textures;
    std::array<std::array<float,4>,RtTextureRoles> tiling{{{1,1,0,0},{1,1,0,0},{1,1,0,0},{1,1,0,0}}};
    uint32_t index_offset{},index_width{2},position_offset{},position_stride{},uv_offset{},uv_stride{},uv_format{};
    uint32_t normal_offset{},normal_stride{},tangent_offset{},tangent_stride{};
    std::array<float,4> albedo{1,1,1,0},emissive{0,0,0,0};
    bool material{};   // its programme set read (the records of the others: a triangle and the alpha test alone)
    // I-0143 tranche 1: an emission-only material (GXFlver_Col, ColZFeather; tranche 2, Sword: 12_scene_collect.inc), its albedo
    // 0 and its emissive texture the one its record needs a view of (the others: the diffuse's).
    bool emits_only{};
    bool alpha{},alpha_texture{};float ref{};
    uint32_t colour_offset{},colour_stride{},colour_format{RtAlphaColourNone};
    // I-0149 T6b (DESIGN §5.2): DS3's translucency at a hit, t = `translucency` × COLOR1.y (the G-buffer programme's GB1.y:
    // 0.1 × FC_TranslucencyScale, 0 without GX05), COLOR1 its own element here (RtAlphaColour* formats; RtAlphaColourNone with a
    // scale: the constant form, t the scale alone, HairIbl2's); 0: none.
    float translucency{};uint32_t translucency_offset{},translucency_stride{},translucency_format{RtAlphaColourNone};
    uint32_t keep{0xFF};   // T5: the ray bits (RtMask*) the slice answers (RtSliceKeep): a candidate of a ray with none is passed over
    uint32_t family{};
    bool unscrolled{};   // R3c: UV0 without the instance's VC_TexScroll (a map blend's vertex programmes read none)
    bool normal_half{},tangent_half{};   // R3c: NORMAL, TANGENT in R16G16B16A16_FLOAT (read as is), else R8G8B8A8_UINT
    // I-0119 R3c: a map blend's layers 1 to 3 (MultiBlend, FourBlend: GBUF-FAMILIES §16), each a record after the set's slices
    // (rt_material.hlsli): its diffuse, specular and bump textures in the reference roles with their rows; the first also the mask
    // (the emissive role's place), the vertex weights (its UV element: TEXCOORD1 or TEXCOORD2, RtWeight* format), the vertex colour
    // COLOR0 (its colour element) and the blend's parameters P0, P1, P2 and the layers' count in its albedo. Empty: one layer.
    // R3c (`mul`): a two-layer piece (ColDifSpcBumpMul and MulMask, GBUF-FAMILIES §3 and §4): `layers` holds its second layer, its
    // g_DiffuseTexture2, g_SpecularTexture2, g_BumpmapTexture2 with their rows, its UV (TEXCOORD0.zw, scrolled by VC_TexScroll_1), its
    // vertex frame's TANGENT1, the weight's COLOR1 (.w); with `mul_mask` its g_BlendMaskTexture in the emissive role, the mask's UV
    // element (TEXCOORD1.xy, or .zw in the lightmapped bodies; UV16, scrolled by VC_TexScroll_3) in its normal fields, and
    // FC_BlendMaskParam's .x and .z in its albedo.
    std::vector<RtMaterialSlice> layers;
    bool mul{},mul_mask{};
    // I-0143 tranche 2 (`blend_emissive`): the emissive two-layer map blend (MultiBlend2_et1_em and _em_lightmap): layer 0's emission
    // in the slice's emissive role, P3 in its emissive colour; `layers` its second layer (the mask, the weights, COLOR0, P0 to P2 as
    // the plain blend's) and, beyond the blend's layers' count, a record holding the second layer's emission in its emissive role.
    // The albedo lerped by the weight without the mask, the rest by the masked one; the emission lerped by the masked one.
    bool blend_emissive{};
    // I-0143 tranche 3 (`rock`): RockBlend and RockBlend_lightmap (their _Gbuf.ppo, read 2026-11-25): layer A's diffuse (row 1) and the
    // bump (row 13) in the slice's roles; `layers` one record: layer B's diffuse (row 2), the detail bump (row 14) in its bump role,
    // F0 (the material's constant) in its albedo's rgb with P0 in its w, the slope direction D in its emissive's rgb with P1 in its w
    // (not an emission: no emissive role). The bump's xy overlaid by the detail's, the albedo lerped from A to B by
    // saturate((dot(N, D) - 0.01 P0 (1 - dot(N, D))) (1 + P1)), N the bumped normal (rt_material.hlsli).
    bool rock{};
    // I-0143 tranche 3 (`interior`): Interior (its _Gbuf.ppo, read 2026-11-25): albedo 0, F0 its t2 (row 2) in the specular role, the
    // bump t4 (row 0) its normal and gloss (FC_SpcParam's scale in the albedo's w), its emission an atlas t3 of six faces (the
    // emissive role) sampled by interior mapping along the view, x (1 - F0) x the material's colour (the emissive colour's rgb);
    // `layers` one record: the bump's offset scale (its albedo's xy), the rooms' tiling (its albedo's zw), the back wall's depth (its
    // emissive's x). An emission-only material by its record (`emits_only`: its emissive view needed).
    bool interior{};
    // I-0143 tranche 4 (`blend_pulse`): MultiBlend2_et1_em_Mask2 and its _lightmap (their _Gbuf.ppo, read 2026-11-25): a
    // `blend_emissive` piece whose emission is x a pulse, one record after the second layer's emission record: lerp(t10.x (row 11, its
    // specular role) at UV + T (P7, P8), t2.x (row 8, its diffuse role) at UV + T (P5, P6), a² (3 - 2a)), a = |2 frac(P4 T) - 1|, T
    // the game's time; P5 to P8 in its albedo, P4 in its emissive's x.
    bool blend_pulse{};
    // I-0143 tranche 4 (`rim`): the bodies' cinder rim (C_ARSN_cinder and _cloth, C_ARSN_cinder_em and _cloth, SAT_Equip_em and _cloth:
    // their _Gbuf.ppo, read 2026-11-25), an emission added to the slice's: max(0, 1 - (saturate(N.V) + Mf)^Mp) x the atlas (row 0, the
    // record's specular role) at (noise (row 1, its diffuse role).x Mn + frac(Mt T), clamp((1 - TEXCOORD1.x) Mv, Mlo, Mhi)) x the
    // emissive's w x (1 - saturate(lum(F0) Ms)) (F0 the slice's specular role: the six bodies alike); `layers` one record: Mt, Mn, Mv,
    // Mlo in its albedo, Mhi, Mf, Mp, Ms in its emissive, TEXCOORD1 its UV element (RtWeight* format). The glow (C_ARSN_em and the
    // `_em` bodies: row 6 x Pg Mg) is the slice's own emissive role and colour.
    bool rim{};
    // I-0149 T4b (DESIGN §5.1 item 2): a dielectric, glass (the GXFlver_ColDifSpcBumpTrIbl family drawn at blend 2: NativeGlassProgrammes; the
    // crystals at T4c: `crystal`, below): its record flagged (RtRecordDielectric) so that path_glass finds the nearest one before the opaque depth.
    // Read by nothing else.
    bool dielectric{};
    // I-0149 T8a (its arms' second step review H1): the slice's diffuse role is the raster's white stand-in (a texture bound with no data yet,
    // the collect's NativeRtFallbackTexture): RtRecordDiffuseStandIn, so that the glass light never filters a pane over it (D-0197). Read by
    // rt_path.hlsli's PathGlassPane alone (the arms' builds).
    bool diffuse_stand_in{};
    // I-0149 T4c (t4/PLAN-T4C.md): a crystal, RecursiveCrystal decoded (its four textures, color_0 in the albedo's rgb and float_3_0, F0's
    // scale, in its w; color_1 in the emissive's rgb and float_2_0, the Fwd's screen shift, in its w): rt_material.hlsli's RT_RECORD_CRYSTAL
    // (its two-step normal, its gloss), a dielectric too.
    bool crystal{};
    // I-0144 12.1 suite 12 (`flow`): the lava, FlowmapVertexOffset_em (its _Gbuf.ppo and _Gbuf.vpo read 2026-12-07: the census's asm/,
    // evidence/I-0144/artifacts/s12-lava): its four textures in the roles (albedo t1 row 6, F0 t6 row 1, bump t4 row 3, emission t5 row 2),
    // each sampled twice along the flow map and lerped, the emission x P7 (the emissive colour) x TEXCOORD2.rgb; `layers` one record:
    // the flow map (t3, row 4) in its diffuse role, the flow's speed P2, its strength P3 and UV0's scroll S in its albedo, TEXCOORD2
    // its UV element (RtWeight* format). rt_material.hlsli's RT_RECORD_FLOW. I-0149 « Next » 7: its character form too, FlowmapVertexOffset
    // (C[FlowVertexOffset].mtd; its _Gbuf.ppo read 2026-12-13): the same rows but F0 at t5, no emission (no row 2, no TEXCOORD2, no GB5) and
    // no scroll: three textures in the roles, its flow record's scroll 0 and no UV element (uv_stride 0). `flow_emission` tells the forms
    // apart (the lava's true): the lava alone requires its emission's view and TEXCOORD2.
    bool flow{};
    bool flow_emission{};
    // I-0149 T8v (the worms' vertex displacement, FlowmapVertexOffset_Gbuf.vpo and _Gbuf_Skin.vpo): the character form's displacement map D (its
    // texture row 5, the vertex programme's t2) with its tiling row, speed (`_snp_0_float_0_0`) and height (`_snp_0_float_1_0`), and the vertex
    // elements the skinner reads (TEXCOORD0's byte, R16G16_SINT or R16G16B16A16_SINT's first two words; TEXCOORD1's byte and RtWind* format, its x the lift); `on`: all set.
    struct Displace {D3D12_CPU_DESCRIPTOR_HANDLE view{};std::shared_ptr<const void> texture;std::array<float,4> tiling{1,1,0,0};float speed{},height{};uint32_t uv_offset{},lift_offset{},lift_format{};bool on{};} displace;
    // I-0149 T8b step 3 (DESIGN-T8 §4; `water_bump`, only with the caustics on: D-0359's default since step 4): a water drawn by GXFlver_WaterBumpTri
    // (fwd_WaterBumpTri.asm 373 to 447, WaterBumpTri_Fwd.vpo.asm): its normal the sum of three bump layers, t3 at UV0.xy (TEXCOORD0.xy x
    // VC_TexScroll_0), t10 at UV0.zw (TEXCOORD0.zw x VC_TexScroll_1), t16 at UV1 (TEXCOORD1.xy x VC_TexScroll_2), each tiled by its row (3, 10,
    // 16) and scrolled by FC_GlobalTime x FC_WaterNormalUvScrollSpeed (.xy, .zw) or FC_WaterMiddleUvScrollSpeed (.xy), after a parallax offset
    // (FC_ParallaxParam) from the layers' heights. Its record the one its G-buffer programme gives, whole (with no programme: the triangle
    // alone); `layers` one record appended: t3, t10, t16 in the diffuse,
    // specular and bump roles with their rows, TEXCOORD0 in its UV element (.zw 4 bytes on), TEXCOORD1 in its lightmap element, NORMAL and
    // TANGENT (TANGENT0, the pixel programme's T), FC_WaterNormalUvScrollSpeed in its albedo, FC_WaterMiddleUvScrollSpeed.xy and
    // FC_ParallaxParam.xy in its emissive. Read by rt_path.hlsli's photons alone (CausticWaterNormal).
    bool water_bump{};
    // R3c: the skin's albedo curve (GXFlver_SkinIbl, SkinIbl_Bloody, SkinSSSIbl_Bloody: GBUF-FAMILIES §17), the diffuse texel t made
    // saturate(sqrt(t) + FC_SkinMatchColor)² before FC_DifMapMulCol; the colour the instance's (RtInstance::skin). `hair`: the hair's
    // (GXFlver_HairIbl and its variants), saturate(sqrt(t) × FC_SkinMatchColor)².
    bool skin{},hair{};
    // I-0149 « Next » 7 (T8v): the eyes (GXFlver_EyeIbl, EyeIbl_Bloody), `skin` set too: the skin's curve with the tint scaled by the
    // diffuse texel's alpha (saturate(sqrt(t.rgb) + FC_SkinMatchColor.rgb × t.a)²); rt_material.hlsli's RT_RECORD_EYE.
    bool eye{};
    // R3c (`face`): the FaceGen face (GXFlver_FgFaceIbl, FgFaceIbl_Bloody, FgFaceSSSIbl_Bloody: GBUF-FAMILIES §17), a `mul` piece whose
    // second diffuse is the composed face image, lerped by COLOR0.w (the second layer's colour element) and the result times COLOR0.rgb;
    // `skin` curves layer 0 before the lerp, `face_both` the face image too (the _Bloody bodies).
    bool face{},face_both{};
    // I-0117 T6: its G-buffer vertex programme moves it by the wind (it reads VC_ForceParam): TEXCOORD1's format (RtWind*) and byte
    // in the vertex (slot 0); not part of its record (the wind moves the positions, RtSkinner).
    uint32_t wind{},wind_offset{};
    // I-0125 R6a (R6-PLAN §1): the ambient its G-buffer programme writes into GB4 (RtAmbient*): the lightmapped bodies' (t26 and t27,
    // the instance's lightmaps, sampled at `lightmap_offset`, `lightmap_stride` in `lightmap_format`: the lightmap UV element's two
    // values / 2048) or the others' (the instance's SH rows); a lightmapped slice whose element is not read has a stride 0 (its hits'
    // ambient counted missing).
    uint32_t ambient{},lightmap_offset{},lightmap_stride{},lightmap_format{};   // the final review's H1: its UV's format (RtUv*)
    // I-0125 R6d (R6-PLAN §7): an unlit forward slice (drawn forward only, by one of the sky's three unlit forward programmes) and its
    // row's blend (RtForwardBlend's two factors). The reflection rays that meet no surface compose these slices. `forward_kind` its
    // programme (RtForward*): GXFlver_Col_Fwd's (the dome: its diffuse in the diffuse role with its row 0, COLOR1 in the colour element,
    // apart from the alpha test's, T3's DptA element: the fixes' step review L-b; FC_DynamicDiffuseColor in `albedo`), the scrolling
    // zenith's MultiBlend2_et1_nolight_MuitiBlendMask_Fwd or the cloud sheets' Fujir_Nolight_OpacityBlend_Fwd (their parts in its
    // fields and its layer record: 12_scene_collect.inc).
    bool forward{};uint32_t forward_blend{},forward_colour_offset{},forward_colour_stride{},forward_colour_format{},forward_kind{};
};
enum : uint32_t {RtForwardCol=0,RtForwardBlendMask=1,RtForwardOpacity=2};   // 2: the cloud sheets' Fujir_Nolight_OpacityBlend_Fwd
// I-0125 R6d: a forward slice's blend as its row's (NativeOrdinaryForwardBlend; colour ADD only): the source factor in bits 0-3, the
// destination's in 4-7 (RtFactor*); opaque (ONE, ZERO) for a row drawn unblended. The record's word adds the kind (RtForward*) in bits 8-11.
enum : uint32_t {RtFactorZero=0,RtFactorOne=1,RtFactorSrcAlpha=2,RtFactorInvSrcAlpha=3};
constexpr uint32_t RtForwardBlend(uint32_t source,uint32_t destination) noexcept {return source|destination<<4;}
enum : uint32_t {RtAmbientNone=0,RtAmbientDol=1,RtAmbientSh=2};
enum : uint32_t {RtWeightUnorm8=1,RtWeightFloat4=2,RtWeightHalf4=3,RtWeightUnorm16=4};
// An instance's slices (by GeometryIndex) and the buffer their triangles and vertices are read from (the model storage's).
// `non_opaque`: a slice alpha-tested, or slices answering different rays (T5's mixed sets): its instances FORCE_NON_OPAQUE.
// `skin`: a slice with the skin's or the hair's curve (its instances read their FC_SkinMatchColor). `wind` (T6): a slice moved by
// the wind (its instances skinned while their wind blows).
// I-0125 R6a: `dol`, `sh`: a slice of each ambient (its instances read their rows and, for `dol`, their lightmaps).
// I-0125 R6d: `forward`, a forward slice (its instances read their forward block: RtForwardRow).
struct RtMaterialSet {Microsoft::WRL::ComPtr<ID3D12Resource> buffer;std::vector<RtMaterialSlice> slices;bool non_opaque{},skin{},wind{};
    bool dol{},sh{},forward{};
    // I-0149 T8b step 3 (its fifth step review's H1): a set made only for the photons (a model whose only records are water slices'
    // RtRecordWaterBump): its instance's row keeps count 0 for every other ray (as with no set: no positions, no ambient) and, unskinned,
    // its records' count in lit.x's bits 8 up.
    bool photons_only{};
    // I-0149 T8b step 4 (its step review's L2): a slice of the set holds the water's layer (water_bump), set once at the collect, so that
    // RtMaterialTable::Encode counts the frame's water (the caustics' skip) without walking the slices every frame.
    bool water{};};
// Whether two sets give the same records (the same buffer, textures and views, every field): a set made again equal to the one it
// replaces keeps the former, so its records stay in the table (a texture still at its stand-in remakes its set every 30 walks).
bool RtSameMaterials(const RtMaterialSet& a,const RtMaterialSet& b) noexcept;
// One slice's record for the shader (rt_material.hlsli's RtMaterialRecord): 240 bytes (I-0149 T6b), in the material table (RtMaterialTable).
// I-0125 R6a: its ambient (RtAmbient*) and its lightmap UV's first byte, stride and format (RtUv*). R6d: a forward slice's blend
// (RtRecordForward: RtForwardBlend's word).
enum : uint32_t {RtRecordAlpha=1,RtRecordAlphaTexture=2,RtRecordNormal=4,RtRecordTangent=8,RtRecordMaterial=16,RtRecordLayers=32,RtRecordUnscrolled=64,RtRecordNormalHalf=128,RtRecordTangentHalf=256,
    RtRecordMul=512,RtRecordMulMask=1024,RtRecordSkin=2048,RtRecordHair=4096,RtRecordFace=8192,RtRecordFaceBoth=16384,RtRecordForward=32768,
    RtRecordBlendEmissive=65536,   // I-0143 tranche 2: a map blend with its layers' emissions (RtMaterialSlice::blend_emissive)
    RtRecordRock=131072,   // I-0143 tranche 3: RockBlend (RtMaterialSlice::rock: its layer record at `extension`, not a blend's layers)
    RtRecordInterior=262144,   // I-0143 tranche 3: Interior (RtMaterialSlice::interior: its layer record at `extension`)
    RtRecordBlendPulse=524288,   // I-0143 tranche 4: an emissive blend's pulse (RtMaterialSlice::blend_pulse: its record after the emission's)
    RtRecordRim=1048576,   // I-0143 tranche 4: the cinder rim (RtMaterialSlice::rim: its layer record at `extension`)
    RtRecordDielectric=2097152,   // I-0149 T4b: a dielectric slice (RtMaterialSlice::dielectric: path_glass's t44)
    RtRecordDiffuseStandIn=4194304,   // I-0149 T8a: RtMaterialSlice::diffuse_stand_in (the bit of the facing diagnostic's culling class, retired 2026-11-29)
    RtRecordCrystal=8388608,   // I-0149 T4c: a crystal (RtMaterialSlice::crystal)
    RtRecordFlow=16777216,   // I-0144 12.1 suite 12: the lava's flow and its character form's (RtMaterialSlice::flow: its layer record at `extension`)
    RtRecordWaterBump=33554432,   // I-0149 T8b step 3: WaterBumpTri's three normal layers (RtMaterialSlice::water_bump: its layer record at `extension`)
    RtRecordEye=67108864};   // I-0149 « Next » 7 (T8v): an eye (RtMaterialSlice::eye, with RtRecordSkin): the skin's curve, the tint × the diffuse texel's alpha
struct RtMaterialRecord {
    uint32_t buffer,index_offset,index_width,keep,uv_offset,uv_stride,uv_format,flags;
    uint32_t position_offset,position_stride,normal_offset,normal_stride,tangent_offset,tangent_stride,family;float ref;
    uint32_t colour_offset,colour_stride,colour_format,extension;   // R3c: the first layer record's index in the table (RtRecordLayers: a blend's; RtRecordMul: a Mul piece's second layer)
    std::array<uint32_t,RtTextureRoles> textures;
    std::array<std::array<float,4>,RtTextureRoles> tiling;
    std::array<float,4> albedo,emissive;
    uint32_t ambient,lightmap_offset,lightmap_stride,lightmap_format;
    uint32_t forward,forward_colour_offset,forward_colour_stride,forward_colour_format;
    float translucency;uint32_t translucency_offset,translucency_stride,translucency_format;};   // I-0149 T6b (RtMaterialSlice's)
static_assert(sizeof(RtMaterialRecord)==240);
// One instance's row for the shader (rt_material.hlsli's RtInstanceRow), by its index in the top level: its scroll row
// (cbTexScroll VC_TexScroll_0), a skinned instance's positions (their raw view's slot, ~0 for a placed instance) and its slices'
// first vertices there (the byte where they start in the frame's rows buffer; I-0143 tranche 3: the word before them its skinned frames'
// byte in the positions, ~0 none), its first record and its records' count (0: none);
// R3c: the scroll rows VC_TexScroll_1 and _3 (a Mul piece's second layer and mask), the skin's FC_SkinMatchColor; I-0117 T6: a
// skinned instance's vertex frame rows (RtInstance::frame; zero: none). I-0125 R6a: its ambient rows (RtInstanceAmbient: atlasUvScaleOffset,
// vDominantRotateParam, the SH rows and ShLightMask), whether its SH rows were read (lit.x bit 0; bit 1 its instances FORCE_NON_OPAQUE, a set's non_opaque: I-0144 12.1 suite 12; bits 8 up a photons-only set's record count, its count 0: I-0149 T8b step 3), its t26 and t27 lightmaps' slots (lit.y,
// lit.z; ~0 none) and cbTexHdrScaleParam's rgb (256 bytes). R6d: `forward` the byte of its forward block (RtForwardRow) in the
// frame's rows buffer, after the rows and the skinned bases (~0: none; R6d's final review: the block for its forward instances only, not
// in every row). The offsets rt_material.hlsli's RtRowOf reads asserted (R6d's final review).
struct RtInstanceRow {std::array<float,4> scroll;uint32_t positions,bases,first,count;std::array<float,4> scroll1,scroll3,skin;std::array<float,12> frame;
    std::array<float,4> atlas,rotate;std::array<float,16> sh;std::array<uint32_t,4> lit;std::array<float,3> hdr;uint32_t forward;};
static_assert(sizeof(RtInstanceRow)==256 && offsetof(RtInstanceRow,positions)==16 && offsetof(RtInstanceRow,scroll1)==32 &&
    offsetof(RtInstanceRow,scroll3)==48 && offsetof(RtInstanceRow,skin)==64 && offsetof(RtInstanceRow,frame)==80 && offsetof(RtInstanceRow,atlas)==128 &&
    offsetof(RtInstanceRow,rotate)==144 && offsetof(RtInstanceRow,sh)==160 && offsetof(RtInstanceRow,lit)==224 && offsetof(RtInstanceRow,hdr)==240 &&
    offsetof(RtInstanceRow,forward)==252);
// I-0125 R6d: a forward instance's block (rt_material.hlsli's RtForwardRowOf): its mulCol (cbInstanceData +0x70, the group's +0xD0 as
// ProduceInstanceRecord writes it) and its model's forward fog entry (cbFog's first 0x60 bytes: FogParam, FogCol, ExtFogParam,
// HeightFogParam, HeightFogCol, FogType; ProduceNativeForwardLight's). An instance has one only when both were read: the raster refuses
// the instance otherwise (R6d's final review: an unread mulCol was taken white), and the rays pass its forward slices over.
struct RtForwardRow {std::array<float,4> colour{};std::array<float,24> fog{};};
static_assert(sizeof(RtForwardRow)==112 && offsetof(RtForwardRow,fog)==16);
// I-0125 R6a: the cbInstanceData rows an instance's ambient reads, as the raster's record holds them (5B3D0: +0x30 atlasUvScaleOffset,
// +0xC0 vDominantRotateParam, +0x80..+0xBF the SH rows and ShLightMask); `sh_read` false when its lighting inputs were not read. Its
// lightmaps (a lightmapped set's): the t26 and t27 textures of its draw's lightmap set and their views (null: none), cbTexHdrScaleParam.
// I-0125 R6b: `light_set` its light and fog set (envData, NativeLightSetIndex of its group's keys), the hits' directional lights.
// I-0125 R6d: a forward set's block (RtForwardRow; null: none), its mulCol and fog read once the frame's light blocks are made, one
// block a draw group (the collect's CollectNativeRtForwardBlocks, before the input is published).
// I-0144 RESULT-34 (its step review's M3): kRtLightSetUnknown, a set not found (a key the raster has not registered, or not read): every
// reader takes set 0's lights and fog for it as before (rt_reflect.hlsl and rt_path.hlsli clamp lit.w to the frame's sets), but the hits'
// built-in rule (HitBuiltIn) never counts it as set 0.
inline constexpr uint32_t kRtLightSetUnknown=0xFFFFu;
struct RtInstanceAmbient {std::array<float,4> atlas{1,1,0,0},rotate{0,0,0,1};std::array<float,16> sh{};bool sh_read{};uint32_t light_set{kRtLightSetUnknown};
    std::array<std::shared_ptr<const void>,2> lightmaps;std::array<D3D12_CPU_DESCRIPTOR_HANDLE,2> views{};std::array<float,4> hdr{1,1,1,1};
    std::shared_ptr<const RtForwardRow> forward;};
// The draw group's four scroll rows (cbTexScroll VC_TexScroll_0 to _3, its first 64 bytes), the identity when unread.
using RtScrollRows=std::array<float,16>;
constexpr RtScrollRows kRtScrollIdentity{1,1,0,0,1,1,0,0,1,1,0,0,1,1,0,0};

// I-0117 (R2 T1): one instance of a model's BLAS in the top level.
struct RtInstance {
    std::array<float,12> transform{};   // 3x4 row-major, translation at [3], [7], [11]: DS3's placement as it keeps it, DXR's layout
    Microsoft::WRL::ComPtr<ID3D12Resource> blas;   // the structure read at the collect, held until the frame that traces it completed
    uint32_t id{};        // InstanceID (24 bits)
    uint8_t mask{};       // InstanceMask (RtMask*)
    uintptr_t model{};    // I-0141 tranche 31: its model object (the collect's candidate), named by the census's rows; 0 where not set
    // I-0119 R3a: its slices' materials (null: none read; every slice opaque) and its scroll rows (cbTexScroll VC_TexScroll_0 to _3,
    // the draw group's first 64 bytes; R3c reads _1 and _3); R3c: its FC_SkinMatchColor (PS cbModelParam +0x60: the draw group's
    // +0x40, or the part's appearance colour; read for a set with the skin's or hair's curve; unread: rgb 0, w -1, each curve's identity in the shader).
    std::shared_ptr<const RtMaterialSet> materials;RtScrollRows scroll=kRtScrollIdentity;std::array<float,4> skin{};
    RtInstanceAmbient ambient;   // I-0125 R6a
    // A skinned instance's positions (its BLAS's vertices, in the world) and each slice's first vertex there; null for a placed one.
    Microsoft::WRL::ComPtr<ID3D12Resource> positions;std::shared_ptr<const std::vector<uint32_t>> bases;
    uint32_t frames=~0u;   // I-0143 tranche 3: the byte of its skinned frames in `positions` (~0: none; its triangle's normal)
    // I-0117 T6: a skinned instance whose slices keep their vertex frame (a placed model moved by the wind: the Grass programmes
    // rotate NORMAL and TANGENT by the placement alone): that placement's rows, by which its records' frames are rotated; zero
    // for the others (I-0143 tranche 3: their skinned frames, `frames`, else their triangle's normal).
    std::array<float,12> frame{};
};
// The instance mask bits (R2-PLAN §3 T1), from the engine's categories (T0's walks): the main view's, the sun casters' 0x02, the
// local casters' 0x04, the reflection's 0x10; 0x80 an instance in none of them. T5: 0x10 an instance of the main view with a slice
// that is not a surface (RtInstanceMask; forward-only, transparent, an overlay): seen by the eye, not a G-buffer surface.
// I-0125 R6c: 0x20 a water slice's (a g_GXFT_PlanarReflection material: the water's own rays find its surface), on an instance the
// eye sees (its view or forward bit).
// I-0144 « Next » 4b: 0x40 (RtMaskLocalAdded) the surfaces the local lights' rule (D-0318) adds: under the split (D-0318's default) met over the whole
// segment by every light but a kRtLightNoAdded one (the visible emitters' lights alone); without it (no-rt-local-split.flag) no instance carries it: the added surfaces take RtMaskLocal, met by every light;
// a slice that casts answers it (RtSliceKeep). The near, facing and unshadowed diagnostics retired 2026-11-29.
enum : uint8_t {RtMaskView=1,RtMaskSun=2,RtMaskLocal=4,RtMaskReflection=8,RtMaskForward=0x10,RtMaskWater=0x20,RtMaskLocalAdded=0x40,RtMaskOther=0x80};
// I-0144 5f (Thomas 2026-11-30: the eclipse's disc transparent to the light and to the traced fog): bit 22 of an instance's id (its InstanceID), the
// collect's sky rule met (12_scene_collect's mask_of, not under rt-sky-casts.flag); the index below it, bit 23 a skinned instance's. Read by fog_apply
// (rt_reflect.hlsl's RT_INSTANCE_SKY): a sky's surface is not fogged. The diagnostics that index by the id take it off (rt_view.hlsl).
inline constexpr uint32_t kRtInstanceSky=1u<<22;
// I-0144 12.1 suite 12 (01's NativeSunBuiltIn): bit 21 of an instance's id, an engine's sun caster (its candidate, or a joined
// duplicate's, had RtMaskSun from the engine's category 0x02 before D-0316's rule could add it: 12_scene_collect's mask_of), a caster
// the original's cascades drew; read by rt_shadow.hlsl's RtSunEngineOnly (RtSunConstants::builtin_sets) and (D-0361) by the
// rays' hits (rt_material.hlsli's RtOccludedEngine, RtReflectConstants::builtin_sets: I-0144 RESULT-34). The diagnostics that index
// by the id take it off (rt_view.hlsl).
inline constexpr uint32_t kRtInstanceSunEngine=1u<<21;
// I-0117 (R2 T5): what an instance's slices are, by DS3's material classes (ClassifyModelMaterial, 142130: 1 opaque, 4 alpha-tested,
// 0x100 emissive, the G-buffer rows' classes of 57A20; 2 transparent, 0x80 forward, 8 and 0x10 decals, the forward rows'), over its
// LOD-0 slices; whether one of them casts (RtSliceCasts: the cascade row's rule). Not known while a slice's programme set is not
// built (the masks then stay the engine's).
struct RtSurfaceClasses {bool known{};uint32_t classes{};bool casts{};
    bool surfaces{};   // a slice is a surface: of a G-buffer class and writing depth (no g_GX_bDisableDepthWrite)
    bool mixed{};      // its slices answer different rays (RtSliceKeep): their records pass the others over
    bool overlays{};   // a slice is not a surface
    bool translucent{};   // I-0118 R5c: a transparent slice casts (RtSliceCasts)
    bool water{};};       // I-0125 R6c: a slice is water (RtMaskWater: g_GXFT_PlanarReflection)
constexpr uint32_t kRtGbufferClasses=0x105;   // 1 | 4 | 0x100
constexpr uint32_t kRtTransparentClass=2;
constexpr uint32_t kRtForwardClass=0x80;   // I-0144 5f: a forward-only slice's class (142130), the sky's dome
// I-0118 R5c: whether a slice casts, by the cascade row's rule (57A20's passes 1..4, class mask 0x107; 140680 refuses a Decal and
// its material's no-cast byte; a water or refraction material, g_GXFT_PlanarReflection or g_GXFT_Refraction (its policy's flags
// 0x30), is a kind-0x27 draw with the rows 0x24 and 0x27 alone, WT-1; the local faces take the same row, I-0106): a surface (a
// G-buffer class, its depth written), or a transparent slice (class 2: the hair's `HR_A` slices of the row 0x29, FaceGen's `FG_A`
// pieces), which the cascades draw whatever its depth write. Explicit policy: a G-buffer slice drawn without a depth write (the
// High Wall's sky, m45's grime cards) does not cast, though the cascades would draw it (T5 final review L1). The original cuts a
// caster at the cascades' extent, which the rays do not have for any class; the engine's category byte keeps the forward-only sky
// pieces seen so far out (category 1: no sun or local bit).
bool RtSliceCasts(uint32_t cls,bool surface,bool decal,bool no_cast,bool water) noexcept;
// One slice's ray bits: a surface (a G-buffer class, its depth written) answers every ray but RtMaskForward's, the sun's and the
// local lights' only when it casts; any other slice (forward-only, transparent, an overlay drawn without a depth write)
// RtMaskForward's and the reflection's, never the view's, and the casters' when it casts (R5c: a transparent slice).
// I-0125 R6c: a water slice also answers RtMaskWater's rays.
uint8_t RtSliceKeep(bool surface,bool casts,bool water=false) noexcept;
// The instance's mask from its engine bits (the categories' RtMask*) and its slices: with no surface slice (the sky's dome and
// clouds, glass, an overlay's own piece) the view bit becomes RtMaskForward, with some it gains it; with no slice that casts,
// no sun or local bit; an empty mask RtMaskOther.
uint8_t RtInstanceMask(uint8_t engine_bits,const RtSurfaceClasses& surface) noexcept;
// The instance records (D3D12_RAYTRACING_INSTANCE_DESC, 64 bytes each) of `instances` at `out`; each names its first record in
// the material table (InstanceContributionToHitGroupIndex: `firsts`, one an instance, RtMaterialTable::Encode's), and one whose
// set is non-opaque is FORCE_NON_OPAQUE (its candidates reach the ray query's alpha test); with no table (empty `firsts`) every
// instance is opaque.
void RtFillInstanceDescs(std::span<const RtInstance> instances,D3D12_RAYTRACING_INSTANCE_DESC* out,std::span<const uint32_t> firsts={}) noexcept;

// I-0117 (R2 T2, R2-PLAN §3): the skinned geometry. A model posed by a palette of more than one row (an assembled character's
// parts, a map item or an object with bones) has its own BLAS a placed instance, over its world positions, which a compute pass
// (rt_skin.hlsl) writes from the model storage's vertices and the pose's rows as DS3's vertex programmes do, again whenever the
// pose changed; the BLAS is then refitted in place (PERFORM_UPDATE), rebuilt every kRebuildAfter refits. Its slices keep the
// storage's order, so a ray query's GeometryIndex() is still the slice. T6: a placed model whose Grass programmes move it by the
// wind (its wind block set) is such an instance too, its slices placed by the world row (mode 3) and moved as the programmes move
// them, skinned again whenever its wind block changed (its time: every frame while it blows).
// One slice of a skinned instance: the storage's slice and how its vertices are placed (the vertex layout's elements).
struct RtSkinSlice {
    MeshSlice slice;
    // 0 excluded (an empty geometry: the mesh not drawn, or its layout not supported), 1 rigid (the bone in NORMAL.w), 2 blended,
    // 3 the instance's world row (T2c: a cloth mesh's simulated copy in model space, which the _cloth programmes place by VC_World).
    uint32_t mode{};
    uint32_t index_offset{},index_format{};     // the bone indices' byte offset in the vertex; 0 R8G8B8A8_UINT, 1 R16G16B16A16_UINT
    uint32_t weight_offset{},weight_format{};   // 0 R8G8B8A8_UNORM, 1 R16G16B16A16_UNORM, 2 R16G16B16A16_SNORM, 3 R32G32B32A32_FLOAT
    uint32_t palette{};   // 0 the pose's current rows, 1 its auxiliary rows (the cloth route)
    uint32_t cancel{};    // 1: its cancel rows applied first (a programme reading VS b12), 0 none
    // T2b: where its vertices are read: 0 the storage (at the slice's vertex offset), k > 0 the instance's sources[k - 1] (a physics
    // stream, the engine's rewrite of that mesh's vertex slot 0) from `source_offset`; the indices always the storage's.
    uint32_t source{},source_offset{};
    // T5: 1 when a blended slice's BLENDINDICES and BLENDWEIGHT are in the mesh's second stream (slot 1: the slice's vertex_offset2
    // and stride2, the storage's; the face's FG_A models, i117-t5d), their offsets then in that stream's vertex.
    uint32_t blend_stream{};
    // T6: the wind (RtWind*: the Grass programmes' VC_ForceParam displacement after the placement) and its TEXCOORD1's byte in the
    // vertex (slot 0); none without the instance's wind block.
    uint32_t wind{},wind_offset{};
    // I-0143 tranche 3: its vertex frame in the vertex (slot 0, the source's), rotated as the vertex programmes rotate it (the
    // palette's 3x3, the _GBuf_Skin programmes' blended rows, after the cancel's: SAT_Equip's and C_ARSN_cinder's, OBSERVED; mode 3
    // by the world row's as the positions, INFERRED: no _cloth programme read for the frame) for the rays' shading
    // normal: NORMAL's byte and format (RtSkinFrame*: 0 none), TANGENT's and TANGENT1's (R8G8B8A8_UINT only, as the material reads them).
    uint32_t normal_offset{},normal_format{},tangent_offset{},tangent_format{},tangent1_offset{},tangent1_format{};
    // I-0149 T8v: 1 when the slice is displaced along its NORMAL by the displacement map (RtMaterialSlice::displace; mode 1 or 2, no cancel, no wind),
    // its TEXCOORD0's and TEXCOORD1's bytes in the vertex (slot 0, the source's) and TEXCOORD1's RtWind* format.
    uint32_t displace{},displace_uv_offset{},displace_lift_offset{},displace_lift_format{};
    bool operator==(const RtSkinSlice&) const=default;
};
// TEXCOORD1 as R32G32B32(A32)_FLOAT, R16G16B16A16_FLOAT, R8G8B8A8_UNORM (the grass's FLVER UV1 Byte4C, i117-t6a) or B8G8R8A8_UNORM.
enum : uint32_t {RtWindNone=0,RtWindFloat3=1,RtWindHalf4=2,RtWindUnorm8=3,RtWindBgra8=4};
// I-0143 tranche 3: a frame element's format: R8G8B8A8_UINT ((v - 127) / 127) or R16G16B16A16_FLOAT (NORMAL only).
enum : uint32_t {RtSkinFrameNone=0,RtSkinFrameUint8=1,RtSkinFrameHalf4=2};
// The skinned frames (rt_skin.hlsl's, rt_material.hlsli's): after the positions, 12 bytes a vertex (NORMAL, TANGENT, TANGENT1 each
// R8G8B8A8_UINT as the vertex programmes decode it, normalised, w TANGENT's sign); an element the slice does not have 0x7F7F7F7F (zero).
constexpr uint32_t kRtSkinFrameBytes=12,kRtSkinFrameAbsent=0x7F7F7F7Fu;
// I-0117 T6: an instance's wind block as the Grass vertex programmes read cbvModelParam: VC_ForceParam (its +0x80..+0x48F, the
// animation block [anim+210] when anim+620 is set: 13b_prepare_model_frame.inc) then VC_ModelSizeParam (its +0x4B0: group+0x60).
constexpr uint32_t kRtWindForceBytes=0x410,kRtWindBytes=kRtWindForceBytes+16;
using RtWindBlock=std::array<uint8_t,kRtWindBytes>;
// The shader's record of a slice (rt_skin.hlsl): 32 words (128 bytes); T5: the blend elements' stream (its first vertex's byte in the
// storage and its stride; a stride 0: the vertex's own stream); T6: the wind and its TEXCOORD1's byte in the vertex; I-0143 tranche 3:
// its frame elements' bytes in the vertex and their formats (`frame`: NORMAL's in bits 0-1, TANGENT's 2-3, TANGENT1's 4-5; 0 none).
// I-0149 T8v: the displacement (`displace` the bindless slot of its map, ~0u none: RtSkinRecords leaves it ~0u, RtSkinner::Encode fills it;
// its TEXCOORD0's byte, TEXCOORD1's byte and format, the map's tiling row, speed and height), then two pads.
struct RtSkinRecord {uint32_t source_offset,stride,vertices,first,mode,index_offset,index_format,weight_offset,weight_format,palette,cancel,source,
    blend_offset,blend_stride,wind,wind_offset,normal_offset,tangent_offset,tangent1_offset,frame,
    displace,displace_uv,displace_lift,displace_lift_format;float displace_tiling[4],displace_speed,displace_height;uint32_t pad0,pad1;};
static_assert(sizeof(RtSkinRecord)==128);
// The records of `slices` (the excluded ones too, with no vertex) and the vertices they need in all; `source_bytes`: the storage's
// size, then each further source's. A slice that cannot be skinned (its vertices past its source's bytes or its indices past the
// storage's, an element past the vertex or not 4-byte aligned, a source not given) is excluded; T6: a wind element so placed, or
// of an unknown format, leaves the slice without its wind (its rest pose). I-0143 tranche 3: a frame element misaligned, past the
// vertex or of a format not taken (half for NORMAL only) is dropped, the slice kept; TANGENT only beside a NORMAL kept, TANGENT1 only
// beside a TANGENT kept. I-0149 T8v: a displacement (`displace`) whose elements are misaligned, past the vertex or of an unknown format, or
// on a slice that is not rigid or blended, with a wind, or without a NORMAL kept, is dropped, the slice kept (its displace_lift_format 0).
uint64_t RtSkinRecords(std::span<const RtSkinSlice> slices,std::span<const uint64_t> source_bytes,std::vector<RtSkinRecord>& out);
using RtPoseRows=std::vector<std::array<float,12>>;
// The palette rows `slices` index, by role (0 the current rows, 1 the auxiliary rows, 2 the cancel rows), read from the storage's
// bytes as rt_skin.hlsl reads them: a rigid slice's NORMAL.w, a blended slice's four BLENDINDICES (a zero weight still reads its
// row: 0 times a row not finite is not finite, in the programme as in the shader), the cancel's role with the cancel; a world-row
// slice (mode 3) none. `all`: a role some slice reads from another source (a physics stream, a cloth copy: indices only the GPU
// sees) or past `bytes`: every row. Sorted, each row once.
struct RtSkinRows {std::array<std::vector<uint32_t>,3> rows;std::array<bool,3> all{};};
RtSkinRows RtSkinRowsOf(std::span<const uint8_t> bytes,std::span<const RtSkinSlice> slices);
// A skinned instance's GPU state: its positions, its BLAS (ALLOW_UPDATE) and when it was last written. The recording thread only.
struct RtSkinnedBlas {
    Microsoft::WRL::ComPtr<ID3D12Resource> positions,structure;
    uint64_t positions_bytes{},structure_bytes{},update_scratch{},build_scratch{};
    std::array<uint64_t,2> generation{};bool built{};uint32_t updates{};   // the pose and stream generations last written; refits since the last build
    bool failed{};   // no vertex it can skin (its slices fixed): left out of the rays (T6: a placed model moved by the wind traced in its rest pose)
    uint32_t retry{};   // frames before its resources are tried again after a placement was refused (T2 step review L2)
    std::vector<uint32_t> vertices;   // each slice's vertices at its first build (a refit must keep its geometries)
    std::shared_ptr<const std::vector<uint32_t>> bases;   // I-0119 R3a: each slice's first vertex in `positions` (its record's `first`)
    uint32_t frames=~0u;   // I-0143 tranche 3: the byte of its skinned frames in `positions` (~0: none written)
    float time{};bool timed{};   // I-0149 T8v: the time (FC_GlobalTime) its displaced positions were written at
    std::weak_ptr<const RtMaterialSet> still;   // I-0149 T8v: the material set with which its pose's records displace nothing (not skinned again for the time)
    std::weak_ptr<const RtMaterialSet> written;bool displaced_written{};   // I-0149 T8v (the fifth step review's M1, the ninth's L2): the set its positions were written displaced with, every slot granted (else reset), and whether displaced
};
struct RtSkinnedInstance {
    std::shared_ptr<RtSkinnedBlas> blas;              // kept across frames for this instance by the collect
    Microsoft::WRL::ComPtr<ID3D12Resource> source;    // the model storage's buffer (its vertices and indices)
    std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> sources;   // T2b: its physics streams' buffers (RtSkinSlice::source - 1)
    // What keeps the sources' memory until the frame completed: their upload versions (a pooled upload buffer goes back to its pool
    // when its version's last holder goes, not its resource's).
    std::vector<std::shared_ptr<const void>> owners;
    std::shared_ptr<const std::vector<RtSkinSlice>> slices;
    std::array<std::shared_ptr<const RtPoseRows>,3> palettes;   // current, auxiliary, cancel (null: not bound)
    std::array<float,12> world{1,0,0,0, 0,1,0,0, 0,0,1,0};      // T2c: VC_World for the mode-3 slices (the cloth instance frame since I-0113 tranche 37)
    std::shared_ptr<const RtWindBlock> wind;                    // T6: its wind (null: its slices' wind not applied)
    bool framed{};   // T6: a placed model moved by the wind: its vertex frame by `world` (RtInstance::frame)
    Microsoft::WRL::ComPtr<ID3D12Resource> rest;   // T6: its storage's BLAS, traced at `world` when it cannot be skinned (null: left out)
    // The pose's (a new one each pose update), and its physics streams' and cloth copies' with the cloth frame when a mode-3 slice
    // reads it and its wind block (T6) when it has one (0: none).
    std::array<uint64_t,2> generation{};
    uint32_t id{};uint8_t mask{};
    uintptr_t model{};   // I-0144 tranche 2 step 5: its model object (the collect's candidate), named by the sky census's rows; 0 where not set
    bool hold{};   // its pose has a row not finite: not skinned again, its last positions traced (T2 final review M2)
    std::shared_ptr<const RtMaterialSet> materials;RtScrollRows scroll=kRtScrollIdentity;std::array<float,4> skin{};   // R3a, R3c: as RtInstance's
    RtInstanceAmbient ambient;   // I-0125 R6a: as RtInstance's
};
// What the skinning did in a frame (the native_rt_walk row's T2 part).
// bytes: the positions and structures of the instances skinned so far (the frame's scratch apart); T6: winds, the instances skinned
// with their wind, of them, and their vertices; I-0149 T8v: displaced, the instances skinned with a displaced slice, and their displaced vertices;
// refused, the instances with a displacement map's slot refused (no slot allocatable: every one live or awaiting its fence; tried again each frame, counted each time).
struct RtSkinCounters {uint64_t instances{},builds{},refits{},vertices{},failed{},bytes{},winds{},wind_vertices{},displaced{},displaced_vertices{},refused{};};
// The skinning of a frame's skinned instances, on the frame's list before its top level: the ones whose pose changed (or never
// written) skinned, then built (first, or after kRebuildAfter refits) or refitted; each one built becomes an instance of the top
// level with the identity transform (its positions are in the world); T6: one left out with a `rest` structure traced in its rest
// pose at `world` instead (counted with the left out). Throws on a device failure.
class RtSkinner {
public:
    static constexpr uint32_t kRebuildAfter=120;   // refits before a rebuild (a refit keeps the first build's tree: quality drifts)
    using Upload=std::function<UploadArena::Range(uint64_t bytes)>;
    // I-0149 T8v: `heap` and `time` (FC_GlobalTime) for the displaced slices (a null or closed heap: none displaced).
    void Encode(DeviceQueues& gpu,ID3D12GraphicsCommandList4* list,const Upload& upload,std::span<const RtSkinnedInstance> skinned,
        std::vector<RtInstance>& out,RtSkinCounters& counters,BindlessHeap* heap,float time);
    uint64_t Bytes() const noexcept {return scratch_bytes_;}
    void Close(BindlessHeap* heap=nullptr,uint64_t ticket=0) noexcept;   // I-0149 T8v: `heap` and `ticket` give the displacement maps' slots back
private:
    // I-0149 T8v: the heap slots of the displacement views, by the view's handle and its texture; swept after 120 encodes unseen.
    struct DisplaceSlot {uint32_t slot;std::shared_ptr<const void> texture;uint64_t seen;};
    std::map<std::pair<uint64_t,const void*>,DisplaceSlot> displace_slots_;uint64_t encodes_{};
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> empty_heap_;   // bound with no bindless heap (its root's heap-indexing flag)
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline_;
    Microsoft::WRL::ComPtr<ID3D12Resource> scratch_;uint64_t scratch_bytes_{};
};

// The top level, rebuilt each frame on the frame's own list from that frame's instance records (one direct queue: a rebuild runs
// after the previous frame's reads). Its structure and scratch grow by half again when a frame needs more, the former retired
// after the list being recorded (RetireAfterCurrentRecording). The recording thread only.
class RtTlas {
public:
    // `descs`: `count` records in the frame's upload memory (16-byte aligned). Returns the structure's address (0: no instance);
    // the structure is readable by ray queries after this call (a UAV barrier closes the build). Throws on a device failure.
    D3D12_GPU_VIRTUAL_ADDRESS Build(ID3D12Device5* device,ID3D12GraphicsCommandList4* list,D3D12_GPU_VIRTUAL_ADDRESS descs,uint32_t count);
    ID3D12Resource* Resource() const noexcept {return structure_.Get();}
    uint64_t Bytes() const noexcept {return structure_bytes_+scratch_bytes_;}
    void Close() noexcept {structure_.Reset();scratch_.Reset();structure_bytes_=scratch_bytes_=0;}
private:
    Microsoft::WRL::ComPtr<ID3D12Resource> structure_,scratch_;uint64_t structure_bytes_{},scratch_bytes_{};
};

// I-0119 (R3a, R3-PLAN §3): the material table, in place of T3's per-frame alpha records. Each material set an instance names gets
// its records once, in a GPU table kept across frames (a default buffer, the records copied in on the frame's list when a set is
// first named, the table grown by half again when full: its former buffer retired after the list being recorded); a set's range is
// freed when the set is gone or no frame named it for kRetireFrames frames (the queue runs the lists in order, so a later copy into
// it follows every read of an earlier frame). The views the records name in the bindless heap (one raw view a buffer, the raster's
// own view copied for a texture, a skinned instance's positions) are counted by the records and frames that name them and released
// against the ticket of the last submission that may read them; a view the full heap cannot take leaves that texture out (or its
// slice opaque without a buffer: counted in `full`). Each frame also writes the instances' rows (RtInstanceRow, by their index in
// the top level), the skinned instances' slice bases and, I-0125 R6d, the forward blocks (RtForwardRow) into one frame buffer. Encode with no group still counts the frame and
// sweeps (a frame with no rays, a load). The recording thread only (the heap's frame owner).
class RtMaterialTable {
public:
    static constexpr uint64_t kRetireFrames=120,kSweepFrames=16;   // the sets' retirement, swept every kSweepFrames-th frame
    using Upload=std::function<UploadArena::Range(uint64_t bytes)>;
    struct Frame {
        D3D12_GPU_VIRTUAL_ADDRESS table{},rows{};   // the records (RtMaterialRecord) and the rows buffer (0: none)
        uint32_t records{},instances{};std::vector<uint32_t> firsts;   // each instance's first record (RtFillInstanceDescs)
        uint32_t scroll2{UINT32_MAX};   // I-0149 T8b step 3: the byte in the rows buffer of each instance's VC_TexScroll_2 (16 bytes an instance, after the forward blocks)
        // I-0149 T8b step 4 (its design's skip, M9): with `scroll2`, the instances whose records hold a water slice (RtMaterialSlice::water_bump) for the photons;
        // none: the caustics' photons, splat and resolve not encoded this frame (SceneRenderer::EncodeRtPath; the read then 1: no water, no caustic).
        uint32_t water{};
    };
    // The records and rows of `groups` (each a span of instances, in the order RtFillInstanceDescs numbers them), the copies and
    // their barriers on `list` (the table and rows readable by any shader after it). `ticket`: the last submitted ticket (every
    // list that may read a released view is submitted); `completed`: the queue's completed fence value. Throws on a device failure.
    // `scroll2`: each instance's VC_TexScroll_2 written after the forward blocks (Frame::scroll2), only with the caustics on (the
    // step review's L5: no other run uploads it; since step 4 the default's), and Frame::water counted.
    Frame Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const Upload& upload,uint64_t ticket,uint64_t completed,
        std::initializer_list<std::span<const RtInstance>> groups,bool scroll2=false);
    // The sets, records and views alive now; the records written and the views refused since the start; the table's records; the
    // last call's time and the mean of the calls that named instances (ms, final review M3).
    struct Counters {uint64_t sets{},records{},buffers{},textures{},written{},full{},capacity{};double encode_ms_last{},encode_ms_mean{};};
    Counters Totals() const noexcept;
    ID3D12Resource* TableResource() const noexcept {return table_.Get();}   // the unit test's views
    ID3D12Resource* RowsResource() const noexcept {return rows_.Get();}
    RtMaterialRecord RecordAt(uint32_t index) const {return shadow_.at(index);}   // the unit test's: a record as written
    void Close(BindlessHeap* heap,uint64_t ticket) noexcept;
private:
    // A view: counted by the entries naming it (a storage's buffer, a texture), or last named by a frame (a skinned instance's
    // positions, named by the frame's rows alone, released kRetireFrames frames after).
    struct View {uint32_t slot{BindlessIndices::none};uint64_t uses{},named{};Microsoft::WRL::ComPtr<ID3D12Resource> buffer;std::weak_ptr<const void> texture;};
    struct Entry {std::weak_ptr<const RtMaterialSet> set;uint32_t first{},count{};uint64_t named{};std::vector<const void*> textures;ID3D12Resource* buffer{};};
    static uint32_t RawView(ID3D12Device* device,BindlessHeap& heap,uint64_t completed,View& view,ID3D12Resource* buffer);
    uint32_t TextureView(ID3D12Device* device,BindlessHeap& heap,uint64_t completed,const std::shared_ptr<const void>& texture,D3D12_CPU_DESCRIPTOR_HANDLE view);
    void Retire(BindlessHeap& heap,uint64_t ticket,const Entry& entry) noexcept;   // its views unused, its range freed
    void Free(uint32_t first,uint32_t count);
    uint32_t Allocate(uint32_t count);   // UINT32_MAX: the table must grow
    std::unordered_map<ID3D12Resource*,View> buffers_,positions_;std::unordered_map<const void*,View> textures_;
    std::unordered_map<const void*,View> lightmaps_;   // I-0125 R6a: the instances' lightmaps by texture, named by the frames that read them
    std::unordered_map<const RtMaterialSet*,Entry> entries_;
    std::vector<std::pair<uint32_t,uint32_t>> free_;   // free ranges (first, count), sorted by first, adjacent ones joined
    std::vector<RtMaterialRecord> shadow_;              // the table's records on the CPU (a grown table is written whole from it)
    Microsoft::WRL::ComPtr<ID3D12Resource> table_;uint32_t capacity_{};
    Microsoft::WRL::ComPtr<ID3D12Resource> rows_;uint64_t rows_bytes_{};
    uint64_t frame_{},written_{},full_{},records_{};
    double encode_ms_last_{},encode_ms_sum_{};uint64_t encode_calls_{};
};

// I-0117 (R2 T4, R2-PLAN §3): the control view (rt_view.hlsl): the main view's primary rays through the frame's top level against
// the raster depth after the G-buffer. Its constants (rt_view.hlsl's View): the camera's right, up, forward and position rows in
// the world with the near plane, the far plane, sx and sy in their fourth words; the jitter in NDC (2 jx / W, -2 jy / H) and 1 / W,
// 1 / H; the extent; the slots of the depth's SRV (R32 of the D32S8) and of the two pictures' UAVs (R8G8B8A8_UNORM, the extent);
// the pass (1: clear the counts); the instance mask; 1 with a material table (I-0119 R3a: the traced picture the hit's albedo).
struct RtViewConstants {
    std::array<float,4> right{},up{},forward{},position{},jitter{};
    uint32_t width{},height{},depth{},traced{},classes{},clear{},mask{RtMaskView},materials{};
    // I-0119 R3b: the materials picture's UAV and GB0 to GB3's SRVs (BindlessIndices::none: no comparison).
    uint32_t differences{UINT32_MAX},gb0{UINT32_MAX},gb1{UINT32_MAX},gb2{UINT32_MAX},gb3{UINT32_MAX};
    uint32_t anisotropy{1};float texture_bias{};uint32_t pad2{};   // R3c: the raster's material samplers' (NativeRtSceneInput)
    // I-0125 R6a: GB4's SRV (the ambient compared) and the frame's dominant rows (NativeRtSceneInput::dominant).
    uint32_t gb4{UINT32_MAX};std::array<uint32_t,3> pad3{};std::array<float,4> dominant{};
    // I-0141 tranche 31 (rt_view.hlsl's `census`; census 0: the control view alone): the traced sun (toward it, world), the view's
    // ShadowParam record Angle (w 1 when read), the shadow rays' offset, the samples' stride in pixels, the census picture's UAV slot,
    // the bounces' seed.
    std::array<float,4> census_sun{},census_alt{},census_offset{0.02f,0.002f,0.01f,0};uint32_t census{},census_stride{4},census_picture{UINT32_MAX},census_seed{};
    uint32_t census_occluders{2};std::array<uint32_t,3> census_pad{};   // the occluders' mask (RtMaskSun; 16384's View|Sun|Local)
};
static_assert(sizeof(RtViewConstants)==256 && offsetof(RtViewConstants,census_sun)==176 && offsetof(RtViewConstants,census)==224 &&
    offsetof(RtViewConstants,census_occluders)==240);
// I-0141 tranche 31: the census's words (rt_view.hlsl's RT_CENSUS_*): two populations (the pixel samples, the bounces' hits) of
// kRtCensusPopWords, each its forms (0-11), t26.a's histogram by the traced sun's state (16-63), kRtCensusDirs directions of six words
// (from 64), then two words by instance id (from 1024, each kRtCensusInstances: the suspect receivers, then the facing and unoccluded
// ones; with share bit 16384 (the mode: the file header's occluders mask; version 3 is the file format's) both by occluder instead:
// the samples lit in the bake it shadows (word 13 those whose occluder is their own instance, 14 those past the range, 15 them
// all), then the baked shadows it explains (word 12 those past the range); a skinned or wind instance's id carries bit 23 and
// counts in word 11 or 12 or 14 instead). rt_view.hlsl's header holds the full layout; Build-GameBootstrap checks these against RT_CENSUS_*.
constexpr uint32_t kRtCensusRings=6,kRtCensusAzimuths=24,kRtCensusDirs=2+kRtCensusRings*kRtCensusAzimuths,kRtCensusInstances=8192;
constexpr uint32_t kRtCensusPopWords=1024+2*kRtCensusInstances;
constexpr uint64_t kRtCensusBytes=8ull*kRtCensusPopWords;
static_assert(64+6*kRtCensusDirs<=1024);
// From the frame's camera (BuildSceneView's lens, the projection ProduceSceneCamera gives the raster with the upscaler's jitter):
// false when the camera is refused (BuildSceneView's checks).
bool RtViewCameraOf(const SceneViewInput& camera,RtViewConstants& out) noexcept;
// The pixels of a view by class (the counts' words in order): the traced distance within 2 cm + 1 % of the raster's, within 5 %,
// nearer, farther; no hit on a raster surface; no surface in either; a hit where the raster has none; T5: of the nearer, those
// whose hit triangle is clockwise as DXR sees it (the raster's back face for an unmirrored instance; not a class of its own).
// The disagreeing pixels (close, nearer, farther, missed) whose ray met an alpha-tested candidate (tested, kept or not): where the
// alpha test (its top mip, no dither) and the wind's grass in its rest pose (R2-PLAN T2) can explain them; not a class of its own.
struct RtViewCounts {uint64_t agree{},close{},nearer{},farther{},missed{},sky{},extra{},nearer_cw{},alpha_met{};
    uint64_t Surfaces() const noexcept {return agree+close+nearer+farther+missed;}};
RtViewCounts RtViewCountsOf(const uint32_t words[16]) noexcept;
// I-0119 R3b: one programme family's comparison with the G-buffer at the agreeing pixels whose hit has a material (rt_view.hlsl):
// the pixels compared, those within tolerance by channel (albedo, F0, gloss within 8 steps of 255 as the G-buffer stores them,
// the normal within 10 degrees), the summed errors (albedo and gloss in steps, the normal in tenths of a degree); R3c: the signed
// albedo errors by channel and the signed gloss error (traced less raster, steps), the pixels whose second-layer weight is at least
// one half and their summed albedo error.
constexpr uint32_t kRtViewFamilies=256;   // the families' indices (RtMaterialSlice::family) counted apart; past it with index 0
constexpr uint32_t kRtViewFamilyWords=20;   // the counts' words a family (rt_view.hlsl)
// I-0125 R6a: the hit's ambient against GB4 at those pixels whose family writes one: the pixels compared, those within 5 % (its
// luminance, 1/1024 apart allowed), the signed and absolute sums of 256 log2 of the luminances' ratio (traced over raster), the
// pixels whose ambient's inputs were missing (a lightmap without a view, an instance without its SH rows).
struct RtMaterialCheck {uint64_t pixels{},albedo{},f0{},gloss{},normal{},albedo_error{},gloss_error{},normal_error{};
    std::array<int64_t,3> albedo_bias{};int64_t gloss_bias{};uint64_t layered{},layered_error{};
    uint64_t ambient{},ambient_close{};int64_t ambient_bias{};uint64_t ambient_error{},ambient_missing{};
    void Add(const RtMaterialCheck& o) noexcept {pixels+=o.pixels;albedo+=o.albedo;f0+=o.f0;gloss+=o.gloss;normal+=o.normal;albedo_error+=o.albedo_error;
        gloss_error+=o.gloss_error;normal_error+=o.normal_error;for(size_t k=0;k<3;++k)albedo_bias[k]+=o.albedo_bias[k];gloss_bias+=o.gloss_bias;
        layered+=o.layered;layered_error+=o.layered_error;
        ambient+=o.ambient;ambient_close+=o.ambient_close;ambient_bias+=o.ambient_bias;ambient_error+=o.ambient_error;ambient_missing+=o.ambient_missing;}};
// The samples read back since the start: how many, the last one (its frame serial) and their sum; R3b: by family, summed.
struct RtViewTotals {uint64_t samples{},serial{};RtViewCounts last{},sum{};std::array<RtMaterialCheck,kRtViewFamilies> families{};};
class RtView {
public:
    static constexpr uint64_t kCountBytes=64+4*kRtViewFamilyWords*kRtViewFamilies;   // the counts' buffer (16 words, 9 used; R3b: a family's words)
    // The pass on `list`: the counts cleared, then one ray a pixel; the bindless heap set on the list (the caller's later passes set
    // their own heaps). `scene`: the top level; `table`, `rows`: the frame's material table and rows (RtMaterialTable::Frame; a table 0:
    // every candidate opaque); `counts`: a buffer of
    // kCountBytes with UNORDERED_ACCESS allowed, in COMMON or UNORDERED_ACCESS, left in UNORDERED_ACCESS with a UAV barrier after
    // the pass; the depth and the pictures in their read and UAV states. Throws on a device failure.
    void Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,RtViewConstants constants,ID3D12Resource* counts,
        ID3D12Resource* census=nullptr);
    // I-0141 tranche 31: with `constants.census` and `census` (a buffer of kRtCensusBytes, UNORDERED_ACCESS allowed, in COMMON or
    // UNORDERED_ACCESS, left in UNORDERED_ACCESS with a UAV barrier), the census after the control view: its words cleared, then one
    // thread a census_stride block (rt_view.hlsl's `census`), its picture written where census_picture names a UAV slot.
    void Close() noexcept {root_.Reset();pipeline_.Reset();census_.Reset();}
private:
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline_,census_;
};

// I-0117 R5 (RT-PT-PLAN §8, D-0237; on with the rays): the sun's shadow traced into the shadow and AO mask's w in place of the
// original's mask layer (rt_shadow.hlsl). Its constants (rt_shadow.hlsl's Sun): the camera as RtViewConstants' first rows, the
// extent, the depth's slot (R32 of the D32S8), 1 with a material table; the direction toward the sun (world, unit; the LightSet's
// light 0 as the cascade fit takes it); the ray's offset: x metres and y a share of the distance pulled back toward the eye, z the
// ray's TMin; w 1 for the orientation witness (a surface facing away from the sun written 0.5: rt-shadow-witness.flag, a test tool).
// I-0122 R4b (final review L7): the shadow rays' offset the traced sun and the local lights share.
inline constexpr std::array<float,4> kRtShadowRayOffset{0.02f,0.002f,0.01f,0};
// I-0123 RR-b (RR-PLAN §3): the penumbra, on the frames Ray Reconstruction denoises: the cosine of the sun's angular radius (0: one
// sharp ray toward the direction) and the frame's seed for the white noise of the cone's sample (step review L3: a uint, not float bits).
struct RtSunConstants {
    std::array<float,4> right{},up{},forward{},position{},jitter{};
    uint32_t width{},height{},depth{},materials{};
    // I-0140 tranche 31: `neutral` 1 writes the mask's RGB white (a Player menu view's, whose lighting reads its xyz as the neutral
    // white: no composite there) in place of the « no shadow » packed depth (0, 0, 1).
    std::array<float,4> sun{},offset{kRtShadowRayOffset};float cone{};uint32_t seed{};uint32_t neutral{};uint32_t probe{};
    // I-0144 « Next » 7 (test tools, a bounded run's, but bits 8 and 32): `probe` bit 1 the sun's ray from about 0.5 m past the surface (rt-sun-skip-near.flag: casters
    // nearer passed, a grass clump's own cards among them), bit 2 no alpha-tested slice (RT_RECORD_ALPHA) casts, with a material table
    // (rt-sun-skip-alpha.flag; rt_shadow.hlsl's RtOccludedNoAlpha); bit 4 the nearest caster's code in the mask's w in place of the
    // term (rt-sun-caster-witness.flag; rt_shadow.hlsl's RtSunCasterCode: its distance and whether its slice is alpha-tested; 254 where
    // the pass runs and casts no ray, a frame without a material table's pixels among them; a frame not traced is cleared white as
    // without the flag); bit 8 the alpha-tested casters let a share of the light through each, 0.8 with bit 32, else 0.5
    // (rt_shadow.hlsl's RtSunFoliage; D-0318: bits 8 and 32 by default, no-rt-sun-foliage.flag clears 8, rt-sun-foliage-half.flag 32),
    // bit 16 that on the screen's right half only, the left as without bit 8 (rt-sun-foliage-split.flag). 40 by default (8 | 32).
    // I-0140 tranche 35: `neutral` 2, a target a blur pass reads next (xyz white on the G-buffer's pixels, black off it); `source`
    // the bindless slot of a blur pass's source, `blur` its scale (pixels a tap unit).
    uint32_t source{};float blur{};
    // I-0144 12.1 suite 12 (01's NativeSunBuiltIn: the default since RESULT-15, no-rt-sun-builtin.flag the way back): `gb3` the main view's GB3 slot (its
    // w the pixel's light set over 255), `builtin` 1 when `builtin_sets` names a set: bit k % 32 of word k / 32, the set k whose light
    // record is the engine's built-in one (a key the native banks do not answer, {area, -1} without an act's override: its light 0 the
    // class's white default, not a sun of the map's parameters). Such a pixel's ray meets the engine's sun casters alone
    // (kRtInstanceSunEngine), as the original's cascades shadow that light; any other pixel every caster (D-0316). 0: every pixel as D-0316.
    uint32_t gb3{},builtin{};std::array<uint32_t,8> builtin_sets{};
    // I-0144 12.1 GB1.z (the same rule): a built-in set's pixel also takes the original's stencil-class-0 mask on that light, t32.z =
    // GB1.z x FC_Mult.z + FC_Add.z (GXRend_CompositeShadowMask's draw 0, K-0497), folded into the term (quantised to 8 bits, as t32.z,
    // then times w): the light pass multiplies light 0 by t32.z and by w. The pair (`class0_mult`, `class0_add`) is RtSunClass0Pair's: the
    // class-0 draw's FC_Mult.z and FC_Add.z (kCompositeMultZ, kCompositeAddZ) on a frame where D-0316's override sets that draw's pair to
    // (0, 1), else (0, 1) itself (the composite then masks t32.z). `gb1` the main view's GB1 slot (read where `builtin`).
    uint32_t gb1{};float class0_mult{},class0_add{};uint32_t reserved{};
};
static_assert(sizeof(RtSunConstants)==208);
// A composite draw's block is cbCompositeShadowMask {float4 FC_Mult, float4 FC_Add} (K-0497): FC_Mult.z at byte 8, FC_Add.z at byte 24,
// the class-0 draw's pair on the sun (D-0316's override in EncodeMaskComposite, and RtSunClass0Pair below).
inline constexpr size_t kCompositeMultZ=8,kCompositeAddZ=24;
// I-0144 12.1 GB1.z: the class-0 pair a built-in set's pixel folds into its term (RtSunConstants::class0_mult, class0_add): `block`'s
// FC_Mult.z and FC_Add.z where `overridden` (D-0316's override of the composite's class-0 draw applies this frame: the mask is then not in
// t32.z), else (0, 1) (the composite writes the mask into t32.z itself; folding it too would count it twice).
inline std::array<float,2> RtSunClass0Pair(const std::array<uint8_t,32>& block,bool overridden) noexcept {
    std::array<float,2> pair{0.f,1.f};if(!overridden)return pair;
    std::memcpy(&pair[0],block.data()+kCompositeMultZ,4);std::memcpy(&pair[1],block.data()+kCompositeAddZ,4);return pair;}
// I-0123 RR-b: the sun's angular radius on the frames RR denoises, wider than the physical 0.27°, toward the original's blurred
// cascades, and a traced local light's sphere: a share of its range, at most 0.5 m (rt_lights.hlsl's RtLightRadiusMax; DS3's lights are
// points). Thomas's choice on the pictures (2026-11-04 02:13, I-0122 R4c): 2° and 10 %, the first radii (1°, 5 %, 0.25 m) hard to see.
// D-0356 (2026-12-12): the RT level's RR frames draw the lights' spheres at 0.15 of this share (1.5 %, SceneRenderer::kRtLightSphereScaleDefault); the PT level's integrator too since I-0144 RESULT-23 (frame.sun.w).
inline constexpr float kRtSunAngularRadius=0.034906585f;
inline constexpr float kRtLightRadiusShare=0.10f;
// The camera rows of `view` (RtViewCameraOf's) and the sun's direction, normalised: false when it is not finite or zero.
bool RtSunConstantsOf(const RtViewConstants& view,const std::array<float,4>& sun,RtSunConstants& out) noexcept;
class RtSunShadow {
public:
    // The two draws on `list` (the full-screen triangle twice: OutputColor's value where the G-buffer stencil bit 0x08 is clear,
    // the traced term where it is set) into the mask through `mask_rtv` with the read-only depth view `stencil` bound; the mask a
    // render target, the depth readable by pixel shaders (its depth plane) and its stencil plane tested. The bindless heap set
    // on the list; the viewport and scissor the caller's. `scene` a top level (not 0). Throws on a device failure, and on a mask
    // format other than the first one's (the pipelines are made once). Close only after the queue's drain.
    void Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,RtSunConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE mask_rtv,
        D3D12_CPU_DESCRIPTOR_HANDLE stencil,DXGI_FORMAT mask_format);
    // I-0140 tranche 35: one pass of the original's screen-space shadow blur (rt_shadow.hlsl's `blur`) after Encode made the
    // pipelines: OutputColor's value (`fill`) where the stencil bit 0x08 is clear, the blur of `constants.source` (a mask Encode or
    // an earlier pass wrote, shader-readable) where it is set, into the target `target_rtv` (a render target of the mask's format)
    // with the same read-only depth view. `constants.depth` the depth's slot, `constants.blur` positive and finite. The blur's
    // pipeline made on the first call. Throws on a missing input, on a device failure, or before Encode made the pipelines.
    void EncodeBlur(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,const RtSunConstants& constants,D3D12_CPU_DESCRIPTOR_HANDLE target_rtv,D3D12_CPU_DESCRIPTOR_HANDLE stencil);
    void Close() noexcept {root_.Reset();fill_.Reset();trace_.Reset();blur_.Reset();format_=DXGI_FORMAT_UNKNOWN;}
    // I-0148 12.2 (« Next » 4; the first-use rows of i144-g2-irithyll-probe127-360e: MakePipeline's 44 ms in the first world frame on an
    // empty store): the fill, trace and blur pipelines for the mask stage's format (MaskStage::ColorFormat, Encode's at both callers) made
    // through the device's pipeline store at start (the warm-up's worker, RtReflections::Warm's rule: no member written); `done` per pipeline tried.
    static constexpr uint32_t kWarmPipelines=3;
    static uint32_t Warm(ID3D12Device* device,DXGI_FORMAT mask_format,const std::atomic<bool>& cancel,std::atomic<uint32_t>& done) noexcept;
private:
    static D3D12_GRAPHICS_PIPELINE_STATE_DESC Describe(ID3D12RootSignature* root,const unsigned char* pixel,size_t size,bool written,DXGI_FORMAT format) noexcept;
    void MakePipeline(ID3D12Device* device,const unsigned char* pixel,size_t size,bool written,DXGI_FORMAT format,
        Microsoft::WRL::ComPtr<ID3D12PipelineState>& out,const char* what);
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> fill_,trace_,blur_;DXGI_FORMAT format_{};
};

// I-0144 tranche 1 (ROADMAP workstream 12; on by default at the RT level, D-0308; rt-ao.flag its test tools): the occlusion term in the place of the original's SSAO
// target t33 (rt_ao.hlsl, whose head comment is the specification): the original's fine screen-space term and a traced one, kept
// apart in a history target (R16G16B16A16_FLOAT, ping-pong a frame) and filtered into the term's target (R8_UNORM).
// Its constants (rt_ao.hlsl's Ao, word for word): the camera as RtViewConstants' first rows; the extent; the bindless slots of the
// depth (R32 of the D32S8), GB0, `reserved0` and the history the programme reads (`trace`: the last frame's, `filter`:
// this frame's; kRtAoNone none); 1 with a material table (set by EncodeTrace); the frame's seed; the rays a pixel (0: no traced
// term), the frames a pixel accumulates at most, the mode (kRtAoFine | kRtAoTraced: the terms `filter` keeps); the shadow rays'
// offset; the traced term's radius (metres), its cap as a share of the distance, the history's distance tolerance, its strength,
// its power, the filter's step (pixels); the fine term's Ver2 Sample Offset (0: none), AO Scale, AO Offset, Kernel Base, Min and
// Max, DepthFadeStart and DepthFadeRange (metres), the kernel bounds' pixel scale (`fine_pixel`: the render height over the
// output's, 1 without an upscale); `reserved1` and the camera's current-to-previous screen rows (nrd_signal's, RtReflectConstants'): the
// history reprojected by the camera's motion alone (the velocity rows exist on NRD's frames only; the second step review's L5).
// `reserved0` and `reserved1` are reserved (the removed velocity path's slot and scale; the layout and the size kept).
inline constexpr uint32_t kRtAoNone=0xFFFFFFFFu,kRtAoFine=1,kRtAoTraced=2;
struct RtAoConstants {
    std::array<float,4> right{},up{},forward{},position{},jitter{};
    uint32_t width{},height{},depth{},gb0{};
    uint32_t reserved0{},history{kRtAoNone},materials{},seed{};   // reserved0: reserved (the former velocity slot)
    uint32_t rays{2},frames{24},mode{kRtAoFine|kRtAoTraced},pad0{};
    std::array<float,4> offset{kRtShadowRayOffset};
    float radius{0.6f},radius_share{0.25f},reject{0.1f},strength{1.f},power{1.f},step{1.f},fine_sample{1.5f},fine_scale{1.2f};
    float fine_offset{0.f},fine_base{10.f},fine_min{0.2f},fine_max{2.f},fade_start{100.f},fade_range{200.f},fine_pixel{1.f},pad2{};
    std::array<float,4> reserved1{};std::array<float,16> current_to_previous{};   // reserved1: reserved (the former velocity rows' scale)
};
static_assert(sizeof(RtAoConstants)==288);
// rt-ao.txt (beside the module, read once at start; optional): up to fifteen numbers separated by spaces, in RtAoConstants' names:
// radius, radius_share, strength, power, rays, frames, step, fine_sample, fine_scale, fine_offset, fine_base, fine_min, fine_max,
// fade_start, fade_range. A value missing, not a number, not finite or out of its range (RtAoSettingsOf's table; the integers
// whole) keeps its default; a Min above the Max once the file's values are merged with the defaults is refused: the given one(s)
// of the two keep their defaults, not marked given;
// `reject` is not tunable.
struct RtAoSettings {
    float radius{0.6f},radius_share{0.25f},strength{1.f},power{1.f};uint32_t rays{2},frames{24},step{1};
    float fine_sample{1.5f},fine_scale{1.2f},fine_offset{0.f},fine_base{10.f},fine_min{0.2f},fine_max{2.f},fade_start{100.f},fade_range{200.f};
    uint32_t given{};   // the values the file gave (RtAoSettingsOf): bit i the i-th in the order above (kRtAoGiven*)
};
inline constexpr uint32_t kRtAoGivenFineSample=1u<<7,kRtAoGivenFineScale=1u<<8,kRtAoGivenFineOffset=1u<<9,kRtAoGivenFineBase=1u<<10,
    kRtAoGivenFineMin=1u<<11,kRtAoGivenFineMax=1u<<12,kRtAoGivenFadeStart=1u<<13,kRtAoGivenFadeRange=1u<<14;
// I-0144 tranche 1 (part C, rt-ao.flag): the area's SSAO record as the native read it before I-0126 R7c (Banks::SsaoAt for the view
// context's key +0x4018, the layer's order from +0x15C; commit 3caed4296^'s CollectNativeAoInputs): Ver2 Sample Offset (+0x164),
// AO Scale (+0x168), AO Offset (+0x16C), Kernel Scale Base Dist (+0x170), Min (+0x174), Max (+0x178), DepthFadeStart (+0x194),
// DepthFadeRange (+0x198); `strength` g, [[GXRS+0x5368]+0xB0] (1 without the object).
struct RtAoRecord {float sample_offset{},scale{},offset{},base{},kernel_min{},kernel_max{},fade_start{},fade_range{},strength{1.f};};
// The final review's M1: three outcomes. Taken: the fine term's values of `record` into `settings`, each one the file did not give
// (`given`): Sample Offset, g x Scale, (Offset - 1) g + 1 (AoSsaoParam2's f[36] and f[37]), Base, Min, Max, DepthFadeStart,
// DepthFadeRange; a value the file gave is the constant's as written (its offset already the engine's f[37], g not applied), and
// the record's one for that field is neither used nor checked. Off: g finite and <= 0, the original drawing no SSAO (its term 1;
// the collector also hands g 0 for the former stage's other "no SSAO" condition, the quality byte +0x09 clear): the fine term
// off (fine_sample 0) unless the file gave fine_sample, every other field untouched (the traced term as the settings say).
// Refused (`settings` untouched): g not finite, a derived value it would use not finite or out of the file parser's range for its
// field (the same table), or the Min and Max the settings would hold (the record's, or one of them the file's) inverted.
enum class RtAoRecordUse : uint8_t {Refused,Taken,Off};
RtAoRecordUse RtAoFromRecord(const RtAoRecord& record,RtAoSettings& settings) noexcept;
// The settings from the file's text (at most kRtAoSettingsBytes read; the rest ignored): the values taken returned (0 to 15), each
// one's bit set in `given`, the others left at `out`'s defaults. Never throws.
inline constexpr size_t kRtAoSettingsBytes=512;
uint32_t RtAoSettingsOf(std::string_view text,RtAoSettings& out) noexcept;
// The settings into a frame's constants (the rest of `constants` untouched).
void RtAoApply(const RtAoSettings& settings,RtAoConstants& constants) noexcept;
class RtOcclusion {
public:
    static constexpr DXGI_FORMAT kHistoryFormat=DXGI_FORMAT_R16G16B16A16_FLOAT,kTermFormat=DXGI_FORMAT_R8_UNORM;
    // `trace` on `list` (the full-screen triangle) into the history target `history_rtv` (kHistoryFormat, a render target; no
    // depth-stencil bound: the programme returns on depth 1); the depth, GB0 and `constants.history` readable by pixel shaders through
    // the bindless heap, which is set on the list; the viewport and scissor the caller's. `scene` a top level (not 0). The
    // pipelines made on the first call. Throws on a missing input or a device failure.
    void EncodeTrace(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,RtAoConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE history_rtv);
    // `filter` into the term's target `term_rtv` (kTermFormat), `constants.history` this frame's history (shader-readable). Throws
    // on a missing input, a device failure, or before EncodeTrace made the pipelines.
    void EncodeFilter(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,const RtAoConstants& constants,D3D12_CPU_DESCRIPTOR_HANDLE term_rtv);
    void Close() noexcept {root_.Reset();trace_.Reset();filter_.Reset();}   // only after the queue's drain
    // I-0148 12.2 (« Next » 4; the same rows: the occlusion's 18 ms): the trace and filter pipelines made through the store at start (RtSunShadow::Warm's rule).
    static constexpr uint32_t kWarmPipelines=2;
    static uint32_t Warm(ID3D12Device* device,const std::atomic<bool>& cancel,std::atomic<uint32_t>& done) noexcept;
private:
    static D3D12_GRAPHICS_PIPELINE_STATE_DESC Describe(ID3D12RootSignature* root,const unsigned char* pixel,size_t size,DXGI_FORMAT format) noexcept;
    void MakePipeline(ID3D12Device* device,const unsigned char* pixel,size_t size,DXGI_FORMAT format,Microsoft::WRL::ComPtr<ID3D12PipelineState>& out,const char* what);
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> trace_,filter_;
};

// I-0122 R4 (R4-PLAN §4): DS3's local lights as one world-space list, a record a light (rt_lights.hlsli's RtLight): position (xyz
// world; w the point's 1 / R², the spot's range R), diffuse (DiffColor, w the gloss clamp), specular (SpecColor), the kind (an
// integer: step review L2; R4b: kRtLightShadowed for a shadowed light), trans (TransLightParam x, y; z a shadowed light's strength;
// w the spot's ShadingMode, a shadowed point's cube faces' near plane), the spot's world-to-light rows x, y, z, w.
enum : uint32_t {kRtLightPoint=0,kRtLightLegacy=1,kRtLightSpot=2,kRtLightShadowed=0x100,kRtLightPhysical=0x200};   // R4b: the shadowed flag beside the kind; I-0132 R11h: the physical falloff
// I-0144 « Next » 4b (the split, kRtLightsAddedSplit, D-0318's default): kRtLightNoAdded on a light whose family is not a
// visible emitter (light_families.h: not Source, AtEmitter or Effect): its rays never meet the surfaces the local lights' rule added, the
// engine's casters alone (RtMaskLocal), shadowed or not.
inline constexpr uint32_t kRtLightNoAdded=0x400;
// I-0144 tranche 4, D-0318 (the flame source, by default; no-rt-flame-source.flag a bounded run's way back): kRtLightFlame on a point light moved to its effect's drawn flame (flame_source.h),
// to_light[0] (unused by a point) its radius in metres, the source's sphere on the frames Ray Reconstruction denoises, and to_light[1]
// the stop of an unshadowed light's rays short of it, its distance back to the game's point plus a housing (flame_source.h kFlameHousingMetres), never under the radius (rt_lights.hlsl RtLightStop, rt_reflect.hlsl RtReflectLightStop), in place
// of a share of its reach and 0.1 m.
inline constexpr uint32_t kRtLightFlame=0x800;
struct RtLight {std::array<float,4> position{},diffuse{};std::array<float,3> specular{};uint32_t kind{};std::array<float,4> trans{};std::array<float,16> to_light{};};
static_assert(sizeof(RtLight)==128);
// A point light's record from its batch row (cbLightAccLightParam PointLight, 16 floats: the view-space position and 1 / R², DiffColor,
// SpecColor, TransLightParam) and its world position (the light's +0x150). False when a value is not finite.
bool RtPointLightOf(const std::array<float,16>& row,const std::array<float,3>& world,bool legacy,RtLight& out) noexcept;
// A spot's from its batch row (SpotLight, 32 floats: PositionAndRange, DiffColor, SpecColor, TransLightParam and ShadingMode in
// view space, then the ViewToLightSpaceMatrix's rows, each applied as dot(row, (p, 1)) to a view-space p), the camera's pose
// (view to world) and its inverse (world to view), both row-major with the translation in the last row (row vectors). False
// when a value is not finite.
bool RtSpotLightOf(const std::array<float,32>& row,const float pose[16],const float view[16],RtLight& out) noexcept;
// R4b: a shadowed light's record from its `Shadowed` rows (the shadow words after its batch row: a point's ProjParam, ShadowCenterPos
// and faces; a spot's ShadowParam and rectangle): kRtLightShadowed, the strength (ProjParam.w, ShadowParam.x) and a point's cube
// faces' near plane −ProjParam.y / ProjParam.x (0, unknown, unless ProjParam.x > 0 and the plane positive and finite). False when the
// strength is not finite or the rows too short (a point's four words, a spot's one).
// I-0132 R11h (R11-PLAN section 9 step 2, a test tool: rt-local-physical-*.flag): the record in physical terms, one universal rule for
// every local light (LIGHT-UNITS.md): its intensity (the illuminance at 1 m, DS3's units) from DS3's colours, a point's as they are (its
// diffuse falloff max(1/d^2 - 1/R^2, 0) is already the inverse square at 1 m), a legacy point's and a spot's without its ShadingMode
// (falloffs that are not the inverse square) matched to it at half their range (x R^2 / 16), then times `scale` (the ratio to the
// sun); the falloff 1 / max(d^2, 1 cm^2) for the diffuse and the specular alike, windowed at r by Frostbite's saturate(1 - (d / r)^4)^2
// instead of DS3's cut at R, r = sqrt(the intensity's luminance before `scale` / e_min) (a reach that grows with the light's
// brightness, from the brighter of the diffuse and the specular); kRtLightPhysical and position.w = 1 / r^2 for every kind (the grid's
// and the shader's support a sphere), DS3's range R as a half float in the kind's bits 16 to 31 (the soft shadow's sphere and the hits'
// stop keep it). False (the record unchanged) when r is not finite and positive.
bool RtPhysicalLight(RtLight& light,float scale,float e_min) noexcept;
// The reach's threshold (DS3's units at x1): DS3's torch-like light (0.12) reaches 8 m (its DS3 range 2 m), the bonfire's (0.6) 18 m (6 m).
inline constexpr float kRtLocalPhysicalMinimum=0.0019f;
bool RtShadowedOf(std::span<const float> shadow,RtLight& record) noexcept;
// The frame's list: the records, and per 128-pixel tile of the view (columns × rows) its {first word, count} then the records'
// indices (the batches' binning and order), as rt_lights.hlsl reads them.
// I-0128 R8c: `grid`, the lights binned in a world grid about the camera (rt_light_grid.h's words; empty: none, the hits loop over
// the whole list).
struct RtLightList {std::vector<RtLight> lights;std::vector<uint32_t> tiles;uint32_t columns{},rows{},edge{128};std::vector<uint32_t> grid;};
// The pass's constants (rt_lights.hlsl's Lights): the camera as RtViewConstants' first rows, the extent, the bindless slots of the
// depth (R32 of the D32S8), GB0, GB1, GB3, the occlusion term's (I-0144 tranche 1, D-0308: RtOcclusion's term target, kRtAoNone
// none: the word unused from I-0126 R7c, D-0251, until then), the tiles' columns and edge; R4b: the shadowed lights traced (1),
// shaded unshadowed (2: no top level; I-0131 R10a), whether a material table is bound (both set by Encode), the shadow ray's offset.
// I-0144 tranche 1 round 2 (rt-local-cast.flag): `traced`'s bit kRtLightsCast (the caller's; Encode keeps it beside its 1 or 2,
// rt_lights.hlsl's RT_LIGHTS_CAST): `shade` casts every light (the shadowed ones whole, the strongest others, up to four, one ray each: sharp, or a
// sphere's point under kRtLightsCastSphere).
inline constexpr uint32_t kRtLightsCast=4;
// I-0144 D-0318 (Thomas, 2026-11-29, the final review's H1, option 1; by default, no-rt-local-split.flag a bounded run's way back): kRtLightsAddedSplit, the added
// surfaces on RtMaskLocalAdded met over the whole segment by the visible emitters' lights, never by a kRtLightNoAdded one (the free
// lights and the fills keep the original's casters until their zone has its real sources); rt_lights.hlsl's RtLightsSplit. The bits 16, 32 and 64 (8 since 2026-12-11 kRtLightsCastSphere, below) (the facing and near diagnostics, retired 2026-11-29) stay unused.
inline constexpr uint32_t kRtLightsAddedSplit=128;
// I-0144 RESULT-18 (rt-local-taa-sphere.flag, a bounded run's test tool, its step review's M1, M2): kRtLightsCastSphere, under kRtLightsCast on a frame RR does
// not denoise, the picked strongest unshadowed lights' rays (up to four, the shadows level's count) (`shade`'s picked branch alone) aim at a point of their sphere at kRtLightRadiusShare
// (a flame at its own radius), capped by the surface's planes as RtLightAim caps it; their stop, the shadowed lights and offset.w as without it.
// Also set by rt-local-taa-rr.flag (RESULT-18, a test tool), with offset.w set as on RR's frames: the picked lights then at offset.w's share, the stops and the shadowed lights' rays RR's.
// rt_lights.hlsl's RT_LIGHTS_CAST_SPHERE (the build checks the pair); the value 8, one of the retired diagnostics' bits.
inline constexpr uint32_t kRtLightsCastSphere=8;
// I-0149 T3 (rt_quality.h's shadows): `traced`'s bits 8 to 10, the strongest unshadowed lights `shade` traces a pixel under kRtLightsCast
// (1 to 4; 0: rt_lights.hlsl's RT_LIGHTS_CAST_MOST, 4, today's); kept by Encode beside kRtLightsCast.
inline constexpr uint32_t kRtLightsCastMostShift=8,kRtLightsCastMostField=7,kRtLightsCastMostMask=kRtLightsCastMostField<<kRtLightsCastMostShift;   // rt_lights.hlsl RT_LIGHTS_CAST_MOST_SHIFT, _FIELD (the build checks both)
inline constexpr uint32_t kRtLightsCastMostAll=4;   // rt_lights.hlsl RT_LIGHTS_CAST_MOST, rt_quality.h kRtQualityCastMost (scene_pass.h asserts both)
constexpr uint32_t RtLightsCastMostBits(uint32_t most) noexcept {return (most>=1 && most<kRtLightsCastMostAll?most:0u)<<kRtLightsCastMostShift;}
struct RtLightsConstants {
    std::array<float,4> right{},up{},forward{},position{},jitter{};
    uint32_t width{},height{},depth{},gb0{},gb1{},gb3{},ao{kRtAoNone},columns{},tile{},traced{},materials{},seed{};   // I-0123 RR-b: the frame's seed
    std::array<float,4> offset{kRtShadowRayOffset};   // I-0123 RR-b: w the shadowed lights' sphere radius as a share of their range (0: sharp)
};
static_assert(sizeof(RtLightsConstants)==144);
class RtLocalLights {
public:
    // I-0132 R12d: the RT and PT levels' pipelines made once through the device's pipeline store (a start-up worker, rt_scene.cpp), so
    // that Encode finds them there; `done` counts each one tried; the number made returned.
    static uint32_t Warm(ID3D12Device* device,const std::atomic<bool>& cancel,std::atomic<uint32_t>& done) noexcept;
    static constexpr uint32_t kWarmPipelines=2;
    static D3D12_GRAPHICS_PIPELINE_STATE_DESC Describe(bool pt,ID3D12RootSignature* root) noexcept;   // Encode's and Warm's
    // One draw on `list` (the full-screen triangle) added (ONE/ONE) into the diffuse and specular accumulation targets `rtvs`
    // (R11G11B10, as the light programmes' pair); the G-buffer and depth readable by pixel shaders through the bindless heap,
    // which is set on the list (the caller sets its own heap, root signature and bindings again after it). `lights` and `tiles` the
    // frame's list (RtLightList) in buffers the GPU reads. R4b: `scene` the frame's top level (0: none, the shadowed lights shaded unshadowed: final review L5, I-0131 R10a),
    // `table` and `rows` its material table and instance rows (0: none, every instance opaque). I-0122 R4c: `pt` with a top level, the PT level's programme
    // (rt_lights.hlsl `pt`: every light of the tile casts, one sampled a pixel) in place of `shade`. Throws on a device failure. Close
    // only after the queue's drain.
    void Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS lights,D3D12_GPU_VIRTUAL_ADDRESS tiles,D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,
        D3D12_GPU_VIRTUAL_ADDRESS rows,RtLightsConstants constants,const D3D12_CPU_DESCRIPTOR_HANDLE rtvs[2],bool pt=false,uint32_t variant=0);
    // I-0148 H1 (test tools): `variant` 1, 2 or 3 draws `pt`'s reference, lever or positive control (rt_lights.hlsl RT_LIGHTS_PT_VARIANT) in pt's place,
    // its pipeline made on first use (not warmed); refused, `pt` itself. Whether the last Encode drew a variant:
    bool VariantDrawn() const noexcept {return variant_drawn_;}
    // Whether a variant's pipeline was refused (the sixth step review's L2: its row says so); read by the game thread's row.
    bool VariantRefused() const noexcept {for(const auto& refused:variant_refused_)if(refused.load(std::memory_order_relaxed))return true;return false;}
    // I-0144 5h (rt-fill-traced.flag, a bounded run's test tool): rt_lights.hlsl's `fills` added (ONE/ONE) into `rtvs` with the same root
    // signature and state: `sets` the frame's fills block (cbLight's sets with only the fills the frame took out; bound at t0 and t1),
    // `scene`, `table` and `rows` as Encode's. Its pipeline made on its first call; false when refused (nothing drawn; the caller counts it).
    bool EncodeFills(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,RtLightsConstants constants,
        const D3D12_CPU_DESCRIPTOR_HANDLE rtvs[2]);
    void Close() noexcept {root_.Reset();pipeline_.Reset();pt_.Reset();fills_.Reset();pt_refused_=false;fills_refused_=false;
        for(auto& v:variants_)v.Reset();for(auto& refused:variant_refused_)refused=false;variant_drawn_=false;}
    bool PtRefused() const noexcept {return pt_refused_.load(std::memory_order_relaxed);}   // R4c: the PT pipeline refused (the RT level drawn instead)
private:
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline_,pt_,fills_;bool fills_refused_{};
    Microsoft::WRL::ComPtr<ID3D12PipelineState> variants_[3];std::atomic<bool> variant_refused_[3]{};bool variant_drawn_{};   // I-0148 H1 (3: the positive control)
    std::atomic<bool> pt_refused_{};   // read by the game thread's row
};

// I-0125 R6b (R6-PLAN §3): the deferred surfaces' specular ambient traced (rt_reflect.hlsl), in place of the region draws. Its
// constants (rt_reflect.hlsl's Reflect): the camera as RtViewConstants' first rows, the extent, the slots of the depth, GB0, GB1, GB3,
// whether a material table is bound, the frame's seed, the counts of the regions, the lights and the light sets, the mode
// (kRtReflect*), the raster's material samplers' anisotropy and mip bias, `spare_gi` (unread: I-0132 R12g's GI paths, removed by I-0149
// tranche 10; the former `cut` before them), the sun's
// cone (its cosine; 0 sharp), the shadow rays' offset, `class0` (I-0144 RESULT-34: the hits' class-0 pair, x FC_Mult.z and y FC_Add.z of the
// composite's class-0 draw as uploaded before D-0316's override, RtSunClass0Pair(block, true); zero with builtin_sets empty; in the place of
// `dominant`, unread since R11d, D-0262: no baked ambient) and
// `sky_diffuse` (the former `shadow_colour`, unread since R11d: no FC_ShadowColor floor; I-0144 tranche 2: x the diffuse paths' sky scale), the
// frame's sun (toward it, world: the traced shadow's direction, with kRtReflectSun) and in its w kRtLightRadiusShare; R6c (R6-PLAN
// §6): the water's plane (n·X + w = 0) and the reflection target's extent, read by the water's programme only.
// I-0125 R6d: kRtReflectSkyWitness (rt-sky-witness.flag, a diagnostic): the water's texels coloured by what their ray met (rt_reflect.hlsl's
// `water`: magenta the forward sky, the other colours there).
// I-0144 tranche 2 step 4 (a diagnostic, off by default): the bit also covers the GI's diffuse rays (GiRay: a hit brings no ambient, a miss a unit class
// colour x 0.5 in place of the sky, one class a channel: R composed, G no forward-mask triangle met, B a triangle met but no usable opaque layer) and the probes' (the same unit colours, journaled; on such a frame the probes' results are the unit class colours (twice the GI's 0.5) or black where their rays hit, and they are still delivered: the forward rows (characters, props) and the effects take those colours as their ambient).
enum : uint32_t {kRtReflectTraced=1,kRtReflectPt=4,   // 2 free from I-0132 R11d (kRtReflectLobe: every reflection samples its lobe) to I-0149 T3
    // I-0149 T3 (rt_quality.h, the RT level's Low lighting and Medium or Low reflections; HitLight at the RT level alone): the bounce hits'
    // (every HitLight but the specular lobe's, salt RT_REFLECT_SALT), the specular lobe's hits' local lights summed unshadowed (no shadow
    // ray: as without kRtReflectLocalCast) whatever kRtReflectLocalCast says. Set by FillRtReflectFrame from the frame's latched levers.
    // The water's mirror rays share that salt; its pass clears kRtReflectLocalCast, so the specular bit never changes its hits.
    kRtReflectBounceLean=2,kRtReflectSpecularLean=32,
    kRtReflectSun=8,kRtReflectSkyWitness=16,
    kRtReflectGiNoAmbient=64,kRtReflectGiNoLocal=128,   // I-0126 R7a's diagnostics (the GI, NRD's frames' specular rays, the cache's update; the probes under share bit 65536's ray bits); NoLocal not at the PT level (HitLight)
    kRtReflectCache=256,kRtReflectCacheClear=512,       // I-0126 R7b: the cache resolved this frame (the hits' ambient its own); its clear
    kRtReflectGiNoSky=1024,kRtReflectCacheWitness=2048,   // R7b's diagnostics: no misses (the GI, NRD's specular, the update; the probes under bit 65536); the cells' answers coloured (the GI's and NRD's specular rays)
    kRtReflectGiMean=4096,kRtReflectGiMeanRestart=8192,   // I-0126 R7d's bias check (rt-gi-mean.flag): the GI's estimate accumulated (constants.mean), restarted
    kRtReflectGiNoGlossy=16384,    // R7d's diagnostic: the GI hits without their specular (rt-gi-no-glossy.flag)
    kRtReflectPathNoCache=32768,   // I-0128 R8b's reference (rt-pt-no-cache.flag): the PT level's paths 8 vertices without the cache
    kRtReflectLightGrid=65536,     // I-0128 R8c: the hits' lights from the frame's grid (RtLightList::grid, right after the records: Bind)
    kRtReflectRoulette=131072,     // I-0132 R11a: Russian roulette past a path's first vertex (the default; no-rt-roulette.flag the test tool; never with the reference)
    kRtReflectEmissiveX4=262144,kRtReflectEmissiveX16=524288,   // I-0132 R11d's test tools: the hits' emission x4, x16 (rt-emissive-x4.flag, -x16)
    kRtReflectHitNoFill=1u<<20,kRtReflectHitNoSun=1u<<21,   // I-0141 tranche 28's share variant (bits 128, 256): the sets' lights 1 to 3, light 0, out of the hits' light; HitNoSun also a cutscene frame's default (D-0338)
    kRtReflectHitSunMask=1u<<22,   // I-0141 tranche 29's (bit 1024): a hit's sun times its instance's ShLightMask.x, a lightmapped slice whose lightmaps were read excepted (rt_reflect.hlsl's RT_REFLECT_HIT_SUN_MASK)
    kRtReflectHitLightmapMask=1u<<23,   // I-0141 tranche 30's (bit 4096): a lightmapped hit's sun times its lightmap's t26.a (RT_REFLECT_HIT_LIGHTMAP_MASK)
    // I-0144 tranche 1 round 2 (test tools, set by FillRtReflectFrame from the frame's latched bits; the water's pass clears
    // kRtReflectLocalCast again): rt-local-cast.flag, the hits' local lights by HitLight's PT branch at the RT level too (one light
    // chosen in proportion to its terms, its ray); at the RT level under this bit kRtReflectGiNoLocal gives the hits no local light,
    // as without the flag (rt_reflect.hlsl's HitLight); rt-spec-horizon.flag, a specular lobe sample under the pixel's geometric
    // plane bringing nothing (SpecularSample).
    kRtReflectLocalCast=1u<<24,kRtReflectSpecHorizon=1u<<25,
    // bit 27 (a near diagnostic at the hits, retired 2026-11-29) since I-0144 5e: rt-hit-witness.flag (a diagnostic, off by default,
    // with rt-sky-witness.flag, the probes' pass alone): a probe ray's hit counts its class (R an alpha-tested slice, G an opaque
    // slice, B a back face, an alpha-tested slice's back also counted apart: back_alpha) and a miss 0, so that
    // native_rt_hit_witness_probes gives what stops the probes' rays (i144-wd4); bit 26 since I-0144 5e: rt-gi-skip-alpha.flag (a test
    // tool, off by default): the GI's, the specular's, the cache's update's and the probes' rays (TraceSurface) pass every alpha-tested slice's triangles through (RT_RECORD_ALPHA), as if the foliage were
    // empty: how much of the woods' darkness its leaves make (i144-wd3). The fog's ambient reads the cache so built; the sun's and
    // the local lights' shadow rays (at the hits too), the AO's, the water's and the fog's own rays keep the foliage.
    kRtReflectGiSkipAlpha=1u<<26,kRtReflectHitWitness=1u<<27,
    kRtReflectAddedSplit=1u<<28,   // kRtLightsAddedSplit's at the hits
    kRtReflectGiMeanOut=1u<<29,   // I-0148 H2 (rt-gi-mean-out.flag): with kRtReflectGiMean on NRD's frames, the check reads NRD's output (gi_compose), not its input
    // I-0148 H3 (rt-probe-inside.flag, or on every other world picture's frames rt-probe-inside-cycle.flag; test tools of a bounded run, off
    // by default; the probes' pass alone): EncodeProbes takes the
    // probe_inside pipeline (rt_reflect_probe_inside, RT_PROBE_INSIDE 1: a ray whose start first meets, on its segment to the box's
    // centre, the back of an opaque surface rt_skin does not write is not counted); the default probe pipeline carries none of it.
    kRtReflectProbeInside=1u<<30,
    // I-0148 « Next » 2 (rt-nrd-flat-near-cycle.flag, a test tool of a bounded run, off by default; the CPU's selection alone, no shader
    // reads it): EncodeNrdSignal takes kind 15, nrd_signal's variant rt_reflect_nrd_signal_near (RT_NRD_FLAT_NEAR 1: the diffuse hit
    // distance flat at normalized 0.05), on NRD's frames.
    kRtReflectNrdFlatNear=1u<<31};
// I-0149 T1: the integrator's flags (RtReflectConstants::path[0][3], rt_path.hlsli's RT_PATH_*): the diffuse colour on both lobes (§9 decision 1 (c), a
// test tool), DS3's own terms for the sources (the positive control), one path a pixel drawn from the mixture (H1's arm; else two, one a lobe).
// I-0149 T2: H1's positive control (the pixel's diffuse path kept with probability ½, weighted 2) and the paired capture's every pixel as the
// stencil bit 0x08's (T1's coverage, path_mask not drawn), both test tools; the local lights' direct light as HitLight's (DS3's lobe × F0,
// the diffuse × (1 − F0 / 2)) at every vertex, the chair's sheen's option b. Since T2's sheet kRtPathSingle and kRtPathDs3Specular are the
// integrator's defaults; kRtPathTwo and kRtPathPhysicalSpecular (startup only, never sent to the shader) are the test tools taking them off.
enum : uint32_t {kRtPathOneColour=1,kRtPathDs3Lobes=2,kRtPathSingle=4,kRtPathNoBounce=8,kRtPathNoSpecular=16,   // the last two a frame's share variant (EncodeRtPath)
    kRtPathHalf=32,kRtPathStencilAll=64,kRtPathDs3Specular=128,kRtPathWaterHalf=256,   // I-0149 T4 (rt-path-water-half.flag, H6's positive control): path_water's texels kept with probability ½, weighted 2
    // I-0149 T6 (DESIGN §5.2, translucency): rt-path-no-translucency.flag (GB1.y read as 0: the integrator before T6, the way back),
    // rt-path-translucency-open.flag (the back-light's direct light unshadowed, as DS3's: what its ray changes; the sun's, and the local lights'
    // under option b, the default), rt-path-translucency-diffuse.flag (the transmission lobe Lambertian, the lobe's most energy (20/33) t at every
    // view where N = g, less where the bump tilts N: a proposal for the sheet, D-0334); test tools of a bounded run, refused with rt-path-ds3-lobes.
    kRtPathNoTranslucency=512,kRtPathTranslucencyOpen=1024,kRtPathTranslucencyDiffuse=2048,
    // I-0149 T7a (rt-path-medium-witness.flag, a bounded run's test tool with rt-path-medium.flag): T7a's positive witness, each leg FogLeg fogs drawn as the difference
    // it makes against DS3's forward fog on that leg (rt_reflect.hlsl's PathMediumWitness), the pixel's other light out (PathPixel); set at the start beside rt-path-medium.
    kRtPathMediumWitness=4096,
    // I-0149 T7a (DESIGN-T7 §2.3 (a), rt-path-medium-ref.flag, a bounded run's test tool with rt-path-medium.flag): the reference arm, FogLeg with K = 32 and each tap's sun
    // visibility traced (rt_reflect.hlsl's RT_PATH_MEDIUM_REF); set at the start beside rt-path-medium.
    kRtPathMediumRef=8192,
    // I-0149 T7a (DESIGN-T7 §2.3 (b), rt-path-medium-eye.flag, a bounded run's test tool with the witness): the eye arm, FogLeg along the eye's ray against FogEval at the pixel
    // (rt_path.hlsli's RT_PATH_MEDIUM_EYE, PathMediumEye); RtPathMediumRows then also gives the integrator fog_apply's rows.
    kRtPathMediumEye=16384,
    // I-0149 T7a (rt-path-medium-ref-sun.flag, a bounded run's test tool with rt-path-medium-ref.flag): the reference's cross arm, its traced sun at T7a's K
    // (rt_reflect.hlsl's RT_PATH_MEDIUM_REF_SUN): T7a against the reference split into the taps' share and the sun visibility's.
    kRtPathMediumRefSun=32768,
    kRtPathTwo=1u<<16,kRtPathPhysicalSpecular=1u<<17,
    kRtPathNoDielectric=1u<<18,   // I-0149 T4 (rt-path-no-dielectric.flag, the way back): the dielectrics' screen reads left to DS3's (read by the renderer, unread by the shader)
    // I-0149 T7b (DESIGN-T7 §4, rt-path-medium-out.flag, a bounded run's test tool with rt-path-medium.flag): the part of a leg outside the view volume, one traced sun
    // visibility on its strata (rt_reflect.hlsl's RT_PATH_MEDIUM_OUT, the arms' builds); 1u<<19 written as a number for the build's comparison.
    kRtPathMediumOut=524288,
    // I-0149 T7c (DESIGN-T7 §5, rt-path-medium-legs.flag, a bounded run's test tool with rt-path-medium.flag): the matter alone on the integrator's diffuse legs and its legs
    // past the first reflected one (rt_reflect.hlsl's RT_PATH_MEDIUM_LEGS, FogLegMatter; the arms' builds); 1u<<20 written as a number for the build's comparison.
    kRtPathMediumLegs=1048576,
    // I-0149 T8a (DESIGN-T8 §4, a bounded run's test tools until Thomas's sheet): rt-path-glass-light.flag, the shadow rays at the paths' hits and
    // the paths' legs crossing glass filtered (rt_path.hlsli's PathTransmitted, PathGlassAlong); rt-path-glass-hue.flag and rt-path-glass-saturated.flag
    // its two other filters (RtPathGlassTransmit below), the game's model 1 - a without them (DESIGN-T8 §7, the coordinator's default).
    kRtPathGlassLight=2097152,kRtPathGlassHue=4194304,kRtPathGlassSaturated=8388608,
    // I-0149 T8a's positive control (rt-path-glass-witness.flag, with rt-path-glass-light alone): every pane kept passes pure red; bit 29, as path_ser's
    // bisection sites take bits 24 to 28 (rt_scene.cpp).
    kRtPathGlassWitness=536870912,
    // I-0149 T8b (DESIGN-T8 §4): the water's caustics, the sun's photons refracted by the water onto the bed (rt_path.hlsli's path_caustics,
    // CausticFactor); since step 4 a default of the integrator's frames (D-0359; no-rt-path-caustics.flag the way back), every integrator
    // build's, SER on or off; bit 30, written as a number.
    kRtPathCaustics=1073741824,
    // I-0149 T8b « Next » 7's diagnostic (rt-path-caustics-levels.flag, a bounded run's test tool, with rt-path-caustics-witness): the witness's
    // colours by the read's finest keyed level and its outcome there (rt_path.hlsli's CausticLevels); bit 31.
    kRtPathCausticsLevels=2147483648u};
// I-0149 T8b step 3 (DESIGN-T8 §4 « Step 3, the design now » as its second review amended it): the caustics' flux maps (rt_path.hlsli's
// RT_CAUSTIC_*: the integers compared by the build). kRtCausticLevels levels about the camera's point q on the reference plane (a world
// point carried up the sun to the reference level, RtCausticQ), each kRtCausticTexels² texels of kRtCausticTexel × 2^k metres (1, 2, 4,
// 8 cm: 10.24 to 81.92 m a side), world-anchored (RtCausticPlaceOf: a texel-snapped origin) and addressed toroidally (RtCausticSlotOf);
// one photon a texel a frame on a regular grid shifted by one offset a frame (the photons' spacing the maps' texel on a level surface;
// rt-path-caustics-photons-4.flag, a test tool: four, kRtCausticPhotonsMost);
// each photon's two landings (refracted by the drawn water's normal, and by its interpolated vertex normal: the flat reference) splatted
// bilinearly in fixed point, kRtCausticUnit a photon (RtCausticSplat); the reference level the camera's height snapped down to
// kRtCausticLevelStep metres (RtCausticLevel); kRtCausticMost the ratio's ceiling; kRtCausticTau the history's time constant (RtCausticWeight).
// T8b step 4 Part B: kRtCausticFamilies families of kRtCausticLevels levels each, the sun's (levels 0 to 3) and the local lights' (4 to 7,
// keyed by the vertical: q a point's x and z, s its height above the reference level; RtCausticPlaceOf from the camera's x and z).
// Memory: kRtCausticFamilies × kRtCausticLevels × kRtCausticTexels² × (8 bytes of counts, 4 of the nearest landing, 16 of history),
// 2 × kRtCausticFamilies × kRtCausticLevels × kRtCausticTexels² landings of 16 bytes (a block a level: the optimisation pass), 2 ×
// kRtCausticLevels × kRtCausticTexels² floats of water heights (the local family's texels' kept, then its photons', a slice a level: the
// design review's M2) and the read's tiles (a word a level's 8 × 8 texels): 512.5 MiB (276 MiB before the optimisation pass, 144 before Part B).
inline constexpr uint32_t kRtCausticTexels=1024,kRtCausticLevels=4,kRtCausticFamilies=2,kRtCausticUnit=256;
static_assert(kRtCausticTexels%8==0);   // the optimisation pass: the read's tiles, the resolve's 8 x 8 groups
inline constexpr float kRtCausticTexel=0.01f,kRtCausticLevelStep=8.f,kRtCausticMost=6.f,kRtCausticTau=0.05f;
inline constexpr float kRtCausticSunLow=0.342f;   // sin 20 degrees: no photon and a factor 1 under it (rt_path.hlsli's RT_CAUSTIC_SUN_LOW; the build compares them)
// The history's weight for a frame dt seconds after the last (FC_GlobalTime's steps): exp(-dt / tau), dt held to [1/240, 1/4] s; a
// rewound or unknown clock (dt negative or NaN: a load, a jump) as a long hitch, the history all but dropped (step 2's review L1);
// the resolve reads it from caustic_shape.w (a negative w its clear), so it is never negative.
inline float RtCausticWeight(float dt) noexcept {
    if(!(dt>=0.f) || dt>0.25f)dt=0.25f;else if(dt<1.f/240.f)dt=1.f/240.f;return std::exp(-dt/kRtCausticTau);
}
// T8b step 4 (its design review's L2, its step review's L4): whether the history is cleared before a frame's resolve: after a gap over a
// quarter second since the last encoded frame (the skip with no water, a hitch, a load) or a clock gone back or unknown; never on the first
// frame (last negative: none encoded yet).
inline bool RtCausticGap(float last,float now) noexcept {return last>=0.f && !(now-last>=0.f && now-last<=0.25f);}
// The reference level: a height snapped down to kRtCausticLevelStep metres (0 for a height that is not finite).
inline float RtCausticLevel(float y) noexcept {return std::isfinite(y)?std::floor(y/kRtCausticLevelStep)*kRtCausticLevelStep:0.f;}
// A point's q (rt_path.hlsli's CausticQ, from the camera there): the point carried along `sun` (toward the sun, unit, sun.y > 0) to the
// height `level`, its x and z.
inline std::array<double,2> RtCausticQ(std::array<double,3> p,std::array<float,3> sun,double level) noexcept {
    const double k=(p[1]-level)/double(sun[1]);return {p[0]-double(sun[0])*k,p[2]-double(sun[2])*k};}
// A photon's point on the reference plane (rt_path.hlsli's path_caustics writes the same, the step review's H1): the camera carried down
// the sun to `level`, then `dq` (the photon's texel's q offset from the camera's q), so that its q is the camera's plus dq.
inline std::array<double,3> RtCausticPhotonPoint(std::array<double,3> camera,std::array<float,3> sun,double level,std::array<double,2> dq) noexcept {
    const double k=(level-camera[1])/double(sun[1]);return {camera[0]+dq[0]+double(sun[0])*k,level,camera[2]+dq[1]+double(sun[2])*k};}
// Level k's place (computed in double, sent to the shaders): `origin` the world texel of its local texel 0, `centre` the camera's q in
// its local texels (in [N/2, N/2 + 1)), so that a point's local coordinate is (q - q_camera) / h + centre, its float error that of the
// point's offset from the camera, not of its world coordinates.
struct RtCausticPlace {std::array<int32_t,2> origin{};std::array<float,2> centre{};};
inline RtCausticPlace RtCausticPlaceOf(std::array<double,2> q,uint32_t k) noexcept {
    const double h=double(kRtCausticTexel)*double(1u<<k);RtCausticPlace out;
    for(int i=0;i<2;++i){const double t=q[i]/h;if(!(std::fabs(t)<1.0e9)){out.centre[i]=float(kRtCausticTexels/2);continue;}   // the second step review's L4: no int32 past its range
        const double f=std::floor(t);
        out.origin[i]=static_cast<int32_t>(f)-static_cast<int32_t>(kRtCausticTexels/2);out.centre[i]=static_cast<float>(t-f+double(kRtCausticTexels/2));
        if(out.centre[i]>=float(kRtCausticTexels/2+1)){++out.origin[i];out.centre[i]-=1.f;}}   // a fraction rounded up to 1 in float: the next texel's 0
    return out;}
// The toroidal slot of world texel `w` along one axis (rt_path.hlsli's CausticSlotOf).
inline uint32_t RtCausticSlotOf(int32_t w) noexcept {const int64_t n=kRtCausticTexels;return static_cast<uint32_t>(((int64_t(w)%n)+n)%n);}
// I-0149 T8u (RESULT-16's L3): a caustics frame's tile stamp (caustic_local.w; rt_path.hlsli's CausticTilesEmpty and CausticBox's parity, the CPU's twin in RtReflections::EncodeCaustics, rt_scene.cpp).
// `before` the frame counter; `counter` its value after, `stamp` the frame's (never 0), `cleared` set when the 32-bit wrap forced the tiles' clear (the counter stepped once more, so the stamps go 0xFFFFFFFF, 1, 2).
struct RtCausticStampStep {uint64_t counter;uint32_t stamp;bool cleared;};
inline RtCausticStampStep RtCausticStamp(uint64_t before) noexcept {
    uint64_t n=before+1;bool cleared=false;
    if(static_cast<uint32_t>(n)==0){cleared=true;n=n+1;}
    return {n,(std::max)(static_cast<uint32_t>(n),1u),cleared};}
// I-0149 T8u (RESULT-16's L3): rt_path.hlsli's CausticBoxMisses without the identity build's branch; `box` a level's four words (x_max + 1, y_max + 1, N - x_min, N - y_min; 0: no slot at the floor), (jx, jy) the read's local texel.
inline bool RtCausticBoxMisses(const std::array<uint32_t,4>& box,int32_t jx,int32_t jy) noexcept {
    const int32_t n=static_cast<int32_t>(kRtCausticTexels);if(!box[0])return true;
    const int32_t lox=n-static_cast<int32_t>(box[2]),loy=n-static_cast<int32_t>(box[3]),hix=static_cast<int32_t>(box[0])-1,hiy=static_cast<int32_t>(box[1])-1;
    return jx+1<lox || jx>hix || jy+1<loy || jy>hiy;}
// I-0149 T8u (RESULT-16's L3): the resolve's raise (path_caustics_resolve) for one slot j at the floor: InterlockedMax of j.x + 1, j.y + 1, N - j.x, N - j.y (its wave's lo and hi both j).
inline void RtCausticBoxRaise(std::array<uint32_t,4>& box,int32_t jx,int32_t jy) noexcept {
    const uint32_t n=kRtCausticTexels;
    box[0]=(std::max)(box[0],static_cast<uint32_t>(jx+1));box[1]=(std::max)(box[1],static_cast<uint32_t>(jy+1));
    box[2]=(std::max)(box[2],n-static_cast<uint32_t>(jx));box[3]=(std::max)(box[3],n-static_cast<uint32_t>(jy));}
// A landing's bilinear splat in fixed point (rt_path.hlsli's CausticSplat): `f` its local coordinate (texel i's centre at i + 0.5); the
// texels floor(f - 0.5) + {0, 1}², their weights floored to kRtCausticUnit parts in the order (0,0), (1,0), (0,1), the fourth the
// remainder: never negative, summing to kRtCausticUnit (the flux kept).
inline std::array<uint32_t,4> RtCausticSplat(float fx,float fy) noexcept {
    const float tx=fx-0.5f-std::floor(fx-0.5f),ty=fy-0.5f-std::floor(fy-0.5f),u=float(kRtCausticUnit);
    const uint32_t a=static_cast<uint32_t>(std::floor(u*(1-tx)*(1-ty))),b=static_cast<uint32_t>(std::floor(u*tx*(1-ty))),c=static_cast<uint32_t>(std::floor(u*(1-tx)*ty));
    const uint32_t used=(std::min)(a+b+c,kRtCausticUnit);return {a,b,c,kRtCausticUnit-used};}
// A landing's height along the sun made an unsigned order key (rt_path.hlsli's CausticOrder): s1 < s2 gives key(s1) < key(s2), every
// key above 0 (the cleared value), the nearest landing to the sun the greatest.
inline uint32_t RtCausticOrder(float s) noexcept {uint32_t u;std::memcpy(&u,&s,4);return (u&0x80000000u)?~u:(u|0x80000000u);}
// I-0149 T8s: the exact unpolarised Fresnel reflectance of the water seen from the air at the incidence cosine `c` (rt_path.hlsli's PathWaterFresnel, its mirror): F(1) = kRtWaterF0, F(0) = 1.
inline float RtWaterFresnel(float c) noexcept {
    const float n=kRtWaterIor;c=c>0.f?(c<1.f?c:1.f):0.f;const float ct=std::sqrt((std::max)(1.f-(1.f-c*c)/(n*n),0.f));
    const float rs=(c-n*ct)/(std::max)(c+n*ct,1e-6f),rp=(n*c-ct)/(std::max)(n*c+ct,1e-6f);return 0.5f*(rs*rs+rp*rp);}
// T8s's landing weight (rt_path.hlsli's path_caustics and path_caustics_splat): with the surface on, a drawn landing's entry weight (1 - F, 0 to 1) rides in the low eight bits of its tolerance (a
// non-negative float: the sign and the exponent kept, 15 of its 23 mantissa bits left, a relative 3e-5), 255 = 1; RtCausticUnpackWeight gives the weight (the byte over 255), RtCausticUnpackTolerance the
// tolerance with those bits cleared; the splat's four weights scaled by the weight and rounded (RtCausticScaleSplat).
inline float RtCausticPackWeight(float tolerance,float weight) noexcept {
    uint32_t u;std::memcpy(&u,&tolerance,4);const float w=weight>0.f?(weight<1.f?weight:1.f):0.f;u=(u&~255u)|static_cast<uint32_t>(std::lround(w*255.f));float out;std::memcpy(&out,&u,4);return out;}
inline float RtCausticUnpackWeight(float packed) noexcept {uint32_t u;std::memcpy(&u,&packed,4);return float(u&255u)/255.f;}
inline float RtCausticUnpackTolerance(float packed) noexcept {uint32_t u;std::memcpy(&u,&packed,4);u&=~255u;float out;std::memcpy(&out,&u,4);return out;}
inline std::array<uint32_t,4> RtCausticScaleSplat(std::array<uint32_t,4> weights,float weight) noexcept {
    if(weight<1.f)for(auto& w:weights)w=static_cast<uint32_t>(std::lround(float(w)*weight));return weights;}
// A texel's ratio (CausticFactor's): the drawn water's flux over the flat water's, each with a sixteenth of a photon added, at most
// `most`; 1 where the flat flux is under a quarter photon (no reference there); both scaled by `photons` a texel a frame (CausticRead's).
inline float RtCausticRatio(float rippled,float flat,float most,uint32_t photons=1) noexcept {
    const float p=float((std::max)(photons,1u)),e=p*float(kRtCausticUnit)/16.f;if(!(flat>=p*float(kRtCausticUnit)/4.f))return 1.f;return (std::min)((rippled+e)/(flat+e),most);}
// I-0149 T8a: a pane's transmittance from its coverage `a` and tint, by the variant `flags` names (rt_path.hlsli's PathGlassTransmit, its
// mirror): the game's 1 - a, the hue kept (1 - a) + a tint, or the saturated (1 - a) + a tint² / max(tint); a and the tint clamped to [0, 1];
// the positive control's pure red.
inline std::array<float,3> RtPathGlassTransmit(float a,std::array<float,3> tint,uint32_t flags) noexcept {
    if(flags&kRtPathGlassWitness)return {1.f,0.f,0.f};
    // a NaN to 0, as HLSL's saturate (the second step review's L6)
    const auto clamp01=[](float v){return v>0.f?(v<1.f?v:1.f):0.f;};a=clamp01(a);for(auto& c:tint)c=clamp01(c);
    if(flags&kRtPathGlassSaturated){const float m=std::max(tint[0],std::max(tint[1],tint[2]));
        std::array<float,3> out{};for(int k=0;k<3;++k)out[k]=1.f-a+a*(m>0.f?tint[k]*tint[k]/m:0.f);return out;}   // T8a's step review M3: by the coverage
    if(flags&kRtPathGlassHue)return {1.f-a+a*tint[0],1.f-a+a*tint[1],1.f-a+a*tint[2]};
    return {1.f-a,1.f-a,1.f-a};
}
// I-0128 R8b (R8-PLAN §3): the PT level's traced vertices a path (RtReflectConstants::bounces; the settings' bounces, 1 to the most), 1 the
// R7 paths (the cache at the first hit).
inline constexpr uint32_t kRtPathVerticesDefault=2,kRtPathVerticesMost=4;
// I-0126 R7b (R7-PLAN §3): NVIDIA's radiance cache (SHaRC 1.6.5, rt_reflect.hlsl's cache_update and cache_resolve): its entries
// (rt_reflect.hlsl's RT_CACHE_ENTRIES: SHaRC's guide's baseline, 40 bytes each, 160 MiB), the update's block (one path a block of
// kRtCacheBlock x kRtCacheBlock pixels: RT_CACHE_BLOCK) and the resolve's group (256 threads).
inline constexpr uint32_t kRtCacheEntries=1u<<22,kRtCacheBlock=5,kRtCacheGroup=256;
inline constexpr float kRtCacheJump=100.f;   // metres between two GI frames' cameras that clear the cache (a warp, a map change)
// A region in the pass's buffer: CB_ENVMAP_REGION (400 bytes), its cube's bindless slot, 1 when parallax-corrected (_Pcc).
inline constexpr uint32_t kRtReflectRegionBytes=416;
struct RtReflectConstants {
    std::array<float,4> right{},up{},forward{},position{},jitter{};
    uint32_t width{},height{},depth{},gb0{},gb1{},gb3{},materials{},seed{},regions{},lights{},sets{},mode{},anisotropy{1};float texture_bias{};uint32_t spare_gi{};float cone{};   // spare_gi: unread (I-0132 R12g's gi_paths, removed by I-0149 tranche 10)
    // I-0144 tranche 2 (a test tool, off by default): `sky_diffuse` in the former `shadow_colour`'s place (unread since R11d): its x the sky's
    // radiance scale on the diffuse paths (rt-sky-diffuse-x2/x4/x8.flag), 1 by default (the struct's default, FillRtReflectFrame's value); yzw unused.
    std::array<float,4> offset{kRtShadowRayOffset},class0{},sky_diffuse{1.f,0.f,0.f,0.f},sun{};
    std::array<float,4> plane{};uint32_t water_width{},water_height{};float time{};uint32_t gb2{};   // R6d: FC_GlobalTime; I-0126 R7a: GB2's slot (the GI's albedo)
    std::array<float,4> previous{};   // I-0126 R7b: the camera's position at the cache's last resolve, kRtCacheEntries's bits in w (Bind fills them)
    // I-0126 R7c (R7-PLAN §7): nrd_signal's motion (the velocity target's slot, its rows' scale, the camera's current-to-previous
    // screen rows, row vectors: the velocity resolve's), the composes' denoised radiance (its slot: gi_compose the diffuse's, I-0132 R11
    // spec_compose the specular's), REBLUR's hit distance parameters.
    // I-0126 R7d: the bias check's accumulation (its UAV slot, with kRtReflectGiMean).
    uint32_t velocity{UINT32_MAX},denoised{UINT32_MAX},mean{UINT32_MAX},bounces{1};   // I-0128 R8b: the PT level's path vertices
    std::array<float,4> velocity_scale{};std::array<float,16> current_to_previous{};std::array<float,4> hit_distance{};
    // I-0144 RESULT-34 (D-0361, the default; no-rt-hit-builtin.flag the way back; in the place of I-0126 R7d's ReSTIR GI rows, removed by I-0149 tranche 10): the built-in sets
    // (RtSunConstants::builtin_sets' words, bit k % 32 of word k / 32 the light set k) whose surfaces the rays' hits light as the pixels: the sun through the
    // engine's casters alone, times the original's class-0 mask from the hit's own GB1.z (rt_reflect.hlsl's HitLight: the GI, the reflections, the cache, the
    // water, the probes and the fog's light, whose constants start from these); empty (every hit as D-0316) under no-rt-hit-builtin.flag, on a frame without a built-in set,
    // without the traced sun's mask drawn with the pixels' rule (the probe's bits 2 and 4 set it aside), or the PT integrator's (SceneRenderer::FillRtReflectFrame).
    std::array<uint32_t,8> builtin_sets{};
    std::array<uint32_t,4> probe{};   // I-0129 R9a: the probes' requests' and results' bindless slots, their count (EncodeProbes fills it)
    // I-0144 RESULT-29, RESULT-31 (D-0358; in the place of I-0132 R11b's SER scratch slots, unread since I-0149 tranche 10): the far pixels'
    // fill, the original's OutputColor before GXLightComposite (1072C0): rgb Setting Info's BG Color of the view's key A as 87FB0 packs it
    // and 112B40 squares it, w 1 on the frames its own pass drew it (SceneRenderer::EncodeBackgroundFill): fog_apply then keeps the pixels
    // without a surface (unfogged, as the original's composite under its stencil), 0 otherwise.
    std::array<float,4> background{};
    // I-0144 tranche 5 (DESIGN §8; rt_reflect.hlsl's Reflect, the same rows): the traced fog's. `fog`: the light's write UAV, history SRV,
    // the count's write UAV, history SRV (bindless slots); `fog_mean`: the distance means' UAV, the height means' UAV, their two SRVs;
    // `fog_dims`: W, H, D, the mode (kRtFogReset ...); `fog_misc`: the sky buffer's UAV slot, N (the history), the rate, 0; `fog_slices`:
    // zn, zf, o, g; `fog_medium`: the card's share, the albedo bound, the density's factor (.z: written by FillRtReflectFrame for every builder, 1 without rt-fog-density-N.flag; 0, never dispatched, read as 1), the near medium's factor n (.w; 0 off; 1, 2 or 4 by rt-fog-near.flag, rt-fog-near-2.flag, rt-fog-near-4.flag; 4 > 2 > 1); `fog_previous`: the last encoded fog frame's camera rows (right,
    // up, forward, position, their w words). Zero by default but fog_medium.z; read by fog_light, fog_sky, fog_solve and fog_apply alone, each its rows (rt_reflect.hlsl's Reflect lists them), but fog_medium.z, which every programme's forward fog reads (FogDensityOf).
    std::array<uint32_t,4> fog{},fog_mean{},fog_dims{},fog_misc{};std::array<float,4> fog_slices{},fog_medium{};std::array<float,16> fog_previous{};
    // I-0144 tranche 5b.2 (608 bytes; rt_reflect.hlsl's `fog_ratio`): the local lights' shadow ratio: its write UAV, its history SRV (EncodeFog rebinds .y to the texture this frame wrote),
    // its running mean's N (kRtFogRatioHistory), then (I-0144 12.1, D-0339 F6) the motes' direct light's write UAV (0 without rt-fog-motes.flag; fog_solve writes it with kRtFogMotes). Read by fog_light and
    // fog_solve with kRtFogLocal and without kRtFogLocalUnshadowed.
    std::array<uint32_t,4> fog_ratio{};
    // I-0144 tranche 5m (704 bytes; rt_reflect.hlsl's `fog_matter`, `fog_noise`, `fog_wind`; DESIGN-MATTER): `fog_matter`: the density texture's write UAV and SRV, the optical-depth ratio texture's write
    // UAV and SRV (none, UINT32_MAX, unless kRtFogNoise or kRtFogGround is in the mode); `fog_noise`: the noise texture's SRV (kRtFogNoise, or the dust's bits), the dust volume's UAV and SRV (I-0144 12.1, D-0339 F5: 0 without
    // a dust flag; the slots whenever one is set, a cutscene's frame included), the motes' direct light's SRV (D-0339 F6, fog_apply's; 0 without rt-fog-motes.flag); `fog_wind`: the three octaves' phases (xyz, RtFogWindPhase at this frame's
    // time) and in their w the motes' field's drift (RtFogMoteDrift, metres), x of the fourth the noise's amplitude A, [13..15] the dust's drift phase (RtFogDustPhase).
    std::array<uint32_t,4> fog_matter{},fog_noise{};std::array<float,16> fog_wind{};
    // I-0144 5c.3 (832 bytes; rt_reflect.hlsl's `veil`, `veil_col0`, `veil_fog`; PLAN-5C, rt-fog-veil-sky.flag and rt-fog-veil-water.flag): the veil pass's record. `veil`: x the reference depth's bindless SRV slot (the sky veil: the
    // copy of the depth taken at the forward block's start; the water veil: the readable depth t56 holds), y the mode (0 none, 1 the sky, 2 the water), z and w the sky's two copies of the lit HDR's slots (before the forward block, after its 0x1F rows; 0 for the water); `veil_col0`: the record's Col0 (xyz: the
    // forward entry's cbLight bytes 64 to 75; w 0 in the veil's draw; in fog_solve's frame w is the place level's fade, the normal mist's share beside the banks, D-0339's RtFogMistFade, 0 outside a fade); `veil_fog`: the record's six rows (the forward entry's 96 fog bytes, DS3's, not the zeroed copy the rows were drawn with). Zero by default (no veil): read by fog_veil alone.
    std::array<uint32_t,4> veil{};std::array<float,4> veil_col0{};std::array<float,24> veil_fog{};
    // I-0149 T5 (848 bytes; rt_reflect.hlsl's `effects`, every build's: the design review's H3): the effect cards' bindless slots for the
    // rays (rt_effects.hlsli): x the cards' top level, y the atlas, z the card buffer's raw view, w 1 when the cards were built on the
    // frame just before (EffectCards::Slots); zero otherwise (the cards off, no-rt-effects.flag, or not built: no card read).
    std::array<uint32_t,4> effects{};
    // I-0149 T7 (864 bytes, lane A's row; rt_reflect.hlsl's `fog_path`, every build's; DESIGN-T7 §6 point 5): the paths' medium volumes (rt_fog.h's kRtFogPathMedium). In fog_solve's frame (fog_solve_medium,
    // RtFogConstants) their UAV slots, in a reader's frame (the paths' legs, SceneRenderer::RtFogPathMediumRead) their SRV slots: x the light, y the local light, z the matter (0 without the medium in the
    // frame's bits), w 0 (in a reader's frame under rt-path-medium-ref.flag the fog's card share's float bits, RtPathMediumRows: D-0348). Zero by default, without rt-path-medium.flag, and in fog_apply's and the probes' copies.
    std::array<uint32_t,4> fog_path{};
    // I-0149 T1 (864 bytes, 880 since T5, 896 since T7's fog_path; rt_reflect.hlsl's `path`, rt_path.hlsli): the PT level's integrator. path[0]: its scratch targets' UAV slots (the diffuse,
    // the specular, the distance) and its flags (kRtPath*); path[1]: their SRV slots (path_compose), and w path_mask's value (I-0149 T2). Zero by
    // default (the integrator off): read by the integrator's five programmes alone (path_trace, path_ser, path_mask: path[0]; path_compose,
    // path_distance, path_mask: path[1]), whose builds alone declare it (RT_PATH_ROWS); and rt_reflect_water_medium (RT_WATER_MEDIUM, T7d), which reads
    // path[0].w's medium and witness bits (RtPathMediumWaterRows). On path_water's draw (EncodePathWater) path[0] is C1's SRV and the output's
    // UAV slots, z the clear water's absorption (kRtWaterAbsorb, its scale in bits 8 to 15; « Next » 7) and w the flags; path[1].x 1 where fog_apply's
    // FogEval fogs the traced texels (RtPathFogApplyRows), else DS3's forward fog.
    std::array<std::array<uint32_t,4>,2> path{};
    // I-0149 T8b step 3 (896 to 1024 bytes; rt_reflect.hlsl's `caustics` to `caustic_origin`, every integrator build's since step 4 (RT_PATH_ROWS):
    // every other declares less): the caustics' flux maps. `caustics`: the counts' (2 x levels x N² words: the drawn water's, the flat water's), the nearest
    // landings' (levels x N² order keys), the history's (levels x N² float4: the two fluxes, the nearest landing's s, the texel's key)
    // and the landings' (2 x levels x N² float4, a block a level) UAV slots; `caustic_grid`: N (0: off, read as a factor 1), the levels, this dispatch's level (bits
    // 0 to 7), pass (bit 8: the splat) and photon pass (bits 16 to 23), the photons a texel a frame (bits 24 up, the read's: 0 read as 1), the rows' VC_TexScroll_2 byte (RtMaterialTable::Frame::scroll2, ~0 none); `caustic_shape`: level
    // 0's texel (metres), the reference level, the ceiling (negative: the witness), the history's weight (negative: path_caustics_resolve
    // clears); `caustic_view`: this frame's photon offset in a texel (xy), the camera's q (zw); `caustic_centre`: each level's centre
    // (RtCausticPlace::centre, two levels a row); `caustic_origin`: each level's origin (RtCausticPlace::origin, two a row). Zero by default.
    // T8b step 4 Part B (1024 to 1104 bytes): eight levels' places (the sun's family's four, then the local lights'), and `caustic_local`:
    // the water heights' UAV slot (x), the read's tiles' UAV slot (y: the optimisation pass), whether the local family's photons ran this
    // frame (z's bit 0: else its read 1; its bit 1: rt-path-caustics-local-low.flag's lowered elevation cut, set only with bit 0; its bit 2: T8s's sun family not cast this frame, no sun or under the cut-off, counted in rt_path_caustics_sun_skipped_; its bits 3 up 0),
    // the tiles' stamp of this frame (w, never 0). T8s (1104 to 1120 bytes): `water_surface`, below.
    std::array<uint32_t,4> caustics{},caustic_grid{};std::array<float,4> caustic_shape{},caustic_view{};std::array<std::array<float,4>,4> caustic_centre{};
    std::array<std::array<int32_t,4>,4> caustic_origin{};std::array<uint32_t,4> caustic_local{};
    // I-0149 T8s (1104 to 1120 bytes; rt_reflect.hlsl's `water_surface`, the integrator's builds alone: RT_PATH_ROWS; DESIGN-T8 « T8s's design review » L6, H2): the water's surface at the PT level, set on EVERY
    // integrator frame's constants (EncodeRtPath, before the caustics: the photons and path_water's copy read the same words). x asuint(s): the slope scale the summed slopes of WaterBumpTri's three
    // layers take (kRtWaterSlopeDefault, or its test arms') on the frames the surface is in the world (SceneRenderer::rt_water_surface_world_, the lighting pass's), 1 on every other frame (the way back, a layer failed, a share variant: the photons keep the unscaled maps); y asuint(alpha0): the glints' micro-roughness (kRtWaterAlphaDefault);
    // z the rows buffer's byte offset of the VC_TexScroll_2 tail (`rt_material_scroll2_`, RtMaterialTable::Frame::scroll2), RT_NONE (0xFFFFFFFF) when absent: CausticWaterNormal reads it here and
    // never from caustic_grid.w (that is cleared to 0 on a failed or skipped caustics frame: H2); w the flags: bit 0 kRtWaterSurfaceOn (the photons: the same predicate, they weigh their drawn
    // landings by the entry loss; path_water's copy: its own gate, rt_water_surface_now_ through the water block, it shades by the rippled normal), bit 1 kRtWaterGlintOff (the test tool rt-path-water-glint-off.flag), bits 2 to 7 the cost cycle's cuts, bit 8 kRtDepthWitness (rt-path-depth-witness.flag, T8w). Zero on the RT level's frames (its builds do not declare it).
    std::array<uint32_t,4> water_surface{};
};
static_assert(sizeof(RtReflectConstants)==1120 && offsetof(RtReflectConstants,fog_path)==848 && offsetof(RtReflectConstants,path)==864 && offsetof(RtReflectConstants,caustics)==896 &&
    offsetof(RtReflectConstants,caustic_view)==944 && offsetof(RtReflectConstants,caustic_centre)==960 && offsetof(RtReflectConstants,caustic_origin)==1024 &&
    offsetof(RtReflectConstants,caustic_local)==1088 && offsetof(RtReflectConstants,water_surface)==1104);
// I-0128 R8d (R8's final review L8): whether a frame's paths go past their first hit (rt_reflect.hlsl's PathVertices() > 1 in the
// integrator's builds): such a frame's constants are the integrator's alone (Encode, EncodeGi and EncodeNrdSignal refuse them).
inline bool RtPathsOf(const RtReflectConstants& c) noexcept {return (c.mode&kRtReflectPt) && ((c.mode&kRtReflectPathNoCache) || c.bounces>1);}
// R6c: RR's specular hit distance guide (R16_FLOAT, the render extent) and the water's reflection target (RGBA16F, half the output).
inline constexpr DXGI_FORMAT kRrHitDistanceFormat=DXGI_FORMAT_R16_FLOAT,kRtWaterFormat=DXGI_FORMAT_R16G16B16A16_FLOAT;
// I-0144 tranche 5 (DESIGN §3, §8; steps 5a.4 and 5a.5): the resources RtReflections::EncodeFog works on, the renderer's: the light and the count
// this frame writes (R16G16B16A16_FLOAT and R8_UNORM 3D textures; I-0144 tranche 5b.2: `ratio`, the local lights' shadow ratio, R16G16_FLOAT, null unless the mode traces it: kRtFogLocal without kRtFogLocalUnshadowed), the distance means and (step 5a.6) the height means (R16G16B16A16_FLOAT), fog_sky's
// kRtFogSkyBytes raw buffer (the sky's 16 bytes, then fog_place's, the openness, the medium's Col0, and 12.1 suite 8's roof check counters at kRtFogRoofCheckByte). At rest the textures (the light, the count, the ratio when made, the two means) are in kRtFogRead; EncodeFog takes them to UNORDERED_ACCESS and back (the buffer is promoted from COMMON, kept
// by UAV barriers). `sky_readback` (null: none): a kRtFogSkyBytes readback buffer the sky's value (and, 12.1 step 3, the place's) is copied into after fog_sky and fog_place (step 5a.7's native_rt_fog_reference).
// I-0144 tranche 5m: `density` (R16_FLOAT, fog_density's factor m) and `tau` (R16_FLOAT, fog_solve's ratio R), both null unless the mode has kRtFogNoise or kRtFogGround (then both set), at rest in kRtFogRead.
struct RtFogTargets {ID3D12Resource* light{};ID3D12Resource* count{};ID3D12Resource* ratio{};ID3D12Resource* mean{};ID3D12Resource* mean_h{};ID3D12Resource* sky{};ID3D12Resource* sky_readback{};ID3D12Resource* density{};ID3D12Resource* tau{};ID3D12Resource* dust{};ID3D12Resource* mote{};ID3D12Resource* roof{};ID3D12Resource* path_light{};ID3D12Resource* path_local{};ID3D12Resource* path_matter{};};   // I-0149 T7: the paths' three volumes (RGBA16F, fog_solve_medium writes them), set exactly when constants.fog_path names their UAVs (path_matter with fog_path.z); I-0144 12.1 suite 8: roof, fog_roof's volume (R32_FLOAT, always in UNORDERED_ACCESS), set exactly when constants.veil[0] names its UAV   // D-0339 F6: mote, the motes' direct light a cell (RGBA16F; required by kRtFogMotes)   // 12.1, D-0339 F5: dust, the dust's RGBA16F volume (set whenever the flag is; required by the mode's dust bits)
inline constexpr D3D12_RESOURCE_STATES kRtFogRead=D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE|D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
class RtReflections {
public:
    // I-0132 R12d: every kind of kWarmKinds made once through the device's pipeline store at start (rt_scene.cpp), so that a kind's
    // first frame finds it there; `done` counts each kind tried; the number made returned.
    // Make's kinds warmed: 0 to 5, 11 and 13 (I-0144 tranche 5b: 13, fog_apply, with the fog only). 14 (fog_veil) made on first use, never warmed;
    // 15 (I-0148's nrd_signal variant) Describe's alone, made by EncodeNrdSignal, never by Make; 6 to 10 and 12, the replaced chain's (ReSTIR GI,
    // its PathFrom builds, its SER apply), removed by I-0149 tranche 10 (D-0251): Make refuses them. A new warmed kind joins this list (Make's ternary and Describe).
    static constexpr int kWarmKinds[]{0,1,2,3,4,5,11,13};
    static constexpr uint32_t kWarmPipelines=uint32_t(std::size(kWarmKinds));
    // D-0349's final review L3: the integrator's kinds 16 to 23 (path_trace, path_compose, path_distance, path_mask's two, path_water, path_glass,
    // path_crystal), warmed when the integrator is armed (Make finds them in the store at its first frame); path_ser's state object is MakePath's.
    static constexpr int kWarmPathFirst=16;static constexpr uint32_t kWarmPathKinds=8;
    static constexpr int kFogApplyKind=13;   // the fog's own kind (its application), warmed with the fog only, as the fog's compute pipelines (fog_light, fog_sky, fog_solve, fog_place, fog_roof, fog_solve_roof)
    static constexpr uint32_t kWarmPassPipelines=3;   // I-0148 12.2: the GI cache's update and resolve and the probes' pipeline, always
    static constexpr uint32_t kWarmFogComputes=6;   // those compute pipelines (fog_place since D-0335's default; fog_roof and fog_solve_roof since 12.1 suite 9's)
    // The warm-up's count: every kind of kWarmKinds and the three passes' pipelines; with the fog its compute pipelines too, without it not kFogApplyKind; with the integrator (`path`) its kinds.
    static constexpr uint32_t WarmTotal(bool path,bool fog) noexcept {return kWarmPipelines+kWarmPassPipelines-(fog?0u:1u)+(fog?kWarmFogComputes:0u)+(path?kWarmPathKinds:0u);}
    // `path`: the integrator's kinds too (D-0349's default with the rays); `fog`: the traced fog's pipelines too (D-0320: on by default).
    static uint32_t Warm(ID3D12Device* device,const std::atomic<bool>& cancel,std::atomic<uint32_t>& done,bool path,bool fog) noexcept;
    static D3D12_GRAPHICS_PIPELINE_STATE_DESC CacheUpdateDescription(ID3D12RootSignature* root) noexcept;   // I-0148 12.2: EncodeCache's and Warm's
    // One draw on `list` (the full-screen triangle) writing the specular accumulation `rtv` (R11G11B10) where the G-buffer stencil bit
    // 0x08 is set (the read-only depth view `dsv` bound, the stencil reference the caller's 0xFF); the depth and G-buffer readable by
    // pixel shaders and every cube through the bindless heap, which is set on the list (the caller sets its own heap and bindings again
    // after it). `scene` the frame's top level (0: none, the cubes alone), `table` and `rows` its material table and rows, `lights`
    // the frame's list, `regions` the regions' buffer (kRtReflectRegionBytes each), `sets` cbLight's sets (288 bytes each); R6d: `fogs` cbFog's (96 bytes each, the same set index). R6c: with
    // `distance` (a kRrHitDistanceFormat target), the specular hit distance there too. Throws on a device failure. Close only after
    // the queue's drain.
    void Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv,D3D12_CPU_DESCRIPTOR_HANDLE dsv,
        D3D12_CPU_DESCRIPTOR_HANDLE distance={});
    // R6c (R6-PLAN §6): one draw writing the water's reflection target `rtv` (kRtWaterFormat, constants.water_width × water_height: the
    // viewport and scissor set here), the same bindings as Encode's without the G-buffer, depth or stencil (the caller's camera rows,
    // regions, sets and plane in `constants`). Throws on a device failure.
    void EncodeWater(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv);
    // I-0126 R7a (R7-PLAN §1): one draw adding the traced diffuse ambient into `rtv` (GXLightCmbAlbedo's target, R16G16B16A16, its RGB
    // blended ONE + ONE), every pixel with a surface (no depth or stencil bound); the depth, GB0, GB2 (constants.gb2) and GB3 readable
    // by pixel shaders; the same bindings as Encode's. Throws on a device failure.
    void EncodeGi(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv);
    // I-0126 R7c (R7-PLAN §7), I-0132 R11 (D-0252): on a GI frame RR does not denoise, one draw writing NRD's five inputs through `rtvs`
    // (kRtDenoiseInputFormats, written): the same rays as EncodeGi's and Encode's (the GI's and the specular lobe's), over every pixel;
    // the depth, GB0 to GB3 and the velocity target (constants.velocity) readable by pixel shaders. Then, after NRD, EncodeGiCompose
    // adds GB2 × (1 − F0) × the denoised diffuse radiance (constants.denoised) into `rtv` as EncodeGi does, and EncodeSpecCompose
    // writes the pixel's specular term × the denoised specular radiance (constants.denoised) into `rtv` as Encode does (its stencil
    // test, `dsv` bound). All throw on a device failure.
    void EncodeNrdSignal(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,const D3D12_CPU_DESCRIPTOR_HANDLE rtvs[kRtDenoiseInputs]);
    void EncodeSpecCompose(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv,D3D12_CPU_DESCRIPTOR_HANDLE dsv);
    // I-0144 tranche 5 (DESIGN §7, §8, step 5a.3): the traced fog's application, one draw blending the fog onto the lit HDR `rtv`
    // (R16G16B16A16_FLOAT, ONE and SRC_ALPHA, its RGB written, no depth or stencil): rt_reflect.hlsl's fog_apply over every pixel (the depth
    // and GB3 readable by pixel shaders, constants.depth and gb3; the camera rows; `fogs` the sets' six rows). The pipeline is made on its
    // first use if the warm-up has not made it: Warm's `fog` (kFogApplyKind) puts it, with the fog's compute pipelines fog_light, fog_sky, fog_solve and (D-0335) fog_place, into the store at start when the fog is on; a session with the fog turned off, no-rt-fog.flag, makes none). Throws on a device failure. CheckFogApply is its argument checks alone (the
    // same invalid_argument), which the renderer runs before the composite's rows are zeroed, so that a frame whose application would throw keeps DS3's fog (D-0320, DESIGN §7).
    void EncodeFogApply(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv);
    static void CheckFogApply(ID3D12Device* device,ID3D12GraphicsCommandList* list,const BindlessHeap& heap,D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,
        D3D12_GPU_VIRTUAL_ADDRESS fogs,const RtReflectConstants& constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv);
    // I-0144 5c.3 (PLAN-5C; rt-fog-veil-sky.flag, rt-fog-veil-water.flag, bounded runs' test tools): fog_veil (kind 14), one draw on EncodeFogApply's root, constants and blend (ONE, SRC_ALPHA, RGB; no depth or stencil) that fogs
    // the forward pixels the veil covers with the record `constants` hold (veil: the reference depth's slot and the mode, veil_col0, veil_fog; fog_dims.w as the frame's fog_apply took it). EncodeFogApply's arguments,
    // the reference depth's slot set and the mode 1 or 2. The pipeline made by PrepareFogVeil (made here on a first use; not warmed). Throws on a device failure or a bad argument, before recording anything.
    void EncodeFogVeil(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv);
    void PrepareFogVeil(ID3D12Device* device);   // I-0144 5c.3: kind 14 made before a frame (RtVeilFrame and RtVeilWater: its failure turns the asking tool off, never the fog)
    // I-0144 tranche 5 (group A's step review, L5): the fog's pipelines (kind 13, the three compute ones, and with the roof volume fog_roof and fog_solve_roof) made before a frame commits to the fog, so
    // that a served frame is never left with neither fog: the renderer asks it in RtFogFrame, before the composite's zero rows are bound. Throws on a device failure.
    // I-0144 12.1 suite 9 (the pre-pass step review's L3): with `roof` (the roof volume exists, play's default with the mist) fog_roof and fog_solve_roof too.
    void PrepareFog(ID3D12Device* device,bool roof=false);
    // I-0144 5c.1 (step reviews 19's L4 and 20's H1): fog_probe (rt-fog-forward's), made by RtFogFrame apart from PrepareFog, its failure the tool's
    // (it turns the tool off, never the fog). Throws on a device failure.
    void PrepareFogProbes(ID3D12Device* device);
    // I-0144 12.1 step 3 (M2; the step review's L1): fog_place (the place's reference, D-0335's default), made by RtFogFrame before a frame, its failure the place's; EncodeFog refuses the bit without it.
    void PrepareFogPlace(ID3D12Device* device);
    // I-0144 tranche 5 (DESIGN §4 to §6, steps 5a.4 to 5a.6): the light volume's three dispatches on the reflections' root, outside the frame
    // graph (the transitions of `targets` its own): fog_light (Dispatch(W / 4, H / 4, D / 4); `constants` as the caller filled the fog rows: fog.x
    // and fog.z the light's and the count's write UAVs, fog.y and fog.w the history's SRVs), then fog_sky (one group) and fog_solve
    // (Dispatch(W / 8, H / 8, 1)) with fog.y and fog.w rebound to `current_light` and `current_count` (the SRVs of what fog_light wrote); fog_solve writes the
    // distance means and the height means (`targets.mean`, `mean_h`). Pipelines warmed into the store at start (Warm's `fog`), made on first use or by PrepareFog. Throws on a device failure before recording anything.
    void EncodeFog(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,
        const RtFogTargets& targets,uint32_t current_light,uint32_t current_count,uint32_t current_ratio);
    void EncodeGiCompose(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv);
    // I-0126 R7b (R7-PLAN §3): the radiance cache's update and resolve for this frame, before the frame's passes that query it (the
    // reflections, the water, the GI: their constants then carry kRtReflectCache): its buffers made on the first call (zeroed by a
    // first resolve with kRtReflectCacheClear), one path a kRtCacheBlock block of pixels (a draw over the reduced grid, no target: the
    // viewport and scissor set here, the caller's set again after it), a UAV barrier, the resolve (a dispatch of every entry), a UAV
    // barrier. The depth, GB0 and GB3 readable by pixel shaders; the bindings Encode's (constants.gb0, gb3 and the camera rows).
    // The buffers stay in UNORDERED_ACCESS (promoted from COMMON, a buffer's), out of the frame graph (only UAV barriers between
    // their passes). Throws on a device failure.
    void EncodeCache(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants);
    // I-0129 R9a (R9-PLAN §2): the traced probes (rt_reflect.hlsl's `probe`), one group a request: `requests` (at most kRtProbesMost)
    // written into this frame's upload and read through the frame slot `slot`'s view, their results into that slot's buffer (UAV,
    // promoted from COMMON) and copied into its readback, returned: the caller reads it once the slot's work completed (its
    // completions), kRtProbeResult's 64 bytes a request in their order. `completed` the queue's completed value (the heap's slots,
    // made once a slot). The bindings Encode's (the camera rows and the frame's mode in `constants`). Throws on a device failure.
    ID3D12Resource* EncodeProbes(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,
        std::span<const RtProbeRequest> requests,uint32_t slot,uint64_t completed);
    // I-0144 5c.1 (PLAN-5C): the traced fog's terms at the probes' boxes (rt_reflect.hlsl's `fog_probe`, one thread a request, run after fog_solve of the
    // same frame): reads the requests EncodeProbes wrote into this slot's view this frame (it throws when that view is not made: EncodeProbes did not run
    // on this slot), writes `count` RtFogProbeResult (48 bytes, rt_probes.h) into the slot's fog results (UAV, COMMON) and copies them into its fog
    // readback, returned: read once the slot's work completed, in the requests' order. `constants` the fog's camera and means (RtFogConstants). Throws on bad input, a device failure, or when PrepareFogProbes has
    // not made fog_probe (it never compiles it: step review 21's L1).
    ID3D12Resource* EncodeFogProbes(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,
        uint32_t count,uint32_t slot,uint64_t completed);
    // The step review's M3: the probes' heap slots back to `heap` after `ticket` (the renderer's close, before Close), unset.
    void ReleaseProbeViews(BindlessHeap& heap,uint64_t ticket) noexcept {
        for(auto& p:probe_slots_)for(auto* view:{&p.requests_view,&p.results_view,&p.fog_results_view}){if(*view!=UINT32_MAX){try{heap.Release(*view,ticket);}catch(...){}}*view=UINT32_MAX;}}
    // I-0148 (the final review's M1): the test tools' variants refused (latched until Close), and whether the last NRD signal drew
    // kind 15 (read on the render worker, after EncodeNrdSignal).
    bool NrdFlatNearRefused() const noexcept {return signal_near_refused_.load(std::memory_order_acquire);}   // acquire: its HRESULT stored before
    bool NrdFlatNearDrawn() const noexcept {return signal_near_drawn_;}
    bool ProbeInsideRefused() const noexcept {return probe_inside_refused_.load(std::memory_order_acquire);}
    int32_t NrdFlatNearRefusal() const noexcept {return signal_near_hr_.load(std::memory_order_relaxed);}
    int32_t ProbeInsideRefusal() const noexcept {return probe_inside_hr_.load(std::memory_order_relaxed);}
    // The render thread's: an EncodePath that could not prepare path_ser's dispatch (it drew with the pixel shader), once.
    std::string TakeSerFailure() {std::string taken;taken.swap(ser_failure_);return taken;}
    // I-0149 T1 (DESIGN §4): the PT level's integrator (rt_path.hlsli). MakePath makes at this extent its three scratch targets (the diffuse
    // and the specular, R16G16B16A16_FLOAT; RR's specular hit distance, kRrHitDistanceFormat; in UNORDERED_ACCESS; typed UAV stores checked, target 0's load too: T2's path_mask) and their six heap slots
    // (three UAVs, three SRVs; a new extent's in new slots, the former released after `submitted`) and, with `ser` (the frame's SER on),
    // path_ser's own state object once (T1's step review M2; a refusal latched, TakePathSerFailure). EncodePath: the paths (path_ser through
    // that state object where it is made and `ser` is set, else path_trace's pixel shader), the targets made readable, then
    // RR's specular hit distance drawn into `distance` when given (path_distance). EncodePathCompose: path_compose added (ONE, ONE) into
    // `rtvs` (the light targets 0 and 1), the targets writable again. `flags`: path[0].w (kRtPath*). Both throw on a missing input.
    // I-0149 T2: EncodePath first draws path_mask (kinds 19, 20: the stencil bit 0x08 into the diffuse target's alpha) through `stencil`, the
    // read-only depth-stencil view (the reflections' own), unless kRtPathStencilAll. path_ser's state object is made off the render thread
    // (T1's final review L3: about 6.5 s of the driver's): MakePath starts it once and takes it when ready; the frames before it draw the
    // pixel shader's paths, the same picture.
    void MakePath(ID3D12Device* device,BindlessHeap& heap,uint32_t width,uint32_t height,uint64_t completed,uint64_t submitted,bool ser);
    std::string TakePathSerFailure() {std::string taken;taken.swap(path_ser_failure_);return taken;}   // the render thread's, once
    std::string TakePathWaterSerFailure() {std::string taken;taken.swap(path_water_ser_failure_);return taken;}   // T8r: path_water_ser's state object refused (the pixel shader then), once
    uint64_t PathWaterDispatches() const noexcept {return path_water_dispatches_.load(std::memory_order_relaxed);}   // T8r: path_water through SER (the rest the pixel shader's)
    bool PathWaterSerReady() const noexcept {return path_water_ser_state_ && path_water_ser_table_;}   // T8r: path_water_ser's state object made (the render thread's)
    int64_t PathWaterSerMakeMicroseconds() const noexcept {return path_water_ser_make_us_.load(std::memory_order_relaxed);}   // T8r: its state object's making time (-1 until tried)
    // T1's third review M3: path_ser's state object's making time alone (microseconds, -1 until tried; any thread).
    int64_t PathSerMakeMicroseconds() const noexcept {return path_ser_make_us_.load(std::memory_order_relaxed);}
    void EncodePath(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,uint32_t flags,D3D12_CPU_DESCRIPTOR_HANDLE distance,
        D3D12_CPU_DESCRIPTOR_HANDLE stencil,bool ser);   // `ser` (D-0349's final review M1): path_ser on this frame (the caller's rt_ser_now_), once its state object is made
    // I-0149 T8b (the caustics on, D-0359's default since step 4; step 3: the flux maps): the photons (path_caustics) of the sun's levels and,
    // with local lights, the local family's, then their splat (path_caustics_splat), then the maps' resolve into their history, before the paths; `constants` gains the maps' rows (caustics to
    // caustic_local) for the integrator's programmes of this frame. `scroll2`: the rows' VC_TexScroll_2 byte (RtMaterialTable::Frame::scroll2).
    void EncodeCaustics(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,uint64_t completed,uint32_t scroll2,RtReflectConstants& constants,
        const std::function<void(uint32_t,bool)>& local_zone={});   // T8b step 4: called (0, true) before the local family's casts, (0, false) after; T8r: (1, ...) around the first splatted pass's splat, (2, ...) around the last resolve (rt-gpu-measure's zones)
    void EncodePathCompose(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,const D3D12_CPU_DESCRIPTOR_HANDLE (&rtvs)[2]);
    bool PathReady(uint32_t width,uint32_t height) const noexcept {return path_targets_[0] && path_width_==width && path_height_==height;}
    bool PathReadable() const noexcept {return path_readable_;}   // EncodePath ran and EncodePathCompose has not yet
    uint64_t PathDispatches() const noexcept {return path_dispatches_.load(std::memory_order_relaxed);}   // through SER (the rest the pixel shader's)
    ID3D12Resource* CausticHistory() const noexcept {return caustic_[2].Get();}   // T8b « Next » 7: the maps' history (kRtCausticFamilies x kRtCausticLevels x N² uint4), null before the caustics' first frame
    void HoldPath(std::vector<std::shared_ptr<const void>>& kept) const;
    // I-0149 T4a (DESIGN §5.1 item 1): path_water (kind 21, made by MakePath's caller through MakePathWater before the frame commits), one draw
    // over the render extent that writes into `constants.path[0].y`'s UAV every texel of the scene copy C1 (path[0].x's SRV): C1's own, or
    // where its alpha is 0 (WatDpt's refraction mask) the refracted ray's light. The caller binds the slots, the depth t56 (constants.depth)
    // and the water's plane, makes the barriers and copies the output back into C1; path[0].z the clear water's absorption (rt_scene.h's
    // kRtWaterAbsorb, I-0149 « Next » 7), 0 without it. Throws on a missing input.
    void MakePathWater(ID3D12Device* device) {Make(device,21);}
    void MakePathWaterIdentity(ID3D12Device* device) {Make(device,25);}   // T8r: rt-path-water-identity.flag's pixel shader (kind 25, not warmed), made before its frame commits
    bool EncodePathWater(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,const RtReflectConstants& constants,
        bool ser=false,bool identity=false);   // T8r's optimisation pass: `ser` (the caller's rt_ser_now_) dispatches path_water_ser once its state object is made, else the draw
        // (kind 25, rt-path-water-identity.flag's build, with `identity` and not `ser`); returns whether rays were dispatched (the identity's second step review's L1)
    // T8s (kRtWaterSurface, on by default with the clear water (D-0363, Thomas's « Oui » to its x0.15 sheet, 2026-12-14); formerly rt-path-water-under.flag's test tool): path_water_under (kind 24, made through MakePathWaterUnder before the frame commits), one draw over the render extent into the lit
    // HDR's RTV `rtv` (R16G16B16A16, the RGB written, no blend): C1's texel (constants.path[0].x's SRV, after path_water's output was copied back into it) where its alpha is 0, nothing elsewhere.
    // The caller has the HDR a render target and C1 readable, sets the viewport and scissor. Throws on a missing input.
    void MakePathWaterUnder(ID3D12Device* device) {Make(device,24);}
    void EncodePathWaterUnder(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,const RtReflectConstants& constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv);
    // I-0149 T4b (DESIGN §5.1 item 2): path_glass (kind 22, made through MakePathGlass before the frame commits), one draw over the render
    // extent that writes into `constants.path[0].y`'s UAV the traced reflection of the nearest glass slice before the opaque depth
    // (constants.depth, the main depth), (0, 0, 0, 0) elsewhere. The caller binds the slot and makes the barriers. Throws on a missing input.
    void MakePathGlass(ID3D12Device* device) {Make(device,22);}
    void EncodePathGlass(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,const RtReflectConstants& constants);
    // I-0149 T4c (t4/PLAN-T4C.md step 3): path_crystal (kind 23, made through MakePathCrystal before the frame commits), one draw over the
    // render extent that writes into `constants.path[0].y`'s UAV the copy (`constants.path[0].x`'s SRV) with, where the eye meets a crystal
    // before the opaque depth, the light it refracts toward the eye. The caller binds the slots and makes the barriers. Throws on a missing input.
    void MakePathCrystal(ID3D12Device* device) {Make(device,23);}
    void EncodePathCrystal(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,const RtReflectConstants& constants);
    // I-0149 T8b (its step review L1): the caustics' views back to the heap (five since step 4 Part B), beside ReleasePathViews.
    void ReleaseCausticViews(BindlessHeap& heap,uint64_t ticket) noexcept {for(auto& slot:caustic_slots_){if(slot!=UINT32_MAX){try{heap.Release(slot,ticket);}catch(...){}}slot=UINT32_MAX;}}
    void ReleasePathViews(BindlessHeap& heap,uint64_t ticket) noexcept {for(auto& slot:path_slots_){if(slot!=UINT32_MAX){try{heap.Release(slot,ticket);}catch(...){}}slot=UINT32_MAX;}}
    void Close() noexcept {caustic_photons_.Reset();caustic_splat_.Reset();caustic_resolve_.Reset();for(auto& b:caustic_)b.Reset();caustic_slots_.fill(UINT32_MAX);caustic_cleared_=false;caustic_time_=-1.f;caustic_frames_=0;path_probe_.Reset();path_probe_heap_.Reset();root_.Reset();pipeline_.Reset();hit_.Reset();water_.Reset();gi_.Reset();signal_.Reset();compose_.Reset();update_.Reset();resolve_.Reset();probe_.Reset();probe_inside_.Reset();fog_probe_.Reset();for(auto& p:probe_slots_){p.results.Reset();p.readback.Reset();p.fog_results.Reset();p.fog_readback.Reset();p.requests_view=p.results_view=p.fog_results_view=UINT32_MAX;}
        spec_compose_.Reset();fog_apply_.Reset();fog_veil_.Reset();signal_near_.Reset();signal_near_refused_=false;probe_inside_refused_=false;signal_near_drawn_=false;signal_near_hr_=0;probe_inside_hr_=0;fog_light_.Reset();fog_sky_.Reset();fog_solve_.Reset();fog_density_.Reset();fog_place_.Reset();fog_roof_.Reset();fog_solve_roof_.Reset();fog_solve_medium_.Reset();fog_solve_roof_medium_.Reset();   /* 12.1 suite 8's fixes' step review L1: the roof pipelines too */
        for(auto& buffer:cache_)buffer.Reset();cache_none_.Reset();cache_cleared_=false;
        if(path_ser_making_.valid()){try{path_ser_making_.wait();path_ser_making_={};}catch(...){}}   // I-0149 T2: its maker done before the device goes
        if(path_water_ser_making_.valid()){try{path_water_ser_making_.wait();path_water_ser_making_={};}catch(...){}}   // T8r: the water's too
        path_trace_.Reset();path_compose_.Reset();path_distance_.Reset();path_water_.Reset();path_water_identity_.Reset();path_water_under_.Reset();path_glass_.Reset();path_crystal_.Reset();for(auto& mask:path_mask_)mask.Reset();path_ser_state_.Reset();path_ser_table_.Reset();path_water_ser_state_.Reset();path_water_ser_table_.Reset();path_water_ser_refused_=false;path_water_ser_failure_.clear();path_ser_refused_=false;path_ser_failure_.clear();for(auto& target:path_targets_)target.Reset();path_width_=path_height_=0;path_slots_.fill(UINT32_MAX);path_readable_=false;}
private:
    void Bind(ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,D3D12_GPU_VIRTUAL_ADDRESS scene,
        D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,
        RtReflectConstants constants,bool compute=false);
    ID3D12PipelineState* Make(ID3D12Device* device,int kind);
    static D3D12_GRAPHICS_PIPELINE_STATE_DESC Describe(int kind,ID3D12RootSignature* root) noexcept;   // I-0132 R12d: Make's and Warm's
public:
    static D3D12_GRAPHICS_PIPELINE_STATE_DESC DescribeForTest(int kind) noexcept {return Describe(kind,nullptr);}   // I-0149 T7d's step review H1: the unit tests read a kind's description
private:
    void MakeRoot(ID3D12Device* device);void MakeCache(ID3D12Device* device);
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline_,hit_,water_,gi_,signal_,compose_,update_,resolve_;   // R7c: signal_, compose_
    Microsoft::WRL::ComPtr<ID3D12PipelineState> spec_compose_;   // I-0132 R11: NRD's specular written into SpecularAcc
    Microsoft::WRL::ComPtr<ID3D12PipelineState> fog_apply_;   // I-0144 tranche 5: kind 13, the traced fog's application (EncodeFogApply)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> fog_veil_;   // I-0144 5c.3: kind 14, fog_veil (EncodeFogVeil; not warmed)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> signal_near_;   // I-0148 « Next » 2: kind 15, nrd_signal's variant (RT_NRD_FLAT_NEAR 1) under kRtReflectNrdFlatNear (EncodeNrdSignal; not warmed)
    std::atomic<bool> signal_near_refused_{},probe_inside_refused_{};bool signal_near_drawn_{};   // I-0148 (the final review's M1): the variants refused, latched
    std::atomic<int32_t> signal_near_hr_{},probe_inside_hr_{};   // their HRESULTs (the ninth step review's M1)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> fog_light_,fog_sky_,fog_solve_,fog_density_,fog_place_,fog_roof_,fog_solve_roof_,fog_solve_medium_,fog_solve_roof_medium_;   // I-0149 T7: fog_solve's builds writing the paths' volumes (rt-path-medium.flag), made on first use, not warmed;   // I-0144 12.1 suite 8: fog_roof and fog_solve_roof (its reader, the final review M1) made by PrepareFog with the roof volume (the pre-pass, play's default with the mist since 12.1 suite 9; warmed through the store, RtReflections::Warm)   // I-0144 tranche 5m: fog_density, made on first use under the matter's bits (not warmed); 12.1 step 3: fog_place, under kRtFogPlace (warmed since D-0335)   // I-0144 tranche 5 steps 5a.4, 5a.5: the light volume's three compute programmes (EncodeFog)
    // I-0149 T1: the integrator's pipelines (kinds 16 path_trace, 17 path_compose, 18 path_distance: made on first use, not warmed), its
    // scratch targets at their extent and their slots (UAV x 3, SRV x 3), whether they are readable (between EncodePath and EncodePathCompose).
    Microsoft::WRL::ComPtr<ID3D12PipelineState> path_trace_,path_compose_,path_distance_;
    Microsoft::WRL::ComPtr<ID3D12PipelineState> path_water_,path_water_identity_;   // I-0149 T4a: kind 21, path_water (MakePathWater; not warmed); T8r: kind 25, its identity build (rt-path-water-identity.flag)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> path_water_under_;   // T8s: kind 24, path_water_under (MakePathWaterUnder, made with kRtWaterSurface; not warmed, not in kWarmPathKinds)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> path_glass_;   // I-0149 T4b: kind 22, path_glass (MakePathGlass; not warmed)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> path_crystal_;   // I-0149 T4c: kind 23, path_crystal (MakePathCrystal; not warmed)
    std::array<Microsoft::WRL::ComPtr<ID3D12PipelineState>,2> path_mask_;   // I-0149 T2: kinds 19 (bit 0x08 EQUAL) and 20 (NOT_EQUAL), path_mask
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,3> path_targets_;uint32_t path_width_{},path_height_{};std::array<uint32_t,6> path_slots_{UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX};
    bool path_readable_{};std::atomic<uint64_t> path_dispatches_{};
    std::string ser_failure_;   // EncodePath's path_ser dispatch it could not prepare (TakeSerFailure; I-0132 R11b's step review M1)
    // T1's step review M2: path_ser's own state object and its one-record table (MakePath), its refusal latched until Close.
    Microsoft::WRL::ComPtr<ID3D12StateObject> path_ser_state_;Microsoft::WRL::ComPtr<ID3D12Resource> path_ser_table_;bool path_ser_refused_{};std::string path_ser_failure_;std::atomic<int64_t> path_ser_make_us_{-1};
    // I-0149 (path_ser's hang): rt-path-probe.flag's words (MakePathProbe), their raw UAV's slot (kept until the heap ends: Close leaves it).
    Microsoft::WRL::ComPtr<ID3D12Heap> path_probe_heap_;Microsoft::WRL::ComPtr<ID3D12Resource> path_probe_;uint32_t path_probe_slot_{UINT32_MAX};bool path_probe_refused_{};
    void MakePathProbe(ID3D12Device* device,BindlessHeap& heap,uint64_t completed) noexcept;
    // I-0149 T2: path_ser's state object and table being made off the render thread (MakePath starts it once, takes it when ready; Close waits).
    struct PathSerMade {Microsoft::WRL::ComPtr<ID3D12StateObject> state;Microsoft::WRL::ComPtr<ID3D12Resource> table;std::string failure;};
    // T8r's optimisation pass: path_water_ser's state object and table (its own task, taken once path_ser's is made), its refusal latched until Close (its text TakePathWaterSerFailure's),
    // its making time, its dispatches.
    Microsoft::WRL::ComPtr<ID3D12StateObject> path_water_ser_state_;Microsoft::WRL::ComPtr<ID3D12Resource> path_water_ser_table_;bool path_water_ser_refused_{};std::string path_water_ser_failure_;
    std::atomic<int64_t> path_water_ser_make_us_{-1};std::atomic<uint64_t> path_water_dispatches_{};std::future<PathSerMade> path_water_ser_making_;
    std::future<PathSerMade> path_ser_making_;
    void PathBarrier(ID3D12GraphicsCommandList* list,bool to_read);
    // I-0129 R9a: the probes' programme and, a frame slot, its results (kRtProbesMost x 64 bytes, UAV-capable, COMMON) with their
    // readback and the two heap slots (the requests' raw view, written each frame; the results' UAV, written once).
    Microsoft::WRL::ComPtr<ID3D12PipelineState> probe_,fog_probe_,probe_inside_;   // I-0144 5c.1: fog_probe_, made by PrepareFogProbes (EncodeFogProbes refuses without it); I-0148: probe_inside_, H3's variant, made under kRtReflectProbeInside only
    // I-0144 5c.1: a slot's fog results (kRtProbesMost x 48 bytes, UAV-capable, COMMON), their readback and heap slot (the UAV, written once).
    struct ProbeSlot {Microsoft::WRL::ComPtr<ID3D12Resource> results,readback,fog_results,fog_readback;uint32_t requests_view{UINT32_MAX},results_view{UINT32_MAX},fog_results_view{UINT32_MAX};};
    std::array<ProbeSlot,max_frame_slots> probe_slots_;
    // R7b: the cache's hash entries (8 bytes an entry), its frame's accumulation and its resolved cells (16 bytes each); bound to
    // every pass of the root (u0 to u2), the queries reading only where the constants carry kRtReflectCache.
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,3> cache_;bool cache_cleared_{};std::array<float,4> previous_{};bool previous_set_{};
    uint32_t cache_hit_kind_{};   // I-0144 12.1 step 2 (D-0338's second step review M1): the last update's kRtReflectHitNoSun (and since RESULT-36 its misses' sky: kRtReflectGiNoSky or sky_diffuse.x 0); an update with another clears the cells first
    // R7b's step review L2: until the cache is made (its first GI frame), u0 to u2 bound to this small buffer (never read: the
    // queries read only with kRtReflectCache), so the reflections and the water never depend on the cache's allocation.
    Microsoft::WRL::ComPtr<ID3D12Resource> cache_none_;
    // I-0149 T8b step 3: the caustics' maps (counts 4 bytes a word, the nearest landings 4, the history 16, the landings 16; UAV-capable,
    // COMMON), their UAV slots (made once), the photons', the splat's and the resolve's programmes; `caustic_cleared_` false until the first
    // resolve cleared the maps; `caustic_frames_` the frames encoded (the photons' offset a frame).
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,6> caustic_;std::array<uint32_t,6> caustic_slots_{UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX};   // step 4 Part B: the fifth, the water heights; the optimisation pass: the sixth, the read's tiles
    Microsoft::WRL::ComPtr<ID3D12PipelineState> caustic_photons_,caustic_splat_,caustic_resolve_;bool caustic_cleared_{};float caustic_time_{-1.f};uint64_t caustic_frames_{};   // caustic_time_: the last caustics frame's FC_GlobalTime (RtCausticWeight's dt); caustic_frames_ also the read's tiles' stamp (its low 32 bits)
};
// RtReflections::WarmTotal's four cases (after the class: a member function is not usable in a constant expression inside its own class): the 8 kinds of kWarmKinds and the 3 passes' pipelines (I-0148 12.2), kind 13 only with the fog, the fog's six compute pipelines with the fog, the integrator's eight kinds (16 to 23) with the integrator armed (D-0349's final review L3).
static_assert(RtReflections::kWarmPipelines==8 && RtReflections::WarmTotal(true,true)==25 && RtReflections::WarmTotal(true,false)==18 && RtReflections::WarmTotal(false,true)==17 && RtReflections::WarmTotal(false,false)==10);   // I-0149 tranche 10: the replaced chain's kinds 6 to 10 out (12 and SER's state object since D-0349's final review M1)

// I-0123 RR-a (RR-PLAN §1): DLSS Ray Reconstruction's guides from the G-buffer (rr_guides.hlsl). Its constants (rr_guides.hlsl's
// Guides): the camera as RtViewConstants' first rows, the extent, the bindless slots of the depth (R32 of the D32S8) and GB0 to GB3.
struct RrGuidesConstants {
    std::array<float,4> right{},up{},forward{},position{},jitter{};
    uint32_t width{},height{},depth{},gb0{},gb1{},gb2{},gb3{},pad{};
};
static_assert(sizeof(RrGuidesConstants)==112);
// The guides' formats, in the order of the pass's targets: the diffuse albedo, the specular albedo, the normal with the roughness.
inline constexpr std::array<DXGI_FORMAT,3> kRrGuideFormats{DXGI_FORMAT_R11G11B10_FLOAT,DXGI_FORMAT_R11G11B10_FLOAT,DXGI_FORMAT_R16G16B16A16_FLOAT};
class RrGuides {
public:
    // One draw on `list` (the full-screen triangle) writing the three guides through `rtvs` (render targets in kRrGuideFormats); the
    // depth and GB0 to GB3 readable by pixel shaders through the bindless heap, which is set on the list (the caller sets its own
    // heap, root signature and bindings again after it); the viewport and scissor the caller's. Throws on a device failure. Close only
    // after the queue's drain.
    void Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        const RrGuidesConstants& constants,const D3D12_CPU_DESCRIPTOR_HANDLE rtvs[3]);
    void Close() noexcept {root_.Reset();pipeline_.Reset();}
private:
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline_;
};

}
