// I-0117 (R2 T4, R2-PLAN §3): the control view (rt-view.flag, a test tool). One primary ray a pixel of the main view through the
// frame's top level, from the camera as the raster's projection makes it (BuildSceneView's lens, the upscaler's jitter undone),
// against the raster depth right after the G-buffer (the deferred rows only: no transparent, effect or forward row has written it
// yet). Each pixel is classed: the traced distance within 2 cm + 1 % of the raster's (agree), within 5 % (close), nearer, farther,
// no hit where the raster has a surface (missed), no surface in either (sky), a hit where the raster has none (extra); the counts
// go to a raw buffer (one word a class) and two pictures: the traced scene (I-0119 R3a: each hit's albedo from its material record,
// rt_material.hlsli, at the level the primary ray's cone gives; a slice without a material its instance's colour) and the classes.
// I-0119 R3b: at the agreeing pixels whose hit has a material, its albedo, F0, gloss and normal against the G-buffer the raster wrote
// there, counted by programme family, and a third picture of the differences (red albedo, green gloss, blue normal). Every resource
// but the scene, the material table, the rows and the counts is reached through the bindless heap. Compiled by dxc at build time (Build-GameBootstrap.ps1).
#define ViewRoot "RootFlags(CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED), CBV(b0), SRV(t0), SRV(t1), SRV(t2), UAV(u0), UAV(u1), "     "StaticSampler(s0, filter=FILTER_MIN_MAG_MIP_LINEAR, addressU=TEXTURE_ADDRESS_WRAP, addressV=TEXTURE_ADDRESS_WRAP, addressW=TEXTURE_ADDRESS_WRAP)"
#include "rt_material.hlsli"
// RtViewConstants (rt_scene.h): the camera's rows (world space) with the near and far planes, the lens scales sx, sy, the jitter in
// NDC and the reciprocal extent; the extent, the slots (depth SRV, the two pictures' UAVs), the pass (1: clear the counts), the
// instance mask and whether a material table is bound; I-0119 R3b: the slots of the materials picture's UAV and of GB0 to GB3's SRVs
// (~0: no comparison).
struct View {float4 right;float4 up;float4 forward;float4 position;float4 jitter;uint width;uint height;uint depth;uint traced;uint classes;uint clear;uint mask;uint materials;
    uint differences;uint gb0;uint gb1;uint gb2;uint gb3;uint anisotropy;float texture_bias;uint pad2;   // R3c: the raster's samplers' anisotropy and mip bias
    uint gb4;uint3 pad3;float4 dominant;   // I-0125 R6a: GB4's SRV, the frame's dominant rows (RtAmbientOf)
    // I-0141 tranche 31 (the `census` entry below; `census` 0 for the control view alone): the traced sun (toward it, world: the
    // frame's rt_sun), the view's ShadowParam record Angle (w 1 when read), the shadow rays' offset (kRtShadowRayOffset), the samples'
    // stride in pixels, the census picture's UAV slot (RT_NONE: none) and the bounces' seed.
    // The census's occluders' mask, instances' and records' (RtMaskSun: the sun casters; share bit 16384: 0x07, the instances and slices
    // the view's, the sun's or the local lights' rays meet as surfaces; forward-only pieces and non-surface slices that do not cast,
    // which carry only the forward and reflection bits, excluded; an instance whose slices' classes are unknown keeps the engine's
    // bits, so such a forward-only piece may still be met).
    float4 census_sun;float4 census_alt;float4 census_offset;uint census;uint census_stride;uint census_picture;uint census_seed;
    uint census_occluders;uint3 census_pad;};
