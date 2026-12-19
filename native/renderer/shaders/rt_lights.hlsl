// I-0122 R4a (R4-PLAN §4; on with the rays): the frame's local lights shaded natively from the one list, in place of the original's
// tile batches of GXLightAcc_DPointLightN, LegacyDPointLightN and DSpotLightN: one full-screen triangle, each pixel summing the lights
// its 128-pixel tile holds (the batches' binning, in their order), added (blend ONE/ONE, as the programmes) into the diffuse and
// specular accumulation targets. The programmes' common factors: the diffuse × (1 − F0 / 2), the specular × F0 (F0 = GB3²), both
// (I-0126 R7c, D-0251: no SSAO term since the SSAO's removal; I-0144 tranche 1, D-0308's default: the occlusion term `ao` again, the
// diffuse with its translucency and the specular × the term at the pixel, as the original's programmes multiply their whole o0). R4b (R4-PLAN §3, the plan's R5b): a shadowed light (RT_LIGHT_SHADOWED) as the `Shadowed` programmes
// take it, its visibility v = 1 + strength × (s − 1) on the diffuse and the specular (not the translucency), s from one ray toward
// the light through the frame's top level (the local casters' mask RtMaskLocal and the alpha test, as the sun's) instead of the
// local atlas's four taps; with no top level this frame (`traced` 2) the shadowed lights are shaded unshadowed (I-0131 R10a: the
// local atlas and the shadowed batches are removed). Compiled by dxc at build time
// (Build-GameBootstrap.ps1): vs_6_6 `vs`, ps_6_6 `shade`, `pt` and (I-0144 5h, a test tool) `fills`.
// R4c (R4-PLAN §7, the PT level: rt-level.txt « pt », on a frame Ray Reconstruction denoises with a top level): every light of the
// tile casts, `pt` in place of `shade`: one light a pixel chosen in proportion to its unshadowed terms, its ray, its terms weighted
// as an unbiased estimate of them all, added with the tile's unshadowed translucency.
// I-0144 tranche 1 round 2 (by default since D-0318; rt-local-cast.flag before): every light casts at the RT level too: `pt` on a frame RR denoises
// (the caller's choice), `shade` with RT_LIGHTS_CAST on the other traced frames (no denoiser on the direct light: the strongest
// unshadowed lights a pixel, up to four (the shadows level's count), one ray each, sharp, the shadowed ones whole; under
// RT_LIGHTS_CAST_SPHERE, a test tool, the picked ones' ray aims at a point of their sphere, a seed a frame).
#define LightsRoot "RootFlags(CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED), CBV(b0), SRV(t0), SRV(t1), SRV(t2), SRV(t3), SRV(t4), "     "StaticSampler(s0, filter=FILTER_MIN_MAG_MIP_LINEAR, addressU=TEXTURE_ADDRESS_WRAP, addressV=TEXTURE_ADDRESS_WRAP, addressW=TEXTURE_ADDRESS_WRAP)"
#include "rt_lights.hlsli"
#include "rt_material.hlsli"
#define RtMaskLocalBits 4u   // RtMaskLocal (rt_scene.h): the local lights' casters (the engine's category 0x04)
#define RtMaskLocalAddedBits 0x40u   // I-0144 « Next » 4b: RtMaskLocalAdded (the surfaces the local lights' rule adds as casters; carried under the split alone, D-0318's default, and met there by every light's ray but a kRtLightNoAdded one's; without the split the added surfaces are on RtMaskLocal; the near, facing and unshadowed diagnostics retired 2026-11-29)
// RtLightsConstants (rt_scene.h): the camera as RtViewConstants' first rows (the rows with the near and far planes, the lens scales,
// the jitter and the reciprocal extent), the extent, the slots of the depth (R32 of the D32S8), GB0, GB1, GB3, the occlusion term
// (I-0144 tranche 1: rt_ao.hlsl's term target, R8_UNORM; RT_LIGHTS_NO_AO none, the factor 1; unused from R7c until then), the tiles'
// columns and edge; R4b: the shadowed lights traced (1: a top level
// bound) or shaded unshadowed (2), whether a material table is bound, the shadow ray's offset (metres, a
// share of the distance, its TMin; the sun's).
// I-0123 RR-b: `seed` the frame's, offset.w a traced light's sphere radius as a share of its range (0: the sharp ray to its centre).
// I-0144 tranche 1 round 2 (the local lights' rule (D-0318's default, or rt-local-cast.flag)): `traced`'s bit RT_LIGHTS_CAST (rt_scene.h kRtLightsCast) beside its 1 or 2 (bits 0
// and 1, RT_LIGHTS_TRACED_BITS): `shade` casts every light of the tile (below).
struct Lights {float4 right;float4 up;float4 forward;float4 position;float4 jitter;uint width;uint height;uint depth;uint gb0;uint gb1;uint gb3;uint ao;uint columns;
    uint tile;uint traced;uint materials;uint seed;float4 offset;};
