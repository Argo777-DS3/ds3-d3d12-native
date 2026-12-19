#pragma once
#include "backend.h"
#include "scene_view.h"
#include "frame_plan.h"
#include "frame_graph_shadow.h"
#include "primitive_pass.h"
#include "model_frame.h"
#include "display_stage.h"
#include "output_stage.h"
#include "overlay_pass.h"
#include "mask_stage.h"
#include "rt_quality.h"
#include "work_pool.h"
#include "frame_pacer.h"
#include "streamline_host.h"
#include "rt_denoise.h"
#include "gpu_zones.h"
#include "cover_light.h"   // I-0144 5j
#include "place_rules.h"   // I-0144 12.1, D-0350
#include "effect_cards.h"   // I-0149 T5
#include "rt_cutscene_sky.h"   // I-0144 RESULT-36 to -38: the cutscene sun and sky tools' pure rules (tested)
#include <chrono>
#include <cmath>
#include <map>
#include <mutex>
#include <optional>
#include <memory>
#include <unordered_map>
#include <atomic>

namespace ds3native {
namespace frame {struct PrimitiveWorkPacket;}
struct SceneTexture {
    uint32_t shader_slot{},width{},height{};
    DXGI_FORMAT format{};
    std::vector<std::vector<uint8_t>> mips;
};
enum class SceneShaderStage : uint8_t { Vertex,Pixel };
struct SceneVertexElement {
    std::string semantic;
    uint32_t semantic_index{},byte_offset{};
    DXGI_FORMAT format{};
};
struct SceneConstantBinding {
    SceneShaderStage stage{};
    uint32_t shader_register{};
    std::vector<uint8_t> bytes;
};

// I-0068 BINK-NATIVE-READY §2-§4: one decoded Bink frame, copied out of Bink's ready plane set on the game thread
// (the async decode threads reuse the buffers), drawn by the game's own conversion programmes into the movie output.
struct NativeMovieFrame {
    uint32_t width{},height{};                    // the video (HBINK +0/+4): viewport and output size
    uint32_t luma_width{},luma_height{},chroma_width{},chroma_height{};   // Bink buffer sizes (+0x6C..+0x78)
    std::vector<uint8_t> luma,chroma_r,chroma_b;  // packed rows (width bytes each), R8_UNORM
    std::array<float,36> constants{};             // the 9 x float4 block of 141ADFF10 (§3)
    std::vector<uint8_t> vertex_shader,pixel_shader;   // the game's DXBC (1446CAAB0, 1446CAD50)
    std::array<float,8> quad{};                   // the unit quad (143A9CE38), triangle strip, stride 8
};
// R13 cR2 (R13/R14 sheet 4.1, X1, X2, X10): one frame as an immutable job, built on the engine thread and recorded by
// ExecuteFrame (inline on the owner thread until cR3 moves it to the render worker). Every pointer keeps what the frame
// reads alive until the job is gone; the renderer's slot keeps the GPU-referenced parts until the frame's ticket.
// I-0113 tranche 27: a menu view's GX tone map (world/menu_tonemap, YEBIS-CHAIN-CHECKLIST P23): with `tabled` (mode 0 or 7 with
// UseTable) the composition draws TabledToneMapPS (x = colour * scale, y = x / (x + 0.2), the mode's 1024-entry 8-bit table at y,
// times scaler); otherwise the sRGB encode as before (the other modes are not ported).
struct NativeOffscreenTone {bool tabled{};uint32_t mode{};float scale{1.0f},contrast{0.5f},gamma{2.2f};std::array<float,3> scaler{1.0f,1.0f,1.0f};};
struct NativeOffscreenViewJob {
    std::shared_ptr<const NativeModelFrameInput> frame;
    Microsoft::WRL::ComPtr<ID3D12Resource> target;std::shared_ptr<const void> target_owner;   // the view's texture record
    std::array<float,4> background{};
    std::wstring pixel_file;
    NativeOffscreenTone tone;   // I-0113 tranche 27
};
class PrimitivePass;
// A failure of the job's movie or of one of its menu views, distinct from a failure of the frame itself (the owner refuses
// each with its own reason, as when they were separate calls).
struct NativeFrameStageError : std::runtime_error {
    enum class Stage : uint8_t {Movie,View} stage;
    NativeFrameStageError(Stage s,const char* message):std::runtime_error(message),stage(s){}
};
struct NativeFrameJob {
    uint64_t serial{};
    std::shared_ptr<const NativeModelFrameInput> models;     // the world frame, complete before it enters the job (null for title, menu, loading, movie frames)
    std::optional<NativeMovieFrame> movie;                   // the latest Bink frame, into `movie_target`
    Microsoft::WRL::ComPtr<ID3D12Resource> movie_target;std::shared_ptr<const void> movie_target_owner;
    std::wstring movie_pixel_file;
    std::vector<NativeOffscreenViewJob> views;               // menu views, recorded in this order before the frame
    // X1: the UI build this frame draws (admitted on the engine thread, immutable afterwards), its generation and
    // whether the frame initializes the UI stencil; null when the frame has no UI.
    std::shared_ptr<const PrimitivePass> ui;uint64_t ui_generation{};bool initialize_ui_stencil{};
    // I-0078 (ER: the render thread records what the frame draws): with the render worker, the UI packet itself, built by the
    // worker at the start of the job (AdmitPrimitiveWork on the render thread) instead of `ui` on the engine thread.
    std::shared_ptr<frame::PrimitiveWorkPacket> ui_packet;
    Microsoft::WRL::ComPtr<ID3D12Resource> scene_copy;       // X2: the scene-colour copy the forward pass writes (t45)
    // I-0107: the light grid the main view's GXLightOrganize writes and its forward rows read (t59..t62), as `scene_copy`.
    struct LightGridSet {Microsoft::WRL::ComPtr<ID3D12Resource> indices,lookup,work,points,spots,lines;uint32_t tiles16{};uint64_t serial{};} light_grid;
    std::wstring velocity_file;   // R13 cR3 (4.1): the 1186 motion-vector picture of this frame (witness), by value
    std::wstring pixel_file;      // W10 TM-2: the presented picture of this world frame (witness, world-pictures.flag), by value
    bool pixel_only{};            // I-0128 R8d (world-burst.flag): that picture alone (no HDR, G-buffer or GI mean beside it)
    std::wstring rt_view_file;    // I-0117 T4: the control view's pictures of this frame (rt-view.flag), the base of their two names
    // I-0141 tranche 31 (share bit 8192, test tooling): the census this frame runs (0: none; its pictures named by rt_view_file) and
    // the view's ShadowParam record Angle (toward the sun, w 1 when read).
    uint32_t rt_census_epoch{};std::array<float,4> rt_census_alt{};
    uint32_t rt_census_occluders{2};   // the census's occluders' mask (RtMaskSun; share bit 16384: View|Sun|Local)
    DisplayCurve display_curve;   // W3: the gamma curve of this frame (null keeps the current one), made on the engine thread
    // I-0111 tranche 2 (display-clock.flag): the engine's frame-start wait engaged for this frame: the Present interval (1, or 2 on
    // a 120 Hz screen); 0 when not. Decided on the engine thread before the job is posted (step review M1), read by the worker.
    uint32_t display_interval{};
};
// Owns native G-buffer execution, material-color composition and presentation.
// No old surface, command list, device or output publication enters this API.
// I-0127 (effect-measure.flag): the effect stage's frames over a window: sums and maxima of EffectFrameMeasure, per-frame
// histograms in 10-microsecond buckets (the last one open), the GPU block's time (its own frames: a slot's timestamps arrive
// at its release).
// I-0113 tranche 29 (effect-scan.flag, gap 16): a frame's float picture scanned on the CPU at the slot's release, by channel R, G, B,
// A: NaN, +-inf and negative (not -0) half floats, the box of the pixels holding one (non-finite, then negative: x0, y0, x1, y1
// exclusive; empty when none). `stage` 0: the scene copy the passes after 0x29 sample, as remade before `pass` (0x2D or 0x31);
// 1: the lit HDR after the effect passes and the 0x31 layer's composite; 2: the scene copy then, holding what tranche 23's
// per-quad copies (CopyRect) wrote into it during the passes, so what a later quad sampled inside its rectangle (step review M2);
// 3: the lit HDR before the effect block (before the 0x29 rows and effects).
// The scan reads the whole picture back every effect frame that samples the copy: a scan run's timings are not representative
// (step review M1).
struct EffectScanRow {
    uint64_t serial{};uint32_t stage{},pass{},width{},height{};std::array<uint32_t,4> nan{},inf{},neg{};std::array<uint32_t,4> bad_box{},neg_box{};
};
// I-0113 tranche 30 (effect-scan-draws.flag, gap 16): which statement of the effect block writes the negatives. On the GPU, after
// each drawing statement of pass 0x29 (kind 1: an effect draw or a GPU-particle draw, `draw` its identity), after the 0x29 rows drawn
// before a statement (kind 2, `key` the statement's) and before and after the block (kinds 0 and 3), the lit HDR's pixels with a
// negative channel are counted (by channel, the pixels, each channel's most negative value, their box, the NaN pixels). A row is
// kept for a point whose negative pixels, or one channel's, grew by more than kEffectDrawScanGrowth since the point before it, or
// whose most negative value of a channel deepened by a quarter and at least 0.05 (the step review's L1: a statement deepening negatives
// already there), and for a baseline that already holds some. The VS and PS bytes ride with the row (dumped beside the journal by
// key and content). A frame's points stop at kEffectDrawScanPoints - 1 (the last kept for a closing kind, 3 or 5), the points refused
// counted. Tranche 31: the scan goes on through pass 0x2D, a point after each of its drawing statements (kind 4) and one after it
// (kind 5), kind 3 then marking the 0x29 pass's end where 0x2D opens.
// With effect-measure.flag the scan's dispatches fall inside the block's two timestamps and its rebinds count as row runs.
struct EffectDrawScanPoint {
    uint32_t kind{};int32_t pass{};uint32_t key{},op{},blend{},depth{},raster{},targets{};std::array<uint8_t,5> textures{};uint64_t vs{},ps{};
    std::shared_ptr<const std::vector<uint8_t>> vs_bytes,ps_bytes;};
struct EffectDrawScanRow {
    uint64_t serial{};uint32_t point{},points{};EffectDrawScanPoint at;uint32_t pixels{},before{},nan{};std::array<uint32_t,4> neg{},box{};std::array<float,3> peak{},peak_before{};};
struct EffectScanWindow {uint64_t frames{},flagged{},skipped{};std::vector<EffectScanRow> rows;   // pictures scanned, flagged, not scanned (no buffer)
    // tranche 30: frames, points read, rows kept or dropped, frames not scanned, points refused at the cap
    uint64_t draw_frames{},draw_points{},draw_flagged{},draw_skipped{},draw_capped{};std::vector<EffectDrawScanRow> draw_rows;};
struct EffectMeasureWindow {
    uint64_t frames{},draws{},draws_max{},statements{},pipeline_changes{},arena_bytes{},arena_max{},cpu_ticks{},cpu_ticks_max{},callback_ticks{};
    uint64_t gpu_frames{},gpu_ticks{},gpu_ticks_max{};uint64_t cpu_frequency{},gpu_frequency{};
    std::array<uint64_t,EffectCallKinds> calls{},repeats{};std::array<uint32_t,128> cpu_histogram{},gpu_histogram{};
};
inline constexpr uint32_t kShareRendererNoGi=1,kShareRendererNoSpecular=2;   // SceneRenderer::share_variant_off (I-0141 tranche 27)
// I-0144 tranche 1 (with the term on, D-0308's default): the occlusion term not consumed this frame, the spec variant this frame, the fine term or the
// traced one out of the term (share_variant_off's comment).
inline constexpr uint32_t kShareRendererAoOff=4,kShareRendererAoSpec=8,kShareRendererAoNoFine=16,kShareRendererAoNoTraced=32;
// I-0144 tranche 1 round 2: the local lights' cast off this frame (with the local lights' rule (D-0318's default, or rt-local-cast.flag)), rt-spec-horizon.flag's (with its flag).
inline constexpr uint32_t kShareRendererLocalCastOff=64,kShareRendererSpecHorizonOff=128;
// I-0144 tranche 2 step 1 (the ambient's witness, a bounded run's test tool: share bit 16777216 or rt-baked-ambient.flag): on the
// main view's traced frame, pass 0 reads the G-buffer's own GB4 (the original's baked diffuse ambient: the lightmaps' and the
// instances' SH, which the original's G-buffer programmes still write) in the neutral black's place, and the traced diffuse
// ambient is not composed: the same frame with the authored ambient where the default has the traced one. The occlusion term
// falls on that ambient only where pass 0's composite carries it (the spec variant: D-0308's default; not under rt-ao.flag
// without rt-ao-spec.flag, nor with the term not consumed), as the original's SSAO fell on GB4. Never a default (D-0262).
inline constexpr uint32_t kShareRendererBakedAmbient=256;
// I-0144 tranche 6 (share bit 1, live): the sets' fills (lights 1 to 3) out of this main-view frame's pixels: the cover's dose 0 (the raster's lighting and
// the forward rows), rt-fill-witness's kept fills zeroed (the rays' hits keep none otherwise), rt-fill-traced's pass not drawn; GB4's baked ambient untouched.
// Latched at the collect (NativeSelectedScene::fill_off, NativeLightingInput::fill_off).
inline constexpr uint32_t kShareRendererNoFill=512;
// I-0144 tranche 6's rest (share bit 33554432, live, with the traced fog on): DS3's composite fog on this main-view frame in fog_apply's place (EncodeNativeLighting).
inline constexpr uint32_t kShareRendererFogComposite=1024;
class SceneRenderer {
public:
    SceneRenderer()=default;
    SceneRenderer(const SceneRenderer&)=delete;
    SceneRenderer& operator=(const SceneRenderer&)=delete;
    ~SceneRenderer();
    // Native startup owns the window/device before CPU scene assets arrive.
    // Loading requests are distinct from current engine content requests.
    // D3D12 phase D cD6: the number of frame slots (1 = each frame waited for, as before the ring; 2 or 3 = frames in
    // flight), fixed before Start (the bootstrap: two, one under one-frame-slot.flag).
    void SetFrameSlots(uint32_t slots){if(open_ || !slots || slots>max_frame_slots)throw std::invalid_argument("frame slots");frame_slots_=slots;}
    uint32_t FrameSlots() const noexcept {return frames_.Slots();}
    // Phase E E2 (graph-shadow.flag): the main view's frames are recorded with the frame graph's shadow (frame_graph_shadow.h);
    // the mismatch rows of the shadowed frames are taken by the owner's log (at most 64 kept), with the frame and use counts.
    void SetGraphShadow(bool enabled) noexcept {graph_shadow_enabled_=enabled;}
    // Phase E E3 (the default since D-0171): the shadow plus its executor (frame_graph_shadow.h, Execute): a frame whose structure
    // the shadow already found equal takes the graph's barriers.
    void SetFrameGraph(bool enabled) noexcept {graph_shadow_.SetExecutor(enabled);if(enabled)graph_shadow_enabled_=true;}
    uint64_t GraphExecutedFrames() const noexcept {return graph_executed_frames_.load();}
    uint64_t GraphBarriers() const noexcept {return graph_barriers_.load();}           // E3: transitions and ResourceBarrier calls the graph recorded
    uint64_t GraphBarrierCalls() const noexcept {return graph_barrier_calls_.load();}
    std::vector<std::string> TakeGraphShadowRows();
    uint64_t GraphShadowFrames() const noexcept {return graph_shadow_frames_.load();}
    uint64_t GraphShadowMismatchFrames() const noexcept {return graph_shadow_mismatch_frames_.load();}
    uint64_t GraphShadowUses() const noexcept {return graph_shadow_uses_.load();}   // tracked uses compared since start
    // D3D12 phase D cD8 (R14a-b): back buffers (2 = the former chain, up to 4) and the frame-latency waitable object (its
    // maximum latency is the slot count), fixed before Start (the bootstrap: three and waitable, two under no-waitable-present.flag). WaitFrameSlot waits on it.
    void SetPresentation(uint32_t buffers,bool waitable){if(open_ || buffers<2 || buffers>4)throw std::invalid_argument("presentation");
        present_buffers_=buffers;present_waitable_=waitable;}
    // I-0088 P0 (original-unlock.flag, measurement only): ask for a chain that may tear; PresentTearing says what Start got.
    // I-0132 R12f: the bootstrap asks for it whenever the presentation is paced (the V-sync switched live, SetPresentSyncLive); an
    // interval-0 Present then tears only without V-sync, unless SetPresentTearSynced (original-unlock.flag: it tears with it too).
    void SetPresentTearing(bool requested){if(open_)throw std::logic_error("present tearing after start");present_tearing_=requested;}
    void SetPresentTearSynced(bool tear){if(open_)throw std::logic_error("present tearing after start");present_tear_synced_=tear;}
    // I-0138 tranche 5 (HDR10, step 1; hdr-output.flag and hdr-output-force.flag until the settings rows): before Start, what the
    // output asks for. Start and every resize of the presentation probe the window's screen (ProbeHdrDisplay) and ask the
    // presenter for an HDR10 chain when the mode is Force, or Auto on a screen whose Windows HDR is on; only with the display
    // stage's source (the frame's 8-bit picture is its intermediate). On an HDR10 chain the frame's last pass is OutputStage's
    // in place of the game's brightness pass. HdrOutput says what the chain got (after Start, on its thread).
    void SetHdrOutput(const hdr::Request& request){if(open_)throw std::logic_error("HDR output after start");hdr_request_=request;}
    struct HdrOutputState {hdr::Request request;hdr::Display display;bool hdr10{},format10{};float peak{};std::string failure;};
    bool Hdr10Chain() const noexcept {return presenter_.hdr10;}   // the chain's kind now (the engine thread's read each frame, as HdrOutput's)
    HdrOutputState HdrOutput() const {return {hdr_request_,hdr_display_,presenter_.hdr10,presenter_.Hdr10Format(),hdr_peak_,hdr_refusal_.empty()?presenter_.hdr_failure:hdr_refusal_};}
    uint64_t OutputPasses() const noexcept {return output_.ScenePasses();}
    // Step 3 (the settings' rows): the request changed while the game runs, and the screen followed. HdrOutputStale (the engine
    // thread, each frame, no DXGI call but IsCurrent): the window is on another monitor than at the last probe, or DXGI's
    // factory of that probe is no longer current (Windows' HDR switched, a screen plugged). SetHdrOutputLive (between frames, the
    // worker quiesced, as a resize): the new request and a new probe; the chain is resized, to change its format, only when what
    // it is asked changes (a new paper white or peak is only a number). True when it was resized.
    bool HdrOutputStale() const noexcept;
    bool SetHdrOutputLive(const hdr::Request& request);
    // The chain's format is the one it is asked (false after a resize the system refused: the chain kept its buffers).
    bool HdrOutputSettled() const noexcept {return presenter_.Hdr10Format()==(presenter_.hdr_wanted && !presenter_.hdr_refused);}
    // Every frame of an HDR10 chain ends in the output stage's float picture: a world frame with our tone map draws its scene
    // there (the tone map's HDR entry, the glow), any other frame's 8-bit picture is copied there (OutputStage::RecordCopy), a
    // startup frame starts there from black; the game's UI and our overlay then draw on it in place, and the output pass
    // (RecordScene) writes the back buffer. The tone map's HDR draws, the frames whose 8-bit picture was copied, the frames
    // whose UI build was made for the other chain format and was not drawn (none expected: a build is made with its frame),
    // and why the tone map's HDR entry was given up for the session (its frames then go through the 8-bit picture and the copy).
    uint64_t ToneHdrFrames() const noexcept {return post_tone_.HdrFrames();}
    uint64_t HdrCopyPasses() const noexcept {return output_.CopyPasses();}
    uint64_t UiFormatSkips() const noexcept {return ui_format_skips_.load(std::memory_order_relaxed);}
    bool HdrSceneFailed() const noexcept {return hdr_scene_failed_.load();}
    const std::string& HdrSceneFailure() const noexcept {return hdr_scene_failure_;}   // read once HdrSceneFailed
    // I-0138 tranche 6: a candidate look's pipeline could not be made (the frames keep the record's own curve).
    bool ToneLookFailed() const noexcept {return tone_look_failed_.load();}
    const std::string& ToneLookFailure() const noexcept {return tone_look_failure_;}   // read once ToneLookFailed
    bool PresentTearing() const noexcept {return presenter_.tearing;}
    // I-0098 (frame-dump.flag): the display count also keeps each sample's frames and refreshes (DisplayRefreshes::KeepHolds).
    void SetDisplayHolds(bool keep){if(open_)throw std::logic_error("display holds after start");display_refreshes_.KeepHolds(keep);}
    // I-0111 (R1; at every start unless no-dlss.flag): before Start, the folder of Streamline's DLLs (the module's) and where its warnings go; Start then
    // initialises it, hands it the device and makes the chain through its factory. UpscalerState says what Start got.
    // I-0131 R10b: `frame_generation` (the settings' frame_generation) also loads DLSS-G; once it is loaded the chain is made without the frame-latency
    // object (Streamline's pacer owns it, ProgrammingGuideDLSS_G §12.1): FrameGenerationLoaded(), and FrameGeneration() once the player wants it too.
    // `frame_generation`: the multiplier asked (0 off, 2 to 4: frames presented a rendered frame, capped by the adapter's maximum).
    // I-0132 R12f: `offer` (the settings live) also loads DLSS-G at Streamline's start when it is not asked, then unloads it before the
    // chain is made, so SetFrameGenerationLive can turn it on later (ProgrammingGuideDLSS_G §18).
    void SetUpscaler(std::wstring folder,void (*sink)(const char*),uint32_t frame_generation=0,bool offer=false){if(open_)throw std::logic_error("upscaler after start");
        upscaler_folder_=std::move(folder);upscaler_sink_=sink;frame_generation_requested_=frame_generation;frame_generation_offer_=offer;}
    // After Start: DLSS-G loaded and the player's frame generation on (I-0132 R12f: the plugin's state and the player's apart, FG's step review M1).
    bool FrameGeneration() const noexcept {return frame_generation_.load(std::memory_order_relaxed) && fg_wanted_.load(std::memory_order_relaxed);}
    bool FrameGenerationLoaded() const noexcept {return frame_generation_.load(std::memory_order_relaxed);}   // DLSS-G loaded (Reflex then required, §8)
    // I-0148 (CONTRACT step 3, the seventh step review's M1): whether the last Present asked DLSS-G's mode on and the call was not
    // refused (a world frame, no menu hold, not latched off, Reflex on, the size minimum met, no stand-in chain), written on the
    // presenting thread. Our request, not DLSS-G's confirmation: a single non-OK status read leaves it on until the latch (the
    // eighth step review's L1).
    bool FrameGenerationPresenting() const noexcept {return fg_presenting_.load(std::memory_order_relaxed);}
    // I-0132 R12g (R12f's final review L7, ProgrammingGuideDLSS_G §6.4: DLSS-G off in full-screen menus): set by the engine thread while one of
    // the game's in-game menus is open (FollowNativeLiveSettings), DLSS-G's mode Off at each Present then (its resources kept, §6.4's flag), On
    // again at the first Present after it closes; the player's choice and the chain unchanged.
    std::atomic<bool> fg_menu_hold{};
    // I-0132 R12f (Thomas, 2026-11-11 06:22: « c'est pas possible de tout faire en temps réel ? »): frame generation switched while the
    // game runs, between frames (the engine thread, the worker quiesced: WithPresentationIdle), as NVIDIA's guide asks (§18): the queue
    // drained, DLSS-G off, the chain released (out of exclusive full screen first), DLSS-G loaded or unloaded, the chain made again at the
    // same size (with our frame-latency object only without DLSS-G, §12.1), then the exclusive full screen given back. `multiplier` 0 off,
    // 2 to 4 on; the same state only changes the multiplier. False when frame generation is not offered or Streamline refused the change
    // (the chain then made again as it was). A failure to make the chain throws (the caller's refusal ends the run, as a resize's).
    bool SetFrameGenerationLive(uint32_t multiplier,std::string& reason);
    bool FrameGenerationOffered() const noexcept;
    const std::string& UpscalerState() const noexcept {return upscaler_state_;}   // read after Start, on its thread
    void Start(HWND window,bool warp,bool debug,uint32_t width,uint32_t height);
    // I-0111 tranche 3 (UPSCALER-DLSS-READY §3.1): the world's render extent (the DLSS mode's render size), at most the presentation's,
    // and the mode DLSS evaluates with; the presentation's size (or 0) returns to it. Between frames (the engine thread, the worker
    // quiesced): a new extent waits for the frames in flight and remakes the world's targets, as Resize; a Resize to another
    // presentation extent returns to it (the same extent keeps it: a full-screen toggle).
    void SetRenderExtent(uint32_t width,uint32_t height,streamline::DlssMode mode);
    std::array<uint32_t,2> RenderExtent() const noexcept {return {render_width_?render_width_:presenter_.width,render_height_?render_height_:presenter_.height};}
    // Installed CPU asset ingress shares this native device/queue. The owner
    // must serialize uploads with every render/resize/close (including fence
    // waits); this accessor supplies no legacy graphics object or readiness.
    DeviceQueues& CpuIngressDevice() noexcept {return gpu_;}
    // Actual completed loading presentation, separate from scene readiness.
    bool ReadStartupView(uint32_t& width,uint32_t& height) const noexcept;
    FrameReceipt RenderStartup(uint64_t serial);
    // Draw a genuine admitted primitive transaction before any zone is ready.
    // Stencil initialization is explicit; this entry sets no game readiness.
    FrameReceipt RenderStartupPrimitives(uint64_t serial,uint64_t generation,bool initialize_stencil);
    // R13 cR2: records and submits one frame job (movie, menu views, then the world frame or the UI frame) in the frame's
    // single list; inline on the owner thread until cR3. The receipt is the frame's (X10: with a worker, the previous job's).
    // R13 cR5: `prepared` is the world frame the render worker prepared for this job (the default since cR6), used when the job
    // carries none.
    FrameReceipt ExecuteFrame(const NativeFrameJob& job,std::shared_ptr<const NativeModelFrameInput> prepared={});
    // R13 cR3 (T-R5 affinity, in every build: one load per call): the render worker's thread. Once set, the frame entries
    // (ExecuteFrame, WaitFrameSlot) refuse any other thread and the engine-thread entries (AdmitPrimitiveWork,
    // SceneColourCopy) refuse the worker. 0 (the default) = everything on the owner thread, as before cR3.
    void SetRenderThread(DWORD thread) noexcept {render_thread_.store(thread,std::memory_order_release);}
    // I-0074 point 3c: the G-buffer draws recorded in chunks on the recording pool (on by default; no-record-chunks.flag for A/B).
    void SetRecordChunks(bool enabled) noexcept {record_chunks_disabled_.store(!enabled,std::memory_order_relaxed);}
    struct RecordChunkCounters {uint64_t frames{},chunks{},blocks{};};   // chunked frames, chunks, constant payloads they copied
    RecordChunkCounters RecordChunks() const noexcept {return {record_chunked_frames_.load(),record_chunks_.load(),record_chunk_blocks_.load()};}
    // 1168 menu offscreen views (Status, portraits, character creation): the same G-buffer, lighting and
    // composition as the main view, on a target set of the view's own size, composed into `target` (an
    // R8G8B8A8_UNORM render target left shader-readable). cD3: recorded into the frame's single list, submitted by the frame.
    // pixel_file (development witness): the composed view image as raw RGBA rows (width*4 bytes each).
    // background: the view clear (gparam BG Color); only pixels with scene depth receive the lit composition.
    // tone (I-0113 tranche 27): the view's GX tone map applied by that composition (NativeOffscreenTone).
    void RenderNativeOffscreen(const NativeModelFrameInput& input,ID3D12Resource* target,const std::array<float,4>& background,const std::wstring& pixel_file={},const NativeOffscreenTone& tone={});
    // Bink movie frame (I-0068 BINK-NATIVE-READY): planes uploaded, converted by the game's YCbCr programmes into `target`
    // (R8G8B8A8_UNORM, shader-readable between frames, the movie output the UI samples). cD3: recorded into the frame's single list.
    // pixel_file (development witness): the converted frame as raw RGBA rows.
    void RenderNativeMovie(const NativeMovieFrame& frame,ID3D12Resource* target,const std::wstring& pixel_file={});
    static const std::array<DXGI_FORMAT,6>& ModelTargetFormats() noexcept;
    // The lit HDR image the forward pass draws into (GXLightComposite output).
    static constexpr DXGI_FORMAT ForwardTargetFormat() noexcept {return DXGI_FORMAT_R16G16B16A16_FLOAT;}
    static constexpr DXGI_FORMAT ModelDepthFormat() noexcept {return DXGI_FORMAT_D32_FLOAT_S8X24_UINT;}
    // 1186 velocity family: the target of the Velo rows (the engine's RGBA8 encoding kept on 16 bits per channel at render
    // resolution, explicit policy: Reference1186 shows a half-size R8G8B8A8_UNORM target) and the native motion vectors
    // (previous minus current position in pixels, render resolution, unjittered; upscaler preparation).
    static constexpr DXGI_FORMAT VelocityTargetFormat() noexcept {return DXGI_FORMAT_R16G16B16A16_UNORM;}
    static constexpr DXGI_FORMAT MotionVectorFormat() noexcept {return DXGI_FORMAT_R16G16_FLOAT;}
    // D3D12 phase D cD4 (sheet G1-G4, R6; R13 X3, X6, X10): what needs a frame's GPU results is produced when its slot is
    // released, after its ticket completed (at the end of the frame with one slot, a later frame with more), and handed out
    // through this channel. A completed frame carries its serial and ticket, the sampled back-buffer hash, the debug-layer
    // errors and first message read at its release (Diagnostics() runs there only), and the 1186 velocity statistics as one
    // JSON object (empty when the frame was not sampled).
    struct CompletedFrame {
        uint64_t serial{},ticket{},pixel_hash{};uint32_t changed_pixels{},debug_errors{};bool pixels_sampled{};
        std::string diagnostic,velocity;
    };
    std::vector<CompletedFrame> TakeCompleted();   // the frames completed since the last call, oldest first
    // 1186 witness request: the next sampled frame's motion vectors as an RGBA8 picture (width*4 bytes per row; R/G = 128 +
    // 4 x the motion in pixels, B = 255 on object velocity, A = 255), written when that frame completes.
    void RequestVelocityPicture(std::wstring path);
    // cD4 (sheet R5): the wait for the slot the next frame reuses, called before the caller takes its submission lock (no
    // wait with one slot: the slot was released at the end of the previous frame). Milliseconds waited since the last call.
    void WaitFrameSlot();
    double TakeSlotWaitMs() noexcept {return frames_.TakeWaitMs();}
    double TakeSlotReleaseMs() noexcept {return frames_.TakeReleaseMs();}   // cD6: releases (draws, chunks, completions) since the last call
    // I-0090: the retired slots' holders destroyed on the ring's release thread (inline-retire.flag keeps them on the recording thread).
    void SetDeferredRelease(bool deferred) noexcept {frames_.SetDeferredRelease(deferred);}
    double TakeReleaseThreadMs() noexcept {return frames_.TakeReleaseThreadMs();}
    double TakeWaitableWaitMs() noexcept {return waitable_wait_ms_.exchange(0);}   // cD8: frame-latency waits
    double TakePresentCallMs() noexcept {return present_call_ms_.exchange(0);}   // cD8 review: the Present calls alone (W2)
    // R14 cR4 (with cD9): the original's present pacer on the presenting thread, interval 1 (the game's 60 Hz cadence; the
    // engine settings object of the original's interval, RP-1, is not read yet): paced to 1/60 s, then the pacer's one rule
    // (I-0097 tranche 4, D-0212: the fitting refreshes, Present(1) on other rates, Present(0) on slower screens), or Present(0) without V-sync (SetPresentSync(false): the chain should allow tearing, SetPresentTearing).
    // Off (legacy-present.flag, runner -DisplayFlags legacy-present): Present(0) at once, as before. Fixed before Start.
    void SetPresentPacing(bool enabled){if(open_)throw std::logic_error("present pacing after start");present_pacing_=enabled;}
    // I-0114: with an unlocked rate DS3's limiter (or the display clock) is the cap: no 1/60 s pacing; Present(1) with V-Sync, Present(0) without.
    void SetPresentUnpaced(bool unpaced){if(open_)throw std::logic_error("present unpaced after start");present_unpaced_=unpaced;}
    void SetPresentSync(bool sync){if(open_)throw std::logic_error("present sync after start");pacer_.SetSync(sync);}
    // I-0132 R12f (the settings live): the V-sync and the unlocked rate's presentation changed while the game runs (the engine thread,
    // at a frame's start; the presenting thread takes them at its next Present).
    void SetPresentSyncLive(bool sync) noexcept {pacer_.SetSync(sync);}
    void SetPresentUnpacedLive(bool unpaced) noexcept {present_unpaced_.store(unpaced,std::memory_order_relaxed);}
    uint32_t RefreshHz() const noexcept {return refresh_hz_.load();}
    void SetJobDisplayInterval(uint32_t interval) noexcept {display_interval_job_=interval;}   // the render thread, at a job's start
    // I-0111 tranche 2 (PCL): the serial of the world frame the render thread runs (0 between jobs and for start-up frames), whose
    // submit-end and present markers PresentPaced sends.
    void SetJobSerial(uint64_t serial) noexcept {job_serial_=serial;}
    // I-0111 tranche 2 (the modern cadence, form B, display-clock.flag; CADENCE-REFLEX-READY §2): the frame-start wait on the engine
    // thread. DecideDisplayClock, before a frame's job is posted, engages it only while V-Sync is on, the chain is waitable, the
    // window visible, the screen fits 1/60 s steps (DisplayClock::Fits) and DS3's limiter runs at 1/60 s (`limiter_period`, seconds);
    // its result is the job's `display_interval`, with which the worker skips the frame-latency object (one waiter a frame) and
    // presents at that interval at once (no pacer). WaitDisplayReady, at the end of EndFrame, waits for the frame just decided,
    // `deadline` DS3's limiter's next one in performance-counter ticks. With the flag the chain's maximum latency is 1 when the screen
    // fits at Start (the object then released as the compositor takes the previous present: the display's event; step review H-A,
    // L-E; second review M2: 2 elsewhere, where the worker waits).
    void SetDisplayClock(bool requested){if(open_)throw std::logic_error("display clock after start");display_clock_requested_=requested;}
    bool DisplayClockRequested() const noexcept {return display_clock_requested_;}
    uint32_t DecideDisplayClock(float limiter_period);
    DisplayClock::Outcome WaitDisplayReady(int64_t deadline);
    struct DisplayClockCounts {uint64_t waits{},engaged{},released{},stored{},timeouts{},skipped{},probed{},owed_taken{};double waited_ms{},lead_ms{};};
    DisplayClockCounts TakeDisplayClockCounts() noexcept {auto taken=display_clock_counts_;display_clock_counts_={};return taken;}   // the engine thread's
    std::vector<float> TakePresentIntervals();   // milliseconds between consecutive presents since the previous call
    // I-0097: the display side (IDXGISwapChain::GetFrameStatistics, DisplayRefreshes) since the previous call.
    DisplayRefreshes::Counts TakeDisplayRefreshes();
    uint64_t WaitableTimeouts() const noexcept {return waitable_timeouts_;}
    // D3D12 review R15 (phase A): development witnesses in the in-game frame path (backbuffer readback and hash every 120th
    // frame, velocity readback every 30th). A measurement run clears it; explicit pixel or velocity files still read back.
    bool witness_diagnostics{true};
    // I-0113 (final review L6): GB0..GB4 read back beside each world picture only with gbuffer-pictures.flag (set at startup).
    bool gbuffer_pictures{};
    // C4 (I-0068 NPC-FAMILIES-STATIC §5.2, FFX-FAMILIES-PHASE2 §8): the scene-colour copy (pipeline+0x1108), the lit HDR copied
    // once per frame at the start of the forward pass, read as t45 by the forward programmes (RecursiveCrystal refraction).
    // Created on first request at the presentation size (pixel-shader resource between frames); the main view copies into it
    // from then on. Callers wrap the returned resource as a scene texture.
    Microsoft::WRL::ComPtr<ID3D12Resource> SceneColourCopy();
    // DECALS-WAVE1 D1: the copies the deferred decals sample, created on first request at the presentation size (pixel-shader
    // resources between frames; recreated after a size change, the earlier ones kept by their holders): GB0 (RGBA16F, t13
    // g_LightPrepassAttrTexture), GB1 (RGBA8, t14) and the depth (R32G8X24 typeless, t4 g_DepthTexture through its R32 plane).
    // The frame input names them; the main view copies into them after the G-buffer when it has decal draws.
    struct DecalSourceSet {Microsoft::WRL::ComPtr<ID3D12Resource> gb0,gb1,depth;};
    DecalSourceSet DecalSources();
    // I-0107 (14019EF60's sizes, grow-only with the presentation size; tiles16 = ceil(w / 16) ceil(h / 16)): the light grid of
    // GXLightOrganize, created on first request off the render thread: g_wLightIndices (tiles16 x 1024 x 8 bytes, stride 8),
    // g_lightLookup (tiles16 x 12, stride 12), g_workData (4), the point (1024 x 64), spot (1024 x 128) and line (1024 x 80)
    // light buffers; buffers in COMMON at creation, put in their states by their first frame. Callers wrap the four the forward
    // programmes read (t59..t62) as structured-buffer scene textures.
    NativeFrameJob::LightGridSet LightGridSources();
    // I-0107: the light grid refused (its buffers, root or pipeline; latched, read by the collect and the frame start) and why.
    bool LightGridFailed() const noexcept {return organize_failed_.load(std::memory_order_acquire);}
    bool RtSceneFailed() const noexcept {return rt_failed_.load(std::memory_order_acquire);}   // I-0117 (R2 T1)
    // I-0140 tranche 31 (D-0303): the Player menu views' traced self-shadow failed (off for the session, the views unshadowed), why,
    // and its counts: the views traced, those past a frame's kMenuRtSlots pairs (drawn unshadowed: their context's mask cleared white
    // while held, else t32 the neutral), the traced views whose trace drew nothing (their mask cleared white); the white clears of held
    // frames and of a refused rewrite away from the mask are not counted (the last step review's L4 and its review's L2).
    bool MenuShadowFailed() const noexcept {return menu_shadow_failed_.load(std::memory_order_acquire);}
    // The shadowed sun's programme made (the collect builds a view's traced scene only then: the step review of the fixes, L3).
    bool MenuShadowReady() const noexcept {return menu_shadow_ready_.load(std::memory_order_acquire);}
    std::string MenuShadowFailure() const {return MenuShadowFailed()?menu_shadow_failure_:std::string{};}   // written once, before the flag
    std::array<uint64_t,6> MenuShadowCounts() const noexcept {return {menu_shadow_traced_.load(std::memory_order_relaxed),menu_shadow_past_slots_.load(std::memory_order_relaxed),
        menu_shadow_refused_.load(std::memory_order_relaxed),menu_shadow_held_.load(std::memory_order_relaxed),menu_shadow_neutral_.load(std::memory_order_relaxed),
        menu_shadow_blurred_.load(std::memory_order_relaxed)};}
    std::string RtSceneFailure() const {return RtSceneFailed()?rt_failure_:std::string{};}   // written once, before the flag
    uint64_t RtSceneBytes() const noexcept {return rt_tlas_bytes_.load(std::memory_order_relaxed);}   // the top level and its scratch
    // I-0117 (R2 T3): the bindless heap the rays' passes read (opened by the start self-test, R0, after the renderer's start and
    // before the first frame); its frame owner is the recording thread from then on. Once.
    void SetRtHeap(BindlessHeap* heap) noexcept {rt_heap_.store(heap,std::memory_order_release);}
    // I-0119 R3a: the material table's counters (RtMaterialTable::Totals), as the recording thread last stored them.
    RtMaterialTable::Counters RtMaterialTotals() const noexcept {const std::lock_guard hold(rt_material_lock_);return rt_material_totals_;}
    // I-0117 T2: the skinned instances of the last frame, and since the start their builds, refits and skinned vertices; the
    // instances left out (no resource or palette); the bytes of their positions and structures with the skinning's scratch.
    // I-0117 T4 (rt-view.flag, set at startup with the rays' scene): the control view on every rt_view_every-th main view with a top
    // level, and on the frames whose job names its pictures; the samples' counts (RtViewTotals).
    // A failure turns it off for the session (step review L2, L3: read by the engine thread's rows, its reason kept).
    std::atomic<bool> rt_view{};uint32_t rt_view_every{60};
    // I-0117 R5 (set at startup with the rays' scene): the sun's shadow traced in place of the cascades' mask layer
    // (RtSunShadow) on the main view's frames with a top level; a failure turns it off for the session (the raster's mask again).
    std::atomic<bool> rt_shadow{},rt_shadow_witness{};   // the witness: rt-shadow-witness.flag (RtSunConstants::offset.w)
    // D-0318's card share as rt_shadow.hlsl's FoliagePass draws it for a probe word (bit 8 the foliage pass, bit 32 0.8 else 0.5; 0 without it): the integrator's (I-0149 T1), the fog's only with rt-fog-sun-cards-pass.flag (D-0348: 0 by default).
    static constexpr float RtSunCardShare(uint32_t probe) noexcept {return (probe&8u)?((probe&32u)?0.8f:0.5f):0.f;}
    std::atomic<uint32_t> rt_sun_probe{};   // I-0144 « Next » 7: RtSunConstants::probe: 40 (the foliage pass at 0.8, D-0318) by default; in a bounded run the test tools rt-sun-skip-near.flag, rt-sun-skip-alpha.flag, rt-sun-caster-witness.flag, rt-sun-foliage-split.flag, no-rt-sun-foliage.flag, rt-sun-foliage-half.flag
    std::string RtSunFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_sun_failure_;}   // empty while it works
    // I-0122 R4a (set at startup with the rays' scene): the unshadowed local lights shaded natively from the frame's list (RtLocalLights)
    // in place of their batches on the main view; a frame that cannot draw it, or a failure (off for the session), draws the batches.
    std::atomic<bool> rt_lights{};
    // I-0122 R4c (set at startup with the rays: the settings' level pt or rt-pt.flag): the PT level's direct light (every light of the
    // tile casts, one sampled a pixel) on the main view's frames Ray Reconstruction denoises with a top level; the RT level otherwise.
    std::atomic<bool> rt_pt{};
    // I-0128 R8b (set at startup: the settings' bounces, rt-pt-no-cache.flag): the PT level's traced vertices a path (R8-PLAN §3), and the bias
    // check's reference (8 vertices, no cache).
    std::atomic<uint32_t> rt_bounces{kRtPathVerticesDefault};std::atomic<bool> rt_path_reference{};
    // I-0149 T3 (rt_quality.h; the engine thread's FollowNativeLiveSettings, live): the RT level's lighting, shadows and reflections levels
    // packed (bits 0, 8, 16; Low 0, Medium 1, High 2), High's by default; the frame's levers latched from it (rt_quality_now_).
    std::atomic<uint32_t> rt_quality_levels{kRtQualityPackedHigh};
    static_assert(kRtQualityCastMost==kRtLightsCastMostAll && RtLightsCastMostBits(kRtQualityCastMost)==0 && RtLightsCastMostBits(1)==(1u<<kRtLightsCastMostShift) &&
        (RtLightsCastMostBits(3)&~kRtLightsCastMostMask)==0 && kRtLightsCastMostField==7u && kRtQualityCastMost<=kRtLightsCastMostField,"I-0149 T3: one cast limit in C++ (shade's four; the build checks rt_lights.hlsl's limit, shift and field against rt_scene.h), the count's bits inside their three-bit field, all four sent as 0");
    // I-0128 R8c (set at startup: no-rt-light-grid.flag clears it, the equality check's other half): the hits' local lights from the
    // frame's light grid (RtLightList::grid) where the collect made one.
    std::atomic<bool> rt_light_grid{true};
    // I-0132 R11a (set at startup: no-rt-roulette.flag clears it, a test tool): the PT level's paths past their first vertex go on with
    // the probability of their throughput (Russian roulette, rt_path.hlsli's integrator; I-0128's PathFrom removed by I-0149 tranche 10), never on the reference's paths; the default
    // since R11a's measure (the GI's mean 1.0001 of the paths without it, the displayed frames as steady, 6 to 24 ms saved at 1920x1080).
    std::atomic<bool> rt_roulette{true};
    // I-0132 R11d (R11-PLAN §5; set at startup, test tools for Thomas's sheets of the real sources' settings, D-0262): the local
    // lights' colours on the rays' list (1, DS3's own, by default since D-0293, 2026-11-16; rt-local-x2.flag 2, rt-local-x4.flag 4;
    // the forward grid's lights stay DS3's own (R11e: the main view draws no batch) until the sources go physical) and the emissive surfaces' emission
    // at the rays' hits (rt-emissive-x4.flag, rt-emissive-x16.flag: kRtReflectEmissiveX4, kRtReflectEmissiveX16).
    std::atomic<float> rt_local_scale{1.f};std::atomic<uint32_t> rt_emissive_bits{};
    // I-0144 tranche 2 (a test tool, off by default): the sky's radiance scale on the traced lighting's diffuse paths (the GI, the cache's update, the probes, a diffuse path leg). The specular rays and the water: only their MISSES see the sky as drawn; their hits take the cache's
    // ambient (which holds the scaled sky), and at the PT level a specular hit's later diffuse legs are scaled: rt-sky-diffuse-x2/x4/x8.flag, 1 otherwise; set at startup.
    std::atomic<float> rt_sky_diffuse{1.f};
    // I-0144 5h (set at startup; rt-fill-traced.flag, a bounded run's test tool): the fills the traced frames take out (D-0262) drawn again by
    // rt_lights.hlsl's `fills`, each with its ray (EncodeNativeLighting keeps their block, EncodeRtLights draws it); its frames and refusals counted.
    std::atomic<bool> rt_fill_traced{};
    bool rt_fill_path_now_{};   // D-0349: this frame's fills are the integrator's (the raster's zeroed): missed when not drawn (render thread)
    std::atomic<bool> rt_fill_open{};   // rt-fill-traced-open.flag beside it: the same fills drawn without their rays (a diagnostic)
    uint64_t RtFillFrames() const noexcept {return rt_fill_frames_.load(std::memory_order_relaxed);}
    uint64_t RtFillRefused() const noexcept {return rt_fill_refused_.load(std::memory_order_relaxed);}
    uint64_t RtFillMissed() const noexcept {return rt_fill_missed_.load(std::memory_order_relaxed);}   // taken out, not drawn (no local lights' pass, its PSO refused, or the frame the tool turned off)
    uint64_t RtFillUnshadowed() const noexcept {return rt_fill_unshadowed_.load(std::memory_order_relaxed);}   // drawn without a top level
    bool RtFillOff() const noexcept {return rt_fill_off_.load(std::memory_order_relaxed);}
    // I-0144 tranche 5b (DESIGN §10; set at startup): rt_fog, the traced volumetric fog (the light volume, its means in the application), on by default
    // with the rays (D-0320; no-rt-fog.flag, a bounded run, gives DS3's composite fog); its variants are bounded-run test tools: rt_fog_identity (the reference
    // light stands for the means, the rho and the bound kept), rt_fog_uniform (the uniform law), rt_fog_albedo_free (the albedo bound 16 in place of 1),
    // rt_fog_g0 (g 0), rt_fog_no_cull (the hidden cells traced); the history's N (rt-fog-history-8 / -32.flag, 16 by default) and the rate
    // (rt-fog-rate-2 / -4.flag, 1 by default) are below. fog_no_contrast (fog-no-contrast.flag, a bounded run): the main view's composite fogging with its
    // rows 1.w and 4.w (Contrast) zero, independent of the fog. rt_fog_local (5b.1; D-0336: on by default, no-rt-fog-local.flag the way back: the local lights in the medium, in play), rt_fog_local_unshadowed (5b.2, rt-fog-local-unshadowed.flag, with it: without their shadow ratio, 5b.1's term), rt_fog_fail_once
    // (5b.1, rt-fog-fail-once.flag: the fog's first served frame fails on purpose, FailRtFog, to run the fatal close). rt_fog_place (12.1 step 3, STUDY-MEDIUM's M2, the default since D-0335, no-rt-fog-place.flag,
    // with rt_fog_albedo_free): the place's own reference light (kRtFogPlace, fog_place); rt_fog_place_level (12.1, rt-fog-place-level.flag, a bounded run's test tool, with rt_fog_place): its level alone (kRtFogPlaceLevel).
    std::atomic<bool> rt_fog_place_level{};
    std::atomic<bool> rt_fog{},rt_fog_identity{},fog_no_contrast{},rt_fog_uniform{},rt_fog_albedo_free{},rt_fog_g0{},rt_fog_no_cull{},rt_fog_sampling{},rt_fog_local{},rt_fog_local_unshadowed{},rt_fog_fail_once{},rt_fog_dump{},rt_fog_place{};   // rt_fog_dump (5b.2's launch states, rt-fog-dump.flag): the volume's textures written on the control view's picture frames; rt_fog_sampling (5b): the albedo sampling's readback, scan and rows, a bounded run's diagnostic
    // I-0144 12.1 step 3 (D-0336): the local lights in the medium are play's, a cutscene's frame keeps M2 alone: the frame's rt_cutscene (a cutscene's view or a Remo cutscene playing) turns them off for it
    // unless rt_fog_local_cutscene (rt-fog-local.flag, a bounded run's test tool).
    std::atomic<bool> rt_fog_local_cutscene{};
    // I-0144 12.1 step 2 (D-0338, Thomas 2026-12-05 « Oui A »): a cutscene's frame (the frame's rt_cutscene, as D-0336) traces its hits without the sun
    // (kRtReflectHitNoSun on the passes the share variant's bit 256 reaches: the GI's rays, the specular's on NRD's frames, the cache's update, the path
    // integrator's; since D-0370 (Thomas 2026-12-15; I-0144 RESULT-38), D-0338 on RR's frames, trace_hit's too:
    // EncodeRtReflections' frames, RR's or any frame without NRD) unless rt_hit_sun_cutscene (rt-hit-sun-cutscene.flag, a bounded run's test tool,
    // the way back for both); play unchanged.
    std::atomic<bool> rt_hit_sun_cutscene{};
    // I-0144 RESULT-36 (a candidate for D-0364's « departure corrected toward the original », OFF by default until its reach over other cutscenes
    // and Thomas's word): under rt_sky_cutscene_off (rt-sky-cutscene-off.flag, a bounded run's test tool) a cutscene's frame (the frame's rt_cutscene, as
    // D-0338) traces its diffuse rays' misses without the sky: sky_diffuse.x 0 on the GI's, NRD's signal, the cache's and the path pass's constants
    // (RtCutsceneSky; the path pass's water, glass and crystal copies inherit it). The specular's and the traced fog's own misses keep the sky, but every
    // reader of the cache's cells (the specular's hits, the water's hits, the fog's ambient rays, the probes under rt-probe-cutscene-traced.flag, whose own
    // misses keep it: test tools mixed) loses the sky's bounce. Not what the share variant's bit 4 does on NRD's frames (i144-r36g, TAA and NRD): there
    // bit 4 also takes the specular's misses' sky (EncodeRtNrd); on RR's frames at the RT level not (trace_hit takes only its skip-alpha bit), at the
    // PT level the integrator honours it on every miss (rt_path.hlsli), the tool on its diffuse legs only. Its control (i144-r36x, NRD): 37, 45 and 44 %
    // of 31000010's gap at holds 0, 1, 3, most of it at 5 and 6. Play unchanged.
    std::atomic<bool> rt_sky_cutscene_off{};
    // I-0144 RESULT-37 (the sheet's « every miss » column as a rule both denoisers honour), the default since D-0368 (Thomas 2026-12-15, the
    // faithful mode's; rt-sky-cutscene-keep.flag, a bounded run's test tool, clears it): under rt_sky_cutscene_all_off a cutscene's frame (as D-0338) ORs kRtReflectGiNoSky
    // (a miss brings nothing) into the passes RtCutsceneHitBits reaches (the GI's rays, NRD's signal: its diffuse and specular rays, the cache's
    // update, the path integrator: every leg) and into trace_hit's (EncodeRtReflections' frames: RR's, or any frame without NRD; RtCutsceneHitBits since D-0370):
    // the share variant's bit 4 on NRD's frames, the same rule on RR's; the PT level's water, glass and crystal copies inherit the integrator's bits. The water's mirror's, the traced fog's and the probes' own misses keep the
    // sky, but every reader of the cache's cells (the water's hits, the fog's ambient rays, the probes under rt-probe-cutscene-traced.flag) loses its bounce.
    std::atomic<bool> rt_sky_cutscene_all_off{true};
    // I-0144 RESULT-33 (RESULT-32's rule by default): a cutscene's frame (the collect's cutscene test, NativeSelectedScene::cutscene) asks the traced probes no ambient
    // (kRtProbeRequestNoAmbient: no ambient rays, the sun's still traced); the forward models' instance rows and the effects' SH rows stay
    // DS3's by their readers' tests (ApplyNativeRtProbe's, the effects' gate; the effects' half INFERRED, no native run having logged an
    // effect probe's answer, I-0144 RESULT-33) and 13b's drop at the edge, their sun's mask traced; unless
    // rt_probe_cutscene_traced (rt-probe-cutscene-traced.flag, a bounded run's test tool with the rays: the way back); play unchanged.
    std::atomic<bool> rt_probe_cutscene_traced{};
    // I-0144 RESULT-34 (D-0361: on by default; off under no-rt-hit-builtin.flag, a bounded run's way back, read once): D-0347's rule at the rays' hits, a built-in set's surface lit there
    // as on screen (the engine's casters alone, the original's class-0 mask: rt_reflect.hlsl's HitLight); off (the way back), every hit as D-0316.
    std::atomic<bool> rt_hit_builtin{};
    std::atomic<uint32_t> rt_fog_local_dose{};   // I-0144 12.1 step 3 (D-0335): k of the local lights' dose 2^-k in the medium (0 to 3; kRtFogLocalPlayDose by default, rt-fog-local-100, -50, -25, -12.flag), with rt_fog_local
    std::atomic<uint32_t> rt_fog_history{kRtFogHistory},rt_fog_rate{1};
    // I-0144 5c.1 (PLAN-5C; rt-fog-forward.flag, a test tool, off by default): the bounded forward rows (the forward models that have a traced probe) get the traced fog's lit
    // colour in place of DS3's constant fog colour, through the probes' path (EncodeRtFogProbes, the states' fog terms, the bootstrap's ApplyNativeRtFogForward). Needs the
    // traced fog and the probes (refused at startup without them); a failure of its own turns it off (RtFogForwardFailure), not the session.
    std::atomic<bool> rt_fog_forward{};
    std::atomic<bool> rt_fog_forward_asked{};   // I-0144 5c.1 (step review 18's M1): taken at startup; rt_fog_forward goes false on a failure, this stays, so the bootstrap still writes its rows
    uint64_t RtFogForwardFrames() const noexcept {return rt_fog_forward_frames_.load(std::memory_order_relaxed);}   // the frames whose fog probes were encoded (not those delivered: a failed map counts; step review 18's L5)
    std::string RtFogForwardFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_fog_forward_failure_;}   // empty while it works
    uint64_t RtFogForwardMapFailed() const noexcept {return rt_fog_forward_map_failed_.load(std::memory_order_relaxed);}   // step review 19's M1: fog readbacks whose map failed (that delivery without its fog: the colours DS3's for a collect)
    // I-0144 5c.3 (PLAN-5C; rt-fog-veil-sky.flag and rt-fog-veil-water.flag, bounded runs' test tools, off by default): the opaque sky's and the water surface's fog moved after their draw. The sky models' 0x1F rows and
    // the water models' 0x27 rows are drawn with a fog entry whose amounts are zero (RtFogVeilRows, the bootstrap's ApplyNativeRtFogVeil), and one pass (fog_veil: EncodeRtFogVeil), right after those rows, fogs their
    // pixels with fog_apply's expression and the record the frame input carries (NativeModelFrameInput::veil_sky, veil_water). Each needs the traced fog (refused at startup without it, and with rt-fog-identity); a failure
    // of its own turns that tool off (RtFogVeilFailure), not the session. `rt_fog_veil_sky` and `rt_fog_veil_water` are the tools on now; the `_asked` ones each tool on at startup (asked and not refused: 20_startup_phases), kept after a failure so that the bootstrap still writes its rows.
    std::atomic<bool> rt_fog_veil_sky{},rt_fog_veil_water{},rt_fog_veil_sky_asked{},rt_fog_veil_water_asked{};
    // The frames each pass drew (mode 0 the sky, 1 the water) and the frames it was refused, by reason: 0 the forward rows unsorted (forward_keys short), 1 no 0x1F row, 2 the traced fog not applied that frame,
    // 3 no record in the frame input, 4 no water frame (no surface row, no readable depth), 5 the pass failed (its failure turned the tool off).
    static constexpr unsigned kRtFogVeilReasons=6;
    uint64_t RtFogVeilFrames(unsigned mode) const noexcept {return mode<2?rt_fog_veil_frames_[mode].load(std::memory_order_relaxed):0;}
    uint64_t RtFogVeilRefused(unsigned mode,unsigned reason) const noexcept {return mode<2 && reason<kRtFogVeilReasons?rt_fog_veil_refused_[mode][reason].load(std::memory_order_relaxed):0;}
    std::string RtFogVeilFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_fog_veil_failure_;}   // empty while they work
    // I-0144 tranche 5m (DESIGN-MATTER, the fog's matter; bounded runs' test flags rt-fog-noise, rt-fog-noise-strong (with the noise), rt-fog-ground, rt-fog-self-shadow, rt-fog-matter (the three); set at startup,
    // none by default): the levers' bits in the fog's mode word (kRtFogNoise ...), RtFogMatterMode.
    std::atomic<bool> rt_fog_noise{},rt_fog_noise_strong{},rt_fog_ground{},rt_fog_self_shadow{};
    uint32_t RtFogMatterMode() const noexcept {
        return (rt_fog_noise.load(std::memory_order_relaxed)?kRtFogNoise:0u)|(rt_fog_noise_strong.load(std::memory_order_relaxed)?kRtFogNoiseStrong:0u)|
            (rt_fog_ground.load(std::memory_order_relaxed)?kRtFogGround:0u)|(rt_fog_self_shadow.load(std::memory_order_relaxed)?kRtFogSelfShadow:0u);}
    // I-0144 12.1, D-0339 F5 (bounded runs' test flags rt-fog-dust, rt-fog-dust-2, rt-fog-dust-4, set at startup, 0 none by default): the dust of closed places' level 0..3 (the fog's mode word, kRtFogDustMask); none in a cutscene's frame (D-0334, the scenes faithful).
    // D-0339 F6 (rt-fog-motes.flag, a bounded run's test flag, off by default): the dust's motes (kRtFogMotes), latched with the dust's level, none in a cutscene's frame either, nor outside the places of kRtFogMotePlaces (the grains v6).
    std::atomic<uint32_t> rt_fog_dust{};std::atomic<bool> rt_fog_motes{};std::atomic<uint32_t> rt_fog_mote_gain{};   // the motes' gain level 0..3 (rt-fog-motes-4 / -16 / -fine, kRtFogMoteGainMask)
    std::atomic<bool> rt_fog_covered{};   // D-0339 (rt-fog-covered.flag, a bounded run's test flag, Thomas 2026-12-06 02:24): the dust and the fine motes only under a cover (kRtFogCovered; the motes by a cone of four tilted rays and the roof rule since 12.1 suite 11), with the dust or the fine arm, none in a cutscene's frame
    std::atomic<uint32_t> rt_fog_mist{};   // D-0339 F3 (a default, kRtFogMistDefault, with the traced fog; rt-fog-mist.flag 1, rt-fog-mist-2.flag 2, rt-fog-mist-3.flag 3 the matter, rt-fog-mist-4.flag 4 its bold arm (RtFogMistBits), no-rt-fog-mist.flag 0, 0 under rt-fog-identity.flag, bounded runs' test flags): the mist (kRtFogMist, kRtFogMistStrong) in the dust's volume, none in a cutscene's frame
    std::atomic<bool> rt_fog_roof_cells{false};   // I-0144 12.1 suite 8 (with the mist; suite 9: play's default, no-rt-fog-roof-cells.flag the per-ray test): the mist's and the banks' roof test and ground ray one thread a cell (fog_roof, `rt_fog_roof_tex_`), fog_solve reading them
    std::atomic<bool> rt_path_medium{false};   // I-0149 T7 (rt-path-medium.flag, a bounded run's test tool, with rt-path.flag and the traced fog): fog_solve_medium writes the paths' three volumes (kRtFogPathMedium, fog_path; RtFogPathMediumRead)
    std::atomic<bool> rt_fog_sun_cards_opaque{true};   // I-0144 12.1 (RESULT-16, a default; rt-fog-sun-cards-pass.flag, a bounded run's test tool, the way back): the fog's sun rays stopped by the alpha-tested cards (fog_medium.x 0: a canopy's leaves shape the sun in the air; the surfaces' sun pass keeps its share)
    std::atomic<bool> rt_fog_roof_check{false};   // I-0144 12.1 suite 8 (rt-fog-roof-check.flag, with rt_fog_roof_cells): fog_solve compares fog_roof's value with its own FogRoofOf (kRtFogRoofCheckByte's counters, native_rt_fog_reference)
    std::atomic<bool> rt_fog_mist_snap{true};   // D-0339 (the mist by place's final review M2): the place level's step without its fade (rt_fog.h's RtFogMistFade); false only with rt-fog-mist-fade.flag in a bounded run with the mist by place (a test tool until seen at a walked border: suite 7's final review M1, 12.1 suite 8's H1)
    std::atomic<uint64_t> rt_fog_mist_fade_frames{};   // the frames drawn inside a level's fade (the normal mist's share above 0), the place row's fade_frames
    std::atomic<bool> rt_fog_mist_by_place{};   // D-0339 F3 v3, the mist by place (Thomas 2026-12-06 14:55): set at startup when the mist is at its default (no level flag); a listed place's level (rt_fog.h's kRtFogMistPlaces) in place of rt_fog_mist's
    std::atomic<bool> rt_fog_contrast{};   // D-0339 F7 (a default with the traced fog since 2026-12-06, no-rt-fog-contrast.flag the way back): DS3's Contrast in the traced fog (kRtFogContrast), the lit HDR copied before fog_apply, a cutscene's frame included (Thomas 2026-12-06 12:02, D-0339)
    std::atomic<bool> rt_fog_mote_strict{};   // D-0339 F6 (rt-fog-motes-strict.flag, with the fine arm only): its beam gate at kRtFogMoteBeamStrictLo..Hi (kRtFogMoteStrict), none in a cutscene's frame
    std::atomic<bool> rt_fog_far_light{};   // D-0339 F2 (rt-fog-far-light.flag, a bounded run's test flag): FogEval's lit colour rho x J held to the luminance of rho x ref past a distance (kRtFogFarLight), none in a cutscene's frame
    bool RtFogDustVolumeOn() const noexcept {return rt_fog_dust.load(std::memory_order_relaxed)!=0 || rt_fog_mist.load(std::memory_order_relaxed)!=0;}   // D-0339 F3, F5: the dust's volume (the dust or the mist), its slots and phase
    // D-0339's proposal bits for a frame (F5's dust level, F6's motes, their gain and the fine arm's strict gate, F2's far light, F3's mist, F7's Contrast), none in a cutscene's frame (D-0334) but F7's (DS3's own composite,
    // Thomas 2026-12-06 12:02, D-0339: « Oui » to F7 in the cutscenes); its name the first of them.
    // The grains v6: the motes only where `mote_place` (the frame's view in a place of kRtFogMotePlaces, rt_fog.h's RtFogMotePlace).
    // The mist by place (D-0339 F3 v3): `place_mist` the view's listed place's level (rt_fog.h's RtFogMistViewLevel, 0 unlisted, kRtFogMistPlaceNone none there), in place of rt_fog_mist's under rt_fog_mist_by_place (the mist at its default).
    uint32_t RtFogDustMode(bool cutscene,bool mote_place,uint32_t place_mist) const noexcept {const bool motes=mote_place && rt_fog_motes.load(std::memory_order_relaxed);const uint32_t contrast=rt_fog_contrast.load(std::memory_order_relaxed)?kRtFogContrast:0u;return cutscene?contrast:(((rt_fog_dust.load(std::memory_order_relaxed)<<kRtFogDustShift)&kRtFogDustMask)|(motes?kRtFogMotes|((rt_fog_mote_gain.load(std::memory_order_relaxed)<<kRtFogMoteGainShift)&kRtFogMoteGainMask):0u)|(rt_fog_far_light.load(std::memory_order_relaxed)?kRtFogFarLight:0u)|(motes && rt_fog_mote_strict.load(std::memory_order_relaxed)?kRtFogMoteStrict:0u)|contrast|(rt_fog_covered.load(std::memory_order_relaxed) && (rt_fog_dust.load(std::memory_order_relaxed)!=0 || (motes && rt_fog_mote_gain.load(std::memory_order_relaxed)==3u))?kRtFogCovered:0u)|RtFogMistBits(RtFogMistLevel(place_mist)));}
    uint32_t RtFogMistLevel(uint32_t place_mist) const noexcept {return RtFogMistFrameLevel(rt_fog_mist.load(std::memory_order_relaxed),rt_fog_mist_by_place.load(std::memory_order_relaxed),place_mist);}   // the frame's mist level: a listed place's at the default (none where the mist is off)
    // I-0144 tranche 5d (DESIGN-SHAFTS §1, §2; bounded runs' test flags, set at startup): rt_fog_near, the near medium's factor n (rt-fog-near.flag 1, rt-fog-near-2.flag 2, rt-fog-near-4.flag 4, 4 > 2 > 1; 0 none: fog_medium.w), rt_fog_g6 (rt-fog-g6.flag: the phase's g 0.6, fog_slices.w; refused under rt-fog-g0.flag and no-rt-fog.flag).
    std::atomic<float> rt_fog_near{0.f};std::atomic<bool> rt_fog_g6{};
    std::atomic<float> rt_fog_density{1.f};   // I-0144 (Thomas, 2026-11-30): the medium's density factor (rt-fog-density-110 / -125 / -150 / -200.flag, a bounded run's test tool), 1 by default
    std::atomic<uint32_t> rt_fog_view{};   // the diagnostic view (rt-fog-view-1.flag to -10; 9 and 10 (D-0339 F3's RCA) the column centre's Col0 and the medium's; 8 (5m) the cell's density factor m in primaries (since 2026-11-30): 1 the in-scattering alone, 2 the transmittance, 3 the sun's mean x 4, 4 the ambient's mean, 5 red where the pixel's record differs from its column's, 6 the count / N, 7 (5b.2) the local lights' shadow ratio and its count / N), 0 none; set at startup
    // I-0132 R11h (test tools, D-0264): the local lights in physical terms (RtPhysicalLight) at this ratio to the sun, in place of
    // rt_local_scale (rt-local-physical-10.flag 0.1, -50 0.02, -200 0.005); 0 off, the default; set at startup.
    std::atomic<float> rt_local_physical{0.f};
    // I-0132 R11d (set at startup: rt-fail-magenta.flag, the test runs' tool, Thomas 2026-11-09): the main view's frames the rays do
    // not fully serve while they were asked (rt_asked: the rays usable at startup) shown magenta (EncodeNativeLighting), counted with
    // the OR of their causes (1 sun, 2 top level, 4 GI, 8 local lights, 16 the fog). R11e (D-0262, no fallback): every such frame judged, without
    // the flag its world black (the UI over it); an arrival's held frames black and counted apart (RtHeldFrames), never magenta.
    std::atomic<bool> rt_fail_magenta{},rt_asked{};
    uint64_t RtFailMagentaFrames() const noexcept {return rt_fail_magenta_frames_.load(std::memory_order_relaxed);}
    uint32_t RtFailMagentaCauses() const noexcept {return rt_fail_magenta_causes_.load(std::memory_order_relaxed);}
    uint64_t RtHeldFrames() const noexcept {return rt_held_frames_.load(std::memory_order_relaxed);}
    // I-0132 R11e: the main view's frames judged so far (bits 8 up) and the last one's causes (bits 0 to 7, 0 served), one word so the
    // collect reads both at once (NativeRtArrivalStep).
    uint64_t RtJudged() const noexcept {return rt_judged_.load(std::memory_order_acquire);}
    // I-0132 R11e step 4: the main view's unserved frames in a row outside an arrival's hold (0 once one is served) and the last one's
    // causes: a run lasting 2 s is a failure no latch names (NRD latched off on frames RR does not denoise, a scene never ready).
    uint32_t RtUnservedRun() const noexcept {return rt_unserved_run_.load(std::memory_order_relaxed);}
    uint64_t RtUnservedSince() const noexcept {return rt_unserved_since_.load(std::memory_order_relaxed);}
    uint64_t RtUnservedLast() const noexcept {return rt_unserved_last_.load(std::memory_order_relaxed);}
    // The final review's M1: the main view's held frames encoded without a judgement (no lighting input), since the start.
    uint64_t RtHeldUnjudged() const noexcept {return rt_held_unjudged_.load(std::memory_order_relaxed);}
    uint32_t RtUnservedRunCauses() const noexcept {return rt_unserved_run_causes_.load(std::memory_order_relaxed);}
    // I-0132 R11e step 4 (D-0262: a latched failure an error message and a clean close): the first latched failure of a traced pass
    // the frames need (the top level, the sun, the local lights, the reflections, the GI, the cache, the water, the probes, the fog), named;
    // empty while they run or when the rays were not asked. The optional ones (the control view) and the denoisers' latches
    // (NRD, RR: the frame stays traced) are not in it. I-0144 tranche 5b (D-0320, the final review's M2): the traced fog is the default
    // frame's, so its latched failure (FailRtFog) is reported here: the game thread's poll then closes the game after its message (D-0262);
    // until then (the poll's interval, the message box open) every main-view lit frame is still asked (rt_fog_latched_) and missed: judged unserved by cause 16
    // (the final review's M1, D-0262: black, magenta under rt-fail-magenta, never served on DS3's composite fog; but a frame without a fog block or one light set, cause 16's named limit); the frame the failure happened on: judged unserved by cause 16 (I-0144 tranche 5b.1: its world black, magenta under rt-fail-magenta) when it failed before the
    // judging (RtFogFrame, EncodeRtFog, the application's preparation), with no fog at all when its application draw failed (after the judging, the
    // composite already on the zero rows).
    std::string RtFatalFailure() const {
        if(!rt_asked.load(std::memory_order_relaxed))return {};
        const std::pair<const char*,std::string> named[]{{"top level",RtSceneFailure()},{"sun shadow",RtSunFailure()},{"local lights",RtLightsFailure()},
            {"reflections",RtReflectFailure()},{"global illumination",RtGiFailure()},{"radiance cache",RtCacheFailure()},{"water",RtWaterFailure()},{"probes",RtProbeFailure()},
            {"volumetric fog",RtFogFailure()}};
        for(const auto& [what,why]:named)if(!why.empty())return std::string(what)+": "+why;
        return {};}
    // I-0125 R6b (set at startup with the rays): the deferred surfaces' specular ambient traced (RtReflections)
    // in place of the region draws on the main view's frames with the local lights' pass; a failure turns it off for the session.
    std::atomic<bool> rt_reflect{};
    uint64_t RtReflectFrames() const noexcept {return rt_reflect_frames_.load(std::memory_order_relaxed);}
    uint64_t RtReflectMissed() const noexcept {return rt_reflect_missed_.load(std::memory_order_relaxed);}   // frames with regions and no lights' pass
    std::string RtReflectFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_reflect_failure_;}   // empty while it works
    // I-0125 R6c (set at startup with the rays and the water's reflection): the water's g_ReflectionTexture traced (RtReflections::
    // EncodeWater) on the main view's lit frames whose input carries rt_water (R6f, D-0251: the mirror view removed); a failure turns it
    // off for the session (the water then samples the black default). RtWaterDrawn: the last target a pass was recorded into (the
    // engine thread marks the reflection written from it).
    std::atomic<bool> rt_water{};
    // I-0126 R7a (R7-PLAN §1; set at startup whenever the rays are usable, D-0251 R7c: no flag): the deferred surfaces'
    // diffuse ambient traced (RtReflections::EncodeGi) in place of pass 0's GB4 on the main view's frames with the local lights' pass
    // that RR denoises or, R7c, NRD (RtNrdFrame); a failure turns it off for the session (I-0132 R11e: the game then closes with a message).
    std::atomic<bool> rt_gi{};
    std::atomic<uint64_t> rt_nrd_flat_near_frames{};   // I-0148 « Next » 2: the frames NRD recorded with nrd_signal's variant (kRtReflectNrdFlatNear), for the cycle's rows
    std::atomic<bool> rt_gi_off_cycle_now{};   // I-0148 « Next » 2, S15: rt-gi-off-cycle.flag's current side (true: the traced GI off as kShareRendererNoGi is, at both levels; written by the game thread's FollowRtGiOffCycle, read once a main-view frame into gi_cycle_off_now_: no reader takes this atomic)
    std::atomic<uint64_t> rt_gi_off_cycle_frames{};   // I-0148 « Next » 2, S15: rt-gi-off-cycle.flag: the main view's RT-level frames EncodeRtGi skipped because of the cycle alone, for its rows (the PT level's off frames, EncodeRtPath's, are not counted here)
    // I-0148 H1 (test tools, rt-lights-exact.flag 1, rt-lights-split.flag 2, rt-lights-coin.flag 3; 0 the default): RR's frames' `pt`
    // drawn with its reference, its lever or its positive control (RtLocalLights::Encode's variant), set once at start; the frames it was drawn on.
    std::atomic<uint32_t> rt_lights_pt_variant{};std::atomic<uint64_t> rt_lights_pt_variant_frames{};
    // I-0144 RESULT-18 (rt-local-taa-sphere.flag, a bounded run's test tool, set once at start): on a traced frame RR does not denoise (the TAA's,
    // DLSS without RR, no anti-aliasing), under D-0318's rule (`shade` with kRtLightsCast), kRtLightsCastSphere: the picked strongest unshadowed lights' (up to four)
    // rays aim at a point of their sphere (kRtLightRadiusShare, a flame at its own radius, a seed a frame), the TAA left to blend the penumbra; the
    // shadowed lights and the stops unchanged. The main view's traced frames it ran on. Its share stays the shader's literal (x1) since D-0356 too (RR's at x0.15),
    // the scale flags refused beside it: zones120's TAA frames keep their meaning, but this tool no longer gives RR's default spheres.
    std::atomic<bool> rt_local_taa_sphere{};std::atomic<uint64_t> rt_local_taa_sphere_frames{};
    // I-0144 RESULT-18 (Thomas 2026-12-12, « TAA comme DLSS/DLAA c'est pareil »; rt-local-taa-rr.flag, a bounded run's test tool, set once at start, refused beside
    // rt-local-taa-sphere.flag or rt-lights-pt-nrd.flag): on a traced frame RR does not denoise, under D-0318's rule (`shade` with kRtLightsCast), RR's frames' spheres:
    // offset.w the share (the shadowed lights' rays and every stop as on RR's frames) and kRtLightsCastSphere, the picked lights aimed at that share (`shade`'s
    // estimate kept: up to four picked lights a pixel, not `pt`'s one). The main view's traced frames it ran on.
    std::atomic<bool> rt_local_taa_rr{};std::atomic<uint64_t> rt_local_taa_rr_frames{};
    // I-0144 RESULT-18 (rt-light-sphere-half.flag 0.5, rt-light-sphere-quarter.flag 0.25; RESULT-20's rt-light-sphere-15.flag 0.15, -10.flag 0.1; bounded runs' test tools, set once at start, refused together or beside
    // rt-local-taa-sphere.flag, whose share is the shader's literal): the local lights' spheres scaled (kRtLightSphereScaleDefault, 0.15 since D-0356, below; 1 before): the share RR's frames, rt-lights-pt-nrd.flag's
    // and rt-local-taa-rr.flag's send in offset.w times the scale, a flame's own radius and the 0.5 m cap scaled with it (rt_lights.hlsl RtLightSphereAt), the rays' stop kept at the unscaled share's sphere (RtLightStop). I-0144 RESULT-23 (D-0356 at the PT level): the PT level's
    // integrator too (rt_path.hlsli PathLightSphere, frame.sun.w the share times the scale; its stops unscaled, RtReflectLightStop); not the reflections' lights.
    // D-0356 (Thomas 2026-12-12, RESULT-20's x0.15): 0.15 by default (kRtLightSphereScaleDefault), so that the character's shadow keeps its silhouette with a
    // soft edge under RR; rt-light-sphere-full.flag (a bounded run's test tool) the way back, 1.
    static constexpr float kRtLightSphereScaleDefault=0.15f;
    std::atomic<float> rt_light_sphere_scale{kRtLightSphereScaleDefault};
    // I-0148 « Next » 2 (H2, rt-lights-pt-nrd.flag, a bounded run's test tool, set once at start, refused beside rt-local-taa-sphere's or a `pt` variant's flag file, accepted or not):
    // the local lights drawn by `pt` (one light a pixel, picked by p̂, to a point of its sphere, a seed a frame) on the traced frames RR does not denoise
    // (NRD's, the TAA's) in `shade`'s place: the share of the gap between RR's and NRD's frames that comes from the two estimators, read on the
    // displayed mean of world pictures (the pick's noise left to the anti-aliasing, whose clamp may move that mean). The main view's frames it ran on.
    std::atomic<bool> rt_lights_pt_nrd{};std::atomic<uint64_t> rt_lights_pt_nrd_frames{};
    std::atomic<uint32_t> rt_gi_diagnostic{};   // the GI's diagnostic flags at startup (I-0148: the picture cycles' bits ProbeInside and NrdFlatNear change during a run; kRtReflectGiNo*, CacheWitness, GiNoGlossy; GiSkipAlpha, also on the specular's and the probes' passes; HitWitness and I-0148's ProbeInside, the probes' pass's alone), with a
    // bounded run's share-variant ray bits ORed on them (FollowWitnessShareVariant); ORed by EncodeRtGi, EncodeRtNrd and EncodeRtCache
    // I-0141 tranche 34 (test tooling, a bounded run's share variant with bit 65536): the share variant's ray bits (kRtReflectGiNoSky,
    // NoAmbient, NoLocal, HitNoFill, HitNoSun, HitSunMask, HitLightmapMask; never the start's flags) for the probes' pass; 0 otherwise.
    std::atomic<uint32_t> rt_probe_diagnostic{};
    // I-0141 tranche 27 (test tooling, a bounded run's share variant, witness-variant.txt): kShareRendererNoGi the traced diffuse ambient
    // not composed (EncodeRtGi returns before its encode, the frame still counted served: only the share is taken out, NRD's signal and
    // histories go on), kShareRendererNoSpecular SpecularAcc (t7: the traced reflections) cleared to zero after the reflections.
    // I-0144 tranche 1 (only with rt_ao on, read where the frame chooses the term's consumers): kShareRendererAoOff the term not
    // consumed (the mask composite's t33 the neutral white, the local lights' slot none: the frame as without the flag; the stage still
    // traces, its history warm), kShareRendererAoSpec the spec variant (as rt-ao-spec.flag), kShareRendererAoNoFine and AoNoTraced
    // the fine or the traced term out of `filter`'s output (its mode; `trace` computes both whatever the bits with rt-ao.flag, the traced alone without it, D-0308).
    std::atomic<uint32_t> share_variant_off{};
    std::atomic<bool> baked_ambient{};   // I-0144 tranche 2 step 1: rt-baked-ambient.flag (a bounded run), kShareRendererBakedAmbient for the whole run
    std::atomic<bool> fill_witness{};   // I-0144 tranche 2 step 2: rt-fill-witness.flag (a bounded run), every set's fills kept on the traced frames, the rays' hits included (the cover refused)
    // I-0144 5j, by default at dose 1 since D-0328 (both levels since tranche 6's PT pair; no-rt-cover-light.flag 0, rt-cover-light-50.flag 0.5, a bounded run's): the dose the original's authored light is added back at on the main view's
    // traced frames, the traced GI composed as by default: the sets' fill lights (lights 1 to 3, ScaleFillRows) in the raster's lighting and forward rows alone (the rays' hits
    // keep them zeroed: native_light_raster_), and GB4's baked diffuse ambient (scaled by the dose in its target). 0: off.
    std::atomic<float> cover_light{0.f};
    // D-0350: the dose by place (place_rules.h's RtCoverFrameDose over the view's keys: m37 and m45 at half), set at startup with the cover at its default dose (rt-cover-light-100.flag,
    // a bounded run, the dose 1 everywhere); cleared by the frame when the places' scale pipeline fails (the cover kept at 1). A cutscene's frame (the frame's rt_cutscene, the collect's
    // NativeSelectedScene::cutscene: the test the mist and the hits' sun take) keeps the configured dose: the place's rules are play's.
    std::atomic<bool> cover_by_place{};
    // I-0144 RESULT-20, D-0355 (by default with the cover by place; no-rt-cover-fade.flag the way back): play's factor faded (place_rules.h's RtCoverFadeStep), stepped once a
    // main lit frame by the frame (StepCoverFade, scene_pass_frame.cpp) toward the frame's keys' factor; the collect's forward rows read it as the last frame left it, the
    // frame's passes after its step (during a fade they differ by a step or two, about 0.006 each at 60 fps). A cutscene's frame, or one without a place's key (a load's), keeps the
    // configured dose as without the fade (here and in the collect) and drops the faded factor (ResetCoverFade, its step review's M1): the next play frame takes its place's
    // factor whole, as the step does. Frames not drawn lit keep it; a load of kRtFogPlaceGapMs or more then takes the new factor whole (RtCoverFadeStep).
    // CoverFadeFrames: the frames the cover was drawn by place with the factor short of its target (the fade seen running; the cover's state row).
    std::atomic<bool> cover_fade{};
    float CoverDoseAt(uint32_t area_a,uint32_t area_b,bool cutscene) const noexcept {
        const float dose=cover_light.load(std::memory_order_relaxed);const bool by_place=cover_by_place.load(std::memory_order_relaxed);
        if(by_place && !cutscene && (RtFogAreaAabb(area_a) || RtFogAreaAabb(area_b)) && cover_fade.load(std::memory_order_relaxed)){const float factor=cover_factor_now_.load(std::memory_order_relaxed);if(factor>=0.f && factor<=1.f)return RtCoverFrameDose(dose,true,factor);}
        return RtCoverViewDose(dose,by_place,cutscene,area_a,area_b);}
    bool StepCoverFade(float target,double dt_ms) noexcept {   // true: short of its target (`target` the frame's RtCoverViewFactor)
        const float factor=RtCoverFadeStep(cover_factor_now_.load(std::memory_order_relaxed),target,dt_ms);cover_factor_now_.store(factor,std::memory_order_relaxed);
        return factor!=target;}
    void ResetCoverFade() noexcept {cover_factor_now_.store(-1.f,std::memory_order_relaxed);cover_fade_ticked_=false;}
    uint64_t CoverFadeFrames() const noexcept {return cover_fade_frames_.load(std::memory_order_relaxed);}
    // I-0144 RESULT-21 (12.1's m45 border: m45_00's MSB has no connect collision, so the Painted World is entered and left by a load alone; RESULT-20's
    // « a load that changes the factor », unmeasured): each change of play's target factor between two keyed lit main frames, kept for the collect's
    // native_rt_cover_fade_change row (recorded with the fade on, for a frame the cover drew by place: none on the frame that drops the places, nor after; the collect prints those already kept): the target before and after, the faded factor before and after the step, the
    // steady clock's gap since the last keyed lit main frame (resets included), the frame serials between, and those of them drawn lit and reset
    // (a cutscene's or keyless). A step that ends at the new target took it whole. A ring of kCoverChanges under rt_view_lock_; `seq` from 1.
    struct CoverFadeChange{uint64_t seq{};float from{},to{},before{},after{};double gap_ms{};uint64_t serials{};uint32_t resets{};uint64_t serial{};};   // serial: the change's frame (the final review's L11)
    static constexpr uint32_t kCoverChanges=8;
    uint64_t CoverFadeChangeSeq() const noexcept {return cover_change_seq_.load(std::memory_order_acquire);}
    uint64_t TakeCoverFadeChangeDropped() noexcept {return cover_change_dropped_.exchange(0,std::memory_order_relaxed);}   // changes lost to a failed lock
    bool CoverFadeChangeAt(uint64_t seq,CoverFadeChange& out) const {const std::lock_guard hold(rt_view_lock_);const auto& c=cover_changes_[seq%kCoverChanges];if(!seq || c.seq!=seq)return false;out=c;return true;}
    // Tranche 6's shadowed variant (the coordinator's ask, not part of D-0328; rt-cover-shadowed.flag with rt-fill-traced.flag, a bounded run; Thomas 2026-12-01 18:50, « lumière magique »): the cover's fills
    // taken out of the raster's lighting and the forward rows (0 here), GB4's baked ambient kept at the dose, the fills drawn by rt-fill-traced's pass, each with its ray.
    std::atomic<float> cover_fills{1.f};
    uint64_t CoverLightFrames() const noexcept {return cover_frames_.load(std::memory_order_relaxed);}   // I-0144 5j: the frames the cover was on
    uint64_t CoverLightScaled() const noexcept {return cover_scaled_.load(std::memory_order_relaxed);}   // the frames GB4's scale was drawn
    std::string CoverLightFailure() const {const std::lock_guard hold(rt_view_lock_);return cover_failure_;}   // empty while it works
    // I-0144 tranche 1, D-0308 (set at startup with the rays: on by default, no-rt-ao.flag off; rt-ao.flag the test tools: rt_ao_test,
    // rt-ao-spec.flag, rt-ao.txt): the occlusion term
    // (RtOcclusion) on the main view's frames with the traced sun, in t33 of the mask's composite (the sun's FC_SsaoWeight) and in the
    // native local lights; GXLightDeferredAO (the specular ambient) takes it only with the spec variant, rt_ao_spec (rt-ao-spec.flag)
    // or the live variant bit kShareRendererAoSpec (else the composite is drawn again with the term after that pass). The settings written before rt_ao (release; read after an acquire load). A failure turns it off for
    // the session (its reason kept, the frame as without the flag).
    // rt_ao_test (rt-ao.flag): the fine term allowed (else `filter` keeps the traced term alone and `trace` computes no fine term)
    // and the PT level's frames served (else idle, kRtAoIdlePt: D-0308, each source's own shadow there); rt_ao_spec true by default.
    std::atomic<bool> rt_ao{},rt_ao_spec{},rt_ao_test{};RtAoSettings rt_ao_settings{};
    // The startup settings (rt-ao.txt's) as rt_ao_settings and as the values in use until the first encoded frame (the third step
    // review's L7); before rt_ao's release store.
    // The lock taken inside try/catch as SetRtAoRecord's (called from the noexcept Start; the fourth step review's L3).
    void SetRtAoSettings(const RtAoSettings& settings) noexcept {
        rt_ao_settings=settings;try{const std::lock_guard hold(rt_view_lock_);rt_ao_in_use_=settings;}catch(...){}}
    std::string RtAoFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_ao_failure_;}   // empty while it works
    uint64_t RtAoFrames() const noexcept {return rt_ao_frames_.load(std::memory_order_relaxed);}
    // I-0144 tranche 5: the traced fog's frames the gate served, those it asked and could not serve (a frame the gate refused or whose
    // application failed), the resets (the light volume's), its dimensions; the failure (once the fog went off).
    uint64_t RtFogServed() const noexcept {return rt_fog_served_.load(std::memory_order_relaxed);}
    uint64_t BackgroundFills() const noexcept {return background_fills_.load(std::memory_order_relaxed);}   // I-0144 RESULT-31: the far-pixel fill's draws
    uint64_t RtFogMissed() const noexcept {return rt_fog_missed_.load(std::memory_order_relaxed);}
    uint64_t RtFogResets() const noexcept {return rt_fog_resets_.load(std::memory_order_relaxed);}
    uint64_t RtFogRoofFrames() const noexcept {return rt_fog_roof_frames_.load(std::memory_order_relaxed);}   // 12.1 suite 8: the frames that dispatched fog_roof
    uint64_t RtFogPathFrames() const noexcept {return rt_fog_path_frames_.load(std::memory_order_relaxed);}   // I-0149 T7: the frames fog_solve_medium wrote the paths' volumes
    uint64_t RtFogPathMatterFrames() const noexcept {return rt_fog_path_matter_frames_.load(std::memory_order_relaxed);}   // I-0149 T7: those with the matter's volume too
    // I-0149 T7 (DESIGN-T7 §6, §7; lane B's plumbing reads it): this frame's fog_path row for a reader's frame (the paths' legs): the light's, the local light's and the matter's SRV slots (z 0 without
    // the medium), all 0 on a frame EncodeRtFog did not write them (no rt-path-medium.flag, the fog not served, a failure); set by EncodeRtFog, cleared at the lighting's start (EncodeNativeLighting).
    std::array<uint32_t,4> RtFogPathMediumRead() const noexcept {return rt_fog_path_read_;}
    uint64_t RtFogComposite() const noexcept {return rt_fog_composite_.load(std::memory_order_relaxed);}   // I-0144 tranche 6's rest: frames fogged by DS3's composite under share bit 33554432
    std::array<float,kRtFogSkyFloats> RtFogReference() {const std::lock_guard hold(rt_fog_reference_lock_);return rt_fog_reference_;}   // 12.1 step 3: the sky buffer's kRtFogSkyFloats floats (the place's at 4 to 14, M2; the openness at 15; the medium's Col0 at 16 to 19; 12.1 suite 8's roof check counters at 20 to 23, uint words but the last, a float); step 5a.7: the reference sky (w 0 before its first readback)
    RtFogAlbedo RtFogAlbedoNow() {const std::lock_guard hold(rt_fog_reference_lock_);return rt_fog_albedo_;}   // the last sampling's albedo-bound count and records' rho (serial 0 before the first completed one)
    std::pair<uint32_t,uint32_t> RtFogSets() const noexcept {return {rt_fog_sets_.load(std::memory_order_relaxed),rt_fog_records_.load(std::memory_order_relaxed)};}   // the sets and the distinct records of the last sampled frame
    std::string RtFogFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_fog_failure_;}   // empty while it works
    RtFogDims RtFogDimensions() const noexcept {return {rt_fog_width_.load(std::memory_order_relaxed),rt_fog_height_.load(std::memory_order_relaxed),kRtFogSlices};}   // the last served frame's (0 x 0 before)
    // I-0144 tranche 1: why the main view's last frame did not encode the stage ("" when it did; "not yet" before the first frame
    // that asked; "failed" kept once set).
    const char* RtAoIdleWhy() const noexcept {
        static constexpr const char* names[]{"","not yet","off","no lit frame","no traced sun","no lighting entry","no rt heap",
            "sun not traced","no open heap, top level or camera","failed","PT level"};
        const auto why=rt_ao_idle_.load(std::memory_order_relaxed);return why<sizeof(names)/sizeof(names[0])?names[why]:"unknown";}
    // I-0144 tranche 1 (part C): the area's SSAO record (CollectNativeRtAoRecord, the game thread's main-view collect; null: none
    // read), the fine term's values the last encoded frame used (RtAoFromRecord over rt_ao_settings), the encoded frames that kept
    // the defaults for want of a readable, well-formed record (RtAoRecordMisses) and those whose record said "no SSAO", the fine term
    // off (RtAoRecordOffs; the final review's M1).
    void SetRtAoRecord(const RtAoRecord* record) noexcept {
        try{const std::lock_guard hold(rt_view_lock_);rt_ao_record_ok_=record!=nullptr;if(record)rt_ao_record_=*record;}catch(...){}}
    RtAoSettings RtAoInUse() const {const std::lock_guard hold(rt_view_lock_);return rt_ao_in_use_;}
    uint64_t RtAoRecordMisses() const noexcept {return rt_ao_record_misses_.load(std::memory_order_relaxed);}
    // The final review's M1: the encoded frames whose record said "no SSAO" (RtAoRecordUse::Off: the fine term off), apart from the misses.
    uint64_t RtAoRecordOffs() const noexcept {return rt_ao_record_offs_.load(std::memory_order_relaxed);}
    // I-0144 tranche 1 round 2 (set at startup with the rays: by default since D-0318; under no-rt-local-all.flag in a bounded run only with rt-local-cast.flag): every local light casting at the RT
    // level too (the pixels: `pt` on a frame RR denoises, `shade`'s kRtLightsCast otherwise; the hits: kRtReflectLocalCast);
    // rt-spec-horizon.flag (a test tool), a specular lobe sample under the pixel's geometric plane bringing nothing (kRtReflectSpecHorizon).
    std::atomic<bool> rt_local_cast{},rt_spec_horizon{};
    // I-0144 « Next » 4b: the split (0, or kRtLightsAddedSplit, D-0318's default; no-rt-local-split.flag a bounded run's way back), set at startup, added to `traced`
    // beside kRtLightsCast and to the reflections' mode (kRtReflectAddedSplit) beside kRtReflectLocalCast. The near, facing and unshadowed diagnostics retired 2026-11-29.
    std::atomic<uint32_t> rt_local_added_split{};
    bool LocalCastNow() const noexcept {return rt_local_cast.load(std::memory_order_relaxed) &&
        !(share_variant_off.load(std::memory_order_relaxed)&kShareRendererLocalCastOff);}
    bool SpecHorizonNow() const noexcept {return rt_spec_horizon.load(std::memory_order_relaxed) &&
        !(share_variant_off.load(std::memory_order_relaxed)&kShareRendererSpecHorizonOff);}
    // I-0126 R7d (R7-PLAN §8): the GI's bias check (rt-gi-mean.flag, a diagnostic, set at startup): each GI frame's estimate accumulated
    // (RtGiMeanFrame), written beside every world picture; a failure to make its target turns it off for the session.
    std::atomic<bool> rt_gi_mean{};
    // I-0148 H2 (rt-gi-mean-out.flag with rt-gi-mean.flag, a test tool of a bounded run, set at startup): on NRD's frames the check accumulates
    // NRD's denoised diffuse radiance (gi_compose, kRtReflectGiMeanOut) in place of its input (nrd_signal): NRD's output against its input.
    std::atomic<bool> rt_gi_mean_out{};
    // I-0132 R11b (R11-PLAN §13; set at startup: no-rt-ser.flag clears it, the test tool): shader execution reordering on the PT level's
    // path programmes (since D-0349's final review M1 the integrator's path_ser alone: RtSerAsked, EncodePath), its dispatches and why it is off once it could not be made (the pixel shaders then).
    std::atomic<bool> rt_ser{true};
    uint64_t RtSerDispatches() const noexcept {return rt_reflect_pass_.PathDispatches();}   // the reordered dispatches: path_ser's, one a frame (D-0349's final review M1: the integrator's own SER)
    uint64_t RtSerWaterDispatches() const noexcept {return rt_reflect_pass_.PathWaterDispatches();}   // I-0149 T8r: path_water_ser's, one a water frame with SER
    int64_t RtSerWaterMakeMicroseconds() const noexcept {return rt_reflect_pass_.PathWaterSerMakeMicroseconds();}   // T8r: its state object's making time (-1 until tried)
    std::string RtPathWaterSerFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_path_water_ser_failure_;}   // T8r: path_water_ser's state object refused (the water's pixel shader then)
    std::string RtSerFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_ser_failure_;}
    // I-0149 T1 (lane B, scene_pass_path.cpp; the PT level's default since D-0349, armed at startup with the rays): the PT level's integrator
    // (rt_path.hlsli) in place of the sun's pass, `pt`, the GI's passes and trace_hit on the frames it serves (RtPathFrame; the PT level's
    // other frames drawn as the RT level's); its flags
    // (kRtPath*), its frames, the frames it was asked and not drawn, its dispatches through SER, why it stopped (empty while it works).
    std::atomic<bool> rt_path{};std::atomic<uint32_t> rt_path_flags{};
    uint64_t RtPathFrames() const noexcept {return rt_path_frames_.load(std::memory_order_relaxed);}
    uint64_t RtPathMediumFrames() const noexcept {return rt_path_medium_frames_.load(std::memory_order_relaxed);}   // I-0149 T7a (native_rt_path_state's medium_frames)
    uint64_t RtPathMediumRefused() const noexcept {return rt_path_medium_refused_.load(std::memory_order_relaxed);}   // (its medium_refused)
    uint64_t RtPathMediumWaterFrames() const noexcept {return rt_path_medium_water_frames_.load(std::memory_order_relaxed);}   // I-0149 T7d (its medium_water_frames)
    uint64_t RtPathMediumWaterRefused() const noexcept {return rt_path_medium_water_refused_.load(std::memory_order_relaxed);}   // (its medium_water_refused)
    uint64_t RtPathMissed() const noexcept {return rt_path_missed_.load(std::memory_order_relaxed);}
    uint64_t RtPathDispatches() const noexcept {return rt_reflect_pass_.PathDispatches();}
    std::string RtPathFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_path_failure_;}
    // I-0149 T5 (lane B, scene_pass_path.cpp; DESIGN §6.1; on by default since D-0341, no-rt-effects.flag a bounded run's way back): the effect
    // cards (effect_cards.h), at both levels; their counters as of the last frame that built them (under effects_lock_).
    std::atomic<bool> rt_effects{},rt_effects_witness{};   // rt_effects_witness: the rays draw the cards' light alone (rt-effects-witness.flag, a bounded run's)
    EffectCards::Stats RtEffectsStats() const {const std::lock_guard hold(effects_lock_);return effect_cards_stats_;}
    std::string RtPathSerFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_path_ser_failure_;}   // path_ser's state object refused (the pixel shader then)
    int64_t RtPathSerMakeMicroseconds() const noexcept {return rt_reflect_pass_.PathSerMakeMicroseconds();}
    // I-0149 T2: the frames at the PT level it left to the RT level (D-0349), by reason (RtPathFrame): RR not denoising, no traced sun, GB1.z on the sun,
    // the collect's forecast off (D-0349's final review M5: the frame's forward rows kept their fills, NativeModelFrameInput::path_forecast).
    uint64_t RtPathLeft(int reason) const noexcept {return reason>=0 && reason<5?rt_path_left_[reason].load(std::memory_order_relaxed):0;}
    // I-0149 T4a (DESIGN §5.1 item 1): the water's refraction t55 traced on the integrator's frames (RtPathWaterFrame, EncodeRtPathWater): its
    // frames, the frames asked and not drawn (the copy back skipped: DS3's own C1), why it stopped (empty while it works; the integrator goes on).
    uint64_t RtPathWaterFrames() const noexcept {return rt_path_water_frames_.load(std::memory_order_relaxed);}
    uint64_t RtPathWaterMissed() const noexcept {return rt_path_water_missed_.load(std::memory_order_relaxed);}
    std::string RtPathWaterFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_path_water_failure_;}
    // I-0149 T8b (the caustics on): the frames the photons ran, and why they stopped (empty while they run).
    uint64_t RtPathCausticsFrames() const noexcept {return rt_path_caustics_frames_.load(std::memory_order_relaxed);}
    uint64_t RtPathCausticsLocalLowFrames() const noexcept {return rt_path_caustics_local_low_frames_.load(std::memory_order_relaxed);}   // T8b: frames whose local family ran with rt-path-caustics-local-low.flag's bit
    uint64_t RtPathCausticsSkipped() const noexcept {return rt_path_caustics_skipped_.load(std::memory_order_relaxed);}   // T8b step 4: frames with no water slice
    std::string RtPathCausticsFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_path_caustics_failure_;}
    uint32_t RtPathCausticsDumps() const noexcept {return rt_path_caustics_dumped_.load(std::memory_order_relaxed);}   // T8b « Next » 7: the history dumps written
    uint32_t RtPathWaterIdentityDumps() const noexcept {return rt_path_water_identity_drawn_.load(std::memory_order_relaxed);}   // T8r: rt-path-water-identity's pairs drawn (their files: a readback that fails is dropped, the analyser counts the files)
    std::string RtPathWaterIdentityRefused() const {const std::lock_guard hold(rt_view_lock_);return rt_path_water_identity_refused_;}   // T8r: empty unless the tool refused
    uint64_t RtPathWaterHiddenFrames() const noexcept {return rt_path_water_hidden_frames_.load(std::memory_order_relaxed);}   // « Next » 7's diagnostic: frames the water was hidden on
    uint64_t RtPathWaterWordsFrames() const noexcept {return rt_path_water_words_frames_.load(std::memory_order_relaxed);}   // « Next » 7: frames whose water rows took rt_path_water_words (the integrator's, and T8t's RT level's with the new water, D-0369's default; level_frames, RtWaterLevelFrames, counts the RT level's path_water draws, not these)
    // I-0149 T8s (the water's surface at the PT level): integrator frames whose surface rows took the surface's patches (rt_path_water_words' kRtWaterSurface with path_water traced), those that asked for it but had
    // path_water not trace (the Fresnel's zero patch alone: DS3's C1, no reflection, the review's M1), the frames the RT level's t54 pass was skipped on, and the caustics' frames the sun's family was not cast on
    uint64_t RtPathWaterSurfaceFrames() const noexcept {return rt_path_water_surface_frames_.load(std::memory_order_relaxed);}
    uint64_t RtPathWaterSurfaceRefusedFrames() const noexcept {return rt_path_water_surface_refused_frames_.load(std::memory_order_relaxed);}
    uint64_t RtWaterSkippedFrames() const noexcept {return rt_water_skipped_frames_.load(std::memory_order_relaxed);}
    // I-0149 T8v (RESULT-19): the main view's frames with path_water's layer on (rt_path_water_now_) and the surface's frame predicate false, by its first failed term (the session's: the surface word off, a share variant or the baked ambient; the eye under the plane; another: the RT level's frame not armed, whose path_water draw is then refused)
    uint64_t RtPathWaterSurfaceSessionOff() const noexcept {return rt_path_water_surface_session_off_.load(std::memory_order_relaxed);}
    uint64_t RtPathWaterSurfaceBelow() const noexcept {return rt_path_water_surface_below_.load(std::memory_order_relaxed);}
    uint64_t RtPathWaterSurfaceOther() const noexcept {return rt_path_water_surface_other_.load(std::memory_order_relaxed);}
    uint64_t RtWaterLevelFrames() const noexcept {return rt_water_level_frames_.load(std::memory_order_relaxed);}   // I-0149 T8t: RT-level frames path_water drew (the new water at the RT level)
    uint64_t RtPathCausticsSunSkipped() const noexcept {return rt_path_caustics_sun_skipped_.load(std::memory_order_relaxed);}
    // I-0149 T4b (DESIGN §5.1 item 2): the glass's reflection t44 (RtPathGlassFrame, EncodeRtPathGlass). RtGlassTarget: the target the main view's
    // glass rows bind (RGBA16F at the render extent, PIXEL_SHADER_RESOURCE at rest), made at the collect's first glass admission (`make`) while
    // the integrator is asked (rt_path), the dielectrics not taken off and the layer not failed; none before (the rows bind SYSTEX_ZERO), another at
    // a new render extent (the earlier one tracked by RtPathGlassFrame while rows read it). Off the render thread. Its frames traced, its clears, the frames asked and not
    // drawn, why it stopped (empty while it works; the integrator goes on).
    Microsoft::WRL::ComPtr<ID3D12Resource> RtGlassTarget(bool make);
    uint64_t RtPathGlassFrames() const noexcept {return rt_path_glass_frames_.load(std::memory_order_relaxed);}
    uint64_t RtPathGlassCleared() const noexcept {return rt_path_glass_cleared_.load(std::memory_order_relaxed);}
    uint64_t RtPathGlassMissed() const noexcept {return rt_path_glass_missed_.load(std::memory_order_relaxed);}
    std::string RtPathGlassFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_path_glass_failure_;}
    // I-0149 T4c (t4/PLAN-T4C.md step 3): the crystals' refraction t45 (RtPathCrystalFrame, EncodeRtPathCrystal). RtCrystalTarget: the target
    // the main view's crystal rows bind at t45 in the scene copy's place (the copy's format, at the render extent, PIXEL_SHADER_RESOURCE at rest),
    // made at the collect's first crystal admission (`make`) under glass's conditions; none before or once the layer is off (the rows bind the
    // copy), another at a new render extent. Off the render thread. Its frames traced, the frames it was copied (whether traced or not) and
    // cleared, the frames asked and not drawn, why it stopped (empty while it works; the integrator goes on).
    Microsoft::WRL::ComPtr<ID3D12Resource> RtCrystalTarget(bool make);
    // Step 3's review L1: the crystals' floor, read by the main collect before its record epochs (NativeModelFrameInput::crystal_floor): the
    // number of the current target (the targets numbered in the order made; whatever its extent), else the number the next one made will
    // have: a lower bound of the oldest RtCrystalTarget can still give. No crystal row of that collect, nor of a later one, binds a target numbered below it. Off the render thread.
    uint64_t RtCrystalFloor();
    uint64_t ShareNoSunFrames() const noexcept {return share_no_sun_frames_.load(std::memory_order_relaxed);}   // I-0144 RESULT-41: the main-view frames share bit 67108864 skipped the directional pass
    // T4c's step review H1: the dielectrics asked (the integrator armed, not rt-path-no-dielectric): the glass's record bit (RT_RECORD_DIELECTRIC,
    // read by path_glass alone, an integrator frame's), at both levels.
    bool RtDielectricsAsked() const noexcept {return rt_path.load(std::memory_order_relaxed) && !(rt_path_flags.load(std::memory_order_relaxed)&kRtPathNoDielectric);}
    // D-0349's final review H1: the two targets (t44's glass reflection, t45's crystal refraction) at the PT setting alone (live): RtGlassTarget
    // and RtCrystalTarget make or give none elsewhere and RtPathGlassFrame, RtPathCrystalFrame drop theirs, so that at the RT setting the glass
    // and crystal rows bind SYSTEX_ZERO and the scene copy as before T4 (no target made, held, cleared or copied). The main collect's
    // record epochs carry it (NativeRecordEpochs::dielectrics): a switch re-admits the glass and crystal rows at the next collect, whose
    // bindings then follow (the second step review's H1: a live RT to PT switch must not leave them on SYSTEX_ZERO and the copy).
    bool RtDielectricTargets() const noexcept {return rt_pt.load(std::memory_order_relaxed) && RtDielectricsAsked();}
    // Step 3's fixes' review L2: the crystals' layers working (asked, and neither the crystals' t45 nor the glass's t44 failed): the collect
    // gives the crystals their material record only then. D-0349's final review H1 and its fixes' step review M-1: at the PT setting alone
    // (RtDielectricTargets: the RT setting builds no crystal material, as before T4c); a crystal-bearing material set made at the other
    // setting is made again at the next walk (12's NativeRtMaterialEntry::crystal_layers: no 600-walk lag at a live switch); the rays read
    // the record on the integrator's frames alone (rt_reflect.hlsl's TraceSurface: the PT setting's frames drawn as the RT level's read
    // a crystal as no material, as before T4c; the path builds run on the integrator's).
    bool RtCrystalLayers() const noexcept {return RtDielectricTargets() && !rt_path_crystal_failed_.load(std::memory_order_relaxed) && !rt_path_glass_failed_.load(std::memory_order_relaxed);}
    uint64_t RtPathCrystalFrames() const noexcept {return rt_path_crystal_frames_.load(std::memory_order_relaxed);}
    uint64_t RtPathCrystalCopied() const noexcept {return rt_path_crystal_copied_.load(std::memory_order_relaxed);}
    uint64_t RtPathCrystalCleared() const noexcept {return rt_path_crystal_cleared_.load(std::memory_order_relaxed);}
    uint64_t RtPathCrystalMissed() const noexcept {return rt_path_crystal_missed_.load(std::memory_order_relaxed);}
    std::string RtPathCrystalFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_path_crystal_failure_;}
    // I-0149 T2 (H2's interior views): the bias check's restarts by their first reason (0 its target made, 1 the camera, 2 a frame gap, 3 the
    // estimator's key) and 4 its frames (the journal's native_rt_gi_mean_state).
    uint64_t RtGiMeanRestarts(int i) const noexcept {return i>=0 && i<5?rt_gi_mean_restarts_[i].load(std::memory_order_relaxed):0;}
    uint64_t RtGiFrames() const noexcept {return rt_gi_frames_.load(std::memory_order_relaxed);}
    uint64_t RtGiMissed() const noexcept {return rt_gi_missed_.load(std::memory_order_relaxed);}   // GI frames that added no bounce (no inputs, an NRD or GI failure)
    std::string RtGiFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_gi_failure_;}   // empty while it works
    // I-0126 R7c: the GI frames NRD denoised (RR off), and why NRD is off once it failed (empty while it works).
    uint64_t RtNrdFrames() const noexcept {return rt_nrd_frames_.load(std::memory_order_relaxed);}
    uint64_t RtNrdMissed() const noexcept {return rt_nrd_missed_.load(std::memory_order_relaxed);}   // traced RR-off frames NRD did not serve
    std::atomic<bool> rt_nrd_off{};   // NRD latched off for the session (the render thread sets it; the collect reads it: the fixes' step review L-d)
    std::string RtNrdFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_nrd_failure_;}
    // I-0126 R7b (R7-PLAN §3): the radiance cache (RtReflections::EncodeCache) on the GI frames, its update and resolve before the
    // reflections, so the frame's hits (the reflections', the water's, the GI's) take their ambient from it; set at startup with the
    // GI unless no-rt-cache.flag (a diagnostic: the hits get no ambient; I-0132 R11d, D-0262: R7a's baked ambient removed). A failure turns
    // the cache off for the session (the GI goes on with no ambient at its hits).
    std::atomic<bool> rt_cache{};
    uint64_t RtCacheFrames() const noexcept {return rt_cache_frames_.load(std::memory_order_relaxed);}
    std::string RtCacheFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_cache_failure_;}   // empty while it works
    std::atomic<bool> rt_sky_witness{};   // I-0125 R6d: rt-sky-witness.flag (kRtReflectSkyWitness), a diagnostic; I-0144 tranche 2 step 4 (a diagnostic, off by default): it now also colours the GI's diffuse rays' misses and the probes' (one class a channel); a bounded run alone; on such a frame the probes' results are the unit class colours (twice the GI's 0.5) or black where their rays hit, and they are still delivered: the forward rows (characters, props) and the effects take those colours as their ambient
    // I-0129 R9a (R9-PLAN §2): the traced probes (RtReflections::EncodeProbes) on the main view's traced frames with requests, after the
    // cache (their hits' ambient from it on a GI frame); set at startup with the rays unless no-rt-probes.flag. A failure turns them
    // off for the session (the forward rows and the effects keep DS3's baked probes).
    std::atomic<bool> rt_probes{};
    uint64_t RtProbeFrames() const noexcept {return rt_probe_frames_.load(std::memory_order_relaxed);}
    // I-0144 tranche 2 step 4 (a diagnostic, off by default): the last witness frame's probe groups, the mean over the groups with a counted ray (each equally weighted) of each group's share of
    // counted rays (hits included) that composed the sky, met no candidate, met no usable layer, and those shares' least and most (taken once by the journal's row).
    struct RtSkyWitnessProbes {uint32_t groups{};double composed{},no_candidate{},no_layer{};float lo[3]{},hi[3]{};double weighted[3]{};uint64_t rays{};double dir[3][3]{};bool has_dir[3]{};bool fresh{};double back_alpha{};};   // I-0144 5e's hit witness: `back_alpha` the rays that met an alpha-tested slice's back (a share of `no_layer`'s, the back faces'), the groups' mean   // `dir`: each class's mean direction (Y up), `has_dir` false for a class with no ray; `weighted`: the shares weighted by each group's counted rays; `rays` their total; `fresh` cleared when taken (a row prints a result once)
    bool TakeRtSkyWitnessProbes(RtSkyWitnessProbes& out) {const std::lock_guard hold(rt_sky_witness_probes_lock_);if(!rt_sky_witness_probes_.fresh)return false;out=rt_sky_witness_probes_;rt_sky_witness_probes_.fresh=false;return true;}
    std::string RtProbeFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_probe_failure_;}   // empty while it works
    uint64_t RtWaterFrames() const noexcept {return rt_water_frames_.load(std::memory_order_relaxed);}
    // I-0144 RESULT-34 (D-0361): the frames that latched the built-in sets' rule for the hits (a frame with no hit pass counted too), the last pair (FC_Mult.z, FC_Add.z).
    uint64_t RtHitBuiltInFrames() const noexcept {return rt_hit_builtin_frames_.load(std::memory_order_relaxed);}
    std::array<float,2> RtHitClass0Last() const noexcept {const uint64_t bits=rt_hit_class0_last_.load(std::memory_order_relaxed);std::array<float,2> pair{};
        const uint32_t lo=uint32_t(bits),hi=uint32_t(bits>>32);std::memcpy(&pair[0],&lo,4);std::memcpy(&pair[1],&hi,4);return pair;}
    ID3D12Resource* RtWaterDrawn() const noexcept {return rt_water_drawn_.load(std::memory_order_acquire);}
    std::string RtWaterFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_water_failure_;}   // empty while it works
    bool RtLightsVariantRefused() const noexcept {return rt_lights_pass_.VariantRefused();}   // I-0148 H1 (the sixth step review's L2)
    bool RtNrdFlatNearRefused() const noexcept {return rt_reflect_pass_.NrdFlatNearRefused();}   // I-0148 (the final review's M1)
    bool RtProbeInsideRefused() const noexcept {return rt_reflect_pass_.ProbeInsideRefused();}
    int32_t RtNrdFlatNearRefusal() const noexcept {return rt_reflect_pass_.NrdFlatNearRefusal();}   // the HRESULT (the ninth step review's M1)
    int32_t RtProbeInsideRefusal() const noexcept {return rt_reflect_pass_.ProbeInsideRefusal();}
    bool RtPtRefused() const noexcept {return rt_lights_pass_.PtRefused();}   // its pipeline refused (the fixes' review L-a)
    // I-0123 RR-a (set at startup with the rays' scene unless no-rr.flag): DLSS Ray Reconstruction in place of DLSS on the main view's
    // DLSS frames, with its guides from the G-buffer (RrGuides) and the colour before the transparent rows; a failure to make them,
    // or RR's refusal, turns it off for the session (DLSS Super Resolution from the next frame).
    std::atomic<bool> rr{};
    std::string RtLightsFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_lights_failure_;}   // empty while it works
    uint64_t RtLightsMissed() const noexcept {return rt_lights_missed_.load(std::memory_order_relaxed);}   // frames whose list was not drawn
    RtViewTotals RtViewSamples() const {const std::lock_guard hold(rt_view_lock_);return rt_view_totals_;}
    // I-0141 tranche 31 (share bit 8192, test tooling): a census's result, read back (its epoch, the frame's serial, the traced sun and
    // the Angle it used, the stride and extent, why none was taken when `status` is not empty, its words, and the model object of each
    // instance id below kRtCensusInstances, 0 where not set). RtCensusReady: the count of results stored (a change: some to take).
    // RtCensusTake: every result stored since the last take, in the order stored (a failure at recording, a census's words at its
    // slot's completion: by epoch only within each; the reader keys them by epoch), and `dropped` the results dropped past 64 since.
    // RtCensusFailed: a census not taken stores its result (any thread); it also closes rt_census_open_ (the census handed to this
    // frame), which ExecuteFrame reports if the frame throws before its census's completion is held (the run then ends: the engine
    // thread logs the results it holds before its refusal).
    struct RtCensusResult {uint32_t epoch{};uint64_t serial{};std::array<float,4> sun{},alt{};uint32_t stride{},width{},height{},occluders{};std::string status;
        std::vector<uint32_t> words;std::vector<uintptr_t> models;};
    uint32_t RtCensusReady() const noexcept {return rt_census_ready_.load(std::memory_order_acquire);}
    std::vector<RtCensusResult> RtCensusTake(uint32_t& dropped) {const std::lock_guard hold(rt_view_lock_);std::vector<RtCensusResult> taken;taken.swap(rt_census_results_);
        dropped=std::exchange(rt_census_dropped_,0u);return taken;}
    std::string RtViewFailure() const {const std::lock_guard hold(rt_view_lock_);return rt_view_failure_;}   // empty while it works
    RtSkinCounters RtSkinTotals() const noexcept {return {rt_skin_instances_.load(std::memory_order_relaxed),rt_skin_builds_.load(std::memory_order_relaxed),
        rt_skin_refits_.load(std::memory_order_relaxed),rt_skin_vertices_.load(std::memory_order_relaxed),rt_skin_failed_.load(std::memory_order_relaxed),rt_skin_bytes_.load(std::memory_order_relaxed),
        rt_skin_winds_.load(std::memory_order_relaxed),rt_skin_wind_vertices_.load(std::memory_order_relaxed),
        rt_skin_displaced_.load(std::memory_order_relaxed),rt_skin_displaced_vertices_.load(std::memory_order_relaxed),rt_skin_refused_.load(std::memory_order_relaxed)};}   // T6: the winds since the start; I-0149 T8v: the displaced
    std::string LightGridFailure() const;
    // The decals' seven targets: SpecularAcc (R11G11B10), GB1, GB2, GB3, GB4, GB5, GB0 (the original's order, Decal7).
    static const std::array<DXGI_FORMAT,7>& DecalTargetFormats() noexcept;
    // DECALS-PAINT-READY rung 1 (D2): a struck character's paint target, made off the render thread (the collect's): the diffuse
    // R8G8B8A8_UNORM_SRGB and specular R8G8B8A8_UNORM textures (GXPaintRenderTarget 4CFB0's 0x1D and 0x1C), size x size, render
    // targets left PIXEL_SHADER_RESOURCE, their RTVs in the target's own heap. The caller makes the shader views.
    std::shared_ptr<NativePaintTarget> MakePaintTarget(uint32_t size);
    static constexpr std::array<DXGI_FORMAT,2> paint_formats{DXGI_FORMAT_R8G8B8A8_UNORM_SRGB,DXGI_FORMAT_R8G8B8A8_UNORM};
    // WATER-TESS-WAVE1-READY WT-2: the readable depth the water rows sample (t56 g_DepthTexture), the depth's R32G8X24 copy at the
    // presentation size (pixel-shader resource between frames, read through its R32 plane), made on first request off the render
    // thread; the main view copies the depth into it before the WatDpt rows.
    Microsoft::WRL::ComPtr<ID3D12Resource> WaterDepthCopy();
    // W3 (GAMMA-COLOUR-PATH-READY 3.1, 3.5): the original's gamma pass. With a source set before the first frame (the
    // pinned shaders read from the image), the world and startup frames draw into the stage's intermediate and the pass
    // draws it into the back buffer through the frame's curve (NativeFrameJob::display_curve); without one (tests,
    // no-gamma.flag, a failed admission) or when the stage fails to open, the frames draw straight into the back buffer.
    void SetDisplaySource(DisplayBlobs blobs){if(open_)throw std::logic_error("display source after start");display_blobs_=std::move(blobs);}
    bool DisplayOpen() const noexcept {return display_open_.load();}
    uint64_t DisplayUploads() const noexcept {return display_.Uploads();}
    uint64_t DisplayPasses() const noexcept {return display_.Passes();}
    // I-0132 R12a: the native overlay above the game's UI (our pages): the engine thread's latest frame (null: none), drawn by the
    // recording thread after the UI and before the gamma pass in the startup and world frames; its counts taken and reset.
    void SetOverlay(std::shared_ptr<const overlay::Frame> frame){overlay_.Set(std::move(frame));}
    // I-0132 R12e: the screen layer, in the startup frames only, after the game's UI and before the overlay, with a screen blend (the
    // title screen's embers and smoke: an underlay before the UI showed nothing in r12e-film3: the title movie read as opaque); an overlay failure stops it too, its own
    // failure (screen_layer_failed_) only itself.
    void SetScreenLayer(std::shared_ptr<const overlay::Frame> frame){screen_layer_.Set(std::move(frame));}
    // R12e (Thomas, 2026-11-12 02:14): the tint layer, a multiply blend after the game's UI and before the screen layer (DS3's logo tinted
    // orange), in the startup frames only; its failure the screen layer's latch.
    void SetTintLayer(std::shared_ptr<const overlay::Frame> frame){tint_layer_.Set(std::move(frame));}
    OverlayPass::Counts TakeScreenLayerCounts() noexcept {return screen_layer_.TakeCounts();}
    OverlayPass::Counts TakeTintLayerCounts() noexcept {return tint_layer_.TakeCounts();}
    OverlayPass::Counts TakeOverlayCounts() noexcept {return overlay_.TakeCounts();}
    // The last failure of the overlay, the screen layer or the tint layer (« screen » or « tint » named; empty while none), read by the
    // engine thread's row.
    std::string OverlayFailure() const {std::lock_guard guard(overlay_failure_lock_);return overlay_failure_;}
    uint64_t GlowPasses() const noexcept {return glow_.Passes();}
    uint64_t GlowFrames() const noexcept {return glow_.Frames();}
    uint64_t TaaFrames() const noexcept {return taa_.Frames();}   // I-0132 R11j
    uint64_t TaaResets() const noexcept {return taa_.Resets();}
    bool TaaFailed() const noexcept {return taa_failed_.load();}   // latched for the session (the engine thread then stops the jitter)
    // I-0140 tranche 40 (D-0305): the menu views' TAA latched off for the session (the engine thread then stops their jitter).
    bool MenuTaaFailed() const noexcept {return menu_taa_failed_.load();}
    bool GlowFailed() const noexcept {return glow_failed_.load();}
    uint64_t TonemapFrames() const noexcept {return post_tone_.Frames();}   // I-0138 tranche 1: our pass
    // I-0132 R11h: the automatic exposure's frames, its last reading (eight frames late) and, once it failed, why.
    uint64_t AutoExposureFrames() const noexcept {return auto_exposure_.Frames();}
    AutoExposureReading AutoExposure() const {const std::lock_guard hold(auto_exposure_lock_);return auto_exposure_reading_;}
    std::string AutoExposureFailure() const {if(!auto_exposure_failed_.load())return {};const std::lock_guard hold(auto_exposure_lock_);return auto_exposure_failure_;}   // the step review's L4
    bool TonemapFailed() const noexcept {return tonemap_failed_.load();}
    const std::string& TonemapFailure() const noexcept {return tonemap_failure_;}   // read once TonemapFailed() is true
    uint64_t MotionBlurFrames() const noexcept {return motionblur_stage_.Frames();}   // W10 MB-4
    bool MotionBlurFailed() const noexcept {return motionblur_failed_.load();}
    const std::string& MotionBlurFailure() const noexcept {return motionblur_failure_;}   // read once MotionBlurFailed() is true
    uint64_t GradingFrames() const noexcept {return post_tone_.LutFrames();}   // W10 GR; I-0138 tranche 1: our pass's LUT draws
    bool GradingFailed() const noexcept {return grading_failed_.load();}
    const std::string& GradingFailure() const noexcept {return grading_failure_;}   // read once GradingFailed() is true
    // I-0144 12.1 suite 10 (the LUT blend, off with no-grading-lut-blend.flag): the blended volumes made, and the blend's pipeline failure (the frames then keep the copy).
    uint64_t GradingBlends() const noexcept {return post_tone_.LutBlends();}
    bool GradingBlendFailed() const noexcept {return grading_blend_failed_.load();}
    const std::string& GradingBlendFailure() const noexcept {return grading_blend_failure_;}   // read once GradingBlendFailed() is true
    uint64_t MaskTargetBytes() const noexcept {return mask_target_bytes_.load();}   // I-0126 R7c (D-0251): 0 while the stage is closed
    bool MaskFailed() const noexcept {return mask_failed_.load();}
    const std::string& MaskFailure() const noexcept {return mask_failure_;}   // read once MaskFailed() is true
    const std::string& GlowFailure() const noexcept {return glow_failure_;}   // read once GlowFailed() is true
    // FFX-DRAW N6: the effect stage's counters (draws, skipped, pipelines made and refused, textures bound and missing) and its last
    // refusal, as one JSON object (any thread).
    std::string EffectSummary() const;
    EffectMeasureWindow TakeEffectMeasure();   // I-0127: the window since the last call, reset
    EffectScanWindow TakeEffectScan();   // I-0113 tranche 29: the scans since the last call (at most kEffectScanRows rows kept), reset
    // I-0128 R8a (rt-gpu-measure.flag, set at startup): the main view's frame and its traced passes timed on the GPU (GpuZoneTimer);
    // TakeRtGpuMeasure the window since the last call, reset.
    std::atomic<bool> rt_gpu_measure{};
    GpuZoneWindow TakeRtGpuMeasure(){return rt_gpu_.Take();}
    bool DisplayFailed() const noexcept {return display_failed_.load();}   // the reason is in DisplayFailure() once this is true
    const std::string& DisplayFailure() const noexcept {return display_failure_;}
    // cR2: returns the admitted build (the frame job of this serial draws it).
    std::shared_ptr<const PrimitivePass> AdmitPrimitiveWork(const frame::PrimitiveWorkPacket& input);
    std::shared_ptr<const PrimitivePass> AdmitPrimitiveWork(frame::PrimitiveWorkPacket&& input);   // the same; the packet's payloads move into the build
    void WithdrawPrimitiveWork(uint64_t generation);
    // Engine thread: an admitted build is current (a world frame without a UI build is then refused, as before cR2).
    bool PrimitiveBuildCurrent() const noexcept {return primitives_ && primitives_->Packet();}
    bool Faulted() const noexcept {return faulted_;}
    void Resize(uint32_t width,uint32_t height);
    // I-0076: the presentation and its size-dependent targets at a new output extent, between frames (nothing recording): the
    // current UI build, made for the old extent, is withdrawn first (the next frame admits its own).
    void ResizePresentation(uint32_t width,uint32_t height);
    // I-0076 (the role of the original's GX display, DS3 FUN_14000B540 / FUN_14000B590 / FUN_140009EA0; ER 1419EF6E0): the
    // swap chain's full-screen state; a full-screen toggle (SetFullscreenState(!current, no output), then the buffers at the
    // current size), false when DXGI cannot switch now; a mode request applied in the original's order: leaving full screen,
    // ResizeTarget first; SetFullscreenState(full screen, the containing output) when the state changes; ResizeTarget to the
    // mode (in full screen the output's closest mode); then the buffers at the current size. Between frames, nothing recording.
    // Borderless (ER 140E8B8E0, DS3 screen mode 2): a windowed swap chain whose window (the engine's popup) is placed over the
    // monitor it is on (the containing output's desktop rectangle); the requested size is not used (the output follows the
    // window's client).
    bool PresentationFullscreen() const;
    // I-0101 (STUDY §3; ER FUN_1419ED670, the device frame start): a failed Present other than a lost device completes its
    // frame (both originals ignore every Present failure) and marks the presentation lost, with what the chain and the window
    // were at that moment. The engine thread asks cheaply whether to follow (that mark, or an exclusive full screen DXGI left by
    // itself, a focus loss), then follows between frames: ResizeBuffers at the chain's own size, as ER does before it presents
    // again, and the exclusive state recorded. Empty when nothing was to follow.
    // `failing`: the follows in a row with no successful Present between them (step review M2: a Present that keeps failing is
    // resized at the first three and every 60th, not every frame); `resized` whether this follow resized.
    struct PresentationLoss {HRESULT status{},resize_status{};uint64_t failures{},failing{};bool was_exclusive{},fullscreen{},windowed{},iconic{},foreground{},resized{},stand_in{};
        uint32_t width{},height{},client_width{},client_height{};};
    bool PresentationNeedsFollow() const;
    std::optional<PresentationLoss> FollowPresentation();
    bool TogglePresentationFullscreen();
    void ApplyDisplayMode(bool fullscreen,bool borderless,uint32_t width,uint32_t height);
    void Close();
