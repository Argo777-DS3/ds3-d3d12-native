// I-0117 R5 (RT-PT-PLAN §8, D-0237): the sun's shadow traced (on with the rays). In place of the original's mask layer
// (GXScreenSpaceCascadedShadow_Soft from the cascade atlas, then its blur passes: SunShadowStage), one ray a G-buffer pixel from
// the surface the raster depth holds toward the sun, through the frame's top level with the sun casters' mask (RtMaskSun) and
// the alpha-tested slices' test (rt_material.hlsli): the shadow term in the mask's w (1 lit, 0 in shadow). On the main view by
// default: sharp (one ray; the `cone` below on frames Ray Reconstruction denoises, D-0237), xyz the « no shadow » packed depth
// (0, 0, 1) as the original's OutputColor (the blur that reads it is not run; the composite then writes the mask's RGB); the
// Player menu views' xyz and blur by `neutral` (below). Pixel programmes
// over one full-screen triangle, by the G-buffer stencil bit 0x08 as the original's: `fill` (bit clear: OutputColor's value)
// and `trace` (bit set). I-0140 tranche 35: `blur`, the original's GXScreenSpaceShadow_Blur on a Player menu view's traced term
// (the menu views' penumbra, below). Compiled by dxc at build time (Build-GameBootstrap.ps1): vs_6_6 `vs`, ps_6_6 `fill`, `trace`
// and `blur`.
#define SunRoot "RootFlags(CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED), CBV(b0), SRV(t0), SRV(t1), SRV(t2), "     "StaticSampler(s0, filter=FILTER_MIN_MAG_MIP_LINEAR, addressU=TEXTURE_ADDRESS_WRAP, addressV=TEXTURE_ADDRESS_WRAP, addressW=TEXTURE_ADDRESS_WRAP)"
#include "rt_material.hlsli"
#define RtMaskSunBits 2u   // RtMaskSun (rt_scene.h): the sun casters
// RtSunConstants (rt_scene.h): the camera as RtViewConstants (rows with the near and far planes, the lens scales, the jitter and
// the reciprocal extent), the depth's slot, whether a material table is bound (I-0119 R3a); the direction toward the sun (world, unit) and the
// ray's offset (metres, then a share of the distance, the ray's TMin; w 1: the orientation witness, rt-shadow-witness.flag).
// I-0123 RR-b: `cone` the cosine of the sun's angular radius (0: the sharp ray), `seed` the frame's.
// I-0140 tranche 31: `neutral` 1, the mask's xyz white (a Player menu view's: its lighting reads them as the neutral white), else (0, 0, 1).
// I-0140 tranche 35: `neutral` 2, a menu view's target that a blur pass reads next: xyz white where the G-buffer stencil bit 0x08 is
// set (`trace`, `blur`) and black where it is clear (`fill`), the blur's stand-in for the original's packed depth there (its
// OutputColor's (0, 0, 1), the depth 1, whose weight is 0); `source` the bindless slot of the target a blur pass reads, `blur` its
// scale (the original's [[GXRS+0x5368]+0x128] x the ShadowParam's Blur Radius, in pixels a tap unit).
struct Sun {float4 right;float4 up;float4 forward;float4 position;float4 jitter;uint width;uint height;uint depth;uint materials;float4 sun;float4 offset;float cone;uint seed;uint neutral;uint probe;
    uint source;float blur;uint gb3;uint builtin;uint4 builtin_sets[2];   // I-0144 12.1 suite 12: RtSunConstants' gb3, builtin, builtin_sets
    uint gb1;float class0_mult;float class0_add;uint reserved;};   // I-0144 12.1 GB1.z: RtSunConstants' gb1 and the class-0 pair's z
