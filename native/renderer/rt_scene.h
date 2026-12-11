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
#include <array>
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
// made from their builds with the arms (RT_PATH_MEDIUM_ARMS 1); set at startup after rt-path's decision, before the first frame; every other build has none.
inline std::atomic<bool> rt_path_medium_arms{false};
// I-0149 T7d (DESIGN-T7 §0, §7): rt-path-medium-water.flag accepted: kind 2 (the water's mirror) made from rt_reflect_water_medium (RT_WATER_MEDIUM 1: its leg through FogLeg on a
// frame whose constants carry the medium's rows); set at startup after rt-path-medium's decision, before the first frame; rt_reflect_water otherwise, its lines unchanged.
inline std::atomic<bool> rt_path_medium_water{false};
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
    // I-0149 T4c (t4/PLAN-T4C.md): a crystal, RecursiveCrystal decoded (its four textures, color_0 in the albedo's rgb and float_3_0, F0's
    // scale, in its w; color_1 in the emissive's rgb and float_2_0, the Fwd's screen shift, in its w): rt_material.hlsli's RT_RECORD_CRYSTAL
    // (its two-step normal, its gloss), a dielectric too.
    bool crystal{};
    // I-0144 12.1 suite 12 (`flow`): the lava, FlowmapVertexOffset_em (its _Gbuf.ppo and _Gbuf.vpo read 2026-12-07: the census's asm/,
    // evidence/I-0144/artifacts/s12-lava): its four textures in the roles (albedo t1 row 6, F0 t6 row 1, bump t4 row 3, emission t5 row 2),
    // each sampled twice along the flow map and lerped, the emission x P7 (the emissive colour) x TEXCOORD2.rgb; `layers` one record:
    // the flow map (t3, row 4) in its diffuse role, the flow's speed P2, its strength P3 and UV0's scroll S in its albedo, TEXCOORD2
    // its UV element (RtWeight* format). rt_material.hlsli's RT_RECORD_FLOW.
    bool flow{};
    // R3c: the skin's albedo curve (GXFlver_SkinIbl, SkinIbl_Bloody, SkinSSSIbl_Bloody: GBUF-FAMILIES §17), the diffuse texel t made
    // saturate(sqrt(t) + FC_SkinMatchColor)² before FC_DifMapMulCol; the colour the instance's (RtInstance::skin). `hair`: the hair's
    // (GXFlver_HairIbl and its variants), saturate(sqrt(t) × FC_SkinMatchColor)².
    bool skin{},hair{};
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
    bool dol{},sh{},forward{};};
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
    RtRecordDielectric=2097152,   // I-0149 T4b: a dielectric slice (RtMaterialSlice::dielectric: path_glass's t44); bit 4194304 (the facing diagnostic's culling class, retired 2026-11-29) left unused
    RtRecordCrystal=8388608,   // I-0149 T4c: a crystal (RtMaterialSlice::crystal)
    RtRecordFlow=16777216};   // I-0144 12.1 suite 12: the lava's flow (RtMaterialSlice::flow: its layer record at `extension`)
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
// vDominantRotateParam, the SH rows and ShLightMask), whether its SH rows were read (lit.x bit 0; bit 1 its instances FORCE_NON_OPAQUE, a set's non_opaque: I-0144 12.1 suite 12), its t26 and t27 lightmaps' slots (lit.y,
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
struct RtInstanceAmbient {std::array<float,4> atlas{1,1,0,0},rotate{0,0,0,1};std::array<float,16> sh{};bool sh_read{};uint32_t light_set{};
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
// the original's cascades drew; read by rt_shadow.hlsl's RtSunEngineOnly (RtSunConstants::builtin_sets). The diagnostics that index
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
// The shader's record of a slice (rt_skin.hlsl): 20 words; T5: the blend elements' stream (its first vertex's byte in the
// storage and its stride; a stride 0: the vertex's own stream); T6: the wind and its TEXCOORD1's byte in the vertex; I-0143 tranche 3:
// its frame elements' bytes in the vertex and their formats (`frame`: NORMAL's in bits 0-1, TANGENT's 2-3, TANGENT1's 4-5; 0 none).
struct RtSkinRecord {uint32_t source_offset,stride,vertices,first,mode,index_offset,index_format,weight_offset,weight_format,palette,cancel,source,
    blend_offset,blend_stride,wind,wind_offset,normal_offset,tangent_offset,tangent1_offset,frame;};
static_assert(sizeof(RtSkinRecord)==80);
// The records of `slices` (the excluded ones too, with no vertex) and the vertices they need in all; `source_bytes`: the storage's
// size, then each further source's. A slice that cannot be skinned (its vertices past its source's bytes or its indices past the
// storage's, an element past the vertex or not 4-byte aligned, a source not given) is excluded; T6: a wind element so placed, or
// of an unknown format, leaves the slice without its wind (its rest pose). I-0143 tranche 3: a frame element misaligned, past the
// vertex or of a format not taken (half for NORMAL only) is dropped, the slice kept; TANGENT only beside a NORMAL kept, TANGENT1 only
// beside a TANGENT kept.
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
// with their wind, of them, and their vertices.
struct RtSkinCounters {uint64_t instances{},builds{},refits{},vertices{},failed{},bytes{},winds{},wind_vertices{};};
// The skinning of a frame's skinned instances, on the frame's list before its top level: the ones whose pose changed (or never
// written) skinned, then built (first, or after kRebuildAfter refits) or refitted; each one built becomes an instance of the top
// level with the identity transform (its positions are in the world); T6: one left out with a `rest` structure traced in its rest
// pose at `world` instead (counted with the left out). Throws on a device failure.
class RtSkinner {
public:
    static constexpr uint32_t kRebuildAfter=120;   // refits before a rebuild (a refit keeps the first build's tree: quality drifts)
    using Upload=std::function<UploadArena::Range(uint64_t bytes)>;
    void Encode(DeviceQueues& gpu,ID3D12GraphicsCommandList4* list,const Upload& upload,std::span<const RtSkinnedInstance> skinned,
        std::vector<RtInstance>& out,RtSkinCounters& counters);
    uint64_t Bytes() const noexcept {return scratch_bytes_;}
    void Close() noexcept {root_.Reset();pipeline_.Reset();scratch_.Reset();scratch_bytes_=0;}
private:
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
    };
    // The records and rows of `groups` (each a span of instances, in the order RtFillInstanceDescs numbers them), the copies and
    // their barriers on `list` (the table and rows readable by any shader after it). `ticket`: the last submitted ticket (every
    // list that may read a released view is submitted); `completed`: the queue's completed fence value. Throws on a device failure.
    Frame Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const Upload& upload,uint64_t ticket,uint64_t completed,
        std::initializer_list<std::span<const RtInstance>> groups);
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
private:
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
private:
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
// rt_lights.hlsl's RT_LIGHTS_CAST): `shade` casts every light (the shadowed ones whole, the four strongest others one sharp ray each).
inline constexpr uint32_t kRtLightsCast=4;
// I-0144 D-0318 (Thomas, 2026-11-29, the final review's H1, option 1; by default, no-rt-local-split.flag a bounded run's way back): kRtLightsAddedSplit, the added
// surfaces on RtMaskLocalAdded met over the whole segment by the visible emitters' lights, never by a kRtLightNoAdded one (the free
// lights and the fills keep the original's casters until their zone has its real sources); rt_lights.hlsl's RtLightsSplit. The bits 8, 16, 32 and 64 (the facing and near diagnostics, retired 2026-11-29) stay unused.
inline constexpr uint32_t kRtLightsAddedSplit=128;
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
    // I-0148 H1 (test tools): `variant` 1 or 2 draws `pt`'s reference or lever (rt_lights.hlsl RT_LIGHTS_PT_VARIANT) in pt's place,
    // its pipeline made on first use (not warmed); refused, `pt` itself. Whether the last Encode drew a variant:
    bool VariantDrawn() const noexcept {return variant_drawn_;}
    // Whether a variant's pipeline was refused (the sixth step review's L2: its row says so); read by the game thread's row.
    bool VariantRefused() const noexcept {return variant_refused_[0].load(std::memory_order_relaxed) || variant_refused_[1].load(std::memory_order_relaxed);}
    // I-0144 5h (rt-fill-traced.flag, a bounded run's test tool): rt_lights.hlsl's `fills` added (ONE/ONE) into `rtvs` with the same root
    // signature and state: `sets` the frame's fills block (cbLight's sets with only the fills the frame took out; bound at t0 and t1),
    // `scene`, `table` and `rows` as Encode's. Its pipeline made on its first call; false when refused (nothing drawn; the caller counts it).
    bool EncodeFills(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,RtLightsConstants constants,
        const D3D12_CPU_DESCRIPTOR_HANDLE rtvs[2]);
    void Close() noexcept {root_.Reset();pipeline_.Reset();pt_.Reset();fills_.Reset();pt_refused_=false;fills_refused_=false;
        for(auto& v:variants_)v.Reset();variant_refused_[0]=false;variant_refused_[1]=false;variant_drawn_=false;}
    bool PtRefused() const noexcept {return pt_refused_.load(std::memory_order_relaxed);}   // R4c: the PT pipeline refused (the RT level drawn instead)
