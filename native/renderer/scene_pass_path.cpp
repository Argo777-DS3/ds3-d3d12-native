// I-0149 T1 (workstream 12.3, lane B; DESIGN §4): the PT level's path integrator in the scene renderer. Its passes live here; the
// lighting (scene_pass_lighting.cpp, lane A's) calls them through one-line hooks: the paths in trace_hit's place (EncodeRtReflections),
// the sun's pass skipped, the compose inside the local lights' pass in `pt`'s place (EncodeRtLights), the GI's passes skipped and the
// frame's GI judged by the integrator (the coordinator's agreement, 2026-12-04, on Thomas's delegation).
#include "scene_pass_internal.h"
#include <bit>   // I-0149 T8s: std::bit_cast for the water_surface words

namespace ds3native {
// This frame's integrator: rt_path (armed at startup with the rays, D-0349's default since 2026-12-09), a main-view frame RR denoises
// at the PT level, the rays' heap open, its scratch targets made at the render extent (held by this slot), path_ser's state object on
// SER's frames (the step review's M2: its refusal journalled, the pixel shader then). A failure turns it off for the session (FailRtPath).
// A PT frame it does not draw is drawn as the RT level's (scene_pass_frame.cpp, D-0349: the chain it replaced no longer runs at the PT
// level); each such frame is counted by its reason (the state row's left_*; T1's final review L6, T2's): RR not denoising (the frame is
// the RT level's anyway), no traced sun this frame (the integrator's sun would be traced or missing: it runs only where the traced sun
// serves), GB1.z on the sun (a cutscene's view, D-0330: the composite keeps the baked sun mask, which the integrator does not apply; in
// play the frames whose traced sun drew take none; the RT level there keeps DS3's terms, as DESIGN §4.5's M11 asked for cutscenes;
// I-0144 12.1 suite 12's rt-sun-off-masked.flag, a view whose own sun is off, adds its play frames here, a bounded run's).
bool SceneRenderer::RtPathFrame(const NativeModelFrameInput& input,FrameSlot& slot) {
    if(!rt_path.load(std::memory_order_relaxed) || view_!=&main_view_ || !rt_pt_now_)return false;
    // D-0349's final review M5: the collect's forecast honoured (its forward rows took the fills out, its light sets the built-in sun rule,
    // on that forecast alone): a frame it did not forecast is the RT level's, whatever the renderer's own reasons say (reason 3).
    const int left=!rr_now_?0:!rt_sun_now_?1:!input.mask || !input.mask->sun_unmasked?2:!input.path_forecast?3:-1;
    if(left>=0){rt_path_left_[left].fetch_add(1,std::memory_order_relaxed);return false;}
    if(!rt_reflect.load(std::memory_order_relaxed)){FailRtPath("the reflections' pass off");return false;}
    auto* const heap=rt_heap_.load(std::memory_order_acquire);if(!heap || !heap->IsOpen())return false;
    // The re-review's L-4: path_ser's state object asked at the first SER frame (made off the render thread since T2, taken when ready),
    // its making time journalled by MakePath (the state object alone: the third review's M3).
    const auto take_refusal=[&]{if(auto refused=rt_reflect_pass_.TakePathSerFailure();!refused.empty()){try{const std::lock_guard hold(rt_view_lock_);rt_path_ser_failure_=std::move(refused);}catch(...){}}
        if(auto refused=rt_reflect_pass_.TakePathWaterSerFailure();!refused.empty()){try{const std::lock_guard hold(rt_view_lock_);rt_path_water_ser_failure_=std::move(refused);}catch(...){}}};   // T8r
    try{rt_reflect_pass_.MakePath(gpu_.device.Get(),*heap,RenderWidth(),RenderHeight(),gpu_.CompletedValue(),gpu_.LastSubmitted(),rt_ser_now_);}
    catch(const std::exception& error){take_refusal();FailRtPath(error.what());return false;}   // the re-review's L-2: a refusal before the throw journalled too
    take_refusal();
    rt_reflect_pass_.HoldPath(slot.kept);
    return true;
}
void SceneRenderer::FailRtPath(const char* why) noexcept {
    rt_path.store(false,std::memory_order_relaxed);
    try{const std::lock_guard hold(rt_view_lock_);if(rt_path_failure_.empty())rt_path_failure_=why && *why?why:"unknown";}catch(...){}
}
// In EncodeRtReflections' place on the integrator's frames: SpecularAcc cleared (GXLightDeferredAO then writes no specular ambient:
// the integrator's specular is added with its diffuse after it), the paths into the scratch targets, RR's specular hit distance from
// the specular path's first hit. True when drawn (rt_path_drawn_now_); the sun's pass, `pt` and the GI's passes are skipped on every frame
// it is asked (D-0349: its missed frame too). A frame without its inputs or a failure is counted missed, draws neither the paths nor trace_hit
// (the caller clears the specular) and is judged unserved; a failure also turns the integrator off.
bool SceneRenderer::EncodeRtPath(ID3D12GraphicsCommandList* list,const NativeLightingInput& input) {
    auto* const heap=rt_heap_.load(std::memory_order_acquire);
    if(!rt_lights_now_ || !input.rt_lights || !heap || !heap->IsOpen() || !rt_scene_address_ || !rt_material_table_ || !rt_material_rows_){
        rt_path_missed_.fetch_add(1,std::memory_order_relaxed);rt_gi_mean_frame_=UINT64_MAX;return false;}
    bool drawn=false;
    try{if(input.light.size()<288 || input.fog.empty())throw std::invalid_argument("rt path input");
        auto* device=gpu_.device.Get();
        const auto regions=UploadRtRegions(input,*heap);
        UploadRtLights(*input.rt_lights);
        // The step review's M4 c: the GI's diagnostic bits reach the integrator's rays as they reach the GI's and the specular's.
        RtReflectConstants c=RtMainReflectConstants(input);c.gb2=rt_main_views_[rt_gb2_view];
        c.mode|=(rt_gi_mean_now_?rt_gi_mean_diagnostic_:rt_gi_diagnostic.load(std::memory_order_relaxed))|RtCutsceneHitBits();RtCutsceneSky(c);   // T2's re-review M1 (RtCutsceneSky: I-0144 RESULT-36's test tool): on the bias check's frames the bits its key holds; D-0338's cutscene hits
        // T1's last step review H1: the sun pass's card share for the pixel's sun (PathPixelSun); the medium reference arm's cell sun takes the fog's own (fog_path.w, RtPathMediumRows).
        c.fog_medium[0]=RtSunCardShare(rt_sun_probe.load(std::memory_order_relaxed));
        RtPathMediumRows(c,input);   // I-0149 T7a: the medium on the specular legs (rt-path-medium.flag); the glass's copy below carries it
        // The third review's M4: the share variants (a bounded run's) on the integrator's own paths: the GI's share its diffuse path, the
        // specular ambient's its specular path (the sources' light kept, as today's variants keep the sun's and `pt`'s).
        const uint32_t share=share_variant_off.load(std::memory_order_relaxed);
        // The fourth review's M2: the baked ambient's variant (GB4's in pass 0) takes the bounce out, as it takes the GI's.
        const uint32_t flags=rt_path_flags.load(std::memory_order_relaxed)|((share&kShareRendererNoGi) || baked_ambient_now_ || gi_cycle_off_now_?uint32_t(kRtPathNoBounce):0u)|((share&kShareRendererNoSpecular)?uint32_t(kRtPathNoSpecular):0u);
        // I-0149 T2 (H2): the bias check's accumulation (rt-gi-mean.flag) takes the integrator's light on its frames (PathStore, GiMean); not
        // on the frames whose share variant or the baked ambient's variant takes the bounce or the specular out, which restart it as EncodeRtGi's do (the step
        // review's M1; T7a's medium witness takes both out on purpose, its sums its reading, PathStore's rule for its refused frames);
        // the other variants' bits restart it through RtGiMeanFrame's key (the re-review's M1).
        const bool share_off=(share&(kShareRendererNoGi|kShareRendererNoSpecular)) || baked_ambient_now_ || gi_cycle_off_now_;   // I-0148 « Next » 2, S15 (the step review's L1): the GI cycle's off side as the share bit's, here and in the bounce's flag above (not counted in rt_gi_off_cycle_frames)
        if(rt_gi_mean_now_ && !share_off){c.mean=rt_gi_mean_slot_;c.mode|=kRtReflectGiMean|(rt_gi_mean_restart_?kRtReflectGiMeanRestart:0u);}
        const auto target=CPU(view_->light_rtvs.Get(),rtv_stride_,7);constexpr float empty[4]{};list->ClearRenderTargetView(target,empty,0,nullptr);
        const D3D12_CPU_DESCRIPTOR_HANDLE distance=rr_targets_[4] && rr_rtvs_?CPU(rr_rtvs_.Get(),rtv_stride_,3):D3D12_CPU_DESCRIPTOR_HANDLE{};
        // I-0149 T2: path_mask's stencil test through the read-only depth-stencil view trace_hit takes (EncodeRtReflections').
        const auto read_depth=CPU(view_->dsv.Get(),gpu_.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_DSV),1);
        // I-0149 T8b (D-0359's default since step 4): the photons, their splat and the maps' resolve first, their rows into `c` (the paths', and the glass's copy
        // below); a failure turns the caustics off for the run (rt_path_caustics_failed_), the paths drawn without them. Step 4's skip: a frame with no
        // water slice in its top level (rt_material_water_ 0) encodes none, its `c` keeping no caustics' rows (the read 1: no water, no caustic).
        // I-0149 T8s (DESIGN-T8 « T8s's design review » L6, H2; the final step review's M1): the water's surface words on EVERY integrator frame's constants, before the caustics (the photons and path_water's copy of `c` read the same
        // field): x the slope scale s (kRtWaterSlopeDefault, or its test arms') on the frames the surface is in the world (rt_water_surface_world_, the lighting pass's: the word on, water in the top level, path_water not failed nor refused by rt-path-no-dielectric, no share
        // variant), 1 on every other frame (the way back, a frame the layer or a variant took out: the photons take the unscaled maps), y alpha0, z the rows' VC_TexScroll_2 tail's byte (rt_material_scroll2_,
        // RT_NONE: none; CausticWaterNormal reads it here, never from caustic_grid.w that a skipped or failed caustics frame leaves 0), w the flags: bit 0 the surface in the world (the same predicate: the photons
        // weigh their drawn landings by the entry loss only then; a frame where path_water's own predicate, rt_water_surface_now_, held and its draw then refused is counted surface_refused as ever; EncodeRtPathWater sets it again from its own gate, the clear
        // water's), bit 1 rt-path-water-glint-off.flag. The RT level's frames never reach this function: T8t's RT level's path_water takes the field from ArmRtWaterLevel.
        // The step review of 8e80a67c6's M1 and of 8efe71fe0's M1: the photons follow rt_water_surface_world_ (world data only, neither the eye's height nor the view's drawn water rows);
        // path_water's own bit is set again below from its gate, which follows rt_water_surface_now_ (the water block drops the word off it)
        {const float slope=rt_water_surface_world_?rt_path_water_slope.load(std::memory_order_relaxed):1.f,alpha=rt_path_water_alpha.load(std::memory_order_relaxed);
            c.water_surface={std::bit_cast<uint32_t>(slope),std::bit_cast<uint32_t>(alpha),rt_material_scroll2_,
                (rt_water_surface_world_?kRtWaterSurfaceOn:0u)|(rt_path_water_glint_off.load(std::memory_order_relaxed)?kRtWaterGlintOff:0u)|
                (rt_path_depth_witness.load(std::memory_order_relaxed)?kRtDepthWitness:0u)};}   // I-0149 T8w (rt-path-depth-witness.flag; rt_scene.h's kRtDepthWitness, bit 8)
        // I-0149 T8r: rt-path-water-cost-cycle.flag's cut this frame (rt_scene.h's kRtCostCycleWater; kRtCostCycleOff without the tool)
        const uint32_t cost_cut=rt_cost_cycle.load(std::memory_order_relaxed);
        if(cost_cut<kRtCostCycleSteps)c.water_surface[3]|=kRtCostCycleWater[cost_cut];
        bool caustics_dump=false;   // « Next » 7: this frame's caustics encoded with rt-path-caustics-dump.flag (RecordCausticDump, once the paths read them)
        if((flags&kRtPathCaustics) && !rt_path_caustics_failed_ && rt_material_water_ && cost_cut!=kRtCostCycleCausticsOff){GpuZoneBegin(list,GpuZone::RtPathCaustics);
            try{rt_reflect_pass_.EncodeCaustics(device,list,*heap,[&](uint64_t bytes){return frame_uploads_.Allocate(device,bytes,UploadArena::alignment,false);},
                    rt_scene_address_,rt_material_table_,rt_material_rows_,rt_lights_uploaded_.lights,regions,native_light_constants_[2],native_light_constants_[3],gpu_.CompletedValue(),rt_material_scroll2_,c,
                    [&](uint32_t part,bool begin){   // T8r: the zones inside the caustics (0 the local family's photons, 1 the splat, 2 the resolve: EncodeCaustics' comment)
                        const GpuZone zone=part==0?GpuZone::RtPathCausticsLocal:part==1?GpuZone::RtPathCausticsSplat:GpuZone::RtPathCausticsResolve;
                        if(begin)GpuZoneBegin(list,zone);else GpuZoneEnd(list,zone);});
                GpuZoneEnd(list,GpuZone::RtPathCaustics);rt_path_caustics_frames_.fetch_add(1,std::memory_order_relaxed);
                if(cost_cut==kRtCostCycleReadOff)c.caustic_grid[0]=0;   // T8r's cut 1 (kRtCostCycleReadOff): the photons cast, the maps not read (CausticRead's and CausticReadLocal's first test)
                // caustic_local.z's bit 1 is set only with the local family's bit 0 (EncodeCaustics): the frames the local family ran with the lowered cut
                if(c.caustic_local[2]&2u)rt_path_caustics_local_low_frames_.fetch_add(1,std::memory_order_relaxed);
                if(c.caustic_local[2]&4u)rt_path_caustics_sun_skipped_.fetch_add(1,std::memory_order_relaxed);   // T8s (the final review's M4): the sun's family not cast (no sun, or under the cut-off)
                caustics_dump=rt_path_caustics_dump.load(std::memory_order_relaxed);}
            catch(const std::exception& error){GpuZoneCancel(GpuZone::RtPathCaustics);GpuZoneCancel(GpuZone::RtPathCausticsLocal);GpuZoneCancel(GpuZone::RtPathCausticsSplat);GpuZoneCancel(GpuZone::RtPathCausticsResolve);rt_path_caustics_failed_=true;c.caustics={};c.caustic_grid={};   // step 3: N 0, the read off
                try{const std::lock_guard hold(rt_view_lock_);if(rt_path_caustics_failure_.empty())rt_path_caustics_failure_=*error.what()?error.what():"unknown";}catch(...){}}}
        else if((flags&kRtPathCaustics) && !rt_path_caustics_failed_ && cost_cut!=kRtCostCycleCausticsOff)rt_path_caustics_skipped_.fetch_add(1,std::memory_order_relaxed);   // T8r: a cut's frame is no world skip (the step review's L3)
        rt_reflect_pass_.EncodePath(device,list,*heap,[&](uint64_t bytes){return frame_uploads_.Allocate(device,bytes,UploadArena::alignment,false);},
            rt_scene_address_,rt_material_table_,rt_material_rows_,rt_lights_uploaded_.lights,regions,native_light_constants_[2],native_light_constants_[3],c,
            flags,distance,read_depth,rt_ser_now_);
        SerFailed();   // a reordered dispatch that could not be prepared turns SER off (the pixel shader drew this frame's paths)
        drawn=true;rr_hit_written_=distance.ptr!=0;
        if(caustics_dump){rt_path_caustics_now_=true;rt_path_caustics_c_=c;}   // the step review's L9: only a frame whose paths were encoded is dumped
        // I-0149 (path_ser's hang, rt-path-probe.flag): the inputs of the frame whose dispatch carried the probe into its ring (ExitNative logs it):
        // the extent, the flags, the lights, their tiles, the grid's cells and its fullest cell's count (LightCell's loop), the collect's instances.
        if(rt_path_probe.load(std::memory_order_relaxed)){const uint64_t serial=RtPathProbeSerial();
            if(serial && serial!=rt_path_probe_noted_ && serial==rt_reflect_pass_.PathDispatches()){rt_path_probe_noted_=serial;const RtLightList& listed=*input.rt_lights;
                RtPathProbeFrame f{serial,c.width,c.height,flags,uint32_t(listed.lights.size()),uint32_t(listed.tiles.size()),0,0,rt_path_probe_instances.load(std::memory_order_relaxed)};
                if(listed.grid.size()>=8){f.cells=listed.grid[7];for(size_t i=8;i+1<listed.grid.size() && i<8+2*size_t(f.cells);i+=2)f.cell_most=std::max(f.cell_most,listed.grid[i+1]);}
                RtPathProbeNote(f);}}
        // I-0149 T4a: the water's refraction later in this frame (EncodeRtPathWater) on the integrator's own constants and buffers (the
        // regions and the light list uploaded for this frame), its flags; not the bias check's accumulation (the water's texels are not its pixels).
        // T4a's step review L2: not on a share variant's or the baked ambient's frame (PathArrive reads neither bit: the bounce would stay):
        // DS3's C1 there, the frame counted missed.
        if(rt_path_water_now_ && !share_off){rt_path_water_c_=c;rt_path_water_c_.mode&=~uint32_t(kRtReflectGiMean|kRtReflectGiMeanRestart);rt_path_water_c_.path[0][3]=flags;
            rt_path_water_regions_=regions;rt_path_water_lights_=rt_lights_uploaded_.lights;rt_path_water_armed_=true;}
        // I-0149 T4b: the glass's reflection, the same way (its frame cleared instead where not armed).
        if(rt_path_glass_now_ && !share_off){rt_path_glass_c_=c;rt_path_glass_c_.mode&=~uint32_t(kRtReflectGiMean|kRtReflectGiMeanRestart);rt_path_glass_c_.path[0][3]=flags;
            rt_path_glass_regions_=regions;rt_path_glass_lights_=rt_lights_uploaded_.lights;rt_path_glass_armed_=true;}
        // I-0149 T4c: the crystals' refraction, the same way (its frame keeps the copy where not armed).
        if(rt_path_crystal_now_ && !share_off){rt_path_crystal_c_=c;rt_path_crystal_c_.mode&=~uint32_t(kRtReflectGiMean|kRtReflectGiMeanRestart);rt_path_crystal_c_.path[0][3]=flags;
            rt_path_crystal_regions_=regions;rt_path_crystal_lights_=rt_lights_uploaded_.lights;rt_path_crystal_armed_=true;}
        // The GI's passes do not run on this frame; the bias check goes on with the integrator's light (T2, H2: RtGiMeanFrame restarts it
        // when the estimator changes).
        if(share_off)rt_gi_mean_frame_=UINT64_MAX;
    }catch(const std::exception& error){FailRtPath(error.what());rt_path_missed_.fetch_add(1,std::memory_order_relaxed);rt_gi_mean_frame_=UINT64_MAX;}
    ID3D12DescriptorHeap* heaps[]{view_->light_views.Get()};list->SetDescriptorHeaps(1,heaps);
    rt_path_drawn_now_=drawn;
    return drawn;
}
// The frame's judge (the GI's served, T1's re-review M-A): drawn and composed. A frame whose paths were drawn but whose compose did not
// run (the local lights' pass refused or turned off) has neither the integrator's light nor the sun's pass and `pt`: counted missed,
// judged unserved (cause 4).
bool SceneRenderer::RtPathServed() noexcept {
    if(!RtPathDrawn())return false;
    if(!rt_reflect_pass_.PathReadable())return true;
    rt_path_missed_.fetch_add(1,std::memory_order_relaxed);rt_gi_mean_frame_=UINT64_MAX;return false;
}
// Inside the local lights' pass (its targets 0 and 1 render targets, after GXLightDeferredAO), in `pt`'s place: the paths' light
// added. A failure is counted missed, turns the integrator off and leaves the frame without its direct and indirect light: the GI's
// passes do not run on an asked frame (its plan), so the frame is judged unserved (gi_served false). Its pipeline is made by MakePath
// before the frame commits, so only an encode failure gets here. The caller sets the lighting's root and bindings again.
bool SceneRenderer::EncodeRtPathCompose(ID3D12GraphicsCommandList* list,const NativeLightingInput& input) {
    auto* const heap=rt_heap_.load(std::memory_order_acquire);
    try{if(!heap || !heap->IsOpen())throw std::runtime_error("rt path compose heap");
        auto* device=gpu_.device.Get();
        const auto regions=UploadRtRegions(input,*heap);
        const RtReflectConstants c=RtMainReflectConstants(input);
        const D3D12_CPU_DESCRIPTOR_HANDLE accumulation[2]{CPU(view_->light_rtvs.Get(),rtv_stride_,0),CPU(view_->light_rtvs.Get(),rtv_stride_,1)};
        rt_reflect_pass_.EncodePathCompose(device,list,*heap,[&](uint64_t bytes){return frame_uploads_.Allocate(device,bytes,UploadArena::alignment,false);},
            rt_scene_address_,rt_material_table_,rt_material_rows_,rt_lights_uploaded_.lights,regions,native_light_constants_[2],native_light_constants_[3],c,accumulation);
        rt_path_frames_.fetch_add(1,std::memory_order_relaxed);
        return true;}
    catch(const std::exception& error){FailRtPath(error.what());rt_path_missed_.fetch_add(1,std::memory_order_relaxed);rt_path_drawn_now_=false;rt_gi_mean_frame_=UINT64_MAX;}
    return false;
}
// I-0149 T4a (DESIGN §5.1 item 1 as its review amended it): the water's refraction t55 on the integrator's frames (and T8t's RT level's). Latched before the plan
// key (bit 37): the integrator this frame (rt_path_now_) or T8t's RT level's frame with the new water (rt_water_level_now_), the frame's water rows with C1 and t56 (water_frame: WatDpt or the surface rows,
// t56 at the G-buffer's size, C1 at the render extent), a surface row (the refraction is the surface's read) and a WatDpt row (its alpha 0 the mask), the dielectrics not taken
// off (rt-path-no-dielectric.flag), the layer not failed; its pipeline (kind 21), its output (C1's format and extent, UNORDERED_ACCESS at rest)
// and its three slots made (the output's UAV; C1's and t56's SRVs, made anew when their resource is another), all held by this slot. A
// failure here turns the layer off for the session (FailRtPathWater), never the integrator.
bool SceneRenderer::RtPathWaterFrame(const NativeModelFrameInput& input,bool water_frame,ID3D12Resource* copy,FrameSlot& slot) {
    rt_path_water_now_=false;rt_path_water_armed_=false;rt_path_water_ser_now_=false;rt_path_water_ser_depth_=nullptr;rt_path_water_identity_asked_=false;rt_path_water_identity_now_=false;   // T8r: the last frame restored t56 at its present (a faulted frame ends the renderer)
    if(!(rt_path_now_ || rt_water_level_now_) || !water_frame || input.water_draws.empty() || input.water_depth_draws.empty() || !input.water_depth_copy || rt_path_water_failed_ ||   // the step review's L1: WatDpt's rows write the mask
       (rt_path_flags.load(std::memory_order_relaxed)&kRtPathNoDielectric))return false;
    auto* const heap=rt_heap_.load(std::memory_order_acquire);if(!heap || !heap->IsOpen())return false;
    try{if(!copy)throw std::runtime_error("rt path water: no scene copy");
        const auto d=copy->GetDesc();auto* const device=gpu_.device.Get();
        if(d.Width!=RenderWidth() || d.Height!=RenderHeight() || d.Dimension!=D3D12_RESOURCE_DIMENSION_TEXTURE2D)throw std::runtime_error("rt path water: the scene copy's extent");
        rt_reflect_pass_.MakePathWater(device);
        if(rt_path_water_words.load(std::memory_order_relaxed)&kRtWaterSurface)rt_reflect_pass_.MakePathWaterUnder(device);   // T8s: the `under` pass's pipeline (the surface's default; once rt-path-water-under.flag's), made before the frame commits (a failure turns the layer off, as path_water's)
        const auto release=[&](uint32_t& s){if(s!=BindlessIndices::none){heap->Release(s,gpu_.LastSubmitted());s=BindlessIndices::none;}};
        const auto allocate=[&]{const uint32_t made=heap->Allocate(gpu_.CompletedValue());if(made==BindlessIndices::none)throw std::runtime_error("rt path water slots");return made;};
        // The output: C1's format and extent, a typed UAV store checked.
        const auto out=rt_path_water_target_?rt_path_water_target_->GetDesc():D3D12_RESOURCE_DESC{};
        if(!rt_path_water_target_ || out.Width!=d.Width || out.Height!=d.Height || out.Format!=d.Format || rt_path_water_slots_[0]==BindlessIndices::none){
            D3D12_FEATURE_DATA_FORMAT_SUPPORT support{d.Format};
            if(FAILED(device->CheckFeatureSupport(D3D12_FEATURE_FORMAT_SUPPORT,&support,sizeof support)) || !(support.Support2&D3D12_FORMAT_SUPPORT2_UAV_TYPED_STORE))
                throw std::runtime_error("rt path water target format");
            const auto heap_type=Heap(D3D12_HEAP_TYPE_DEFAULT);const auto image=Image(uint32_t(d.Width),d.Height,1,d.Format,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
            ComPtr<ID3D12Resource> made;Check(CountedResource(device)->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&image,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,nullptr,IID_PPV_ARGS(&made)),"rt path water target");
            const uint32_t view=allocate();
            D3D12_UNORDERED_ACCESS_VIEW_DESC u{};u.Format=d.Format;u.ViewDimension=D3D12_UAV_DIMENSION_TEXTURE2D;device->CreateUnorderedAccessView(made.Get(),nullptr,&u,heap->Cpu(view));
            if(rt_path_water_target_)slot.kept.push_back(HoldResource(rt_path_water_target_.Get()));
            release(rt_path_water_slots_[0]);rt_path_water_target_=made;rt_path_water_slots_[0]=view;}
        // C1's and t56's views, made when their resource is another (held here, so that a freed address cannot come back as another object).
        const auto view_of=[&](ID3D12Resource* r,DXGI_FORMAT format,ComPtr<ID3D12Resource>& member,uint32_t& s){
            if(member.Get()==r && s!=BindlessIndices::none)return;
            const uint32_t view=allocate();
            D3D12_SHADER_RESOURCE_VIEW_DESC v{};v.Format=format;v.ViewDimension=D3D12_SRV_DIMENSION_TEXTURE2D;v.Shader4ComponentMapping=D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
            v.Texture2D.MipLevels=1;device->CreateShaderResourceView(r,&v,heap->Cpu(view));
            release(s);member=r;s=view;};
        view_of(copy,d.Format,rt_path_water_source_,rt_path_water_slots_[1]);
        view_of(input.water_depth_copy.Get(),DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS,rt_path_water_depth_,rt_path_water_slots_[2]);
        for(auto* r:{rt_path_water_target_.Get(),copy,input.water_depth_copy.Get()})slot.kept.push_back(HoldResource(r));
        rt_path_water_now_=true;
        // T8r's optimisation pass (its step review's H1): path_water through SER this frame (the plan key's second word, bit 1), so that C1 and t56 are read in kSerReadState
        // (ray generation, a non-pixel stage), as R11b's lighting phase holds the G-buffer (its H1); decided once here, before the key, and never changed in the frame: set only where
        // rt_path_water_now_ is set true, and held to the frame's end, also on a frame whose draw is later not armed or throws (the states then taken all the same, no dispatch:
        // the third step review's L2; FailRtPathWater clears rt_path_water_now_ alone, nothing reading this flag after EncodeRtPathWater).
        rt_path_water_ser_now_=rt_ser_now_ && rt_reflect_pass_.PathWaterSerReady();
        // T8r's final review M1 (rt-path-water-identity.flag: the caller's rt_path_water_identity_file_, a world picture's frame): on a frame through SER, the identity's two targets
        // (the output's extent, R16G16B16A16_FLOAT: the HDR's, a typed UAV load) made or kept, held by this slot; EncodeRtPathWater's second draw fills them, the frame's end reads them
        // back (RecordPixels). A target or a slot that cannot be made drops the tool for the run (its text), never the frame or the layer.
        if(rt_path_water_ser_now_ && !rt_path_water_identity_file_.empty() && rt_path_water_identity_dumps_<kRtWaterIdentityMost && !rt_path_water_identity_stopped_){
            try{if(d.Format!=DXGI_FORMAT_R16G16B16A16_FLOAT)throw std::runtime_error("rt path water identity: the scene copy is not R16G16B16A16_FLOAT");
                rt_reflect_pass_.MakePathWaterIdentity(device);   // kind 25, before the frame commits
                D3D12_FEATURE_DATA_FORMAT_SUPPORT support{d.Format};   // the output's typed UAV load (the pixel shader reads path_water_ser's texel)
                if(FAILED(device->CheckFeatureSupport(D3D12_FEATURE_FORMAT_SUPPORT,&support,sizeof support)) || !(support.Support2&D3D12_FORMAT_SUPPORT2_UAV_TYPED_LOAD))
                    throw std::runtime_error("rt path water identity: no typed UAV load of the output's format");
                for(int k=0;k<2;++k){auto& target=rt_path_water_identity_[k];const auto t=target?target->GetDesc():D3D12_RESOURCE_DESC{};
                    if(target && t.Width==d.Width && t.Height==d.Height && rt_path_water_identity_slots_[k]!=BindlessIndices::none)continue;
                    const auto heap_type=Heap(D3D12_HEAP_TYPE_DEFAULT);const auto image=Image(uint32_t(d.Width),d.Height,1,d.Format,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
                    ComPtr<ID3D12Resource> made;Check(CountedResource(device)->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&image,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,nullptr,IID_PPV_ARGS(&made)),"rt path water identity target");
                    const uint32_t view=allocate();
                    D3D12_UNORDERED_ACCESS_VIEW_DESC u{};u.Format=d.Format;u.ViewDimension=D3D12_UAV_DIMENSION_TEXTURE2D;device->CreateUnorderedAccessView(made.Get(),nullptr,&u,heap->Cpu(view));
                    if(target)slot.kept.push_back(HoldResource(target.Get()));
                    release(rt_path_water_identity_slots_[k]);target=made;rt_path_water_identity_slots_[k]=view;}
                for(const auto& target:rt_path_water_identity_)slot.kept.push_back(HoldResource(target.Get()));
                rt_path_water_identity_asked_=true;}
            catch(const std::exception& error){rt_path_water_identity_stopped_=true;try{const std::lock_guard hold(rt_view_lock_);if(rt_path_water_identity_refused_.empty())rt_path_water_identity_refused_=error.what();}catch(...){}}}   // its step review's L1: never the layer
        // its second step review's L3: the targets and their slots given back once the tool is done (the cap, a stop); last read by a frame already submitted
        else if(rt_path_water_identity_[0] && (rt_path_water_identity_dumps_>=kRtWaterIdentityMost || rt_path_water_identity_stopped_))
            for(int k=0;k<2;++k){if(rt_path_water_identity_[k])slot.kept.push_back(HoldResource(rt_path_water_identity_[k].Get()));release(rt_path_water_identity_slots_[k]);rt_path_water_identity_[k].Reset();}
    }catch(const std::exception& error){FailRtPathWater(error.what());}
    return rt_path_water_now_;
}
// I-0149 T8t (the CONTRACT as amended 2026-12-14; rt_scene.h's rt_water_level): path_water's constants on an RT-level frame (rt_water_level_now_), in EncodeRtPath's place (which the RT level's frames
// never reach), from the lighting pass before EncodeRtWater and the forward rows (every such frame, the t54 mirror drawn, skipped or absent: its step reviews' M1 and M-a): the main camera's constants of the RT level (RtMainReflectConstants: FillRtReflectFrame's mode without
// kRtReflectPt, so that rt_path.hlsli's PathWaterTexel answers an off-screen or hidden leg by the RT level's one bounce, PathWaterBounce; the camera this frame's, rt_water_level_camera_; the mode's other bits the t54 mirror's, FillRtReflectFrame's alone: no cutscene or GI diagnostic bits, its second step review's M-b), the hits' local lights summed as the old t54 mirror's were
// (kRtReflectLocalCast off: path_water's output has no denoiser of its own, EncodeRtWater's rule), the surface's words (the slope scale, alpha0, the rows' scroll tail, the glints' test tool; its
// bit set by EncodeRtPathWater's own gate; rt-path-water-cost-cycle.flag's cut as EncodeRtPath's: a PT session's tool, refused at startup at the RT level setting, so it reaches the RT level's stray frames inside a PT session alone), of the integrator's flags rt-path-water-half.flag's alone (path[0].w; its second step review's L-c) and no caustics' rows (the photons are the integrator's: the RT level's water has none), the frame's regions and light
// list (none on a frame without the lights' pass: the hits' local lights then unlit). Not on a share variant's, the baked ambient's or the GI cycle's off frame (EncodeRtPath's share_off, T4a's step review L2; its second step review's L-b): DS3's C1 there. A failure leaves the frame unarmed: EncodeRtPathWater then refuses it (DS3's C1, the Fresnel's zero patch alone: surface_refused, as a refused integrator frame), never the session.
void SceneRenderer::ArmRtWaterLevel(const NativeLightingInput& input) {
    rt_path_water_armed_=false;
    if(!rt_water_level_now_ || !rt_path_water_now_ || (share_variant_off.load(std::memory_order_relaxed)&(kShareRendererNoGi|kShareRendererNoSpecular)) || baked_ambient_now_ || gi_cycle_off_now_)return;   // I-0148 « Next » 2, S15 (the step review's M1): the GI cycle's off frames unarmed as the share bit's are
    auto* const heap=rt_heap_.load(std::memory_order_acquire);
    if(!heap || !heap->IsOpen() || input.light.size()<288 || input.fog.empty() || !rt_scene_address_ || !rt_material_table_ || !rt_material_rows_)return;
    try{const auto regions=UploadRtRegions(input,*heap);
        D3D12_GPU_VIRTUAL_ADDRESS lights{};
        if(rt_lights_now_ && input.rt_lights){UploadRtLights(*input.rt_lights);lights=rt_lights_uploaded_.lights;}
        RtReflectConstants c=RtMainReflectConstants(input);
        // its step review's H2: this frame's camera (RtViewCameraOf, latched with rt_water_level_now_), never the lights' (written only on a frame RtLightsFrame takes: stale or zero otherwise)
        {const auto& camera=rt_water_level_camera_;c.right=camera.right;c.up=camera.up;c.forward=camera.forward;c.position=camera.position;c.jitter=camera.jitter;c.width=camera.width;c.height=camera.height;}
        if(!lights){c.lights=0;c.mode&=~uint32_t(kRtReflectLightGrid);}
        c.mode&=~uint32_t(kRtReflectLocalCast);
        c.water_surface={std::bit_cast<uint32_t>(rt_path_water_slope.load(std::memory_order_relaxed)),std::bit_cast<uint32_t>(rt_path_water_alpha.load(std::memory_order_relaxed)),rt_material_scroll2_,
            rt_path_water_glint_off.load(std::memory_order_relaxed)?kRtWaterGlintOff:0u};
        if(const uint32_t cost_cut=rt_cost_cycle.load(std::memory_order_relaxed);cost_cut<kRtCostCycleSteps)c.water_surface[3]|=kRtCostCycleWater[cost_cut];
        c.path[0]={0u,0u,0u,rt_path_flags.load(std::memory_order_relaxed)&kRtPathWaterHalf};
        rt_path_water_c_=c;rt_path_water_regions_=regions;rt_path_water_lights_=lights;rt_path_water_armed_=true;}
    catch(const std::exception&){rt_path_water_armed_=false;}   // the frame refused (counted missed by EncodeRtPathWater), the session kept
}
// T8r (the step review's H1): t56 back to its home state after the frame's last pass on a frame path_water ran through SER (EncodeRtPathWater left it in kSerReadState).
void SceneRenderer::RestoreRtPathWaterSerDepth(ID3D12GraphicsCommandList* list) {
    if(auto* const depth=rt_path_water_ser_depth_){rt_path_water_ser_depth_=nullptr;Transition(list,depth,kSerReadState,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);}}
