#include <chrono>
#include <condition_variable>
#include "rt_scene.h"
#include "rt_cutscene_sky.h"   // RtCacheStep (the cells' clear, tested)
#include "rt_skin.dxil.h"   // dxc output (Build-GameBootstrap.ps1): const unsigned char rt_skin_dxil[]
#include "rt_view.dxil.h"   // I-0117 T4: rt_view_dxil[]
#include "rt_view_census.dxil.h"   // I-0141 tranche 31: rt_view_census_dxil[] (rt_view.hlsl's `census`)
#include "rt_shadow_vs.dxil.h"      // I-0117 R5: rt_shadow_vs_dxil[], rt_shadow_fill_dxil[], rt_shadow_trace_dxil[]
#include "rt_shadow_fill.dxil.h"
#include "rt_shadow_trace.dxil.h"
#include "rt_shadow_blur.dxil.h"       // I-0140 tranche 35: rt_shadow_blur_dxil[]
#include "rt_ao_vs.dxil.h"   // I-0144 tranche 1: rt_ao_vs_dxil[], rt_ao_trace_dxil[], rt_ao_filter_dxil[]
#include "rt_ao_trace.dxil.h"
#include "rt_ao_filter.dxil.h"
#include "rt_lights_vs.dxil.h"       // I-0122 R4a: rt_lights_vs_dxil[], rt_lights_shade_dxil[]
#include "rt_lights_shade.dxil.h"
#include "rt_lights_pt_exact.dxil.h"
#include "rt_lights_pt_split.dxil.h"
#include "rt_lights_pt_coin.dxil.h"
#include "rt_lights_pt.dxil.h"   // I-0122 R4c: rt_lights_pt_dxil[]
#include "rt_lights_fills.dxil.h"   // I-0144 5h: rt_lights_fills_dxil[] (a test tool)
#include "rt_reflect_vs.dxil.h"   // I-0125 R6b: rt_reflect_vs_dxil[], rt_reflect_trace_dxil[]
#include "rt_reflect_trace.dxil.h"
#include "rt_reflect_trace_hit.dxil.h"   // I-0125 R6c: rt_reflect_trace_hit_dxil[], rt_reflect_water_dxil[]
#include "rt_reflect_water.dxil.h"
#include "rt_reflect_water_medium.dxil.h"   // I-0149 T7d: rt_reflect_water_medium_dxil[] (the water's mirror through the medium, rt_path_medium_water)
#include "rt_reflect_gi.dxil.h"   // I-0126 R7a: rt_reflect_gi_dxil[]
#include "rt_reflect_nrd_signal.dxil.h"    // I-0126 R7c: rt_reflect_nrd_signal_dxil[] (I-0132 R11: the specular's input too), rt_reflect_gi_compose_dxil[]
#include "rt_reflect_gi_compose.dxil.h"
#include "rt_reflect_spec_compose.dxil.h"   // I-0132 R11: rt_reflect_spec_compose_dxil[]
#include "rt_reflect_fog_apply.dxil.h"   // I-0144 tranche 5: rt_reflect_fog_apply_dxil[]
#include "rt_reflect_fog_light.dxil.h"   // I-0144 tranche 5 steps 5a.4, 5a.5: rt_reflect_fog_light_dxil[], rt_reflect_fog_sky_dxil[], rt_reflect_fog_solve_dxil[]
#include "rt_reflect_fog_sky.dxil.h"
#include "rt_reflect_fog_solve.dxil.h"
#include "rt_reflect_fog_place.dxil.h"   // I-0144 12.1 step 3 (M2): rt_reflect_fog_place_dxil[]
#include "rt_reflect_fog_probe.dxil.h"   // I-0144 5c.1: rt_reflect_fog_probe_dxil[]
#include "rt_reflect_fog_veil.dxil.h"   // I-0144 5c.3: rt_reflect_fog_veil_dxil[]
#include "rt_reflect_fog_density.dxil.h"   // I-0144 tranche 5m: rt_reflect_fog_density_dxil[]
#include "rt_reflect_fog_roof.dxil.h"   // I-0144 12.1 suite 8: rt_reflect_fog_roof_dxil[]
#include "rt_reflect_fog_solve_roof.dxil.h"   // 12.1 suite 8's final review M1: rt_reflect_fog_solve_roof_dxil[], fog_solve reading fog_roof's values
#include "rt_reflect_fog_solve_medium.dxil.h"   // I-0149 T7 (lane A's side): rt_reflect_fog_solve_medium_dxil[], fog_solve writing the paths' three volumes
#include "rt_reflect_fog_solve_roof_medium.dxil.h"   // I-0149 T7: rt_reflect_fog_solve_roof_medium_dxil[], the same with fog_roof's values
#include "rt_path_ser.dxil.h"   // I-0149 T1 (the step review's M2): rt_path_ser_dxil[] (lib_6_9: path_ser)
#include "rt_path_ser_noreorder.dxil.h"   // I-0149 (path_ser's hang): rt_path_ser_noreorder_dxil[] (path_ser without the reorder, rt-ser-no-reorder.flag)
#include "rt_path_ser_probe.dxil.h"   // I-0149 (path_ser's hang, the probe): rt_path_ser_probe_dxil[] (the default library with RtProbe, rt-path-probe.flag)
#include "rt_path_ser_sites.dxil.h"   // I-0149 (path_ser's hang, the bisection): rt_path_ser_sites_dxil[] (the reorder at the sites path[0].w names, rt-ser-sites-N.flag)
#include "rt_path_water_ser.dxil.h"   // I-0149 T8r's optimisation pass: rt_path_water_ser_dxil[] (lib_6_9: path_water_ser, the water through SER)
#include "rt_reflect_path_trace_arms.dxil.h"   // I-0149 T7a: rt_reflect_path_trace_arms_dxil[] (the reference and eye arms, rt_path_medium_arms)
#include "rt_reflect_path_trace.dxil.h"   // I-0149 T1: rt_reflect_path_trace_dxil[] (RT_PATHS 1), rt_reflect_path_compose_dxil[], rt_reflect_path_distance_dxil[]
#include "rt_reflect_path_compose.dxil.h"
#include "rt_reflect_path_distance.dxil.h"
#include "rt_reflect_path_water.dxil.h"   // I-0149 T4a: rt_reflect_path_water_dxil[] (RT_PATHS 1: t55's texels)
#include "rt_reflect_path_water_identity.dxil.h"   // I-0149 T8r: rt_reflect_path_water_identity_dxil[] (RT_PATH_WATER_IDENTITY 1: rt-path-water-identity.flag's draw)
#include "rt_reflect_path_water_under.dxil.h"   // T8s (the surface's `under` pass, once rt-path-water-under.flag): rt_reflect_path_water_under_dxil[] (RT_PATHS 1: C1's water texels into the lit HDR)
#include "rt_reflect_path_glass_arms.dxil.h"   // I-0149 T7a: rt_reflect_path_glass_arms_dxil[] (the glass pane's leg with the reference arm, rt_path_medium_arms)
#include "rt_reflect_path_caustics.dxil.h"   // I-0149 T8b: rt_reflect_path_caustics_dxil[] (the photons; every integrator build's since T8b step 4)
#include "rt_reflect_path_caustics_splat.dxil.h"   // I-0149 T8b step 3: rt_reflect_path_caustics_splat_dxil[] (the landings into the flux maps)
#include "rt_reflect_path_caustics_resolve.dxil.h"   // I-0149 T8b: rt_reflect_path_caustics_resolve_dxil[] (the maps' resolve)
#include "rt_reflect_path_glass.dxil.h"   // I-0149 T4b: rt_reflect_path_glass_dxil[] (RT_PATHS 1: t44's texels)
#include "rt_reflect_path_crystal.dxil.h"   // I-0149 T4c: rt_reflect_path_crystal_dxil[] (RT_PATHS 1: t45's texels)
#include "rt_reflect_path_mask.dxil.h"   // I-0149 T2: rt_reflect_path_mask_dxil[] (the stencil bit 0x08 for the paths)
#include "rt_denoise.h"   // kRtDenoiseInputFormats
#include "rt_reflect_cache_update.dxil.h"    // I-0126 R7b: rt_reflect_cache_update_dxil[], rt_reflect_cache_resolve_dxil[]
#include "rt_reflect_cache_resolve.dxil.h"
#include "rt_reflect_probe.dxil.h"           // I-0129 R9a: rt_reflect_probe_dxil[]
#include "rt_reflect_probe_inside.dxil.h"    // I-0148 H3's variant (RT_PROBE_INSIDE 1): rt_reflect_probe_inside_dxil[]
#include "rt_reflect_nrd_signal_near.dxil.h"    // I-0148 H2's free lever (RT_NRD_FLAT_NEAR 1): rt_reflect_nrd_signal_near_dxil[]
#include "rr_guides_vs.dxil.h"       // I-0123 RR-a: rr_guides_vs_dxil[], rr_guides_guide_dxil[]
#include "rr_guides_guide.dxil.h"
#include <cmath>
#include <algorithm>
#include <bit>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <string>
#include <stdexcept>