private:
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline_,pt_,fills_;bool fills_refused_{};
    Microsoft::WRL::ComPtr<ID3D12PipelineState> variants_[2];std::atomic<bool> variant_refused_[2]{};bool variant_drawn_{};   // I-0148 H1
    std::atomic<bool> pt_refused_{};   // read by the game thread's row
};

// I-0125 R6b (R6-PLAN §3): the deferred surfaces' specular ambient traced (rt_reflect.hlsl), in place of the region draws. Its
// constants (rt_reflect.hlsl's Reflect): the camera as RtViewConstants' first rows, the extent, the slots of the depth, GB0, GB1, GB3,
// whether a material table is bound, the frame's seed, the counts of the regions, the lights and the light sets, the mode
// (kRtReflect*), the raster's material samplers' anisotropy and mip bias, `gi_paths` (I-0132 R12g: the GI's paths a pixel at the PT level, 1
// to kRtGiPathsMost; the former `cut`, unread since I-0132 R11d: no roughness cut), the sun's
// cone (its cosine; 0 sharp), the shadow rays' offset, `dominant` (unread since R11d, D-0262: no baked ambient; the layout kept) and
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
    // tool, off by default): the GI's, the specular's, the cache's update's and the probes' rays (TraceSurface), and the PT level's
    // reuse visibility (RtRestirSees), pass every alpha-tested slice's triangles through (RT_RECORD_ALPHA), as if the foliage were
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
    kRtPathMediumLegs=1048576};
