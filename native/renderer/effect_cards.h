#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <d3d12.h>
#include <wrl/client.h>
#include <array>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace ds3native {
struct NativeEffectDraw;
struct NativeEffectFrame;
class BindlessHeap;
// I-0149 T5 (DESIGN §6.1): the effect cards. Each eligible classic effect draw is drawn a second time, right after itself, by the
// effect stage, through a geometry programme of ours (shaders/effect_card_gs.hlsl, one entry a signature of the census) into a card
// atlas; its triangles' world positions go into the card buffer, one bottom level of their own under a top level of their own,
// which the rays read the frame after (shaders/rt_effects.hlsli). On by default (D-0341); no-rt-effects.flag (a bounded run's): off, nothing is made.
// The constants below are mirrored by the HLSL (effect_card_gs.hlsl's CARD_*, rt_effects.hlsli's EFFECT_CARD_*).
inline constexpr uint32_t kEffectCardCapacity=16384;            // triangles a frame (the bottom level's)
inline constexpr uint32_t kEffectCardAtlasWidth=4096,kEffectCardAtlasHeight=2048;   // RGBA16F; a column a size class (EffectCardColumns)
inline constexpr uint32_t kEffectCardHeader=64;                 // the classes' four counters, the triangles' (16), the dropped (20)
inline constexpr uint32_t kEffectCardPositions=kEffectCardHeader;   // 3 x float3 a triangle: the bottom level's vertex buffer
inline constexpr uint32_t kEffectCardRecords=kEffectCardPositions+kEffectCardCapacity*36;   // 8 bytes a triangle
inline constexpr uint32_t kEffectCardBufferBytes=kEffectCardRecords+kEffectCardCapacity*8;
inline constexpr uint32_t kEffectCardRootConstants=24;          // the geometry programme's b13: the inverse's rows, the code, the flags, the extent, the columns (T5b)
// T5b (DESIGN §6.1 « T5b »): the atlas' columns, one a size class (tiles of 8, 16, 32 and 64 texels), placed each frame from the classes'
// demand on the frames before. A column is given as its left edge (bits 0 to 7) and width (bits 8 to 15) in units of 64 texels, the
// whole height; the four side by side fill the atlas' 64 units.
inline constexpr uint32_t kEffectCardColumnUnit=64,kEffectCardColumnUnits=kEffectCardAtlasWidth/kEffectCardColumnUnit;
static_assert(kEffectCardColumnUnit==64,"effect_card_gs.hlsl's CardBegin decodes the columns in units of 64 texels (its step review's L6)");
using EffectCardLayout=std::array<uint32_t,4>;
inline constexpr uint32_t EffectCardColumn(uint32_t left,uint32_t width) noexcept {return (left&0xFFu)|(width&0xFFu)<<8;}
inline constexpr EffectCardLayout kEffectCardDefaultLayout{EffectCardColumn(0,16),EffectCardColumn(16,16),EffectCardColumn(32,16),EffectCardColumn(48,16)};   // T5a's four columns of 1024
// The tiles class `k` holds under `layout` (the geometry programme's room: tiles a row x rows).
inline constexpr uint32_t EffectCardRoom(const EffectCardLayout& layout,int k) noexcept {
    const uint32_t size=8u<<k,width=(layout[k]>>8&0xFFu)*kEffectCardColumnUnit;return (width/size)*(kEffectCardAtlasHeight/size);}