namespace ds3native {
using Microsoft::WRL::ComPtr;

bool RtSliceEligible(const MeshSlice& s) noexcept {
    const bool wide=s.index_width==4;
    return s.vertex_count>0 && s.index_count>=3 && s.index_count%3==0 && s.stride>=12 && s.stride%4==0 && s.vertex_offset%4==0 &&
        (s.index_width==2 || wide) && s.index_offset%s.index_width==0;
}

D3D12_RAYTRACING_GEOMETRY_DESC RtSliceGeometry(D3D12_GPU_VIRTUAL_ADDRESS base,const MeshSlice& s) noexcept {
    D3D12_RAYTRACING_GEOMETRY_DESC g{D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES,D3D12_RAYTRACING_GEOMETRY_FLAG_OPAQUE};
    g.Triangles.VertexFormat=DXGI_FORMAT_R32G32B32_FLOAT;g.Triangles.VertexCount=s.vertex_count;
    g.Triangles.VertexBuffer={base+s.vertex_offset,s.stride};
    g.Triangles.IndexFormat=s.index_width==4?DXGI_FORMAT_R32_UINT:DXGI_FORMAT_R16_UINT;g.Triangles.IndexCount=s.index_count;
    g.Triangles.IndexBuffer=base+s.index_offset;
    return g;
}

namespace {
D3D12_HEAP_PROPERTIES HeapOf(D3D12_HEAP_TYPE type) noexcept {D3D12_HEAP_PROPERTIES h{};h.Type=type;return h;}
D3D12_RESOURCE_DESC BufferDesc(uint64_t bytes,D3D12_RESOURCE_FLAGS flags) noexcept {
    D3D12_RESOURCE_DESC d{};d.Dimension=D3D12_RESOURCE_DIMENSION_BUFFER;d.Width=bytes;d.Height=1;d.DepthOrArraySize=d.MipLevels=1;
    d.SampleDesc.Count=1;d.Layout=D3D12_TEXTURE_LAYOUT_ROW_MAJOR;d.Flags=flags;return d;
}
void Check(HRESULT hr,const char* what){if(FAILED(hr))throw std::runtime_error(what);}
// A structure in the pooled buffer heaps (DeviceQueues::CreateStreamed), in the acceleration-structure state.
ComPtr<ID3D12Resource> Structure(DeviceQueues& gpu,uint64_t bytes) {
    return gpu.CreateStreamed(BufferDesc(RtAlign(bytes),D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS),D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE,PlacedKind::Buffer);
}
// Released with the list that carried a step, once its submission completed: the step's state advances then. A list never
// submitted (its recording dropped without a commit) fails the model instead.
// `done` (I-0120 F1), when given, is set then too, whether or not the model still lives.
std::shared_ptr<void> CompletionToken(const std::shared_ptr<RtModelBlas>& blas,RtModelBlas::State from,RtModelBlas::State to,std::shared_ptr<std::atomic<bool>> committed,
    std::shared_ptr<std::atomic<bool>> done={}) {
    // A real object (IngressRecording::Keep drops a null owner at once).
    struct Token {std::weak_ptr<RtModelBlas> weak;RtModelBlas::State from,to;std::shared_ptr<std::atomic<bool>> committed,done;
        ~Token(){if(const auto b=weak.lock()){auto expected=from;b->state.compare_exchange_strong(expected,committed->load()?to:RtModelBlas::State::failed);}
            if(done)done->store(true,std::memory_order_release);}};
    auto token=std::make_shared<Token>();token->weak=blas;token->from=from;token->to=to;token->committed=std::move(committed);token->done=std::move(done);return token;   // never a copied Token (its destructor would fire)
}
}

void RtModelBlas::SetStructure(ComPtr<ID3D12Resource> structure,uint64_t placed) {
    const std::lock_guard hold(structure_lock_);
    if(live_){if(!placed_)live_->models.fetch_add(1,std::memory_order_relaxed);live_->placed_bytes.fetch_add(placed-placed_,std::memory_order_relaxed);}
    structure_=std::move(structure);placed_=placed;
}
RtModelBlas::~RtModelBlas() {
    if(live_ && placed_){live_->models.fetch_sub(1,std::memory_order_relaxed);live_->placed_bytes.fetch_sub(placed_,std::memory_order_relaxed);}
}

// The compacted sizes: one UAV buffer the builds write (each into its model's slot) and one persistently mapped readback copy.
// The UAV buffer starts each list in COMMON (a buffer is created there and decays back at the end of each submission): the build's
// write promotes it to UNORDERED_ACCESS, the list moves it to COPY_SOURCE and back, so lists recorded on any thread agree.
struct RtBlasRegistry::Postbuild {
    ComPtr<ID3D12Resource> sizes,readback;const uint64_t* mapped{};
    std::vector<uint32_t> free;
};

std::shared_ptr<RtModelBlas> RtBlasRegistry::Build(DeviceQueues& gpu,ID3D12Resource* buffer,std::span<const MeshSlice> meshes) {
    auto* device=gpu.device5.Get();
    if(!device || !buffer)throw std::runtime_error("rt blas device");
    auto blas=std::make_shared<RtModelBlas>();
    std::vector<D3D12_RAYTRACING_GEOMETRY_DESC> geometries;geometries.reserve(meshes.size());
    const auto base=buffer->GetGPUVirtualAddress();
    for(const auto& slice:meshes){
        // Every slice keeps its index (GeometryIndex() = the slice): an ineligible one is a degenerate geometry with no triangle.
        if(RtSliceEligible(slice)){geometries.push_back(RtSliceGeometry(base,slice));blas->triangles+=slice.index_count/3;}
        else{auto g=RtSliceGeometry(base,MeshSlice{});g.Triangles.VertexCount=0;g.Triangles.IndexCount=0;g.Triangles.VertexBuffer={0,12};
            g.Triangles.IndexBuffer=0;g.Triangles.IndexFormat=DXGI_FORMAT_UNKNOWN;geometries.push_back(g);++blas->skipped;}}
    if(geometries.empty() || blas->skipped==geometries.size())return nullptr;
    blas->geometries=static_cast<uint32_t>(geometries.size());
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS inputs{D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL,
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE|D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_COMPACTION,
        blas->geometries,D3D12_ELEMENTS_LAYOUT_ARRAY};
    inputs.pGeometryDescs=geometries.data();
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO sizes{};device->GetRaytracingAccelerationStructurePrebuildInfo(&inputs,&sizes);
    if(!sizes.ResultDataMaxSizeInBytes)throw std::runtime_error("rt blas prebuild");
    auto structure=Structure(gpu,sizes.ResultDataMaxSizeInBytes);blas->built_bytes=RtAlign(sizes.ResultDataMaxSizeInBytes);
    // Placed in the pooled buffer heaps, not committed (step review L1: a committed creation waits on the paging fence, I-0079);
    // its range goes back once the list that holds it completed. A buffer starts in COMMON; the build promotes it.
    auto scratch=gpu.CreateStreamed(BufferDesc(RtAlign((std::max)(sizes.ScratchDataSizeInBytes,uint64_t(256))),D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS),
        D3D12_RESOURCE_STATE_COMMON,PlacedKind::Buffer);
    std::shared_ptr<Postbuild> postbuild;
    {const std::lock_guard hold(lock_);
        if(!postbuild_){auto p=std::make_shared<Postbuild>();
            {const auto heap=HeapOf(D3D12_HEAP_TYPE_DEFAULT);const auto desc=BufferDesc(8ull*kPostbuildSlots,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
                Check(device->CreateCommittedResource(&heap,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&p->sizes)),"rt postbuild sizes");}
            {const auto heap=HeapOf(D3D12_HEAP_TYPE_READBACK);const auto desc=BufferDesc(8ull*kPostbuildSlots,D3D12_RESOURCE_FLAG_NONE);
                Check(device->CreateCommittedResource(&heap,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COPY_DEST,nullptr,IID_PPV_ARGS(&p->readback)),"rt postbuild readback");}
            void* mapped{};Check(p->readback->Map(0,nullptr,&mapped),"rt postbuild map");p->mapped=static_cast<const uint64_t*>(mapped);
            p->free.reserve(kPostbuildSlots);for(uint32_t i=kPostbuildSlots;i-->0;)p->free.push_back(i);
            postbuild_=std::move(p);}
        postbuild=postbuild_;
        if(!postbuild->free.empty()){blas->postbuild_slot=postbuild->free.back();postbuild->free.pop_back();}}
    // Step review M2: a failure before the list is committed gives its slot back (after a commit the pending entry owns it).
    struct SlotBack {RtBlasRegistry* self;Postbuild* p;uint32_t slot;
        ~SlotBack(){if(slot!=UINT32_MAX){const std::lock_guard hold(self->lock_);p->free.push_back(slot);}}} slot_back{this,postbuild.get(),blas->postbuild_slot};
    auto recording=gpu.RecordIngress();
    ComPtr<ID3D12GraphicsCommandList4> list;Check(recording.List()->QueryInterface(IID_PPV_ARGS(&list)),"rt blas list4");
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC build{};build.Inputs=inputs;
    build.DestAccelerationStructureData=structure->GetGPUVirtualAddress();build.ScratchAccelerationStructureData=scratch->GetGPUVirtualAddress();
    const D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC info{postbuild->sizes->GetGPUVirtualAddress()+8ull*blas->postbuild_slot,
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_COMPACTED_SIZE};
    const bool compact=blas->postbuild_slot!=UINT32_MAX;   // no slot left: the model keeps its built structure (counted ready at once)
    list->BuildRaytracingAccelerationStructure(&build,compact?1:0,compact?&info:nullptr);
    if(compact){
        D3D12_RESOURCE_BARRIER to_copy{};to_copy.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        to_copy.Transition={postbuild->sizes.Get(),0,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&to_copy);
        list->CopyBufferRegion(postbuild->readback.Get(),8ull*blas->postbuild_slot,postbuild->sizes.Get(),8ull*blas->postbuild_slot,8);
        std::swap(to_copy.Transition.StateBefore,to_copy.Transition.StateAfter);list->ResourceBarrier(1,&to_copy);}
    auto committed=std::make_shared<std::atomic<bool>>(false);
    auto built=std::make_shared<std::atomic<bool>>(false);
    recording.Keep(CompletionToken(blas,RtModelBlas::State::building,compact?RtModelBlas::State::built:RtModelBlas::State::ready,committed,built));
    recording.Keep(std::make_shared<ComPtr<ID3D12Resource>>(std::move(scratch)));
    recording.Keep(std::make_shared<ComPtr<ID3D12Resource>>(buffer));   // the source, read by the build
    // The destination too: a storage retired before this list is submitted retires against an earlier ticket (step review).
    recording.Keep(std::make_shared<ComPtr<ID3D12Resource>>(structure));
    recording.Keep(postbuild);
    committed->store(true);try{(void)recording.Commit();}catch(...){committed->store(false);throw;}   // stored first: its completion may come before this thread runs on
    slot_back.slot=UINT32_MAX;
    blas->live_=live_;blas->SetStructure(std::move(structure),RtPlaced(blas->built_bytes));   // counted alive once its list is committed
    {const std::lock_guard hold(lock_);pending_.push_back({blas,blas->postbuild_slot,std::move(built)});++counters_.models;counters_.geometries+=blas->geometries;counters_.skipped+=blas->skipped;
        counters_.triangles+=blas->triangles;counters_.built_bytes+=blas->built_bytes;}
    return blas;
}

size_t RtBlasRegistry::Advance(DeviceQueues& gpu,size_t budget) {
    std::vector<std::shared_ptr<RtModelBlas>> built;size_t advanced{};std::shared_ptr<Postbuild> postbuild;
    {const std::lock_guard hold(lock_);postbuild=postbuild_;
        // One pass (step review L2): the ready and failed models leave with their slot, and so do the slots of models destroyed
        // before they were reaped, once their build list completed (I-0120 F1).
        std::erase_if(pending_,[&](const Pending& entry){const auto b=entry.blas.lock();
            // I-0120 F1: a model destroyed before its build list completed keeps its slot until then (a build reusing it in the same
            // submission could read this one's compacted size).
            if(!b && entry.built && !entry.built->load(std::memory_order_acquire))return false;
            const auto state=b?b->state.load():RtModelBlas::State::failed;
            if(b && state!=RtModelBlas::State::ready && state!=RtModelBlas::State::failed){if(state==RtModelBlas::State::built && built.size()<budget)built.push_back(b);return false;}
            if(b){if(state==RtModelBlas::State::ready){++counters_.ready;counters_.compacted_bytes+=b->compacted_bytes?b->compacted_bytes:b->built_bytes;}else ++counters_.failed;
                b->postbuild_slot=UINT32_MAX;++advanced;}
            if(entry.slot!=UINT32_MAX && postbuild)postbuild->free.push_back(entry.slot);
            return true;});}
    if(built.empty() || !postbuild)return advanced;
    // Every compacted structure placed before anything is recorded (step review L3): one that cannot be placed leaves its model
    // built, retried at a later Advance, and the others go on.
    std::vector<std::pair<std::shared_ptr<RtModelBlas>,ComPtr<ID3D12Resource>>> copies;copies.reserve(built.size());
    for(const auto& b:built){
        const uint64_t size=postbuild->mapped[b->postbuild_slot];
        if(!size || size>b->built_bytes){b->state.store(RtModelBlas::State::ready);continue;}   // nothing to gain, or a size not trusted: kept as built
        try{copies.emplace_back(b,Structure(gpu,size));}catch(const std::exception&){break;}}
    if(copies.empty())return advanced;
    auto recording=gpu.RecordIngress();
    ComPtr<ID3D12GraphicsCommandList4> list;Check(recording.List()->QueryInterface(IID_PPV_ARGS(&list)),"rt compact list4");
    auto committed=std::make_shared<std::atomic<bool>>(false);
    for(auto& [b,compacted]:copies){
        auto large=b->Structure();
        list->CopyRaytracingAccelerationStructure(compacted->GetGPUVirtualAddress(),large->GetGPUVirtualAddress(),D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_COMPACT);
        recording.Keep(std::make_shared<ComPtr<ID3D12Resource>>(std::move(large)));   // the large one, until the copy completed
        recording.Keep(std::make_shared<ComPtr<ID3D12Resource>>(compacted));      // the copy's destination, as the build's
        recording.Keep(CompletionToken(b,RtModelBlas::State::compacting,RtModelBlas::State::ready,committed));
        b->state.store(RtModelBlas::State::compacting);++advanced;}
    committed->store(true);try{(void)recording.Commit();}catch(...){committed->store(false);throw;}   // stored first: its completion may come before this thread runs on
    // Swapped only once the copies are committed (T1 step review M1): a frame list sent after this point runs after them on the
    // queue; one sent before still reads the built structure, which the copy list keeps until it completed.
    for(auto& [b,compacted]:copies){b->compacted_bytes=RtAlign(postbuild->mapped[b->postbuild_slot]);b->SetStructure(std::move(compacted),RtPlaced(b->compacted_bytes));}
    return advanced;
}

RtBlasCounters RtBlasRegistry::Counters() const {
    const std::lock_guard hold(lock_);auto c=counters_;c.pending=pending_.size();c.slots_free=postbuild_?postbuild_->free.size():kPostbuildSlots;
    c.live_models=live_->models.load(std::memory_order_relaxed);c.live_placed_bytes=live_->placed_bytes.load(std::memory_order_relaxed);return c;
}

void RtBlasRegistry::Close() noexcept {
    const std::lock_guard hold(lock_);pending_.clear();
    if(postbuild_ && postbuild_->readback)postbuild_->readback->Unmap(0,nullptr);
    postbuild_.reset();
}

bool RtSliceCasts(uint32_t cls,bool surface,bool decal,bool no_cast,bool water) noexcept {
    return !decal && !no_cast && !water && (surface || (cls&kRtTransparentClass));
}
uint8_t RtSliceKeep(bool surface,bool casts,bool water) noexcept {
    const uint8_t own=water?RtMaskWater:0;
    if(!surface)return static_cast<uint8_t>(RtMaskForward|RtMaskReflection|own|(casts?RtMaskSun|RtMaskLocal|RtMaskLocalAdded:0));
    return static_cast<uint8_t>((0xFF&~RtMaskForward&~RtMaskWater&~(casts?0:RtMaskSun|RtMaskLocal|RtMaskLocalAdded))|own);   // I-0144 « Next » 4b: RtMaskLocalAdded with the casters
}
uint8_t RtInstanceMask(uint8_t engine_bits,const RtSurfaceClasses& surface) noexcept {
    uint8_t bits=engine_bits&static_cast<uint8_t>(~RtMaskOther);
    if(surface.known){
        if(bits&RtMaskView){if(!surface.surfaces)bits=static_cast<uint8_t>((bits&~RtMaskView)|RtMaskForward);else if(surface.overlays)bits|=RtMaskForward;}
        if(!surface.casts)bits&=static_cast<uint8_t>(~(RtMaskSun|RtMaskLocal|RtMaskLocalAdded));
        if(surface.water && (bits&(RtMaskView|RtMaskForward)))bits|=RtMaskWater;}   // I-0125 R6c: a water piece the eye sees (step review L1)
    return bits?bits:static_cast<uint8_t>(RtMaskOther);
}

void RtFillInstanceDescs(std::span<const RtInstance> instances,D3D12_RAYTRACING_INSTANCE_DESC* out,std::span<const uint32_t> firsts) noexcept {
    for(size_t k=0;k<instances.size();++k){const auto& instance=instances[k];
        D3D12_RAYTRACING_INSTANCE_DESC d{};std::memcpy(d.Transform,instance.transform.data(),sizeof d.Transform);
        d.InstanceID=instance.id&0xFFFFFFu;d.InstanceMask=instance.mask;d.AccelerationStructure=instance.blas?instance.blas->GetGPUVirtualAddress():0;
        if(k<firsts.size()){d.InstanceContributionToHitGroupIndex=firsts[k]&0xFFFFFFu;   // R3a: its first record (T3: an alpha-tested one non-opaque)
            if(instance.materials && instance.materials->non_opaque)d.Flags=D3D12_RAYTRACING_INSTANCE_FLAG_FORCE_NON_OPAQUE;}
        *out++=d;}
}

RtSkinRows RtSkinRowsOf(std::span<const uint8_t> bytes,std::span<const RtSkinSlice> slices) {
    // One bit a row a role (T3 step review L4: no sort of every vertex's indices), then the rows in order.
    RtSkinRows out;std::array<std::vector<uint64_t>,3> seen;
    for(const auto& s:slices){if(s.mode!=1 && s.mode!=2)continue;
        const size_t role=s.palette?1:0;const uint64_t width=s.index_format?8:4;
        const uint64_t end=uint64_t(s.slice.vertex_offset)+uint64_t(s.slice.vertex_count)*s.slice.stride;
        // T5: the indices in the second stream (a blended slice's blend_stream).
        const bool second=s.mode==2 && s.blend_stream;const uint32_t base=second?s.slice.vertex_offset2:s.slice.vertex_offset,stride=second?s.slice.stride2:s.slice.stride;
        const uint64_t last=uint64_t(base)+uint64_t(s.slice.vertex_count)*stride;
        if(s.source || s.index_format>1 || uint64_t(s.index_offset)+width>stride || end>bytes.size() || last>bytes.size()){out.all[role]=true;if(s.cancel)out.all[2]=true;continue;}
        for(const size_t r:{role,size_t(2)}){if(r==2 && !s.cancel)continue;if(seen[r].empty())seen[r].assign(1024,0);}   // 65,536 rows: R16 indices
        const auto mark=[&](uint32_t index){seen[role][index>>6]|=uint64_t(1)<<(index&63);if(s.cancel)seen[2][index>>6]|=uint64_t(1)<<(index&63);};
        for(uint32_t v=0;v<s.slice.vertex_count;++v){const uint8_t* at=bytes.data()+base+uint64_t(v)*stride+s.index_offset;
            std::array<uint32_t,4> index{};
            if(!s.index_format)index={at[0],at[1],at[2],at[3]};
            else{uint16_t w[4];std::memcpy(w,at,8);index={w[0],w[1],w[2],w[3]};}
            if(s.mode==1)mark(index[3]);else for(const uint32_t i:index)mark(i);}}
    for(size_t r=0;r<3;++r)for(size_t word=0;word<seen[r].size();++word)for(uint64_t bits=seen[r][word];bits;bits&=bits-1)
        out.rows[r].push_back(static_cast<uint32_t>(64*word+static_cast<size_t>(std::countr_zero(bits))));
    return out;
}

uint64_t RtSkinRecords(std::span<const RtSkinSlice> slices,std::span<const uint64_t> source_bytes,std::vector<RtSkinRecord>& out) {
    out.assign(slices.size(),RtSkinRecord{});for(auto& r:out)r.displace=~0u;uint64_t total{};
    static constexpr uint32_t index_bytes[2]{4,8},weight_bytes[4]{4,8,8,16};
    for(size_t i=0;i<slices.size();++i){const auto& s=slices[i];auto& r=out[i];r.first=static_cast<uint32_t>(total);
        if(!s.mode || s.mode>3 || !RtSliceEligible(s.slice) || s.index_format>1 || (s.mode==2 && s.weight_format>3) || s.palette>1 ||
           s.source>=source_bytes.size() || source_bytes.empty())continue;
        const auto& m=s.slice;const uint32_t from=s.source?s.source_offset:m.vertex_offset;
        // T5: blend elements in the second stream: the storage's (a physics stream rewrites slot 0 only, so none with it).
        const bool second=s.mode==2 && s.blend_stream;const uint32_t blend_stride=second?m.stride2:m.stride;
        if(second && (s.source || !m.stride2 || m.stride2%4 || m.vertex_offset2%4 || uint64_t(m.vertex_offset2)+uint64_t(m.vertex_count)*m.stride2>source_bytes[0]))continue;
        const bool fits=from%4==0 && uint64_t(from)+uint64_t(m.vertex_count)*m.stride<=source_bytes[s.source] &&
            uint64_t(m.index_offset)+uint64_t(m.index_count)*m.index_width<=source_bytes[0] &&
            (s.mode==3 || (s.index_offset%4==0 && s.index_offset+index_bytes[s.index_format]<=(s.mode==2?blend_stride:m.stride))) &&
            (s.mode!=2 || (s.weight_offset%4==0 && s.weight_offset+weight_bytes[s.weight_format]<=blend_stride));
        // A slice's vertices within a dispatch's 65,535 groups of 64 (T2 step review L4); 64 M vertices an instance at most.
        if(!fits || m.vertex_count>65535u*64u || total+m.vertex_count>(1ull<<26))continue;
        // T6: TEXCOORD1 in the vertex (12 bytes as float3, 8 as half4, 4 as UNORM8), else the rest pose.
        const uint32_t wind_bytes=s.wind==RtWindFloat3?12u:s.wind==RtWindHalf4?8u:(s.wind==RtWindUnorm8 || s.wind==RtWindBgra8)?4u:0u;
        const bool wind=wind_bytes && s.wind_offset%4==0 && uint64_t(s.wind_offset)+wind_bytes<=m.stride;
        // I-0143 tranche 3: a frame element within the vertex (4 bytes as R8G8B8A8_UINT, 8 as half4: NORMAL only), else not read.
        const auto frame=[&](uint32_t offset,uint32_t format,bool half_allowed)->uint32_t{
            const uint32_t bytes=format==RtSkinFrameUint8?4u:(format==RtSkinFrameHalf4 && half_allowed)?8u:0u;
            return bytes && offset%4==0 && uint64_t(offset)+bytes<=m.stride?format:0u;};
        const uint32_t normal=frame(s.normal_offset,s.normal_format,true),tangent=normal?frame(s.tangent_offset,s.tangent_format,false):0u,
            tangent1=tangent?frame(s.tangent1_offset,s.tangent1_format,false):0u;
        r={from,m.stride,m.vertex_count,static_cast<uint32_t>(total),s.mode,s.index_offset,s.index_format,s.weight_offset,s.weight_format,s.palette,s.cancel,s.source,
            second?m.vertex_offset2:0u,second?m.stride2:0u,wind?s.wind:0u,wind?s.wind_offset:0u,normal?s.normal_offset:0u,tangent?s.tangent_offset:0u,
            tangent1?s.tangent1_offset:0u,normal|(tangent<<2)|(tangent1<<4)};
        // I-0149 T8v: the displacement's elements (TEXCOORD0's 4 bytes, TEXCOORD1's 12, 8 or 4 by its RtWind* format) within the vertex and
        // 4-aligned, on a rigid or blended slice with a NORMAL and no wind; else none (the slice kept). The slot is Encode's (~0u here).
        r.displace=~0u;
        if(s.displace && (s.mode==1 || s.mode==2) && !s.wind && normal){
            const uint32_t lift_bytes=s.displace_lift_format==RtWindFloat3?12u:s.displace_lift_format==RtWindHalf4?8u:
                (s.displace_lift_format==RtWindUnorm8 || s.displace_lift_format==RtWindBgra8)?4u:0u;
            if(lift_bytes && s.displace_uv_offset%4==0 && uint64_t(s.displace_uv_offset)+4<=m.stride && s.displace_lift_offset%4==0 &&
               uint64_t(s.displace_lift_offset)+lift_bytes<=m.stride){r.displace_uv=s.displace_uv_offset;r.displace_lift=s.displace_lift_offset;r.displace_lift_format=s.displace_lift_format;}}
        total+=m.vertex_count;}
    return total;
}

namespace {
// A skinned instance's geometries: its slices' positions (float3, 12 bytes) and the storage's indices; the excluded slices empty.
std::vector<D3D12_RAYTRACING_GEOMETRY_DESC> SkinnedGeometries(const RtSkinnedInstance& item,std::span<const RtSkinRecord> records,D3D12_GPU_VIRTUAL_ADDRESS positions) {
    std::vector<D3D12_RAYTRACING_GEOMETRY_DESC> geometries;geometries.reserve(records.size());const auto base=item.source->GetGPUVirtualAddress();
    for(size_t i=0;i<records.size();++i){const auto& s=(*item.slices)[i].slice;
        D3D12_RAYTRACING_GEOMETRY_DESC g{D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES,D3D12_RAYTRACING_GEOMETRY_FLAG_OPAQUE};
        g.Triangles.VertexFormat=DXGI_FORMAT_R32G32B32_FLOAT;g.Triangles.VertexBuffer={0,12};
        if(records[i].vertices){g.Triangles.VertexCount=records[i].vertices;g.Triangles.VertexBuffer={positions+12ull*records[i].first,12};
            g.Triangles.IndexFormat=s.index_width==4?DXGI_FORMAT_R32_UINT:DXGI_FORMAT_R16_UINT;g.Triangles.IndexCount=s.index_count;g.Triangles.IndexBuffer=base+s.index_offset;}
        geometries.push_back(g);}
    return geometries;
}
}

void RtSkinner::Encode(DeviceQueues& gpu,ID3D12GraphicsCommandList4* list,const Upload& upload,std::span<const RtSkinnedInstance> skinned,
    std::vector<RtInstance>& out,RtSkinCounters& counters,BindlessHeap* heap,float time) {
    ++encodes_;   // I-0149 T8v
    // A displaced slice's map in the bindless heap (a slot a view, kept while the slice is seen: released on the 121st encode after its last; the
    // final review's L7: with no skinned instance too).
    const bool heap_ok=heap && heap->IsOpen();
    const auto sweep=[&]{if(!heap_ok)return;for(auto it=displace_slots_.begin();it!=displace_slots_.end();){
        if(it->second.seen+120<encodes_){try{heap->Release(it->second.slot,gpu.LastSubmitted());}catch(...){}it=displace_slots_.erase(it);}else ++it;}};
    if(skinned.empty()){sweep();return;}
    auto* device=gpu.device5.Get();if(!device || !list)throw std::runtime_error("rt skin device");
    if(!pipeline_){
        Check(device->CreateRootSignature(0,rt_skin_dxil,sizeof rt_skin_dxil,IID_PPV_ARGS(&root_)),"rt skin root");
        D3D12_COMPUTE_PIPELINE_STATE_DESC pd{};pd.pRootSignature=root_.Get();pd.CS={rt_skin_dxil,sizeof rt_skin_dxil};
        Check(device->CreateComputePipelineState(&pd,IID_PPV_ARGS(&pipeline_)),"rt skin pipeline");
        // I-0149 T8v: its root's CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED flag needs a heap bound before it: with no bindless heap (a test, the heap
        // closed) a shader-visible heap of one null view, never indexed (every record's slot ~0u then).
        const D3D12_DESCRIPTOR_HEAP_DESC hd{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,1,D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE};
        Check(device->CreateDescriptorHeap(&hd,IID_PPV_ARGS(&empty_heap_)),"rt skin empty heap");
        D3D12_SHADER_RESOURCE_VIEW_DESC none{};none.Format=DXGI_FORMAT_R8G8B8A8_UNORM;none.ViewDimension=D3D12_SRV_DIMENSION_TEXTURE2D;
        none.Shader4ComponentMapping=D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;none.Texture2D.MipLevels=1;
        device->CreateShaderResourceView(nullptr,&none,empty_heap_->GetCPUDescriptorHandleForHeapStart());}
    const auto instance=[&](const RtSkinnedInstance& item){RtInstance i;i.transform={1,0,0,0, 0,1,0,0, 0,0,1,0};i.blas=item.blas->structure;i.id=item.id;i.mask=item.mask;
        i.materials=item.materials;i.scroll=item.scroll;i.skin=item.skin;i.ambient=item.ambient;   // T3: the storage's UVs and indices, as its slices'
        i.positions=item.blas->positions;i.bases=item.blas->bases;i.frames=item.blas->frames;if(item.framed)i.frame=item.world;   // R3a: its world positions; T6: its frame; I-0143 t3: its skinned frames
        out.push_back(std::move(i));};
    // T6 (the final review's M1): a placed model moved by the wind that cannot be skinned this frame is traced in its rest pose, the
    // storage's BLAS at its placement, as before T6, rather than left out of the rays.
    const auto rest=[&](const RtSkinnedInstance& item){if(!item.rest)return;RtInstance i;i.transform=item.world;i.blas=item.rest;i.id=item.id;i.mask=item.mask;
        i.materials=item.materials;i.scroll=item.scroll;i.skin=item.skin;i.ambient=item.ambient;out.push_back(std::move(i));};
    struct Work {const RtSkinnedInstance* item;std::vector<RtSkinRecord> records;uint32_t widest{};bool rebuild{};uint64_t scratch_offset{};bool displaced{},refused{};};
    std::vector<Work> work;uint64_t scratch_need{};
    // Whether record i (with vertices) is displaced: its elements valid and its material slice's map set (the slot is made later).
    const auto displaces=[&](const RtSkinnedInstance& item,const std::vector<RtSkinRecord>& records,size_t i){
        return heap_ok && item.materials && !item.framed && i<records.size() && records[i].vertices && records[i].displace_lift_format && i<item.materials->slices.size() &&
            item.materials->slices[i].displace.on && item.materials->slices[i].displace.view.ptr && item.materials->slices[i].displace.texture;};
    for(const auto& item:skinned){
        if(!item.blas || !item.source || !item.slices || item.blas->failed){++counters.failed;rest(item);continue;}
        auto& b=*item.blas;++counters.instances;counters.bytes+=b.positions_bytes+b.structure_bytes;
        if(b.retry){--b.retry;++counters.failed;rest(item);continue;}   // a placement refused lately: tried again later
        // I-0149 T8v: its pose unchanged since it was written, or held: traced as it is, unless a displaced slice moves with the time
        // (a slice of it with a map: its records decide below, once made).
        const bool same_pose=b.built && (item.hold || b.generation==item.generation);
        const bool candidate=heap_ok && item.materials && std::any_of(item.slices->begin(),item.slices->end(),[](const RtSkinSlice& s){return s.displace;}) &&
            std::any_of(item.materials->slices.begin(),item.materials->slices.end(),[](const RtMaterialSlice& m){return m.displace.on;});
        // The fourth step review's L4: a pose whose records displace nothing (`still`, by its material set) is not made again at each new time.
        // The fifth's M1: the time's gate only for the set the positions were written with; positions written displaced made again once none is.
        // The sixth's L2: the weak pointers read only for a candidate or positions written displaced.
        if(same_pose && (item.hold || (!b.displaced_written && (!candidate || b.still.lock()==item.materials)) ||
           (candidate && b.timed && b.time==time && b.written.lock()==item.materials))){instance(item);continue;}   // its pose unchanged since it was written, or held
        if(item.hold){++counters.failed;continue;}   // never written and its rows not finite: left out
        Work w{&item};std::vector<uint64_t> bytes{item.source->GetDesc().Width};
        for(const auto& s:item.sources)bytes.push_back(s?s->GetDesc().Width:0);
        const uint64_t vertices=RtSkinRecords(*item.slices,bytes,w.records);
        {bool any{};for(size_t i=0;i<w.records.size();++i)any=any||displaces(item,w.records,i);   // I-0149 T8v: nothing displaced and the pose unchanged: as it is
            if(same_pose && !any && !b.displaced_written){b.still=item.materials;instance(item);continue;}}
        // T6: only the palette's slices need its rows (a placed instance moved by the wind has none, its slices by the world row).
        const bool posed=std::any_of(w.records.begin(),w.records.end(),[](const RtSkinRecord& r){return r.vertices && r.mode!=3;});
        if(!vertices){b.failed=true;++counters.failed;rest(item);continue;}
        // I-0120 F3: an empty palette is a frame's state, not the model's: this frame keeps the last positions (none yet: left out).
        if(posed && (!item.palettes[0] || item.palettes[0]->empty())){if(b.built)instance(item);else{++counters.failed;rest(item);}continue;}
        if(!item.wind)for(auto& r:w.records)r.wind=r.wind_offset=0;   // T6: no block, no wind read
        // I-0143 tranche 3: a placed model moved by the wind keeps its frame by the placement (RtInstance::frame): no skinned frame.
        if(item.framed)for(auto& r:w.records)r.normal_offset=r.tangent_offset=r.tangent1_offset=r.frame=0;
        // I-0149 T8v: the displaced records' slots (a view's slot made once, its descriptor copied; a refused slot: that record not displaced).
        for(size_t i=0;i<w.records.size();++i){auto& r=w.records[i];r.displace=~0u;r.displace_uv=r.displace_lift=0;   // only the displaced keep their elements
            if(!displaces(item,w.records,i)){r.displace_lift_format=0;continue;}
            const auto& d=item.materials->slices[i].displace;
            const std::pair<uint64_t,const void*> key{uint64_t(d.view.ptr),d.texture.get()};   // the exact pair: a slot never written again (the fourth step review's L1)
            auto found=displace_slots_.find(key);
            if(found==displace_slots_.end()){const uint32_t slot=heap->Allocate(gpu.CompletedValue());
                if(slot==BindlessIndices::none){r.displace_lift_format=0;counters.refused+=!w.refused;w.refused=true;continue;}   // counted at the refusal, once an instance
                device->CopyDescriptorsSimple(1,heap->Cpu(slot),d.view,D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
                found=displace_slots_.emplace(key,DisplaceSlot{slot,d.texture,encodes_}).first;}
            found->second.seen=encodes_;r.displace=found->second.slot;r.displace_uv=(*item.slices)[i].displace_uv_offset;r.displace_lift=(*item.slices)[i].displace_lift_offset;
            std::memcpy(r.displace_tiling,d.tiling.data(),sizeof r.displace_tiling);r.displace_speed=d.speed;r.displace_height=d.height;w.displaced=true;}
        const bool frames=std::any_of(w.records.begin(),w.records.end(),[](const RtSkinRecord& r){return r.vertices && r.frame;});
        // A palette the collect did not bind is never read: the auxiliary route falls back to the current rows, no cancel applied.
        for(auto& r:w.records){if(r.palette==1 && (!item.palettes[1] || item.palettes[1]->empty()))r.palette=0;
            if(r.cancel && (!item.palettes[2] || item.palettes[2]->empty()))r.cancel=0;}
        for(const auto& r:w.records)w.widest=(std::max)(w.widest,r.vertices);
        // A slice whose source changed size since the first build (a stream's) would change the geometries a refit must keep: this
        // frame keeps the instance's last positions (none yet: left out).
        if(b.positions && (b.vertices.size()!=w.records.size() || !std::equal(b.vertices.begin(),b.vertices.end(),w.records.begin(),
            [](uint32_t v,const RtSkinRecord& r){return v==r.vertices;}))){if(b.built)instance(item);else{++counters.failed;rest(item);}continue;}
        if(!b.positions)try{   // first written: its positions and its structure, sized once (the collect makes a new one if its slices change)
            // I-0143 tranche 3: its skinned frames after the positions (12 bytes a vertex), when a slice has one.
            const uint64_t need=vertices*12+(frames?vertices*kRtSkinFrameBytes:0);
            b.positions=gpu.CreateStreamed(BufferDesc(RtAlign(need),D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS),D3D12_RESOURCE_STATE_COMMON,PlacedKind::Buffer);
            b.positions_bytes=RtAlign(need);b.frames=frames?static_cast<uint32_t>(vertices*12):~0u;b.vertices.clear();for(const auto& r:w.records)b.vertices.push_back(r.vertices);
            {auto bases=std::make_shared<std::vector<uint32_t>>();for(const auto& r:w.records)bases->push_back(r.first);b.bases=std::move(bases);}
            const auto geometries=SkinnedGeometries(item,w.records,b.positions->GetGPUVirtualAddress());
            D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS inputs{D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL,
                D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_UPDATE|D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE,
                static_cast<UINT>(geometries.size()),D3D12_ELEMENTS_LAYOUT_ARRAY};
            inputs.pGeometryDescs=geometries.data();
            D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO sizes{};device->GetRaytracingAccelerationStructurePrebuildInfo(&inputs,&sizes);
            if(!sizes.ResultDataMaxSizeInBytes)throw std::runtime_error("rt skin prebuild");
            b.structure=Structure(gpu,sizes.ResultDataMaxSizeInBytes);b.structure_bytes=RtAlign(sizes.ResultDataMaxSizeInBytes);
            b.build_scratch=RtAlign((std::max)(sizes.ScratchDataSizeInBytes,uint64_t(256)));b.update_scratch=RtAlign((std::max)(sizes.UpdateScratchDataSizeInBytes,uint64_t(256)));
        }catch(const std::exception&){b.positions.Reset();b.structure.Reset();b.retry=120;++counters.failed;rest(item);continue;}   // a placement refused: left out 120 frames (T6: or in its rest pose), the others go on
        w.rebuild=!b.built || b.updates>=kRebuildAfter;w.scratch_offset=scratch_need;scratch_need+=w.rebuild?b.build_scratch:b.update_scratch;
        work.push_back(std::move(w));}
    sweep();   // I-0149 T8v
    if(work.empty())return;
    // One scratch for the frame's builds, each its own range (they may overlap on the GPU); grown by half again, the former kept until
    // the list being recorded completed (as the top level's).
    if(!scratch_ || scratch_bytes_<scratch_need){
        const uint64_t size=RtAlign((std::max)(scratch_need,scratch_bytes_+scratch_bytes_/2));
        if(scratch_)RetireAfterCurrentRecording(std::make_shared<ComPtr<ID3D12Resource>>(std::move(scratch_)));
        const auto placement=HeapOf(D3D12_HEAP_TYPE_DEFAULT);const auto desc=BufferDesc(size,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        Check(device->CreateCommittedResource(&placement,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&scratch_)),"rt skin scratch");scratch_bytes_=size;}
    // The previous frame's builds on this scratch and their reads of the positions done before these writes.
    D3D12_RESOURCE_BARRIER before{};before.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;list->ResourceBarrier(1,&before);
    // I-0149 T8v: the bindless heap for the displacement maps, set before the root signature (its CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED flag:
    // the heap first, as auto_exposure.cpp and rt_denoise.cpp); the passes after this set their own (gbuffer_encoder.h's « A loop starts with a fresh state »).
    {ID3D12DescriptorHeap* heaps[]{heap_ok?heap->Heap():empty_heap_.Get()};list->SetDescriptorHeaps(1,heaps);}
    list->SetComputeRootSignature(root_.Get());list->SetPipelineState(pipeline_.Get());
    std::vector<D3D12_RESOURCE_BARRIER> written;written.reserve(work.size());
    for(const auto& w:work){const auto& item=*w.item;
        const auto put=[&](const void* bytes,uint64_t size){const auto range=upload(size);std::memcpy(range.cpu,bytes,size);return range.gpu;};
        // The records, then the instance's world row (rt_skin.hlsl reads it after the last record, for its mode-3 slices), then T6
        // its wind block (read by the slices with a wind).
        const size_t record_bytes=w.records.size()*sizeof(RtSkinRecord),wind_bytes=item.wind?item.wind->size():0;
        std::vector<uint8_t> table(record_bytes+sizeof item.world+wind_bytes);std::memcpy(table.data(),w.records.data(),record_bytes);
        std::memcpy(table.data()+record_bytes,item.world.data(),sizeof item.world);
        if(item.wind)std::memcpy(table.data()+record_bytes+sizeof item.world,item.wind->data(),wind_bytes);
        const auto records=put(table.data(),table.size());
        // I-0143 tranche 3: rows[5] the byte of its skinned frames (~0: none written; the records' frames then not read).
        std::array<D3D12_GPU_VIRTUAL_ADDRESS,3> palettes{};uint32_t rows[12]{0,0,0,static_cast<uint32_t>(w.records.size()),0,item.blas->frames,std::bit_cast<uint32_t>(time),0,
            std::bit_cast<uint32_t>(item.scroll[0]),std::bit_cast<uint32_t>(item.scroll[1]),std::bit_cast<uint32_t>(item.scroll[2]),std::bit_cast<uint32_t>(item.scroll[3])};   // I-0149 T8v: the time, VC_TexScroll_0
        for(size_t p=0;p<3;++p)if(item.palettes[p] && !item.palettes[p]->empty()){palettes[p]=put(item.palettes[p]->data(),item.palettes[p]->size()*sizeof(std::array<float,12>));rows[p]=static_cast<uint32_t>(item.palettes[p]->size());}
        list->SetComputeRootShaderResourceView(2,records);
        // A palette not bound reads the current rows' address with no row (its count 0: every index reads a zero row); with no
        // current rows (T6: a placed instance) the records' address, never read.
        for(size_t p=0;p<3;++p)list->SetComputeRootShaderResourceView(3+static_cast<UINT>(p),palettes[p]?palettes[p]:palettes[0]?palettes[0]:records);
        list->SetComputeRootUnorderedAccessView(6,item.blas->positions->GetGPUVirtualAddress());
        // One dispatch a source its slices read (the storage, each physics stream): the others' rows return at once.
        for(uint32_t source=0;source<=item.sources.size();++source){
            if(std::none_of(w.records.begin(),w.records.end(),[&](const RtSkinRecord& r){return r.vertices && r.source==source;}))continue;
            rows[4]=source;list->SetComputeRoot32BitConstants(0,12,rows,0);
            list->SetComputeRootShaderResourceView(1,(source?item.sources[source-1]:item.source)->GetGPUVirtualAddress());
            list->Dispatch((w.widest+63)/64,static_cast<UINT>(w.records.size()),1);}
        D3D12_RESOURCE_BARRIER t{};t.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;   // promoted to UNORDERED_ACCESS by the dispatch (a buffer starts each submission in COMMON)
        t.Transition={item.blas->positions.Get(),0,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE};written.push_back(t);
        bool winds{};uint64_t displaced{};for(const auto& r:w.records){counters.vertices+=r.vertices;if(r.wind){counters.wind_vertices+=r.vertices;winds=true;}
            if(r.vertices && r.displace!=~0u)displaced+=r.vertices;}
        counters.winds+=winds;if(displaced){++counters.displaced;counters.displaced_vertices+=displaced;}}   // I-0149 T8v
    list->ResourceBarrier(static_cast<UINT>(written.size()),written.data());
    for(const auto& w:work){const auto& item=*w.item;auto& b=*item.blas;
        const auto geometries=SkinnedGeometries(item,w.records,b.positions->GetGPUVirtualAddress());
        D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC build{};
        build.Inputs={D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL,D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_UPDATE|
            D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE|(w.rebuild?D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_NONE:D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PERFORM_UPDATE),
            static_cast<UINT>(geometries.size()),D3D12_ELEMENTS_LAYOUT_ARRAY};
        build.Inputs.pGeometryDescs=geometries.data();
        build.DestAccelerationStructureData=b.structure->GetGPUVirtualAddress();
        build.SourceAccelerationStructureData=w.rebuild?0:b.structure->GetGPUVirtualAddress();   // a refit in place
        build.ScratchAccelerationStructureData=scratch_->GetGPUVirtualAddress()+w.scratch_offset;
        list->BuildRaytracingAccelerationStructure(&build,0,nullptr);
        if(w.rebuild){++counters.builds;b.updates=0;}else{++counters.refits;++b.updates;}
        b.built=true;b.generation=item.generation;b.time=time;b.timed=true;
        // The seventh's L1: `written` only for positions written displaced (placed ones leave the time's gate to the candidate's records).
        // The eighth's M1: a slot refused leaves `written` reset, so the next frame tries again whatever the time.
        if(w.displaced && !w.refused){b.still.reset();b.written=item.materials;}else if(b.displaced_written || w.refused){b.still.reset();b.written.reset();}
        b.displaced_written=w.displaced;instance(item);}   // I-0149 T8v: the time its displaced positions were written at
    sweep();
}

void RtSkinner::Close(BindlessHeap* heap,uint64_t ticket) noexcept {
    // I-0149 T8v (the fourth step review's L3): the displacement maps' slots given back, as RtMaterialTable::Close does.
    if(heap && heap->IsOpen())for(const auto& [key,slot]:displace_slots_)try{heap->Release(slot.slot,ticket);}catch(...){}
    displace_slots_.clear();root_.Reset();pipeline_.Reset();scratch_.Reset();scratch_bytes_=0;empty_heap_.Reset();
}

D3D12_GPU_VIRTUAL_ADDRESS RtTlas::Build(ID3D12Device5* device,ID3D12GraphicsCommandList4* list,D3D12_GPU_VIRTUAL_ADDRESS descs,uint32_t count) {
    if(!count)return 0;
    if(!device || !list || !descs || descs%D3D12_RAYTRACING_INSTANCE_DESCS_BYTE_ALIGNMENT)throw std::invalid_argument("rt tlas input");
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS inputs{D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL,
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_BUILD,count,D3D12_ELEMENTS_LAYOUT_ARRAY};
    inputs.InstanceDescs=descs;
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO sizes{};device->GetRaytracingAccelerationStructurePrebuildInfo(&inputs,&sizes);
    if(!sizes.ResultDataMaxSizeInBytes)throw std::runtime_error("rt tlas prebuild");
    // Grown by half again (rare: a zone's first frames), the former kept until the list being recorded completed.
    const auto grow=[&](ComPtr<ID3D12Resource>& buffer,uint64_t& bytes,uint64_t need,D3D12_RESOURCE_STATES state,const char* what){
        if(buffer && bytes>=need)return;
        const uint64_t size=RtAlign((std::max)(need,bytes+bytes/2));
        if(buffer)RetireAfterCurrentRecording(std::make_shared<ComPtr<ID3D12Resource>>(std::move(buffer)));
        const auto heap=HeapOf(D3D12_HEAP_TYPE_DEFAULT);const auto desc=BufferDesc(size,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        Check(device->CreateCommittedResource(&heap,D3D12_HEAP_FLAG_NONE,&desc,state,nullptr,IID_PPV_ARGS(&buffer)),what);bytes=size;};
    grow(structure_,structure_bytes_,sizes.ResultDataMaxSizeInBytes,D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE,"rt tlas structure");
    grow(scratch_,scratch_bytes_,(std::max)(sizes.ScratchDataSizeInBytes,uint64_t(256)),D3D12_RESOURCE_STATE_COMMON,"rt tlas scratch");   // promoted by the build
    // A null UAV barrier first (T1 final review M1): the BLAS builds and compaction copies on the ingress lists go in the same
    // ExecuteCommandLists call as this list, where lists may overlap; their writes complete before this build reads them.
    D3D12_RESOURCE_BARRIER written{};written.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;list->ResourceBarrier(1,&written);
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC build{};build.Inputs=inputs;
    build.DestAccelerationStructureData=structure_->GetGPUVirtualAddress();build.ScratchAccelerationStructureData=scratch_->GetGPUVirtualAddress();
    list->BuildRaytracingAccelerationStructure(&build,0,nullptr);
    // A null UAV barrier: the structure readable, and the scratch free for a later build on the same list (T1 step review L1).
    D3D12_RESOURCE_BARRIER done{};done.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;list->ResourceBarrier(1,&done);
    return structure_->GetGPUVirtualAddress();
}

namespace {
bool SameSlice(const RtMaterialSlice& x,const RtMaterialSlice& y) noexcept {
    for(uint32_t k=0;k<RtTextureRoles;++k)if(x.views[k].ptr!=y.views[k].ptr || x.textures[k]!=y.textures[k] || x.tiling[k]!=y.tiling[k])return false;
    if(x.index_offset!=y.index_offset || x.index_width!=y.index_width || x.position_offset!=y.position_offset || x.position_stride!=y.position_stride ||
       x.uv_offset!=y.uv_offset || x.uv_stride!=y.uv_stride || x.uv_format!=y.uv_format || x.normal_offset!=y.normal_offset || x.normal_stride!=y.normal_stride ||
       x.tangent_offset!=y.tangent_offset || x.tangent_stride!=y.tangent_stride || x.albedo!=y.albedo || x.emissive!=y.emissive || x.material!=y.material || x.emits_only!=y.emits_only ||
       x.alpha!=y.alpha || x.alpha_texture!=y.alpha_texture || x.ref!=y.ref || x.colour_offset!=y.colour_offset || x.colour_stride!=y.colour_stride ||
       x.translucency!=y.translucency || x.translucency_offset!=y.translucency_offset || x.translucency_stride!=y.translucency_stride ||
       x.translucency_format!=y.translucency_format ||   // I-0149 T6b
       x.colour_format!=y.colour_format || x.keep!=y.keep || x.family!=y.family || x.unscrolled!=y.unscrolled || x.normal_half!=y.normal_half ||
       x.tangent_half!=y.tangent_half || x.mul!=y.mul || x.mul_mask!=y.mul_mask || x.blend_emissive!=y.blend_emissive || x.rock!=y.rock || x.interior!=y.interior || x.blend_pulse!=y.blend_pulse || x.rim!=y.rim || x.dielectric!=y.dielectric || x.diffuse_stand_in!=y.diffuse_stand_in || x.crystal!=y.crystal || x.flow!=y.flow || x.flow_emission!=y.flow_emission || x.water_bump!=y.water_bump || x.skin!=y.skin || x.eye!=y.eye || x.hair!=y.hair || x.face!=y.face || x.face_both!=y.face_both || x.wind!=y.wind || x.wind_offset!=y.wind_offset ||
       x.displace.view.ptr!=y.displace.view.ptr || x.displace.texture!=y.displace.texture || x.displace.tiling!=y.displace.tiling || x.displace.speed!=y.displace.speed ||
       x.displace.height!=y.displace.height || x.displace.uv_offset!=y.displace.uv_offset || x.displace.lift_offset!=y.displace.lift_offset ||
       x.displace.lift_format!=y.displace.lift_format || x.displace.on!=y.displace.on ||   // I-0149 T8v
       x.ambient!=y.ambient || x.lightmap_offset!=y.lightmap_offset || x.lightmap_stride!=y.lightmap_stride || x.lightmap_format!=y.lightmap_format || x.layers.size()!=y.layers.size() ||
       x.forward!=y.forward || x.forward_blend!=y.forward_blend || x.forward_colour_offset!=y.forward_colour_offset ||
       x.forward_colour_stride!=y.forward_colour_stride || x.forward_colour_format!=y.forward_colour_format || x.forward_kind!=y.forward_kind)return false;   // I-0125 R6d
    for(size_t k=0;k<x.layers.size();++k)if(!SameSlice(x.layers[k],y.layers[k]))return false;   // R3c: a blend's layers
    return true;
}
}
bool RtSameMaterials(const RtMaterialSet& a,const RtMaterialSet& b) noexcept {
    if(a.buffer!=b.buffer || a.non_opaque!=b.non_opaque || a.skin!=b.skin || a.wind!=b.wind || a.slices.size()!=b.slices.size())return false;
    if(a.dol!=b.dol || a.sh!=b.sh || a.forward!=b.forward || a.photons_only!=b.photons_only || a.water!=b.water)return false;   // I-0125 R6a, R6d; I-0149 T8b step 3 (water: step 4)
    for(size_t s=0;s<a.slices.size();++s)if(!SameSlice(a.slices[s],b.slices[s]))return false;
    return true;
}
uint32_t RtMaterialTable::RawView(ID3D12Device* device,BindlessHeap& heap,uint64_t completed,View& view,ID3D12Resource* buffer) {
    if(view.slot!=BindlessIndices::none && view.buffer)return view.slot;
    view.slot=heap.Allocate(completed);if(view.slot==BindlessIndices::none)return view.slot;
    D3D12_SHADER_RESOURCE_VIEW_DESC d{DXGI_FORMAT_R32_TYPELESS,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
    d.Buffer.NumElements=static_cast<UINT>(buffer->GetDesc().Width/4);d.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;
    device->CreateShaderResourceView(buffer,&d,heap.Cpu(view.slot));view.buffer=buffer;return view.slot;
}
uint32_t RtMaterialTable::TextureView(ID3D12Device* device,BindlessHeap& heap,uint64_t completed,const std::shared_ptr<const void>& texture,
    D3D12_CPU_DESCRIPTOR_HANDLE view) {
    // A view is counted by the entries naming it and keeps a weak reference to its texture, a make_shared record whose block (and
    // so its address) outlives it: its address is never a new texture's while the view lives (final review L3: no expired branch).
    auto& v=textures_[texture.get()];   // I-0120 S13: its ticket parameter dropped (unused: the release by the last use takes its own)
    if(!v.uses){v.slot=heap.Allocate(completed);if(v.slot==BindlessIndices::none){textures_.erase(texture.get());++full_;return BindlessIndices::none;}
        v.texture=texture;device->CopyDescriptorsSimple(1,heap.Cpu(v.slot),view,D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);}
    ++v.uses;return v.slot;
}
void RtMaterialTable::Retire(BindlessHeap& heap,uint64_t ticket,const Entry& entry) noexcept {
    const auto unuse=[&](auto& map,auto key){const auto found=map.find(key);if(found==map.end() || !found->second.uses)return;
        if(--found->second.uses==0){if(found->second.slot!=BindlessIndices::none)try{heap.Release(found->second.slot,ticket);}catch(...){}map.erase(found);}};
    for(const void* texture:entry.textures)unuse(textures_,texture);
    if(entry.buffer)unuse(buffers_,entry.buffer);
    records_-=entry.count;try{Free(entry.first,entry.count);}catch(...){}   // step review L3: a range not given back is lost, never a terminate
}
void RtMaterialTable::Free(uint32_t first,uint32_t count) {
    if(!count)return;
    auto at=std::lower_bound(free_.begin(),free_.end(),std::pair<uint32_t,uint32_t>{first,0});at=free_.insert(at,{first,count});
    if(at+1!=free_.end() && at->first+at->second==(at+1)->first){at->second+=(at+1)->second;free_.erase(at+1);}   // joined with the next
    if(at!=free_.begin() && (at-1)->first+(at-1)->second==at->first){(at-1)->second+=at->second;free_.erase(at);}   // and the former
}
uint32_t RtMaterialTable::Allocate(uint32_t count) {
    for(auto at=free_.begin();at!=free_.end();++at)if(at->second>=count){const uint32_t first=at->first;   // the first range that fits
        at->first+=count;at->second-=count;if(!at->second)free_.erase(at);return first;}
    return UINT32_MAX;
}
RtMaterialTable::Counters RtMaterialTable::Totals() const noexcept {
    return {entries_.size(),records_,buffers_.size()+positions_.size(),textures_.size(),written_,full_,capacity_,encode_ms_last_,
        encode_calls_?encode_ms_sum_/double(encode_calls_):0.0};
}
RtMaterialTable::Frame RtMaterialTable::Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const Upload& upload,uint64_t ticket,
    uint64_t completed,std::initializer_list<std::span<const RtInstance>> groups,bool with_scroll2) {
    ++frame_;Frame out;
    LARGE_INTEGER started{};QueryPerformanceCounter(&started);
    // Final review M3: the time of each call that names instances, for the row.
    struct Timed {RtMaterialTable& t;LARGE_INTEGER a;bool on{};~Timed(){if(!on)return;LARGE_INTEGER b{},f{};QueryPerformanceCounter(&b);QueryPerformanceFrequency(&f);
        t.encode_ms_last_=1000.0*double(b.QuadPart-a.QuadPart)/double(f.QuadPart);t.encode_ms_sum_+=t.encode_ms_last_;++t.encode_calls_;}} timed{*this,started};
    // Every 16th frame (final review M3), the sets gone (no instance holds them: every frame that read their records is submitted)
    // and those no frame named for kRetireFrames frames: their views unused and their ranges freed; a set made at a gone one's
    // address meanwhile is told apart at its lookup (its entry's set expired) and replaces it.
    if(frame_%kSweepFrames==0){
        for(auto it=entries_.begin();it!=entries_.end();){
            if(it->second.set.expired() || it->second.named+kRetireFrames<frame_){Retire(heap,ticket,it->second);it=entries_.erase(it);}else ++it;}
        for(auto it=positions_.begin();it!=positions_.end();){
            if(it->second.named+kRetireFrames<frame_){if(it->second.slot!=BindlessIndices::none)heap.Release(it->second.slot,ticket);it=positions_.erase(it);}else ++it;}
        for(auto it=lightmaps_.begin();it!=lightmaps_.end();){   // I-0125 R6a: as the positions
            if(it->second.named+kRetireFrames<frame_ || it->second.texture.expired()){if(it->second.slot!=BindlessIndices::none)heap.Release(it->second.slot,ticket);it=lightmaps_.erase(it);}else ++it;}}
    // I-0125 R6d: the forward blocks (RtForwardRow) after the bases, one a block however many instances share it (a draw group's:
    // CollectNativeRtForwardBlocks), in the order first met.
    uint32_t instances{};uint64_t bases{};std::unordered_map<const RtForwardRow*,uint32_t> block_of;
    for(const auto& group:groups)for(const auto& instance:group){++instances;if(instance.positions && instance.bases)bases+=instance.bases->size()+1;   // I-0143 t3: + its frames' word
        if(instance.ambient.forward)block_of.try_emplace(instance.ambient.forward.get(),static_cast<uint32_t>(block_of.size()));}
    const uint64_t forwards=block_of.size();
    if(!instances)return out;
    if(!device || !list)throw std::invalid_argument("rt material table input");
    timed.on=true;
    std::vector<const Entry*> named;named.reserve(instances);   // each instance's entry (null: no set), for its row
    // The sets first named this frame: their records made (their views counted) into the CPU table.
    std::vector<std::pair<uint32_t,uint32_t>> dirty;bool grown{};
    // I-0149 T8v (its final review's L9): a set for a worm's displacement alone (photons_only without water) is the skinner's only: no entry.
    for(const auto& group:groups)for(const auto& instance:group){if(!instance.materials || (instance.materials->photons_only && !instance.materials->water)){named.push_back(nullptr);continue;}
        const auto* set=instance.materials.get();auto [it,fresh]=entries_.try_emplace(set);
        // Defensive (the entry's weak reference keeps a make_shared set's address from reuse): an expired entry met at a lookup
        // is replaced, never read.
        if(!fresh && it->second.set.expired()){Retire(heap,ticket,it->second);it->second=Entry{};fresh=true;}
        auto& entry=it->second;entry.named=frame_;named.push_back(&entry);
        if(!fresh)continue;
        // Final review L4: the entry filled only once its range is held (a throw leaves an empty entry, which retires as nothing).
        // R3c: the slices' records, then their map blends' layer records (RtMaterialSlice::layers), in the slices' order.
        uint64_t layered{};for(const auto& slice:set->slices)layered+=slice.layers.size();
        if(set->slices.size()+layered>0xFFFFFFu){entries_.erase(it);throw std::runtime_error("rt material set past 24 bits");}
        const auto count=static_cast<uint32_t>(set->slices.size()+layered);
        uint32_t first=Allocate(count);
        if(first==UINT32_MAX){   // the table grows by half again (the new buffer written whole below)
            const uint32_t old=capacity_,need=static_cast<uint32_t>((std::max)(uint64_t(old)+count,uint64_t(old)+old/2+256));
            if(need>0xFFFFFFu){entries_.erase(it);throw std::runtime_error("rt material table past 24 bits");}
            Free(old,need-old);capacity_=need;shadow_.resize(need);grown=true;first=Allocate(count);}
        entry.set=instance.materials;entry.count=count;entry.first=first;records_+=count;written_+=count;dirty.push_back({first,count});
        uint32_t buffer=BindlessIndices::none;
        if(set->buffer){auto& v=buffers_[set->buffer.Get()];buffer=RawView(device,heap,completed,v,set->buffer.Get());
            if(buffer==BindlessIndices::none){buffers_.erase(set->buffer.Get());++full_;}else{++v.uses;entry.buffer=set->buffer.Get();}}
        const auto write=[&](const RtMaterialSlice& slice,RtMaterialRecord& r,bool layer){r=RtMaterialRecord{};
            // I-0120 S1: a slice the collect never reached (no programme set, no policy, failed bounds: no position stride) takes no
            // view either, so a hit on it shades with the ray's own normal, not its index and position fields left at zero. A blend's
            // layer record carries no triangle of its own (its slice's), so it keeps the view (the final review's H1).
            r.buffer=layer || slice.position_stride?buffer:BindlessIndices::none;r.keep=slice.keep;r.family=slice.family;for(auto& t:r.textures)t=BindlessIndices::none;
            r.tiling=slice.tiling;r.albedo=slice.albedo;r.emissive=slice.emissive;
            if(r.buffer==BindlessIndices::none)return false;   // no view of its triangles: opaque, no material (a view the heap refused)
            r.index_offset=slice.index_offset;r.index_width=slice.index_width;r.position_offset=slice.position_offset;r.position_stride=slice.position_stride;
            r.uv_offset=slice.uv_offset;r.uv_stride=slice.uv_stride;r.uv_format=slice.uv_format;
            r.normal_offset=slice.normal_offset;r.normal_stride=slice.normal_stride;r.tangent_offset=slice.tangent_offset;r.tangent_stride=slice.tangent_stride;
            r.colour_offset=slice.colour_offset;r.colour_stride=slice.colour_stride;r.colour_format=slice.colour_format;r.ref=slice.ref;
            if(slice.material && slice.translucency>0){r.translucency=slice.translucency;   // I-0149 T6b (no format: the constant form; a material's only)
                r.translucency_offset=slice.translucency_offset;r.translucency_stride=slice.translucency_stride;r.translucency_format=slice.translucency_format;}
            for(uint32_t k=0;k<RtTextureRoles;++k)if(slice.views[k].ptr && slice.textures[k]){
                r.textures[k]=TextureView(device,heap,completed,slice.textures[k],slice.views[k]);
                if(r.textures[k]!=BindlessIndices::none)entry.textures.push_back(slice.textures[k].get());}
            r.flags|=(slice.material?RtRecordMaterial:0u)|(slice.normal_stride?RtRecordNormal:0u)|(slice.tangent_stride?RtRecordTangent:0u)|
                (slice.unscrolled?RtRecordUnscrolled:0u)|(slice.normal_half?RtRecordNormalHalf:0u)|(slice.tangent_half?RtRecordTangentHalf:0u)|
                (slice.mul?RtRecordMul:0u)|(slice.mul_mask?RtRecordMulMask:0u)|(slice.skin?RtRecordSkin:0u)|(slice.eye?RtRecordEye:0u)|(slice.hair?RtRecordHair:0u)|(slice.face?RtRecordFace:0u)|(slice.face_both?RtRecordFaceBoth:0u)|
                (slice.blend_emissive?RtRecordBlendEmissive:0u)|(slice.rock?RtRecordRock:0u)|(slice.interior?RtRecordInterior:0u)|(slice.blend_pulse?RtRecordBlendPulse:0u)|(slice.rim?RtRecordRim:0u)|(slice.dielectric?RtRecordDielectric:0u)|(slice.diffuse_stand_in?RtRecordDiffuseStandIn:0u)|(slice.crystal?RtRecordCrystal:0u)|(slice.flow?RtRecordFlow:0u);
            // I-0120 S4: a material whose diffuse view the heap refused is unread (its hits a miss), not FC_DifMapMulCol over white.
            // I-0143 tranche 1: an emission-only material (RtMaterialSlice::emits_only, the collect's) needs its emissive view instead.
            // I-0143 tranche 2 (the fixes' step review L1): nor an emissive blend's flag then.
            if(slice.material && r.textures[slice.emits_only?RtTextureEmissive:RtTextureDiffuse]==BindlessIndices::none)r.flags&=~(RtRecordMaterial|RtRecordBlendEmissive|RtRecordBlendPulse|RtRecordRock|RtRecordInterior|RtRecordRim|RtRecordFlow);
            // T3's alpha test: its texture's view refused, the slice left opaque (T3 step review L4: never the rays turned off).
            if(slice.alpha && (!slice.alpha_texture || r.textures[RtTextureDiffuse]!=BindlessIndices::none))
                r.flags|=RtRecordAlpha|(slice.alpha_texture?RtRecordAlphaTexture:0u);
            r.ambient=slice.ambient;r.lightmap_offset=slice.lightmap_offset;r.lightmap_stride=slice.lightmap_stride;r.lightmap_format=slice.lightmap_format;   // I-0125 R6a
            // I-0125 R6d: a forward slice whose sampled roles have their views (none: no record, the rays pass it over as a forward-only
            // slice): the diffuse for GXFlver_Col, the four roles for the zenith's, three for the cloud sheets' (the fixes' step review M2).
            const uint32_t sampled=slice.forward_kind==RtForwardBlendMask?4u:slice.forward_kind==RtForwardOpacity?3u:1u;
            if(slice.forward && std::all_of(r.textures.begin(),r.textures.begin()+sampled,[](uint32_t t){return t!=BindlessIndices::none;})){r.flags|=RtRecordForward;r.forward=slice.forward_blend|slice.forward_kind<<8;
                r.forward_colour_offset=slice.forward_colour_offset;r.forward_colour_stride=slice.forward_colour_stride;r.forward_colour_format=slice.forward_colour_format;}
            return true;};
        uint32_t next_layer=first+static_cast<uint32_t>(set->slices.size());
        for(size_t s=0;s<set->slices.size();++s){const auto& slice=set->slices[s];auto& r=shadow_[first+s];
            const bool viewed=write(slice,r,false);
            if(slice.rock && slice.layers.size()!=1)r.flags&=~(RtRecordMaterial|RtRecordRock);   // I-0143 t3: RockBlend's one layer record, or no material
            if(slice.interior && slice.layers.size()!=1)r.flags&=~(RtRecordMaterial|RtRecordInterior);   // and Interior's
            if(slice.flow && slice.layers.size()!=1)r.flags&=~(RtRecordMaterial|RtRecordFlow);   // I-0144 12.1 suite 12: the lava's one flow record, or no material
            if(slice.rim && slice.layers.size()!=1)r.flags&=~RtRecordRim;   // I-0143 t4: the rim's one layer record, or no rim (the rest of the material kept)
            // I-0149 T4c's step review M4: a crystal only whole, its four views (the programmes write albedo, F0, normal and emission from
            // all of them): else no material, nor its crystal and dielectric flags.
            if(viewed && (r.flags&RtRecordCrystal) && (r.textures[RtTextureSpecular]==BindlessIndices::none || r.textures[RtTextureBump]==BindlessIndices::none ||
               r.textures[RtTextureEmissive]==BindlessIndices::none))r.flags&=~(RtRecordMaterial|RtRecordCrystal|RtRecordDielectric);
            if(slice.crystal && !(r.flags&RtRecordMaterial))r.flags&=~(RtRecordCrystal|RtRecordDielectric);   // its diffuse view refused (S4's rule above)
            if(slice.layers.empty())continue;
            // (R6d, the fixes' step review L1: a forward kind's layer record is its parts, not a blend's: no RtRecordLayers.)
            if(viewed){r.flags|=slice.mul || slice.forward || slice.rock || slice.interior || slice.rim || slice.flow || slice.water_bump?0u:RtRecordLayers;r.extension=next_layer;}   // R3c: a Mul piece's second layer (RtRecordMul) or a blend's; I-0143 t3: RockBlend's
            const uint32_t layers_from=next_layer;
            for(const auto& layer:slice.layers)(void)write(layer,shadow_[next_layer++],true);
            // I-0143 tranche 2 (its step review L1, L2): an emissive blend's flag only with the record after its layers' (the shader's
            // extension + layers - 1, layers its second layer's count), never another set's record read; its emission only with both
            // emissions' views (the albedo's unmasked weight kept), never one layer's emission over the whole surface.
            if(viewed && (r.flags&RtRecordBlendEmissive)){
                const float blend_layers=slice.layers.front().albedo[3];
                // I-0143 tranche 4: a pulsed blend (RtRecordBlendPulse) holds its pulse record after the emission's (one more), its
                // emission only with the pulse's two views (the programme multiplies both layers' emissions by it: none without them).
                const bool pulse=(r.flags&RtRecordBlendPulse)!=0;const size_t emitted=size_t(blend_layers);
                if(!(blend_layers>=2 && blend_layers<=4 && slice.layers.size()==emitted+(pulse?1:0))){r.flags&=~(RtRecordBlendEmissive|RtRecordBlendPulse);r.textures[RtTextureEmissive]=BindlessIndices::none;}
                else if(shadow_[layers_from+emitted-1].textures[RtTextureEmissive]==BindlessIndices::none)r.textures[RtTextureEmissive]=BindlessIndices::none;
                else if(pulse && (shadow_[layers_from+emitted].textures[RtTextureDiffuse]==BindlessIndices::none ||
                    shadow_[layers_from+emitted].textures[RtTextureSpecular]==BindlessIndices::none)){   // tranche 4's final review L4: its flag too
                    r.textures[RtTextureEmissive]=BindlessIndices::none;r.flags&=~RtRecordBlendPulse;}}
            if(!(r.flags&RtRecordBlendEmissive))r.flags&=~RtRecordBlendPulse;
            // I-0143 tranche 3: RockBlend only whole, its one layer record with B's diffuse and the detail bump viewed and its own bump
            // viewed (the programme writes no albedo or normal without them): else no material (I-0120 S4's rule), never A alone.
            if(viewed && (r.flags&RtRecordRock)){const auto& b=shadow_[layers_from];
                if(r.textures[RtTextureBump]==BindlessIndices::none || b.textures[RtTextureDiffuse]==BindlessIndices::none ||
                   b.textures[RtTextureBump]==BindlessIndices::none)r.flags&=~(RtRecordMaterial|RtRecordRock);}
            // Interior only with its bump and F0 views beside its atlas's (the material's check above): the programme writes all three.
            if(viewed && (r.flags&RtRecordInterior) && (r.textures[RtTextureBump]==BindlessIndices::none || r.textures[RtTextureSpecular]==BindlessIndices::none))
                r.flags&=~(RtRecordMaterial|RtRecordInterior);
            // I-0143 tranche 4: the rim only with its noise and atlas views, and the F0 view where its factor reads it (Ms, its
            // emissive's w, not 0): else no rim, the glow kept (the programme writes the rim from all of them).
            if(viewed && (r.flags&RtRecordRim)){const auto& rim=shadow_[layers_from];
                if(rim.textures[RtTextureDiffuse]==BindlessIndices::none || rim.textures[RtTextureSpecular]==BindlessIndices::none ||
                   (slice.layers.front().emissive[3]!=0 && r.textures[RtTextureSpecular]==BindlessIndices::none))r.flags&=~RtRecordRim;}
            // I-0144 12.1 suite 12: the lava only whole, its F0, bump and emission views beside its albedo's and its flow record with the
            // flow map's view and TEXCOORD2 (the programme writes GB2, GB3, GB0 and GB5 from all of them, along the flow): else no
            // material (I-0120 S4's rule), never the textures unflowed. I-0149 « Next » 7: the character form (FlowmapVertexOffset, its
            // flow_emission false: no GB5) has no emission view or TEXCOORD2 to require (the step review's L1: by the form, not a texture pointer).
            if(viewed && (r.flags&RtRecordFlow)){const auto& f=shadow_[layers_from];const bool emits=slice.flow_emission;
                if(r.textures[RtTextureSpecular]==BindlessIndices::none || r.textures[RtTextureBump]==BindlessIndices::none ||
                   (emits && r.textures[RtTextureEmissive]==BindlessIndices::none) || f.textures[RtTextureDiffuse]==BindlessIndices::none || (emits && !f.uv_stride))
                    r.flags&=~(RtRecordMaterial|RtRecordFlow);}
            if(!(r.flags&RtRecordMaterial))r.flags&=~RtRecordFlow;
            // I-0149 T8b step 3: the water's three layers only whole (the photons read every part: the three views, TEXCOORD0 and TEXCOORD1,
            // NORMAL and TANGENT, the triangle's view), else no flag: no photon refracts there (CausticWaterNormal refuses it; no flux, the read's factor 1).
            if(viewed && slice.water_bump && slice.layers.size()==1){const auto& w=shadow_[layers_from];
                if(w.textures[RtTextureDiffuse]!=BindlessIndices::none && w.textures[RtTextureSpecular]!=BindlessIndices::none && w.textures[RtTextureBump]!=BindlessIndices::none &&
                   w.uv_stride && w.lightmap_stride && w.normal_stride && w.tangent_stride && !(w.flags&(RtRecordNormalHalf|RtRecordTangentHalf)))r.flags|=RtRecordWaterBump;}}}
    // The table: created or grown (written whole from the CPU table, the former buffer retired after this list), else the new
    // ranges copied in; then readable by every shader stage (a buffer starts each submission in COMMON: the copy promotes it).
    const auto copy_in=[&](ID3D12Resource* into,uint64_t at,const void* bytes,uint64_t size){const auto range=upload(size);
        if(!range.cpu || !range.resource)throw std::runtime_error("rt material upload");std::memcpy(range.cpu,bytes,size);
        list->CopyBufferRegion(into,at,range.resource,range.offset,size);};
    std::vector<D3D12_RESOURCE_BARRIER> readable;
    const auto read_after=[&](ID3D12Resource* buffer){D3D12_RESOURCE_BARRIER b{};b.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        b.Transition={buffer,0,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};readable.push_back(b);};
    if(grown || (!table_ && capacity_)){
        if(table_)RetireAfterCurrentRecording(std::make_shared<ComPtr<ID3D12Resource>>(std::move(table_)));
        const auto heap_props=HeapOf(D3D12_HEAP_TYPE_DEFAULT);const auto desc=BufferDesc(uint64_t(capacity_)*sizeof(RtMaterialRecord),D3D12_RESOURCE_FLAG_NONE);
        Check(device->CreateCommittedResource(&heap_props,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&table_)),"rt material table");
        copy_in(table_.Get(),0,shadow_.data(),uint64_t(capacity_)*sizeof(RtMaterialRecord));read_after(table_.Get());}
    else if(!dirty.empty()){
        std::sort(dirty.begin(),dirty.end());
        for(size_t k=0;k<dirty.size();){uint32_t first=dirty[k].first,end=first+dirty[k].second;   // adjacent ranges in one copy
            for(++k;k<dirty.size() && dirty[k].first==end;++k)end+=dirty[k].second;
            copy_in(table_.Get(),uint64_t(first)*sizeof(RtMaterialRecord),shadow_.data()+first,uint64_t(end-first)*sizeof(RtMaterialRecord));}
        read_after(table_.Get());}
    // The rows (one an instance, in the top level's order), then the skinned instances' slice bases, then the forward blocks.
    const uint64_t forward_at=uint64_t(instances)*sizeof(RtInstanceRow)+bases*4;
    // I-0149 T8b step 3: then each instance's VC_TexScroll_2 (16 bytes, in the rows' order; the water's third layer, CausticWaterNormal).
    const uint64_t scroll2_at=(forward_at+forwards*sizeof(RtForwardRow)+15)&~uint64_t(15);
    const uint64_t rows_size=with_scroll2?RtAlign(scroll2_at+uint64_t(instances)*16):RtAlign(forward_at+forwards*sizeof(RtForwardRow));
    if((with_scroll2?scroll2_at+uint64_t(instances)*16:forward_at+forwards*sizeof(RtForwardRow))>UINT32_MAX)throw std::runtime_error("rt material rows size");   // the second step review's L1
    if(!rows_ || rows_bytes_<rows_size){
        if(rows_)RetireAfterCurrentRecording(std::make_shared<ComPtr<ID3D12Resource>>(std::move(rows_)));
        const uint64_t size=RtAlign((std::max)(rows_size,rows_bytes_+rows_bytes_/2));
        const auto heap_props=HeapOf(D3D12_HEAP_TYPE_DEFAULT);const auto desc=BufferDesc(size,D3D12_RESOURCE_FLAG_NONE);
        Check(device->CreateCommittedResource(&heap_props,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&rows_)),"rt material rows");rows_bytes_=size;}
    const auto frame=upload(rows_size);if(!frame.cpu || !frame.resource)throw std::runtime_error("rt material upload");
    auto* rows=reinterpret_cast<RtInstanceRow*>(frame.cpu);
    uint32_t* base=reinterpret_cast<uint32_t*>(frame.cpu+uint64_t(instances)*sizeof(RtInstanceRow));uint32_t next_base=0;
    auto* forward=reinterpret_cast<RtForwardRow*>(frame.cpu+forward_at);for(const auto& [block,at]:block_of)forward[at]=*block;
    auto* scroll2=with_scroll2?reinterpret_cast<float*>(frame.cpu+scroll2_at):nullptr;   // I-0149 T8b step 3
    out.firsts.reserve(instances);
    size_t k=0;
    for(const auto& group:groups)for(const auto& instance:group){auto& row=*rows++;row.positions=row.bases=BindlessIndices::none;
        std::memcpy(row.scroll.data(),&instance.scroll[0],16);std::memcpy(row.scroll1.data(),&instance.scroll[4],16);std::memcpy(row.scroll3.data(),&instance.scroll[12],16);
        if(scroll2){std::memcpy(scroll2,&instance.scroll[8],16);scroll2+=4;}   // I-0149 T8b step 3: VC_TexScroll_2
        row.skin=instance.skin;row.frame=instance.frame;row.first=row.count=0;
        row.atlas=instance.ambient.atlas;row.rotate=instance.ambient.rotate;row.sh=instance.ambient.sh;std::memcpy(row.hdr.data(),instance.ambient.hdr.data(),12);
        row.lit={(instance.ambient.sh_read?1u:0u)|(instance.materials && instance.materials->non_opaque?2u:0u),BindlessIndices::none,BindlessIndices::none,instance.ambient.light_set};   // bit 1: RtFillInstanceDescs' FORCE_NON_OPAQUE (I-0144 12.1 suite 12's step review H1)
        row.forward=BindlessIndices::none;   // I-0125 R6d: its forward block's byte
        if(instance.ambient.forward)row.forward=static_cast<uint32_t>(forward_at+block_of.at(instance.ambient.forward.get())*sizeof(RtForwardRow));
        // I-0125 R6a: its lightmaps' views, one slot a texture, named by this frame (released kRetireFrames after the last frame naming it).
        for(uint32_t m=0;m<2;++m)if(const auto& texture=instance.ambient.lightmaps[m];texture && instance.ambient.views[m].ptr){auto& v=lightmaps_[texture.get()];
            // The final review's L2: a held texture's slot never rewritten. The weak reference keeps a make_shared record's block (every
            // NativeTextureRecord is one), so no new texture takes a live entry's address.
            if(v.slot==BindlessIndices::none){v.slot=heap.Allocate(completed);
                if(v.slot==BindlessIndices::none){lightmaps_.erase(texture.get());++full_;continue;}
                device->CopyDescriptorsSimple(1,heap.Cpu(v.slot),instance.ambient.views[m],D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);v.texture=texture;}
            v.named=frame_;row.lit[1+m]=v.slot;}
        // I-0132 R11f's step review M2: the row's first from a local (the row lives in the upload arena, a GPU upload heap: never read back).
        const Entry* entry=named[k++];uint32_t first=0;if(entry){first=entry->first;row.first=first;row.count=entry->count;}
        // I-0149 T8b step 3: a set made for the photons alone: no record for any other ray (count 0, as with no set), its count for the photons when it has water (I-0149 T8v).
        // A skinned one: neither (the photons refuse a skinned water; the sixth step review's M1 and L1: its positions none, as with no set).
        const bool photons_only=entry && instance.materials && instance.materials->photons_only;
        if(photons_only){if(!instance.positions && instance.materials->water)row.lit[0]|=row.count<<8;row.count=0;}   // I-0149 T8v (its eighth step review's M2): the photons' count only for a water set
        // I-0149 T8b step 4 (its design's skip): an unskinned instance whose records hold a water slice, the photons' (path_caustics refuses a skinned water)
        if(with_scroll2 && entry && instance.materials && !instance.positions && instance.materials->water)++out.water;   // its step review's L2: the collect's flag
        out.firsts.push_back(first);
        if(entry && !photons_only && instance.positions && instance.bases){   // a skinned instance: its positions' view, named by this frame (I-0120 S7: only with a set)
            auto& v=positions_[instance.positions.Get()];v.named=frame_;
            // Step review L1: a view the heap refused: no record read at its hits (its bind-pose positions are not its placed ones).
            if(RawView(device,heap,completed,v,instance.positions.Get())==BindlessIndices::none){positions_.erase(instance.positions.Get());++full_;row.count=0;}
            // I-0143 tranche 3: the word before its bases the byte of its skinned frames in the positions (~0: none).
            else{base[next_base++]=instance.frames;row.positions=v.slot;row.bases=static_cast<uint32_t>(uint64_t(instances)*sizeof(RtInstanceRow)+4ull*next_base);
                for(const uint32_t b:*instance.bases)base[next_base++]=b;}}}
    list->CopyBufferRegion(rows_.Get(),0,frame.resource,frame.offset,rows_size);read_after(rows_.Get());
    list->ResourceBarrier(static_cast<UINT>(readable.size()),readable.data());
    out.table=table_?table_->GetGPUVirtualAddress():0;out.rows=rows_->GetGPUVirtualAddress();out.records=static_cast<uint32_t>(records_);out.instances=instances;
    out.scroll2=with_scroll2?static_cast<uint32_t>(scroll2_at):UINT32_MAX;
    return out;
}
void RtMaterialTable::Close(BindlessHeap* heap,uint64_t ticket) noexcept {
    if(heap)try{for(const auto* map:{&buffers_,&positions_})for(const auto& [k,v]:*map)if(v.slot!=BindlessIndices::none)heap->Release(v.slot,ticket);
        for(const auto& [k,v]:lightmaps_)if(v.slot!=BindlessIndices::none)heap->Release(v.slot,ticket);   // I-0125 R6a
        for(const auto& [k,v]:textures_)if(v.slot!=BindlessIndices::none)heap->Release(v.slot,ticket);}catch(...){}
    buffers_.clear();positions_.clear();textures_.clear();lightmaps_.clear();entries_.clear();free_.clear();shadow_.clear();
    table_.Reset();rows_.Reset();capacity_=0;rows_bytes_=0;records_=0;
}

bool RtViewCameraOf(const SceneViewInput& camera,RtViewConstants& out) noexcept {
    SceneView checked{};if(!BuildSceneView(camera,checked))return false;
    const auto& pose=camera.camera_pose;
    const float aspect=camera.explicit_aspect==0?float(camera.width)/float(camera.height):camera.explicit_aspect;
    const float sy=std::cos(camera.vertical_fov*.5f)/std::sin(camera.vertical_fov*.5f),sx=sy/aspect;   // BuildSceneView's lens
    out.right={pose[0],pose[1],pose[2],camera.near_plane};out.up={pose[4],pose[5],pose[6],camera.far_plane};
    out.forward={pose[8],pose[9],pose[10],sx};out.position={pose[12],pose[13],pose[14],sy};
    out.jitter={2*camera.jitter_x/float(camera.width),-2*camera.jitter_y/float(camera.height),1/float(camera.width),1/float(camera.height)};
    out.width=camera.width;out.height=camera.height;
    return true;
}
RtViewCounts RtViewCountsOf(const uint32_t w[16]) noexcept {return {w[0],w[1],w[2],w[3],w[4],w[5],w[6],w[7],w[8]};}
void RtView::Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,RtViewConstants constants,ID3D12Resource* counts,
    ID3D12Resource* census) {
    if(!device || !list || !scene || !counts || !heap.IsOpen() || !constants.width || !constants.height || (constants.census && !census))throw std::invalid_argument("rt view input");
    if(!pipeline_){
        Check(device->CreateRootSignature(0,rt_view_dxil,sizeof rt_view_dxil,IID_PPV_ARGS(&root_)),"rt view root");
        D3D12_COMPUTE_PIPELINE_STATE_DESC pd{};pd.pRootSignature=root_.Get();pd.CS={rt_view_dxil,sizeof rt_view_dxil};
        Check(device->CreateComputePipelineState(&pd,IID_PPV_ARGS(&pipeline_)),"rt view pipeline");}
    if(constants.census && !census_){D3D12_COMPUTE_PIPELINE_STATE_DESC pd{};pd.pRootSignature=root_.Get();pd.CS={rt_view_census_dxil,sizeof rt_view_census_dxil};
        Check(device->CreateComputePipelineState(&pd,IID_PPV_ARGS(&census_)),"rt view census pipeline");}
    constants.materials=table && rows?1:0;
    const auto put=[&](const RtViewConstants& c){const auto range=upload(256);std::memcpy(range.cpu,&c,sizeof c);return range.gpu;};
    auto clear=constants;clear.clear=1;
    const auto clear_block=put(clear),view_block=put(constants);
    ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);
    list->SetComputeRootSignature(root_.Get());list->SetPipelineState(pipeline_.Get());
    list->SetComputeRootShaderResourceView(1,scene);
    list->SetComputeRootShaderResourceView(2,constants.materials?table:scene);   // no table: never read (every candidate opaque)
    list->SetComputeRootShaderResourceView(3,constants.materials?rows:scene);
    list->SetComputeRootUnorderedAccessView(4,counts->GetGPUVirtualAddress());   // promoted to UNORDERED_ACCESS from COMMON (a buffer)
    list->SetComputeRootUnorderedAccessView(5,(constants.census?census:counts)->GetGPUVirtualAddress());   // I-0141 tranche 31: `main` never reads u1
    list->SetComputeRootConstantBufferView(0,clear_block);list->Dispatch(1,1,1);
    D3D12_RESOURCE_BARRIER cleared{};cleared.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;cleared.UAV.pResource=counts;list->ResourceBarrier(1,&cleared);
    list->SetComputeRootConstantBufferView(0,view_block);list->Dispatch((constants.width+7)/8,(constants.height+7)/8,1);
    list->ResourceBarrier(1,&cleared);
    if(!constants.census)return;
    // I-0141 tranche 31: the census, after the view (its picture over the third one the view wrote): its words cleared by one group,
    // then a thread a stride block.
    const uint32_t stride=std::max(constants.census_stride,1u),columns=(constants.width+stride-1)/stride,lines=(constants.height+stride-1)/stride;
    list->SetPipelineState(census_.Get());
    list->SetComputeRootConstantBufferView(0,clear_block);list->Dispatch(1,1,1);
    // Every UAV (the words cleared, and the third picture `main` wrote, which the census overwrites).
    D3D12_RESOURCE_BARRIER all{};all.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;list->ResourceBarrier(1,&all);
    list->SetComputeRootConstantBufferView(0,view_block);list->Dispatch((columns+7)/8,(lines+7)/8,1);
    list->ResourceBarrier(1,&all);
}
bool RtSunConstantsOf(const RtViewConstants& view,const std::array<float,4>& sun,RtSunConstants& out) noexcept {
    const float n=std::sqrt(sun[0]*sun[0]+sun[1]*sun[1]+sun[2]*sun[2]);
    if(!std::isfinite(n) || n<1e-6f)return false;
    out.right=view.right;out.up=view.up;out.forward=view.forward;out.position=view.position;out.jitter=view.jitter;
    out.width=view.width;out.height=view.height;out.sun={sun[0]/n,sun[1]/n,sun[2]/n,0};return true;
}
void RtSunShadow::Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,RtSunConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE mask_rtv,
    D3D12_CPU_DESCRIPTOR_HANDLE stencil,DXGI_FORMAT mask_format) {
    // Step review M1: no top level is the caller's (no rays to trace); L3: the pipelines made once, through the device's pipeline
    // cache, for one mask format (the AO stage's, constant): another is refused rather than the objects replaced under frames in flight.
    if(!device || !list || !scene || !heap.IsOpen() || !constants.width || !constants.height || !mask_rtv.ptr || !stencil.ptr)throw std::invalid_argument("rt sun shadow input");
    if(trace_ && format_!=mask_format)throw std::invalid_argument("rt sun shadow mask format");
    if(!trace_){
        Check(Pipelines().Root(device,rt_shadow_trace_dxil,sizeof rt_shadow_trace_dxil,root_.ReleaseAndGetAddressOf()),"rt sun shadow root");
        MakePipeline(device,rt_shadow_fill_dxil,sizeof rt_shadow_fill_dxil,false,mask_format,fill_,"rt sun shadow fill pipeline");
        MakePipeline(device,rt_shadow_trace_dxil,sizeof rt_shadow_trace_dxil,true,mask_format,trace_,"rt sun shadow trace pipeline");format_=mask_format;}
    constants.materials=table && rows?1:0;
    const auto block=upload(256);std::memcpy(block.cpu,&constants,sizeof constants);
    ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);
    list->SetGraphicsRootSignature(root_.Get());list->SetGraphicsRootConstantBufferView(0,block.gpu);
    list->SetGraphicsRootShaderResourceView(1,scene);   // no table: the table and rows never read
    list->SetGraphicsRootShaderResourceView(2,constants.materials?table:scene);list->SetGraphicsRootShaderResourceView(3,constants.materials?rows:scene);
    list->OMSetRenderTargets(1,&mask_rtv,FALSE,&stencil);list->OMSetStencilRef(0xFF);
    list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);list->IASetVertexBuffers(0,0,nullptr);list->IASetIndexBuffer(nullptr);
    list->SetPipelineState(fill_.Get());list->DrawInstanced(3,1,0,0);
    list->SetPipelineState(trace_.Get());list->DrawInstanced(3,1,0,0);
}
// The original's mask layer states (SunShadowStage, 1D60C0): depth off, the stencil's bit 0x08 read (written 0, ops keep) against
// the reference 0xFF: EQUAL for the traced term (and the blur), NOT_EQUAL for OutputColor's value; no blend.
D3D12_GRAPHICS_PIPELINE_STATE_DESC RtSunShadow::Describe(ID3D12RootSignature* root,const unsigned char* pixel,size_t size,bool written,DXGI_FORMAT format) noexcept {
    D3D12_GRAPHICS_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root;
    pso.VS={rt_shadow_vs_dxil,sizeof rt_shadow_vs_dxil};pso.PS={pixel,size};
    auto& target=pso.BlendState.RenderTarget[0];target.LogicOp=D3D12_LOGIC_OP_NOOP;target.RenderTargetWriteMask=D3D12_COLOR_WRITE_ENABLE_ALL;
    target.SrcBlend=target.SrcBlendAlpha=D3D12_BLEND_ONE;target.DestBlend=target.DestBlendAlpha=D3D12_BLEND_ZERO;target.BlendOp=target.BlendOpAlpha=D3D12_BLEND_OP_ADD;
    pso.SampleMask=UINT_MAX;pso.RasterizerState.FillMode=D3D12_FILL_MODE_SOLID;pso.RasterizerState.CullMode=D3D12_CULL_MODE_NONE;
    pso.RasterizerState.DepthClipEnable=TRUE;pso.PrimitiveTopologyType=D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;pso.SampleDesc.Count=1;
    pso.NumRenderTargets=1;pso.RTVFormats[0]=format;pso.DSVFormat=DXGI_FORMAT_D32_FLOAT_S8X24_UINT;
    auto& depth=pso.DepthStencilState;depth.DepthEnable=FALSE;depth.DepthWriteMask=D3D12_DEPTH_WRITE_MASK_ZERO;depth.StencilEnable=TRUE;
    depth.StencilReadMask=0x08;depth.StencilWriteMask=0;
    depth.FrontFace={D3D12_STENCIL_OP_KEEP,D3D12_STENCIL_OP_KEEP,D3D12_STENCIL_OP_KEEP,written?D3D12_COMPARISON_FUNC_EQUAL:D3D12_COMPARISON_FUNC_NOT_EQUAL};
    depth.BackFace=depth.FrontFace;
    return pso;
}
void RtSunShadow::MakePipeline(ID3D12Device* device,const unsigned char* pixel,size_t size,bool written,DXGI_FORMAT format,
    Microsoft::WRL::ComPtr<ID3D12PipelineState>& out,const char* what) {
    Check(Pipelines().Graphics(device,Describe(root_.Get(),pixel,size,written,format),out.ReleaseAndGetAddressOf()),what);
}
uint32_t RtSunShadow::Warm(ID3D12Device* device,DXGI_FORMAT mask_format,const std::atomic<bool>& cancel,std::atomic<uint32_t>& done) noexcept {
    uint32_t made{};
    try{Microsoft::WRL::ComPtr<ID3D12RootSignature> root;
        if(!device || FAILED(Pipelines().Root(device,rt_shadow_trace_dxil,sizeof rt_shadow_trace_dxil,root.ReleaseAndGetAddressOf())) || !root)return 0;
        const struct {const unsigned char* pixel;size_t size;bool written;} kinds[kWarmPipelines]{{rt_shadow_fill_dxil,sizeof rt_shadow_fill_dxil,false},
            {rt_shadow_trace_dxil,sizeof rt_shadow_trace_dxil,true},{rt_shadow_blur_dxil,sizeof rt_shadow_blur_dxil,true}};   // Encode's two, EncodeBlur's (the Player menu views')
        for(const auto& kind:kinds){if(cancel.load(std::memory_order_relaxed))break;
            Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
            if(SUCCEEDED(Pipelines().Graphics(device,Describe(root.Get(),kind.pixel,kind.size,kind.written,mask_format),pipeline.ReleaseAndGetAddressOf())) && pipeline)++made;
            done.fetch_add(1,std::memory_order_relaxed);}}
    catch(...){}
    return made;
}
void RtSunShadow::EncodeBlur(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,const RtSunConstants& constants,D3D12_CPU_DESCRIPTOR_HANDLE target_rtv,D3D12_CPU_DESCRIPTOR_HANDLE stencil) {
    if(!trace_)throw std::logic_error("rt sun shadow blur before its pipelines");
    if(!device || !list || !scene || !heap.IsOpen() || !constants.width || !constants.height || !target_rtv.ptr || !stencil.ptr ||
        !std::isfinite(constants.blur) || !(constants.blur>0.f))throw std::invalid_argument("rt sun shadow blur input");
    // The step review's M1: the blur's pipeline made on its first use (the Player menu views' only), so that its failure reaches
    // the menu's caller alone, never the main view's traced sun made in Encode.
    if(!blur_)MakePipeline(device,rt_shadow_blur_dxil,sizeof rt_shadow_blur_dxil,true,format_,blur_,"rt sun shadow blur pipeline");   // I-0140 tranche 35
    const auto block=upload(256);std::memcpy(block.cpu,&constants,sizeof constants);
    ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);
    list->SetGraphicsRootSignature(root_.Get());list->SetGraphicsRootConstantBufferView(0,block.gpu);
    for(UINT slot=1;slot<=3;++slot)list->SetGraphicsRootShaderResourceView(slot,scene);   // unread by the blur; every root slot set
    list->OMSetRenderTargets(1,&target_rtv,FALSE,&stencil);list->OMSetStencilRef(0xFF);
    list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);list->IASetVertexBuffers(0,0,nullptr);list->IASetIndexBuffer(nullptr);
    list->SetPipelineState(fill_.Get());list->DrawInstanced(3,1,0,0);
    list->SetPipelineState(blur_.Get());list->DrawInstanced(3,1,0,0);
}