// I-0128 R8b (R8-PLAN §3): the PT level's traced vertices a path (RtReflectConstants::bounces; the settings' bounces, 1 to the most), 1 the
// R7 paths (the cache at the first hit).
inline constexpr uint32_t kRtPathVerticesDefault=2,kRtPathVerticesMost=4;
// I-0132 R12g: the GI's paths a pixel at the PT level (RtReflectConstants::gi_paths; rt-gi-paths-N.flag, a test tool since its settings row went, ROADMAP workstream 2): ReSTIR GI's initial candidates,
// or the one-ray GI's rays averaged where ReSTIR does not run; 1 off the PT level.
inline constexpr uint32_t kRtGiPathsDefault=1,kRtGiPathsMost=4;
// I-0126 R7b (R7-PLAN §3): NVIDIA's radiance cache (SHaRC 1.6.5, rt_reflect.hlsl's cache_update and cache_resolve): its entries
// (rt_reflect.hlsl's RT_CACHE_ENTRIES: SHaRC's guide's baseline, 40 bytes each, 160 MiB), the update's block (one path a block of
// kRtCacheBlock x kRtCacheBlock pixels: RT_CACHE_BLOCK) and the resolve's group (256 threads).
inline constexpr uint32_t kRtCacheEntries=1u<<22,kRtCacheBlock=5,kRtCacheGroup=256;
inline constexpr float kRtCacheJump=100.f;   // metres between two GI frames' cameras that clear the cache (a warp, a map change)
// A region in the pass's buffer: CB_ENVMAP_REGION (400 bytes), its cube's bindless slot, 1 when parallax-corrected (_Pcc).
inline constexpr uint32_t kRtReflectRegionBytes=416;
struct RtReflectConstants {
    std::array<float,4> right{},up{},forward{},position{},jitter{};
    uint32_t width{},height{},depth{},gb0{},gb1{},gb3{},materials{},seed{},regions{},lights{},sets{},mode{},anisotropy{1};float texture_bias{};uint32_t gi_paths{1};float cone{};   // I-0132 R12g: gi_paths in the former `cut`'s place (unread since R11d)
    // I-0144 tranche 2 (a test tool, off by default): `sky_diffuse` in the former `shadow_colour`'s place (unread since R11d): its x the sky's
    // radiance scale on the diffuse paths (rt-sky-diffuse-x2/x4/x8.flag), 1 by default (the struct's default, FillRtReflectFrame's value); yzw unused.
    std::array<float,4> offset{kRtShadowRayOffset},dominant{},sky_diffuse{1.f,0.f,0.f,0.f},sun{};
    std::array<float,4> plane{};uint32_t water_width{},water_height{};float time{};uint32_t gb2{};   // R6d: FC_GlobalTime; I-0126 R7a: GB2's slot (the GI's albedo)
    std::array<float,4> previous{};   // I-0126 R7b: the camera's position at the cache's last resolve, kRtCacheEntries's bits in w (Bind fills them)
    // I-0126 R7c (R7-PLAN §7): nrd_signal's motion (the velocity target's slot, its rows' scale, the camera's current-to-previous
    // screen rows, row vectors: the velocity resolve's), the composes' denoised radiance (its slot: gi_compose the diffuse's, I-0132 R11
    // spec_compose the specular's), REBLUR's hit distance parameters.
    // I-0126 R7d: the bias check's accumulation (its UAV slot, with kRtReflectGiMean).
    uint32_t velocity{UINT32_MAX},denoised{UINT32_MAX},mean{UINT32_MAX},bounces{1};   // I-0128 R8b: the PT level's path vertices
    std::array<float,4> velocity_scale{};std::array<float,16> current_to_previous{};std::array<float,4> hit_distance{};
    // I-0126 R7d (R7-PLAN §8): ReSTIR GI's, the last ReSTIR frame's eye and the reservoirs' layout (RTXDI's block row pitch, its array
    // pitch, kRtRestir* bits, the surfaces' half): EncodeGiRestir fills them but the bits and the eye.
    std::array<float,4> eye_previous{};std::array<uint32_t,4> restir{};
    std::array<uint32_t,4> probe{};   // I-0129 R9a: the probes' requests' and results' bindless slots, their count (EncodeProbes fills it)
    // I-0132 R11b (R11-PLAN §13): shader execution reordering's scratch targets (RtReflections::MakeSer): the colour's and the hit
    // distance's UAV slots, then their SRV slots; UINT32_MAX: the frame's path programmes run as pixel shaders.
    std::array<uint32_t,4> ser{UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX};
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
    // path_distance, path_mask: path[1]), whose builds alone declare it (RT_PATH_ROWS).
    std::array<std::array<uint32_t,4>,2> path{};
};
static_assert(sizeof(RtReflectConstants)==896 && offsetof(RtReflectConstants,fog_path)==848 && offsetof(RtReflectConstants,path)==864);
// I-0126 R7d: ReSTIR GI's bits (rt_reflect.hlsl's RT_RESTIR_*): the temporal and the spatial resampling on, the last frame's history
// this extent's and serial's, this frame's surfaces in the second half.
enum : uint32_t {kRtRestirTemporal=1,kRtRestirSpatial=2,kRtRestirHistory=4,kRtRestirOdd=8,kRtRestirWide=16};   // R7d: Wide, the Jacobian's window [0.1, 10] (rt-gi-jacobian-wide.flag)
// I-0128 R8d (R8-PLAN §2): the temporal neighbour permuted (rt-restir-no-permute.flag off); the last frame's M at most (bits 8 to 15, 0 the
// shader's default 8; rt-restir-history-N.flag) and the share of the pixels shaded from their initial sample (bits 16 to 23, in 255ths;
// 102 unless rt-restir-no-decorrelate.flag): rt_reflect.hlsl's RT_RESTIR_PERMUTE, RT_RESTIR_CAP, RT_RESTIR_SHARE.
enum : uint32_t {kRtRestirPermute=32};
// I-0128 R8d (R8's final review L8): whether a frame's paths go past their first hit (rt_reflect.hlsl's PathVertices() > 1): the
// programmes with PathFrom compiled in then (RT_PATHS 1), the others without it.
inline bool RtPathsOf(const RtReflectConstants& c) noexcept {return (c.mode&kRtReflectPt) && ((c.mode&kRtReflectPathNoCache) || c.bounces>1);}
inline constexpr uint32_t kRtRestirCapShift=8,kRtRestirShareShift=16;
inline constexpr uint32_t RtRestirCapOf(uint32_t stages) noexcept {return (stages>>kRtRestirCapShift)&0xFFu;}
inline constexpr uint32_t RtRestirShareOf(uint32_t stages) noexcept {return (stages>>kRtRestirShareShift)&0xFFu;}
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
    // I-0132 R12d: every kind (Make's 0 to 13) made once through the device's pipeline store at start (rt_scene.cpp), so that a kind's
    // first frame finds it there; `done` counts each kind tried; the number made returned.
    static constexpr int kWarmKinds=14;   // Make's kinds 0 to 13 warmed; 14 (fog_veil) made on first use, never warmed; 15 (I-0148's nrd_signal variant) Describe's alone, made by EncodeNrdSignal, never by Make; a new warmed kind raises it (Make's ternary and Describe); I-0144 tranche 5b: kind 13 (fog_apply) warmed with the fog only
    static constexpr uint32_t kWarmPipelines=uint32_t(kWarmKinds)+1;   // the kinds and SER's state object
    static constexpr int kSerApplyKind=12;   // SER's own kind (its apply draw), warmed with SER only
    static constexpr int kFogApplyKind=13;   // the fog's own kind (its application), warmed with the fog only, as the fog's compute pipelines (fog_light, fog_sky, fog_solve, fog_place, fog_roof, fog_solve_roof)
    static constexpr uint32_t kWarmFogComputes=6;   // those compute pipelines (fog_place since D-0335's default; fog_roof and fog_solve_roof since 12.1 suite 9's)
    // The warm-up's count: every kind and SER's state object with SER, without both SER's (kSerApplyKind and the state object); with the fog, its compute pipelines too, without it not kFogApplyKind.
    static constexpr uint32_t WarmTotal(bool ser,bool fog) noexcept {return kWarmPipelines-(ser?0u:2u)-(fog?0u:1u)+(fog?kWarmFogComputes:0u);}
    // `ser`: SER's state object too (kept for MakeSer); `fog`: the traced fog's pipelines too (D-0320: on by default); DropWarmed releases one MakeSer never took (before the device closes).
    static uint32_t Warm(ID3D12Device* device,const std::atomic<bool>& cancel,std::atomic<uint32_t>& done,bool ser,bool fog) noexcept;
    static uint32_t WarmSer(ID3D12Device* device,const std::atomic<bool>& cancel,std::atomic<uint32_t>& done) noexcept;   // SER's, after the rest
    static void DropWarmed() noexcept;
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
    // I-0126 R7d (R7-PLAN §8): ReSTIR GI on a PT GI frame (rt_reflect.hlsl's gi_temporal, gi_spatial, gi_shade), in place of EncodeGi's
    // one draw: its reservoirs (two arrays, RTXDI's block-linear layout) and surfaces (two halves) at constants' extent, made by
    // MakeRestir (true when made: no history yet), then the three draws with UAV barriers between them, the last adding into `rtv` as
    // EncodeGi. The caller holds the buffers (HoldRestir) on every frame that uses them. Throws on a device failure.
    bool MakeRestir(ID3D12Device* device,uint32_t width,uint32_t height,bool initial=false);   // I-0128 R8d: `initial`, the surfaces' third part (a decorrelated share)
    void HoldRestir(std::vector<std::shared_ptr<const void>>& kept) const;
    void ReleaseRestir() noexcept {for(auto& buffer:restir_)buffer.Reset();restir_width_=restir_height_=0;restir_initial_=false;}   // the frames that used them hold them
    void EncodeGiRestir(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv);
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
    // I-0132 R11b (R11-PLAN §13): shader execution reordering on the PT level's paths. MakeSer makes, once, the ray generation state
    // object (rt_reflect.hlsl's trace_hit_ser and gi_temporal_ser, lib_6_9, the reflections' root as its global root) and its shader
    // table, and at this extent the two scratch targets (R11G11B10 colour, R16F hit distance, in UNORDERED_ACCESS) with their four heap
    // slots (UAV, UAV, SRV, SRV; a new extent's in new slots, the former ones released after `submitted`, their targets held by the
    // frames that used them); throws when the device cannot (the caller turns SER off: the pixel shaders then, the same picture).
    // With constants.ser set (SerSlots), Encode's and EncodeGiRestir's path programmes dispatch the reordered builds in their place:
    // Encode's into the scratch targets, then a draw of trace_hit's pipeline state (ser_apply) copies them where trace_hit writes.
    void MakeSer(ID3D12Device* device,BindlessHeap& heap,uint32_t width,uint32_t height,uint64_t completed,uint64_t submitted);
    std::array<uint32_t,4> SerSlots() const noexcept {return ser_slots_;}
    uint64_t SerDispatches() const noexcept {return ser_dispatches_.load(std::memory_order_relaxed);}
    // I-0148 (the final review's M1): the test tools' variants refused (latched until Close), and whether the last NRD signal drew
    // kind 15 (read on the render worker, after EncodeNrdSignal).
    bool NrdFlatNearRefused() const noexcept {return signal_near_refused_.load(std::memory_order_acquire);}   // acquire: its HRESULT stored before
    bool NrdFlatNearDrawn() const noexcept {return signal_near_drawn_;}
    bool ProbeInsideRefused() const noexcept {return probe_inside_refused_.load(std::memory_order_acquire);}
    int32_t NrdFlatNearRefusal() const noexcept {return signal_near_hr_.load(std::memory_order_relaxed);}
    int32_t ProbeInsideRefusal() const noexcept {return probe_inside_hr_.load(std::memory_order_relaxed);}
    bool SerMade() const noexcept {return ser_state_!=nullptr;}   // the render thread's
    // The render thread's: an Encode or EncodeGiRestir that could not prepare its SER dispatch (it drew with the pixel shader), once.
    std::string TakeSerFailure() {std::string taken;taken.swap(ser_failure_);return taken;}
    void HoldSer(std::vector<std::shared_ptr<const void>>& kept) const;
    void ReleaseSerViews(BindlessHeap& heap,uint64_t ticket) noexcept {for(auto& slot:ser_slots_){if(slot!=UINT32_MAX){try{heap.Release(slot,ticket);}catch(...){}}slot=UINT32_MAX;}}
    // I-0149 T1 (DESIGN §4): the PT level's integrator (rt_path.hlsli). MakePath makes at this extent its three scratch targets (the diffuse
    // and the specular, R16G16B16A16_FLOAT; RR's specular hit distance, kRrHitDistanceFormat; in UNORDERED_ACCESS; typed UAV stores checked, target 0's load too: T2's path_mask) and their six heap slots
    // (three UAVs, three SRVs; a new extent's in new slots, the former released after `submitted`) and, with `ser` (the frame's SER on),
    // path_ser's own state object once (T1's step review M2; a refusal latched, TakePathSerFailure). EncodePath: the paths (path_ser through
    // that state object where it is made and constants.ser is set, else path_trace's pixel shader), the targets made readable, then
    // RR's specular hit distance drawn into `distance` when given (path_distance). EncodePathCompose: path_compose added (ONE, ONE) into
    // `rtvs` (the light targets 0 and 1), the targets writable again. `flags`: path[0].w (kRtPath*). Both throw on a missing input.
    // I-0149 T2: EncodePath first draws path_mask (kinds 19, 20: the stencil bit 0x08 into the diffuse target's alpha) through `stencil`, the
    // read-only depth-stencil view (the reflections' own), unless kRtPathStencilAll. path_ser's state object is made off the render thread
    // (T1's final review L3: about 6.5 s of the driver's): MakePath starts it once and takes it when ready; the frames before it draw the
    // pixel shader's paths, the same picture.
    void MakePath(ID3D12Device* device,BindlessHeap& heap,uint32_t width,uint32_t height,uint64_t completed,uint64_t submitted,bool ser);
    std::string TakePathSerFailure() {std::string taken;taken.swap(path_ser_failure_);return taken;}   // the render thread's, once
    // T1's third review M3: path_ser's state object's making time alone (microseconds, -1 until tried; any thread).
    int64_t PathSerMakeMicroseconds() const noexcept {return path_ser_make_us_.load(std::memory_order_relaxed);}
    void EncodePath(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,uint32_t flags,D3D12_CPU_DESCRIPTOR_HANDLE distance,
        D3D12_CPU_DESCRIPTOR_HANDLE stencil);
    void EncodePathCompose(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,const D3D12_CPU_DESCRIPTOR_HANDLE (&rtvs)[2]);
    bool PathReady(uint32_t width,uint32_t height) const noexcept {return path_targets_[0] && path_width_==width && path_height_==height;}
    bool PathReadable() const noexcept {return path_readable_;}   // EncodePath ran and EncodePathCompose has not yet
    uint64_t PathDispatches() const noexcept {return path_dispatches_.load(std::memory_order_relaxed);}   // through SER (the rest the pixel shader's)
    void HoldPath(std::vector<std::shared_ptr<const void>>& kept) const;
    // I-0149 T4a (DESIGN §5.1 item 1): path_water (kind 21, made by MakePath's caller through MakePathWater before the frame commits), one draw
    // over the render extent that writes into `constants.path[0].y`'s UAV every texel of the scene copy C1 (path[0].x's SRV): C1's own, or
    // where its alpha is 0 (WatDpt's refraction mask) the refracted ray's light. The caller binds the slots, the depth t56 (constants.depth)
    // and the water's plane, makes the barriers and copies the output back into C1. Throws on a missing input.
    void MakePathWater(ID3D12Device* device) {Make(device,21);}
    void EncodePathWater(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
        D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
        D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,const RtReflectConstants& constants);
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
    void ReleasePathViews(BindlessHeap& heap,uint64_t ticket) noexcept {for(auto& slot:path_slots_){if(slot!=UINT32_MAX){try{heap.Release(slot,ticket);}catch(...){}}slot=UINT32_MAX;}}
    void Close() noexcept {path_probe_.Reset();path_probe_heap_.Reset();ser_state_.Reset();ser_table_.Reset();ser_apply_.Reset();for(auto& target:ser_targets_)target.Reset();ser_width_=ser_height_=0;ser_slots_={UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX};root_.Reset();pipeline_.Reset();hit_.Reset();water_.Reset();gi_.Reset();signal_.Reset();compose_.Reset();update_.Reset();resolve_.Reset();probe_.Reset();probe_inside_.Reset();fog_probe_.Reset();for(auto& p:probe_slots_){p.results.Reset();p.readback.Reset();p.fog_results.Reset();p.fog_readback.Reset();p.requests_view=p.results_view=p.fog_results_view=UINT32_MAX;}
        temporal_.Reset();spatial_.Reset();shade_.Reset();hit_path_.Reset();gi_path_.Reset();spec_compose_.Reset();fog_apply_.Reset();fog_veil_.Reset();signal_near_.Reset();signal_near_refused_=false;probe_inside_refused_=false;signal_near_drawn_=false;signal_near_hr_=0;probe_inside_hr_=0;fog_light_.Reset();fog_sky_.Reset();fog_solve_.Reset();fog_density_.Reset();fog_place_.Reset();fog_roof_.Reset();fog_solve_roof_.Reset();fog_solve_medium_.Reset();fog_solve_roof_medium_.Reset();   /* 12.1 suite 8's fixes' step review L1: the roof pipelines too */ for(auto& buffer:restir_)buffer.Reset();restir_width_=restir_height_=0;restir_initial_=false;
        for(auto& buffer:cache_)buffer.Reset();cache_none_.Reset();cache_cleared_=false;
        if(path_ser_making_.valid()){try{path_ser_making_.wait();path_ser_making_={};}catch(...){}}   // I-0149 T2: its maker done before the device goes
        path_trace_.Reset();path_compose_.Reset();path_distance_.Reset();path_water_.Reset();path_glass_.Reset();path_crystal_.Reset();for(auto& mask:path_mask_)mask.Reset();path_ser_state_.Reset();path_ser_table_.Reset();path_ser_refused_=false;path_ser_failure_.clear();for(auto& target:path_targets_)target.Reset();path_width_=path_height_=0;path_slots_.fill(UINT32_MAX);path_readable_=false;}