ConstantBuffer<View> view:register(b0);
RaytracingAccelerationStructure scene:register(t0);
StructuredBuffer<RtMaterialRecord> table:register(t1);
ByteAddressBuffer rows:register(t2);       // RtInstanceRow by instance index, then each skinned instance's frames word and slice bases
// RtViewCounts: agree, close, nearer, farther, missed, sky, extra, nearer_cw, alpha_met; then (R3b) from byte 64 one RtMaterialCheck
// of 16 words a programme family (RT_FAMILIES): the compared pixels, those within tolerance by channel (albedo, F0, gloss, normal), the
// summed errors (albedo and gloss in 8-bit steps, the normal in tenths of a degree); R3c: the signed albedo errors by channel and the
// signed gloss error (traced less raster, in steps, rounded; two's complement), the pixels whose second-layer weight is at least one
// half and their summed albedo error; two words unused. I-0125 R6a (20 words a family): from word 14 the ambient against GB4 at the
// same pixels, for the families that write one (RtMaterialCheck): compared, within 5 %, the signed and absolute sums of 256 log2 of the
// luminances' ratio (traced over raster), the pixels whose ambient's inputs were missing.
RWByteAddressBuffer counts:register(u0);
RWByteAddressBuffer census_out:register(u1);   // I-0141 tranche 31: the census's words (`census` below; `main` never reads it)
#define RT_INSTANCE_SKY 0x400000u   // I-0144 5f: rt_scene.h's kRtInstanceSky, bit 22 of an InstanceID (the sky's rule met), off where the id indexes
#define RT_INSTANCE_ID_BITS 0x600000u   // I-0144 12.1 suite 12: the sky's bit and bit 21 (rt_scene.h's kRtInstanceSunEngine), both off where the id indexes
#define RT_FAMILIES 256
#define RT_FAMILY_BYTES 80
#define RT_COUNT_BYTES (64+RT_FAMILY_BYTES*RT_FAMILIES)
SamplerState wrap:register(s0);
float3 Hue(uint key){key=(key^61u)^(key>>16);key*=9u;key^=key>>4;key*=0x27d4eb2du;key^=key>>15;
    return float3(key&0xFF,(key>>8)&0xFF,(key>>16)&0xFF)/255.0*0.75+0.25;}