ConstantBuffer<Sun> sun:register(b0);
RaytracingAccelerationStructure scene:register(t0);
StructuredBuffer<RtMaterialRecord> table:register(t1);
ByteAddressBuffer rows:register(t2);   // RtInstanceRow by instance index
SamplerState wrap:register(s0);
struct Out {float4 position:SV_Position;};
[RootSignature(SunRoot)]
Out vs(uint id:SV_VertexID){Out o;const float2 uv=float2((id<<1)&2,id&2);o.position=float4(uv*float2(2,-2)+float2(-1,1),0,1);return o;}
float3 Rgb(){return sun.neutral!=0?float3(1,1,1):float3(0,0,1);}
[RootSignature(SunRoot)]
float4 fill(Out i):SV_Target{return float4(sun.neutral==2?float3(0,0,0):Rgb(),(sun.probe&4u)!=0?254/255.0:1);}   // 254: the caster witness's « no ray » (RtSunCasterCode's comment)
// I-0144 « Next » 7 (rt-sun-skip-alpha.flag, a test tool; the fourth step review's M1): RtOccluded for the sun's casters where an
// alpha-tested slice (RT_RECORD_ALPHA) never commits. Not a ray flag: RAY_FLAG_CULL_NON_OPAQUE would pass whole instances forced
// non-opaque (rt_scene.cpp's RtFillInstanceDescs), their opaque slices and the sets whose slices answer different rays included.
bool RtOccludedNoAlpha(RayDesc ray){
    RayQuery<RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH> query;
    query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskSunBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        // The fifth step review's L3: RtKeeps keeps every hit of a slice without RT_RECORD_ALPHA, so it is not asked.
        if((record.flags&RT_RECORD_ALPHA)==0 && RtAnswers(record,RtMaskSunBits))query.CommitNonOpaqueTriangleHit();}
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT;
}
// I-0144 « Next » 7 (rt-sun-caster-witness.flag, a test tool; RtSunConstants::probe bit 4, with a material table): which caster stops
// the pixel's sun ray, written in w as a code over the mask's 8 bits in place of the term (the frame's lighting then reads a wrong sun:
// a bounded run's world pictures are what is read). 255: no caster (lit). Otherwise the nearest caster (a full search; each non-opaque
// candidate taken by RtOccluded's test: its slice answering the sun's mask and kept by its alpha test) at t metres from the ray's
// origin (the surface pulled back by the offset): min(round(t / 2 x 126), 126), so 1.6 cm a step to 2 m, farther 126; plus 127 when
// that caster's slice is alpha-tested (RT_RECORD_ALPHA): 0-126 an opaque slice, 127-253 an alpha-tested one. 254 where no ray was
// cast under the witness (the step review's L1 and L2): `fill`'s pixels (the G-buffer stencil bit 0x08 clear), the sky's, and every
// pixel of a frame without a material table (a frame the pass does not trace at all is cleared white, 255, as without the flag:
// scene_pass_lighting.cpp). The alpha class is the committed triangle's own: the last candidate this loop committed when the query's
// committed triangle is that one (its instance, geometry and primitive: L4); when it is another one (an opaque triangle the traversal
// committed), opaque (its slice not read, an instance without records having none).
uint RtSunCasterCode(RayDesc ray){
    RayQuery<RAY_FLAG_NONE> query;
    query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskSunBits,ray);
    uint3 kept=uint3(~0u,~0u,~0u);bool alpha=false;
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if(RtAnswers(record,RtMaskSunBits) && RtKeeps(record,RtRowOf(rows,query.CandidateInstanceIndex()).scroll,query.CandidatePrimitiveIndex(),
            query.CandidateTriangleBarycentrics(),wrap)){
            kept=uint3(query.CandidateInstanceIndex(),query.CandidateGeometryIndex(),query.CandidatePrimitiveIndex());alpha=(record.flags&RT_RECORD_ALPHA)!=0;query.CommitNonOpaqueTriangleHit();}}
    if(query.CommittedStatus()!=COMMITTED_TRIANGLE_HIT)return 255u;
    const float t=query.CommittedRayT();
    const bool same=all(kept==uint3(query.CommittedInstanceIndex(),query.CommittedGeometryIndex(),query.CommittedPrimitiveIndex()));
    return (same && alpha?127u:0u)+min(uint(round(t/2*126)),126u);
}
// I-0144 « Next » 7, D-0318 (RtSunConstants::probe bits 8 and 32, by default; with a material table): the sun's term a share of
// light let through: each alpha-tested caster (a slice with RT_RECORD_ALPHA answering the sun's mask and kept by its alpha test: every
// alpha-tested slice, the grass's and the leaves' cards among them) the ray crosses lets FoliagePass() of it through (0.8 with bit 32;
// 0.5 without, rt-sun-foliage-half.flag, a test tool: a ray in a clump crosses several cards, so half a card left its inside dark,
// i144-t5j); any other caster stops it (0). A limit: the geometries are built without NO_DUPLICATE_ANYHIT_INVOCATION, so a card
// reported twice counts twice (darker). no-rt-sun-foliage.flag (a test tool) clears bit 8: every caster stops the ray, as before.
// Bit 16 (rt-sun-foliage-split.flag, a test tool): on the screen's right half only, the left half as without bit 8 (bits 1 and 2
// still apply there), for one frame's comparison.
float FoliagePass(){return (sun.probe&32u)!=0?0.8:0.5;}
float RtSunFoliage(RayDesc ray){
    RayQuery<RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH> query;
    query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskSunBits,ray);
    float pass=1;
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if(!RtAnswers(record,RtMaskSunBits) || !RtKeeps(record,RtRowOf(rows,query.CandidateInstanceIndex()).scroll,query.CandidatePrimitiveIndex(),
            query.CandidateTriangleBarycentrics(),wrap))continue;
        if((record.flags&RT_RECORD_ALPHA)==0){query.CommitNonOpaqueTriangleHit();continue;}   // a caster that stops it: the search ends
        pass*=FoliagePass();
        if(pass<0.5/255){pass=0;query.Abort();}}
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT?0:pass;
}
// I-0144 12.1 suite 12 (01's NativeSunBuiltIn; RtSunConstants::builtin_sets): the term of a pixel whose light set is the engine's built-in
// record, its light 0 the class's white default (a key the native banks do not answer, its id missing: Smouldering Lake's lava {138000000, -1}): the casters
// the original's cascades drew alone, an instance whose id carries RT_INSTANCE_SUN_ENGINE (rt_scene.h's kRtInstanceSunEngine), D-0316's
// added casters passed. Every candidate is taken here (RAY_FLAG_FORCE_NON_OPAQUE, the opaque instances among them); with a material table
// an engine caster stops the ray as the default traversal leaves it: an opaque instance (its row's lit.x bit 1 clear: not
// FORCE_NON_OPAQUE) committed unread (the step review's H1); a non-opaque one's slice kept by its answer to the sun's mask and its alpha test, an alpha-tested one letting FoliagePass() through
// under `foliage` (RtSunFoliage's rule); without a table every engine caster stops the ray. 1 lit, 0 in shadow. RT_INSTANCE_SUN_ENGINE: rt_material.hlsli's
// (the rays' hits read it too, I-0144 RESULT-34).
float RtSunEngineOnly(RayDesc ray,bool foliage){
    RayQuery<RAY_FLAG_FORCE_NON_OPAQUE> query;
    query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskSunBits,ray);
    float pass=1;
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE || (query.CandidateInstanceID()&RT_INSTANCE_SUN_ENGINE)==0)continue;
        if(sun.materials==0){query.CommitNonOpaqueTriangleHit();query.Abort();continue;}
        const RtInstanceRow row=RtRowOf(rows,query.CandidateInstanceIndex());
        if((row.lit.x&2u)==0){query.CommitNonOpaqueTriangleHit();query.Abort();continue;}
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if(!RtAnswers(record,RtMaskSunBits) || !RtKeeps(record,row.scroll,query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics(),wrap))continue;
        if(!foliage || (record.flags&RT_RECORD_ALPHA)==0){query.CommitNonOpaqueTriangleHit();query.Abort();continue;}
        pass*=FoliagePass();
        if(pass<0.5/255){pass=0;query.Abort();}}
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT?0:pass;
}
// I-0144 12.1 GB1.z (01's NativeSunBuiltIn): the original's stencil-class-0 mask on light 0 at the pixel, t32.z = GB1.z x FC_Mult.z +
// FC_Add.z (GXRend_CompositeShadowMask, K-0497: GB1 read ClampPoint, the same texel here; its UNORM target clamps, so saturate). The
// native writes no stencil bit 0x10 (every pixel class 0), so the class-0 pair alone. On a frame where D-0316's override applies (the
// composite's class-0 draw writes t32.z = 1 where the traced sun drew) the mask goes into the term instead (the caller gives the pair;
// on any other frame it gives (0, 1), the composite then masking t32.z itself, the step review's H1): the light pass's
// product light 0 x t32.z x w is then the original's for that pixel, every other pixel as D-0316.
// Quantised to 8 bits as the original's t32.z (a UNORM8 target: x 255 + 0.5, truncated; the third step review's L2), which its light
// pass multiplies by t32.w in float (the second step review's M2); the native's product is then rounded once more, into the mask's w:
// exact where w is 0 or 1; where w is fractional (the foliage share) under one step off the original's product of its two UNORM8 values
// (up to 0.5 + q / 2 steps, q the quantised mask; the fourth review's M1), not measured.
float RtSunClass0Mask(uint2 p){
    Texture2D<float4> gb1=ResourceDescriptorHeap[sun.gb1];
    return floor(saturate(gb1.Load(int3(p,0)).z*sun.class0_mult+sun.class0_add)*255+0.5)/255;
}
// Whether the pixel's light set is one of `builtin_sets` (GB3.w x 255 rounded: with an exact UNORM8 to float conversion, the set
// rt_lights.hlsl's truncation gives for every value).
bool RtSunBuiltInSet(uint2 p){
    if(sun.builtin==0)return false;
    Texture2D<float4> gb3=ResourceDescriptorHeap[sun.gb3];
    const uint set=min(uint(gb3.Load(int3(p,0)).w*255+0.5),255u);
    const uint4 words=sun.builtin_sets[set>>7];const uint lane=(set>>5)&3;
    const uint word=lane==0?words.x:lane==1?words.y:lane==2?words.z:words.w;
    return ((word>>(set&31))&1u)!=0;
}
[RootSignature(SunRoot)]
float4 trace(Out i):SV_Target{
    const uint2 p=uint2(i.position.xy);
    Texture2D<float> depth=ResourceDescriptorHeap[sun.depth];
    const float d=depth.Load(int3(p,0));
    if(d>=1)return float4(Rgb(),(sun.probe&4u)!=0?254/255.0:1);
    // The pixel's surface as the control view finds it (rt_view.hlsl): the ray through the pixel's centre, the jitter undone, at
    // the distance the raster depth gives.
    const float2 ndc=float2((p.x+0.5)*sun.jitter.z*2-1,1-(p.y+0.5)*sun.jitter.w*2)-sun.jitter.xy;
    const float3 v=float3(ndc.x/sun.forward.w,ndc.y/sun.position.w,1);
    const float scale=length(v);const float3 eye=(v.x*sun.right.xyz+v.y*sun.up.xyz+v.z*sun.forward.xyz)/scale;
    const float a=sun.up.w/(sun.up.w-sun.right.w);const float r=a*sun.right.w/(a-d)*scale;
    // Pulled back toward the eye by the offset (the depth's precision and the raster's LOD against the rays' LOD 0), then traced
    // toward the sun from a small distance on.
    const float back=sun.offset.x+sun.offset.y*r;
    // I-0118 (rt-shadow-witness.flag, a test tool): a surface facing away from the sun (its normal from the rebuilt positions'
    // screen derivatives) written 0.5 whatever its ray, so the mask's picture tells it apart from a ray's shadow (0) and a lit
    // surface (1). Computed only with the flag (a branch on a constant), never under the caster witness (bit 4 below: 0.5 its code 128,
    // the step review's L3); under the foliage pass (bit 8, by default) it is taken first, its 0.5 (128) then told from the 0.8
    // pass's shares by the byte (204, 163, 131, 104 and down); refused at startup with the half pass (rt-sun-foliage-half.flag), whose
    // one card is 128 too (the D-0318 step review's M1); the derivatives are undefined in a quad that also holds a
    // sky pixel (returned above), so a silhouette's pixels may be misread.
    if(sun.offset.w!=0 && (sun.probe&4u)==0){const float3 surface=sun.position.xyz+eye*r;const float3 facing=cross(ddy(surface),ddx(surface));
        if(dot(facing,sun.sun.xyz)*dot(facing,-eye)<0)return float4(Rgb(),0.5);}   // the normal toward the eye, then against the sun
    // I-0123 RR-b: on a frame Ray Reconstruction denoises, toward a point of the sun's disc (a new sample a pixel a frame), else sharp.
    const float3 toward=sun.cone>0?RtConeSample(sun.sun.xyz,sun.cone,RtRandom2(p,sun.seed,0)):sun.sun.xyz;
    RayDesc ray;ray.Origin=sun.position.xyz+eye*max(r-back,0);ray.Direction=toward;ray.TMin=sun.offset.z;ray.TMax=1.0e5;
    // I-0144 « Next » 7 (test tools, RtSunConstants::probe): bit 1 the ray's TMin 0.5 m plus the pull-back, so about that far past
    // the surface; bit 2 the alpha-tested slices passed (RtOccludedNoAlpha, with a material table; without one every instance is opaque);
    // bit 4 the nearest caster's code in w (RtSunCasterCode above; bit 2 then not applied, bit 1 still), 254 without a material table.
    if((sun.probe&1u)!=0)ray.TMin=max(ray.TMin,0.5+back);
    if((sun.probe&4u)!=0)return float4(Rgb(),(sun.materials!=0?RtSunCasterCode(ray):254u)/255.0);
    // I-0144 12.1 suite 12 (01's NativeSunBuiltIn): a pixel of a built-in set, the engine's casters alone (RtSunEngineOnly above), the
    // foliage's share under bit 8 as below (its right-half split, bit 16, included); not under bits 2 and 4 (test tools: the term as before).
    // I-0144 12.1 GB1.z: times the original's class-0 mask on that light (RtSunClass0Mask above), as the original treats it whole.
    if((sun.probe&2u)==0 && RtSunBuiltInSet(p))
        return float4(Rgb(),RtSunEngineOnly(ray,(sun.probe&8u)!=0 && sun.materials!=0 && ((sun.probe&16u)==0 || p.x*2>=sun.width))*RtSunClass0Mask(p));
    // Bit 8 the foliage's share let through (RtSunFoliage above, with a material table; by default), bit 16 on the right half only.
    if((sun.probe&8u)!=0 && sun.materials!=0 && ((sun.probe&16u)==0 || p.x*2>=sun.width))return float4(Rgb(),RtSunFoliage(ray));
    const bool hit=(sun.probe&2u)!=0 && sun.materials!=0?RtOccludedNoAlpha(ray):RtOccluded(scene,table,rows,sun.materials!=0,RtMaskSunBits,ray,wrap);
    return float4(Rgb(),hit?0:1);
}
// I-0140 tranche 35: the original's screen-space shadow blur (GXScreenSpaceShadow_Blur, ps_5_0, read with fxc /dumpbin from the
// I-0063 programme cache; its block cbBlurParam from 1D7850, SUN-SHADOWS-C4-STATIC-PREP 3.2) on a pixel with the stencil bit
// 0x08: the centre with the weight 1, then 12 taps at (x, y) * `blur` pixels from it (ClampPoint: the texel holding the point,
// the edge's beyond the view), each weighted by G = exp(-(x x + y y) / 2) / sqrt(2 pi) times exp(-100 (z - z0)^2 / z0^2), z the
// tap's view depth and z0 the centre's (the original decodes them from the source's packed xyz and linearises them by
// g_vDepthComputeParam; this pass reads the depth plane and linearises it by the camera's planes, as `trace` does: the ratio is
// the same); w the weighted mean of the taps' w. A tap the source marks off the G-buffer (xyz black, `fill` above) weighs 0, as
// the original's packed depth 1 there. xyz Rgb(): white (the last pass's mask) or the flag of a further pass's source.
static const float2 kBlurTaps[12]={float2(0,-2),float2(-1,-1),float2(0,-1),float2(1,-1),float2(-2,0),float2(-1,0),float2(1,0),float2(2,0),
    float2(-1,1),float2(0,1),float2(1,1),float2(0,2)};