// I-0144 tranche 1: rt-ao.txt's values, in RtAoSettings' order, each with its range (the integers whole); a token longer than 31
// characters, not a whole number, not finite or out of its range keeps that value's default, and the next tokens keep their places.
// The one table of the values' ranges, in RtAoSettings' order: the file's parser and the area's record both bounded by it (the
// third step review's M1, so that the two cannot drift).
namespace {
struct RtAoRange {float low,high;bool whole;};
constexpr RtAoRange kRtAoRanges[15]{{1e-3f,8.f,false},{1e-3f,1.f,false},{0.f,4.f,false},{1e-3f,8.f,false},{0.f,8.f,true},{1.f,64.f,true},
    {1.f,4.f,true},{0.f,16.f,false},{0.f,4.f,false},{-2.f,2.f,false},{0.f,100.f,false},{0.f,16.f,false},{0.f,16.f,false},{0.f,1e5f,false},
    {1e-3f,1e5f,false}};
constexpr uint32_t kRtAoFineSampleAt=7,kRtAoFineScaleAt=8,kRtAoFineOffsetAt=9,kRtAoFineBaseAt=10,kRtAoFineMinAt=11,kRtAoFineMaxAt=12,
    kRtAoFadeStartAt=13,kRtAoFadeRangeAt=14;
static_assert(kRtAoGivenFineSample==1u<<kRtAoFineSampleAt && kRtAoGivenFadeRange==1u<<kRtAoFadeRangeAt);
bool RtAoInRange(uint32_t at,double v) noexcept {
    const auto& r=kRtAoRanges[at];
    return std::isfinite(v) && v>=r.low && v<=r.high && (!r.whole || v==std::floor(v));
}
}
uint32_t RtAoSettingsOf(std::string_view text,RtAoSettings& out) noexcept {
    struct Field {float* real;uint32_t* integer;};
    const Field fields[]{{&out.radius,nullptr},{&out.radius_share,nullptr},{&out.strength,nullptr},{&out.power,nullptr},{nullptr,&out.rays},
        {nullptr,&out.frames},{nullptr,&out.step},{&out.fine_sample,nullptr},{&out.fine_scale,nullptr},{&out.fine_offset,nullptr},
        {&out.fine_base,nullptr},{&out.fine_min,nullptr},{&out.fine_max,nullptr},{&out.fade_start,nullptr},{&out.fade_range,nullptr}};
    static_assert(std::size(fields)==std::size(kRtAoRanges));
    const float min_before=out.fine_min,max_before=out.fine_max;const uint32_t given_before=out.given;
    text=text.substr(0,std::min(text.size(),kRtAoSettingsBytes));
    uint32_t taken=0;size_t at=0;
    const auto space=[](char c){return c==' ' || c=='\t' || c=='\r' || c=='\n';};
    for(const auto& field:fields){
        while(at<text.size() && space(text[at]))++at;
        if(at>=text.size())break;
        size_t end=at;while(end<text.size() && !space(text[end]))++end;
        const size_t length=end-at;char token[32]{};
        if(length<sizeof token){std::memcpy(token,text.data()+at,length);
            char* stop{};const double v=std::strtod(token,&stop);
            if(stop==token+length && length && RtAoInRange(uint32_t(&field-fields),v)){
                if(field.real)*field.real=float(v);else *field.integer=uint32_t(v);
                out.given|=1u<<uint32_t(&field-fields);++taken;}}
        at=end;}
    // The fourth step review's L1 and the final review's L6: a Min above the Max once the file's values are merged with the ones
    // before it (both given, or one given against the other's default) refused: the one(s) this file gave keep their values from
    // before the file and are not marked given.
    if(out.fine_min>out.fine_max){
        if((out.given&kRtAoGivenFineMin) && !(given_before&kRtAoGivenFineMin)){out.fine_min=min_before;out.given&=~kRtAoGivenFineMin;--taken;}
        if((out.given&kRtAoGivenFineMax) && !(given_before&kRtAoGivenFineMax)){out.fine_max=max_before;out.given&=~kRtAoGivenFineMax;--taken;}}
    return taken;
}
RtAoRecordUse RtAoFromRecord(const RtAoRecord& r,RtAoSettings& s) noexcept {
    // The third step review's M1: the record refused whole (the defaults kept) when g is not finite (g <= 0 is "off" since the
    // final review's M1, below), when a derived
    // value the record supplies (computed in double: a huge finite g cannot overflow to a finite float) is out of its field's range
    // in kRtAoRanges, or when the Min and Max the settings would hold are inverted. The fourth step review's L1: a value the file
    // gave is the file's, so the record's one for that field is neither used nor checked (the file's pair already not inverted:
    // RtAoSettingsOf); with one of the two given, the pair checked is the file's one and the record's other.
    // The final review's M1: g finite and <= 0 is the original's "no SSAO" (its term 1), not a malformed record: the fine term off
    // (Sample Offset 0: x 1) unless the file gave its own, the other fields as they are.
    const double g=r.strength;
    if(!std::isfinite(g))return RtAoRecordUse::Refused;
    if(!(g>0.0)){if(!(s.given&kRtAoGivenFineSample))s.fine_sample=0.f;return RtAoRecordUse::Off;}
    const struct {uint32_t at;double value;float* to;} derived[]{{kRtAoFineSampleAt,r.sample_offset,&s.fine_sample},
        {kRtAoFineScaleAt,g*double(r.scale),&s.fine_scale},{kRtAoFineOffsetAt,(double(r.offset)-1.0)*g+1.0,&s.fine_offset},
        {kRtAoFineBaseAt,r.base,&s.fine_base},{kRtAoFineMinAt,r.kernel_min,&s.fine_min},{kRtAoFineMaxAt,r.kernel_max,&s.fine_max},
        {kRtAoFadeStartAt,r.fade_start,&s.fade_start},{kRtAoFadeRangeAt,r.fade_range,&s.fade_range}};
    for(const auto& d:derived)if(!(s.given&(1u<<d.at)) && !RtAoInRange(d.at,d.value))return RtAoRecordUse::Refused;
    const auto pick=[&](uint32_t at,float now,double value){return (s.given&(1u<<at))?double(now):value;};
    if(pick(kRtAoFineMinAt,s.fine_min,r.kernel_min)>pick(kRtAoFineMaxAt,s.fine_max,r.kernel_max))return RtAoRecordUse::Refused;
    for(const auto& d:derived)if(!(s.given&(1u<<d.at)))*d.to=float(d.value);
    return RtAoRecordUse::Taken;
}
void RtAoApply(const RtAoSettings& s,RtAoConstants& c) noexcept {
    c.radius=s.radius;c.radius_share=s.radius_share;c.strength=s.strength;c.power=s.power;c.rays=s.rays;c.frames=s.frames;c.step=float(s.step);
    c.fine_sample=s.fine_sample;c.fine_scale=s.fine_scale;c.fine_offset=s.fine_offset;c.fine_base=s.fine_base;c.fine_min=s.fine_min;c.fine_max=s.fine_max;
    c.fade_start=s.fade_start;c.fade_range=s.fade_range;
}
// Both programmes write every pixel (a pixel without a surface its open value): no depth-stencil, no blend, every channel written
// (the history's w is the traced term: never masked or blended).
D3D12_GRAPHICS_PIPELINE_STATE_DESC RtOcclusion::Describe(ID3D12RootSignature* root,const unsigned char* pixel,size_t size,DXGI_FORMAT format) noexcept {
    D3D12_GRAPHICS_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root;
    pso.VS={rt_ao_vs_dxil,sizeof rt_ao_vs_dxil};pso.PS={pixel,size};
    auto& target=pso.BlendState.RenderTarget[0];target.LogicOp=D3D12_LOGIC_OP_NOOP;target.RenderTargetWriteMask=D3D12_COLOR_WRITE_ENABLE_ALL;
    target.SrcBlend=target.SrcBlendAlpha=D3D12_BLEND_ONE;target.DestBlend=target.DestBlendAlpha=D3D12_BLEND_ZERO;target.BlendOp=target.BlendOpAlpha=D3D12_BLEND_OP_ADD;
    pso.SampleMask=UINT_MAX;pso.RasterizerState.FillMode=D3D12_FILL_MODE_SOLID;pso.RasterizerState.CullMode=D3D12_CULL_MODE_NONE;
    pso.RasterizerState.DepthClipEnable=TRUE;pso.PrimitiveTopologyType=D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;pso.SampleDesc.Count=1;
    pso.NumRenderTargets=1;pso.RTVFormats[0]=format;pso.DSVFormat=DXGI_FORMAT_UNKNOWN;
    pso.DepthStencilState.DepthEnable=FALSE;pso.DepthStencilState.DepthWriteMask=D3D12_DEPTH_WRITE_MASK_ZERO;pso.DepthStencilState.StencilEnable=FALSE;
    return pso;
}
void RtOcclusion::MakePipeline(ID3D12Device* device,const unsigned char* pixel,size_t size,DXGI_FORMAT format,Microsoft::WRL::ComPtr<ID3D12PipelineState>& out,const char* what) {
    Check(Pipelines().Graphics(device,Describe(root_.Get(),pixel,size,format),out.ReleaseAndGetAddressOf()),what);
}
uint32_t RtOcclusion::Warm(ID3D12Device* device,const std::atomic<bool>& cancel,std::atomic<uint32_t>& done) noexcept {
    uint32_t made{};
    try{Microsoft::WRL::ComPtr<ID3D12RootSignature> root;
        if(!device || FAILED(Pipelines().Root(device,rt_ao_trace_dxil,sizeof rt_ao_trace_dxil,root.ReleaseAndGetAddressOf())) || !root)return 0;
        const struct {const unsigned char* pixel;size_t size;DXGI_FORMAT format;} kinds[kWarmPipelines]{{rt_ao_trace_dxil,sizeof rt_ao_trace_dxil,kHistoryFormat},{rt_ao_filter_dxil,sizeof rt_ao_filter_dxil,kTermFormat}};   // EncodeTrace's two
        for(const auto& kind:kinds){if(cancel.load(std::memory_order_relaxed))break;
            Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
            if(SUCCEEDED(Pipelines().Graphics(device,Describe(root.Get(),kind.pixel,kind.size,kind.format),pipeline.ReleaseAndGetAddressOf())) && pipeline)++made;
            done.fetch_add(1,std::memory_order_relaxed);}}
    catch(...){}
    return made;
}
void RtOcclusion::EncodeTrace(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,RtAoConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE history_rtv) {
    if(!device || !list || !scene || !heap.IsOpen() || !constants.width || !constants.height || !history_rtv.ptr || constants.depth==kRtAoNone || constants.gb0==kRtAoNone)
        throw std::invalid_argument("rt occlusion trace input");
    if(!trace_ || !filter_){
        Check(Pipelines().Root(device,rt_ao_trace_dxil,sizeof rt_ao_trace_dxil,root_.ReleaseAndGetAddressOf()),"rt occlusion root");
        MakePipeline(device,rt_ao_trace_dxil,sizeof rt_ao_trace_dxil,kHistoryFormat,trace_,"rt occlusion trace pipeline");
        MakePipeline(device,rt_ao_filter_dxil,sizeof rt_ao_filter_dxil,kTermFormat,filter_,"rt occlusion filter pipeline");}
    constants.materials=table && rows?1:0;
    const auto block=upload(sizeof constants);std::memcpy(block.cpu,&constants,sizeof constants);
    ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);
    list->SetGraphicsRootSignature(root_.Get());list->SetGraphicsRootConstantBufferView(0,block.gpu);
    list->SetGraphicsRootShaderResourceView(1,scene);   // no table: the table and rows never read
    list->SetGraphicsRootShaderResourceView(2,constants.materials?table:scene);list->SetGraphicsRootShaderResourceView(3,constants.materials?rows:scene);
    list->OMSetRenderTargets(1,&history_rtv,FALSE,nullptr);
    list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);list->IASetVertexBuffers(0,0,nullptr);list->IASetIndexBuffer(nullptr);
    list->SetPipelineState(trace_.Get());list->DrawInstanced(3,1,0,0);
}
void RtOcclusion::EncodeFilter(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,const RtAoConstants& constants,D3D12_CPU_DESCRIPTOR_HANDLE term_rtv) {
    if(!filter_)throw std::logic_error("rt occlusion filter before its pipelines");
    if(!device || !list || !scene || !heap.IsOpen() || !constants.width || !constants.height || !term_rtv.ptr || constants.history==kRtAoNone)
        throw std::invalid_argument("rt occlusion filter input");
    const auto block=upload(sizeof constants);std::memcpy(block.cpu,&constants,sizeof constants);
    ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);
    list->SetGraphicsRootSignature(root_.Get());list->SetGraphicsRootConstantBufferView(0,block.gpu);
    for(UINT slot=1;slot<=3;++slot)list->SetGraphicsRootShaderResourceView(slot,scene);   // unread by the filter; every root slot set
    list->OMSetRenderTargets(1,&term_rtv,FALSE,nullptr);
    list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);list->IASetVertexBuffers(0,0,nullptr);list->IASetIndexBuffer(nullptr);
    list->SetPipelineState(filter_.Get());list->DrawInstanced(3,1,0,0);
}