float3 Srgb(float3 c){c=saturate(c);return select(c<=0.0031308,12.92*c,1.055*pow(c,1/2.4)-0.055);}
[RootSignature(ViewRoot)]
[numthreads(8,8,1)]
void main(uint2 p:SV_DispatchThreadID){
    if(view.clear){for(uint w=16*(p.y*8+p.x);w<RT_COUNT_BYTES;w+=16*64)counts.Store4(w,uint4(0,0,0,0));return;}   // one group of 64
    uint kind=8;bool cw=false,met=false;float met_t=3.4e38;   // outside the extent: counted nowhere
    if(p.x<view.width && p.y<view.height){
        Texture2D<float> depth=ResourceDescriptorHeap[view.depth];
        const float d=depth.Load(int3(p,0));
        // The pixel's centre in NDC less the jitter the raster's projection added (m20 = 2 jx / W, m21 = -2 jy / H).
        const float2 ndc=float2((p.x+0.5)*view.jitter.z*2-1,1-(p.y+0.5)*view.jitter.w*2)-view.jitter.xy;
        const float3 v=float3(ndc.x/view.forward.w,ndc.y/view.position.w,1);   // view space at z = 1
        const float scale=length(v);
        RayDesc ray;ray.Origin=view.position.xyz;ray.Direction=(v.x*view.right.xyz+v.y*view.up.xyz+v.z*view.forward.xyz)/scale;
        ray.TMin=view.right.w*scale;ray.TMax=view.up.w*scale;   // between the raster's near and far planes
        RayQuery<RAY_FLAG_NONE> query;query.TraceRayInline(scene,view.materials?RAY_FLAG_NONE:RAY_FLAG_FORCE_OPAQUE,view.mask&0xFF,ray);
        while(query.Proceed()){
            if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
            const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
            // T5: the nearest alpha-tested candidate met (final review M3: counted only when not past the surfaces compared, below).
            if(RtAnswers(record,view.mask) && (record.flags&RT_RECORD_ALPHA))met_t=min(met_t,query.CandidateTriangleRayT());
            if(RtAnswers(record,view.mask) && RtKeeps(record,RtRowOf(rows,query.CandidateInstanceIndex()).scroll,query.CandidatePrimitiveIndex(),
                query.CandidateTriangleBarycentrics(),wrap))query.CommitNonOpaqueTriangleHit();
        }
        const bool hit=query.CommittedStatus()==COMMITTED_TRIANGLE_HIT;const float t=hit?query.CommittedRayT():0;
        float3 traced=0,classes=0,differences=0;RtSurface s=(RtSurface)0;uint family=0;bool emissive_blend=false;
        if(hit){
            // R3a: the hit's albedo (the primary ray's cone: a pixel's angle 2 / (sy H) at the distance); a slice without a material
            // its instance's colour, darkened with the distance.
            if(view.materials){const RtInstanceRow row=RtRowOf(rows,query.CommittedInstanceIndex());
                if(query.CommittedGeometryIndex()<row.count){
                    const RtMaterialRecord record=table[query.CommittedInstanceContributionToHitGroupIndex()+query.CommittedGeometryIndex()];family=min(record.family,RT_FAMILIES-1);emissive_blend=(record.flags&RT_RECORD_BLEND_EMISSIVE)!=0;
                    s=RtMaterialAt(table,record,row,rows,query.CommittedGeometryIndex(),query.CommittedObjectToWorld3x4(),query.CommittedPrimitiveIndex(),
                        query.CommittedTriangleBarycentrics(),ray.Direction,t*2*view.jitter.w/view.position.w,view.anisotropy,view.texture_bias,wrap,0);}}
            if(s.material)traced=sqrt(saturate(s.albedo));
            else traced=Hue((query.CommittedInstanceID()&~RT_INSTANCE_ID_BITS)*131u+query.CommittedGeometryIndex())*(0.45+0.55/(1+t/80));}
        if(d<1){
            const float a=view.up.w/(view.up.w-view.right.w);const float r=a*view.right.w/(a-d)*scale;   // z from the depth, then along the ray
            const float tolerance=0.02+0.01*r;
            kind=!hit?4:abs(t-r)<=tolerance?0:abs(t-r)<=0.02+0.05*r?1:t<r?2:3;
            // T5: a nearer hit on a triangle clockwise as DXR sees it (its front face by default; the raster's back face, its front
            // being counter-clockwise, for an unmirrored instance): counted again in word 7, drawn cyan.
            cw=kind==2 && query.CommittedTriangleFrontFace();
            met=met_t<=max(hit?t:0,r)*1.01+0.02;   // an alpha test met no farther than the farther of the two surfaces (its tolerance)
            const float grey=0.2+0.6*exp(-r/60);
            // I-0143 tranche 3: an agreeing pixel of an emissive map blend (RT_RECORD_BLEND_EMISSIVE) drawn green, to find them.
            classes=kind==0?(emissive_blend?float3(0.1,0.9,0.2):float3(grey,grey,grey)):kind==1?float3(1,0.9,0.1):kind==2?(cw?float3(0,0.9,0.9):float3(0.15,0.35,1)):kind==3?float3(1,0.5,0):float3(1,0,0);
            // R3b: where the traced surface is the raster's (agree) and has a material, its channels against the G-buffer the raster
            // wrote there (GB0 the normal × 0.5 + 0.5, GB1.x the gloss, GB2 the albedo through its sRGB view, GB3 sqrt F0): within
            // 8 steps of 255 (albedo and F0 compared as stored: sRGB, square root), the normal within 10 degrees; by family.
            if(kind==0 && s.material && view.gb0!=RT_NONE){
                Texture2D<float4> gb0=ResourceDescriptorHeap[view.gb0],gb1=ResourceDescriptorHeap[view.gb1],gb2=ResourceDescriptorHeap[view.gb2],gb3=ResourceDescriptorHeap[view.gb3];
                const float3 n=gb0.Load(int3(p,0)).xyz*2-1;const float gloss=gb1.Load(int3(p,0)).x;const float3 albedo=gb2.Load(int3(p,0)).rgb,f0=gb3.Load(int3(p,0)).rgb;
                const float3 da=abs(Srgb(albedo)-Srgb(s.albedo))*255,df=abs(f0-sqrt(saturate(s.f0)))*255;
                const float ea=max(da.x,max(da.y,da.z)),ef=max(df.x,max(df.y,df.z)),eg=abs(gloss-saturate(s.gloss))*255;
                const float en=dot(n,n)>0?degrees(acos(clamp(dot(normalize(n),s.normal),-1,1))):180;
                const uint at=64+RT_FAMILY_BYTES*family;
                counts.InterlockedAdd(at,1);counts.InterlockedAdd(at+4,ea<=8?1:0);counts.InterlockedAdd(at+8,ef<=8?1:0);counts.InterlockedAdd(at+12,eg<=8?1:0);
                counts.InterlockedAdd(at+16,en<=10?1:0);counts.InterlockedAdd(at+20,uint(min(ea,255)));counts.InterlockedAdd(at+24,uint(min(eg,255)));counts.InterlockedAdd(at+28,uint(min(en,180)*10));
                // R3c: the bias apart from the spread (a scale or a weight off shows in the signed sums; texel speckle cancels there).
                const int3 sa=int3(round((Srgb(s.albedo)-Srgb(albedo))*255));
                counts.InterlockedAdd(at+32,asuint(sa.x));counts.InterlockedAdd(at+36,asuint(sa.y));counts.InterlockedAdd(at+40,asuint(sa.z));
                counts.InterlockedAdd(at+44,asuint(int(round((saturate(s.gloss)-gloss)*255))));
                if(s.layer>=0.5){counts.InterlockedAdd(at+48,1);counts.InterlockedAdd(at+52,uint(min(ea,255)));}
                // I-0125 R6a: the hit's ambient (RtAmbientOf) against GB4 by luminance (1/1024 apart allowed).
                if(s.ambient==RT_AMBIENT_MISSING)counts.InterlockedAdd(at+72,1);
                else if(s.ambient!=RT_AMBIENT_NONE && view.gb4!=RT_NONE){Texture2D<float4> gb4=ResourceDescriptorHeap[view.gb4];
                    const float3 luma=float3(0.2126,0.7152,0.0722);
                    const float raster=dot(gb4.Load(int3(p,0)).rgb,luma),ambient=dot(RtAmbientOf(s,view.dominant),luma);
                    const int ratio=clamp(int(round(256*log2((ambient+1.0/1024)/(raster+1.0/1024)))),-4096,4096);   // clamped: a sample's sums in 32 bits up to 524 k saturated pixels a family (signed), 1 M (absolute)
                    counts.InterlockedAdd(at+56,1);counts.InterlockedAdd(at+60,abs(ambient-raster)<=0.05*max(ambient,raster)+1.0/1024?1:0);
                    counts.InterlockedAdd(at+64,asuint(ratio));counts.InterlockedAdd(at+68,uint(abs(ratio)));}
                differences=float3(saturate(ea/32),saturate(eg/32),saturate(en/30));}}
        else{kind=hit?6:5;classes=hit?float3(1,0,1):float3(0,0,0);}
        RWTexture2D<float4> traced_out=ResourceDescriptorHeap[view.traced];RWTexture2D<float4> classes_out=ResourceDescriptorHeap[view.classes];
        traced_out[p]=float4(traced,1);classes_out[p]=float4(classes,1);
        if(view.differences!=RT_NONE){RWTexture2D<float4> differences_out=ResourceDescriptorHeap[view.differences];differences_out[p]=float4(differences,1);}}
    // One atomic a class a wave.
    [unroll]for(uint k=0;k<7;++k){const uint n=WaveActiveCountBits(kind==k);if(n && WaveIsFirstLane())counts.InterlockedAdd(4*k,n);}
    {const uint n=WaveActiveCountBits(cw);if(n && WaveIsFirstLane())counts.InterlockedAdd(28,n);}
    {const uint n=WaveActiveCountBits(met && kind>=1 && kind<=4);if(n && WaveIsFirstLane())counts.InterlockedAdd(32,n);}
}