private:
    FrameReceipt RenderStartupFrame(uint64_t serial,const PrimitivePass* ui,bool initialize_stencil,std::shared_ptr<const void> ui_owner={});
    // I-0074: `input_owner`, when given, owns `input`: the slot holds it, and through it every draw, instead of a copy of
    // each draw's holder (thousands of reference counts taken and dropped a frame, 5 % of the render worker at m45).
    FrameReceipt RenderModels(const NativeModelFrameInput& input,const PrimitivePass* ui,std::shared_ptr<const void> ui_owner,
        const Microsoft::WRL::ComPtr<ID3D12Resource>& scene_copy,const std::wstring& pixel_file,std::shared_ptr<const void> input_owner={});
    // D3D12 phase D cD3 (sheet 4, cD3): one list per frame. The movie, the menu views and the frame record into the slot
    // that is recording (the first of them begins it); only RenderStartupFrame and the frame job submit it.
    FrameSlot& FrameListSlot(uint8_t site);
    // Witness copies of the movie and menu view targets, written when the slot that recorded them is released (G3).
    // pixel_bytes: bytes per texel of the target (4 for the 8-bit views, 8 for the half-float lit HDR); before: its state.
    // tracked false: a surface the frame graph does not know (a stage's own, with its own barriers): the copy is recorded inside
    // the current pass, without a readback pass of its own.
    void RecordPixels(ID3D12GraphicsCommandList* list,FrameSlot& slot,ID3D12Resource* target,D3D12_RESOURCE_STATES after,
        const std::wstring& path,const char* failure,uint32_t pixel_bytes=4,D3D12_RESOURCE_STATES before=D3D12_RESOURCE_STATE_RENDER_TARGET,bool tracked=true);
    // Per-slot readbacks (G1, G2), created on first use at the presentation extent; a slot that samples holds them.
    // I-0111: the back buffer's at the presentation's extent, the velocity's at the render extent.
    struct SlotReadbacks {Microsoft::WRL::ComPtr<ID3D12Resource> backbuffer,velocity,motion;uint32_t width{},height{},velocity_width{},velocity_height{};
        DXGI_FORMAT backbuffer_format{DXGI_FORMAT_R8G8B8A8_UNORM};   // I-0138 tranche 5: the back buffer's format when the slot sampled (four bytes a pixel either way)
        D3D12_PLACED_SUBRESOURCE_FOOTPRINT velocity_footprint{},motion_footprint{};};   // the footprints of these buffers (review)
    std::array<SlotReadbacks,max_frame_slots> slot_readbacks_;
    // cD4: the release-time work of a frame (its slot's last completion): sampled back-buffer hash and file, velocity
    // statistics and picture, diagnostics; the result goes to the channel.
    void CompleteFrame(uint64_t serial,uint64_t ticket,const SlotReadbacks& readbacks,bool pixels,const std::wstring& pixel_file,
        bool velocity,const std::wstring& velocity_file);
    SlotReadbacks& Readbacks(uint32_t slot,bool velocity);
    void TakeReleased(FrameReceipt& receipt,const char* failure);
    mutable std::mutex channel_lock_;          // the witness channel: requests in, completed frames out (X3)
    std::vector<CompletedFrame> completed_;
    std::wstring velocity_request_;
    // Errors of frames released since the frame functions last checked (they throw after their End), and the completed
    // frame of the last release (the receipt of a frame released at its own End carries its results).
    uint32_t released_errors_{};std::string released_diagnostic_;
    CompletedFrame last_completed_;
    void Targets(uint32_t width,uint32_t height);
    void DepthTarget(uint32_t width,uint32_t height,uint8_t initial_stencil);
    void MaterialColorCompositionPipeline();
    void OffscreenCompositionPipeline();
    void NativeModelTargets();
    void PrimitiveDepthTarget(uint32_t width,uint32_t height);
    uint32_t Diagnostics();
    std::string last_diagnostic_; // 1126: first warning/error text of the last Diagnostics() call