#define RT_LIGHTS_NO_AO 0xFFFFFFFFu   // `ao` none (rt_scene.h kRtAoNone)
#define RT_LIGHTS_TRACED_BITS 3u      // `traced`: 1 a top level, 2 none
#define RT_LIGHTS_CAST 4u             // `traced`: every light casts (the local lights' rule at the RT level; `shade`)
#define RT_LIGHTS_CAST_MOST 4u        // the unshadowed lights a pixel traces under RT_LIGHTS_CAST (the strongest)
#define RT_LIGHTS_CAST_MOST_FIELD 7u  // I-0149 T3 (rt_scene.h kRtLightsCastMostField): the count's three bits
#define RT_LIGHTS_CAST_MOST_SHIFT 8u  // I-0149 T3 (rt_scene.h kRtLightsCastMostShift): `traced`'s bits 8 to 10, fewer of them (1 to 3; 0 all four), the shadows' level
#define RT_LIGHTS_CAST_SPHERE 8u     // kRtLightsCastSphere (I-0144 RESULT-18's test tool): `shade`'s picked lights aim at their sphere (RT_LIGHT_SPHERE_SHARE; offset.w where it is set: rt-local-taa-rr.flag)
#define RT_LIGHT_SPHERE_SHARE 0.10   // rt_scene.h kRtLightRadiusShare, the share sent in offset.w on RR's frames and two test tools' (rt-lights-pt-nrd.flag's `pt`, or `shade` when `pt` is refused; rt-local-taa-rr.flag's `shade`), times the spheres' scale (D-0356: 0.15 by default; the rt-light-sphere-*.flag test tools' otherwise); the stop keeps this share
#define RT_LIGHTS_ADDED_SPLIT 128u    // kRtLightsAddedSplit (D-0318's default; no-rt-local-split.flag the way back): RtMaskLocalAdded met over the whole segment, a kRtLightNoAdded light's ray apart
// I-0148 H1 (test tools, rt-lights-exact.flag and rt-lights-split.flag): `pt` compiled apart with RT_LIGHTS_PT_VARIANT 1 (every
// light of the tile its own ray: the estimate's expectation without its pick, H1's reference) or 2 (the four strongest lights each a
// ray, one pick among the rest: H1's lever) or 3 (rt-lights-coin.flag: the default estimate doubled or dropped on a coin, the same
// expectation with a variance larger by construction: H1's positive control, I-0148 « Next » 3); 0, the default entry, carries none.
#ifndef RT_LIGHTS_PT_VARIANT
#define RT_LIGHTS_PT_VARIANT 0
#endif
#define RtLightRadiusMax 0.5   // metres: the sphere's radius cap (rt_scene.h kRtLightRadiusShare's comment)
ConstantBuffer<Lights> frame:register(b0);
StructuredBuffer<RtLight> lights:register(t0);
ByteAddressBuffer tiles:register(t1);   // a tile's {first word, count} at 8 × tile, then the lights' indices
RaytracingAccelerationStructure scene:register(t2);   // R4b: the frame's top level (read only when `traced`)
StructuredBuffer<RtMaterialRecord> table:register(t3);
ByteAddressBuffer rows:register(t4);   // RtInstanceRow by instance index
SamplerState wrap:register(s0);         // SS_WrapLinear (the alpha-tested casters' textures)
struct Out {float4 position:SV_Position;};
struct Targets {float4 diffuse:SV_Target0;float4 specular:SV_Target1;};
// R4b: whether `light` is seen from `origin` (the surface moved off itself toward the light's side): one ray toward it through the
// local casters with the alpha test (RtOccluded, the sun's query), stopping where the atlas's view of the light starts (nothing
// nearer the light than its near plane was drawn into the atlas). On the segment to the light, a spot's q.z is affine (0 at its near
// plane) and every component of p − light scales by (1 − t / d), so a point's major-axis distance, taken on the view's axes as the
// programmes pick the cube's face (DPointLightShadowed1: ShadowCenterPos − P in view space), meets its faces' near plane at
// d (1 − near / m). A point's near plane unknown (trans.w 0): seen, rather than a ray ending inside the light's own housing.
// I-0123 RR-b: the ray aims at `aim`, the light's position or a point of its sphere; the cut stays the light's own: a spot's plane is
// affine (its crossing exact toward any aim; an aim in front of the plane, possible on the sphere, traces the whole segment: the fixes'
// review L-A), a point's cube around its position met by a slab test on the view's axes (step review L1). 1 seen, 0 hidden.
// R4c: `stop` for a point whose near plane is unknown (a light the original did not shadow, at the PT level): the ray ends that far
// short of the aim (0: seen, R4b's rule); a flame's (RT_LIGHT_FLAME) where it enters the ball of that radius about the flame's point.
// I-0144 « Next » 4b: whether the split (D-0318's default, kRtLightsAddedSplit; no-rt-local-split.flag the way back) is on: RT_LIGHTS_CAST with RT_LIGHTS_ADDED_SPLIT.
bool RtLightsSplit(){return (frame.traced&(RT_LIGHTS_CAST|RT_LIGHTS_ADDED_SPLIT))==(RT_LIGHTS_CAST|RT_LIGHTS_ADDED_SPLIT);}
float RtLightSeen(float3 origin,RtLight light,float3 aim,float stop){
    const float3 to=aim-origin;const float d=length(to);const float3 dir=to/d;
    float far;
    if((light.kind&RT_LIGHT_KIND)==RT_LIGHT_SPOT){
        const float zs=dot(light.to_light[2],float4(origin,1)),zl=dot(light.to_light[2],float4(aim,1));
        if(!(zs>0))return 1;
        far=zl<0?d*zs/(zs-zl):d;   // the plane crossed before the aim; else no cut (the segment in front of it)
        if(stop>0 && (light.kind&RT_LIGHT_SHADOWED)==0)far=min(far,d-stop);}   // R4c: an unshadowed spot's housing too (final review L3)
    else{const float n=(light.kind&RT_LIGHT_SHADOWED)!=0?light.trans.w:0;
        if(!(n>0)){if(!(stop>0))return 1;
            // I-0144 tranche 4 (the thirteenth step review's L3): a flame's stop is a ball about its point (position), not about the aim
            // (a sphere sample up to its radius off it): the ray ends where it enters that ball; an origin inside it is lit.
            if((light.kind&RT_LIGHT_FLAME)!=0){const float3 oc=origin-light.position.xyz;const float b=dot(oc,dir),c=dot(oc,oc)-stop*stop,h=b*b-c;
                far=c<=0?0:h>0?-b-sqrt(h):d;}
            else far=d-stop;}
        else{
            const float3 o=origin-light.position.xyz;
            const float3 oa=float3(dot(o,frame.right.xyz),dot(o,frame.up.xyz),dot(o,frame.forward.xyz));
            if(!(max(abs(oa.x),max(abs(oa.y),abs(oa.z)))>n))return 1;   // the surface within the near cube
            const float3 inv=1/float3(dot(dir,frame.right.xyz),dot(dir,frame.up.xyz),dot(dir,frame.forward.xyz));
            const float3 t1=(-n-oa)*inv,t2=(n-oa)*inv,lo=min(t1,t2),hi=max(t1,t2);
            const float enter=max(lo.x,max(lo.y,lo.z)),leave=min(hi.x,min(hi.y,hi.z));
            far=enter<=leave && enter>0?enter:d;}}   // where the segment enters the cube, else its end
    if(!(far>frame.offset.z))return 1;
    RayDesc ray;ray.Origin=origin;ray.Direction=dir;ray.TMin=frame.offset.z;ray.TMax=min(far,d);
    // I-0144 « Next » 4b: the split (RtLightsSplit, D-0318's default): one query over the segment, the added surfaces (RtMaskLocalAdded) in its mask for a
    // visible emitter's light alone, every light but a kRtLightNoAdded one's (the split's step review M1).
    if(RtLightsSplit())return RtOccludedCull(scene,table,rows,frame.materials!=0,(light.kind&RT_LIGHT_NO_ADDED)!=0?RtMaskLocalBits:RtMaskLocalBits|RtMaskLocalAddedBits,ray,wrap,0)?0:1;
    // Without the split (no-rt-local-split.flag, or no RT_LIGHTS_CAST): an unshadowed light's ray meets RtMaskLocalAdded too.
    const uint mask=(light.kind&RT_LIGHT_SHADOWED)!=0?RtMaskLocalBits:RtMaskLocalBits|RtMaskLocalAddedBits;
    return RtOccludedCull(scene,table,rows,frame.materials!=0,mask,ray,wrap,0)?0:1;
}
[RootSignature(LightsRoot)]
Out vs(uint id:SV_VertexID){Out o;const float2 uv=float2((id<<1)&2,id&2);o.position=float4(uv*float2(2,-2)+float2(-1,1),0,1);return o;}
// The unit direction from the camera through pixel p and its distance at depth d.
float3 RtEyeAt(uint2 p,float d,out float r){
    const float2 ndc=float2((p.x+0.5)*frame.jitter.z*2-1,1-(p.y+0.5)*frame.jitter.w*2)-frame.jitter.xy;
    const float3 v=float3(ndc.x/frame.forward.w,ndc.y/frame.position.w,1);
    const float scale=length(v);const float a=frame.up.w/(frame.up.w-frame.right.w);r=a*frame.right.w/(a-d)*scale;
    return (v.x*frame.right.xyz+v.y*frame.up.xyz+v.z*frame.forward.xyz)/scale;
}
// The pixel's surface as the traced sun finds it (rt_shadow.hlsl): the ray through the pixel's centre, the jitter undone, at the
// distance the raster depth gives (r); N from GB0, gloss and translucency from GB1, F0² from GB3. False on the sky.
bool RtSurfaceAt(uint2 p,out RtLitSurface s,out float r,out float3 reflectance){
    s=(RtLitSurface)0;r=0;reflectance=0;
    Texture2D<float> depth=ResourceDescriptorHeap[frame.depth];
    const float d=depth.Load(int3(p,0));
    if(d>=1)return false;
    const float3 eye=RtEyeAt(p,d,r);
    Texture2D<float4> gb0=ResourceDescriptorHeap[frame.gb0],gb1=ResourceDescriptorHeap[frame.gb1],gb3=ResourceDescriptorHeap[frame.gb3];
    s.position=frame.position.xyz+eye*r;s.eye=eye;s.normal=normalize(gb0.Load(int3(p,0)).xyz*2-1);
    const float2 g=gb1.Load(int3(p,0)).xy;s.gloss=g.x;s.translucency=g.y;
    const float3 f0=gb3.Load(int3(p,0)).rgb;reflectance=f0*f0;
    return true;
}
// R4b: the shadow rays leave from the surface moved off it by the sun's offset (the depth's precision and the raster's LOD against the
// rays' LOD 0): toward the eye, as the sun's; for a translucent surface whose light and eye are on opposite sides of it, along the
// normal toward the light (final review M1: a thin translucent surface lit from behind, pulled toward the eye, would hide the light
// behind itself; the atlas sees it at its own depth). An opaque surface keeps the eye's side (no specular through a thin wall: the
// fixes' review L1); the sides by the eye too (a bump normal turned from the eye near a silhouette: L2).
float3 RtRayOrigin(RtLitSurface s,float r,float3 light){
    const float back=frame.offset.x+frame.offset.y*r;
    const float lit_side=dot(s.normal,light-s.position);
    return s.translucency>0 && dot(s.normal,-s.eye)*lit_side<0?s.position+(lit_side<0?-s.normal:s.normal)*back:frame.position.xyz+s.eye*max(r-back,0);
}
// I-0123 RR-b: a traced light's sphere on a frame Ray Reconstruction denoises: a share of its range, capped (0: the sharp ray).
// I-0144 RESULT-18: RtLightSphereAt, the same at a given share (RT_LIGHTS_CAST_SPHERE's picked lights; RtLightSphere's is offset.w).
float RtLightSphereAt(RtLight light,float share){
    // I-0144 tranche 4: the flame's own radius; RESULT-18 (the spheres' scale: D-0356's 0.15 by default, the rt-light-sphere-*.flag test tools'): times the share over RT_LIGHT_SPHERE_SHARE
    // under a scale (at the unscaled share, rt-light-sphere-full.flag's since D-0356, the radius itself, untouched by any arithmetic: the step review's M1), so that a
    // scaled share, D-0356's default included, scales a flame's sphere as it scales the others'
    if((light.kind&RT_LIGHT_FLAME)!=0)return share>0?(share==RT_LIGHT_SPHERE_SHARE?light.to_light[0].x:light.to_light[0].x*(share/RT_LIGHT_SPHERE_SHARE)):0;
    const float reach=(light.kind&RT_LIGHT_PHYSICAL)?f16tof32(light.kind>>16):(light.kind&RT_LIGHT_KIND)==RT_LIGHT_SPOT?light.position.w:rsqrt(max(light.position.w,1e-12));   // I-0132 R11h: a physical light's DS3 range
    // RESULT-18's scale tools (their second step review's M1): the cap scaled with the share, so that a capped light's sphere shrinks too (the unscaled share's path untouched)
    return share>0?min(share*reach,share==RT_LIGHT_SPHERE_SHARE?RtLightRadiusMax:RtLightRadiusMax*(share/RT_LIGHT_SPHERE_SHARE)):0;
}
float RtLightSphere(RtLight light){return RtLightSphereAt(light,frame.offset.w);}
// The rays' stop short of the light: a flame's fixture stop (kRtLightFlame, to_light[0].y: its distance back to the game's point plus 0.1 m), else its sphere, at least 0.1 m (its housing).
// RESULT-18's scale tools (their second step review's L1): the stop keeps the unscaled share's sphere, so that a smaller sphere changes the penumbra alone, not
// where the rays end (offset.w 0: the sphere 0, the stop 0.1 m, as before; at the default share RtLightSphere itself)
float RtLightStop(RtLight light){return (light.kind&RT_LIGHT_FLAME)!=0?light.to_light[0].y:max(RtLightSphereAt(light,frame.offset.w>0?RT_LIGHT_SPHERE_SHARE:0),0.1);}
// I-0122 R4c (the fixes' review M-a): the surface's geometric normal from the depth (the bump map's tilts the shading normal off the
// wall), on each axis the neighbour nearer to the pixel's distance (not across an edge); the shading normal where none can be read.
float3 RtPlaneNormal(uint2 p,RtLitSurface s){
    Texture2D<float> depth=ResourceDescriptorHeap[frame.depth];
    float3 edge[2];
    for(uint axis=0;axis<2;++axis){float best=1e30;edge[axis]=0;
        for(int side=-1;side<=1;side+=2){const int2 q=int2(p)+(axis==0?int2(side,0):int2(0,side));
            if(any(q<0) || q.x>=int(frame.width) || q.y>=int(frame.height))continue;
            const float d=depth.Load(int3(q,0));if(d>=1)continue;
            float r;const float3 to=frame.position.xyz+RtEyeAt(uint2(q),d,r)*r-s.position;
            if(dot(to,to)<best){best=dot(to,to);edge[axis]=to*side;}}}
    const float3 n=cross(edge[0],edge[1]);const float len=length(n);
    if(!(len>0))return s.normal;
    return dot(n,s.normal)<0?-n/len:n/len;
}
// The ray toward a point of the light's sphere (its disc as the surface sees it), a new sample a pixel a frame and a light (`salt`);
// `radius` 0 for the sharp ray. I-0122 R4c (final review M1): the radius at most the light's height above the surface's planes (its
// geometric one, `plane`, and its shading one), so that no point of the disc falls behind the surface (a wall lit by its own sconce
// would dim evenly instead of showing a penumbra).
float3 RtLightAimAt(RtLight light,RtLitSurface s,float3 plane,float3 origin,uint2 p,uint salt,float share,out float radius){
    radius=RtLightSphereAt(light,share);float3 aim=light.position.xyz;
    if(radius>0){const float3 to=aim-s.position;radius=min(radius,min(abs(dot(plane,to)),abs(dot(s.normal,to))));
        aim=RtDiscSample(aim,normalize(aim-origin),radius,RtRandom2(p,frame.seed,salt));}
    return aim;
}
float3 RtLightAim(RtLight light,RtLitSurface s,float3 plane,float3 origin,uint2 p,uint salt,out float radius){return RtLightAimAt(light,s,plane,origin,p,salt,frame.offset.w,radius);}
// I-0144 tranche 1: the occlusion term at the pixel (read only when `ao` names it).
float RtLightsOcclusion(uint2 p){Texture2D<float> term=ResourceDescriptorHeap[frame.ao];return term.Load(int3(p,0));}
[RootSignature(LightsRoot)]
Targets shade(Out i){
    const uint2 p=uint2(i.position.xy);
    const uint tile=(p.y/frame.tile)*frame.columns+p.x/frame.tile;
    const uint2 range=tiles.Load2(8*tile);
    if(range.y==0)discard;
    RtLitSurface s;float r;float3 reflectance;
    if(!RtSurfaceAt(p,s,r,reflectance))discard;
    const bool traced=(frame.traced&RT_LIGHTS_TRACED_BITS)==1,cast=traced && (frame.traced&RT_LIGHTS_CAST)!=0;
    const bool sphere=cast && (frame.traced&RT_LIGHTS_CAST_SPHERE)!=0;   // I-0144 RESULT-18's test tool (rt-local-taa-sphere.flag)
    const float3 plane=(frame.offset.w>0 || sphere) && traced?RtPlaneNormal(p,s):s.normal;   // the spheres' cap (read on traced RR frames, under the tool, and under rt-lights-pt-nrd.flag: `shade` too when `pt` is refused)
    // I-0144 tranche 1 round 2 (RT_LIGHTS_CAST, the local lights' rule on a traced frame RR does not denoise): every light of the tile
    // casts. The lights the original shadowed keep their ray, whole (v = seen, 0 or 1: the strength trans.z not applied, `pt`'s
    // rule); among the others, the RT_LIGHTS_CAST_MOST with the largest luminance of their unshadowed diffuse + specular after the
    // common factors (`pt`'s target) take one sharp ray each to the light's position, stopped short by RtLightStop as `pt` (a
    // flame's fixture stop, else max(its sphere at RT_LIGHT_SPHERE_SHARE, 0.1 m) on the frames that set offset.w, 0.1 m otherwise; offset.w 0 off RR's frames but under rt-lights-pt-nrd.flag, which draws `pt` there, or `shade` with the share if `pt` is refused, and rt-local-taa-rr.flag), their diffuse and specular x seen (under
    // RT_LIGHTS_CAST_SPHERE, a test tool, the ray aims at a point of the light's sphere at RT_LIGHT_SPHERE_SHARE, the stop unchanged; under rt-local-taa-rr.flag,
    // another, at offset.w's share, the stop and the shadowed lights' rays as on RR's frames). The lights past the fourth stay unshadowed, a
    // limit of D-0318's default on every frame `pt` does not draw (no RR denoising but under rt-lights-pt-nrd.flag, antialiasing off, a view other than the main one, or `pt`
    // refused; the third step review's L6, the final review's M6): each one is weaker at this pixel than the four traced, but their sum is
    // not bounded, and the cut can change from one pixel to the next where the ranking flips (a light's shadow may end along such a
    // line). The translucency unshadowed, as before. One pass
    // over the tile picks the four (an insertion into a descending array of four), the second shades and traces; a light whose
    // terms are 0 is never picked, so never traced.
    // I-0149 T3: the RT level's shadows level keeps the first `most` of the four (the strongest; `traced`'s bits 8 to 10, 0 all four).
    const uint most_bits=(frame.traced>>RT_LIGHTS_CAST_MOST_SHIFT)&RT_LIGHTS_CAST_MOST_FIELD,most=most_bits>=1 && most_bits<RT_LIGHTS_CAST_MOST?most_bits:RT_LIGHTS_CAST_MOST;
    uint strongest[RT_LIGHTS_CAST_MOST];float strength[RT_LIGHTS_CAST_MOST];
    [unroll]for(uint j=0;j<RT_LIGHTS_CAST_MOST;++j){strongest[j]=0xFFFFFFFFu;strength[j]=0;}
    if(cast)for(uint k=0;k<range.y;++k){const RtLight light=lights[tiles.Load(4*(range.x+k))];
        if((light.kind&RT_LIGHT_SHADOWED)!=0)continue;
        float3 dl,tl,sl;RtLocalLight(light,s,dl,tl,sl);
        float target=dot(max(dl,0)*(1-reflectance*0.5)+max(sl,0)*reflectance,float3(0.2126,0.7152,0.0722));uint index=k;
        [unroll]for(uint j=0;j<RT_LIGHTS_CAST_MOST;++j)if(j<most && target>strength[j]){const float t=strength[j];const uint i=strongest[j];
            strength[j]=target;strongest[j]=index;target=t;index=i;}}
    float3 diffuse=0,specular=0;
    for(uint k=0;k<range.y;++k){const RtLight light=lights[tiles.Load(4*(range.x+k))];
        const bool shadowed=(light.kind&RT_LIGHT_SHADOWED)!=0;
        float3 dl,tl,sl;RtLocalLight(light,s,dl,tl,sl);
        // The ray only where the shadowed terms are lit (no ray behind a spot, past a range or on a surface facing away) and the
        // strength is not 0 (with RT_LIGHTS_CAST whatever the strength: the light casts whole).
        float seen=1;
        if(shadowed && traced && (cast || light.trans.z!=0) && any(dl+sl>0)){
            const float3 origin=RtRayOrigin(s,r,light.position.xyz);float radius;
            // I-0144 RESULT-18 (rt-local-taa-rr.flag, its step review's L1): under RR's spheres on these frames, the stop `pt` gives every light (RtLightStop); 0 otherwise, as before
            const float v=RtLightSeen(origin,light,RtLightAim(light,s,plane,origin,p,k+1,radius),sphere && frame.offset.w>0?RtLightStop(light):0);
            seen=cast?v:1+light.trans.z*(v-1);}
        else if(cast && !shadowed){bool picked=false;[unroll]for(uint j=0;j<RT_LIGHTS_CAST_MOST;++j)picked=picked || strongest[j]==k;
            // I-0144 RESULT-18 (RT_LIGHTS_CAST_SPHERE, rt-local-taa-sphere.flag's frames alone): toward a point of the light's sphere, the hypothesis
            // under test being that a fire's sharp ray throws the player's whole outline up the chapel's pillars under the TAA; else the sharp ray as before.
            if(picked){const float3 origin=RtRayOrigin(s,r,light.position.xyz);float radius;
                // RESULT-18 (rt-local-taa-rr.flag, a test tool): offset.w set on these frames as on RR's (its share, scaled or not), the picked lights' share too
                seen=RtLightSeen(origin,light,sphere?RtLightAimAt(light,s,plane,origin,p,k+1,frame.offset.w>0?frame.offset.w:RT_LIGHT_SPHERE_SHARE,radius):light.position.xyz,RtLightStop(light));}}
        diffuse+=dl*seen+tl;specular+=sl*seen;}
    Targets o;o.diffuse=float4(diffuse*(1-reflectance*0.5),1);o.specular=float4(specular*reflectance,1);
    if(frame.ao!=RT_LIGHTS_NO_AO){const float ao=RtLightsOcclusion(p);o.diffuse.rgb*=ao;o.specular.rgb*=ao;}
    return o;
}
// R4c, the PT level (R4-PLAN §7): every light of the tile casts. The target p̂: the light's unshadowed diffuse and specular at the
// surface with the programmes' common factors (the diffuse × (1 − F0 / 2), the specular × F0), as luminance; the translucency, summed
// unshadowed (§1), not sampled (`translucent`).
float RtTarget(RtLight light,RtLitSurface s,float3 reflectance,out float3 diffuse,out float3 specular,out float3 translucent){
    RtLocalLight(light,s,diffuse,translucent,specular);diffuse=max(diffuse,0)*(1-reflectance*0.5);specular=max(specular,0)*reflectance;
    return dot(diffuse+specular,float3(0.2126,0.7152,0.0722));
}
// `pt`: one light a pixel chosen among the tile's in proportion to p̂ (resampled importance sampling with every light a candidate,
// streamed: a candidate kept with the probability p̂ / Σp̂ so far), its ray (`RtLightSeen`, 1 or 0: every light casts whole, the
// `Shadowed` programmes' strength, a raster's partial shadow, not kept; a point without a near plane stops short of the aimed point by
// RtLightStop: a flame's fixture stop, the ray ending where it enters the ball of that radius about the flame's point, else its sphere's radius at RT_LIGHT_SPHERE_SHARE (unscaled under the scale tools), at least 0.1 m: its own housing, INFERRED), its terms × Σp̂ / p̂(y) × v: an unbiased estimate of every light's
// shadowed terms, one ray a pixel a frame for Ray Reconstruction to denoise; added with every tile light's translucency, unshadowed.
// No reuse between pixels or frames (R4-PLAN §7: ReSTIR's reuse, written first, darkened the lit pixels beside a shadow and lagged a
// moving caster; with every tile light already a candidate, it would only share visibility).
[RootSignature(LightsRoot)]
Targets pt(Out i){
    const uint2 p=uint2(i.position.xy);
    const uint2 range=tiles.Load2(8*((p.y/frame.tile)*frame.columns+p.x/frame.tile));
    if(range.y==0)discard;
    RtLitSurface s;float r;float3 reflectance;
    if(!RtSurfaceAt(p,s,r,reflectance))discard;
    float sum=0,chosen=0;uint light=0;float3 diffuse=0,specular=0,translucent=0;
    for(uint k=0;k<range.y;++k){const uint index=tiles.Load(4*(range.x+k));float3 dl,sl,tl;
        const float target=RtTarget(lights[index],s,reflectance,dl,sl,tl);translucent+=tl;
        if(!(target>0))continue;
        sum+=target;if(RtRandom2(p,frame.seed,0x100+k).x*sum<target){light=index;chosen=target;diffuse=dl;specular=sl;}}
#if RT_LIGHTS_PT_VARIANT==1
    // I-0148 H1's reference: every light of the tile with its own ray to a point of its sphere (salt 0x200 + k), the sum of their
    // shadowed terms: the same expectation as the one-light estimate below, without its choice's noise.
    if(sum>0){diffuse=0;specular=0;
        const float3 plane=frame.offset.w>0?RtPlaneNormal(p,s):s.normal;
        for(uint k=0;k<range.y;++k){const RtLight l=lights[tiles.Load(4*(range.x+k))];float3 dl,sl,tl;
            if(!(RtTarget(l,s,reflectance,dl,sl,tl)>0))continue;
            const float3 origin=RtRayOrigin(s,r,l.position.xyz);float radius;
            const float v=RtLightSeen(origin,l,RtLightAim(l,s,plane,origin,p,0x200+k,radius),RtLightStop(l));
            diffuse+=dl*v;specular+=sl*v;}
        sum=0;}
#elif RT_LIGHTS_PT_VARIANT==2
    // I-0148 H1's lever: the RT_LIGHTS_CAST_MOST lights of the largest p̂ at this pixel each with its own ray (salt 0x10000 + k: apart
    // from the picks' 0x100 + k in any tile), the others one RIS pick among them (p̂ / Σp̂ of the rest, salt 0x100 + k as above, its
    // ray 0x51) weighted Σp̂ / p̂ × v: unbiased, the pick's noise only where lights past the fourth matter.
    if(sum>0){
        uint strongest[RT_LIGHTS_CAST_MOST];float strength[RT_LIGHTS_CAST_MOST];
        [unroll]for(uint j=0;j<RT_LIGHTS_CAST_MOST;++j){strongest[j]=0xFFFFFFFFu;strength[j]=0;}
        for(uint k=0;k<range.y;++k){float3 dl,sl,tl;float target=RtTarget(lights[tiles.Load(4*(range.x+k))],s,reflectance,dl,sl,tl);uint index=k;
            [unroll]for(uint j=0;j<RT_LIGHTS_CAST_MOST;++j)if(target>strength[j]){const float t=strength[j];const uint held=strongest[j];
                strength[j]=target;strongest[j]=index;target=t;index=held;}}
        const float3 plane=frame.offset.w>0?RtPlaneNormal(p,s):s.normal;
        diffuse=0;specular=0;float rest=0,picked_target=0;uint picked=0;float3 picked_d=0,picked_s=0;
        for(uint k=0;k<range.y;++k){const uint index=tiles.Load(4*(range.x+k));const RtLight l=lights[index];float3 dl,sl,tl;
            const float target=RtTarget(l,s,reflectance,dl,sl,tl);
            if(!(target>0))continue;
            bool own=false;[unroll]for(uint j=0;j<RT_LIGHTS_CAST_MOST;++j)own=own || strongest[j]==k;
            if(own){const float3 origin=RtRayOrigin(s,r,l.position.xyz);float radius;
                const float v=RtLightSeen(origin,l,RtLightAim(l,s,plane,origin,p,0x10000+k,radius),RtLightStop(l));
                diffuse+=dl*v;specular+=sl*v;}
            else{rest+=target;if(RtRandom2(p,frame.seed,0x100+k).x*rest<target){picked=index;picked_target=target;picked_d=dl;picked_s=sl;}}}
        if(rest>0){const RtLight l=lights[picked];const float3 origin=RtRayOrigin(s,r,l.position.xyz);float radius;
            const float weight=rest/picked_target*RtLightSeen(origin,l,RtLightAim(l,s,plane,origin,p,0x51,radius),RtLightStop(l));
            diffuse+=picked_d*weight;specular+=picked_s*weight;}
        sum=0;}
#endif
    if(sum>0){const RtLight l=lights[light];const float3 origin=RtRayOrigin(s,r,l.position.xyz);float radius;
        const float3 aim=RtLightAim(l,s,frame.offset.w>0?RtPlaneNormal(p,s):s.normal,origin,p,0x51,radius);
        // The stop the light's own sphere, not the disc's capped radius (the fixes' review M-b: a fixture's housing beside its wall).
        const float weight=sum/chosen*RtLightSeen(origin,l,aim,RtLightStop(l));
        diffuse*=weight;specular*=weight;}
#if RT_LIGHTS_PT_VARIANT==3
    // I-0148 H1's positive control (its step review's M1: a uniform pick is not noisier than the p̂ pick at a shadowed strong light
    // nor per signal): the default's lights' estimate, diffuse and specular alike, times 2 or 0 on a coin of its own (salt 0x52, apart
    // from the pick's 0x100 + k and the ray's 0x51): the same expectation, its variance Var + E[x²] in each signal wherever the
    // estimate is not 0, at least the pick's own share; a measure blind to it is blind to the pick's (INFERRED: RR's output following
    // its input's noise), one that sees it is not yet shown to see the pick's (I-0148 « Next » 3, lane A). The translucent term untouched.
    {const float coin=RtRandom2(p,frame.seed,0x52).x<0.5?2:0;diffuse*=coin;specular*=coin;}
#endif
    Targets o;o.diffuse=float4(diffuse+translucent*(1-reflectance*0.5),1);o.specular=float4(specular,1);
    if(frame.ao!=RT_LIGHTS_NO_AO){const float ao=RtLightsOcclusion(p);o.diffuse.rgb*=ao;o.specular.rgb*=ao;}
    return o;
}
// I-0144 5h (a test tool, rt-fill-traced.flag in a bounded run with the rays; Thomas 2026-12-01 00:36: the flat look): the light sets'
// lights 1 to 3 (the fills D-0262 took out of the traced frames) put back as directional sources, each with one ray (FillSeen: toward
// it, or mirrored in the surface's plane past it; none under rt-fill-traced-open, a diagnostic) through the sun's casters (RtMaskSun, the alpha test), sharp. Bound by RtLocalLights::EncodeFills with t1 the frame's fills block in
// place of the tiles: cbLight's sets (288 bytes a set, FC_DirLight's 18 rows) whose fills the frame took out (rows 5 to 7 and 9 to 11
// kept, the raster's copy having them zeroed: every set alike since I-0144 tranche 6), so no fill is counted twice.
// The terms are GXLightAcc_DDirLightShadowed1's (evidence/I-0125/artifacts/dxbc/GXLightAcc_DDirLightShadowed1_ppo.asm): light 1 Lambert
// with its translucency, lights 2 and 3 only where the set's bLocalLight (row 16) names them, half-Lambert squared; each light's
// diffuse × (1 − F0) and its specular (the programme's Blinn-Phong with Schlick, sat(N·L) / max(N·V, N·L, 1e-4), × (n' / 8 + 1 / 4));
// each weighted by FC_SsaoWeight (row 17, its y, z, w) as w (ao − 1) + 1, ao the occlusion term (1 without it). The ray multiplies the
// diffuse and the specular, not the translucency (the local lights' rule). The set index as the programme reads it: ftoi(GB3.w × 255).
// The GI's hits keep the sets without the fills (their bounce is not traced: a limit of this tool).
#define RtMaskSunBits 2u   // RtMaskSun (rt_scene.h): the sun casters
float4 FillRow(uint set,uint r){return asfloat(tiles.Load4(288*set+16*r));}
float3 FillSpecular(float4 l,float3 n,float3 v,float3 f0,float g,float nl){
    const float3 h=normalize(v+l.xyz);const float lobe=RtLobe(g,l.w);const float f=RtPow(1-saturate(dot(v,h)),5);
    return RtPow(saturate(dot(h,n)),lobe)*(f0+(1-f0)*f)*(saturate(nl)/max(max(dot(v,n),nl),0.0001))*(lobe*0.125+0.25);}