// I-0141 tranche 31 (share bit 8192, test tooling, a census frame only; RESULT « Suggested next step » 3): where a lightmapped
// surface's t26.a (the lightmap's alpha, DS3's GB1.z on the sun of a class-0 pixel: GBUF-FAMILIES §0) stands against the sun's ray,
// at the main view's pixels and at their bounces' hits. One sample a `census_stride` x `census_stride` block (its centre): the primary
// ray as `main`'s (the view's mask, the alpha test), kept where it meets the raster's surface (within 2 cm + 1 %) with a material; its
// surface's form counted, and a lightmapped one (its lightmaps read: RT_AMBIENT_DOL) is a pixel sample (population 0). From every
// kept surface one cosine-distributed bounce about its traced shading normal (like the GI's first leg, not it: RtMaskView, the alpha
// test, from the surface pushed along its triangle's normal, the hit's footprint at the bounce's own distance): its hit's form
// counted, and a lightmapped hit is a hit sample (population 1). For each sample, RT_CENSUS_DIRS directions: 0 the traced sun, 1 the
// view's ShadowParam Angle (the original's shadow sun where the record names no light set: 32000010's cuts), then a grid of the upper
// hemisphere (rings at 7.5 + 15 r degrees above the horizon, y up, every 15 degrees of azimuth from +x toward +z); along each, facing
// (the triangle's normal toward it) and unoccluded (CensusOccluded, census_occluders: the sun casters, or with share bit 16384 the
// view's, the sun's and the local lights' surfaces; the alpha test, TMin the shadow rays' offset.z): a
// pixel sample's ray from where rt_shadow.hlsl's `trace` starts it (the raster depth's point pulled back toward the eye by
// offset.x + offset.y r), a hit sample's from the hit pushed along its triangle's normal by the same at its distance from the camera
// (rt_reflect.hlsl's HitLight). The sun's direction is always the sharp one (on a frame Ray Reconstruction denoises the game's traced
// sun samples the sun's disc instead). The words of a population (RT_CENSUS_POP_WORDS, the first at 0, the second after it):
//   0-6 the forms met (0 no surface, 1 a surface without its records or material, 2 + RtSurface::ambient: 2 none, 3 lightmapped,
//   4 Ibl, 5 its inputs missing; 6 the pixels whose primary ray left the raster's surface); 7 and 8 the pixel samples whose GB1.z
//   is within 2.5 / 255 of t26.a, of those compared; 9 the sum of 255 |GB1.z - t26.a| there; 10 the bounces below their triangle
//   (not cast); 11 the samples facing the traced sun and unoccluded whose own instance id is past RT_CENSUS_INSTANCES (the
//   per-receiver words skip them; with share bit 16384, whose per-instance words are by occluder, a count of receivers alone);
//   16-63 t26.a's histogram, 16 bins of 1/16, by the traced sun's state: facing and unoccluded, facing and occluded, not facing;
//   64 + 6 k (direction k): facing, unoccluded, the sum of 255 |t26.a - v| over facing (v 1 unoccluded, else 0), the sum of 255 t26.a
//   over unoccluded, over occluded, the unoccluded with t26.a under 1/2;
//   1024 + i, the traced sun facing and unoccluded with t26.a under 1/2, by instance id i (the InstanceID, the collect's index; a
//   skinned or wind instance carries bit 23 there, so it always counts in word 11 and has no name); with share bit 16384 instead,
//   the traced sun facing and occluded with t26.a from 0.9 (lit in the bake), by the nearest occluder's instance id i: the shadows
//   the census's occluders cast where the bake has none, by caster (word 13 those whose occluder is the sample's own instance,
//   word 14 those whose occluder is past the range, word 15 them all);
//   1024 + RT_CENSUS_INSTANCES + i, the traced sun facing and unoccluded, by instance id; with share bit 16384 instead, the traced
//   sun facing and occluded with t26.a under 1/2, by the occluder's instance id i (the nearest hit the query accepts; one past the
//   range, skinned or wind, in word 12): the baked shadows the census's occluders explain, by caster.
// The picture (census_picture, each sample's block): the pixel samples by the traced sun: red unoccluded and t26.a under 1/2, orange
// under 0.9, green from 0.9; blue occluded and under 1/2, magenta occluded from 1/2; dark grey not facing; black no pixel sample.
#define RT_CENSUS_RINGS 6
#define RT_CENSUS_AZIMUTHS 24
#define RT_CENSUS_DIRS (2+RT_CENSUS_RINGS*RT_CENSUS_AZIMUTHS)
#define RT_CENSUS_INSTANCES 8192
#define RtCensusSunMask 2u   // RtMaskSun: the census's default occluders, the sun casters (rt_shadow.hlsl's)
#if 64+6*RT_CENSUS_DIRS>1024
#error the census's direction words reach the instance words at 1024
#endif
#define RT_CENSUS_POP_WORDS (1024+2*RT_CENSUS_INSTANCES)
#define RT_CENSUS_BYTES (8*RT_CENSUS_POP_WORDS)
#define RtCensusViewBits 1u   // RtMaskView: the eye's surfaces (the GI's rays)
float3 CensusDirection(uint k){
    if(k==0)return view.census_sun.xyz;
    if(k==1)return view.census_alt.w!=0 && dot(view.census_alt.xyz,view.census_alt.xyz)>1e-12?normalize(view.census_alt.xyz):float3(0,0,0);   // the record as it is (ShadowSunDirection copies it unnormalized)
    const uint g=k-2;const float e=radians(7.5+15.0*float(g/RT_CENSUS_AZIMUTHS)),a=radians(15.0*float(g%RT_CENSUS_AZIMUTHS));
    return float3(cos(e)*cos(a),sin(e),cos(e)*sin(a));}