bool RtPointLightOf(const std::array<float,16>& row,const std::array<float,3>& world,bool legacy,RtLight& out) noexcept {
    if(!std::all_of(row.begin(),row.end(),[](float v){return std::isfinite(v);}) || !std::all_of(world.begin(),world.end(),[](float v){return std::isfinite(v);}))return false;
    out={};out.position={world[0],world[1],world[2],row[3]};out.diffuse={row[4],row[5],row[6],row[7]};out.specular={row[8],row[9],row[10]};
    out.kind=legacy?kRtLightLegacy:kRtLightPoint;out.trans={row[12],row[13],0,0};
    return true;
}
bool RtSpotLightOf(const std::array<float,32>& row,const float pose[16],const float view[16],RtLight& out) noexcept {
    if(!std::all_of(row.begin(),row.end(),[](float v){return std::isfinite(v);}))return false;
    out={};
    // The position: the view-space point times the pose (row vectors: world[c] = sum p[j] pose[4j + c] + pose[12 + c]).
    for(int c=0;c<3;++c)out.position[c]=row[0]*pose[c]+row[1]*pose[4+c]+row[2]*pose[8+c]+pose[12+c];
    out.position[3]=row[3];out.diffuse={row[4],row[5],row[6],row[7]};out.specular={row[8],row[9],row[10]};
    out.kind=kRtLightSpot;out.trans={row[12],row[13],0,row[15]};
    // A row r applied to the view-space point (p_view[j] = sum_k pw[k] view[4k + j] + view[12 + j]): r'[k] = sum_j r[j] view[4k + j],
    // r'[3] = sum_j r[j] view[12 + j] + r[3].
    for(int i=0;i<4;++i){const float* r=&row[16+4*i];float* w=&out.to_light[4*i];
        for(int k=0;k<3;++k)w[k]=r[0]*view[4*k]+r[1]*view[4*k+1]+r[2]*view[4*k+2];
        w[3]=r[0]*view[12]+r[1]*view[13]+r[2]*view[14]+r[3];}
    return std::all_of(out.position.begin(),out.position.end(),[](float v){return std::isfinite(v);}) &&
        std::all_of(out.to_light.begin(),out.to_light.end(),[](float v){return std::isfinite(v);});
}
bool RtPhysicalLight(RtLight& light,float scale,float e_min) noexcept {
    const uint32_t kind=light.kind&0xFFu;
    double range{};if(kind==kRtLightSpot)range=light.position[3];else if(light.position[3]>0.f)range=1/std::sqrt(double(light.position[3]));
    const bool square=kind==kRtLightPoint || (kind==kRtLightSpot && light.trans[3]>0.f);
    const double factor=square?1.0:range*range/16.0;
    if(!(factor>0) || !std::isfinite(factor))return false;
    // The second step review's L5: the reach from the brighter of the diffuse and the specular.
    const auto luma=[](const auto& c){return 0.2126*c[0]+0.7152*c[1]+0.0722*c[2];};
    const double luminance=std::max(luma(light.diffuse),luma(light.specular))*factor;
    const double reach=std::sqrt(std::max(luminance,0.0)/double(e_min));
    if(!(reach>0) || !std::isfinite(reach) || !(scale>0))return false;
    for(int c=0;c<3;++c){light.diffuse[c]=float(light.diffuse[c]*factor*scale);light.specular[c]=float(light.specular[c]*factor*scale);}
    // The second step review's M1: DS3's range kept (a half float in the kind's upper 16 bits) for the soft shadow's sphere and the
    // hits' stop, so the sheets change the falloff alone, not the light's size.
    uint32_t half{};{const float f=float(std::min(range,60000.0));uint32_t bits{};std::memcpy(&bits,&f,4);
        const int exponent=int((bits>>23)&0xFF)-127+15;half=exponent<=0?0u:exponent>=31?0x7BFFu:uint32_t((exponent<<10)|((bits>>13)&0x3FF));}
    light.position[3]=float(1/(reach*reach));light.kind=(light.kind&0xFFFFu)|kRtLightPhysical|(half<<16);
    return true;
}
bool RtShadowedOf(std::span<const float> shadow,RtLight& record) noexcept {
    const bool spot=(record.kind&0xFF)==kRtLightSpot;
    if(shadow.size()<(spot?1u:4u))return false;
    const float strength=spot?shadow[0]:shadow[3];
    if(!std::isfinite(strength))return false;
    record.kind|=kRtLightShadowed;record.trans[2]=strength;
    if(!spot){const float face_near=shadow[0]>0.f?-shadow[1]/shadow[0]:0.f;record.trans[3]=std::isfinite(face_near) && face_near>0.f?face_near:0.f;}
    return true;
}
// I-0132 R12d: the RT level's pipeline and the PT level's (another pixel shader, the same state): Encode's and Warm's description.
D3D12_GRAPHICS_PIPELINE_STATE_DESC RtLocalLights::Describe(bool pt,ID3D12RootSignature* root) noexcept {
    D3D12_GRAPHICS_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root;
    pso.VS={rt_lights_vs_dxil,sizeof rt_lights_vs_dxil};pso.PS={rt_lights_shade_dxil,sizeof rt_lights_shade_dxil};
    for(auto& target:pso.BlendState.RenderTarget){target.LogicOp=D3D12_LOGIC_OP_NOOP;target.RenderTargetWriteMask=7;
        target.SrcBlend=target.SrcBlendAlpha=D3D12_BLEND_ONE;target.DestBlend=target.DestBlendAlpha=D3D12_BLEND_ZERO;target.BlendOp=target.BlendOpAlpha=D3D12_BLEND_OP_ADD;}
    auto& target=pso.BlendState.RenderTarget[0];target.BlendEnable=TRUE;target.DestBlend=D3D12_BLEND_ONE;
    pso.SampleMask=UINT_MAX;pso.RasterizerState.FillMode=D3D12_FILL_MODE_SOLID;pso.RasterizerState.CullMode=D3D12_CULL_MODE_NONE;
    pso.RasterizerState.DepthClipEnable=TRUE;pso.PrimitiveTopologyType=D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;pso.SampleDesc.Count=1;
    pso.NumRenderTargets=2;pso.RTVFormats[0]=pso.RTVFormats[1]=DXGI_FORMAT_R11G11B10_FLOAT;
    pso.DepthStencilState.DepthEnable=FALSE;pso.DepthStencilState.DepthWriteMask=D3D12_DEPTH_WRITE_MASK_ZERO;
    if(pt)pso.PS={rt_lights_pt_dxil,sizeof rt_lights_pt_dxil};
    return pso;}