// The triangles that chose class k first on a frame whose counters were `asked` under `layout`: a class's counter also counts the
// triangles the class above sent down when full (the geometry programme tries the next smaller), asked above past its room.
std::array<float,4> EffectCardFirstChoice(const std::array<uint32_t,4>& asked,const EffectCardLayout& layout) noexcept;
// The columns for a demand (triangles a frame by first choice): each class's width the share of its tiles' area, one unit at least,
// the units left over by rounding to the class with the most; no demand at all gives T5a's columns.
EffectCardLayout EffectCardColumns(const std::array<float,4>& demand) noexcept;
// The demand's tile area (texels) a layout leaves unplaced: each class's demand past its room, by its tile's area.
double EffectCardUnplaced(const std::array<float,4>& demand,const EffectCardLayout& layout) noexcept;
// The columns kept from frame to frame (T5b's final review, M1: EffectCardColumns alone moved them about every third frame): `current`
// is kept unless EffectCardColumns' layout leaves less of the demand's area unplaced by more than kEffectCardColumnsMargin of that
// area or of the atlas', the smaller (its step review's M1: a margin of the demand alone grew past what any layout can place).
inline constexpr double kEffectCardColumnsMargin=0.05;
EffectCardLayout EffectCardNextColumns(const std::array<float,4>& demand,const EffectCardLayout& current) noexcept;
// T5b: E07's GPU particles. Each eligible particle draw is drawn a second time right after itself through its own vertex and geometry
// programmes with their output streamed into a ring (a region a draw, its filled size in a cell of its own); a compute programme of
// ours (shaders/effect_card_args.hlsl) turns each cell into a draw's arguments; the effect stage's card section then draws each region
// back through pass_<Lxx> and card_<Lxx> (effect_card_gs.hlsl) and the draw's pixel programme, as a classic draw's card.
inline constexpr uint32_t kEffectCardStreamDraws=64;             // particle draws carded a frame
inline constexpr uint64_t kEffectCardStreamBytes=32ull<<20;      // the ring
inline constexpr uint32_t kEffectCardStreamCell=16;              // a draw's filled-size cell (the GPU writes its first 4 bytes)
inline constexpr uint32_t kEffectCardStreamTriangles=kEffectCardCapacity;   // a draw's region at most this many triangles
inline constexpr uint64_t kEffectCardStreamFloor=1024;          // a region sized from what its key streamed: at least this many triangles (its step review's M3)
// Mirrored in shaders/effect_card_args.hlsl (its step review's L6): numthreads(64), stream_regions[32] (two draws a register).
static_assert(kEffectCardStreamDraws==64,"effect_card_args.hlsl's numthreads and stream_regions follow kEffectCardStreamDraws");
// The stream-output declaration of a VFX census signature (each element at its mask's width, packed in order; the names point into
// effect_card_table.h) and the matching input layout of its pass_<Lxx> (CARDV<n>); false for a signature that is not a VFX one or a
// mask that is not contiguous from x.
struct EffectCardStream {std::vector<D3D12_SO_DECLARATION_ENTRY> entries;std::vector<D3D12_INPUT_ELEMENT_DESC> elements;uint32_t stride{};};
bool EffectCardStreamOf(int signature,EffectCardStream& out);
// A geometry programme's dcl_maxout (its vertices a primitive at most); 0 when unreadable.
uint32_t EffectCardGsMaxOut(const uint8_t* bytes,size_t size) noexcept;
// The clip-to-world inverse of a VFX geometry programme's output, from its view-projection `vp` (GS b9's m_gViewProjMatrix, four rows:
// clip = vp x position, column vectors) using clip x, y and w alone (the programme's z is a pulled-forward depth of its own): rows over
// (x, y, 1, w), the fourth (0, 0, 1, 0). False when singular or not finite.
bool EffectCardInverseXyw(const float* vp,std::array<float,16>& rows) noexcept;
// T5b (its step review's M3 and the fixes' reviews): the particles' regions read back from a frame, and each key's history (vertex and
// geometry programmes, the bound). A region: its key, its bytes, the bytes its estimate asked (before the ring's room cut it), its
// worst case, its stride, the bytes the GPU filled. EffectCardStreamUpdate reduces the regions per key (the most triangles, whether
// one was full while its own estimate, below the worst case, was the limit: a region the ring cut asks no reset), then updates each
// key once: a full one forgotten (its next draw the worst case), the others their most, decaying by 1/32 a frame read; a key not
// read back for more than 256 (up to 320) frames read forgotten (swept every 64). Returns the regions found full (the ring's cuts among
// them); `vertices` the vertices streamed; `cut`, when given, the regions found full that the ring's room cut (bytes below asked).
struct EffectCardStreamRead {uint64_t key{},bytes{},asked{},worst{};uint32_t stride{},filled{};};
struct EffectCardSeen {uint64_t most{},read{};};
uint64_t EffectCardStreamUpdate(const std::vector<EffectCardStreamRead>& regions,std::unordered_map<uint64_t,EffectCardSeen>& seen,uint64_t read,uint64_t& vertices,uint64_t* cut=nullptr);
// The record, 8 bytes a triangle. Its first word: the tile's origin in texels (x bits 0 to 11, y bits 12 to 22) and the flags below;
// its second: the size class (bits 0 to 2, the geometry programme's) and from bit 3 the code: the bank's RenderTarget[0] colour blend
// (source and destination D3D12_BLEND in 5 bits each, then D3D12_BLEND_OP in 3; blend off: ONE, ZERO, ADD), then its alpha blend
// the same way (read for a layer card alone: the layer's transmittance).
inline constexpr uint32_t kEffectCardFlagFogAlpha=1u<<23;   // PS b0's g_ps_FogMultMode above 0: the fog scales the alpha, else it draws the colour toward the fog's
inline constexpr uint32_t kEffectCardFlagLayer=1u<<24;      // a pass 0x31 draw into the half-size layer (composited into the scene as L.rgb + scene x L.a)
inline constexpr uint32_t kEffectCardFlagCoverage=1u<<25;   // alpha to coverage (the bank's +0xD0..+0x190; one sample): kept where the alpha is 0.5 or more
inline constexpr uint32_t EffectCardBlendBits(bool enable,uint32_t source,uint32_t destination,uint32_t operation) noexcept {
    if(!enable){source=D3D12_BLEND_ONE;destination=D3D12_BLEND_ZERO;operation=D3D12_BLEND_OP_ADD;}
    return (source&31u)|(destination&31u)<<5|(operation&7u)<<10;}