// The first surface along `ray` (RtCensusViewBits, the alpha test): 0 none, 1 no records or material, 2 a surface (`s`, `id` its
// instance's InstanceID, `t` its distance). `cone` the ray cone's spread a metre (the footprint t × cone, as `main`'s).
uint CensusSurface(RayDesc ray,float cone,out RtSurface s,out uint id,out float t){
    s=(RtSurface)0;id=0;t=0;
    RayQuery<RAY_FLAG_NONE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtCensusViewBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if(RtAnswers(record,RtCensusViewBits) && RtKeeps(record,RtRowOf(rows,query.CandidateInstanceIndex()).scroll,query.CandidatePrimitiveIndex(),
            query.CandidateTriangleBarycentrics(),wrap))query.CommitNonOpaqueTriangleHit();}
    if(query.CommittedStatus()!=COMMITTED_TRIANGLE_HIT)return 0;
    t=query.CommittedRayT();id=query.CommittedInstanceID()&~RT_INSTANCE_ID_BITS;
    const RtInstanceRow row=RtRowOf(rows,query.CommittedInstanceIndex());
    if(query.CommittedGeometryIndex()>=row.count)return 1;
    const RtMaterialRecord record=table[query.CommittedInstanceContributionToHitGroupIndex()+query.CommittedGeometryIndex()];
    s=RtMaterialAt(table,record,row,rows,query.CommittedGeometryIndex(),query.CommittedObjectToWorld3x4(),query.CommittedPrimitiveIndex(),
        query.CommittedTriangleBarycentrics(),ray.Direction,t*cone,view.anisotropy,view.texture_bias,wrap,0);
    return s.material?2:1;}