// I-0132 R12d: both made once through the store at start (RtReflections::Warm's rule).
uint32_t RtLocalLights::Warm(ID3D12Device* device,const std::atomic<bool>& cancel,std::atomic<uint32_t>& done) noexcept {
    uint32_t made{};
    try{Microsoft::WRL::ComPtr<ID3D12RootSignature> root;
        if(FAILED(Pipelines().Root(device,rt_lights_shade_dxil,sizeof rt_lights_shade_dxil,root.ReleaseAndGetAddressOf())) || !root)return 0;
        for(const bool pt:{false,true}){if(cancel.load(std::memory_order_relaxed))break;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
            if(SUCCEEDED(Pipelines().Graphics(device,Describe(pt,root.Get()),pipeline.ReleaseAndGetAddressOf())) && pipeline)++made;
            done.fetch_add(1,std::memory_order_relaxed);}}
    catch(...){}
    return made;}
void RtLocalLights::Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS lights,D3D12_GPU_VIRTUAL_ADDRESS tiles,D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,
    D3D12_GPU_VIRTUAL_ADDRESS rows,RtLightsConstants constants,const D3D12_CPU_DESCRIPTOR_HANDLE rtvs[2],bool pt,uint32_t variant) {
    if(!device || !list || !lights || !tiles || !heap.IsOpen() || !constants.width || !constants.height || !constants.columns || !constants.tile || !rtvs[0].ptr || !rtvs[1].ptr)
        throw std::invalid_argument("rt local lights input");
    if(!pipeline_){
        Check(Pipelines().Root(device,rt_lights_shade_dxil,sizeof rt_lights_shade_dxil,root_.ReleaseAndGetAddressOf()),"rt local lights root");
        // The light programmes' state (NativeLightingResources' point pipelines): depth off, no stencil, the pair R11G11B10, RGB
        // written, the first target's ONE/ONE add applied to both (IndependentBlendEnable false).
        const auto pso=Describe(false,root_.Get());
        Check(Pipelines().Graphics(device,pso,pipeline_.ReleaseAndGetAddressOf()),"rt local lights pipeline");
        }
    // R4c (final review L4): the PT level's pipeline made on its first frame, in the same state; a refusal leaves the RT level drawn.
    if(pt && scene && !pt_ && !pt_refused_){const auto pso=Describe(true,root_.Get());
        if(FAILED(Pipelines().Graphics(device,pso,pt_.ReleaseAndGetAddressOf())))pt_refused_=true;}
    // I-0148 H1 (test tools): `pt`'s reference, lever or positive control in its place, made on first use; refused, `pt` itself. Not warmed (the sixth
    // step review's L4): the first frame that draws `pt` may stall while it is made.
    ID3D12PipelineState* drawn_variant=nullptr;
    if(pt && scene && pt_ && variant>=1 && variant<=3){const uint32_t v=variant-1;
        if(!variants_[v] && !variant_refused_[v].load(std::memory_order_relaxed)){auto pso=Describe(true,root_.Get());
            pso.PS=v==0?D3D12_SHADER_BYTECODE{rt_lights_pt_exact_dxil,sizeof rt_lights_pt_exact_dxil}:v==1?D3D12_SHADER_BYTECODE{rt_lights_pt_split_dxil,sizeof rt_lights_pt_split_dxil}:
                D3D12_SHADER_BYTECODE{rt_lights_pt_coin_dxil,sizeof rt_lights_pt_coin_dxil};
            HRESULT hr=E_FAIL;try{hr=Pipelines().Graphics(device,pso,variants_[v].ReleaseAndGetAddressOf());}catch(...){hr=E_UNEXPECTED;}   // the tenth step review's L4
            if(FAILED(hr) || !variants_[v]){variants_[v].Reset();variant_refused_[v].store(true,std::memory_order_relaxed);}}
        drawn_variant=variants_[v].Get();}
    variant_drawn_=drawn_variant!=nullptr;
    // R4b: no top level, the rays never traced (the lights' buffer bound in its place); no table, the table and rows never read.
    constants.traced=(scene?1u:2u)|(constants.traced&(kRtLightsCast|kRtLightsAddedSplit|kRtLightsCastMostMask|kRtLightsCastSphere));   // I-0131 R10a: 2, no top level: the shadowed lights shaded unshadowed (no atlas, no batch); I-0144: the cast bits kept (I-0149 T3: its count)
    constants.materials=scene && table && rows?1:0;
    const auto block=upload(256);std::memcpy(block.cpu,&constants,sizeof constants);
    ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);
    list->SetGraphicsRootSignature(root_.Get());list->SetGraphicsRootConstantBufferView(0,block.gpu);
    list->SetGraphicsRootShaderResourceView(1,lights);list->SetGraphicsRootShaderResourceView(2,tiles);
    list->SetGraphicsRootShaderResourceView(3,scene?scene:lights);
    list->SetGraphicsRootShaderResourceView(4,constants.materials?table:lights);list->SetGraphicsRootShaderResourceView(5,constants.materials?rows:lights);
    list->OMSetRenderTargets(2,rtvs,FALSE,nullptr);
    list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);list->IASetVertexBuffers(0,0,nullptr);list->IASetIndexBuffer(nullptr);
    list->SetPipelineState(drawn_variant?drawn_variant:pt && scene && pt_?pt_.Get():pipeline_.Get());list->DrawInstanced(3,1,0,0);
}
bool RtLocalLights::EncodeFills(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,RtLightsConstants constants,
    const D3D12_CPU_DESCRIPTOR_HANDLE rtvs[2]) {
    if(!device || !list || !sets || !heap.IsOpen() || !constants.width || !constants.height || !rtvs[0].ptr || !rtvs[1].ptr)throw std::invalid_argument("rt fills input");
    if(fills_refused_)return false;
    if(!fills_){if(!root_)Check(Pipelines().Root(device,rt_lights_shade_dxil,sizeof rt_lights_shade_dxil,root_.ReleaseAndGetAddressOf()),"rt local lights root");
        auto pso=Describe(false,root_.Get());pso.PS={rt_lights_fills_dxil,sizeof rt_lights_fills_dxil};
        if(FAILED(Pipelines().Graphics(device,pso,fills_.ReleaseAndGetAddressOf())) || !fills_){fills_.Reset();fills_refused_=true;return false;}}
    constants.traced=scene?1u:2u;constants.materials=scene && table && rows?1:0;   // no top level: the fills unshadowed
    const auto block=upload(256);std::memcpy(block.cpu,&constants,sizeof constants);
    ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);
    list->SetGraphicsRootSignature(root_.Get());list->SetGraphicsRootConstantBufferView(0,block.gpu);
    list->SetGraphicsRootShaderResourceView(1,sets);list->SetGraphicsRootShaderResourceView(2,sets);   // t0 unread, t1 the sets
    list->SetGraphicsRootShaderResourceView(3,scene?scene:sets);
    list->SetGraphicsRootShaderResourceView(4,constants.materials?table:sets);list->SetGraphicsRootShaderResourceView(5,constants.materials?rows:sets);
    list->OMSetRenderTargets(2,rtvs,FALSE,nullptr);
    list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);list->IASetVertexBuffers(0,0,nullptr);list->IASetIndexBuffer(nullptr);
    list->SetPipelineState(fills_.Get());list->DrawInstanced(3,1,0,0);
    return true;
}
void RtReflections::Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv,D3D12_CPU_DESCRIPTOR_HANDLE dsv,
    D3D12_CPU_DESCRIPTOR_HANDLE distance) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !regions || !sets || !fogs || !rtv.ptr || !dsv.ptr)throw std::invalid_argument("rt reflections input");
    // I-0149 tranche 10 (D-0251): the replaced chain's path build (PathFrom, kind 9) and its SER dispatch removed; a PT frame's reflections are the
    // integrator's (EncodePath), these programmes' paths stop at their first hit: a path frame's constants refused (no silent first-hit picture).
    if(RtPathsOf(constants))throw std::invalid_argument("rt reflections paths");
    const D3D12_CPU_DESCRIPTOR_HANDLE rtvs[2]{rtv,distance};
    auto* const pipeline=Make(device,distance.ptr?1:0);Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(distance.ptr?2:1,rtvs,FALSE,&dsv);
    list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
}
void RtReflections::EncodeWater(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv) {
    if(!device || !list || !heap.IsOpen() || !constants.water_width || !constants.water_height || !regions || !sets || !fogs || !rtv.ptr)throw std::invalid_argument("rt water input");
    auto* const pipeline=Make(device,2);Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    const D3D12_VIEWPORT viewport{0,0,float(constants.water_width),float(constants.water_height),0,1};const D3D12_RECT scissor{0,0,LONG(constants.water_width),LONG(constants.water_height)};
    list->RSSetViewports(1,&viewport);list->RSSetScissorRects(1,&scissor);
    list->OMSetRenderTargets(1,&rtv,FALSE,nullptr);
    list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
}
void RtReflections::EncodeGi(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !regions || !sets || !fogs || !rtv.ptr || constants.gb2==UINT32_MAX)
        throw std::invalid_argument("rt gi input");
    if(RtPathsOf(constants))throw std::invalid_argument("rt gi paths");   // I-0149 tranche 10: the integrator's alone
    auto* const pipeline=Make(device,3);Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(1,&rtv,FALSE,nullptr);
    list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
}
void RtReflections::EncodeNrdSignal(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,const D3D12_CPU_DESCRIPTOR_HANDLE rtvs[kRtDenoiseInputs]) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !regions || !sets || !fogs || !rtvs || constants.velocity==UINT32_MAX)
        throw std::invalid_argument("rt nrd signal input");
    for(uint32_t i=0;i<kRtDenoiseInputs;++i)if(!rtvs[i].ptr)throw std::invalid_argument("rt nrd signal targets");
    if(RtPathsOf(constants))throw std::invalid_argument("rt nrd signal paths");   // I-0128 R8d: NRD's frames are the RT level's (its programme has no PathFrom)
    // I-0148 « Next » 2: the variant under its test tool; refused (the final review's M1), kind 4 drawn in its place and latched
    // with the store's HRESULT (no shader reads kRtReflectNrdFlatNear: kind 4 with the bit is the default's frame), never the GI's
    // failure. The root made first, outside the variant's latch (the ninth step review's L2: its failure stays the GI's).
    MakeRoot(device);ID3D12PipelineState* pipeline=nullptr;
    if((constants.mode&kRtReflectNrdFlatNear) && !signal_near_refused_.load(std::memory_order_relaxed)){
        if(!signal_near_){HRESULT hr=E_FAIL;try{hr=Pipelines().Graphics(device,Describe(15,root_.Get()),signal_near_.ReleaseAndGetAddressOf());}catch(...){hr=E_UNEXPECTED;}
            if(FAILED(hr) || !signal_near_){signal_near_.Reset();signal_near_hr_.store(int32_t(FAILED(hr)?hr:E_POINTER),std::memory_order_relaxed);
                signal_near_refused_.store(true,std::memory_order_release);}}
        pipeline=signal_near_.Get();}
    if(!pipeline)pipeline=Make(device,4);
    signal_near_drawn_=pipeline==signal_near_.Get() && pipeline;
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(kRtDenoiseInputs,rtvs,FALSE,nullptr);
    list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
}
void RtReflections::EncodeSpecCompose(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv,D3D12_CPU_DESCRIPTOR_HANDLE dsv) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !regions || !sets || !fogs || !rtv.ptr || !dsv.ptr || constants.denoised==UINT32_MAX)
        throw std::invalid_argument("rt spec compose input");
    auto* const pipeline=Make(device,11);Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(1,&rtv,FALSE,&dsv);
    list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
}
void RtReflections::EncodeGiCompose(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !regions || !sets || !fogs || !rtv.ptr || constants.gb2==UINT32_MAX || constants.denoised==UINT32_MAX)
        throw std::invalid_argument("rt gi compose input");
    auto* const pipeline=Make(device,5);Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(1,&rtv,FALSE,nullptr);
    list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
}
void RtReflections::EncodeFogApply(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv) {
    CheckFogApply(device,list,heap,regions,sets,fogs,constants,rtv);
    auto* const pipeline=Make(device,13);Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(1,&rtv,FALSE,nullptr);
    list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
}
// I-0144 tranche 5b (L4): EncodeFogApply's argument checks, run by the renderer before it zeroes the composite's fog rows.
void RtReflections::CheckFogApply(ID3D12Device* device,ID3D12GraphicsCommandList* list,const BindlessHeap& heap,D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,
    D3D12_GPU_VIRTUAL_ADDRESS fogs,const RtReflectConstants& constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !regions || !sets || !fogs || !rtv.ptr || constants.depth==UINT32_MAX || constants.gb3==UINT32_MAX)
        throw std::invalid_argument("rt fog apply input");
}
// I-0144 5c.3 (PLAN-5C): EncodeFogApply's draw with the veil's programme (fog_veil, kind 14: the same root, constants and blend), the veil's record in `constants` (veil, veil_col0, veil_fog: the
// caller's), the pipeline made by PrepareFogVeil (or here on a first use). The arguments are CheckFogApply's, and the reference depth's slot and a mode of 1 (the sky) or 2 (the water). Throws on a device failure or a bad argument,
// before recording anything.
void RtReflections::EncodeFogVeil(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv) {
    CheckFogApply(device,list,heap,regions,sets,fogs,constants,rtv);
    if(constants.veil[0]==BindlessIndices::none || (constants.veil[1]!=1 && constants.veil[1]!=2) || (constants.veil[1]==1 && (constants.veil[2]==BindlessIndices::none || constants.veil[3]==BindlessIndices::none)))throw std::invalid_argument("rt fog veil input");
    auto* const pipeline=Make(device,14);Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(1,&rtv,FALSE,nullptr);
    list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
}
void RtReflections::PrepareFogVeil(ID3D12Device* device) {
    if(!device)throw std::invalid_argument("rt fog veil prepare");
    (void)Make(device,14);
}
// I-0144 tranche 5 (group A's step review, L5): the fog's pipelines made ahead of a frame's commitment to it (EncodeFog and EncodeFogApply then find them).
void RtReflections::PrepareFog(ID3D12Device* device,bool roof) {
    if(!device)throw std::invalid_argument("rt fog prepare");
    MakeRoot(device);
    const auto make=[&](Microsoft::WRL::ComPtr<ID3D12PipelineState>& pipeline,const void* code,size_t size,const char* what){
        if(pipeline)return;D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root_.Get();pso.CS={code,size};
        Check(Pipelines().Compute(device,pso,pipeline.ReleaseAndGetAddressOf()),what);};
    make(fog_light_,rt_reflect_fog_light_dxil,sizeof rt_reflect_fog_light_dxil,"rt fog light pipeline");
    make(fog_sky_,rt_reflect_fog_sky_dxil,sizeof rt_reflect_fog_sky_dxil,"rt fog sky pipeline");
    make(fog_solve_,rt_reflect_fog_solve_dxil,sizeof rt_reflect_fog_solve_dxil,"rt fog solve pipeline");
    if(roof){make(fog_roof_,rt_reflect_fog_roof_dxil,sizeof rt_reflect_fog_roof_dxil,"rt fog roof pipeline");make(fog_solve_roof_,rt_reflect_fog_solve_roof_dxil,sizeof rt_reflect_fog_solve_roof_dxil,"rt fog solve roof pipeline");}
    (void)Make(device,13);
}
void RtReflections::PrepareFogPlace(ID3D12Device* device) {
    if(!device)throw std::invalid_argument("rt fog place prepare");
    MakeRoot(device);if(fog_place_)return;
    D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root_.Get();pso.CS={rt_reflect_fog_place_dxil,sizeof rt_reflect_fog_place_dxil};
    Check(Pipelines().Compute(device,pso,fog_place_.ReleaseAndGetAddressOf()),"rt fog place pipeline");
}
void RtReflections::PrepareFogProbes(ID3D12Device* device) {
    if(!device)throw std::invalid_argument("rt fog probes prepare");
    MakeRoot(device);if(fog_probe_)return;
    D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root_.Get();pso.CS={rt_reflect_fog_probe_dxil,sizeof rt_reflect_fog_probe_dxil};
    Check(Pipelines().Compute(device,pso,fog_probe_.ReleaseAndGetAddressOf()),"rt fog probes pipeline");
}
// I-0144 tranche 5 (DESIGN §4 to §6, steps 5a.4 to 5a.6): the light volume, see rt_scene.h. The textures' transitions are recorded here: at rest in
// kRtFogRead (pixel and compute shaders read them), UNORDERED_ACCESS while fog_light writes the light and the count and fog_solve the means.
void RtReflections::EncodeFog(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,
    const RtFogTargets& targets,uint32_t current_light,uint32_t current_count,uint32_t current_ratio) {
    if(!device || !list || !heap.IsOpen() || !scene || !table || !rows || !regions || !sets || !fogs || !targets.light || !targets.count || !targets.mean || !targets.mean_h || !targets.sky ||
       !constants.fog_dims[0] || !constants.fog_dims[1] || !constants.fog_dims[2] || constants.fog_mean[1]==UINT32_MAX || current_light==UINT32_MAX || current_count==UINT32_MAX || (targets.ratio && current_ratio==UINT32_MAX) ||
       (((constants.fog_dims[3]&kRtFogLocal) && !(constants.fog_dims[3]&kRtFogLocalUnshadowed))!=(targets.ratio!=nullptr)) ||
       (((constants.fog_dims[3]&(kRtFogNoise|kRtFogGround))!=0)!=(targets.density && targets.tau)) || (targets.density!=nullptr)!=(targets.tau!=nullptr) ||
       ((constants.fog_dims[3]&kRtFogNoise) && constants.fog_noise[0]==UINT32_MAX) || ((constants.fog_dims[3]&kRtFogGround) && (constants.gb0==UINT32_MAX || constants.depth==UINT32_MAX)) || ((constants.fog_dims[3]&(kRtFogNoise|kRtFogGround)) && (constants.fog_matter[0]==UINT32_MAX || constants.fog_matter[1]==UINT32_MAX || constants.fog_matter[2]==UINT32_MAX || constants.fog_matter[3]==UINT32_MAX)) ||
       ((constants.fog_dims[3]&(kRtFogDustMask|kRtFogMist|kRtFogMistStrong)) && (!targets.dust || constants.fog_noise[0]==UINT32_MAX || constants.fog_noise[1]==UINT32_MAX || constants.fog_noise[2]==UINT32_MAX)) ||
       ((constants.fog_dims[3]&kRtFogMotes) && (!targets.mote || constants.fog_ratio[3]==UINT32_MAX || constants.fog_noise[3]==UINT32_MAX)) ||
       ((constants.veil[0]!=0)!=(targets.roof!=nullptr)) || (constants.veil[0]!=0 && (constants.veil[0]==UINT32_MAX || !(constants.fog_dims[3]&(kRtFogMist|kRtFogMistStrong)))) || (constants.veil[1]!=0 && (constants.veil[0]==0 || constants.veil[1]!=1)) ||
       // I-0149 T7: the paths' volumes exactly with kRtFogPathMedium and their UAV slots (x, y), the matter's (z) exactly with its volume and only with the medium's bits (fog_solve_medium writes it under FogMediumOn), w 0
       ((constants.fog_dims[3]&kRtFogPathMedium)!=0)!=(targets.path_light!=nullptr) || (targets.path_light!=nullptr)!=(targets.path_local!=nullptr) || (targets.path_matter && !targets.path_light) ||
       (targets.path_light && (constants.fog_path[0]==0 || constants.fog_path[0]==UINT32_MAX || constants.fog_path[1]==0 || constants.fog_path[1]==UINT32_MAX)) || (!targets.path_light && (constants.fog_path[0]!=0 || constants.fog_path[1]!=0)) ||
       ((constants.fog_path[2]!=0)!=(targets.path_matter!=nullptr)) || constants.fog_path[2]==UINT32_MAX || (constants.fog_path[2]!=0 && !(constants.fog_dims[3]&(kRtFogDustMask|kRtFogMist|kRtFogMistStrong))) || constants.fog_path[3]!=0)throw std::invalid_argument("rt fog input");   // 12.1 suite 8: fog_roof's volume exactly with its slot, and only under the mist's bits   // I-0144 12.1, D-0339 F5: the dust's bits need its volume and the slots of the noise and of the volume's two views (targets.dust alone, without the bits, is a cutscene's frame: allowed)   // 5b.2: the ratio exactly when the mode traces it (D-0336: a play frame's by default; null: none)
    PrepareFog(device);
    const auto transition=[&](std::initializer_list<std::pair<ID3D12Resource*,bool>> resources){   // second: toward the UAV state (else back to kRtFogRead)
        D3D12_RESOURCE_BARRIER barriers[8]{};UINT count=0;   // I-0144 tranche 5b.2: six (the ratio joins the light and the count); 12.1, D-0339 F5: seven with the dust, eight with the motes (F6)
        for(const auto& [resource,to_write]:resources){if(!resource)continue;auto& b=barriers[count++];b.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;b.Transition.pResource=resource;
            b.Transition.Subresource=D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;b.Transition.StateBefore=to_write?kRtFogRead:D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
            b.Transition.StateAfter=to_write?D3D12_RESOURCE_STATE_UNORDERED_ACCESS:kRtFogRead;}
        if(count)list->ResourceBarrier(count,barriers);};   // I-0149 T7: the paths' volumes' calls name none without their flag
    const uint32_t width=constants.fog_dims[0],height=constants.fog_dims[1],depth=constants.fog_dims[2];
    // I-0144 12.1 suite 9 (the second pre-pass step review's L1): fog_roof and fog_solve_roof made by PrepareFog with the roof volume, before the frame commits (the logic_errors below if not)
    // I-0149 T7 (rt-path-medium.flag): fog_solve's build that also writes the paths' volumes, with or without fog_roof's values, made before anything is recorded (as fog_roof's)
    auto& solve_medium=targets.roof?fog_solve_roof_medium_:fog_solve_medium_;
    if(targets.path_light && !solve_medium){D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root_.Get();
        if(targets.roof)pso.CS={rt_reflect_fog_solve_roof_medium_dxil,sizeof rt_reflect_fog_solve_roof_medium_dxil};else pso.CS={rt_reflect_fog_solve_medium_dxil,sizeof rt_reflect_fog_solve_medium_dxil};
        Check(Pipelines().Compute(device,pso,solve_medium.ReleaseAndGetAddressOf()),"rt fog solve medium pipeline");}
    // I-0144 tranche 5m (DESIGN-MATTER §1): the density factor m of every cell before fog_light, with the noise or the ground layer (the texture's rest state kRtFogRead, written as a UAV, read by fog_solve and view 8).
    if(constants.fog_dims[3]&(kRtFogNoise|kRtFogGround)){
        const auto make=[&](Microsoft::WRL::ComPtr<ID3D12PipelineState>& pipeline,const void* code,size_t size,const char* what){
            if(pipeline)return;D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root_.Get();pso.CS={code,size};Check(Pipelines().Compute(device,pso,pipeline.ReleaseAndGetAddressOf()),what);};
        make(fog_density_,rt_reflect_fog_density_dxil,sizeof rt_reflect_fog_density_dxil,"rt fog density pipeline");
        transition({{targets.density,true}});
        Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants,true);
        list->SetPipelineState(fog_density_.Get());list->Dispatch((width+3)/4,(height+3)/4,(depth+3)/4);
        transition({{targets.density,false}});}
    transition({{targets.light,true},{targets.count,true},{targets.ratio,true}});
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants,true);
    list->SetPipelineState(fog_light_.Get());list->Dispatch((width+3)/4,(height+3)/4,(depth+3)/4);
    transition({{targets.light,false},{targets.count,false},{targets.ratio,false},{targets.mean,true},{targets.mean_h,true},{targets.tau,true},{targets.dust,true},{targets.mote,true}});   // D-0339 F5: the dust's volume written by fog_solve with the means
    transition({{targets.path_light,true},{targets.path_local,true},{targets.path_matter,true}});   // I-0149 T7: the paths' volumes (none without rt-path-medium.flag: no barrier)
    constants.fog[1]=current_light;constants.fog[3]=current_count;if(targets.ratio)constants.fog_ratio[1]=current_ratio;   // this frame's light, count and shadow ratio (5b.2),
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants,true);
    list->SetPipelineState(fog_sky_.Get());list->Dispatch(1,1,1);
    if(constants.fog_dims[3]&(kRtFogDustMask|kRtFogMotes|kRtFogMist|kRtFogMistStrong)){D3D12_RESOURCE_BARRIER open{};open.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;open.UAV.pResource=targets.sky;list->ResourceBarrier(1,&open);}   // I-0144 12.1, D-0339 F5: fog_solve reads the openness fog_sky wrote (byte kRtFogOpenByte) with the dust; F6: fog_apply's FogMotes reads it too
    // I-0144 12.1 suite 8 (suite 9: play's default with the mist, no-rt-fog-roof-cells.flag the per-ray test): fog_roof, one thread a cell, the mist's and the banks' roof test and ground ray (FogRoofOf) after fog_sky's openness (its UAV barrier above, the mist's bits being set), read by fog_solve through the same UAV
    if(targets.roof){
        if(!fog_roof_)throw std::logic_error("rt fog roof pipeline not made");   // made by PrepareFog before the frame commits (12.1 suite 9; the roof step review's L1)
        list->SetPipelineState(fog_roof_.Get());list->Dispatch((width+3)/4,(height+3)/4,(depth+3)/4);
        D3D12_RESOURCE_BARRIER written{};written.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;written.UAV.pResource=targets.roof;list->ResourceBarrier(1,&written);}
    if(targets.roof && !fog_solve_roof_)throw std::logic_error("rt fog solve roof pipeline not made");
    if(targets.path_light && !solve_medium)throw std::logic_error("rt fog solve medium pipeline not made");
    list->SetPipelineState(targets.path_light?solve_medium.Get():targets.roof?fog_solve_roof_.Get():fog_solve_.Get());list->Dispatch((width+7)/8,(height+7)/8,1);   // the final review M1: the roof read's build only where fog_roof ran; I-0149 T7: the paths' build only with their volumes
    transition({{targets.mean,false},{targets.mean_h,false},{targets.tau,false},{targets.dust,false},{targets.mote,false}});
    transition({{targets.path_light,false},{targets.path_local,false},{targets.path_matter,false}});   // I-0149 T7: at rest in kRtFogRead, the paths' legs read them (their SRVs)
    // I-0144 12.1 step 3 (M2, kRtFogPlace): the place's reference light from this frame's means, now in their read state, into the sky buffer after its 16 bytes (fog_place: the distance means at byte 16, the height means at 32, the flag word at 48).
    if(constants.fog_dims[3]&kRtFogPlace){
        if(!fog_place_)throw std::logic_error("rt fog place pipeline not prepared");   // PrepareFogPlace, in RtFogFrame (the step review's L1)
        list->SetPipelineState(fog_place_.Get());list->Dispatch(1,1,1);}
    D3D12_RESOURCE_BARRIER sky{};sky.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;sky.UAV.pResource=targets.sky;list->ResourceBarrier(1,&sky);   // fog_apply reads it through its UAV
    if(targets.sky_readback){   // step 5a.7: the sky buffer's kRtFogSkyBytes (the sky's 16, the place's after them) into the readback (UAV, then back to UAV: fog_apply reads it through its UAV view)
        D3D12_RESOURCE_BARRIER copy{};copy.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;copy.Transition.pResource=targets.sky;copy.Transition.Subresource=D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
        copy.Transition.StateBefore=D3D12_RESOURCE_STATE_UNORDERED_ACCESS;copy.Transition.StateAfter=D3D12_RESOURCE_STATE_COPY_SOURCE;list->ResourceBarrier(1,&copy);
        list->CopyBufferRegion(targets.sky_readback,0,targets.sky,0,kRtFogSkyBytes);   // 12.1 step 3: the place's bytes too
        std::swap(copy.Transition.StateBefore,copy.Transition.StateAfter);list->ResourceBarrier(1,&copy);}
}
// The pipelines on one root, each made when first used (a refusal of one leaves the others; the step review's L4): 0 the
// specular ambient (R11G11B10 with the region draws' stencil test, bit 0x08 EQUAL to the reference, no depth test), 1 the same with
// RR's hit distance as its second target, 2 the water's (RGBA16F, no depth or stencil), 3 the GI's (I-0126 R7a: RGBA16F, its RGB
// added ONE + ONE, no depth or stencil); I-0126 R7c: 4 NRD's inputs (kRtDenoiseInputFormats, written; I-0132 R11: five, the
// specular's with them), 5 the GI's compose (as 3); I-0132 R11: 11 the specular's compose (as 0: its stencil test, R11G11B10).
// I-0144 tranche 5: 13 the traced fog's application (RGBA16F, blended ONE and SRC_ALPHA; warmed into the store at start with the fog, with the fog's six compute pipelines (fog_place since D-0335, fog_roof and fog_solve_roof since 12.1 suite 9); without the fog none is made).
// (I-0149 tranche 10, D-0251: kinds 6 to 10 and 12, the replaced chain's ReSTIR GI, its PathFrom builds and its SER apply, removed; their numbers stay free.)
// (I-0129 R9d's kind 11, the fill lights' visibility, removed with D-0262; kind 11 is I-0132 R11's specular compose.)
// I-0132 R12d: a kind's description (Make's and Warm's: one description, so the warm-up's pipeline is the one Make finds in the store).
D3D12_GRAPHICS_PIPELINE_STATE_DESC RtReflections::Describe(int kind,ID3D12RootSignature* root) noexcept {
    // Written, not blended (the regions' blend is the pass's own).
    D3D12_GRAPHICS_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root;
    pso.VS={rt_reflect_vs_dxil,sizeof rt_reflect_vs_dxil};pso.PS={rt_reflect_trace_dxil,sizeof rt_reflect_trace_dxil};
    for(auto& target:pso.BlendState.RenderTarget){target.LogicOp=D3D12_LOGIC_OP_NOOP;target.RenderTargetWriteMask=7;
        target.SrcBlend=target.SrcBlendAlpha=D3D12_BLEND_ONE;target.DestBlend=target.DestBlendAlpha=D3D12_BLEND_ZERO;target.BlendOp=target.BlendOpAlpha=D3D12_BLEND_OP_ADD;}
    pso.SampleMask=UINT_MAX;pso.RasterizerState.FillMode=D3D12_FILL_MODE_SOLID;pso.RasterizerState.CullMode=D3D12_CULL_MODE_NONE;
    pso.RasterizerState.DepthClipEnable=TRUE;pso.PrimitiveTopologyType=D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;pso.SampleDesc.Count=1;
    pso.NumRenderTargets=1;pso.RTVFormats[0]=DXGI_FORMAT_R11G11B10_FLOAT;pso.DSVFormat=DXGI_FORMAT_D32_FLOAT_S8X24_UINT;
    auto& depth=pso.DepthStencilState;depth.DepthEnable=FALSE;depth.DepthWriteMask=D3D12_DEPTH_WRITE_MASK_ZERO;depth.DepthFunc=D3D12_COMPARISON_FUNC_ALWAYS;
    depth.StencilEnable=TRUE;depth.StencilReadMask=8;depth.StencilWriteMask=0;
    depth.FrontFace={D3D12_STENCIL_OP_KEEP,D3D12_STENCIL_OP_KEEP,D3D12_STENCIL_OP_KEEP,D3D12_COMPARISON_FUNC_EQUAL};depth.BackFace=depth.FrontFace;
    // RT0's write mask (RGB) holds for the hit distance's R too (no independent blend).
    if(kind==1){pso.PS={rt_reflect_trace_hit_dxil,sizeof rt_reflect_trace_hit_dxil};
        pso.NumRenderTargets=2;pso.RTVFormats[1]=kRrHitDistanceFormat;}
    else if(kind==2){pso.PS=rt_path_medium_water.load(std::memory_order_relaxed)?D3D12_SHADER_BYTECODE{rt_reflect_water_medium_dxil,sizeof rt_reflect_water_medium_dxil}:D3D12_SHADER_BYTECODE{rt_reflect_water_dxil,sizeof rt_reflect_water_dxil};   // I-0149 T7d: the variant under rt-path-medium-water.flag
        pso.RTVFormats[0]=kRtWaterFormat;pso.BlendState.RenderTarget[0].RenderTargetWriteMask=D3D12_COLOR_WRITE_ENABLE_ALL;
        pso.DSVFormat=DXGI_FORMAT_UNKNOWN;pso.DepthStencilState.StencilEnable=FALSE;}
    else if(kind==3 || kind==5){pso.PS=kind==3?D3D12_SHADER_BYTECODE{rt_reflect_gi_dxil,sizeof rt_reflect_gi_dxil}:D3D12_SHADER_BYTECODE{rt_reflect_gi_compose_dxil,sizeof rt_reflect_gi_compose_dxil};
        pso.RTVFormats[0]=DXGI_FORMAT_R16G16B16A16_FLOAT;
        auto& add=pso.BlendState.RenderTarget[0];add.BlendEnable=TRUE;add.DestBlend=D3D12_BLEND_ONE;   // RGB added (the write mask 7)
        pso.DSVFormat=DXGI_FORMAT_UNKNOWN;pso.DepthStencilState.StencilEnable=FALSE;}
    // I-0148 « Next » 2: 15, nrd_signal's variant (RT_NRD_FLAT_NEAR 1) with kind 4's states; made by EncodeNrdSignal under kRtReflectNrdFlatNear, not warmed.
    else if(kind==4 || kind==15){pso.PS=kind==4?D3D12_SHADER_BYTECODE{rt_reflect_nrd_signal_dxil,sizeof rt_reflect_nrd_signal_dxil}:D3D12_SHADER_BYTECODE{rt_reflect_nrd_signal_near_dxil,sizeof rt_reflect_nrd_signal_near_dxil};pso.NumRenderTargets=kRtDenoiseInputs;
        for(uint32_t i=0;i<kRtDenoiseInputs;++i){pso.RTVFormats[i]=kRtDenoiseInputFormats[i];pso.BlendState.RenderTarget[i].RenderTargetWriteMask=D3D12_COLOR_WRITE_ENABLE_ALL;}
        pso.BlendState.IndependentBlendEnable=TRUE;pso.DSVFormat=DXGI_FORMAT_UNKNOWN;pso.DepthStencilState.StencilEnable=FALSE;}
    else if(kind==11)pso.PS={rt_reflect_spec_compose_dxil,sizeof rt_reflect_spec_compose_dxil};   // I-0132 R11: kind 0's states
    // I-0144 tranche 5: 13, fog_apply (the lit HDR's R16G16B16A16, the RGB blended ONE and SRC_ALPHA: dst x alpha + src; no depth or stencil).
    // I-0144 5c.3: 14, fog_veil (rt-fog-veil-sky.flag, rt-fog-veil-water.flag, bounded runs' test tools): kind 13's states with the veil's programme; made by PrepareFogVeil, not warmed (not in kWarmKinds).
    else if(kind==13 || kind==14){pso.PS=kind==13?D3D12_SHADER_BYTECODE{rt_reflect_fog_apply_dxil,sizeof rt_reflect_fog_apply_dxil}:D3D12_SHADER_BYTECODE{rt_reflect_fog_veil_dxil,sizeof rt_reflect_fog_veil_dxil};pso.RTVFormats[0]=DXGI_FORMAT_R16G16B16A16_FLOAT;
        auto& blend=pso.BlendState.RenderTarget[0];blend.BlendEnable=TRUE;blend.SrcBlend=D3D12_BLEND_ONE;blend.DestBlend=D3D12_BLEND_SRC_ALPHA;   // the write mask stays 7
        pso.DSVFormat=DXGI_FORMAT_UNKNOWN;pso.DepthStencilState.StencilEnable=FALSE;}
    // I-0149 T1: 16 path_trace (no target: its UAVs only), 17 path_compose (the light targets 0 and 1, R11G11B10, RGB added ONE ONE as the
    // local lights' pass adds; every pixel: no stencil), 18 path_distance (RR's hit distance written, no stencil); warmed with 19 to 23 when the integrator is armed (D-0349's final review L3).
    // I-0149 T4a: 21 path_water, T4b: 22 path_glass, T4c: 23 path_crystal (no target: their UAV only; kind 16's states).
    // T8r: 25 path_water's identity build (rt-path-water-identity.flag; kind 21's states)
    else if(kind==16 || kind==21 || kind==22 || kind==23 || kind==25){pso.PS=kind==16?(rt_path_medium_arms.load(std::memory_order_relaxed)?D3D12_SHADER_BYTECODE{rt_reflect_path_trace_arms_dxil,sizeof rt_reflect_path_trace_arms_dxil}:
        D3D12_SHADER_BYTECODE{rt_reflect_path_trace_dxil,sizeof rt_reflect_path_trace_dxil}):
        kind==21?D3D12_SHADER_BYTECODE{rt_reflect_path_water_dxil,sizeof rt_reflect_path_water_dxil}:kind==25?D3D12_SHADER_BYTECODE{rt_reflect_path_water_identity_dxil,sizeof rt_reflect_path_water_identity_dxil}:kind==22?(rt_path_medium_arms.load(std::memory_order_relaxed)?D3D12_SHADER_BYTECODE{rt_reflect_path_glass_arms_dxil,sizeof rt_reflect_path_glass_arms_dxil}:
        D3D12_SHADER_BYTECODE{rt_reflect_path_glass_dxil,sizeof rt_reflect_path_glass_dxil}):
        D3D12_SHADER_BYTECODE{rt_reflect_path_crystal_dxil,sizeof rt_reflect_path_crystal_dxil};
        pso.NumRenderTargets=0;pso.RTVFormats[0]=DXGI_FORMAT_UNKNOWN;for(auto& target:pso.BlendState.RenderTarget)target.RenderTargetWriteMask=0;
        pso.DSVFormat=DXGI_FORMAT_UNKNOWN;pso.DepthStencilState.StencilEnable=FALSE;}
    else if(kind==17){pso.PS={rt_reflect_path_compose_dxil,sizeof rt_reflect_path_compose_dxil};pso.NumRenderTargets=2;pso.RTVFormats[1]=DXGI_FORMAT_R11G11B10_FLOAT;
        for(int i=0;i<2;++i){auto& add=pso.BlendState.RenderTarget[i];add.BlendEnable=TRUE;add.DestBlend=D3D12_BLEND_ONE;}
        pso.DSVFormat=DXGI_FORMAT_UNKNOWN;pso.DepthStencilState.StencilEnable=FALSE;}
    else if(kind==18){pso.PS={rt_reflect_path_distance_dxil,sizeof rt_reflect_path_distance_dxil};pso.RTVFormats[0]=kRrHitDistanceFormat;
        pso.DSVFormat=DXGI_FORMAT_UNKNOWN;pso.DepthStencilState.StencilEnable=FALSE;}
    // T8s's `under` pass (kRtWaterSurface, on by default with the clear water (D-0363, Thomas's « Oui » to its x0.15 sheet, 2026-12-14); once rt-path-water-under.flag, a bounded run's test tool): 24 path_water_under, the lit HDR's R16G16B16A16 written (RGB, the mask 7 of the defaults above), no blend, no depth or stencil: C1's water
    // texels over the HDR's before the surface rows blend onto it (rt_path.hlsli's path_water_under); made by MakePathWaterUnder before the frame commits, not warmed.
    else if(kind==24){pso.PS={rt_reflect_path_water_under_dxil,sizeof rt_reflect_path_water_under_dxil};pso.RTVFormats[0]=DXGI_FORMAT_R16G16B16A16_FLOAT;
        pso.DSVFormat=DXGI_FORMAT_UNKNOWN;pso.DepthStencilState.StencilEnable=FALSE;}
    // I-0149 T2: 19 and 20 path_mask (no target: its UAV only), kind 0's stencil test (read mask 0x08 against the reference, no depth test),
    // EQUAL for 19 (the bit set: the sun pass's `trace`), NOT_EQUAL for 20 (`fill`); warmed when the integrator is armed (Warm's `path`), else made by MakePath.
    else if(kind==19 || kind==20){pso.PS={rt_reflect_path_mask_dxil,sizeof rt_reflect_path_mask_dxil};
        pso.NumRenderTargets=0;pso.RTVFormats[0]=DXGI_FORMAT_UNKNOWN;for(auto& target:pso.BlendState.RenderTarget)target.RenderTargetWriteMask=0;
        if(kind==20){pso.DepthStencilState.FrontFace.StencilFunc=D3D12_COMPARISON_FUNC_NOT_EQUAL;pso.DepthStencilState.BackFace=pso.DepthStencilState.FrontFace;}}
    return pso;}
