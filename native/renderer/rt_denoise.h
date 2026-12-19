#pragma once
// I-0126 R7c (R7-PLAN §7, D-0252): NVIDIA's NRD denoising the traced GI on the frames Ray Reconstruction does not denoise; I-0132 R11
// (Thomas, 2026-11-09 09:24: « NRD, qui s'active quand le RR est désactivé puis passe le relais au RR »): REBLUR_DIFFUSE_SPECULAR, the
// traced specular with it. NRD makes no graphics call: it describes its pipelines, its texture pools and each frame's dispatches, which this stage
// records with the engine's own D3D12 objects (its root signature, its descriptor heaps, its textures, its barriers). The library
// and its programmes are compiled by Build-GameBootstrap.ps1 from NRD 4.17.3's sources outside the repository (nrd_shaders.h maps
// each pipeline's shaderIdentifier to its DXIL). This software contains source code provided by NVIDIA Corporation.
#include "backend.h"
#include <array>
#include <atomic>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace nrd {struct Instance;}

namespace ds3native {
// The signal pass's targets (rt_reflect.hlsl's nrd_signal), NRD's inputs, in this order: IN_DIFF_RADIANCE_HITDIST (the GI's radiance
// demodulated, its normalized hit distance), IN_NORMAL_ROUGHNESS (NRD_FrontEnd_PackNormalAndRoughness, NRD_NORMAL_ENCODING 2),
// IN_VIEWZ (the view's +Z distance), IN_MV (pixels, previous minus current), IN_SPEC_RADIANCE_HITDIST (the specular lobe's radiance
// before its term, its normalized hit distance). The outputs OUT_DIFF_RADIANCE_HITDIST and OUT_SPEC_RADIANCE_HITDIST are RGBA16F.
inline constexpr uint32_t kRtDenoiseInputs=5,kRtDenoiseOutputs=2;
inline constexpr std::array<DXGI_FORMAT,kRtDenoiseInputs> kRtDenoiseInputFormats{DXGI_FORMAT_R16G16B16A16_FLOAT,DXGI_FORMAT_R10G10B10A2_UNORM,
    DXGI_FORMAT_R32_FLOAT,DXGI_FORMAT_R16G16_FLOAT,DXGI_FORMAT_R16G16B16A16_FLOAT};
inline constexpr DXGI_FORMAT kRtDenoiseOutputFormat=DXGI_FORMAT_R16G16B16A16_FLOAT;
enum class RtDenoised : uint32_t {Diffuse=0,Specular=1};
// REBLUR's hit distance normalization (ReblurHitDistanceParameters: A, B, C), given to NRD and to the signal pass alike.
inline constexpr std::array<float,3> kRtDenoiseHitDistance{3.0f,0.1f,20.0f};
// What a pixel past this view Z holds is not denoised (the sky: the signal pass writes kRtDenoiseSkyZ there).
inline constexpr float kRtDenoiseRange=1.0e5f,kRtDenoiseSkyZ=2.0e5f;
// I-0148 H2 (test tools of a bounded run, set at startup, off by default, on NRD's frames): REBLUR's settings that may lose a one-ray
// signal's energy, each turned off or eased apart (the diffuse and the specular alike, one ReblurSettings, but the pre-pass): the
// history fix's anti-firefly clamp (rt-nrd-no-firefly.flag), the slow history's clamp to the fast one (maxFastAccumulatedFrameNum =
// maxAccumulatedFrameNum, rt-nrd-no-fast-clamp.flag), the diffuse pre-pass blur (rt-nrd-no-prepass.flag), the temporal stabilization
// and its history clamp (maxStabilizedFrameNum 0, rt-nrd-no-stabilize.flag), the temporal accumulation's firefly suppressor eased to
// the top of its range (fireflySuppressorMinRelativeScale 3, rt-nrd-firefly-3.flag; maxBlurRadius 0 turns it off, below). « Next » 1 (the hit distance's
// weight in the spatial passes, REBLUR_Common_SpatialFilter.hlsli): minHitDistanceWeight at its maximum 0.2 (rt-nrd-hitdist-weight-max.flag).
// The flat hit distance and flat signal tools (rt_denoise_test_bits 64, 128, 256; nrd_signal read them as hit_distance.w 1, 2, 4) retired with H2's close (I-0148 RESULT; their code at 6fc5fd746).
// I-0148 S16's rt-nrd-relax-diffuse.flag (RELAX_DIFFUSE beside REBLUR_SPECULAR on NRD's frames) retired after its slot (the final review's L4, M1): its code at 4be748118.
inline constexpr uint32_t kRtDenoiseNoFirefly=1,kRtDenoiseNoFastClamp=2,kRtDenoiseNoPrepass=4,kRtDenoiseNoStabilize=8,kRtDenoiseFirefly3=16,
    kRtDenoiseHitWeightMax=32,kRtDenoiseNoBlur=512,kRtDenoiseBlur8=1024;
// I-0148 « Next » 1 (H2, the lane B's third thread): REBLUR's history is its post-blur's output (Reblur_DiffuseSpecular.hpp: « Post-blur »
// writes DIFF_HISTORY), so its spatial passes act again on every frame's history; their radius set apart: the blur and post-blur's
// maxBlurRadius and minBlurRadius 0 (rt-nrd-no-blur.flag: the centre's tap alone) or maxBlurRadius 8 (rt-nrd-blur-8.flag; 30 its
// default; refused beside rt-nrd-no-blur). Not the radius alone (the step review's M1, NRD 4.17.3): the temporal accumulation's firefly
// suppressor is scaled by gMaxBlurRadius (REBLUR_TemporalAccumulation.cs.hlsl 935: off at 0, weaker at 8); the fast history's clamp's
// sigma scale goes from 2 to 3 at a radius 0 (Reblur.cpp 373, the history fix's); minBlurRadius 0 lowers the pre-pass's floor too
// (REBLUR_Common_SpatialFilter.hlsli 120: 1 pixel to 0; its radius, 30, unchanged). The second step review's L2: the same factor at 0 also
// lifts the temporal accumulation's clamp of the hit distance to its history (947), which sets the history fix's stride (hitDistFactor),
// so no-blur moves the history fix's footprint too; the specular is touched alike (its pre-pass floor, its blur and post-blur, its
// anti-firefly, 795): a result under these tools is the radius's and these together.
inline std::atomic<uint32_t> rt_denoise_test_bits{};
// One frame's camera for NRD: column-major (a column vector), unjittered; jitter in pixels ([-0.5, 0.5]); `restart` drops the
// history (a cut, a size change, a gap in the frames NRD served).
struct RtDenoiseCamera {
    std::array<float,16> view_to_clip{},world_to_view{};
    std::array<float,2> jitter{};
    bool restart{};
};
class RtDenoiser {
public:
    RtDenoiser()=default;
    RtDenoiser(const RtDenoiser&)=delete;
    RtDenoiser& operator=(const RtDenoiser&)=delete;
    ~RtDenoiser();
    // The instance (REBLUR_DIFFUSE_SPECULAR), its root signature and pipelines (made once), its pools and the inputs and outputs at
    // width x height (made again on a new size; the former textures dropped: a list in flight holds what it reads, Hold). False
    // with a reason (the frames without RR then keep no traced GI and no specular: unserved, I-0132 R11e).
    bool Open(ID3D12Device* device,uint32_t width,uint32_t height,std::string& reason);
    bool IsOpen() const noexcept {return instance_!=nullptr && inputs_[0]!=nullptr;}
    uint64_t Generation() const noexcept {return generation_;}   // advances with every new set of textures
    // The signal pass's render target views (kRtDenoiseInputFormats); the inputs are RENDER_TARGET between frames.
    D3D12_CPU_DESCRIPTOR_HANDLE InputRtv(uint32_t index) const noexcept;
    // The denoised radiances (PIXEL_SHADER_RESOURCE between frames), read by the compose passes.
    ID3D12Resource* Output(RtDenoised which) const noexcept {return outputs_[uint32_t(which)].Get();}
    // NRD's dispatches for this frame on `list`: the inputs moved to NON_PIXEL_SHADER_RESOURCE and back, the outputs to
    // UNORDERED_ACCESS and back, the pools in the states NRD's dispatches ask (tracked across frames); the stage's root
    // signature and descriptor heap set (the caller's set again after it); `upload` the frame's constants. False with a reason, and
    // nothing recorded, when NRD refuses the frame (its settings, a dispatch the stage cannot bind).
    bool Record(ID3D12GraphicsCommandList* list,const RtDenoiseCamera& camera,const std::function<UploadArena::Range(uint64_t)>& upload,std::string& reason);
    // Every texture this frame's dispatches read or write (the caller's slot holds them until its list completes).
    void Hold(std::vector<std::shared_ptr<const void>>& kept) const;
    void Close() noexcept;   // after the queue's drain
    // I-0148 12.2 (« Next » 4; the first-use rows of i144-g2-irithyll-probe127-360e: MakePipelines' 14 compiles, 22 ms, in the first world
    // frame on an empty store): the instance's root and pipelines made through the device's pipeline store at start (the warm-up's worker,
    // RtReflections::Warm's rule: a throwaway instance of the same denoiser, no member written; Open then finds them in the store's memory).
    // `done` counted per pipeline tried, `counted` at most (WarmCount's, so that `done` never passes the total); the made returned. WarmCount: the pipelines
    // it will try (the precompile screen's total, read before the worker starts; 0 on a failure, and then none tried).
    static uint32_t Warm(ID3D12Device* device,const std::atomic<bool>& cancel,std::atomic<uint32_t>& done,uint32_t counted) noexcept;
    static uint32_t WarmCount() noexcept;
private:
    struct Texture {Microsoft::WRL::ComPtr<ID3D12Resource> resource;D3D12_RESOURCE_STATES state{};};
    void MakePipelines(std::string& reason);
    void MakeTextures(uint32_t width,uint32_t height);
    Texture* Find(uint32_t type,uint16_t index) noexcept;
    Microsoft::WRL::ComPtr<ID3D12Device> device_;
    nrd::Instance* instance_{};
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root_;
    std::vector<Microsoft::WRL::ComPtr<ID3D12PipelineState>> pipelines_;
    std::vector<Texture> permanent_,transient_;
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,kRtDenoiseInputs> inputs_;D3D12_RESOURCE_STATES input_state_{D3D12_RESOURCE_STATE_RENDER_TARGET};
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,kRtDenoiseOutputs> outputs_;
    // Every texture's SRV and UAV prepared once a size (non-shader-visible), copied into the shader-visible ring per dispatch.
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> views_,ring_,rtvs_;
    uint32_t view_stride_{},rtv_stride_{};bool settings_set_{};
    RtDenoiseCamera previous_{};   // the last recorded frame's camera (NRD's previous matrices and jitter)
    uint32_t width_{},height_{},frame_index_{};uint64_t generation_{},frames_{};
    uint32_t srv_max_{},uav_max_{};
};
}