// One word added by the wave (its lanes' sum, one atomic), at a population's word `at`.
void CensusAdd(uint pop,uint at,uint n){const uint sum=WaveActiveSum(n);if(sum && WaveIsFirstLane())census_out.InterlockedAdd(4*(pop*RT_CENSUS_POP_WORDS+at),sum);}
// A population's sample (`valid` false: a lane that takes part in the wave's sums only): its directions, its histogram, its instance.
// Returns the traced sun's state for the picture (0 unoccluded, 1 occluded, 2 not facing).
// RtOccluded's query (rt_material.hlsli) with its occluder: 0 none, else 1 + the committed instance's InstanceID (any accepted hit).
uint CensusOccluded(RayDesc ray){
    RayQuery<RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH> query;
    query.TraceRayInline(scene,RAY_FLAG_NONE,view.census_occluders,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if(RtAnswers(record,view.census_occluders) && RtKeeps(record,RtRowOf(rows,query.CandidateInstanceIndex()).scroll,query.CandidatePrimitiveIndex(),
            query.CandidateTriangleBarycentrics(),wrap))
            query.CommitNonOpaqueTriangleHit();}
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT?1+(query.CommittedInstanceID()&~RT_INSTANCE_ID_BITS):0;}
// The same with the nearest accepted hit (share bit 16384's occluder by name: the caster nearest the surface along the ray).
uint CensusNearestOccluder(RayDesc ray){
    RayQuery<RAY_FLAG_NONE> query;
    query.TraceRayInline(scene,RAY_FLAG_NONE,view.census_occluders,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if(RtAnswers(record,view.census_occluders) && RtKeeps(record,RtRowOf(rows,query.CandidateInstanceIndex()).scroll,query.CandidatePrimitiveIndex(),
            query.CandidateTriangleBarycentrics(),wrap))
            query.CommitNonOpaqueTriangleHit();}
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT?1+(query.CommittedInstanceID()&~RT_INSTANCE_ID_BITS):0;}
// `origin` the sun rays' start (the header above).
uint CensusSample(uint pop,bool valid,RtSurface s,uint id,float3 origin){
    const float a=saturate(s.lightmap_sun);const uint a255=uint(round(a*255));
    uint state=2;
    for(uint k=0;k<RT_CENSUS_DIRS;++k){
        const float3 dir=CensusDirection(k);
        const bool facing=valid && dot(dir,dir)>0.5 && dot(dir,s.geometric)>0;
        bool open=false;uint occluder=0;
        if(facing){RayDesc ray;ray.Origin=origin;ray.Direction=dir;ray.TMin=view.census_offset.z;ray.TMax=1.0e5;
            occluder=CensusOccluded(ray);open=occluder==0;
            // Share bit 16384, the traced sun's direction, a baked shadow (t26.a under 1/2) the occluders explain, or a shadow they cast
            // on a surface lit in the bake (from 0.9): named by the nearest.
            if(k==0 && !open && view.census_occluders!=RtCensusSunMask && (a<0.5 || a>=0.9))occluder=CensusNearestOccluder(ray);}
        const uint at=64+6*k;
        CensusAdd(pop,at,facing?1:0);CensusAdd(pop,at+1,open?1:0);
        CensusAdd(pop,at+2,facing?(open?255-a255:a255):0);CensusAdd(pop,at+3,open?a255:0);CensusAdd(pop,at+4,facing && !open?a255:0);
        CensusAdd(pop,at+5,open && a<0.5?1:0);
        if(k==0 && valid){state=facing?(open?0:1):2;
            census_out.InterlockedAdd(4*(pop*RT_CENSUS_POP_WORDS+16+16*state+min(uint(a*16),15u)),1);
            const bool every=view.census_occluders!=RtCensusSunMask;   // share bit 16384's occluders
            if(open){if(id<RT_CENSUS_INSTANCES){if(!every)census_out.InterlockedAdd(4*(pop*RT_CENSUS_POP_WORDS+1024+RT_CENSUS_INSTANCES+id),1);
                    if(a<0.5 && !every)census_out.InterlockedAdd(4*(pop*RT_CENSUS_POP_WORDS+1024+id),1);}
                else census_out.InterlockedAdd(4*(pop*RT_CENSUS_POP_WORDS+11),1);}
            else if(every && facing && a<0.5){const uint o=occluder-1;
                census_out.InterlockedAdd(4*(pop*RT_CENSUS_POP_WORDS+(o<RT_CENSUS_INSTANCES?1024+RT_CENSUS_INSTANCES+o:12)),1);}
            else if(every && facing && a>=0.9){const uint o=occluder-1;
                census_out.InterlockedAdd(4*(pop*RT_CENSUS_POP_WORDS+(o<RT_CENSUS_INSTANCES?1024+o:14)),1);
                CensusAdd(pop,13,o==id?1:0);CensusAdd(pop,15,1);}}}
    return state;}