private:
    void Bind(ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,D3D12_GPU_VIRTUAL_ADDRESS scene,
        D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,
        RtReflectConstants constants,bool compute=false);
    ID3D12PipelineState* Make(ID3D12Device* device,int kind);
    static D3D12_GRAPHICS_PIPELINE_STATE_DESC Describe(int kind,ID3D12RootSignature* root) noexcept;   // I-0132 R12d: Make's and Warm's
public:
    static D3D12_GRAPHICS_PIPELINE_STATE_DESC DescribeForTest(int kind) noexcept {return Describe(kind,nullptr);}   // I-0149 T7d's step review H1: the unit tests read a kind's description
private:
    static Microsoft::WRL::ComPtr<ID3D12StateObject> CreateSerState(ID3D12Device* device,ID3D12RootSignature* root);   // MakeSer's and Warm's
    void MakeRoot(ID3D12Device* device);void MakeCache(ID3D12Device* device);
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline_,hit_,water_,gi_,signal_,compose_,update_,resolve_;   // R7c: signal_, compose_
    Microsoft::WRL::ComPtr<ID3D12PipelineState> temporal_,spatial_,shade_;   // I-0126 R7d: ReSTIR GI's draws
    Microsoft::WRL::ComPtr<ID3D12PipelineState> hit_path_,gi_path_;   // I-0128 R8d: trace_hit and gi with PathFrom (RT_PATHS 1)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> spec_compose_;   // I-0132 R11: NRD's specular written into SpecularAcc
    Microsoft::WRL::ComPtr<ID3D12PipelineState> fog_apply_;   // I-0144 tranche 5: kind 13, the traced fog's application (EncodeFogApply)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> fog_veil_;   // I-0144 5c.3: kind 14, fog_veil (EncodeFogVeil; not warmed)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> signal_near_;   // I-0148 « Next » 2: kind 15, nrd_signal's variant (RT_NRD_FLAT_NEAR 1) under kRtReflectNrdFlatNear (EncodeNrdSignal; not warmed)
    std::atomic<bool> signal_near_refused_{},probe_inside_refused_{};bool signal_near_drawn_{};   // I-0148 (the final review's M1): the variants refused, latched
    std::atomic<int32_t> signal_near_hr_{},probe_inside_hr_{};   // their HRESULTs (the ninth step review's M1)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> fog_light_,fog_sky_,fog_solve_,fog_density_,fog_place_,fog_roof_,fog_solve_roof_,fog_solve_medium_,fog_solve_roof_medium_;   // I-0149 T7: fog_solve's builds writing the paths' volumes (rt-path-medium.flag), made on first use, not warmed;   // I-0144 12.1 suite 8: fog_roof and fog_solve_roof (its reader, the final review M1) made by PrepareFog with the roof volume (the pre-pass, play's default with the mist since 12.1 suite 9; warmed through the store, RtReflections::Warm)   // I-0144 tranche 5m: fog_density, made on first use under the matter's bits (not warmed); 12.1 step 3: fog_place, under kRtFogPlace (warmed since D-0335)   // I-0144 tranche 5 steps 5a.4, 5a.5: the light volume's three compute programmes (EncodeFog)
    // I-0132 R11b: SER's state object, its shader table (two raygen records, 64 bytes apart: trace_hit_ser, gi_temporal_ser), the
    // apply draw's pipeline (kind 12: trace_hit's states, ser_apply), the scratch targets (colour, distance) at their extent, their slots.
    Microsoft::WRL::ComPtr<ID3D12StateObject> ser_state_;Microsoft::WRL::ComPtr<ID3D12Resource> ser_table_;Microsoft::WRL::ComPtr<ID3D12PipelineState> ser_apply_;
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,2> ser_targets_;uint32_t ser_width_{},ser_height_{};std::array<uint32_t,4> ser_slots_{UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX};
    void DispatchSer(ID3D12GraphicsCommandList4* list4,uint32_t record,uint32_t width,uint32_t height);
    std::atomic<uint64_t> ser_dispatches_{};std::string ser_failure_;   // the step review's L2 (the dispatches, read by the game thread's row) and M1
    void SerBarrier(ID3D12GraphicsCommandList* list,bool to_read);
    // I-0149 T1: the integrator's pipelines (kinds 16 path_trace, 17 path_compose, 18 path_distance: made on first use, not warmed), its
    // scratch targets at their extent and their slots (UAV x 3, SRV x 3), whether they are readable (between EncodePath and EncodePathCompose).
    Microsoft::WRL::ComPtr<ID3D12PipelineState> path_trace_,path_compose_,path_distance_;
    Microsoft::WRL::ComPtr<ID3D12PipelineState> path_water_;   // I-0149 T4a: kind 21, path_water (MakePathWater; not warmed)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> path_glass_;   // I-0149 T4b: kind 22, path_glass (MakePathGlass; not warmed)
    Microsoft::WRL::ComPtr<ID3D12PipelineState> path_crystal_;   // I-0149 T4c: kind 23, path_crystal (MakePathCrystal; not warmed)
    std::array<Microsoft::WRL::ComPtr<ID3D12PipelineState>,2> path_mask_;   // I-0149 T2: kinds 19 (bit 0x08 EQUAL) and 20 (NOT_EQUAL), path_mask
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,3> path_targets_;uint32_t path_width_{},path_height_{};std::array<uint32_t,6> path_slots_{UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX};
    bool path_readable_{};std::atomic<uint64_t> path_dispatches_{};
    // T1's step review M2: path_ser's own state object and its one-record table (MakePath), its refusal latched until Close.
    Microsoft::WRL::ComPtr<ID3D12StateObject> path_ser_state_;Microsoft::WRL::ComPtr<ID3D12Resource> path_ser_table_;bool path_ser_refused_{};std::string path_ser_failure_;std::atomic<int64_t> path_ser_make_us_{-1};
    // I-0149 (path_ser's hang): rt-path-probe.flag's words (MakePathProbe), their raw UAV's slot (kept until the heap ends: Close leaves it).
    Microsoft::WRL::ComPtr<ID3D12Heap> path_probe_heap_;Microsoft::WRL::ComPtr<ID3D12Resource> path_probe_;uint32_t path_probe_slot_{UINT32_MAX};bool path_probe_refused_{};
    void MakePathProbe(ID3D12Device* device,BindlessHeap& heap,uint64_t completed) noexcept;
    // I-0149 T2: path_ser's state object and table being made off the render thread (MakePath starts it once, takes it when ready; Close waits).
    struct PathSerMade {Microsoft::WRL::ComPtr<ID3D12StateObject> state;Microsoft::WRL::ComPtr<ID3D12Resource> table;std::string failure;};
    std::future<PathSerMade> path_ser_making_;
    void PathBarrier(ID3D12GraphicsCommandList* list,bool to_read);
    // I-0129 R9a: the probes' programme and, a frame slot, its results (kRtProbesMost x 64 bytes, UAV-capable, COMMON) with their
    // readback and the two heap slots (the requests' raw view, written each frame; the results' UAV, written once).
    Microsoft::WRL::ComPtr<ID3D12PipelineState> probe_,fog_probe_,probe_inside_;   // I-0144 5c.1: fog_probe_, made by PrepareFogProbes (EncodeFogProbes refuses without it); I-0148: probe_inside_, H3's variant, made under kRtReflectProbeInside only
    // I-0144 5c.1: a slot's fog results (kRtProbesMost x 48 bytes, UAV-capable, COMMON), their readback and heap slot (the UAV, written once).
    struct ProbeSlot {Microsoft::WRL::ComPtr<ID3D12Resource> results,readback,fog_results,fog_readback;uint32_t requests_view{UINT32_MAX},results_view{UINT32_MAX},fog_results_view{UINT32_MAX};};
    std::array<ProbeSlot,max_frame_slots> probe_slots_;
    // R7d: ReSTIR GI's reservoirs (RTXDI_PackedGIReservoir, 32 bytes, two arrays) and surfaces (16 bytes, two halves) at their extent,
    // UAV-capable, in COMMON (promoted by their first use in a list, as the cache's); bound at u3 and u4 (the stand-by buffer before).
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,2> restir_;uint32_t restir_width_{},restir_height_{},restir_row_pitch_{},restir_array_pitch_{};
    bool restir_initial_{};   // I-0128 R8d: the surfaces buffer holds the initial estimates' third part
    // R7b: the cache's hash entries (8 bytes an entry), its frame's accumulation and its resolved cells (16 bytes each); bound to
    // every pass of the root (u0 to u2), the queries reading only where the constants carry kRtReflectCache.
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,3> cache_;bool cache_cleared_{};std::array<float,4> previous_{};bool previous_set_{};
    uint32_t cache_hit_no_sun_{};   // I-0144 12.1 step 2 (D-0338's second step review M1): the last update's kRtReflectHitNoSun; an update with the other clears the cells first
    // R7b's step review L2: until the cache is made (its first GI frame), u0 to u2 bound to this small buffer (never read: the
    // queries read only with kRtReflectCache), so the reflections and the water never depend on the cache's allocation.
    Microsoft::WRL::ComPtr<ID3D12Resource> cache_none_;
};
// RtReflections::WarmTotal's four cases (after the class: a member function is not usable in a constant expression inside its own class) (kWarmKinds 14 kinds + SER's state object = 15; kind 12 and the state object only with SER, kind 13 only with the fog, the fog's six compute pipelines with the fog, fog_place's since D-0335, fog_roof's and fog_solve_roof's since 12.1 suite 9): SER and fog 15+6 = 21; SER alone 15-1 = 14; fog alone 15-2+6 = 19; neither 15-3 = 12.
static_assert(RtReflections::kWarmPipelines==15 && RtReflections::WarmTotal(true,true)==21 && RtReflections::WarmTotal(true,false)==14 && RtReflections::WarmTotal(false,true)==19 && RtReflections::WarmTotal(false,false)==12);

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