// Step reviews 13 to 16 (M1, L1): the ray leaves from RtRayOrigin's point (the eye's side, or a back-lit translucent surface's light
// side). Where L points across the surface's geometric plane `g` (RtPlaneNormal, read here only: the bump map tilts the shading normal
// off the wall) from that point, a ray along L would enter the pixel's own surface; it goes along L mirrored in that plane instead (as
// high above it as L is below; L itself at the plane, so continuous; near the plane it still grazes it). The wrap past the terminator is
// the programme's own light, not a physical one: the mirrored ray asks what stands over the surface on the origin's side, a choice of
// this test tool, judged on its stills.
float FillSeen(RtLitSurface s,float r,float3 l,uint2 p){
    if((frame.traced&RT_LIGHTS_TRACED_BITS)!=1)return 1;   // no top level: unshadowed
    const float3 origin=RtRayOrigin(s,r,s.position+l*1000),g=RtPlaneNormal(p,s);const float gl=dot(l,g);
    const float3 toward=dot(g,origin-s.position)*gl<0?normalize(l-2*g*gl):l;
    RayDesc ray;ray.Origin=origin;ray.Direction=toward;ray.TMin=frame.offset.z;ray.TMax=1.0e5;
    return RtOccludedCull(scene,table,rows,frame.materials!=0,RtMaskSunBits,ray,wrap,0)?0:1;}