public:
    // 1130 witness: CPU milliseconds of the last AdmitPrimitiveWork steps (produce, drain, build, wait, diagnostics). I-0078: read
    // by the thread that admitted (with the render worker, the worker, which hands them to the frame's outcome).
    std::array<float,5> primitive_admission_ms{};
private:
    DeviceQueues gpu_;
    FramePresenter presenter_;
    FrameRing frames_;   // cD1; cD6: the bootstrap sets two slots by default, one under one-frame-slot.flag (SetFrameSlots)
    uint32_t frame_slots_{1};
    uint32_t present_buffers_{2};bool present_waitable_{},present_tearing_{},present_tear_synced_{};
    // cD8. R13 cR3: atomic (the frame adds on the render worker, the owner thread's pacing row takes them).
    std::atomic<double> waitable_wait_ms_{},present_call_ms_{};std::atomic<uint64_t> waitable_timeouts_{};
    bool present_pacing_{true};std::atomic<bool> present_unpaced_{};std::atomic<uint32_t> refresh_hz_{};FramePacer pacer_;   // cR4: the presenting thread (refresh read by the owner)
    // I-0111 tranche 2: the display clock's request, its engagement (written by the engine thread, read by the worker), the screen's
    // period the engine reads every 120th wait, its counts.
    bool display_clock_requested_{};uint32_t display_interval_engine_{},display_checks_{};double display_period_{};
    uint32_t display_interval_job_{};   // the render thread's: the job being run (RunNativeFrameJob sets it)
    uint64_t job_serial_{};             // the render thread's: the world frame's serial (SetJobSerial)
    std::optional<DisplayClock> display_clock_;bool display_was_engaged_{};   // the engine thread's: its owed counts kept across frames
    DisplayClockCounts display_clock_counts_;
    std::mutex present_times_lock_;std::vector<float> present_intervals_;int64_t last_present_{};
    HWND present_window_{};uint64_t presents_{};DisplayRefreshes display_refreshes_;   // cR4 review, I-0097
    HRESULT PresentPaced();   // cR4: pace, Present, record the interval
    bool AdmitPresent(HRESULT status,const char* what);   // I-0101: a lost device throws; another failure marks the presentation lost
    std::atomic<bool> presentation_lost_{};std::atomic<uint64_t> present_failures_{};std::mutex present_failure_lock_;PresentationLoss present_failure_{};
    bool exclusive_{};   // I-0101: the exclusive state the presentation last set or followed (engine thread)
    std::atomic<uint64_t> presents_ok_{};uint64_t follow_ok_seen_{},failing_follows_{};   // I-0101 review M2 (presents_ok_ on the worker)
    // I-0101 review M1: a frame whose latency wait took a count and whose Present failed gives nothing back to the waitable
    // object; the next frame skips its wait once per such count (render thread only).
    // I-0101 review M1, I-0111 tranche 2 (second review M1): the counts failed Presents never gave, consumed by whichever side waits
    // the object for the next frame (the worker, or the engine's display clock).
    std::atomic<uint32_t> latency_debt_{};bool latency_taken_{};
    bool TakeLatencyDebt() noexcept {uint32_t d=latency_debt_.load(std::memory_order_relaxed);
        while(d && !latency_debt_.compare_exchange_weak(d,d-1,std::memory_order_relaxed)){}return d!=0;}
    Microsoft::WRL::ComPtr<ID3D12RootSignature> composition_root_;
    Microsoft::WRL::ComPtr<ID3D12PipelineState> composition_pso_;
    Microsoft::WRL::ComPtr<ID3D12PipelineState> offscreen_composition_pso_;   // composition where scene depth < 1
    // I-0113 tranche 29: a tabled view's background quad into its lit HDR where the scene depth is 1 (before the forward rows), and
    // its composition over every pixel (no depth test), as the original's key 0x1A quad and key 0x39 tone map.
    Microsoft::WRL::ComPtr<ID3D12PipelineState> offscreen_background_pso_,offscreen_composition_full_pso_;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> offscreen_composition_root_;   // I-0113 tranche 27: its SRV table and the tone's root constants
    // Bink movie conversion: root, pipeline, unit quad and the three R8 planes (recreated when the buffer size changes).
    Microsoft::WRL::ComPtr<ID3D12RootSignature> movie_root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> movie_pso_;
    Microsoft::WRL::ComPtr<ID3D12Resource> movie_quad_;std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,3> movie_planes_;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> movie_views_;std::array<uint32_t,4> movie_plane_sizes_{};
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> movie_rtv_;   // the output view, rewritten each frame
    // W5a SW-6a/SW-7c: a D16 depth atlas (resource, its view heap, edge, generation); I-0131 R10a: the paints' occlusion depths only
    // (the cascades' and the local lights' atlases are removed).
    struct DepthAtlas {Microsoft::WRL::ComPtr<ID3D12Resource> resource;Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsv;uint32_t edge{};uint64_t generation{};};
    uint32_t binding_stride_{},rtv_stride_{};
    uint64_t last_serial_{},startup_serial_{};
    std::shared_ptr<PrimitivePass> primitives_;   // cR2 (X1): the current UI build; a frame job holds the one it draws
    Microsoft::WRL::ComPtr<ID3D12Resource> primitive_depth_;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> primitive_dsv_;
    bool primitive_stencil_initialized_{};
    uint64_t primitive_stencil_generation_{};   // cR2: the UI build whose stencil the depth target holds
    // cD3: the admitted build's ingress list waits for the submission of its frame. R13 cR3: atomic (the admission sets it
    // on the owner thread, a frame clears it on the worker; a game-path frame submits every committed ingress list anyway).
    std::atomic<bool> primitive_uploads_pending_{};
    uint64_t primitive_generation_{},primitive_texture_generation_{};
    bool open_{};
    std::atomic<bool> faulted_{};   // R13 cR2 (X7): set by the frame (the worker after cR3), read by the admission
    std::atomic<DWORD> render_thread_{};   // R13 cR3: SetRenderThread
    void RequireThread(bool worker,const char* what) const;
    // R13 cR2 (X7): the serials the frame writes, as the engine thread's admission reads them (published at each write).
    std::atomic<uint64_t> mirror_startup_serial_{};
    void PublishSerials() noexcept {mirror_startup_serial_.store(startup_serial_,std::memory_order_release);}
    // 1049 native deferred lighting (NativeLightingInput): genuine programmes,
    // owned targets {diffuse acc, specular acc, albedo-lit, lit HDR}, neutral
    // 1x1 {white, black}, persistent constant blocks (bounded dynamic indexing).
    void NativeLightingResources(const NativeLightingInput& input);
    // I-0131 R10a: DS3's local-light batches, all unshadowed, into the accumulation pair (the frames the native lights pass does not draw).
    void EncodeNativePointLights(ID3D12GraphicsCommandList* list,const NativeLightingInput& input,const D3D12_RECT& screen);
    // mask: the main view's shadow mask input when it is drawn this frame (D-0180): the shadow mask t32 (t33 is always the neutral white).
    void EncodeNativeLighting(ID3D12GraphicsCommandList* list,const NativeLightingInput& input,
        const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor,const NativeShadowMaskInput* mask=nullptr,const NativeModelFrameInput* sun=nullptr);
    // I-0140 tranche 31 (D-0303): a Player menu view's self-shadow mask (its context's), in place of the mask stage's: with `sun` (the
    // view traced this frame: its top level menu_rt_scene_) the traced sun's two draws into it (cleared white if they fail), its
    // views' t32 naming it (BindSelfShadowViews, before the graph); without `sun`, on a frame whose views name the mask
    // (SelfMaskBound: held, or a refused rewrite away from it; the graph declared it) the mask cleared white; else no pass. Entered as EncodeNativeShadowMask is (the depth plane
    // readable, the stencil plane writable). I-0140 tranche 35: on a traced frame whose `sun` names blur passes (SelfShadowBlurPasses),
    // the trace written into the target the parity names, then the original's blur passes alternating between the blur target and
    // the mask, the last into the mask (each its own graph pass); a pass that fails leaves the mask cleared white, as a failed trace.
    void EncodeNativeSelfShadow(ID3D12GraphicsCommandList* list,const NativeModelFrameInput* sun,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor);
    // The blur passes a traced frame takes (0: none, or no blur target or views yet): the frame's, at most kMenuShadowBlurPassesMax.
    uint32_t SelfShadowBlurPasses(const NativeModelFrameInput& sun) const noexcept {
        return view_->self_blur && view_->self_blur_view!=BindlessIndices::none && view_->self_mask_view!=BindlessIndices::none && std::isfinite(sun.self_shadow_blur_scale) && sun.self_shadow_blur_scale>0.f?
            std::min(sun.self_shadow_blur_passes,kMenuShadowBlurPassesMax):0u;}
    void BindSelfShadowViews(bool traced);   // the view's t32 before its graph is declared (self_traced_now_ the frame's trace)
    bool self_traced_now_{};
    uint32_t self_blur_passes_now_{};   // I-0140 t35: the traced frame's blur passes (RenderNativeOffscreen, before its graph)
    // Its view's skinning, material records and top level on the frame's list (false: none this view, a view past the frame's
    // kMenuRtSlots pairs or a failure).
    bool EncodeMenuRtScene(ID3D12GraphicsCommandList* list,const NativeRtSceneInput& input,float time);   // I-0149 T8v: `time` the frame's FC_GlobalTime (the worms' displacement)
    void MakeSelfShadowMask(BindlessHeap& heap);   // the context's mask, its blur target and the three bindless views (throws)
    void FailMenuShadow(const char* why) noexcept;
    // The step review of the fixes (M1): the context's t32 keeps naming its mask for kSelfMaskHold frames after its last trace, the
    // mask cleared white on its untraced frames, so views of one context that are traced and not in one frame, or a short gap, do
    // not rewrite its views (a fresh shader-visible heap each) every frame; past it, or once the menu self-shadow failed, t32 goes back
    // to the neutral white once (a refused rewrite keeps the mask, cleared white, on that mirror).
    static constexpr uint64_t kSelfMaskHold=120;
    // SelfMaskBound: the image last bound into the context's views is its mask; once BindSelfShadowViews ran for the frame, what its
    // published views name (the passes' t32 and the view's graph read it, the last step review's L2).
    bool SelfMaskBound() const noexcept {return view_->self_mask && view_->self_bound_mask==view_->self_mask.Get();}
    bool SelfMaskHeld() const noexcept {return SelfMaskBound() && frames_.Numbered()<view_->self_traced_frame+kSelfMaskHold;}
    void TickMenuRtMaterials(ID3D12GraphicsCommandList* list);   // the menu tables' sweep on a frame no view took them (step review M2)
    // D-0180: the mask (t32) of the mask stage, written with GXRend_CompositeShadowMask; the lighting views name it once per
    // {view heap, view generation, stage target generation} (mask_views_), the neutral white otherwise (t33 always, I-0126 R7c).
    void EncodeNativeShadowMask(ID3D12GraphicsCommandList* list,const NativeShadowMaskInput& mask,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor,
        const NativeModelFrameInput* sun=nullptr,bool gi=false);
    void BindNativeMaskViews(bool stage,bool gi);void SyncNativeMaskViews(bool stage,bool gi);   // I-0126 R7a: gi, pass 0's GB4 the neutral black
    // RefreshLightViews copies the mirror's fixed part into a fresh shader-visible heap (the former retired by ticket) and keeps the
    // key of the mask views that named the former heap.
    void RefreshLightViews();
    // I-0144 tranche 1: the shader-visible lighting heap's size (one more for the occlusion term's view with light_ao_slot), and the
    // term's view copied from the mirror into `to` (nothing without the slot).
    uint32_t LightViewCount() const noexcept;void CopyLightAoView(ID3D12DescriptorHeap* to);
    // The two GXRend_CompositeShadowMask draws into the mask (a render target; the caller's transitions and graph pass), t33 the
    // occlusion term's view (`term`) or the neutral white; FC_Mult.z, FC_Add.z overridden on the class-0 draw when `sun_unmasked`.
    void EncodeMaskComposite(ID3D12GraphicsCommandList* list,const NativeShadowMaskInput& mask,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor,
        bool sun_unmasked,bool term);
    // I-0144 tranche 1: the occlusion's two passes (EncodeNativeShadowMask, before the composite): `traced` the sun's rays drew this
    // frame (the same conditions), else the term cleared white.
    void EncodeRtAo(ID3D12GraphicsCommandList* list,const NativeModelFrameInput& frame,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor,bool traced);
    Microsoft::WRL::ComPtr<ID3D12PipelineState> native_mask_pso_,native_sun_shadowed_pso_;
    // I-0144 RESULT-31 (D-0358): the world's far-pixel fill, the original's OutputColor as its own pass (shaders/background_fill.hlsl),
    // drawn after the composite on the main view's frames whose collect made it (NativeLightingInput::background_fill): the read-only
    // depth view, LESS_EQUAL at z 1, RGBA into the lit HDR; counted (BackgroundFills).
    bool BackgroundFillDrawn(const NativeLightingInput& input) const noexcept;
    void EncodeBackgroundFill(ID3D12GraphicsCommandList* list,const NativeLightingInput& input,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor);
    Microsoft::WRL::ComPtr<ID3D12RootSignature> background_fill_root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> background_fill_pso_;std::atomic<uint64_t> background_fills_{};std::atomic<uint64_t> share_no_sun_frames_{};
    D3D12_GPU_VIRTUAL_ADDRESS sun_scene_block_{};   // the shadowed sun pass's b8 (FC_ShadowColor), on the traced sun's frames
    struct MaskViews {ID3D12DescriptorHeap* heap{};uint64_t generation{UINT64_MAX},targets{UINT64_MAX};bool stage{},gi{};} mask_views_;   // R7a: stage, gi the views bound
    // I-0074 point 3c: chunks of at least 128 draws, at most 16 (ER's chunk planner splits a run into near-equal chunks).
    static constexpr size_t record_chunk_draws=128,record_chunks_max=16;
    std::atomic<bool> record_chunks_disabled_{};std::atomic<uint64_t> record_chunked_frames_{},record_chunks_{},record_chunk_blocks_{};
    std::shared_ptr<const NativeLightingPrograms> native_light_programs_;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> native_light_root_;
    std::array<Microsoft::WRL::ComPtr<ID3D12PipelineState>,4> native_light_psos_;
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,2> native_light_neutral_;
    // B2c: b0 cbLightAcc, b2 cbLight, b3 cbFog from frame_uploads_ per submission; b1 stays a static block of zeros.
    Microsoft::WRL::ComPtr<ID3D12Resource> native_light_zeros_;
    std::array<D3D12_GPU_VIRTUAL_ADDRESS,4> native_light_constants_{};
    // I-0144 5j (step review 22's H2): the light block the raster's lighting passes bind (root slot 2): native_light_constants_[2] but on a frame under the cover, where it is a
    // copy with the fills scaled by the dose; the rays always read native_light_constants_[2].
    D3D12_GPU_VIRTUAL_ADDRESS native_light_raster_{};
    // D3D12 review R2 (B2c): ranges of the submission being recorded (lighting, point-light batches, env regions, SSS,
    // velocity), retired by the ticket of the list that reads them.
    UploadArena frame_uploads_;
    // 1054 point-light batches: PSOs by programme; per-batch constants from frame_uploads_.
    std::map<const std::vector<uint8_t>*,Microsoft::WRL::ComPtr<ID3D12PipelineState>> native_point_psos_;
    Microsoft::WRL::ComPtr<ID3D12Resource> native_light_quad_,native_light_list_;
    D3D12_VERTEX_BUFFER_VIEW native_light_quad_view_{};
    // 1137 skin SSS stage: root (b1 cbSSS, b8 cbSceneParam, t1..t3, t36), BlurX/BlurY
    // pipelines, the cleared temporary (format of the irradiance target) and constants.
    void EncodeNativeSss(ID3D12GraphicsCommandList* list,const NativeLightingInput& input);
    Microsoft::WRL::ComPtr<ID3D12RootSignature> native_sss_root_;
    std::array<Microsoft::WRL::ComPtr<ID3D12PipelineState>,2> native_sss_psos_;
    // 1147 env-map regions (pass 4; D-0301: an untraced menu view only): root (b3 region, b8 scene, t0/t1/t3/t5, t30), pipelines
    // {base, parallax-corrected} x {outside, inside}, the SpecularAcc target read by DeferredAO as t7, the unit box and per-region constants.
    void EncodeNativeEnvRegions(ID3D12GraphicsCommandList* list,const NativeLightingInput& input);
    // D3D12 phase D cD2 (sheet 4, cD2): the per-view resources (G-buffer and composition bindings, targets, depth,
    // lighting targets and views, environment and SSS targets), one context for the main view and one per menu
    // view extent (1168). The recording functions use the context `view_` points to; a menu view points it at its own
    // context for its recording (no member swap). `output_rtv`: the menu view composition view, kept with its context (P3).
    struct ViewContext {
        uint32_t width{},height{};
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> bindings,rtvs,dsv,light_views,light_rtvs,output_rtv;
        // Optimisation review axis 2: the CPU mirror of light_views' fixed part (light_fixed_views entries): every fixed view is
        // written here and copied into the shader-visible heap, so a change (the mask views) copies into a fresh heap and
        // retires the former one by ticket instead of rewriting it in place behind the frames in flight.
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> light_views_cpu;
        // I-0144 tranche 1: the mirror made with one more entry (light_fixed_views: the occlusion term's view, copied to light_ao_view
        // at the shader-visible heap's end), only while rt_ao was on at its creation.
        bool light_ao_slot{};
        std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,6> colors;
        Microsoft::WRL::ComPtr<ID3D12Resource> depth,env_target,sss_temp;   // I-0120 E5: no readback (never read)
        std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,4> light_targets;
        uint64_t target_generation{},light_generation{UINT64_MAX};
        bool model_targets{};uint8_t clear_stencil{};
        uint64_t env_frame{};uint32_t env_ranges{};   // cD3 (D1): env cube ranges handed out in frame `env_frame`
        uint64_t last_frame{};   // I-0120 E1: the numbered frame a menu view last recorded into this context
        // I-0140 tranche 31 (D-0303): a Player menu view's self-shadow mask at the context's extent (made when a view recorded into
        // the context first has a traced scene and the shadowed sun; its lighting views' t32 on the frames it is traced, the neutral
        // white on the others), its RTV, the bindless view of its depth for the ray (made for `self_depth_generation`, the target
        // generation; released when the depth is made again, the context leaves or the renderer closes), and the key its t32 views
        // were written for (the mirror, its light generation, the image named: the mask or the neutral white).
        Microsoft::WRL::ComPtr<ID3D12Resource> self_mask;Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> self_mask_rtv;
        uint32_t self_depth_view{UINT32_MAX};uint64_t self_depth_generation{UINT64_MAX},self_bound_generation{UINT64_MAX};
        // I-0140 tranche 35: the blur's second target (the mask's twin: format, extent, white clear; its RTV), made with the mask, and
        // the bindless views of the mask and of it that a blur pass reads, made and released with the depth's view.
        Microsoft::WRL::ComPtr<ID3D12Resource> self_blur;Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> self_blur_rtv;
        uint32_t self_mask_view{UINT32_MAX},self_blur_view{UINT32_MAX};
        const void* self_bound_mirror{};const void* self_bound_mask{};
        bool self_bind_refused{};   // a rewrite of these views refused (BindSelfShadowViews: not tried again until they are bound anew)
        uint64_t self_traced_frame{};   // the numbered frame its mask was last traced (the step review of the fixes, M1: SelfMaskHeld)
        // I-0140 tranche 40 (D-0305): a menu view's TAA in this context: its output (the lit HDR's format at the context's extent,
        // unordered access, UNORDERED_ACCESS between recordings; viewed at the composition's binding +2), its camera motion (the
        // velocity target cleared each recording, no object rows, so the resolve's camera path on every pixel; the motion vectors;
        // both RENDER_TARGET between recordings), their RTVs and the resolve's views {t0 velocity, t1 depth}, made for
        // `taa_generation` (the target generation: a new depth rewrites the depth's view after its drain). The histories are the views'
        // own (menu_taa_, by target), not the context's: views of one extent share a context.
        Microsoft::WRL::ComPtr<ID3D12Resource> taa_output,taa_velocity,taa_motion;
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> taa_rtvs,taa_views;
        uint64_t taa_generation{UINT64_MAX};
        uint64_t taa_made{};   // the TAA output's creation, renderer-wide (a menu view's DLAA viewport retires on a new one, a re-created context's too)
    };
    ViewContext main_view_;
    void ReleaseSelfShadowViews(ViewContext& context) noexcept;   // I-0140 t31, t35: its self-shadow views' slots, against the last submitted ticket
    ViewContext* view_{&main_view_};
    // The extent of the current view: the presentation for the main view, the context's own for a menu view (the former
    // swap exchanged the presenter's extent with the set's).
    uint32_t ViewWidth() const noexcept {return view_==&main_view_?RenderWidth():view_->width;}
    uint32_t ViewHeight() const noexcept {return view_==&main_view_?RenderHeight():view_->height;}
    // I-0111 tranche 3 (UPSCALER-DLSS-READY §3.1, D-0151): the extent the world renders at, DLSS's render size in a scaled mode;
    // 0 is the presentation's. The world's targets, depth, lighting, velocity, AO, sun mask and copies take it; the composition,
    // YEBIS, glow, AA, UI and display the presentation's.
    uint32_t render_width_{},render_height_{};
    uint32_t RenderWidth() const noexcept {return render_width_?render_width_:presenter_.width;}
    uint32_t RenderHeight() const noexcept {return render_height_?render_height_:presenter_.height;}
    uint64_t dlss_output_generation_{};   // each DLSS output made: the post stages keyed on it renew their views
    streamline::DlssMode dlss_mode_{streamline::DlssMode::Dlaa};
    // B6: moves the UI build into a holder kept until the queue completes what was submitted (cD3: the depth target stays).
    void RetirePrimitives();
    std::map<std::pair<uint32_t,uint32_t>,ViewContext> offscreen_sets_;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> native_env_root_;
    std::array<Microsoft::WRL::ComPtr<ID3D12PipelineState>,4> native_env_psos_;
    Microsoft::WRL::ComPtr<ID3D12Resource> native_env_box_;
    D3D12_VERTEX_BUFFER_VIEW native_env_vertices_{};
    D3D12_INDEX_BUFFER_VIEW native_env_indices_{};
    // 1186 velocity (main view only): the velocity target and motion vectors (render targets between frames), their RTVs,
    // the resolve's views {t0 velocity, t1 scene depth}, root (b0 constants), pipeline, constants and witness readbacks.
    void NativeVelocityResources();
    // C4-1: each frame block of a prepared view copied once into the slot's upload arena (a null kind gives address 0).
    std::array<D3D12_GPU_VIRTUAL_ADDRESS,FrameBlockKindCount> UploadNativeFrameBlocks(const NativeModelFrameInput& input);
    // I-0126 R7c (R7-PLAN §7): the Velo rows drawn before the lighting (the G-buffer surface's object motion, which NRD's signal pass
    // reads), their resolve after the forward and effect rows (the camera motion of the final depth, for DLSS and the motion blur).
    void EncodeNativeVelocityRows(ID3D12GraphicsCommandList* list,const NativeModelFrameInput& input,const NativeModelFrameAddresses& frame,
        NativeModelConstantUploads& uploads,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor);
    void EncodeNativeVelocity(ID3D12GraphicsCommandList* list,const NativeModelFrameInput& input,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor,
        const SlotReadbacks* sample);
    std::string ReadNativeVelocity(const SlotReadbacks& readbacks,const std::wstring& picture_file);
    Microsoft::WRL::ComPtr<ID3D12Resource> velocity_target_,motion_vectors_;
    // I-0111: DLSS's output (the lit HDR's format at the presentation's extent, unordered access and render target; RENDER_TARGET
    // between frames), the post chain's source on a DLSS frame, viewed at the composition's binding +2.
    Microsoft::WRL::ComPtr<ID3D12Resource> dlss_output_;
    std::wstring upscaler_folder_;void (*upscaler_sink_)(const char*){};std::string upscaler_state_;
    uint32_t frame_generation_requested_{};std::atomic<bool> frame_generation_{};   // I-0131 R10b: the multiplier asked before Start; DLSS-G loaded (Start; R12f: live)
    bool frame_generation_offer_{};   // I-0132 R12f: DLSS-G at Streamline's start to be switched on later
    std::atomic<bool> fg_wanted_{};   // the player's frame generation (Start, SetFrameGenerationLive)
    // I-0131 R10b: the last frames whose depth and motion, then HUD-less colour, were tagged (the worker's); the presents with
    // DLSS-G on and all presents since Start; a refusal latches it off for the session, its row once.
    uint64_t fg_depth_serial_{},fg_hudless_serial_{};std::atomic<uint64_t> fg_on_presents_{},fg_presents_{};std::atomic<bool> fg_failed_{};
    uint32_t fg_most_tries_{};   // I-0144 RESULT-31's final review L2: the present thread's reads for the adapter's maximum, at most 20
    void FailFrameGeneration(uint64_t serial,const std::string& reason);
    void FrameGenerationOff();
    bool fg_presented_on_{};std::atomic<bool> fg_presenting_{};uint32_t fg_min_size_{},fg_bad_status_{};   // the last Present's mode; DLSS-G's minimum size, its non-OK reads in a row
    std::atomic<uint64_t> dlss_frames_{},dlss_unresolved_{};std::atomic<bool> dlss_failed_{};uint64_t dlss_last_serial_{};
    void NativeDlssOutput();
    void DlssOutputView();
    // I-0111 tranche 2 (D-0242): DS3's exposure for DLSS, a 1x1 R32_FLOAT written each DLSS frame from the tone map's Exposure
    // (NON_PIXEL_SHADER_RESOURCE between frames); without a tone-map input, DLSS's own auto-exposure.
    Microsoft::WRL::ComPtr<ID3D12Resource> dlss_exposure_;bool dlss_exposure_failed_{};
    ID3D12Resource* RecordDlssExposure(ID3D12GraphicsCommandList* list,float exposure,bool automatic=false);   // automatic: I-0132 R11h's, when it has run
    // I-0111 tranche 3 (§3.7): the depth at the presentation's extent in a scaled mode (DEPTH_WRITE between frames, made at the first
    // scaled frame), its pipeline and the scene depth's view it reads.
    Microsoft::WRL::ComPtr<ID3D12Resource> depth_out_;Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> depth_out_dsv_,depth_out_views_;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> depth_out_root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> depth_out_pso_;uint64_t depth_out_view_generation_{UINT64_MAX};
    void NativeDepthOut();
    void EncodeDepthOut(ID3D12GraphicsCommandList* list,float jitter_x,float jitter_y);
    // DLSS off for the session (its renderer flag and Streamline's, so the game thread stops the jitter), its row with the reason.
    void LatchDlssOff(uint64_t serial,const std::string& reason);
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> velocity_rtvs_,velocity_views_;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> velocity_root_;
    Microsoft::WRL::ComPtr<ID3D12PipelineState> velocity_resolve_pso_;
    uint64_t velocity_generation_{UINT64_MAX};
    // I-0136: the Velo rows' own depth (the scene depth's format and extent, DEPTH_WRITE between frames; its DSV, its SRV the
    // velocity views' slot 2) and the occlusion pass (the velocity target's pixels a nearer scene surface hides cleared back).
    Microsoft::WRL::ComPtr<ID3D12Resource> velocity_depth_;Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> velocity_dsv_;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> velocity_occlusion_root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> velocity_occlusion_pso_;
    // W10 MB-4: the engine's half-size R8G8B8A8 object velocity (the original's pipeline+0xDF0 group the motion blur reads), reduced from
    // the velocity target (RTV slot 2 of velocity_rtvs_, shader-readable between frames), and its reduction pipeline.
    Microsoft::WRL::ComPtr<ID3D12Resource> velocity_half_;Microsoft::WRL::ComPtr<ID3D12RootSignature> velocity_half_root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> velocity_half_pso_;
    void EncodeVelocityHalf(ID3D12GraphicsCommandList* list);
    Microsoft::WRL::ComPtr<ID3D12Resource> scene_colour_copy_;   // C4
    DecalSourceSet decal_sources_;   // DECALS-WAVE1 D1
    // I-0107: the light grid (LightGridSources, owner thread), this frame's (the job's, set before RenderModels on the
    // recording thread), the set whose buffers were put in their states, and the organize stage's root, pipeline and views.
    NativeFrameJob::LightGridSet light_grid_,light_grid_frame_;uint64_t light_grid_serial_{},light_grid_ready_{};   // ready: the set put in its states
    Microsoft::WRL::ComPtr<ID3D12RootSignature> organize_root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> organize_pso_;
    const std::vector<uint8_t>* organize_programme_{};Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> organize_views_;
    ID3D12Resource* organize_views_depth_{};uint64_t organize_views_grid_{},organize_views_generation_{UINT64_MAX};
    std::atomic<bool> organize_failed_{};std::string organize_failure_;   // the grid, root or pipeline refused: no grid for the session
    // I-0117 (R2 T1): the frame's top level from NativeModelFrameInput::rt_scene, built at the start of the main view's list; a
    // device failure turns it off for the session (rt_failed_), the raster untouched.
    RtTlas rt_tlas_;std::string rt_failure_;std::atomic<bool> rt_failed_{};std::atomic<uint64_t> rt_tlas_bytes_{};D3D12_GPU_VIRTUAL_ADDRESS rt_scene_address_{};
    // T2: the skinned instances' positions and BLAS (RtSkinner), its counters for the rows (the recording thread writes them).
    RtSkinner rt_skinner_;std::vector<RtInstance> rt_skinned_instances_;
    std::atomic<uint64_t> rt_skin_instances_{},rt_skin_builds_{},rt_skin_refits_{},rt_skin_vertices_{},rt_skin_failed_{},rt_skin_bytes_{},rt_skin_winds_{},rt_skin_wind_vertices_{},rt_skin_displaced_{},rt_skin_displaced_vertices_{},rt_skin_refused_{};   // I-0149 T8v: the displaced, the refused slots
    // I-0119 R3a (T3's alpha records before it): the material table (RtMaterialTable) and the views it names in rt_heap_; the
    // frame's table and rows for the traced passes (0: none this frame); the counters for the rows.
    std::atomic<BindlessHeap*> rt_heap_{};RtMaterialTable rt_materials_;D3D12_GPU_VIRTUAL_ADDRESS rt_material_table_{},rt_material_rows_{};
    uint32_t rt_material_scroll2_{UINT32_MAX};   // I-0149 T8b step 3: the rows' VC_TexScroll_2 byte (RtMaterialTable::Frame::scroll2), with rt_material_rows_
    uint32_t rt_material_water_{};   // I-0149 T8b step 4: this frame's instances with a water slice (RtMaterialTable::Frame::water; 0: the caustics skipped)
    mutable std::mutex rt_material_lock_;RtMaterialTable::Counters rt_material_totals_{};
    void StoreRtMaterialTotals() noexcept;
    void EncodeRtScene(ID3D12GraphicsCommandList* list,const NativeRtSceneInput& input);
    void TickRtMaterials(ID3D12GraphicsCommandList* list);
    // T4: the control view (rt-view.flag): its pass, its pictures (traced, classes; I-0119 R3b: the material differences) and the
    // counts' buffer at the render extent, their bindless slots (the depth's SRV, the pictures' UAVs, R3b: GB0 to GB3's SRVs) for one
    // target generation; the samples' totals for the row.
    RtView rt_view_;std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,3> rt_view_images_;Microsoft::WRL::ComPtr<ID3D12Resource> rt_view_counts_;
    // The counts' readbacks, one a sample in turn (a sample a frame at most: one is written again only after max_frame_slots later
    // frames, its slot's completion read by then), made once (a committed buffer a sample made a hitch candidate, Thomas 03:39).
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,max_frame_slots+1> rt_view_readbacks_;uint32_t rt_view_readback_{};
    // The pictures' UAVs (traced, classes, materials); the depth and G-buffer views are rt_main_views_.
    std::array<uint32_t,3> rt_view_slots_{BindlessIndices::none,BindlessIndices::none,BindlessIndices::none};uint64_t rt_view_generation_{UINT64_MAX};
    mutable std::mutex rt_view_lock_;RtViewTotals rt_view_totals_;std::string rt_view_failure_;   // the slots' completions, a failure
    void FailRtView(const char* why) noexcept;   // the tool off for the session, its reason kept
    std::wstring rt_view_file_;   // this frame's pictures (the job's), empty on most frames
    // I-0141 tranche 31: this frame's census (the job's epoch, 0 none; the Angle), the words' buffer made at the first census; the
    // results kept (at most 64, under rt_view_lock_), their count, the results dropped past 64, and the census still open this frame.
    uint32_t rt_census_epoch_{},rt_census_occluders_{2};std::array<float,4> rt_census_alt_{};Microsoft::WRL::ComPtr<ID3D12Resource> rt_census_words_;
    std::vector<RtCensusResult> rt_census_results_;uint32_t rt_census_dropped_{};std::atomic<uint32_t> rt_census_ready_{},rt_census_open_{};   // the results and drops under rt_view_lock_
    void RtCensusStore(RtCensusResult&& result) noexcept;
    void RtCensusFailed(uint32_t epoch,uint64_t serial,const char* why) noexcept;   // a census not taken: its result with `status`
    bool RtViewFrame(const NativeModelFrameInput& input);   // whether this frame runs the control view (in the plan key), its resources made
    // I-0122 R4b (R4a final review L3): the main view's views the rays' passes read through the bindless heap (the control view, the
    // traced sun, the local lights), one set for a target generation: the depth (R32 of the D32S8), GB0, GB1, GB2 and GB3 in the
    // lighting's formats (GB2's sRGB view gives the albedo linear); I-0125 R6a: GB4 (the ambient the control view compares). Made by MakeRtMainViews (throws on a slot it cannot take; the
    // former set released against the last submitted ticket when the targets change), released at the renderer's close.
    enum RtMainView : uint32_t {rt_depth_view,rt_gb0_view,rt_gb1_view,rt_gb2_view,rt_gb3_view,rt_gb4_view};
    std::array<uint32_t,6> rt_main_views_{BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none};
    uint64_t rt_main_views_generation_{UINT64_MAX};
    void MakeRtMainViews(BindlessHeap& heap);
    void CloseRtMainViews() noexcept;
    // R5: the traced sun shadow: its pass (its depth view rt_main_views_'), this frame's choice (in the plan key: bit 44; the blur
    // passes' bits then 0), its failure (under rt_view_lock_).
    // I-0144 RESULT-34: this frame's hits under the built-in sets' rule (rt_hit_builtin, a built-in set this frame: rt_sun_builtin_now_), and the composite's
    // class-0 pair for them, latched once the traced sun's mask was recorded with the rule on screen (EncodeNativeShadowMask: rt_hit_class0_ready_); FillRtReflectFrame
    // gives the passes the sets only on a frame with both and not the PT integrator's, else none (every hit as D-0316). rt_hit_builtin_frames_ counts the
    // latches (frames whose hits may take the rule: a frame with no hit pass counted too), rt_hit_class0_last_ the last pair's two floats' bits.
    bool rt_hit_builtin_now_{},rt_hit_class0_ready_{};std::array<float,2> rt_hit_class0_{};std::array<uint32_t,8> rt_hit_builtin_sets_{};
    std::atomic<uint64_t> rt_hit_builtin_frames_{},rt_hit_class0_last_{};   // read by the game thread's row (RtHitBuiltInFrames, RtHitClass0Last)
    RtSunShadow rt_sun_;bool rt_sun_now_{};bool rt_sun_builtin_now_{};   /* I-0144 12.1 suite 12: the traced sun pass reads GB3 and (GB1.z) GB1 (a built-in set this frame; the plan key's second word, bit 0) */std::string rt_sun_failure_;
    // I-0140 tranche 31 (D-0303): the Player menu views' traced self-shadow: their own material tables and top levels, one pair a
    // traced view of the frame (a table writes its rows once a list; the creation and its Face Detail record four Player views a
    // frame: up to kMenuRtSlots, `menu_rt_used_` of them taken in the numbered frame `menu_rt_frame_`), this view's scene, table and rows,
    // its failure (menu_shadow_failure_ written once, before the flag) and counts (the bootstrap's native_menu_self_shadow_renderer
    // rows read both). The skinner is the frame's (rt_skinner_). `menu_rt_idle_`: per pair, the main or startup frames recorded since a
    // view last took it, its table swept on the first kMenuRtIdleTicks of them (TickMenuRtMaterials: its records and views released by
    // ticket); a pair never taken starts past them (the last step review's L7).
    static constexpr uint32_t kMenuRtSlots=4;
    std::array<RtMaterialTable,kMenuRtSlots> menu_rt_materials_;std::array<RtTlas,kMenuRtSlots> menu_rt_tlas_;
    uint64_t menu_rt_frame_{UINT64_MAX},menu_rt_ticked_{UINT64_MAX};uint32_t menu_rt_used_{};std::vector<RtInstance> menu_rt_skinned_;
    static constexpr uint32_t kMenuRtIdleTicks=2*RtMaterialTable::kRetireFrames+RtMaterialTable::kSweepFrames;   // past a set's retirement and a sweep
    D3D12_GPU_VIRTUAL_ADDRESS menu_rt_scene_{},menu_rt_table_{},menu_rt_rows_{};
    std::array<uint32_t,kMenuRtSlots> menu_rt_idle_{kMenuRtIdleTicks,kMenuRtIdleTicks,kMenuRtIdleTicks,kMenuRtIdleTicks};
    std::atomic<bool> menu_shadow_failed_{},menu_shadow_ready_{};std::string menu_shadow_failure_;
    std::atomic<uint64_t> menu_shadow_traced_{},menu_shadow_past_slots_{},menu_shadow_refused_{};
    std::atomic<uint64_t> menu_shadow_held_{},menu_shadow_neutral_{};   // I-0140 tranche 34: held recordings, renames to the neutral (events)
    std::atomic<uint64_t> menu_shadow_blurred_{};   // I-0140 tranche 35: traced recordings whose blur passes all ran
    bool RtSunFrame(const NativeModelFrameInput& input,bool possible);
    // I-0122 R4a: the native local lights: its pass (its depth and G-buffer views rt_main_views_'), this frame's choice and camera, the frames with a list and no pass, its failure (under rt_view_lock_); the check's four
    // pictures (the batches' pair, the native pass's pair) and their RTVs, this frame's names.
    RtLocalLights rt_lights_pass_;
    bool rt_lights_now_{};RtLightsConstants rt_lights_camera_{};std::atomic<uint64_t> rt_lights_missed_{};std::string rt_lights_failure_;
    D3D12_GPU_VIRTUAL_ADDRESS rt_fill_sets_{};bool rt_fill_drawn_now_{};std::atomic<bool> rt_fill_off_{};std::atomic<uint64_t> rt_fill_frames_{},rt_fill_refused_{},rt_fill_missed_{},rt_fill_unshadowed_{};   // I-0144 5h: this frame's fills block (0: none)
    // I-0125 R6b: the reflections' pass, its frames, the regions (I-0132 R11e: one zeroed row keeping the root's t4 bound, count 0; the cube
    // slots removed), and the list's upload shared with the local lights' pass (UploadRtLights).
    RtReflections rt_reflect_pass_;std::atomic<uint64_t> rt_reflect_frames_{},rt_reflect_missed_{};
    std::string rt_reflect_failure_;   // under rt_view_lock_
    std::atomic<uint64_t> rt_fail_magenta_frames_{};std::atomic<uint32_t> rt_fail_magenta_causes_{};   // I-0132 R11d
    // I-0132 R11e: the held frames, the judged word (RtJudged), and this frame's state (the render thread's): held by its arrival,
    // its world to show black (held, or unserved without rt_fail_magenta).
    std::atomic<uint64_t> rt_held_frames_{},rt_judged_{};bool rt_hold_now_{},rt_world_black_{};
    std::atomic<uint32_t> rt_unserved_run_{},rt_unserved_run_causes_{};   // R11e: unserved frames in a row outside a hold, the last's causes
    std::atomic<uint64_t> rt_unserved_since_{},rt_unserved_last_{};   // R11e: the ticks (GetTickCount64) of the run's first and last frames, 0 without a run
    std::atomic<uint64_t> rt_held_unjudged_{};bool rt_judged_now_{};   // R11e (the final review's M1): held frames without a judgement; this frame judged
    uint32_t rt_reflect_anisotropy_{1};float rt_reflect_bias_{},rt_reflect_time_{};bool rt_reflect_sky_{};   // this frame's (NativeRtSceneInput)
    std::array<float,4> rt_reflect_sun_{};uint64_t rt_reflect_frame_{UINT64_MAX};   // the frame's sun (rt_sun); the last frame the regions were uploaded
    D3D12_GPU_VIRTUAL_ADDRESS rt_reflect_regions_{};   // R6c: that frame's regions' buffer (UploadRtRegions), shared by the water's pass
    bool EncodeRtReflections(ID3D12GraphicsCommandList* list,const NativeLightingInput& input);
    // I-0132 R11 (D-0252): on an NRD frame, in EncodeRtReflections' place: NRD's signal pass (the GI's and the specular's), its
    // dispatches and the specular's compose (true when SpecularAcc was written); rt_nrd_recorded_ whether NRD served this frame (the
    // GI's compose, EncodeRtGi, reads it).
    bool EncodeRtNrd(ID3D12GraphicsCommandList* list,const NativeLightingInput& input);
    bool rt_nrd_recorded_{};
    // I-0126 R7a: this frame's GI (RtGiFrame, in the plan key), its pass after GXLightCmbAlbedo (EncodeRtGi), its counts and failure.
    bool rt_gi_now_{};std::atomic<uint64_t> rt_gi_frames_{},rt_gi_missed_{};std::string rt_gi_failure_;   // the failure under rt_view_lock_
    // I-0126 R7d: the frame's serial, the seed of the reflections', the water's, the cache's and the GI's random numbers (FillRtReflectFrame);
    // until R7d it was rr_serial_, which only RR's frames advance: on NRD's frames every pixel drew the same direction each frame.
    uint64_t rt_seed_serial_{};
    // I-0126 R7d (R7-PLAN §8): the bias check's accumulation (R32G32B32A32 at the render extent, in UNORDERED_ACCESS, its UAV slot),
    // this frame's choice and restart, the camera's rows and the frame it last served (a change, a gap or a new extent restarts it).
    Microsoft::WRL::ComPtr<ID3D12Resource> rt_gi_mean_target_;uint32_t rt_gi_mean_slot_{BindlessIndices::none};
    bool rt_gi_mean_now_{},rt_gi_mean_restart_{};std::array<float,16> rt_gi_mean_camera_{};uint64_t rt_gi_mean_frame_{UINT64_MAX};std::array<uint32_t,4> rt_gi_mean_estimator_{};uint32_t rt_gi_mean_diagnostic_{};   // I-0149 T2's re-review M1: the estimator's key, the diagnostic bits the integrator's mean frames take
    bool RtGiMeanFrame(FrameSlot& slot);
    GpuZoneTimer<max_frame_slots> rt_gpu_;bool rt_gpu_now_{};uint32_t rt_gpu_slot_{};   // I-0128 R8a: the frame being recorded is timed, its slot
    // The main view's only (the final review's L6; a safety net: every frame's start sets rt_gpu_now_ again, and view_ returns to the main view).
    void GpuZoneBegin(ID3D12GraphicsCommandList* list,GpuZone zone){if(rt_gpu_now_ && view_==&main_view_)rt_gpu_.Begin(list,rt_gpu_slot_,zone);}
    void GpuZoneEnd(ID3D12GraphicsCommandList* list,GpuZone zone){if(rt_gpu_now_ && view_==&main_view_)rt_gpu_.End(list,rt_gpu_slot_,zone);}
    void GpuZoneCancel(GpuZone zone){if(rt_gpu_now_ && view_==&main_view_)rt_gpu_.Cancel(rt_gpu_slot_,zone);}
    // I-0132 R11b: this frame's SER; D-0349's final review M1: the integrator's frame whose paths it reorders (path_ser; RtSerAsked).
    bool rt_ser_now_{};std::string rt_ser_failure_;
    // The step reviews' H1: on a frame with SER the lighting phase holds the depth's plane 0 and GB0 to GB3 in kSerReadState (ray
    // generation reads them), set at its start (EncodeNativeLighting) for its passes' declarations and barriers.
    D3D12_RESOURCE_STATES lit_gb_read_{D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE},lit_depth_read_{D3D12_RESOURCE_STATE_DEPTH_READ|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};
    D3D12_RESOURCE_STATES GbReadState(ID3D12Resource* resource) const;void SerFailed();
    static constexpr D3D12_RESOURCE_STATES kSerReadState=D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE|D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
    // D-0349's final review M1: SER asked on this frame (no object made): the integrator's own (path_ser, MakePath's state object), its frames alone.
    bool RtSerAsked() const noexcept;
    // I-0149 T1: this frame's integrator (RtPathFrame: rt_path, a main-view lit frame RR denoises at the PT level, the heap open, its
    // targets made; in the plan key: bit 36), whether its paths were drawn (EncodeRtPath) for the compose (EncodeRtPathCompose, inside
    // the local lights' pass) and the frame's judge. A failure turns it off for the session (FailRtPath; the PT frames then the RT level's, D-0349).
    bool rt_path_now_{},rt_path_drawn_now_{};std::atomic<uint64_t> rt_path_frames_{},rt_path_missed_{};
    mutable std::atomic<uint64_t> rt_path_medium_frames_{},rt_path_medium_refused_{},rt_path_medium_water_frames_{},rt_path_medium_water_refused_{};   // I-0149 T7a: RtPathMediumRows' frames whose constants carried the medium's rows (a frame EncodePath then misses counted in `missed` too), and refused with the flag on
    std::string rt_path_failure_,rt_path_ser_failure_,rt_path_water_ser_failure_;   // T8r: rt_path_water_ser_failure_, path_water_ser's state object refused
    std::array<std::atomic<uint64_t>,5> rt_path_left_{};   // I-0149 T2: RtPathLeft's (D-0349's final review M5: 3, the collect's forecast off; its fixes' step review M-2: 4, forecast and not drawn)
    std::array<std::atomic<uint64_t>,5> rt_gi_mean_restarts_{};   // I-0149 T2: RtGiMeanRestarts' (made, camera, frame gap, estimator, frames accumulated)
    bool RtPathFrame(const NativeModelFrameInput& input,FrameSlot& slot);void FailRtPath(const char* why) noexcept;bool RtPathServed() noexcept;
    // The hooks' answers (T1's step review H1, H2): the main view alone (the offscreen views' lighting runs before it with the last frame's
    // values); asked, the frame's plan (its GI pass skipped, a missed frame judged unserved); drawn, the paths' (the sun's pass and `pt` skipped).
    bool RtPathAsked() const noexcept {return rt_path_now_ && view_==&main_view_;}
    // I-0149 T5: the effect cards around the effect block (BeginEffectCards false: none this frame) and their counters' copy.
    EffectCards effect_cards_;EffectCards::Stats effect_cards_stats_;
    bool BeginEffectCards(ID3D12GraphicsCommandList* list,const NativeModelFrameInput& input);void EndEffectCards(ID3D12GraphicsCommandList* list,uint64_t serial);
    bool RtPathDrawn() const noexcept {return rt_path_drawn_now_ && view_==&main_view_;}
    bool EncodeRtPath(ID3D12GraphicsCommandList* list,const NativeLightingInput& input);
    bool EncodeRtPathCompose(ID3D12GraphicsCommandList* list,const NativeLightingInput& input);
    // I-0149 T4a (scene_pass_path.cpp): the water's refraction. RtPathWaterFrame latches it before the plan key (bit 37): an integrator frame (or T8t's RT level's, rt_water_level_now_)
    // with water rows and t55's copy (water_frame), the dielectrics not taken off (kRtPathNoDielectric), its pipeline, output and slots made.
    // EncodeRtPath keeps the integrator's constants and buffers for it (rt_path_water_c_, armed on a drawn frame; ArmRtWaterLevel the RT level's); EncodeRtPathWater runs
    // between C1's copy and the surface rows (the graph's passes declared whatever happens: the plan's). A failure turns the layer off alone.
    bool rt_path_water_ser_now_{};ID3D12Resource* rt_path_water_ser_depth_{};void RestoreRtPathWaterSerDepth(ID3D12GraphicsCommandList* list);   // I-0149 T8r: path_water through SER this frame (the plan key's second word, bit 1); t56 left in kSerReadState until the frame's end
    bool rt_path_water_now_{},rt_path_water_armed_{},rt_path_water_failed_{};RtReflectConstants rt_path_water_c_{};D3D12_GPU_VIRTUAL_ADDRESS rt_path_water_regions_{},rt_path_water_lights_{};
    Microsoft::WRL::ComPtr<ID3D12Resource> rt_path_water_target_,rt_path_water_source_,rt_path_water_depth_;   // the output, then the C1 and the t56 resources its slots view
    std::array<uint32_t,3> rt_path_water_slots_{BindlessIndices::none,BindlessIndices::none,BindlessIndices::none};   // the output's UAV, C1's SRV, t56's SRV
    std::atomic<uint64_t> rt_path_water_frames_{},rt_path_water_missed_{};std::string rt_path_water_failure_;
    std::atomic<uint64_t> rt_path_caustics_frames_{},rt_path_caustics_skipped_{},rt_path_caustics_local_low_frames_{};bool rt_path_caustics_failed_{};std::string rt_path_caustics_failure_;   // I-0149 T8b
    // I-0149 T8b « Next » 7 (rt-path-caustics-dump.flag): this frame's caustics encoded (EncodeRtPath sets it, RenderModels clears it before the
    // lighting) and their constants (the maps' place, the camera, the sun); the dumps recorded and written (RecordCausticDump).
    bool rt_path_caustics_now_{};RtReflectConstants rt_path_caustics_c_{};uint32_t rt_path_caustics_dumps_{};std::atomic<uint32_t> rt_path_caustics_dumped_{};
    std::atomic<uint64_t> rt_path_water_words_frames_{};   // « Next » 7 (rt_path_water_words): frames whose water rows took the words (the integrator's with their paths drawn; T8t's RT level's with the new water, not counted apart)
    std::atomic<uint64_t> rt_path_water_hidden_frames_{};   // « Next » 7's diagnostic (rt-path-water-hidden.flag): integrator frames whose water rows were not drawn
    std::atomic<uint64_t> rt_path_water_surface_session_off_{},rt_path_water_surface_below_{},rt_path_water_surface_other_{};   // T8v: RtPathWaterSurfaceSessionOff's, Below's, Other's
    std::atomic<uint64_t> rt_path_water_surface_frames_{},rt_path_water_surface_refused_frames_{};   // T8s: the surface's patches taken; the surface asked, path_water not traced (the Fresnel's zero patch alone)
    std::atomic<uint64_t> rt_water_skipped_frames_{},rt_path_caustics_sun_skipped_{};   // T8s: frames EncodeRtWater skipped its draw (the surface takes over); frames the sun's family of photons was not cast
    bool rt_water_surface_world_{};   // T8s (the step reviews of 8e80a67c6 and 8efe71fe0, M1): the surface present in the world this frame, from world data alone (the word, water in the top level,
    // path_water not failed nor refused by rt-path-no-dielectric, no share variant): the photons' slope and entry loss (world-space and accumulated over frames: neither the camera's height nor the view's drawn rows switch them)
    bool rt_water_surface_now_{};   // T8s (the final step review's M1): the per-frame predicate « the surface shades this frame » (the photons read rt_water_surface_world_ instead), decided in the lighting pass before EncodeRtReflections (integrator's frame or T8t's RT level's with the new water, water layer live and not failed, the surface word, no share variant taking the paths out, the eye above the collect's plane); the water block (path_water's surface, the patches) and EncodeRtWater's t54 skip read it; false at the frame's start
    void RecordCausticDump(ID3D12GraphicsCommandList* list,FrameSlot& slot,const std::wstring& pixel_file,uint64_t serial);
    // I-0149 T8r's final review M1 (rt-path-water-identity.flag): the world picture this frame's identity is kept beside (empty: none; set by the frame before RtPathWaterFrame),
    // the two targets (path_water_ser's texels, the pixel shader's) and their heap slots (kept for the run, remade at a new extent, released at Close), asked this frame
    // (RtPathWaterFrame: the targets ready), drawn this frame (EncodeRtPathWater: read back after the water block), the pairs drawn (render thread, and the row's atomic), stopped
    // after a failure (render thread), its text (rt_view_lock_).
    std::wstring rt_path_water_identity_file_;Microsoft::WRL::ComPtr<ID3D12Resource> rt_path_water_identity_[2];uint32_t rt_path_water_identity_slots_[2]{UINT32_MAX,UINT32_MAX};
    bool rt_path_water_identity_asked_{},rt_path_water_identity_now_{},rt_path_water_identity_stopped_{};uint32_t rt_path_water_identity_dumps_{};std::atomic<uint32_t> rt_path_water_identity_drawn_{};std::string rt_path_water_identity_refused_;
    // I-0149 T8t (D-0369, by default; rt_scene.h's rt_water_level): this frame is the RT level's with the new water asked (latched before RtPathWaterFrame: a lit main-view frame the integrator does
    // not draw, the frame's water rows, its own camera at the render extent, the session's word); its constants armed in the integrator's place (ArmRtWaterLevel, in the lighting pass before EncodeRtWater); the frames path_water drew there.
    bool rt_water_level_now_{};RtViewConstants rt_water_level_camera_{};std::atomic<uint64_t> rt_water_level_frames_{};   // T8t: the frame's own camera (its second step review's M-a)
    void ArmRtWaterLevel(const NativeLightingInput& input);
    bool RtPathWaterFrame(const NativeModelFrameInput& input,bool water_frame,ID3D12Resource* copy,FrameSlot& slot);
    bool EncodeRtPathWater(ID3D12GraphicsCommandList* list,GraphShadow* graph,ID3D12Resource* copy,ID3D12Resource* depth,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor,bool clear,bool surface,
        ID3D12Resource* hdr,D3D12_CPU_DESCRIPTOR_HANDLE hdr_rtv);   // clear: the frame's clear water (its absorption); surface: kRtWaterSurface traced (T8s: also its `under` pass); hdr and its RTV: the lit HDR the under pass writes (a render target here)
    void FailRtPathWater(const char* why) noexcept;void CloseRtPathWater() noexcept;
    // I-0149 T4b (scene_pass_path.cpp): the glass's reflection. RtPathGlassFrame latches it before the plan key on a lit main-view frame:
    // bit 34 the traced pass (an integrator frame whose rows read the current target), bit 9 the clears (an older target holding a picture,
    // the current one read while it holds one, the traced one first so that a frame armed but not drawn leaves zeros), the frame's targets
    // declared completing the key. EncodeRtPath arms it as the water's; EncodeRtPathGlass
    // runs at the forward block's start, before any forward row. A failure turns the layer off alone (its rows then SYSTEX_ZERO by the epochs).
    std::mutex rt_glass_lock_;Microsoft::WRL::ComPtr<ID3D12Resource> rt_glass_target_;   // under the lock (made off the render thread)
    std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> rt_glass_made_;   // under the lock: the targets made since the render thread's last latch
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rt_glass_rtv_;   // under the lock: the clears' view heap, made with the first target
    Microsoft::WRL::ComPtr<ID3D12Resource> rt_path_glass_now_target_,rt_path_glass_uav_target_;Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rt_path_glass_rtv_;   // this frame's traced target; the one the UAV slot views
    std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> rt_path_glass_live_,rt_path_glass_unclean_;   // the targets rows may bind; those holding a picture (new, or traced)
    std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> rt_path_glass_clears_,rt_path_glass_frame_;   // this frame's clears; its glass targets (cleared or read: declared, used by the rows' passes)
    std::vector<const char*> rt_path_glass_roles_;   // each frame target's declaration name, its role (cleared, traced, read: the plan key tells them apart)
    bool rt_path_glass_now_{},rt_path_glass_clear_now_{},rt_path_glass_armed_{};std::atomic<bool> rt_path_glass_failed_{};
    RtReflectConstants rt_path_glass_c_{};D3D12_GPU_VIRTUAL_ADDRESS rt_path_glass_regions_{},rt_path_glass_lights_{};uint32_t rt_path_glass_slot_{BindlessIndices::none};
    std::atomic<uint64_t> rt_path_glass_frames_{},rt_path_glass_cleared_{},rt_path_glass_missed_{};std::string rt_path_glass_failure_;
    bool RtPathGlassFrame(const NativeModelFrameInput& input,bool main_lit,FrameSlot& slot);
    void EncodeRtPathGlass(ID3D12GraphicsCommandList* list,GraphShadow* graph,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor);
    void FailRtPathGlass(const char* why) noexcept;void CloseRtPathGlass() noexcept;
    // I-0149 T4c (scene_pass_path.cpp, t4/PLAN-T4C.md step 3): the crystals' refraction. RtPathCrystalFrame latches it on a main-view frame
    // (no plan-key bit is left: the passes exist exactly when a target is declared in their role, whose name the key holds): every live target
    // the forward rows read is written whole before them, the copy into it (CopyResource from the scene copy the rows would have read) when
    // it is at the render extent and the copy fits, else a clear to zero; the current one, read, then traced on an integrator frame
    // (path_crystal over the copy). EncodeRtPath arms it as the glass's; EncodeRtPathCrystal runs right after the copy the 0x29 rows read
    // (C2 on a water frame, C4 otherwise). A failure turns the layer off alone (its rows then the copy by the epochs).
    std::mutex rt_crystal_lock_;Microsoft::WRL::ComPtr<ID3D12Resource> rt_crystal_target_;   // under the lock (made off the render thread)
    std::vector<std::pair<Microsoft::WRL::ComPtr<ID3D12Resource>,uint64_t>> rt_crystal_made_;   // under the lock: the targets made since the render thread's last latch, their numbers
    uint64_t rt_crystal_count_{},rt_crystal_number_{};   // under the lock: the targets made so far; the current one's number
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rt_crystal_rtv_;   // under the lock: the clears' view heap, made with the first target
    struct RtCrystalLive {Microsoft::WRL::ComPtr<ID3D12Resource> target;uint64_t number{};};   // a target rows may bind, its number (RtCrystalFloor)
    std::vector<RtCrystalLive> rt_path_crystal_live_;
    std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> rt_path_crystal_clears_,rt_path_crystal_copies_;   // this frame's clears, its copies (the traced one among them)
    std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> rt_path_crystal_frame_;std::vector<const char*> rt_path_crystal_roles_;   // this frame's targets (declared, read by the rows' passes) and their roles
    Microsoft::WRL::ComPtr<ID3D12Resource> rt_path_crystal_now_target_,rt_path_crystal_uav_target_,rt_path_crystal_source_;Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rt_path_crystal_rtv_;
    std::array<uint32_t,2> rt_path_crystal_slots_{BindlessIndices::none,BindlessIndices::none};   // the traced target's UAV, the copy's SRV
    bool rt_path_crystal_now_{},rt_path_crystal_write_now_{},rt_path_crystal_armed_{};std::atomic<bool> rt_path_crystal_failed_{};
    RtReflectConstants rt_path_crystal_c_{};D3D12_GPU_VIRTUAL_ADDRESS rt_path_crystal_regions_{},rt_path_crystal_lights_{};
    std::atomic<uint64_t> rt_path_crystal_frames_{},rt_path_crystal_copied_{},rt_path_crystal_cleared_{},rt_path_crystal_missed_{};std::string rt_path_crystal_failure_;
    bool RtPathCrystalFrame(const NativeModelFrameInput& input,bool main_view,bool lit,ID3D12Resource* copy,FrameSlot& slot);
    void EncodeRtPathCrystal(ID3D12GraphicsCommandList* list,GraphShadow* graph,ID3D12Resource* copy,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor);
    void FailRtPathCrystal(const char* why) noexcept;void CloseRtPathCrystal() noexcept;
    // path_water's and path_crystal's fog (scene_pass_path.cpp): on a frame fog_apply drew, its rows and path[1].x 1 (FogEval); else unchanged.
    void RtPathFogApplyRows(RtReflectConstants& c) const noexcept;
    // I-0149 T7a (lane B, DESIGN-T7 §7; scene_pass_path.cpp): the integrator's medium rows on a frame fog_solve_medium wrote the paths' volumes (not a composite frame): fog_path
    // (RtFogPathMediumRead's SRVs), kRtFogPathMedium in fog_dims.w (the bit and the row together) and the fog's rows FogLeg reads; else unchanged (DS3's forward fog on the legs).
    void RtPathMediumRows(RtReflectConstants& c,const NativeLightingInput& input) const;
    bool RtPathMediumFill(RtReflectConstants& c,const NativeLightingInput& input) const;   // the rows alone, true where written (the callers count)
    void RtPathMediumWaterRows(RtReflectConstants& c,const NativeLightingInput& input) const;   // I-0149 T7d: the water's mirror's constants (rt-path-medium-water.flag)
    void CloseRtGiMean() noexcept;
    bool RtGiFrame(const NativeModelFrameInput& input) const;
    bool RtGiPossible(const NativeModelFrameInput& input) const;
    void EncodeRtGi(ID3D12GraphicsCommandList* list,const NativeLightingInput& input,GraphShadow* graph);
    // I-0126 R7c (R7-PLAN §7): the GI on a main-view frame RR does not denoise, through NRD (rt_denoise_, at the render extent; I-0132
    // R11, D-0252: the specular with it, REBLUR_DIFFUSE_SPECULAR): this frame's choice (RtNrdFrame, before RtGiFrame; in the plan key:
    // bit 52), NRD's camera, the velocity's scale and current-to-previous rows for the signal pass, the velocity target's and the
    // denoised radiances' bindless slots (made for their generations), the last
    // serial it served (a gap restarts NRD's history), its frames; a failure turns it off for the session (its reason under rt_view_lock_).
    RtDenoiser rt_denoise_;bool rt_nrd_now_{};RtDenoiseCamera rt_nrd_camera_{};
    std::array<float,4> rt_nrd_velocity_scale_{};Matrix4 rt_nrd_current_to_previous_{};
    uint32_t rt_velocity_slot_{BindlessIndices::none},rt_denoised_slot_{BindlessIndices::none},rt_denoised_spec_slot_{BindlessIndices::none};   // I-0132 R11: the specular's
    uint64_t rt_velocity_slot_generation_{UINT64_MAX},rt_denoised_slot_generation_{UINT64_MAX},rt_denoised_spec_slot_generation_{UINT64_MAX},rt_nrd_serial_{UINT64_MAX},rt_nrd_serial_now_{};
    std::atomic<uint64_t> rt_nrd_frames_{},rt_nrd_missed_{};std::string rt_nrd_failure_;
    bool RtNrdFrame(const NativeModelFrameInput& input,const SceneView& view,FrameSlot& slot);
    void FailRtNrd(const char* why) noexcept;
    void CloseRtDenoise() noexcept;
    // I-0126 R7b: this frame's cache resolved (FillRtReflectFrame's kRtReflectCache), its frames and failure (under rt_view_lock_).
    bool rt_cache_now_{};std::atomic<uint64_t> rt_cache_frames_{};std::string rt_cache_failure_;
    void EncodeRtCache(ID3D12GraphicsCommandList* list,const NativeLightingInput& input,GraphShadow* graph);
    // I-0129 R9a: the probes' pass (after the cache) and this frame's readback, its requests and bits, given to the slot's completions
    // at the frame's end (scene_pass_frame.cpp).
    void EncodeRtProbes(ID3D12GraphicsCommandList* list,const NativeLightingInput& input);
    // I-0144 5c.1: `fog_readback` the fog probes' results (EncodeRtFogProbes, after EncodeRtFog), with kRtProbeFog in `bits`; none without rt_fog_forward.
    // I-0144 5c.1 (step reviews 19's L3, 20's L1): `frame` the frames_.Numbered() EncodeRtProbes encoded it in (Numbered never goes back, Frames does at Close);
    // fog_probe samples only this frame's requests.
    struct RtProbePending {Microsoft::WRL::ComPtr<ID3D12Resource> readback;std::shared_ptr<const RtProbeRequests> requests;uint32_t count{},bits{};Microsoft::WRL::ComPtr<ID3D12Resource> fog_readback;uint64_t frame{UINT64_MAX};};
    RtProbePending rt_probe_pending_;std::atomic<uint64_t> rt_probe_frames_{};std::string rt_probe_failure_;
    void EncodeRtFogProbes(ID3D12GraphicsCommandList* list,const NativeLightingInput& input);   // I-0144 5c.1: the probes' boxes' fog terms, after EncodeRtFog
    std::atomic<uint64_t> rt_fog_forward_frames_{},rt_fog_forward_map_failed_{};std::string rt_fog_forward_failure_;   // map_failed: step review 19's M1   // the failure under rt_view_lock_ (the first one)
    std::mutex rt_sky_witness_probes_lock_;RtSkyWitnessProbes rt_sky_witness_probes_;
    // R6c: the frame's regions and their cubes' slots, uploaded once a frame (the specular ambient's pass and the water's read them).
    D3D12_GPU_VIRTUAL_ADDRESS UploadRtRegions(const NativeLightingInput& input,BindlessHeap& heap);
    // The constants both passes share (the caller's camera rows apart): the counts but the lights', the mode, the cone, the samplers', the
    // sun (I-0132 R11d, D-0262: the roughness cut, the dominant rows and FC_ShadowColor are no longer read by the rays).
    void FillRtReflectFrame(RtReflectConstants& c,const NativeLightingInput& input) const;
    RtReflectConstants RtMainReflectConstants(const NativeLightingInput& input) const;
    // I-0125 R6c: the water's pass this frame (in the plan key: bit 48), its camera, plane and target (held by the frame's slot), the
    // target's RTV (made each frame), the frames it ran and the last target it was recorded into.
    bool rr_hit_written_{};   // the R6b pass wrote RR's specular hit distance this frame (the R6c step review's M1)
    bool rt_water_now_{};RtViewConstants rt_water_camera_{};std::array<float,4> rt_water_plane_{};Microsoft::WRL::ComPtr<ID3D12Resource> rt_water_target_;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rt_water_rtvs_;
    std::atomic<ID3D12Resource*> rt_water_drawn_{};std::atomic<uint64_t> rt_water_frames_{};std::string rt_water_failure_;   // the failure under rt_view_lock_
    static constexpr D3D12_RESOURCE_STATES kRtWaterState=D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE|D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
    bool RtWaterFrame(const NativeModelFrameInput& input,FrameSlot& slot,bool lit);
    void EncodeRtWater(ID3D12GraphicsCommandList* list,const NativeLightingInput& input,GraphShadow* graph,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor);
    void UploadRtLights(const RtLightList& list);
    bool pixel_only_{};   // I-0128 R8d: this frame's presented picture alone (the job's pixel_only, world-burst.flag)
    bool RtLightsFrame(const NativeModelFrameInput& input,bool lit);
    // I-0123 RR-a: Ray Reconstruction's guide pass, its targets (the diffuse and specular albedo, the normal with the roughness, then
    // the colour before the transparent rows in the lit HDR's format; all at the render extent, readable by pixel and non-pixel
    // shaders between frames) and the guides' RTVs; this frame's choice (in the plan key: bit 47) and camera; the RR frames evaluated.
    // I-0125 R6c: the fifth, the specular hit distance (kRrHitDistanceFormat), written by the reflections' pass (its RTV the fourth).
    RrGuides rr_guides_;std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,5> rr_targets_;Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rr_rtvs_;
    RtQualityLevers rt_quality_now_{};   // I-0149 T3: the frame's sub-settings' levers (High's when the PT level is asked and DLSS runs; the shadows' High with DLSS and RR on), taken with rt_pt_now_
    bool rt_pt_now_{};uint32_t rt_bounces_now_{1};   // I-0132 R12f: the frame's level and bounces (the worker's, taken at the main frame's start)
    bool rr_now_{},dlss_last_rr_{};uint64_t rr_serial_{};RrGuidesConstants rr_camera_{};std::atomic<uint64_t> rr_frames_{};   // dlss_last_rr_: the last evaluated frame's feature
    static constexpr D3D12_RESOURCE_STATES kRrGuideState=D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE|D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
    bool RrFrame(const NativeModelFrameInput& input,FrameSlot& slot);
    // Inside the lighting, after the composite (GB0 to GB3 and the depth readable, the lit HDR shader-readable): the guides, then the
    // lit HDR copied as the colour before transparency.
    void EncodeRrGuides(ID3D12GraphicsCommandList* list,GraphShadow* graph);
    void LatchRrOff(uint64_t serial,const std::string& reason);
    void CloseRr() noexcept;
    void FailRtLights(const char* why) noexcept;
    void CloseRtLights() noexcept;
    // The pass into `targets` (the accumulation pair when null) (t33 the neutral white); the lighting's heap, root and bindings set again after it.
    bool EncodeRtLights(ID3D12GraphicsCommandList* list,const NativeLightingInput& input);
    uint64_t rt_path_probe_noted_{};   // I-0149 (rt-path-probe.flag): the last serial EncodeRtPath noted into the probe's ring (the render thread's; the step review's L6)
    // The list's and tiles' upload of the current recording (the check frame's second pass reads it again).
    struct RtLightsUpload {const RtLightList* list{};D3D12_GPU_VIRTUAL_ADDRESS lights{},tiles{};bool grid{};} rt_lights_uploaded_;   // reset by each EncodeNativeLighting; R8c: its grid after the records
    void FailRtSun(const char* why) noexcept;
    void CloseRtSun() noexcept;
    // I-0144 tranche 1, D-0308: the occlusion stage this frame (RtAoFrame: the main view with the traced sun, its targets and
    // slots made for the target generation and its view in the lighting mirror), whether the term is consumed and the spec variant
    // (the plan key's bits 21 to 23), the mode, the targets (two histories ping-pong, the term; shader-readable between frames), their
    // bindless views (history 0, history 1, term), their RTVs, the history this frame writes, the last serial the stage drew (its
    // history valid on the next serial only), the frames encoded and the failure (under rt_view_lock_).
    bool RtAoFrame(FrameSlot& slot);void FailRtAo(const char* why) noexcept;void CloseRtAo() noexcept;
    // I-0144 5j: this frame's cover (latched with baked_ambient_now_, before the plan key: bits 26 and 27): cover_now_ the main view's lit traced frame under a dose,
    // cover_scale_now_ with a dose under 1 (GB4's scale pass), cover_dose_now_ the dose every pass of the frame reads.
    bool cover_now_{},cover_scale_now_{};float cover_dose_now_{};
    std::atomic<uint64_t> cover_frames_{},cover_scaled_{};std::string cover_failure_;   // the failure under rt_view_lock_
    std::atomic<float> cover_factor_now_{-1.f};std::atomic<uint64_t> cover_fade_frames_{};std::chrono::steady_clock::time_point cover_fade_tick_{};bool cover_fade_ticked_{};   // RESULT-20's fade (cover_fade): the faded factor (-1 none yet), the main frame's clock
    // RESULT-21's change rows (CoverFadeChange): the last keyed lit main frame's target (-1 none yet), clock and serial, the resets since; the ring under rt_view_lock_.
    float cover_target_last_{-1.f};std::chrono::steady_clock::time_point cover_keyed_tick_{};uint64_t cover_keyed_serial_{};uint32_t cover_resets_since_{};
    std::array<CoverFadeChange,kCoverChanges> cover_changes_{};std::atomic<uint64_t> cover_change_seq_{},cover_change_dropped_{};
    Microsoft::WRL::ComPtr<ID3D12RootSignature> cover_scale_root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> cover_scale_pso_;   // GB4's scale (shaders/cover_scale.hlsl), made at first use
    bool CoverScalePipeline();   // scene_pass_velocity.cpp: made once; false (its reason in cover_failure_) on a failure
    // I-0144 12.1 step 2 (D-0338): this frame's hits without the sun (the main view's lit cutscene frame, rt_hit_sun_cutscene off), latched with
    // baked_ambient_now_; RtCutsceneHitBits() the bits those passes OR in (the sun's, and D-0368's sky rule's). rt_cutscene_hits_flip_ (the step review's M2): the hits' light as traced (this bit or the
    // share variant's 256; trace_hit's, the kind's bits 4 and 8) differs from the last main lit frame's (rt_cutscene_hits_last_): NRD's and RR's histories restart on it (their serial rules cover
    // a flip on a frame they skip), and the traced fog's (fog_light's ambient rays read the cache's cells; their own hits keep the sun); the radiance cache clears
    // itself on an update whose bit differs from its last (RtReflections::EncodeCache); the probes' ambient, fed by the cache's cells, is dropped by the frame's
    // prepare on a change of the cutscene test (13b, the render worker by default).
    // I-0144 RESULT-36: rt_cutscene_sky_now_ this frame's diffuse misses without the sky (the main view's lit cutscene frame under rt_sky_cutscene_off),
    // RtCutsceneSky the passes' call; the flip (and the cache's clear, RtReflections::EncodeCache) on either kind, rt_cutscene_hits_last_ holding the kind's bits (1 the sun, 2 the sky, 4 and 8 trace_hit's sun and sky).
    // I-0144 RESULT-37, D-0368's default: rt_cutscene_sky_all_now_ this frame's every miss without the sky (rt_sky_cutscene_all_off's), in RtCutsceneHitBits (so in the
    // bias check's key, rt_gi_mean_diagnostic_) and so trace_hit's too; the flip and the cache's clear as the other sky kind.
    bool rt_cutscene_hits_now_{},rt_cutscene_sky_now_{},rt_cutscene_sky_all_now_{},rt_cutscene_hits_flip_{};uint32_t rt_cutscene_hits_last_{};
    RtCutsceneLatch RtCutsceneLatchNow() const noexcept {return {rt_cutscene_hits_now_,rt_cutscene_sky_now_,rt_cutscene_sky_all_now_};}   // the rules are rt_cutscene_sky.h's
    uint32_t RtCutsceneHitBits() const noexcept {return RtCutsceneHitBitsOf(RtCutsceneLatchNow());}
    void RtCutsceneSky(RtReflectConstants& c) const noexcept {if(rt_cutscene_sky_now_)c.sky_diffuse[0]=0.f;}
    bool baked_ambient_now_{};   // I-0144 tranche 2 step 1: this frame's kShareRendererBakedAmbient, latched before the plan key (its bit 24)
    // I-0148 « Next » 2, S15 (the step review's M1 and L1): rt-gi-off-cycle.flag's side, read ONCE a main-view lit frame (with baked_ambient_now_, before the lighting and the path) so that one frame sees one side. True: the frame takes the traced GI out as kShareRendererNoGi
    // does at both levels, every reader alike (the RT level: EncodeRtGi's skipped compose, the water surface's predicate, ArmRtWaterLevel's return; the PT level: EncodeRtPath's kRtPathNoBounce and its bias check's share_off, which also leaves path_water, path_glass and path_crystal unarmed, as the share bit does; so a PT-level off side is more than the GI: the second step review's L2), and it is in the bias check's estimator key (RtGiMeanFrame); not in the plan key (no pass declared or recorded differs, as for the share bit).
    bool gi_cycle_off_now_{};
    // I-0144 tranche 5 (DESIGN §7, §8; step 5a.3): this frame's traced fog (RtFogFrame, latched at the frame's start with the other gates, in
    // the plan key: bit 8), its camera (RtViewCameraOf's rows, jitter included, the frame's extent), its pass after GXLightComposite
    // (EncodeRtFogApply; the composite's root CBV 3 is bound to a zero buffer in EncodeNativeLighting, before pass(3), on that frame so DS3's own fog adds nothing), the counts and
    // the failure (under rt_view_lock_; FailRtFog turns it off for the session, one journal row).
    bool RtFogFrame(const NativeModelFrameInput& input,bool lit,FrameSlot& slot);void FailRtFog(const char* why) noexcept;void CloseRtFog() noexcept;
    void EncodeRtFogApply(ID3D12GraphicsCommandList* list,GraphShadow* graph,bool serve);   // `serve`: the composite took the zero rows this frame
    D3D12_GPU_VIRTUAL_ADDRESS native_fog_composite_{};   // I-0144 tranche 5: this frame's composite cbFog block with Contrast zeroed (fog-no-contrast.flag), else 0
    // Step 5a.7: the reference sky (a readback of the sky buffer, the place's means after it, every 600th served frame, the first included, never twice for one served count: `rt_fog_sampled_` is the served
    // count it was last taken at: xyz, w 1 once written), the frame's distinct fog records (the same sampling, CPU, from input.fog: its sets and the distinct 96-byte blocks); the readback in flight (its slot's completion reads it).
    Microsoft::WRL::ComPtr<ID3D12Resource> rt_fog_readback_;std::mutex rt_fog_reference_lock_;std::array<float,kRtFogSkyFloats> rt_fog_reference_{};std::atomic<uint32_t> rt_fog_sets_{},rt_fog_records_{};
    uint64_t rt_fog_sampled_{UINT64_MAX};std::chrono::steady_clock::time_point rt_fog_place_tick_{};bool rt_fog_place_ticked_{};   // (12.1 step 3) the last fog frame's time under the place's reference (fog_misc.w's weight)
    std::vector<float> rt_fog_rows_;std::vector<uint32_t> rt_fog_first_;RtFogAlbedo rt_fog_albedo_;   // the sampling's per-set rows (FogCol, HeightFogCol, Col0: 9 floats), the first set of each distinct record (16 at most), the count (under rt_fog_reference_lock_)
    // I-0144 tranche 5b (L5): the extent of cbFog's block, the limit EncodeNativeLighting accepts and the size of the zero rows: the composite indexes cbFog by GB3.w x 255 with no bounds check.
    static constexpr size_t kNativeFogBlockLimit=32*1024;
    Microsoft::WRL::ComPtr<ID3D12Resource> native_fog_zeros_;   // C.9 (group A's step review): the composite's zero rows (kNativeFogBlockLimit); 5b (L6) made by RtFogFrame on the first fog frame, not at device setup
    // I-0144 tranche 5b (L4): the application's inputs, built in EncodeNativeLighting before the composite's rows are zeroed (a throw there leaves DS3's fog): the regions' buffer, the
    // constants (the light and count slots of this frame's volume), and the constant block the application's Bind asks for, allocated at once; `ready` set when all are made, reset each frame.
    struct RtFogApplyPrepared{D3D12_GPU_VIRTUAL_ADDRESS regions{};RtReflectConstants c{};UploadArena::Range block{};bool ready{};};
    RtFogApplyPrepared rt_fog_apply_{};
    bool rt_fog_now_{};RtViewConstants rt_fog_camera_{};std::atomic<uint64_t> rt_fog_served_{},rt_fog_missed_{},rt_fog_resets_{},rt_fog_roof_frames_{},rt_fog_path_frames_{},rt_fog_path_matter_frames_{};std::array<uint32_t,4> rt_fog_path_read_{};std::atomic<uint32_t> rt_fog_width_{},rt_fog_height_{};std::string rt_fog_failure_;
    // Steps 5a.4 and 5a.5 (DESIGN §3, §4, §6, §8): the light volume (EncodeRtFog, after the probes): the light and the count (two each, ping-pong: this
    // frame writes `rt_fog_parity_`, reads the other), the distance means, fog_sky's 16 bytes (and fog_place's after them, kRtFogSkyBytes); their bindless views (light UAV x2, SRV x2, count UAV x2,
    // SRV x2, means UAV, SRV, the sky's UAV, the height means' UAV, SRV); the volume's extent made for; `rt_fog_reset_now_` this frame's reset (the first frame, a made volume, a serial
    // gap, the velocity's cut or none), the last encoded fog frame's serial and camera rows (the history's: fog_previous). Slots: 0-1 light UAV, 2-3 light SRV, 4-5 count UAV, 6-7 count SRV, 8 means UAV, 9 means SRV, 10 sky UAV, 11 height means UAV, 12 height means SRV, 13-14 shadow ratio UAV, 15-16 shadow ratio SRV (5b.2).
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,2> rt_fog_light_,rt_fog_count_;
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,2> rt_fog_ratio_;   // I-0144 tranche 5b.2: the local lights' shadow ratio (R16G16_FLOAT: ratio, count), ping-pong like the light
    Microsoft::WRL::ComPtr<ID3D12Resource> rt_fog_mean_,rt_fog_mean_h_,rt_fog_sky_;
    // I-0144 tranche 5m: the matter's textures (R16_FLOAT volumes: the density factor m, fog_solve's optical-depth ratio R; made only with kRtFogNoise or kRtFogGround), the noise's 64^3 R8_UNORM texture
    // (made once, with kRtFogNoise; `rt_fog_noise_upload_` its CPU bytes' upload buffer until the copy is recorded, `rt_fog_noise_pending_`), slots 17 density UAV, 18 SRV, 19 ratio UAV, 20 SRV, 21 noise SRV.
    // I-0144 12.1, D-0339 F5: the dust's volume (RGBA16F, the fog volume's extent: fog_solve's mean light and optical depth along the column, made with the dust's flag, `rt_fog_dust_tex_`), slots 22 its UAV, 23 its SRV; the noise (21) is made with it too.
    // D-0339 F6: the motes' direct light a cell (RGBA16F, fog_solve's; `rt_fog_mote_tex_`, made with rt-fog-motes.flag), slots 24 its UAV, 25 its SRV.
    // I-0144 12.1 suite 8: the cells' roof values (R32_FLOAT, fog_roof's, read by fog_solve through the same UAV; `rt_fog_roof_tex_`, made with rt_fog_roof_cells and the dust's volume, kept in UNORDERED_ACCESS), slot 26 its UAV.
    // I-0149 T7 (rt-path-medium.flag): the paths' three volumes (RGBA16F, fog_solve_medium's; `rt_fog_path_tex_`: the light, the local light, the matter, the last made with the dust's volume), slots 27 to 32
    // (each its UAV then its SRV).
    Microsoft::WRL::ComPtr<ID3D12Resource> rt_fog_density_tex_,rt_fog_tau_tex_,rt_fog_noise_tex_,rt_fog_noise_upload_,rt_fog_dust_tex_,rt_fog_mote_tex_,rt_fog_roof_tex_;bool rt_fog_noise_pending_{};
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,3> rt_fog_path_tex_;
    std::array<uint32_t,33> rt_fog_slots_{BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,
        BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,
        BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,
        BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,
        BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none,BindlessIndices::none};
    float rt_fog_mist_share_{-1.f},rt_fog_mist_other_{};std::chrono::steady_clock::time_point rt_fog_mist_tick_{};bool rt_fog_mist_ticked_{};   // D-0339: the place level's fade (RtFogMistFade's weight, the frame's normal-mist share, the last frame's time)
    uint32_t rt_fog_dust_now_{};   // I-0144 12.1, D-0339: the frame's proposal bits, F5's dust, F6's motes and their strict gate, F2's far light, F7's Contrast and the covered test, not the dust alone (RtFogDustMode(the frame's rt_cutscene, its view's motes' place, its view's mist level by place)), latched by RtFogFrame for RtFogConstants (NativeLightingInput has no cutscene flag)
    uint32_t rt_fog_extent_[2]{};uint32_t rt_fog_parity_{},rt_fog_current_{};uint64_t rt_fog_input_serial_{};bool rt_fog_reset_now_{},rt_fog_asked_now_{};uint64_t rt_fog_serial_{UINT64_MAX};std::array<float,16> rt_fog_previous_{};
    uint32_t rt_fog_local_mode_{};   // I-0144 tranche 5b.2: this frame's kRtFogLocal and kRtFogLocalUnshadowed bits, latched by RtFogFrame (RtFogConstants writes them; the ratio's target follows them, its volumes the lights asked); 12.1 step 3: none in a cutscene's view (D-0336)
    std::atomic<bool> rt_fog_latched_{};   // I-0144 tranche 5b.2 (the final review's M1): FailRtFog ran this session (never cleared): RtFogFrame then asks and misses every main-view lit frame (cause 16)
    std::wstring rt_fog_dump_file_;   // I-0144 5b.2's launch states: this frame's base name for rt-fog-dump.flag's files (the control view's, rt_view_file), empty on most frames
    // I-0144 5c.3 (PLAN-5C): this frame's veil passes, bit 1 the sky's, bit 2 the water's (RtVeilFrame, RtVeilWater: latched before the plan key, bits 28 and 29; main view only); the depth taken at the forward block's start (R32G8X24
    // typeless, rest state PIXEL_SHADER_RESOURCE | NON_PIXEL_SHADER_RESOURCE, `rt_veil_depth_`) with its bindless SRV (`rt_veil_depth_slot_`), and the readable depth t56 holds (`rt_veil_water_copy_`, held, with its SRV
    // `rt_veil_water_slot_`); `rt_fog_applied_now_` fog_apply was drawn this frame (the veil's precondition: a frame the traced fog served). Render thread.
    uint32_t RtVeilFrame(const NativeModelFrameInput& input,bool lit,FrameSlot& slot);void RtVeilWater(const NativeModelFrameInput& input,bool water_frame,FrameSlot& slot);
    void MakeRtVeilDepth(BindlessHeap& heap,FrameSlot& slot);void MakeRtVeilWater(BindlessHeap& heap,ID3D12Resource* copy);void CloseRtVeil() noexcept;
    void FailRtFogVeil(unsigned mode,const char* why) noexcept;   // mode 0 the sky's tool, 1 the water's, 2 both
    bool EncodeRtFogVeil(ID3D12GraphicsCommandList* list,unsigned mode,const NativeModelFrameInput& input,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor);   // mode 0 the sky, 1 the water; false: not drawn (counted)
    uint32_t rt_veil_now_{};bool rt_fog_applied_now_{};bool rt_fog_composite_now_{};std::atomic<uint64_t> rt_fog_composite_{};   // rt_fog_composite_now_: share bit 33554432 took this frame (EncodeNativeLighting)
    Microsoft::WRL::ComPtr<ID3D12Resource> rt_veil_depth_,rt_veil_water_copy_;uint32_t rt_veil_depth_slot_{BindlessIndices::none},rt_veil_water_slot_{BindlessIndices::none};
    // Step review 34's M1: the sky's veil picks the pixels a 0x1F row drew over the background: the lit HDR copied at the forward block's start ([0]) and right after its 0x1F rows ([1]), the HDR's format,
    // rest state PIXEL_SHADER_RESOURCE, each with its bindless SRV; made with the depth copy (MakeRtVeilDepth).
    // D-0339 F7: the lit HDR's copy before fog_apply (its format, the render extent, its bindless SRV), made by RtFogFrame on a frame with kRtFogContrast (MakeRtFogLit); rt_fog_lit_now_ the frame's copy pass (keyed by its declaration rt_fog_lit (scene_pass_frame.cpp's graph Declare, no bit)).
    Microsoft::WRL::ComPtr<ID3D12Resource> rt_fog_lit_;uint32_t rt_fog_lit_slot_{BindlessIndices::none};bool rt_fog_lit_now_{};void MakeRtFogLit(BindlessHeap& heap,FrameSlot& slot);
    Microsoft::WRL::ComPtr<ID3D12Resource> rt_veil_hdr_[2];uint32_t rt_veil_hdr_slot_[2]{BindlessIndices::none,BindlessIndices::none};
    std::atomic<uint64_t> rt_fog_veil_frames_[2]{},rt_fog_veil_refused_[2][kRtFogVeilReasons]{};std::string rt_fog_veil_failure_;   // the failure under rt_view_lock_ (the first one)
    bool rt_fog_failed_once_{};   // I-0144 tranche 5b.1: rt-fog-fail-once.flag's failure done (once a session, not reset by CloseRtFog); `rt_fog_asked_now_`: this main-view lit frame was asked for the fog (cause 16's input, EncodeNativeLighting)
    RtReflectConstants RtFogConstants(const NativeLightingInput& input) const;   // the frame's reflections' constants with the fog's rows (the light volume's write side: parity; EncodeNativeLighting's preparation of rt_fog_apply_ rebinds the current)
    bool EncodeRtFog(ID3D12GraphicsCommandList* list,const NativeLightingInput& input,GraphShadow* graph,bool serve);   // `serve`: the frame's preconditions hold; false: not encoded (the application counts it missed)
    RtOcclusion rt_ao_pass_;bool rt_ao_now_{},rt_ao_used_{},rt_ao_spec_now_{},rt_ao_fresh_{},rt_ao_fine_off_{};uint32_t rt_ao_mode_{kRtAoFine|kRtAoTraced};
    // rt_ao_fine_off_: the last drawn frame's fine term off (EncodeRtAo: a change restarts the history).
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,2> rt_ao_history_;Microsoft::WRL::ComPtr<ID3D12Resource> rt_ao_term_;Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rt_ao_rtvs_;
    std::array<uint32_t,3> rt_ao_slots_{BindlessIndices::none,BindlessIndices::none,BindlessIndices::none};
    uint64_t rt_ao_generation_{UINT64_MAX},rt_ao_serial_{UINT64_MAX},rt_ao_made_{};uint32_t rt_ao_parity_{};
    const ID3D12DescriptorHeap* rt_ao_mirror_{};uint64_t rt_ao_mirror_made_{UINT64_MAX};   // the mirror and the targets' making its view names
    bool mask_sun_unmasked_{};   // this frame's class-0 composite override (EncodeNativeShadowMask's), for the second composite
    std::atomic<uint64_t> rt_ao_frames_{};std::string rt_ao_failure_;
    // I-0144 tranche 1 (the crash review): the term written and consumed this frame (EncodeNativeShadowMask; its readers, the second
    // composite and the local lights, test it alone), and the main view's last reason the stage did not encode (kRtAoIdle*, the
    // periodic native_rt_ao row's `idle`): "not yet" until the first main-view frame that asks, "failed" kept once FailRtAo set it
    // (the second step review's L1); NoTrace the sun's rays not drawn this frame (no top level, a refused camera or sun, its trace
    // failed), NoInputs the stage's own (no open heap, top level or camera: the second step review's L4).
    bool rt_ao_term_now_{};std::atomic<uint32_t> rt_ao_idle_{kRtAoIdleNotYet};
    static constexpr uint32_t kRtAoIdleNone=0,kRtAoIdleNotYet=1,kRtAoIdleOff=2,kRtAoIdleUnlit=3,kRtAoIdleNoSun=4,kRtAoIdleNoEntry=5,
        kRtAoIdleNoHeap=6,kRtAoIdleNoTrace=7,kRtAoIdleNoInputs=8,kRtAoIdleFailed=9,kRtAoIdlePt=10;
    void RtAoIdle(uint32_t why) noexcept {
        if(view_==&main_view_ && rt_ao_idle_.load(std::memory_order_relaxed)!=kRtAoIdleFailed)rt_ao_idle_.store(why,std::memory_order_relaxed);}
    // I-0144 tranche 1 (part C): the last record SetRtAoRecord gave and whether it was read, the values in use (under rt_view_lock_),
    // the frames on the defaults and the frames "off" (the counters atomic).
    RtAoRecord rt_ao_record_{};bool rt_ao_record_ok_{};RtAoSettings rt_ao_in_use_{};std::atomic<uint64_t> rt_ao_record_misses_{},rt_ao_record_offs_{};
    // I-0144 tranche 1 round 2 (the third step review's L2): LocalCastNow() and SpecHorizonNow() latched at the frame's start.
    bool rt_local_cast_now_{},rt_spec_horizon_now_{};
    void EncodeRtView(ID3D12GraphicsCommandList* list,FrameSlot& slot,const NativeModelFrameInput& input,GraphShadow* graph);
    void CloseRtView() noexcept;
    void OpenNativeLightOrganize(const NativeLightingInput& input);   // the root and pipeline, before the plan key
    // Returns whether the grid was built this frame (the forward rows then read it).
    bool EncodeNativeLightOrganize(ID3D12GraphicsCommandList* list,const NativeLightingInput& input);
    bool NativeLightOrganizeReady(const NativeLightingInput& input) const;   // the frame plan's key holds it
    // DECALS-PAINT-READY rung 2: the paint pass's depth (D32, one per target edge, cleared to 1.0 for each paint; the original's
    // pooled D32S8 +0x38), render thread only.
    std::map<uint32_t,DepthAtlas> paint_depths_;
    Microsoft::WRL::ComPtr<ID3D12Resource> water_depth_copy_;   // WT-2
    Microsoft::WRL::ComPtr<ID3D12Resource> effect_depth_copy_;   // I-0113 tranche 15: the depth the effects sample (render thread)
    // I-0113 tranche 17 (STUDY-PASS-31): pass 0x31's half-size layer (render thread): its colour target (R16G16B16A16, resting in
    // RENDER_TARGET) and depth (D32S8, resting in DEPTH_WRITE), their views (RTV; DSV writable then read-only; a shader-visible
    // table written by the frame: the depth copy for the downsample; the colour, the main depth and the half depth for the
    // composite), the downsample and the plain and bilateral composite pipelines (STUDY-T17-LAYER-ALPHA §5b).
    struct EffectLayer {
        Microsoft::WRL::ComPtr<ID3D12Resource> color,depth;
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtv,dsv,table;
        Microsoft::WRL::ComPtr<ID3D12RootSignature> root;Microsoft::WRL::ComPtr<ID3D12PipelineState> downsample,composite,bilateral;
        ID3D12Resource* viewed_copy{};ID3D12Resource* viewed_depth{};uint32_t width{},height{};uint64_t generation{},viewed_generation{};
    } effect_layer_;
    bool EffectLayerReady();   // made at the render extent's half (a size change remakes it); false on a failure (kept until Close, reported as the effects' last failure)
    std::string effect_layer_failure_;
    std::mutex water_depth_lock_;   // I-0105 step review: WaterDepthCopy is called by the parallel admission's workers
    void EncodeNativePaint(ID3D12GraphicsCommandList* list,const NativeModelFrameInput& input,NativeModelConstantUploads& uploads,const NativeModelFrameAddresses& frame);
    void EncodeNativeDecals(ID3D12GraphicsCommandList* list,const NativeModelFrameInput& input,NativeModelConstantUploads& uploads,
        const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor);
    void NoteTargetBytes();std::vector<uint64_t> target_bytes_key_;   // phase E E0: the generations last measured
    bool graph_shadow_enabled_{};GraphShadow graph_shadow_;   // E2: recording thread
    std::optional<DisplayBlobs> display_blobs_;DisplayStage display_;std::atomic<bool> display_failed_{},display_open_{};std::string display_failure_;   // W3: recording thread (the flags read by the owner)
    bool DisplayReady();   // W3: opens the stage at the presentation extent on first use; false: straight to the back buffer
    // I-0138 tranche 5: the HDR10 output. The request (before Start), the screen's answer and the peak (Start and Resize, the
    // worker quiesced), the stage (recording thread, opened by the first frame of an HDR10 chain).
    hdr::Request hdr_request_;hdr::Display hdr_display_;float hdr_peak_{};OutputStage output_;
    // hdr_display_, presenter_.hdr_wanted and hdr_peak_ from the request and the window's screen. The step review's M1: the chain is
    // asked 10-bit only once the display stage (at the presentation's extent given) and the output stage are open, since no other
    // pass can write a 10-bit back buffer; hdr_refusal_ names why an asked HDR10 chain is not asked of the presenter (L3).
    // A probe that does not find the window's screen (a window hidden or going away) keeps the last answer; a screen whose
    // answer changed lets a chain that had refused the colour space be asked again (the third step review's L2).
    // hdr_probe_fresh_: SetHdrOutputLive's probe serves the Resize it calls (one probe a switch: L3).
    void ProbeHdrOutput(HWND window,uint32_t width,uint32_t height);std::string hdr_refusal_;bool hdr_probe_fresh_{};
    Microsoft::WRL::ComPtr<IDXGIFactory1> hdr_factory_;HMONITOR hdr_monitor_{};   // the last probe's (HdrOutputStale)
    // True on a chain whose buffers are R10G10B10A2 (the stage opened on first use, its float picture at the presentation's
    // extent); such a chain without the display stage, the output stage or that picture has no pass that can write its back
    // buffer: it throws (the frame's refusal).
    bool HdrOutputReady(bool display);
    // The frame's 8-bit picture (the display stage's intermediate, PIXEL_SHADER_RESOURCE) into the float picture.
    void RecordHdrCopy(ID3D12GraphicsCommandList* list,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor);
    // The tone map's HDR pipelines for this frame; a failure is kept for the session. RecordHdrScene: the float picture through
    // the output transform into `target`.
    bool HdrToneReady();
    void RecordHdrScene(ID3D12GraphicsCommandList* list,uint64_t serial,D3D12_CPU_DESCRIPTOR_HANDLE target,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor);
    std::atomic<bool> hdr_scene_failed_{};std::string hdr_scene_failure_;std::atomic<uint64_t> ui_format_skips_{};
    std::atomic<bool> tone_look_failed_{};std::string tone_look_failure_;   // I-0138 tranche 6 (the failure written before the flag)
    // I-0132 R12a: the overlay, opened on the recording thread at the first frame that has one; a failure turns it off for the
    // session (its reason kept). RecordOverlay draws it into `target` (RENDER_TARGET, the presentation's extent).
    // R12e: the screen layer's own latch, screen_layer_failed_ (the final review's L3).
    OverlayPass overlay_,screen_layer_,tint_layer_;bool overlay_failed_{},screen_layer_failed_{};std::string overlay_failure_;mutable std::mutex overlay_failure_lock_;
    std::shared_ptr<const overlay::Frame> OverlaySnapshot();   // the frame's overlay (null: none), taken once (the step review's H1)
    // `pass`: the overlay, or the screen layer (R12e, its screen blend), each opened at its first frame.
    void RecordOverlay(ID3D12GraphicsCommandList* list,D3D12_CPU_DESCRIPTOR_HANDLE target,FrameSlot& slot,const std::shared_ptr<const overlay::Frame>& frame,OverlayPass& pass,bool float_target);   // float_target: an HDR10 chain's float picture
    // W6 GL-7: the glow stage on the recording thread, opened from the first frame's pinned programmes at the presentation extent
    // (Resize follows it); a failure is kept for the session and the frames have no glow.
    GlowStage glow_;std::atomic<bool> glow_failed_{};std::string glow_failure_;
    // I-0132 R12f: NIS's sharpening (Streamline's sl.nis) on the tone-mapped 8-bit colour: its copy (NON_PIXEL_SHADER_RESOURCE between
    // frames) and its output (UNORDERED_ACCESS between frames), at the presentation's extent, made at its first frame; NisTargets says
    // whether a frame can run it.
    Microsoft::WRL::ComPtr<ID3D12Resource> nis_in_,nis_out_;std::atomic<uint64_t> nis_frames_{};bool NisTargets();
    // I-0132 R11j: the TAA (opened at its first frame; a failure latches it off for the session, its row once), the serial it last
    // resolved (a gap resets its history).
    TaaStage taa_;std::atomic<bool> taa_failed_{};uint64_t taa_last_serial_{};bool TaaReady(uint64_t serial);
    // I-0140 tranche 40 (D-0305): each menu view's TAA, by its target (views of one extent share a context but not a history): its
    // stage (its history pair, opened at its first frame), the numbered frame it last resolved (a gap, the view's first frame or a
    // view at a reused address, resets) and the selection version it last resolved (a repeated version: the same picture, resolved
    // with no motion, its history kept). One left unused 600 frames retires (its viewport parked, menu_dlss_parked_). A failure latches every menu view's TAA off for the session,
    // its row once (native_menu_taa_latched_off); the counts for the periodic row native_menu_taa_frames.
    // Its DLAA (the option's DLSS mode): the view's Streamline viewport (2 and up, 0 none yet), the inputs it was evaluated on (other
    // resources take a new viewport: Streamline keeps views by address), the viewport it last evaluated (a new one resets) and whether
    // the last frame was DLAA's (a switch resets the one taken); a viewport adopted (MenuDlssViewport) or taken away resets; a viewport left for other inputs retires for 600 frames before its resources are freed (no list in flight then) and its number is reused.
    struct MenuTaa {std::unique_ptr<TaaStage> stage;uint64_t last_frame{},last_version{UINT64_MAX};uint32_t dlss_viewport{},dlss_evaluated{};std::array<ID3D12Resource*,4> dlss_inputs{};std::array<uint64_t,2> dlss_made{};bool dlss_last{},last_own{};};   // last_own: I-0140 tranche 41, the last TAA resolve its own samples
    std::unordered_map<ID3D12Resource*,MenuTaa> menu_taa_;std::atomic<bool> menu_taa_failed_{},menu_dlss_failed_{},menu_dlss_sharpen_failed_{},menu_dlss_full_told_{};
    std::vector<std::pair<uint32_t,uint64_t>> menu_dlss_retired_;   // (viewport, the numbered frame it retired)
    std::atomic<uint64_t> menu_taa_frames_{},menu_taa_resets_{},menu_dlss_frames_{},menu_aa_repeats_{};
    // A view's DLAA viewport kept when its entry retires, for the next entry on the same inputs (a menu's next opening: a new target, the
    // context's resources; Streamline's feature not made again, the final review's M1); the four last kept, each at most 36000 frames
    // and while its context lives.
    struct ParkedDlss {uint32_t viewport{};std::array<ID3D12Resource*,4> inputs{};std::array<uint64_t,2> made{};uint64_t since{};};
    std::vector<ParkedDlss> menu_dlss_parked_;
    TaaStage* MenuTaaFor(ID3D12Resource* target,uint64_t serial);   // the view's stage, open; null (latched) on a failure
    void SweepMenuAa(ID3D12Resource* target);   // every menu view's, main and no-world frame, the list open (target null but a view's)
    uint64_t menu_aa_creations_{};   // renderer-wide: a context's TAA output's creation number (ViewContext::taa_made)
    // An entry without one takes a parked viewport on its inputs, else one an entry idle since the last frame holds on them (taken from it),
    // else a free number, else the oldest parked one's; 0: none (the TAA then; its row once). `made`: the context's target generation and its TAA output's renderer-wide creation number
    // (ViewContext::taa_made).
    uint32_t MenuDlssViewport(MenuTaa& entry,const std::array<ID3D12Resource*,4>& inputs,const std::array<uint64_t,2>& made,uint64_t serial);
    void LatchMenuDlssOff(uint64_t serial,const std::string& reason);
    void MenuTaaResources();   // the current context's TAA targets and views (throws: the caller latches)
    void LatchMenuTaaOff(uint64_t serial,const std::string& reason);
    void VelocityPipelines();   // the resolve's root and pipeline (and the main view's heaps), shared by the menu views' TAA
    // I-0113 tranche 39 (STUDY-REACTIVE-MASK): the TAA's reactive base, the lit HDR copied once the 0x1F, 0x21 and 0x22 rows (and the
    // water) are drawn, before the 0x29 rows and the effects, on a TAA frame; at the render extent in the HDR's format,
    // PIXEL_SHADER_RESOURCE|NON_PIXEL_SHADER_RESOURCE between frames; remade at a new extent. A refused creation leaves the TAA without
    // it for the session (native_taa_reactive_off).
    Microsoft::WRL::ComPtr<ID3D12Resource> taa_base_;bool taa_base_failed_{};
    void NativeTaaBase();
    void CopyTaaBase(ID3D12GraphicsCommandList* list);   // from the lit HDR in RENDER_TARGET, left so
    // I-0140 (gap 23): the TAA's fade mask (model_draw.h kFadeMaskFormat) on a TAA frame with the reactive base and rows whose model's
    // fade moved (fade_mask_draws): at the render extent, cleared to 1, 0 where such a row draws (its fade-mask pipeline, after the forward and effect
    // rows); PIXEL_SHADER_RESOURCE|NON_PIXEL_SHADER_RESOURCE between frames; remade at a new extent; a refused creation latches it off
    // for the session (native_taa_fade_mask_off).
    Microsoft::WRL::ComPtr<ID3D12Resource> taa_fade_mask_;Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> taa_fade_mask_rtv_;bool taa_fade_mask_failed_{};
    std::atomic<uint64_t> taa_fade_frames_{},taa_fade_rows_{};   // its final review's L3: the frames the TAA read a mask on, the rows drawn into it (native_taa_frames)
    void NativeTaaFadeMask();
    void EncodeTaaFadeMask(ID3D12GraphicsCommandList* list,const NativeModelFrameInput& input,const NativeModelFrameAddresses& frame,
        NativeModelConstantUploads& uploads,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor);
    std::atomic<bool> dlss_sharpen_failed_{};   // I-0132 R12c: the sharpening after DLSS (TaaStage::RecordSharpen), latched off on a failure
    void LatchTaaOff(uint64_t serial,const std::string& reason);
    EffectStage effects_;std::string effects_failure_;   // FFX-DRAW N6 (render thread)
    mutable std::mutex effects_lock_;EffectStage::Stats effects_stats_;std::string effects_last_failure_;   // copies for EffectSummary
    // I-0127 (effect-measure.flag): the frames since the last TakeEffectMeasure (under effects_lock_); the GPU times from two
    // timestamps a slot around the effect block (the stage, its interleaved 0x29 rows, its copies and the 0x31 layer), read at
    // the slot's release.
    EffectMeasureWindow effects_window_;
    Microsoft::WRL::ComPtr<ID3D12QueryHeap> effect_queries_;Microsoft::WRL::ComPtr<ID3D12Resource> effect_query_readback_;uint64_t effect_query_frequency_{};bool effect_query_failed_{};
    // I-0113 tranche 29 (effect-scan.flag): the scans' window (under effects_lock_) and one readback buffer a slot and stage, kept
    // while the picture's footprint is unchanged (a slot's buffer is read by its own completion before the slot records again).
    static constexpr size_t kEffectScanRows=256;EffectScanWindow effect_scan_;
    // A buffer that cannot be made latches effect_scan_failed_ for the device (the step review's L1: no retry a frame).
    std::array<std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,4>,max_frame_slots> effect_scan_readback_{};uint64_t effect_scan_bytes_{};bool effect_scan_failed_{};
    void RecordEffectScan(ID3D12GraphicsCommandList* list,FrameSlot& slot,ID3D12Resource* target,D3D12_RESOURCE_STATES state,uint32_t stage,uint32_t pass,uint64_t serial);
    // I-0113 tranche 30 (effect-scan-draws.flag): the per-statement count (EffectDrawScanRow). Begin clears this slot's counts
    // and writes the HDR's view (false: not scanned this frame, the objects could not be made: latched for the device); Point
    // records one count (the HDR from RENDER_TARGET and back, local barriers; sets its own heap, root and pipeline: the caller
    // binds its state again); End copies the counts into the slot's readback, read at the slot's release.
    static constexpr uint32_t kEffectDrawScanPoints=1024,kEffectDrawScanStride=64,kEffectDrawScanGrowth=16;static constexpr size_t kEffectDrawScanRows=512;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> draw_scan_root_;Microsoft::WRL::ComPtr<ID3D12PipelineState> draw_scan_pso_;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> draw_scan_views_;Microsoft::WRL::ComPtr<ID3D12Resource> draw_scan_counts_;
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,max_frame_slots> draw_scan_readback_{};bool draw_scan_failed_{};
    std::vector<EffectDrawScanPoint> draw_scan_points_;ID3D12Resource* draw_scan_target_{};uint32_t draw_scan_width_{},draw_scan_height_{};
    bool BeginEffectDrawScan(ID3D12GraphicsCommandList* list,FrameSlot& slot,ID3D12Resource* hdr);
    void RecordEffectDrawScanPoint(ID3D12GraphicsCommandList* list,uint32_t kind,int32_t pass,uint32_t key,const NativeEffectDraw* draw);
    void EndEffectDrawScan(ID3D12GraphicsCommandList* list,FrameSlot& slot,uint64_t serial);
    bool GlowReady(const NativeGlowInput& input);
    // W10 TM-2; I-0138 tranche 1 (ROADMAP workstream 11): our tone-map pass on the recording thread, opened from the first frame
    // that carries the tone-map input; a failure is kept for the session and the frames keep the sRGB composition (tranche 8: the
    // original's programmes and their stages, TonemapStage and GradingStage, are gone from the module).
    std::atomic<bool> tonemap_failed_{};std::string tonemap_failure_;
    PostToneStage post_tone_;
    // I-0132 R11h: the automatic exposure (on by default, D-0264: the tone-map input's auto_exposure); a failure latches it off for the session
    // (the tone map then runs with the area's own exposure); its last reading and failure under auto_exposure_lock_ for the collect's row.
    AutoExposureStage auto_exposure_;std::atomic<bool> auto_exposure_failed_{};
    mutable std::mutex auto_exposure_lock_;std::string auto_exposure_failure_;AutoExposureReading auto_exposure_reading_{};
    GlareStage glare_family_;std::atomic<bool> glare_family_failed_{};   // W10 GL-3
    bool glare_cut_pending_{};   // I-0138 tranche 8f: a camera cut not yet given to the glare stage (a frame without glare draws keeps it)
    GlareStage dof_stage_;std::atomic<bool> dof_failed_{};std::string dof_failure_;   // W10 DF-4: the depth of field (a second glare stage)
    GlareStage motionblur_stage_;std::atomic<bool> motionblur_failed_{};std::string motionblur_failure_;   // W10 MB-4: the motion blur (a third glare stage)
    // W10 GR: the colour grading, our pass's LUT side, opened from the first frame that carries a LUT; a failure is kept for the
    // session and the frames keep the ungraded tone map.
    std::atomic<bool> grading_failed_{};std::string grading_failure_;
    std::atomic<bool> grading_blend_failed_{};std::string grading_blend_failure_;   // I-0144 12.1 suite 10
    bool GradingReady(const NativeGradingInput& input);
    bool TonemapReady(const NativeTonemapInput& input);
    // I-0126 R7c (D-0251; W8 AO-7 before): the mask stage on the recording thread, opened from the first frame whose mask input is
    // ready at the render extent (Resize follows it); a failure is kept for the session. The target bytes are published for the owner's row.
    MaskStage mask_;std::atomic<bool> mask_failed_{};std::string mask_failure_;std::atomic<uint64_t> mask_target_bytes_{};
    bool MaskReady();
    void FinishGraphShadow(GraphShadow& graph);   // E2/E3: End, the rows and the counters of one shadowed recording
    void DeclareViewGraph(GraphShadow& graph,bool lit);   // E2: a view context's G-buffer, depth and lighting resources
    bool native_neutral_ready_{};   // E5: the 1x1 neutral images cleared after their creation (then shader-readable for good)
    uint64_t graph_recordings_{};   // E2: the serial of a shadowed movie recording
    std::atomic<uint64_t> graph_shadow_frames_{},graph_shadow_mismatch_frames_{},graph_shadow_uses_{},graph_executed_frames_{},graph_barriers_{},graph_barrier_calls_{};
    std::mutex graph_shadow_lock_;std::vector<std::string> graph_shadow_rows_;
};
}