float ViewDepth(float d){const float a=sun.up.w/(sun.up.w-sun.right.w);return a*sun.right.w/(a-d);}
// FIXED(I-0140 t35 shadow blur, 2026-11-22): Status page body, creation views; witness i66-native-i140-t35-face: the neck's hard diagonal
//   edge under the jaw soft as the original's (journal blur 6 and 8, 16795 traced and 16795 blurred frames, none refused); pixels off by
//   more than 12 levels 3.5-4.0 % before, 2.1-2.8 % now. D-0317.
[RootSignature(SunRoot)]
float4 blur(Out i):SV_Target{
    Texture2D<float4> source=ResourceDescriptorHeap[sun.source];
    Texture2D<float> depth=ResourceDescriptorHeap[sun.depth];
    const float2 centre=i.position.xy;const int2 last=int2(sun.width,sun.height)-1;
    const float z0=ViewDepth(depth.Load(int3(int2(centre),0)));
    float weights=1,sum=source.Load(int3(int2(centre),0)).w;
    [unroll] for(uint k=0;k<12;++k){
        const int2 q=clamp(int2(floor(centre+kBlurTaps[k]*sun.blur)),int2(0,0),last);
        const float4 tap=source.Load(int3(q,0));
        const float dz=ViewDepth(depth.Load(int3(q,0)))-z0;
        const float w=tap.x>0.5?exp(-0.5*dot(kBlurTaps[k],kBlurTaps[k]))*0.39894228*exp(-100*dz*dz/(z0*z0)):0;
        weights+=w;sum+=w*tap.w;}
    return float4(Rgb(),sum/weights);
}
