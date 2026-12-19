// I-0117 (R2 tranche T0): the slices a BLAS takes (pure), and on the hardware device with the debug layer when present: one model's
// BLAS built from a storage-like buffer (three slices, one ineligible kept as an empty geometry), compacted once its build
// completed, ready once its copy completed; its counters; T1 a top level of its instances and rays through it; no debug-layer
// warning or error.
#include "../renderer/rt_scene.h"
#include "../renderer/raytracing_base.h"
#include "../renderer/gpu_zones.h"   // I-0128 R8a
#include "../renderer/rt_light_grid.h"   // I-0128 R8c
#include "../renderer/rt_fog.h"   // I-0144 tranche 5
#include "../renderer/place_rules.h"   // I-0144 12.1, D-0350
#include "../renderer/rt_path_medium.h"   // I-0149 T7a
#include "rt_probe.dxil.h"   // I-0117 T1 (the build folder)
#include "rt_reflect_water.dxil.h"   // I-0149 T7d (the fixes' step review L2: which programme each description holds)
#include "rt_reflect_water_medium.dxil.h"
#include <algorithm>
#include <cstddef>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

using namespace ds3native;
namespace {
void Require(bool condition,const char* what){if(!condition)throw std::runtime_error(what);}

void Eligibility() {
    MeshSlice s{};s.vertex_count=4;s.stride=16;s.index_count=6;s.index_width=2;
    Require(RtSliceEligible(s),"a quad of R16 indices");
    auto t=s;t.index_count=5;Require(!RtSliceEligible(t),"not a whole number of triangles");
    t=s;t.stride=10;Require(!RtSliceEligible(t),"a stride too small for float3");
    t=s;t.stride=14;Require(!RtSliceEligible(t),"a stride not a multiple of 4");
    t=s;t.vertex_offset=2;Require(!RtSliceEligible(t),"a vertex start not 4-byte aligned");
    t=s;t.index_width=4;t.index_offset=6;Require(!RtSliceEligible(t),"an R32 start not 4-byte aligned");
    t=s;t.index_width=3;Require(!RtSliceEligible(t),"an index width other than 2 or 4");
    t=s;t.vertex_count=0;Require(!RtSliceEligible(t),"no vertex");
    Require(RtAlign(1)==256 && RtAlign(256)==256 && RtAlign(257)==512,"256-byte alignment");
    const auto g=RtSliceGeometry(0x10000,s);
    Require(g.Triangles.VertexBuffer.StartAddress==0x10000 && g.Triangles.VertexBuffer.StrideInBytes==16 && g.Triangles.IndexFormat==DXGI_FORMAT_R16_UINT &&
        g.Triangles.IndexBuffer==0x10000 && g.Triangles.IndexCount==6 && g.Flags==D3D12_RAYTRACING_GEOMETRY_FLAG_OPAQUE,"the slice's geometry");
}

uint64_t DebugMessages(DeviceQueues& gpu) {
    if(!gpu.diagnostics)return 0;uint64_t count{};
    for(UINT64 index=0;index<gpu.diagnostics->GetNumStoredMessages();++index){SIZE_T size{};gpu.diagnostics->GetMessage(index,nullptr,&size);
        std::vector<uint8_t> bytes(size);auto* message=reinterpret_cast<D3D12_MESSAGE*>(bytes.data());
        if(SUCCEEDED(gpu.diagnostics->GetMessage(index,message,&size)) && message->Severity<=D3D12_MESSAGE_SEVERITY_WARNING){++count;std::printf("debug layer: %s\n",message->pDescription);}}
    return count;
}

// I-0117 T1: the instance records, then a top level of two instances of the model's BLAS (its quad at z = 0 and its triangle at
// z = 1), the second moved 10 along x and masked as a sun caster, built twice on one list (the second build grows it), and rays
// through it in a DXIL compute programme (rt_probe.hlsl): the instance, the geometry (the slice) and the distance each one hits.
D3D12_RESOURCE_DESC BufferOf(uint64_t bytes,D3D12_RESOURCE_FLAGS flags) {
    D3D12_RESOURCE_DESC d{};d.Dimension=D3D12_RESOURCE_DIMENSION_BUFFER;d.Width=bytes;d.Height=1;d.DepthOrArraySize=d.MipLevels=1;
    d.SampleDesc.Count=1;d.Layout=D3D12_TEXTURE_LAYOUT_ROW_MAJOR;d.Flags=flags;return d;}
Microsoft::WRL::ComPtr<ID3D12Resource> Committed(DeviceQueues& gpu,D3D12_HEAP_TYPE type,uint64_t bytes,D3D12_RESOURCE_STATES state,D3D12_RESOURCE_FLAGS flags=D3D12_RESOURCE_FLAG_NONE) {
    D3D12_HEAP_PROPERTIES heap{};heap.Type=type;const auto desc=BufferOf(bytes,flags);Microsoft::WRL::ComPtr<ID3D12Resource> r;
    if(FAILED(gpu.device->CreateCommittedResource(&heap,D3D12_HEAP_FLAG_NONE,&desc,state,nullptr,IID_PPV_ARGS(&r))))throw std::runtime_error("test buffer");
    return r;}
// T1 final review M1: the moved instance is a model built just before, its build list submitted with the top level's in one
// ExecuteCommandLists call (the case the barrier before the top level's build covers; a smoke test: the debug layer without GPU-based
// validation does not report hazards across lists).
void Tlas(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas,RtBlasRegistry& registry,ID3D12Resource* buffer,std::span<const MeshSlice> slices) {
    const auto fresh=registry.Build(gpu,buffer,slices);Require(fresh && fresh->Structure(),"a model built in the same submission");
    std::vector<RtInstance> instances(2);
    instances[0].transform={1,0,0,0, 0,1,0,0, 0,0,1,0};instances[0].blas=blas->Structure();instances[0].id=7;instances[0].mask=RtMaskView;
    instances[1].transform={1,0,0,10, 0,1,0,0, 0,0,1,0};instances[1].blas=fresh->Structure();instances[1].id=0x1000009;instances[1].mask=RtMaskSun;
    D3D12_RAYTRACING_INSTANCE_DESC records[2]{};RtFillInstanceDescs(instances,records);
    Require(records[1].Transform[0][3]==10 && records[1].InstanceID==9 && records[1].InstanceMask==RtMaskSun && records[0].AccelerationStructure==blas->Structure()->GetGPUVirtualAddress(),
        "the instance records (24-bit ids, the placement's translation in the fourth column)");
    struct Ray {float origin[3],tmax,direction[3];uint32_t mask;};
    const Ray rays[5]{{{0.5f,0.5f,-1},10,{0,0,1},0xFF},     // the first instance's quad (slice 0) at t = 1
                      {{0.25f,0.25f,2},10,{0,0,-1},0xFF},   // its triangle (slice 1) at z = 1, before the quad
                      {{10.5f,0.5f,-1},10,{0,0,1},0xFF},    // the moved instance's quad
                      {{10.5f,0.5f,-1},10,{0,0,1},RtMaskView},   // the same ray masked to the view: no hit
                      {{5,5,-1},10,{0,0,1},0xFF}};          // between them: no hit
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,512,D3D12_RESOURCE_STATE_GENERIC_READ);
    {void* mapped{};if(FAILED(upload->Map(0,nullptr,&mapped)))throw std::runtime_error("test map");
        std::memcpy(mapped,records,sizeof records);std::memcpy(static_cast<uint8_t*>(mapped)+256,rays,sizeof rays);upload->Unmap(0,nullptr);}
    auto answers=Committed(gpu,D3D12_HEAP_TYPE_DEFAULT,256,D3D12_RESOURCE_STATE_COMMON,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,256,D3D12_RESOURCE_STATE_COPY_DEST);
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),16)))throw std::runtime_error("test bindless heap");
    const uint32_t scene=heap.Allocate(gpu.CompletedValue()),ray_slot=heap.Allocate(gpu.CompletedValue()),answer_slot=heap.Allocate(gpu.CompletedValue());
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
    if(FAILED(gpu.device->CreateRootSignature(0,rt_probe_dxil,sizeof rt_probe_dxil,IID_PPV_ARGS(&root))))throw std::runtime_error("probe root");
    D3D12_COMPUTE_PIPELINE_STATE_DESC pd{};pd.pRootSignature=root.Get();pd.CS={rt_probe_dxil,sizeof rt_probe_dxil};
    if(FAILED(gpu.device->CreateComputePipelineState(&pd,IID_PPV_ARGS(&pipeline))))throw std::runtime_error("probe pipeline");
    RtTlas tlas;
    {auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        Require(tlas.Build(gpu.device5.Get(),list.Get(),upload->GetGPUVirtualAddress(),0)==0,"no instance, no build");
        (void)tlas.Build(gpu.device5.Get(),list.Get(),upload->GetGPUVirtualAddress(),1);const auto first=tlas.Bytes();
        const auto address=tlas.Build(gpu.device5.Get(),list.Get(),upload->GetGPUVirtualAddress(),2);
        Require(address && tlas.Bytes()>=first,"built for two");
        D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_UNKNOWN,D3D12_SRV_DIMENSION_RAYTRACING_ACCELERATION_STRUCTURE,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        sv.RaytracingAccelerationStructure.Location=address;gpu.device->CreateShaderResourceView(nullptr,&sv,heap.Cpu(scene));
        D3D12_SHADER_RESOURCE_VIEW_DESC rv{DXGI_FORMAT_R32_TYPELESS,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        rv.Buffer.FirstElement=64;rv.Buffer.NumElements=64;rv.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;gpu.device->CreateShaderResourceView(upload.Get(),&rv,heap.Cpu(ray_slot));
        D3D12_UNORDERED_ACCESS_VIEW_DESC av{DXGI_FORMAT_R32_TYPELESS,D3D12_UAV_DIMENSION_BUFFER};av.Buffer.NumElements=64;av.Buffer.Flags=D3D12_BUFFER_UAV_FLAG_RAW;
        gpu.device->CreateUnorderedAccessView(answers.Get(),nullptr,&av,heap.Cpu(answer_slot));
        ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);list->SetComputeRootSignature(root.Get());list->SetPipelineState(pipeline.Get());
        const uint32_t constants[6]{scene,ray_slot,answer_slot,5,BindlessIndices::none,BindlessIndices::none};list->SetComputeRoot32BitConstants(0,6,constants,0);list->Dispatch(1,1,1);
        D3D12_RESOURCE_BARRIER copy{};copy.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        copy.Transition={answers.Get(),0,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&copy);
        list->CopyBufferRegion(readback.Get(),0,answers.Get(),0,80);(void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    uint32_t a[20]{};{void* mapped{};const D3D12_RANGE read{0,80};if(FAILED(readback->Map(0,&read,&mapped)))throw std::runtime_error("test readback");
        std::memcpy(a,mapped,sizeof a);const D3D12_RANGE none{0,0};readback->Unmap(0,&none);}
    const auto t=[&](int i){float v{};std::memcpy(&v,&a[4*i+1],4);return v;};
    const auto near1=[&](int i){return t(i)>0.999f && t(i)<1.001f;};
    Require(a[0]==1 && near1(0) && a[2]==7 && a[3]==0,"the first instance's quad: instance 7, slice 0, t = 1");
    Require(a[4]==1 && near1(1) && a[6]==7 && a[7]==1,"its triangle first from above: slice 1");
    Require(a[8]==1 && near1(2) && a[10]==9 && a[11]==0,"the moved instance's quad: instance 9 (24 bits)");
    Require(a[12]==0 && a[16]==0,"the masked ray and the ray between them miss");
    std::printf("rt scene: top level %llu bytes with its scratch, five rays answered\n",static_cast<unsigned long long>(tlas.Bytes()));
    tlas.Close();
}

// I-0117 T2: the records of a skinned instance's slices (pure): the excluded slice keeps its place with no vertex, the first
// output vertices follow one another, an element past the vertex or misaligned excludes its slice.
void SkinRecords() {
    std::vector<RtSkinSlice> s(4);
    s[0].slice={0,4,16,64,6,0,0,0,1,2};s[0].mode=1;s[0].index_offset=12;
    s[1]=s[0];s[1].mode=0;
    s[2].slice={128,3,24,200,3,0,0,0,1,4};s[2].mode=2;s[2].index_offset=12;s[2].weight_offset=16;
    s[3]=s[2];s[3].weight_offset=22;   // not 4-byte aligned
    std::vector<RtSkinRecord> r;
    const uint64_t whole[]{512},short_source[]{150};
    Require(RtSkinRecords(s,whole,r)==7 && r.size()==4,"seven vertices over four records");
    Require(r[0].vertices==4 && r[0].first==0 && r[0].mode==1 && r[1].vertices==0 && r[1].first==4 && r[2].vertices==3 && r[2].first==4 && r[2].mode==2,"the records' places");
    Require(r[3].vertices==0,"a misaligned weight excludes its slice");
    Require(RtSkinRecords(s,short_source,r)==4 && r[2].vertices==0,"a slice past the source's bytes excluded");
    // T2b: a slice read from a physics stream (source 1) at its own offset; a source not given excludes its slice.
    auto streamed=s;streamed[2].source=1;streamed[2].source_offset=0;const uint64_t two[]{512,72};
    Require(RtSkinRecords(streamed,two,r)==7 && r[2].source==1 && r[2].source_offset==0 && r[2].vertices==3,"a stream's slice at its offset");
    Require(RtSkinRecords(streamed,whole,r)==4 && r[2].vertices==0,"a stream not given excludes its slice");
    // T5: a blended slice whose indices and weights are in its second stream (at 256, 8 bytes a vertex: the face's FG_A models):
    // read there; with a physics stream, or the second stream past the storage, excluded.
    auto second=s;second[2].slice.vertex_offset2=256;second[2].slice.stride2=8;second[2].blend_stream=1;second[2].index_offset=0;second[2].weight_offset=4;
    Require(RtSkinRecords(second,whole,r)==7 && r[2].vertices==3 && r[2].blend_offset==256 && r[2].blend_stride==8 && r[0].blend_stride==0,"the blend elements in the second stream");
    auto second_streamed=second;second_streamed[2].source=1;
    Require(RtSkinRecords(second_streamed,two,r)==4 && r[2].vertices==0,"the second stream with a physics stream: excluded");
    const uint64_t short_second[]{270};
    Require(RtSkinRecords(second,short_second,r)==4 && r[2].vertices==0,"the second stream past the storage: excluded");
    // I-0117 T6: a world-row slice moved by the wind, TEXCOORD1 at 12 of 24 bytes as float3 (or 16 as half4); past the vertex, or
    // misaligned, or of no known format: the slice kept without its wind.
    auto wind=s;wind[2].mode=3;wind[2].wind=RtWindFloat3;wind[2].wind_offset=12;
    Require(RtSkinRecords(wind,whole,r)==7 && r[2].vertices==3 && r[2].wind==RtWindFloat3 && r[2].wind_offset==12 && r[0].wind==0,"the wind's TEXCOORD1 at 12");
    wind[2].wind_offset=16;Require(RtSkinRecords(wind,whole,r)==7 && r[2].vertices==3 && r[2].wind==0 && r[2].wind_offset==0,"a float3 past the vertex: no wind");
    wind[2].wind=RtWindHalf4;Require(RtSkinRecords(wind,whole,r)==7 && r[2].wind==RtWindHalf4 && r[2].wind_offset==16,"a half4 at 16");
    wind[2].wind=RtWindUnorm8;wind[2].wind_offset=20;Require(RtSkinRecords(wind,whole,r)==7 && r[2].wind==RtWindUnorm8 && r[2].wind_offset==20,"a UNORM8 at 20");
    wind[2].wind=RtWindHalf4;
    wind[2].wind_offset=14;Require(RtSkinRecords(wind,whole,r)==7 && r[2].vertices==3 && r[2].wind==0,"a misaligned TEXCOORD1: no wind");
    wind[2].wind=7;wind[2].wind_offset=12;Require(RtSkinRecords(wind,whole,r)==7 && r[2].wind==0,"an unknown format: no wind");
    // I-0143 tranche 3: the frame's elements in the 24-byte vertex: NORMAL (UINT8 or half4) at 20 / 16, TANGENT and TANGENT1 UINT8;
    // a TANGENT without a NORMAL, a half TANGENT, an element past the vertex or misaligned: not read (the slice kept).
    auto framed=s;framed[2].normal_offset=20;framed[2].normal_format=RtSkinFrameUint8;framed[2].tangent_offset=12;framed[2].tangent_format=RtSkinFrameUint8;
    framed[2].tangent1_offset=16;framed[2].tangent1_format=RtSkinFrameUint8;
    Require(RtSkinRecords(framed,whole,r)==7 && r[2].vertices==3 && r[2].normal_offset==20 && r[2].tangent_offset==12 && r[2].tangent1_offset==16 &&
        r[2].frame==(1u|(1u<<2)|(1u<<4)) && r[0].frame==0,"the frame's three elements");
    framed[2].normal_offset=16;framed[2].normal_format=RtSkinFrameHalf4;
    Require(RtSkinRecords(framed,whole,r)==7 && r[2].frame==(2u|(1u<<2)|(1u<<4)),"a half NORMAL at 16");
    framed[2].normal_offset=20;Require(RtSkinRecords(framed,whole,r)==7 && r[2].vertices==3 && r[2].frame==0 && r[2].tangent_offset==0,"a half NORMAL past the vertex: no frame");
    framed[2].normal_offset=22;framed[2].normal_format=RtSkinFrameUint8;Require(RtSkinRecords(framed,whole,r)==7 && r[2].frame==0,"a misaligned NORMAL: no frame");
    framed[2].normal_offset=20;framed[2].tangent_format=RtSkinFrameHalf4;
    Require(RtSkinRecords(framed,whole,r)==7 && r[2].frame==1u && r[2].tangent1_offset==0,"a half TANGENT: the NORMAL alone");
    framed[2].normal_format=RtSkinFrameNone;framed[2].tangent_format=RtSkinFrameUint8;
    Require(RtSkinRecords(framed,whole,r)==7 && r[2].frame==0,"no NORMAL: no TANGENT either");
    // I-0149 T8v: the worms' displacement: NORMAL at 20, TEXCOORD0 at 12 (4 bytes), TEXCOORD1 at 16 as UNORM8 (4 bytes) or half4 (8); the slot ~0u
    // (Encode's); a misaligned or past-the-vertex element, an unknown format, a world-row slice, a wind or no NORMAL: the slice kept, undisplaced.
    Require(sizeof(RtSkinRecord)==128,"the record is 128 bytes");
    auto shifted=s;shifted[2].normal_offset=20;shifted[2].normal_format=RtSkinFrameUint8;shifted[2].displace=1;shifted[2].displace_uv_offset=12;
    shifted[2].displace_lift_offset=16;shifted[2].displace_lift_format=RtWindUnorm8;
    Require(RtSkinRecords(shifted,whole,r)==7 && r[2].vertices==3 && r[2].displace==~0u && r[2].displace_uv==12 && r[2].displace_lift==16 && r[2].displace_lift_format==RtWindUnorm8 &&
        r[0].displace==~0u && r[0].displace_lift_format==0 && r[1].displace==~0u,"the displacement's elements");
    shifted[2].displace_lift_format=RtWindHalf4;Require(RtSkinRecords(shifted,whole,r)==7 && r[2].displace_lift_format==RtWindHalf4 && r[2].displace_lift==16,"a half4 lift at 16");
    shifted[2].displace_lift_format=RtWindFloat3;Require(RtSkinRecords(shifted,whole,r)==7 && r[2].vertices==3 && r[2].displace_lift_format==0 && r[2].displace_lift==0 && r[2].displace_uv==0,"a float3 lift past the vertex: not displaced");
    shifted[2].displace_lift_format=RtWindBgra8;shifted[2].displace_uv_offset=14;
    Require(RtSkinRecords(shifted,whole,r)==7 && r[2].vertices==3 && r[2].displace_lift_format==0 && r[2].displace==~0u,"a misaligned TEXCOORD0: not displaced");
    shifted[2].displace_uv_offset=24;Require(RtSkinRecords(shifted,whole,r)==7 && r[2].displace_lift_format==0,"TEXCOORD0 past the vertex: not displaced");
    shifted[2].displace_uv_offset=12;shifted[2].displace_lift_offset=18;Require(RtSkinRecords(shifted,whole,r)==7 && r[2].displace_lift_format==0,"a misaligned TEXCOORD1: not displaced");
    shifted[2].displace_lift_offset=16;shifted[2].displace_lift_format=7;Require(RtSkinRecords(shifted,whole,r)==7 && r[2].vertices==3 && r[2].displace_lift_format==0,"an unknown format: not displaced");
    shifted[2].displace_lift_format=RtWindUnorm8;shifted[2].mode=3;Require(RtSkinRecords(shifted,whole,r)==7 && r[2].vertices==3 && r[2].displace_lift_format==0,"a world-row slice: not displaced");
    shifted[2].mode=2;shifted[2].wind=RtWindFloat3;shifted[2].wind_offset=12;Require(RtSkinRecords(shifted,whole,r)==7 && r[2].vertices==3 && r[2].displace_lift_format==0,"a wind: not displaced");
    shifted[2].wind=0;shifted[2].wind_offset=0;shifted[2].normal_format=RtSkinFrameNone;
    Require(RtSkinRecords(shifted,whole,r)==7 && r[2].vertices==3 && r[2].displace_lift_format==0 && r[2].displace==~0u,"no NORMAL: not displaced");
    shifted[2].normal_format=RtSkinFrameUint8;shifted[2].displace=0;Require(RtSkinRecords(shifted,whole,r)==7 && r[2].displace_lift_format==0,"a slice without the displacement: none");
}

// I-0117 T6: the Grass programmes' wind on the CPU, transcribed from GXFlver_GrassSpcBumpDOL_GBuf's DXBC instruction by
// instruction apart from rt_skin.hlsl: the world position w moved by TEXCOORD1 t and the block's winds.
std::array<float,3> WindReference(const RtWindBlock& block,const float w[3],const float t[3]) {
    const auto row=[&](int k){std::array<float,4> r{};std::memcpy(r.data(),block.data()+16*(k-8),16);return r;};
    const auto bits=[](uint32_t b){float f{};std::memcpy(&f,&b,4);return f;};
    const float k442=bits(0x39E7C943u),tau=bits(0x40C90FDBu),pi=bits(0x40490FDBu),inv_tau=bits(0x3E22F983u);
    const auto sfrac=[](float x){const float a=std::fabs(x),f=a-std::floor(a);return x>=-x?f:-f;};
    std::array<float,4> size{};std::memcpy(size.data(),block.data()+kRtWindForceBytes,16);
    int32_t n[2]{};std::memcpy(n,block.data(),8);const int nd=(std::min)(n[0],8),np=(std::min)(n[1],8);
    const float r0x=1.f/std::sqrt(size[1]),dist=std::sqrt(w[0]*w[0]+w[2]*w[2]);
    const auto gust=[&](const std::array<float,4>& noise,float time){const float a=sfrac((time*noise[2]+dist*noise[3])*k442)*tau-pi;
        float s=std::sin(a)*0.5f+0.5f;const float s3=s*s*s;s=(s*(s*6-15)+10)*s3;return s*(noise[1]-noise[0])+noise[0];};
    float ax=0,az=0;
    for(int i=0;i<nd;++i){const auto F=row(9+i),P=row(33+i),N=row(41+i);
        const float k=gust(N,F[3]),f[3]{k*F[0],k*F[1],k*F[2]};
        const float d[3]{w[0]-P[0],w[1]-P[1],w[2]-P[2]},d2=d[0]*d[0]+d[1]*d[1]+d[2]*d[2],len=d2>0?std::sqrt(d2):0;
        const float fade=P[3]>0?(std::max)(1-len/(std::max)(bits(0x38D1B717u),P[3]),0.f):1;
        const float f2=f[0]*f[0]+f[1]*f[1]+f[2]*f[2],inv=f2>0?1/std::sqrt(f2):0;
        const float ph=t[2]*F[3]*10+(t[0]*tau-(f[0]*inv*w[0]+f[1]*inv*w[1]+f[2]*inv*w[2]));
        const float c=std::sin(sfrac(ph*inv_tau)*tau);
        if(F[3]>0){ax+=(c*f[0]*fade+fade*f[0]*t[1]*10)*r0x;az+=(c*f[2]*fade+fade*f[2]*t[1]*10)*r0x;}}
    for(int j=0;j<np;++j){const auto PP=row(17+j),PF=row(25+j),NP=row(49+j),DE=row(57+j),AT=row(65+j);
        const float k=gust(NP,PP[3]),g[3]{k*PF[0],k*PF[1],k*PF[2]};
        const float d[3]{w[0]-PP[0],w[1]-PP[1],w[2]-PP[2]},d2=d[0]*d[0]+d[1]*d[1]+d[2]*d[2];const bool apart=d2>0;
        float fx=0,fz=0,rl=0,rx=d[0],rz=d[2];
        if(apart){const float r=1/std::sqrt(d[0]*d[0]+d[2]*d[2]);fx=d[0]*r;fz=d[2]*r;rl=std::sqrt(d2);rx=d[0]/rl;rz=d[2]/rl;}
        float ex=0,ez=0;if(DE[0]*DE[0]+DE[1]*DE[1]+DE[2]*DE[2]>0){const float r=1/std::sqrt(DE[0]*DE[0]+DE[2]*DE[2]);ex=DE[0]*r;ez=DE[2]*r;}
        const bool aimed=DE[3]>0;const float cone=(std::clamp)((ex*fx+ez*fz)*bits(0x3F4CCCCDu)+bits(0x3E4CCCCDu),0.f,1.f);
        const float px=aimed?ex:fx,pz=aimed?ez:fz,lx=aimed?ex:rx,lz=aimed?ez:rz,lw=aimed?cone:1;
        const float fade=lw*(1-(std::min)(rl/(std::max)(g[1],bits(0x3A83126Fu)),1.f));
        const float c=std::sin(sfrac((10*PP[3]-2*rl)*inv_tau)*tau),m=g[2]*(1-c)+c,bx=lx*10*t[1],bz=lz*10*t[1];
        const float ox=bx*AT[0]*fade+(px*(g[0]*fade)*m+g[0]*bx*fade),oz=bz*AT[0]*fade+(pz*(g[0]*fade)*m+g[0]*bz*fade);
        if(fade>0 && apart && PP[3]>0){ax+=ox*r0x;az+=oz*r0x;}}
    const float vx=ax/std::sqrt(ax*ax+1),vz=az/std::sqrt(az*az+1),y=std::sqrt((std::max)(1-(vx*vx+vz*vz),0.f))-1,h=t[1]*size[1];
    return {w[0]+vx*h,w[1]+y*h,w[2]+vz*h};
}

// I-0117 T6: a placed instance moved by the wind on the hardware device: four quads placed by the world row (lifted by 1 in z),
// their TEXCOORD1 as float3, half4, R8G8B8A8_UNORM (the grass's FLVER UV1) and B8G8R8A8_UNORM, one directional and one point wind; the skinned positions read back equal the CPU's
// transcription, the BLAS built over them; the same wind again skins nothing; with no wind block the placed positions.
void Wind(DeviceQueues& gpu) {
    std::vector<uint8_t> bytes(512,0);
    const float phases[4]{0.25f,0.5f,0.125f,0.375f},weights[4]{0.25f,0.5f,0.75f,0.125f};
    const uint16_t halves[4][2]{{0x3400,0x3400},{0x3800,0x3800},{0x3000,0x3A00},{0x3600,0x3000}};   // the same phases and weights
    for(int v=0;v<4;++v){const float p[3]{float(v==1 || v==2),float(v>=2),0};
        std::memcpy(bytes.data()+24*v,p,12);const float t[3]{phases[v],weights[v],0.5f};std::memcpy(bytes.data()+24*v+12,t,12);
        std::memcpy(bytes.data()+128+24*v,p,12);const uint16_t h[4]{halves[v][0],halves[v][1],0x3800,0};std::memcpy(bytes.data()+128+24*v+12,h,8);}
    // The third quad (stride 16): TEXCOORD1 as bytes over 255.
    const uint8_t unorm[4][4]{{64,128,128,0},{128,64,128,0},{32,191,128,0},{96,32,128,0}};
    for(int v=0;v<4;++v){const float p[3]{float(v==1 || v==2),float(v>=2),0};std::memcpy(bytes.data()+256+16*v,p,12);std::memcpy(bytes.data()+256+16*v+12,unorm[v],4);
        // The fourth (stride 16, at 336) the same bytes as B8G8R8A8_UNORM: x the third byte, z the first.
        std::memcpy(bytes.data()+336+16*v,p,12);std::memcpy(bytes.data()+336+16*v+12,unorm[v],4);}
    const uint16_t quad[6]{0,1,2,0,2,3};std::memcpy(bytes.data()+96,quad,sizeof quad);std::memcpy(bytes.data()+224,quad,sizeof quad);std::memcpy(bytes.data()+320,quad,sizeof quad);std::memcpy(bytes.data()+400,quad,sizeof quad);
    const auto buffer=gpu.CreateStreamed(BufferOf(bytes.size(),D3D12_RESOURCE_FLAG_NONE),D3D12_RESOURCE_STATE_COMMON,PlacedKind::Buffer);
    {auto staging=gpu.AllocateStaging(bytes.size(),4);std::memcpy(staging.cpu,bytes.data(),bytes.size());
        auto recording=gpu.RecordIngress();recording.List()->CopyBufferRegion(buffer.Get(),0,staging.resource,staging.offset,bytes.size());
        D3D12_RESOURCE_BARRIER barrier{};barrier.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        barrier.Transition={buffer.Get(),D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,D3D12_RESOURCE_STATE_COPY_DEST,
            static_cast<D3D12_RESOURCE_STATES>(D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER|D3D12_RESOURCE_STATE_INDEX_BUFFER|D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE)};
        recording.List()->ResourceBarrier(1,&barrier);recording.Keep(std::move(staging.lease));(void)recording.Commit();}
    auto slices=std::make_shared<std::vector<RtSkinSlice>>(4);
    (*slices)[0].slice={0,4,24,96,6,0,0,0,1,2};(*slices)[0].mode=3;(*slices)[0].wind=RtWindFloat3;(*slices)[0].wind_offset=12;
    (*slices)[1].slice={128,4,24,224,6,0,0,0,1,2};(*slices)[1].mode=3;(*slices)[1].wind=RtWindHalf4;(*slices)[1].wind_offset=12;
    (*slices)[2].slice={256,4,16,320,6,0,0,0,1,2};(*slices)[2].mode=3;(*slices)[2].wind=RtWindUnorm8;(*slices)[2].wind_offset=12;
    (*slices)[3].slice={336,4,16,400,6,0,0,0,1,2};(*slices)[3].mode=3;(*slices)[3].wind=RtWindBgra8;(*slices)[3].wind_offset=12;
    auto block=std::make_shared<RtWindBlock>();
    const auto put=[&](int row,std::array<float,4> v){std::memcpy(block->data()+16*(row-8),v.data(),16);};
    {const int32_t loops[4]{1,1,0,0};std::memcpy(block->data(),loops,16);}
    put(9,{0.3f,0,0.5f,12.5f});put(33,{0,0,0,0});put(41,{0.4f,0.9f,0.7f,0.05f});                  // a directional wind, no range
    put(17,{0.5f,0,-2,3});put(25,{0.6f,10,0.3f,0});put(49,{0.5f,1,0.2f,0.1f});put(57,{0,0,0,0});put(65,{0.2f,0,0,0});   // a point wind, radial
    {const float size[4]{0,1.5f,0,0};std::memcpy(block->data()+kRtWindForceBytes,size,16);}
    RtSkinnedInstance item;item.blas=std::make_shared<RtSkinnedBlas>();item.source=buffer;item.slices=slices;item.id=(1u<<23)|7;item.mask=RtMaskView;
    item.world={1,0,0,0, 0,1,0,0, 0,0,1,1};item.wind=block;item.generation={1,0};
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,64*1024,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtSkinner::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>64*1024)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;return r;};
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,192,D3D12_RESOURCE_STATE_COPY_DEST);
    RtSkinner skinner;
    // One frame: the instance skinned (or not); its sixteen positions read back.
    const auto frame=[&](RtSkinCounters& counters){
        used=0;std::vector<RtInstance> out;
        auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        skinner.Encode(gpu,list.Get(),allocate,std::span<const RtSkinnedInstance>(&item,1),out,counters,nullptr,0.f);
        Require(out.size()==1 && out[0].blas && out[0].id==item.id,"one instance");
        D3D12_RESOURCE_BARRIER copy{};copy.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;   // the positions decay to COMMON between submissions
        copy.Transition={item.blas->positions.Get(),0,counters.vertices?D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE:D3D12_RESOURCE_STATE_COMMON,D3D12_RESOURCE_STATE_COPY_SOURCE};
        if(counters.vertices)list->ResourceBarrier(1,&copy);
        list->CopyBufferRegion(readback.Get(),0,item.blas->positions.Get(),0,192);(void)recording.Commit();
        gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
        std::array<float,48> p{};void* read{};const D3D12_RANGE range{0,192};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(p.data(),read,192);const D3D12_RANGE none{0,0};readback->Unmap(0,&none);return p;};
    const auto rest=[&](int v){return std::array<float,3>{float(v%4==1 || v%4==2),float(v%4>=2),1};};
    RtSkinCounters c1{};auto p=frame(c1);
    Require(c1.builds==1 && c1.vertices==16 && c1.winds==1 && c1.wind_vertices==16 && c1.failed==0,"built once, sixteen vertices moved by the wind");
    float largest{};
    for(int v=0;v<16;++v){const auto w=rest(v);float t[3]{phases[v%4],weights[v%4],0.5f};
        if(v>=8)for(int k=0;k<3;++k)t[k]=float(unorm[v%4][v>=12?2-k:k])/255.f;
        const auto want=WindReference(*block,w.data(),t);
        for(int k=0;k<3;++k){Require(std::fabs(p[3*v+k]-want[k])<2e-3f,"the GPU's wind is the CPU's transcription");largest=(std::max)(largest,std::fabs(want[k]-w[k]));}}
    Require(largest>0.01f,"the wind moves the quads");
    RtSkinCounters c2{};p=frame(c2);Require(c2.vertices==0 && c2.refits==0,"the same wind: nothing skinned again");
    // No wind block: the placed positions (a new generation), refitted.
    item.wind=nullptr;item.generation={2,0};RtSkinCounters c3{};p=frame(c3);
    Require(c3.refits==1 && c3.winds==0,"refitted without the wind");
    for(int v=0;v<16;++v){const auto w=rest(v);for(int k=0;k<3;++k)Require(std::fabs(p[3*v+k]-w[k])<1e-5f,"the placed positions without a wind block");}
    // The final review's M1: an instance that cannot be skinned (its BLAS failed) with its storage's BLAS is traced at its placement
    // in its rest pose; without one, left out.
    {item.rest=readback;item.blas->failed=true;std::vector<RtInstance> out;RtSkinCounters c{};used=0;
        auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        skinner.Encode(gpu,list.Get(),allocate,std::span<const RtSkinnedInstance>(&item,1),out,c,nullptr,0.f);
        Require(out.size()==1 && out[0].blas==item.rest && !out[0].positions && out[0].transform==item.world && out[0].id==item.id && c.failed==1,"the instance in its rest pose");
        item.rest=nullptr;out.clear();skinner.Encode(gpu,list.Get(),allocate,std::span<const RtSkinnedInstance>(&item,1),out,c,nullptr,0.f);
        Require(out.empty(),"left out without a rest structure");(void)recording.Commit();gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();}
    std::printf("rt scene: the wind's largest move %.3f m, matched by the GPU\n",largest);
    upload->Unmap(0,nullptr);skinner.Close();
}

// I-0143 tranche 3: the skinned frames on the hardware device. A rigid quad (stride 24: NORMAL (0, 0, 1) at 12 naming row 1,
// TANGENT (1, 0, 0) of sign -1 at 16, TANGENT1 (0, 1, 0) of sign +1 at 20) and a blended triangle (stride 32: half rows 0 and 1, its
// NORMAL (1, 0, 0) as half4 at 20, no tangent); row 1 turns 90 degrees about z. The frames after the seven positions (byte 84),
// encoded as the vertex programmes decode R8G8B8A8_UINT: the quad's N (0, 0, 1), T (0, 1, 0) sign -1, T1 (-1, 0, 0) sign +1; the
// triangle's N halfway, (1, 1, 0) / sqrt 2, its tangents absent. Then the quad with the cancel (row 1 turns 90 degrees about x):
// the cancel's turn first, then the palette's (the two do not commute). Then RtSkinner's gate for `framed` (no frames written), on
// this posed instance: the collect's framed instances (mode-3 wind slices) set no frame element.
void SkinnedFrames(DeviceQueues& gpu) {
    std::vector<uint8_t> bytes(512,0);
    for(int v=0;v<4;++v){const float p[3]{float(v==1 || v==2),float(v>=2),0};std::memcpy(bytes.data()+24*v,p,12);
        const uint8_t n[4]{127,127,254,1},t[4]{254,127,127,0},t1[4]{127,254,127,254};
        std::memcpy(bytes.data()+24*v+12,n,4);std::memcpy(bytes.data()+24*v+16,t,4);std::memcpy(bytes.data()+24*v+20,t1,4);}
    const uint16_t quad[6]{0,1,2,0,2,3};std::memcpy(bytes.data()+96,quad,sizeof quad);
    for(int v=0;v<3;++v){const float p[3]{20.f+float(v==1),float(v==2),0};std::memcpy(bytes.data()+128+32*v,p,12);
        const uint8_t i[4]{0,1,0,0},w[4]{255,255,0,0};const uint16_t n[4]{0x3C00,0,0,0};
        std::memcpy(bytes.data()+128+32*v+12,i,4);std::memcpy(bytes.data()+128+32*v+16,w,4);std::memcpy(bytes.data()+128+32*v+20,n,8);}
    const uint32_t triangle[3]{0,1,2};std::memcpy(bytes.data()+224,triangle,sizeof triangle);
    const auto buffer=gpu.CreateStreamed(BufferOf(bytes.size(),D3D12_RESOURCE_FLAG_NONE),D3D12_RESOURCE_STATE_COMMON,PlacedKind::Buffer);
    {auto staging=gpu.AllocateStaging(bytes.size(),4);std::memcpy(staging.cpu,bytes.data(),bytes.size());
        auto recording=gpu.RecordIngress();recording.List()->CopyBufferRegion(buffer.Get(),0,staging.resource,staging.offset,bytes.size());
        D3D12_RESOURCE_BARRIER barrier{};barrier.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        barrier.Transition={buffer.Get(),D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,D3D12_RESOURCE_STATE_COPY_DEST,
            static_cast<D3D12_RESOURCE_STATES>(D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER|D3D12_RESOURCE_STATE_INDEX_BUFFER|D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE)};
        recording.List()->ResourceBarrier(1,&barrier);recording.Keep(std::move(staging.lease));(void)recording.Commit();}
    auto slices=std::make_shared<std::vector<RtSkinSlice>>(2);
    auto& q=(*slices)[0];q.slice={0,4,24,96,6,0,0,0,1,2};q.mode=1;q.index_offset=12;
    q.normal_offset=12;q.normal_format=RtSkinFrameUint8;q.tangent_offset=16;q.tangent_format=RtSkinFrameUint8;q.tangent1_offset=20;q.tangent1_format=RtSkinFrameUint8;
    auto& tr=(*slices)[1];tr.slice={128,3,32,224,3,0,0,0,1,4};tr.mode=2;tr.index_offset=12;tr.weight_offset=16;tr.normal_offset=20;tr.normal_format=RtSkinFrameHalf4;
    RtSkinnedInstance item;item.blas=std::make_shared<RtSkinnedBlas>();item.source=buffer;item.slices=slices;item.id=(1u<<23)|9;item.mask=RtMaskView;
    item.palettes[0]=std::make_shared<RtPoseRows>(RtPoseRows{{1,0,0,0, 0,1,0,0, 0,0,1,0},{0,-1,0,0, 1,0,0,0, 0,0,1,0}});item.generation={1,0};
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,64*1024,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtSkinner::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>64*1024)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;return r;};
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,256,D3D12_RESOURCE_STATE_COPY_DEST);
    RtSkinner skinner;
    // One frame: skinned, its instance's frames byte, its positions and frames read back (7 x 12 + 7 x 12 bytes).
    const auto frame=[&](uint32_t& frames){
        used=0;std::vector<RtInstance> out;RtSkinCounters counters{};
        auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        skinner.Encode(gpu,list.Get(),allocate,std::span<const RtSkinnedInstance>(&item,1),out,counters,nullptr,0.f);
        Require(out.size()==1 && counters.vertices==7 && counters.failed==0,"skinned: seven vertices");frames=out[0].frames;
        D3D12_RESOURCE_BARRIER copy{};copy.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        copy.Transition={item.blas->positions.Get(),0,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&copy);
        const uint64_t copied=(std::min)(uint64_t(168),item.blas->positions_bytes);
        list->CopyBufferRegion(readback.Get(),0,item.blas->positions.Get(),0,copied);(void)recording.Commit();
        gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
        std::array<uint32_t,42> p{};void* read{};const D3D12_RANGE range{0,static_cast<SIZE_T>(copied)};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(p.data(),read,copied);const D3D12_RANGE none{0,0};readback->Unmap(0,&none);return p;};
    const auto word=[](uint32_t x,uint32_t y,uint32_t z,uint32_t w){return x|(y<<8)|(z<<16)|(w<<24);};
    uint32_t frames{};auto p=frame(frames);
    Require(frames==84 && item.blas->frames==84 && item.blas->positions_bytes>=168,"the frames after the seven positions");
    for(int v=0;v<4;++v)Require(p[21+3*v]==word(127,127,254,127) && p[22+3*v]==word(127,254,127,0) && p[23+3*v]==word(0,127,127,254),"the quad's frame turned by its row");
    for(int v=4;v<7;++v)Require(p[21+3*v]==word(217,217,127,127) && p[22+3*v]==kRtSkinFrameAbsent && p[23+3*v]==kRtSkinFrameAbsent,"the triangle's NORMAL halfway, no tangent");
    // The cancel first (step review L1): N (0, 0, 1) by x then z: (1, 0, 0); T (1, 0, 0): (0, 1, 0); T1 (0, 1, 0): (0, 0, 1). The
    // other order would give (0, -1, 0), (0, 0, 1) and (-1, 0, 0) for N, T and T1.
    {auto cancelled=std::make_shared<std::vector<RtSkinSlice>>(*slices);(*cancelled)[0].cancel=1;item.slices=cancelled;
        item.palettes[2]=std::make_shared<RtPoseRows>(RtPoseRows{{1,0,0,0, 0,1,0,0, 0,0,1,0},{1,0,0,0, 0,0,-1,0, 0,1,0,0}});item.generation={1,1};
        p=frame(frames);
        for(int v=0;v<4;++v)Require(p[21+3*v]==word(254,127,127,127) && p[22+3*v]==word(127,254,127,0) && p[23+3*v]==word(127,127,254,254),"the cancel's turn before the palette's");}
    // The gate for a placed model moved by the wind (it keeps its frame by the placement): none written (a new BLAS).
    {item.blas=std::make_shared<RtSkinnedBlas>();item.framed=true;item.generation={2,0};std::vector<RtInstance> out;RtSkinCounters c{};used=0;
        auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        skinner.Encode(gpu,list.Get(),allocate,std::span<const RtSkinnedInstance>(&item,1),out,c,nullptr,0.f);(void)recording.Commit();gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
        Require(out.size()==1 && out[0].frames==~0u && item.blas->frames==~0u && item.blas->positions_bytes==RtAlign(84),"framed: no skinned frames");}
    std::printf("rt scene: the skinned frames turned by their rows\n");
    upload->Unmap(0,nullptr);skinner.Close();
}

// I-0149 T8v (the worms): the displacement on the hardware device. A rigid quad (stride 32: NORMAL (1, 0.5, 0.5) unnormalised at 12 naming row 0,
// TEXCOORD0 R16G16_SINT at 16, TEXCOORD1 R8G8B8A8_UNORM at 20) by a row turning 90 degrees about z, scaled by 2 and moved, a 2x2 map of four reds
// sampled at texel centres (linear, wrap): each position equals the CPU's world = M p + h (M3x3 n), h = D x TEXCOORD1.x x height; the time moving the
// map by whole texels skins again (a new texel); the same time and pose not; with no heap the placed positions.
void Displaced(DeviceQueues& gpu) {
    const int16_t uv[4][2]{{512,512},{1536,512},{1536,1536},{-512,1536}};const uint8_t normal[4]{254,191,191,0},lifts[4]{255,128,255,64},reds[4]{64,128,192,255};   // the fourth step review's L5: a negative TEXCOORD0 word (its sign extended)
    std::vector<uint8_t> bytes(256,0);
    for(int v=0;v<4;++v){const float p[3]{float(v==1 || v==2),float(v>=2),0.25f*float(v)};std::memcpy(bytes.data()+32*v,p,12);
        const uint8_t l[4]{lifts[v],0,0,0};std::memcpy(bytes.data()+32*v+12,normal,4);std::memcpy(bytes.data()+32*v+16,uv[v],4);std::memcpy(bytes.data()+32*v+20,l,4);
        const uint8_t bones[4]{0,1,0,0},weights[4]{191,64,0,0};std::memcpy(bytes.data()+32*v+24,bones,4);std::memcpy(bytes.data()+32*v+28,weights,4);}   // the final review's M1: mode 2's
    const uint16_t quad[6]{0,1,2,0,2,3};std::memcpy(bytes.data()+128,quad,sizeof quad);
    const auto buffer=gpu.CreateStreamed(BufferOf(bytes.size(),D3D12_RESOURCE_FLAG_NONE),D3D12_RESOURCE_STATE_COMMON,PlacedKind::Buffer);
    {auto staging=gpu.AllocateStaging(bytes.size(),4);std::memcpy(staging.cpu,bytes.data(),bytes.size());
        auto recording=gpu.RecordIngress();recording.List()->CopyBufferRegion(buffer.Get(),0,staging.resource,staging.offset,bytes.size());
        D3D12_RESOURCE_BARRIER barrier{};barrier.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        barrier.Transition={buffer.Get(),D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,D3D12_RESOURCE_STATE_COPY_DEST,
            static_cast<D3D12_RESOURCE_STATES>(D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER|D3D12_RESOURCE_STATE_INDEX_BUFFER|D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE)};
        recording.List()->ResourceBarrier(1,&barrier);recording.Keep(std::move(staging.lease));(void)recording.Commit();}
    // The 2x2 map (R8G8B8A8_UNORM, row y at 256 y bytes of its staging): its texel (x, y) red reds[2 y + x].
    D3D12_HEAP_PROPERTIES heap_default{};heap_default.Type=D3D12_HEAP_TYPE_DEFAULT;Microsoft::WRL::ComPtr<ID3D12Resource> map;
    auto texels=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,4096,D3D12_RESOURCE_STATE_GENERIC_READ);
    {void* mapped{};if(FAILED(texels->Map(0,nullptr,&mapped)))throw std::runtime_error("test map");
        for(int y=0;y<2;++y)for(int x=0;x<2;++x){const uint32_t t=reds[2*y+x];std::memcpy(static_cast<uint8_t*>(mapped)+256*y+4*x,&t,4);}texels->Unmap(0,nullptr);}
    D3D12_RESOURCE_DESC td{};td.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;td.Width=td.Height=2;td.DepthOrArraySize=td.MipLevels=1;td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;
    if(FAILED(gpu.device->CreateCommittedResource(&heap_default,D3D12_HEAP_FLAG_NONE,&td,D3D12_RESOURCE_STATE_COPY_DEST,nullptr,IID_PPV_ARGS(&map))))throw std::runtime_error("test texture");
    D3D12_DESCRIPTOR_HEAP_DESC cd{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,1,D3D12_DESCRIPTOR_HEAP_FLAG_NONE};Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> cpu_heap;
    if(FAILED(gpu.device->CreateDescriptorHeap(&cd,IID_PPV_ARGS(&cpu_heap))))throw std::runtime_error("test cpu heap");
    gpu.device->CreateShaderResourceView(map.Get(),nullptr,cpu_heap->GetCPUDescriptorHandleForHeapStart());
    {auto recording=gpu.RecordIngress();
        D3D12_TEXTURE_COPY_LOCATION dst{map.Get(),D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX};dst.SubresourceIndex=0;
        D3D12_TEXTURE_COPY_LOCATION src{texels.Get(),D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT};src.PlacedFootprint.Footprint={DXGI_FORMAT_R8G8B8A8_UNORM,2,2,1,256};
        recording.List()->CopyTextureRegion(&dst,0,0,0,&src,nullptr);
        D3D12_RESOURCE_BARRIER b{};b.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        b.Transition={map.Get(),0,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE};recording.List()->ResourceBarrier(1,&b);
        (void)recording.Commit();gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();}
    const float speed=0.5f;float height=0.5f;   // `height` the CPU reference's (the sixth step review's M1 changes it with the set's)
    auto slices=std::make_shared<std::vector<RtSkinSlice>>(1);
    auto& q=(*slices)[0];q.slice={0,4,32,128,6,0,0,0,1,2};q.mode=1;q.index_offset=12;q.normal_offset=12;q.normal_format=RtSkinFrameUint8;
    q.displace=1;q.displace_uv_offset=16;q.displace_lift_offset=20;q.displace_lift_format=RtWindUnorm8;
    auto set=std::make_shared<RtMaterialSet>();set->buffer=buffer;set->slices.resize(1);
    {auto& d=set->slices[0].displace;d.view=cpu_heap->GetCPUDescriptorHandleForHeapStart();d.texture=std::make_shared<int>(1);d.tiling={1,1,0,0};d.speed=speed;d.height=height;
        d.uv_offset=16;d.lift_offset=20;d.lift_format=RtWindUnorm8;d.on=true;}
    RtSkinnedInstance item;item.blas=std::make_shared<RtSkinnedBlas>();item.source=buffer;item.slices=slices;item.materials=set;item.id=(1u<<23)|11;item.mask=RtMaskView;
    const float row[12]{0,-2,0,5, 2,0,0,6, 0,0,2,7},second[12]{1,0,0,-1, 0,1,0,2, 0,0,1,0.5f};
    std::array<float,12> pose{},pose1{};std::memcpy(pose.data(),row,sizeof row);std::memcpy(pose1.data(),second,sizeof second);
    item.palettes[0]=std::make_shared<RtPoseRows>(RtPoseRows{pose,pose1});item.generation={1,0};
    // The CPU reference's matrix, VC_TexScroll_0 and tiling (the final review's M1: mode 2's blended matrix, a scroll and a tiling not the identity).
    std::array<float,12> M{};std::memcpy(M.data(),row,sizeof row);std::array<float,4> S{1,1,0,0},Tl{1,1,0,0};const float tolerance=1e-4f;bool swapped=false;
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,64*1024,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtSkinner::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>64*1024)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;return r;};
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,192,D3D12_RESOURCE_STATE_COPY_DEST);
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),16)))throw std::runtime_error("test bindless heap");
    RtSkinner skinner;
    // One frame: the instance skinned (or not) at `time` with the heap (or none); its four positions read back (I-0149 T8x: `reading` bytes of
    // them into `wide`, 48 but for the two-record step, whose second record's four are wide[12..24)).
    uint32_t reading=48;std::array<float,24> wide{};
    const auto frame=[&](float time,BindlessHeap* with,RtSkinCounters& counters){
        used=0;std::vector<RtInstance> out;
        auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        skinner.Encode(gpu,list.Get(),allocate,std::span<const RtSkinnedInstance>(&item,1),out,counters,with,time);
        Require(out.size()==1 && out[0].blas && counters.failed==0,"one instance");
        D3D12_RESOURCE_BARRIER copy{};copy.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;   // the positions decay to COMMON between submissions
        copy.Transition={item.blas->positions.Get(),0,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_COPY_SOURCE};
        if(counters.vertices)list->ResourceBarrier(1,&copy);
        list->CopyBufferRegion(readback.Get(),0,item.blas->positions.Get(),0,reading);(void)recording.Commit();
        gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
        std::array<float,12> p{};void* read{};const D3D12_RANGE range{0,reading};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        wide={};std::memcpy(wide.data(),read,reading);std::memcpy(p.data(),read,48);const D3D12_RANGE none{0,0};readback->Unmap(0,&none);return p;};
    // The CPU's world for vertex v at `time` (displaced or only placed): the map's texel at the wrapped coordinate (texel centres: exact).
    const auto want=[&](int v,float time,bool displaced){
        const float p[3]{float(v==1 || v==2),float(v>=2),0.25f*float(v)};std::array<float,3> w{};
        for(int k=0;k<3;++k)w[k]=M[4*k]*p[0]+M[4*k+1]*p[1]+M[4*k+2]*p[2]+M[4*k+3];
        if(!displaced)return w;
        // The map sampled linearly with wrap (texel centres at 0.25, 0.75): exact at a centre, within the filter's precision between.
        const auto sample=[&](float u,float t){const float x=u*2.f-0.5f,y=t*2.f-0.5f,fx=x-std::floor(x),fy=y-std::floor(y);
            const auto at=[&](int i,int j){return float(reds[2*(((j%2)+2)%2)+(((i%2)+2)%2)])/255.f;};const int i=int(std::floor(x)),j=int(std::floor(y));
            return (1-fy)*((1-fx)*at(i,j)+fx*at(i+1,j))+fy*((1-fx)*at(i,j+1)+fx*at(i+1,j+1));};
        float u=float(uv[v][0])/2048.f*S[0]+S[2],t=float(uv[v][1])/2048.f*S[1]+S[3];
        if(swapped){u=(float(uv[v][0])/2048.f+time*speed)*Tl[0]+Tl[2];t=(float(uv[v][1])/2048.f+time*speed)*Tl[1]+Tl[3];u=u*S[0]+S[2];t=t*S[1]+S[3];}   // the wrong order, for the test's own check
        else{u=(u+time*speed)*Tl[0]+Tl[2];t=(t+time*speed)*Tl[1]+Tl[3];}
        const float h=sample(u,t)*(float(lifts[v])/255.f)*height;
        float n[3];for(int k=0;k<3;++k)n[k]=(float(normal[k])-127.f)/127.f;
        for(int k=0;k<3;++k)w[k]+=h*(M[4*k]*n[0]+M[4*k+1]*n[1]+M[4*k+2]*n[2]);
        return w;};
    const auto matches=[&](const std::array<float,12>& p,float time,bool displaced){
        for(int v=0;v<4;++v){const auto w=want(v,time,displaced);for(int k=0;k<3;++k)if(!(std::fabs(p[3*v+k]-w[k])<=tolerance*(std::max)(1.f,std::fabs(w[k]))))return false;}
        return true;};
    RtSkinCounters c1{};auto p=frame(0.f,&heap,c1);
    Require(c1.builds==1 && c1.vertices==4 && c1.displaced==1 && c1.displaced_vertices==4,"built once: four vertices displaced");
    Require(matches(p,0.f,true),"the GPU's displaced positions are the CPU's");
    float largest{};for(int v=0;v<4;++v){const auto a=want(v,0.f,true),b=want(v,0.f,false);for(int k=0;k<3;++k)largest=(std::max)(largest,std::fabs(a[k]-b[k]));}
    Require(largest>0.05f && !matches(p,0.f,false),"the displacement moves the quad");
    // A new time with the same pose: skinned again (the map slid by a whole texel, wrapped), refitted.
    RtSkinCounters c2{};p=frame(1.f,&heap,c2);
    Require(c2.vertices==4 && c2.refits==1 && c2.displaced==1 && matches(p,1.f,true) && !matches(p,0.f,true),"a new time: skinned again, at the new texels");
    // The same time and pose: nothing skinned.
    RtSkinCounters c3{};p=frame(1.f,&heap,c3);
    Require(c3.vertices==0 && c3.refits==0 && c3.displaced==0 && matches(p,1.f,true),"the same time and pose: not skinned again");
    // The fifth step review's M1 and L2: the same pose and time with a set that displaces nothing: skinned again, placed; then not again
    // (no candidate); a set that displaces again: skinned again, displaced.
    {auto flat=std::make_shared<RtMaterialSet>(*set);flat->slices[0].displace.on=false;item.materials=flat;
        RtSkinCounters c5{};p=frame(1.f,&heap,c5);Require(c5.vertices==4 && c5.displaced==0 && matches(p,1.f,false),"a set without the displacement: skinned again, placed");
        RtSkinCounters c6{};p=frame(1.f,&heap,c6);Require(c6.vertices==0 && matches(p,1.f,false),"the same set: not skinned again");
        item.materials=std::make_shared<RtMaterialSet>(*set);RtSkinCounters c7{};p=frame(1.f,&heap,c7);
        Require(c7.vertices==4 && c7.displaced==1 && matches(p,1.f,true),"a displacing set at the same time: skinned again, displaced");
        // The sixth's M1: a set made again, both displacing (another height), the time standing still: skinned again at its height.
        auto higher=std::make_shared<RtMaterialSet>(*set);higher->slices[0].displace.height=0.25f;item.materials=higher;height=0.25f;
        RtSkinCounters c8{};p=frame(1.f,&heap,c8);Require(c8.vertices==4 && c8.displaced==1 && matches(p,1.f,true),"a set made again at the same time: its own height");
        // The sixth's L3: a candidate set whose record displaces nothing (its map's view not made): placed once, then `still` (new times, no skinning).
        auto blind=std::make_shared<RtMaterialSet>(*set);blind->slices[0].displace.view={};item.materials=blind;
        RtSkinCounters c9{};p=frame(2.f,&heap,c9);Require(c9.vertices==4 && c9.displaced==0 && matches(p,2.f,false),"positions written displaced made again placed");
        RtSkinCounters c10{};p=frame(3.f,&heap,c10);RtSkinCounters c11{};p=frame(4.f,&heap,c11);
        Require(c10.vertices==0 && c11.vertices==0 && matches(p,4.f,false),"a pose displacing nothing: not skinned again at new times");height=0.5f;
        item.materials=std::make_shared<RtMaterialSet>(*set);}   // the seventh step review's M2: a displacing set for the no-heap step below
    // The final review's M1, in order: the heap gone with the same pose (placed once, then not again); a scroll and tiling not the identity
    // (and the wrong order would not match); a refused slot (the heap full: placed, tried again at the same time, displaced once a slot is
    // free, then not again); the slots swept 120 encodes after their last use; mode 2 (two rows blended).
    {RtSkinCounters a{};p=frame(5.f,&heap,a);Require(a.vertices==4 && a.displaced==1 && matches(p,5.f,true),"displaced before the heap goes");
        RtSkinCounters b{};p=frame(5.f,nullptr,b);Require(b.vertices==4 && b.displaced==0 && matches(p,5.f,false),"the heap gone, the same pose: placed");
        RtSkinCounters c{};p=frame(6.f,nullptr,c);Require(c.vertices==0 && matches(p,5.f,false),"no heap: not skinned again at a new time");
        item.scroll[0]=-1.f;item.scroll[2]=0.5f;S={-1,1,0.5f,0};auto tiled=std::make_shared<RtMaterialSet>(*set);tiled->slices[0].displace.tiling={1.5f,1,0.125f,0.25f};
        Tl={1.5f,1,0.125f,0.25f};item.materials=tiled;   // samples at a quarter of a texel: exact in the filter's 8-bit weights
        RtSkinCounters d{};p=frame(0.5f,&heap,d);Require(d.vertices==4 && d.displaced==1 && matches(p,0.5f,true),"a scroll and a tiling: the CPU's order");
        swapped=true;const bool wrong=matches(p,0.5f,true);swapped=false;Require(!wrong,"the wrong order differs past the tolerance");
        item.scroll=kRtScrollIdentity;S={1,1,0,0};Tl={1,1,0,0};
        // The heap full: a new map's key refused.
        std::vector<uint32_t> held;for(uint32_t s;(s=heap.Allocate(gpu.CompletedValue()))!=BindlessIndices::none;)held.push_back(s);
        auto fresh=std::make_shared<RtMaterialSet>(*set);fresh->slices[0].displace.texture=std::make_shared<int>(2);item.materials=fresh;
        RtSkinCounters e{};p=frame(7.f,&heap,e);Require(e.vertices==4 && e.displaced==0 && e.refused==1 && matches(p,7.f,false),"a refused slot: placed, counted");
        RtSkinCounters f{};p=frame(7.f,&heap,f);Require(f.vertices==4 && f.refused==1,"a refused slot: tried again at the same time");
        for(const auto s:held)heap.Release(s,gpu.LastSubmitted());held.clear();
        RtSkinCounters g{};p=frame(7.f,&heap,g);Require(g.vertices==4 && g.displaced==1 && g.refused==0 && matches(p,7.f,true),"a slot free again: displaced");
        RtSkinCounters h{};p=frame(7.f,&heap,h);Require(h.vertices==0,"then not skinned again at the same time");
        // The sweep: with no skinned instance, a map's slot released on the 121st encode after its last use, not before (the second map's last at g; h an encode too).
        const auto empty=[&](int n){for(int k=0;k<n;++k){used=0;std::vector<RtInstance> none;auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
            if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
            RtSkinCounters z{};skinner.Encode(gpu,list.Get(),allocate,{},none,z,&heap,8.f);(void)recording.Commit();gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();}};
        const auto free_slots=[&]{std::vector<uint32_t> taken;for(uint32_t s;(s=heap.Allocate(gpu.CompletedValue()))!=BindlessIndices::none;)taken.push_back(s);
            const auto n=taken.size();for(const auto s:taken)heap.Release(s,gpu.LastSubmitted());return n;};   // the last submission complete: free again at once
        empty(119);Require(free_slots()==15,"120 encodes after its last use (h and 119 empty): the second map's slot still held");
        empty(1);Require(free_slots()==16,"the 121st: every slot back");
        // Mode 2: rows 0 and 1 blended by 191/255 and 64/255 (their sum 1): the displacement along the blended rotation.
        (*slices)[0].mode=2;(*slices)[0].index_offset=24;(*slices)[0].weight_offset=28;item.generation={3,0};item.materials=std::make_shared<RtMaterialSet>(*set);
        for(int k=0;k<12;++k)M[k]=(191.f*row[k]+64.f*second[k])/255.f;
        RtSkinCounters m{};p=frame(1.f,&heap,m);Require(m.vertices==4 && m.displaced==1 && matches(p,1.f,true),"mode 2: displaced along the blended rows");
        (*slices)[0].mode=1;(*slices)[0].index_offset=12;(*slices)[0].weight_offset=0;std::memcpy(M.data(),row,sizeof row);}
    // I-0149 T8x (the step review's L1): two records, the heap full (both maps' slots refused: both placed, the instance counting refused once), then
    // full but one slot (one map's slot granted and the other refused): the `written` rule's first branch's `!w.refused` (t2 is skinned again because a refusal leaves `written` unset); the else-if's refusal clause (`|| w.refused`) is defensive and not told apart by this test.
    // The instance counts displaced and refused once each; the granted record is displaced, the refused one placed; the same time again skins again
    // (`written` reset, the refusal tried again); the slots free, both displaced, then not again.
    {const auto kept_blas=item.blas;const auto kept_slices=item.slices;const auto kept_materials=item.materials;const auto kept_generation=item.generation;
        auto two=std::make_shared<std::vector<RtSkinSlice>>(*slices);two->push_back((*slices)[0]);
        auto twin=std::make_shared<RtMaterialSet>(*set);twin->slices.resize(2);twin->slices[1]=twin->slices[0];
        twin->slices[0].displace.texture=std::make_shared<int>(3);twin->slices[1].displace.texture=std::make_shared<int>(4);   // two keys: (view, texture) pairs not yet in the sweep's map
        item.blas=std::make_shared<RtSkinnedBlas>();item.slices=two;item.materials=twin;item.generation={7,0};reading=96;   // a new BLAS: its records are two
        const float T=9.f;const auto upper=[&]{std::array<float,12> h{};std::memcpy(h.data(),wide.data()+12,48);return h;};
        // Every slot taken (one released after the no-slot frame): the 16 minus the mode-2 step's map (its key, held until its sweep); that one goes to the first record's key, the second's is refused.
        std::vector<uint32_t> taken;for(uint32_t s;(s=heap.Allocate(gpu.CompletedValue()))!=BindlessIndices::none;)taken.push_back(s);
        Require(taken.size()==15,"15 slots free: the mode-2 step's map holds one");
        // No slot free: the new BLAS built at T with both records refused (counted once, the instance), both at the placed reference.
        RtSkinCounters t0{};p=frame(T,&heap,t0);
        Require(t0.vertices==8 && t0.builds==1 && t0.displaced==0 && t0.displaced_vertices==0 && t0.refused==1 && matches(p,T,false) && matches(upper(),T,false),
            "two records, no slot free: both refused and placed, the instance counted once");
        heap.Release(taken.back(),gpu.LastSubmitted());taken.pop_back();
        RtSkinCounters t1{};p=frame(T,&heap,t1);   // skinned again at the same time, refitted: nothing displaced was ever written for this set on this BLAS (`written` and `still` null, `displaced_written` false after t0)
        Require(t1.refits==1 && t1.vertices==8 && t1.displaced==1 && t1.displaced_vertices==4 && t1.refused==1 && matches(p,T,true) && matches(upper(),T,false),
            "two records, one slot granted and one refused: the first displaced, the second placed, the instance counted once");
        Require(!matches(p,T,false) && !matches(upper(),T,true),"the two records' positions differ by the displacement");
        RtSkinCounters t2{};p=frame(T,&heap,t2);
        Require(t2.vertices==8 && t2.refits==1 && t2.displaced==1 && t2.displaced_vertices==4 && t2.refused==1 && matches(p,T,true) && matches(upper(),T,false),
            "the same time: skinned again and refused again (`written` reset by the refusal)");
        for(const auto s:taken)heap.Release(s,gpu.LastSubmitted());taken.clear();
        RtSkinCounters t3{};p=frame(T,&heap,t3);
        Require(t3.vertices==8 && t3.displaced==1 && t3.displaced_vertices==8 && t3.refused==0 && matches(p,T,true) && matches(upper(),T,true),"slots free again: both records displaced");
        RtSkinCounters t4{};p=frame(T,&heap,t4);
        Require(t4.vertices==0 && t4.displaced==0 && t4.refused==0 && matches(p,T,true) && matches(upper(),T,true),"then not skinned again at the same time");
        item.blas=kept_blas;item.slices=kept_slices;item.materials=kept_materials;item.generation=kept_generation;reading=48;
        // The block's end: the skinner keeps the two new keys (3 and 4) in its slot map until its sweep, so a later heap step starts from 13 free (16 less
        // the mode-2 step's map and these two).
        std::vector<uint32_t> rest_free;for(uint32_t s;(s=heap.Allocate(gpu.CompletedValue()))!=BindlessIndices::none;)rest_free.push_back(s);
        const auto free_now=rest_free.size();for(const auto s:rest_free)heap.Release(s,gpu.LastSubmitted());
        Require(free_now==13,"the block's end: the two new keys hold their slots until a sweep (13 free)");}
    // No heap (a new pose generation): the placed positions.
    item.generation={5,0};RtSkinCounters c4{};p=frame(1.f,nullptr,c4);
    Require(c4.vertices==4 && c4.displaced==0 && matches(p,1.f,false),"no heap: the placed positions");
    std::printf("rt scene: the worms' displacement moved the quad by up to %.3f m, matched by the GPU (a new time skins again, the same does not)\n",largest);
    upload->Unmap(0,nullptr);skinner.Close();
}

// I-0117 T3 (T2 step review, carried, L5): the palette rows a skinned instance's slices index, read from the storage's bytes as the
// shader reads them: a rigid slice's NORMAL.w, a blended slice's four indices (into the cancel's role too with the cancel), a
// streamed slice every row of its role, a world-row slice none, a slice past the bytes every row.
void SkinRows() {
    std::vector<uint8_t> bytes(256,0);
    for(int v=0;v<4;++v){const uint8_t n[4]{9,9,9,uint8_t(v<2?3:5)};std::memcpy(bytes.data()+16*v+12,n,4);}   // rigid: rows 3 and 5
    for(int v=0;v<3;++v){const uint16_t i[4]{uint16_t(7+v),2,2,0};std::memcpy(bytes.data()+128+24*v+12,i,8);}   // blended R16: 7, 8, 9, 2, 0
    std::vector<RtSkinSlice> s(4);
    s[0].slice={0,4,16,64,6,0,0,0,1,2};s[0].mode=1;s[0].index_offset=12;
    s[1].slice={128,3,24,200,3,0,0,0,1,4};s[1].mode=2;s[1].index_offset=12;s[1].index_format=1;s[1].cancel=1;
    s[2]=s[0];s[2].mode=1;s[2].palette=1;s[2].source=1;   // streamed, on the auxiliary rows
    s[3]=s[0];s[3].mode=3;
    const auto r=RtSkinRowsOf(bytes,s);
    Require(r.rows[0]==std::vector<uint32_t>({0,2,3,5,7,8,9}) && !r.all[0],"the current rows: the rigid slice's NORMAL.w and the blended slice's indices");
    Require(r.rows[2]==std::vector<uint32_t>({0,2,7,8,9}) && !r.all[2],"the cancel's rows: the blended slice's");
    Require(r.all[1] && r.rows[1].empty(),"a streamed slice: every row of its role");
    auto past=s;past[0].slice.vertex_count=40;Require(RtSkinRowsOf(bytes,past).all[0],"a slice past the bytes: every row");
    // T5: a blended slice's indices in its second stream (R8 at 200, 4 bytes a vertex: rows 11, 12, 13 and 1).
    for(int v=0;v<3;++v){const uint8_t i[4]{uint8_t(11+v),1,1,1};std::memcpy(bytes.data()+200+4*v,i,4);}
    std::vector<RtSkinSlice> face(1);face[0].slice={128,3,24,200,3,0,200,4,1,4};face[0].mode=2;face[0].blend_stream=1;
    Require(RtSkinRowsOf(bytes,face).rows[0]==std::vector<uint32_t>({1,11,12,13}),"the blend indices read in the second stream");
}

// I-0117 T2: a skinned instance on the hardware device: a rigid quad (its bone in NORMAL.w), an excluded slice and a blended
// triangle (two bones at half weight) placed by a pose's rows, its BLAS built, then refitted on a new pose, each time an instance of
// a top level traced by rays (rt_probe.hlsl): the distances follow the rows, the cancel rows apply first, GeometryIndex() is the
// slice's index; an unchanged pose is neither skinned nor refitted again.
void Skinned(DeviceQueues& gpu) {
    std::vector<uint8_t> bytes(512,0);
    // Slice 0, stride 16: a quad at z = 0, NORMAL (R8G8B8A8_UINT) at 12 with its w (the bone) 1.
    for(int v=0;v<4;++v){const float p[3]{float(v==1 || v==2),float(v>=2),0};std::memcpy(bytes.data()+16*v,p,12);const uint8_t n[4]{0,0,0,1};std::memcpy(bytes.data()+16*v+12,n,4);}
    const uint16_t quad[6]{0,1,2,0,2,3};std::memcpy(bytes.data()+64,quad,sizeof quad);
    // Slice 2, stride 24: a triangle at x 20..21, z = 0, BLENDINDICES (0, 1) at 12 and BLENDWEIGHT (R8G8B8A8_UNORM, 255, 255: half
    // each once normalised) at 16.
    for(int v=0;v<3;++v){const float p[3]{20.f+float(v==1),float(v==2),0};std::memcpy(bytes.data()+128+24*v,p,12);
        const uint8_t i[4]{0,1,0,0},w[4]{255,255,0,0};std::memcpy(bytes.data()+128+24*v+12,i,4);std::memcpy(bytes.data()+128+24*v+16,w,4);}
    const uint32_t triangle[3]{0,1,2};std::memcpy(bytes.data()+200,triangle,sizeof triangle);
    // I-0117 T5c (T5's final review L4, carried): the same triangle with its blend elements in the second stream (the faces' FG_A
    // layout): its positions at 256 (stride 12), BLENDINDICES (0, 1) at 0 and BLENDWEIGHT (255, 255) at 4 of a stride-8 stream at 304.
    for(int v=0;v<3;++v){const float p[3]{20.f+float(v==1),float(v==2),0};std::memcpy(bytes.data()+256+12*v,p,12);
        const uint8_t i[4]{0,1,0,0},w[4]{255,255,0,0};std::memcpy(bytes.data()+304+8*v,i,4);std::memcpy(bytes.data()+304+8*v+4,w,4);}
    D3D12_RESOURCE_DESC desc=BufferOf(bytes.size(),D3D12_RESOURCE_FLAG_NONE);
    const auto buffer=gpu.CreateStreamed(desc,D3D12_RESOURCE_STATE_COMMON,PlacedKind::Buffer);
    {auto staging=gpu.AllocateStaging(bytes.size(),4);std::memcpy(staging.cpu,bytes.data(),bytes.size());
        auto recording=gpu.RecordIngress();recording.List()->CopyBufferRegion(buffer.Get(),0,staging.resource,staging.offset,bytes.size());
        // Left readable as the storage's upload leaves it with the rays' scene (AdmitNativeStaticBuffer): the skinning's list may be
        // submitted with this one, where nothing decays between them.
        D3D12_RESOURCE_BARRIER barrier{};barrier.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        barrier.Transition={buffer.Get(),D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,D3D12_RESOURCE_STATE_COPY_DEST,
            static_cast<D3D12_RESOURCE_STATES>(D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER|D3D12_RESOURCE_STATE_INDEX_BUFFER|D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE)};
        recording.List()->ResourceBarrier(1,&barrier);recording.Keep(std::move(staging.lease));(void)recording.Commit();}
    auto slices=std::make_shared<std::vector<RtSkinSlice>>(3);
    (*slices)[0].slice={0,4,16,64,6,0,0,0,1,2};(*slices)[0].mode=1;(*slices)[0].index_offset=12;
    (*slices)[1].slice=(*slices)[0].slice;   // excluded (mode 0)
    (*slices)[2].slice={128,3,24,200,3,0,0,0,1,4};(*slices)[2].mode=2;(*slices)[2].index_offset=12;(*slices)[2].weight_offset=16;
    const auto translate=[](float z){return std::array<float,12>{1,0,0,0, 0,1,0,0, 0,0,1,z};};
    RtSkinnedInstance item;item.blas=std::make_shared<RtSkinnedBlas>();item.source=buffer;item.slices=slices;item.id=(1u<<23)|5;item.mask=RtMaskView;
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,64*1024,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtSkinner::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>64*1024)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;return r;};
    auto answers=Committed(gpu,D3D12_HEAP_TYPE_DEFAULT,256,D3D12_RESOURCE_STATE_COMMON,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,256,D3D12_RESOURCE_STATE_COPY_DEST);
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),16)))throw std::runtime_error("test bindless heap");
    const uint32_t scene=heap.Allocate(gpu.CompletedValue()),ray_slot=heap.Allocate(gpu.CompletedValue()),answer_slot=heap.Allocate(gpu.CompletedValue());
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
    if(FAILED(gpu.device->CreateRootSignature(0,rt_probe_dxil,sizeof rt_probe_dxil,IID_PPV_ARGS(&root))))throw std::runtime_error("probe root");
    D3D12_COMPUTE_PIPELINE_STATE_DESC pd{};pd.pRootSignature=root.Get();pd.CS={rt_probe_dxil,sizeof rt_probe_dxil};
    if(FAILED(gpu.device->CreateComputePipelineState(&pd,IID_PPV_ARGS(&pipeline))))throw std::runtime_error("probe pipeline");
    RtSkinner skinner;RtTlas tlas;
    struct Ray {float origin[3],tmax,direction[3];uint32_t mask;};
    const Ray rays[2]{{{0.5f,0.5f,-1},20,{0,0,1},0xFF},{{20.25f,0.25f,-1},20,{0,0,1},0xFF}};
    // One frame: the instance skinned (or not), the top level of what was built, the two rays; their answers.
    const auto frame=[&](RtSkinCounters& counters){
        used=0;std::vector<RtInstance> out;
        auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        skinner.Encode(gpu,list.Get(),allocate,std::span<const RtSkinnedInstance>(&item,1),out,counters,nullptr,0.f);
        Require(out.size()==1 && out[0].transform[0]==1 && out[0].transform[3]==0 && out[0].id==item.id,"one instance, the identity transform");
        const auto descs=allocate(64);RtFillInstanceDescs(out,reinterpret_cast<D3D12_RAYTRACING_INSTANCE_DESC*>(descs.cpu));
        const auto ray_range=allocate(sizeof rays);std::memcpy(ray_range.cpu,rays,sizeof rays);
        const auto address=tlas.Build(gpu.device5.Get(),list.Get(),descs.gpu,1);
        D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_UNKNOWN,D3D12_SRV_DIMENSION_RAYTRACING_ACCELERATION_STRUCTURE,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        sv.RaytracingAccelerationStructure.Location=address;gpu.device->CreateShaderResourceView(nullptr,&sv,heap.Cpu(scene));
        D3D12_SHADER_RESOURCE_VIEW_DESC rv{DXGI_FORMAT_R32_TYPELESS,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        rv.Buffer.FirstElement=(ray_range.gpu-upload->GetGPUVirtualAddress())/4;rv.Buffer.NumElements=16;rv.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;
        gpu.device->CreateShaderResourceView(upload.Get(),&rv,heap.Cpu(ray_slot));
        D3D12_UNORDERED_ACCESS_VIEW_DESC av{DXGI_FORMAT_R32_TYPELESS,D3D12_UAV_DIMENSION_BUFFER};av.Buffer.NumElements=64;av.Buffer.Flags=D3D12_BUFFER_UAV_FLAG_RAW;
        gpu.device->CreateUnorderedAccessView(answers.Get(),nullptr,&av,heap.Cpu(answer_slot));
        ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);list->SetComputeRootSignature(root.Get());list->SetPipelineState(pipeline.Get());
        const uint32_t constants[6]{scene,ray_slot,answer_slot,2,BindlessIndices::none,BindlessIndices::none};list->SetComputeRoot32BitConstants(0,6,constants,0);list->Dispatch(1,1,1);
        D3D12_RESOURCE_BARRIER copy{};copy.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        copy.Transition={answers.Get(),0,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&copy);
        list->CopyBufferRegion(readback.Get(),0,answers.Get(),0,32);(void)recording.Commit();
        gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
        std::array<uint32_t,8> a{};void* read{};const D3D12_RANGE range{0,32};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(a.data(),read,32);const D3D12_RANGE none{0,0};readback->Unmap(0,&none);return a;};
    const auto t=[](const std::array<uint32_t,8>& a,int i){float v{};std::memcpy(&v,&a[4*i+1],4);return v;};
    const auto close_to=[](float v,float want){return v>want-0.001f && v<want+0.001f;};
    // Pose 1: row 0 lifts by 1, row 1 by 3; the cancel's row 1 lowers by 1 (slice 0 applies it). Quad: 3 - 1 = 2 (t = 3); the
    // triangle: half of row 0 and half of row 1, 2 (t = 3), no cancel.
    (*slices)[0].cancel=1;
    item.palettes={std::make_shared<RtPoseRows>(RtPoseRows{translate(1),translate(3)}),nullptr,std::make_shared<RtPoseRows>(RtPoseRows{translate(0),translate(-1)})};
    item.generation={1,0};RtSkinCounters c1{};auto a=frame(c1);
    Require(c1.builds==1 && c1.refits==0 && c1.vertices==7 && c1.failed==0,"built once, seven vertices skinned");
    Require(a[0]==1 && close_to(t(a,0),3) && a[2]==item.id && a[3]==0,"the rigid quad by its bone's row after the cancel's: t = 3, slice 0");
    Require(a[4]==1 && close_to(t(a,1),3) && a[7]==2,"the blended triangle at the half-way row: t = 3, slice 2 (the excluded one keeps its place)");
    // The same pose again: nothing skinned. Then pose 2 (row 1 lifts by 7): a refit; the quad 6 (t = 7), the triangle 4 (t = 5).
    RtSkinCounters c2{};a=frame(c2);Require(c2.builds==0 && c2.refits==0 && c2.vertices==0 && close_to(t(a,0),3),"an unchanged pose: neither skinned nor refitted");
    item.palettes[0]=std::make_shared<RtPoseRows>(RtPoseRows{translate(1),translate(7)});item.generation={2,0};
    RtSkinCounters c3{};a=frame(c3);
    Require(c3.refits==1 && c3.builds==0 && close_to(t(a,0),7) && close_to(t(a,1),5),"refitted on the new pose: t = 7 and 5");
    // T2b: the triangle's vertices from a physics stream (its own buffer: the same vertices lifted by 1): t = 6; the quad stays 7.
    {std::vector<uint8_t> stream(bytes.begin()+128,bytes.begin()+200);for(int v=0;v<3;++v){const float z=1;std::memcpy(stream.data()+24*v+8,&z,4);}
        auto streamed=gpu.CreateStreamed(BufferOf(stream.size(),D3D12_RESOURCE_FLAG_NONE),D3D12_RESOURCE_STATE_COMMON,PlacedKind::Buffer);
        {auto staging=gpu.AllocateStaging(stream.size(),4);std::memcpy(staging.cpu,stream.data(),stream.size());
            auto recording=gpu.RecordIngress();recording.List()->CopyBufferRegion(streamed.Get(),0,staging.resource,staging.offset,stream.size());
            D3D12_RESOURCE_BARRIER barrier{};barrier.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;   // the game's streams are upload buffers (GENERIC_READ; I-0132 R11f: COMMON in a GPU upload heap, here this test's own copy)
            barrier.Transition={streamed.Get(),D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE};
            recording.List()->ResourceBarrier(1,&barrier);recording.Keep(std::move(staging.lease));(void)recording.Commit();}
        auto moved=std::make_shared<std::vector<RtSkinSlice>>(*slices);(*moved)[2].source=1;(*moved)[2].source_offset=0;item.slices=moved;
        item.sources={streamed};item.generation={2,1};
        RtSkinCounters c4{};a=frame(c4);
        Require(c4.refits==1 && close_to(t(a,0),7) && close_to(t(a,1),6) && a[7]==2,"the stream's vertices: t = 6, still slice 2");
        // T2c: the same stream as a cloth copy placed by the world row (lifted by 2, no palette): z = 1 + 2, t = 4.
        auto cloth=std::make_shared<std::vector<RtSkinSlice>>(*moved);(*cloth)[2].mode=3;item.slices=cloth;
        item.world={1,0,0,0, 0,1,0,0, 0,0,1,2};item.generation={2,2};
        RtSkinCounters c5{};a=frame(c5);
        Require(c5.refits==1 && close_to(t(a,0),7) && close_to(t(a,1),4) && a[7]==2,"the cloth copy by the world row: t = 4");}
    // The auxiliary route (the cloth binding): slice 0 on the auxiliary rows (row 1 lifts by 9), its cancel still first: t = 9.
    {auto aux=std::make_shared<std::vector<RtSkinSlice>>(*item.slices);(*aux)[0].palette=1;item.slices=aux;
        item.palettes[1]=std::make_shared<RtPoseRows>(RtPoseRows{translate(0),translate(9)});item.generation={3,2};
        RtSkinCounters c6{};a=frame(c6);Require(c6.refits==1 && close_to(t(a,0),9),"the auxiliary rows: t = 9");
        // A rigid slice reads its one row (the T2 hold's rows): row 0 of its auxiliary and cancel rows not finite changes nothing
        // (row 1 lifts by 11, the cancel's lowers by 1): t = 11.
        const float nan=std::numeric_limits<float>::quiet_NaN();const std::array<float,12> broken{nan,nan,nan,nan, nan,nan,nan,nan, nan,nan,nan,nan};
        item.palettes[1]=std::make_shared<RtPoseRows>(RtPoseRows{broken,translate(11)});
        item.palettes[2]=std::make_shared<RtPoseRows>(RtPoseRows{broken,translate(-1)});item.generation={3,3};
        RtSkinCounters c7{};a=frame(c7);Require(c7.refits==1 && a[0]==1 && close_to(t(a,0),11),"a rigid slice reads its own row alone: t = 11");
        item.palettes[2]=std::make_shared<RtPoseRows>(RtPoseRows{translate(0),translate(-1)});}
    // Every RtSkinner::kRebuildAfter refits a rebuild (5 refits so far): the refits up to it, then a build.
    {uint64_t builds{},refits{};for(uint64_t g=4;builds==0 && g<4+RtSkinner::kRebuildAfter;++g){item.generation={g,2};RtSkinCounters c{};(void)frame(c);builds+=c.builds;refits+=c.refits;}
        Require(builds==1 && refits==RtSkinner::kRebuildAfter-5,"a rebuild after kRebuildAfter refits");}
    // A held instance (a pose row not finite): a new generation, yet neither skinned nor refitted; still traced at its last place.
    {item.hold=true;item.generation={1000,2};RtSkinCounters c{};a=frame(c);
        Require(c.refits==0 && c.builds==0 && c.vertices==0 && close_to(t(a,0),11),"held: its last positions traced");item.hold=false;}
    // T5c: slice 2 from the second stream's blend elements (a new instance: its slices changed): the half-way row of the pose's
    // current rows (1 and 7): z = 4, t = 5, slice 2.
    {auto second=std::make_shared<std::vector<RtSkinSlice>>(*slices);auto& s2=(*second)[2];
        s2.slice={256,3,12,200,3,0,304,8,1,4};s2.mode=2;s2.blend_stream=1;s2.index_offset=0;s2.weight_offset=4;s2.source=0;s2.source_offset=0;
        item.slices=second;item.blas=std::make_shared<RtSkinnedBlas>();item.palettes[1]=nullptr;
        item.palettes[0]=std::make_shared<RtPoseRows>(RtPoseRows{translate(1),translate(7)});item.generation={2000,0};
        RtSkinCounters c{};a=frame(c);
        Require(c.builds==1 && a[4]==1 && close_to(t(a,1),5) && a[7]==2,"the blend elements read in the second stream: t = 5, slice 2");}
    std::printf("rt scene: a skinned instance built and refitted, %llu bytes of positions and structure, %llu of scratch\n",
        static_cast<unsigned long long>(item.blas->positions_bytes+item.blas->structure_bytes),static_cast<unsigned long long>(skinner.Bytes()));
    upload->Unmap(0,nullptr);tlas.Close();skinner.Close();
}

// I-0117 T3, I-0119 R3a: the alpha test and the materials in the rays. The model's quad (slice 0, UV16 in its vertices' last word:
// u = x, v = y) alpha-tested on a 4x1 diffuse texture whose texels are white with alphas 0, 0, 1, 1, with a 1x1 specular and a 1x1
// bump texture (the raster's CPU-only views, copied into the bindless heap by the material table), FC_DifMapMulCol (0.5, 0.25, 1)
// and a gloss scale of 0.5; its triangle (slice 1, z = 1, below it) opaque without a material; a second instance with no set moved
// 10 along x. Rays from z = -1: where the texture's alpha is 0 the quad is cut (the triangle behind it hit, or nothing), where it is 1
// the quad is hit with its material; the instance without a set is opaque. Then a second frame naming the same set writes nothing,
// and the views go once no frame named the set for kRetireFrames frames.
void Materials(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas,ID3D12Resource* buffer) {
    D3D12_HEAP_PROPERTIES heap_default{};heap_default.Type=D3D12_HEAP_TYPE_DEFAULT;
    // Three textures: the diffuse 4x1, the specular and the bump 1x1 (R8G8B8A8_UNORM, texels as little-endian words).
    const uint32_t texels[3][4]{{0x00FFFFFFu,0x00FFFFFFu,0xFFFFFFFFu,0xFFFFFFFFu},{0xFFC08040u},{0xFFC88080u}};const UINT widths[3]{4,1,1};
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,3> textures;
    auto staging=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,1536,D3D12_RESOURCE_STATE_GENERIC_READ);
    {void* mapped{};if(FAILED(staging->Map(0,nullptr,&mapped)))throw std::runtime_error("test map");
        for(int k=0;k<3;++k)std::memcpy(static_cast<uint8_t*>(mapped)+512*k,texels[k],4*widths[k]);staging->Unmap(0,nullptr);}
    D3D12_DESCRIPTOR_HEAP_DESC cd{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,3,D3D12_DESCRIPTOR_HEAP_FLAG_NONE};Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> cpu_heap;
    if(FAILED(gpu.device->CreateDescriptorHeap(&cd,IID_PPV_ARGS(&cpu_heap))))throw std::runtime_error("test cpu heap");
    const UINT increment=gpu.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    const auto cpu=[&](int k){auto h=cpu_heap->GetCPUDescriptorHandleForHeapStart();h.ptr+=size_t(k)*increment;return h;};
    for(int k=0;k<3;++k){D3D12_RESOURCE_DESC td{};td.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;td.Width=widths[k];td.Height=1;td.DepthOrArraySize=td.MipLevels=1;
        td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;
        if(FAILED(gpu.device->CreateCommittedResource(&heap_default,D3D12_HEAP_FLAG_NONE,&td,D3D12_RESOURCE_STATE_COPY_DEST,nullptr,IID_PPV_ARGS(&textures[k]))))throw std::runtime_error("test texture");
        gpu.device->CreateShaderResourceView(textures[k].Get(),nullptr,cpu(k));}
    auto set=std::make_shared<RtMaterialSet>();set->buffer=buffer;set->slices.resize(3);set->non_opaque=true;
    auto& q=set->slices[0];q.index_offset=64;q.index_width=2;q.position_offset=0;q.position_stride=16;q.uv_offset=12;q.uv_stride=16;q.uv_format=RtUvSint16;
    q.material=true;q.alpha=q.alpha_texture=true;q.ref=0.5f;q.albedo={0.5f,0.25f,1,0.5f};q.family=7;
    q.skin=true;set->skin=true;   // R3c: the skin's curve, with the instance's FC_SkinMatchColor below
    q.translucency=0.05f;q.translucency_offset=4;q.translucency_stride=16;q.translucency_format=RtAlphaColourUnorm8;   // I-0149 T6b: the green form
    const std::array<std::shared_ptr<const void>,3> owners{std::make_shared<int>(1),std::make_shared<int>(2),std::make_shared<int>(3)};
    for(const auto [role,k]:{std::pair{RtTextureDiffuse,0},std::pair{RtTextureSpecular,1},std::pair{RtTextureBump,2}}){q.views[role]=cpu(k);q.textures[role]=owners[k];}
    auto& tri=set->slices[1];tri.index_offset=176;tri.index_width=4;tri.position_offset=128;tri.position_stride=12;
    tri.keep=RtSliceKeep(false,true);   // T5: the triangle an overlay (I-0118 R5c: a transparent caster): never the view's rays; the sun's and the local lights' yes
    tri.translucency=0.07f;   // I-0149 T6b: a constant form on a slice without a material: no t written
    set->slices[2].layers.resize(1);   // R3c: the ineligible slice a two-layer blend (its layer record after the slices')
    set->slices[2].position_stride=12;   // I-0120 S1: a slice the collect reached has its position stride (one without takes no view)
    std::vector<RtInstance> instances(2);
    instances[0].transform={1,0,0,0, 0,1,0,0, 0,0,1,0};instances[0].blas=blas->Structure();instances[0].id=3;instances[0].mask=RtMaskView|RtMaskSun;instances[0].materials=set;
    instances[0].skin={-0.5f,-0.5f,-0.5f,0};   // R3c: saturate(sqrt(1) - 0.5)² = 0.25 on the white texel
    instances[1]=instances[0];instances[1].transform[3]=10;instances[1].id=4;instances[1].materials=nullptr;instances[1].skin={};
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,262144,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};   // the table made at 256 records (48 KiB)
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtMaterialTable::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>262144)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;r.resource=upload.Get();r.offset=at;return r;};
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),16)))throw std::runtime_error("test bindless heap");
    RtMaterialTable table;RtTlas tlas;
    struct Ray {float origin[3],tmax,direction[3];uint32_t mask;};
    const Ray rays[7]{{{0.125f,0.5f,-1},10,{0,0,1},0xFF},   // alpha 0: the quad cut, the triangle behind it (slice 1) at t = 2
                      {{0.625f,0.2f,-1},10,{0,0,1},0xFF},   // alpha 1: the quad at t = 1, its material
                      {{0.875f,0.9f,-1},10,{0,0,1},0xFF},   // alpha 1: the quad at t = 1
                      {{0.375f,0.9f,-1},10,{0,0,1},0xFF},   // alpha 0, past the triangle: no hit
                      {{10.125f,0.5f,-1},10,{0,0,1},0xFF},  // the instance with no set: its quad at t = 1
                      {{0.125f,0.5f,-1},10,{0,0,1},RtMaskView},  // T5: as the first with the view's mask: the overlay passed over, no hit
                      {{0.125f,0.5f,-1},10,{0,0,1},RtMaskSun}};  // R5c: as the first with the sun's mask: the transparent caster hit
    const auto ray_range=allocate(sizeof rays);std::memcpy(ray_range.cpu,rays,sizeof rays);
    auto answers=Committed(gpu,D3D12_HEAP_TYPE_DEFAULT,512,D3D12_RESOURCE_STATE_COMMON,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,512,D3D12_RESOURCE_STATE_COPY_DEST);
    const uint32_t scene=heap.Allocate(gpu.CompletedValue()),ray_slot=heap.Allocate(gpu.CompletedValue()),answer_slot=heap.Allocate(gpu.CompletedValue()),
        table_slot=heap.Allocate(gpu.CompletedValue()),rows_slot=heap.Allocate(gpu.CompletedValue());
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
    if(FAILED(gpu.device->CreateRootSignature(0,rt_probe_dxil,sizeof rt_probe_dxil,IID_PPV_ARGS(&root))))throw std::runtime_error("probe root");
    D3D12_COMPUTE_PIPELINE_STATE_DESC pd{};pd.pRootSignature=root.Get();pd.CS={rt_probe_dxil,sizeof rt_probe_dxil};
    if(FAILED(gpu.device->CreateComputePipelineState(&pd,IID_PPV_ARGS(&pipeline))))throw std::runtime_error("probe pipeline");
    RtMaterialTable::Frame frame;
    {auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        std::vector<D3D12_RESOURCE_BARRIER> readable;
        for(int k=0;k<3;++k){D3D12_TEXTURE_COPY_LOCATION dst{textures[k].Get(),D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX};dst.SubresourceIndex=0;
            D3D12_TEXTURE_COPY_LOCATION src{staging.Get(),D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT};src.PlacedFootprint.Offset=512ull*k;
            src.PlacedFootprint.Footprint={DXGI_FORMAT_R8G8B8A8_UNORM,widths[k],1,1,256};list->CopyTextureRegion(&dst,0,0,0,&src,nullptr);
            D3D12_RESOURCE_BARRIER b{};b.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
            b.Transition={textures[k].Get(),0,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE};readable.push_back(b);}
        list->ResourceBarrier(3,readable.data());
        frame=table.Encode(gpu.device.Get(),list.Get(),heap,allocate,gpu.LastSubmitted(),gpu.CompletedValue(),{std::span<const RtInstance>(instances)});
        Require(frame.table && frame.rows && frame.records==4 && frame.instances==2 && frame.firsts.size()==2 && frame.firsts[0]==0,
            "four records for the instance with a set (three slices, one layer), two rows");
        const auto t=table.Totals();
        Require((table.RecordAt(2).flags&RtRecordLayers) && table.RecordAt(2).extension==3 && !(table.RecordAt(0).flags&RtRecordLayers) &&
            table.RecordAt(3).buffer==table.RecordAt(2).buffer,"R3c: the blend slice names its layer record, written after the slices");
        Require((table.RecordAt(0).flags&RtRecordSkin) && !(table.RecordAt(1).flags&RtRecordSkin),"R3c: the skin slice's record flagged, the triangle's not");
        Require(table.RecordAt(0).translucency==0.05f && table.RecordAt(0).translucency_offset==4 && table.RecordAt(0).translucency_stride==16 &&
            table.RecordAt(0).translucency_format==RtAlphaColourUnorm8 &&
            table.RecordAt(1).translucency==0 && table.RecordAt(1).translucency_format==RtAlphaColourNone,
            "I-0149 T6b: the material slice's record carries its t scale and COLOR1, the slice without a material none (the second step review's M1, L3)");
        Require(t.sets==1 && t.buffers==1 && t.textures==3 && t.written==4 && heap.Indices().Live()==9,"one set: a buffer view and three texture views in the heap");
        const auto descs=allocate(2*sizeof(D3D12_RAYTRACING_INSTANCE_DESC));
        RtFillInstanceDescs(instances,reinterpret_cast<D3D12_RAYTRACING_INSTANCE_DESC*>(descs.cpu),frame.firsts);
        const auto* d=reinterpret_cast<const D3D12_RAYTRACING_INSTANCE_DESC*>(descs.cpu);
        Require(d[0].Flags==D3D12_RAYTRACING_INSTANCE_FLAG_FORCE_NON_OPAQUE && d[0].InstanceContributionToHitGroupIndex==0 && d[1].Flags==0,
            "the instance with a non-opaque set forced non-opaque at its first record, the other opaque");
        const auto top=tlas.Build(gpu.device5.Get(),list.Get(),descs.gpu,2);
        D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_UNKNOWN,D3D12_SRV_DIMENSION_RAYTRACING_ACCELERATION_STRUCTURE,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        sv.RaytracingAccelerationStructure.Location=top;gpu.device->CreateShaderResourceView(nullptr,&sv,heap.Cpu(scene));
        D3D12_SHADER_RESOURCE_VIEW_DESC rv{DXGI_FORMAT_R32_TYPELESS,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        rv.Buffer.FirstElement=ray_range.offset/4;rv.Buffer.NumElements=56;rv.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;
        gpu.device->CreateShaderResourceView(upload.Get(),&rv,heap.Cpu(ray_slot));
        // The table and the rows are default buffers the encode made: views of their whole (the records at sizeof(RtMaterialRecord), 240, a record from 0).
        D3D12_SHADER_RESOURCE_VIEW_DESC tv{DXGI_FORMAT_UNKNOWN,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        tv.Buffer.NumElements=frame.records;tv.Buffer.StructureByteStride=sizeof(RtMaterialRecord);
        gpu.device->CreateShaderResourceView(table.TableResource(),&tv,heap.Cpu(table_slot));
        D3D12_SHADER_RESOURCE_VIEW_DESC wv{DXGI_FORMAT_R32_TYPELESS,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        wv.Buffer.NumElements=static_cast<UINT>(2*sizeof(RtInstanceRow)/4);wv.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;gpu.device->CreateShaderResourceView(table.RowsResource(),&wv,heap.Cpu(rows_slot));   // two rows (T6; I-0125 R6a; R6d step review L3: by the row's size)
        D3D12_UNORDERED_ACCESS_VIEW_DESC av{DXGI_FORMAT_R32_TYPELESS,D3D12_UAV_DIMENSION_BUFFER};av.Buffer.NumElements=128;av.Buffer.Flags=D3D12_BUFFER_UAV_FLAG_RAW;
        gpu.device->CreateUnorderedAccessView(answers.Get(),nullptr,&av,heap.Cpu(answer_slot));
        ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);list->SetComputeRootSignature(root.Get());list->SetPipelineState(pipeline.Get());
        const uint32_t constants[6]{scene,ray_slot,answer_slot,7,table_slot,rows_slot};list->SetComputeRoot32BitConstants(0,6,constants,0);list->Dispatch(1,1,1);
        D3D12_RESOURCE_BARRIER copy{};copy.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        copy.Transition={answers.Get(),0,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&copy);
        list->CopyBufferRegion(readback.Get(),0,answers.Get(),0,112+48*7);(void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    uint32_t a[28+84]{};{void* read{};const D3D12_RANGE range{0,sizeof a};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(a,read,sizeof a);const D3D12_RANGE none{0,0};readback->Unmap(0,&none);}
    const auto f=[&](int word){float v{};std::memcpy(&v,&a[word],4);return v;};
    const auto t=[&](int i){return f(4*i+1);};
    const auto near_to=[&](float v,float want){return v>want-0.002f && v<want+0.002f;};
    Require(a[0]==1 && near_to(t(0),2) && a[2]==3 && a[3]==1,"alpha 0: the quad cut, the triangle behind it hit (t = 2, slice 1)");
    Require(a[4]==1 && near_to(t(1),1) && a[7]==0 && a[8]==1 && near_to(t(2),1) && a[11]==0,"alpha 1: the quad hit (t = 1, slice 0)");
    Require(a[12]==0,"alpha 0 past the triangle: no hit");
    Require(a[16]==1 && near_to(t(4),1) && a[18]==4,"the instance with no set: opaque");
    Require(a[20]==0,"T5: the overlay slice passed over by a ray of the view's mask");
    Require(a[24]==1 && near_to(t(6),2) && a[26]==3 && a[27]==1,"R5c: a ray of the sun's mask: the quad cut, the transparent caster behind it hit (t = 2, slice 1)");
    // R3a: the materials, 12 words a ray after the 28 answers: {albedo, gloss} {shading normal, F0's red} {geometric normal, material}.
    const auto m=[&](int ray,int word){return f(28+12*ray+word);};
    Require(near_to(m(1,0),0.125f) && near_to(m(1,1),0.0625f) && near_to(m(1,2),0.25f) && near_to(m(1,3),0.5f*200/255.0f),
        "the quad's albedo the skin curve of the white texel times FC_DifMapMulCol, its gloss the bump's blue times the scale");
    Require(near_to(m(1,7),64/255.0f) && near_to(m(1,4),0) && near_to(m(1,5),0) && near_to(m(1,6),-1) && near_to(m(1,10),-1) && m(1,11)==1,
        "its F0 the specular texel, its normals toward the ray (no vertex frame: the geometric one)");
    Require(m(0,11)==0 && near_to(m(0,10),-1) && near_to(m(0,0),0.5f),"the triangle without a material: grey, its geometric normal toward the ray");
    // A second frame naming the set writes no record; the views and the range go once no frame named it for kRetireFrames frames.
    // I-0125 R6d (its final review L8): both instances sharing one forward block: one block after the two rows (no skinned bases), both
    // rows naming its byte, its colour and fog copied; the rows' upload the encode's last.
    {auto recording=gpu.RecordIngress();
        auto block=std::make_shared<RtForwardRow>();block->colour={0.5f,0.25f,1,1};block->fog[8]=3;block->fog[23]=7;
        auto with=instances;with[0].ambient.forward=block;with[1].ambient.forward=block;
        uint8_t* rows_cpu{};uint64_t rows_bytes{};int uploads{};   // the set not fresh: the rows' upload the only one (its step review's L2)
        const RtMaterialTable::Upload capture=[&](uint64_t size){auto r=allocate(size);rows_cpu=r.cpu;rows_bytes=size;++uploads;return r;};
        const auto again=table.Encode(gpu.device.Get(),recording.List(),heap,capture,gpu.LastSubmitted(),gpu.CompletedValue(),{std::span<const RtInstance>(with)});
        Require(again.firsts.size()==2 && again.firsts[0]==0 && table.Totals().written==4,"the set's records written once");
        RtInstanceRow r0{},r1{};RtForwardRow b{};
        Require(uploads==1 && rows_cpu && rows_bytes>=2*sizeof(RtInstanceRow)+sizeof(RtForwardRow),"the rows' upload, the frame's only one, holds one forward block");
        std::memcpy(&r0,rows_cpu,sizeof r0);std::memcpy(&r1,rows_cpu+sizeof r0,sizeof r1);std::memcpy(&b,rows_cpu+2*sizeof(RtInstanceRow),sizeof b);
        Require(r0.forward==2*sizeof(RtInstanceRow) && r1.forward==r0.forward && b.colour==block->colour && b.fog==block->fog,
            "R6d: one shared forward block after the rows, both rows naming its byte");(void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    const RtMaterialTable::Upload nothing=[](uint64_t){return UploadArena::Range{};};
    // The sweep runs every kSweepFrames-th frame: kRetireFrames and two sweeps' frames unnamed.
    for(uint64_t n=0;n<RtMaterialTable::kRetireFrames+2*RtMaterialTable::kSweepFrames;++n)(void)table.Encode(gpu.device.Get(),nullptr,heap,nothing,gpu.LastSubmitted(),gpu.CompletedValue(),{});
    const auto gone=table.Totals();
    Require(gone.sets==0 && gone.records==0 && gone.buffers==0 && gone.textures==0 && heap.Indices().Live()==5,"the set's views and range released after kRetireFrames frames unnamed");
    std::printf("rt scene: the alpha test cuts the quad where its texture's alpha is 0, its material read at the hit, %u records\n",frame.records);
    upload->Unmap(0,nullptr);tlas.Close();table.Close(&heap,gpu.LastSubmitted());
}

// I-0143 tranche 1: an emission-only material (GXFlver_Col, ColZFeather; tranche 2, Sword: albedo 0, its emissive
// texture, no diffuse; 12_scene_collect.inc) keeps its material flag when its emissive texture has a view, and loses it when that
// view is missing (as a reference material without its diffuse view, I-0120 S4); a reference material is unchanged by the rule, its
// albedo 0 or not (the flag is the collect's, RtMaterialSlice::emits_only, not read from the values: the step review's L1).
void EmissionOnly(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas,ID3D12Resource* buffer) {
    D3D12_HEAP_PROPERTIES heap_default{};heap_default.Type=D3D12_HEAP_TYPE_DEFAULT;
    D3D12_RESOURCE_DESC td{};td.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;td.Width=td.Height=1;td.DepthOrArraySize=td.MipLevels=1;
    td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;Microsoft::WRL::ComPtr<ID3D12Resource> texture;
    if(FAILED(gpu.device->CreateCommittedResource(&heap_default,D3D12_HEAP_FLAG_NONE,&td,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&texture))))throw std::runtime_error("test texture");
    D3D12_DESCRIPTOR_HEAP_DESC cd{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,1,D3D12_DESCRIPTOR_HEAP_FLAG_NONE};Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> cpu_heap;
    if(FAILED(gpu.device->CreateDescriptorHeap(&cd,IID_PPV_ARGS(&cpu_heap))))throw std::runtime_error("test cpu heap");
    gpu.device->CreateShaderResourceView(texture.Get(),nullptr,cpu_heap->GetCPUDescriptorHandleForHeapStart());
    auto set=std::make_shared<RtMaterialSet>();set->buffer=buffer;set->slices.resize(5);
    const auto owner=std::make_shared<int>(1);
    for(auto& s:set->slices){s.index_offset=64;s.index_width=2;s.position_offset=0;s.position_stride=16;s.uv_offset=12;s.uv_stride=16;s.uv_format=RtUvSint16;s.material=true;}
    // 0: emission-only with its view; 1: emission-only without it; 2: a reference material (albedo 1) whose only view is the emissive
    // one; 3: a reference material of albedo 0 with only its emissive view; 4: a reference material of albedo 0 with only its diffuse view.
    const auto view=cpu_heap->GetCPUDescriptorHandleForHeapStart();
    set->slices[0].emits_only=set->slices[1].emits_only=true;
    set->slices[0].albedo=set->slices[1].albedo=set->slices[3].albedo=set->slices[4].albedo={0,0,0,0};
    set->slices[0].emissive=set->slices[1].emissive={0.5f,0.25f,1,0};
    for(auto& s:set->slices)s.textures[RtTextureEmissive]=owner;
    set->slices[0].views[RtTextureEmissive]=set->slices[2].views[RtTextureEmissive]=set->slices[3].views[RtTextureEmissive]=view;
    set->slices[4].textures[RtTextureDiffuse]=owner;set->slices[4].views[RtTextureDiffuse]=view;
    std::vector<RtInstance> instances(1);instances[0].transform={1,0,0,0, 0,1,0,0, 0,0,1,0};instances[0].blas=blas->Structure();instances[0].id=5;
    instances[0].mask=RtMaskView|RtMaskSun;instances[0].materials=set;
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,262144,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtMaterialTable::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>262144)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;r.resource=upload.Get();r.offset=at;return r;};
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),16)))throw std::runtime_error("test bindless heap");
    RtMaterialTable table;
    {auto recording=gpu.RecordIngress();
        const auto frame=table.Encode(gpu.device.Get(),recording.List(),heap,allocate,gpu.LastSubmitted(),gpu.CompletedValue(),{std::span<const RtInstance>(instances)});
        Require(frame.records==5,"five records for the five slices");
        const auto r0=table.RecordAt(0),r1=table.RecordAt(1),r2=table.RecordAt(2),r3=table.RecordAt(3),r4=table.RecordAt(4);
        Require((r0.flags&RtRecordMaterial) && r0.textures[RtTextureEmissive]!=BindlessIndices::none && r0.textures[RtTextureDiffuse]==BindlessIndices::none &&
            r0.albedo[0]==0 && r0.emissive[0]==0.5f && r0.emissive[2]==1,"an emission-only material with its emissive view: a material, albedo 0, its emission colour");
        Require(!(r1.flags&RtRecordMaterial),"an emission-only material without its emissive view: no material");
        Require(!(r2.flags&RtRecordMaterial),"a reference material without its diffuse view: no material, whatever its emissive view");
        Require(!(r3.flags&RtRecordMaterial),"a reference material of albedo 0 without its diffuse view: no material, whatever its emissive view");
        Require((r4.flags&RtRecordMaterial) && r4.textures[RtTextureDiffuse]!=BindlessIndices::none,"a reference material of albedo 0 with its diffuse view: a material");
        (void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    std::printf("rt scene: an emission-only material kept with its emissive view, refused without it\n");
    upload->Unmap(0,nullptr);table.Close(&heap,gpu.LastSubmitted());
}

// I-0143 tranche 2: the emissive map blend (MultiBlend2_et1_em, RtMaterialSlice::blend_emissive): its record a blend's with
// RtRecordBlendEmissive, its second layer's record at `extension` and the record holding layer 1's emission right after it (the
// shader's table[extension + layers - 1]); P3 the slice's emissive colour; a plain blend beside it has no such flag; a slice flagged
// without that record (its step review L2) loses the flag and its emission view; one whose second emission has no view keeps the
// flag (the albedo's unmasked weight) without its own emission view (the fixes' step review L6). Each role its own texture (its final
// review's L7): the mask, layer 0's and layer 1's emissions told apart by their bindless slots. A slice flagged emissive whose diffuse
// view is missing has neither the material flag nor the emissive one (the second fixes' step review L3).
void EmissiveBlend(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas,ID3D12Resource* buffer) {
    D3D12_HEAP_PROPERTIES heap_default{};heap_default.Type=D3D12_HEAP_TYPE_DEFAULT;
    D3D12_RESOURCE_DESC td{};td.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;td.Width=td.Height=1;td.DepthOrArraySize=td.MipLevels=1;
    td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;Microsoft::WRL::ComPtr<ID3D12Resource> texture;
    if(FAILED(gpu.device->CreateCommittedResource(&heap_default,D3D12_HEAP_FLAG_NONE,&td,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&texture))))throw std::runtime_error("test texture");
    D3D12_DESCRIPTOR_HEAP_DESC cd{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,1,D3D12_DESCRIPTOR_HEAP_FLAG_NONE};Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> cpu_heap;
    if(FAILED(gpu.device->CreateDescriptorHeap(&cd,IID_PPV_ARGS(&cpu_heap))))throw std::runtime_error("test cpu heap");
    gpu.device->CreateShaderResourceView(texture.Get(),nullptr,cpu_heap->GetCPUDescriptorHandleForHeapStart());
    const auto view=cpu_heap->GetCPUDescriptorHandleForHeapStart();const auto owner=std::make_shared<int>(1);
    const auto mask=std::make_shared<int>(2),emission0=std::make_shared<int>(3),emission1=std::make_shared<int>(4);
    auto set=std::make_shared<RtMaterialSet>();set->buffer=buffer;set->slices.resize(5);
    for(auto& s:set->slices){s.index_offset=64;s.index_width=2;s.position_offset=0;s.position_stride=16;s.uv_offset=12;s.uv_stride=16;s.uv_format=RtUvSint16;s.material=true;
        s.textures[RtTextureDiffuse]=owner;s.views[RtTextureDiffuse]=view;s.unscrolled=true;s.layers.resize(1);
        s.layers[0].textures[RtTextureDiffuse]=owner;s.layers[0].views[RtTextureDiffuse]=view;s.layers[0].albedo={0.5f,0.25f,2,2};}
    // 0: the emissive blend (layer 0's emission in its emissive role, layer 1's in its extra layer record, P3 0.75); 1: a plain blend;
    // 2: flagged emissive with its emission view but no record after its layer; 3: the emissive blend whose second emission has no view.
    auto& e=set->slices[0];e.blend_emissive=true;e.emissive={0.75f,0.75f,0.75f,1};e.textures[RtTextureEmissive]=emission0;e.views[RtTextureEmissive]=view;
    e.layers[0].textures[RtTextureEmissive]=mask;e.layers[0].views[RtTextureEmissive]=view;
    e.layers.emplace_back();e.layers[1].textures[RtTextureEmissive]=emission1;e.layers[1].views[RtTextureEmissive]=view;
    auto& lone=set->slices[2];lone.blend_emissive=true;lone.emissive=e.emissive;lone.textures[RtTextureEmissive]=owner;lone.views[RtTextureEmissive]=view;
    set->slices[3]=e;set->slices[3].layers[1].views[RtTextureEmissive]={};
    // 4: flagged emissive, its emission view there, its diffuse view missing, no layers.
    auto& bare=set->slices[4];bare.layers.clear();bare.blend_emissive=true;bare.emissive=e.emissive;bare.views[RtTextureDiffuse]={};
    bare.textures[RtTextureEmissive]=owner;bare.views[RtTextureEmissive]=view;
    std::vector<RtInstance> instances(1);instances[0].transform={1,0,0,0, 0,1,0,0, 0,0,1,0};instances[0].blas=blas->Structure();instances[0].id=6;
    instances[0].mask=RtMaskView|RtMaskSun;instances[0].materials=set;
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,262144,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtMaterialTable::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>262144)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;r.resource=upload.Get();r.offset=at;return r;};
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),16)))throw std::runtime_error("test bindless heap");
    RtMaterialTable table;
    {auto recording=gpu.RecordIngress();
        const auto frame=table.Encode(gpu.device.Get(),recording.List(),heap,allocate,gpu.LastSubmitted(),gpu.CompletedValue(),{std::span<const RtInstance>(instances)});
        Require(frame.records==11,"eleven records: five slices, the two emissive blends' two layer records each, two others' one each");
        const auto r0=table.RecordAt(0),r1=table.RecordAt(1),r2=table.RecordAt(2),r3=table.RecordAt(3),r4=table.RecordAt(4),second=table.RecordAt(5),extra=table.RecordAt(6),plain=table.RecordAt(7);
        Require(!(r4.flags&RtRecordMaterial) && !(r4.flags&RtRecordBlendEmissive),"flagged emissive without its diffuse view: neither the material flag nor the emissive one");
        Require((r0.flags&RtRecordMaterial) && (r0.flags&RtRecordLayers) && (r0.flags&RtRecordBlendEmissive) && r0.extension==5,"the emissive blend: a blend with its flag, its layers from record 5");
        Require(r0.textures[RtTextureEmissive]!=BindlessIndices::none && r0.emissive[0]==0.75f && r0.emissive[3]==1,"its layer 0's emission view and P3");
        Require(second.albedo[3]==2 && second.textures[RtTextureDiffuse]!=BindlessIndices::none,"its second layer's record: two layers");
        Require(extra.textures[RtTextureEmissive]!=BindlessIndices::none && extra.textures[RtTextureDiffuse]==BindlessIndices::none,"the record after the layers: layer 1's emission alone");
        const uint32_t slots[]{r0.textures[RtTextureEmissive],second.textures[RtTextureEmissive],extra.textures[RtTextureEmissive],r0.textures[RtTextureDiffuse]};
        Require(slots[1]!=BindlessIndices::none && slots[0]!=slots[1] && slots[0]!=slots[2] && slots[1]!=slots[2] && slots[3]!=slots[0] && slots[3]!=slots[1] &&
            slots[3]!=slots[2] && second.textures[RtTextureDiffuse]==slots[3],"layer 0's emission, the mask and layer 1's emission each in its own record's slot");
        Require((r1.flags&RtRecordLayers) && !(r1.flags&RtRecordBlendEmissive) && r1.extension==7 && plain.albedo[3]==2,"a plain blend: no emissive flag, its one layer record after");
        Require((r2.flags&RtRecordLayers) && !(r2.flags&RtRecordBlendEmissive) && r2.textures[RtTextureEmissive]==BindlessIndices::none && r2.extension==8,
            "flagged emissive without the record after its layers: no flag, no emission view");
        Require((r3.flags&RtRecordBlendEmissive) && r3.extension==9 && r3.textures[RtTextureEmissive]==BindlessIndices::none &&
            table.RecordAt(10).textures[RtTextureEmissive]==BindlessIndices::none,"its second emission without a view: the flag kept, no emission view");
        (void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    std::printf("rt scene: an emissive map blend's records (its flag, its layers, its second emission after them)\n");
    upload->Unmap(0,nullptr);table.Close(&heap,gpu.LastSubmitted());
}

// I-0143 tranche 3: RockBlend (RtMaterialSlice::rock) traced by the probe on the model's quad, seven sets (four traced) each its instance:
// its record flagged RtRecordRock without RtRecordLayers, its layer record at `extension`; the albedo lerped from A's diffuse (red) to
// B's (blue) by saturate((dot(N, D) - 0.01 P0 (1 - dot(N, D))) (1 + P1)), N the quad's normal toward the ray (0, 0, -1; no vertex
// frame, no bump tilt): D (0, 0, -1) gives B, D (0, 0, 1) gives A, D (0, 0, -0.5) with P0 50 and P1 1 gives half of each (the two
// parameters' places); F0 the layer record's constant, the gloss the bump's blue; a set whose B diffuse has no view keeps no material,
// nor (records only, the final review's L4: no ray) one without A's diffuse, A's bump or B's bump.
void Rock(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas,ID3D12Resource* buffer) {
    D3D12_HEAP_PROPERTIES heap_default{};heap_default.Type=D3D12_HEAP_TYPE_DEFAULT;
    // A red, B blue, the bump (0.5, 0.5, 200/255), the detail (0.5, 0.5, 1): R8G8B8A8_UNORM 1x1, texels as little-endian words. The
    // detail's blue 1 (the step review's L1): the gloss stays the bump's blue only if the overlay leaves the blue alone (an overlaid
    // blue would be 1).
    const uint32_t texels[4]{0xFF0000FFu,0xFFFF0000u,0xFFC88080u,0xFFFF8080u};
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,4> textures;
    auto staging=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,2048,D3D12_RESOURCE_STATE_GENERIC_READ);
    {void* mapped{};if(FAILED(staging->Map(0,nullptr,&mapped)))throw std::runtime_error("test map");
        for(int k=0;k<4;++k)std::memcpy(static_cast<uint8_t*>(mapped)+512*k,&texels[k],4);staging->Unmap(0,nullptr);}
    D3D12_DESCRIPTOR_HEAP_DESC cd{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,4,D3D12_DESCRIPTOR_HEAP_FLAG_NONE};Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> cpu_heap;
    if(FAILED(gpu.device->CreateDescriptorHeap(&cd,IID_PPV_ARGS(&cpu_heap))))throw std::runtime_error("test cpu heap");
    const UINT increment=gpu.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    const auto cpu=[&](int k){auto h=cpu_heap->GetCPUDescriptorHandleForHeapStart();h.ptr+=size_t(k)*increment;return h;};
    for(int k=0;k<4;++k){D3D12_RESOURCE_DESC td{};td.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;td.Width=td.Height=1;td.DepthOrArraySize=td.MipLevels=1;
        td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;
        if(FAILED(gpu.device->CreateCommittedResource(&heap_default,D3D12_HEAP_FLAG_NONE,&td,D3D12_RESOURCE_STATE_COPY_DEST,nullptr,IID_PPV_ARGS(&textures[k]))))throw std::runtime_error("test texture");
        gpu.device->CreateShaderResourceView(textures[k].Get(),nullptr,cpu(k));}
    const std::array<std::shared_ptr<const void>,4> owners{std::make_shared<int>(1),std::make_shared<int>(2),std::make_shared<int>(3),std::make_shared<int>(4)};
    // D and P1 (the layer's emissive), F0 and P0 (its albedo) for the seven sets; the fourth without B's diffuse view, the last three
    // without A's diffuse, A's bump, B's bump.
    const std::array<std::array<float,4>,7> slope{{{0,0,-1,0},{0,0,1,0},{0,0,-0.5f,1},{0,0,-1,0},{0,0,-1,0},{0,0,-1,0},{0,0,-1,0}}};const float p0[7]{0,0,50,0,0,0,0};
    std::vector<RtInstance> instances(7);
    for(int k=0;k<7;++k){auto set=std::make_shared<RtMaterialSet>();set->buffer=buffer;set->slices.resize(1);
        auto& q=set->slices[0];q.index_offset=64;q.index_width=2;q.position_offset=0;q.position_stride=16;q.uv_offset=12;q.uv_stride=16;q.uv_format=RtUvSint16;
        q.material=true;q.unscrolled=true;q.rock=true;q.albedo={1,1,1,1};q.family=9;q.layers.resize(1);auto& b=q.layers[0];
        q.textures[RtTextureDiffuse]=owners[0];q.views[RtTextureDiffuse]=k==4?D3D12_CPU_DESCRIPTOR_HANDLE{}:cpu(0);
        q.textures[RtTextureBump]=owners[2];q.views[RtTextureBump]=k==5?D3D12_CPU_DESCRIPTOR_HANDLE{}:cpu(2);
        b.textures[RtTextureDiffuse]=owners[1];b.views[RtTextureDiffuse]=k==3?D3D12_CPU_DESCRIPTOR_HANDLE{}:cpu(1);
        b.textures[RtTextureBump]=owners[3];b.views[RtTextureBump]=k==6?D3D12_CPU_DESCRIPTOR_HANDLE{}:cpu(3);
        b.albedo={0.04f,0.05f,0.06f,p0[k]};b.emissive=slope[k];
        instances[k].transform={1,0,0,10.f*k, 0,1,0,0, 0,0,1,0};instances[k].blas=blas->Structure();instances[k].id=20+k;instances[k].mask=RtMaskView|RtMaskSun;instances[k].materials=set;}
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,262144,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtMaterialTable::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>262144)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;r.resource=upload.Get();r.offset=at;return r;};
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),64)))throw std::runtime_error("test bindless heap");
    RtMaterialTable table;RtTlas tlas;
    struct Ray {float origin[3],tmax,direction[3];uint32_t mask;};
    Ray rays[4]{};for(int k=0;k<4;++k)rays[k]={{10.f*k+0.625f,0.2f,-1},10,{0,0,1},0xFF};
    const auto ray_range=allocate(sizeof rays);std::memcpy(ray_range.cpu,rays,sizeof rays);
    auto answers=Committed(gpu,D3D12_HEAP_TYPE_DEFAULT,512,D3D12_RESOURCE_STATE_COMMON,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,512,D3D12_RESOURCE_STATE_COPY_DEST);
    const uint32_t scene=heap.Allocate(gpu.CompletedValue()),ray_slot=heap.Allocate(gpu.CompletedValue()),answer_slot=heap.Allocate(gpu.CompletedValue()),
        table_slot=heap.Allocate(gpu.CompletedValue()),rows_slot=heap.Allocate(gpu.CompletedValue());
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
    if(FAILED(gpu.device->CreateRootSignature(0,rt_probe_dxil,sizeof rt_probe_dxil,IID_PPV_ARGS(&root))))throw std::runtime_error("probe root");
    D3D12_COMPUTE_PIPELINE_STATE_DESC pd{};pd.pRootSignature=root.Get();pd.CS={rt_probe_dxil,sizeof rt_probe_dxil};
    if(FAILED(gpu.device->CreateComputePipelineState(&pd,IID_PPV_ARGS(&pipeline))))throw std::runtime_error("probe pipeline");
    {auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        std::vector<D3D12_RESOURCE_BARRIER> readable;
        for(int k=0;k<4;++k){D3D12_TEXTURE_COPY_LOCATION dst{textures[k].Get(),D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX};dst.SubresourceIndex=0;
            D3D12_TEXTURE_COPY_LOCATION src{staging.Get(),D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT};src.PlacedFootprint.Offset=512ull*k;
            src.PlacedFootprint.Footprint={DXGI_FORMAT_R8G8B8A8_UNORM,1,1,1,256};list->CopyTextureRegion(&dst,0,0,0,&src,nullptr);
            D3D12_RESOURCE_BARRIER b{};b.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
            b.Transition={textures[k].Get(),0,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE};readable.push_back(b);}
        list->ResourceBarrier(4,readable.data());
        const auto frame=table.Encode(gpu.device.Get(),list.Get(),heap,allocate,gpu.LastSubmitted(),gpu.CompletedValue(),{std::span<const RtInstance>(instances)});
        Require(frame.table && frame.rows && frame.records==14 && frame.instances==7 && frame.firsts.size()==7,"fourteen records: each set's slice and its layer record");
        for(int k=0;k<7;++k){const auto r=table.RecordAt(frame.firsts[k]),l=table.RecordAt(frame.firsts[k]+1);
            Require(!(r.flags&RtRecordLayers) && r.extension==frame.firsts[k]+1 && l.albedo[0]==0.04f && l.albedo[3]==p0[k] && l.emissive==slope[k],
                "RockBlend: no blend's layers flag, its layer record after it with F0, P0, D and P1");
            Require(k<3?(r.flags&RtRecordRock) && (r.flags&RtRecordMaterial):!(r.flags&RtRecordRock) && !(r.flags&RtRecordMaterial),
                "the rock flag and the material with the four views, neither without one");}
        const auto descs=allocate(7*sizeof(D3D12_RAYTRACING_INSTANCE_DESC));
        RtFillInstanceDescs(instances,reinterpret_cast<D3D12_RAYTRACING_INSTANCE_DESC*>(descs.cpu),frame.firsts);
        const auto top=tlas.Build(gpu.device5.Get(),list.Get(),descs.gpu,7);
        D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_UNKNOWN,D3D12_SRV_DIMENSION_RAYTRACING_ACCELERATION_STRUCTURE,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        sv.RaytracingAccelerationStructure.Location=top;gpu.device->CreateShaderResourceView(nullptr,&sv,heap.Cpu(scene));
        D3D12_SHADER_RESOURCE_VIEW_DESC rv{DXGI_FORMAT_R32_TYPELESS,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        rv.Buffer.FirstElement=ray_range.offset/4;rv.Buffer.NumElements=32;rv.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;
        gpu.device->CreateShaderResourceView(upload.Get(),&rv,heap.Cpu(ray_slot));
        D3D12_SHADER_RESOURCE_VIEW_DESC tv{DXGI_FORMAT_UNKNOWN,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        tv.Buffer.NumElements=frame.records;tv.Buffer.StructureByteStride=sizeof(RtMaterialRecord);
        gpu.device->CreateShaderResourceView(table.TableResource(),&tv,heap.Cpu(table_slot));
        D3D12_SHADER_RESOURCE_VIEW_DESC wv{DXGI_FORMAT_R32_TYPELESS,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        wv.Buffer.NumElements=static_cast<UINT>(7*sizeof(RtInstanceRow)/4);wv.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;gpu.device->CreateShaderResourceView(table.RowsResource(),&wv,heap.Cpu(rows_slot));
        D3D12_UNORDERED_ACCESS_VIEW_DESC av{DXGI_FORMAT_R32_TYPELESS,D3D12_UAV_DIMENSION_BUFFER};av.Buffer.NumElements=128;av.Buffer.Flags=D3D12_BUFFER_UAV_FLAG_RAW;
        gpu.device->CreateUnorderedAccessView(answers.Get(),nullptr,&av,heap.Cpu(answer_slot));
        ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);list->SetComputeRootSignature(root.Get());list->SetPipelineState(pipeline.Get());
        const uint32_t constants[6]{scene,ray_slot,answer_slot,4,table_slot,rows_slot};list->SetComputeRoot32BitConstants(0,6,constants,0);list->Dispatch(1,1,1);
        D3D12_RESOURCE_BARRIER copy{};copy.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        copy.Transition={answers.Get(),0,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&copy);
        list->CopyBufferRegion(readback.Get(),0,answers.Get(),0,64+48*4);(void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    uint32_t a[16+48]{};{void* read{};const D3D12_RANGE range{0,sizeof a};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(a,read,sizeof a);const D3D12_RANGE none{0,0};readback->Unmap(0,&none);}
    const auto f=[&](int word){float v{};std::memcpy(&v,&a[word],4);return v;};
    const auto near_to=[&](float v,float want){return v>want-0.002f && v<want+0.002f;};
    for(int k=0;k<4;++k)Require(a[4*k]==1 && near_to(f(4*k+1),1) && a[4*k+3]==0,"each ray hits its instance's quad (t = 1, slice 0)");
    // {albedo, gloss} {shading normal, F0's red} {geometric normal, material}, 12 words a ray after the 16 answers.
    const auto m=[&](int ray,int word){return f(16+12*ray+word);};
    Require(near_to(m(0,0),0) && near_to(m(0,1),0) && near_to(m(0,2),1) && m(0,11)==1,"D toward the normal: B's albedo");
    Require(near_to(m(1,0),1) && near_to(m(1,1),0) && near_to(m(1,2),0),"D away from it: A's albedo");
    Require(near_to(m(2,0),0.5f) && near_to(m(2,1),0) && near_to(m(2,2),0.5f),"D at half with P0 50 and P1 1: (0.5 - 0.25) x 2, half of each");
    Require(near_to(m(0,3),200/255.0f) && near_to(m(0,7),0.04f) && near_to(m(0,6),-1),"the gloss the bump's blue, F0 the constant, the normal toward the ray");
    Require(m(3,11)==0 && near_to(m(3,0),0.5f),"B's diffuse without a view: no material");
    std::printf("rt scene: RockBlend's albedo lerped by its slope weight, its F0 and gloss, refused without any of its four views\n");
    upload->Unmap(0,nullptr);tlas.Close();table.Close(&heap,gpu.LastSubmitted());
}

// I-0143 tranche 3: Interior (RtMaterialSlice::interior, an emission-only material by its record): flagged RtRecordInterior with
// its layer record at `extension` (the offset scale and rooms in its albedo, the depth in its emissive's x), no blend layers flag,
// a material with its atlas's view; without its bump's, F0's or atlas's view, or without its layer record, no material and no flag.
void Interior(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas,ID3D12Resource* buffer) {
    D3D12_HEAP_PROPERTIES heap_default{};heap_default.Type=D3D12_HEAP_TYPE_DEFAULT;
    D3D12_RESOURCE_DESC td{};td.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;td.Width=td.Height=1;td.DepthOrArraySize=td.MipLevels=1;
    td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;Microsoft::WRL::ComPtr<ID3D12Resource> texture;
    if(FAILED(gpu.device->CreateCommittedResource(&heap_default,D3D12_HEAP_FLAG_NONE,&td,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&texture))))throw std::runtime_error("test texture");
    D3D12_DESCRIPTOR_HEAP_DESC cd{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,1,D3D12_DESCRIPTOR_HEAP_FLAG_NONE};Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> cpu_heap;
    if(FAILED(gpu.device->CreateDescriptorHeap(&cd,IID_PPV_ARGS(&cpu_heap))))throw std::runtime_error("test cpu heap");
    gpu.device->CreateShaderResourceView(texture.Get(),nullptr,cpu_heap->GetCPUDescriptorHandleForHeapStart());
    const auto view=cpu_heap->GetCPUDescriptorHandleForHeapStart();
    const auto bump=std::make_shared<int>(1),f0=std::make_shared<int>(2),atlas=std::make_shared<int>(3);
    auto set=std::make_shared<RtMaterialSet>();set->buffer=buffer;set->slices.resize(5);
    for(auto& q:set->slices){q.index_offset=64;q.index_width=2;q.position_offset=0;q.position_stride=16;q.uv_offset=12;q.uv_stride=16;q.uv_format=RtUvSint16;
        q.material=q.emits_only=q.interior=true;q.albedo={0,0,0,0.25f};q.emissive={0.5f,0.25f,1,1};q.layers.resize(1);
        q.layers[0].albedo={0.1f,0.2f,3,4};q.layers[0].emissive={0.75f,0,0,0};
        q.textures[RtTextureBump]=bump;q.views[RtTextureBump]=view;q.textures[RtTextureSpecular]=f0;q.views[RtTextureSpecular]=view;
        q.textures[RtTextureEmissive]=atlas;q.views[RtTextureEmissive]=view;}
    // 0: whole; 1: its bump without a view; 2: its F0 without a view; 3: no layer record; 4: its atlas without a view (its step review's L5).
    set->slices[1].views[RtTextureBump]={};set->slices[2].views[RtTextureSpecular]={};set->slices[3].layers.clear();set->slices[4].views[RtTextureEmissive]={};
    std::vector<RtInstance> instances(1);instances[0].transform={1,0,0,0, 0,1,0,0, 0,0,1,0};instances[0].blas=blas->Structure();instances[0].id=30;
    instances[0].mask=RtMaskView|RtMaskSun;instances[0].materials=set;
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,262144,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtMaterialTable::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>262144)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;r.resource=upload.Get();r.offset=at;return r;};
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),16)))throw std::runtime_error("test bindless heap");
    RtMaterialTable table;
    {auto recording=gpu.RecordIngress();
        const auto frame=table.Encode(gpu.device.Get(),recording.List(),heap,allocate,gpu.LastSubmitted(),gpu.CompletedValue(),{std::span<const RtInstance>(instances)});
        Require(frame.records==9,"nine records: five slices, four layer records");
        const auto r0=table.RecordAt(0),room=table.RecordAt(5);
        Require((r0.flags&RtRecordInterior) && (r0.flags&RtRecordMaterial) && !(r0.flags&RtRecordLayers) && r0.extension==5 &&
            room.albedo[2]==3 && room.albedo[3]==4 && room.emissive[0]==0.75f && r0.emissive[0]==0.5f && r0.albedo[0]==0 && r0.albedo[3]==0.25f,
            "Interior: its flag and material, its layer record with the rooms and the depth, its colour and gloss scale");
        for(uint32_t k=1;k<5;++k){const auto r=table.RecordAt(k);
            Require(!(r.flags&RtRecordInterior) && !(r.flags&RtRecordMaterial),"Interior without its bump's, F0's or atlas's view, or its layer record: no material, no flag");}
        (void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    std::printf("rt scene: Interior's records (its flag, its layer record), refused without its bump, F0, atlas or layer record\n");
    upload->Unmap(0,nullptr);table.Close(&heap,gpu.LastSubmitted());
}

// I-0144 12.1 suite 12: the lava (RtMaterialSlice::flow, FlowmapVertexOffset_em): flagged RtRecordFlow with its flow record at
// `extension` (P2, P3 and the scroll in its albedo, TEXCOORD2 its UV element), no blend layers flag, a material with its five views;
// without its albedo's, F0's, bump's or emission's view, its flow record (or with two), the flow map's view or TEXCOORD2, no material
// and no flag. I-0149 « Next » 7: its character form (flow_emission false: no emission view or TEXCOORD2 required) whole, and refused
// without its albedo's, F0's, bump's or flow map's view, its flow record or with two.
void Flow(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas,ID3D12Resource* buffer) {
    D3D12_HEAP_PROPERTIES heap_default{};heap_default.Type=D3D12_HEAP_TYPE_DEFAULT;
    D3D12_RESOURCE_DESC td{};td.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;td.Width=td.Height=1;td.DepthOrArraySize=td.MipLevels=1;
    td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;Microsoft::WRL::ComPtr<ID3D12Resource> texture;
    if(FAILED(gpu.device->CreateCommittedResource(&heap_default,D3D12_HEAP_FLAG_NONE,&td,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&texture))))throw std::runtime_error("test texture");
    D3D12_DESCRIPTOR_HEAP_DESC cd{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,1,D3D12_DESCRIPTOR_HEAP_FLAG_NONE};Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> cpu_heap;
    if(FAILED(gpu.device->CreateDescriptorHeap(&cd,IID_PPV_ARGS(&cpu_heap))))throw std::runtime_error("test cpu heap");
    gpu.device->CreateShaderResourceView(texture.Get(),nullptr,cpu_heap->GetCPUDescriptorHandleForHeapStart());
    const auto view=cpu_heap->GetCPUDescriptorHandleForHeapStart();
    const auto albedo=std::make_shared<int>(1),f0=std::make_shared<int>(2),bump=std::make_shared<int>(3),emission=std::make_shared<int>(4),map=std::make_shared<int>(5);
    auto set=std::make_shared<RtMaterialSet>();set->buffer=buffer;set->slices.resize(18);
    for(auto& q:set->slices){q.index_offset=64;q.index_width=2;q.position_offset=0;q.position_stride=16;q.uv_offset=12;q.uv_stride=16;q.uv_format=RtUvSint16;
        q.material=q.flow=q.flow_emission=true;q.albedo={1,1,1,1};q.emissive={3,3,3,1};q.layers.resize(1);
        q.layers[0].albedo={0.5f,0.25f,0.125f,-0.0625f};q.layers[0].uv_offset=4;q.layers[0].uv_stride=16;q.layers[0].uv_format=RtWeightUnorm8;
        q.layers[0].textures[RtTextureDiffuse]=map;q.layers[0].views[RtTextureDiffuse]=view;
        q.textures[RtTextureDiffuse]=albedo;q.views[RtTextureDiffuse]=view;q.textures[RtTextureSpecular]=f0;q.views[RtTextureSpecular]=view;
        q.textures[RtTextureBump]=bump;q.views[RtTextureBump]=view;q.textures[RtTextureEmissive]=emission;q.views[RtTextureEmissive]=view;}
    // 0: whole; 1: its F0 without a view; 2: its bump without one; 3: its emission without one; 4: no flow record; 5: the flow map
    // without a view; 6: no TEXCOORD2; 7: its albedo without a view (I-0120 S4's rule); 8: two flow records (the step review's L1).
    set->slices[1].views[RtTextureSpecular]={};set->slices[2].views[RtTextureBump]={};set->slices[3].views[RtTextureEmissive]={};set->slices[4].layers.clear();
    set->slices[5].layers[0].views[RtTextureDiffuse]={};set->slices[6].layers[0].uv_stride=0;set->slices[7].views[RtTextureDiffuse]={};
    set->slices[8].layers.push_back(set->slices[8].layers[0]);
    // I-0149 « Next » 7: the character form (FlowmapVertexOffset): flow_emission false, no emissive texture, its flow record with no
    // TEXCOORD2 and no scroll; 9 whole, then without (its step review's L4) 10 its albedo's view, 11 its F0's, 12 its bump's, 13 the flow
    // map's, 14 its flow record; 15 two flow records. Its second step review's L1 (the form, not the pointer): 16 the lava with no emissive
    // texture at all (refused), 17 the character form with an emissive texture and view (taken: the form requires none).
    for(size_t k=9;k<16;++k){auto& q=set->slices[k];q.flow_emission=false;q.emissive={0,0,0,1};q.textures[RtTextureEmissive].reset();q.views[RtTextureEmissive]={};
        q.layers[0].uv_offset=q.layers[0].uv_stride=q.layers[0].uv_format=0;q.layers[0].albedo={0.5f,0.25f,0,0};}
    set->slices[10].views[RtTextureDiffuse]={};set->slices[11].views[RtTextureSpecular]={};set->slices[12].views[RtTextureBump]={};
    set->slices[13].layers[0].views[RtTextureDiffuse]={};set->slices[14].layers.clear();set->slices[15].layers.push_back(set->slices[15].layers[0]);
    set->slices[16].textures[RtTextureEmissive].reset();set->slices[16].views[RtTextureEmissive]={};
    set->slices[17].flow_emission=false;set->slices[17].layers[0].uv_offset=set->slices[17].layers[0].uv_stride=set->slices[17].layers[0].uv_format=0;
    std::vector<RtInstance> instances(1);instances[0].transform={1,0,0,0, 0,1,0,0, 0,0,1,0};instances[0].blas=blas->Structure();instances[0].id=31;
    instances[0].mask=RtMaskView|RtMaskSun;instances[0].materials=set;
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,262144,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtMaterialTable::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>262144)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;r.resource=upload.Get();r.offset=at;return r;};
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),64)))throw std::runtime_error("test bindless heap");
    RtMaterialTable table;
    {auto recording=gpu.RecordIngress();
        const auto frame=table.Encode(gpu.device.Get(),recording.List(),heap,allocate,gpu.LastSubmitted(),gpu.CompletedValue(),{std::span<const RtInstance>(instances)});
        Require(frame.records==36,"thirty-six records: eighteen slices, eighteen flow records");
        const auto r0=table.RecordAt(0),flow=table.RecordAt(18);
        Require((r0.flags&RtRecordFlow) && (r0.flags&RtRecordMaterial) && !(r0.flags&RtRecordLayers) && r0.extension==18 &&
            flow.albedo[0]==0.5f && flow.albedo[1]==0.25f && flow.albedo[2]==0.125f && flow.albedo[3]==-0.0625f && flow.uv_offset==4 && flow.uv_stride==16 &&
            flow.uv_format==RtWeightUnorm8 && flow.textures[RtTextureDiffuse]!=BindlessIndices::none && r0.emissive[0]==3 && r0.albedo[3]==1,
            "the lava: its flag and material, its flow record with P2, P3, the scroll and TEXCOORD2, its emission's scale");
        for(uint32_t k=1;k<9;++k){const auto r=table.RecordAt(k);
            Require(!(r.flags&RtRecordFlow) && !(r.flags&RtRecordMaterial),"the lava without its albedo's, F0's, bump's, emission's or flow map's view, its one flow record or TEXCOORD2: no material, no flag");}
        {const auto r=table.RecordAt(9),f=table.RecordAt(r.extension);
            Require((r.flags&RtRecordFlow) && (r.flags&RtRecordMaterial) && r.textures[RtTextureEmissive]==BindlessIndices::none && f.uv_stride==0 &&
                f.textures[RtTextureDiffuse]!=BindlessIndices::none && f.albedo[2]==0 && f.albedo[3]==0,"the character form: its flag and material with no emission view, its flow record with no TEXCOORD2 and no scroll");}
        for(uint32_t k=10;k<16;++k){const auto r=table.RecordAt(k);
            Require(!(r.flags&RtRecordFlow) && !(r.flags&RtRecordMaterial),"the character form without its albedo's, F0's, bump's or flow map's view, or its one flow record: no material, no flag");}
        {const auto r=table.RecordAt(16);Require(!(r.flags&RtRecordFlow) && !(r.flags&RtRecordMaterial),"the lava with no emissive texture: no material, no flag");}
        {const auto r=table.RecordAt(17);Require((r.flags&RtRecordFlow) && (r.flags&RtRecordMaterial),"the character form with an emissive texture and no TEXCOORD2: taken (the form, not the pointer)");}
        (void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    std::printf("rt scene: the lava's records and its character form's (their flag, their flow record), refused without a view, their one flow record or (the lava) TEXCOORD2\n");
    upload->Unmap(0,nullptr);table.Close(&heap,gpu.LastSubmitted());
}

// I-0144 12.1 suite 12 (its step review's M2): the lava traced by rt_probe (time 0: pa 0, pb 0.5, the weight 1, each texture at
// UV0 + d / 2, the 1x1 textures' one texel): its albedo the raw texel, its gloss the bump's blue, F0 the specular texel, its emission
// the emissive texel x P7 x TEXCOORD2.rgb interpolated. TEXCOORD2 read as four UNORM8 from each vertex's position x (the test
// buffer's floats: 1.0's bytes 00 00 80 3F, so its blue 128/255 where x is 1, 0 where x is 0): at the hit's x 0.625, (0, 0,
// 0.625 x 128/255), its red and green 0 whatever the texel (only the blue channel tells). The second set without its flow record: no material.
// I-0149 « Next » 7's step review M2: the third the character form (flow_emission false, its flow record with no TEXCOORD2 and no scroll):
// the same albedo, gloss and F0; given an emissive texture here (the collect gives it none) with the scale 2, so that the record's uv_stride
// 0 shows: no TEXCOORD2 read, the tint 1, its emission the texel x 2 (its second step review's L3). The fourth the character form as the
// collect gives it (no emissive texture, the scale 0): the same albedo, gloss and F0, no emission (the third step review's L4).
void FlowTraced(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas,ID3D12Resource* buffer) {
    D3D12_HEAP_PROPERTIES heap_default{};heap_default.Type=D3D12_HEAP_TYPE_DEFAULT;
    // the albedo red, F0 0x20 grey, the bump (0.5, 0.5, 200/255), the emission (0xC0, 0x80, 0x40) / 255 (not white: a role left at its default 1 tells, the third step review's H1), the flow map (0.5, 0.5): no flow
    const uint32_t texels[5]{0xFF0000FFu,0xFF202020u,0xFFC88080u,0xFF4080C0u,0xFF008080u};
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,5> textures;
    auto staging=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,4096,D3D12_RESOURCE_STATE_GENERIC_READ);
    {void* mapped{};if(FAILED(staging->Map(0,nullptr,&mapped)))throw std::runtime_error("test map");
        for(int k=0;k<5;++k)std::memcpy(static_cast<uint8_t*>(mapped)+512*k,&texels[k],4);staging->Unmap(0,nullptr);}
    D3D12_DESCRIPTOR_HEAP_DESC cd{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,5,D3D12_DESCRIPTOR_HEAP_FLAG_NONE};Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> cpu_heap;
    if(FAILED(gpu.device->CreateDescriptorHeap(&cd,IID_PPV_ARGS(&cpu_heap))))throw std::runtime_error("test cpu heap");
    const UINT increment=gpu.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    const auto cpu=[&](int k){auto h=cpu_heap->GetCPUDescriptorHandleForHeapStart();h.ptr+=size_t(k)*increment;return h;};
    for(int k=0;k<5;++k){D3D12_RESOURCE_DESC td{};td.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;td.Width=td.Height=1;td.DepthOrArraySize=td.MipLevels=1;
        td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;
        if(FAILED(gpu.device->CreateCommittedResource(&heap_default,D3D12_HEAP_FLAG_NONE,&td,D3D12_RESOURCE_STATE_COPY_DEST,nullptr,IID_PPV_ARGS(&textures[k]))))throw std::runtime_error("test texture");
        gpu.device->CreateShaderResourceView(textures[k].Get(),nullptr,cpu(k));}
    const std::array<std::shared_ptr<const void>,5> owners{std::make_shared<int>(1),std::make_shared<int>(2),std::make_shared<int>(3),std::make_shared<int>(4),std::make_shared<int>(5)};
    std::vector<RtInstance> instances(4);
    for(int k=0;k<4;++k){auto set=std::make_shared<RtMaterialSet>();set->buffer=buffer;set->slices.resize(1);
        auto& q=set->slices[0];q.index_offset=64;q.index_width=2;q.position_offset=0;q.position_stride=16;q.uv_offset=12;q.uv_stride=16;q.uv_format=RtUvSint16;
        q.material=q.flow=true;q.flow_emission=k<2;q.albedo={1,1,1,1};q.emissive={k==3?0.f:2.f,k==3?0.f:2.f,k==3?0.f:2.f,1};q.family=9;
        for(uint32_t role=0;role<(k==3?3u:4u);++role){q.textures[role]=owners[role];q.views[role]=cpu(int(role));q.tiling[role]={1,1,0,0};}
        if(k!=1){q.layers.resize(1);auto& f=q.layers[0];f.textures[RtTextureDiffuse]=owners[4];f.views[RtTextureDiffuse]=cpu(4);f.tiling[RtTextureDiffuse]={1,1,0,0};
            f.albedo={0.5f,1,k>=2?0.f:0.25f,0};f.uv_offset=0;f.uv_stride=k>=2?0u:16u;f.uv_format=k>=2?0u:RtWeightUnorm8;}
        instances[k].transform={1,0,0,10.f*k, 0,1,0,0, 0,0,1,0};instances[k].blas=blas->Structure();instances[k].id=40+k;instances[k].mask=RtMaskView|RtMaskSun;instances[k].materials=set;}
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,262144,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtMaterialTable::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>262144)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;r.resource=upload.Get();r.offset=at;return r;};
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),64)))throw std::runtime_error("test bindless heap");
    RtMaterialTable table;RtTlas tlas;
    struct Ray {float origin[3],tmax,direction[3];uint32_t mask;};
    Ray rays[4]{};for(int k=0;k<4;++k)rays[k]={{10.f*k+0.625f,0.2f,-1},10,{0,0,1},0xFF};
    const auto ray_range=allocate(sizeof rays);std::memcpy(ray_range.cpu,rays,sizeof rays);
    auto answers=Committed(gpu,D3D12_HEAP_TYPE_DEFAULT,512,D3D12_RESOURCE_STATE_COMMON,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,512,D3D12_RESOURCE_STATE_COPY_DEST);
    const uint32_t scene=heap.Allocate(gpu.CompletedValue()),ray_slot=heap.Allocate(gpu.CompletedValue()),answer_slot=heap.Allocate(gpu.CompletedValue()),
        table_slot=heap.Allocate(gpu.CompletedValue()),rows_slot=heap.Allocate(gpu.CompletedValue());
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
    if(FAILED(gpu.device->CreateRootSignature(0,rt_probe_dxil,sizeof rt_probe_dxil,IID_PPV_ARGS(&root))))throw std::runtime_error("probe root");
    D3D12_COMPUTE_PIPELINE_STATE_DESC pd{};pd.pRootSignature=root.Get();pd.CS={rt_probe_dxil,sizeof rt_probe_dxil};
    if(FAILED(gpu.device->CreateComputePipelineState(&pd,IID_PPV_ARGS(&pipeline))))throw std::runtime_error("probe pipeline");
    {auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        std::vector<D3D12_RESOURCE_BARRIER> readable;
        for(int k=0;k<5;++k){D3D12_TEXTURE_COPY_LOCATION dst{textures[k].Get(),D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX};dst.SubresourceIndex=0;
            D3D12_TEXTURE_COPY_LOCATION src{staging.Get(),D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT};src.PlacedFootprint.Offset=512ull*k;
            src.PlacedFootprint.Footprint={DXGI_FORMAT_R8G8B8A8_UNORM,1,1,1,256};list->CopyTextureRegion(&dst,0,0,0,&src,nullptr);
            D3D12_RESOURCE_BARRIER b{};b.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
            b.Transition={textures[k].Get(),0,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE};readable.push_back(b);}
        list->ResourceBarrier(5,readable.data());
        const auto frame=table.Encode(gpu.device.Get(),list.Get(),heap,allocate,gpu.LastSubmitted(),gpu.CompletedValue(),{std::span<const RtInstance>(instances)});
        Require(frame.table && frame.rows && frame.records==7 && frame.instances==4 && frame.firsts.size()==4,"seven records: four slices, three flow records");
        Require((table.RecordAt(frame.firsts[0]).flags&RtRecordFlow) && !(table.RecordAt(frame.firsts[1]).flags&RtRecordMaterial) &&
            (table.RecordAt(frame.firsts[2]).flags&RtRecordFlow) && (table.RecordAt(frame.firsts[3]).flags&RtRecordFlow),"the flow flag with its record, no material without, the character form's flags");
        const auto descs=allocate(4*sizeof(D3D12_RAYTRACING_INSTANCE_DESC));
        RtFillInstanceDescs(instances,reinterpret_cast<D3D12_RAYTRACING_INSTANCE_DESC*>(descs.cpu),frame.firsts);
        const auto top=tlas.Build(gpu.device5.Get(),list.Get(),descs.gpu,4);
        D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_UNKNOWN,D3D12_SRV_DIMENSION_RAYTRACING_ACCELERATION_STRUCTURE,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        sv.RaytracingAccelerationStructure.Location=top;gpu.device->CreateShaderResourceView(nullptr,&sv,heap.Cpu(scene));
        D3D12_SHADER_RESOURCE_VIEW_DESC rv{DXGI_FORMAT_R32_TYPELESS,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        rv.Buffer.FirstElement=ray_range.offset/4;rv.Buffer.NumElements=32;rv.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;
        gpu.device->CreateShaderResourceView(upload.Get(),&rv,heap.Cpu(ray_slot));
        D3D12_SHADER_RESOURCE_VIEW_DESC tv{DXGI_FORMAT_UNKNOWN,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        tv.Buffer.NumElements=frame.records;tv.Buffer.StructureByteStride=sizeof(RtMaterialRecord);
        gpu.device->CreateShaderResourceView(table.TableResource(),&tv,heap.Cpu(table_slot));
        D3D12_SHADER_RESOURCE_VIEW_DESC wv{DXGI_FORMAT_R32_TYPELESS,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        wv.Buffer.NumElements=static_cast<UINT>(4*sizeof(RtInstanceRow)/4);wv.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;gpu.device->CreateShaderResourceView(table.RowsResource(),&wv,heap.Cpu(rows_slot));
        D3D12_UNORDERED_ACCESS_VIEW_DESC av{DXGI_FORMAT_R32_TYPELESS,D3D12_UAV_DIMENSION_BUFFER};av.Buffer.NumElements=128;av.Buffer.Flags=D3D12_BUFFER_UAV_FLAG_RAW;
        gpu.device->CreateUnorderedAccessView(answers.Get(),nullptr,&av,heap.Cpu(answer_slot));
        ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);list->SetComputeRootSignature(root.Get());list->SetPipelineState(pipeline.Get());
        const uint32_t constants[6]{scene,ray_slot,answer_slot,4,table_slot,rows_slot};list->SetComputeRoot32BitConstants(0,6,constants,0);list->Dispatch(1,1,1);
        D3D12_RESOURCE_BARRIER copy{};copy.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        copy.Transition={answers.Get(),0,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&copy);
        list->CopyBufferRegion(readback.Get(),0,answers.Get(),0,64*4+16*4);(void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    uint32_t a[16+48+16]{};{void* read{};const D3D12_RANGE range{0,sizeof a};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(a,read,sizeof a);const D3D12_RANGE none{0,0};readback->Unmap(0,&none);}
    const auto f=[&](int word){float v{};std::memcpy(&v,&a[word],4);return v;};
    const auto near_to=[&](float v,float want){return v>want-0.003f && v<want+0.003f;};
    for(int k=0;k<4;++k)Require(a[4*k]==1 && near_to(f(4*k+1),1) && a[4*k+3]==0,"each ray hits its instance's quad (t = 1, slice 0)");
    // {albedo, gloss} {shading normal, F0's red} {geometric normal, material}, 12 words a ray after the 16 answers; the emissions after.
    const auto m=[&](int ray,int word){return f(16+12*ray+word);};const auto e=[&](int ray,int word){return f(64+4*ray+word);};
    Require(m(0,11)==1 && near_to(m(0,0),1) && near_to(m(0,1),0) && near_to(m(0,2),0),"the lava's albedo: the raw texel");
    Require(near_to(m(0,3),200/255.0f) && near_to(m(0,7),32/255.0f),"its gloss the bump's blue, F0 the specular texel");
    Require(near_to(e(0,0),0) && near_to(e(0,1),0) && near_to(e(0,2),2*(64/255.0f)*0.625f*128/255.0f),"its emission: the texel x P7 x TEXCOORD2 interpolated");
    Require(m(1,11)==0 && near_to(e(1,2),0),"without its flow record: no material, no emission");
    Require(m(2,11)==1 && near_to(m(2,0),1) && near_to(m(2,1),0) && near_to(m(2,2),0) && near_to(m(2,3),200/255.0f) && near_to(m(2,7),32/255.0f),
        "the character form traced: the raw albedo, its gloss the bump's blue, F0 the specular texel");
    Require(near_to(e(2,0),2*(192/255.0f)) && near_to(e(2,1),2*(128/255.0f)) && near_to(e(2,2),2*(64/255.0f)),"the character form's record without TEXCOORD2: its tint 1 (the texel x 2)");
    Require(m(3,11)==1 && near_to(m(3,0),1) && near_to(m(3,1),0) && near_to(m(3,2),0) && near_to(m(3,3),200/255.0f) && near_to(m(3,7),32/255.0f) &&
        near_to(e(3,0),0) && near_to(e(3,1),0) && near_to(e(3,2),0),"the character form as the collect gives it: the raw albedo, gloss and F0, no emission");
    std::printf("rt scene: the lava traced: its raw albedo, gloss and F0, its emission x P7 x TEXCOORD2, no material without its flow record; its character form with an emissive texture its tint 1 without TEXCOORD2, as the collect gives it no emission\n");
    upload->Unmap(0,nullptr);tlas.Close();table.Close(&heap,gpu.LastSubmitted());
}

// I-0149 « Next » 7 (T8v): the eye's record traced by rt_probe (EyeIbl, EyeIbl_Bloody: RtMaterialSlice::eye with `skin`). One 1x1 diffuse
// texel (0x40 grey, alpha 0x80), specular 0x20 grey, bump (0.5, 0.5, 200/255); the instance's colour c (RtInstance::skin). The first the eye:
// albedo = saturate(sqrt(t) + c a)², a the diffuse texel's alpha; the second the skin (no eye bit), same colour: saturate(sqrt(t) + c)²;
// the third the eye with the colour 0 (w -1, unread): the raw texel. The eye's gloss and F0 the skin's (the bump's blue, the specular texel);
// the records' flags: the eye's RtRecordSkin | RtRecordEye, the skin's RtRecordSkin alone. The expectations computed from the formulas.
void EyeTraced(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas,ID3D12Resource* buffer) {
    D3D12_HEAP_PROPERTIES heap_default{};heap_default.Type=D3D12_HEAP_TYPE_DEFAULT;
    const uint32_t texels[3]{0x80404040u,0xFF202020u,0xFFC88080u};   // R8G8B8A8: the diffuse (alpha 0x80), the specular, the bump
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,3> textures;
    auto staging=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,4096,D3D12_RESOURCE_STATE_GENERIC_READ);
    {void* mapped{};if(FAILED(staging->Map(0,nullptr,&mapped)))throw std::runtime_error("test map");
        for(int k=0;k<3;++k)std::memcpy(static_cast<uint8_t*>(mapped)+512*k,&texels[k],4);staging->Unmap(0,nullptr);}
    D3D12_DESCRIPTOR_HEAP_DESC cd{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,3,D3D12_DESCRIPTOR_HEAP_FLAG_NONE};Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> cpu_heap;
    if(FAILED(gpu.device->CreateDescriptorHeap(&cd,IID_PPV_ARGS(&cpu_heap))))throw std::runtime_error("test cpu heap");
    const UINT increment=gpu.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    const auto cpu=[&](int k){auto h=cpu_heap->GetCPUDescriptorHandleForHeapStart();h.ptr+=size_t(k)*increment;return h;};
    for(int k=0;k<3;++k){D3D12_RESOURCE_DESC td{};td.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;td.Width=td.Height=1;td.DepthOrArraySize=td.MipLevels=1;
        td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;
        if(FAILED(gpu.device->CreateCommittedResource(&heap_default,D3D12_HEAP_FLAG_NONE,&td,D3D12_RESOURCE_STATE_COPY_DEST,nullptr,IID_PPV_ARGS(&textures[k]))))throw std::runtime_error("test texture");
        gpu.device->CreateShaderResourceView(textures[k].Get(),nullptr,cpu(k));}
    const std::array<std::shared_ptr<const void>,3> owners{std::make_shared<int>(1),std::make_shared<int>(2),std::make_shared<int>(3)};
    std::vector<RtInstance> instances(3);
    for(int k=0;k<3;++k){auto set=std::make_shared<RtMaterialSet>();set->buffer=buffer;set->slices.resize(1);set->skin=true;
        auto& q=set->slices[0];q.index_offset=64;q.index_width=2;q.position_offset=0;q.position_stride=16;q.uv_offset=12;q.uv_stride=16;q.uv_format=RtUvSint16;
        q.material=true;q.alpha=false;q.skin=true;q.eye=k!=1;q.albedo={1,1,1,1};q.family=9;
        for(uint32_t role=0;role<3;++role){q.textures[role]=owners[role];q.views[role]=cpu(int(role));q.tiling[role]={1,1,0,0};}
        instances[k].transform={1,0,0,10.f*k, 0,1,0,0, 0,0,1,0};instances[k].blas=blas->Structure();instances[k].id=60+k;instances[k].mask=RtMaskView|RtMaskSun;instances[k].materials=set;
        instances[k].skin=k==2?std::array<float,4>{0,0,0,-1}:std::array<float,4>{0.25f,0.5f,-0.25f,1};}
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,262144,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtMaterialTable::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>262144)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;r.resource=upload.Get();r.offset=at;return r;};
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),64)))throw std::runtime_error("test bindless heap");
    RtMaterialTable table;RtTlas tlas;
    struct Ray {float origin[3],tmax,direction[3];uint32_t mask;};
    Ray rays[3]{};for(int k=0;k<3;++k)rays[k]={{10.f*k+0.625f,0.2f,-1},10,{0,0,1},0xFF};
    const auto ray_range=allocate(sizeof rays);std::memcpy(ray_range.cpu,rays,sizeof rays);
    auto answers=Committed(gpu,D3D12_HEAP_TYPE_DEFAULT,512,D3D12_RESOURCE_STATE_COMMON,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,512,D3D12_RESOURCE_STATE_COPY_DEST);
    const uint32_t scene=heap.Allocate(gpu.CompletedValue()),ray_slot=heap.Allocate(gpu.CompletedValue()),answer_slot=heap.Allocate(gpu.CompletedValue()),
        table_slot=heap.Allocate(gpu.CompletedValue()),rows_slot=heap.Allocate(gpu.CompletedValue());
    Microsoft::WRL::ComPtr<ID3D12RootSignature> root;Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline;
    if(FAILED(gpu.device->CreateRootSignature(0,rt_probe_dxil,sizeof rt_probe_dxil,IID_PPV_ARGS(&root))))throw std::runtime_error("probe root");
    D3D12_COMPUTE_PIPELINE_STATE_DESC pd{};pd.pRootSignature=root.Get();pd.CS={rt_probe_dxil,sizeof rt_probe_dxil};
    if(FAILED(gpu.device->CreateComputePipelineState(&pd,IID_PPV_ARGS(&pipeline))))throw std::runtime_error("probe pipeline");
    std::array<uint32_t,3> flags{};
    {auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        std::vector<D3D12_RESOURCE_BARRIER> readable;
        for(int k=0;k<3;++k){D3D12_TEXTURE_COPY_LOCATION dst{textures[k].Get(),D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX};dst.SubresourceIndex=0;
            D3D12_TEXTURE_COPY_LOCATION src{staging.Get(),D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT};src.PlacedFootprint.Offset=512ull*k;
            src.PlacedFootprint.Footprint={DXGI_FORMAT_R8G8B8A8_UNORM,1,1,1,256};list->CopyTextureRegion(&dst,0,0,0,&src,nullptr);
            D3D12_RESOURCE_BARRIER b{};b.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
            b.Transition={textures[k].Get(),0,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE};readable.push_back(b);}
        list->ResourceBarrier(3,readable.data());
        const auto frame=table.Encode(gpu.device.Get(),list.Get(),heap,allocate,gpu.LastSubmitted(),gpu.CompletedValue(),{std::span<const RtInstance>(instances)});
        Require(frame.table && frame.rows && frame.records==3 && frame.instances==3 && frame.firsts.size()==3,"three records: three one-slice instances");
        for(int k=0;k<3;++k)flags[k]=table.RecordAt(frame.firsts[k]).flags;
        const auto descs=allocate(3*sizeof(D3D12_RAYTRACING_INSTANCE_DESC));
        RtFillInstanceDescs(instances,reinterpret_cast<D3D12_RAYTRACING_INSTANCE_DESC*>(descs.cpu),frame.firsts);
        const auto top=tlas.Build(gpu.device5.Get(),list.Get(),descs.gpu,3);
        D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_UNKNOWN,D3D12_SRV_DIMENSION_RAYTRACING_ACCELERATION_STRUCTURE,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        sv.RaytracingAccelerationStructure.Location=top;gpu.device->CreateShaderResourceView(nullptr,&sv,heap.Cpu(scene));
        D3D12_SHADER_RESOURCE_VIEW_DESC rv{DXGI_FORMAT_R32_TYPELESS,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        rv.Buffer.FirstElement=ray_range.offset/4;rv.Buffer.NumElements=24;rv.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;
        gpu.device->CreateShaderResourceView(upload.Get(),&rv,heap.Cpu(ray_slot));
        D3D12_SHADER_RESOURCE_VIEW_DESC tv{DXGI_FORMAT_UNKNOWN,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        tv.Buffer.NumElements=frame.records;tv.Buffer.StructureByteStride=sizeof(RtMaterialRecord);
        gpu.device->CreateShaderResourceView(table.TableResource(),&tv,heap.Cpu(table_slot));
        D3D12_SHADER_RESOURCE_VIEW_DESC wv{DXGI_FORMAT_R32_TYPELESS,D3D12_SRV_DIMENSION_BUFFER,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        wv.Buffer.NumElements=static_cast<UINT>(3*sizeof(RtInstanceRow)/4);wv.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;gpu.device->CreateShaderResourceView(table.RowsResource(),&wv,heap.Cpu(rows_slot));
        D3D12_UNORDERED_ACCESS_VIEW_DESC av{DXGI_FORMAT_R32_TYPELESS,D3D12_UAV_DIMENSION_BUFFER};av.Buffer.NumElements=128;av.Buffer.Flags=D3D12_BUFFER_UAV_FLAG_RAW;
        gpu.device->CreateUnorderedAccessView(answers.Get(),nullptr,&av,heap.Cpu(answer_slot));
        ID3D12DescriptorHeap* heaps[]{heap.Heap()};list->SetDescriptorHeaps(1,heaps);list->SetComputeRootSignature(root.Get());list->SetPipelineState(pipeline.Get());
        const uint32_t constants[6]{scene,ray_slot,answer_slot,3,table_slot,rows_slot};list->SetComputeRoot32BitConstants(0,6,constants,0);list->Dispatch(1,1,1);
        D3D12_RESOURCE_BARRIER copy{};copy.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        copy.Transition={answers.Get(),0,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&copy);
        list->CopyBufferRegion(readback.Get(),0,answers.Get(),0,3*16+3*48);(void)recording.Commit();}   // the answers (16 bytes a ray), then the materials (48 bytes a ray)
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    uint32_t a[12+36]{};{void* read{};const D3D12_RANGE range{0,sizeof a};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(a,read,sizeof a);const D3D12_RANGE none{0,0};readback->Unmap(0,&none);}
    const auto f=[&](int word){float v{};std::memcpy(&v,&a[word],4);return v;};
    const auto near_to=[&](float v,float want){return v>want-0.003f && v<want+0.003f;};
    for(int k=0;k<3;++k)Require(a[4*k]==1 && near_to(f(4*k+1),1) && a[4*k+3]==0,"each ray hits its instance's quad (t = 1, slice 0)");
    // {albedo, gloss} {shading normal, F0's red} {geometric normal, material}, 12 words a ray after the 12 answers.
    const auto m=[&](int ray,int word){return f(12+12*ray+word);};
    const float t=64/255.0f,alpha=128/255.0f,colour[3]{0.25f,0.5f,-0.25f};
    const auto curve=[&](float c){const float v=std::min(std::max(std::sqrt(t)+c,0.f),1.f);return v*v;};
    for(int k=0;k<3;++k)Require(m(k,11)==1,"each instance's record gives a material");
    for(int c=0;c<3;++c)Require(near_to(m(0,c),curve(colour[c]*alpha)),"the eye: saturate(sqrt(t) + c a)², a the diffuse texel's alpha");
    for(int c=0;c<3;++c)Require(near_to(m(1,c),curve(colour[c])),"the skin: saturate(sqrt(t) + c)², the alpha unread");
    for(int c=0;c<3;++c)Require(near_to(m(2,c),t),"the eye with the colour 0: the raw texel");
    Require(near_to(m(0,3),m(1,3)) && near_to(m(0,7),m(1,7)) && near_to(m(0,3),200/255.0f) && near_to(m(0,7),32/255.0f),"the eye's gloss and F0 the skin's: the bump's blue, the specular texel");
    Require((flags[0]&RtRecordSkin) && (flags[0]&RtRecordEye) && (flags[2]&RtRecordSkin) && (flags[2]&RtRecordEye) && (flags[1]&RtRecordSkin) && !(flags[1]&RtRecordEye),
        "the eye's record: RtRecordSkin | RtRecordEye; the skin's: RtRecordSkin alone");
    std::printf("rt scene: the eye traced: the skin's curve with the tint x the diffuse texel's alpha, the skin's own without the eye bit, the raw texel with the colour 0; its gloss and F0 the skin's; its record's flags\n");
    upload->Unmap(0,nullptr);tlas.Close();table.Close(&heap,gpu.LastSubmitted());
}

// I-0143 tranche 4: the pulsed emissive blend (RtMaterialSlice::blend_pulse, MultiBlend2_et1_em_Mask2) and the cinder rim
// (RtMaterialSlice::rim). The pulse: its record after the emission's (the shader's extension + layers), both flags with its emission
// view when the pulse's two views are there; without its specular view no emission view (the flags harmless); without the pulse record
// neither flag nor emission view. The rim: RtRecordRim without RtRecordLayers, its layer record at `extension` (Mt, Mn, Mv, Mlo; Mhi,
// Mf, Mp, Ms); without its atlas's view, or with Ms not 0 and no F0 view, no rim but the material kept; Ms 0 needs no F0 view.
void PulseAndRim(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas,ID3D12Resource* buffer) {
    D3D12_HEAP_PROPERTIES heap_default{};heap_default.Type=D3D12_HEAP_TYPE_DEFAULT;
    D3D12_RESOURCE_DESC td{};td.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;td.Width=td.Height=1;td.DepthOrArraySize=td.MipLevels=1;
    td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;Microsoft::WRL::ComPtr<ID3D12Resource> texture;
    if(FAILED(gpu.device->CreateCommittedResource(&heap_default,D3D12_HEAP_FLAG_NONE,&td,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&texture))))throw std::runtime_error("test texture");
    D3D12_DESCRIPTOR_HEAP_DESC cd{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,1,D3D12_DESCRIPTOR_HEAP_FLAG_NONE};Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> cpu_heap;
    if(FAILED(gpu.device->CreateDescriptorHeap(&cd,IID_PPV_ARGS(&cpu_heap))))throw std::runtime_error("test cpu heap");
    gpu.device->CreateShaderResourceView(texture.Get(),nullptr,cpu_heap->GetCPUDescriptorHandleForHeapStart());
    const auto view=cpu_heap->GetCPUDescriptorHandleForHeapStart();
    std::array<std::shared_ptr<const void>,8> owners;for(int k=0;k<8;++k)owners[k]=std::make_shared<int>(k);
    auto set=std::make_shared<RtMaterialSet>();set->buffer=buffer;set->slices.resize(7);
    for(auto& q:set->slices){q.index_offset=64;q.index_width=2;q.position_offset=0;q.position_stride=16;q.uv_offset=12;q.uv_stride=16;q.uv_format=RtUvSint16;
        q.material=true;q.textures[RtTextureDiffuse]=owners[0];q.views[RtTextureDiffuse]=view;}
    // 0 to 2: the pulsed blend whole, its pulse's specular view missing, its pulse record missing.
    for(int k=0;k<3;++k){auto& q=set->slices[k];q.unscrolled=q.blend_emissive=q.blend_pulse=true;q.emissive={0.75f,0.75f,0.75f,1};
        q.textures[RtTextureEmissive]=owners[1];q.views[RtTextureEmissive]=view;q.layers.resize(k==2?2:3);
        q.layers[0].textures[RtTextureDiffuse]=owners[0];q.layers[0].views[RtTextureDiffuse]=view;q.layers[0].albedo={0.5f,0.25f,2,2};
        q.layers[0].textures[RtTextureEmissive]=owners[2];q.layers[0].views[RtTextureEmissive]=view;
        q.layers[1].textures[RtTextureEmissive]=owners[3];q.layers[1].views[RtTextureEmissive]=view;
        if(k<2){auto& p=q.layers[2];p.textures[RtTextureDiffuse]=owners[4];p.views[RtTextureDiffuse]=view;p.textures[RtTextureSpecular]=owners[5];
            p.views[RtTextureSpecular]=k==1?D3D12_CPU_DESCRIPTOR_HANDLE{}:view;p.albedo={0.1f,0.2f,0.3f,0.4f};p.emissive={0.05f,0,0,0};}}
    // 3 to 6: the rim whole (Ms 0.5), its atlas without a view, Ms 0.5 without the F0 view, Ms 0 without the F0 view.
    for(int k=3;k<7;++k){auto& q=set->slices[k];q.rim=true;q.emissive={0.25f,0.25f,0.25f,2};
        q.textures[RtTextureSpecular]=owners[6];q.views[RtTextureSpecular]=k>=5?D3D12_CPU_DESCRIPTOR_HANDLE{}:view;q.layers.resize(1);auto& r=q.layers[0];
        r.uv_offset=8;r.uv_stride=16;r.uv_format=RtWeightUnorm8;r.textures[RtTextureDiffuse]=owners[7];r.views[RtTextureDiffuse]=view;
        r.textures[RtTextureSpecular]=owners[5];r.views[RtTextureSpecular]=k==4?D3D12_CPU_DESCRIPTOR_HANDLE{}:view;
        r.albedo={0.1f,0.2f,3,0.05f};r.emissive={0.95f,0.5f,2,k==6?0.f:0.5f};}
    std::vector<RtInstance> instances(1);instances[0].transform={1,0,0,0, 0,1,0,0, 0,0,1,0};instances[0].blas=blas->Structure();instances[0].id=40;
    instances[0].mask=RtMaskView|RtMaskSun;instances[0].materials=set;
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,262144,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used{};
    const RtMaterialTable::Upload allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>262144)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;r.resource=upload.Get();r.offset=at;return r;};
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),64)))throw std::runtime_error("test bindless heap");
    RtMaterialTable table;
    {auto recording=gpu.RecordIngress();
        const auto frame=table.Encode(gpu.device.Get(),recording.List(),heap,allocate,gpu.LastSubmitted(),gpu.CompletedValue(),{std::span<const RtInstance>(instances)});
        Require(frame.records==19,"nineteen records: seven slices, three, three and two blend layer records, one rim record each");
        const auto r0=table.RecordAt(0),r1=table.RecordAt(1),r2=table.RecordAt(2),pulse=table.RecordAt(9);
        Require((r0.flags&RtRecordBlendEmissive) && (r0.flags&RtRecordBlendPulse) && (r0.flags&RtRecordLayers) && r0.extension==7 &&
            r0.textures[RtTextureEmissive]!=BindlessIndices::none,"the pulsed blend: both flags, its layers from 7, its emission view");
        Require(pulse.textures[RtTextureDiffuse]!=BindlessIndices::none && pulse.textures[RtTextureSpecular]!=BindlessIndices::none &&
            pulse.albedo[2]==0.3f && pulse.emissive[0]==0.05f,"its pulse record after the emission's (extension + layers): rows 8 and 11, P5 to P8, P4");
        Require(r1.extension==10 && r1.textures[RtTextureEmissive]==BindlessIndices::none && !(r1.flags&RtRecordBlendPulse),
            "the pulse's specular view missing: no emission view, no pulse flag (I-0143 tranche 4's final review L4)");
        Require(r2.extension==13 && !(r2.flags&RtRecordBlendEmissive) && !(r2.flags&RtRecordBlendPulse) && r2.textures[RtTextureEmissive]==BindlessIndices::none,
            "no pulse record: neither flag, no emission view");
        const auto r3=table.RecordAt(3),rim=table.RecordAt(15);
        Require((r3.flags&RtRecordRim) && (r3.flags&RtRecordMaterial) && !(r3.flags&RtRecordLayers) && r3.extension==15 && r3.emissive[3]==2 &&
            rim.uv_stride==16 && rim.uv_format==RtWeightUnorm8 && rim.albedo[2]==3 && rim.emissive[0]==0.95f && rim.emissive[3]==0.5f,
            "the rim: its flag without the blend's, its layer record with TEXCOORD1, Mt to Mlo and Mhi to Ms, Pr Mr in the emissive's w");
        for(uint32_t k=4;k<6;++k){const auto r=table.RecordAt(k);
            Require(!(r.flags&RtRecordRim) && (r.flags&RtRecordMaterial),"the rim without its atlas's view, or Ms not 0 without F0's: no rim, the material kept");}
        Require((table.RecordAt(6).flags&RtRecordRim)!=0,"Ms 0: the rim needs no F0 view");
        (void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    std::printf("rt scene: the pulsed blend's and the cinder rim's records, each refused without its views\n");
    upload->Unmap(0,nullptr);table.Close(&heap,gpu.LastSubmitted());
}

// I-0117 T4: the control view's camera (pure), then the pass on the hardware device against the model's quad (x, y in [0, 1] at
// z = 0, its triangle hidden behind it). First a camera 2 before its centre and a 4x4 raster depth whose rows are the quad's depth,
// 3 % farther, 50 % farther, and two empty pixels with one nearer: the classes counted (agree, close, nearer, farther, extra), then
// with the sun casters' mask (no hit): missed and sky; the classes picture's empty pixel with a hit in magenta. Then (step review
// M1) an 8x4 view whose corner sees the quad's top right corner, with half a pixel of jitter, over an empty raster: the hit pixels
// are the left three columns of the lower two rows, which a flipped axis, swapped lens scales or the jitter's sign would move.
SceneViewInput ViewCamera() {
    SceneViewInput c{};c.serial=1;c.camera_pose={1,0,0,0, 0,1,0,0, 0,0,1,0, 0.5f,0.5f,-2,1};c.vertical_fov=2*std::atan(0.125f);c.near_plane=0.1f;c.far_plane=100;
    c.width=c.height=4;return c;}
// I-0119 R3a (final review L6): two sets give the same records only when every field, texture and view agrees.
void SameMaterials() {
    RtMaterialSet a;a.slices.resize(2);a.slices[0].material=true;a.slices[0].albedo={0.5f,0.5f,0.5f,0.25f};
    const auto texture=std::make_shared<int>(1);a.slices[1].textures[RtTextureBump]=texture;a.slices[1].views[RtTextureBump].ptr=42;
    auto b=a;Require(RtSameMaterials(a,b),"a copy: the same records");
    b.slices[1].textures[RtTextureBump]=std::make_shared<int>(1);Require(!RtSameMaterials(a,b),"another texture: other records");
    b=a;b.slices[0].albedo[3]=0.5f;Require(!RtSameMaterials(a,b),"another gloss scale: other records");
    b=a;b.slices[0].emits_only=!a.slices[0].emits_only;Require(!RtSameMaterials(a,b),"emission-only or not: other records");   // I-0143 tranche 1
    b=a;b.slices[0].blend_emissive=true;Require(!RtSameMaterials(a,b),"an emissive blend or not: other records");   // I-0143 tranche 2
    b=a;b.slices[0].rock=true;Require(!RtSameMaterials(a,b),"RockBlend or not: other records");   // I-0143 tranche 3
    b=a;b.slices[0].interior=true;Require(!RtSameMaterials(a,b),"Interior or not: other records");
    b=a;b.slices[0].flow=true;Require(!RtSameMaterials(a,b),"the lava's flow or not: other records");   // I-0144 12.1 suite 12
    b=a;b.slices[0].flow_emission=true;Require(!RtSameMaterials(a,b),"the flow's form (the lava's emission or not): other records");   // I-0149 « Next » 7
    b=a;b.slices[0].blend_pulse=true;Require(!RtSameMaterials(a,b),"a pulsed blend or not: other records");   // I-0143 tranche 4
    b=a;b.slices[0].rim=true;Require(!RtSameMaterials(a,b),"the cinder rim or not: other records");
    b=a;b.non_opaque=true;Require(!RtSameMaterials(a,b),"another opacity: other records");
    b=a;b.slices.pop_back();Require(!RtSameMaterials(a,b),"fewer slices: other records");
    a.slices[0].layers.resize(1);b=a;Require(RtSameMaterials(a,b),"R3c: a blend's copy: the same records");
    b.slices[0].layers[0].tiling[RtTextureDiffuse][0]=2;Require(!RtSameMaterials(a,b),"R3c: another layer's tiling: other records");
    b=a;b.slices[0].mul=true;Require(!RtSameMaterials(a,b),"R3c: a Mul piece's second layer: other records");
    b=a;b.slices[0].mul=b.slices[0].mul_mask=true;Require(!RtSameMaterials(a,b),"R3c: a MulMask piece: other records");
    b=a;b.slices[0].skin=b.skin=true;Require(!RtSameMaterials(a,b),"R3c: the skin's curve: other records");
    b=a;b.slices[0].hair=b.skin=true;Require(!RtSameMaterials(a,b),"R3c: the hair's curve: other records");
    b=a;b.slices[0].eye=b.slices[0].skin=b.skin=true;{auto c=a;c.slices[0].skin=c.skin=true;Require(!RtSameMaterials(c,b),"I-0149 « Next » 7: the eye's curve against the skin's: other records");}   // T8v
    b=a;b.slices[0].mul=b.slices[0].face=true;Require(!RtSameMaterials(a,b),"R3c: the face: other records");
    b=a;b.slices[0].mul=b.slices[0].face=b.slices[0].face_both=true;{auto c=a;c.slices[0].mul=c.slices[0].face=true;Require(!RtSameMaterials(c,b),"R3c: the face image curved: other records");}
    // I-0149 T8a (the stand-in's step review M1, L3): the diffuse stand-in's flag tells the records apart, its bit pinned (rt_material.hlsli's pair: the build's check)
    b=a;b.slices[0].diffuse_stand_in=true;Require(!RtSameMaterials(a,b),"T8a: the diffuse stand-in: other records");
    Require(RtRecordDiffuseStandIn==(1u<<22) && !(RtRecordDiffuseStandIn&(RtRecordDielectric|RtRecordCrystal|RtRecordRim|RtRecordFlow|RtRecordMaterial)),"T8a: RtRecordDiffuseStandIn is bit 22, apart from the others");
    Require(RtRecordEye==(1u<<26) && !(RtRecordEye&(RtRecordAlpha|RtRecordAlphaTexture|RtRecordNormal|RtRecordTangent|RtRecordMaterial|RtRecordLayers|RtRecordUnscrolled|RtRecordNormalHalf|RtRecordTangentHalf|RtRecordMul|RtRecordMulMask|RtRecordSkin|RtRecordHair|RtRecordFace|RtRecordFaceBoth|RtRecordForward|RtRecordBlendEmissive|RtRecordRock|RtRecordInterior|RtRecordBlendPulse|RtRecordRim|RtRecordDielectric|RtRecordDiffuseStandIn|RtRecordCrystal|RtRecordFlow|RtRecordWaterBump)),
        "I-0149 « Next » 7 (T8v): RtRecordEye is bit 26, apart from the others (rt_material.hlsli's pair: the build's check)");
}
// T5: an instance's masks by its slices' material classes (RtInstanceMask).
void SurfaceMasks() {
    const uint8_t all=RtMaskView|RtMaskSun|RtMaskLocal|RtMaskReflection;
    Require(RtInstanceMask(all,{})==all && RtInstanceMask(0,{})==RtMaskOther,"not classed: the engine's bits, an empty mask Other");
    Require(RtInstanceMask(all,{true,0x1,true,true})==all && RtInstanceMask(all,{true,0x104,true,true})==all,"a G-buffer slice that casts: every bit kept");
    Require(RtInstanceMask(all,{true,0x82,false})==(RtMaskForward|RtMaskReflection),"a forward-only instance with no caster (the sky's dome): forward and reflection only");
    Require(RtInstanceMask(RtMaskSun,{true,0x80,false})==RtMaskOther,"a forward caster alone: nothing left, Other");
    Require(RtInstanceMask(RtMaskView|RtMaskSun,{true,0x5,false,true})==RtMaskView,"G-buffer slices none of which casts (no-cast, Decal): the view alone");
    Require(RtInstanceMask(all,{true,0x1,false,false})==(RtMaskForward|RtMaskReflection),"a G-buffer class drawn without a depth write (the High Wall's sky): no surface");
    Require(RtInstanceMask(RtMaskView|RtMaskSun,{true,0x82|0x1,true,true,true,true})==(RtMaskView|RtMaskSun|RtMaskForward),"a mixed instance with forward slices: their bit added");
    Require(RtInstanceMask(RtMaskView|RtMaskSun,{true,0x1,true,true,true,false})==(RtMaskView|RtMaskSun),"mixed by casting alone (a Decal slice): no forward bit");
    Require(RtSliceKeep(true,true)==(0xFF&~(RtMaskForward|RtMaskWater)) && RtSliceKeep(true,false)==(0xFF&~(RtMaskForward|RtMaskWater|RtMaskSun|RtMaskLocal|RtMaskLocalAdded)) &&
        RtSliceKeep(false,true)==(RtMaskForward|RtMaskReflection|RtMaskSun|RtMaskLocal|RtMaskLocalAdded) &&
        RtSliceKeep(false,false)==(RtMaskForward|RtMaskReflection),"a slice's ray bits: a casting surface, a surface, an overlay");
    // I-0125 R6c: a water slice (forward, no caster) answers the water's rays besides the forward and reflection ones; its instance
    // gains the water bit.
    Require(RtSliceKeep(false,false,true)==(RtMaskForward|RtMaskReflection|RtMaskWater) && RtSliceKeep(true,false,true)==(0xFF&~(RtMaskForward|RtMaskSun|RtMaskLocal|RtMaskLocalAdded)),
        "R6c: a water slice's ray bits");
    // I-0144 « Next » 4b: RtMaskLocalAdded (the split, D-0318's default) leaves an instance none of whose slices casts, stays on a casting one.
    Require(RtInstanceMask(RtMaskView|RtMaskLocalAdded,{true,0x5,false,true})==RtMaskView && (RtInstanceMask(RtMaskView|RtMaskLocalAdded,{true,0x1,true,true})&RtMaskLocalAdded)!=0,
        "4b: the added caster bit by casting");
    {RtSurfaceClasses water{true,0x80,false};water.overlays=true;water.water=true;
        Require(RtInstanceMask(RtMaskView|RtMaskReflection,water)==(RtMaskForward|RtMaskReflection|RtMaskWater),"R6c: a water piece's instance: forward, reflection and water");
        Require(RtInstanceMask(RtMaskReflection,water)==RtMaskReflection,"R6c (step review L1): a water piece the eye does not see: no water bit");}
    // I-0118 R5c: the cascade row's casters (class mask 0x107 but a Decal or a no-cast byte): a surface, a transparent slice (the
    // hair's class 2, whatever its depth write); not a forward slice (0x80), a decal class, nor a G-buffer slice without a depth write.
    Require(RtSliceCasts(0x1,true,false,false,false) && RtSliceCasts(0x4,true,false,false,false) && RtSliceCasts(0x100,true,false,false,false) &&
        RtSliceCasts(0x2,false,false,false,false) && !RtSliceCasts(0x80,false,false,false,false) && !RtSliceCasts(0x8,false,false,false,false) &&
        !RtSliceCasts(0x10,false,false,false,false) && !RtSliceCasts(0x1,false,false,false,false) && !RtSliceCasts(0x2,false,true,false,false) &&
        !RtSliceCasts(0x2,false,false,true,false) && !RtSliceCasts(0x1,true,false,true,false) && !RtSliceCasts(0x2,false,false,false,true) &&
        !RtSliceCasts(0x1,true,false,false,true),"R5c: a slice's casting by the cascade row (a surface as the caller finds it, class 2 whatever, no other class without a surface; a water or refraction material refused)");
    Require(RtSliceKeep(false,true)==(RtMaskForward|RtMaskReflection|RtMaskSun|RtMaskLocal|RtMaskLocalAdded),"R5c: a transparent caster answers the casters' rays, never the view's");
    Require(RtInstanceMask(all,{true,0x82,true,false,true,true,true})==(RtMaskForward|RtMaskSun|RtMaskLocal|RtMaskReflection),
        "R5c: the hair (forward and transparent slices, the latter casting): the view's bit forward, the casters' kept");
    Require(RtInstanceMask(RtMaskView|RtMaskReflection,{true,0x2,true,false,false,true,true})==(RtMaskForward|RtMaskReflection),
        "R5c: a transparent caster the engine keeps out of the casters (category 1): no caster bit added");
}
void ViewCameraMaths() {
    auto c=ViewCamera();c.jitter_x=0.25f;c.jitter_y=-0.5f;RtViewConstants v{};
    Require(RtViewCameraOf(c,v),"the camera admitted");
    Require(std::abs(v.position[3]-8)<1e-4f && std::abs(v.forward[3]-8)<1e-4f && v.right[3]==0.1f && v.up[3]==100,"the lens (sy = sx = 1 / tan(fov / 2)) and the planes");
    Require(v.position[0]==0.5f && v.position[2]==-2 && v.forward[2]==1 && v.width==4,"the camera's rows");
    Require(std::abs(v.jitter[0]-0.125f)<1e-6f && std::abs(v.jitter[1]-0.25f)<1e-6f && v.jitter[2]==0.25f,"the jitter in NDC (2 jx / W, -2 jy / H)");
    c.vertical_fov=0;Require(!RtViewCameraOf(c,v),"a refused camera");
}
struct ViewRun {RtViewCounts counts,masked;std::vector<uint8_t> classes;};   // classes: R8G8B8A8 rows of 256 bytes
// The pass over `depth` (view z by pixel, row after row; 0 an empty pixel) from `camera`, once with the view's mask and once with
// the sun casters'; the classes picture of the first.
ViewRun RunView(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas,const SceneViewInput& camera,const std::vector<float>& z) {
    const uint32_t width=camera.width,height=camera.height;const float n=camera.near_plane,f=camera.far_plane,a=f/(f-n);
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,8192,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){const float v=z[y*width+x],d=v?a-a*n/v:1.0f;std::memcpy(mapped+256*y+4*x,&d,4);}
    RtInstance instance;instance.transform={1,0,0,0, 0,1,0,0, 0,0,1,0};instance.blas=blas->Structure();instance.id=3;instance.mask=RtMaskView;
    RtFillInstanceDescs(std::span<const RtInstance>(&instance,1),reinterpret_cast<D3D12_RAYTRACING_INSTANCE_DESC*>(mapped+2048));
    uint64_t used=4096;
    const auto allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>8192)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;return r;};
    D3D12_HEAP_PROPERTIES heap_type{};heap_type.Type=D3D12_HEAP_TYPE_DEFAULT;
    const auto texture=[&](DXGI_FORMAT format,D3D12_RESOURCE_FLAGS flags,D3D12_RESOURCE_STATES state){D3D12_RESOURCE_DESC d{};d.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;
        d.Width=width;d.Height=height;d.DepthOrArraySize=d.MipLevels=1;d.Format=format;d.SampleDesc.Count=1;d.Flags=flags;Microsoft::WRL::ComPtr<ID3D12Resource> r;
        if(FAILED(gpu.device->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&d,state,nullptr,IID_PPV_ARGS(&r))))throw std::runtime_error("test texture");return r;};
    auto depth=texture(DXGI_FORMAT_R32_FLOAT,D3D12_RESOURCE_FLAG_NONE,D3D12_RESOURCE_STATE_COPY_DEST);
    auto traced=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    auto classes=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    auto counts=Committed(gpu,D3D12_HEAP_TYPE_DEFAULT,RtView::kCountBytes,D3D12_RESOURCE_STATE_COMMON,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
    // The two passes' counts at 0 and kSecond, the classes picture at kPicture (I-0125 R6a: the counts 20,544 bytes with the families).
    constexpr uint64_t kSecond=20736,kPicture=41472,kBytes=57344;
    static_assert(RtView::kCountBytes<=kSecond && kSecond+RtView::kCountBytes<=kPicture);
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,kBytes,D3D12_RESOURCE_STATE_COPY_DEST);
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),16)))throw std::runtime_error("test bindless heap");
    RtViewConstants v{};Require(RtViewCameraOf(camera,v),"the view's camera");
    v.depth=heap.Allocate(gpu.CompletedValue());v.traced=heap.Allocate(gpu.CompletedValue());v.classes=heap.Allocate(gpu.CompletedValue());
    {D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_R32_FLOAT,D3D12_SRV_DIMENSION_TEXTURE2D,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};sv.Texture2D.MipLevels=1;
        gpu.device->CreateShaderResourceView(depth.Get(),&sv,heap.Cpu(v.depth));
        D3D12_UNORDERED_ACCESS_VIEW_DESC uv{DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_UAV_DIMENSION_TEXTURE2D};
        gpu.device->CreateUnorderedAccessView(traced.Get(),nullptr,&uv,heap.Cpu(v.traced));gpu.device->CreateUnorderedAccessView(classes.Get(),nullptr,&uv,heap.Cpu(v.classes));}
    RtTlas tlas;RtView view;
    {auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        D3D12_TEXTURE_COPY_LOCATION to{},from{};to.pResource=depth.Get();to.Type=D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
        from.pResource=upload.Get();from.Type=D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;from.PlacedFootprint.Footprint={DXGI_FORMAT_R32_FLOAT,width,height,1,256};
        list->CopyTextureRegion(&to,0,0,0,&from,nullptr);
        D3D12_RESOURCE_BARRIER b{};b.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;b.Transition={depth.Get(),0,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE};
        list->ResourceBarrier(1,&b);
        const auto scene=tlas.Build(gpu.device5.Get(),list.Get(),upload->GetGPUVirtualAddress()+2048,1);
        const auto copy_counts=[&](uint64_t at){D3D12_RESOURCE_BARRIER c{};c.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
            c.Transition={counts.Get(),0,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&c);
            list->CopyBufferRegion(readback.Get(),at,counts.Get(),0,RtView::kCountBytes);
            std::swap(c.Transition.StateBefore,c.Transition.StateAfter);list->ResourceBarrier(1,&c);};
        view.Encode(gpu.device.Get(),list.Get(),heap,allocate,scene,0,0,v,counts.Get());copy_counts(0);
        // The classes picture (row pitch 256) before the second pass rewrites it.
        D3D12_RESOURCE_BARRIER p{};p.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;p.Transition={classes.Get(),0,D3D12_RESOURCE_STATE_UNORDERED_ACCESS,D3D12_RESOURCE_STATE_COPY_SOURCE};
        list->ResourceBarrier(1,&p);
        D3D12_TEXTURE_COPY_LOCATION pic{},out{};pic.pResource=classes.Get();pic.Type=D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
        out.pResource=readback.Get();out.Type=D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;out.PlacedFootprint={kPicture,{DXGI_FORMAT_R8G8B8A8_UNORM,width,height,1,256}};
        list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);std::swap(p.Transition.StateBefore,p.Transition.StateAfter);list->ResourceBarrier(1,&p);
        auto sun=v;sun.mask=RtMaskSun;view.Encode(gpu.device.Get(),list.Get(),heap,allocate,scene,0,0,sun,counts.Get());copy_counts(kSecond);
        (void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    std::vector<uint8_t> bytes(kBytes);{void* read{};const D3D12_RANGE range{0,kBytes};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(bytes.data(),read,bytes.size());const D3D12_RANGE none{0,0};readback->Unmap(0,&none);}
    uint32_t w[16]{},s[16]{};std::memcpy(w,bytes.data(),64);std::memcpy(s,bytes.data()+kSecond,64);
    tlas.Close();view.Close();
    return {RtViewCountsOf(w),RtViewCountsOf(s),std::vector<uint8_t>(bytes.begin()+kPicture,bytes.begin()+kPicture+256*height)};
}
void View(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas) {
    const auto r=RunView(gpu,blas,ViewCamera(),{2,2,2,2, 2.06f,2.06f,2.06f,2.06f, 3,3,3,3, 0,0,1,2});
    const auto& c=r.counts;const auto& m=r.masked;
    std::printf("rt view: agree %llu close %llu nearer %llu farther %llu missed %llu sky %llu extra %llu\n",static_cast<unsigned long long>(c.agree),static_cast<unsigned long long>(c.close),
        static_cast<unsigned long long>(c.nearer),static_cast<unsigned long long>(c.farther),static_cast<unsigned long long>(c.missed),static_cast<unsigned long long>(c.sky),static_cast<unsigned long long>(c.extra));
    Require(c.agree==5 && c.close==4 && c.nearer==4 && c.farther==1 && c.missed==0 && c.sky==0 && c.extra==2 && c.Surfaces()==14,"the classes of the view");
    Require(m.missed==14 && m.sky==2 && m.agree==0 && m.extra==0,"masked to the sun casters: no hit, missed and sky");
    // T5: the quad (0,0,0), (1,0,0), (1,1,0) is counter-clockwise from the camera before it (z = -2, looking along +z): the raster's
    // front, DXR's back face; none of its nearer pixels is counted clockwise.
    Require(c.nearer_cw==0,"the nearer pixels on a counter-clockwise quad: none clockwise");
    Require(c.alpha_met==0,"no material table: no disagreement met by an alpha test");
    const uint8_t* extra=r.classes.data()+256*3;const uint8_t* agree=r.classes.data();
    Require(extra[0]==255 && extra[1]==0 && extra[2]==255 && agree[0]==agree[1] && agree[1]==agree[2] && agree[0]>0,"the classes picture: an extra hit in magenta, an agreeing pixel grey");
    // M1: 8x4 (aspect 2: sx = sy / 2), the camera at (1.03125, 1, -2): a pixel is 0.125 wide at z = 0, the column centres at
    // x = 1.03125 + 0.125 (c - 3.5), the row centres at y = 1 - 0.125 (r - 1.5). The jitter -0.5 px (the raster drawn half a pixel
    // left) undone moves each ray 0.0625 right: column 3 (0.96875) leaves the quad, columns 0-2 stay; rows 2-3 below y = 1.
    auto edge=ViewCamera();edge.camera_pose[12]=1.03125f;edge.camera_pose[13]=1;edge.width=8;edge.jitter_x=-0.5f;
    const auto e=RunView(gpu,blas,edge,std::vector<float>(32,0.0f));
    Require(e.counts.extra==6 && e.counts.sky==26 && e.counts.Surfaces()==0,"the corner view: six hits over an empty raster");
    for(uint32_t y=0;y<4;++y)for(uint32_t x=0;x<8;++x){const bool hit=x<3 && y>=2;const uint8_t* p=e.classes.data()+256*y+4*x;
        if(hit!=(p[0]==255 && p[2]==255))throw std::runtime_error("the corner view: the hits where the lens, the axes and the jitter's sign put them");}
}

// I-0117 R5: the traced sun shadow (RtSunShadow) over a 4x4 view (ViewCamera: the quad at z = 0 covers it there) whose raster
// surface is at view z 3 (world z = 1, behind the quad) everywhere, with the G-buffer stencil bit 0x08 in rows 0-2 and without it
// in row 3 (traced, its columns 0-1 would read 0: the stencil test is what keeps them lit); pixel (3, 0) has the bit and no
// surface (depth 1). The sun toward (0.5, 0, -1): a ray from the surface meets z = 0 about 0.49 to the right, so columns 0 and 1
// (x 0.22, 0.41) are behind the quad and columns 2 and 3 (x 0.59, 0.78) lit. A second quad seen by the camera alone (RtMaskView),
// moved to x 1..2 and z -0.5, lies on the lit columns' rays (x + 0.75): it shadows nothing unless the rays ignore the sun's mask.
// The mask cleared to grey first: every pixel is written (the fill off the bit, the trace on it), xyz (0, 0, 1) everywhere.
// I-0140 tranche 35: the same trace with `neutral` 2 into a second target (xyz white on the bit, black off it); the pixel (1, 1)
// (beside the shadow's edge) then moved to view z 3.3; two passes of the original's blur (EncodeBlur): to a third target with
// `neutral` 2 at scale 1, then from it to a fourth, the last (xyz white), at scale 1.5 (the taps at floor(centre + tap * scale)).
// Each pass equal to the shader's formula computed here on its source's bytes: the centre at weight 1, the 12 taps clamped to
// the view, G = exp(-r^2 / 2) / sqrt(2 pi) on the taps the source flags, the depth weight
// exp(-100 dz^2 / z0^2): 1 between equal surfaces, between 0 and 1 against the moved pixel, 0 against the pixel without a surface.
void SunShadow(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas) {
    const auto camera=ViewCamera();const uint32_t width=camera.width,height=camera.height;
    const float n=camera.near_plane,f=camera.far_plane,a=f/(f-n),surface=a-a*n/3.0f;
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,8192,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    std::array<RtInstance,2> instances;instances[0].transform={1,0,0,0, 0,1,0,0, 0,0,1,0};instances[0].blas=blas->Structure();instances[0].id=4;instances[0].mask=RtMaskView|RtMaskSun;
    instances[1]=instances[0];instances[1].transform={1,0,0,1, 0,1,0,0, 0,0,1,-0.5f};instances[1].id=5;instances[1].mask=RtMaskView;
    RtFillInstanceDescs(std::span<const RtInstance>(instances),reinterpret_cast<D3D12_RAYTRACING_INSTANCE_DESC*>(mapped));
    // I-0144 12.1 suite 12: the same instances at byte 256, the sun caster's id carrying kRtInstanceSunEngine (an engine's caster).
    {auto engine=instances;engine[0].id|=kRtInstanceSunEngine;RtFillInstanceDescs(std::span<const RtInstance>(engine),reinterpret_cast<D3D12_RAYTRACING_INSTANCE_DESC*>(mapped+256));
        // Its step review's L1 (the second): at byte 512 the same with the engine caster's set non-opaque (its desc FORCE_NON_OPAQUE at record 0).
        auto set=std::make_shared<RtMaterialSet>();set->non_opaque=true;engine[0].materials=set;const std::array<uint32_t,2> firsts{0,0};
        RtFillInstanceDescs(std::span<const RtInstance>(engine),reinterpret_cast<D3D12_RAYTRACING_INSTANCE_DESC*>(mapped+512),firsts);
        Require(reinterpret_cast<const D3D12_RAYTRACING_INSTANCE_DESC*>(mapped+512)->Flags==D3D12_RAYTRACING_INSTANCE_FLAG_FORCE_NON_OPAQUE,"the engine caster's desc non-opaque");}
    uint64_t used=1024;
    const auto allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>8192)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;return r;};
    D3D12_HEAP_PROPERTIES heap_type{};heap_type.Type=D3D12_HEAP_TYPE_DEFAULT;
    const auto texture=[&](DXGI_FORMAT format,D3D12_RESOURCE_FLAGS flags,D3D12_RESOURCE_STATES state,const D3D12_CLEAR_VALUE* clear){D3D12_RESOURCE_DESC d{};
        d.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;d.Width=width;d.Height=height;d.DepthOrArraySize=d.MipLevels=1;d.Format=format;d.SampleDesc.Count=1;d.Flags=flags;
        Microsoft::WRL::ComPtr<ID3D12Resource> r;
        if(FAILED(gpu.device->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&d,state,clear,IID_PPV_ARGS(&r))))throw std::runtime_error("test texture");return r;};
    D3D12_CLEAR_VALUE depth_clear{};depth_clear.Format=DXGI_FORMAT_D32_FLOAT_S8X24_UINT;depth_clear.DepthStencil={1.0f,0};
    auto depth=texture(DXGI_FORMAT_R32G8X24_TYPELESS,D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL,D3D12_RESOURCE_STATE_DEPTH_WRITE,&depth_clear);
    auto mask=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    auto flagged=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);   // I-0140 t35
    auto mid=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    auto blurred=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    // I-0144 12.1 suite 12: GB3 (w the pixel's light set over 255: set 1 in column 0, set 2 elsewhere) and the built-in sets' two masks.
    auto gb3=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    auto builtin_a=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    auto builtin_b=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    // Its step review's H1: the same with a material table, the engine caster's row opaque (builtin_c) or not (builtin_d).
    auto builtin_c=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    auto builtin_d=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    // Its final review's M2: the production probe (40: the foliage share), the caster's record answering the sun (builtin_e).
    auto builtin_e=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    // I-0144 12.1 GB1.z: GB1 (its z 128, 64, 32, 16 / 255 down column 0, 200 / 255 elsewhere) and the built-in sets' mask with the original's class-0 term (builtin_f).
    auto gb1=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    auto builtin_f=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,10240,D3D12_RESOURCE_STATE_COPY_DEST);
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvs,rtvs;
    {D3D12_DESCRIPTOR_HEAP_DESC h{D3D12_DESCRIPTOR_HEAP_TYPE_DSV,2,D3D12_DESCRIPTOR_HEAP_FLAG_NONE,0};
        if(FAILED(gpu.device->CreateDescriptorHeap(&h,IID_PPV_ARGS(&dsvs))))throw std::runtime_error("test dsv heap");
        h={D3D12_DESCRIPTOR_HEAP_TYPE_RTV,12,D3D12_DESCRIPTOR_HEAP_FLAG_NONE,0};if(FAILED(gpu.device->CreateDescriptorHeap(&h,IID_PPV_ARGS(&rtvs))))throw std::runtime_error("test rtv heap");}
    const auto dsv=dsvs->GetCPUDescriptorHandleForHeapStart();auto read_only=dsv;read_only.ptr+=gpu.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_DSV);
    {D3D12_DEPTH_STENCIL_VIEW_DESC d{};d.Format=DXGI_FORMAT_D32_FLOAT_S8X24_UINT;d.ViewDimension=D3D12_DSV_DIMENSION_TEXTURE2D;
        gpu.device->CreateDepthStencilView(depth.Get(),&d,dsv);d.Flags=D3D12_DSV_FLAG_READ_ONLY_DEPTH|D3D12_DSV_FLAG_READ_ONLY_STENCIL;gpu.device->CreateDepthStencilView(depth.Get(),&d,read_only);}
    const auto rtv=rtvs->GetCPUDescriptorHandleForHeapStart();gpu.device->CreateRenderTargetView(mask.Get(),nullptr,rtv);
    const UINT rtv_step=gpu.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    auto flagged_rtv=rtv;flagged_rtv.ptr+=rtv_step;auto blurred_rtv=flagged_rtv;blurred_rtv.ptr+=rtv_step;auto mid_rtv=blurred_rtv;mid_rtv.ptr+=rtv_step;
    gpu.device->CreateRenderTargetView(flagged.Get(),nullptr,flagged_rtv);gpu.device->CreateRenderTargetView(blurred.Get(),nullptr,blurred_rtv);
    gpu.device->CreateRenderTargetView(mid.Get(),nullptr,mid_rtv);
    auto gb3_rtv=mid_rtv;gb3_rtv.ptr+=rtv_step;auto builtin_a_rtv=gb3_rtv;builtin_a_rtv.ptr+=rtv_step;auto builtin_b_rtv=builtin_a_rtv;builtin_b_rtv.ptr+=rtv_step;
    gpu.device->CreateRenderTargetView(gb3.Get(),nullptr,gb3_rtv);gpu.device->CreateRenderTargetView(builtin_a.Get(),nullptr,builtin_a_rtv);
    gpu.device->CreateRenderTargetView(builtin_b.Get(),nullptr,builtin_b_rtv);
    auto builtin_c_rtv=builtin_b_rtv;builtin_c_rtv.ptr+=rtv_step;auto builtin_d_rtv=builtin_c_rtv;builtin_d_rtv.ptr+=rtv_step;
    gpu.device->CreateRenderTargetView(builtin_c.Get(),nullptr,builtin_c_rtv);gpu.device->CreateRenderTargetView(builtin_d.Get(),nullptr,builtin_d_rtv);
    auto builtin_e_rtv=builtin_d_rtv;builtin_e_rtv.ptr+=rtv_step;gpu.device->CreateRenderTargetView(builtin_e.Get(),nullptr,builtin_e_rtv);
    auto gb1_rtv=builtin_e_rtv;gb1_rtv.ptr+=rtv_step;auto builtin_f_rtv=gb1_rtv;builtin_f_rtv.ptr+=rtv_step;
    gpu.device->CreateRenderTargetView(gb1.Get(),nullptr,gb1_rtv);gpu.device->CreateRenderTargetView(builtin_f.Get(),nullptr,builtin_f_rtv);
    // The table: one record at the engine caster's slot (0), answering the view's rays only (not the sun's). The rows: the caster's
    // opaque (lit.x bit 1 clear, its record named: the traversal commits it unread, the second step review's M2) or non-opaque with that
    // record (its answer then read).
    const auto table=allocate(sizeof(RtMaterialRecord)),opaque_rows=allocate(2*sizeof(RtInstanceRow)),open_rows=allocate(2*sizeof(RtInstanceRow));
    {RtMaterialRecord record{};record.keep=RtMaskView;std::memcpy(table.cpu,&record,sizeof record);
        std::array<RtInstanceRow,2> rows_of{};rows_of[0].count=1;std::memcpy(opaque_rows.cpu,rows_of.data(),sizeof rows_of);
        rows_of[0].lit={2u,BindlessIndices::none,BindlessIndices::none,0u};rows_of[0].count=1;std::memcpy(open_rows.cpu,rows_of.data(),sizeof rows_of);}
    const auto sun_table=allocate(sizeof(RtMaterialRecord));   // the final review's M2: a record answering the view's and the sun's rays, not alpha-tested
    {RtMaterialRecord record{};record.keep=RtMaskView|RtMaskSun;std::memcpy(sun_table.cpu,&record,sizeof record);}
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),16)))throw std::runtime_error("test bindless heap");
    RtViewConstants v{};Require(RtViewCameraOf(camera,v),"the view's camera");
    RtSunConstants constants{};Require(RtSunConstantsOf(v,{0.5f,0,-1,0},constants),"the sun's constants");
    Require(std::abs(constants.sun[0]-0.5f/std::sqrt(1.25f))<1e-6f && constants.sun[3]==0 && constants.width==4,"the sun normalised, the extent kept");
    Require(!RtSunConstantsOf(v,{0,0,0,0},constants) && !RtSunConstantsOf(v,{std::numeric_limits<float>::quiet_NaN(),0,1,0},constants),"a zero or not finite sun refused");
    Require(RtSunConstantsOf(v,{0.5f,0,-1,0},constants),"the sun's constants again");
    constants.depth=heap.Allocate(gpu.CompletedValue());
    {D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS,D3D12_SRV_DIMENSION_TEXTURE2D,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};sv.Texture2D.MipLevels=1;
        gpu.device->CreateShaderResourceView(depth.Get(),&sv,heap.Cpu(constants.depth));}
    const uint32_t flagged_view=heap.Allocate(gpu.CompletedValue()),mid_view=heap.Allocate(gpu.CompletedValue());
    {D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_SRV_DIMENSION_TEXTURE2D,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};sv.Texture2D.MipLevels=1;
        gpu.device->CreateShaderResourceView(flagged.Get(),&sv,heap.Cpu(flagged_view));gpu.device->CreateShaderResourceView(mid.Get(),&sv,heap.Cpu(mid_view));}
    const uint32_t gb3_view=heap.Allocate(gpu.CompletedValue());
    {D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_SRV_DIMENSION_TEXTURE2D,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};sv.Texture2D.MipLevels=1;
        gpu.device->CreateShaderResourceView(gb3.Get(),&sv,heap.Cpu(gb3_view));}
    const uint32_t gb1_view=heap.Allocate(gpu.CompletedValue());
    {D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_SRV_DIMENSION_TEXTURE2D,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};sv.Texture2D.MipLevels=1;
        gpu.device->CreateShaderResourceView(gb1.Get(),&sv,heap.Cpu(gb1_view));}
    RtTlas tlas,engine_tlas,open_tlas;RtSunShadow sun;
    // The test's own clears (rects of other values than the resources' creation ones) are the debug layer's performance notes,
    // not defects of the pass: those two messages are kept out of the store for this test only.
    if(gpu.diagnostics){D3D12_MESSAGE_ID ids[2]{D3D12_MESSAGE_ID_CLEARDEPTHSTENCILVIEW_MISMATCHINGCLEARVALUE,D3D12_MESSAGE_ID_CLEARRENDERTARGETVIEW_MISMATCHINGCLEARVALUE};
        D3D12_INFO_QUEUE_FILTER filter{};filter.DenyList.NumIDs=2;filter.DenyList.pIDList=ids;gpu.diagnostics->PushStorageFilter(&filter);}
    struct PopFilter {DeviceQueues& gpu;~PopFilter(){if(gpu.diagnostics)gpu.diagnostics->PopStorageFilter();}} const pop{gpu};
    {auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        const D3D12_RECT surfaces{0,0,4,3},empty{3,0,4,1};
        list->ClearDepthStencilView(dsv,D3D12_CLEAR_FLAG_DEPTH|D3D12_CLEAR_FLAG_STENCIL,surface,0,0,nullptr);
        list->ClearDepthStencilView(dsv,D3D12_CLEAR_FLAG_STENCIL,surface,0x08,1,&surfaces);
        list->ClearDepthStencilView(dsv,D3D12_CLEAR_FLAG_DEPTH,1.0f,0,1,&empty);
        const float grey[4]{0.5f,0.5f,0.5f,0.5f};list->ClearRenderTargetView(rtv,grey,0,nullptr);
        list->ClearRenderTargetView(flagged_rtv,grey,0,nullptr);list->ClearRenderTargetView(blurred_rtv,grey,0,nullptr);list->ClearRenderTargetView(mid_rtv,grey,0,nullptr);
        D3D12_RESOURCE_BARRIER b{};b.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        b.Transition={depth.Get(),0,D3D12_RESOURCE_STATE_DEPTH_WRITE,D3D12_RESOURCE_STATE_DEPTH_READ|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};list->ResourceBarrier(1,&b);
        const auto scene=tlas.Build(gpu.device5.Get(),list.Get(),upload->GetGPUVirtualAddress(),2);
        const D3D12_VIEWPORT viewport{0,0,float(width),float(height),0,1};const D3D12_RECT scissor{0,0,LONG(width),LONG(height)};
        list->RSSetViewports(1,&viewport);list->RSSetScissorRects(1,&scissor);
        sun.Encode(gpu.device.Get(),list.Get(),heap,allocate,scene,0,0,constants,rtv,read_only,DXGI_FORMAT_R8G8B8A8_UNORM);
        // I-0144 12.1 suite 12: set 1 built-in (column 0), set 2 not; traced against the first top level (the caster not an engine's)
        // into builtin_a, then against a second whose caster is an engine's into builtin_b.
        {const float set2[4]{0,0,0,2/255.0f},set1[4]{0,0,0,1/255.0f};const D3D12_RECT column0{0,0,1,4};
            list->ClearRenderTargetView(gb3_rtv,set2,0,nullptr);list->ClearRenderTargetView(gb3_rtv,set1,1,&column0);
            list->ClearRenderTargetView(builtin_a_rtv,grey,0,nullptr);list->ClearRenderTargetView(builtin_b_rtv,grey,0,nullptr);
            b.Transition={gb3.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};list->ResourceBarrier(1,&b);
            // I-0144 12.1 GB1.z: column 0's GB1.z 128, 64, 32 and 16 / 255 on rows 0 to 3; columns 1-3 200 / 255 (a neighbour's texel read
            // would show); readable before the first built-in encode (the step reviews' L1, L2, L3); the class-0 pair's z (0, 1) here, the
            // mask 1 whatever GB1.z (the cases below test the casters alone).
            {const float gb1_z[4]{0,0,200/255.0f,0};list->ClearRenderTargetView(gb1_rtv,gb1_z,0,nullptr);
                for(LONG row=0;row<4;++row){const float z[4]{0,0,float(128>>row)/255.0f,0};const D3D12_RECT at{0,row,1,row+1};list->ClearRenderTargetView(gb1_rtv,z,1,&at);}
                b.Transition={gb1.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};list->ResourceBarrier(1,&b);}
            auto third=constants;third.gb3=gb3_view;third.builtin=1;third.builtin_sets[0]=1u<<1;third.gb1=gb1_view;third.class0_mult=0;third.class0_add=1;
            sun.Encode(gpu.device.Get(),list.Get(),heap,allocate,scene,0,0,third,builtin_a_rtv,read_only,DXGI_FORMAT_R8G8B8A8_UNORM);
            const auto engine_scene=engine_tlas.Build(gpu.device5.Get(),list.Get(),upload->GetGPUVirtualAddress()+256,2);
            sun.Encode(gpu.device.Get(),list.Get(),heap,allocate,engine_scene,0,0,third,builtin_b_rtv,read_only,DXGI_FORMAT_R8G8B8A8_UNORM);
            // Its step review's H1: against the second top level with the table, the caster's row opaque, then not.
            list->ClearRenderTargetView(builtin_c_rtv,grey,0,nullptr);list->ClearRenderTargetView(builtin_d_rtv,grey,0,nullptr);
            sun.Encode(gpu.device.Get(),list.Get(),heap,allocate,engine_scene,table.gpu,opaque_rows.gpu,third,builtin_c_rtv,read_only,DXGI_FORMAT_R8G8B8A8_UNORM);
            const auto open_scene=open_tlas.Build(gpu.device5.Get(),list.Get(),upload->GetGPUVirtualAddress()+512,2);
            sun.Encode(gpu.device.Get(),list.Get(),heap,allocate,open_scene,table.gpu,open_rows.gpu,third,builtin_d_rtv,read_only,DXGI_FORMAT_R8G8B8A8_UNORM);
            {auto fourth=third;fourth.probe=40;const float grey_e[4]{0.5f,0.5f,0.5f,0.5f};list->ClearRenderTargetView(builtin_e_rtv,grey_e,0,nullptr);
                sun.Encode(gpu.device.Get(),list.Get(),heap,allocate,open_scene,sun_table.gpu,open_rows.gpu,fourth,builtin_e_rtv,read_only,DXGI_FORMAT_R8G8B8A8_UNORM);}
            // I-0144 12.1 GB1.z: the first top level (the caster not an engine's), GB1 as above, the pair (0.5, 0.25): a built-in set's lit
            // pixel takes 0.5 x GB1.z + 0.25 (row 0: 128 / 255 written; row 1: 96 / 255; row 2: 80 / 255), the other set's pixels as without the term.
            {list->ClearRenderTargetView(builtin_f_rtv,grey,0,nullptr);
                // The second step review's L3: the pair from a composite block through RtSunClass0Pair, both ways.
                std::array<uint8_t,32> block{};const float mult_z=0.5f,add_z=0.25f,other=7.f;
                for(size_t at=0;at<32;at+=4)std::memcpy(block.data()+at,&other,4);
                std::memcpy(block.data()+8,&mult_z,4);std::memcpy(block.data()+24,&add_z,4);   // {float4 FC_Mult, float4 FC_Add}'s z, literal (the third review's L4)
                const auto pair=RtSunClass0Pair(block,true),plain=RtSunClass0Pair(block,false);
                Require(pair[0]==0.5f && pair[1]==0.25f,"the class-0 pair: FC_Mult.z and FC_Add.z where D-0316's override applies");
                Require(plain[0]==0.f && plain[1]==1.f,"the class-0 pair: (0, 1) where the composite masks t32.z itself");
                auto fifth=third;fifth.class0_mult=pair[0];fifth.class0_add=pair[1];
                sun.Encode(gpu.device.Get(),list.Get(),heap,allocate,scene,0,0,fifth,builtin_f_rtv,read_only,DXGI_FORMAT_R8G8B8A8_UNORM);
                b.Transition={builtin_f.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&b);}
            b.Transition={builtin_a.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&b);
            b.Transition={builtin_b.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&b);
            b.Transition={builtin_c.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&b);
            b.Transition={builtin_d.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&b);
            b.Transition={builtin_e.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&b);}
        // I-0140 t35: the flagged trace; then the pixel (1, 1) moved to view z 3.3 (the depth weight between 0 and 1: the step
        // review's L1) and two blur passes, flagged to mid (`neutral` 2, a further pass's source) and mid to blurred (the last).
        {auto second=constants;second.neutral=2;sun.Encode(gpu.device.Get(),list.Get(),heap,allocate,scene,0,0,second,flagged_rtv,read_only,DXGI_FORMAT_R8G8B8A8_UNORM);
            b.Transition={flagged.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};list->ResourceBarrier(1,&b);
            b.Transition={depth.Get(),0,D3D12_RESOURCE_STATE_DEPTH_READ|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_DEPTH_WRITE};list->ResourceBarrier(1,&b);
            const D3D12_RECT moved{1,1,2,2};list->ClearDepthStencilView(dsv,D3D12_CLEAR_FLAG_DEPTH,a-a*n/3.3f,0,1,&moved);
            b.Transition={depth.Get(),0,D3D12_RESOURCE_STATE_DEPTH_WRITE,D3D12_RESOURCE_STATE_DEPTH_READ|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};list->ResourceBarrier(1,&b);
            second.source=flagged_view;second.blur=1;sun.EncodeBlur(gpu.device.Get(),list.Get(),heap,allocate,scene,second,mid_rtv,read_only);
            b.Transition={mid.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};list->ResourceBarrier(1,&b);
            second.neutral=1;second.source=mid_view;second.blur=1.5f;sun.EncodeBlur(gpu.device.Get(),list.Get(),heap,allocate,scene,second,blurred_rtv,read_only);
            b.Transition={flagged.Get(),0,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&b);
            b.Transition={mid.Get(),0,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&b);
            b.Transition={blurred.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&b);}
        b.Transition={mask.Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&b);
        D3D12_TEXTURE_COPY_LOCATION pic{},out{};pic.pResource=mask.Get();pic.Type=D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
        out.pResource=readback.Get();out.Type=D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;out.PlacedFootprint={0,{DXGI_FORMAT_R8G8B8A8_UNORM,width,height,1,256}};
        list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);
        pic.pResource=flagged.Get();out.PlacedFootprint.Offset=1024;list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);
        pic.pResource=blurred.Get();out.PlacedFootprint.Offset=2048;list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);
        pic.pResource=mid.Get();out.PlacedFootprint.Offset=3072;list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);
        pic.pResource=builtin_a.Get();out.PlacedFootprint.Offset=4096;list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);
        pic.pResource=builtin_b.Get();out.PlacedFootprint.Offset=5120;list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);
        pic.pResource=builtin_c.Get();out.PlacedFootprint.Offset=6144;list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);
        pic.pResource=builtin_d.Get();out.PlacedFootprint.Offset=7168;list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);
        pic.pResource=builtin_e.Get();out.PlacedFootprint.Offset=8192;list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);
        pic.pResource=builtin_f.Get();out.PlacedFootprint.Offset=9216;list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);
        b.Transition={depth.Get(),0,D3D12_RESOURCE_STATE_DEPTH_READ|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_DEPTH_WRITE};list->ResourceBarrier(1,&b);
        (void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    std::vector<uint8_t> bytes(10240);{void* read{};const D3D12_RANGE range{0,10240};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(bytes.data(),read,bytes.size());const D3D12_RANGE none{0,0};readback->Unmap(0,&none);}
    tlas.Close();engine_tlas.Close();open_tlas.Close();sun.Close();
    std::string seen;
    for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){const uint8_t* p=bytes.data()+256*y+4*x;seen+=p[3]==0?'0':p[3]==255?'1':'?';
        if(p[0]!=0 || p[1]!=0 || p[2]!=255)throw std::runtime_error("the traced sun shadow: xyz the no-shadow packed depth (0, 0, 1) everywhere");}
    std::printf("rt sun shadow: %s\n",seen.c_str());
    Require(seen=="0011" "0011" "0011" "1111","the traced sun shadow: columns 0-1 behind the quad, 2-3 lit (the camera's quad ignored), the pixel without a surface and the row off the G-buffer lit");
    Require(!RtSunConstantsOf(v,{0,0,0,0},constants),"the sun refused once more after the run");
    // I-0144 12.1 suite 12: a built-in set's pixel (column 0) meets the engine's casters alone: lit where the caster is not one (builtin_a),
    // shadowed where it is (builtin_b); the other set's pixels as without the rule (every caster).
    {std::string a_seen,b_seen;
        for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){const uint8_t* p=bytes.data()+4096+256*y+4*x;a_seen+=p[3]==0?'0':p[3]==255?'1':'?';
            p=bytes.data()+5120+256*y+4*x;b_seen+=p[3]==0?'0':p[3]==255?'1':'?';}
        std::printf("rt sun shadow, built-in sets: %s %s\n",a_seen.c_str(),b_seen.c_str());
        Require(a_seen=="1011" "1011" "1011" "1111","a built-in set's pixels pass a caster that is not an engine's; the other set's pixels shadowed by it");
        Require(b_seen=="0011" "0011" "0011" "1111","a built-in set's pixels shadowed by an engine's caster, as the other set's");
        // Its step review's H1, with the table: an opaque caster (its row's bit 1 clear, its desc opaque) shadows them unread, as the
        // traversal shadows the other set's; a non-opaque one (its row's bit 1 and its desc) whose slice does not answer the sun's rays
        // lets both sets' rays through (the default traversal reading the same record).
        std::string c_seen,d_seen;
        for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){const uint8_t* p=bytes.data()+6144+256*y+4*x;c_seen+=p[3]==0?'0':p[3]==255?'1':'?';
            p=bytes.data()+7168+256*y+4*x;d_seen+=p[3]==0?'0':p[3]==255?'1':'?';}
        std::printf("rt sun shadow, built-in sets with a table: %s %s\n",c_seen.c_str(),d_seen.c_str());
        Require(c_seen=="0011" "0011" "0011" "1111","an opaque engine caster stops a built-in set's ray unread (its record not answering the sun)");
        Require(d_seen=="1111" "1111" "1111" "1111","a non-opaque engine caster's slice not answering the sun's mask passed by both sets' rays");
        // Its final review's M2: at the production probe (40, the foliage share), the same non-opaque caster whose slice answers the sun
        // and is not alpha-tested stops both sets' rays. Only the commit of an answering slice is under test here: the same picture at
        // probe 0, and the alpha-tested foliage share inside the built-in path untested (RESULT-14, a lead).
        std::string e_seen;for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){const uint8_t* p=bytes.data()+8192+256*y+4*x;e_seen+=p[3]==0?'0':p[3]==255?'1':'?';}
        std::printf("rt sun shadow, built-in sets at probe 40: %s\n",e_seen.c_str());
        Require(e_seen=="0011" "0011" "0011" "1111","a non-opaque engine caster answering the sun stops both sets' rays at the production probe");
        // I-0144 12.1 GB1.z: the built-in set's lit pixels (column 0, rows 0-2) 128 on row 0 (0.5 x 128 / 255 + 0.25 = 0.501), 96 on row 1
        // (0.375) and 80 on row 2 (0.313), within a step (column 0's rows and the other columns each hold another texel); the other set's
        // (columns 1-3) and the pixels without a ray (row 3 off the stencil bit, (3, 0) without a surface) as builtin_a's.
        std::string f_seen;
        for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){const uint8_t* p=bytes.data()+9216+256*y+4*x;
            f_seen+=p[3]==0?'0':p[3]==255?'1':std::abs(int(p[3])-128)<=1?'m':std::abs(int(p[3])-96)<=1?'n':std::abs(int(p[3])-80)<=1?'o':'?';}
        std::printf("rt sun shadow, built-in sets with the class-0 mask: %s\n",f_seen.c_str());
        Require(f_seen=="m011" "n011" "o011" "1111","a built-in set's pixel takes the class-0 mask GB1.z x FC_Mult.z + FC_Add.z on its term, the other set's pixels not");}
    // I-0140 t35: the flagged trace (the same w, xyz white on the bit's rows 0-2, black on row 3), then each blur pass against the
    // formula applied to the bytes its source holds: the view depth 3 on the surfaces, 3.3 at (1, 1), the far plane at (3, 0).
    for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){const uint8_t* p=bytes.data()+1024+256*y+4*x;const bool bit=y<3;
        if(p[3]!=bytes[256*y+4*x+3])throw std::runtime_error("the flagged trace: the same shadow term as the first");
        if(bit?(p[0]!=255 || p[1]!=255 || p[2]!=255):(p[0]!=0 || p[1]!=0 || p[2]!=0))throw std::runtime_error("the flagged trace: xyz white on the G-buffer's pixels, black off it");}
    std::array<float,16> z{};z.fill(3.0f);z[4*1+1]=3.3f;z[4*0+3]=f;
    static const int taps[12][2]{{0,-2},{-1,-1},{0,-1},{1,-1},{-2,0},{-1,0},{1,0},{2,0},{-1,1},{0,1},{1,1},{0,2}};
    bool between=false;   // a tap whose depth weight is neither about 0 nor 1 met
    const auto pass=[&](size_t source,size_t target,bool last,float scale,const char* what){std::string seen_pass;
        for(int y=0;y<int(height);++y)for(int x=0;x<int(width);++x){const uint8_t* p=bytes.data()+target+256*y+4*x;const bool bit=y<3;
            const uint8_t flag=last || bit?255:0;
            if(p[0]!=flag || p[1]!=flag || p[2]!=flag)throw std::runtime_error(std::string(what)+": xyz white (the last pass everywhere, a further one's source on the G-buffer), else black");
            const auto term=[&](int qx,int qy){return bytes[source+256*qy+4*qx+3]/255.0f;};
            float expected=1;
            if(bit){const float z0=z[4*y+x];float weights=1,sum=term(x,y);
                for(const auto& t:taps){const int qx=std::clamp(int(std::floor(float(x)+0.5f+float(t[0])*scale)),0,int(width)-1),qy=std::clamp(int(std::floor(float(y)+0.5f+float(t[1])*scale)),0,int(height)-1);
                    if(qy>=3)continue;   // the source's xyz black off the G-buffer: weight 0
                    const float dz=z[4*qy+qx]-z0,depth_weight=std::exp(-100*dz*dz/(z0*z0));between|=depth_weight>0.2f && depth_weight<0.8f;
                    const float wq=std::exp(-0.5f*float(t[0]*t[0]+t[1]*t[1]))*0.39894228f*depth_weight;weights+=wq;sum+=wq*term(qx,qy);}
                expected=sum/weights;}
            const int want=int(std::lround(expected*255.0f));seen_pass+=std::to_string(p[3])+(x+1<int(width)?",":y+1<int(height)?" / ":"");
            if(std::abs(int(p[3])-want)>1)throw std::runtime_error(std::string(what)+": its term off the formula at a pixel by more than one step");}
        std::printf("rt sun shadow %s: %s\n",what,seen_pass.c_str());};
    pass(1024,3072,false,1.0f,"blur pass 1");pass(3072,2048,true,1.5f,"blur pass 2");
    Require(between,"the blur test meets a depth weight between 0 and 1");
    Require(bytes[2048+3]>0 && bytes[2048+3]<255,"the blur: a shadowed pixel beside lit ones softened");
}

// I-0122 R4a: the records of the one list. A point keeps its world position and its row's colours and 1 / R²; a spot's world rows
// give the light-space values its view rows give at the same point (the camera turned and moved); a value not finite refused.
void LightRecords() {
    std::array<float,16> point{};for(size_t i=0;i<16;++i)point[i]=float(i)+0.5f;
    RtLight l{};Require(RtPointLightOf(point,{1,2,3},true,l),"a point's record");
    Require(l.position==std::array<float,4>{1,2,3,3.5f} && l.diffuse==std::array<float,4>{4.5f,5.5f,6.5f,7.5f} && l.specular[0]==8.5f && l.specular[2]==10.5f &&
        l.trans[0]==12.5f && l.trans[1]==13.5f && l.kind==kRtLightLegacy,"the point's world position, colours, 1 / R², translucency and kind");
    point[5]=std::numeric_limits<float>::infinity();Require(!RtPointLightOf(point,{1,2,3},false,l),"a point not finite refused");
    // I-0132 R11h: a point in physical terms: DS3's torch (0.12 grey, R = 2 m) reaches sqrt(0.12 / e_min), its colours times the ratio,
    // the physical bit, DS3's R as a half float in the kind's upper bits (2.0 = 0x4000); a legacy point x R^2 / 16; a zero light refused.
    {std::array<float,16> torch{};torch[3]=0.25f;torch[4]=torch[5]=torch[6]=0.12f;torch[8]=torch[9]=torch[10]=0.06f;
        RtLight t{};Require(RtPointLightOf(torch,{0,0,0},false,t) && RtPhysicalLight(t,0.02f,kRtLocalPhysicalMinimum),"a torch in physical terms");
        const float reach=1.f/std::sqrt(t.position[3]);
        Require(std::abs(reach-std::sqrt(0.12f/kRtLocalPhysicalMinimum))<1e-3f && std::abs(t.diffuse[0]-0.0024f)<1e-6f && (t.kind&0xFFFFu)==(kRtLightPoint|kRtLightPhysical) &&
            (t.kind>>16)==0x4000u,"its reach, its colour, its bits and DS3's range kept");
        RtLight legacy{};Require(RtPointLightOf(torch,{0,0,0},true,legacy) && RtPhysicalLight(legacy,1.f,kRtLocalPhysicalMinimum) && std::abs(legacy.diffuse[0]-0.12f*4.f/16.f)<1e-6f,
            "a legacy point matched at half its range (x R^2 / 16)");
        torch[4]=torch[5]=torch[6]=0;torch[8]=torch[9]=torch[10]=0;RtLight dark{};
        Require(RtPointLightOf(torch,{0,0,0},false,dark) && !RtPhysicalLight(dark,0.02f,kRtLocalPhysicalMinimum) && !(dark.kind&kRtLightPhysical),"a light without colour refused, unchanged");}
    // The pose: a turn of 30 degrees about y, then a move; its inverse the view (row vectors).
    const float c=std::cos(0.5235988f),s=std::sin(0.5235988f);
    const float pose[16]{c,0,-s,0, 0,1,0,0, s,0,c,0, 3,-1,7,1};
    float view[16]{c,0,s,0, 0,1,0,0, -s,0,c,0, 0,0,0,1};
    for(int k=0;k<3;++k)view[12+k]=-(pose[12]*view[k]+pose[13]*view[4+k]+pose[14]*view[8+k]);
    std::array<float,32> spot{};spot[0]=0.25f;spot[1]=-2;spot[2]=5;spot[3]=12;for(int i=4;i<15;++i)spot[i]=float(i);spot[15]=1;
    for(int i=0;i<16;++i)spot[16+i]=0.1f*float((i*7)%11)-0.4f;
    Require(RtSpotLightOf(spot,pose,view,l),"a spot's record");
    const auto to_view=[&](const float* w,float* v){for(int k=0;k<3;++k)v[k]=w[0]*view[k]+w[1]*view[4+k]+w[2]*view[8+k]+view[12+k];};
    {float v[3]{};to_view(l.position.data(),v);Require(std::abs(v[0]-0.25f)<1e-4f && std::abs(v[1]+2)<1e-4f && std::abs(v[2]-5)<1e-4f && l.position[3]==12,"the spot's position back in view space");}
    const float world[3]{-4,2.5f,9};float at_view[3]{};to_view(world,at_view);
    for(int i=0;i<4;++i){const float* r=&spot[16+4*i];const float* w=&l.to_light[4*i];
        const float from_view=r[0]*at_view[0]+r[1]*at_view[1]+r[2]*at_view[2]+r[3],from_world=w[0]*world[0]+w[1]*world[1]+w[2]*world[2]+w[3];
        Require(std::abs(from_view-from_world)<1e-4f,"the spot's light-space value from the world rows");}
    Require(l.kind==kRtLightSpot && l.trans[3]==1 && l.diffuse[3]==7,"the spot's kind, ShadingMode and gloss clamp");
    spot[20]=std::numeric_limits<float>::quiet_NaN();Require(!RtSpotLightOf(spot,pose,view,l),"a spot not finite refused");
}
// I-0128 R8c: the light grid. Whether any of RtLocalLight's falloffs (rt_lights.hlsli) is non-zero at `p`: the point's, the legacy
// point's, the spot's in its ShadingMode and without it (its cone, its range, nothing where q.z <= 0), as the shader computes them.
bool LightReaches(const RtLight& l,const float p[3]) {
    const float to[3]{l.position[0]-p[0],l.position[1]-p[1],l.position[2]-p[2]};const float d2=to[0]*to[0]+to[1]*to[1]+to[2]*to[2];
    const auto sat=[](float v){return std::clamp(v,0.f,1.f);};
    const uint32_t kind=l.kind&0xFFu;
    if(kind==kRtLightSpot){float q[4];for(int i=0;i<4;++i){const float* r=&l.to_light[4*i];q[i]=r[0]*p[0]+r[1]*p[1]+r[2]*p[2]+r[3];}
        if(!(q[2]>0))return false;
        const float qx=q[0]/q[3],qy=q[1]/q[3];const float cone=std::max(1-(qx*qx+qy*qy),0.f);const float range=l.position[3];
        if(l.trans[3]>0){const float inv=1/(range*range);return std::max(1/d2-inv,0.f)*cone>0 || (1-std::min(d2*inv,1.f))*cone>0;}
        const float fall=sat(1-q[3]/range);return fall*fall*cone*cone>0;}
    if(kind==kRtLightLegacy){const float f=1-std::sqrt(sat(d2*l.position[3]));return f*f>0;}
    return std::max(1/d2-l.position[3],0.f)>0 || 1-sat(d2*l.position[3])>0;
}
// A spot at `at` along the unit `forward` (`right` and `up` completing its basis), its cone's tangent `t`, range `range`, its near
// plane `front` (q.z = 3 (q.w − front)); `oblique` shears q.x by q.w (an off-centre cone); `mode` its ShadingMode.
RtLight TestSpot(const float at[3],const float right[3],const float up[3],const float forward[3],float t,float range,float front,float oblique,bool mode) {
    RtLight l{};l.kind=kRtLightSpot;for(int k=0;k<3;++k)l.position[k]=at[k];l.position[3]=range;l.diffuse={1,1,1,1};l.trans={0,1,0,mode?1.f:0.f};
    const auto row=[&](float* r,const float* axis,float scale,float shear){float w3=0;
        for(int k=0;k<3;++k){r[k]=axis[k]*scale+forward[k]*shear;w3-=r[k]*at[k];}r[3]=w3;};
    row(&l.to_light[0],right,1/t,oblique);row(&l.to_light[4],up,1/t,0);row(&l.to_light[8],forward,3.f,0);l.to_light[11]-=3.f*front;row(&l.to_light[12],forward,1,0);
    return l;
}
// Lights of every kind about a camera (some across the grid's faces, one out of it, the collect's inert record; four spots unbounded:
// q.z not along q.w, its zero behind the apex, a z row tilted past the cone, x and y rows parallel), at two cameras (the second over
// 1,000 m from the origin: the margins against the floats' rounding there): every light whose falloff is non-zero at a point is in
// that point's cell, for points drawn about each light, across the grid, and just inside each support's boundary (the step review's
// L6: at R (1 − 10⁻⁶), along a spot's cone's edge and its range's face); the cells in the list's order; no cell outside the grid; the
// figures; a centred spot's reach; the entry budget.
void LightGrid() {
    uint32_t state=12345u;const auto random=[&]{state=state*1664525u+1013904223u;return float(state>>8)/16777216.f;};
    const float x[3]{1,0,0},y[3]{0,1,0},z[3]{0,0,1};
    for(const std::array<float,3> eye:{std::array<float,3>{103.5f,-41.2f,587.9f},std::array<float,3>{1003.5f,-41.2f,-1412.1f}}){
    std::vector<RtLight> lights;
    for(int i=0;i<60;++i){RtLight l{};l.kind=i%3==0?kRtLightLegacy:kRtLightPoint;const float r=0.05f+30*random()*random();
        l.position={eye[0]+(random()-0.5f)*240,eye[1]+(random()-0.5f)*110,eye[2]+(random()-0.5f)*240,1/(r*r)};l.diffuse={1,1,1,1};lights.push_back(l);}
    for(int i=0;i<60;++i){const float at[3]{eye[0]+(random()-0.5f)*240,eye[1]+(random()-0.5f)*110,eye[2]+(random()-0.5f)*240};
        float f[3]{random()-0.5f,random()-0.5f,random()-0.5f};const float n=std::sqrt(f[0]*f[0]+f[1]*f[1]+f[2]*f[2]);for(float& v:f)v/=n;
        const float h[3]{std::abs(f[1])<0.9f?0.f:1.f,std::abs(f[1])<0.9f?1.f:0.f,0};
        float r[3]{h[1]*f[2]-h[2]*f[1],h[2]*f[0]-h[0]*f[2],h[0]*f[1]-h[1]*f[0]};const float rn=std::sqrt(r[0]*r[0]+r[1]*r[1]+r[2]*r[2]);for(float& v:r)v/=rn;
        const float u[3]{f[1]*r[2]-f[2]*r[1],f[2]*r[0]-f[0]*r[2],f[0]*r[1]-f[1]*r[0]};
        RtLight spot=TestSpot(at,r,u,f,0.2f+2*random(),0.5f+25*random(),0.05f*random(),i%4==1?random()-0.5f:0.f,i%5==0);
        if(i%7==3)for(int k=0;k<3;++k){spot.to_light[8+k]+=0.01f*spot.to_light[k];spot.to_light[11]-=0.01f*spot.to_light[k]*at[k];}   // q.z leaning on q.x, still bounded
        lights.push_back(spot);}
    {RtLight distant{};distant.kind=kRtLightPoint;distant.position={eye[0]+900,eye[1],eye[2],1/25.f};distant.diffuse={1,1,1,1};lights.push_back(distant);}   // out of the grid
    const float at[3]{eye[0],eye[1],eye[2]};
    {RtLight skew=TestSpot(at,x,y,z,1,10,0.1f,0,false);for(int k=0;k<3;++k)skew.to_light[8+k]=x[k];lights.push_back(skew);}   // q.z not along q.w: every cell
    lights.push_back(TestSpot(at,x,y,z,1,10,-1,0,false));   // q.z's zero behind the apex: every cell
    {RtLight tilt=TestSpot(at,x,y,z,1,10,0.1f,0,false);for(int k=0;k<3;++k)tilt.to_light[8+k]+=4*x[k];lights.push_back(tilt);}   // q.z = 3 q.w + 4 q.x: lit behind, every cell
    {RtLight flat=TestSpot(at,x,y,z,1,10,0.1f,0,false);for(int k=0;k<4;++k)flat.to_light[4+k]=flat.to_light[k];lights.push_back(flat);}   // x and y rows the same: every cell
    {RtLight inert{};inert.position={0,0,0,1e30f};inert.trans={0,1,0,0};lights.push_back(inert);}   // the collect's inert record
    // The fixes' step review L2: q.z's zero behind the apex by half the accepted depth (bounded, its backward sliver lit) and by twice it
    // (every cell).
    const uint32_t sliver=uint32_t(lights.size());lights.push_back(TestSpot(at,x,y,z,1,10,-0.5e-4f*10,0,false));
    lights.push_back(TestSpot(at,x,y,z,1,10,-2e-4f*10,0,false));
    std::vector<uint32_t> words;RtLightGridStats stats{};BuildRtLightGrid(lights,eye,words,stats);
    // I-0132 R11b (its step review's L4): the scratch kept between calls on one thread changes nothing: the same list after a larger one
    // and after one past the budget gives the same words.
    {std::vector<RtLight> larger=lights;larger.insert(larger.end(),lights.begin(),lights.end());std::vector<uint32_t> other,again;RtLightGridStats s2{};
        BuildRtLightGrid(larger,eye,other,s2);const float origin0[3]{0,0,0};RtLight flat=TestSpot(origin0,x,y,z,1,10,0.1f,0,false);for(int k=0;k<4;++k)flat.to_light[4+k]=flat.to_light[k];
        std::vector<RtLight> many(65,flat);BuildRtLightGrid(many,{0,0,0},other,s2);
        Require(s2.dropped && other.empty(),"light grid: the kept scratch's test passes the budget between the two builds");BuildRtLightGrid(lights,eye,again,s2);
        Require(again==words,"light grid: the same words after a larger list and one past the budget (the kept scratch)");}
    Require(!stats.dropped && words.size()==kRtLightGridHeader+2ull*kRtLightGridCells+stats.entries && words[4]==kRtLightGridX && words[5]==kRtLightGridY &&
        words[6]==kRtLightGridZ && words[7]==kRtLightGridCells,"light grid: its header and size");
    std::array<float,3> origin{};for(int a=0;a<3;++a)std::memcpy(&origin[a],&words[a],4);
    {float cell{};std::memcpy(&cell,&words[3],4);Require(cell==kRtLightGridCell,"light grid: the cell's size in the header");}
    for(int a=0;a<3;++a)Require(origin[a]==(std::floor(eye[a]/8)-float(a==1?8:16))*8,"light grid: the origin snapped about the camera");
    Require(RtLightReach(lights[sliver])>0 && stats.everywhere==5 && stats.outside>=1 && stats.filled>0 && stats.longest<=lights.size(),"light grid: five lights unbounded, the sliver's bounded, the far one out of the grid");
    for(uint32_t c=0;c<kRtLightGridCells;++c){const uint32_t first=words[kRtLightGridHeader+2*c],count=words[kRtLightGridHeader+2*c+1];
        for(uint32_t j=1;j<count;++j)Require(words[first+j-1]<words[first+j],"light grid: a cell's lights in the list's order");}
    const auto listed=[&](uint32_t c,uint32_t light){const uint32_t first=words[kRtLightGridHeader+2*c],count=words[kRtLightGridHeader+2*c+1];
        return std::binary_search(words.begin()+first,words.begin()+first+count,light);};
    size_t checked=0,reached=0,edges=0;size_t kinds[4]{};   // the boundary points reached by kind: point, legacy, spot in its mode, cone
    const auto check=[&](uint32_t i,const float p[3]){uint32_t c{};if(!RtLightGridCellOf(origin,p,c))return;++checked;
        if(LightReaches(lights[i],p)){++reached;Require(listed(c,i),"light grid: a light of non-zero falloff in the point's cell");}};
    for(uint32_t i=0;i<lights.size();++i){const RtLight& l=lights[i];
        const float reach=RtLightReach(l);const float span=reach>0 && reach<100?reach*1.2f:20.f;
        for(int k=0;k<4000;++k){float p[3];
            if(k<3000)for(int a=0;a<3;++a)p[a]=l.position[a]+(random()*2-1)*span;
            else for(int a=0;a<3;++a)p[a]=origin[a]+random()*float(a==1?128:256);
            check(i,p);}
        // Just inside the support's boundary.
        const bool cone=(l.kind&0xFFu)==kRtLightSpot && !(l.trans[3]>0.f);
        // The fixes' step review L3: inset by a millimetre (several of a float's steps at 1,000 m, a tenth of the absolute margin): no
        // light left out at its boundary (not a proof that the margins are needed: those points lie inside the unmargined sphere too).
        const uint32_t kind=(l.kind&0xFFu)==kRtLightSpot?(cone?3u:2u):(l.kind&0xFFu)==kRtLightLegacy?1u:0u;
        for(int k=0;k<400;++k){double p[3];
            if(!cone){const double radius=(l.kind&0xFFu)==kRtLightSpot?l.position[3]:1/std::sqrt(double(l.position[3]));
                double d[3]{random()-0.5,random()-0.5,random()-0.5};const double n=std::sqrt(d[0]*d[0]+d[1]*d[1]+d[2]*d[2]);
                for(int a=0;a<3;++a)p[a]=l.position[a]+d[a]/n*std::max(radius-1e-3,0.0);}
            else{// q on the cone's edge (|q.xy / q.w| = s) at a depth below R, or on the range's face (q.w = R s) inside the cone.
                const double s=1-1e-3/std::max(double(l.position[3]),1e-3);
                const double angle=6.2831853*random(),depth=k%2?l.position[3]*s:l.position[3]*random(),spread=k%2?s*std::sqrt(random()):s;
                const double q[3]{std::cos(angle)*spread*depth,std::sin(angle)*spread*depth,depth};
                const float* rx=&l.to_light[0];const float* ry=&l.to_light[4];const float* rw=&l.to_light[12];
                const double m[3][3]{{rx[0],rx[1],rx[2]},{ry[0],ry[1],ry[2]},{rw[0],rw[1],rw[2]}},t[3]{q[0]-rx[3],q[1]-ry[3],q[2]-rw[3]};
                const double det=m[0][0]*(m[1][1]*m[2][2]-m[1][2]*m[2][1])-m[0][1]*(m[1][0]*m[2][2]-m[1][2]*m[2][0])+m[0][2]*(m[1][0]*m[2][1]-m[1][1]*m[2][0]);
                if(!(std::abs(det)>1e-9))break;
                for(int a=0;a<3;++a){double mm[3][3];for(int r=0;r<3;++r)for(int cc=0;cc<3;++cc)mm[r][cc]=cc==a?t[r]:m[r][cc];
                    p[a]=(mm[0][0]*(mm[1][1]*mm[2][2]-mm[1][2]*mm[2][1])-mm[0][1]*(mm[1][0]*mm[2][2]-mm[1][2]*mm[2][0])+mm[0][2]*(mm[1][0]*mm[2][1]-mm[1][1]*mm[2][0]))/det;}}
            const float pf[3]{float(p[0]),float(p[1]),float(p[2])};const size_t before=reached;check(i,pf);edges+=reached>before;kinds[kind]+=reached>before;}}
    // The sliver's lit points (−s₀ < q.w < 0, |q.xy| < |q.w|: q.w = −t s₀, q.xy within it), listed in their cells.
    {const RtLight& l=lights[sliver];size_t lit=0;
        for(int k=0;k<200;++k){const double qw=-0.5e-4*10*(0.05+0.9*random()),qx=qw*(random()*1.6-0.8),qy=qw*(random()*1.6-0.8);
            const float p[3]{float(l.position[0]+qx),float(l.position[1]+qy),float(l.position[2]+qw)};   // the test spot's rows: x, y, z the world's
            const size_t before=reached;check(sliver,p);lit+=reached>before;}
        Require(lit>50,"light grid: the sliver behind the apex lit and listed");}
    Require(reached>10000 && checked>reached && kinds[0]>500 && kinds[1]>500 && kinds[2]>200 && kinds[3]>500,"light grid: enough points reached, at every kind's boundary too");
    float out[3]{origin[0]-0.01f,origin[1]+1,origin[2]+1};uint32_t c{};Require(!RtLightGridCellOf(origin,out,c),"light grid: no cell outside it");
    out[0]=origin[0]+256;Require(!RtLightGridCellOf(origin,out,c),"light grid: no cell past its far face");
    out[0]=std::numeric_limits<float>::quiet_NaN();Require(!RtLightGridCellOf(origin,out,c),"light grid: no cell for a value not finite");
    std::printf("rt light grid at (%.0f, %.0f, %.0f): %zu lights, %u cells filled, the longest %u, %llu entries, %zu points of %zu reached, %zu at the boundaries (%zu, %zu, %zu, %zu by kind)\n",
        eye[0],eye[1],eye[2],lights.size(),stats.filled,stats.longest,static_cast<unsigned long long>(stats.entries),reached,checked,edges,kinds[0],kinds[1],kinds[2],kinds[3]);}
    // A centred spot's reach: its pyramid's corners' sphere, R sqrt(1 + 2 t²) (|w| 1), with the margins.
    {const float at[3]{0,0,0};const RtLight spot=TestSpot(at,x,y,z,0.5f,10,0.1f,0,false);const float expect=10*std::sqrt(1+2*0.25f)*kRtLightGridMarginShare+kRtLightGridMarginMetres;
        Require(std::abs(RtLightReach(spot)-expect)<1e-3f,"light grid: a spot's reach its pyramid's corners");}
    // The budget: 65 unbounded lights' indices are more than it: no grid (the whole list), counted.
    {const float at[3]{0,0,0};RtLight flat=TestSpot(at,x,y,z,1,10,0.1f,0,false);for(int k=0;k<4;++k)flat.to_light[4+k]=flat.to_light[k];
        std::vector<RtLight> many(65,flat);std::vector<uint32_t> words;RtLightGridStats stats{};BuildRtLightGrid(many,{0,0,0},words,stats);
        Require(stats.dropped && words.empty() && stats.entries==65ull*kRtLightGridCells,"light grid: past its budget, none");
        many.pop_back();BuildRtLightGrid(many,{0,0,0},words,stats);   // the fixes' step review L5: at the budget, kept
        Require(!stats.dropped && stats.entries==kRtLightGridEntriesMost && words.size()==kRtLightGridHeader+2ull*kRtLightGridCells+kRtLightGridEntriesMost,"light grid: at its budget, kept");}
}
// R11G11B10_FLOAT's channel of `bits` (5 exponent bits, `mantissa` bits).
float SmallFloat(uint32_t bits,uint32_t mantissa) {
    const uint32_t m=bits&((1u<<mantissa)-1),e=bits>>mantissa;
    return e?std::ldexp(1.0f+float(m)/float(1u<<mantissa),int(e)-15):std::ldexp(float(m)/float(1u<<mantissa),-14);}
std::array<float,3> R11G11B10(uint32_t w) {return {SmallFloat(w&0x7FF,6),SmallFloat((w>>11)&0x7FF,6),SmallFloat(w>>22,5)};}
// I-0122 R4a: the native local lights' pass on the hardware device. The view camera (ViewCamera) over a plane at view z 3 (world
// z 1) facing it, one pixel without a surface; GB0 the plane's normal, GB1 gloss 0.2 and no translucency, GB3 sqrt F0 0.5, t33 white;
// a point light 1 m in front of the plane: each pixel's diffuse and specular against the point programme's terms (R4-PLAN §1)
// computed here, within R11G11B10's precision, from targets cleared to zero but at two pixels cleared to 0.25: the one without a
// surface left as it was, the first pixel's terms added to it (the programmes' ONE/ONE blend). R4b: the tile holds the light, the
// same light shadowed (strength 0.8), a shadowed light behind the plane (world z 2), the light shadowed with strength 0 and the light
// unshadowed with a strength word (the flag, not the strength, says shadowed). A local caster (the instance's quad at z 0.5, x
// 0.5..1.5; its triangle at z 1.5) lies on the rays of columns 2 and 3 toward both lights; a quad the camera and the sun alone see
// (x -0.5..0.5) on those of columns 0 and 1 toward the front light; the plane itself a local caster (final review M1: a ray toward the
// light behind must leave from its far side). Row 1 is translucent (GB1.y 0.2): the light behind lights it through the wrapped
// diffuse and the translucency, which its visibility leaves alone. Traced (the first pair): v 1 on columns 0 and 1, 0.2 on columns 2
// and 3 for the shadowed lights of strength 0.8; without a top level (the second pair) the shadowed lights shaded unshadowed (I-0131 R10a: no atlas, no batch).
// Then the near planes (a second top level: local quads at z 0.2, x -0.5..0.5, and z 0.5, x 0.5..1.5): a shadowed point
// of strength 1 whose cube's near plane is 0.3 from it, beside its unshadowed copy, traced (the third pair: the quad within the near
// cube ignored on columns 0 and 1, the other hit on 2 and 3); a spot whose near plane (q.z = 0) is at z 0.3, the same two ways,
// traced (the fourth pair) and without a top level (the fifth: shaded unshadowed, final review L5), compared by ratio.
void LocalLights(DeviceQueues& gpu,const std::shared_ptr<RtModelBlas>& blas) {
    const auto camera=ViewCamera();const uint32_t width=camera.width,height=camera.height;
    const float n=camera.near_plane,f=camera.far_plane,a=f/(f-n),surface=a-a*n/3.0f;
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,8192,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    std::array<RtInstance,3> instances;instances[0].transform={1,0,0,0.5f, 0,1,0,0, 0,0,1,0.5f};instances[0].blas=blas->Structure();instances[0].id=6;instances[0].mask=RtMaskLocal;
    instances[1]=instances[0];instances[1].transform={1,0,0,-0.5f, 0,1,0,0, 0,0,1,0.5f};instances[1].id=7;instances[1].mask=RtMaskView|RtMaskSun;
    instances[2]=instances[0];instances[2].transform={1,0,0,0, 0,1,0,0, 0,0,1,1};instances[2].id=8;   // the plane (its triangle at z 2, beyond the light behind)
    RtFillInstanceDescs(std::span<const RtInstance>(instances),reinterpret_cast<D3D12_RAYTRACING_INSTANCE_DESC*>(mapped));
    std::array<RtInstance,2> cuts;cuts[0]=instances[0];cuts[1]=instances[0];cuts[1].transform={1,0,0,-0.5f, 0,1,0,0, 0,0,1,0.2f};cuts[1].id=9;
    RtFillInstanceDescs(std::span<const RtInstance>(cuts),reinterpret_cast<D3D12_RAYTRACING_INSTANCE_DESC*>(mapped+512));
    uint64_t used=1024;
    const auto allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>8192)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;return r;};
    std::array<RtLight,5> light{};const std::array<float,16> row{0,0,0,0.01f, 1,0.5f,0.25f,100, 0.5f,1,1,0, 0.5f,0.25f,0,0};
    Require(RtPointLightOf(row,{0.5f,0.5f,0},false,light[0]),"the test light");
    // ProjParam {1.001001, -0.01001, 0, 0.8} (the bonfires' words, runs i122-r4a): near 0.01, strength 0.8.
    std::array<float,32> shadow{};shadow[0]=1.001001f;shadow[1]=-0.01001f;shadow[3]=0.8f;
    light[1]=light[0];Require(RtShadowedOf(shadow,light[1]) && std::abs(light[1].trans[3]-0.01f)<1e-6f,"the shadowed light's record");
    light[2]=light[1];light[2].position[2]=2;
    shadow[3]=0;light[3]=light[0];Require(RtShadowedOf(shadow,light[3]),"strength 0, still shadowed");
    light[4]=light[0];light[4].trans[2]=0.5f;   // a strength word without the flag: unshadowed
    // The near planes: a point of strength 1 whose cube's near plane is 0.3 from it, its unshadowed copy; a spot along +z from the
    // light (q = (x - 0.5, y - 0.5, z - 0.3, z): its near plane at z 0.3; range 10, ShadingMode 1), its shadowed copy.
    std::array<RtLight,2> point_cut{light[0],light[0]};shadow[0]=1;shadow[1]=-0.3f;shadow[3]=1;Require(RtShadowedOf(shadow,point_cut[1]),"the near point");
    std::array<RtLight,2> spot_cut{};spot_cut[0].kind=kRtLightSpot;spot_cut[0].position={0.5f,0.5f,0,10};spot_cut[0].diffuse={1,0.5f,0.25f,100};spot_cut[0].specular={0.5f,1,1};
    spot_cut[0].trans={0.5f,0.25f,0,1};   // TransLightParam as the points' (y 0 gives the translucency 0^0: NaN)
    spot_cut[0].to_light={1,0,0,-0.5f, 0,1,0,-0.5f, 0,0,1,-0.3f, 0,0,1,0};
    spot_cut[1]=spot_cut[0];shadow[0]=1;Require(RtShadowedOf(shadow,spot_cut[1]) && spot_cut[1].trans[2]==1 && spot_cut[1].trans[3]==1,"the spot's strength, its ShadingMode kept");
    const auto lights=allocate(sizeof light);std::memcpy(lights.cpu,light.data(),sizeof light);
    const auto point_lights=allocate(sizeof point_cut);std::memcpy(point_lights.cpu,point_cut.data(),sizeof point_cut);
    const auto spot_lights=allocate(sizeof spot_cut);std::memcpy(spot_lights.cpu,spot_cut.data(),sizeof spot_cut);
    const uint32_t tile_words[7]{2,5,0,1,2,3,4};const auto tiles=allocate(sizeof tile_words);std::memcpy(tiles.cpu,tile_words,sizeof tile_words);
    const uint32_t pair_words[4]{2,2,0,1};const auto pair_tiles=allocate(sizeof pair_words);std::memcpy(pair_tiles.cpu,pair_words,sizeof pair_words);
    D3D12_HEAP_PROPERTIES heap_type{};heap_type.Type=D3D12_HEAP_TYPE_DEFAULT;
    const auto texture=[&](DXGI_FORMAT format,D3D12_RESOURCE_FLAGS flags,D3D12_RESOURCE_STATES state,const D3D12_CLEAR_VALUE* clear){D3D12_RESOURCE_DESC d{};
        d.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;d.Width=width;d.Height=height;d.DepthOrArraySize=d.MipLevels=1;d.Format=format;d.SampleDesc.Count=1;d.Flags=flags;
        Microsoft::WRL::ComPtr<ID3D12Resource> r;
        if(FAILED(gpu.device->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&d,state,clear,IID_PPV_ARGS(&r))))throw std::runtime_error("test texture");return r;};
    D3D12_CLEAR_VALUE depth_clear{};depth_clear.Format=DXGI_FORMAT_D32_FLOAT_S8X24_UINT;depth_clear.DepthStencil={1.0f,0};
    auto depth=texture(DXGI_FORMAT_R32G8X24_TYPELESS,D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL,D3D12_RESOURCE_STATE_DEPTH_WRITE,&depth_clear);
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,4> gbuffer;   // GB0, GB1, GB3, t33
    for(auto& g:gbuffer)g=texture(DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,10> pair;   // the five pairs above, each diffuse then specular
    for(auto& t:pair)t=texture(DXGI_FORMAT_R11G11B10_FLOAT,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,10240,D3D12_RESOURCE_STATE_COPY_DEST);
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvs,rtvs;
    {D3D12_DESCRIPTOR_HEAP_DESC h{D3D12_DESCRIPTOR_HEAP_TYPE_DSV,1,D3D12_DESCRIPTOR_HEAP_FLAG_NONE,0};
        if(FAILED(gpu.device->CreateDescriptorHeap(&h,IID_PPV_ARGS(&dsvs))))throw std::runtime_error("test dsv heap");
        h={D3D12_DESCRIPTOR_HEAP_TYPE_RTV,14,D3D12_DESCRIPTOR_HEAP_FLAG_NONE,0};if(FAILED(gpu.device->CreateDescriptorHeap(&h,IID_PPV_ARGS(&rtvs))))throw std::runtime_error("test rtv heap");}
    const auto dsv=dsvs->GetCPUDescriptorHandleForHeapStart();
    {D3D12_DEPTH_STENCIL_VIEW_DESC d{};d.Format=DXGI_FORMAT_D32_FLOAT_S8X24_UINT;d.ViewDimension=D3D12_DSV_DIMENSION_TEXTURE2D;gpu.device->CreateDepthStencilView(depth.Get(),&d,dsv);}
    const auto rtv_step=gpu.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    const auto rtv=[&](uint32_t i){auto h=rtvs->GetCPUDescriptorHandleForHeapStart();h.ptr+=SIZE_T(i)*rtv_step;return h;};
    for(uint32_t i=0;i<4;++i)gpu.device->CreateRenderTargetView(gbuffer[i].Get(),nullptr,rtv(i));
    for(uint32_t i=0;i<10;++i)gpu.device->CreateRenderTargetView(pair[i].Get(),nullptr,rtv(4+i));
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),16)))throw std::runtime_error("test bindless heap");
    RtViewConstants v{};Require(RtViewCameraOf(camera,v),"the view's camera");
    RtLightsConstants constants{};constants.right=v.right;constants.up=v.up;constants.forward=v.forward;constants.position=v.position;constants.jitter=v.jitter;
    constants.width=width;constants.height=height;constants.columns=1;constants.tile=128;
    // The fifth slot made and unread: t33's former (I-0126 R7c); I-0144 tranche 1: `ao` stays kRtAoNone here (the factor 1, the terms unchanged).
    uint32_t unread{};uint32_t* const slots[5]{&constants.depth,&constants.gb0,&constants.gb1,&constants.gb3,&unread};
    for(uint32_t i=0;i<5;++i){*slots[i]=heap.Allocate(gpu.CompletedValue());
        D3D12_SHADER_RESOURCE_VIEW_DESC sv{i?DXGI_FORMAT_R8G8B8A8_UNORM:DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS,D3D12_SRV_DIMENSION_TEXTURE2D,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        sv.Texture2D.MipLevels=1;gpu.device->CreateShaderResourceView(i?gbuffer[i-1].Get():depth.Get(),&sv,heap.Cpu(*slots[i]));}
    RtLocalLights pass;RtTlas tlas,cut_tlas;
    if(gpu.diagnostics){D3D12_MESSAGE_ID ids[2]{D3D12_MESSAGE_ID_CLEARDEPTHSTENCILVIEW_MISMATCHINGCLEARVALUE,D3D12_MESSAGE_ID_CLEARRENDERTARGETVIEW_MISMATCHINGCLEARVALUE};
        D3D12_INFO_QUEUE_FILTER filter{};filter.DenyList.NumIDs=2;filter.DenyList.pIDList=ids;gpu.diagnostics->PushStorageFilter(&filter);}
    struct PopFilter {DeviceQueues& gpu;~PopFilter(){if(gpu.diagnostics)gpu.diagnostics->PopStorageFilter();}} const pop{gpu};
    // The stored values as the pass reads them (8-bit): the normal (128, 128, 0) / 255 toward the camera, gloss 0.2, sqrt F0 128 / 255.
    // 128 / 255, not 0.5: a value halfway between two 8-bit steps may round either way (the clear's conversion), and the normal's
    // tilt and F0 with it.
    const float half=128.0f/255;const float gb_values[4][4]{{half,half,0,1},{0.2f,0,0,0},{half,half,half,1},{1,1,1,1}};
    D3D12_GPU_VIRTUAL_ADDRESS scene{},cut_scene{};   // R4c: the PT frames below trace them too
    {auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
        if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
        const D3D12_RECT empty{3,3,4,4};
        list->ClearDepthStencilView(dsv,D3D12_CLEAR_FLAG_DEPTH,surface,0,0,nullptr);list->ClearDepthStencilView(dsv,D3D12_CLEAR_FLAG_DEPTH,1.0f,0,1,&empty);
        for(uint32_t i=0;i<4;++i)list->ClearRenderTargetView(rtv(i),gb_values[i],0,nullptr);
        const float translucent[4]{0.2f,0.2f,0,0};const D3D12_RECT row1{0,1,4,2};list->ClearRenderTargetView(rtv(1),translucent,1,&row1);
        const float start[4]{},quarter[4]{0.25f,0.25f,0.25f,0.25f};const D3D12_RECT kept[2]{{0,0,1,1},{3,3,4,4}};
        for(uint32_t i=0;i<10;++i){list->ClearRenderTargetView(rtv(4+i),start,0,nullptr);list->ClearRenderTargetView(rtv(4+i),quarter,2,kept);}
        D3D12_RESOURCE_BARRIER b[5]{};for(auto& x:b)x.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        b[0].Transition={depth.Get(),0,D3D12_RESOURCE_STATE_DEPTH_WRITE,D3D12_RESOURCE_STATE_DEPTH_READ|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};
        for(uint32_t i=0;i<4;++i)b[1+i].Transition={gbuffer[i].Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};
        list->ResourceBarrier(5,b);
        const D3D12_VIEWPORT viewport{0,0,float(width),float(height),0,1};const D3D12_RECT scissor{0,0,LONG(width),LONG(height)};
        list->RSSetViewports(1,&viewport);list->RSSetScissorRects(1,&scissor);
        scene=tlas.Build(gpu.device5.Get(),list.Get(),upload->GetGPUVirtualAddress(),3);
        cut_scene=cut_tlas.Build(gpu.device5.Get(),list.Get(),upload->GetGPUVirtualAddress()+512,2);
        const D3D12_CPU_DESCRIPTOR_HANDLE targets[5][2]{{rtv(4),rtv(5)},{rtv(6),rtv(7)},{rtv(8),rtv(9)},{rtv(10),rtv(11)},{rtv(12),rtv(13)}};
        pass.Encode(gpu.device.Get(),list.Get(),heap,allocate,lights.gpu,tiles.gpu,scene,0,0,constants,targets[0]);
        pass.Encode(gpu.device.Get(),list.Get(),heap,allocate,lights.gpu,tiles.gpu,0,0,0,constants,targets[1]);
        pass.Encode(gpu.device.Get(),list.Get(),heap,allocate,point_lights.gpu,pair_tiles.gpu,cut_scene,0,0,constants,targets[2]);
        pass.Encode(gpu.device.Get(),list.Get(),heap,allocate,spot_lights.gpu,pair_tiles.gpu,cut_scene,0,0,constants,targets[3]);
        pass.Encode(gpu.device.Get(),list.Get(),heap,allocate,spot_lights.gpu,pair_tiles.gpu,0,0,0,constants,targets[4]);
        for(uint32_t i=0;i<10;++i){D3D12_RESOURCE_BARRIER t{};t.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
            t.Transition={pair[i].Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&t);
            D3D12_TEXTURE_COPY_LOCATION pic{},out{};pic.pResource=pair[i].Get();pic.Type=D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            out.pResource=readback.Get();out.Type=D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;out.PlacedFootprint={1024ull*i,{DXGI_FORMAT_R11G11B10_FLOAT,width,height,1,256}};
            list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);}
        b[0].Transition={depth.Get(),0,D3D12_RESOURCE_STATE_DEPTH_READ|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_DEPTH_WRITE};list->ResourceBarrier(1,b);
        (void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    std::vector<uint8_t> bytes(10240);{void* read{};const D3D12_RANGE range{0,10240};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(bytes.data(),read,bytes.size());const D3D12_RANGE none{0,0};readback->Unmap(0,&none);}
    // The point programme's terms at each pixel (its centre's ray to world z 1), with the 8-bit values as stored.
    const auto q=[](float x){return std::round(x*255)/255;};
    const float nxy=2*q(half)-1;const float nl_len=std::sqrt(nxy*nxy*2+1);const float N[3]{nxy/nl_len,nxy/nl_len,-1/nl_len};
    const float g=q(0.2f),f0=q(half)*q(half);double worst=0;
    // One light at z `lz`: its shadowed diffuse factor (the Lambert, or the wrapped diffuse where t > 0), its translucency factor and
    // its specular factor at P, before the colours (the programmes' common factors applied: diffuse × (1 − F0 / 2), specular × F0).
    struct Terms {float diffuse,translucent,specular;};
    const auto terms=[&](const float* P,float lz,float t){
        float to[3]{0.5f-P[0],0.5f-P[1],lz-P[2]};const float d2=to[0]*to[0]+to[1]*to[1]+to[2]*to[2],dl=std::sqrt(d2);for(auto& c2:to)c2/=dl;
        float E[3]{P[0]-0.5f,P[1]-0.5f,P[2]+2};const float el=std::sqrt(E[0]*E[0]+E[1]*E[1]+E[2]*E[2]);for(auto& c2:E)c2/=el;
        const float nl=N[0]*to[0]+N[1]*to[1]+N[2]*to[2];
        float H[3]{to[0]-E[0],to[1]-E[1],to[2]-E[2]};const float hl=std::sqrt(H[0]*H[0]+H[1]*H[1]+H[2]*H[2]);for(auto& c2:H)c2/=hl;
        const float nh=std::clamp(N[0]*H[0]+N[1]*H[1]+N[2]*H[2],0.f,1.f);
        const float fd=std::max(1/d2-0.01f,0.f),fs=1-std::clamp(d2*0.01f,0.f,1.f);
        const float lobe_n=std::exp2(13*g),lobe=std::max(lobe_n*100/(lobe_n*0.01f+100),1.f),norm=lobe*0.125f+0.25f;
        const float wrapped=t==0?std::clamp(nl,0.f,1.f):std::max(nl+10*t,0.f)/(20*t+1);
        const float back=std::max(1-(E[0]*N[0]+E[1]*N[1]+E[2]*N[2]),0.f)*0.5f;
        const float trans=t==0?0:std::pow(std::clamp(to[0]*E[0]+to[1]*E[1]+to[2]*E[2],0.f,1.f),0.25f*32)*back*back*0.5f*10*t;
        return Terms{wrapped*fd*(1-f0*0.5f),trans*fd*(1-f0*0.5f),std::pow(nh,lobe)*std::pow(std::clamp(nl,0.f,1.f),0.1f)*fs*norm*f0};};
    bool translucency_seen{};
    for(uint32_t pass_index=0;pass_index<3;++pass_index)for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){
        uint32_t d{},s{};std::memcpy(&d,bytes.data()+2048*pass_index+256*y+4*x,4);std::memcpy(&s,bytes.data()+2048*pass_index+1024+256*y+4*x,4);
        const auto diffuse=R11G11B10(d),specular=R11G11B10(s);
        if(x==3 && y==3){Require(diffuse[0]==0.25f && diffuse[2]==0.25f && specular[1]==0.25f,"the pixel without a surface left as it was");continue;}
        const float ndc_x=(x+0.5f)/2-1,ndc_y=1-(y+0.5f)/2;const float P[3]{0.5f+3*ndc_x/8,0.5f+3*ndc_y/8,1};
        const float t=y==1?q(0.2f):0;
        // R4b: the light and its unflagged copy always; traced, the shadowed ones: seen on columns 0 and 1 (the camera's quad and
        // the plane behind the ray's origin ignored), behind the local caster on 2 and 3 (v = 0.2), their translucency unshadowed; the
        // one of strength 0 whole. The near point (pass 2): its copy whole, itself seen through the quad within its near cube on
        // columns 0 and 1, hidden (strength 1) on 2 and 3.
        const float seen=x<2?1.0f:0.2f;
        const auto front=terms(P,0,t),behind=terms(P,2,t);
        float dif=2*front.diffuse,tra=2*front.translucent,spe=2*front.specular;
        if(pass_index<2){const float see=pass_index==0?seen:1.0f;   // pass 1: no top level, every light unshadowed
            dif+=(front.diffuse+behind.diffuse)*see+front.diffuse;tra+=2*front.translucent+behind.translucent;
            spe+=(front.specular+behind.specular)*see+front.specular;}
        if(pass_index==2){const float near_seen=x<2?1.0f:0.0f;dif=front.diffuse*(1+near_seen);tra=2*front.translucent;spe=front.specular*(1+near_seen);}
        if(pass_index==0 && x>=2 && t>0 && behind.translucent>0.05f*(dif+tra))translucency_seen=true;   // where v is not 1
        const float base=x==0 && y==0?0.25f:0;   // the pixel cleared to 0.25: its terms added to it
        const float want_d[3]{base+(dif+tra)*1,base+(dif+tra)*0.5f,base+(dif+tra)*0.25f},want_s[3]{base+spe*0.5f,base+spe,base+spe};
        for(int k=0;k<3;++k){const double ed=std::abs(diffuse[k]-want_d[k])/want_d[k],es=std::abs(specular[k]-want_s[k])/want_s[k];worst=std::max({worst,ed,es});
            const double step=k==2?1.0/32:1.0/64;   // one step of the channel's mantissa (rounding toward zero); 5 % margin for the GPU's approximate maths
            if(ed>step*1.05 || es>step*1.05){std::printf("rt local lights: pass %u pixel %u,%u channel %d diffuse %g (%g) specular %g (%g)\n",pass_index,x,y,k,diffuse[k],want_d[k],specular[k],want_s[k]);
                throw std::runtime_error("the native local lights: a pixel off the point programme's terms");}}}
    Require(translucency_seen,"the test reaches the translucency of the light behind the plane where its visibility is not 1");
    // The spot (pairs 4 and 5): traced over shaded unshadowed, its diffuse: 1 where the quad within its near plane is the only caster
    // (columns 0 and 1), 1 / 2 where the quad beyond it hides the shadowed copy (strength 1). The ratio of two R11G11B10 values: 3 steps.
    for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){if(x==3 && y==3)continue;
        uint32_t lit{},plain_bits{};std::memcpy(&lit,bytes.data()+6144+256*y+4*x,4);std::memcpy(&plain_bits,bytes.data()+8192+256*y+4*x,4);
        const auto traced=R11G11B10(lit),plain=R11G11B10(plain_bits);const float base=x==0 && y==0?0.25f:0;
        Require(plain[0]-base>0.05f && plain[0]<16 && traced[0]<16,"the spot lights the plane (a NaN reads back 2^16 or more)");
        const float ratio=(traced[0]-base)/(plain[0]-base),want=x<2?1.0f:0.5f;
        if(std::abs(ratio-want)>3.0f/64){std::printf("rt local lights: spot pixel %u,%u ratio %g (%g)\n",x,y,ratio,want);
            throw std::runtime_error("the native local lights: the spot's shadow ray not cut at its near plane");}}
    std::printf("rt local lights: worst relative error %.4f (R11G11B10)\n",worst);
    // I-0122 R4c: the PT level over the first tile's five lights (pair 0's), 256 frames of their own seeds, each into its own cleared
    // pair. The mean over the frames against the terms with every light casting whole: v 1 on columns 0 and 1, 0 behind the local caster
    // on 2 and 3 (the shadowed lights' strengths not kept, the unshadowed ones traced to 0.1 m short of their centre), the translucency
    // unshadowed. The four lights in front share one place and colour (their estimate exact: rows 0, 2 and 3 within the format's steps);
    // the one behind lights the translucent row (sampled: 6 %). Then, into pairs 2 and 3, the point and its shadowed copy of the RT
    // test's pass 2 (the step review's M1: a pixel whose lights differ in visibility): on columns 0 and 1 the quad at z 0.2 lies within
    // the copy's near cube (seen) and beyond the point's 0.1 m stop (hidden), on 2 and 3 the quad at z 0.5 hides both; each copy chosen
    // half the time with weight 2, the mean the one seen light's terms (20 %: 256 draws of 0 or twice the value). Not covered: the
    // lights' spheres (offset.w 0).
    {   constexpr uint32_t frames=256;
        RtLightsConstants pt_constants=constants;
        auto pt_readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,4096ull*frames,D3D12_RESOURCE_STATE_COPY_DEST);
        const uint64_t mark=used;
        for(uint32_t frame=0;frame<frames;++frame){used=mark;pt_constants.seed=frame*7919u+1;
            {auto recording=gpu.RecordIngress();Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList4> list;
                if(FAILED(recording.List()->QueryInterface(IID_PPV_ARGS(&list))))throw std::runtime_error("test list4");
                D3D12_RESOURCE_BARRIER b[5]{};for(auto& x:b)x.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
                b[0].Transition={depth.Get(),0,D3D12_RESOURCE_STATE_DEPTH_WRITE,D3D12_RESOURCE_STATE_DEPTH_READ|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};
                for(uint32_t i=0;i<4;++i)b[1+i].Transition={pair[i].Get(),0,D3D12_RESOURCE_STATE_COPY_SOURCE,D3D12_RESOURCE_STATE_RENDER_TARGET};
                list->ResourceBarrier(5,b);
                const float start[4]{},quarter[4]{0.25f,0.25f,0.25f,0.25f};const D3D12_RECT kept[2]{{0,0,1,1},{3,3,4,4}};
                for(uint32_t i=0;i<4;++i){list->ClearRenderTargetView(rtv(4+i),start,0,nullptr);list->ClearRenderTargetView(rtv(4+i),quarter,2,kept);}
                const D3D12_VIEWPORT viewport{0,0,float(width),float(height),0,1};const D3D12_RECT scissor{0,0,LONG(width),LONG(height)};
                list->RSSetViewports(1,&viewport);list->RSSetScissorRects(1,&scissor);
                const D3D12_CPU_DESCRIPTOR_HANDLE targets[2]{rtv(4),rtv(5)},cut_targets[2]{rtv(6),rtv(7)};
                pass.Encode(gpu.device.Get(),list.Get(),heap,allocate,lights.gpu,tiles.gpu,scene,0,0,pt_constants,targets,true);
                pass.Encode(gpu.device.Get(),list.Get(),heap,allocate,point_lights.gpu,pair_tiles.gpu,cut_scene,0,0,pt_constants,cut_targets,true);
                for(uint32_t i=0;i<4;++i){D3D12_RESOURCE_BARRIER t{};t.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
                    t.Transition={pair[i].Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&t);
                    D3D12_TEXTURE_COPY_LOCATION pic{},out{};pic.pResource=pair[i].Get();pic.Type=D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
                    out.pResource=pt_readback.Get();out.Type=D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;out.PlacedFootprint={4096ull*frame+1024ull*i,{DXGI_FORMAT_R11G11B10_FLOAT,width,height,1,256}};
                    list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);}
                b[0].Transition={depth.Get(),0,D3D12_RESOURCE_STATE_DEPTH_READ|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_DEPTH_WRITE};list->ResourceBarrier(1,b);
                (void)recording.Commit();}
            gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();}
        std::vector<uint8_t> pt_bytes(4096ull*frames);{void* read{};const D3D12_RANGE range{0,pt_bytes.size()};if(FAILED(pt_readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
            std::memcpy(pt_bytes.data(),read,pt_bytes.size());const D3D12_RANGE none{0,0};pt_readback->Unmap(0,&none);}
        double pt_worst=0,pt_worst_sampled=0;
        for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){
            std::array<double,3> mean_d{},mean_s{};
            for(uint32_t frame=0;frame<frames;++frame){uint32_t d{},s{};std::memcpy(&d,pt_bytes.data()+4096ull*frame+256*y+4*x,4);std::memcpy(&s,pt_bytes.data()+4096ull*frame+1024+256*y+4*x,4);
                const auto diffuse=R11G11B10(d),specular=R11G11B10(s);for(int k=0;k<3;++k){mean_d[k]+=double(diffuse[k])/frames;mean_s[k]+=double(specular[k])/frames;}}
            if(x==3 && y==3){Require(mean_d[0]==0.25 && mean_s[1]==0.25,"PT: the pixel without a surface left as it was");continue;}
            const float ndc_x=(x+0.5f)/2-1,ndc_y=1-(y+0.5f)/2;const float P[3]{0.5f+3*ndc_x/8,0.5f+3*ndc_y/8,1};
            const float t=y==1?q(0.2f):0,seen=x<2?1.0f:0.0f;
            const auto front=terms(P,0,t),behind=terms(P,2,t);
            const float dif=seen*(4*front.diffuse+behind.diffuse),tra=4*front.translucent+behind.translucent,spe=seen*(4*front.specular+behind.specular);
            const float base=x==0 && y==0?0.25f:0;
            const float want_d[3]{base+(dif+tra)*1,base+(dif+tra)*0.5f,base+(dif+tra)*0.25f},want_s[3]{base+spe*0.5f,base+spe,base+spe};
            // The exact rows: one step of the channel's mantissa as the RT test (5 % margin); the sampled row: 6 %. Both plus 1e-3 absolute
            // (a term that is 0 reads back 0).
            for(int k=0;k<3;++k){const double ed=std::abs(mean_d[k]-want_d[k]),es=std::abs(mean_s[k]-want_s[k]);
                const double share=y==1?0.06:(k==2?1.0/32:1.0/64)*1.05;
                double& worst_of=y==1?pt_worst_sampled:pt_worst;
                if(want_d[k]>0.01)worst_of=std::max(worst_of,ed/want_d[k]);if(want_s[k]>0.01)worst_of=std::max(worst_of,es/want_s[k]);
                if(ed>share*want_d[k]+1e-3 || es>share*want_s[k]+1e-3){std::printf("rt local lights PT: pixel %u,%u channel %d diffuse %g (%g) specular %g (%g)\n",x,y,k,mean_d[k],want_d[k],mean_s[k],want_s[k]);
                    throw std::runtime_error("the PT level: a pixel's mean off the terms with every light casting");}}}
        double cut_worst=0;
        for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){if(x==3 && y==3)continue;
            std::array<double,3> mean_d{},mean_s{};
            for(uint32_t frame=0;frame<frames;++frame){uint32_t d{},s{};std::memcpy(&d,pt_bytes.data()+4096ull*frame+2048+256*y+4*x,4);std::memcpy(&s,pt_bytes.data()+4096ull*frame+3072+256*y+4*x,4);
                const auto diffuse=R11G11B10(d),specular=R11G11B10(s);for(int k=0;k<3;++k){mean_d[k]+=double(diffuse[k])/frames;mean_s[k]+=double(specular[k])/frames;}}
            const float ndc_x=(x+0.5f)/2-1,ndc_y=1-(y+0.5f)/2;const float P[3]{0.5f+3*ndc_x/8,0.5f+3*ndc_y/8,1};
            const float t=y==1?q(0.2f):0,seen=x<2?1.0f:0.0f;const auto front=terms(P,0,t);
            const float dif=seen*front.diffuse,tra=2*front.translucent,spe=seen*front.specular,base=x==0 && y==0?0.25f:0;
            const float want_d[3]{base+(dif+tra)*1,base+(dif+tra)*0.5f,base+(dif+tra)*0.25f},want_s[3]{base+spe*0.5f,base+spe,base+spe};
            for(int k=0;k<3;++k){const double ed=std::abs(mean_d[k]-want_d[k]),es=std::abs(mean_s[k]-want_s[k]);
                if(want_d[k]>0.01)cut_worst=std::max(cut_worst,ed/want_d[k]);if(want_s[k]>0.01)cut_worst=std::max(cut_worst,es/want_s[k]);
                if(ed>0.2*want_d[k]+1e-3 || es>0.2*want_s[k]+1e-3){std::printf("rt local lights PT near cut: pixel %u,%u channel %d diffuse %g (%g) specular %g (%g)\n",x,y,k,mean_d[k],want_d[k],mean_s[k],want_s[k]);
                    throw std::runtime_error("the PT level: a light's own visibility not the one applied");}}}
        std::printf("rt local lights PT: worst relative error of the mean over %u frames %.4f (exact rows), %.4f (the sampled row), %.4f (the near cut)\n",frames,pt_worst,pt_worst_sampled,cut_worst);}
    pass.Close();tlas.Close();cut_tlas.Close();
}

// I-0123 RR-a: Ray Reconstruction's guide pass on the hardware device. The view camera (ViewCamera) over the plane at view z 3, one
// pixel without a surface; GB0 the plane's normal tilted (R16G16B16A16_FLOAT, as the production's), GB1 gloss 0.2 (row 1: 0.6), GB2 an albedo through its sRGB view, GB3 sqrt
// F0 128 / 255: each pixel's diffuse albedo, specular albedo (rr_guides.hlsl's EnvBRDFApprox2, ported here) and normal with the
// roughness (2 / (2^(13 g) + 2))^¼ against the values computed here, within the targets' precision (R11G11B10: 1 / 32 relative,
// RGBA16F: 1e-3); the pixel without a surface the guide's sky values.
float Half(uint16_t h) {
    const uint32_t e=(h>>10)&0x1F,m=h&0x3FF;const float s=(h&0x8000)?-1.f:1.f;
    if(e==0)return s*std::ldexp(float(m),-24);if(e==31)return s*std::numeric_limits<float>::infinity();
    return s*std::ldexp(float(m|0x400),int(e)-25);}
std::array<float,3> EnvBrdfApprox2(const std::array<float,3>& f0,float alpha,float nv) {
    nv=std::abs(nv);const float x[4]{1,nv,nv*nv,nv*nv*nv},y[4]{1,alpha,alpha*alpha,alpha*alpha*alpha};
    // HLSL's mul(matrix, vector): row i of the matrix (as written, row-major) times the vector.
    const float m1[2][2]{{0.99044f,-1.28514f},{1.29678f,-0.755907f}},m3[2][2]{{0.0365463f,3.32707f},{9.0632f,-9.04756f}};
    const float m2[3][3]{{1,2.92338f,59.4188f},{20.3225f,-27.0302f,222.592f},{121.563f,626.13f,316.627f}};
    const float m4[3][3]{{1,3.59685f,-1.36772f},{9.04401f,-16.3174f,9.22949f},{5.56589f,19.7886f,-20.2123f}};
    const auto mul2=[](const float m[2][2],float a,float b,float ya,float yb){return (m[0][0]*a+m[0][1]*b)*ya+(m[1][0]*a+m[1][1]*b)*yb;};
    const auto mul3=[](const float m[3][3],float a,float b,float c,float ya,float yb,float yc){
        return (m[0][0]*a+m[0][1]*b+m[0][2]*c)*ya+(m[1][0]*a+m[1][1]*b+m[1][2]*c)*yb+(m[2][0]*a+m[2][1]*b+m[2][2]*c)*yc;};
    float bias=mul2(m1,x[0],x[1],y[0],y[1])/mul3(m2,x[0],x[1],x[3],y[0],y[1],y[3]);
    const float scale=mul2(m3,x[0],x[1],y[0],y[1])/mul3(m4,x[0],x[2],x[3],y[0],y[1],y[3]);
    bias*=std::clamp(f0[1]*50,0.f,1.f);
    return {f0[0]*std::max(0.f,scale)+std::max(0.f,bias),f0[1]*std::max(0.f,scale)+std::max(0.f,bias),f0[2]*std::max(0.f,scale)+std::max(0.f,bias)};
}
void RrGuidePass(DeviceQueues& gpu) {
    const auto camera=ViewCamera();const uint32_t width=camera.width,height=camera.height;
    const float n=camera.near_plane,f=camera.far_plane,a=f/(f-n),surface=a-a*n/3.0f;
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,4096,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used=0;
    const auto allocate=[&](uint64_t size){const uint64_t at=(used+255)&~uint64_t(255);used=at+size;if(used>4096)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;return r;};
    D3D12_HEAP_PROPERTIES heap_type{};heap_type.Type=D3D12_HEAP_TYPE_DEFAULT;
    const auto texture=[&](DXGI_FORMAT format,D3D12_RESOURCE_FLAGS flags,D3D12_RESOURCE_STATES state,const D3D12_CLEAR_VALUE* clear){D3D12_RESOURCE_DESC d{};
        d.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;d.Width=width;d.Height=height;d.DepthOrArraySize=d.MipLevels=1;d.Format=format;d.SampleDesc.Count=1;d.Flags=flags;
        Microsoft::WRL::ComPtr<ID3D12Resource> r;
        if(FAILED(gpu.device->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&d,state,clear,IID_PPV_ARGS(&r))))throw std::runtime_error("test texture");return r;};
    D3D12_CLEAR_VALUE depth_clear{};depth_clear.Format=DXGI_FORMAT_D32_FLOAT_S8X24_UINT;depth_clear.DepthStencil={1.0f,0};
    auto depth=texture(DXGI_FORMAT_R32G8X24_TYPELESS,D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL,D3D12_RESOURCE_STATE_DEPTH_WRITE,&depth_clear);
    // Step review L7: GB0 in the production format (scene_pass_internal.h: R16G16B16A16_FLOAT), its values exact in half floats.
    const DXGI_FORMAT gb_formats[4]{DXGI_FORMAT_R16G16B16A16_FLOAT,DXGI_FORMAT_R8G8B8A8_UNORM,DXGI_FORMAT_R8G8B8A8_UNORM_SRGB,DXGI_FORMAT_R8G8B8A8_UNORM};
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,4> gbuffer;
    for(uint32_t i=0;i<4;++i)gbuffer[i]=texture(gb_formats[i],D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,3> guides;
    for(uint32_t i=0;i<3;++i)guides[i]=texture(kRrGuideFormats[i],D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr);
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,3072,D3D12_RESOURCE_STATE_COPY_DEST);
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvs,rtvs;
    {D3D12_DESCRIPTOR_HEAP_DESC h{D3D12_DESCRIPTOR_HEAP_TYPE_DSV,1,D3D12_DESCRIPTOR_HEAP_FLAG_NONE,0};
        if(FAILED(gpu.device->CreateDescriptorHeap(&h,IID_PPV_ARGS(&dsvs))))throw std::runtime_error("test dsv heap");
        h={D3D12_DESCRIPTOR_HEAP_TYPE_RTV,7,D3D12_DESCRIPTOR_HEAP_FLAG_NONE,0};if(FAILED(gpu.device->CreateDescriptorHeap(&h,IID_PPV_ARGS(&rtvs))))throw std::runtime_error("test rtv heap");}
    const auto dsv=dsvs->GetCPUDescriptorHandleForHeapStart();
    {D3D12_DEPTH_STENCIL_VIEW_DESC d{};d.Format=DXGI_FORMAT_D32_FLOAT_S8X24_UINT;d.ViewDimension=D3D12_DSV_DIMENSION_TEXTURE2D;gpu.device->CreateDepthStencilView(depth.Get(),&d,dsv);}
    const auto rtv_step=gpu.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    const auto rtv=[&](uint32_t i){auto h=rtvs->GetCPUDescriptorHandleForHeapStart();h.ptr+=SIZE_T(i)*rtv_step;return h;};
    for(uint32_t i=0;i<4;++i)gpu.device->CreateRenderTargetView(gbuffer[i].Get(),nullptr,rtv(i));
    for(uint32_t i=0;i<3;++i)gpu.device->CreateRenderTargetView(guides[i].Get(),nullptr,rtv(4+i));
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),8)))throw std::runtime_error("test bindless heap");
    RtViewConstants v{};Require(RtViewCameraOf(camera,v),"the view's camera");
    RrGuidesConstants constants{};constants.right=v.right;constants.up=v.up;constants.forward=v.forward;constants.position=v.position;constants.jitter=v.jitter;
    constants.width=width;constants.height=height;
    uint32_t* const slots[5]{&constants.depth,&constants.gb0,&constants.gb1,&constants.gb2,&constants.gb3};
    for(uint32_t i=0;i<5;++i){*slots[i]=heap.Allocate(gpu.CompletedValue());
        D3D12_SHADER_RESOURCE_VIEW_DESC sv{i?gb_formats[i-1]:DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS,D3D12_SRV_DIMENSION_TEXTURE2D,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};
        sv.Texture2D.MipLevels=1;gpu.device->CreateShaderResourceView(i?gbuffer[i-1].Get():depth.Get(),&sv,heap.Cpu(*slots[i]));}
    RrGuides pass;
    if(gpu.diagnostics){D3D12_MESSAGE_ID ids[2]{D3D12_MESSAGE_ID_CLEARDEPTHSTENCILVIEW_MISMATCHINGCLEARVALUE,D3D12_MESSAGE_ID_CLEARRENDERTARGETVIEW_MISMATCHINGCLEARVALUE};
        D3D12_INFO_QUEUE_FILTER filter{};filter.DenyList.NumIDs=2;filter.DenyList.pIDList=ids;gpu.diagnostics->PushStorageFilter(&filter);}
    struct PopFilter {DeviceQueues& gpu;~PopFilter(){if(gpu.diagnostics)gpu.diagnostics->PopStorageFilter();}} const pop{gpu};
    const float half=128.0f/255;const float albedo[3]{0.5f,0.25f,0.1f};
    const float gb_values[4][4]{{0.5f,0.75f,0,1},{0.2f,0,0,0},{albedo[0],albedo[1],albedo[2],1},{half,half,half,1}};
    {auto recording=gpu.RecordIngress();auto* list=recording.List();
        const D3D12_RECT empty{3,3,4,4};
        list->ClearDepthStencilView(dsv,D3D12_CLEAR_FLAG_DEPTH,surface,0,0,nullptr);list->ClearDepthStencilView(dsv,D3D12_CLEAR_FLAG_DEPTH,1.0f,0,1,&empty);
        for(uint32_t i=0;i<4;++i)list->ClearRenderTargetView(rtv(i),gb_values[i],0,nullptr);
        const float rough[4]{0.6f,0,0,0};const D3D12_RECT row1{0,1,4,2};list->ClearRenderTargetView(rtv(1),rough,1,&row1);
        D3D12_RESOURCE_BARRIER b[5]{};for(auto& x:b)x.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        b[0].Transition={depth.Get(),0,D3D12_RESOURCE_STATE_DEPTH_WRITE,D3D12_RESOURCE_STATE_DEPTH_READ|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};
        for(uint32_t i=0;i<4;++i)b[1+i].Transition={gbuffer[i].Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};
        list->ResourceBarrier(5,b);
        const D3D12_VIEWPORT viewport{0,0,float(width),float(height),0,1};const D3D12_RECT scissor{0,0,LONG(width),LONG(height)};
        list->RSSetViewports(1,&viewport);list->RSSetScissorRects(1,&scissor);
        const D3D12_CPU_DESCRIPTOR_HANDLE targets[3]{rtv(4),rtv(5),rtv(6)};
        pass.Encode(gpu.device.Get(),list,heap,allocate,constants,targets);
        for(uint32_t i=0;i<3;++i){D3D12_RESOURCE_BARRIER t{};t.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
            t.Transition={guides[i].Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&t);
            D3D12_TEXTURE_COPY_LOCATION pic{},out{};pic.pResource=guides[i].Get();pic.Type=D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            out.pResource=readback.Get();out.Type=D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;out.PlacedFootprint={1024ull*i,{kRrGuideFormats[i],width,height,1,256}};
            list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);}
        b[0].Transition={depth.Get(),0,D3D12_RESOURCE_STATE_DEPTH_READ|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,D3D12_RESOURCE_STATE_DEPTH_WRITE};list->ResourceBarrier(1,b);
        (void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    std::vector<uint8_t> bytes(3072);{void* read{};const D3D12_RANGE range{0,3072};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(bytes.data(),read,bytes.size());const D3D12_RANGE none{0,0};readback->Unmap(0,&none);}
    pass.Close();
    const auto q=[](float x){return std::round(x*255)/255;};
    const auto srgb=[](float c){return c<=0.0031308f?12.92f*c:1.055f*std::pow(c,1/2.4f)-0.055f;};
    const auto linear=[](float c){return c<=0.04045f?c/12.92f:std::pow((c+0.055f)/1.055f,2.4f);};
    float raw[3]{0,0.5f,-1};const float length=std::sqrt(raw[0]*raw[0]+raw[1]*raw[1]+raw[2]*raw[2]);for(auto& c:raw)c/=length;
    const float fq=q(half)*q(half);double worst=0;
    const auto close=[&](float got,float want,double relative,double absolute,const char* what){const double e=std::abs(double(got)-want);
        if(e>absolute+relative*std::abs(want)){std::printf("rr guides: %s %g (%g)\n",what,got,want);throw std::runtime_error("the RR guides: a value off");}
        if(want!=0)worst=std::max(worst,e/std::abs(want));};
    for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){
        uint32_t ab{},sb{};std::memcpy(&ab,bytes.data()+256*y+4*x,4);std::memcpy(&sb,bytes.data()+1024+256*y+4*x,4);
        uint16_t nb[4]{};std::memcpy(nb,bytes.data()+2048+256*y+8*x,8);
        const auto got_albedo=R11G11B10(ab),got_specular=R11G11B10(sb);const float got_normal[4]{Half(nb[0]),Half(nb[1]),Half(nb[2]),Half(nb[3])};
        if(x==3 && y==3){Require(got_albedo[0]==0.5f && got_albedo[1]==0.5f && got_albedo[2]==0.5f && got_specular[0]==0 && got_specular[1]==0 && got_specular[2]==0 &&
            got_normal[0]==0 && got_normal[1]==0 && got_normal[2]==0 && got_normal[3]==0,"the pixel without a surface: the sky's guides");continue;}
        // The eye's ray through the pixel's centre (rt_view.hlsl's), the camera without a jitter.
        const float ndc_x=(x+0.5f)/2-1,ndc_y=1-(y+0.5f)/2;float eye[3]{ndc_x/v.forward[3],ndc_y/v.position[3],1};
        const float el=std::sqrt(eye[0]*eye[0]+eye[1]*eye[1]+eye[2]*eye[2]);for(auto& c:eye)c/=el;
        const float g=q(y==1?0.6f:0.2f),roughness=std::pow(2/(std::exp2(13*g)+2),0.25f);
        const auto want_specular=EnvBrdfApprox2({fq,fq,fq},roughness*roughness,-(raw[0]*eye[0]+raw[1]*eye[1]+raw[2]*eye[2]));
        for(int k=0;k<3;++k){close(got_albedo[k],linear(q(srgb(albedo[k]))),1.0/32,1e-3,"diffuse albedo");
            close(got_specular[k],want_specular[k],1.0/32,1e-3,"specular albedo");close(got_normal[k],raw[k],0,1e-3,"normal");}
        close(got_normal[3],roughness,0,1e-3,"roughness");}
    std::printf("rr guides: worst relative error %.4f\n",worst);
}

// I-0144 tranche 6's rest (`FogPass`, group A's step review C.1 and M1): fog_apply on the hardware device (RtReflections::EncodeFogApply, kind 13, its
// blend ONE and SRC_ALPHA onto a lit R16G16B16A16_FLOAT target) over synthetic inputs, against this file's mirror of the shader: FogPixel (the jitter
// undone, PixelSurface's distance, the far plane's at depth 1), the set from GB3.w (int(w * 255) on the bytes 0 to 3, exact in UNORM: rounding and
// truncation not told apart), the record's rows at 96 bytes a set and Col0 at 288 bytes a set (row 4), DS3's distance (horizontal) and height amounts under
// a camera pitched 35 degrees down, the slice law (RtFogSliceW), the volume's column (the unjittered uv) and FogClamp's half texel at both ends of each axis
// (a surface at 0.6 m, slice < 1, two past 1024 m, slice > 64; the columns past the outer texels' centres) on means linear in the column and the slice
// (trilinear filtering then gives the plane's value at the clamped continuous texel), the reference light from the sky's buffer, the albedo bound on both
// colours (set 3's). Two draws: the identity (kRtFogIdentity: J_d = J_h = J_ref) and the means (J = Col0 x mean.a + mean.rgb).
// Not exercised: the sky's ray (kRtFogSky off: no top level), the matter, the near medium, the uniform law, the diagnostic views, SetRow's fallback for
// a set at or past frame.sets, a density factor other than 1 (FogDense's power), the target's alpha (write mask RGB: not compared), positive height slopes
// past a few metres of drop (the view looks down), production's formats for the means (R16G16B16A16_FLOAT; R32 here) and the depth (D32S8 read as
// R32_FLOAT_X8X24; an R32_FLOAT texture here), the renderer's assembly of the fog's constants (SceneRenderer::RtFogConstants: filled by hand here).
void FogApplyPass(DeviceQueues& gpu) {
    constexpr float pitch_c=0.819152f,pitch_s=0.573576f;   // cos and sin of 35 degrees: forward (0, -s, c), up (0, c, s)
    SceneViewInput camera{};camera.serial=1;camera.camera_pose={1,0,0,0, 0,pitch_c,pitch_s,0, 0,-pitch_s,pitch_c,0, 1,5,-3,1};camera.vertical_fov=2*std::atan(0.5f);
    camera.near_plane=0.5f;camera.far_plane=2000;camera.width=camera.height=4;camera.jitter_x=0.25f;camera.jitter_y=-0.25f;
    RtViewConstants v{};Require(RtViewCameraOf(camera,v),"fog apply: the camera");
    constexpr uint32_t width=4,height=4,sets=4,fog_w=2,fog_h=2,slices=kRtFogSlices,far_pixel=10;
    const float near_plane=v.right[3],far_plane=v.up[3],a=far_plane/(far_plane-near_plane);
    // The pixels' view depths (metres; far_pixel at depth 1, its distance far x the ray's scale) and the stored depth d = a - a near / z (PixelSurface's inverse).
    const float depths[16]{0.6f,2.5f,6.f,12.f,25.f,40.f,70.f,110.f,160.f,230.f,0.f,330.f,450.f,800.f,1200.f,1500.f};
    float depth_values[16]{};for(uint32_t i=0;i<16;++i)depth_values[i]=i==far_pixel?1.f:a-a*near_plane/depths[i];
    const auto set_of=[](uint32_t x,uint32_t y){return (x+3*y+1)%sets;};   // the row matters (step review L2); the 0.6 m pixel (0, 0) and far_pixel (2, 2) have set 1
    // Each set's record (rows 1 to 4; rows 0 and 5 zero, Contrast zero) and Col0; set 3's two colours past the bound (rho 1.30 and 1.19 > 1). Set 1's
    // distance scale long (1 / 1500 m), so that the far pixel's distance amount is not capped (its height amount 0: below the eye), and its positive height slope
    // gives the 0.6 m pixel h about 0.02 (its distance amount 0, inside DistOffset): the slice's low clamp reaches the output there (the final review's H1). Sets 0 and 3
    // with a negative height slope: the view, which looks down, gives set 3 h > 0.05 at three of its four pixels (its HeightFogCol past the bound reaches the output).
    std::array<std::array<std::array<float,4>,6>,sets> fog{};std::array<std::array<float,3>,sets> col0{};
    for(uint32_t s=0;s<sets;++s){const float f=float(s);
        fog[s][1]={0.4f+0.1f*f,0.45f,0.5f-0.05f*f,0};if(s==3)fog[s][1][0]=1.2f;
        fog[s][2]={0.6f+0.1f*f,2.f+f,s==1?1.f/1500.f:1.f/(40.f+30.f*f),0};fog[s][3]={0.3f+0.1f*f,-2.f+f,(s==1 || s==2?0.02f:-0.05f),1.5f};fog[s][4]={0.3f,0.35f+0.05f*f,0.4f,0};
        if(s==3)fog[s][4][0]=1.1f;
        col0[s]={1.f+0.5f*f,0.9f+0.3f*f,0.7f+0.2f*f};}
    const std::array<float,3> sky{0.3f,0.35f,0.45f};const float bound=1.f;
    // The means, linear in the continuous texel (tx, ty, k): distance A (rgb) and S (a), height A and S; steep enough (0.04 a slice, 0.1 a row) that a half
    // slice and row 0's eighth of a texel past the clamp show.
    const auto mean_at=[](float tx,float ty,float k,bool height){const float g=0.05f*tx+0.1f*ty;
        return height?std::array<float,4>{0.1f+g+0.03f*k,0.12f+g+0.02f*k,0.2f+g+0.035f*k,0.25f+g+0.04f*k}
        :std::array<float,4>{0.2f+g+0.04f*k,0.15f+g+0.03f*k,0.1f+g+0.02f*k,0.5f+g+0.045f*k};};
    const float lit[4]{0.5f,0.25f,0.125f,1.f};
    // The uploads: the constants' blocks (Bind's), then the root buffers (sets, fogs, regions), then the textures' and the sky's sources.
    constexpr uint64_t upload_bytes=1<<20;
    auto upload=Committed(gpu,D3D12_HEAP_TYPE_UPLOAD,upload_bytes,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* mapped{};
    if(FAILED(upload->Map(0,nullptr,reinterpret_cast<void**>(&mapped))))throw std::runtime_error("test map");
    uint64_t used=0;
    const auto allocate=[&](uint64_t size){const uint64_t at=(used+511)&~uint64_t(511);used=at+size;if(used>upload_bytes)throw std::runtime_error("test upload");
        UploadArena::Range r;r.cpu=mapped+at;r.gpu=upload->GetGPUVirtualAddress()+at;r.bytes=size;return r;};
    const auto sets_block=allocate(288*sets),fogs_block=allocate(96*sets),regions_block=allocate(256);
    std::memset(sets_block.cpu,0,288*sets);std::memset(fogs_block.cpu,0,96*sets);std::memset(regions_block.cpu,0,256);
    for(uint32_t s=0;s<sets;++s){std::memcpy(sets_block.cpu+288*s+64,col0[s].data(),12);
        for(uint32_t r=0;r<6;++r)std::memcpy(fogs_block.cpu+96*s+16*r,fog[s][r].data(),16);}
    const auto depth_source=allocate(256*height),gb3_source=allocate(256*height),sky_source=allocate(16);
    for(uint32_t i=0;i<16;++i){std::memcpy(depth_source.cpu+256*(i/width)+4*(i%width),&depth_values[i],4);
        const uint8_t texel[4]{128,128,128,uint8_t(set_of(i%width,i/width))};std::memcpy(gb3_source.cpu+256*(i/width)+4*(i%width),texel,4);}
    {const float sky_words[4]{sky[0],sky[1],sky[2],0};std::memcpy(sky_source.cpu,sky_words,16);}
    constexpr uint64_t volume_slice=256*fog_h,volume_bytes=volume_slice*slices;
    const UploadArena::Range volume_sources[2]{allocate(volume_bytes),allocate(volume_bytes)};
    for(uint32_t m=0;m<2;++m)for(uint32_t k=0;k<slices;++k)
        for(uint32_t y=0;y<fog_h;++y)for(uint32_t x=0;x<fog_w;++x){const auto value=mean_at(float(x),float(y),float(k),m==1);std::memcpy(volume_sources[m].cpu+volume_slice*k+256*y+16*x,value.data(),16);}
    D3D12_HEAP_PROPERTIES heap_type{};heap_type.Type=D3D12_HEAP_TYPE_DEFAULT;
    const auto texture=[&](D3D12_RESOURCE_DIMENSION dimension,uint32_t w,uint32_t h,uint32_t d,DXGI_FORMAT format,D3D12_RESOURCE_FLAGS flags,D3D12_RESOURCE_STATES state,const D3D12_CLEAR_VALUE* clear){
        D3D12_RESOURCE_DESC desc{};desc.Dimension=dimension;desc.Width=w;desc.Height=h;desc.DepthOrArraySize=UINT16(d);desc.MipLevels=1;desc.Format=format;desc.SampleDesc.Count=1;desc.Flags=flags;
        Microsoft::WRL::ComPtr<ID3D12Resource> r;
        if(FAILED(gpu.device->CreateCommittedResource(&heap_type,D3D12_HEAP_FLAG_NONE,&desc,state,clear,IID_PPV_ARGS(&r))))throw std::runtime_error("test texture");return r;};
    constexpr auto tex2d=D3D12_RESOURCE_DIMENSION_TEXTURE2D;constexpr auto tex3d=D3D12_RESOURCE_DIMENSION_TEXTURE3D;
    auto depth=texture(tex2d,width,height,1,DXGI_FORMAT_R32_FLOAT,D3D12_RESOURCE_FLAG_NONE,D3D12_RESOURCE_STATE_COPY_DEST,nullptr);
    auto gb3=texture(tex2d,width,height,1,DXGI_FORMAT_R8G8B8A8_UNORM,D3D12_RESOURCE_FLAG_NONE,D3D12_RESOURCE_STATE_COPY_DEST,nullptr);
    Microsoft::WRL::ComPtr<ID3D12Resource> means[2];
    for(auto& m:means)m=texture(tex3d,fog_w,fog_h,slices,DXGI_FORMAT_R32G32B32A32_FLOAT,D3D12_RESOURCE_FLAG_NONE,D3D12_RESOURCE_STATE_COPY_DEST,nullptr);
    D3D12_CLEAR_VALUE lit_clear{};lit_clear.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;std::memcpy(lit_clear.Color,lit,sizeof lit);
    Microsoft::WRL::ComPtr<ID3D12Resource> targets[2];
    for(auto& t:targets)t=texture(tex2d,width,height,1,DXGI_FORMAT_R16G16B16A16_FLOAT,D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,D3D12_RESOURCE_STATE_RENDER_TARGET,&lit_clear);
    auto sky_buffer=Committed(gpu,D3D12_HEAP_TYPE_DEFAULT,256,D3D12_RESOURCE_STATE_COMMON,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);   // promoted to COPY_DEST by its copy
    auto readback=Committed(gpu,D3D12_HEAP_TYPE_READBACK,2048,D3D12_RESOURCE_STATE_COPY_DEST);
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvs;
    {D3D12_DESCRIPTOR_HEAP_DESC h{D3D12_DESCRIPTOR_HEAP_TYPE_RTV,2,D3D12_DESCRIPTOR_HEAP_FLAG_NONE,0};
        if(FAILED(gpu.device->CreateDescriptorHeap(&h,IID_PPV_ARGS(&rtvs))))throw std::runtime_error("test rtv heap");}
    const auto rtv_step=gpu.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    const auto rtv=[&](uint32_t i){auto h=rtvs->GetCPUDescriptorHandleForHeapStart();h.ptr+=SIZE_T(i)*rtv_step;return h;};
    for(uint32_t i=0;i<2;++i)gpu.device->CreateRenderTargetView(targets[i].Get(),nullptr,rtv(i));
    BindlessHeap heap;if(FAILED(heap.Open(gpu.device.Get(),16)))throw std::runtime_error("test bindless heap");
    RtReflectConstants constants{};constants.right=v.right;constants.up=v.up;constants.forward=v.forward;constants.position=v.position;constants.jitter=v.jitter;
    constants.width=width;constants.height=height;constants.sets=sets;
    constants.depth=heap.Allocate(gpu.CompletedValue());constants.gb3=heap.Allocate(gpu.CompletedValue());
    {D3D12_SHADER_RESOURCE_VIEW_DESC sv{DXGI_FORMAT_R32_FLOAT,D3D12_SRV_DIMENSION_TEXTURE2D,D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING};sv.Texture2D.MipLevels=1;
        gpu.device->CreateShaderResourceView(depth.Get(),&sv,heap.Cpu(constants.depth));
        sv.Format=DXGI_FORMAT_R8G8B8A8_UNORM;gpu.device->CreateShaderResourceView(gb3.Get(),&sv,heap.Cpu(constants.gb3));
        sv.Format=DXGI_FORMAT_R32G32B32A32_FLOAT;sv.ViewDimension=D3D12_SRV_DIMENSION_TEXTURE3D;sv.Texture3D={0,1,0.f};
        for(uint32_t m=0;m<2;++m){constants.fog_mean[2+m]=heap.Allocate(gpu.CompletedValue());gpu.device->CreateShaderResourceView(means[m].Get(),&sv,heap.Cpu(constants.fog_mean[2+m]));}}
    {constants.fog_misc[0]=heap.Allocate(gpu.CompletedValue());D3D12_UNORDERED_ACCESS_VIEW_DESC uv{};uv.Format=DXGI_FORMAT_R32_TYPELESS;uv.ViewDimension=D3D12_UAV_DIMENSION_BUFFER;
        uv.Buffer.NumElements=4;uv.Buffer.Flags=D3D12_BUFFER_UAV_FLAG_RAW;gpu.device->CreateUnorderedAccessView(sky_buffer.Get(),nullptr,&uv,heap.Cpu(constants.fog_misc[0]));}
    constants.fog_mean[0]=constants.fog_mean[1]=UINT32_MAX;constants.fog_dims={fog_w,fog_h,slices,0};constants.fog_misc[1]=kRtFogHistory;
    constants.fog_medium={0.f,bound,1.f,0.f};   // the density's factor 1 (FillRtReflectFrame's without a flag); no near medium
    RtReflections pass;
    {auto recording=gpu.RecordIngress();auto* list=recording.List();
        const auto copy_texture=[&](ID3D12Resource* to,const UploadArena::Range& from,DXGI_FORMAT format,uint32_t w,uint32_t h,uint32_t d,uint32_t pitch){
            D3D12_TEXTURE_COPY_LOCATION dst{},src{};dst.pResource=to;dst.Type=D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            src.pResource=upload.Get();src.Type=D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;src.PlacedFootprint={from.gpu-upload->GetGPUVirtualAddress(),{format,w,h,d,pitch}};
            list->CopyTextureRegion(&dst,0,0,0,&src,nullptr);};
        copy_texture(depth.Get(),depth_source,DXGI_FORMAT_R32_FLOAT,width,height,1,256);copy_texture(gb3.Get(),gb3_source,DXGI_FORMAT_R8G8B8A8_UNORM,width,height,1,256);
        for(uint32_t m=0;m<2;++m)copy_texture(means[m].Get(),volume_sources[m],DXGI_FORMAT_R32G32B32A32_FLOAT,fog_w,fog_h,slices,256);
        list->CopyBufferRegion(sky_buffer.Get(),0,upload.Get(),sky_source.gpu-upload->GetGPUVirtualAddress(),16);
        D3D12_RESOURCE_BARRIER b[5]{};for(auto& x:b)x.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        b[0].Transition={depth.Get(),0,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};
        b[1].Transition={gb3.Get(),0,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};
        for(uint32_t m=0;m<2;++m)b[2+m].Transition={means[m].Get(),0,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE};
        b[4].Transition={sky_buffer.Get(),0,D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_UNORDERED_ACCESS};
        list->ResourceBarrier(5,b);
        for(uint32_t i=0;i<2;++i)list->ClearRenderTargetView(rtv(i),lit,0,nullptr);
        const D3D12_VIEWPORT viewport{0,0,float(width),float(height),0,1};const D3D12_RECT scissor{0,0,LONG(width),LONG(height)};
        for(uint32_t i=0;i<2;++i){auto c=constants;c.fog_dims[3]=i==0?kRtFogIdentity:0;
            list->RSSetViewports(1,&viewport);list->RSSetScissorRects(1,&scissor);
            pass.EncodeFogApply(gpu.device.Get(),list,heap,allocate,0,0,0,0,regions_block.gpu,sets_block.gpu,fogs_block.gpu,c,rtv(i));}
        for(uint32_t i=0;i<2;++i){D3D12_RESOURCE_BARRIER t{};t.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
            t.Transition={targets[i].Get(),0,D3D12_RESOURCE_STATE_RENDER_TARGET,D3D12_RESOURCE_STATE_COPY_SOURCE};list->ResourceBarrier(1,&t);
            D3D12_TEXTURE_COPY_LOCATION pic{},out{};pic.pResource=targets[i].Get();pic.Type=D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            out.pResource=readback.Get();out.Type=D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;out.PlacedFootprint={1024ull*i,{DXGI_FORMAT_R16G16B16A16_FLOAT,width,height,1,256}};
            list->CopyTextureRegion(&out,0,0,0,&pic,nullptr);}
        (void)recording.Commit();}
    gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();
    std::vector<uint8_t> bytes(2048);{void* read{};const D3D12_RANGE range{0,2048};if(FAILED(readback->Map(0,&range,&read)))throw std::runtime_error("test readback");
        std::memcpy(bytes.data(),read,bytes.size());const D3D12_RANGE none{0,0};readback->Unmap(0,&none);}
    upload->Unmap(0,nullptr);pass.Close();
    // The mirror (rt_reflect.hlsl's FogPixel, FogEval at view 0 without the matter, the near medium or the uniform law; fog_apply's set and Col0).
    const auto saturate=[](float x){return x<0.f?0.f:x>1.f?1.f:x;};
    double worst=0,worst_share=0;uint32_t bounded=0,bounded_h=0;
    for(uint32_t i=0;i<2;++i)for(uint32_t p=0;p<16;++p){const uint32_t x=p%width,y=p/width,s=set_of(x,y);const bool identity=i==0;
        const float ndc_x=(float(x)+0.5f)*v.jitter[2]*2-1-v.jitter[0],ndc_y=1-(float(y)+0.5f)*v.jitter[3]*2-v.jitter[1];
        const float c[3]{ndc_x/v.forward[3],ndc_y/v.position[3],1};const float scale=std::sqrt(c[0]*c[0]+c[1]*c[1]+c[2]*c[2]);
        float eye[3];for(int k=0;k<3;++k)eye[k]=(c[0]*v.right[k]+c[1]*v.up[k]+c[2]*v.forward[k])/scale;
        const float d_stored=depth_values[p];const float r=d_stored>=1?far_plane*scale:a*near_plane/(a-d_stored)*scale;
        float at[3];for(int k=0;k<3;++k)at[k]=v.position[k]+eye[k]*r;
        const auto& f=fog[s];
        const float h=saturate(saturate((at[1]-v.position[1]+f[3][3]-f[3][1])*f[3][2])*f[3][0]);
        const float horizontal=std::sqrt((v.position[0]-at[0])*(v.position[0]-at[0])+(v.position[2]-at[2])*(v.position[2]-at[2]));
        const float d=saturate(f[2][0]-f[2][0]*std::exp2(-(horizontal-f[2][1])*f[2][2]));
        const float z=(at[0]-v.position[0])*v.forward[0]+(at[1]-v.position[1])*v.forward[1]+(at[2]-v.position[2])*v.forward[2];
        const float slice=float(slices)*RtFogSliceW(z);
        const float u=(ndc_x+1)*0.5f,w=(1-ndc_y)*0.5f;   // the volume's column (the unjittered uv), FogClamp's half texel on each axis
        const float tx=std::clamp(u*fog_w-0.5f,0.f,float(fog_w-1)),ty=std::clamp(w*fog_h-0.5f,0.f,float(fog_h-1)),t=std::clamp(slice-1.f,0.f,float(slices-1));
        const auto mean_d=mean_at(tx,ty,t,false),mean_h=mean_at(tx,ty,t,true);
        std::array<float,3> j_ref{},j_d{},j_h{};
        for(int k=0;k<3;++k){j_ref[k]=std::max(col0[s][k]*0.25f+sky[k],1e-6f);
            j_d[k]=identity?j_ref[k]:col0[s][k]*mean_d[3]+mean_d[k];j_h[k]=identity?j_ref[k]:col0[s][k]*mean_h[3]+mean_h[k];}
        const auto colour_d=RtFogLitColour({f[1][0],f[1][1],f[1][2]},j_d,j_ref,bound),colour_h=RtFogLitColour({f[4][0],f[4][1],f[4][2]},j_h,j_ref,bound);
        if(RtFogBoundMet(RtFogRhoOf({f[1][0],f[1][1],f[1][2]},col0[s],sky),bound))++bounded;
        if(RtFogBoundMet(RtFogRhoOf({f[4][0],f[4][1],f[4][2]},col0[s],sky),bound) && h>0.05f)++bounded_h;   // the height colour's bound reaches the output only where h > 0
        const auto want=RtFogBlend({lit[0],lit[1],lit[2]},RtFogOutput(d,h,colour_d,colour_h));
        uint16_t got_bits[4]{};std::memcpy(got_bits,bytes.data()+1024*i+256*y+8*x,8);
        for(int k=0;k<3;++k){const float got=Half(got_bits[k]);const double e=std::abs(double(got)-want[k]);
            // The tolerance: the R16 output's rounding at most 2^-11 (4.9e-4) relative; the filter's 8-bit weights up to slope / 256 an axis (up to 3.9e-4 on y, slope
            // 0.1; Col0 up to 2.5 on S): about 0.54 of 2e-4 + 1.5e-3 x the value (a paper model, the step reviews'). The run prints the measured share (0.58 on
            // build-6f5), above the model: what it leaves out is not measured (the blend's own roundings and the GPU's exp2 and log, unverified).
            const double tolerance=2e-4+1.5e-3*std::abs(want[k]);worst_share=std::max(worst_share,e/tolerance);
            if(e>tolerance){
                std::printf("fog apply: %s pixel %u channel %d: %g (%g; d %g, h %g, slice %g)\n",identity?"identity":"means",p,k,got,want[k],d,h,slice);
                throw std::runtime_error("fog apply: a pixel off the mirror");}
            if(want[k]!=0)worst=std::max(worst,e/std::abs(want[k]));}}
    Require(bounded==2*(16/sets) && bounded_h>=2*3,"fog apply: set 3's two colours meet the bound, its height amount above 0.05 at three pixels");
    std::printf("fog apply: 2 x 16 pixels within the mirror, worst relative error %.5f, worst share of the tolerance %.2f\n",worst,worst_share);
}

void Hardware() {
    DeviceQueues gpu;gpu.Open(false,true);
    if(!gpu.device5 || gpu.Capabilities().raytracing<D3D12_RAYTRACING_TIER_1_1){std::printf("rt scene: no DXR 1.1, skipped\n");gpu.Close();return;}
    // A storage-like buffer: slice 0 a quad (4 vertices of 16 bytes, 6 R16 indices), slice 1 a triangle (3 vertices of 12 bytes,
    // 3 R32 indices), slice 2 ineligible (5 indices).
    std::vector<uint8_t> bytes(512,0);
    const float quad[16]{0,0,0,0, 1,0,0,0, 1,1,0,0, 0,1,0,0};std::memcpy(bytes.data(),quad,sizeof quad);
    for(int v=0;v<4;++v){const int16_t uv[2]{int16_t(v==1 || v==2?2048:0),int16_t(v>=2?2048:0)};std::memcpy(bytes.data()+16*v+12,uv,4);}   // T3: UV16 = x, y
    const uint16_t quad_indices[6]{0,1,2,0,2,3};std::memcpy(bytes.data()+64,quad_indices,sizeof quad_indices);
    const float triangle[9]{0,0,1, 1,0,1, 0,1,1};std::memcpy(bytes.data()+128,triangle,sizeof triangle);
    const uint32_t triangle_indices[3]{0,1,2};std::memcpy(bytes.data()+176,triangle_indices,sizeof triangle_indices);
    std::vector<MeshSlice> slices(3);
    slices[0].vertex_offset=0;slices[0].vertex_count=4;slices[0].stride=16;slices[0].index_offset=64;slices[0].index_count=6;slices[0].index_width=2;
    slices[1].vertex_offset=128;slices[1].vertex_count=3;slices[1].stride=12;slices[1].index_offset=176;slices[1].index_count=3;slices[1].index_width=4;
    slices[2]=slices[0];slices[2].index_count=5;
    D3D12_RESOURCE_DESC desc{};desc.Dimension=D3D12_RESOURCE_DIMENSION_BUFFER;desc.Width=bytes.size();desc.Height=1;desc.DepthOrArraySize=desc.MipLevels=1;
    desc.SampleDesc.Count=1;desc.Layout=D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    const auto buffer=gpu.CreateStreamed(desc,D3D12_RESOURCE_STATE_COMMON,PlacedKind::Buffer);
    {auto staging=gpu.AllocateStaging(bytes.size(),4);std::memcpy(staging.cpu,bytes.data(),bytes.size());
        auto recording=gpu.RecordIngress();recording.List()->CopyBufferRegion(buffer.Get(),0,staging.resource,staging.offset,bytes.size());
        D3D12_RESOURCE_BARRIER barrier{};barrier.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        barrier.Transition={buffer.Get(),D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,D3D12_RESOURCE_STATE_COPY_DEST,
            static_cast<D3D12_RESOURCE_STATES>(D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER|D3D12_RESOURCE_STATE_INDEX_BUFFER|D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE)};
        recording.List()->ResourceBarrier(1,&barrier);recording.Keep(std::move(staging.lease));(void)recording.Commit();}
    RtBlasRegistry registry;
    const auto blas=registry.Build(gpu,buffer.Get(),slices);
    Require(blas && blas->geometries==3 && blas->skipped==1 && blas->triangles==3,"three geometries, one empty, three triangles");
    const auto settle=[&]{gpu.Complete(gpu.SubmitIngress());gpu.CollectCompleted();};
    settle();
    Require(blas->state.load()==RtModelBlas::State::built,"built once its list completed");
    Require(registry.Advance(gpu)==1 && blas->state.load()==RtModelBlas::State::compacting,"its compaction recorded");
    settle();
    Require(blas->state.load()==RtModelBlas::State::ready && blas->compacted_bytes>0 && blas->compacted_bytes<=blas->built_bytes,"ready, compacted");
    Require(registry.Advance(gpu)==1,"the ready model leaves the pending list");
    const auto c=registry.Counters();
    Require(c.models==1 && c.geometries==3 && c.skipped==1 && c.triangles==3 && c.ready==1 && c.pending==0 && c.compacted_bytes==blas->compacted_bytes,"counters");
    Require(c.slots_free==RtBlasRegistry::kPostbuildSlots,"its postbuild slot given back");
    Require(c.live_models==1 && c.live_placed_bytes==RtPlaced(blas->compacted_bytes),"alive: one model, its compacted structure placed");
    const auto placed_before=gpu.StreamedMemory().placed_live_bytes;
    std::printf("rt scene: built %llu bytes, compacted %llu bytes\n",static_cast<unsigned long long>(blas->built_bytes),static_cast<unsigned long long>(blas->compacted_bytes));
    // Step review L4: two builds in one submission (the sizes buffer enters the second list in UNORDERED_ACCESS), the second
    // model destroyed before that submission (a storage retired early: its lists keep what they write, its slot comes back).
    {auto second=registry.Build(gpu,buffer.Get(),slices);auto third=registry.Build(gpu,buffer.Get(),slices);
        Require(second && third && registry.Counters().slots_free==RtBlasRegistry::kPostbuildSlots-2,"two slots taken");
        third.reset();settle();
        Require(second->state.load()==RtModelBlas::State::built,"the second built");
        Require(registry.Advance(gpu)==1 && second->state.load()==RtModelBlas::State::compacting,"the second compacting, the destroyed one's slot back");
        settle();(void)registry.Advance(gpu);
        const auto d=registry.Counters();
        Require(second->state.load()==RtModelBlas::State::ready && d.models==3 && d.ready==2 && d.failed==0 && d.pending==0 && d.slots_free==RtBlasRegistry::kPostbuildSlots,"both slots back");
        Require(d.live_models==2 && second->Structure(),"alive: two models (the destroyed one not counted)");}
    // T0 final review L9: the structures of models gone are released (their placed bytes back once their lists completed).
    settle();
    Require(registry.Counters().live_models==1 && gpu.StreamedMemory().placed_live_bytes==placed_before,"the gone models' placed bytes released");
    Tlas(gpu,blas,registry,buffer.Get(),slices);settle();(void)registry.Advance(gpu);settle();(void)registry.Advance(gpu);
    Skinned(gpu);settle();
    Wind(gpu);settle();   // T6
    SkinnedFrames(gpu);settle();   // I-0143 tranche 3
    Displaced(gpu);settle();   // I-0149 T8v: the worms' displacement
    Materials(gpu,blas,buffer.Get());settle();EmissionOnly(gpu,blas,buffer.Get());settle();EmissiveBlend(gpu,blas,buffer.Get());settle();
    Rock(gpu,blas,buffer.Get());settle();Interior(gpu,blas,buffer.Get());settle();   // I-0143 tranche 3
    Flow(gpu,blas,buffer.Get());settle();FlowTraced(gpu,blas,buffer.Get());settle();   // I-0144 12.1 suite 12
    EyeTraced(gpu,blas,buffer.Get());settle();   // I-0149 « Next » 7 (T8v)
    PulseAndRim(gpu,blas,buffer.Get());settle();   // I-0143 tranche 4
    View(gpu,blas);settle();
    SunShadow(gpu,blas);settle();   // R5
    LocalLights(gpu,blas);settle();   // I-0122 R4a, R4b
    RrGuidePass(gpu);settle();   // I-0123 RR-a
    FogApplyPass(gpu);settle();   // I-0144 tranche 6's rest: fog_apply on the device
    std::printf("rt scene: debug layer %s\n",gpu.DebugLayerActive()?"active":"absent (no validation)");
    Require(DebugMessages(gpu)==0,"no debug-layer warning or error");
    registry.Close();gpu.Drain();gpu.CollectCompleted();gpu.Close();
}
// I-0144 tranche 1: RtAoConstants word for word rt_ao.hlsl's Ao (its size and the offsets the programmes read past the camera),
// the local lights' term slot none by default, and rt-ao.txt's parser: the defaults, the values taken in their places, a value out
// of its range, not finite, not whole or not a number keeping its default, a long token, the text past the bound ignored.
void OcclusionSettings() {
    static_assert(offsetof(RtAoConstants,width)==80 && offsetof(RtAoConstants,history)==100 &&
        offsetof(RtAoConstants,rays)==112 && offsetof(RtAoConstants,mode)==120 && offsetof(RtAoConstants,offset)==128 &&
        offsetof(RtAoConstants,radius)==144 && offsetof(RtAoConstants,fine_sample)==168 && offsetof(RtAoConstants,fade_range)==196 && offsetof(RtAoConstants,fine_pixel)==200 &&
        offsetof(RtAoConstants,current_to_previous)==224 && sizeof(RtAoConstants)==288);
    static_assert(offsetof(RtLightsConstants,ao)==104 && offsetof(RtLightsConstants,traced)==116 && sizeof(RtLightsConstants)==144);
    static_assert(offsetof(RtReflectConstants,sky_diffuse)==176 && offsetof(RtReflectConstants,sun)==192 && sizeof(RtReflectConstants)==1120 && offsetof(RtReflectConstants,water_surface)==1104);   // I-0149 T8s: 1104 became 1120 (water_surface, after caustic_local: s, alpha0, the scroll tail, the flags). I-0149 T8b step 4 Part B: 1024 became 1104 (the local family's places, caustic_local). I-0149 T8b step 3: 928 became 1024 (the caustics' maps' rows). I-0149 T7: 880 became 896 (fog_path, before path). I-0149 T5: 864 became 880 (effects, before path). I-0149 T1: 832 became 864 (path). I-0144 5c.3: 704 became 832 (veil, veil_col0, veil_fog). I-0144 tranche 5m: 608 became 704 (fog_matter, fog_noise, fog_wind). I-0144 tranche 2: the sky's diffuse scale's place (rt_reflect.hlsl's Reflect::sky_diffuse); tranche 5: the fog's rows after `ser` (432 became 592, 608 with 5b.2's fog_ratio)
    static_assert(RtReflectConstants{}.sky_diffuse[0]==1.f && RtReflectConstants{}.sky_diffuse[1]==0.f && RtReflectConstants{}.sky_diffuse[2]==0.f && RtReflectConstants{}.sky_diffuse[3]==0.f);   // I-0144 tranche 2: the default scale 1, the other three components 0
    // Round 2: the cast bit beside `traced`'s 1 and 2; the reflections' two new mode bits (24, 25) apart from every other.
    static_assert(kRtLightsCast==4 && (kRtLightsCast&3u)==0 && kRtReflectLocalCast==16777216u && kRtReflectSpecHorizon==33554432u);
    static_assert(kRtLightNoAdded==0x400 && (kRtLightNoAdded&(0xFFu|kRtLightShadowed|kRtLightPhysical))==0);   // I-0144 « Next » 4b: beside the kind's flags, under its bit 16
    // D-0318's final review H1: the split's bit apart from the cast bit and `traced`'s 1 and 2 (bits 16 to 64 retired 2026-11-29, unused; 8 kRtLightsCastSphere since 2026-12-11); the reflections' at bit 28.
    static_assert(kRtLightsAddedSplit==128 && (kRtLightsAddedSplit&(kRtLightsCast|3u))==0 && kRtReflectAddedSplit==268435456u);
    static_assert(kRtLightsCastSphere==8 && (kRtLightsCastSphere&(kRtLightsCast|kRtLightsAddedSplit|kRtLightsCastMostMask|3u))==0);   // I-0144 RESULT-18's test tool's bit
    {constexpr uint32_t others[]{kRtReflectTraced,kRtReflectPt,kRtReflectSun,kRtReflectSkyWitness,kRtReflectGiNoAmbient,kRtReflectGiNoLocal,kRtReflectCache,
            kRtReflectCacheClear,kRtReflectGiNoSky,kRtReflectCacheWitness,kRtReflectGiMean,kRtReflectGiMeanRestart,kRtReflectGiNoGlossy,kRtReflectPathNoCache,
            kRtReflectLightGrid,kRtReflectRoulette,kRtReflectEmissiveX4,kRtReflectEmissiveX16,kRtReflectHitNoFill,kRtReflectHitNoSun,kRtReflectHitSunMask,
            kRtReflectHitLightmapMask,kRtReflectLocalCast,kRtReflectSpecHorizon,kRtReflectGiSkipAlpha,kRtReflectHitWitness,kRtReflectAddedSplit,
            kRtReflectBounceLean,kRtReflectSpecularLean,kRtReflectGiMeanOut,kRtReflectProbeInside,kRtReflectNrdFlatNear};   // I-0149 T3's 2 and 32; the last three bits
        uint32_t all=0;bool apart=true;for(const uint32_t b:others){apart=apart && !(all&b);all|=b;}
        Require(apart,"reflection mode bits apart (round 2's 24 and 25, 4b's 28, 5e's 26 and 27, T3's 2 and 32 among them)");
        Require(all==0xFFFFFFFFu,"reflection mode bits: every one of the 32 named in the list (I-0149 T3's third step review's L4)");}
    Require(RtLightsConstants{}.ao==kRtAoNone && RtAoConstants{}.history==kRtAoNone && RtAoConstants{}.fine_pixel==1.f &&
        RtAoConstants{}.mode==(kRtAoFine|kRtAoTraced),"occlusion: the none slots and the mode by default");
    const auto defaults=[](const RtAoSettings& s){return s.radius==0.6f && s.radius_share==0.25f && s.strength==1.f && s.power==1.f && s.rays==2 && s.frames==24 &&
        s.step==1 && s.fine_sample==1.5f && s.fine_scale==1.2f && s.fine_offset==0.f && s.fine_base==10.f && s.fine_min==0.2f && s.fine_max==2.f &&
        s.fade_start==100.f && s.fade_range==200.f;};
    {RtAoSettings s{};Require(RtAoSettingsOf("",s)==0 && defaults(s),"occlusion settings: empty");}
    {RtAoSettings s{};Require(RtAoSettingsOf("  \r\n\t ",s)==0 && defaults(s),"occlusion settings: blanks");}
    {RtAoSettings s{};const auto n=RtAoSettingsOf("1.5 0.5 2 3 8 64 4 0 0.5 -1 50 1 4 10 20\r\n",s);
        Require(n==15 && s.radius==1.5f && s.radius_share==0.5f && s.strength==2.f && s.power==3.f && s.rays==8 && s.frames==64 && s.step==4 &&
            s.fine_sample==0.f && s.fine_scale==0.5f && s.fine_offset==-1.f && s.fine_base==50.f && s.fine_min==1.f && s.fine_max==4.f &&
            s.fade_start==10.f && s.fade_range==20.f,"occlusion settings: fifteen values");}
    {RtAoSettings s{};Require(RtAoSettingsOf("0.8 0.3",s)==2 && s.radius==0.8f && s.radius_share==0.3f && s.rays==2 && s.fade_range==200.f,"occlusion settings: two values");}
    {RtAoSettings s{};Require(RtAoSettingsOf("x 2 nan inf 9 0 2.5 17",s)==0 && defaults(s),"occlusion settings: garbage, out of range, not whole");}
    {RtAoSettings s{};Require(RtAoSettingsOf("-1 0.4 1e9 0.5 0",s)==3 && s.radius==0.6f && s.radius_share==0.4f && s.strength==1.f && s.power==0.5f && s.rays==0,
        "occlusion settings: a refused value keeps its place");}
    {RtAoSettings s{};Require(RtAoSettingsOf("1.0abc 0.3",s)==1 && s.radius==0.6f && s.radius_share==0.3f,"occlusion settings: a partly numeric token");}
    {RtAoSettings s{};const std::string long_token(64,'1');Require(RtAoSettingsOf(long_token+" 0.3",s)==1 && s.radius==0.6f && s.radius_share==0.3f,"occlusion settings: a long token");}
    {RtAoSettings s{};std::string text(kRtAoSettingsBytes,' ');text+="0.9";Require(RtAoSettingsOf(text,s)==0 && s.radius==0.6f,"occlusion settings: past the bound");}
    {const std::string with_nul=std::string("0.9")+std::string(1,'\0')+" 0.3";RtAoSettings s{};
        Require(RtAoSettingsOf(with_nul,s)==1 && s.radius==0.6f && s.radius_share==0.3f,"occlusion settings: an embedded NUL");}
    {RtAoSettings s{};RtAoSettingsOf("0.8 0.3 1 1 4 12 2",s);RtAoConstants c{};c.seed=7;RtAoApply(s,c);
        Require(c.radius==0.8f && c.rays==4 && c.frames==12 && c.step==2.f && c.reject==0.1f && c.seed==7 && c.fine_sample==1.5f,"occlusion settings applied");}
    // Part C: the given marks (a refused value unmarked), then the area's record where the file gave nothing, the file's value kept
    // where it gave one, a record not finite refused whole.
    {RtAoSettings s{};RtAoSettingsOf("-1 0.4 x 1 2 3 1 2.5",s);
        Require(s.given==((1u<<1)|(1u<<3)|(1u<<4)|(1u<<5)|(1u<<6)|kRtAoGivenFineSample),"occlusion settings: given marks");}
    const RtAoRecord record{3.f,1.5f,0.5f,12.f,0.3f,2.5f,150.f,250.f,0.8f};
    {RtAoSettings s{};Require(RtAoFromRecord(record,s)==RtAoRecordUse::Taken && s.fine_sample==3.f && std::fabs(s.fine_scale-1.2f)<1e-6f && std::fabs(s.fine_offset-0.6f)<1e-6f &&
        s.fine_base==12.f && s.fine_min==0.3f && s.fine_max==2.5f && s.fade_start==150.f && s.fade_range==250.f && s.radius==0.6f,"occlusion record: every fine value");}
    {RtAoSettings s{};RtAoSettingsOf("0.6 0.25 1 1 2 24 1 2 0.9",s);
        Require(RtAoFromRecord(record,s)==RtAoRecordUse::Taken && s.fine_sample==2.f && s.fine_scale==0.9f && std::fabs(s.fine_offset-0.6f)<1e-6f && s.fine_base==12.f,"occlusion record: the file wins");}
    {RtAoSettings s{};auto bad=record;bad.fade_range=std::numeric_limits<float>::infinity();
        Require((RtAoFromRecord(bad,s)==RtAoRecordUse::Refused) && s.fine_sample==1.5f && s.fade_range==200.f,"occlusion record: not finite, the defaults");}
    {RtAoSettings s{};auto bad=record;bad.strength=std::numeric_limits<float>::quiet_NaN();
        Require((RtAoFromRecord(bad,s)==RtAoRecordUse::Refused) && s.fine_scale==1.2f,"occlusion record: a NaN strength");}
    // The third step review's M1: each refused, the defaults kept (the caller counts the refusal as a miss).
    const auto refused=[&](RtAoRecord bad,const char* what){RtAoSettings s{};const RtAoSettings before=s;
        Require((RtAoFromRecord(bad,s)==RtAoRecordUse::Refused) && std::memcmp(&s,&before,sizeof s)==0,what);};
    {auto bad=record;bad.strength=3e38f;refused(bad,"occlusion record: a huge finite g (overflowing products)");}
    {auto bad=record;bad.kernel_min=3.f;bad.kernel_max=1.f;refused(bad,"occlusion record: Min above Max");}
    {auto bad=record;bad.sample_offset=40.f;refused(bad,"occlusion record: Sample Offset out of range");}
    {auto bad=record;bad.scale=4.f;bad.strength=2.f;refused(bad,"occlusion record: g x Scale out of range");}
    {RtAoSettings s{};RtAoSettingsOf("0.6 0.25 1 1 2 24 1 1.5 1.2 0 10 x 0.25",s);/* Min not given (x), Max 0.25 */auto bad=record;bad.kernel_min=0.3f;
        Require((RtAoFromRecord(bad,s)==RtAoRecordUse::Refused) && s.fine_min==0.2f && s.fine_max==0.25f,"occlusion record: its Min above the file's Max");}
    // The fourth step review's L1: the file's inverted pair refused (both at their defaults, unmarked); the record's own pair neither
    // used nor checked where the file gave both; the file's Min above the record's Max refused (the mirror of the test above).
    {RtAoSettings s{};const uint32_t taken=RtAoSettingsOf("0.6 0.25 1 1 2 24 1 1.5 1.2 0 10 3 1",s);
        Require(taken==11 && s.fine_min==0.2f && s.fine_max==2.f && !(s.given&(kRtAoGivenFineMin|kRtAoGivenFineMax)),"occlusion settings: an inverted pair refused");}
    {RtAoSettings s{};RtAoSettingsOf("0.6 0.25 1 1 2 24 1 x x x x 0.2 0.25",s);auto own=record;own.kernel_min=3.f;own.kernel_max=1.f;
        Require(RtAoFromRecord(own,s)==RtAoRecordUse::Taken && s.fine_min==0.2f && s.fine_max==0.25f && s.fine_sample==3.f && s.fine_base==12.f,"occlusion record: its own inverted pair unused under the file's");}
    {RtAoSettings s{};RtAoSettingsOf("0.6 0.25 1 1 2 24 1 x x x x 1.5",s);auto low=record;low.kernel_max=1.f;
        Require((RtAoFromRecord(low,s)==RtAoRecordUse::Refused) && s.fine_min==1.5f && s.fine_max==2.f && s.fine_sample==1.5f,"occlusion record: the file's Min above the record's Max");}
    // The final review's L6: one value of the pair given, inverted against the other's default: refused, unmarked, its default kept.
    {RtAoSettings s{};const uint32_t taken=RtAoSettingsOf("0.6 0.25 1 1 2 24 1 x x x x 3",s);
        Require(taken==7 && s.fine_min==0.2f && s.fine_max==2.f && !(s.given&kRtAoGivenFineMin),"occlusion settings: Min alone above the default Max refused");}
    {RtAoSettings s{};const uint32_t taken=RtAoSettingsOf("0.6 0.25 1 1 2 24 1 x x x x x 0.1",s);
        Require(taken==7 && s.fine_min==0.2f && s.fine_max==2.f && !(s.given&kRtAoGivenFineMax),"occlusion settings: Max alone below the default Min refused");}
    // The final review's M1: g 0 or below is the original's "no SSAO": off, not refused; the fine term off, every other field untouched;
    // the file's fine_sample wins.
    for(const float g:{0.f,-0.8f}){RtAoSettings s{};auto off=record;off.strength=g;RtAoSettings expected=s;expected.fine_sample=0.f;
        Require(RtAoFromRecord(off,s)==RtAoRecordUse::Off && std::memcmp(&s,&expected,sizeof s)==0,"occlusion record: g <= 0 off, the fine term off");}
    {RtAoSettings s{};RtAoSettingsOf("0.6 0.25 1 1 2 24 1 2.5",s);auto off=record;off.strength=0.f;
        Require(RtAoFromRecord(off,s)==RtAoRecordUse::Off && s.fine_sample==2.5f && s.fine_scale==1.2f,"occlusion record: off, the file's fine_sample wins");}
    // The fourth step review's L2: the other refusals of kRtAoRanges.
    {auto bad=record;bad.offset=-4.f;refused(bad,"occlusion record: (Offset - 1) g + 1 out of [-2, 2]");}
    {auto bad=record;bad.base=200.f;refused(bad,"occlusion record: Base out of range");}
    {auto bad=record;bad.fade_range=0.f;refused(bad,"occlusion record: DepthFadeRange 0");}
    {auto bad=record;bad.fade_start=-1.f;refused(bad,"occlusion record: a negative DepthFadeStart");}
    // A large finite g is not itself out of any range (the table bounds the derived values, g only finite and positive): with Scale
    // 0 (g x Scale exactly 0, inside Scale's [0, 4]) and Offset 1 ((Offset - 1) g + 1 exactly 1) the record is accepted.
    {RtAoSettings s{};auto big=record;big.strength=3e38f;big.scale=0.f;big.offset=1.f;
        Require(RtAoFromRecord(big,s)==RtAoRecordUse::Taken && s.fine_scale==0.f && s.fine_offset==1.f && s.fine_base==12.f,"occlusion record: a large g whose products are in range");}
}
// I-0144 tranche 5 (DESIGN §9, step 5a.1; CPU, no device): RtReflectConstants' fog rows (the layout rt_reflect.hlsl's Reflect repeats), rt_fog.h's
// mirror: the volume's dimensions and slices, the phase, both laws, the colours, the height term, the solve over the slices (a constant light, the
// half-lit case), and the identity: the application's arithmetic with the reference light on 1,000 triples equals a transcription of RtForwardFog
// with the Contrast words (rows 1.w and 4.w) zero.
void Fog() {
    static_assert(offsetof(RtReflectConstants,fog)==432 && offsetof(RtReflectConstants,fog_mean)==448 && offsetof(RtReflectConstants,fog_dims)==464 &&
        offsetof(RtReflectConstants,fog_misc)==480 && offsetof(RtReflectConstants,fog_slices)==496 && offsetof(RtReflectConstants,fog_medium)==512 &&
        offsetof(RtReflectConstants,fog_previous)==528 && offsetof(RtReflectConstants,fog_ratio)==592 &&
        offsetof(RtReflectConstants,fog_matter)==608 && offsetof(RtReflectConstants,fog_noise)==624 && offsetof(RtReflectConstants,fog_wind)==640 && sizeof(RtReflectConstants)==1120);   // T8s: 1104 became 1120 (water_surface). 5b.2: fog_ratio after fog_previous; 5m: the matter's rows after it (608 became 704); I-0144 5c.3: the veil's rows after fog_wind (704 became 832)
    static_assert(offsetof(RtReflectConstants,veil)==704 && offsetof(RtReflectConstants,veil_col0)==720 && offsetof(RtReflectConstants,veil_fog)==736 && sizeof(RtReflectConstants::veil_fog)==96 &&
        RtReflectConstants{}.veil[0]==0 && RtReflectConstants{}.veil[1]==0 && RtReflectConstants{}.veil_col0[0]==0.f && RtReflectConstants{}.veil_fog[23]==0.f);   // I-0144 5c.3: the veil's record rows (rt_reflect.hlsl's veil, veil_col0, veil_fog), zero by default
    static_assert(offsetof(RtReflectConstants,sky_diffuse)==176 && offsetof(RtReflectConstants,sun)==192 && offsetof(RtReflectConstants,background)==416 && RtReflectConstants{}.background[3]==0.f);   // the rows before the fog's unmoved (background: I-0144 RESULT-29, RESULT-31's fill, w 1 only on a frame its pass drew, in the place of I-0132 R11b's ser slots, removed by I-0149 tranche 10)
    static_assert(offsetof(RtReflectConstants,path)==864 && sizeof(RtReflectConstants::path)==32 && RtReflectConstants{}.path[0][3]==0 && RtReflectConstants{}.path[1][2]==0);   // I-0149 T1: the integrator's rows (rt_reflect.hlsl's path[2]) after the veil's, zero by default; T5: after `effects`
    static_assert(offsetof(RtReflectConstants,effects)==832 && RtReflectConstants{}.effects[0]==0 && RtReflectConstants{}.effects[3]==0);   // I-0149 T5: the effect cards' slots (rt_reflect.hlsl's effects, every build's), zero by default (no card read)
    static_assert(RtReflectConstants{}.fog_matter[3]==0 && RtReflectConstants{}.fog_noise[0]==0 && RtReflectConstants{}.fog_noise[1]==0 && RtReflectConstants{}.fog_noise[2]==0 && RtReflectConstants{}.fog_noise[3]==0 && RtReflectConstants{}.fog_ratio[3]==0 && RtReflectConstants{}.fog_wind[3]==0.f && RtReflectConstants{}.fog_wind[15]==0.f);   // I-0144 tranche 5m: the matter's rows zero by default; 12.1, D-0339 F5: the dust's two slots of fog_noise too
    static_assert(kRtFogNoise==0x1000 && kRtFogGround==0x2000 && kRtFogSelfShadow==0x4000 && kRtFogNoiseStrong==0x8000 &&
        ((kRtFogNoise|kRtFogGround|kRtFogSelfShadow|kRtFogNoiseStrong)&(kRtFogReset|kRtFogUniform|kRtFogIdentity|kRtFogNoCull|kRtFogLocal|kRtFogLocalUnshadowed|kRtFogSky|kRtFogViewMask))==0);   // 5m: the matter's bits clear of every other mode bit and of the view's nibble
    static_assert(RtReflectConstants{}.fog_dims[3]==0 && RtReflectConstants{}.fog[0]==0 && RtReflectConstants{}.fog_slices[0]==0.f && RtReflectConstants{}.fog_previous[15]==0.f && RtReflectConstants{}.fog_ratio[3]==0);   // zero by default (the fog's four programmes, fog_light, fog_sky, fog_solve and fog_apply, read them)
    static_assert(kRtFogReset==2 && kRtFogUniform==4 && kRtFogIdentity==8 && kRtFogNoCull==16 && kRtFogLocal==32 && kRtFogLocalUnshadowed==64 && kRtFogSky==0x80 && kRtFogRatioHistory==8 && kRtFogSlices==64 && kRtFogHistory==16 && kRtFogSalt==0x7000);
    const auto close=[](float a,float b,float tolerance){return std::fabs(a-b)<=tolerance;};
    // The volume's dimensions (§3).
    {const auto d=RtFogDimsOf(1920,1080);Require(d.width==160 && d.height==96 && d.depth==64,"fog: 1920x1080 gives 160 x 96 x 64");}
    {const auto d=RtFogDimsOf(960,540);Require(d.width==80 && d.height==48,"fog: 960x540 gives 80 x 48");}
    {const auto d=RtFogDimsOf(2560,1440);Require(d.width==216 && d.height==120,"fog: 2560x1440 gives 216 x 120");}
    {const auto d=RtFogDimsOf(3840,2160);Require(d.width==256 && d.height==144,"fog: 3840x2160 gives 256 x 144 (the upper ends)");}
    {const auto d=RtFogDimsOf(320,200);Require(d.width==64 && d.height==32,"fog: a small extent clamped to 64 x 32");}
    // The slices (§3): z(0) 0.5, z(1) 0.899, z(32) 64.01, z(48) 260.4, z(64) 1024, and SliceW its inverse.
    Require(close(RtFogSliceZ(0),0.5f,1e-4f) && close(RtFogSliceZ(1),0.899f,2e-3f) && close(RtFogSliceZ(32),64.01f,0.02f) && close(RtFogSliceZ(48),260.4f,0.1f) &&
        close(RtFogSliceZ(64),1024.f,0.01f),"fog: the slices' view depths");
    for(uint32_t k=0;k<=kRtFogSlices;++k)Require(close(RtFogSliceW(RtFogSliceZ(float(k))),float(k)/64.f,1e-5f),"fog: SliceW(z(k)) = k / 64");
    Require(close(RtFogSliceW(0.5f),0.f,1e-6f) && close(RtFogSliceW(1024.f),1.f,1e-6f),"fog: SliceW 0 at the near, 1 at the far");
    // The sequence and the phase (§2): Halton's first terms, Phi's three values and its mean over 4,096 uniform directions.
    Require(RtFogHalton(1,2)==0.5f && RtFogHalton(2,2)==0.25f && RtFogHalton(3,2)==0.75f && close(RtFogHalton(1,3),1.f/3.f,1e-6f) && close(RtFogHalton(4,3),1.f/3.f+1.f/9.f,1e-6f) && RtFogHalton(0,5)==0.f,"fog: Halton");
    Require(close(RtFogPhase(kRtFogG,1.f),1.875f,1e-5f) && close(RtFogPhase(kRtFogG,-1.f),0.5556f,1e-4f) && close(RtFogPhase(kRtFogG,0.f),0.9052f,1e-4f) && close(RtFogPhase(0.f,0.3f),1.f,1e-6f),"fog: the phase's values");
    {double sum=0;constexpr int directions=4096;for(int i=0;i<directions;++i)sum+=RtFogPhase(kRtFogG,1.f-(2.f*float(i)+1.f)/float(directions));
        Require(std::fabs(sum/directions-1.0)<0.01,"fog: the phase's mean over the sphere is 1");}
    // I-0149 T7 (DESIGN-T7 §6, lane A's side): kRtFogPathMedium fog_dims.w's free value 1, fog_path's row (848, before the integrator's) zero by default, the phase's floor (the shader's FogPhase:
    // g 1, c 1 gives 0, not 0 / 0), and the paths' volumes' cell rules (RtFogPathMediumCellOf, fog_solve_medium's writes).
    static_assert(kRtFogPathMedium==1u && offsetof(RtReflectConstants,fog_path)==848 && RtReflectConstants{}.fog_path[0]==0 && RtReflectConstants{}.fog_path[2]==0 && RtReflectConstants{}.fog_path[3]==0);
    Require(RtFogPhase(1.f,1.f)==0.f && std::isfinite(RtFogPhase(1.f,1.f)) && close(RtFogPhase(kRtFogG,1.f),1.875f,1e-5f),"fog: the phase's floor (g 1, c 1: 0)");
    {const float c_eye=0.3f,sun_s=0.5f*RtFogPhase(kRtFogG,c_eye)*0.25f;   // S for a visibility V of 0.5
        const auto lit=RtFogPathMediumCellOf(true,{1.f,2.f,3.f},sun_s,kRtFogG,c_eye,{0.1f,0.2f,0.3f},0.02f,0.1f,0.25f,0.7f);
        Require(lit.light[0]==1.f && lit.light[1]==2.f && lit.light[2]==3.f && close(lit.light[3],0.5f,1e-6f) && lit.local[0]==0.1f && lit.local[2]==0.3f && lit.local[3]==1.f &&
            lit.matter[0]==0.02f && lit.matter[1]==0.1f && close(lit.matter[2],0.125f,1e-6f) && lit.matter[3]==0.7f,"fog: the paths' volumes, a counted cell (A, V, Loc, validity 1, the extinctions, V e^(-w tau_sun), the up factor)");
        const auto hidden=RtFogPathMediumCellOf(false,{1.f,2.f,3.f},sun_s,kRtFogG,c_eye,{0.1f,0.2f,0.3f},0.02f,0.1f,0.25f,0.7f);
        Require(hidden.light==std::array<float,4>{} && hidden.local==std::array<float,4>{} && hidden.matter[0]==0.02f && hidden.matter[1]==0.1f && hidden.matter[2]==0.f && hidden.matter[3]==1.f,
            "fog: the paths' volumes, a cell of count 0 (light, local light and the banks' sun visibility 0, the extinctions kept, the up factor 1)");
        const float not_a_number=std::numeric_limits<float>::quiet_NaN();
        const auto odd=RtFogPathMediumCellOf(true,{not_a_number,2.f,3.f},-1.f,kRtFogG,c_eye,{0.f,0.f,0.f},not_a_number,-0.5f,1.f,1.f);
        Require(odd.light==std::array<float,4>{} && odd.local[3]==1.f && odd.matter[0]==0.f && odd.matter[1]==0.f && odd.matter[2]==0.f,"fog: the paths' volumes, a non-finite ambient 0, S <= 0 a visibility 0, the extinctions at least 0");
        Require(RtFogPathMediumCellOf(true,{-1.f,2.f,3.f},not_a_number,0.f,c_eye,{},0.f,0.f,1.f,1.f).light==std::array<float,4>{0.f,2.f,3.f,0.f} && close(RtFogPathMediumCellOf(true,{},0.1f,0.f,c_eye,{},0.f,0.f,1.f,1.f).light[3],0.4f,1e-6f),
            "fog: the paths' volumes, a negative ambient channel 0, S not finite a visibility 0, g 0 (Phi 1): V = 4 S");}
    // The authored law (§5.2): Firelink m40_00 E = (0.256, 15, 1/60), the Road of Sacrifices (0.35, 15, 1/30), Irithyll (0.7, 0.5, 1/1000).
    const std::array<float,4> firelink{0.256f,15.f,1.f/60.f,0.f},road{0.35f,15.f,1.f/30.f,0.f},irithyll{0.7f,0.5f,1.f/1000.f,0.f};
    const auto authored=[&](const std::array<float,4>& e,float x){return RtFogDistance(RtFogLaw::Authored,e,x,0.f);};
    Require(close(authored(firelink,15.f),0.f,1e-6f) && close(authored(firelink,75.f),0.128f,1e-5f) && close(authored(firelink,135.f),0.192f,1e-5f) && close(authored(firelink,1e6f),0.256f,1e-6f) &&
        authored(firelink,3.f)==0.f,"fog: the authored law at Firelink (the bubble, the half, the cap)");
    Require(close(authored(road,45.f),0.175f,1e-5f) && close(authored(road,75.f),0.2625f,1e-5f) && close(authored(irithyll,1000.5f),0.35f,1e-5f),"fog: the authored law at the Road of Sacrifices and Irithyll");
    // The uniform law (§5.2, F2): the cap met at 25.60 m, 18.64 m, 1,737.0 m, a clamp (never above a, never thinner than the authored).
    const auto uniform=[&](const std::array<float,4>& e,float s){return RtFogDistance(RtFogLaw::Uniform,e,0.f,s);};
    Require(close(RtFogUniformCap(firelink),25.60f,0.01f) && close(RtFogUniformCap(road),18.64f,0.01f) && close(RtFogUniformCap(irithyll),1737.0f,0.5f),"fog: the uniform law's cap distances");
    for(const auto* record:{&firelink,&road,&irithyll}){const float cap=RtFogUniformCap(*record);
        Require(close(uniform(*record,cap),(*record)[0],1e-4f) && close(uniform(*record,cap*1.5f),(*record)[0],1e-6f) && uniform(*record,cap*0.8f)<(*record)[0] &&
            uniform(*record,cap*0.5f)>=authored(*record,cap*0.5f+(*record)[1]),"fog: the uniform law reaches its cap and is a clamp, never thinner than the authored");}
    // The colours (§5.2): Firelink's parameters (0.417, 0.459, 0.524) squared.
    Require(close(RtFogColourOf(0.417f),0.174f,5e-4f) && close(RtFogColourOf(0.459f),0.211f,5e-4f) && close(RtFogColourOf(0.524f),0.275f,5e-4f),"fog: the colours are the parameters squared");
    // The height term (§5.4, F1): Archdragon Peak's H = (1, -15, -0.01318 / 2, camera): 0 at and above the base, 0.5 at 75.9 m below it, 1 from 151.7 m below it, the same for two camera heights.
    for(const float camera_y:{10.f,200.f}){const std::array<float,4> ramp{1.f,-15.f,-0.01318f/2.f,camera_y};
        Require(RtFogHeight(ramp,-15.f,camera_y)==0.f && RtFogHeight(ramp,20.f,camera_y)==0.f && close(RtFogHeight(ramp,-15.f-75.9f,camera_y),0.5f,1e-3f) &&
            close(RtFogHeight(ramp,-15.f-151.7f,camera_y),1.f,1e-3f) && RtFogHeight(ramp,-500.f,camera_y)==1.f,"fog: the height term's ramp, whatever the camera's height");}
    // The camera cancels (F1; group A's step review, L3): with the record built at the frame's camera height (H.w = camera_y, the record builder's), h depends
    // on the pixel's height and the ramp's base alone: for two pixel heights and two camera heights, h equals sat(sat((y - H.y) x H.z) x H.x) computed without the camera.
    for(const float y:{-60.f,-120.f}){const float base=-15.f,slope=-0.01318f/2.f,expected=RtFogSaturate(RtFogSaturate((y-base)*slope)*1.f);
        for(const float camera_y:{10.f,200.f})
            Require(close(RtFogHeight({1.f,base,slope,camera_y},y,camera_y),expected,1e-6f) && expected>0.f && expected<1.f,"fog: h depends on the pixel's height and the base alone, whatever the camera's height");}
    // The solve (§6): a constant light gives that constant (to 1e-5) for the three records and both laws, on a horizontal and a tilted ray; the light 1
    // in the first 32 cells and 0 beyond gives Firelink's authored mean at the last face 1 - 2^(-(64.01 - 15) / 60) = 0.432 on a horizontal ray.
    {const std::array<float,4> ramp{1.f,-15.f,-0.01318f/2.f,12.f};const std::array<float,4> constant{0.2f,0.3f,0.4f,0.25f};
        std::array<RtFogLight,kRtFogSlices> light{},mean_d{},mean_h{};for(auto& cell:light)cell.value=constant;
        for(const auto* record:{&firelink,&road,&irithyll})for(const auto law:{RtFogLaw::Authored,RtFogLaw::Uniform})for(const std::array<float,3> direction:{std::array<float,3>{0.f,0.f,1.f},std::array<float,3>{0.3f,-0.2f,1.f}}){
            RtFogSolve(law,*record,ramp,12.f,direction,light,nullptr,mean_d,mean_h);bool constant_kept=true;
            for(uint32_t j=0;j<kRtFogSlices;++j)for(int c=0;c<4;++c)constant_kept=constant_kept && close(mean_d[j].value[c],constant[c],1e-5f) && close(mean_h[j].value[c],constant[c],1e-5f);
            Require(constant_kept,"fog: the solve of a constant light is that constant");}}
    {const std::array<float,4> ramp{1.f,-15.f,-0.01318f/2.f,12.f};std::array<RtFogLight,kRtFogSlices> light{},mean_d{},mean_h{};
        for(uint32_t j=0;j<kRtFogSlices;++j)light[j].value=j<32?std::array<float,4>{1.f,1.f,1.f,1.f}:std::array<float,4>{};
        RtFogSolve(RtFogLaw::Authored,firelink,ramp,12.f,{0.f,0.f,1.f},light,nullptr,mean_d,mean_h);
        Require(close(mean_d[31].value[0],1.f,1e-5f) && close(mean_d[63].value[3],0.432f,1e-3f) && close(mean_d[63].value[0],mean_d[63].value[3],1e-6f),"fog: the half-lit column's mean at the last face is 0.432");
        // A cell without a sample (count 0) is skipped (group A's step review, L2: a cell beyond the zero-weight bubble, which Firelink's DistOffset 15 makes of the
        // first slices): cell 40 (z from about 129 m on, a share of about 0.04 of the column's fog) holds 9 and is uncounted; the last face's mean is the closed form without that cell, the half-lit
        // column's sum over the counted cells (cells 0 to 31 hold 1, the rest 0) over their weights, not the one the cell would have made counted.
        std::array<uint8_t,kRtFogSlices> counted{};counted.fill(1);counted[40]=0;light[40].value={9.f,9.f,9.f,9.f};
        RtFogSolve(RtFogLaw::Authored,firelink,ramp,12.f,{0.f,0.f,1.f},light,&counted,mean_d,mean_h);
        const auto transmittance=[&](uint32_t face){return std::exp2(-(std::max)(RtFogSliceZ(float(face))-15.f,0.f)/60.f);};   // Firelink's cap term: a = 0.256 < 1, the floor 0
        const float skipped_cell=transmittance(40)-transmittance(41),all_cells=transmittance(0)-transmittance(64);
        const float expected=(transmittance(0)-transmittance(32))/(all_cells-skipped_cell);
        std::array<uint8_t,kRtFogSlices> all_counted{};all_counted.fill(1);std::array<RtFogLight,kRtFogSlices> counted_mean{},counted_height{};
        RtFogSolve(RtFogLaw::Authored,firelink,ramp,12.f,{0.f,0.f,1.f},light,&all_counted,counted_mean,counted_height);
        Require(close(mean_d[63].value[0],expected,1e-4f) && close(mean_d[63].value[3],expected,1e-4f) && skipped_cell>0.f &&
            std::fabs(counted_mean[63].value[0]-mean_d[63].value[0])>0.02f,"fog: a cell of count 0 is skipped by the solve (beyond the bubble: the last face's mean is the one without it)");
        Require(close(mean_d[10].value[0],1.f,1e-5f),"fog: the cells before the skipped one are unaffected");}
    // The density k (rt-fog-density-N, fog_medium.z; the final review's M1): the weights follow the medium fog_apply composites, 1 - d' = (1 - d)^k, under
    // both laws: a column lit up to cell J (20 authored, 12 uniform: before the uniform cap's 18.6 m) has, at its last face, the share of d' that lies
    // before face J + 1 (a = 0.35 < 1: the authored cap no longer cancels; T^k's share would be 0.30 against 0.19).
    for(const RtFogLaw law:{RtFogLaw::Authored,RtFogLaw::Uniform}){
        const std::array<float,4> ramp{0.f,0.f,0.f,12.f};std::array<RtFogLight,kRtFogSlices> light{},mean_d{},mean_h{};const uint32_t lit=law==RtFogLaw::Authored?20u:12u;
        for(uint32_t j=0;j<kRtFogSlices;++j)light[j].value=j<=lit?std::array<float,4>{1.f,1.f,1.f,1.f}:std::array<float,4>{};
        const auto dense=[&](uint32_t face){const float z=RtFogSliceZ(float(face));return 1.f-std::pow(1.f-RtFogDistance(law,road,z,z),2.f);};
        const float expected=(dense(lit+1)-dense(0))/(dense(64)-dense(0));
        RtFogSolve(law,road,ramp,12.f,{0.f,0.f,1.f},light,nullptr,mean_d,mean_h,2.f);
        std::array<RtFogLight,kRtFogSlices> plain_d{},plain_h{};RtFogSolve(law,road,ramp,12.f,{0.f,0.f,1.f},light,nullptr,plain_d,plain_h);
        std::array<RtFogLight,kRtFogSlices> one_d{},one_h{};RtFogSolve(law,road,ramp,12.f,{0.f,0.f,1.f},light,nullptr,one_d,one_h,1.f);
        Require(close(mean_d[63].value[0],expected,1e-4f) && mean_d[63].value[0]>plain_d[63].value[0]+0.02f && one_d[63].value[0]==plain_d[63].value[0],
            law==RtFogLaw::Authored?"fog: the density's weights follow (1 - d)^k under the authored law":"fog: the density's weights follow (1 - d)^k under the uniform law");}
    // The step review's L4: an authored record whose cap a exceeds 1 (at k = 2 the medium saturates past z of about 62.5 m; there the floor 1 - 1/a leaves
    // a t + 1 - a unchanged: it matters at k = 1 alone, not covered here), and the height ramp's weights at k = 2
    // (the mirror's FogDense'd ramp: a column rising half a metre a metre of depth, the ramp's share before face J + 1 that of 1 - (1 - h)^k).
    {const std::array<float,4> steep{1.5f,15.f,1.f/30.f,0.f},ramp{0.6f,0.f,0.02f,12.f};std::array<RtFogLight,kRtFogSlices> light{},mean_d{},mean_h{};
        for(uint32_t j=0;j<kRtFogSlices;++j)light[j].value=j<=30?std::array<float,4>{1.f,1.f,1.f,1.f}:std::array<float,4>{};
        const std::array<float,3> rising{0.f,0.5f,1.f};
        RtFogSolve(RtFogLaw::Authored,steep,ramp,12.f,rising,light,nullptr,mean_d,mean_h,2.f);
        const float horizontal=1.f,full=std::sqrt(1.25f);
        const auto dense_d=[&](uint32_t face){const float z=RtFogSliceZ(float(face));return 1.f-std::pow(1.f-RtFogDistance(RtFogLaw::Authored,steep,z*horizontal,z*full),2.f);};
        const auto dense_h=[&](uint32_t face){return 1.f-std::pow(1.f-RtFogHeight(ramp,12.f+RtFogSliceZ(float(face))*0.5f,12.f),2.f);};
        const float expected_d=(dense_d(31)-dense_d(0))/(dense_d(64)-dense_d(0)),expected_h=dense_h(31)/dense_h(64);
        const float plain_h=RtFogHeight(ramp,12.f+RtFogSliceZ(31.f)*0.5f,12.f)/RtFogHeight(ramp,12.f+RtFogSliceZ(64.f)*0.5f,12.f);
        Require(close(mean_d[63].value[0],expected_d,1e-4f) && close(mean_h[63].value[0],expected_h,1e-4f) && std::fabs(expected_h-plain_h)>0.02f,
            "fog: the density under an authored cap above 1, and the height ramp's weights at k = 2");}
    // The history's read (the pilot's decision; fog_light's manual trilinear): each of the 8 weights times (its texel's count > 0), renormalised by their sum, the count
    // the same weighted mean. A texel without a sample beside a lit one does not darken the result; no valid neighbour is count 0 and a zero value.
    {std::array<std::array<float,4>,8> light{};std::array<float,8> count{};
        light[0]={1.f,0.5f,0.25f,0.75f};count[0]=8.f;   // texel 1 (the x neighbour) holds nothing: value 0, count 0
        const auto lit_beside_empty=RtFogHistoryOf(light,count,{0.5f,0.f,0.f});
        Require(close(lit_beside_empty.value[0],1.f,1e-6f) && close(lit_beside_empty.value[1],0.5f,1e-6f) && close(lit_beside_empty.value[2],0.25f,1e-6f) && close(lit_beside_empty.value[3],0.75f,1e-6f) &&
            close(lit_beside_empty.count,8.f,1e-5f),"fog: a texel with count 0 beside a lit one does not darken the history");
        light[0]={1.f,1.f,1.f,1.f};count[0]=4.f;light[1]={0.2f,0.2f,0.2f,0.2f};count[1]=8.f;   // two valid texels, weights 0.25 and 0.75
        const auto two=RtFogHistoryOf(light,count,{0.75f,0.f,0.f});
        Require(close(two.value[0],0.4f,1e-6f) && close(two.value[3],0.4f,1e-6f) && close(two.count,7.f,1e-5f),"fog: the history's weighted mean of values and of counts");
        std::array<std::array<float,4>,8> flat{};std::array<float,8> flat_count{};for(int corner=0;corner<8;++corner){flat[corner]={0.3f,0.6f,0.9f,0.1f};flat_count[corner]=16.f;}
        const auto all=RtFogHistoryOf(flat,flat_count,{0.3f,0.6f,0.1f});
        Require(close(all.value[0],0.3f,1e-6f) && close(all.value[2],0.9f,1e-6f) && close(all.count,16.f,1e-4f),"fog: with every texel valid the history is the plain trilinear read");
        std::array<std::array<float,4>,8> garbage{};std::array<float,8> none{};for(auto& value:garbage)value={5.f,5.f,5.f,5.f};
        const auto empty=RtFogHistoryOf(garbage,none,{0.5f,0.5f,0.5f});
        Require(empty.value[0]==0.f && empty.value[3]==0.f && empty.count==0.f,"fog: no valid neighbour is count 0");
        // The HLSL read's all(isfinite(value)): a texel with a count but a non-finite value is skipped, the others renormalised.
        std::array<std::array<float,4>,8> poisoned{};std::array<float,8> poisoned_count{};
        poisoned[0]={1.f,1.f,1.f,1.f};poisoned_count[0]=4.f;poisoned[1]={std::numeric_limits<float>::quiet_NaN(),1.f,1.f,1.f};poisoned_count[1]=8.f;
        const auto skipped=RtFogHistoryOf(poisoned,poisoned_count,{0.5f,0.f,0.f});
        Require(close(skipped.value[0],1.f,1e-6f) && close(skipped.count,4.f,1e-5f),"fog: a texel with a non-finite value is not a valid neighbour");
        poisoned[0]={1.f,INFINITY,1.f,1.f};
        Require(RtFogHistoryOf(poisoned,poisoned_count,{0.5f,0.f,0.f}).count==0.f,"fog: with every counted texel non-finite the history is count 0");
        // The albedo bound's count (fog_apply's rho before the bound).
        const auto rho=RtFogRhoOf({0.4f,0.2f,0.1f},{0.4f,0.4f,0.4f},{0.f,0.f,0.f});
        Require(close(rho[0],4.f,1e-5f) && !RtFogBoundMet(rho,16.f) && RtFogBoundMet(rho,2.f) && RtFogBoundMet(RtFogRhoOf({1.f,1.f,1.f},{0.f,0.f,0.f},{0.01f,0.01f,0.01f}),16.f),"fog: the albedo bound's count");
        Require(RtFogHiddenCount(5.f)==4.f && RtFogHiddenCount(1.f)==0.f && RtFogHiddenCount(0.f)==0.f && RtFogHiddenCount(0.5f)==0.f,"fog: a hidden cell's count falls by one, at least 0");
        // I-0144 tranche 5b.2 (the step review's L7): the shadow ratio's history and step (fog_light's FogRatioHistory and update, mirrored).
        std::array<RtFogRatio,8> ratios{};for(auto& texel:ratios)texel={0.9f,0.f};   // no count: not valid, whatever the ratio
        ratios[0]={0.25f,4.f};
        const auto beside_empty=RtFogRatioHistoryOf(ratios,{0.5f,0.f,0.f});
        Require(close(beside_empty.ratio,0.25f,1e-6f) && close(beside_empty.count,4.f,1e-5f),"fog: a ratio texel of count 0 beside a counted one does not enter the history");
        ratios[1]={1.f,8.f};
        const auto two_ratios=RtFogRatioHistoryOf(ratios,{0.75f,0.f,0.f});   // weights 0.25 and 0.75
        Require(close(two_ratios.ratio,0.8125f,1e-6f) && close(two_ratios.count,7.f,1e-5f),"fog: the ratio's history is the weighted mean of ratios and counts");
        std::array<RtFogRatio,8> no_ratio{};for(auto& texel:no_ratio)texel={0.f,0.f};
        const auto unset=RtFogRatioHistoryOf(no_ratio,{0.5f,0.5f,0.5f});
        Require(unset.ratio==1.f && unset.count==0.f,"fog: no counted ratio texel is the history (1, 0)");
        ratios[1]={std::numeric_limits<float>::quiet_NaN(),8.f};
        Require(close(RtFogRatioHistoryOf(ratios,{0.75f,0.f,0.f}).ratio,0.25f,1e-6f),"fog: a non-finite ratio texel is not valid");
        auto r=RtFogRatioStep({},0.f,false,kRtFogRatioHistory);
        Require(r.ratio==0.f && r.count==1.f,"fog: the first draw sets the ratio");
        r=RtFogRatioStep(r,1.f,false,kRtFogRatioHistory);
        Require(close(r.ratio,0.5f,1e-6f) && r.count==2.f,"fog: the ratio's running mean");
        r=RtFogRatioStep({0.5f,8.f},1.f,false,kRtFogRatioHistory);
        Require(close(r.ratio,0.5625f,1e-6f) && r.count==8.f,"fog: the ratio's count stops at N");
        r=RtFogRatioStep({0.5f,3.f},-1.f,true,kRtFogRatioHistory);
        Require(r.ratio==0.5f && r.count==2.f,"fog: a hidden cell keeps its ratio, its count minus one");
        r=RtFogRatioStep({0.5f,1.f},-1.f,true,kRtFogRatioHistory);
        Require(r.ratio==1.f && r.count==0.f,"fog: a ratio whose count falls to 0 is stored (1, 0)");
        r=RtFogRatioStep({0.3f,5.f},-1.f,false,kRtFogRatioHistory);
        Require(r.ratio==0.3f && r.count==5.f,"fog: no draw and not hidden keeps the ratio and its count");}
    // fog_apply on the device: FogApplyPass (Hardware's, I-0144 tranche 6's rest): its row offsets, the set's byte (0 to 3: rounding and truncation not told apart), FogPixel, the slice law on the means and the blend against
    // this file's mirror. fog_light, fog_sky and fog_solve stay without a GPU test (group A's step review, C.1): the only entry that records them, RtReflections::EncodeFog, runs
    // fog_light first and refuses a frame without a top level (the step's runs: served > 0, missed == 0). The CPU tests here: RtFogOutput and RtFogBlend (the identity's arithmetic).
    // The identity (§9): the application's arithmetic with the reference light in place of the volume's (J_d = J_h = J_ref, so C = rho J_ref = the
    // record's colour with the free bound, never met for these ranges: rho at most about 5.7) equals RtForwardFog with Contrast (rows 1.w and 4.w) zero, on 1,000 (distance, height, colour) triples, within 1e-6.
    {uint32_t state=0x1234567u;const auto next=[&](float low,float high){state=state*1664525u+1013904223u;return low+(high-low)*float(state>>8)/16777216.f;};
        float worst=0.f;
        for(int triple=0;triple<1000;++triple){
            const float camera_y=next(-50.f,50.f);const std::array<float,3> eye{next(-20.f,20.f),camera_y,next(-20.f,20.f)},point{next(-300.f,300.f),next(-200.f,100.f),next(-300.f,300.f)};
            std::array<std::array<float,4>,6> rows{};   // the record's six rows, Contrast zero
            rows[1]={next(0.02f,1.f),next(0.02f,1.f),next(0.02f,1.f),0.f};rows[4]={next(0.02f,1.f),next(0.02f,1.f),next(0.02f,1.f),0.f};
            rows[2]={next(0.05f,0.9f),next(0.f,30.f),1.f/next(20.f,1000.f),0.f};
            rows[3]={next(0.f,1.f),next(-40.f,40.f),(triple&1?-1.f:1.f)*next(0.001f,0.02f),camera_y};
            const std::array<float,3> lit{next(0.f,2.f),next(0.f,2.f),next(0.f,2.f)};
            // RtForwardFog (rt_material.hlsli): rt_path_medium.h's one transcription (T7a's step review L6: no second copy to drift), density 1.
            const float horizontal=std::sqrt((eye[0]-point[0])*(eye[0]-point[0])+(eye[2]-point[2])*(eye[2]-point[2]));
            const auto expected=RtPathMediumForward(lit,point,eye,camera_y,rows,1.f);
            // The mirror: the amounts from the same inputs, the colours lit by the reference light.
            const std::array<float,3> col0{next(0.3f,1.5f),next(0.3f,1.5f),next(0.3f,1.5f)},sky{next(0.1f,0.8f),next(0.1f,0.8f),next(0.1f,0.8f)};
            std::array<float,3> reference{};for(int c=0;c<3;++c)reference[c]=col0[c]/4.f+sky[c];
            const float d=RtFogDistance(RtFogLaw::Authored,rows[2],horizontal,0.f),h=RtFogHeight(rows[3],point[1],camera_y);
            const auto colour_d=RtFogLitColour({rows[1][0],rows[1][1],rows[1][2]},reference,reference,kRtFogAlbedoFree),colour_h=RtFogLitColour({rows[4][0],rows[4][1],rows[4][2]},reference,reference,kRtFogAlbedoFree);
            const auto out=RtFogBlend(lit,RtFogOutput(d,h,colour_d,colour_h));
            for(int c=0;c<3;++c)worst=(std::max)(worst,std::fabs(out[c]-expected[c]));}
        Require(worst<=1e-6f,"fog: the identity: the application with the reference light and the free bound (never met for these ranges) equals RtForwardFog without Contrast (1,000 triples, 1e-6)");}
    // The reference sky's directions (§5.3, step 5a.5): 64 unit vectors of the upper hemisphere, uniform in solid angle (the mean height 0.5, the
    // horizontal mean near 0), none repeated.
    {static_assert(kRtFogSkyDirections==64 && kRtFogSkySmooth==16);
        double mean[3]{};bool unit=true,upper=true,distinct=true;std::array<std::array<float,3>,kRtFogSkyDirections> seen{};
        for(uint32_t i=0;i<kRtFogSkyDirections;++i){const auto d=RtFogSkyDirection(i);seen[i]=d;
            unit=unit && close(std::sqrt(d[0]*d[0]+d[1]*d[1]+d[2]*d[2]),1.f,1e-5f);upper=upper && d[1]>0.f;for(int c=0;c<3;++c)mean[c]+=d[c]/kRtFogSkyDirections;
            for(uint32_t j=0;j<i;++j)distinct=distinct && (std::fabs(seen[j][0]-d[0])+std::fabs(seen[j][1]-d[1])+std::fabs(seen[j][2]-d[2]))>1e-3f;}
        Require(unit && upper && distinct,"fog: the sky's 64 directions are distinct unit vectors of the upper hemisphere");
        Require(std::fabs(mean[1]-0.5)<1e-6 && std::fabs(mean[0])<0.05 && std::fabs(mean[2])<0.05,"fog: the sky's directions are uniform in solid angle (mean height 0.5, horizontal mean near 0)");}
    // The cell geometry (§3): for a still camera VolumeOf(CellPoint(cell, f)) is ((x + fx) / W, (y + fy) / H, (k + fz) / D) within 1e-4 (the history's
    // identity), whatever the camera's place and turn; behind the camera or outside the volume it is invalid.
    {const auto dims=RtFogDimsOf(1920,1080);
        const std::array<std::array<uint32_t,3>,5> cells{{{0,0,0},{159,95,63},{80,48,32},{12,70,5},{140,9,50}}};
        const std::array<std::array<float,3>,4> offsets{{{0.5f,0.5f,0.5f},{0.1f,0.9f,0.2f},{0.f,0.f,0.f},{0.9f,0.3f,0.75f}}};
        for(int camera_index=0;camera_index<2;++camera_index){RtFogCamera camera{};
            if(camera_index==0){camera.right={1.f,0.f,0.f,0.5f};camera.up={0.f,1.f,0.f,1024.f};camera.forward={0.f,0.f,1.f,0.6f};camera.position={10.f,-3.f,25.f,0.34f};}
            else{const float c=std::cos(0.7f),s=std::sin(0.7f);   // turned about the vertical, then pitched
                const float p=std::cos(0.3f),q=std::sin(0.3f);
                const std::array<float,3> forward{s*p,-q,c*p},right{c,0.f,-s},up{s*q,p,c*q};
                camera.right={right[0],right[1],right[2],0.5f};camera.up={up[0],up[1],up[2],1024.f};camera.forward={forward[0],forward[1],forward[2],1.1f};camera.position={-40.f,12.f,8.f,0.62f};}
            float worst=0.f;
            for(const auto& cell:cells)
                for(const auto& f:offsets){
                    const auto point=RtFogCellPoint(camera,dims,cell[0],cell[1],cell[2],f[0],f[1],f[2]);std::array<float,3> uvw{};
                    const bool valid=RtFogVolumeOf(camera,point,uvw);
                    worst=(std::max)(worst,(std::max)({std::fabs(uvw[0]-(float(cell[0])+f[0])/float(dims.width)),std::fabs(uvw[1]-(float(cell[1])+f[1])/float(dims.height)),
                        std::fabs(uvw[2]-(float(cell[2])+f[2])/float(dims.depth))}));
                    Require(valid || cell[0]==159 || cell[0]==0 || cell[1]==95 || cell[1]==0 || cell[2]==63 || cell[2]==0,"fog: a cell's point is inside the volume");}   // the corner cells' faces may round out of [0, 1]
            Require(worst<1e-4f,"fog: VolumeOf of CellPoint is the cell's coordinates for a still camera (1e-4)");
            std::array<float,3> uvw{};
            const std::array<float,3> behind{camera.position[0]-camera.forward[0]*5.f,camera.position[1]-camera.forward[1]*5.f,camera.position[2]-camera.forward[2]*5.f};
            Require(!RtFogVolumeOf(camera,behind,uvw),"fog: a point behind the camera is outside the volume");
            const std::array<float,3> far_point{camera.position[0]+camera.forward[0]*2000.f,camera.position[1]+camera.forward[1]*2000.f,camera.position[2]+camera.forward[2]*2000.f};
            Require(!RtFogVolumeOf(camera,far_point,uvw),"fog: a point past the far slice is outside the volume");}}
    // The bound (§5.3): a ratio above it is scaled down together; a zero reference light does not divide by zero.
    {const auto bounded=RtFogLitColour({1.f,0.5f,0.25f},{1.f,1.f,1.f},{0.01f,0.01f,0.01f},16.f);
        Require(close(bounded[0],16.f,1e-3f) && close(bounded[1],8.f,1e-3f) && close(bounded[2],4.f,1e-3f),"fog: the albedo bound scales the ratio down together");
        const auto none=RtFogLitColour({0.2f,0.2f,0.2f},{0.f,0.f,0.f},{0.f,0.f,0.f},16.f);Require(none[0]==0.f && std::isfinite(none[1]),"fog: a zero reference light");}
    // D-0320: the default bound is 1 and the way back's 16; at 1 a ratio (4, 2, 1) is scaled down together to (1, 0.5, 0.25) times the light.
    {static_assert(kRtFogAlbedoBound==1.f && kRtFogAlbedoFree==16.f);
        const auto one=RtFogLitColour({0.4f,0.2f,0.1f},{0.1f,0.1f,0.1f},{0.1f,0.1f,0.1f},kRtFogAlbedoBound);
        Require(close(one[0],0.1f,1e-6f) && close(one[1],0.05f,1e-6f) && close(one[2],0.025f,1e-6f),"fog: the albedo bound 1 scales the ratio (4, 2, 1) down to (1, 0.5, 0.25) times the light");
        // I-0144 tranche 5b: the identity (J = J_ref) with one channel above J_ref: colour (0.5, 0.1, 0.05) gives rho (2.5, 0.5, 0.25), top 2.5 > 1, all scaled by 1/2.5 to (1, 0.2, 0.1), so the lit colour is (0.2, 0.04, 0.02).
        const auto identity_bound=RtFogLitColour({0.5f,0.1f,0.05f},{0.2f,0.2f,0.2f},{0.2f,0.2f,0.2f},kRtFogAlbedoBound);
        Require(close(identity_bound[0],0.2f,1e-6f) && close(identity_bound[1],0.04f,1e-6f) && close(identity_bound[2],0.02f,1e-6f),"fog: the identity at the default bound with one channel above J_ref scales all three channels by 1/top (lit colour (0.2, 0.04, 0.02))");}
    // I-0144 12.1 step 3 (M2, kRtFogPlace): the place's reference Col0 S + A per channel (at least 1e-6); a pixel whose light is the place's mean gets the record's colour itself
    // (the authored level and hue on average), one twice as lit twice it; the bit clear of every other mode bit, the sky buffer holds the place after the sky's 16 bytes.
    {static_assert(kRtFogPlace==0x10000 && kRtFogPlaceSeconds==1.f && kRtFogPlaceX==32 && kRtFogPlaceY==18 && kRtFogSkyBytes==96 && kRtFogMediumCol0Byte==64 && kRtFogRoofCheckByte==80 &&
            (kRtFogPlace&(kRtFogReset|kRtFogUniform|kRtFogIdentity|kRtFogNoCull|kRtFogLocal|kRtFogLocalUnshadowed|kRtFogSky|kRtFogViewMask|kRtFogNoise|kRtFogGround|kRtFogSelfShadow|kRtFogNoiseStrong))==0 &&
            (kRtFogLocalDoseMask&(kRtFogPlace|kRtFogReset|kRtFogUniform|kRtFogIdentity|kRtFogNoCull|kRtFogLocal|kRtFogLocalUnshadowed|kRtFogSky|kRtFogViewMask|kRtFogNoise|kRtFogGround|kRtFogSelfShadow|kRtFogNoiseStrong))==0 &&
            kRtFogLocalDoseMask==(3u<<kRtFogLocalDoseShift));   // the final review's L9: the dose's two bits clear of every other mode bit
        const std::array<float,3> col0{1.f,0.73f,0.52f};const std::array<float,4> place{0.01f,0.012f,0.02f,0.05f};
        const auto reference=RtFogPlaceReference(col0,place);
        Require(close(reference[0],0.06f,1e-6f) && close(reference[1],0.0485f,1e-6f) && close(reference[2],0.046f,1e-6f),"fog: the place's reference is Col0 S + A");
        const std::array<float,3> record{0.20f,0.23f,0.24f};
        const auto same=RtFogLitColour(record,reference,reference,kRtFogAlbedoFree);
        Require(close(same[0],0.20f,1e-5f) && close(same[1],0.23f,1e-5f) && close(same[2],0.24f,1e-5f),"fog: at the place's mean light the lit colour is the record's");
        const auto twice=RtFogLitColour(record,{2*reference[0],2*reference[1],2*reference[2]},reference,kRtFogAlbedoFree);
        Require(close(twice[0],0.40f,1e-5f) && close(twice[2],0.48f,1e-5f),"fog: twice the place's light gives twice the record's colour");
        const auto dark=RtFogPlaceReference(col0,{0.f,0.f,0.f,0.f});Require(dark[0]==1e-6f && dark[2]==1e-6f,"fog: a dark place's reference is floored at 1e-6");
        // The smoothing in seconds (the step review's M1): 1 - exp(-dt / 1 s); 60 frames of 1/60 s move as far as 30 of 1/30 s (1 - (1 - w)^n alike); dt 0 keeps the value (the first frame is the shader's, taken whole).
        const auto moved=[](double dt,int n){return 1.0-std::pow(1.0-double(RtFogPlaceWeight(dt)),n);};
        Require(std::fabs(moved(1000.0/60,60)-moved(1000.0/30,30))<1e-5 && std::fabs(moved(1000.0/60,60)-(1.0-std::exp(-1.0)))<1e-5 && RtFogPlaceWeight(0)==0.f && RtFogPlaceWeight(-5)==0.f && std::fabs(RtFogPlaceWeight(kRtFogPlaceGapMs+1000)-RtFogPlaceWeight(kRtFogPlaceGapMs))<1e-7f && RtFogPlaceWeight(kRtFogPlaceGapMs-1000)<RtFogPlaceWeight(kRtFogPlaceGapMs) && RtFogPlaceWeight(999)<RtFogPlaceWeight(1001) && std::fabs(RtFogPlaceWeight(1001)-RtFogPlaceWeight(999))<1e-3f,"fog: the place's smoothing is in seconds, dt 0 keeps the value, no step at 1 s");
        // 12.1 (Farron's doorway, i144-d35: the place's reference gave rho (2.7, 4.4, 3.5)): Farron's record with illustrative lights, nine samples of a dark, reddish interior where the
        // fog hardly shows (d 0.02) and one through its doorway (d 0.6, a neutral light about four times brighter in luminance). The area mean sets the doorway's fog well above the record's colour, its
        // green the brightest (the cyan seen); the fog-weighted mean keeps it near the record's level and hue. With one record and a black Col0 the view's fog then sums to the record's
        // colour (sum of w rho J = FogCol sum of w, the bound free: an identity of any weighted mean, here with rt_fog.h's mirror of the shader's weights).
        {const std::array<float,4> inside{0.040f,0.027f,0.036f,0.f},outside{0.12f,0.13f,0.15f,0.f};const std::array<float,3> farron{0.116175f,0.132045f,0.138258f},black{0.f,0.f,0.f};
            std::array<float,4> area{},weighted{};float wsum=0;
            for(int i=0;i<10;++i){const auto& light=i<9?inside:outside;const float w=RtFogPlaceSampleWeights(i<9?0.02f:0.6f,0.f)[0];wsum+=w;
                for(int c=0;c<4;++c){area[c]+=light[c]/10.f;weighted[c]+=w*light[c];}}
            for(auto& v:weighted)v/=wsum;
            const std::array<float,3> door{outside[0],outside[1],outside[2]};
            const auto before=RtFogLitColour(farron,door,RtFogPlaceReference(black,area),kRtFogAlbedoFree),after=RtFogLitColour(farron,door,RtFogPlaceReference(black,weighted),kRtFogAlbedoFree);
            Require(before[1]>2.f*farron[1] && before[1]/before[0]>1.3f*farron[1]/farron[0],"fog: an interior's area mean makes the fog through its doorway twice the record's and greener (Farron's cyan)");
            Require(after[1]<1.3f*farron[1] && std::fabs(after[1]/after[0]-farron[1]/farron[0])<0.15f*farron[1]/farron[0],"fog: the fog-weighted place keeps the doorway's fog near the record's level and hue");
            std::array<float,3> total{};for(int i=0;i<10;++i){const auto& light=i<9?inside:outside;const float w=RtFogPlaceSampleWeights(i<9?0.02f:0.6f,0.f)[0];
                const auto lit=RtFogLitColour(farron,{light[0],light[1],light[2]},RtFogPlaceReference(black,weighted),kRtFogAlbedoFree);for(int c=0;c<3;++c)total[c]+=w*lit[c];}
            Require(close(total[0],farron[0]*wsum,1e-5f) && close(total[1],farron[1]*wsum,1e-5f) && close(total[2],farron[2]*wsum,1e-5f),"fog: under the fog-weighted place the view's fog sums to the record's colour");
            const auto none=RtFogPlaceSampleWeights(0.f,0.f),height=RtFogPlaceSampleWeights(0.5f,1.f);
            Require(none[0]==kRtFogPlaceFloor && none[1]==kRtFogPlaceFloor && height[0]==kRtFogPlaceFloor && close(height[1],1.f+kRtFogPlaceFloor,1e-7f),"fog: no fog weighs the floor alone (the area mean), the height term hides the distance term");}
        Require(RtFogLocalDose(0)==1.f && RtFogLocalDose(1u<<kRtFogLocalDoseShift)==0.5f && RtFogLocalDose(2u<<kRtFogLocalDoseShift)==0.25f && RtFogLocalDose(3u<<kRtFogLocalDoseShift)==0.125f && RtFogLocalDose(kRtFogPlace|kRtFogLocal)==1.f,"fog: the local lights' dose is 2^-k from its two bits alone");
        // I-0144 12.1 (the level-only arm, kRtFogPlaceLevel): the reference is the per-channel one's Rec. 709 luminance in every channel. A warm place (the Cathedral's weighted
        // A (0.026, 0.018, 0.014), i144-d2; a black Col0) and an illustrative record: under a neutral light of the place's luminance the per-channel reference turns the fog bluer
        // by the place's red over blue (the Cathedral's blue), the level-only one keeps the record's hue; under the place's own warm light the level-only fog takes its warmth.
        {static_assert(kRtFogPlaceLevel==0x80000 && (kRtFogPlaceLevel&(kRtFogPlace|kRtFogLocalDoseMask|kRtFogReset|kRtFogUniform|kRtFogIdentity|kRtFogNoCull|kRtFogLocal|kRtFogLocalUnshadowed|kRtFogSky|kRtFogViewMask|kRtFogNoise|kRtFogGround|kRtFogSelfShadow|kRtFogNoiseStrong))==0);
            const std::array<float,3> black{0.f,0.f,0.f},fog_record{0.10f,0.12f,0.14f};const std::array<float,4> warm{0.026f,0.018f,0.014f,0.f};
            const auto channels=RtFogPlaceReference(black,warm),level=RtFogPlaceReferenceLevel(black,warm);const float l=0.026f*0.2126f+0.018f*0.7152f+0.014f*0.0722f;
            Require(close(level[0],l,1e-7f) && level[0]==level[1] && level[1]==level[2],"fog: the level-only reference is the place's luminance in every channel");
            const auto per=RtFogLitColour(fog_record,{l,l,l},channels,kRtFogAlbedoFree),kept=RtFogLitColour(fog_record,{l,l,l},level,kRtFogAlbedoFree);
            Require(close(per[2]/per[0],(fog_record[2]/fog_record[0])*(0.026f/0.014f),1e-4f) && close(kept[0],fog_record[0],1e-6f) && close(kept[1],fog_record[1],1e-6f) && close(kept[2],fog_record[2],1e-6f),
                "fog: under a neutral light the per-channel reference turns the fog bluer by the place's red over blue, the level-only one keeps the record's hue and level");
            const auto tinted=RtFogLitColour(fog_record,channels,level,kRtFogAlbedoFree);
            Require(close(tinted[0],fog_record[0]*0.026f/l,1e-5f) && close(tinted[1],fog_record[1]*0.018f/l,1e-5f) && close(tinted[2],fog_record[2]*0.014f/l,1e-5f),"fog: under the place's own warm light the level-only fog is the record times that light over its luminance (the light's hue)");
            const auto floored=RtFogPlaceReferenceLevel(black,{0.f,0.f,0.f,0.f});Require(close(floored[0],1e-6f,1e-12f) && floored[0]==floored[2],"fog: a dark place's level-only reference is 1e-6 (the per-channel floor, the weights summing to 1)");}}
}
// I-0144 tranche 5m (DESIGN-MATTER; CPU, no device): the fog's matter. The noise texture (tileable at its period, zero mean, max |n| = 1, the same bytes for the seed), the
// octaves' rotations (orthonormal) and wind phases, g(y), and RtFogSolve with the density factor m (m = 1: today's means and R = 1; a constant m = c: R = c; a step in m: R between the two).
// I-0144 tranche 5d (DESIGN-SHAFTS §1, §2): the near medium (rt-fog-near.flag n = 1, rt-fog-near-2.flag n = 2, rt-fog-near-4.flag n = 4, 4 > 2 > 1; fog_medium.w): the medium-free sphere of radius DistOffset that we add (measured along the 3D ray; DS3's own fog-free region is not a sphere: under DS3's horizontal metric it is a vertical cylinder of radius DistOffset) filled with the record's starting
// density sigma0 = n a ln2 / Dist; T_near(s) = exp(-sigma0 min(s, max(DistOffset, 0))). n 0 is today's solve and amount exactly; Firelink's values; the continuity at DistOffset on a horizontal ray;
// a constant light's means; an upward ray past DistOffset.
void FogNear() {
    const auto close=[](double a,double b,double tolerance){return std::fabs(a-b)<=tolerance;};
    static_assert(kRtFogNear1==1.0f && kRtFogNear2==2.0f && kRtFogNear4==4.0f && kRtFogG6==0.6f);
    const std::array<float,4> firelink{0.256f,15.f,1.f/60.f,0.f},road{0.35f,15.f,1.f/30.f,0.f};
    // n = 0: the amount's factor is 1 and the solve is the present one, bit for bit (the explicit parameter beside the defaulted).
    {const std::array<float,4> ramp{0.6f,0.f,0.02f,12.f};std::array<RtFogLight,kRtFogSlices> light{},plain_d{},plain_h{},zero_d{},zero_h{};
        for(uint32_t j=0;j<kRtFogSlices;++j)light[j].value={1.f+0.1f*float(j),0.5f,2.f-0.01f*float(j),float(j&3)};
        const std::array<float,3> wdir{0.3f,0.2f,1.f};
        RtFogSolve(RtFogLaw::Authored,firelink,ramp,12.f,wdir,light,nullptr,plain_d,plain_h);
        RtFogSolve(RtFogLaw::Authored,firelink,ramp,12.f,wdir,light,nullptr,zero_d,zero_h,1.f,nullptr,nullptr,0.f);
        bool same=true;for(uint32_t j=0;j<kRtFogSlices;++j)for(int c=0;c<4;++c)same=same && plain_d[j].value[c]==zero_d[j].value[c] && plain_h[j].value[c]==zero_h[j].value[c];
        Require(same && RtFogNearTransmittance(firelink,100.f,0.f)==1.f && RtFogNearTransmittance(firelink,0.f,1.f)==1.f,"fog near: n = 0 gives exactly the present solve and a transmittance of 1");
        // Not the function against itself (the step review's L3): the pre-5d solve (3bd149fa7's rt_fog.h, k = 1, authored law, no matter, every cell counted) written out here: the cell j's weights are its distance
        // term's transmittance difference t(j) - t(j+1), t = max(2^-(max(x - DistOffset, 0) / Dist), 1 - 1 / max(a, 1)), and the height ramp's rise max(h(j+1) - h(j), 0) (+ h(0) for cell 0); the means are the running weighted sums over the running weights.
        const float horizontal=std::sqrt(wdir[0]*wdir[0]+wdir[2]*wdir[2]);
        const auto old_t=[&](uint32_t face){const float z=RtFogSliceZ(float(face)),x=z*horizontal;
            const float p=std::exp2(-(std::max)(x-firelink[1],0.f)*firelink[2]);return (std::max)(p,1.f-1.f/(std::max)(firelink[0],1.f));};
        const auto old_ramp=[&](uint32_t face){return RtFogHeight(ramp,12.f+RtFogSliceZ(float(face))*wdir[1],12.f);};
        std::array<float,4> sum_d{},sum_h{};float weight_d=0,weight_h=0;bool explicit_same=true;
        for(uint32_t j=0;j<kRtFogSlices;++j){const auto& l=light[j].value;
            const float wd=old_t(j)-old_t(j+1),wh=(std::max)(old_ramp(j+1)-old_ramp(j),0.f)+(j==0?old_ramp(0):0.f);
            for(int c=0;c<4;++c){sum_d[c]+=l[c]*wd;sum_h[c]+=l[c]*wh;}
            weight_d+=wd;weight_h+=wh;
            for(int c=0;c<4;++c){const float expected_d=weight_d>1e-6f?sum_d[c]/weight_d:l[c],expected_h=weight_h>1e-6f?sum_h[c]/weight_h:l[c];
                explicit_same=explicit_same && zero_d[j].value[c]==expected_d && zero_h[j].value[c]==expected_h;}}
        Require(explicit_same,"fog near: n = 0 is bit-equal to the pre-5d solve written out explicitly (weights, running means)");
        // The second step review's L4: the same at k = 2, the pre-5d k != 1 expressions written out (3bd149fa7's rt_fog.h): the distance transmittance pow(sat(a t + 1 - a), k), the height ramp 1 - pow(sat(1 - ramp), k).
        const auto old_t_k=[&](uint32_t face,float k){const float t=old_t(face);return std::pow(RtFogSaturate(firelink[0]*t+1.f-firelink[0]),k);};
        const auto old_ramp_k=[&](uint32_t face,float k){return 1.f-std::pow(RtFogSaturate(1.f-old_ramp(face)),k);};
        std::array<RtFogLight,kRtFogSlices> k2_d{},k2_h{};
        RtFogSolve(RtFogLaw::Authored,firelink,ramp,12.f,wdir,light,nullptr,k2_d,k2_h,2.f,nullptr,nullptr,0.f);
        std::array<float,4> sum2_d{},sum2_h{};float weight2_d=0,weight2_h=0;bool explicit_k2=true;
        for(uint32_t j=0;j<kRtFogSlices;++j){const auto& l=light[j].value;
            const float wd=old_t_k(j,2.f)-old_t_k(j+1,2.f),wh=(std::max)(old_ramp_k(j+1,2.f)-old_ramp_k(j,2.f),0.f)+(j==0?old_ramp_k(0,2.f):0.f);
            for(int c=0;c<4;++c){sum2_d[c]+=l[c]*wd;sum2_h[c]+=l[c]*wh;}
            weight2_d+=wd;weight2_h+=wh;
            for(int c=0;c<4;++c){const float expected_d=weight2_d>1e-6f?sum2_d[c]/weight2_d:l[c],expected_h=weight2_h>1e-6f?sum2_h[c]/weight2_h:l[c];
                explicit_k2=explicit_k2 && k2_d[j].value[c]==expected_d && k2_h[j].value[c]==expected_h;}}
        Require(explicit_k2,"fog near: n = 0 at k = 2 is bit-equal to the pre-5d k != 1 solve written out explicitly");}
    // Firelink E = (0.256, 15, 1/60), n = 1: sigma0 = 0.256 ln2 / 60, T_near(15) = exp(-15 sigma0), the amount at x = s = 30 on a horizontal ray 1 - T_near (1 - d_DS3).
    {const double sigma0=0.256*std::log(2.0)/60.0;
        Require(close(sigma0,0.0029574,1e-6),"fog near: Firelink's sigma0 is 0.0029574 a metre");
        Require(close(RtFogNearTransmittance(firelink,15.f,1.f),0.956608,1e-5) && close(RtFogNearTransmittance(firelink,15.f,1.f),std::exp(-15.0*sigma0),1e-6),"fog near: Firelink's T_near(15) is 0.956608");
        Require(close(RtFogNearTransmittance(firelink,7.5f,1.f),std::exp(-7.5*sigma0),1e-6) && close(RtFogNearTransmittance(firelink,15.f,4.f),std::exp(-60.0*sigma0),1e-6),"fog near: T_near(7.5), and n = 4 four times the optical depth");
        const double total=1.0-double(RtFogNearTransmittance(firelink,30.f,1.f))*(1.0-double(RtFogDistance(RtFogLaw::Authored,firelink,30.f,30.f)));
        Require(close(total,0.082355,1e-5),"fog near: Firelink's amount at x = s = 30 m is 0.082355");}
    // Continuity at DistOffset (the step review's L1 and L3): the local extinction of the full transmittance T(s) = (1 - d_DS3(s)) T_near(s) along a horizontal ray (x = s) just inside DistOffset
    // (RtFogNearTransmittance itself, in float, over a 10 m run inside the sphere where the extinction is constant: sigma0 exactly) and just past it (DS3's law written out in double, 1 - d
    // = 1 - sat(a - a P), P = 2^-((x - DistOffset) / Dist), in double, a quadratic one-sided derivative at 0.01 m): equal within 1e-4 relative for n = 1, a = 0.256, 0.35 and 1.5 (a above 1: sigma0 =
    // a ln2 / Dist, not clamped); at n = 2 and 4 the sphere is n times denser than the air outside it, a jump by design: n sigma0 inside, sigma0 outside.
    {const std::array<float,4> strong{1.5f,15.f,1.f/60.f,0.f};
    for(const auto* record:{&firelink,&road,&strong})for(const double n:{1.0,2.0,4.0}){
        const double a=(*record)[0],offset=(*record)[1],inverse=(*record)[2],sigma0=n*a*std::log(2.0)*inverse;
        const double span=10.0,inside=-(std::log(double(RtFogNearTransmittance(*record,float(offset),float(n))))-std::log(double(RtFogNearTransmittance(*record,float(offset-span),float(n)))))/span;
        const auto log_d=[&](double s){const double p=std::exp2(-(s-offset)*inverse);return std::log(1.0-std::min(1.0,std::max(a-a*p,0.0)));};
        const double h=0.01,outside=-(-3.0*log_d(offset)+4.0*log_d(offset+h)-log_d(offset+2*h))/(2*h);
        const double ln2_a_inverse=a*std::log(2.0)*inverse;
        Require(close(inside,sigma0,sigma0*1e-4) && close(outside,ln2_a_inverse,ln2_a_inverse*1e-4) && (n!=1.0 || close(outside,inside,inside*1e-4)) && (n==1.0 || close(outside*n,inside,inside*1e-4)),
            "fog near: the local extinction is continuous at DistOffset at n = 1 (within 1e-4), n sigma0 inside and sigma0 outside above; a = 1.5 included");
        // Tied to the code's own functions: RtFogDistance's amount a metre past DistOffset gives the same extinction to the law's curvature (1 %).
        const double amount=double(RtFogDistance(RtFogLaw::Authored,*record,float(offset+1.0),float(offset+1.0)));
        if(n==1.0)Require(close(-std::log(1.0-amount),ln2_a_inverse,ln2_a_inverse*1e-2),"fog near: RtFogDistance's amount a metre past DistOffset has DS3's extinction a ln2 / Dist (to the curvature)");
        // The second step review's L3: RtFogDistance itself against the double copy, the extinction between 1 m and 2 m past DistOffset (a two-point check), within 1e-3 relative.
        if(n==1.0){const double amount2=double(RtFogDistance(RtFogLaw::Authored,*record,float(offset+2.0),float(offset+2.0)));
            const double code_ext=-(std::log(1.0-amount2)-std::log(1.0-amount)),copy_ext=-(log_d(offset+2.0)-log_d(offset+1.0));
            Require(close(code_ext,copy_ext,copy_ext*1e-3),"fog near: RtFogDistance's extinction between 1 m and 2 m past DistOffset equals the double copy's (1e-3 relative)");}}}
    // A constant light's means equal it within 1e-5 with the near medium, n = 1, 2 and 4, on a horizontal and a rising ray, at k = 1 and 2.
    for(const float n:{1.f,2.f,4.f})for(const float k:{1.f,2.f})for(const std::array<float,3>& wdir:{std::array<float,3>{0.f,0.f,1.f},std::array<float,3>{0.4f,0.3f,1.f}}){
        const std::array<float,4> ramp{0.f,0.f,0.f,12.f};std::array<RtFogLight,kRtFogSlices> light{},mean_d{},mean_h{};
        for(uint32_t j=0;j<kRtFogSlices;++j)light[j].value={0.7f,0.2f,1.3f,0.45f};
        RtFogSolve(RtFogLaw::Authored,firelink,ramp,12.f,wdir,light,nullptr,mean_d,mean_h,k,nullptr,nullptr,n);
        bool constant=true;for(uint32_t j=0;j<kRtFogSlices;++j)constant=constant && close(mean_d[j].value[0],0.7,1e-5) && close(mean_d[j].value[1],0.2,1e-5) && close(mean_d[j].value[2],1.3,1e-5) && close(mean_d[j].value[3],0.45,1e-5);
        Require(constant,"fog near: a constant light's means are that constant with the near medium");}
    // An upward ray (wdir.xz = 0) past DistOffset keeps T_near(DistOffset): its horizontal metric stays at 0 (DS3's law adds nothing), the sphere stops at DistOffset, so the cells past it (faces from 17,
    // z of 15.04 m) have no weight: the means hold from there, while the near medium's inside cells still weigh (the means differ from n = 0's).
    {const std::array<float,4> ramp{0.f,0.f,0.f,12.f};std::array<RtFogLight,kRtFogSlices> light{},near_d{},near_h{},plain_d{},plain_h{};
        for(uint32_t j=0;j<kRtFogSlices;++j)light[j].value={1.f+float(j),0.f,0.f,0.f};
        const std::array<float,3> up{0.f,1.f,0.f};
        RtFogSolve(RtFogLaw::Authored,firelink,ramp,12.f,up,light,nullptr,near_d,near_h,1.f,nullptr,nullptr,1.f);
        RtFogSolve(RtFogLaw::Authored,firelink,ramp,12.f,up,light,nullptr,plain_d,plain_h);
        Require(RtFogNearTransmittance(firelink,1000.f,1.f)==RtFogNearTransmittance(firelink,15.f,1.f) && RtFogSliceZ(17.f)>15.f && RtFogSliceZ(16.f)<15.f &&
            near_d[63].value[0]==near_d[16].value[0] && near_d[16].value[0]>1.f && near_d[16].value[0]<17.f && plain_d[16].value[0]==17.f,
            "fog near: an upward ray past DistOffset keeps T_near(DistOffset), its means hold from the sphere's edge");}
}
void FogMatter() {
    const auto close=[](double a,double b,double tolerance){return std::fabs(a-b)<=tolerance;};
    // The noise: the raw function has period 8 on each axis and the texture's wrap (lattice 8, the texel 64) is its texel 0.
    {bool periodic=true;
        for(const double x:{0.0,0.3,1.7,3.9,7.99})for(const double y:{0.0,2.2,5.5})for(const double z:{0.1,4.4,7.0})
            periodic=periodic && close(RtFogNoiseRaw(x+8.0,y,z),RtFogNoiseRaw(x,y,z),1e-9) && close(RtFogNoiseRaw(x,y+8.0,z),RtFogNoiseRaw(x,y,z),1e-9) && close(RtFogNoiseRaw(x,y,z+8.0),RtFogNoiseRaw(x,y,z),1e-9) &&
                close(RtFogNoiseRaw(x-8.0,y,z),RtFogNoiseRaw(x,y,z),1e-9);
        Require(periodic,"fog matter: the noise has period 8 lattice cells on every axis");
        bool wrap=true;const double step=double(kRtFogNoisePeriod)/double(kRtFogNoiseSize);
        for(uint32_t i=0;i<kRtFogNoiseSize;i+=9)for(uint32_t j=0;j<kRtFogNoiseSize;j+=13)
            wrap=wrap && close(RtFogNoiseRaw(8.0,i*step,j*step),RtFogNoiseRaw(0.0,i*step,j*step),1e-9) && close(RtFogNoiseRaw(i*step,8.0,j*step),RtFogNoiseRaw(i*step,0.0,j*step),1e-9) &&
                close(RtFogNoiseRaw(i*step,j*step,8.0),RtFogNoiseRaw(i*step,j*step,0.0),1e-9);
        Require(wrap,"fog matter: the texel past the last (the period's wrap) equals texel 0 on each axis");}
    const auto values=RtFogNoiseValues();
    Require(values.size()==size_t(kRtFogNoiseSize)*kRtFogNoiseSize*kRtFogNoiseSize,"fog matter: the noise texture is 64^3");
    {double sum=0,sum_squares=0,top=0;for(const float v:values){sum+=v;sum_squares+=double(v)*v;top=(std::max)(top,std::fabs(double(v)));}
        const double mean=sum/double(values.size()),deviation=std::sqrt(sum_squares/double(values.size())-mean*mean);
        Require(std::fabs(mean)<1e-3,"fog matter: the noise has a zero mean (1e-3)");
        Require(close(top,1.0,1e-6),"fog matter: the noise's largest |n| is 1");
        Require(deviation>0.05 && deviation<0.7,"fog matter: the noise varies (its deviation is neither flat nor all extreme)");}
    const auto bytes=RtFogNoiseBytes();
    {Require(bytes.size()==values.size(),"fog matter: one byte a texel");
        Require(bytes==RtFogNoiseBytes(),"fog matter: the same bytes twice (the fixed seed)");
        double sum=0,top=0;for(const uint8_t b:bytes){const double n=double(b)/255.0*2.0-1.0;sum+=n;top=(std::max)(top,std::fabs(n));}
        Require(std::fabs(sum/double(bytes.size()))<1e-3 && top>1.0-1.0/255.0 && top<=1.0+1e-9,"fog matter: the stored bytes keep the zero mean and the unit maximum (to a quantum)");}
    // The octaves: the wavelengths 24, 8.9, 3.3 m, rotations orthonormal, the wind phase of the first octave (R = identity: x 0.8 x 0.8 t / 192, z 0.8 x 0.6 t / 192 periods) back at its offset after 300 s in x.
    Require(close(RtFogOctaveLambda(0),24.0,1e-4) && close(RtFogOctaveLambda(1),24.0/2.7,1e-3) && close(RtFogOctaveLambda(2),24.0/2.7/2.7,1e-3),"fog matter: the octaves' wavelengths 24 / 2.7^o");
    for(uint32_t o=0;o<kRtFogOctaves;++o){bool orthonormal=true;
        for(int r=0;r<3;++r)for(int c=0;c<3;++c){double dot=0;for(int i=0;i<3;++i)dot+=double(kRtFogRotNumbers[9*o+3*r+i])*double(kRtFogRotNumbers[9*o+3*c+i]);orthonormal=orthonormal && close(dot,r==c?1.0:0.0,2e-5);}
        Require(orthonormal,"fog matter: each octave's rotation is orthonormal");}
    {const auto start=RtFogWindPhase(0,0.0),later=RtFogWindPhase(0,300.0);
        Require(close(start[0],0.13,1e-6) && close(start[1],0.71,1e-6) && close(start[2],0.37,1e-6),"fog matter: the wind phase at time 0 is the octave's offset");
        Require(close(later[0],0.13,1e-3) && close(later[1],0.71,1e-6) && close(later[2],0.62,1e-3),"fog matter: octave 0's phase after 300 s (x back to its offset after one whole period, z 0.37 - 0.75 wrapped to 0.62: the phase falls, the features move along +W)");
        // The rise, tested apart from the code's constant: octave o's phase is frac(offset + R_o (W_o t) / (8 lambda_o)), W_o = (0.8 x factor x 0.8, rise, 0.8 x factor x 0.6) with the rise 0.15 m/s on octave 2 and 0 on
        // the others (the literals here, not kRtFogRise): it fails if the rise is 0, and the vertical component of octaves 0 and 1 is nil (octave 0's R is the identity: its y phase never moves).
        const auto expected=[&](uint32_t o,double t,double rise,int i){const double factor[3]={1.0,1.6,2.4},w[3]={0.8*factor[o]*0.8,rise,0.8*factor[o]*0.6};
            double lambda=24.0;for(uint32_t n=0;n<o;++n)lambda/=2.7;
            double moved=0;for(int c=0;c<3;++c)moved+=double(kRtFogRotNumbers[9*o+3*i+c])*w[c];
            const double offsets[3][3]={{0.13,0.71,0.37},{0.58,0.24,0.89},{0.31,0.93,0.52}};moved=offsets[o][i]-moved*t/(8.0*lambda);return moved-std::floor(moved);};
        bool matches=true,rise_seen=false;
        for(uint32_t o=0;o<kRtFogOctaves;++o)for(const double t:{37.0,100.0,1234.5}){const auto ph=RtFogWindPhase(o,t);
            for(int i=0;i<3;++i){matches=matches && close(ph[i],expected(o,t,o==2?0.15:0.0,i),2e-4);
                if(o==2 && std::fabs(double(ph[i])-expected(o,t,0.0,i))>1e-3 && std::fabs(double(ph[i])-expected(o,t,0.0,i))<0.999)rise_seen=true;}}
        Require(matches && rise_seen && close(RtFogWindPhase(0,1234.5)[1],0.71,1e-6),"fog matter: the wind phases are the offset plus R W t / (8 lambda), the third octave's 0.15 m/s rise in them and the first two octaves' vertical component nil");
        // The sign, apart from the formula above: the shader samples N(R P / (8 lambda) + phase), so a feature at the world point P0 sits where R P / (8 lambda) = R P0 / (8 lambda) - (phase(t) - phase(0)); it moves by +W dt
        // when phase(t + dt) - phase(t) = -R W dt / (8 lambda) (modulo the period): checked on each octave with the wind's literals, the third octave's rise included.
        {bool along=true;const double dt=0.5;
            for(uint32_t o=0;o<kRtFogOctaves;++o){const auto before=RtFogWindPhase(o,40.0),after=RtFogWindPhase(o,40.0+dt);const double factor[3]={1.0,1.6,2.4},w[3]={0.8*factor[o]*0.8,o==2?0.15:0.0,0.8*factor[o]*0.6};
                double lambda=24.0;for(uint32_t n=0;n<o;++n)lambda/=2.7;
                for(int i=0;i<3;++i){double rw=0;for(int c=0;c<3;++c)rw+=double(kRtFogRotNumbers[9*o+3*i+c])*w[c];
                    double step=double(after[i])-double(before[i]);step-=std::round(step);along=along && close(step,-rw*dt/(8.0*lambda),2e-5);}}
            Require(along,"fog matter: the phase falls by R W dt / (8 lambda) (a feature moves by +W dt; octave 2 rises)");}
        bool in_range=true;
        for(uint32_t o=0;o<kRtFogOctaves;++o)for(const double t:{0.0,12.5,1.0e5,3.0e6}){const auto ph=RtFogWindPhase(o,t);for(int i=0;i<3;++i)in_range=in_range && ph[i]>=0.f && ph[i]<1.f;}
        Require(in_range,"fog matter: the phases stay in [0, 1) over a long session");}
    // g(y): 2.5 at the ground, 1 at the layer's top (1 m) and above (H = 1 / ln 2.5); faded to 1 between 80 and 160 m of view depth.
    Require(close(RtFogGroundFactor(0.f),2.5,1e-4) && close(RtFogGroundFactor(1.0f),1.0,1e-6) && close(RtFogGroundFactor(1.7f),1.0,1e-6) && close(RtFogGroundFactor(12.f),1.0,1e-6) && close(RtFogGroundFactor(0.5f),std::exp(0.5/1.091357),1e-4) && RtFogGroundFactor(0.5f)>1.f && RtFogGroundFactor(0.5f)<2.5f,"fog matter: g(0) = 2.5, g(1) = g(1.7) = 1, g(12) = 1 (never below 1), and the exponential between");
    Require(close(RtFogGroundFaded(0.f,50.f),RtFogGroundFactor(0.f),1e-6) && close(RtFogGroundFaded(0.f,80.f),RtFogGroundFactor(0.f),1e-6) &&
        close(RtFogGroundFaded(0.f,120.f),0.5*(RtFogGroundFactor(0.f)+1.0),1e-5) && close(RtFogGroundFaded(0.f,160.f),1.0,1e-6) && close(RtFogGroundFaded(0.f,500.f),1.0,1e-6),"fog matter: g fades to 1 between 80 and 160 m of view depth");
    // The solve with m. A varying light, the three records and both laws, at k = 1 and 1.5.
    const std::array<float,4> firelink{0.256f,15.f,1.f/60.f,0.f},road{0.35f,15.f,1.f/30.f,0.f},irithyll{0.7f,0.5f,1.f/1000.f,0.f},ramp{1.f,-15.f,-0.01318f/2.f,12.f};
    // A light that changes sharply between slices (a three-cell cycle of 1, 0.05 and 0.4 in the first channel and its mirrors in the others) and an oblique column (horizontal 1.044, full 1.063): the m = 1 identity must hold cell by cell.
    std::array<RtFogLight,kRtFogSlices> light{};for(uint32_t j=0;j<kRtFogSlices;++j){const float a=j%3==0?1.f:j%3==1?0.05f:0.4f;light[j].value={a,1.f-a,0.5f*a,0.25f+0.5f*a};}
    const std::array<float,3> oblique{0.3f,-0.2f,1.f};const float horizontal=std::sqrt(0.3f*0.3f+1.f),full=std::sqrt(0.3f*0.3f+0.2f*0.2f+1.f);
    for(const auto* record:{&firelink,&road,&irithyll})for(const auto law:{RtFogLaw::Authored,RtFogLaw::Uniform})for(const float k:{1.f,1.5f}){
        std::array<RtFogLight,kRtFogSlices> plain_d{},plain_h{},one_d{},one_h{},const_d{},const_h{},step_d{},step_h{};
        std::array<float,kRtFogSlices> ones{},constant{},step{},ratio_one{},ratio_constant{},ratio_step{};ones.fill(1.f);constant.fill(1.7f);for(uint32_t j=0;j<kRtFogSlices;++j)step[j]=j<32?2.f:1.f;
        RtFogSolve(law,*record,ramp,12.f,oblique,light,nullptr,plain_d,plain_h,k);
        RtFogSolve(law,*record,ramp,12.f,oblique,light,nullptr,one_d,one_h,k,&ones,&ratio_one);
        RtFogSolve(law,*record,ramp,12.f,oblique,light,nullptr,const_d,const_h,k,&constant,&ratio_constant);
        RtFogSolve(law,*record,ramp,12.f,oblique,light,nullptr,step_d,step_h,k,&step,&ratio_step);
        bool same_means=true,unit_ratio=true,constant_ratio=true,between=true,twice=true;
        for(uint32_t j=0;j<kRtFogSlices;++j){
            // Tolerance 5e-4 on the distance means: the weights differ by the cap a (they cancel in the mean) and are two float exponentials' difference; over a weight sum of at least 1e-3 and a unit step in the light
            // that is at most about 1e-4. The cells before the medium holds 1e-3 of its amount are skipped (the 1e-6 weight threshold falls differently with the weights times a: the mean there is one cell's light).
            const double z_face=RtFogSliceZ(float(j+1)),amount=1.0-std::pow(1.0-double(RtFogDistance(law,*record,float(z_face*horizontal),float(z_face*full))),double(k));
            for(int c=0;c<4;++c){same_means=same_means && (amount<1e-3 || close(one_d[j].value[c],plain_d[j].value[c],5e-4)) && close(one_h[j].value[c],plain_h[j].value[c],1e-6);}
            unit_ratio=unit_ratio && close(ratio_one[j],1.0,1e-4);
            {const auto tau_at=[&](uint32_t face){const float z=RtFogSliceZ(float(face));return double(k)*-std::log((std::max)(1.0-double(RtFogDistance(law,*record,z*horizontal,z*full)),1e-6));};   // k x the authored optical depth to the face (the oblique column: x = z horizontal, s = z full)
                const double next=tau_at(j+1),expected=next<1e-6?1.7:1.7+(1.0-1.7)*tau_at(0)/next;   // the first 0.5 m keep the authored amount (tau' starts at tau(z_0): none under the authored law's offset, some under the uniform law)
                constant_ratio=constant_ratio && close(ratio_constant[j],expected,2e-4);
                if(j<30)twice=twice && close(ratio_step[j],next<1e-6?2.0:2.0-tau_at(0)/next,2e-4);}   // m = 2 over the first 32 cells: tau' = tau(z_0) + 2 (tau - tau(z_0))
            between=between && ratio_step[j]>=1.f-1e-4f && ratio_step[j]<=2.f+1e-4f;
            }
        Require(same_means,"fog matter: with m = 1 the means are today's (distance to 5e-4 past the first 1e-3 of the medium, height exactly), a sharp light, an oblique column, both laws, k 1 and 1.5, and ...");
        Require(unit_ratio,"fog matter: ... R = 1");
        Require(constant_ratio,"fog matter: a constant m = c gives R = c (beyond the first 0.5 m, which keep the authored amount: c + (1 - c) tau(z_0) / tau)");
        Require(between && twice && ratio_step[63]>1.f+1e-3f && ratio_step[63]<2.f-1e-3f,"fog matter: a step in m (2 over the first 32 cells, 1 beyond) gives R of 2 up to it and between 1 and 2 after; the optical depths telescope");}
    // The self-shadow's samples: each step the middle of its width, 24 m in all (DESIGN-MATTER §3).
    {double edge=0;bool middles=true;for(int i=0;i<4;++i){middles=middles && close(kRtFogShadowSteps[i],edge+0.5*kRtFogShadowWidths[i],1e-6);edge+=kRtFogShadowWidths[i];}
        Require(middles && close(edge,24.0,1e-6),"fog matter: the self-shadow's steps 1.5, 4.5, 9, 18 are the middles of the widths 3, 3, 6, 12 (24 m)");}
    // A cell of count 0 still advances tau' (its optical depth) and adds no light: the last face's ratio is the same with or without the count, the means differ.
    {std::array<float,kRtFogSlices> m{};m.fill(1.4f);std::array<uint8_t,kRtFogSlices> counted{};counted.fill(1);counted[20]=0;
        std::array<RtFogLight,kRtFogSlices> a_d{},a_h{},b_d{},b_h{};std::array<float,kRtFogSlices> ra{},rb{};
        RtFogSolve(RtFogLaw::Authored,road,ramp,12.f,{0.f,0.f,1.f},light,nullptr,a_d,a_h,1.f,&m,&ra);
        RtFogSolve(RtFogLaw::Authored,road,ramp,12.f,{0.f,0.f,1.f},light,&counted,b_d,b_h,1.f,&m,&rb);
        Require(close(ra[63],rb[63],1e-6) && std::fabs(a_d[63].value[0]-b_d[63].value[0])>1e-4f,"fog matter: a cell of count 0 still advances the optical depth and adds no light");}
}
// I-0144 12.1, D-0339 F5: the dust of closed places (rt_fog.h's RtFogDust*): the level's mode bits, the openness's share, the extinction, the drift phase, the column's integral and the composite.
void FogDust() {
    const auto close=[](double a,double b,double tolerance){return std::fabs(a-b)<=tolerance;};
    // The level: the mask's two bits above the shift give 0, 1, 2, 4 (the extinction's factor); the mask collides with no other bit of the fog's mode word.
    {const float expected[4]={0.f,1.f,2.f,4.f};bool levels=true;
        for(uint32_t k=0;k<4;++k)levels=levels && RtFogDustLevel(k<<kRtFogDustShift)==expected[k];
        Require(levels && RtFogDustLevel(0x1234u&~kRtFogDustMask)==0.f && kRtFogDustMask==(3u<<kRtFogDustShift),"fog dust: the level 0, 1, 2, 3 of the mode's two bits is the factor 0, 1, 2, 4");
        const uint32_t others=kRtFogReset|kRtFogUniform|kRtFogIdentity|kRtFogNoCull|kRtFogLocal|kRtFogLocalUnshadowed|kRtFogSky|kRtFogViewMask|kRtFogNoise|kRtFogGround|kRtFogSelfShadow|kRtFogNoiseStrong|
            kRtFogPlace|kRtFogLocalDoseMask|kRtFogPlaceLevel|kRtFogMotes|0xFFu;
        Require((kRtFogDustMask&others)==0,"fog dust: the level's mask collides with no other bit of the mode (low bits, view, matter, place, local dose, place level, motes)");}
    // The openness: 1 below kRtFogOpenLo, 0 above kRtFogOpenHi, linear between (0.04 is the middle of 0.02 and 0.06).
    Require(close(RtFogDustClosed(0.f),1.0,1e-6) && close(RtFogDustClosed(0.02f),1.0,1e-6) && close(RtFogDustClosed(0.06f),0.0,1e-6) && close(RtFogDustClosed(0.04f),0.5,1e-5) && close(RtFogDustClosed(1.f),0.0,1e-6),
        "fog dust: the closed share is 1 at 0.02 and below, 0 at 0.06 and above, 0.5 at 0.04 (i144-fs3: the interiors 0, i144-fs4: the Grand Archives' walled courtyard 0.10)");
    // The extinction: level x sigma x closed x max(0, 1 + A n); the noise's -1 leaves 1 - A, and never below 0.
    {const uint32_t level1=1u<<kRtFogDustShift;
        Require(close(RtFogDustSigmaOf(level1,0.f,0.f),double(kRtFogDustSigma),1e-9) && close(RtFogDustSigmaOf(level1,0.f,-1.f),double(kRtFogDustSigma)*(1.0-double(kRtFogDustA)),1e-8) &&
            close(RtFogDustSigmaOf(3u<<kRtFogDustShift,0.f,0.f),4.0*double(kRtFogDustSigma),1e-9) && RtFogDustSigmaOf(0,0.f,0.f)==0.f && RtFogDustSigmaOf(level1,1.f,0.f)==0.f,
            "fog dust: the extinction is sigma at n 0, sigma (1 - A) at n -1, 4 sigma at level 3, none at level 0 or in the open");
        bool never_negative=true;for(const float n:{-5.f,-2.f,-1.f,-0.5f,0.f,1.f})never_negative=never_negative && RtFogDustSigmaOf(level1,0.f,n)>=0.f;
        Require(never_negative && RtFogDustSigmaOf(level1,0.f,-2.f)==0.f,"fog dust: the extinction is never negative (n -2 is clamped to 0)");}
    // The reach: whole to 30 m, half at 35 m, none from 40 m (the literals here).
    Require(RtFogOpenRead(0.f)==1.f && RtFogOpenRead(1.f)==0.f && close(RtFogOpenRead(1.25f),0.25,1e-6) && RtFogOpenRead(std::nanf(""))==1.f,"fog dust: the stored openness is 1 + the share, unwritten (0) or not finite read as open");
    Require(RtFogDustReach(0.f)==1.f && RtFogDustReach(30.f)==1.f && close(RtFogDustReach(35.f),0.5,1e-6) && RtFogDustReach(40.f)==0.f && RtFogDustReach(500.f)==0.f,
        "fog dust: the reach keeps the dust whole to 30 m, half at 35 m, none from 40 m");
    // The drift phase: 0.47 at time 0, then 0.47 - W t / (8 lambda) d with W 0.05 m/s, lambda 2.5 m, d (0.8, 0.6): at 100 s 0.25 of a period along d, x 0.47 - 0.2, z 0.47 - 0.15 (the literals here, not the constants); y fixed.
    {const auto start=RtFogDustPhase(0.0),later=RtFogDustPhase(100.0);
        Require(close(start[0],0.47,1e-6) && close(start[1],0.47,1e-6) && close(start[2],0.47,1e-6),"fog dust: the phase at time 0 is 0.47 on the three axes");
        Require(close(later[0],0.27,1e-5) && close(later[1],0.47,1e-6) && close(later[2],0.32,1e-5),"fog dust: the phase after 100 s moves x and z along minus the wind's direction (0.27, 0.47, 0.32), not y");
        const auto wrapped=RtFogDustPhase(1.0e6);bool inside=true;for(const float v:wrapped)inside=inside && v>=0.f && v<1.f;
        Require(inside,"fog dust: the phase stays in [0, 1) at a long time");}
    // fog_solve's column: a uniform extinction and light give the light everywhere and the optical depth sigma x the path; a cell without a sample adds its extinction and no light.
    {std::array<float,kRtFogSlices> sigma{};sigma.fill(0.01f);std::array<std::array<float,3>,kRtFogSlices> light{};for(auto& l:light)l={1.f,2.f,3.f};
        std::array<std::array<float,4>,kRtFogSlices> out{},out_not{};std::array<uint8_t,kRtFogSlices> counted{};counted.fill(1);
        RtFogDustSolve(sigma,1.f,light,nullptr,out);
        bool uniform=true;for(uint32_t j=0;j<kRtFogSlices;++j)uniform=uniform && close(out[j][0],1.0,1e-5) && close(out[j][1],2.0,1e-5) && close(out[j][2],3.0,1e-5);
        // The optical depth: sigma x the path to 30 m whole, then faded to none at 40 m (the reach at each cell centre), constant past it.
        double depth=0;uint32_t last_dusty=0;
        for(uint32_t j=0;j<kRtFogSlices;++j){const double z0=RtFogSliceZ(float(j)),z1=RtFogSliceZ(float(j+1)),mid=0.5*(z0+z1);depth+=0.01*(z1-z0)*(mid<=30?1.0:mid>=40?0.0:(40-mid)/10);if(mid<40)last_dusty=j;}
        bool held=true;for(uint32_t j=last_dusty+1;j<kRtFogSlices;++j)held=held && out[j][3]==out[last_dusty][3];
        Require(uniform && std::fabs(double(out[kRtFogSlices-1][3])-depth)<=1e-4*depth && held && last_dusty+1<kRtFogSlices,
            "fog dust: a uniform light is the mean everywhere; the optical depth is sigma x the path whole to 30 m, faded to 40 m, and stops there");
        {uint32_t j=0;while(j+1<kRtFogSlices && 0.5*(RtFogSliceZ(float(j+1))+RtFogSliceZ(float(j+2)))<=30.0)++j;
            Require(close(out[j][3],0.01*(double(RtFogSliceZ(float(j+1)))-double(RtFogSliceZ(0.f))),1e-4),"fog dust: before 30 m the optical depth is sigma x the path, whole");}
        counted[20]=0;light[20]={100.f,100.f,100.f};RtFogDustSolve(sigma,1.f,light,&counted,out_not);
        bool kept=true;for(uint32_t j=0;j<kRtFogSlices;++j)kept=kept && close(out_not[j][0],1.0,1e-5) && close(out_not[j][1],2.0,1e-5) && close(out_not[j][2],3.0,1e-5);
        Require(kept && close(out_not[kRtFogSlices-1][3],out[kRtFogSlices-1][3],1e-5),"fog dust: a cell without a sample adds no light (the mean stays {1, 2, 3}) and still adds its optical depth");}
    // The composite: no dust leaves DS3's value as it is; a thick dust leaves its lit albedo and no transmittance.
    {const std::array<float,4> applied{0.3f,0.2f,0.1f,0.6f};const auto clear=RtFogWithDust(applied,{5.f,6.f,7.f,0.f}),thick=RtFogWithDust(applied,{5.f,6.f,7.f,50.f});
        Require(clear[0]==applied[0] && clear[1]==applied[1] && clear[2]==applied[2] && clear[3]==applied[3],"fog dust: a zero optical depth returns DS3's value unchanged");
        Require(thick[3]<1e-6f && close(thick[0],double(kRtFogDustAlbedo)*5.0,1e-4) && close(thick[1],double(kRtFogDustAlbedo)*6.0,1e-4) && close(thick[2],double(kRtFogDustAlbedo)*7.0,1e-4),
            "fog dust: a thick dust (optical depth 50) leaves alpha 0 and the albedo times its light");}
}
// I-0144 12.1, D-0339 F6: the motes (rt_fog.h's RtFogMote*): the mode bit, the hash's range and spread, the field's drift and its wrap, a grain's weight.
void FogMotes() {
    const auto close=[](double a,double b,double tolerance){return std::fabs(a-b)<=tolerance;};
    {const uint32_t others=kRtFogReset|kRtFogUniform|kRtFogIdentity|kRtFogNoCull|kRtFogLocal|kRtFogLocalUnshadowed|kRtFogSky|kRtFogViewMask|kRtFogNoise|kRtFogGround|kRtFogSelfShadow|kRtFogNoiseStrong|
            kRtFogPlace|kRtFogLocalDoseMask|kRtFogPlaceLevel|kRtFogDustMask|0xFFu;
        Require((kRtFogMotes&others)==0 && (kRtFogMotes&(kRtFogMotes-1))==0,"fog motes: the mode bit is a single bit that collides with no other");
        Require((kRtFogMoteGainMask&(others|kRtFogMotes))==0 && kRtFogMoteGainMask==(3u<<kRtFogMoteGainShift) && RtFogMoteGainOf(0)==1.f && RtFogMoteGainOf(1u<<kRtFogMoteGainShift)==4.f && RtFogMoteGainOf(2u<<kRtFogMoteGainShift)==16.f
            && RtFogMoteGainOf(3u<<kRtFogMoteGainShift)==64.f && RtFogMoteShareOf(3u<<kRtFogMoteGainShift)==kRtFogMoteShareFine && RtFogMoteShareOf(2u<<kRtFogMoteGainShift)==kRtFogMoteShare && RtFogMoteShareOf(0)==kRtFogMoteShare,
            "fog motes: the gain level's two bits collide with no other and give x1, x4, x16, the fine arm x64 with its own share");}
    // The fine arm's mote: its brightness from the floor (u 0) to floor + top (u 1), u^12 between (half at u = 0.5^(1/12)), its mean over u near floor + top / 13; its twinkle in [base, base + rise],
    // base + rise at the sine's top, base at its bottom, its mean over a period base + rise x 3 / 8 (the grains v3's square); the swirl within kRtFogMoteSwirl on each axis, each axis free of its own coordinate
    // and moved by both others (an ABC flow, divergence-free: neighbouring motes turn together); the second hash; the strict gate.
    {double mean=0,twinkle=0;const int n=4096;for(int i=0;i<n;++i){mean+=RtFogMoteFineBright((i+0.5f)/n);twinkle+=RtFogMoteFineTwinkle(float(i)/n*6.2831853f/kRtFogMoteTwinkleRate,0.f,0.f);}
        const double half=std::pow(0.5,1.0/12.0);
        Require(RtFogMoteFineBright(0.f)==kRtFogMoteFineFloor && close(RtFogMoteFineBright(1.f),double(kRtFogMoteFineFloor+kRtFogMoteFineTop),1e-6) && close(RtFogMoteFineBright(float(half)),kRtFogMoteFineFloor+0.5*kRtFogMoteFineTop,1e-4)
            && close(mean/n,kRtFogMoteFineFloor+kRtFogMoteFineTop/13.0,1e-3),"fog motes: the fine arm's brightness, the floor to floor + top as u^12, its mean");
        Require(close(RtFogMoteFineTwinkle(0.f,0.f,0.25f),double(kRtFogMoteTwinkleBase+kRtFogMoteTwinkleRise),1e-5) && close(RtFogMoteFineTwinkle(0.f,0.f,0.75f),kRtFogMoteTwinkleBase,1e-5)
            && close(twinkle/n,kRtFogMoteTwinkleBase+kRtFogMoteTwinkleRise*0.375,1e-3),
            "fog motes: the fine arm's twinkle, base to base + rise, its mean over a period");
        const auto s=RtFogMoteSwirl({0.3f,-1.2f,2.5f},7.f),moved_x=RtFogMoteSwirl({1.3f,-1.2f,2.5f},7.f),moved_y=RtFogMoteSwirl({0.3f,-0.2f,2.5f},7.f),moved_z=RtFogMoteSwirl({0.3f,-1.2f,3.5f},7.f),origin=RtFogMoteSwirl({0.f,0.f,0.f},0.f);
        bool bounded_s=true;for(int i=-20;i<=20;++i)for(int k=0;k<4;++k){const auto v=RtFogMoteSwirl({0.37f*i,-0.53f*i+k,0.29f*k-0.11f*i},1.3f*i+k);for(const float c:v)bounded_s=bounded_s && std::fabs(c)<=kRtFogMoteSwirl;}
        const double mid=0.5*kRtFogMoteSwirl;   // at the origin and time 0: the sines 0, the cosines 1
        Require(bounded_s && moved_x[0]==s[0] && moved_y[1]==s[1] && moved_z[2]==s[2] && moved_y[0]!=s[0] && moved_z[0]!=s[0] && moved_z[1]!=s[1] && moved_x[1]!=s[1] && moved_x[2]!=s[2] && moved_y[2]!=s[2]
            && close(origin[0],mid,1e-7) && close(origin[1],mid,1e-7) && close(origin[2],mid,1e-7),
            "fog motes: the fine arm's swirl (an ABC flow), within its amplitude, each axis free of its own coordinate and moved by both others, half the amplitude at the origin");
        // The swirl stays in the mote's 10 cm cell (both bands draw 10 cm cells' motes): its home's margin (the lower kRtFogMoteHomeLo and the upper 1 - lo - span, in cells of kRtFogMoteCellFine) larger than the amplitude; the far cube twice the fine one (its eight sub-cubes); each band's walk bound covers a diagonal ray's cubes across the band (floor(sqrt 3 x its length / its cube) + 4); the neighbours' footprint of kRtFogMoteFootprint sigmas holds the cut kRtFogMoteCut (rt_reflect.hlsl's FogMotes); the defocus at most 1 keeps a cube's widest footprint at its far end.
        Require(kRtFogMoteSwirl<(std::min)(kRtFogMoteHomeLo,1.f-kRtFogMoteHomeLo-kRtFogMoteHomeSpan)*kRtFogMoteCellFine && kRtFogMoteDriftFine>0.f && kRtFogMoteCellFine>0.f && double(kRtFogMoteStepsFine)>=std::floor(std::sqrt(3.0)*(kRtFogMoteReachFine+kRtFogMoteSeam)/kRtFogMoteCellFine)+4.0
            && kRtFogMoteCellFar==2.f*kRtFogMoteCellFine && kRtFogMoteSeam>0.f && kRtFogMoteReachFar>kRtFogMoteReachFine+kRtFogMoteSeam+1.f
            && double(kRtFogMoteStepsFar)>=std::floor(std::sqrt(3.0)*(kRtFogMoteReachFar-kRtFogMoteReachFine)/kRtFogMoteCellFar)+4.0
            && kRtFogMoteReach<=kRtFogMoteReachFar && kRtFogMoteCut>0.f && std::sqrt(2.0*std::log(1.0/double(kRtFogMoteCut)))<=double(kRtFogMoteFootprint) && kRtFogMoteDefocus<=1.f && kRtFogMoteDriftFine*kRtFogMoteDrift<=0.25f,
            "fog motes: the fine arm's swirl inside its 10 cm cell's margin (both bands' motes), the far cube twice the fine one (its eight sub-cubes), the levels' reach within the far reach fog_apply passes the sky's pixels, the neighbours' footprint (kRtFogMoteFootprint sigmas) past the cut's, the defocus at most 1 (size x distance growing with the distance), the seam positive and the far band's last-metre fade past it, each band's walk bound past a diagonal ray's cubes across the band (the near to the fine reach and the seam, the far from the fine reach to the far reach), its drift at most 25 cm/s");
        // The swarm (rt_fog.h's RtFogMoteCluster, RtFogMoteFade): in [0, 1], a function of the cube and the time, 0 or 1 at a lattice node as its hash is below the low or above the high
        // threshold (the smoothstep of the node's own value), continuous across a lattice boundary, moved by the time; the fade 0 outside the cloud's share, 1 a fade's width inside.
        {bool inside=true,moved=false;double below=0,above=0;const int span=int(kRtFogMoteClusterCubes);
            for(int x=-40;x<40;++x)for(int z=-40;z<40;z+=3){const float c=RtFogMoteCluster(x,7,z,0.f),later=RtFogMoteCluster(x,7,z,10.f);inside=inside && c>=0.f && c<=1.f && later>=0.f && later<=1.f;
                moved=moved || c!=later;below+=c==0.f?1:0;above+=c==1.f?1:0;}
            float jump=0.f;for(int x=-40;x<40;++x)jump=(std::max)(jump,std::fabs(RtFogMoteClusterValue(x+1,3,5,1.f)-RtFogMoteClusterValue(x,3,5,1.f)));   // the value noise's step a cube, at most its weights' slope 1.5 over a node's span (the step review's L8)
            const float node=RtFogMoteHash(kRtFogMoteClusterOffX,kRtFogMoteClusterOffY,kRtFogMoteClusterOffZ)[3];
            Require(inside && moved && below>0 && above>0 && jump<=1.5f/kRtFogMoteClusterCubes+1e-4f && span>1 && close(RtFogMoteCluster(0,0,0,0.f),RtFogSmoothStep(kRtFogMoteClusterLo,kRtFogMoteClusterHi,node),2e-3)
                && RtFogMoteFade(0.5f*kRtFogMoteShareFine,0.4f)==0.f && RtFogMoteFade(0.f,0.f)==0.f && RtFogMoteFade(0.f,1.f)==1.f && close(RtFogMoteFade(0.5f*kRtFogMoteShareFine,0.5f+0.5f*kRtFogMoteFade),0.5,1e-5),
                "fog motes: the swarm's clouds in [0, 1], empty and full regions, moved by the time, the node's smoothstep, no jump across the lattice; the fade 0 outside, 1 inside");}
        // The grains v3: the size kRtFogMoteSizeFine past the focus, x (1 + defocus) at the eye, between in proportion.
        Require(RtFogMoteFineSize(kRtFogMoteFocusNear)==kRtFogMoteSizeFine && RtFogMoteFineSize(10.f)==kRtFogMoteSizeFine && close(RtFogMoteFineSize(0.f),double(kRtFogMoteSizeFine*(1.f+kRtFogMoteDefocus)),1e-6)
            && close(RtFogMoteFineSize(0.5f*kRtFogMoteFocusNear),double(kRtFogMoteSizeFine*(1.f+0.5f*kRtFogMoteDefocus)),1e-6),"fog motes: the grains v3's size, its defocus");
        // The grains v6: the motes' places by the view key's area (1AABBxxxx as the ShadowParam keys read, run i144-fg8; AABBxxxx too): the Grand Archives (m34_01) at any id, not another map, not a cutscene file's area, not none.
        Require(RtFogMotePlace(134010000u) && RtFogMotePlace(134010010u) && RtFogMotePlace(34010000u) && RtFogMotePlace(34019999u) && !RtFogMotePlace(134000000u) && !RtFogMotePlace(135000000u) && !RtFogMotePlace(140000000u)
            && !RtFogMotePlace(39000000u) && !RtFogMotePlace(234010000u) && !RtFogMotePlace(0xFFFFFFFFu) && !RtFogMotePlace(0u) && !RtFogMotePlace(3401u),"fog motes: the places (the Grand Archives alone, by the view key's area)");
        // The mist by place (Thomas 2026-12-06 14:55): the Road (m33_00) the matter (3), the High Wall (m30_00) and the Peak (m32_00) none (D-0352, D-0348), by the view key's area as the motes' places
        // read it; an unlisted map, a cutscene file's area, no key: 0 (the default's level); area A first, then B (Lothric Castle: D-0352's Require below).
        Require(RtFogMistPlaceLevel(133000000u)==3u && RtFogMistPlaceLevel(33000000u)==3u && RtFogMistPlaceLevel(133009999u)==3u && RtFogMistPlaceLevel(130000000u)==kRtFogMistPlaceNone && RtFogMistPlaceLevel(130000010u)==kRtFogMistPlaceNone
            && RtFogMistPlaceLevel(131000000u)==0u && RtFogMistPlaceLevel(134010000u)==0u && RtFogMistPlaceLevel(140000000u)==0u && RtFogMistPlaceLevel(233000000u)==0u && RtFogMistPlaceLevel(0xFFFFFFFFu)==0u && RtFogMistPlaceLevel(0u)==0u
            && RtFogMistViewLevel(133000000u,130000000u)==3u && RtFogMistViewLevel(130000000u,133000000u)==kRtFogMistPlaceNone && RtFogMistViewLevel(131000000u,133000000u)==3u && RtFogMistViewLevel(131000000u,140000000u)==0u
            && RtFogMistViewLevel(0u,0u)==0u && RtFogMistPlaceLevel(30000000u)==kRtFogMistPlaceNone && RtFogMistPlaceLevel(230000000u)==0u
            && RtFogMistPlaceLevel(132000000u)==kRtFogMistPlaceNone && RtFogMistPlaceLevel(232000000u)==0u && RtFogMistViewLevel(132000000u,133000000u)==kRtFogMistPlaceNone && RtFogMistViewLevel(131000000u,132000000u)==kRtFogMistPlaceNone && RtFogMistViewLevel(133000000u,132000000u)==3u,"fog mist: the levels by place (the Road 3, the High Wall none (D-0352), the Peak none (D-0348), else 0; area A first)");
        // D-0350: no mist at Irithyll (m37_00) and in the Painted World of Ariandel (m45_00, Snowfield and the chapel one key), as at the Peak.
        Require(RtFogMistPlaceLevel(137000000u)==kRtFogMistPlaceNone && RtFogMistPlaceLevel(145000000u)==kRtFogMistPlaceNone && RtFogMistPlaceLevel(37000000u)==kRtFogMistPlaceNone
            && RtFogMistPlaceLevel(237000000u)==0u && RtFogMistPlaceLevel(245000000u)==0u && RtFogMistPlaceLevel(138000000u)==0u && RtFogMistPlaceLevel(146000000u)==0u
            && RtFogMistViewLevel(145000000u,133000000u)==kRtFogMistPlaceNone && RtFogMistFrameLevel(1u,true,RtFogMistViewLevel(137000000u,137000000u))==0u,"fog mist: none at Irithyll and in m45 (D-0350)");
        // D-0352: none at the High Wall (m30_00) and in Lothric Castle (m30_01, its keys 130010000), area A first; the frame's level 0 there; the Undead Settlement (m31_00) and the Grand Archives' block (m30_01 is not m34) unchanged.
        Require(RtFogMistPlaceLevel(130010000u)==kRtFogMistPlaceNone && RtFogMistPlaceLevel(30010000u)==kRtFogMistPlaceNone && RtFogMistPlaceLevel(230010000u)==0u && RtFogMistPlaceLevel(130020000u)==0u
            && RtFogMistViewLevel(130010000u,133000000u)==kRtFogMistPlaceNone && RtFogMistFrameLevel(1u,true,RtFogMistViewLevel(130010000u,130010000u))==0u && RtFogMistFrameLevel(1u,true,RtFogMistViewLevel(130000000u,130000000u))==0u
            && RtFogMistPlaceLevel(131000000u)==0u && RtFogMistPlaceLevel(134010000u)==0u,"fog mist: none at the High Wall and in Lothric Castle (D-0352)");
        // D-0350, the cover by place: half at Irithyll and in m45, 1 elsewhere (a cutscene file's area 2xxxxxxxx: the defaults in a cutscene, none, another map); area A first; the frame's dose only by place
        // and on (0 stays 0: off or a failed pipeline; a test dose held everywhere).
        Require(RtCoverPlaceFactor(137000000u)==0.5f && RtCoverPlaceFactor(145000000u)==0.5f && RtCoverPlaceFactor(45000000u)==0.5f && RtCoverPlaceFactor(133000000u)<0.f
            && RtCoverPlaceFactor(245000010u)<0.f && RtCoverPlaceFactor(237000000u)<0.f && RtCoverPlaceFactor(232000010u)<0.f && RtCoverPlaceFactor(0xFFFFFFFFu)<0.f && RtCoverPlaceFactor(0u)<0.f
            && RtCoverViewFactor(145000000u,133000000u)==0.5f && RtCoverViewFactor(133000000u,137000000u)==0.5f && RtCoverViewFactor(133000000u,130000000u)==1.f && RtCoverViewFactor(0u,0u)==1.f
            && RtCoverFrameDose(1.f,true,RtCoverViewFactor(145000000u,145000000u))==0.5f && RtCoverFrameDose(1.f,true,1.f)==1.f && RtCoverFrameDose(1.f,false,0.5f)==1.f
            && RtCoverFrameDose(0.5f,false,0.5f)==0.5f && RtCoverFrameDose(0.f,true,0.5f)==0.f && RtCoverViewFactor(245000030u,245000030u)==1.f && RtCoverViewFactor(237000000u,237000000u)==1.f,"cover: the dose by place (D-0350)");
        // The cutscene's gate (the D-0350 final review's L6): a cutscene's frame on m45's or m37's keys keeps the configured dose; play takes the place's; a cutscene file's keys,
        // an unlisted place and a test dose in play none.
        Require(RtCoverViewDose(1.f,true,false,145000000u,145000000u)==0.5f && RtCoverViewDose(1.f,true,true,145000000u,145000000u)==1.f && RtCoverViewDose(1.f,true,true,137000000u,133000000u)==1.f
            && RtCoverViewDose(1.f,true,false,133000000u,137000000u)==0.5f && RtCoverViewDose(1.f,false,false,145000000u,145000000u)==1.f && RtCoverViewDose(0.5f,false,true,145000000u,145000000u)==0.5f
            && RtCoverViewDose(1.f,true,false,245000010u,245000010u)==1.f && RtCoverViewDose(0.f,true,false,145000000u,145000000u)==0.f && RtPlaceTablesValid()
            && RtCoverViewDose(1.f,true,false,133000000u,130000000u)==1.f && RtCoverViewDose(0.5f,false,false,145000000u,145000000u)==0.5f,"cover: the cutscene's gate, play at an unlisted place, a test dose in play and the tables (D-0350 L5, L6)");
        // I-0144 RESULT-20, the cover's fade (D-0355's default; no-rt-cover-fade.flag the step): the first frame takes the target whole; a factor's unit a kRtCoverFadeSeconds (3 s: m37's half dose in 1.5 s); a load's gap (kRtFogPlaceGapMs) takes it whole;
        // a non-finite or negative dt moves nothing; never past the target; an out-of-range target taken as it is (the caller's factors are in (0, 1]).
        {Require(RtCoverFadeStep(-1.f,0.5f,16.0)==0.5f && RtCoverFadeStep(0.5f,1.f,750.0)==0.75f && RtCoverFadeStep(0.5f,1.f,1500.0)==1.f && RtCoverFadeStep(0.5f,1.f,kRtFogPlaceGapMs)==1.f && RtCoverFadeStep(1.f,0.5f,750.0)==0.75f
            && RtCoverFadeStep(0.5f,1.f,std::nan(""))==0.5f && RtCoverFadeStep(0.5f,1.f,-5.0)==0.5f && RtCoverFadeStep(0.9f,1.f,2999.0)==1.f && RtCoverFadeStep(0.6f,0.5f,2999.0)==0.5f
            && RtCoverFadeStep(2.f,1.f,16.0)==1.f && RtCoverFadeStep(0.5f,-1.f,16.0)==-1.f,"cover fade: the step toward the place's factor (RESULT-20)");}
        // D-0350, the local families by place: m45's effect lights (bit 6, LightFamily::Effect) on the original's casters, none elsewhere (its cutscenes included); area A first, listed or not.
        Require(RtLocalNoAddedPlaceFamilies(145000000u)==(1u<<6u) && RtLocalNoAddedPlaceFamilies(45000000u)==(1u<<6u) && RtLocalNoAddedPlaceFamilies(137000000u)==0u
            && RtLocalNoAddedPlaceFamilies(245000000u)==0u && RtLocalNoAddedPlaceFamilies(237000000u)==0u && RtLocalNoAddedPlaceFamilies(0xFFFFFFFFu)==0u && RtLocalNoAddedViewFamilies(133000000u,145000000u)==(1u<<6u)
            && RtLocalNoAddedViewFamilies(145000000u,133000000u)==(1u<<6u) && RtLocalNoAddedViewFamilies(137000000u,133000000u)==0u && RtLocalNoAddedViewFamilies(0u,0u)==0u,"local lights: the families by place (D-0350)");
        // The frame's level: the place's only with the mist on and by place; a level flag (by place off), the mist off (0) and no place keep the startup's; the shared decoder.
        Require(RtFogMistFrameLevel(1u,true,3u)==3u && RtFogMistFrameLevel(1u,true,1u)==1u && RtFogMistFrameLevel(1u,true,0u)==1u && RtFogMistFrameLevel(1u,false,3u)==1u
            && RtFogMistFrameLevel(4u,false,3u)==4u && RtFogMistFrameLevel(0u,true,3u)==0u && RtFogMistFrameLevel(0u,false,3u)==0u
            && RtFogMistFrameLevel(1u,true,kRtFogMistPlaceNone)==0u && RtFogMistBits(RtFogMistFrameLevel(1u,true,kRtFogMistPlaceNone))==0u && RtFogMistFrameLevel(1u,false,kRtFogMistPlaceNone)==1u && RtFogMistFrameLevel(3u,false,kRtFogMistPlaceNone)==3u
            && RtFogAreaAabb(133000000u)==3300u && RtFogAreaAabb(33000000u)==3300u && RtFogAreaAabb(233000000u)==0u && RtFogAreaAabb(999999u)==0u && RtFogAreaAabb(0xFFFFFFFFu)==0u,
            "fog mist: the frame's level (the place's only by place and on) and the view key's map block");
        // The place level's fade (RtFogMistFade, the final review's M2): from level 1 to the banks over kRtFogMistFadeSeconds (the banks' bits, the normal mist's share 1 - weight), back the same way;
        // the first frame, another level (0, 2, 4) and a reset take the level whole; the gap clamped as the place's weight's; the other bits kept.
        {float share=-1.f,other=9.f;const uint32_t keep=kRtFogContrast|kRtFogFarLight;
            Require(RtFogMistFade(kRtFogMist|keep,share,16.0,other)==(kRtFogMist|keep) && share==0.f && other==0.f,"fog mist fade: the first frame takes level 1 whole");
            uint32_t m=RtFogMistFade(kRtFogMistMatter|keep,share,1500.0,other);
            Require(m==(kRtFogMistMatter|keep) && std::fabs(share-0.5f)<1e-6f && std::fabs(other-0.5f)<1e-6f,"fog mist fade: half way to the banks after half the fade, the banks' bits and the normal mist's half");
            m=RtFogMistFade(kRtFogMist|keep,share,750.0,other);
            Require(m==(kRtFogMistMatter|keep) && std::fabs(share-0.25f)<1e-6f && std::fabs(other-0.75f)<1e-6f,"fog mist fade: turned back toward level 1 from where it stood, still the banks' bits");
            m=RtFogMistFade(kRtFogMist|keep,share,750.0,other);
            Require(m==(kRtFogMist|keep) && share==0.f && other==0.f,"fog mist fade: level 1 reached, its own bits, no share");
            m=RtFogMistFade(kRtFogMistMatter,share,1.0e9,other);
            Require(m==kRtFogMistMatter && share==1.f && other==0.f,"fog mist fade: a load's gap (clamped to kRtFogPlaceGapMs, past the fade) takes the banks whole");
            share=0.f;m=RtFogMistFade(kRtFogMistMatter,share,1000.0*double(kRtFogMistFadeSeconds),other);
            Require(m==kRtFogMistMatter && share==1.f && other==0.f,"fog mist fade: the fade's whole length in one frame, the banks whole");
            Require(RtFogMistFade(kRtFogContrast,share,16.0,other)==kRtFogContrast && share==-1.f && other==0.f && RtFogMistFade(kRtFogMistMatter,share,16.0,other)==kRtFogMistMatter && share==1.f && other==0.f,
                "fog mist fade: a frame without the mist (a cutscene's) resets it, the next level taken whole");
            share=0.5f;Require(RtFogMistFade(kRtFogMistStrong,share,16.0,other)==kRtFogMistStrong && share==-1.f && other==0.f && RtFogMistFade(kRtFogMistMatter|kRtFogMistBold,share,16.0,other)==(kRtFogMistMatter|kRtFogMistBold) && share==-1.f,
                "fog mist fade: levels 2 and 4 (test flags) not faded, the weight reset");
            share=0.f;Require(RtFogMistFade(kRtFogMistMatter|keep,share,std::nan(""),other)==(kRtFogMist|keep) && share==0.f && other==0.f,"fog mist fade: a non-finite dt (or 0) moves nothing: the level it stood at, not the frame's");
            share=1.f;m=RtFogMistFade(kRtFogMist,share,750.0,other);
            Require(m==kRtFogMistMatter && std::fabs(share-0.75f)<1e-6f && std::fabs(other-0.25f)<1e-6f,"fog mist fade: from the banks steady toward level 1, the banks' bits and the normal mist's quarter after a quarter of the fade");
            Require(RtFogMistFade(kRtFogMistMatter|kRtFogMistBold,share,16.0,other)==(kRtFogMistMatter|kRtFogMistBold) && share==-1.f && other==0.f,"fog mist fade: level 4 mid-fade resets the weight, its bits untouched");}
        // The second hash: the cube moved by kRtFogMoteOwn*, a function of the cube, apart from the first; the unsigned sum wraps at the int range's end as the shader's.
        const auto own=RtFogMoteFineOwn(3,-7,11);
        Require(own==RtFogMoteHash(3+kRtFogMoteOwnX,-7+kRtFogMoteOwnY,11+kRtFogMoteOwnZ) && own!=RtFogMoteHash(3,-7,11) && RtFogMoteFineOwn(2147483647,0,0)==RtFogMoteHash(int32_t(0x80000000u+uint32_t(kRtFogMoteOwnX-1)),kRtFogMoteOwnY,kRtFogMoteOwnZ),
            "fog motes: the fine arm's second hash as defined (the cube moved by its offsets, wrapping; its tie to the shader is the build's parity check of the offsets)");
        // The strict gate: none to 12 times the ambient, whole from 48 times, its middle at 30; the bit collides with no other.
        {const float lo=kRtFogMoteBeamStrictLo,hi=kRtFogMoteBeamStrictHi;
        Require(lo>kRtFogMoteBeamLo && hi>kRtFogMoteBeamHi && RtFogMoteBeam(lo,1.f,true)==0.f && RtFogMoteBeam(hi,1.f,true)==1.f && close(RtFogMoteBeam(0.5f*(lo+hi),1.f,true),0.5,1e-6) && RtFogMoteBeam(kRtFogMoteBeamHi,1.f,false)==1.f
            && RtFogMoteBeam(hi,std::numeric_limits<float>::quiet_NaN(),true)==0.f,"fog motes: the strict gate, 0 to its low ratio, 1 from its high, both above the default's");}
        const uint32_t taken=kRtFogReset|kRtFogUniform|kRtFogIdentity|kRtFogNoCull|kRtFogLocal|kRtFogLocalUnshadowed|kRtFogSky|kRtFogViewMask|kRtFogNoise|kRtFogGround|kRtFogSelfShadow|kRtFogNoiseStrong|
            kRtFogPlace|kRtFogLocalDoseMask|kRtFogPlaceLevel|kRtFogDustMask|kRtFogMotes|kRtFogMoteGainMask|kRtFogFarLight|0xFFu;
        Require((kRtFogMoteStrict&taken)==0 && (kRtFogMoteStrict&(kRtFogMoteStrict-1))==0,"fog motes: the strict gate's bit is a single bit that collides with no other");
        // D-0339 F7 (rt_fog.h's RtFogContrastFactor, RtFogContrastLuma): its bit single and free; the factor 1 without Contrast or at L 1, 1 - C on a black pixel, 1 + C (L - 1) above, never below 0;
        // DS3's luminance weights summing to 1.
        Require((kRtFogContrast&(taken|kRtFogMoteStrict))==0 && (kRtFogContrast&(kRtFogContrast-1))==0 && RtFogContrastFactor(0.f,0.2f)==1.f && RtFogContrastFactor(0.7f,1.f)==1.f
            && close(RtFogContrastFactor(0.7f,0.f),0.3,1e-6) && close(RtFogContrastFactor(0.5f,3.f),2.0,1e-6) && RtFogContrastFactor(1.5f,0.f)==0.f
            && close(RtFogContrastLuma({1.f,1.f,1.f}),1.0,1e-5) && close(RtFogContrastLuma({0.f,1.f,0.f}),double(kRtFogContrastLumaG),1e-7)
            && RtFogContrastLuma({-1.f,-1.f,-1.f})==0.f && RtFogContrastLuma({std::numeric_limits<float>::quiet_NaN(),0.f,0.f})==-1.f && RtFogContrastLuma({0.f,std::numeric_limits<float>::infinity(),0.f})==-1.f && RtFogContrastFactor(0.5f,-1.f)==1.f,
            "fog contrast: DS3's factor, its floor at 0, its luminance (held at 0, -1 on a non-finite pixel as fog_apply's)");
        Require((kRtFogCovered&(taken|kRtFogMoteStrict|kRtFogContrast))==0 && (kRtFogCovered&(kRtFogCovered-1))==0 && kRtFogCoverReach>0.f && kRtFogMoteConeSin>0.f && kRtFogMoteConeSin<1.f,"fog covered: its bit single and free, the grains' cone tilted inside the hemisphere");
        // D-0339 F3, the mist: its two bits single and free; none without them; the layer whole on the ground in a wisp, falling with the height, the floor between the wisps, strong x K.
        Require((kRtFogMist&(taken|kRtFogMoteStrict|kRtFogContrast|kRtFogCovered))==0 && (kRtFogMistStrong&(taken|kRtFogMoteStrict|kRtFogContrast|kRtFogCovered|kRtFogMist))==0
            && (kRtFogMist&(kRtFogMist-1))==0 && (kRtFogMistStrong&(kRtFogMistStrong-1))==0 && RtFogMistSigmaOf(0u,1.f,0.f)==0.f
            && close(RtFogMistShape(1.f,0.f),1.0,1e-6) && close(RtFogMistShape(-1.f,0.f),double(kRtFogMistFloor),1e-6) && close(RtFogMistShape(1.f,kRtFogMistH),std::exp(-1.0),1e-6)
            && RtFogMistShape(0.f,1.f)<RtFogMistShape(0.f,0.5f) && close(RtFogMistSigmaOf(kRtFogMist,1.f,0.f),double(kRtFogMistSigma),1e-7)
            && close(RtFogMistSigmaOf(kRtFogMistStrong,1.f,0.f),double(kRtFogMistSigma*kRtFogMistStrongK),1e-7) && kRtFogMistLo<kRtFogMistHi && kRtFogMistReach>kRtFogMistFade
            && close(kRtFogMistWindX*kRtFogWindDirection[1],double(kRtFogMistWindZ*kRtFogWindDirection[0]),1e-6) && close(kRtFogMistWindX*kRtFogWindDirection[0]+kRtFogMistWindZ*kRtFogWindDirection[1],0.6,1e-6),
            "fog mist: its bits, its layer, its wisps' floor, its strength, its wind's direction and speed");
        // D-0339 F3 v3, the mist's matter (rt_fog.h's RtFogBankSigmaOf, RtFogMistBits, RtFogBankPhase, RtFogBankOutdoors): the bold bit single and free (the matter is both level bits);
        // the levels' bits; the normal law silent under the matter; on the ground the whole layer in a bank, none in a gap, none past its reach or high above; a wisp's whole
        // extinction on the ground, none between the wisps or past their reach; none through the eye; the bold arm x K; the phase's mean 1 and forward; outdoors only; the shadow and up steps the middles of their widths.
        {double phase_mean=0;for(int i=0;i<20000;++i)phase_mean+=RtFogBankPhase(-1.f+(float(i)+0.5f)*2.f/20000.f)/20000.0;
            bool middles=true;float edge=0;for(int i=0;i<3;++i){middles=middles && close(kRtFogBankShadowSteps[i],double(edge+0.5f*kRtFogBankShadowWidths[i]),1e-6);edge+=kRtFogBankShadowWidths[i];}
            edge=0;for(int i=0;i<2;++i){middles=middles && close(kRtFogBankUpSteps[i],double(edge+0.5f*kRtFogBankUpWidths[i]),1e-6);edge+=kRtFogBankUpWidths[i];}
            const uint32_t matter=kRtFogMistMatter,bold=kRtFogMistMatter|kRtFogMistBold;
            Require((kRtFogMistBold&(taken|kRtFogMoteStrict|kRtFogContrast|kRtFogCovered|kRtFogMist|kRtFogMistStrong))==0 && (kRtFogMistBold&(kRtFogMistBold-1))==0
                && RtFogMistBits(0u)==0u && RtFogMistBits(1u)==kRtFogMist && RtFogMistBits(2u)==kRtFogMistStrong && RtFogMistBits(3u)==matter && RtFogMistBits(4u)==bold
                && RtFogBankOn(matter) && RtFogBankOn(bold) && !RtFogBankOn(kRtFogMist) && !RtFogBankOn(kRtFogMistStrong) && RtFogMistSigmaOf(matter,1.f,0.f)==0.f && RtFogMistSigmaOf(bold,1.f,0.f)==0.f
                && RtFogBankSigmaOf(kRtFogMist,0.f,1.f,1.f,0.f,0.f)==0.f && RtFogBankSigmaOf(0u,0.f,1.f,1.f,0.f,0.f)==0.f
                && close(RtFogBankSigmaOf(matter,0.f,1.f,-1.f,0.f,kRtFogBankWispNear1),double(kRtFogBankSigma),1e-6) && RtFogBankSigmaOf(matter,0.f,-1.f,-1.f,0.f,kRtFogBankWispNear1)==0.f
                && RtFogBankSigmaOf(matter,0.f,1.f,-1.f,0.f,kRtFogBankReach)==0.f && RtFogBankSigmaOf(matter,1.f,1.f,1.f,kRtFogBankWispTop,kRtFogBankWispNear1)==0.f
                && RtFogBankSigmaOf(matter,0.f,1.f,-1.f,0.f,kRtFogBankNear0)==0.f && close(RtFogBankSigmaOf(matter,0.f,1.f,-1.f,0.f,kRtFogBankNear1),double(kRtFogBankSigma),1e-6)
                && RtFogBankSigmaOf(matter,-1.f,1.f,-1.f,kRtFogBankTop0+kRtFogBankEdge,kRtFogBankWispNear1)==0.f && RtFogBankSigmaOf(matter,1.f,1.f,-1.f,kRtFogBankTop0+kRtFogBankEdge,kRtFogBankWispNear1)>0.f
                && RtFogBankSigmaOf(matter,1.f,1.f,-1.f,kRtFogBankTop0+kRtFogBankTop1+kRtFogBankEdge,kRtFogBankWispNear1)==0.f
                && close(RtFogBankSigmaOf(matter,1.f,1.f,-1.f,kRtFogBankTop0+kRtFogBankTop1+0.5f*(2.f*kRtFogBankEdge),kRtFogBankWispNear1,2.f*kRtFogBankEdge),double(kRtFogBankSigma)*0.15625,1e-5)
                && close(RtFogBankSigmaOf(matter,-1.f,1.f,-1.f,1.5f*kRtFogBankTop0,kRtFogBankWispNear1,4.f*kRtFogBankTop0),double(kRtFogBankSigma)*0.15625,1e-5)
                && RtFogBankSigmaOf(matter,-1.f,1.f,-1.f,2.f*kRtFogBankTop0,kRtFogBankWispNear1,4.f*kRtFogBankTop0)==0.f
                && RtFogBankSigmaOf(matter,-1.f,1.f,-1.f,1.1f*kRtFogBankTop0+kRtFogBankEdge,kRtFogBankWispNear1)==0.f && RtFogBankSigmaOf(bold,-1.f,1.f,-1.f,1.1f*kRtFogBankTop0+kRtFogBankEdge,kRtFogBankWispNear1)>0.f
                && close(RtFogBankSigmaOf(matter,0.f,-1.f,1.f,0.f,kRtFogBankWispNear1),double(kRtFogBankWispSigma),1e-6) && RtFogBankSigmaOf(matter,0.f,-1.f,1.f,0.f,kRtFogBankWispReach)==0.f && RtFogBankSigmaOf(matter,0.f,-1.f,1.f,0.f,kRtFogBankWispNear0)==0.f
                && RtFogBankSigmaOf(matter,0.f,-1.f,kRtFogBankWispLo,0.f,kRtFogBankWispNear1)==0.f && RtFogBankSigmaOf(matter,0.f,-1.f,1.f,kRtFogBankWispH,kRtFogBankWispNear1)<RtFogBankSigmaOf(matter,0.f,-1.f,1.f,0.f,kRtFogBankWispNear1)
                && close(RtFogBankSigmaOf(bold,0.f,1.f,-1.f,0.f,kRtFogBankWispNear1),double(kRtFogBankSigma*kRtFogBankBoldK),1e-6) && RtFogBankSigmaOf(bold,0.f,-1.f,kRtFogBankWispLo,0.f,kRtFogBankWispNear1)>0.f
                && close(phase_mean,1.0,2e-3) && RtFogBankPhase(1.f)>RtFogBankPhase(0.f) && RtFogBankPhase(-1.f)<RtFogBankPhase(1.f)
                && RtFogBankOutdoors(0.f)==0.f && RtFogBankOutdoors(1.f)==1.f && RtFogBankOutdoors(kRtFogOpenLo)==0.f && RtFogBankOutdoors(kRtFogOpenHi)==1.f
                && kRtFogBankWindX==kRtFogWindDirection[0] && kRtFogBankWindZ==kRtFogWindDirection[1] && kRtFogBankBreakLo<kRtFogBankBreakHi && kRtFogBankWispLo<kRtFogBankWispHi && kRtFogBankBoldLo<kRtFogBankWispLo
                && kRtFogBankReach>kRtFogBankFade && kRtFogBankWispReach>kRtFogBankWispFade && kRtFogBankWispTop>kRtFogBankWispCap && kRtFogBankWispNear0<kRtFogBankWispNear1 && kRtFogBankNear0<kRtFogBankNear1 && kRtFogBankNear1<=kRtFogBankWispNear1 && kRtFogBankBoldTop>1.1f && kRtFogBankWispNear1<kRtFogBankWispReach-kRtFogBankWispFade && middles,
                "fog banks: their bits, their layer, gaps and top, their wisps, their reaches, the bold arm, the phase, outdoors only, the shadow's steps");}}
    // The fine arm's beam gate: none to kRtFogMoteBeamLo times the ambient, whole from kRtFogMoteBeamHi times it, smoothstep between (its middle 0.5), no division by a zero ambient.
    Require(RtFogMoteBeam(kRtFogMoteBeamLo,1.f)==0.f && RtFogMoteBeam(0.5f*kRtFogMoteBeamLo,1.f)==0.f && RtFogMoteBeam(kRtFogMoteBeamHi,1.f)==1.f && RtFogMoteBeam(40.f,1.f)==1.f && close(RtFogMoteBeam(0.5f*(kRtFogMoteBeamLo+kRtFogMoteBeamHi),1.f),0.5,1e-6)
            && RtFogMoteBeam(1.f,0.f)==1.f && RtFogMoteBeam(0.f,0.f)==0.f && RtFogMoteBeam(5.f,std::numeric_limits<float>::quiet_NaN())==0.f && RtFogMoteBeam(5.f,std::numeric_limits<float>::infinity())==0.f,"fog motes: the fine arm's beam gate, 0 to kRtFogMoteBeamLo times the ambient, 1 from kRtFogMoteBeamHi times it, smooth between");
    // D-0339 F2 (rt_fog.h's RtFogFarLight): its bit collides with no other; nothing changes before kRtFogFarLightNear; past the span a brighter lit colour (rho x J) takes the
    // luminance of rho x ref with its own hue; a darker one stays; the factor linear between (a quarter and a half of the span).
    {const uint32_t others=kRtFogReset|kRtFogUniform|kRtFogIdentity|kRtFogNoCull|kRtFogLocal|kRtFogLocalUnshadowed|kRtFogSky|kRtFogViewMask|kRtFogNoise|kRtFogGround|kRtFogSelfShadow|kRtFogNoiseStrong|
            kRtFogPlace|kRtFogLocalDoseMask|kRtFogPlaceLevel|kRtFogDustMask|kRtFogMotes|kRtFogMoteGainMask|kRtFogMoteStrict|0xFFu;
        Require((kRtFogFarLight&others)==0 && (kRtFogFarLight&(kRtFogFarLight-1))==0,"fog far light: the mode bit is a single bit that collides with no other");
        const std::array<float,3> bright{2.f,1.f,0.5f},ref{0.5f,0.5f,0.5f},dark{0.1f,0.2f,0.3f};
        const auto y=[](const std::array<float,3>& c){return c[0]*0.2126f+c[1]*0.7152f+c[2]*0.0722f;};
        const auto nearby=RtFogFarLight(bright,ref,kRtFogFarLightNear),distant=RtFogFarLight(bright,ref,kRtFogFarLightNear+kRtFogFarLightSpan+10.f),shade=RtFogFarLight(dark,ref,500.f);
        const auto half=RtFogFarLight(bright,ref,kRtFogFarLightNear+0.5f*kRtFogFarLightSpan),quarter=RtFogFarLight(bright,ref,kRtFogFarLightNear+0.25f*kRtFogFarLightSpan);
        const double ratio=double(y(ref)/y(bright)),k=1+0.5*(ratio-1),kq=1+0.25*(ratio-1);   // the step review's L3: two points of the ramp, not the midpoint alone
        Require(nearby==bright && close(y(distant),y(ref),1e-5) && close(distant[0]/distant[2],4.0,1e-4) && shade==dark && close(half[1],k,1e-5) && close(quarter[1],kq,1e-5),
            "fog far light: none before its distance, the reference's luminance and the light's hue past its span, a darker light kept, the factor linear between");}
    // The hash: four values in [0, 1) at every cube, negative ones too; over 32^3 cubes the share below kRtFogMoteShare is near it (the motes' density) and the mean of each value near 0.5.
    {bool inside=true;double below=0,fine=0,mean[4]{};uint32_t n=0;
        for(int32_t x=-16;x<16;++x)for(int32_t y=-16;y<16;++y)for(int32_t z=-16;z<16;++z){const auto h=RtFogMoteHash(x,y,z);++n;
            for(int i=0;i<4;++i){inside=inside && h[i]>=0.f && h[i]<1.f;mean[i]+=h[i];}below+=h[0]<kRtFogMoteShare?1:0;fine+=h[0]<kRtFogMoteShareFine?1:0;}
        bool centred=true;for(const double m:mean)centred=centred && close(m/n,0.5,0.02);
        Require(inside && centred && close(below/n,double(kRtFogMoteShare),0.01) && close(fine/n,double(kRtFogMoteShareFine),0.01),"fog motes: the hash is in [0, 1), centred on 0.5, a mote in about kRtFogMoteShare of the cubes (kRtFogMoteShareFine in the fine arm)");
        const auto a=RtFogMoteHash(3,-7,11),b=RtFogMoteHash(3,-7,11),c=RtFogMoteHash(3,-7,12);
        Require(a==b && a!=c,"fog motes: the hash is a function of the cube alone and changes with it");}
    // The drift: 0 at time 0; at 100 s kRtFogMoteDrift x 100 = 2 m along (0.8, 0.6) and 0.4 m down, wrapped into [0, 256): (1.6, 255.6, 1.2) (the literals here); always in [0, 256).
    {const auto start=RtFogMoteDrift(0.0),later=RtFogMoteDrift(100.0),distant=RtFogMoteDrift(1.0e7);
        Require(start[0]==0.f && start[1]==0.f && start[2]==0.f,"fog motes: no drift at time 0");
        Require(close(later[0],1.6,1e-4) && close(later[1],255.6,1e-4) && close(later[2],1.2,1e-4),"fog motes: the drift after 100 s is (1.6, -0.4 wrapped to 255.6, 1.2) metres");
        bool wrapped=true;for(const float v:distant)wrapped=wrapped && v>=0.f && v<256.f;
        Require(wrapped,"fog motes: the drift stays in [0, 256) metres at a long time");}
    // The weight: 1 on the ray, exp(-1/2) at one size (kRtFogMoteSize x t x angle) from it, 0 for a zero angle or distance.
    {const float t=2.f,angle=0.001f,s=kRtFogMoteSize*t*angle;
        Require(close(RtFogMoteWeight(0.f,t,angle),1.0,1e-6) && close(RtFogMoteWeight(s,t,angle),std::exp(-0.5),1e-5) && RtFogMoteWeight(0.f,0.f,angle)==0.f && RtFogMoteWeight(0.f,t,0.f)==0.f,
            "fog motes: a grain's weight is 1 on the ray, exp(-1/2) at one size, 0 without a size");}
}
// I-0149 T7a (DESIGN-T7 §3; lane B): the medium on a reflected leg (rt_path_medium.h): the gate's value, the taps, the turn toward the leg, DS3's
// weights along the leg against the forward fog's amounts, the counted taps' weighted means, the matter's composition and the output's order.
void PathMedium() {
    const auto close=[](double a,double b,double tolerance){return std::fabs(a-b)<=tolerance;};
    Require(kRtFogPathMedium==1u && kRtFogReset==2u,"path medium: the gate is fog_dims.w's value 1, kRtFogReset's 2 left alone");
    // The taps: one in each of K strata, (i + u) / K of the leg.
    {bool inside=true;const float length=12.f;
        for(uint32_t i=0;i<kRtPathMediumTaps;++i)for(const float u:{0.f,0.37f,0.999f}){const float t=RtPathMediumTap(i,kRtPathMediumTaps,u,length);
            inside=inside && t>=float(i)/kRtPathMediumTaps*length-1e-5f && t<float(i+1)/kRtPathMediumTaps*length;}
        Require(inside && RtPathMediumTap(0,kRtPathMediumTaps,0.f,length)==0.f,"path medium: tap i lies in the leg's stratum i at any jitter in [0, 1)");}
    // The turn: the sun's visibility V = S / (Phi(c_eye) / 4) turned back toward the eye gives fog_solve's light Col0 S + A + Loc; S 0, negative or not finite gives 0.
    {const std::array<float,3> col0{0.8f,0.7f,0.5f},ambient{0.1f,0.2f,0.3f},local{0.05f,0.f,0.02f};const float sun=0.42f;bool identity=true;
        for(const float c:{-1.f,-0.3f,0.f,0.6f,1.f}){const float v=RtPathMediumVisibility(sun,kRtFogG,c);const auto j=RtPathMediumLight(col0,v,kRtFogG,c,ambient,local);
            for(int k=0;k<3;++k)identity=identity && close(j[k],col0[k]*sun+ambient[k]+local[k],1e-5);}
        Require(identity,"path medium: V turned toward the eye's own direction gives back Col0 S + A + Loc (the turn is exact on one sample)");
        Require(RtPathMediumVisibility(0.f,kRtFogG,0.3f)==0.f && RtPathMediumVisibility(-1.f,kRtFogG,0.3f)==0.f && RtPathMediumVisibility(std::nanf(""),kRtFogG,0.3f)==0.f &&
            RtPathMediumVisibility(INFINITY,kRtFogG,0.3f)==0.f,"path medium: a cell without sun (S 0, negative, NaN or infinite) has V 0");
        Require(std::isfinite(RtPathMediumVisibility(sun,1.f,1.f)),"path medium: V stays finite where the phase vanishes (g 1, c 1: Phi at least 1e-6)");
        {const auto j=RtPathMediumLight(col0,1.f,1.f,1.f,ambient,local);
            Require(close(j[0],0.15,1e-6) && close(j[2],0.32,1e-6),"path medium: at g 1, c 1 the leg's phase is 0 as the shader's FogPhase gives it, A + Loc kept (not a NaN zeroing the light)");}
        // Forward scattering: a leg looking toward the sun takes more of it than the eye's sideways view did (g 0.2): Phi(0.2, 1) / Phi(0.2, 0) = (0.96 / 0.64^1.5) / (0.96 / 1.04^1.5).
        const float v=RtPathMediumVisibility(sun,kRtFogG,0.f);const double ratio=std::pow(1.04/0.64,1.5);
        Require(close(RtPathMediumLight(col0,v,kRtFogG,1.f,{},{})[0],col0[0]*sun*ratio,1e-4),"path medium: a leg toward the sun takes the forward lobe's share, Phi(1) / Phi(0) of the eye's");
        const auto bad=RtPathMediumLight(col0,v,kRtFogG,0.f,{std::nanf(""),0.f,0.f},local),negative=RtPathMediumLight(col0,0.f,kRtFogG,0.f,{-5.f,0.1f,0.f},{});
        Require(bad[0]==0.f && bad[1]==0.f && bad[2]==0.f && negative[0]==0.f && close(negative[1],0.1,1e-7),"path medium: a light with a component not finite is 0, a negative component 0 (FogFinite)");}
    // DS3's weights along a leg: the distance weights sum to the forward fog's d at the hit, O the eye (RtForwardFog's horizontal metric); the height weights to its h on a rising ramp.
    {const std::array<float,4> e{0.9f,3.f,1.f/40.f,0.f},hp{0.6f,-2.f,0.05f,10.f};const float origin_y=4.f,camera_y=10.f,length=150.f;
        const std::array<float,3> l{0.6f,0.28f,0.75f};const float n=std::sqrt(l[0]*l[0]+l[1]*l[1]+l[2]*l[2]);const std::array<float,3> u{l[0]/n,l[1]/n,l[2]/n};
        for(const float k:{1.f,2.f}){double sd=0,sh=0;bool positive=true,scaled=true;
            for(uint32_t i=0;i<kRtPathMediumTaps;++i){const auto w=RtPathMediumWeightOf(e,hp,origin_y,camera_y,u,length,i,kRtPathMediumTaps,k);sd+=w.d;sh+=w.h;positive=positive && w.d>=0.f && w.h>=0.f;
                const auto w3=RtPathMediumWeightOf(e,hp,origin_y,camera_y,{l[0]*3.f,l[1]*3.f,l[2]*3.f},length,i,kRtPathMediumTaps,k);scaled=scaled && close(w3.d,w.d,1e-6) && close(w3.h,w.h,1e-6);}
            const float x=length*std::sqrt(u[0]*u[0]+u[2]*u[2]),d1=RtFogDistance(RtFogLaw::Authored,e,x,length),h1=RtFogHeight(hp,origin_y+length*u[1],camera_y);
            const double d=k==1.f?d1:1.0-std::pow(1.0-d1,k),h=k==1.f?h1:1.0-std::pow(1.0-h1,k);
            Require(positive && scaled && close(sd,d,1e-5) && close(sh,h,1e-5) && d>0.1 && h>0.1,
                "path medium: the leg's distance and height weights sum to the forward fog's d and h at the hit, O the eye (DistOffset 3 m, a rising ramp), at density 1 and 2, the direction's length aside");}}
    // The means, computed here by hand: sum w J / sum c w per term (a normalised convolution); a tap of validity 0 adds no light; no valid tap takes the references.
    {const std::vector<RtPathMediumWeight> w{{0.1f,0.4f},{0.3f,0.f},{0.2f,0.1f}};const std::vector<std::array<float,3>> light{{1.f,2.f,3.f},{4.f,5.f,6.f},{7.f,8.f,9.f}};
        const std::array<float,3> rd{90.f,90.f,90.f},rh{70.f,70.f,70.f};
        const auto all=RtPathMediumMeansOf(light,w,{1.f,1.f,1.f},rd,rh);
        // d: (0.1 x 1 + 0.3 x 4 + 0.2 x 7) / 0.6 = 2.7 / 0.6 = 4.5; h: (0.4 x 1 + 0 x 4 + 0.1 x 7) / 0.5 = 2.2 (channel 0); channel 2: d 3.9 / 0.6 = 6.5, h 2.1 / 0.5 = 4.2.
        Require(all.counted_d && all.counted_h && close(all.d[0],4.5,1e-5) && close(all.h[0],2.2,1e-5) && close(all.d[2],6.5,1e-5) && close(all.h[2],4.2,1e-5),
            "path medium: each term's mean is its own weighted mean of the valid taps (d 4.5, h 2.2 on channel 0)");
        const auto skipped=RtPathMediumMeansOf(light,w,{1.f,0.f,1.f},rd,rh);
        // d: (0.1 x 1 + 0.2 x 7) / 0.3 = 5; h unchanged (the skipped tap's h weight is 0): 2.2.
        Require(close(skipped.d[0],5.0,1e-5) && close(skipped.h[0],2.2,1e-5),"path medium: a tap of validity 0 adds neither light nor weight (fog_solve's rule)");
        // A normalised convolution: a tap at a hidden cell's border reads c times its valid cells' light; alone, the mean gives that light back.
        const auto lone=RtPathMediumMeansOf({{2.f,2.5f,3.f}},{{0.3f,0.2f}},{0.5f},rd,rh);
        Require(close(lone.d[0],4.0,1e-5) && close(lone.d[2],6.0,1e-5) && close(lone.h[1],5.0,1e-5),"path medium: a lone tap of validity 0.5 reading half its cells' light gives that light back (the light divided by c, not weighed by it twice)");
        const std::vector<RtPathMediumWeight> w2{{0.1f,0.4f},{0.3f,0.2f},{0.2f,0.1f}};
        const auto half=RtPathMediumMeansOf({{1.f,2.f,3.f},{2.f,2.5f,3.f},{7.f,8.f,9.f}},w2,{1.f,0.5f,1.f},rd,rh);
        // The middle tap reads 0.5 x {4, 5, 6}: d (0.1 x 1 + 0.3 x 2 + 0.2 x 7) / (0.1 + 0.5 x 0.3 + 0.2) = 2.1 / 0.45; h (0.4 x 1 + 0.2 x 2 + 0.1 x 7) / (0.4 + 0.5 x 0.2 + 0.1) = 1.5 / 0.6.
        // Channels 1 and 2: d (0.2 + 0.75 + 1.6) / 0.45, (0.3 + 0.9 + 1.8) / 0.45; h (0.8 + 0.5 + 0.8) / 0.6, (1.2 + 0.6 + 0.9) / 0.6.
        Require(close(half.d[0],2.1/0.45,1e-5) && close(half.h[0],2.5,1e-5) && close(half.d[1],2.55/0.45,1e-5) && close(half.d[2],3.0/0.45,1e-5) &&
            close(half.h[1],2.1/0.6,1e-5) && close(half.h[2],2.7/0.6,1e-5),"path medium: a fractional validity scales its tap's d and h weights in the denominators, per channel");
        const auto nan_valid=RtPathMediumMeansOf(light,w,{std::nanf(""),1.f,1.f},rd,rh),over=RtPathMediumMeansOf(light,w,{2.f,1.f,1.f},rd,rh);
        // NaN: the first tap skipped, d (0.3 x 4 + 0.2 x 7) / 0.5 = 5.2, h (0.1 x 7) / 0.1 = 7; 2 read as 1: the first case's 4.5 and 2.2.
        // Channel 2: NaN d (1.8 + 1.8) / 0.5 = 7.2, h 0.9 / 0.1 = 9; over: 6.5 and 4.2. A negative validity: the NaN case's values.
        const auto negative=RtPathMediumMeansOf(light,w,{-1.f,1.f,1.f},rd,rh);
        Require(close(nan_valid.d[0],5.2,1e-5) && close(nan_valid.h[0],7.0,1e-5) && close(nan_valid.d[2],7.2,1e-5) && close(nan_valid.h[2],9.0,1e-5) &&
            close(over.d[0],4.5,1e-5) && close(over.h[0],2.2,1e-5) && close(over.d[2],6.5,1e-5) && close(over.h[2],4.2,1e-5) &&
            close(negative.d[0],5.2,1e-5) && close(negative.h[2],9.0,1e-5),"path medium: a validity not finite or negative is 0, above 1 is 1, per channel");
        const auto faint=RtPathMediumMeansOf(light,w,{1e-7f,1e-7f,1e-7f},rd,rh);
        Require(!faint.counted_d && !faint.counted_h && faint.d==rd && faint.h==rh,"path medium: a positive sum c w at most 1e-6 takes the references");
        const auto none=RtPathMediumMeansOf(light,w,{0.f,0.f,0.f},rd,rh);
        Require(!none.counted_d && !none.counted_h && none.d==rd && none.h==rh,"path medium: no valid tap takes ref_d and ref_h");}
    // The matter, against weights computed here: sum w' J / sum c w', w' = exp(-tau before) (1 - exp(-sigma dt)); each family's light with its phase, the banks' sun visibility and their up
    // factor on the ambient alone; a mixed tap shared by extinction; a tap of validity 0 keeps its extinction and adds no light; a light with a component not finite is 0 whole
    // (FogFinite), its tap's weight kept; an extinction not finite counted 0; every channel checked (colours not grey).
    {const std::array<float,3> col0{1.f,0.9f,0.8f};const float dt=2.f,c=0.4f,af=0.8f,ab=0.9f;
        const double pf=RtFogPhase(kRtFogG,c)*0.25,pb=RtFogBankPhase(c)*0.25;
        const std::array<float,3> a0{0.1f,0.2f,0.05f},a1{0.2f,0.1f,0.3f},l1{0.4f,0.1f,0.f},a2{0.1f,0.15f,0.05f},l2{0.05f,0.f,0.1f};
        std::vector<RtPathMediumMatterTap> taps(4);
        taps[0]={0.03f,0.f,0.5f,0.5f,1.f,a0,{0.f,0.f,0.f},1.f};
        taps[1]={0.f,0.12f,0.3f,0.075f,0.5f,a1,l1,1.f};
        taps[2]={0.02f,0.06f,0.6f,0.3f,0.8f,a2,l2,0.5f};
        taps[3]={0.05f,0.f,1.f,1.f,1.f,{9.f,9.f,9.f},{0.f,0.f,0.f},0.f};
        const double s0=0.03,s1=0.12,s2=0.08,s3=0.05,t1=s0*dt,t2=t1+s1*dt;
        const double w0=1.0-std::exp(-s0*dt),w1=std::exp(-t1)*(1-std::exp(-s1*dt)),w2=std::exp(-t2)*(1-std::exp(-s2*dt)),c2=0.5;
        const auto light0=[&](int k){return af*(col0[k]*0.5*pf+a0[k]);};
        const auto light1=[&](int k){return ab*(col0[k]*0.075*pb+a1[k]*0.5+l1[k]);};
        const auto light2=[&](int k){return (af*0.02*(col0[k]*0.6*pf+a2[k]+l2[k])+ab*0.06*(col0[k]*0.3*pb+a2[k]*0.8+l2[k]))/0.08;};
        const auto m=RtPathMediumMatter(taps,dt,col0,kRtFogG,c,af,ab);bool channels=true;
        for(int k=0;k<3;++k)channels=channels && close(m[k],(w0*light0(k)+w1*light1(k)+w2*light2(k))/(w0+w1+c2*w2),1e-5);
        Require(close(m[3],(s0+s1+s2+s3)*dt,1e-6) && channels,
            "path medium: the matter's light is sum w' J / sum c w', w' = exp(-tau before) (1 - exp(-sigma dt)), a bank's up factor on its ambient alone, a mixed tap shared by extinction, per channel");
        auto broken=taps;broken[1].ambient={std::nanf(""),0.1f,0.3f};broken[3].sigma_f=std::nanf("");
        const auto b=RtPathMediumMatter(broken,dt,col0,kRtFogG,c,af,ab);bool zeroed=true;
        for(int k=0;k<3;++k)zeroed=zeroed && close(b[k],(w0*light0(k)+w2*light2(k))/(w0+w1+c2*w2),1e-5);
        Require(zeroed && close(b[3],(s0+s1+s2)*dt,1e-6),"path medium: a light with one component not finite is 0 on every channel, its tap's weight kept; an extinction not finite counts 0");
        bool flat=true;for(const float bad_dt:{0.f,-1.f,std::nanf(""),INFINITY}){const auto f=RtPathMediumMatter(taps,bad_dt,col0,kRtFogG,c,af,ab);flat=flat && f[0]==0.f && f[1]==0.f && f[2]==0.f && f[3]==0.f;}
        Require(flat,"path medium: a leg of length 0, negative or not finite has no matter (no negative depth, no NaN)");
        // A lone bank tap at a hidden cell's border (c 0.5, up 1) reads half of its valid cell's V 0.6, V e^(-tau_sun) 0.15, A and Loc: Mbar is the valid cell's bank light.
        const std::vector<RtPathMediumMatterTap> border{{0.f,0.1f,0.3f,0.075f,1.f,{0.1f,0.05f,0.15f},{0.2f,0.05f,0.f},0.5f}};
        const auto lone=RtPathMediumMatter(border,dt,col0,kRtFogG,c,af,ab);bool back=true;
        for(int k=0;k<3;++k)back=back && close(lone[k],ab*(col0[k]*0.15*pb+a1[k]+l1[k]),1e-5);
        Require(back,"path medium: a lone half-valid bank tap gives its valid cell's bank light back (the banks' sun visibility one read, linear in c)");
        auto negative=taps;negative[2].validity=-1.f;const auto nv=RtPathMediumMatter(negative,dt,col0,kRtFogG,c,af,ab);bool skipped=true;
        for(int k=0;k<3;++k)skipped=skipped && close(nv[k],(w0*light0(k)+w1*light1(k))/(w0+w1),1e-5);
        Require(skipped && close(nv[3],(s0+s1+s2+s3)*dt,1e-6),"path medium: a tap of negative validity adds no light, its extinction kept");
        auto faint=taps;for(auto& t:faint)t.validity=1e-7f;const auto fm=RtPathMediumMatter(faint,dt,col0,kRtFogG,c,af,ab);
        Require(fm[0]==0.f && fm[1]==0.f && fm[2]==0.f && close(fm[3],(s0+s1+s2+s3)*dt,1e-6),"path medium: a positive sum c w' at most 1e-6 gives no matter light, its depth kept");
        std::vector<RtPathMediumMatterTap> clear(3);for(auto& t:clear){t.validity=1.f;t.visibility=0.5f;}
        const auto none=RtPathMediumMatter(clear,dt,col0,kRtFogG,c,af,ab);
        Require(none[3]==0.f && none[0]==0.f,"path medium: no matter, no optical depth and no light");}
    // The output: no matter is DS3's composite in FogEval's order (RtFogOutput blended on the arrived light); a thick matter leaves its light.
    {const std::array<float,3> arrived{2.f,1.f,0.5f},cd{0.3f,0.3f,0.4f},ch{0.2f,0.25f,0.3f};const float d=0.35f,h=0.2f;
        const auto plain=RtPathMediumOutput(arrived,d,h,cd,ch,{0.f,0.f,0.f,0.f}),ds3=RtFogBlend(arrived,RtFogOutput(d,h,cd,ch));
        const auto thick=RtPathMediumOutput(arrived,d,h,cd,ch,{0.6f,0.5f,0.4f,60.f});
        Require(close(plain[0],ds3[0],1e-6) && close(plain[1],ds3[1],1e-6) && close(plain[2],ds3[2],1e-6),"path medium: without matter the leg's output is DS3's two lerps in the composite's order");
        Require(close(thick[0],0.6,1e-6) && close(thick[2],0.4,1e-6),"path medium: a thick matter leaves its mean light");}
    // DESIGN-T7 §2.3 (c), the identity: with J the reference light at every tap (each tap reading c times it, c its validity, some taps outside the volume), Contrast
    // on with L the arrived light's (F7) and the far light off, the leg (RtPathMediumLeg, FogLeg end to end) equals RtForwardFog with the reflecting point as the eye, on
    // 1,000 legs (random origins, hits, records with Contrast 0 to 1, density 1 or 2, a falling or rising height ramp); under RT_FOG_IDENTITY too, whatever the taps read.
    // Contrast's floor at 0 (FogTermColours') never met here (1 + C (L - 1) >= 1 - C >= 0): the one named difference.
    {uint32_t state=0x7A31C5u;const auto next=[&](float low,float high){state=state*1664525u+1013904223u;return low+(high-low)*float(state>>8)/16777216.f;};
        float worst=0.f,worst_identity=0.f;uint32_t outside=0,taps=0;
        for(int leg=0;leg<1000;++leg){
            RtPathMediumLegIn in;in.camera_y=next(-50.f,50.f);in.k=leg%3==2?2.f:1.f;in.u=next(0.f,0.999f);in.g=kRtFogG;
            in.origin={next(-20.f,20.f),next(-30.f,30.f),next(-20.f,20.f)};in.hit={next(-300.f,300.f),next(-200.f,100.f),next(-300.f,300.f)};
            in.rows[1]={next(0.02f,1.f),next(0.02f,1.f),next(0.02f,1.f),next(0.f,1.f)};in.rows[4]={next(0.02f,1.f),next(0.02f,1.f),next(0.02f,1.f),next(0.f,1.f)};
            in.rows[2]={next(0.05f,0.9f),next(-5.f,30.f),1.f/next(20.f,1000.f),0.f};in.rows[3]={next(0.f,1.f),next(-40.f,40.f),(leg&1?-1.f:1.f)*next(0.001f,0.02f),in.camera_y};
            in.arrived={next(0.f,3.f),next(0.f,3.f),next(0.f,3.f)};in.luma=RtFogContrastLuma(in.arrived);
            in.col0={next(0.3f,1.5f),next(0.3f,1.5f),next(0.3f,1.5f)};const std::array<float,3> sky{next(0.1f,0.8f),next(0.1f,0.8f),next(0.1f,0.8f)};
            for(int c=0;c<3;++c)in.refs.j_ref[c]=in.col0[c]*0.25f+sky[c];in.refs.ref_d=in.refs.j_ref;in.refs.ref_h=in.refs.j_ref;in.refs.bound=kRtFogAlbedoFree;
            {const float a=next(-1.f,1.f),b=next(-1.f,1.f),n=std::sqrt(a*a+b*b+0.25f);in.sun={a/n,0.5f/n,b/n};}
            const auto reference=[&](const std::array<float,3>&,RtPathMediumTapRead& r){++taps;if(next(0.f,1.f)<0.2f){++outside;return false;}
                const float c=next(0.05f,1.f);r.light={c*in.refs.j_ref[0],c*in.refs.j_ref[1],c*in.refs.j_ref[2],0.f};r.local={0.f,0.f,0.f,c};return true;};
            const auto garbage=[&](const std::array<float,3>&,RtPathMediumTapRead& r){r.light={next(0.f,9.f),next(0.f,9.f),next(0.f,9.f),next(0.f,4.f)};r.local={next(0.f,2.f),0.f,0.f,1.f};return true;};
            const auto expected=RtPathMediumForward(in.arrived,in.hit,in.origin,in.camera_y,in.rows,in.k);
            const auto out=RtPathMediumLeg(in,reference);
            in.identity=true;const auto pinned=RtPathMediumLeg(in,garbage);
            for(int c=0;c<3;++c){const float scale=(std::max)(1.f,std::fabs(expected[c]));worst=(std::max)(worst,std::fabs(out[c]-expected[c])/scale);
                worst_identity=(std::max)(worst_identity,std::fabs(pinned[c]-expected[c])/scale);}}
        Require(worst<=1e-5f && outside>0 && outside<taps,"path medium: the identity: J the reference at every counted tap, Contrast on, the leg equals RtForwardFog from the reflecting point (1,000 legs, within 1e-5 of max(1, |expected|): absolute below 1)");
        Require(worst_identity<=1e-5f,"path medium: under RT_FOG_IDENTITY the leg equals RtForwardFog whatever its taps read (1,000 legs)");}
    // The leg end to end against the parts above (the final review's L8): its means and matter equal RtPathMediumMeansOf's and RtPathMediumMatter's on the same taps, its
    // output RtPathMediumOutput's with FogTermColours' colours; a leg of length 0 or not finite is RtForwardFog's.
    {RtPathMediumLegIn in;in.camera_y=2.f;in.u=0.3f;in.g=kRtFogG;in.matter=true;in.origin={0.f,1.f,0.f};in.hit={30.f,6.f,40.f};
        in.rows[1]={0.4f,0.45f,0.5f,0.3f};in.rows[4]={0.3f,0.3f,0.35f,0.2f};in.rows[2]={0.8f,2.f,1.f/60.f,0.f};in.rows[3]={0.7f,-3.f,0.01f,2.f};
        in.arrived={1.2f,0.9f,0.6f};in.luma=RtFogContrastLuma(in.arrived);in.col0={1.f,0.95f,0.8f};in.col0_m={0.9f,0.9f,0.85f};in.sun={0.f,0.6f,0.8f};
        in.refs={{0.5f,0.5f,0.45f},{0.6f,0.55f,0.5f},{0.4f,0.45f,0.5f},16.f};
        const float len=std::sqrt(30.f*30.f+5.f*5.f+40.f*40.f),dt=len/kRtPathMediumTaps;const std::array<float,3> l{30.f/len,5.f/len,40.f/len};
        const float c_sun=in.sun[0]*l[0]+in.sun[1]*l[1]+in.sun[2]*l[2];
        std::vector<RtPathMediumTapRead> reads(kRtPathMediumTaps);
        for(uint32_t i=0;i<kRtPathMediumTaps;++i){const float c=i==2?0.f:i==4?0.5f:1.f;
            reads[i].light={0.1f*c*(1+i),0.12f*c,0.08f*c,0.6f*c};reads[i].local={0.02f*c,0.01f*c,0.f,c};reads[i].matter={0.01f*(i%3),0.02f*(i%2),0.3f*c,0.7f};}
        uint32_t at=0;const auto from=[&](const std::array<float,3>&,RtPathMediumTapRead& r){r=reads[at++];return true;};
        const auto out=RtPathMediumLeg(in,from);
        std::vector<std::array<float,3>> light;std::vector<RtPathMediumWeight> weight;std::vector<float> validity;std::vector<RtPathMediumMatterTap> matter;
        const std::array<float,4> e=in.rows[2],hp=in.rows[3];
        for(uint32_t i=0;i<kRtPathMediumTaps;++i){const auto& r=reads[i];const float c=r.local[3];
            const float v=c>0.f?r.light[3]/c:0.f;
            light.push_back(RtPathMediumLight(in.col0,r.light[3],in.g,c_sun,{r.light[0],r.light[1],r.light[2]},{r.local[0],r.local[1],r.local[2]}));weight.push_back(RtPathMediumWeightOf(e,hp,in.origin[1],in.camera_y,l,len,i,kRtPathMediumTaps));validity.push_back(c);   // the step review's M2: J by its own function
            (void)v;matter.push_back({r.matter[0],r.matter[1],r.light[3],r.matter[2],r.matter[3],{r.light[0],r.light[1],r.light[2]},{r.local[0],r.local[1],r.local[2]},c});}
        const auto means=RtPathMediumMeansOf(light,weight,validity,in.refs.ref_d,in.refs.ref_h);
        const auto m=RtPathMediumMatter(matter,dt,in.col0_m,in.g,c_sun,kRtFogDustAlbedo,kRtFogBankAlbedo);
        std::array<float,3> rd{},rh{};for(int k=0;k<3;++k){rd[k]=in.rows[1][k];rh[k]=in.rows[4][k];}
        auto cd=RtFogLitColour(rd,means.d,in.refs.ref_d,in.refs.bound),ch=RtFogLitColour(rh,means.h,in.refs.ref_h,in.refs.bound);
        for(int k=0;k<3;++k){cd[k]*=RtFogContrastFactor(in.rows[1][3],in.luma);ch[k]*=RtFogContrastFactor(in.rows[4][3],in.luma);}
        const float d=RtFogDistance(RtFogLaw::Authored,e,len*std::sqrt(l[0]*l[0]+l[2]*l[2]),len),h=RtFogHeight(hp,in.hit[1],in.camera_y);
        const auto parts=RtPathMediumOutput(in.arrived,d,h,cd,ch,m);
        bool same=m[3]>0.f;for(int k=0;k<3;++k)same=same && close(out[k],parts[k],1e-5*(std::max)(1.0,double(std::fabs(parts[k]))));
        Require(same,"path medium: the leg end to end equals its parts (the means, the matter, FogTermColours' colours, the output) on six taps, one of validity 0 and one of 0.5");
        RtPathMediumLegIn zero=in;zero.hit=zero.origin;RtPathMediumLegIn endless=in;endless.hit[0]=std::numeric_limits<float>::infinity();
        const auto none=[](const std::array<float,3>&,RtPathMediumTapRead&){return true;};
        const auto z=RtPathMediumLeg(zero,none),zf=RtPathMediumForward(zero.arrived,zero.hit,zero.origin,zero.camera_y,zero.rows,zero.k);
        const auto f=RtPathMediumLeg(endless,none),ff=RtPathMediumForward(endless.arrived,endless.hit,endless.origin,endless.camera_y,endless.rows,endless.k);
        // The step review's L1: an infinite hit passes len > 0 and meets the span's isfinite test; RtForwardFog's answer there is finite (x infinite, exp2 0).
        Require(z==zf && f==ff && std::isfinite(ff[0]) && std::isfinite(ff[1]) && std::isfinite(ff[2]),"path medium: a leg of length 0 or with an infinite hit takes RtForwardFog (FogLeg's fallback)");}
    // The step review's M2: the leg's parts no test above could fail. Every tap reads the same light J = A + Loc (V 0, so col0 out), validity 1, no matter:
    // j_d = j_h = J; `expect` builds the output from independent pieces (RtFogLitColour's rho and bound, RtFogFarLight, the Contrast factor, RtFogDistance
    // and RtFogHeight's amounts, RtPathMediumOutput) with J_d and J_h given, so that a fallback can be named.
    {RtPathMediumLegIn base;base.camera_y=1.f;base.u=0.37f;base.g=kRtFogG;base.origin={2.f,1.f,-3.f};base.hit={62.f,9.f,77.f};
        base.rows[1]={0.6f,0.5f,0.45f,0.4f};base.rows[4]={0.35f,0.4f,0.5f,0.25f};base.rows[2]={0.85f,1.f,1.f/70.f,0.f};base.rows[3]={0.6f,-2.f,0.02f,1.f};
        base.arrived={0.8f,0.7f,0.5f};base.luma=RtFogContrastLuma(base.arrived);base.col0={1.f,1.f,1.f};base.sun={0.f,0.6f,0.8f};
        base.refs={{0.5f,0.5f,0.5f},{0.4f,0.45f,0.5f},{0.3f,0.35f,0.45f},16.f};
        const std::array<float,3> J{1.3f,1.1f,0.9f};
        const auto uniform=[&](const std::array<float,3>&,RtPathMediumTapRead& r){r.light={J[0]-0.1f,J[1]-0.1f,J[2]-0.1f,0.f};r.local={0.1f,0.1f,0.1f,1.f};return true;};
        const auto expect=[&](const RtPathMediumLegIn& in,const std::array<float,3>& jd,const std::array<float,3>& jh){
            const std::array<float,3> span{in.hit[0]-in.origin[0],in.hit[1]-in.origin[1],in.hit[2]-in.origin[2]};
            const float len=std::sqrt(span[0]*span[0]+span[1]*span[1]+span[2]*span[2]),horizontal=std::sqrt(span[0]*span[0]+span[2]*span[2]);
            const std::array<float,3> rd{in.rows[1][0],in.rows[1][1],in.rows[1][2]},rh{in.rows[4][0],in.rows[4][1],in.rows[4][2]};
            auto cd=RtFogLitColour(rd,jd,in.refs.ref_d,in.refs.bound),ch=RtFogLitColour(rh,jh,in.refs.ref_h,in.refs.bound);
            if(in.far_light){cd=RtFogFarLight(cd,RtFogLitColour(rd,in.refs.ref_d,in.refs.ref_d,in.refs.bound),len);ch=RtFogFarLight(ch,RtFogLitColour(rh,in.refs.ref_h,in.refs.ref_h,in.refs.bound),len);}
            for(int k=0;k<3;++k){cd[k]*=RtFogContrastFactor(in.rows[1][3],in.luma);ch[k]*=RtFogContrastFactor(in.rows[4][3],in.luma);}
            return RtPathMediumOutput(in.arrived,RtFogDistance(RtFogLaw::Authored,in.rows[2],horizontal,len),RtFogHeight(in.rows[3],in.hit[1],in.camera_y),cd,ch,{0.f,0.f,0.f,0.f});};
        const auto same=[&](const std::array<float,3>& a,const std::array<float,3>& b){bool ok=true;for(int k=0;k<3;++k)ok=ok && close(a[k],b[k],1e-5*(std::max)(1.0,double(std::fabs(b[k]))));return ok;};
        // The taps' positions: tap i at O + l (i + u) L / K (RtPathMediumTap), every one asked once, in order.
        {const std::array<float,3> span{base.hit[0]-base.origin[0],base.hit[1]-base.origin[1],base.hit[2]-base.origin[2]};
            const float len=std::sqrt(span[0]*span[0]+span[1]*span[1]+span[2]*span[2]);uint32_t i=0;bool placed=true;
            const auto where=[&](const std::array<float,3>& at,RtPathMediumTapRead& r){const float t=RtPathMediumTap(i,base.taps,base.u,len);
                for(int k=0;k<3;++k)placed=placed && close(at[k],base.origin[k]+span[k]/len*t,1e-5*(std::max)(1.0,double(std::fabs(base.origin[k]+span[k]/len*t))));++i;return uniform(at,r);};
            (void)RtPathMediumLeg(base,where);
            Require(placed && i==base.taps,"path medium: the leg's taps sit at O + l (i + u) L / K, one read each");}
        Require(same(RtPathMediumLeg(base,uniform),expect(base,J,J)),"path medium: a uniform light J: the leg's colours are rho J (the free bound), Contrast on");
        // The far light (RT_FOG_FAR_LIGHT, a 100 m leg: s 0.75): the colours brought toward the record's own (J brighter than the references); off under the identity.
        {RtPathMediumLegIn distant=base;distant.far_light=true;const auto lit=RtPathMediumLeg(distant,uniform);
            Require(same(lit,expect(distant,J,J)) && !same(lit,RtPathMediumLeg(base,uniform)),"path medium: the far light scales the leg's colours toward the record's own (RtFogFarLight on each term)");
            distant.identity=true;RtPathMediumLegIn pinned=base;pinned.identity=true;
            Require(RtPathMediumLeg(distant,uniform)==RtPathMediumLeg(pinned,uniform),"path medium: no far light under the identity");}
        // The bound: rho's largest channel above it scales the three (bound 1, rho up to 1.5).
        {RtPathMediumLegIn tight=base;tight.refs.bound=1.f;const auto lit=RtPathMediumLeg(tight,uniform);
            Require(same(lit,expect(tight,J,J)) && !same(lit,RtPathMediumLeg(base,uniform)),"path medium: rho's largest channel past the bound scales each term's colour");}
        // The references' fallback: no tap counted (validity 0, or every tap outside the volume) takes ref_d and ref_h, each its own term's (they differ from j_ref).
        {const auto dark=[&](const std::array<float,3>&,RtPathMediumTapRead& r){r.light={5.f,5.f,5.f,1.f};r.local={0.f,0.f,0.f,0.f};return true;};
            const auto outside=[](const std::array<float,3>&,RtPathMediumTapRead&){return false;};
            const auto fallback=expect(base,base.refs.ref_d,base.refs.ref_h);
            Require(same(RtPathMediumLeg(base,dark),fallback) && same(RtPathMediumLeg(base,outside),fallback) && !same(fallback,expect(base,base.refs.j_ref,base.refs.j_ref)),
                "path medium: a leg with no tap counted takes each term's reference light (ref_d, ref_h), not j_ref");}
        // I-0149 T7b (DESIGN-T7 §4, RT_PATH_MEDIUM_OUT): the outside strata take J = Col0 V Phi_f / 4 + the reference's ambient (amb_d, amb_h), validity 1, at one point
        // drawn on the interval from the first outside stratum's start to the hit (the step review's L1: the span its weights cover); off (T7a), the same leg as before.
        {RtPathMediumLegIn out=base;out.out=true;out.u_out=0.62f;out.out_visibility=0.6f;out.refs.amb_d={0.21f,0.24f,0.3f};out.refs.amb_h={0.15f,0.2f,0.27f};
            const std::array<float,3> span{base.hit[0]-base.origin[0],base.hit[1]-base.origin[1],base.hit[2]-base.origin[2]};
            const float len=std::sqrt(span[0]*span[0]+span[1]*span[1]+span[2]*span[2]);
            const float c_sun=(base.sun[0]*span[0]+base.sun[1]*span[1]+base.sun[2]*span[2])/len,sun=out.out_visibility*RtPathMediumPhase(base.g,c_sun)*0.25f;
            const std::array<float,3> jd{base.col0[0]*sun+out.refs.amb_d[0],base.col0[1]*sun+out.refs.amb_d[1],base.col0[2]*sun+out.refs.amb_d[2]},
                jh{base.col0[0]*sun+out.refs.amb_h[0],base.col0[1]*sun+out.refs.amb_h[1],base.col0[2]*sun+out.refs.amb_h[2]};
            const auto outside=[](const std::array<float,3>&,RtPathMediumTapRead&){return false;};
            std::array<float,3> at{};out.out_point=&at;
            Require(same(RtPathMediumLeg(out,outside),expect(out,jd,jh)),"path medium T7b: a leg wholly outside takes the outside light on every stratum (the references' ambient, the traced sun turned to the leg)");
            const float t_all=len*out.u_out;bool on_leg=true;   // the first outside stratum's start, 0 here
            for(int k=0;k<3;++k)on_leg=on_leg && close(at[k],base.origin[k]+span[k]/len*t_all,1e-4*(std::max)(1.0,double(std::fabs(at[k]))));
            Require(on_leg,"path medium T7b: the outside point at t0 + u_out (L - t0), t0 the first outside stratum's start");
            RtPathMediumLegIn off=out;off.out=false;
            Require(same(RtPathMediumLeg(off,outside),expect(base,base.refs.ref_d,base.refs.ref_h)),"path medium T7b: off, a leg wholly outside takes the references (T7a's)");
            // Half inside: the taps past the leg's middle outside. Its means equal those of the same leg read inside everywhere with the outside light at the outside taps
            // (amb_d = amb_h, so one light J serves both terms): the outside strata weigh as the taps they replace.
            out.refs.amb_h=out.refs.amb_d;std::array<float,3> at2{};out.out_point=&at2;
            const auto t_of=[&](const std::array<float,3>& p){return ((p[0]-base.origin[0])*span[0]+(p[1]-base.origin[1])*span[1]+(p[2]-base.origin[2])*span[2])/len;};
            const auto half=[&](const std::array<float,3>& p,RtPathMediumTapRead& r){return t_of(p)<0.5f*len && uniform(p,r);};
            const auto equivalent=[&](const std::array<float,3>& p,RtPathMediumTapRead& r){if(t_of(p)<0.5f*len)return uniform(p,r);
                r.light={out.refs.amb_d[0],out.refs.amb_d[1],out.refs.amb_d[2],out.out_visibility};r.local={0.f,0.f,0.f,1.f};return true;};
            RtPathMediumLegIn inside=out;inside.out=false;
            Require(same(RtPathMediumLeg(out,half),RtPathMediumLeg(inside,equivalent)),"path medium T7b: half outside: the outside strata weigh their DS3 weights with the outside light, as taps read there would");
            Require(t_of(at2)>=0.5f*len-1e-3f && t_of(at2)<=len+1e-3f,"path medium T7b: half outside: the outside point lies past the volume's edge, on the leg");
            // The fixes' step review L1: t0 the first outside tap's stratum's start, here not 0 (the first tap at (i + u) L / K past the middle).
            {uint32_t first=0;while(first<base.taps && (float(first)+base.u)*len/float(base.taps)<0.5f*len)++first;
                const float dt=len/float(base.taps),t0=float(first)*dt,t2=t0+(len-t0)*out.u_out;bool pinned=first>0 && first<base.taps;
                for(int k=0;k<3;++k)pinned=pinned && close(at2[k],base.origin[k]+span[k]/len*t2,1e-4*(std::max)(1.0,double(std::fabs(at2[k]))));
                Require(pinned,"path medium T7b: half outside: the outside point at t0 + u_out (L - t0), t0 the first outside stratum's start (not 0)");}
            Require(!same(RtPathMediumLeg(out,half),RtPathMediumLeg(off,half)),"path medium T7b: half outside: the outside light changes the leg (against T7a's inside mean)");}
        // I-0149 T7c (DESIGN-T7 §5, FogLegMatter): the matter alone on a leg. A uniform forward family (sigma_f, no banks) everywhere: tau = sigma L, Mbar = albedo_f J_f
        // (J_f = Col0 V Phi_f / 4 + A + Loc, the leg's own phase); the taps past the volume's edge add no depth; a leg of no length nothing.
        {const float sigma=0.04f;const std::array<float,3> col0_m{1.2f,1.1f,1.f},A{0.2f,0.25f,0.3f};const float V=0.5f;
            const std::array<float,3> far_cam=base.origin;const float far_reach=1e6f;   // the reach past every leg here: the taps over the whole leg (H1's clip tested below)
            const auto constant=[&](const std::array<float,3>&,RtPathMediumTapRead& r){r.light={A[0],A[1],A[2],V};r.local={0.f,0.f,0.f,1.f};r.matter={sigma,0.f,0.f,1.f};return true;};
            const std::array<float,3> span{base.hit[0]-base.origin[0],base.hit[1]-base.origin[1],base.hit[2]-base.origin[2]};
            const float len=std::sqrt(span[0]*span[0]+span[1]*span[1]+span[2]*span[2]);
            const float c_sun=(base.sun[0]*span[0]+base.sun[1]*span[1]+base.sun[2]*span[2])/len,phi=RtPathMediumPhase(base.g,c_sun)*0.25f;
            const auto m=RtPathMediumLegMatter(base.origin,base.hit,base.u,col0_m,base.sun,base.g,far_cam,far_reach,constant);
            bool lit=close(m[3],sigma*len,1e-4*sigma*len);
            for(int k=0;k<3;++k)lit=lit && close(m[k],kRtFogDustAlbedo*(col0_m[k]*V*phi+A[k]),1e-5);
            Require(lit,"path medium T7c: a uniform matter: tau = sigma L, the light albedo_f (Col0 V Phi_f / 4 + A + Loc)");
            const auto t_of=[&](const std::array<float,3>& p){return ((p[0]-base.origin[0])*span[0]+(p[1]-base.origin[1])*span[1]+(p[2]-base.origin[2])*span[2])/len;};
            const auto half=[&](const std::array<float,3>& p,RtPathMediumTapRead& r){return t_of(p)<0.5f*len && constant(p,r);};
            const auto h=RtPathMediumLegMatter(base.origin,base.hit,base.u,col0_m,base.sun,base.g,far_cam,far_reach,half);
            Require(close(h[3],sigma*len/float(kRtPathMediumLegsTaps),1e-4*sigma*len) && close(h[0],m[0],1e-5) && close(h[1],m[1],1e-5) && close(h[2],m[2],1e-5),"path medium T7c: the taps past the volume add no depth, the light the counted taps'");
            const auto none=RtPathMediumLegMatter(base.origin,base.origin,base.u,col0_m,base.sun,base.g,far_cam,far_reach,constant);
            Require(none[0]==0.f && none[1]==0.f && none[2]==0.f && none[3]==0.f,"path medium T7c: a leg of no length: no matter");
            // The final review's H1: a 1000 m leg (a miss to the far plane) from the camera, the matter within the reach only: the taps stratify the 80 m inside,
            // tau = sigma x 80 (not sigma x 500 or 0 as two taps over the whole leg gave); a leg wholly past the reach takes no matter.
            {const std::array<float,3> l_far{span[0]/len,span[1]/len,span[2]/len};const std::array<float,3> cam{base.origin[0],base.origin[1],base.origin[2]},far_hit{base.origin[0]+l_far[0]*1000.f,base.origin[1]+l_far[1]*1000.f,base.origin[2]+l_far[2]*1000.f};
                const auto within=[&](const std::array<float,3>& q,RtPathMediumTapRead& r){const float dx=q[0]-cam[0],dy=q[1]-cam[1],dz=q[2]-cam[2];
                    if(std::sqrt(dx*dx+dy*dy+dz*dz)>kRtPathMediumLegsReach*1.0001f)return false;return constant(q,r);};   // a tap on the sphere (u 0 at the entry) counted
                bool clipped=true;
                for(const float uu:{0.f,0.37f,0.99f}){const auto mf=RtPathMediumLegMatter(base.origin,far_hit,uu,col0_m,base.sun,base.g,cam,kRtPathMediumLegsReach,within);
                    clipped=clipped && close(mf[3],sigma*kRtPathMediumLegsReach,1e-4*sigma*kRtPathMediumLegsReach);}
                const std::array<float,3> past{base.origin[0]+l_far[0]*200.f,base.origin[1]+l_far[1]*200.f,base.origin[2]+l_far[2]*200.f};
                const auto beyond=RtPathMediumLegMatter(past,far_hit,0.5f,col0_m,base.sun,base.g,cam,kRtPathMediumLegsReach,constant);
                // The step review's M1: a leg from 200 m before the camera through it (the entry root t0 = 120 m: tau sigma x 160), and one shorter than the chord
                // that starts outside the sphere (from 100 m before, 50 m long: tau sigma x 30).
                const std::array<float,3> before{cam[0]-l_far[0]*200.f,cam[1]-l_far[1]*200.f,cam[2]-l_far[2]*200.f},through{before[0]+l_far[0]*1000.f,before[1]+l_far[1]*1000.f,before[2]+l_far[2]*1000.f};
                const std::array<float,3> short0{cam[0]-l_far[0]*100.f,cam[1]-l_far[1]*100.f,cam[2]-l_far[2]*100.f},short1{short0[0]+l_far[0]*50.f,short0[1]+l_far[1]*50.f,short0[2]+l_far[2]*50.f};
                bool entered=true;
                for(const float uu:{0.f,0.37f,0.99f}){const auto me=RtPathMediumLegMatter(before,through,uu,col0_m,base.sun,base.g,cam,kRtPathMediumLegsReach,within);
                    const auto ms2=RtPathMediumLegMatter(short0,short1,uu,col0_m,base.sun,base.g,cam,kRtPathMediumLegsReach,within);
                    entered=entered && close(me[3],sigma*160.f,1e-3*sigma*160.f) && close(ms2[3],sigma*30.f,1e-3*sigma*30.f);}
                Require(clipped && entered && beyond[3]==0.f,"path medium T7c: a long leg's taps over its part within the matter's reach (tau sigma x 80 from the camera, x 160 entering from 200 m, x 30 for a 50 m leg ending 50 m before it), none past it");}
            // T7c's step review L4: the banks' family, a validity below 1 and the exp(-tau before) weighting, against the two taps unrolled by hand (every channel).
            const float u=0.25f,dt=len/float(kRtPathMediumLegsTaps);
            const std::array<float,3> A0{0.2f,0.25f,0.3f},L0{0.05f,0.04f,0.03f},A1{0.12f,0.1f,0.09f},L1{0.f,0.01f,0.02f};
            const float sf0=0.03f,sb0=0.05f,V0=0.4f,c0=0.5f,mz0=0.3f,mw0=0.7f,sf1=0.02f,V1=0.8f;
            const auto two=[&](const std::array<float,3>& p,RtPathMediumTapRead& r){
                if(t_of(p)<0.5f*len){r.light={A0[0],A0[1],A0[2],V0};r.local={L0[0],L0[1],L0[2],c0};r.matter={sf0,sb0,mz0,mw0};}
                else{r.light={A1[0],A1[1],A1[2],V1};r.local={L1[0],L1[1],L1[2],1.f};r.matter={sf1,0.f,0.f,1.f};}
                return true;};
            const float phi_b=RtFogBankPhase(c_sun)*0.25f;
            const double w0=-std::expm1(-double(sf0+sb0)*dt),tau0=double(sf0+sb0)*dt,w1=std::exp(-tau0)*-std::expm1(-double(sf1)*dt);
            const auto m2=RtPathMediumLegMatter(base.origin,base.hit,u,col0_m,base.sun,base.g,far_cam,far_reach,two);
            bool hand=close(m2[3],float(tau0+double(sf1)*dt),1e-5);
            for(int k=0;k<3;++k){const double jf0=col0_m[k]*V0*phi+A0[k]+L0[k],jb0=col0_m[k]*mz0*phi_b+A0[k]*mw0+L0[k],jf1=col0_m[k]*V1*phi+A1[k]+L1[k];
                const double ms=w0*(kRtFogDustAlbedo*sf0*jf0+kRtFogBankAlbedo*sb0*jb0)/(sf0+sb0)+w1*(kRtFogDustAlbedo*sf1*jf1)/sf1,mw=c0*w0+1.0*w1;
                hand=hand && close(m2[k],ms/mw,1e-5);}
            Require(hand,"path medium T7c: two taps (banks, a validity of 0.5, sigma changing) equal the hand-unrolled sums");}
        // T7d's step review H1: kind 2's description (the water's mirror), with and without the variant: the target's format and its four channels; the variant's programme
        // only with rt_path_medium_water.
        {const bool was=rt_path_medium_water.load();
            rt_path_medium_water.store(false);const auto off=RtReflections::DescribeForTest(2);rt_path_medium_water.store(true);const auto on=RtReflections::DescribeForTest(2);rt_path_medium_water.store(was);
            for(const auto* d:{&off,&on})Require(d->RTVFormats[0]==kRtWaterFormat && d->BlendState.RenderTarget[0].RenderTargetWriteMask==D3D12_COLOR_WRITE_ENABLE_ALL && d->DSVFormat==DXGI_FORMAT_UNKNOWN,
                "path medium T7d: kind 2 draws into the water's target format, its four channels, no depth");
            // Each translation unit holds its own copy of the bytes (const arrays): compared by length and content, not address.
            const auto holds=[](const D3D12_SHADER_BYTECODE& b,const unsigned char* bytes,size_t size){return b.pShaderBytecode && b.BytecodeLength==size && std::memcmp(b.pShaderBytecode,bytes,size)==0;};
            const bool apart=sizeof rt_reflect_water_dxil!=sizeof rt_reflect_water_medium_dxil || std::memcmp(rt_reflect_water_dxil,rt_reflect_water_medium_dxil,sizeof rt_reflect_water_dxil)!=0;   // the step review L3: a variant built as the default fails
            Require(apart && holds(off.PS,rt_reflect_water_dxil,sizeof rt_reflect_water_dxil) && holds(on.PS,rt_reflect_water_medium_dxil,sizeof rt_reflect_water_medium_dxil),"path medium T7d: the default water programme without the flag, the variant only with it");}}

}
// I-0149 T8a (DESIGN-T8 §8 step 1): a pane's filter by variant (a clear texel passes everything, a fully covering dark lead line lets
// through at most its own tint, the game's model untinted). The order of the panes is the shader's product's (not tested here).
void PathGlass() {
    const auto close3=[](const std::array<float,3>& x,const std::array<float,3>& y){for(int k=0;k<3;++k)if(!(std::fabs(x[k]-y[k])<=1e-6f))return false;return true;};   // a NaN fails (step 2's review L1)
    const std::array<float,3> blue{0.3f,0.5f,0.9f},lead{0.05f,0.05f,0.05f},white{1.f,1.f,1.f};
    const uint32_t game=0,hue=kRtPathGlassHue,sat=kRtPathGlassSaturated;
    Require(close3(RtPathGlassTransmit(0.f,blue,game),white) && close3(RtPathGlassTransmit(0.f,blue,hue),white) && close3(RtPathGlassTransmit(0.f,blue,sat),white),"path glass T8a: a clear texel passes everything (each filter)");
    Require(close3(RtPathGlassTransmit(0.4f,blue,game),{0.6f,0.6f,0.6f}),"path glass T8a: the game's model untinted, 1 - a");
    Require(close3(RtPathGlassTransmit(0.4f,blue,hue),{0.6f+0.4f*0.3f,0.6f+0.4f*0.5f,0.6f+0.4f*0.9f}),"path glass T8a: the hue kept, (1 - a) + a tint");
    Require(close3(RtPathGlassTransmit(0.4f,blue,sat),{0.6f+0.4f*0.3f*0.3f/0.9f,0.6f+0.4f*0.5f*0.5f/0.9f,0.6f+0.4f*0.9f}),"path glass T8a: the saturated tint, (1 - a) + a tint² / max(tint)");
    for(const uint32_t f:{game,hue,sat}){const auto t=RtPathGlassTransmit(1.f,lead,f);Require(t[0]<=0.05f+1e-6f && t[1]<=0.05f+1e-6f && t[2]<=0.05f+1e-6f,"path glass T8a: a fully covering dark lead line passes at most its tint (5 %)");}
    Require(close3(RtPathGlassTransmit(2.f,{2.f,-1.f,0.5f},hue),{1.f,0.f,0.5f}) && close3(RtPathGlassTransmit(1.f,{0.f,0.f,0.f},sat),{0.f,0.f,0.f}),"path glass T8a: a and the tint clamped; a covering black texel passes nothing saturated");
    Require(close3(RtPathGlassTransmit(std::nanf(""),{std::nanf(""),0.5f,0.5f},kRtPathGlassHue),{1.f,1.f,1.f}),"path glass T8a: a NaN coverage or tint read as 0, as HLSL's saturate");
    Require(close3(RtPathGlassTransmit(0.f,white,kRtPathGlassWitness),{1.f,0.f,0.f}) && close3(RtPathGlassTransmit(1.f,lead,kRtPathGlassWitness),{1.f,0.f,0.f}),"path glass T8a: the positive control passes pure red whatever the pane");
    Require(kRtPathGlassLight==(1u<<21) && kRtPathGlassHue==(1u<<22) && kRtPathGlassSaturated==(1u<<23) && kRtPathGlassWitness==(1u<<29),"path glass T8a: the bits 21 to 23 and 29 (path_ser's sites take 24 to 28, rt_scene.cpp)");
}
// I-0149 T8u (RESULT-16's L3): the read's tile stamp and level box. RtCausticStamp mirrors the CPU counter step (RtReflections::EncodeCaustics), whose stamp the HLSL's
// CausticTilesEmpty and CausticBox's parity read; RtCausticBoxMisses and RtCausticBoxRaise mirror rt_path.hlsli's CausticBoxMisses and the resolve's raise.
void PathCausticsStampBox() {
    {const auto first=RtCausticStamp(0);
        Require(first.counter==1 && first.stamp==1 && !first.cleared,"path caustics T8u: from 0 the first stamp is 1, no clear");
        // the 32-bit wrap with high bits set: 0xFFFFFFFF (no clear), then 1 with the clear (the counter stepped once more), then 2
        const uint64_t high=0x1'FFFFFFFEull;
        const auto a=RtCausticStamp(high),b=RtCausticStamp(a.counter),c=RtCausticStamp(b.counter),d=RtCausticStamp(c.counter);
        Require(a.stamp==0xFFFFFFFFu && !a.cleared && b.stamp==1u && b.cleared && c.stamp==2u && !c.cleared && d.stamp==3u && !d.cleared && b.counter==high+3,
            "path caustics T8u: the stamps go 0xFFFFFFFF, 1 (with the clear), 2 across the 32-bit wrap");
        bool never_zero=true,differ=true;uint64_t counter=0xFFFFFFF0ull;uint32_t previous=0;
        for(int k=0;k<64;++k){const auto s=RtCausticStamp(counter);never_zero&=s.stamp!=0;differ&=k==0 || s.stamp!=previous;previous=s.stamp;counter=s.counter;}
        Require(never_zero && differ,"path caustics T8u: a stamp is never 0 and two consecutive stamps differ, across the wrap");}
    // The box: empty (all 0) misses everywhere; a slot raised makes the reads whose taps (j and j + 1) include it find it; the box is the bounding box of the slots
    // raised, so it is conservative: a read inside it between two far-apart slots does not miss (it is only ever too generous, never too strict).
    {const std::array<uint32_t,4> empty{};
        Require(RtCausticBoxMisses(empty,0,0) && RtCausticBoxMisses(empty,-1,5) && RtCausticBoxMisses(empty,int32_t(kRtCausticTexels)-1,int32_t(kRtCausticTexels)-1),"path caustics T8u: an empty box misses everywhere");
        std::array<uint32_t,4> box{};RtCausticBoxRaise(box,5,7);
        Require(box[0]==6 && box[1]==8 && box[2]==kRtCausticTexels-5 && box[3]==kRtCausticTexels-7,"path caustics T8u: one slot raises the four words");
        bool found=true,missed=true;
        for(int d=-1;d<=0;++d)for(int e=-1;e<=0;++e)found&=!RtCausticBoxMisses(box,5+d,7+e);
        for(const int d:{-2,1})missed&=RtCausticBoxMisses(box,5+d,7) && RtCausticBoxMisses(box,5,7+d) && RtCausticBoxMisses(box,5+d,7+d);
        Require(found && missed,"path caustics T8u: the reads whose taps include the slot (j - 1, j) do not miss, j - 2 and j + 1 miss, on each axis");
        const int32_t last=int32_t(kRtCausticTexels)-1;
        std::array<uint32_t,4> low{},high{};RtCausticBoxRaise(low,0,0);RtCausticBoxRaise(high,last,last);
        Require(!RtCausticBoxMisses(low,-1,-1) && !RtCausticBoxMisses(low,0,0) && RtCausticBoxMisses(low,1,0) && RtCausticBoxMisses(low,0,1) && RtCausticBoxMisses(low,-2,0) &&
            !RtCausticBoxMisses(high,last-1,last-1) && !RtCausticBoxMisses(high,last,last) && RtCausticBoxMisses(high,last-2,last) && RtCausticBoxMisses(high,last,last-2),
            "path caustics T8u: a slot at 0 is found by reads at -1 and 0, a slot at N - 1 by reads at N - 2 and N - 1");
        std::array<uint32_t,4> several{};RtCausticBoxRaise(several,10,40);RtCausticBoxRaise(several,200,30);RtCausticBoxRaise(several,100,90);
        const bool inside=!RtCausticBoxMisses(several,100,35) && !RtCausticBoxMisses(several,10,90) && !RtCausticBoxMisses(several,200,90);
        Require(several[0]==201 && several[1]==91 && several[2]==kRtCausticTexels-10 && several[3]==kRtCausticTexels-30 && inside && RtCausticBoxMisses(several,8,40) && RtCausticBoxMisses(several,201,40) &&
            RtCausticBoxMisses(several,100,28) && RtCausticBoxMisses(several,100,91),"path caustics T8u: several slots give their bounding box (conservative: a read between far-apart slots does not miss)");
        // every raised slot is found by the four reads whose taps include it (the step review's L2)
        bool every_slot=true;
        for(const auto& s:{std::pair<int,int>{10,40},{200,30},{100,90}})for(int dx=-1;dx<=0;++dx)for(int dy=-1;dy<=0;++dy)every_slot&=!RtCausticBoxMisses(several,s.first+dx,s.second+dy);
        Require(every_slot,"path caustics T8u: each slot of several is found by the reads at (x + dx, y + dy), dx and dy in {-1, 0}");
        // exhaustive over a window, the predicate written independently: a read misses exactly when none of its four taps lies in the raised slots' bounding box
        const std::pair<int,int> slots[]={{3,5},{20,9},{11,30}};
        std::array<uint32_t,4> window{};int minx=1<<30,maxx=-1,miny=1<<30,maxy=-1;
        for(const auto& s:slots){RtCausticBoxRaise(window,s.first,s.second);minx=std::min(minx,s.first);maxx=std::max(maxx,s.first);miny=std::min(miny,s.second);maxy=std::max(maxy,s.second);}
        bool exact=true;
        for(int jy=-3;jy<=40;++jy)for(int jx=-3;jx<=40;++jx){
            bool tap_in=false;
            for(int ty=jy;ty<=jy+1;++ty)for(int tx=jx;tx<=jx+1;++tx)tap_in|=tx>=minx && tx<=maxx && ty>=miny && ty<=maxy;
            exact&=RtCausticBoxMisses(window,jx,jy)==!tap_in;}
        Require(exact,"path caustics T8u: over j in [-3, 40] on both axes a read misses exactly when none of its four taps lies in the slots' bounding box");}
}
// I-0149 T8b step 3: the caustics' flux maps (rt_path.hlsli's CausticSplat, CausticOrder, CausticRead's ratio and the maps' place,
// their CPU mirrors in rt_scene.h).
void PathCaustics() {
    const auto same=[](float a,float b){return std::fabs(a-b)<=1e-4f;};
    // The splat: four weights, never negative, summing to a photon, the bilinear ones within one unit; a landing at a texel's centre all in it.
    bool whole=true,close=true;
    for(int k=0;k<500;++k){const float fx=1.f+0.0731f*k,fy=7.f-0.0119f*k;const auto w=RtCausticSplat(fx,fy);
        whole&=w[0]+w[1]+w[2]+w[3]==kRtCausticUnit && w[3]<=kRtCausticUnit;
        const float tx=fx-0.5f-std::floor(fx-0.5f),ty=fy-0.5f-std::floor(fy-0.5f),u=float(kRtCausticUnit);
        close&=std::fabs(float(w[0])-u*(1-tx)*(1-ty))<1.f && std::fabs(float(w[1])-u*tx*(1-ty))<1.f && std::fabs(float(w[2])-u*(1-tx)*ty)<1.f && std::fabs(float(w[3])-u*tx*ty)<3.f;}
    const auto centre=RtCausticSplat(5.5f,9.5f);
    Require(whole && close && centre[0]==kRtCausticUnit && centre[1]==0 && centre[2]==0 && centre[3]==0,"path caustics T8b step 3: the splat keeps a photon's flux, bilinear, never negative");
    // A regular grid of photons one a texel, at any offset, splats a photon into every texel (a flat water's flux uniform: the ratio's reference).
    bool uniform=true;
    for(float ox:{0.f,0.25f,0.5f,0.83f})for(float oy:{0.f,0.4f,0.99f}){std::array<uint32_t,64> map{};
        for(int y=0;y<8;++y)for(int x=0;x<8;++x){const float fx=float(x)+ox,fy=float(y)+oy;const auto w=RtCausticSplat(fx,fy);
            const int jx=int(std::floor(fx-0.5f)),jy=int(std::floor(fy-0.5f));
            for(int q=0;q<4;++q){const int tx=jx+(q&1),ty=jy+(q>>1);if(tx>=0 && tx<8 && ty>=0 && ty<8)map[size_t(ty*8+tx)]+=w[size_t(q)];}}
        for(int y=2;y<6;++y)for(int x=2;x<6;++x)uniform&=map[size_t(y*8+x)]>=kRtCausticUnit-3 && map[size_t(y*8+x)]<=kRtCausticUnit+3;}
    Require(uniform,"path caustics T8b step 3: a regular grid of photons splats a photon into each texel at any offset (within the floors' units)");
    // The order key: monotonic in s, above the cleared 0, the nearest landing to the sun the greatest.
    bool ordered=true;float last=-1.0e6f;uint32_t last_key=0;
    for(float v:{-1.0e6f,-30.f,-1.f,-0.001f,-0.f,0.f,0.001f,1.f,30.f,1.0e6f}){const uint32_t key=RtCausticOrder(v);ordered&=key>0 && (v==last || key>=last_key);last=v;last_key=key;}
    Require(ordered && RtCausticOrder(-2.f)<RtCausticOrder(-1.f) && RtCausticOrder(1.f)<RtCausticOrder(2.f) && RtCausticOrder(-1.f)<RtCausticOrder(1.f),"path caustics T8b step 3: the landings' order key monotonic, never 0");
    // I-0149 T8s: the water's Fresnel (PathWaterFresnel's mirror: F(1) = 0.0204, F(0) = 1, F(cos 60 degrees) about 0.06, rising as the incidence falls), the photons' entry weight's packing (the tolerance's low eight bits:
    // sign and magnitude kept to 3e-5, the weight to a 255th) and the splat scaled by it (a photon's units: the weight times kRtCausticUnit, rounded).
    {bool rising=true;float previous=-1.f;for(int k=0;k<=100;++k){const float c=1.f-float(k)/100.f,f=RtWaterFresnel(c);rising&=f>=previous-1e-6f && f>=0.f && f<=1.f;previous=f;}
        Require(same(RtWaterFresnel(1.f),kRtWaterF0) && std::fabs(RtWaterFresnel(1.f)-0.0204f)<1e-4f && same(RtWaterFresnel(0.f),1.f) && std::fabs(RtWaterFresnel(0.5f)-0.0602f)<2e-3f && rising &&
            same(RtWaterFresnel(2.f),RtWaterFresnel(1.f)) && same(RtWaterFresnel(-1.f),1.f),"path water T8s: the exact Fresnel of the water, F(1) 0.0204, F(0) 1, F(60 degrees) 0.06, monotonic");
        bool packed=true;
        for(const float tol:{0.f,0.04f,0.21f,1.5f,7.25f})for(const float w:{0.f,0.2f,0.5f,0.9796f,1.f}){const float p=RtCausticPackWeight(tol,w);
            packed&=p>=0.f && std::fabs(RtCausticUnpackTolerance(p)-tol)<=3.1e-5f*tol+1e-30f && std::fabs(RtCausticUnpackWeight(p)-w)<=1.f/510.f+1e-6f;}
        const auto scaled=RtCausticScaleSplat(RtCausticSplat(5.75f,9.25f),0.5f);const auto unscaled=RtCausticScaleSplat(RtCausticSplat(5.75f,9.25f),1.f);
        Require(packed && unscaled==RtCausticSplat(5.75f,9.25f) && scaled[0]+scaled[1]+scaled[2]+scaled[3]<=kRtCausticUnit/2+2 && scaled[0]+scaled[1]+scaled[2]+scaled[3]+2>=kRtCausticUnit/2,
            "path water T8s: the photons' entry weight rides in the tolerance's low byte, the splat scaled by it keeps half a photon at one half");}
    // The ratio: a sixteenth of a photon added to each flux, at most the ceiling, 1 under a quarter photon of flat flux.
    const float u=float(kRtCausticUnit);
    Require(same(RtCausticRatio(0.f,0.f,6.f),1.f) && same(RtCausticRatio(u,u/4.f-1.f,6.f),1.f) && same(RtCausticRatio(2*u,u,6.f),(2*u+u/16)/(u+u/16)) &&
        same(RtCausticRatio(100*u,u,6.f),6.f) && same(RtCausticRatio(0.f,u,6.f),(u/16)/(u+u/16)) && same(RtCausticRatio(u,std::nanf(""),6.f),1.f),"path caustics T8b step 3: the ratio, its prior, ceiling and floor");
    Require(same(RtCausticRatio(4*u,u-1.f,6.f,4),1.f) && same(RtCausticRatio(4*u,u,6.f,4),(4*u+u/4)/(u+u/4)) && same(RtCausticRatio(8*u,4*u,6.f,4),(8*u+u/4)/(4*u+u/4)) && same(RtCausticRatio(8*u,4*u,6.f,0),RtCausticRatio(8*u,4*u,6.f,1)),
        "path caustics « Next » 7: the ratio's prior and floor scaled by the photons a texel a frame");
    // The reference level snapped down to 8 m; a point's q its line up the sun to that level; each level's place world-anchored, the camera
    // in its centre texel, its local coordinate the point's offset over the texel, the same world texel's slot at any origin.
    Require(same(RtCausticLevel(13.f),8.f) && same(RtCausticLevel(-0.5f),-8.f) && same(RtCausticLevel(std::nanf("")),0.f),"path caustics T8b step 3: the reference level");
    {const std::array<float,3> sun{0.6f,0.8f,0.f};const auto q=RtCausticQ({10.0,12.0,-3.0},sun,8.0);
        Require(std::fabs(q[0]-(10.0-0.6*5.0))<1e-5 && std::fabs(q[1]+3.0)<1e-9,"path caustics T8b step 3: a point carried up the sun to the reference level");
        // The step review's H1: a photon's point, the camera 4.42 m above the level under a 37-degree sun, has the camera's q plus its dq.
        // At the level, 4.42 m and 7.99 m above it (the second step review's L5).
        const std::array<float,3> slant{0.6f,0.6f,0.52915026f};const double level=-200.0;bool photon=true;
        for(const double y:{-200.0,-195.58,-192.01}){const std::array<double,3> camera{-356.05,y,-564.74};const auto qc=RtCausticQ(camera,slant,level);
            for(const auto& dq:{std::array<double,2>{0.0,0.0},std::array<double,2>{5.1,-3.2},std::array<double,2>{-41.0,20.5}}){
                const auto p=RtCausticPhotonPoint(camera,slant,level,dq);const auto qp=RtCausticQ(p,slant,level);
                photon=photon && p[1]==level && std::fabs(qp[0]-qc[0]-dq[0])<1e-9 && std::fabs(qp[1]-qc[1]-dq[1])<1e-9;}}
        for(const auto& qh:{std::array<double,2>{std::nan(""),1.0e12},std::array<double,2>{-INFINITY,INFINITY},std::array<double,2>{1.0000001e7,-2.2e7}}){const auto huge=RtCausticPlaceOf(qh,0);
            photon=photon && huge.origin[0]==0 && huge.origin[1]==0 && huge.centre[0]==float(kRtCausticTexels/2) && huge.centre[1]==float(kRtCausticTexels/2);}
        {const auto edge=RtCausticPlaceOf({9.9999e6,-9.9999e6},0);const double inner=std::floor(9.9999e6/double(kRtCausticTexel));   // the texel a float 1 cm makes
            photon=photon && edge.origin[0]==int32_t(inner)-512 && edge.origin[1]==int32_t(-inner-1)-512;}   // just inside the guard (the fourth step review's L6)
        Require(photon,"path caustics T8b step 3: a photon's point on the reference plane, its q the camera's plus its offset");}
    bool placed=true;
    for(uint32_t k=0;k<kRtCausticLevels;++k)for(double x:{-4321.987654,-0.004,0.0,0.5,123456.789}){const double h=double(kRtCausticTexel)*double(1u<<k);
        const auto p=RtCausticPlaceOf({x,-x*0.5},k);
        placed&=p.centre[0]>=float(kRtCausticTexels/2) && p.centre[0]<float(kRtCausticTexels/2)+1.f && p.centre[1]>=float(kRtCausticTexels/2) && p.centre[1]<float(kRtCausticTexels/2)+1.f;
        placed&=std::fabs((double(p.origin[0])+double(p.centre[0]))*h-x)<1e-3*h;   // the camera's q back from its place
        const auto moved=RtCausticPlaceOf({x+37.25*h,-x*0.5},k);placed&=moved.origin[0]-p.origin[0]==37 || moved.origin[0]-p.origin[0]==38;}
    Require(placed,"path caustics T8b step 3: each level's place world-anchored, the camera in its centre texel");
    Require(RtCausticSlotOf(0)==0 && RtCausticSlotOf(-1)==kRtCausticTexels-1 && RtCausticSlotOf(int32_t(kRtCausticTexels))==0 && RtCausticSlotOf(-int32_t(kRtCausticTexels)-3)==kRtCausticTexels-3,
        "path caustics T8b step 3: a world texel's toroidal slot");
    Require(kRtCausticTexels%8==0 && kRtCausticLevels<=4 && kRtCausticFamilies*kRtCausticLevels<=8 && kRtCausticUnit>=64,"path caustics T8b step 3: the dispatches whole groups, the levels in the constants' four rows (step 4 Part B: both families), the splat's units");
    Require(kRtPathCaustics==(1u<<30) && !(kRtPathCaustics&(kRtPathGlassLight|kRtPathGlassHue|kRtPathGlassSaturated|kRtPathGlassWitness|kRtPathMediumOut|kRtPathMediumLegs|(0x1Fu<<24))),"path caustics T8b: bit 30, apart from the glass's, the medium's and path_ser's sites");
    Require(kRtPathCausticsLevels==(1u<<31) && !(kRtPathCausticsLevels&(kRtPathCaustics|kRtPathGlassLight|kRtPathGlassHue|kRtPathGlassSaturated|kRtPathGlassWitness|kRtPathMediumOut|kRtPathMediumLegs|(0x1Fu<<24))),"path caustics levels: bit 31, apart from the caustics', the glass's, the medium's and path_ser's sites");
    Require(same(RtCausticWeight(0.05f),std::exp(-1.f)) && same(RtCausticWeight(0.f),RtCausticWeight(1.f/240.f)) && same(RtCausticWeight(-1.f),RtCausticWeight(0.25f)) &&
        same(RtCausticWeight(std::nanf("")),RtCausticWeight(0.25f)) && same(RtCausticWeight(9.f),RtCausticWeight(0.25f)) && RtCausticWeight(1.f/30.f)<RtCausticWeight(1.f/60.f) &&
        RtCausticWeight(0.25f)>=0.f && RtCausticWeight(0.25f)<0.01f && RtCausticWeight(0.f)>0.9f,"path caustics T8b step 2: the history's weight exp(-dt / 50 ms), dt held to [1/240, 1/4] s, a rewound or unknown clock as a long hitch, never negative (the clear's sign)");
    Require(!RtCausticGap(-1.f,3.f) && !RtCausticGap(1.f,1.f) && !RtCausticGap(1.f,1.25f) && RtCausticGap(1.f,1.3f) && RtCausticGap(1.f,0.9f) &&
        RtCausticGap(1.f,std::nanf("")) && !RtCausticGap(-1.f,std::nanf("")),"path caustics T8b step 4: the history cleared after a gap over 0.25 s or a clock gone back, never on the first frame");
}
// I-0128 R8a: a resolved slot's pairs added to the window: only the zones of the mask, a pair whose end does not follow its start
// dropped, the sums and maxima over two frames.
void GpuZoneSums() {
    GpuZoneWindow w;uint64_t stamps[2*kGpuZones]{};
    stamps[0]=100;stamps[1]=400;stamps[2]=500;stamps[3]=450;stamps[4]=10;stamps[5]=30;
    AccumulateGpuZones(w,0b011u,stamps);   // zone 2 written but not in the mask; zone 1 backwards
    Require(w.frames==1 && w.count[0]==1 && w.ticks[0]==300 && w.count[1]==0 && w.count[2]==0,"gpu zones: the first frame");
    stamps[0]=0;stamps[1]=500;stamps[2]=0;stamps[3]=20;
    AccumulateGpuZones(w,0b011u,stamps);
    Require(w.frames==2 && w.count[0]==2 && w.ticks[0]==800 && w.ticks_max[0]==500 && w.count[1]==1 && w.ticks[1]==20,"gpu zones: two frames");
}
}

// I-0144 RESULT-34 (CPU, no device): the hits' built-in sets' rows in RtReflectConstants (rt_reflect.hlsl's Reflect::class0 and builtin_sets, in the
// places of the dominant rows and ReSTIR GI's rows: the layout unmoved, zero by default), the pair a composite block gives them, and a set not found
// (kRtLightSetUnknown) past every set HitBuiltIn reads.
void HitBuiltInRows() {
    static_assert(offsetof(RtReflectConstants,spare_gi)==136 && offsetof(RtReflectConstants,cone)==140 && offsetof(RtReflectConstants,offset)==144 &&
        offsetof(RtReflectConstants,class0)==160 && offsetof(RtReflectConstants,sky_diffuse)==176 && offsetof(RtReflectConstants,builtin_sets)==368 &&
        offsetof(RtReflectConstants,probe)==400 && sizeof(RtReflectConstants::builtin_sets)==32 && sizeof(RtReflectConstants)==1120);   // I-0149 T8s: 1120 (the merge of main's RESULT-34)
    static_assert(RtReflectConstants{}.class0[0]==0 && RtReflectConstants{}.class0[1]==0 && RtReflectConstants{}.builtin_sets[0]==0 && RtReflectConstants{}.builtin_sets[7]==0);
    static_assert(kRtLightSetUnknown>255,"a set not found is past HitBuiltIn's 256 sets");
    Require(RtInstanceAmbient{}.light_set==kRtLightSetUnknown,"an instance's set unknown until found");
    // The pair a composite block gives the hits whatever D-0316's override: RtSunClass0Pair(block, true); (0, 1) only for the pixels' overridden view.
    std::array<uint8_t,32> block{};const float mult=0.75f,add=0.125f;std::memcpy(block.data()+8,&mult,4);std::memcpy(block.data()+24,&add,4);
    Require(RtSunClass0Pair(block,true)==std::array<float,2>{0.75f,0.125f} && RtSunClass0Pair(block,false)==std::array<float,2>{0.f,1.f},"the hits' pair from the composite's class-0 block");
}
int main() try {
    Eligibility();GpuZoneSums();HitBuiltInRows();PathGlass();PathCaustics();PathCausticsStampBox();OcclusionSettings();Fog();FogNear();FogMatter();FogDust();FogMotes();PathMedium();LightGrid();SkinRecords();SkinRows();SurfaceMasks();SameMaterials();ViewCameraMaths();LightRecords();Hardware();
    std::printf("PASS rt scene: the slices a BLAS takes, a model's BLAS built, compacted, alive and released, a top level of its instances traced by inline rays on the hardware device, a skinned instance built and refitted, the wind's grass, the alpha test and the materials of its records, the control view, the traced sun shadow, the local lights' records and pass with their traced shadows, Ray Reconstruction's guides, the GPU zones' sums, the light grid, the occlusion's constants and settings, the traced fog's mirror, its application on the device, its near medium, the medium on the paths' legs (I-0149 T7a), the hits' built-in sets' rows (I-0144 RESULT-34)\n");
    return 0;
} catch(const std::exception& e){std::printf("FAIL rt scene: %s\n",e.what());return 1;}