[RootSignature(ViewRoot)]
[numthreads(8,8,1)]
void census(uint2 q:SV_DispatchThreadID){
    if(view.clear){for(uint w=16*(q.y*8+q.x);w<RT_CENSUS_BYTES;w+=16*64)census_out.Store4(w,uint4(0,0,0,0));return;}   // one group of 64
    const uint stride=max(view.census_stride,1u);const uint2 p=q*stride+stride/2;
    const bool inside=p.x<view.width && p.y<view.height;
    const float cone=2*view.jitter.w/view.position.w;   // a pixel's angle (`main`'s)
    // The pixel's surface (`main`'s ray), kept where it is the raster's.
    RtSurface s=(RtSurface)0;uint id=0,form=7;float t=0;bool kept=false;float3 origin=0;
    if(inside){
        Texture2D<float> depth=ResourceDescriptorHeap[view.depth];const float d=depth.Load(int3(p,0));
        const float2 ndc=float2((p.x+0.5)*view.jitter.z*2-1,1-(p.y+0.5)*view.jitter.w*2)-view.jitter.xy;
        const float3 v=float3(ndc.x/view.forward.w,ndc.y/view.position.w,1);const float scale=length(v);
        RayDesc ray;ray.Origin=view.position.xyz;ray.Direction=(v.x*view.right.xyz+v.y*view.up.xyz+v.z*view.forward.xyz)/scale;
        ray.TMin=view.right.w*scale;ray.TMax=view.up.w*scale;
        const uint met=view.materials?CensusSurface(ray,cone,s,id,t):1;
        form=met<2?met:2+min(s.ambient,3u);
        if(met==2){const float b=view.up.w/(view.up.w-view.right.w);const float r=d<1?b*view.right.w/(b-d)*scale:-1;
            kept=r>0 && abs(t-r)<=0.02+0.01*r;if(!kept)form=6;
            origin=view.position.xyz+ray.Direction*max(r-(view.census_offset.x+view.census_offset.y*r),0);}}   // `trace`'s start
    [unroll]for(uint f=0;f<7;++f)CensusAdd(0,f,form==f?1:0);
    const bool pixel=kept && s.ambient==RT_AMBIENT_DOL;
    // GB1.z against t26.a at the pixel samples.
    uint gb_match=0,gb_error=0;const bool gb=pixel && view.gb1!=RT_NONE;
    if(gb){Texture2D<float4> gb1=ResourceDescriptorHeap[view.gb1];const float z=gb1.Load(int3(p,0)).z;
        const float e=abs(z-saturate(s.lightmap_sun));gb_match=e<=2.5/255?1:0;gb_error=uint(round(e*255));}
    CensusAdd(0,7,gb_match);CensusAdd(0,8,gb?1:0);CensusAdd(0,9,gb_error);
    const uint state=CensusSample(0,pixel,s,id,origin);
    // The bounce from every kept surface (the pixel's cone spread, its footprint at the bounce's own distance).
    RtSurface h=(RtSurface)0;uint hid=0,hform=7;bool below=false;
    if(kept){const float2 u=RtRandom2(p,view.census_seed,0x51);float3 tb,bb;RtBasis(s.normal,tb,bb);
        const float sr=sqrt(u.x),phi=6.2831853*u.y;const float3 dir=normalize(tb*(sr*cos(phi))+bb*(sr*sin(phi))+s.normal*sqrt(max(0,1-u.x)));
        below=dot(dir,s.geometric)<=0;
        if(!below){RayDesc ray;ray.Origin=s.position+s.geometric*(view.census_offset.x+view.census_offset.y*t);ray.Direction=dir;
            ray.TMin=view.census_offset.z;ray.TMax=1.0e5;float th=0;
            const uint met=CensusSurface(ray,cone,h,hid,th);hform=met<2?met:2+min(h.ambient,3u);}}
    [unroll]for(uint g=0;g<6;++g)CensusAdd(1,g,hform==g?1:0);
    CensusAdd(1,10,below?1:0);
    CensusSample(1,hform==3,h,hid,h.position+h.geometric*(view.census_offset.x+view.census_offset.y*length(h.position-view.position.xyz)));
    // The picture: every block that holds a pixel (the edges' too).
    if(all(q*stride<uint2(view.width,view.height)) && view.census_picture!=RT_NONE){RWTexture2D<float4> picture=ResourceDescriptorHeap[view.census_picture];
        const float a=saturate(s.lightmap_sun);
        const float3 c=!pixel?float3(0,0,0):state==2?float3(0.25,0.25,0.25):state==0?(a<0.5?float3(1,0,0):a<0.9?float3(1,0.55,0):float3(0,0.85,0)):
            (a<0.5?float3(0.1,0.3,1):float3(1,0,1));
        const uint2 o=q*stride;
        for(uint y=0;y<stride;++y)for(uint x=0;x<stride;++x)if(o.x+x<view.width && o.y+y<view.height)picture[o+uint2(x,y)]=float4(c,1);}
}