// I-0148 12.2 (the pipelines made at first use): the cache update's description, EncodeCache's and Warm's (one description, so the
// warm-up's pipeline is the one EncodeCache finds in the store).
D3D12_GRAPHICS_PIPELINE_STATE_DESC RtReflections::CacheUpdateDescription(ID3D12RootSignature* root) noexcept {
    D3D12_GRAPHICS_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root;
    pso.VS={rt_reflect_vs_dxil,sizeof rt_reflect_vs_dxil};pso.PS={rt_reflect_cache_update_dxil,sizeof rt_reflect_cache_update_dxil};
    for(auto& target:pso.BlendState.RenderTarget){target.LogicOp=D3D12_LOGIC_OP_NOOP;target.RenderTargetWriteMask=0;
        target.SrcBlend=target.SrcBlendAlpha=D3D12_BLEND_ONE;target.DestBlend=target.DestBlendAlpha=D3D12_BLEND_ZERO;target.BlendOp=target.BlendOpAlpha=D3D12_BLEND_OP_ADD;}
    pso.SampleMask=UINT_MAX;pso.RasterizerState.FillMode=D3D12_FILL_MODE_SOLID;pso.RasterizerState.CullMode=D3D12_CULL_MODE_NONE;
    pso.RasterizerState.DepthClipEnable=TRUE;pso.PrimitiveTopologyType=D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;pso.SampleDesc.Count=1;
    pso.NumRenderTargets=0;pso.DepthStencilState.DepthEnable=FALSE;pso.DepthStencilState.DepthWriteMask=D3D12_DEPTH_WRITE_MASK_ZERO;   // no target: its UAVs only
    return pso;}
ID3D12PipelineState* RtReflections::Make(ID3D12Device* device,int kind) {
    // I-0148 (the tenth step review's L2): kind 15, NRD's test variant, is made by EncodeNrdSignal alone, behind its refusal's latch.
    if(kind==15)throw std::invalid_argument("rt nrd signal near: made by EncodeNrdSignal");
    // I-0149 tranche 10 (D-0251): the replaced chain's kinds (6 to 10, 12) removed; asked, refused (never another kind's pipeline in their place).
    if((kind>=6 && kind<=10) || kind==12 || kind<0 || kind>25)throw std::invalid_argument("rt reflections: no such kind");
    auto& made=kind==0?pipeline_:kind==1?hit_:kind==2?water_:kind==3?gi_:kind==4?signal_:kind==5?compose_:kind==13?fog_apply_:kind==14?fog_veil_:kind==16?path_trace_:kind==17?path_compose_:kind==18?path_distance_:kind==19?path_mask_[0]:kind==20?path_mask_[1]:kind==21?path_water_:kind==22?path_glass_:kind==23?path_crystal_:kind==24?path_water_under_:kind==25?path_water_identity_:spec_compose_;
    MakeRoot(device);   // the root and the cache's stand-by buffer (Bind binds it), whatever the pipeline
    if(made)return made.Get();
    const auto pso=Describe(kind,root_.Get());
    Check(Pipelines().Graphics(device,pso,made.ReleaseAndGetAddressOf()),kind==0?"rt reflections pipeline":kind==1?"rt reflections hit pipeline":kind==2?"rt water pipeline":
        kind==3?"rt gi pipeline":kind==4?"rt nrd signal pipeline":kind==5?"rt gi compose pipeline":kind==13?"rt fog apply pipeline":kind==14?"rt fog veil pipeline":
        kind==16?"rt path trace pipeline":kind==17?"rt path compose pipeline":kind==18?"rt path distance pipeline":kind==19 || kind==20?"rt path mask pipeline":kind==21?"rt path water pipeline":kind==22?"rt path glass pipeline":kind==23?"rt path crystal pipeline":kind==24?"rt path water under pipeline":kind==25?"rt path water identity pipeline":"rt spec compose pipeline");
    return made.Get();
}
// I-0132 R12d: every kind made once through the device's pipeline store at start (a worker thread, while the game boots), so a kind's
// first frame (the replaced chain's PT draws at a live switch: a 10 to 12 s freeze in I-0132 R12g's runs) finds it in the
// store's memory: no member written (Make keeps its own), a refusal skipped (Make reports it as before). `done` counted per kind tried.
uint32_t RtReflections::Warm(ID3D12Device* device,const std::atomic<bool>& cancel,std::atomic<uint32_t>& done,bool path,bool fog) noexcept {
    uint32_t made{};
    try{Microsoft::WRL::ComPtr<ID3D12RootSignature> root;
        if(FAILED(Pipelines().Root(device,rt_reflect_trace_dxil,sizeof rt_reflect_trace_dxil,root.ReleaseAndGetAddressOf())) || !root)return 0;
        for(const int kind:kWarmKinds){if(cancel.load(std::memory_order_relaxed))break;
            if(kind==kFogApplyKind && !fog)continue;   // I-0144 tranche 5b: the fog's application only with the fog (WarmTotal)
            Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
            if(SUCCEEDED(Pipelines().Graphics(device,Describe(kind,root.Get()),pipeline.ReleaseAndGetAddressOf())) && pipeline)++made;
            done.fetch_add(1,std::memory_order_relaxed);}
        // I-0144 tranche 5b: the fog's compute pipelines through the store (as PrepareFog describes them, fog_roof and fog_solve_roof with its `roof` since 12.1 suite 9, and PrepareFogPlace's fog_place since D-0335 made it the default; no member written:
        // the render thread's PrepareFog and PrepareFogPlace find them in the store), a refusal skipped.
        if(fog){const std::pair<const void*,size_t> codes[kWarmFogComputes]{{rt_reflect_fog_light_dxil,sizeof rt_reflect_fog_light_dxil},{rt_reflect_fog_sky_dxil,sizeof rt_reflect_fog_sky_dxil},{rt_reflect_fog_solve_dxil,sizeof rt_reflect_fog_solve_dxil},
            {rt_reflect_fog_place_dxil,sizeof rt_reflect_fog_place_dxil},{rt_reflect_fog_roof_dxil,sizeof rt_reflect_fog_roof_dxil},{rt_reflect_fog_solve_roof_dxil,sizeof rt_reflect_fog_solve_roof_dxil}};   // I-0144 12.1 suite 9: fog_roof and its reader, play's default with the mist
            for(const auto& [code,size]:codes){if(cancel.load(std::memory_order_relaxed))break;
                Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root.Get();pso.CS={code,size};
                if(SUCCEEDED(Pipelines().Compute(device,pso,pipeline.ReleaseAndGetAddressOf())) && pipeline)++made;
                done.fetch_add(1,std::memory_order_relaxed);}}
        // I-0148 12.2 (its first-use rows, run i144-g2-irithyll-probe127-360e on an empty store: EncodeProbes' 153 ms and EncodeCache's 118 ms in the
        // first world frame's 689): the GI cache's update and resolve and the probes' pipeline, as EncodeCache and EncodeProbes describe them.
        if(!cancel.load(std::memory_order_relaxed)){Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
            if(SUCCEEDED(Pipelines().Graphics(device,CacheUpdateDescription(root.Get()),pipeline.ReleaseAndGetAddressOf())) && pipeline)++made;
            done.fetch_add(1,std::memory_order_relaxed);}
        for(const auto& [code,size]:{std::pair<const void*,size_t>{rt_reflect_cache_resolve_dxil,sizeof rt_reflect_cache_resolve_dxil},std::pair<const void*,size_t>{rt_reflect_probe_dxil,sizeof rt_reflect_probe_dxil}}){
            if(cancel.load(std::memory_order_relaxed))break;
            Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root.Get();pso.CS={code,size};
            if(SUCCEEDED(Pipelines().Compute(device,pso,pipeline.ReleaseAndGetAddressOf())) && pipeline)++made;
            done.fetch_add(1,std::memory_order_relaxed);}
        // D-0349's final review L3: the integrator's kinds (Describe's, as Make and MakePath ask them; the medium arms' programmes if their test flag stands, set before).
        if(path)for(int kind=kWarmPathFirst;kind<kWarmPathFirst+int(kWarmPathKinds) && !cancel.load(std::memory_order_relaxed);++kind){
            Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
            if(SUCCEEDED(Pipelines().Graphics(device,Describe(kind,root.Get()),pipeline.ReleaseAndGetAddressOf())) && pipeline)++made;
            done.fetch_add(1,std::memory_order_relaxed);}}
    catch(...){}
    return made;}