// The code as the record's second word holds it (bits 3 to 28). A part the write mask leaves out keeps its destination (ZERO, ONE,
// ADD): the bank's masks are 15, 7 (no alpha: a layer card's transmittance untouched) and 0 (not carded).
inline constexpr uint32_t kEffectCardKeep=(uint32_t(D3D12_BLEND_ZERO)&31u)|(uint32_t(D3D12_BLEND_ONE)&31u)<<5|(uint32_t(D3D12_BLEND_OP_ADD)&7u)<<10;
inline constexpr uint32_t EffectCardCode(const D3D12_RENDER_TARGET_BLEND_DESC& b) noexcept {
    const uint32_t colour=(b.RenderTargetWriteMask&7u)?EffectCardBlendBits(b.BlendEnable!=FALSE,b.SrcBlend,b.DestBlend,b.BlendOp):kEffectCardKeep;
    const uint32_t alpha=(b.RenderTargetWriteMask&8u)?EffectCardBlendBits(b.BlendEnable!=FALSE,b.SrcBlendAlpha,b.DestBlendAlpha,b.BlendOpAlpha):kEffectCardKeep;
    return (colour|alpha<<13)<<3;}
// One element of a DXBC signature chunk (ISGN, OSGN, OSG5, OSG1): its semantic name, index, register, mask, system value and
// component type, as effect_card_table.h lists the census' elements.
struct EffectCardSignatureElement {std::string name;uint32_t index{},reg{};uint8_t mask{};uint32_t system{},component{};};
// The output (or input) signature of a DXBC programme, in its chunk's order; false when the container or its chunk cannot be read.
bool EffectCardReadSignature(const uint8_t* bytes,size_t size,bool output,std::vector<EffectCardSignatureElement>& out);
// The census signature (an index of kEffectCardSignatures) equal to `elements` (names compared without case, every field equal);
// -1 when none.
int EffectCardMatch(const std::vector<EffectCardSignatureElement>& elements) noexcept;
// Whether a hull programme's tessellator outputs lines or points (its dcl_tessellator_output_primitive): such a draw is not carded.
// False when its programme declares a triangle output; true too when it cannot be read.
bool EffectCardHullNotTriangles(const uint8_t* bytes,size_t size) noexcept;
// The clip-to-world inverse of a draw: `view` and `projection` as their constant block holds them (four registers each, the vertex
// stage's dp4 rows: clip = projection x view x position, column vectors); its rows into `rows`. False when singular or not finite.
bool EffectCardInverse(const float* view,const float* projection,std::array<float,16>& rows) noexcept;
// The ray side's composition (rt_effects.hlsli's EffectCardAffine, the same rule; the design review's H1, H2 and M3): what one card
// does to the light behind it, per channel, as two affine maps over the stack (E, T), the light in front and the transmittance of the
// leg's own light `behind` (the result E + T x behind): E' = a + p E, T' = u + q T. A full-size card blends over the whole (its blend
// as a + b d over the destination d: p = q = b, u = 0; the destination alpha taken as 1); a layer card maps the layer's own stack
// (Le, La), from (0, 1): Le' = a + p Le with its colour blend's a and p, La' = u + q La with its alpha blend's u and q; the rays then take
// E = Le + La E, T = La T (the layer composited over the scene: the step review's M2). `code` the record's second word
// shifted right by 3, `flags` its first word; `source` and `alpha` the texel's. False when the card changes nothing (an identity, a
// coverage cut, an operation outside the bank's: MIN and MAX). The destination factor's own dependence on the destination (DEST_COLOR
// as a destination factor) is dropped: no bank entry has one. Exposed for the unit test.
struct EffectCardMap {float a{},p{1},u{},q{1};};
bool EffectCardAffine(uint32_t code,uint32_t flags,float source,float alpha,EffectCardMap& out) noexcept;
// rt_effects.hlsli's EffectsOver after its walk, one channel (T5b, a named limit of T5a's: its eviction and two stacks had no C++
// mirror): the cards a ray met, in the order met (`met`: each one's distance, map and stack). The kEffectCardNearest nearest kept
// sorted nearest first; a full list evicts its farthest (the new card when it is the farthest or ties it), folded at once over the cards
// folded before it; then the kept composed from the farthest over the folded, each card in its stack (full-size: E, T from (0, 1); the
// layer's: Le, La from (0, 1)), and E = Le + La E, T = La T. Exact when the cards evicted were met farthest first (the nearer ones in any
// order between them) or commute (additive cards); otherwise the evicted ones are composed in the order evicted, behind the kept.
// Exposed for the unit test.
inline constexpr uint32_t kEffectCardNearest=8;   // rt_effects.hlsli's EFFECT_CARD_NEAREST (the build compares them)
struct EffectCardMet {float t{};EffectCardMap map;bool layer{};};
void EffectCardsCompose(const std::vector<EffectCardMet>& met,float& E,float& T,uint32_t* evicted_new=nullptr,uint32_t* evicted_kept=nullptr) noexcept;   // the evictions counted (the test)