[RootSignature(LightsRoot)]
Targets fills(Out i){
    const uint2 p=uint2(i.position.xy);
    RtLitSurface s;float r;float3 f0;
    if(!RtSurfaceAt(p,s,r,f0))discard;
    Texture2D<float4> gb3=ResourceDescriptorHeap[frame.gb3];
    const uint set=min(uint(gb3.Load(int3(p,0)).w*255),255u);
    const float3 n=s.normal,v=-s.eye,kd=1-f0;
    const float ao=frame.ao!=RT_LIGHTS_NO_AO?RtLightsOcclusion(p):1;
    const float4 w=FillRow(set,17)*(ao-1)+1;
    float3 diffuse=0,specular=0;
    {const float4 l=FillRow(set,1);const float nl=dot(l.xyz,n);
        const float3 col=FillRow(set,5).rgb*w.y,spc=FillRow(set,9).rgb*w.y;
        const float3 dl=col*kd*saturate(nl),sl=spc*FillSpecular(l,n,v,f0,s.gloss,nl);
        if(s.translucency>0){const float b=max(dot(v,n)+1,0)*0.5;diffuse+=10*s.translucency*col*RtPow(saturate(dot(l.xyz,-v)),32)*b*b;}
        if(any(dl+sl>0)){const float seen=FillSeen(s,r,l.xyz,p);diffuse+=dl*seen;specular+=sl*seen;}}
    const uint2 local=asuint(FillRow(set,16).xy);
    [unroll]for(uint k=0;k<2;++k){if(!local[k])continue;
        const float4 l=FillRow(set,2+k);const float nl=dot(l.xyz,n);const float wk=k?w.w:w.z;
        const float hl=nl*0.5+0.5;const float3 dl=FillRow(set,6+k).rgb*wk*kd*min(hl*hl,1),sl=FillRow(set,10+k).rgb*wk*FillSpecular(l,n,v,f0,s.gloss,nl);
        // Past the terminator the half-Lambert wrap still lights: FillSeen's mirrored ray.
        if(any(dl+sl>0)){const float seen=FillSeen(s,r,l.xyz,p);diffuse+=dl*seen;specular+=sl*seen;}}
    Targets o;o.diffuse=float4(diffuse,1);o.specular=float4(specular,1);return o;
}