void RtReflections::Bind(ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,D3D12_GPU_VIRTUAL_ADDRESS scene,
    D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,
    RtReflectConstants constants,bool compute) {
    // No top level: the traced bit cleared, so the passes give nothing (I-0132 R11e: the cubes removed; such a frame is not shown, its
    // world black); the top level's slot bound to the regions' buffer, never read; no table, never read. R7b: no top level or table, no cache read.
    // I-0132 R11d (D-0262): a traced frame's rays that meet nothing bring nothing.
    if(!scene)constants.mode&=~uint32_t(kRtReflectTraced|kRtReflectCache);
    constants.materials=scene && table && rows?1:0;if(!constants.materials)constants.mode&=~uint32_t(kRtReflectTraced|kRtReflectCache);
    // I-0128 R8c: the light grid, its words right after the list's records in the same upload (SceneRenderer::UploadRtLights), read only
    // with kRtReflectLightGrid (cleared without a list).
    const bool grid=lights && constants.lights && (constants.mode&kRtReflectLightGrid);if(!grid)constants.mode&=~uint32_t(kRtReflectLightGrid);
    constexpr uint32_t entries=kRtCacheEntries;std::memcpy(&constants.previous[3],&entries,4);   // R7b: the cache's capacity, the shader's (step review L3)
    const auto block=upload((sizeof constants+255)&~size_t(255));std::memcpy(block.cpu,&constants,sizeof constants);   // 432 bytes since I-0132 R11b (512 uploaded), 592 since I-0144 tranche 5 (768), 608 since 5b.2 (768)
    ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);
    // The same parameters on the graphics or, R7b's resolve, the compute root.
    const auto cbv=[&](UINT i,D3D12_GPU_VIRTUAL_ADDRESS a){if(compute)list->SetComputeRootConstantBufferView(i,a);else list->SetGraphicsRootConstantBufferView(i,a);};
    const auto srv=[&](UINT i,D3D12_GPU_VIRTUAL_ADDRESS a){if(compute)list->SetComputeRootShaderResourceView(i,a);else list->SetGraphicsRootShaderResourceView(i,a);};
    const auto uav=[&](UINT i,D3D12_GPU_VIRTUAL_ADDRESS a){if(compute)list->SetComputeRootUnorderedAccessView(i,a);else list->SetGraphicsRootUnorderedAccessView(i,a);};
    if(compute)list->SetComputeRootSignature(root_.Get());else list->SetGraphicsRootSignature(root_.Get());
    cbv(0,block.gpu);
    srv(1,scene?scene:regions);
    srv(2,constants.materials?table:regions);srv(3,constants.materials?rows:regions);
    srv(4,lights?lights:regions);srv(5,regions);srv(6,sets);
    srv(7,fogs);   // R6d: the hits' fog
    for(UINT i=0;i<3;++i)uav(8+i,(cache_[i]?cache_[i]:cache_none_)->GetGPUVirtualAddress());   // R7b: the cache, else the small buffer (MakeRoot)
    srv(11,grid?lights+sizeof(RtLight)*constants.lights:regions);   // I-0128 R8c: t7 (never read without the grid); I-0149 tranche 10: ReSTIR GI's u3 and u4 gone from the root
    if(!compute){list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);list->IASetVertexBuffers(0,0,nullptr);list->IASetIndexBuffer(nullptr);}
}
// I-0126 R7b: the root and the small buffer bound in the cache's place until the cache is made (step review L2), once.
void RtReflections::MakeRoot(ID3D12Device* device) {   // Make's and MakeCache's (the final review's L3)
    if(!root_)Check(Pipelines().Root(device,rt_reflect_trace_dxil,sizeof rt_reflect_trace_dxil,root_.ReleaseAndGetAddressOf()),"rt reflections root");
    if(!cache_none_){const auto heap=HeapOf(D3D12_HEAP_TYPE_DEFAULT);const auto desc=BufferDesc(256,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        Check(device->CreateCommittedResource(&heap,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(cache_none_.ReleaseAndGetAddressOf())),"rt cache stand-by");}
}
// The cache's three buffers (kRtCacheEntries entries of 8, 16 and 16 bytes, UAV-capable, created in COMMON: a buffer is promoted to
// UNORDERED_ACCESS by its first use in a list and decays back after it), made on the first GI frame.
void RtReflections::MakeCache(ID3D12Device* device) {
    MakeRoot(device);
    if(cache_[0] && cache_[1] && cache_[2])return;
    const auto heap=HeapOf(D3D12_HEAP_TYPE_DEFAULT);constexpr uint64_t strides[3]{8,16,16};
    static constexpr const char* what[3]{"rt cache keys","rt cache accumulation","rt cache cells"};
    for(uint32_t i=0;i<3;++i){const auto desc=BufferDesc(strides[i]*kRtCacheEntries,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        Check(device->CreateCommittedResource(&heap,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(cache_[i].ReleaseAndGetAddressOf())),what[i]);}
    cache_cleared_=false;previous_set_=false;
}
void RtReflections::EncodeCache(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !scene || !table || !rows || !regions || !sets || !fogs)throw std::invalid_argument("rt cache input");
    MakeCache(device);
    if(!update_)Check(Pipelines().Graphics(device,CacheUpdateDescription(root_.Get()),update_.ReleaseAndGetAddressOf()),"rt cache update pipeline");
    if(!resolve_){D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root_.Get();pso.CS={rt_reflect_cache_resolve_dxil,sizeof rt_reflect_cache_resolve_dxil};
        Check(Pipelines().Compute(device,pso,resolve_.ReleaseAndGetAddressOf()),"rt cache resolve pipeline");}
    // The camera's position at the last resolve (SHaRC's blend of adjacent levels when it moves): this frame's on the first. A camera
    // more than kRtCacheJump metres from it (a warp, a map change, a load between GI frames) clears the cache first: no cell of the
    // place left answers at once for a new one (step review L6).
    if(previous_set_){const float dx=constants.position[0]-previous_[0],dy=constants.position[1]-previous_[1],dz=constants.position[2]-previous_[2];
        if(!(dx*dx+dy*dy+dz*dz<=kRtCacheJump*kRtCacheJump))cache_cleared_=false;}
    // D-0338 (its second step review's M1): the cells hold the hits' light of one kind; an update whose hits gain or lose the sun (a cutscene's edge,
    // the share variant's bit 256) clears them first, whichever frame it comes on (the frames between edges may run no update).
    // I-0144 RESULT-36: the same for the misses' sky (the share variant's bit 4 or D-0368's rule, rt_sky_cutscene_all_off, in the mode; rt-sky-cutscene-off.flag's sky_diffuse.x 0 in a cutscene).
    if(RtCacheStep(cache_hit_kind_,constants.mode,constants.sky_diffuse[0]))cache_cleared_=false;
    if(!previous_set_ || !cache_cleared_){previous_=constants.position;previous_set_=true;}
    // The update reads the cells the last resolve left (its last hit's ambient, SHaRC's resampling): kRtReflectCache on (zeros after the clear).
    constants.previous=previous_;constants.mode=(constants.mode&~uint32_t(kRtReflectCacheClear))|kRtReflectCache;
    D3D12_RESOURCE_BARRIER barrier{};barrier.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;   // every UAV access (the three buffers)
    constexpr UINT groups=kRtCacheEntries/kRtCacheGroup;
    if(!cache_cleared_){auto clear=constants;clear.mode|=kRtReflectCacheClear;
        Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,clear,true);list->SetPipelineState(resolve_.Get());list->Dispatch(groups,1,1);
        list->ResourceBarrier(1,&barrier);cache_cleared_=true;}
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    const UINT columns=(constants.width+kRtCacheBlock-1)/kRtCacheBlock,lines=(constants.height+kRtCacheBlock-1)/kRtCacheBlock;
    const D3D12_VIEWPORT viewport{0,0,float(columns),float(lines),0,1};const D3D12_RECT scissor{0,0,LONG(columns),LONG(lines)};
    list->RSSetViewports(1,&viewport);list->RSSetScissorRects(1,&scissor);list->OMSetRenderTargets(0,nullptr,FALSE,nullptr);
    list->SetPipelineState(update_.Get());list->DrawInstanced(3,1,0,0);
    list->ResourceBarrier(1,&barrier);
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants,true);list->SetPipelineState(resolve_.Get());list->Dispatch(groups,1,1);
    list->ResourceBarrier(1,&barrier);
    previous_=constants.position;
}
ID3D12Resource* RtReflections::EncodeProbes(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,
    std::span<const RtProbeRequest> requests,uint32_t slot,uint64_t completed) {
    if(!device || !list || !heap.IsOpen() || !scene || !table || !rows || !regions || !sets || !fogs || requests.empty() || requests.size()>kRtProbesMost ||
       slot>=probe_slots_.size())throw std::invalid_argument("rt probes input");
    MakeRoot(device);
    if(!probe_){D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root_.Get();pso.CS={rt_reflect_probe_dxil,sizeof rt_reflect_probe_dxil};
        Check(Pipelines().Compute(device,pso,probe_.ReleaseAndGetAddressOf()),"rt probes pipeline");}
    // I-0148 H3's variant (a test tool): its own pipeline, the default's untouched; refused (the final review's M1), `probe` dispatched
    // in its place and latched, never the probes' failure.
    bool inside=(constants.mode&kRtReflectProbeInside)!=0 && !probe_inside_refused_.load(std::memory_order_relaxed);
    if(inside && !probe_inside_){D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root_.Get();pso.CS={rt_reflect_probe_inside_dxil,sizeof rt_reflect_probe_inside_dxil};
        HRESULT hr=E_FAIL;try{hr=Pipelines().Compute(device,pso,probe_inside_.ReleaseAndGetAddressOf());}catch(...){hr=E_UNEXPECTED;}   // the ninth step review's L3
        if(FAILED(hr) || !probe_inside_){probe_inside_.Reset();probe_inside_hr_.store(int32_t(FAILED(hr)?hr:E_POINTER),std::memory_order_relaxed);
            probe_inside_refused_.store(true,std::memory_order_release);inside=false;}}
    auto& own=probe_slots_[slot];constexpr uint64_t bytes=uint64_t(kRtProbesMost)*sizeof(RtProbeResult);
    if(!own.results){const auto heap_type=HeapOf(D3D12_HEAP_TYPE_DEFAULT);const auto desc=BufferDesc(bytes,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        Check(device->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(own.results.ReleaseAndGetAddressOf())),"rt probes results");}
    if(!own.readback){const auto heap_type=HeapOf(D3D12_HEAP_TYPE_READBACK);const auto desc=BufferDesc(bytes,D3D12_RESOURCE_FLAG_NONE);
        Check(device->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COPY_DEST,nullptr,IID_PPV_ARGS(own.readback.ReleaseAndGetAddressOf())),"rt probes readback");}
    for(auto* view:{&own.requests_view,&own.results_view})if(*view==UINT32_MAX){*view=heap.Allocate(completed);if(*view==BindlessIndices::none){*view=UINT32_MAX;throw std::runtime_error("rt probes slots");}
        if(view==&own.results_view){D3D12_UNORDERED_ACCESS_VIEW_DESC u{};u.Format=DXGI_FORMAT_R32_TYPELESS;u.ViewDimension=D3D12_UAV_DIMENSION_BUFFER;
            u.Buffer.NumElements=UINT(bytes/4);u.Buffer.Flags=D3D12_BUFFER_UAV_FLAG_RAW;device->CreateUnorderedAccessView(own.results.Get(),nullptr,&u,heap.Cpu(*view));}}
    // The requests in this frame's upload, seen through this slot's view (written again only once the slot's last frame completed).
    const uint64_t request_bytes=requests.size()*sizeof(RtProbeRequest);
    const auto range=upload((request_bytes+255)&~uint64_t(255));std::memcpy(range.cpu,requests.data(),request_bytes);
    if(!range.resource || range.offset%D3D12_RAW_UAV_SRV_BYTE_ALIGNMENT)throw std::logic_error("rt probes upload");
    {D3D12_SHADER_RESOURCE_VIEW_DESC v{};v.Format=DXGI_FORMAT_R32_TYPELESS;v.ViewDimension=D3D12_SRV_DIMENSION_BUFFER;v.Shader4ComponentMapping=D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
        v.Buffer.FirstElement=range.offset/4;v.Buffer.NumElements=UINT(request_bytes/4);v.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;
        device->CreateShaderResourceView(range.resource,&v,heap.Cpu(own.requests_view));}
    constants.probe={own.requests_view,own.results_view,uint32_t(requests.size()),0};
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants,true);
    list->SetPipelineState(inside?probe_inside_.Get():probe_.Get());list->Dispatch(UINT(requests.size()),1,1);
    D3D12_RESOURCE_BARRIER barrier{};barrier.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;barrier.Transition.pResource=own.results.Get();
    barrier.Transition.Subresource=D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;barrier.Transition.StateBefore=D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
    barrier.Transition.StateAfter=D3D12_RESOURCE_STATE_COPY_SOURCE;list->ResourceBarrier(1,&barrier);
    list->CopyBufferRegion(own.readback.Get(),0,own.results.Get(),0,requests.size()*sizeof(RtProbeResult));
    std::swap(barrier.Transition.StateBefore,barrier.Transition.StateAfter);barrier.Transition.StateAfter=D3D12_RESOURCE_STATE_COMMON;list->ResourceBarrier(1,&barrier);
    return own.readback.Get();
}
// I-0144 5c.1 (PLAN-5C): fog_probe over this frame's probe requests, read from this slot's requests view (EncodeProbes wrote it this frame, its
// recording earlier in the same list). The results' state as EncodeProbes' buffer: made in COMMON, promoted to UNORDERED_ACCESS by the dispatch, to COPY_SOURCE
// for the copy, back to COMMON.
ID3D12Resource* RtReflections::EncodeFogProbes(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,
    uint32_t count,uint32_t slot,uint64_t completed) {
    if(!device || !list || !heap.IsOpen() || !scene || !table || !rows || !regions || !sets || !fogs || !count || count>kRtProbesMost ||
       slot>=probe_slots_.size() || probe_slots_[slot].requests_view==UINT32_MAX)throw std::invalid_argument("rt fog probes input");
    MakeRoot(device);
    if(!fog_probe_)throw std::logic_error("rt fog probes pipeline not prepared");   // PrepareFogProbes, in RtFogFrame (step review 20's L2)
    auto& own=probe_slots_[slot];constexpr uint64_t bytes=uint64_t(kRtProbesMost)*sizeof(RtFogProbeResult);
    if(!own.fog_results){const auto heap_type=HeapOf(D3D12_HEAP_TYPE_DEFAULT);const auto desc=BufferDesc(bytes,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        Check(device->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(own.fog_results.ReleaseAndGetAddressOf())),"rt fog probes results");}
    if(!own.fog_readback){const auto heap_type=HeapOf(D3D12_HEAP_TYPE_READBACK);const auto desc=BufferDesc(bytes,D3D12_RESOURCE_FLAG_NONE);
        Check(device->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COPY_DEST,nullptr,IID_PPV_ARGS(own.fog_readback.ReleaseAndGetAddressOf())),"rt fog probes readback");}
    if(own.fog_results_view==UINT32_MAX){own.fog_results_view=heap.Allocate(completed);if(own.fog_results_view==BindlessIndices::none){own.fog_results_view=UINT32_MAX;throw std::runtime_error("rt fog probes slot");}
        D3D12_UNORDERED_ACCESS_VIEW_DESC u{};u.Format=DXGI_FORMAT_R32_TYPELESS;u.ViewDimension=D3D12_UAV_DIMENSION_BUFFER;
        u.Buffer.NumElements=UINT(bytes/4);u.Buffer.Flags=D3D12_BUFFER_UAV_FLAG_RAW;device->CreateUnorderedAccessView(own.fog_results.Get(),nullptr,&u,heap.Cpu(own.fog_results_view));}
    constants.probe={own.requests_view,own.fog_results_view,count,0};
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants,true);
    list->SetPipelineState(fog_probe_.Get());list->Dispatch((count+63)/64,1,1);
    D3D12_RESOURCE_BARRIER barrier{};barrier.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;barrier.Transition.pResource=own.fog_results.Get();
    barrier.Transition.Subresource=D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;barrier.Transition.StateBefore=D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
    barrier.Transition.StateAfter=D3D12_RESOURCE_STATE_COPY_SOURCE;list->ResourceBarrier(1,&barrier);
    list->CopyBufferRegion(own.fog_readback.Get(),0,own.fog_results.Get(),0,uint64_t(count)*sizeof(RtFogProbeResult));
    std::swap(barrier.Transition.StateBefore,barrier.Transition.StateAfter);barrier.Transition.StateAfter=D3D12_RESOURCE_STATE_COMMON;list->ResourceBarrier(1,&barrier);
    return own.fog_readback.Get();
}
// I-0149 T1 (DESIGN §4): the integrator's scratch targets at this extent (the replaced chain's MakeSer's pattern: the formats checked for typed UAV stores, target 0's
// typed UAV load too since T2 (path_mask's alpha read back),
// the slots allocated, the former extent's released after `submitted`; held by the frames that used them through HoldPath).
// I-0149 (path_ser's hang, rt-path-probe.flag, rt_scene.h): the probe's words, the serial of the last dispatch that carried it, the ring
// of the last frames' inputs. The words are the process's own memory (MakePathProbe), never freed: ExitNative reads them after a hang.
namespace {
std::atomic<uint32_t*> path_probe_words{nullptr};std::atomic<uint64_t> path_probe_serial{0};std::atomic<uint32_t> path_probe_pixels{0},path_probe_blocks{0};   // the words read; the extent's 16 x 16 blocks (past kRtPathProbePixels: truncated)
std::mutex path_probe_lock;std::array<RtPathProbeFrame,64> path_probe_ring{};uint64_t path_probe_noted{};std::string path_probe_failure;
// A word's age: how many dispatches before `serial` its 12-bit serial names (0 the last one).
uint32_t PathProbeAge(uint32_t word,uint64_t serial) noexcept {return (uint32_t(serial)-(word>>16))&0xFFFu;}
}
void RtPathProbeOpen(uint32_t* words) noexcept {path_probe_words.store(words,std::memory_order_release);}
void RtPathProbeFailed(const char* why) noexcept {try{const std::lock_guard hold(path_probe_lock);path_probe_failure=why && *why?why:"unknown";}catch(...){}}
uint64_t RtPathProbeSerial() noexcept {return path_probe_serial.load(std::memory_order_relaxed);}
void RtPathProbeNote(const RtPathProbeFrame& frame) noexcept {
    const uint32_t blocks=((frame.width+15)>>4)*((frame.height+15)>>4);path_probe_blocks.store(blocks,std::memory_order_relaxed);
    path_probe_pixels.store(std::min(kRtPathProbePixels,blocks),std::memory_order_relaxed);
    try{const std::lock_guard hold(path_probe_lock);path_probe_ring[path_probe_noted++%path_probe_ring.size()]=frame;}catch(...){}
}
// The periodic row: the sampled words by state (never written, finished, open) and the youngest and oldest ages among the written ones;
// alive, nearly every word finished at an age of one to three dispatches (the frames in flight).
std::string RtPathProbeCheck() {
    const uint32_t* const words=path_probe_words.load(std::memory_order_acquire);const uint64_t serial=path_probe_serial.load(std::memory_order_relaxed);
    const uint32_t pixels=path_probe_pixels.load(std::memory_order_relaxed);
    std::string failure;{const std::lock_guard hold(path_probe_lock);failure=path_probe_failure;}for(auto& ch:failure)if(ch=='"' || ch=='\\' || ch<32 || ch>126)ch='?';
    uint32_t never{},done{},open{},young{0xFFFu},old{},done_recent{};
    if(words)for(uint32_t i=0;i<pixels;++i){const uint32_t w=const_cast<const volatile uint32_t*>(words)[kRtPathProbeHeader+i];if(!w){++never;continue;}
        const uint32_t age=PathProbeAge(w,serial);young=std::min(young,age);old=std::max(old,age);
        if(((w>>8)&0xFF)==kRtPathProbeDone){++done;if(age<=4)++done_recent;}else ++open;}
    char row[400]{};sprintf_s(row,"{\"event\":\"native_rt_path_probe\",\"open\":%s,\"why\":\"%.160s\",\"serial\":%llu,\"pixels\":%u,\"never\":%u,\"done\":%u,\"done_recent\":%u,\"unfinished\":%u,\"age_young\":%d,\"age_old\":%u,\"truncated\":%s}",
        words?"true":"false",failure.c_str(),static_cast<unsigned long long>(serial),pixels,never,done,done_recent,open,young==0xFFFu?-1:int(young),old,
        path_probe_blocks.load(std::memory_order_relaxed)>kRtPathProbePixels?"true":"false");   // the step review's L4
    return row;
}
// ExitNative's rows (a hang's or any fault's): per age 0 to 7 the words by stage; for the ages holding unfinished words, their stages by site
// and up to 48 of their pixels; then the ring, oldest first. Pixels not reached by the hung dispatch keep an older dispatch's finished word; so may a
// reached pixel whose stores never left the GPU's caches before the reset (unknown until a hang shows the hung serial's words: the step review's L1).
std::vector<std::string> RtPathProbeLoss() {
    std::vector<std::string> rows;
    const uint32_t* const words=path_probe_words.load(std::memory_order_acquire);const uint64_t serial=path_probe_serial.load(std::memory_order_relaxed);
    const uint32_t pixels=path_probe_pixels.load(std::memory_order_relaxed);
    std::array<std::array<uint32_t,9>,9> stages{};std::array<std::array<uint32_t,32>,9> open_sites{};uint32_t never{};   // [age 0..7, 8 older][stage 0..8]; [stage][site]
    std::vector<std::pair<uint32_t,uint32_t>> open_pixels;   // (word, index) of the unfinished words at ages 0 to 7
    if(words)for(uint32_t i=0;i<pixels;++i){const uint32_t w=const_cast<const volatile uint32_t*>(words)[kRtPathProbeHeader+i];if(!w){++never;continue;}
        const uint32_t age=PathProbeAge(w,serial),stage=std::min((w>>8)&0xFFu,8u);++stages[std::min(age,8u)][stage];
        if(age<8 && stage!=kRtPathProbeDone){open_sites[stage][w&31]+=1;if(open_pixels.size()<48)open_pixels.emplace_back(w,i);}}
    std::string row="{\"event\":\"native_rt_path_probe_loss\",\"open\":"+std::string(words?"true":"false")+",\"serial\":"+std::to_string(serial)+",\"pixels\":"+std::to_string(pixels)+",\"never\":"+std::to_string(never)+",\"ages\":[";
    for(size_t age=0;age<stages.size();++age){row+=(age?",":"")+std::string("[");for(size_t k=0;k<stages[age].size();++k)row+=(k?",":"")+std::to_string(stages[age][k]);row+="]";}
    row+="],\"unfinished\":[";bool first=true;
    for(uint32_t stage=0;stage<open_sites.size();++stage)for(uint32_t site=0;site<32;++site)if(open_sites[stage][site]){
        row+=(first?"":",")+std::string("{\"stage\":")+std::to_string(stage)+",\"site\":"+std::to_string(site)+",\"n\":"+std::to_string(open_sites[stage][site])+"}";first=false;}
    const uint32_t columns=std::max(1u,[&]{const std::lock_guard hold(path_probe_lock);return (path_probe_noted?(path_probe_ring[(path_probe_noted-1)%path_probe_ring.size()].width+15)>>4:1u);}());
    row+="],\"unfinished_pixels\":[";first=true;
    for(const auto& [w,i]:open_pixels){row+=(first?"":",")+std::string("[")+std::to_string((i%columns)*16+8)+","+std::to_string((i/columns)*16+8)+","+std::to_string(PathProbeAge(w,serial))+","+std::to_string((w>>8)&0xFF)+","+std::to_string(w&0xFF)+"]";first=false;}
    rows.push_back(row+"]}");
    const std::lock_guard hold(path_probe_lock);const uint64_t from=path_probe_noted>path_probe_ring.size()?path_probe_noted-path_probe_ring.size():0;
    for(uint64_t n=from;n<path_probe_noted;++n){const auto& f=path_probe_ring[n%path_probe_ring.size()];
        char frame[320]{};sprintf_s(frame,"{\"event\":\"native_rt_path_probe_frame\",\"serial\":%llu,\"width\":%u,\"height\":%u,\"flags\":%u,\"lights\":%u,\"tiles\":%u,\"cells\":%u,\"cell_most\":%u,\"instances\":%u}",
            static_cast<unsigned long long>(f.serial),f.width,f.height,f.flags,f.lights,f.tiles,f.cells,f.cell_most,f.instances);rows.emplace_back(frame);}
    return rows;
}
// MakePath's: the words in memory allocated here (128 KiB, VirtualAlloc), opened as a heap (OpenExistingHeapFromAddress, cross-adapter),
// a placed buffer and its raw UAV; refused once (a row), never thrown: the paths run without it.
void RtReflections::MakePathProbe(ID3D12Device* device,BindlessHeap& heap,uint64_t completed) noexcept {
    constexpr SIZE_T bytes=2*65536;static_assert(4*(kRtPathProbeHeader+kRtPathProbePixels)<=bytes);
    void* memory=nullptr;uint32_t slot=UINT32_MAX;
    try{ComPtr<ID3D12Device3> device3;Check(device->QueryInterface(IID_PPV_ARGS(&device3)),"rt path probe device3");
        memory=VirtualAlloc(nullptr,bytes,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);if(!memory)throw std::runtime_error("rt path probe memory");
        ComPtr<ID3D12Heap> probe_heap;Check(device3->OpenExistingHeapFromAddress(memory,IID_PPV_ARGS(&probe_heap)),"rt path probe heap");
        auto desc=BufferDesc(bytes,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);desc.Flags|=D3D12_RESOURCE_FLAG_ALLOW_CROSS_ADAPTER;
        ComPtr<ID3D12Resource> buffer;Check(device->CreatePlacedResource(probe_heap.Get(),0,&desc,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&buffer)),"rt path probe buffer");
        slot=heap.Allocate(completed);if(slot==BindlessIndices::none){slot=UINT32_MAX;throw std::runtime_error("rt path probe slot");}
        if(slot==0 || slot>0xFFFFFu)throw std::runtime_error("rt path probe slot 0 or past 20 bits");   // path[1].w's bits 0 to 19; 0 with a serial of 4096 n would read as off (the step review's L5)
        D3D12_UNORDERED_ACCESS_VIEW_DESC u{};u.Format=DXGI_FORMAT_R32_TYPELESS;u.ViewDimension=D3D12_UAV_DIMENSION_BUFFER;u.Buffer.NumElements=UINT(bytes/4);u.Buffer.Flags=D3D12_BUFFER_UAV_FLAG_RAW;
        device->CreateUnorderedAccessView(buffer.Get(),nullptr,&u,heap.Cpu(slot));
        path_probe_heap_=std::move(probe_heap);path_probe_=std::move(buffer);path_probe_slot_=slot;RtPathProbeOpen(static_cast<uint32_t*>(memory));}
    catch(const std::exception& error){path_probe_refused_=true;RtPathProbeFailed(error.what());
        if(slot!=UINT32_MAX){try{heap.Release(slot,completed);}catch(...){}}
        if(memory && !path_probe_)VirtualFree(memory,0,MEM_RELEASE);}   // nothing placed on it is alive (the locals released above)
}
void RtReflections::MakePath(ID3D12Device* device,BindlessHeap& heap,uint32_t width,uint32_t height,uint64_t completed,uint64_t submitted,bool ser) {
    if(!device || !heap.IsOpen() || !width || !height)throw std::invalid_argument("rt path input");
    MakeRoot(device);
    // T1's step review M2: path_ser's own state object (rt_path_ser_dxil, SER's shader config and the reflections' root) and its one-record
    // table, asked on the first integrator frame SER reorders, never inside SER's: a refusal is latched (TakePathSerFailure once) and the
    // paths drawn by the pixel shader; SER's own state object, its making time and its failures stay as with the flag off. I-0149 T2 (T1's
    // final review L3): made off the render thread (about 6.5 s of the driver's in T1's slots): started here once, taken on the first frame
    // after it is ready; until then the frames draw the pixel shader's paths (the same picture, path_ser's dispatches not counted).
    if(ser && !path_ser_state_ && !path_ser_refused_){
        if(!path_ser_making_.valid()){
            try{Microsoft::WRL::ComPtr<ID3D12Device5> device5;Check(device->QueryInterface(IID_PPV_ARGS(&device5)),"rt path ser device5");
                path_ser_making_=std::async(std::launch::async,[device5,root=root_,timer=&path_ser_make_us_]()->PathSerMade{
                    PathSerMade out;const auto t0=std::chrono::steady_clock::now();bool timed=false;
                    const auto took=[&]{if(timed)return;timed=true;timer->store(std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-t0).count(),std::memory_order_relaxed);};
                    try{D3D12_EXPORT_DESC exports[1]{{L"path_ser",nullptr,D3D12_EXPORT_FLAG_NONE}};
                        const bool keep_order=rt_path_ser_no_reorder.load(std::memory_order_relaxed);   // the test tool (rt_scene.h)
                        const bool sites=rt_path_ser_sites.load(std::memory_order_relaxed)>=0;   // the bisection's test tool (rt_scene.h)
                        const bool probe=rt_path_probe.load(std::memory_order_relaxed);   // the probe's test tool (rt_scene.h; refused beside the two others)
                        D3D12_DXIL_LIBRARY_DESC library{keep_order?D3D12_SHADER_BYTECODE{rt_path_ser_noreorder_dxil,sizeof rt_path_ser_noreorder_dxil}:
                            sites?D3D12_SHADER_BYTECODE{rt_path_ser_sites_dxil,sizeof rt_path_ser_sites_dxil}:
                            probe?D3D12_SHADER_BYTECODE{rt_path_ser_probe_dxil,sizeof rt_path_ser_probe_dxil}:D3D12_SHADER_BYTECODE{rt_path_ser_dxil,sizeof rt_path_ser_dxil},1,exports};
                        D3D12_RAYTRACING_SHADER_CONFIG shader{4,8};D3D12_GLOBAL_ROOT_SIGNATURE global{root.Get()};D3D12_RAYTRACING_PIPELINE_CONFIG config{1};
                        const D3D12_STATE_SUBOBJECT subobjects[4]{{D3D12_STATE_SUBOBJECT_TYPE_DXIL_LIBRARY,&library},{D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_SHADER_CONFIG,&shader},
                            {D3D12_STATE_SUBOBJECT_TYPE_GLOBAL_ROOT_SIGNATURE,&global},{D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_PIPELINE_CONFIG,&config}};
                        const D3D12_STATE_OBJECT_DESC desc{D3D12_STATE_OBJECT_TYPE_RAYTRACING_PIPELINE,4,subobjects};
                        ComPtr<ID3D12StateObject> made;const HRESULT created=device5->CreateStateObject(&desc,IID_PPV_ARGS(&made));took();   // the fourth review's L1: the state object alone
                        Check(created,"rt path ser state object");
                        ComPtr<ID3D12StateObjectProperties> properties;Check(made.As(&properties),"rt path ser properties");
                        const void* id=properties->GetShaderIdentifier(L"path_ser");if(!id)throw std::runtime_error("rt path ser shader identifier");
                        const auto heap_type=HeapOf(D3D12_HEAP_TYPE_UPLOAD);const auto table_desc=BufferDesc(D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT,D3D12_RESOURCE_FLAG_NONE);
                        ComPtr<ID3D12Resource> table;
                        Check(device5->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&table_desc,D3D12_RESOURCE_STATE_GENERIC_READ,nullptr,IID_PPV_ARGS(&table)),"rt path ser shader table");
                        void* mapped=nullptr;const D3D12_RANGE none{0,0};Check(table->Map(0,&none,&mapped),"rt path ser shader table map");
                        std::memcpy(mapped,id,D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES);table->Unmap(0,nullptr);
                        out.state=std::move(made);out.table=std::move(table);}
                    catch(const std::exception& error){out.state.Reset();out.table.Reset();   // the fifth review's L2: timed only when CreateStateObject ran
                        try{out.failure=*error.what()?error.what():"unknown";}catch(...){}}
                    catch(...){out.state.Reset();out.table.Reset();try{out.failure="a non-standard exception";}catch(...){}}   // T2's step review L4: nothing leaves the task
                    return out;});}
            catch(const std::exception& error){path_ser_refused_=true;try{path_ser_failure_=*error.what()?error.what():"unknown";}catch(...){}}}
        else if(path_ser_making_.wait_for(std::chrono::seconds(0))==std::future_status::ready){
            PathSerMade made=path_ser_making_.get();path_ser_making_={};
            if(made.state && made.table){path_ser_state_=std::move(made.state);path_ser_table_=std::move(made.table);}
            else{path_ser_refused_=true;path_ser_failure_=made.failure.empty()?std::string("unknown"):std::move(made.failure);}}}
    // I-0149 T8r's optimisation pass (its step reviews' M2): path_water_ser's state object (rt_path_water_ser_dxil: the same shader config and root as path_ser's) made by a task of its own,
    // started only once path_ser's is taken (path_ser's making untouched, neither compile contending with the other: each time its state object's alone, PathWaterSerMakeMicroseconds the
    // water's), taken when ready; a refusal latched (the water's pixel shader then, path_ser kept; TakePathWaterSerFailure once). path_ser refused: the water not made, its refusal saying so.
    // I-0149 T8u (RESULT-16's final review L2): the water keeps its own SER library (rt_path_water_ser_dxil, which path_ser's three test tools rt-ser-no-reorder, rt-ser-sites-N and
    // rt-path-probe do not touch), so those tools leave it running. Its own test tool rt-path-water-no-ser.flag refuses it (latched) so the water runs its pixel shader while path_ser keeps SER.
    if(ser && !path_water_ser_state_ && !path_water_ser_refused_ && (path_ser_state_ || path_ser_refused_)){
        if(path_ser_refused_){path_water_ser_refused_=true;path_water_ser_failure_="path_ser refused (the water's pixel shader)";}
        else if(rt_path_water_no_ser.load(std::memory_order_relaxed)){path_water_ser_refused_=true;path_water_ser_failure_="rt-path-water-no-ser (the water's pixel shader)";}
        else if(!path_water_ser_making_.valid()){
            try{Microsoft::WRL::ComPtr<ID3D12Device5> device5;Check(device->QueryInterface(IID_PPV_ARGS(&device5)),"rt path water ser device5");
                path_water_ser_making_=std::async(std::launch::async,[device5,root=root_,timer=&path_water_ser_make_us_]()->PathSerMade{
                    PathSerMade out;
                    try{D3D12_EXPORT_DESC exports[1]{{L"path_water_ser",nullptr,D3D12_EXPORT_FLAG_NONE}};
                        D3D12_DXIL_LIBRARY_DESC library{D3D12_SHADER_BYTECODE{rt_path_water_ser_dxil,sizeof rt_path_water_ser_dxil},1,exports};
                        D3D12_RAYTRACING_SHADER_CONFIG shader{4,8};D3D12_GLOBAL_ROOT_SIGNATURE global{root.Get()};D3D12_RAYTRACING_PIPELINE_CONFIG config{1};
                        const D3D12_STATE_SUBOBJECT subobjects[4]{{D3D12_STATE_SUBOBJECT_TYPE_DXIL_LIBRARY,&library},{D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_SHADER_CONFIG,&shader},
                            {D3D12_STATE_SUBOBJECT_TYPE_GLOBAL_ROOT_SIGNATURE,&global},{D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_PIPELINE_CONFIG,&config}};
                        const D3D12_STATE_OBJECT_DESC desc{D3D12_STATE_OBJECT_TYPE_RAYTRACING_PIPELINE,4,subobjects};
                        const auto t0=std::chrono::steady_clock::now();ComPtr<ID3D12StateObject> made;const HRESULT created=device5->CreateStateObject(&desc,IID_PPV_ARGS(&made));
                        timer->store(std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-t0).count(),std::memory_order_relaxed);
                        Check(created,"rt path water ser state object");
                        ComPtr<ID3D12StateObjectProperties> properties;Check(made.As(&properties),"rt path water ser properties");
                        const void* id=properties->GetShaderIdentifier(L"path_water_ser");if(!id)throw std::runtime_error("rt path water ser shader identifier");
                        const auto heap_type=HeapOf(D3D12_HEAP_TYPE_UPLOAD);const auto table_desc=BufferDesc(D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT,D3D12_RESOURCE_FLAG_NONE);
                        ComPtr<ID3D12Resource> table;
                        Check(device5->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&table_desc,D3D12_RESOURCE_STATE_GENERIC_READ,nullptr,IID_PPV_ARGS(&table)),"rt path water ser shader table");
                        void* mapped=nullptr;const D3D12_RANGE none{0,0};Check(table->Map(0,&none,&mapped),"rt path water ser shader table map");
                        std::memcpy(mapped,id,D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES);table->Unmap(0,nullptr);
                        out.state=std::move(made);out.table=std::move(table);}
                    catch(const std::exception& error){out.state.Reset();out.table.Reset();try{out.failure=*error.what()?error.what():"unknown";}catch(...){}}
                    catch(...){out.state.Reset();out.table.Reset();try{out.failure="a non-standard exception";}catch(...){}}
                    return out;});}
            catch(const std::exception& error){path_water_ser_refused_=true;try{path_water_ser_failure_=*error.what()?error.what():"unknown";}catch(...){}}}
        else if(path_water_ser_making_.wait_for(std::chrono::seconds(0))==std::future_status::ready){
            PathSerMade made=path_water_ser_making_.get();path_water_ser_making_={};
            if(made.state && made.table){path_water_ser_state_=std::move(made.state);path_water_ser_table_=std::move(made.table);}
            else{path_water_ser_refused_=true;path_water_ser_failure_=made.failure.empty()?std::string("unknown"):std::move(made.failure);}}}
    // T1's step review M1: the pipelines (five since T2's path_mask) made before the frame commits to the integrator (RtPathFrame, before the plan key), so that
    // a refused one turns it off there, never after the sun's pass was skipped.
    for(const int kind:{16,17,18,19,20})Make(device,kind);   // I-0149 T2: path_mask's two (19, 20)
    // I-0149 (path_ser's hang, rt-path-probe.flag): the probe's words, made once (RtProbe is built in rt_path_ser_probe alone).
    if(rt_path_probe.load(std::memory_order_relaxed) && !path_probe_ && !path_probe_refused_)MakePathProbe(device,heap,completed);
    if(PathReady(width,height))return;
    constexpr DXGI_FORMAT formats[3]{DXGI_FORMAT_R16G16B16A16_FLOAT,DXGI_FORMAT_R16G16B16A16_FLOAT,kRrHitDistanceFormat};
    // T2's step review L3: target 0 is also loaded (PathStore reads path_mask's alpha from it), so its typed UAV load is required too.
    for(size_t i=0;i<3;++i){D3D12_FEATURE_DATA_FORMAT_SUPPORT support{formats[i]};
        const UINT needed=D3D12_FORMAT_SUPPORT2_UAV_TYPED_STORE|(i==0?D3D12_FORMAT_SUPPORT2_UAV_TYPED_LOAD:0);
        if(FAILED(device->CheckFeatureSupport(D3D12_FEATURE_FORMAT_SUPPORT,&support,sizeof support)) || (UINT(support.Support2)&needed)!=needed)
            throw std::runtime_error("rt path target format");}
    std::array<ComPtr<ID3D12Resource>,3> targets;std::array<uint32_t,6> slots;slots.fill(UINT32_MAX);
    try{const auto heap_type=HeapOf(D3D12_HEAP_TYPE_DEFAULT);
        for(int i=0;i<3;++i){D3D12_RESOURCE_DESC image{};image.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;image.Width=width;image.Height=height;image.DepthOrArraySize=1;
            image.MipLevels=1;image.Format=formats[i];image.SampleDesc.Count=1;image.Flags=D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;
            Check(device->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&image,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,nullptr,IID_PPV_ARGS(&targets[i])),"rt path target");}
        for(auto& slot:slots){slot=heap.Allocate(completed);if(slot==BindlessIndices::none){slot=UINT32_MAX;throw std::runtime_error("rt path slots");}}
        for(int i=0;i<3;++i){D3D12_UNORDERED_ACCESS_VIEW_DESC u{};u.Format=formats[i];u.ViewDimension=D3D12_UAV_DIMENSION_TEXTURE2D;
            device->CreateUnorderedAccessView(targets[i].Get(),nullptr,&u,heap.Cpu(slots[i]));
            D3D12_SHADER_RESOURCE_VIEW_DESC v{};v.Format=formats[i];v.ViewDimension=D3D12_SRV_DIMENSION_TEXTURE2D;v.Shader4ComponentMapping=D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
            v.Texture2D.MipLevels=1;device->CreateShaderResourceView(targets[i].Get(),&v,heap.Cpu(slots[3+i]));}
    }catch(...){for(auto slot:slots)if(slot!=UINT32_MAX){try{heap.Release(slot,submitted);}catch(...){}}throw;}
    ReleasePathViews(heap,submitted);
    path_targets_=std::move(targets);path_slots_=slots;path_width_=width;path_height_=height;path_readable_=false;
}
void RtReflections::HoldPath(std::vector<std::shared_ptr<const void>>& kept) const {for(const auto& target:path_targets_)if(target)kept.push_back(HoldResource(target.Get()));}
// The scratch targets to PIXEL_SHADER_RESOURCE after the paths (`to_read`), back to UNORDERED_ACCESS after the compose.
void RtReflections::PathBarrier(ID3D12GraphicsCommandList* list,bool to_read) {
    D3D12_RESOURCE_BARRIER barriers[3]{};
    for(int i=0;i<3;++i){auto& b=barriers[i];b.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;b.Transition.pResource=path_targets_[i].Get();
        b.Transition.Subresource=D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
        b.Transition.StateBefore=to_read?D3D12_RESOURCE_STATE_UNORDERED_ACCESS:D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
        b.Transition.StateAfter=to_read?D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE:D3D12_RESOURCE_STATE_UNORDERED_ACCESS;}
    list->ResourceBarrier(3,barriers);path_readable_=to_read;
}
void RtReflections::EncodePath(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,uint32_t flags,D3D12_CPU_DESCRIPTOR_HANDLE distance,
    D3D12_CPU_DESCRIPTOR_HANDLE stencil,bool ser) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !regions || !sets || !fogs || constants.gb2==UINT32_MAX ||
       !PathReady(constants.width,constants.height) || !(constants.mode&kRtReflectPt))throw std::invalid_argument("rt path input");   // the PT level's frames alone
    if(path_readable_)PathBarrier(list,false);   // a frame whose compose did not run: writable again first
    constants.path[0]={path_slots_[0],path_slots_[1],path_slots_[2],flags};constants.path[1]={path_slots_[3],path_slots_[4],path_slots_[5],0};
    // I-0149 T2 (T1's final review M1): the stencil bit 0x08 into the diffuse target's alpha (1 where set, 0 where clear), read by the paths
    // (PathStore) before they overwrite it; a UAV barrier between.
    if(!(flags&kRtPathStencilAll)){
        if(!stencil.ptr)throw std::invalid_argument("rt path mask stencil");
        auto* const on=Make(device,19);auto* const off=Make(device,20);
        list->OMSetStencilRef(0xFF);
        for(const uint32_t value:{1u,0u}){constants.path[1][3]=value;Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
            list->OMSetRenderTargets(0,nullptr,FALSE,&stencil);list->SetPipelineState(value?on:off);list->DrawInstanced(3,1,0,0);}
        constants.path[1][3]=0;
        D3D12_RESOURCE_BARRIER uav{};uav.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;uav.UAV.pResource=path_targets_[0].Get();list->ResourceBarrier(1,&uav);}
    // Prepared first (the SER review's M1): a failure here draws the paths with the pixel shader, reported (SerFailure: the caller turns SER off).
    ComPtr<ID3D12GraphicsCommandList4> list4;
    // The step review's M2: path_ser through its own state object (MakePath's), on the frames SER reorders (`ser`, D-0349's final review M1:
    // the integrator's own switch); without it the pixel shader.
    if(ser && path_ser_state_){try{Check(list->QueryInterface(IID_PPV_ARGS(&list4)),"rt ser list4");}
        catch(const std::exception& error){list4.Reset();try{if(ser_failure_.empty())ser_failure_=*error.what()?error.what():"unknown";}catch(...){}}}
    if(list4){const uint32_t flags_alone=constants.path[0][3];if(const int sites=rt_path_ser_sites.load(std::memory_order_relaxed);sites>=0)constants.path[0][3]|=uint32_t(sites&0x1F)<<24;   // the bisection's sites, path_ser's dispatch alone
        // I-0149 (rt-path-probe.flag): the probe's slot and this dispatch's serial (its 12 low bits) in path[1].w, path_ser's dispatch alone.
        const uint64_t serial=path_dispatches_.load(std::memory_order_relaxed)+1;
        if(path_probe_ && path_probe_slot_!=UINT32_MAX){constants.path[1][3]=path_probe_slot_|uint32_t((serial&0xFFFu)<<20);path_probe_serial.store(serial,std::memory_order_relaxed);}
        Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants,true);list4->SetPipelineState1(path_ser_state_.Get());
        D3D12_DISPATCH_RAYS_DESC rays{};rays.RayGenerationShaderRecord={path_ser_table_->GetGPUVirtualAddress(),D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES};
        rays.Width=constants.width;rays.Height=constants.height;rays.Depth=1;list4->DispatchRays(&rays);path_dispatches_.fetch_add(1,std::memory_order_relaxed);constants.path[0][3]=flags_alone;constants.path[1][3]=0;}
    else{auto* const trace=Make(device,16);Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
        list->OMSetRenderTargets(0,nullptr,FALSE,nullptr);list->SetPipelineState(trace);list->DrawInstanced(3,1,0,0);}
    PathBarrier(list,true);
    if(distance.ptr){auto* const pipeline=Make(device,18);Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
        list->OMSetRenderTargets(1,&distance,FALSE,nullptr);list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);}
}
// I-0149 T8b step 3 (DESIGN-T8 §4): the caustics' maps made on their first frame (six buffers since step 4's optimisation pass, their structured UAVs in the
// bindless heap, kept for the session), cleared by the resolve (caustic_shape.w negative); then each frame the photons of the sun's levels and,
// with local lights, the local family's (N² threads a level, eight by eight a group: each traced, its two landings stored and the nearest
// landing kept a texel; « Next » 7's several passes a barrier each), a UAV barrier, those levels'
// splat (the landings within its tolerance of their texel's nearest, bilinearly into the counts), a barrier, the resolve (N² threads a
// level: the counts into the history, the read's tiles stamped), a barrier; the rows written into `constants` for the paths.
void RtReflections::EncodeCaustics(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,uint64_t completed,uint32_t scroll2,RtReflectConstants& constants,
    const std::function<void(uint32_t,bool)>& local_zone) {
    if(!device || !list || !heap.IsOpen() || !scene || !table || !rows || !regions || !sets || !fogs || !(constants.mode&kRtReflectPt))throw std::invalid_argument("rt caustics input");
    MakeRoot(device);
    const auto make=[&](const void* code,size_t bytes,Microsoft::WRL::ComPtr<ID3D12PipelineState>& pipeline,const char* what){if(pipeline)return;
        D3D12_COMPUTE_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root_.Get();pso.CS={code,bytes};Check(Pipelines().Compute(device,pso,pipeline.ReleaseAndGetAddressOf()),what);};
    make(rt_reflect_path_caustics_dxil,sizeof rt_reflect_path_caustics_dxil,caustic_photons_,"rt caustics photons pipeline");
    make(rt_reflect_path_caustics_splat_dxil,sizeof rt_reflect_path_caustics_splat_dxil,caustic_splat_,"rt caustics splat pipeline");
    make(rt_reflect_path_caustics_resolve_dxil,sizeof rt_reflect_path_caustics_resolve_dxil,caustic_resolve_,"rt caustics resolve pipeline");
    constexpr uint64_t texels=uint64_t(kRtCausticTexels)*kRtCausticTexels;
    constexpr uint64_t levels=uint64_t(kRtCausticFamilies)*kRtCausticLevels;   // T8b step 4 Part B: both families' levels
    // T8b step 4's optimisation pass: the landings one block a level (2 x levels x N² float4) and the water heights' photon copies one slice
    // a local level (2 x kRtCausticLevels x N²: the kept heights, then the copies), so that every level's photons run with no barrier between
    // levels; the sixth buffer, a word a level's 8 x 8 slots (the resolve's group), whether one of them holds a flat flux the read can find.
    static constexpr uint32_t strides[6]{4,4,16,16,4,4};
    static constexpr uint64_t counts[6]{2*levels*texels,levels*texels,levels*texels,2*levels*texels,2*kRtCausticLevels*texels,levels*(texels/64)+2*levels*4};   // T8r: the tiles, then the levels' boxes (two sets of four words a level, rt_path.hlsli's CausticBox)
    static constexpr const char* what[6]{"rt caustics counts","rt caustics landings' nearest","rt caustics history","rt caustics landings","rt caustics water heights","rt caustics tiles"};
    for(uint32_t i=0;i<6;++i){
        if(!caustic_[i]){const auto heap_type=HeapOf(D3D12_HEAP_TYPE_DEFAULT);const auto desc=BufferDesc(uint64_t(strides[i])*counts[i],D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
            Check(device->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&desc,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(caustic_[i].ReleaseAndGetAddressOf())),what[i]);
            caustic_cleared_=false;}
        if(caustic_slots_[i]==UINT32_MAX){const uint32_t slot=heap.Allocate(completed);if(slot==BindlessIndices::none)throw std::runtime_error("rt caustics slots");
            D3D12_UNORDERED_ACCESS_VIEW_DESC u{};u.Format=DXGI_FORMAT_UNKNOWN;u.ViewDimension=D3D12_UAV_DIMENSION_BUFFER;u.Buffer.NumElements=static_cast<UINT>(counts[i]);
            u.Buffer.StructureByteStride=strides[i];device->CreateUnorderedAccessView(caustic_[i].Get(),nullptr,&u,heap.Cpu(slot));caustic_slots_[i]=slot;}}
    // The reference level and each level's place, from the camera and the sun (toward it) of this frame, in double (RtCausticPlaceOf); a sun
    // under 20 degrees (the photons and the read refuse it) places the maps by the camera's x and z (the step review's L2: no q from a
    // grazing sun, whose 1 / sun.y could leave int32's range).
    const std::array<float,3> sun{constants.sun[0],constants.sun[1],constants.sun[2]};
    // T8b step 4 (its design review's L2): after a gap over a quarter second since the last encoded frame (the skip with no water, a
    // hitch, a load) or a clock gone back, the history cleared (no old pattern blended for a frame; RtCausticWeight's floor alone kept 0.7 %).
    if(RtCausticGap(caustic_time_,constants.time))caustic_cleared_=false;
    const float level=RtCausticLevel(constants.position[1]);
    // T8b step 4 Part B: the local family's photons on a frame with local lights (frame.lights, the list's; none: its read 1, its casts skipped)
    const bool local=constants.lights>0 && lights;
    const std::array<double,2> q=sun[1]>kRtCausticSunLow?RtCausticQ({constants.position[0],constants.position[1],constants.position[2]},sun,level):
        std::array<double,2>{constants.position[0],constants.position[2]};
    constants.caustics={caustic_slots_[0],caustic_slots_[1],caustic_slots_[2],caustic_slots_[3]};
    const uint32_t photons=std::clamp(rt_path_caustics_photons.load(std::memory_order_relaxed),1u,kRtCausticPhotonsMost);
    constants.caustic_grid={kRtCausticTexels,kRtCausticLevels,photons<<24,scroll2};   // the photons a texel a frame for the read (bits 24 up)
    constants.caustic_shape={kRtCausticTexel,level,rt_path_caustics_witness.load(std::memory_order_relaxed)?-kRtCausticMost:kRtCausticMost,   // a negative ceiling: the control
        RtCausticWeight(caustic_time_<0.f?-1.f:constants.time-caustic_time_)};caustic_time_=constants.time;   // the history by time (the first frame none)
    // The photons' offset in a texel this frame: the R2 sequence (one offset a pass for every photon of the pass: a regular grid).
    // « Next » 7 (rt-path-caustics-photons-4.flag, a bounded run's test tool): `photons` passes a level a frame, pass i the sequence's term
    // (n - 1) photons + i + 1 (one photon: the frame's n, as before) and its own sun jitter (caustic_grid.z's bits 16 to 23: the photons' salt).
    // With more than one, every pass cast first for the nearest landings alone, then each cast again (the same seeds: the same landings, the
    // nearest unchanged) and splatted, so that every splat filters against the nearest of all the passes (the step review's M3 of 988a5bce4).
    // the tiles' stamp (caustic_local.w) wrapped: the tiles cleared with the maps (the step review's L3); T8r (its third step review's L1): the count stepped once more, so that the
    // stamp goes 0xFFFFFFFF, 1 (the clear), 2, never 1 twice (the tiles' stamp and the boxes' parity, CausticBox, each a new frame's); T8u (RESULT-16's L3): RtCausticStamp (rt_scene.h), unit-tested
    const RtCausticStampStep stamp_step=RtCausticStamp(caustic_frames_);caustic_frames_=stamp_step.counter;const uint64_t n=stamp_step.counter;
    if(stamp_step.cleared)caustic_cleared_=false;
    const auto r2=[&](uint64_t m,double a){const double v=0.5+double(m%1000003)*a;return static_cast<float>(v-std::floor(v));};
    const auto term=[&](uint32_t i){return (n-1)*photons+i+1;};
    constants.caustic_view={r2(term(0),0.7548776662466927),r2(term(0),0.5698402909980532),static_cast<float>(q[0]),static_cast<float>(q[1])};
    // Each level's place: the sun's family about the camera's q (RtCausticQ), the local family's about its x and z (the vertical's q).
    const std::array<double,2> up{constants.position[0],constants.position[2]};
    for(uint32_t k=0;k<levels;++k){const auto place=RtCausticPlaceOf(k<kRtCausticLevels?q:up,k%kRtCausticLevels);
        constants.caustic_centre[k/2][2*(k%2)]=place.centre[0];constants.caustic_centre[k/2][2*(k%2)+1]=place.centre[1];
        constants.caustic_origin[k/2][2*(k%2)]=place.origin[0];constants.caustic_origin[k/2][2*(k%2)+1]=place.origin[1];}
    // T8s (the final review's M4): the sun's family cast only where the frame has a sun (kRtReflectSun) over the cut-off the photons and the read already refuse (sun[1] above kRtCausticSunLow: the photons' own
    // `sun.y > RT_CAUSTIC_SUN_LOW` test, so a frame under it cast no sun photon but still dispatched every thread of the family's four levels, each returning at its first line); else the casts start at the local family's
    // levels, or none are dispatched (no photon, no splat) when the local family does not run either. The resolve still runs every frame (the history decays), the read's own cut-off (CausticRead) unchanged.
    const bool sun_cast=(constants.mode&kRtReflectSun) && sun[1]>kRtCausticSunLow;
    // z: bit 0 the local family ran, bit 1 (rt-path-caustics-local-low.flag, with bit 0) its lowered elevation cut, bit 2 (T8s) the sun's family skipped this frame (rt_path_caustics_sun_skipped_); w: the read's tiles' stamp (the frame's count)
    constants.caustic_local={caustic_slots_[4],caustic_slots_[5],(local?1u:0u)|((local && rt_path_caustics_local_low.load(std::memory_order_relaxed))?2u:0u)|(sun_cast?0u:4u),stamp_step.stamp};
    const auto barrier=[&]{D3D12_RESOURCE_BARRIER uav[6]{};for(uint32_t i=0;i<6;++i){uav[i].Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;uav[i].UAV.pResource=caustic_[i].Get();}list->ResourceBarrier(6,uav);};
    constexpr uint32_t groups=kRtCausticTexels/8;
    if(!caustic_cleared_){RtReflectConstants clear=constants;clear.caustic_shape[3]=-1.f;Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,clear,true);
        list->SetPipelineState(caustic_resolve_.Get());list->Dispatch(groups,groups,static_cast<UINT>(levels));barrier();caustic_cleared_=true;}
    // The optimisation pass: each level's photons write their own landings, nearest and water copies, so one pass's levels follow each other
    // with no barrier (the GPU overlaps them), then one barrier, every level's splat, one barrier. Several passes (« Next » 7's tool) keep a
    // barrier between passes (a pass rewrites its levels' landings). `local_zone` brackets the local family's photon dispatches of the first
    // splatted pass (a zone is timed once a frame), not their splat; with no barrier before them its time may overlap the sun's levels', or its
    // timestamps serialise them (the driver's; rt-gpu-measure's diagnostic alone).
    const uint32_t cast_levels=local?uint32_t(levels):kRtCausticLevels;   // Part B: the local family's levels with local lights alone
    const uint32_t cast_first=sun_cast?0u:kRtCausticLevels;   // T8s: the sun's family's levels skipped without a sun over the cut-off (cast_first >= cast_levels: nothing cast)
    const auto photon_pass=[&](uint32_t i,bool zone){
        for(uint32_t k=cast_first;k<cast_levels;++k){if(zone && k==kRtCausticLevels && local_zone)local_zone(0,true);
            RtReflectConstants pass=constants;pass.caustic_grid[2]=k|(i<<16);pass.caustic_view[0]=r2(term(i),0.7548776662466927);pass.caustic_view[1]=r2(term(i),0.5698402909980532);
            Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,pass,true);
            list->SetPipelineState(caustic_photons_.Get());list->Dispatch(groups,groups,1);}
        if(zone && local && local_zone)local_zone(0,false);
        barrier();};
    const auto splat_pass=[&](bool zone){if(zone && local_zone)local_zone(1,true);   // T8r: the splat's zone (the first splatted pass)
        for(uint32_t k=cast_first;k<cast_levels;++k){RtReflectConstants pass=constants;pass.caustic_grid[2]=k|256u;
            Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,pass,true);
            list->SetPipelineState(caustic_splat_.Get());list->Dispatch(groups,groups,1);}
        barrier();
        if(zone && local_zone)local_zone(1,false);};   // after the barrier, as rt_path_caustics' end (the step review's L5)
    if(cast_first<cast_levels){
        if(photons>1)for(uint32_t i=0;i<photons;++i)photon_pass(i,false);
        for(uint32_t i=0;i<photons;++i){photon_pass(i,true);splat_pass(i==0);}}
    // Both families' levels resolved every frame (a family not cast this frame decays toward no flux, its read then 1 once under the floor)
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants,true);
    if(local_zone)local_zone(2,true);   // T8r: the resolve's zone
    list->SetPipelineState(caustic_resolve_.Get());list->Dispatch(groups,groups,static_cast<UINT>(levels));
    barrier();
    if(local_zone)local_zone(2,false);
}
void RtReflections::EncodePathCompose(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,RtReflectConstants constants,const D3D12_CPU_DESCRIPTOR_HANDLE (&rtvs)[2]) {
    if(!device || !list || !heap.IsOpen() || !regions || !sets || !fogs || !rtvs[0].ptr || !rtvs[1].ptr || !path_readable_ || !PathReady(constants.width,constants.height))
        throw std::invalid_argument("rt path compose input");
    auto* const pipeline=Make(device,17);
    constants.path[1]={path_slots_[3],path_slots_[4],path_slots_[5],0};
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(2,rtvs,FALSE,nullptr);list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
    PathBarrier(list,false);
}
// I-0149 T4a: path_water's draw (EncodePathWater's comment, rt_scene.h). No target, no stencil: its UAV alone, every pixel.
bool RtReflections::EncodePathWater(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,const RtReflectConstants& constants,bool ser,bool identity) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !regions || !sets || !fogs || !scene || !table || !rows ||
       constants.path[0][0]==UINT32_MAX || constants.path[0][1]==UINT32_MAX || constants.depth==UINT32_MAX)throw std::invalid_argument("rt path water input");   // T8t (its step review's H1): both levels' (kRtReflectPt the integrator's frames, ArmRtWaterLevel's without it)
    // T8r's optimisation pass: path_water_ser (the same texels, reordered; rt_path.hlsli) on the frames SER is on once its state object is made (MakePath), through the compute root (its UAV and
    // C1's read as the draw's: the caller's barriers unchanged), the draw elsewhere; a list that cannot take DispatchRays draws (EncodePath's own fallback).
    ComPtr<ID3D12GraphicsCommandList4> list4;
    if(ser && path_water_ser_state_ && path_water_ser_table_ && FAILED(list->QueryInterface(IID_PPV_ARGS(&list4))))list4.Reset();
    if(list4){Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants,true);list4->SetPipelineState1(path_water_ser_state_.Get());
        D3D12_DISPATCH_RAYS_DESC rays{};rays.RayGenerationShaderRecord={path_water_ser_table_->GetGPUVirtualAddress(),D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES};
        rays.Width=constants.width;rays.Height=constants.height;rays.Depth=1;list4->DispatchRays(&rays);path_water_dispatches_.fetch_add(1,std::memory_order_relaxed);return true;}
    auto* const pipeline=Make(device,identity && !ser?25:21);
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(0,nullptr,FALSE,nullptr);list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);return false;
}
// T8s's `under` pass (formerly rt-path-water-under.flag): path_water_under's draw (EncodePathWaterUnder's comment, rt_scene.h). The lit HDR's RTV (`rtv`) alone, no blend, no depth or stencil, every pixel.
void RtReflections::EncodePathWaterUnder(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,const RtReflectConstants& constants,D3D12_CPU_DESCRIPTOR_HANDLE rtv) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !regions || !sets || !fogs || !scene || !table || !rows || !rtv.ptr ||
       constants.path[0][0]==UINT32_MAX)throw std::invalid_argument("rt path water under input");   // T8t: both levels' (path_water's rule above)
    auto* const pipeline=Make(device,24);
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(1,&rtv,FALSE,nullptr);list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
}
// I-0149 T4b: path_glass's draw (EncodePathGlass's comment, rt_scene.h). No target, no stencil: its UAV alone, every pixel.
void RtReflections::EncodePathGlass(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,const RtReflectConstants& constants) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !regions || !sets || !fogs || !scene || !table || !rows ||
       constants.path[0][1]==UINT32_MAX || constants.depth==UINT32_MAX || !(constants.mode&kRtReflectPt))throw std::invalid_argument("rt path glass input");
    auto* const pipeline=Make(device,22);
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(0,nullptr,FALSE,nullptr);list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
}
// I-0149 T4c: path_crystal's draw (EncodePathCrystal's comment, rt_scene.h). No target, no stencil: its UAV alone, every pixel.
void RtReflections::EncodePathCrystal(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    D3D12_GPU_VIRTUAL_ADDRESS scene,D3D12_GPU_VIRTUAL_ADDRESS table,D3D12_GPU_VIRTUAL_ADDRESS rows,D3D12_GPU_VIRTUAL_ADDRESS lights,
    D3D12_GPU_VIRTUAL_ADDRESS regions,D3D12_GPU_VIRTUAL_ADDRESS sets,D3D12_GPU_VIRTUAL_ADDRESS fogs,const RtReflectConstants& constants) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !regions || !sets || !fogs || !scene || !table || !rows ||
       constants.path[0][0]==UINT32_MAX || constants.path[0][1]==UINT32_MAX || constants.depth==UINT32_MAX || !(constants.mode&kRtReflectPt))throw std::invalid_argument("rt path crystal input");
    auto* const pipeline=Make(device,23);
    Bind(list,heap,upload,scene,table,rows,lights,regions,sets,fogs,constants);
    list->OMSetRenderTargets(0,nullptr,FALSE,nullptr);list->SetPipelineState(pipeline);list->DrawInstanced(3,1,0,0);
}
void RrGuides::Encode(ID3D12Device* device,ID3D12GraphicsCommandList* list,BindlessHeap& heap,const std::function<UploadArena::Range(uint64_t)>& upload,
    const RrGuidesConstants& constants,const D3D12_CPU_DESCRIPTOR_HANDLE rtvs[3]) {
    if(!device || !list || !heap.IsOpen() || !constants.width || !constants.height || !rtvs[0].ptr || !rtvs[1].ptr || !rtvs[2].ptr)
        throw std::invalid_argument("rr guides input");
    if(!pipeline_){
        Check(Pipelines().Root(device,rr_guides_guide_dxil,sizeof rr_guides_guide_dxil,root_.ReleaseAndGetAddressOf()),"rr guides root");
        // Written, not blended: every channel of the three targets; no depth or stencil.
        D3D12_GRAPHICS_PIPELINE_STATE_DESC pso{};pso.pRootSignature=root_.Get();
        pso.VS={rr_guides_vs_dxil,sizeof rr_guides_vs_dxil};pso.PS={rr_guides_guide_dxil,sizeof rr_guides_guide_dxil};
        for(auto& target:pso.BlendState.RenderTarget){target.LogicOp=D3D12_LOGIC_OP_NOOP;target.RenderTargetWriteMask=D3D12_COLOR_WRITE_ENABLE_ALL;
            target.SrcBlend=target.SrcBlendAlpha=D3D12_BLEND_ONE;target.DestBlend=target.DestBlendAlpha=D3D12_BLEND_ZERO;target.BlendOp=target.BlendOpAlpha=D3D12_BLEND_OP_ADD;}
        pso.SampleMask=UINT_MAX;pso.RasterizerState.FillMode=D3D12_FILL_MODE_SOLID;pso.RasterizerState.CullMode=D3D12_CULL_MODE_NONE;
        pso.RasterizerState.DepthClipEnable=TRUE;pso.PrimitiveTopologyType=D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;pso.SampleDesc.Count=1;
        pso.NumRenderTargets=3;for(uint32_t i=0;i<3;++i)pso.RTVFormats[i]=kRrGuideFormats[i];
        pso.DepthStencilState.DepthEnable=FALSE;pso.DepthStencilState.DepthWriteMask=D3D12_DEPTH_WRITE_MASK_ZERO;
        Check(Pipelines().Graphics(device,pso,pipeline_.ReleaseAndGetAddressOf()),"rr guides pipeline");}
    const auto block=upload(256);std::memcpy(block.cpu,&constants,sizeof constants);
    ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);
    list->SetGraphicsRootSignature(root_.Get());list->SetGraphicsRootConstantBufferView(0,block.gpu);
    list->OMSetRenderTargets(3,rtvs,FALSE,nullptr);
    list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);list->IASetVertexBuffers(0,0,nullptr);list->IASetIndexBuffer(nullptr);
    list->SetPipelineState(pipeline_.Get());list->DrawInstanced(3,1,0,0);
}

}