void SceneRenderer::FailRtPathWater(const char* why) noexcept {
    rt_path_water_failed_=true;rt_path_water_now_=false;
    try{const std::lock_guard hold(rt_view_lock_);if(rt_path_water_failure_.empty())rt_path_water_failure_=why && *why?why:"unknown";}catch(...){}
}
// Between C1's copy (the lit HDR after WatDpt) and the surface rows: path_water writes its output from C1 (an UNORDERED_ACCESS pass reading
// C1 and t56), then the output is copied back into C1 (C1 at rest in PIXEL_SHADER_RESOURCE again, the output in UNORDERED_ACCESS: the
// transitions written here, the graph's when it executes). Both passes are declared whatever happens (the plan key holds them); a frame whose
// paths were not drawn (not armed) or whose draw failed keeps DS3's C1 (the copy skipped), counted missed; a failure turns the layer off.
bool SceneRenderer::EncodeRtPathWater(ID3D12GraphicsCommandList* list,GraphShadow* graph,ID3D12Resource* copy,ID3D12Resource* depth,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor,bool clear,bool surface,ID3D12Resource* hdr,D3D12_CPU_DESCRIPTOR_HANDLE hdr_rtv) {
    auto* const out=rt_path_water_target_.Get();
    // T8s (DESIGN-T8 « T8s's design review » L8): the `under` pass by default whenever the surface word is on (rt_scene.h's kRtWaterSurface; it was rt-path-water-under.flag's test tool), declared when the frame
    // passes the lit HDR (a render target at this point of the water block) and its RTV, drawn only on a frame the surface is traced (`surface`: the word, the clear water and path_water live)
    const bool under_asked=(rt_path_water_words.load(std::memory_order_relaxed)&kRtWaterSurface) && hdr && hdr_rtv.ptr;
    // T8r (the step review's H1): on a frame path_water runs through SER (rt_path_water_ser_now_, the plan key's), C1 and t56 brought to kSerReadState before the pass (the graph's own
    // barrier when it executes), C1 leaving it for the copy-back's COPY_DEST below, t56 held there through the frame's later reads (a read state's superset, the graph's rule) and back
    // to PIXEL_SHADER_RESOURCE, its home, after the frame's last pass (RestoreRtPathWaterSerDepth, the graph's end batch when it executes).
    const bool ser_read=rt_path_water_ser_now_;const auto read=ser_read?kSerReadState:D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    if(ser_read){Transition(list,copy,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,read);Transition(list,depth,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,read);rt_path_water_ser_depth_=depth;}
    if(graph){graph->Pass("rt_path_water",PassKind::Lighting);graph->Use(copy,ResourceAccess::Read,read);
        graph->Use(depth,ResourceAccess::Read,read);graph->Use(out,ResourceAccess::Write,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);}
    GpuZoneBegin(list,GpuZone::RtPathWater);bool drawn=false;RtReflectConstants under_c{};   // under_c: the draw's constants, for the under pass after the copy-back
    try{auto* const heap=rt_heap_.load(std::memory_order_acquire);
        if(!rt_path_water_armed_ || !heap || !heap->IsOpen() || !out || copy!=rt_path_water_source_.Get() || depth!=rt_path_water_depth_.Get())throw std::range_error("rt path water: not armed");
        RtReflectConstants c=rt_path_water_c_;auto* device=gpu_.device.Get();
        const auto d=copy->GetDesc();if(c.width!=d.Width || c.height!=d.Height){if(rt_water_level_now_)throw std::range_error("rt path water: the extent");throw std::runtime_error("rt path water: the extent");}   // T8t (its step review's H2): the RT level's frame refused alone (an extent change), the integrator's rule kept
        // « Next » 7: the clear water's absorption (kRtWaterAbsorb, its scale in bits 8 to 15: rt_scene.h's rt_path_water_absorb_scale)
        // T8s: the surface's bit from this draw's own gate (the clear water's, then the word), over EncodeRtPath's (the photons' copy of it: rt_water_surface_world_; this draw's own follows rt_water_surface_now_, the eye above the plane, through the water block; a frame now_ held true where this draw then refuses is counted surface_refused): the rippled normal's reader takes its
        // scroll tail, its slope scale and the glints' words from c.water_surface, set on every integrator frame, never from the caustics' rows (the design review's H2)
        c.water_surface[3]=(c.water_surface[3]&~kRtWaterSurfaceOn)|(surface?kRtWaterSurfaceOn:0u);
        const uint32_t absorb=(clear?   // the frame's own decision (the step review's L2 of 8266befb7)
            (kRtWaterAbsorb|((std::clamp(rt_path_water_absorb_scale.load(std::memory_order_relaxed),1u,255u))<<8)|(std::min(rt_path_water_inscatter.load(std::memory_order_relaxed),255u)<<kRtWaterInscatterShift)):0u)|   // I-0149 T8y: s_s in bits 16 to 23 (rt_scene.h's kRtWaterInscatterShift), with the clear water alone
            (rt_path_water_miss_witness.load(std::memory_order_relaxed)?kRtWaterMissWitness:0u);   // « Next » 7's measure (rt_scene.h's kRtWaterMissWitness)
        c.path[0]={rt_path_water_slots_[1],rt_path_water_slots_[0],absorb,c.path[0][3]};c.path[1]={0u,0u,0u,0u};
        c.depth=rt_path_water_slots_[2];   // t56: WatDpt writes no depth (the review's M5), the readable copy taken before it holds the opaque depth
        c.plane=rt_water_now_?rt_water_plane_:std::array<float,4>{0.f,1.f,0.f,0.f};   // the water's up (the collect's plane: n = +Y)
        // T4a's step review M2: on a frame fog_apply drew (the traced medium, D-0320), its rows (RtPathFogApplyRows), so that the traced texels
        // are fogged as C1's (path[1].x 1: FogEval at the virtual point); else DS3's forward fog (RtForwardFog), as the composite's.
        RtPathFogApplyRows(c);
        list->RSSetViewports(1,&viewport);list->RSSetScissorRects(1,&scissor);
        const bool rays=rt_reflect_pass_.EncodePathWater(device,list,*heap,[&](uint64_t bytes){return frame_uploads_.Allocate(device,bytes,UploadArena::alignment,false);},
            rt_scene_address_,rt_material_table_,rt_material_rows_,rt_path_water_lights_,rt_path_water_regions_,native_light_constants_[2],native_light_constants_[3],c,ser_read);   // T8r: path_water_ser with SER
        under_c=c;drawn=true;
        // T8r's final review M1 (rt-path-water-identity.flag; RtPathWaterFrame made its two targets and its pipeline for this frame): the pixel shader's identity build (kind 25: the
        // caustics' box off, the two stores) drawn after path_water_ser, the same constants (path[1].x, the traced fog's choice, kept) but path[1].yz the identity's targets (rt_path.hlsli's
        // PathWaterStore: SER's texel, then its own; the output left as path_water_ser wrote it). A failure drops the tool for the run (its text on the native_rt_ser row), never the frame.
        if(rt_path_water_identity_asked_ && rays){   // its second step review's L1: only after rays were dispatched (a list that could not take them drew the pixel shader)
            try{D3D12_RESOURCE_BARRIER uav{};uav.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;uav.UAV.pResource=out;list->ResourceBarrier(1,&uav);   // path_water_ser's writes before the draw's reads
                RtReflectConstants check=c;check.path[1]={c.path[1][0],rt_path_water_identity_slots_[0],rt_path_water_identity_slots_[1],0u};   // path[1].x kept: the traced fog's (its step review's H1)
                rt_reflect_pass_.EncodePathWater(device,list,*heap,[&](uint64_t bytes){return frame_uploads_.Allocate(device,bytes,UploadArena::alignment,false);},
                    rt_scene_address_,rt_material_table_,rt_material_rows_,rt_path_water_lights_,rt_path_water_regions_,native_light_constants_[2],native_light_constants_[3],check,false,true);   // kind 25
                ++rt_path_water_identity_dumps_;rt_path_water_identity_drawn_.fetch_add(1,std::memory_order_relaxed);rt_path_water_identity_now_=true;}
            catch(const std::exception& error){rt_path_water_identity_stopped_=true;try{const std::lock_guard hold(rt_view_lock_);if(rt_path_water_identity_refused_.empty())rt_path_water_identity_refused_=error.what();}catch(...){}}}}
    catch(const std::range_error&){}   // a frame the integrator did not draw: DS3's C1 this frame, the layer kept
    catch(const std::exception& error){FailRtPathWater(error.what());}
    Transition(list,out,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE);
    Transition(list,copy,read,D3D12_RESOURCE_STATE_COPY_DEST);
    if(graph){graph->Pass("rt_path_water_copy",PassKind::Effect);graph->Use(out,ResourceAccess::Read,D3D12_RESOURCE_STATE_COPY_SOURCE);
        graph->Use(copy,ResourceAccess::Write,D3D12_RESOURCE_STATE_COPY_DEST);}
    if(drawn)list->CopyResource(copy,out);
    Transition(list,copy,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    Transition(list,out,D3D12_RESOURCE_STATE_COPY_SOURCE,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    // T8s's `under` pass (kRtWaterSurface; rt_scene.h): right after the copy-back (C1 holds path_water's texels, at rest in PIXEL_SHADER_RESOURCE) and before the surface rows (the
    // caller's next encode), path_water_under writes C1's rgb at the water's pixels (its alpha 0) into the lit HDR (a render target here, scene_pass_frame.cpp's water block: copy_scene left it so),
    // so that the surface's SRC_ALPHA blend over the HDR mixes the refracted bed with itself and not with the straight one. Declared whatever happens, as the passes above (the flag's frames
    // are the plan's); on a frame path_water did not draw (not armed, a failure) C1 is DS3's and nothing is drawn. A failure of the pass turns the layer off (FailRtPathWater: the runner's water_why), never the frame.
    if(graph && under_asked){graph->Pass("rt_path_water_under",PassKind::Material);graph->Use(copy,ResourceAccess::Read,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        graph->Use(hdr,ResourceAccess::ReadWrite,D3D12_RESOURCE_STATE_RENDER_TARGET);}
    if(drawn && under_asked && surface){
        try{auto* const heap=rt_heap_.load(std::memory_order_acquire);if(!heap || !heap->IsOpen())throw std::runtime_error("rt path water under: heap");
            auto* device=gpu_.device.Get();list->RSSetViewports(1,&viewport);list->RSSetScissorRects(1,&scissor);
            rt_reflect_pass_.EncodePathWaterUnder(device,list,*heap,[&](uint64_t bytes){return frame_uploads_.Allocate(device,bytes,UploadArena::alignment,false);},
                rt_scene_address_,rt_material_table_,rt_material_rows_,rt_path_water_lights_,rt_path_water_regions_,native_light_constants_[2],native_light_constants_[3],under_c,hdr_rtv);}
        catch(const std::exception& error){FailRtPathWater(error.what());}}
    if(drawn){GpuZoneEnd(list,GpuZone::RtPathWater);rt_path_water_frames_.fetch_add(1,std::memory_order_relaxed);if(rt_water_level_now_)rt_water_level_frames_.fetch_add(1,std::memory_order_relaxed);}   // T8t: the RT level's frames counted apart too
    else{GpuZoneCancel(GpuZone::RtPathWater);rt_path_water_missed_.fetch_add(1,std::memory_order_relaxed);}
    rt_path_water_armed_=false;
    return drawn;   // « Next » 7: whether C1 holds path_water's texels this frame (the clear water's surface words follow it)
}
// I-0149 T4b (DESIGN §5.1 item 2 as its review amended it: H1): the glass's target, made off the render thread at the first glass admission
// (another at a new render extent). Every target made is queued (rt_glass_made_) for the render thread, which clears it before any row
// reads it (T4b's step reviews' L4 and M2: its texels not trusted), its clears' view heap made first (the seventh review's L3: no target
// bound that could not be cleared). A failure turns the layer off (FailRtPathGlass: the rows then bind SYSTEX_ZERO), never the admission
// (the first review's M2).
ComPtr<ID3D12Resource> SceneRenderer::RtGlassTarget(bool make) {
    RequireThread(false,"native glass target on the render thread");
    // D-0349's final review H1: the PT setting alone (RtDielectricTargets): at the RT setting the rows bind SYSTEX_ZERO, as before T4.
    if(!open_ || !gpu_.device || !presenter_.width || !presenter_.height || !RtDielectricTargets() || rt_path_glass_failed_.load(std::memory_order_relaxed))return {};
    const std::lock_guard hold(rt_glass_lock_);
    if(!RtDielectricTargets() || rt_path_glass_failed_.load(std::memory_order_relaxed))return {};   // again under the lock: none made after the latch dropped the layer's (the eighth review's L1)
    if(rt_glass_target_){const auto d=rt_glass_target_->GetDesc();if(d.Width==RenderWidth() && d.Height==RenderHeight())return rt_glass_target_;}
    if(!make)return {};
    try{if(!rt_glass_rtv_){D3D12_DESCRIPTOR_HEAP_DESC h{};h.Type=D3D12_DESCRIPTOR_HEAP_TYPE_RTV;h.NumDescriptors=1;
            Check(gpu_.device->CreateDescriptorHeap(&h,IID_PPV_ARGS(&rt_glass_rtv_)),"rt path glass rtv heap");}
        const auto heap=Heap(D3D12_HEAP_TYPE_DEFAULT);
        const auto image=Image(RenderWidth(),RenderHeight(),1,DXGI_FORMAT_R16G16B16A16_FLOAT,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS|D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET);
        ComPtr<ID3D12Resource> made;D3D12_CLEAR_VALUE zero{};zero.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;   // the clears' value (block G's run: the debug
        // layer refuses a ClearRenderTargetView on a target made without one)
        Check(CountedResource(gpu_.device.Get())->CreateCommittedResource(&heap,D3D12_HEAP_FLAG_NONE,&image,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,&zero,IID_PPV_ARGS(&made)),
            "rt path glass target");
        rt_glass_made_.push_back(made);rt_glass_target_=made;return made;}
    catch(const std::exception& error){FailRtPathGlass(error.what());return {};}
}
// Latched before the plan key (bit 34 the traced pass, bit 9 any glass pass; the targets declared complete it) on a lit main-view frame.
// The live targets (every one made and not yet dropped) are the ones rows may bind: an older extent's until the collect re-admits its rows.
// Cleared this frame: every live target holding a picture (new, or traced) that is not the current one, read or not (the sixth step review's
// M2: an older target is never left with a picture, whatever rows read it), and the current one when it is traced, or holds a picture and
// a row reads it. Traced: the current one, read, at the render extent, on an integrator frame (rt_path_now_), the layer not failed, its
// pipeline (kind 22) and its UAV slot made (the slot remade for its own target: the first review's H1). Dropped: a live target neither
// current, nor read, nor holding a picture (the sixth review's M1; rows that bind it later read zeros, and hold it themselves); the current
// one too once the layer is off (failed, or the integrator or the dielectrics not asked: the seventh review's L2; or the RT setting: D-0349's final review H1), and the UAV slot with a
// target no longer live. Declared: the frame's targets, the cleared ones and the ones the rows read (L1). All held by this slot. A failure
// here turns the layer off for the session (FailRtPathGlass), never the integrator.
bool SceneRenderer::RtPathGlassFrame(const NativeModelFrameInput& input,bool main_lit,FrameSlot& slot) {
    rt_path_glass_now_=rt_path_glass_clear_now_=rt_path_glass_armed_=false;rt_path_glass_now_target_.Reset();rt_path_glass_clears_.clear();rt_path_glass_frame_.clear();rt_path_glass_roles_.clear();
    const bool off=rt_path_glass_failed_.load(std::memory_order_relaxed) || !RtDielectricTargets();   // D-0349's final review H1: the RT setting's too
    ComPtr<ID3D12Resource> current;{const std::lock_guard hold(rt_glass_lock_);if(off)rt_glass_target_.Reset();current=rt_glass_target_;
        for(auto& made:rt_glass_made_){rt_path_glass_live_.push_back(made);rt_path_glass_unclean_.push_back(made);}rt_glass_made_.clear();
        if(rt_glass_rtv_)rt_path_glass_rtv_=rt_glass_rtv_;}
    const auto release_slot=[&](BindlessHeap* heap){   // the UAV slot with a target no longer live
        if(!rt_path_glass_uav_target_ || std::ranges::any_of(rt_path_glass_live_,[&](const ComPtr<ID3D12Resource>& r){return r.Get()==rt_path_glass_uav_target_.Get();}))return;
        if(heap && rt_path_glass_slot_!=BindlessIndices::none){try{heap->Release(rt_path_glass_slot_,gpu_.LastSubmitted());}catch(...){}}
        rt_path_glass_slot_=BindlessIndices::none;rt_path_glass_uav_target_.Reset();};
    if(!main_lit || input.forward_draws.empty() || rt_path_glass_live_.empty()){
        if(off){   // the layer off: the targets holding no picture dropped on these frames too (the eighth review's L3); one holding a
                   // picture (the last traced, its UAV slot) waits for a lit frame with forward rows, which clears it, then the next drops it
            std::erase_if(rt_path_glass_live_,[&](const ComPtr<ID3D12Resource>& r){return std::ranges::none_of(rt_path_glass_unclean_,[&](const ComPtr<ID3D12Resource>& u){return u.Get()==r.Get();});});
            release_slot(rt_heap_.load(std::memory_order_acquire));}
        return false;}
    const auto unclean=[&](ID3D12Resource* r){return std::ranges::any_of(rt_path_glass_unclean_,[&](const ComPtr<ID3D12Resource>& u){return u.Get()==r;});};
    std::vector<bool> read(rt_path_glass_live_.size());size_t found=0;
    for(const auto& draw:input.forward_draws){if(found==read.size())break;if(!draw)continue;
        for(const auto& srv:draw->Input().srvs)for(size_t k=0;k<read.size();++k)if(!read[k] && srv.resource.Get()==rt_path_glass_live_[k].Get()){read[k]=true;++found;}}
    bool read_current=false;
    for(size_t k=0;k<read.size();++k){auto* const r=rt_path_glass_live_[k].Get();
        if(r==current.Get()){read_current=read[k];if(read[k] && unclean(r))rt_path_glass_clears_.push_back(rt_path_glass_live_[k]);}
        else if(unclean(r))rt_path_glass_clears_.push_back(rt_path_glass_live_[k]);}
    // the live list pruned: the current one, the ones read, the ones still to clear (cleared this frame: dropped at the next latch if unread)
    const std::vector<ComPtr<ID3D12Resource>> before=rt_path_glass_live_;
    {std::vector<ComPtr<ID3D12Resource>> kept;
        for(size_t k=0;k<read.size();++k)if(rt_path_glass_live_[k].Get()==current.Get() || read[k] || unclean(rt_path_glass_live_[k].Get()))kept.push_back(rt_path_glass_live_[k]);
        rt_path_glass_live_.swap(kept);
        std::erase_if(rt_path_glass_unclean_,[&](const ComPtr<ID3D12Resource>& u){return std::ranges::none_of(rt_path_glass_live_,[&](const ComPtr<ID3D12Resource>& r){return r.Get()==u.Get();});});}
    auto* const device=gpu_.device.Get();auto* const heap=rt_heap_.load(std::memory_order_acquire);
    release_slot(heap);
    bool trace=false;
    if(read_current){const auto d=current->GetDesc();
        trace=d.Width==RenderWidth() && d.Height==RenderHeight() && rt_path_now_ &&
            !rt_path_glass_failed_.load(std::memory_order_relaxed) && !(rt_path_flags.load(std::memory_order_relaxed)&kRtPathNoDielectric);}
    if(!heap || !heap->IsOpen())trace=false;
    if(trace)try{rt_reflect_pass_.MakePathGlass(device);
        if(rt_path_glass_uav_target_.Get()!=current.Get() || rt_path_glass_slot_==BindlessIndices::none){
            const uint32_t view=heap->Allocate(gpu_.CompletedValue());if(view==BindlessIndices::none)throw std::runtime_error("rt path glass slot");
            D3D12_UNORDERED_ACCESS_VIEW_DESC u{};u.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;u.ViewDimension=D3D12_UAV_DIMENSION_TEXTURE2D;device->CreateUnorderedAccessView(current.Get(),nullptr,&u,heap->Cpu(view));
            if(rt_path_glass_slot_!=BindlessIndices::none)heap->Release(rt_path_glass_slot_,gpu_.LastSubmitted());
            rt_path_glass_slot_=view;rt_path_glass_uav_target_=current;}}
    catch(const std::exception& error){FailRtPathGlass(error.what());trace=false;}
    // the traced target cleared first (a frame armed but not drawn keeps zeros)
    if(trace && std::ranges::none_of(rt_path_glass_clears_,[&](const ComPtr<ID3D12Resource>& c){return c.Get()==current.Get();}))rt_path_glass_clears_.push_back(current);
    if(trace)rt_path_glass_now_target_=current;
    rt_path_glass_now_=trace;rt_path_glass_clear_now_=!rt_path_glass_clears_.empty();
    // the frame's glass targets, declared by role (the eighth review's H1: the plan key holds the declarations' names, not which slot a pass
    // touches): the ones cleared and not traced (read or not), the traced one, the ones the rows only read (the seventh review's L1)
    const auto cleared=[&](ID3D12Resource* r){return std::ranges::any_of(rt_path_glass_clears_,[&](const ComPtr<ID3D12Resource>& c){return c.Get()==r;});};
    for(size_t k=0;k<read.size();++k)if(cleared(before[k].Get()) && before[k].Get()!=rt_path_glass_now_target_.Get()){rt_path_glass_frame_.push_back(before[k]);rt_path_glass_roles_.push_back("rt_path_glass_cleared");}
    if(trace){rt_path_glass_frame_.push_back(current);rt_path_glass_roles_.push_back("rt_path_glass_traced");}
    for(size_t k=0;k<read.size();++k)if(read[k] && !cleared(before[k].Get())){rt_path_glass_frame_.push_back(before[k]);rt_path_glass_roles_.push_back("rt_path_glass_read");}
    for(const auto& t:rt_path_glass_frame_)slot.kept.push_back(HoldResource(t.Get()));
    return rt_path_glass_now_ || rt_path_glass_clear_now_;
}
void SceneRenderer::FailRtPathGlass(const char* why) noexcept {
    rt_path_glass_failed_.store(true,std::memory_order_relaxed);
    try{const std::lock_guard hold(rt_view_lock_);if(rt_path_glass_failure_.empty())rt_path_glass_failure_=why && *why?why:"unknown";}catch(...){}
}
// At the forward block's start (before any forward row, in both of its orders): the clears (render targets: one view, written for each
// target just before its clear is recorded), then path_glass (the main depth's plane 0 read in the lighting phase's read state, the stencil writable;
// the target an UNORDERED_ACCESS write); the target back in PIXEL_SHADER_RESOURCE for the glass rows (the transitions written here, the
// graph's when it executes). Both passes declared whatever happens (the plan key holds them); a frame whose paths were not drawn (not armed)
// keeps the clear's zeros, counted missed. The clear runs on a traced frame too (the step review's L1, left): the plan key fixes the passes
// before EncodeRtPath arms the layer, and only the clear guarantees zeros to a frame armed but not drawn.
void SceneRenderer::EncodeRtPathGlass(ID3D12GraphicsCommandList* list,GraphShadow* graph,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor) {
    auto* const target=rt_path_glass_now_target_.Get();auto* const depth=view_->depth.Get();
    if(rt_path_glass_clear_now_){   // all the targets brought to RENDER_TARGET, then the pass and its uses (the seventh review's M1: the shadow
        // records the hand-written state at each use), the clears (each view written just before its clear is recorded), all back
        for(const auto& c:rt_path_glass_clears_)Transition(list,c.Get(),D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_RENDER_TARGET);
        if(graph){graph->Pass("rt_path_glass_clear",PassKind::Lighting);for(const auto& c:rt_path_glass_clears_)graph->Use(c.Get(),ResourceAccess::Write,D3D12_RESOURCE_STATE_RENDER_TARGET);}
        D3D12_RENDER_TARGET_VIEW_DESC r{};r.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;r.ViewDimension=D3D12_RTV_DIMENSION_TEXTURE2D;
        const auto rtv=rt_path_glass_rtv_->GetCPUDescriptorHandleForHeapStart();constexpr float zero[4]{};
        for(const auto& c:rt_path_glass_clears_){gpu_.device->CreateRenderTargetView(c.Get(),&r,rtv);list->ClearRenderTargetView(rtv,zero,0,nullptr);
            std::erase_if(rt_path_glass_unclean_,[&](const ComPtr<ID3D12Resource>& u){return u.Get()==c.Get();});}
        for(const auto& c:rt_path_glass_clears_)Transition(list,c.Get(),D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        rt_path_glass_cleared_.fetch_add(1,std::memory_order_relaxed);}
    if(!rt_path_glass_now_)return;
    // D-0349's second final review M1: the depth plane alone, in the lighting phase's read state, as every other depth reader (the graph's
    // planner keeps that state: the whole resource at PIXEL_SHADER_RESOURCE was a use_state mismatch on every glass frame); the stencil stays writable.
    const auto depth_read=lit_depth_read_;DepthPlaneTransition(list,depth,D3D12_RESOURCE_STATE_DEPTH_WRITE,depth_read);
    Transition(list,target,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    if(graph){graph->Pass("rt_path_glass",PassKind::Lighting);graph->Use(depth,ResourceAccess::Read,depth_read,{0,1});
        graph->Use(target,ResourceAccess::Write,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);}
    GpuZoneBegin(list,GpuZone::RtPathGlass);bool drawn=false;
    try{auto* const heap=rt_heap_.load(std::memory_order_acquire);
        if(!rt_path_glass_armed_ || !heap || !heap->IsOpen() || rt_path_glass_slot_==BindlessIndices::none)throw std::range_error("rt path glass: not armed");
        RtReflectConstants c=rt_path_glass_c_;auto* device=gpu_.device.Get();
        const auto d=target->GetDesc();if(c.width!=d.Width || c.height!=d.Height)throw std::runtime_error("rt path glass: the extent");
        c.path[0]={0u,rt_path_glass_slot_,0u,c.path[0][3]};c.path[1]={0u,0u,0u,0u};   // c.depth the integrator's: the main depth (rt_depth_view), no forward row drawn yet
        list->RSSetViewports(1,&viewport);list->RSSetScissorRects(1,&scissor);
        rt_reflect_pass_.EncodePathGlass(device,list,*heap,[&](uint64_t bytes){return frame_uploads_.Allocate(device,bytes,UploadArena::alignment,false);},
            rt_scene_address_,rt_material_table_,rt_material_rows_,rt_path_glass_lights_,rt_path_glass_regions_,native_light_constants_[2],native_light_constants_[3],c);
        drawn=true;}
    catch(const std::range_error&){}   // a frame the integrator did not draw: the clear's zeros this frame, the layer kept
    catch(const std::exception& error){FailRtPathGlass(error.what());}
    Transition(list,target,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    DepthPlaneTransition(list,depth,depth_read,D3D12_RESOURCE_STATE_DEPTH_WRITE);
    if(drawn){GpuZoneEnd(list,GpuZone::RtPathGlass);rt_path_glass_frames_.fetch_add(1,std::memory_order_relaxed);rt_path_glass_unclean_.push_back(rt_path_glass_now_target_);}
    else{GpuZoneCancel(GpuZone::RtPathGlass);rt_path_glass_missed_.fetch_add(1,std::memory_order_relaxed);}
    rt_path_glass_armed_=false;
}
// After the queue's drain only: the renderer's close (the targets, their views).
void SceneRenderer::CloseRtPathGlass() noexcept {
    if(auto* const heap=rt_heap_.load(std::memory_order_acquire);heap && rt_path_glass_slot_!=BindlessIndices::none){try{heap->Release(rt_path_glass_slot_,gpu_.LastSubmitted());}catch(...){}}
    rt_path_glass_slot_=BindlessIndices::none;rt_path_glass_now_target_.Reset();rt_path_glass_uav_target_.Reset();rt_path_glass_rtv_.Reset();
    rt_path_glass_unclean_.clear();rt_path_glass_live_.clear();rt_path_glass_clears_.clear();rt_path_glass_frame_.clear();rt_path_glass_roles_.clear();
    {const std::lock_guard hold(rt_glass_lock_);rt_glass_target_.Reset();rt_glass_made_.clear();rt_glass_rtv_.Reset();}
    rt_path_glass_now_=rt_path_glass_clear_now_=rt_path_glass_armed_=false;
}
// I-0149 T4c (t4/PLAN-T4C.md step 3): the crystals' target (t45 in the scene copy's place), made off the render thread at the first crystal
// admission (another at a new render extent), queued for the render thread (rt_crystal_made_) as the glass's, its clears' view heap made
// first. It is written whole on every frame a row reads it (RtPathCrystalFrame: the copy, a clear or the traced pass), so no row reads it
// unwritten. A failure turns the layer off (the rows then bind the copy), never the admission.
ComPtr<ID3D12Resource> SceneRenderer::RtCrystalTarget(bool make) {
    RequireThread(false,"native crystal target on the render thread");
    const auto off=[&]{return !RtDielectricTargets() ||   // D-0349's final review H1: the PT setting alone (the RT setting's rows bind the copy)
        rt_path_crystal_failed_.load(std::memory_order_relaxed) || rt_path_glass_failed_.load(std::memory_order_relaxed);};   // the glass's too (RtCrystalLayers)
    if(!open_ || !gpu_.device || !presenter_.width || !presenter_.height || off())return {};
    const std::lock_guard hold(rt_crystal_lock_);
    if(off())return {};   // again under the lock: none made after the latch dropped the layer's (glass's eighth review's L1)
    if(rt_crystal_target_){const auto d=rt_crystal_target_->GetDesc();if(d.Width==RenderWidth() && d.Height==RenderHeight())return rt_crystal_target_;}
    if(!make)return {};
    try{if(!rt_crystal_rtv_){D3D12_DESCRIPTOR_HEAP_DESC h{};h.Type=D3D12_DESCRIPTOR_HEAP_TYPE_RTV;h.NumDescriptors=1;
            Check(gpu_.device->CreateDescriptorHeap(&h,IID_PPV_ARGS(&rt_crystal_rtv_)),"rt path crystal rtv heap");}
        const auto heap=Heap(D3D12_HEAP_TYPE_DEFAULT);
        const auto image=Image(RenderWidth(),RenderHeight(),1,ForwardTargetFormat(),D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS|D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET);
        ComPtr<ID3D12Resource> made;D3D12_CLEAR_VALUE zero{};zero.Format=ForwardTargetFormat();   // the clears' value
        Check(CountedResource(gpu_.device.Get())->CreateCommittedResource(&heap,D3D12_HEAP_FLAG_NONE,&image,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,&zero,IID_PPV_ARGS(&made)),
            "rt path crystal target");
        rt_crystal_made_.push_back({made,rt_crystal_count_});rt_crystal_number_=rt_crystal_count_++;rt_crystal_target_=made;return made;}
    catch(const std::exception& error){FailRtPathCrystal(error.what());return {};}
}
uint64_t SceneRenderer::RtCrystalFloor() {
    RequireThread(false,"native crystal floor on the render thread");
    const std::lock_guard hold(rt_crystal_lock_);
    // A lower bound (the third review's L1): the current target, whatever its extent (the fixes' review L1: RtCrystalTarget may give it again
    // once the render extent comes back), until the render thread drops it once the layer is off; without one, the next made.
    return rt_crystal_target_?rt_crystal_number_:rt_crystal_count_;
}
// Latched before the plan key on every main-view frame (no bit is left in the key: the passes exist exactly when a target is declared in
// their role, whose name the key holds). The live targets (every one made and not yet dropped) are the ones rows may bind. On a lit frame
// with forward rows, every live target they read is written whole before them: copied from the scene copy where it has the copy's extent and
// format and the copy is at the render extent (the copy the 0x29 rows would have read), else cleared to zero; the current one, so copied, is
// then traced on an integrator frame (rt_path_now_), the layer on, its pipeline (kind 23) and its two slots made (the target's UAV; the copy's
// SRV, made anew for another resource). The copy comes first on a traced frame too: a frame armed but not drawn keeps it. Declared by role
// (cleared, copied, traced: the key tells them apart). All held by this slot. Dropped: a target neither current nor numbered at or above the
// frame's crystal floor (step 3's review L1: its collect's, read before its record epochs; frames are drawn in their collects' order, so no
// row of this frame or a later one binds it; a frame with no floor, 0, drops none) and not read by this frame's rows, its UAV slot with it;
// the copy's slot once the layer is off. A failure here turns the layer off for the session
// (FailRtPathCrystal), never the integrator.
bool SceneRenderer::RtPathCrystalFrame(const NativeModelFrameInput& input,bool main_view,bool lit,ID3D12Resource* copy,FrameSlot& slot) {
    rt_path_crystal_now_=rt_path_crystal_write_now_=rt_path_crystal_armed_=false;rt_path_crystal_now_target_.Reset();
    rt_path_crystal_clears_.clear();rt_path_crystal_copies_.clear();rt_path_crystal_frame_.clear();rt_path_crystal_roles_.clear();
    if(!main_view)return false;
    const bool off=rt_path_crystal_failed_.load(std::memory_order_relaxed) || !RtDielectricTargets() ||   // D-0349's final review H1: the RT setting's too
        rt_path_glass_failed_.load(std::memory_order_relaxed);   // the third review's L4: as RtCrystalLayers
    ComPtr<ID3D12Resource> current;{const std::lock_guard hold(rt_crystal_lock_);if(off)rt_crystal_target_.Reset();current=rt_crystal_target_;
        for(auto& [made,number]:rt_crystal_made_)rt_path_crystal_live_.push_back({made,number});rt_crystal_made_.clear();
        if(rt_crystal_rtv_)rt_path_crystal_rtv_=rt_crystal_rtv_;}
    auto* const heap=rt_heap_.load(std::memory_order_acquire);
    const auto release=[&](uint32_t& s){if(heap && s!=BindlessIndices::none){try{heap->Release(s,gpu_.LastSubmitted());}catch(...){}}s=BindlessIndices::none;};
    // the targets the rows read
    std::vector<ComPtr<ID3D12Resource>> read;
    if(lit && !rt_path_crystal_live_.empty())for(const auto& draw:input.forward_draws){if(read.size()==rt_path_crystal_live_.size())break;if(!draw)continue;
        for(const auto& srv:draw->Input().srvs)for(const auto& live:rt_path_crystal_live_)
            if(srv.resource.Get()==live.target.Get() && std::ranges::none_of(read,[&](const ComPtr<ID3D12Resource>& r){return r.Get()==live.target.Get();}))read.push_back(live.target);}
    std::erase_if(rt_path_crystal_live_,[&](const RtCrystalLive& live){return live.target.Get()!=current.Get() && live.number<input.crystal_floor &&
        std::ranges::none_of(read,[&](const ComPtr<ID3D12Resource>& r){return r.Get()==live.target.Get();});});   // a target read this frame stays (written below)
    if(rt_path_crystal_uav_target_ && std::ranges::none_of(rt_path_crystal_live_,[&](const RtCrystalLive& live){return live.target.Get()==rt_path_crystal_uav_target_.Get();})){
        release(rt_path_crystal_slots_[0]);rt_path_crystal_uav_target_.Reset();}
    if(off){release(rt_path_crystal_slots_[1]);rt_path_crystal_source_.Reset();}
    if(read.empty())return false;
    // each read target copied (the copy's extent and format, the copy at the render extent) or cleared
    const auto c=copy?copy->GetDesc():D3D12_RESOURCE_DESC{};
    const bool copy_fits=copy && c.Dimension==D3D12_RESOURCE_DIMENSION_TEXTURE2D && c.Width==RenderWidth() && c.Height==RenderHeight();
    for(const auto& t:read){const auto d=t->GetDesc();
        if(copy_fits && d.Width==c.Width && d.Height==c.Height && d.Format==c.Format)rt_path_crystal_copies_.push_back(t);else rt_path_crystal_clears_.push_back(t);}
    bool trace=!off && rt_path_now_ && current && heap && heap->IsOpen() &&
        std::ranges::any_of(rt_path_crystal_copies_,[&](const ComPtr<ID3D12Resource>& t){return t.Get()==current.Get();});
    if(trace)try{auto* const device=gpu_.device.Get();rt_reflect_pass_.MakePathCrystal(device);
        const auto allocate=[&]{const uint32_t made=heap->Allocate(gpu_.CompletedValue());if(made==BindlessIndices::none)throw std::runtime_error("rt path crystal slots");return made;};
        if(rt_path_crystal_uav_target_.Get()!=current.Get() || rt_path_crystal_slots_[0]==BindlessIndices::none){const uint32_t view=allocate();
            D3D12_UNORDERED_ACCESS_VIEW_DESC u{};u.Format=ForwardTargetFormat();u.ViewDimension=D3D12_UAV_DIMENSION_TEXTURE2D;device->CreateUnorderedAccessView(current.Get(),nullptr,&u,heap->Cpu(view));
            release(rt_path_crystal_slots_[0]);rt_path_crystal_slots_[0]=view;rt_path_crystal_uav_target_=current;}
        if(rt_path_crystal_source_.Get()!=copy || rt_path_crystal_slots_[1]==BindlessIndices::none){const uint32_t view=allocate();
            D3D12_SHADER_RESOURCE_VIEW_DESC v{};v.Format=c.Format;v.ViewDimension=D3D12_SRV_DIMENSION_TEXTURE2D;v.Shader4ComponentMapping=D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
            v.Texture2D.MipLevels=1;device->CreateShaderResourceView(copy,&v,heap->Cpu(view));
            release(rt_path_crystal_slots_[1]);rt_path_crystal_slots_[1]=view;rt_path_crystal_source_=copy;}}
    catch(const std::exception& error){FailRtPathCrystal(error.what());trace=false;}
    if(trace){rt_path_crystal_now_target_=current;slot.kept.push_back(HoldResource(copy));}
    rt_path_crystal_now_=trace;rt_path_crystal_write_now_=true;
    for(const auto& t:rt_path_crystal_clears_){rt_path_crystal_frame_.push_back(t);rt_path_crystal_roles_.push_back("rt_path_crystal_cleared");}
    for(const auto& t:rt_path_crystal_copies_){rt_path_crystal_frame_.push_back(t);rt_path_crystal_roles_.push_back(t.Get()==rt_path_crystal_now_target_.Get()?"rt_path_crystal_traced":"rt_path_crystal_copied");}
    for(const auto& t:rt_path_crystal_frame_)slot.kept.push_back(HoldResource(t.Get()));
    return true;
}
// path_water's and path_crystal's fog (T4a's review M2, T4c step 3's M1). Of fog_medium only `.y` (T4a's second review L2), the one row
// FogEval reads that the integrator's block lacks: `.x` (the card's share, read by the visible pixel's sun; rt-path-medium-ref's cell sun reads the fog's, fog_path.w) and `.z`, `.w`
// (FillRtReflectFrame's, the same in both blocks) stay the integrator's.
// I-0149 T7a (DESIGN-T7 §2 point 4, §7): FogLeg's rows. Only where EncodeRtFog wrote the paths' volumes this frame (RtFogPathMediumRead's light slot: rt-path-medium.flag, the
// traced fog served, fog_solve_medium dispatched; its textures at rest in kRtFogRead after it, read by this frame's integrator, the glass's copy included) and the frame is not the
// composite's (rt_fog_composite_now_: DS3's fog on the pixels, so DS3's on the legs too). The fog's rows from RtFogConstants (the frame's: the volume's size and mode bits, the sky
// buffer's slot, the slices' g, the albedo's bound fog_medium.y); fog_medium .x, .z and .w stay the integrator's (.x the integrator's card share, EncodeRtPath's RtSunCardShare;
// the fog's own share, RtFogConstants' fog_medium.x, 0 by default (D-0348), goes in fog_path.w under the reference arm; .z and .w the density's and the near medium's factors, FillRtReflectFrame's, the same in both). path[1].x untouched (FogEval at the water's and crystal's virtual points is RtPathFogApplyRows', which takes the medium's row and bit
// off their copies: the step review's L1). Counted (native_rt_path_state): the frames whose constants carried the rows (medium_frames; a frame EncodePath then misses is in `missed` too), the frames refused with the flag on (no volumes this frame,
// or the composite's: medium_refused): RtPathMediumRows'. The rows themselves (RtPathMediumFill, also T7d's water mirror's, which has no integrator: there .x, .z
// and .w are the mirror's own): written and true only on such a frame; the callers count.
bool SceneRenderer::RtPathMediumFill(RtReflectConstants& c,const NativeLightingInput& input) const {
    const auto read=RtFogPathMediumRead();
    if(read[0]==0 || read[1]==0 || rt_fog_composite_now_)return false;
    const auto f=RtFogConstants(input);
    c.fog_dims=f.fog_dims;c.fog_dims[3]|=kRtFogPathMedium;c.fog_misc=f.fog_misc;c.fog_slices=f.fog_slices;c.fog_medium[1]=f.fog_medium[1];c.fog_path=read;
    return true;
}
void SceneRenderer::RtPathMediumRows(RtReflectConstants& c,const NativeLightingInput& input) const {
    if(!rt_path_medium.load(std::memory_order_relaxed))return;
    if(!RtPathMediumFill(c,input)){rt_path_medium_refused_.fetch_add(1,std::memory_order_relaxed);return;}
    // D-0348's final review M1: the medium reference arm's cell sun takes the fog's own card share (RtFogConstants' fog_medium.x: 0 by default, the sun pass's with
    // rt-fog-sun-cards-pass.flag), the share fog_light's V was traced with, in fog_path.w (a float's bits; 0 without the arm); the pixel's sun keeps the integrator's .x.
    // Here, not in RtPathMediumFill: the water mirror's rows (RtPathMediumWaterRows) keep w 0 (the merge's step review M1).
    if(rt_path_flags.load(std::memory_order_relaxed)&kRtPathMediumRef){const float share=RtFogConstants(input).fog_medium[0];std::memcpy(&c.fog_path[3],&share,4);}
    // The eye arm (kRtPathMediumEye, DESIGN-T7 §2.3 (b)): fog_apply's rows too (EncodeNativeLighting's preparation of rt_fog_apply_, made after the integrator: the same rows and
    // this frame's written slots, the light, the count and the ratio), so that the integrator's FogEval reads what fog_apply will; the volumes at rest in kRtFogRead after EncodeRtFog.
    if(rt_path_flags.load(std::memory_order_relaxed)&kRtPathMediumEye){const auto f=RtFogConstants(input);c.fog=f.fog;c.fog_mean=f.fog_mean;c.fog_previous=f.fog_previous;c.fog_ratio=f.fog_ratio;c.fog_matter=f.fog_matter;
        c.fog_noise=f.fog_noise;c.fog_wind=f.fog_wind;c.fog[1]=rt_fog_slots_[2+rt_fog_current_];c.fog[3]=rt_fog_slots_[6+rt_fog_current_];c.fog_ratio[1]=rt_fog_slots_[15+rt_fog_current_];}
    rt_path_medium_frames_.fetch_add(1,std::memory_order_relaxed);
}
// I-0149 T7d (DESIGN-T7 §0, §7; rt-path-medium-water.flag): the water's mirror's constants (EncodeRtWater's) take the same rows on the same frames, read by
// rt_reflect_water_medium's TraceRadiance (FogLeg on the water's reflected leg); counted apart (native_rt_path_state's medium_water_frames, medium_water_refused).
// EncodeRtFog runs before the water's mirror (EncodeNativeLighting), so the volumes this frame's fog_solve_medium wrote are at rest in kRtFogRead when it reads them.
void SceneRenderer::RtPathMediumWaterRows(RtReflectConstants& c,const NativeLightingInput& input) const {
    if(!rt_path_medium.load(std::memory_order_relaxed) || !rt_path_medium_water.load(std::memory_order_relaxed))return;
    if(!RtPathMediumFill(c,input)){rt_path_medium_water_refused_.fetch_add(1,std::memory_order_relaxed);return;}
    // T7d's positive witness (rt-path-medium-water-witness.flag): its bit in the water's own constants (their path rows are otherwise zero: EncodeRtWater's c is
    // value-initialised and nothing else writes them), read by rt_reflect_water_medium's TraceRadiance (RT_WATER_MEDIUM_WITNESS) alone.
    if(rt_path_medium_water_witness.load(std::memory_order_relaxed))c.path[0][3]|=uint32_t(kRtPathMediumWitness);
    rt_path_medium_water_frames_.fetch_add(1,std::memory_order_relaxed);
}
void SceneRenderer::RtPathFogApplyRows(RtReflectConstants& c) const noexcept {
    // I-0149 T7a (its step review's L1): the medium's row and bit off the water's and crystal's copies whatever the frame (FogLeg is the main integrator's specular legs';
    // these passes take fog_apply's rows below or DS3's forward fog).
    c.fog_path={};c.fog_dims[3]&=~kRtFogPathMedium;
    if(!rt_fog_applied_now_ || !rt_fog_apply_.ready)return;
    const auto& f=rt_fog_apply_.c;c.fog=f.fog;c.fog_mean=f.fog_mean;c.fog_dims=f.fog_dims;c.fog_misc=f.fog_misc;c.fog_slices=f.fog_slices;
    c.fog_medium[1]=f.fog_medium[1];c.fog_previous=f.fog_previous;c.fog_ratio=f.fog_ratio;c.fog_matter=f.fog_matter;c.fog_noise=f.fog_noise;c.fog_wind=f.fog_wind;
    c.path[1][0]=1;
}
void SceneRenderer::FailRtPathCrystal(const char* why) noexcept {
    rt_path_crystal_failed_.store(true,std::memory_order_relaxed);
    try{const std::lock_guard hold(rt_view_lock_);if(rt_path_crystal_failure_.empty())rt_path_crystal_failure_=why && *why?why:"unknown";}catch(...){}
}
// Right after the scene copy the 0x29 rows read (C2 on a water frame, C4 at the forward block's start otherwise; the crystals are 0x29
// rows: I-0068 NPC-FAMILIES-STATIC), before any of them: the clears (render targets: one view, written for each target just before its clear
// is recorded), the copies (the scene copy a COPY_SOURCE, the targets COPY_DEST), then path_crystal (the main depth's plane 0, as path_glass's, and the copy read, the
// traced target an UNORDERED_ACCESS write); every target back in PIXEL_SHADER_RESOURCE for the rows (the transitions written here, the
// graph's when it executes). The passes are declared whatever happens (the plan key holds their targets' roles); a traced frame whose paths
// were not drawn (not armed) keeps the copy, counted missed.
void SceneRenderer::EncodeRtPathCrystal(ID3D12GraphicsCommandList* list,GraphShadow* graph,ID3D12Resource* copy,const D3D12_VIEWPORT& viewport,const D3D12_RECT& scissor) {
    if(!rt_path_crystal_write_now_)return;
    if(!rt_path_crystal_clears_.empty()){
        for(const auto& t:rt_path_crystal_clears_)Transition(list,t.Get(),D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_RENDER_TARGET);
        if(graph){graph->Pass("rt_path_crystal_clear",PassKind::Lighting);for(const auto& t:rt_path_crystal_clears_)graph->Use(t.Get(),ResourceAccess::Write,D3D12_RESOURCE_STATE_RENDER_TARGET);}
        D3D12_RENDER_TARGET_VIEW_DESC r{};r.Format=ForwardTargetFormat();r.ViewDimension=D3D12_RTV_DIMENSION_TEXTURE2D;
        const auto rtv=rt_path_crystal_rtv_->GetCPUDescriptorHandleForHeapStart();constexpr float zero[4]{};
        for(const auto& t:rt_path_crystal_clears_){gpu_.device->CreateRenderTargetView(t.Get(),&r,rtv);list->ClearRenderTargetView(rtv,zero,0,nullptr);}
        for(const auto& t:rt_path_crystal_clears_)Transition(list,t.Get(),D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        rt_path_crystal_cleared_.fetch_add(1,std::memory_order_relaxed);}
    if(!rt_path_crystal_copies_.empty()){
        Transition(list,copy,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_COPY_SOURCE);
        for(const auto& t:rt_path_crystal_copies_)Transition(list,t.Get(),D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_COPY_DEST);
        if(graph){graph->Pass("rt_path_crystal_copy",PassKind::Effect);graph->Use(copy,ResourceAccess::Read,D3D12_RESOURCE_STATE_COPY_SOURCE);
            for(const auto& t:rt_path_crystal_copies_)graph->Use(t.Get(),ResourceAccess::Write,D3D12_RESOURCE_STATE_COPY_DEST);}
        for(const auto& t:rt_path_crystal_copies_)list->CopyResource(t.Get(),copy);
        for(const auto& t:rt_path_crystal_copies_)Transition(list,t.Get(),D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        Transition(list,copy,D3D12_RESOURCE_STATE_COPY_SOURCE,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        rt_path_crystal_copied_.fetch_add(1,std::memory_order_relaxed);}
    if(!rt_path_crystal_now_)return;
    auto* const target=rt_path_crystal_now_target_.Get();auto* const depth=view_->depth.Get();
    const auto depth_read=lit_depth_read_;DepthPlaneTransition(list,depth,D3D12_RESOURCE_STATE_DEPTH_WRITE,depth_read);   // path_glass's (D-0349's second final review M1, its step review M1)
    Transition(list,target,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    if(graph){graph->Pass("rt_path_crystal",PassKind::Lighting);graph->Use(depth,ResourceAccess::Read,depth_read,{0,1});
        graph->Use(copy,ResourceAccess::Read,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);graph->Use(target,ResourceAccess::Write,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);}
    GpuZoneBegin(list,GpuZone::RtPathCrystal);bool drawn=false;
    try{auto* const heap=rt_heap_.load(std::memory_order_acquire);
        if(!rt_path_crystal_armed_ || !heap || !heap->IsOpen() || copy!=rt_path_crystal_source_.Get() || rt_path_crystal_slots_[0]==BindlessIndices::none ||
           rt_path_crystal_slots_[1]==BindlessIndices::none)throw std::range_error("rt path crystal: not armed");
        RtReflectConstants c=rt_path_crystal_c_;auto* device=gpu_.device.Get();
        const auto d=target->GetDesc();if(c.width!=d.Width || c.height!=d.Height)throw std::runtime_error("rt path crystal: the extent");
        c.path[0]={rt_path_crystal_slots_[1],rt_path_crystal_slots_[0],0u,c.path[0][3]};c.path[1]={0u,0u,0u,0u};   // c.depth the integrator's: the main depth (rt_depth_view)
        // Step 3's review M1: the fog as path_water's (its review M2): on a frame fog_apply drew (the traced medium, D-0320; C2 and C4 hold
        // it), its rows and path[1].x 1, so that a traced texel is fogged as the copy around it (FogEval); else DS3's forward fog.
        RtPathFogApplyRows(c);
        list->RSSetViewports(1,&viewport);list->RSSetScissorRects(1,&scissor);
        rt_reflect_pass_.EncodePathCrystal(device,list,*heap,[&](uint64_t bytes){return frame_uploads_.Allocate(device,bytes,UploadArena::alignment,false);},
            rt_scene_address_,rt_material_table_,rt_material_rows_,rt_path_crystal_lights_,rt_path_crystal_regions_,native_light_constants_[2],native_light_constants_[3],c);
        drawn=true;}
    catch(const std::range_error&){}   // a frame the integrator did not draw: the copy this frame, the layer kept
    catch(const std::exception& error){FailRtPathCrystal(error.what());}
    Transition(list,target,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    DepthPlaneTransition(list,depth,depth_read,D3D12_RESOURCE_STATE_DEPTH_WRITE);
    if(drawn){GpuZoneEnd(list,GpuZone::RtPathCrystal);rt_path_crystal_frames_.fetch_add(1,std::memory_order_relaxed);}
    else{GpuZoneCancel(GpuZone::RtPathCrystal);rt_path_crystal_missed_.fetch_add(1,std::memory_order_relaxed);}
    rt_path_crystal_armed_=false;
}
// After the queue's drain only: the renderer's close (the targets, their views and slots).
void SceneRenderer::CloseRtPathCrystal() noexcept {
    if(auto* const heap=rt_heap_.load(std::memory_order_acquire))
        for(auto& s:rt_path_crystal_slots_)if(s!=BindlessIndices::none){try{heap->Release(s,gpu_.LastSubmitted());}catch(...){}}
    rt_path_crystal_slots_.fill(BindlessIndices::none);rt_path_crystal_now_target_.Reset();rt_path_crystal_uav_target_.Reset();rt_path_crystal_source_.Reset();rt_path_crystal_rtv_.Reset();
    rt_path_crystal_live_.clear();rt_path_crystal_clears_.clear();rt_path_crystal_copies_.clear();rt_path_crystal_frame_.clear();rt_path_crystal_roles_.clear();
    {const std::lock_guard hold(rt_crystal_lock_);rt_crystal_target_.Reset();rt_crystal_made_.clear();rt_crystal_rtv_.Reset();}   // the numbers go on (a floor never goes back)
    rt_path_crystal_now_=rt_path_crystal_write_now_=rt_path_crystal_armed_=false;
}
// After the queue's drain only: the renderer's close (the output and the three slots; T8r: the identity's two targets and slots).
void SceneRenderer::CloseRtPathWater() noexcept {
    if(auto* const heap=rt_heap_.load(std::memory_order_acquire)){
        for(auto& s:rt_path_water_slots_)if(s!=BindlessIndices::none){try{heap->Release(s,gpu_.LastSubmitted());}catch(...){}}
        for(auto& s:rt_path_water_identity_slots_)if(s!=BindlessIndices::none){try{heap->Release(s,gpu_.LastSubmitted());}catch(...){}}}
    rt_path_water_slots_.fill(BindlessIndices::none);rt_path_water_target_.Reset();rt_path_water_source_.Reset();rt_path_water_depth_.Reset();
    for(int k=0;k<2;++k){rt_path_water_identity_slots_[k]=BindlessIndices::none;rt_path_water_identity_[k].Reset();}
    rt_path_water_now_=rt_path_water_armed_=rt_path_water_identity_asked_=rt_path_water_identity_now_=false;
}
// I-0149 T5 (DESIGN §6.1; on by default, D-0341): the effect cards around the effect block (scene_pass_frame.cpp's two one-line hooks, outside
// its marked code). Begin: the main view's lit frame with the rays' heap open and the camera read; made at the first frame that asks (a
// failure keeps them off for the session: EffectCards::Failed, journalled by the state row), their buffer and atlas made writable;
// false when they cannot run this frame (the stage then cards nothing, the rays of the next frame read none: Slots). Their resources
// stay outside the frame graph, as the scene's top level: their own barriers, the same states at every frame's end (the design review's M6).
bool SceneRenderer::BeginEffectCards(ID3D12GraphicsCommandList* list,const NativeModelFrameInput& input) {
    if(!rt_effects.load(std::memory_order_relaxed) || view_!=&main_view_ || !gpu_.device5 || rt_failed_.load(std::memory_order_acquire) || effect_cards_.Failed())return false;
    auto* const heap=rt_heap_.load(std::memory_order_acquire);if(!heap || !heap->IsOpen())return false;
    RtViewConstants camera{};if(!RtViewCameraOf(input.camera,camera))return false;
    if(!effect_cards_.Ready() && !effect_cards_.Prepare(gpu_.device5.Get(),*heap,gpu_.CompletedValue())){
        const std::lock_guard hold(effects_lock_);effect_cards_stats_=effect_cards_.Statistics();return false;}
    effect_cards_.SetWitness(rt_effects_witness.load(std::memory_order_relaxed));
    effect_cards_.Begin(list,input.serial,{camera.position[0],camera.position[1],camera.position[2]},frames_.CurrentIndex());return true;
}
// End: the levels built over this frame's cards (the instance's 64 bytes in the frame's upload memory), the counters copied for the journal.
void SceneRenderer::EndEffectCards(ID3D12GraphicsCommandList* list,uint64_t serial) {
    try{ComPtr<ID3D12GraphicsCommandList4> list4;Check(list->QueryInterface(IID_PPV_ARGS(&list4)),"effect cards list4");
        const auto range=frame_uploads_.Allocate(gpu_.device.Get(),sizeof(D3D12_RAYTRACING_INSTANCE_DESC),UploadArena::alignment,false);
        effect_cards_.End(list4.Get(),range.cpu,range.gpu,serial);}
    catch(const std::exception&){}   // the cards not built this frame: the next frame's rays read none (Slots)
    const std::lock_guard hold(effects_lock_);effect_cards_stats_=effect_cards_.Statistics();
}
// I-0149 T8b « Next » 7 (rt-path-caustics-dump.flag, a bounded run's test tool): the caustics' history as this frame's paths read it (after
// EncodeRtPath; the buffer promoted to UNORDERED_ACCESS by the caustics' dispatches, put back there), copied whole into a readback (kRtCausticFamilies x kRtCausticLevels
// x N² uint4: the drawn and the flat water's fluxes as floats, the kept landing's s, the key) and written raw beside the world picture
// (`<picture>-caustic-history.u32x4`), with the frame's rows (`<picture>-caustic.json`: the camera, the sun, caustic_shape, caustic_view, each
// level's centre and origin) for an offline read of the ratio CausticRead takes (its key, the levels' place). At most kRtCausticDumpsMost a run;
// a buffer that cannot be made or a file that cannot be written drops that dump (a line on the debug output), never the frame. Its cost (the step
// review's L4): the completion maps and writes 128 MiB (64 before step 4 Part B) on the thread that retires the slot, a hitch (unmeasured) that, past 0.25 s,
// clears the maps' history (RtCausticGap): a dump is taken before it and the next picture comes seconds later; the arm `causd` is no picture of the play's cadence.
// The cap (L7): eight, the runners' world pictures without gbuffer-pictures.flag (sixteen with it: the last eight then undumped).
void SceneRenderer::RecordCausticDump(ID3D12GraphicsCommandList* list,FrameSlot& slot,const std::wstring& pixel_file,uint64_t serial) {
    auto* const history=rt_reflect_pass_.CausticHistory();
    if(!list || !history || pixel_file.empty() || rt_path_caustics_dumps_>=kRtCausticDumpsMost)return;
    const uint64_t bytes=history->GetDesc().Width;
    Microsoft::WRL::ComPtr<ID3D12Resource> readback;
    try{readback=NewBuffer(gpu_.device.Get(),bytes,D3D12_HEAP_TYPE_READBACK,D3D12_RESOURCE_STATE_COPY_DEST);}
    catch(const std::exception&){OutputDebugStringA("caustic dump readback not made: dump dropped\n");return;}
    ++rt_path_caustics_dumps_;
    Transition(list,history,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE);
    list->CopyBufferRegion(readback.Get(),0,history,0,bytes);
    Transition(list,history,D3D12_RESOURCE_STATE_COPY_SOURCE,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    slot.kept.push_back(HoldResource(history));
    const auto path=std::filesystem::path(pixel_file);const std::wstring base=(path.parent_path()/path.stem()).wstring();
    const RtReflectConstants c=rt_path_caustics_c_;
    // T8b step 4 Part B: both families' places (the sun's four levels, then the local lights'), `families` and whether the local family ran
    std::string places="\"centre\":[",origins="\"origin\":[";char number[48]{};
    for(uint32_t k=0;k<kRtCausticFamilies*kRtCausticLevels;++k){
        sprintf_s(number,"%s%.9g,%.9g",k?",":"",c.caustic_centre[k/2][2*(k%2)],c.caustic_centre[k/2][2*(k%2)+1]);places+=number;
        sprintf_s(number,"%s%d,%d",k?",":"",c.caustic_origin[k/2][2*(k%2)],c.caustic_origin[k/2][2*(k%2)+1]);origins+=number;}
    places+="],";origins+="],";
    char meta[2048]{};
    sprintf_s(meta,"{\"serial\":%llu,\"texels\":%u,\"levels\":%u,\"families\":%u,\"local\":%s,\"local_low\":%s,\"unit\":%u,\"most\":%.6g,\"level_step\":%.6g,\"position\":[%.9g,%.9g,%.9g],\"sun\":[%.9g,%.9g,%.9g],\"time\":%.9g,"
        "\"shape\":[%.9g,%.9g,%.9g,%.9g],\"view\":[%.9g,%.9g,%.9g,%.9g],%s%s\"offset\":[%.9g,%.9g,%.9g,%.9g],\"photons\":%u}\n",
        static_cast<unsigned long long>(serial),c.caustic_grid[0],c.caustic_grid[1],kRtCausticFamilies,(c.caustic_local[2]&1u)?"true":"false",(c.caustic_local[2]&2u)?"true":"false",kRtCausticUnit,kRtCausticMost,kRtCausticLevelStep,c.position[0],c.position[1],c.position[2],c.sun[0],c.sun[1],c.sun[2],c.time,
        c.caustic_shape[0],c.caustic_shape[1],c.caustic_shape[2],c.caustic_shape[3],c.caustic_view[0],c.caustic_view[1],c.caustic_view[2],c.caustic_view[3],
        places.c_str(),origins.c_str(),
        c.offset[0],c.offset[1],c.offset[2],c.offset[3],std::max(c.caustic_grid[2]>>24,1u));   // « Next » 7: the photons a texel a frame (the step review's L2 of 988a5bce4)
    slot.completions.push_back([this,readback,bytes,base,meta=std::string(meta)]{
        const D3D12_RANGE range{0,static_cast<SIZE_T>(bytes)};void* memory{};
        if(FAILED(readback->Map(0,&range,&memory)) || !memory){OutputDebugStringA("caustic dump map failed: dump dropped\n");return;}
        std::ofstream file(base+L"-caustic-history.u32x4",std::ios::binary);file.write(static_cast<const char*>(memory),static_cast<std::streamsize>(bytes));file.close();
        const D3D12_RANGE none{};readback->Unmap(0,&none);
        std::error_code ignored;   // the second step review's L4: a failed write leaves no partial file behind
        if(!file){std::filesystem::remove(base+L"-caustic-history.u32x4",ignored);OutputDebugStringA("caustic dump write failed: dump dropped\n");return;}   // the step review's L3: the rows only beside a whole history
        std::ofstream rows(base+L"-caustic.json",std::ios::binary);rows.write(meta.data(),static_cast<std::streamsize>(meta.size()));rows.close();
        if(!rows){std::filesystem::remove(base+L"-caustic.json",ignored);std::filesystem::remove(base+L"-caustic-history.u32x4",ignored);OutputDebugStringA("caustic dump rows not written: dump dropped\n");return;}
        rt_path_caustics_dumped_.fetch_add(1,std::memory_order_relaxed);});
}
}