class EffectCards {
public:
    struct Stats {uint64_t frames{},drawn{},pipelines{},pipeline_failures{},refused_signature{},refused_textures{},refused_target{},refused_lines{},
        refused_gs{},refused_matrix{},refused_mask{},refused_view{},refused_ring{},view_projection_differs{},layer{},builds{},given{};float worst_eye{};std::string last_failure;
        // The card buffer's header read back from a completed frame (its slot's previous use): the triangles carded on the last one read
        // and the most on one, the triangles dropped (behind or across the eye's plane, the capacity or every class full) summed, each class's most tiles on one frame.
        uint64_t read{},triangles{},triangles_most{},dropped{};std::array<uint32_t,4> class_most{},class_asked{};
        // T5b: the classic draws the screen did not draw (skipped by the stage: not carded either); E07's particle draws streamed and
        // drawn as cards, the refused by cause, the stream pipelines; read back, the vertices streamed on the last frame read and the
        // most on one, the regions found full (a draw's particles cut) summed; the columns in use (EffectCardLayout, the last frame's).
        uint64_t refused_unseen{},particle_streamed{},particle_drawn{},particle_refused_signature{},particle_refused_textures{},particle_refused_target{},
            particle_refused_mask{},particle_refused_bound{},particle_refused_cap{},particle_refused_room{},particle_refused_view{},particle_refused_matrix{},
            stream_pipelines{},streamed_vertices{},streamed_most{},regions_full{},layouts{};EffectCardLayout layout{kEffectCardDefaultLayout};bool streams_off{};
        // T5b's step review (L3) and the fixes' reviews: the particles' own pipelines (pass_<Lxx> + card_<Lxx> + the draw's PS); the
        // draws refused before streaming that the counters above do not name (the cards' root missing, a pipeline refused, a constant
        // block); the regions streamed but not drawn (a card section that cannot draw, its descriptors, a constant block); the regions
        // found full whose ring room, not their estimate, was the limit (no reset); their own last failure.
        uint64_t particle_pipelines{},particle_refused_other{},particle_undrawn{},regions_ring_cut{};std::string stream_failure;
        // The last particle draw's bound inputs: its vertex programme's effect views counted (raw views not), the bound, its geometry
        // programme's maxout, its vertex resources' kinds (bound_seen: a byte a resource, texture kind low, object kind high, 15 not found).
        uint32_t bound_views{},maxout_last{},bound_seen{};uint64_t bound_last{};};
    // Made at the first frame that asks (the atlas, the card buffer and its template, the far depth, the structures' buffers, the
    // bindless slots); false and closed on a device failure (the cards then stay off for the session: `Failed`).
    bool Prepare(ID3D12Device5* device,BindlessHeap& heap,uint64_t completed);
    bool Ready() const noexcept {return ready_;}
    bool Failed() const noexcept {return failed_;}
    // Before the effect block: the card buffer from its template (counters zero, positions NaN: inactive triangles), the atlas made
    // writable (not cleared: every texel a ray reads is written this frame), both written by the card draws. `serial` the frame's,
    // `eye` its camera's position (a draw whose view has another eye is not carded: the design review's M5).
    // `slot` the frame slot (its previous frame's work complete: its header's readback read here).
    void Begin(ID3D12GraphicsCommandList* list,uint64_t serial,const std::array<float,3>& eye,uint32_t slot);
    // The stage's second loop over the frame's draws, after its own (EffectStage::Record's card loop; the design review's M4): whether a draw
    // is carded, its pipeline, and the geometry programme's b13 from its constant blocks in the frame's arena (its last vertex stage's
    // view and projection: DS b0 when it has one, else VS b0; its PS b0's fog mode), its blend entry, `layer` (a 0x31 draw into the
    // half-size layer) and `extent` (the size of the target it was drawn into, pixels); false when unreadable or another view's.
    bool Eligible(const NativeEffectDraw& draw);
    ID3D12PipelineState* Pipeline(ID3D12Device* device,const NativeEffectDraw& draw,ID3D12RootSignature* root);
    bool Constants(const NativeEffectDraw& draw,const NativeEffectFrame& frame,bool layer,const std::array<float,2>& extent,std::array<uint32_t,kEffectCardRootConstants>& out);
    D3D12_CPU_DESCRIPTOR_HANDLE AtlasTarget() const noexcept {return atlas_rtv_;}
    D3D12_CPU_DESCRIPTOR_HANDLE FarDepth() const noexcept {return far_view_;}   // a 1x1 R32_FLOAT texture at 1.0 (the depth's clear): the card's t3
    D3D12_GPU_VIRTUAL_ADDRESS BufferAddress() const noexcept {return buffer_?buffer_->GetGPUVirtualAddress():0;}
    void NoteDrawn(bool layer) noexcept {++stats_.drawn;if(layer)++stats_.layer;}
    void NoteRing() noexcept {++stats_.refused_ring;}
    void NoteUnseen() noexcept {++stats_.refused_unseen;}
    // T5b, E07's GPU particles (DESIGN §6.1 « T5b »). A particle draw (DrawIndirect) is carded when its geometry programme's output is a
    // VFX census signature (L24, L26, L27), it draws into the pass's own target, its pixel programme reads no scene copy, half-size
    // target or effect record and its blend entry writes; false otherwise (counted).
    bool ParticleEligible(const NativeEffectDraw& draw);
    // Its stream-output pipeline (its own vertex and geometry programmes, the signature's declaration, no rasterized stream) and its
    // card pipeline (pass_<Lxx>, card_<Lxx>, its pixel programme), under the effect stage's particle card root.
    ID3D12PipelineState* StreamPipeline(ID3D12Device* device,const NativeEffectDraw& draw,ID3D12RootSignature* root);
    ID3D12PipelineState* ParticlePipeline(ID3D12Device* device,const NativeEffectDraw& draw,ID3D12RootSignature* root);
    // b13 from the draw's GS b9 (gcbSceneParam: the camera at 80, m_gViewProjMatrix at 208) and its PS b0's fog mode; false when
    // unreadable, singular, orthographic or another eye's (counted).
    bool ParticleConstants(const NativeEffectDraw& draw,const NativeEffectFrame& frame,bool layer,const std::array<float,2>& extent,std::array<uint32_t,kEffectCardRootConstants>& out);
    // A region of the ring for a draw of `bound` points at most (its geometry programme's dcl_maxout and signature giving the bytes),
    // the ring and the region's cell put in STREAM_OUT; false when the frame's draws, the ring or the bound refuse (counted).
    bool StreamRegion(ID3D12GraphicsCommandList* list,const NativeEffectDraw& draw,uint64_t bound,D3D12_STREAM_OUTPUT_BUFFER_VIEW& view);
    // After the effect block's statements: each region's draw arguments made from its cell (`upload` 1024 bytes of upload memory,
    // 256-aligned, written here), the ring readable as vertices and the arguments as indirect arguments. False when nothing streamed.
    bool StreamArgs(ID3D12GraphicsCommandList* list,uint8_t* upload_cpu,D3D12_GPU_VIRTUAL_ADDRESS upload_gpu);
    uint32_t Streams() const noexcept {return static_cast<uint32_t>(streams_.size());}
    D3D12_VERTEX_BUFFER_VIEW StreamVertices(uint32_t index) const noexcept;
    ID3D12Resource* StreamArguments() const noexcept {return args_.Get();}
    void NoteParticleDrawn() noexcept {++stats_.particle_drawn;}
    void NoteParticleRefused() noexcept {++stats_.particle_refused_other;}   // T5b's step review (L3)
    void NoteParticlesUndrawn(uint64_t n=1) noexcept {stats_.particle_undrawn+=n;}
    void NoteParticleBound(uint32_t views,uint64_t bound) noexcept {stats_.bound_views=views;stats_.bound_last=bound;}   // the last draw's bound inputs
    void NoteParticleKinds(uint32_t kinds) noexcept {stats_.bound_seen=kinds;}   // its vertex resources' kinds (effect_stage.cpp)
    // The particle cards' root refused (the fix review's M2): `off` and `why` in the journal; the stage then refuses every particle
    // draw (refused_other) until a Close; Close clears them.
    void NoteStreamFailure(const char* why) {stats_.stream_failure=why?why:"unknown";stats_.streams_off=true;}
    bool StreamsReady() const noexcept {return ready_ && !failed_ && args_pipeline_;}
    // The cards' root not made (EffectStage): the cards off for the session (`Failed`: no Begin, End, Open or slots given; the step
    // reviews' M2, L1, M1), their resources kept until the device closes (a frame in flight may still reference them).
    void NoteFailure(const char* why) noexcept {failed_=true;++stats_.pipeline_failures;try{stats_.last_failure=why;}catch(...){}}
    // After the effect block: the atlas and buffer readable, the bottom level built over the buffer's positions (a full build each
    // frame: an inactive triangle never turns active by an update), the top level over it (`instance` 64 bytes of upload memory,
    // 16-aligned, written here). `serial` the frame's. One set: no programme that reads the cards runs between Begin and End (the
    // rays that read them are the lighting's, before the effect block, and T5b's path_glass, in the forward block before Begin
    // (scene_pass_frame.cpp: EncodeRtPathGlass before BeginEffectCards; it must stay before); path_water and path_crystal read none:
    // the design review's M6, the fix review's L3).
    void End(ID3D12GraphicsCommandList4* list,uint8_t* instance_cpu,D3D12_GPU_VIRTUAL_ADDRESS instance_gpu,uint64_t serial);
    static constexpr uint32_t kSlots=3;   // the backend's frame slots (backend.h's max_frame_slots)
    // The rays' slots (x the top level, y the atlas, z the card buffer's raw view, w 1) when the cards were built on frame `serial` - 1 and
    // Open made them readable on frame `serial`; zero otherwise (the rays then read no card).
    std::array<uint32_t,4> Slots(uint64_t serial) const noexcept;
    // The main view's frame `serial`, in its list before the lighting (the one the movie and menu views may have opened): the card buffer
    // readable for this frame's rays (effect_cards.cpp).
    void Open(ID3D12GraphicsCommandList* list,uint64_t serial);
    void SetWitness(bool witness) noexcept {witness_=witness;}   // rt-effects-witness.flag: Slots' w 2, the rays drawing the cards' light alone
    const Stats& Statistics() const noexcept {return stats_;}
    // The device's objects released, the bindless slots given back to `heap` (when open) at `ticket`; Prepare may run again.
    void Close(BindlessHeap* heap=nullptr,uint64_t ticket=0) noexcept;
    void QuarantineToProcessExit() noexcept;   // unproved completion: kept to process exit
private:
    bool ready_{},failed_{},far_copied_{},witness_{};uint64_t built_serial_{UINT64_MAX},begun_serial_{UINT64_MAX},open_serial_{UINT64_MAX},readable_serial_{UINT64_MAX};
    mutable uint64_t given_serial_{UINT64_MAX},given_frames_{};std::array<float,3> eye_{};
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,kSlots> readbacks_;std::array<bool,kSlots> readback_written_{};uint32_t slot_{};
    Microsoft::WRL::ComPtr<ID3D12Resource> atlas_,buffer_,template_,far_,bottom_,bottom_scratch_,top_,top_scratch_;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvs_,cpu_views_;
    D3D12_CPU_DESCRIPTOR_HANDLE atlas_rtv_{},far_view_{};
    D3D12_RESOURCE_STATES atlas_state_{},buffer_state_{};
    uint32_t top_slot_{UINT32_MAX},atlas_slot_{UINT32_MAX},records_slot_{UINT32_MAX};   // records_slot_: the whole card buffer's raw view
    struct Key {uint64_t vs{},hs{},ds{},ps{},layout{};uint32_t topology_type{},signature{};bool operator==(const Key&) const=default;};
    struct KeyHash {size_t operator()(const Key& k) const noexcept;};
    std::unordered_map<Key,Microsoft::WRL::ComPtr<ID3D12PipelineState>,KeyHash> pipelines_;std::unordered_map<Key,std::string,KeyHash> failed_pipelines_;
    std::unordered_map<uint64_t,int> signatures_;    // a last vertex stage's key: its census signature (-1 none)
    std::unordered_map<uint64_t,bool> hulls_;        // a hull programme's key: not triangles
    int SignatureOf(const NativeEffectDraw& draw);
    // T5b: the columns this frame's constants give (layout_), each frame slot's (read with its header), the classes' smoothed demand.
    EffectCardLayout layout_{kEffectCardDefaultLayout};std::array<EffectCardLayout,kSlots> slot_layouts_{};std::array<float,4> demand_{};
    // T5b: the stream ring, its cells, the draws' arguments, the arguments' compute programme and root; this frame's regions; each
    // frame slot's regions (stride, bytes) for the cells read back with its header.
    Microsoft::WRL::ComPtr<ID3D12Resource> ring_,cells_,args_;Microsoft::WRL::ComPtr<ID3D12RootSignature> args_root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> args_pipeline_;
    D3D12_RESOURCE_STATES ring_state_{},cells_state_{},args_state_{};bool cells_zeroed_{};
    struct Region {uint64_t offset{},bytes{};uint32_t stride{};uint64_t key{},worst{},asked{};};
    // T5b's step review (M3): each particle draw's region sized from what its key (vertex and geometry programmes, the bound) streamed
    // on the frames read back (the most, decaying), with room to grow; the worst case (bound x (maxout - 2)) until it has one, and again
    // after a region found full while its own estimate (below the worst case) was the limit; a region the ring's room cut keeps its
    // key's history. Each signature's stride (L4).
    std::unordered_map<uint64_t,EffectCardSeen> stream_seen_;std::unordered_map<int,uint32_t> stream_strides_;
    std::vector<Region> streams_;uint64_t ring_used_{};std::array<std::vector<Region>,kSlots> slot_streams_{};
    struct StreamKey {uint64_t vs{},gs{},ps{};uint32_t signature{};bool stream{};bool operator==(const StreamKey&) const=default;};
    struct StreamKeyHash {size_t operator()(const StreamKey& k) const noexcept;};
    std::unordered_map<StreamKey,Microsoft::WRL::ComPtr<ID3D12PipelineState>,StreamKeyHash> stream_pipelines_;std::unordered_map<StreamKey,bool,StreamKeyHash> stream_failed_;
    std::unordered_map<uint64_t,int> gs_signatures_;   // a VFX geometry programme's key: its census signature (-1 none or not a VFX one)
    std::unordered_map<uint64_t,uint32_t> maxouts_;     // a geometry programme's key: its dcl_maxout
    int GsSignatureOf(const NativeEffectDraw& draw);
    Stats stats_;
};
}
