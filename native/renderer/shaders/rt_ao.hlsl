// I-0144 tranche 1 (ROADMAP workstream 12; on by default at the RT level as the traced term alone since D-0308, both terms behind rt-ao.flag): an occlusion term in
// the place of the original's SSAO target (t33, removed by I-0126 R7c, D-0251), for the terms that lost it with nothing in its
// place: the sun's diffuse and specular, which the original's own programme weighs by the pixel's light set (FC_SsaoWeight:
// 1 + w (ao - 1), GXLightAcc_DDirLightShadowed1), and every local light's (x ao, GXLightAcc_DPointLightN; rt_lights.hlsl's `ao`).
// The diffuse ambient keeps its own rays (the GI's): no occlusion laid on it. The specular ambient (the reflections' rays), by state:
// the spec variant (on by default since D-0308; with rt-ao.flag only through rt-ao-spec.flag or the live bit 262144): without it the specular ambient takes none; with it the term is laid on the specular ambient
// too, as the original lays its SSAO, over rays that already met the scene's geometry (the traced term then counts it twice).
// Not a light and not physics (a direct light is dimmed by its shadow alone): the original's authored modelling of the hollows.
// Two terms, kept apart in the history so that a run can show each alone (`mode`):
// - the fine term: the original's own, transcribed from gxposteffect ScreenSpaceAO2_WithNormal (ps_5_0, read with fxc /dumpbin:
//   evidence/I-0068/queries/ssao/dxbc; its constants as the native's SSAO stage made them before R7c, AoSsaoParam2 and
//   AoKernelBase: commit 3caed4296^ native/world/light_producers.cpp), on the full-size depth instead of its half-size layer. A few centimetres wide (its kernel
//   1.5 to 3 half-size texels times clamp(10 x height / 1080 / z, 0.2 p, 2 p), p `fine_pixel`): it darkens a pixel whose neighbours rise above the
//   plane of its shading normal, a hollow's and a normal map's relief alike. No ray can give it (the normal map's relief is not
//   in the rays' geometry): it stays a screen-space term, the original's;
// - the traced term: `rays` rays a pixel a frame about the G-buffer's shading normal, cosine-distributed, from the surface moved
//   toward the eye by the shadow rays' offset, through the view's instances with their alpha test (RtOccluded, RtMaskView). Each
//   ray's length is drawn as radius x sqrt(u): a surface at the distance t along it is then met with the probability
//   1 - (t / radius)^2, the falloff, with the first-hit query alone. The radius: `radius` metres, at most `radius_share` of the
//   pixel's distance. The contacts and the hollows at the scale the original's SSAO never reached; nothing of the original's.
// Two pixel programmes over one full-screen triangle, compiled by dxc at build time (Build-GameBootstrap.ps1): vs_6_6 `vs`,
// ps_6_6 `trace` and `filter`.
// `trace` (into the frame's history target, R16G16B16A16_FLOAT: x the fine term accumulated, y the surface's distance from the
// eye in metres, z the frames accumulated (0: no surface), w the traced term accumulated; 1 open): this frame's two terms join
// the last frame's at the pixel's reprojected place, by the camera's motion of its depth alone (nrd_signal's formula). The
// velocity rows are drawn before the lighting on NRD's frames only, so no frame could give them here: a moving body's pixels reuse
// the place the camera's motion gives, kept by the distance test alone. A tap is kept when its distance agrees with the pixel's
// within `reject` (a share of the distance, plus 5 cm); none kept, the count restarts. A frame whose fine term is off
// (`fine_sample` 0: every frame without rt-ao.flag (D-0308), an area whose SSAO the original does not draw, or the file's 0) writes its fine lane 1 at once, never faded
// through the history; the frame the fine term turns off or back on is given no history (EncodeRtAo), so both lanes' counts
// restart there and the fine lane comes back from that frame's value, not from the off frames' stored 1.
// `filter` (into the term's target, R8_UNORM, bound as t33): the fine term as accumulated (its relief is a pixel wide: no
// spatial filter); the traced term a 5 x 5 cross-bilateral mean of the history (the taps `step` pixels apart, weighted by a
// Gaussian and by their distance's agreement with the centre's, a tap with few frames weighing less), then its strength,
// 1 - strength x (1 - mean), and `power`; the product of the terms `mode` keeps (1 the fine, 2 the traced). A pixel without a
// surface (depth 1) writes 1.
#define AoRoot "RootFlags(CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED), CBV(b0), SRV(t0), SRV(t1), SRV(t2), "     "StaticSampler(s0, filter=FILTER_MIN_MAG_MIP_LINEAR, addressU=TEXTURE_ADDRESS_WRAP, addressV=TEXTURE_ADDRESS_WRAP, addressW=TEXTURE_ADDRESS_WRAP)"
#include "rt_material.hlsli"
#define RtMaskViewBits 1u   // RtMaskView (rt_scene.h): what the eye sees
// The pass's own draws: a range no other pass draws from. Below 0x1000 the local lights' (rt_lights.hlsl: the tile index + 1, 0x51,
// 0x100 + the tile index), the sun's (rt_shadow.hlsl: 0) and the control view's (rt_view.hlsl: 0x51); 0x1000 the reflections' (their
// hits' light picks at 0x1100 + the light's index), 0x2000 the GI's (its hits' picks at 0x2100 + the index; bits 20 and up its
// later paths' until I-0149 tranche 10), 0x3000 and up the cache's bounces (0x3000 + 0x400 (k + 1), their picks at + 0x100 + the index: the last bounce's
// from 0x4100) and 0x4000 the probes' (their hits' picks from 0x4110 + the index), 0x5000 free (ReSTIR GI's until I-0149 tranche 10), 0x6000 the AO's, 0x7000 the traced fog's (I-0144 tranche 5: RT_FOG_SALT its sun, 0x7001 its ambient, 0x7020 and 0x7021 its jitter, 0x7010 its ambient hit's (HitLight's sun cone at 0x7012, its picks from 0x7110 + the index); 5b.2's light pick 0x7030 on pixel words of its own; the jitter's draws, seed 0, can equal a seeded draw of the same pixel at a few frame serials, one frame's correlation, a named limit: the final review's L1), 0x8000 and up the paths' until I-0149 tranche 10 (the integrator's draws from 0xC0000000, rt_path.hlsli); rt_lights.hlsl `pt`'s variants' salts 0x200 + k (variant 1), 0x10000 + k (variant 2) and 0x52 (variant 3, the coin). The
// cache's and the probes' picks stay below 0x6000 for a list under about 7,900 lights (0x6000 - 0x4110); the cache's bounce salts'
// spacing is left as it is (the third step review's L4, recorded only).
#define RT_AO_SALT 0x6000u
#define RT_AO_RAYS_MOST 8u
#define RT_AO_FINE 1u       // `mode`: the fine term in the output
#define RT_AO_TRACED 2u     // `mode`: the traced term in the output
#define RT_AO_NONE 0xFFFFFFFFu
// RtAoConstants (rt_scene.h): the camera as RtViewConstants' first rows (the rows with the near and far planes, the lens scales,
// the jitter and the reciprocal extent), the extent, the slots of the depth (R32 of the D32S8), GB0, `reserved0` (reserved: the
// former velocity slot) and the history this pass reads (`trace`: the last frame's; `filter`: this frame's; RT_AO_NONE none), whether a material table is
// bound, the frame's seed, the rays a pixel (0: no traced term, w 1), the frames a pixel accumulates at most, the mode; the
// shadow rays' offset (kRtShadowRayOffset); the traced term's radius (metres), its cap as a share of the distance, the history's
// distance tolerance, its strength, its power, the filter's step (pixels); the fine term's Ver2 Sample Offset (0: no fine term,
// x 1), AO Scale and AO Offset (the engine's g x Scale and (Offset - 1) g + 1, g 1), Kernel Base, Min and Max, DepthFadeStart
// and DepthFadeRange (metres) (the SSAO group's, mapbase's by default: 1.5, 1.2, 0, 10, 0.2, 2, 100, 200), the kernel bounds'
// pixel scale (`fine_pixel`: the render height over the output's, 1 without an upscale); `reserved1` (reserved: the former
// velocity rows' scale) and the camera's current-to-previous screen rows (nrd_signal's).
struct Ao {float4 right;float4 up;float4 forward;float4 position;float4 jitter;uint width;uint height;uint depth;uint gb0;
    uint reserved0;uint history;uint materials;uint seed;uint rays;uint frames;uint mode;uint pad0;float4 offset;
    float radius;float radius_share;float reject;float strength;float power;float step;float fine_sample;float fine_scale;
    float fine_offset;float fine_base;float fine_min;float fine_max;float fade_start;float fade_range;float fine_pixel;float pad2;
    float4 reserved1;float4 current_to_previous[4];};
ConstantBuffer<Ao> frame:register(b0);
RaytracingAccelerationStructure scene:register(t0);
StructuredBuffer<RtMaterialRecord> table:register(t1);
ByteAddressBuffer rows:register(t2);   // RtInstanceRow by instance index
SamplerState wrap:register(s0);
struct Out {float4 position:SV_Position;};
[RootSignature(AoRoot)]
Out vs(uint id:SV_VertexID){Out o;const float2 uv=float2((id<<1)&2,id&2);o.position=float4(uv*float2(2,-2)+float2(-1,1),0,1);return o;}
// One cosine-distributed direction about `n` (a unit normal) from the uniform pair `u` (rt_reflect.hlsl's Cosine).
float3 AoCosine(float3 n,float2 u){float3 t,b;RtBasis(n,t,b);const float s=sqrt(u.x),phi=6.2831853*u.y;
    return normalize(t*(s*cos(phi))+b*(s*sin(phi))+n*sqrt(max(0,1-u.x)));}
// The unit direction from the camera through pixel p and the surface's distance along it at depth d (rt_lights.hlsl's RtEyeAt).
float3 AoEyeAt(int2 p,float d,out float r){
    const float2 ndc=float2((p.x+0.5)*frame.jitter.z*2-1,1-(p.y+0.5)*frame.jitter.w*2)-frame.jitter.xy;
    const float3 v=float3(ndc.x/frame.forward.w,ndc.y/frame.position.w,1);
    const float scale=length(v);const float a=frame.up.w/(frame.up.w-frame.right.w);r=a*frame.right.w/(a-d)*scale;
    return (v.x*frame.right.xyz+v.y*frame.up.xyz+v.z*frame.forward.xyz)/scale;}
bool AoAgrees(float tap,float r){return abs(tap-r)<=frame.reject*r+0.05;}
// The surface at the pixel q, from the camera (xyz) and its depth along the camera's forward axis (w); off the view the far
// plane (the original's white border: depth 1).
float4 AoSurfaceAt(Texture2D<float> depth,int2 q){
    const bool inside=all(q>=0) && q.x<int(frame.width) && q.y<int(frame.height);
    float r;const float3 eye=AoEyeAt(q,inside?min(depth.Load(int3(q,0)),1.0):1.0,r);
    return float4(eye*r,r*dot(eye,frame.forward.xyz));}
// The fine term at the pixel p (its surface `at` from the camera, `z` its depth along the forward axis, `n` its shading normal):
// ScreenSpaceAO2_WithNormal's loop. Eight kernel rows (AoKernelBase: four axes at two lengths, row i (1 + 0.14285 i) x
// Sample Offset long), rotated by the pixel's random unit vector (the original's 64 x 64 tile; here a new angle a pixel a
// frame, the accumulation its mean), scaled by clamp(Base x height / 1080 / z, Min x p, Max x p) half-size texels, `height` the
// render height and p `fine_pixel` (the render height over the output's): as the native's former stage, whose Base took its
// layer's full height (the render height in a scaled DLSS mode) and whose bounds its layer's pixel scale (the same ratio), two
// full-size pixels each; each row samples the depth at p + o and p - o:
//   t = sat(10 (0.9 z - z') / z) (a sample a fifth nearer the eye or more: the foreground, not counted);
//   a = (sat(1 - d+ . n) + sat(1 - d- . n)) / 2, d the unit directions to the two samples' surfaces;
//   the row's term max(t+, t-) (1 - a^2) + a^2, an eighth each.
// Then the distance fade toward 1 and AO Scale, AO Offset, saturated as the original's UNORM target.
// Stated departures: each neighbour's surface is taken at its pixel's centre (the original pairs the point-sampled depth with the
// unsnapped offset); a pixel without a surface writes 1 where the original writes Scale + Offset (no light term reads the term there).
static const float2 kAoKernel[8]={float2(0,-1),float2(-0.70710677,0.70710677),float2(-1,0),float2(-0.70710677,-0.70710677),
    float2(0,-1),float2(0.70710677,-0.70710677),float2(1,0),float2(0.70710677,0.70710677)};
float AoFine(Texture2D<float> depth,int2 p,float3 at,float z,float3 n){
    const float s=clamp(frame.fine_base*(float(frame.height)/1080.0)/max(z,1e-4),frame.fine_min*frame.fine_pixel,frame.fine_max*frame.fine_pixel);
    const float angle=6.2831853*RtRandom2(uint2(p),frame.seed,RT_AO_SALT+0x40).x;const float2 rot=float2(cos(angle),sin(angle));
    float m=0;
    [unroll]for(uint i=0;i<8;++i){
        const float2 k=kAoKernel[i]*((1+0.14285*i)*frame.fine_sample);
        const float2 o=float2(k.y*rot.x+k.x*rot.y,k.y*rot.y-k.x*rot.x)*(s*2.0);
        const float4 plus=AoSurfaceAt(depth,int2(floor(float2(p)+0.5+o))),minus=AoSurfaceAt(depth,int2(floor(float2(p)+0.5-o)));
        const float2 t=saturate(10*(0.9*z-float2(plus.w,minus.w))/z);
        const float3 dp=plus.xyz-at,dm=minus.xyz-at;
        const float a=0.5*(saturate(1-dot(dp*rsqrt(max(dot(dp,dp),1e-12)),n))+saturate(1-dot(dm*rsqrt(max(dot(dm,dm),1e-12)),n)));
        m+=0.125*(max(t.x,t.y)*(1-a*a)+a*a);}
    const float fade=saturate((z-frame.fade_start)/max(frame.fade_range,1e-3));
    return saturate(frame.fine_scale*lerp(m,1,fade)+frame.fine_offset);
}
[RootSignature(AoRoot)]
float4 trace(Out i):SV_Target{
    const int2 p=int2(i.position.xy);
    Texture2D<float> depth=ResourceDescriptorHeap[frame.depth];
    const float d=depth.Load(int3(p,0));
    if(d>=1)return float4(1,0,0,1);
    float r;const float3 eye=AoEyeAt(p,d,r);
    Texture2D<float4> gb0=ResourceDescriptorHeap[frame.gb0];
    const float3 n=normalize(gb0.Load(int3(p,0)).xyz*2-1);
    const float fine=frame.fine_sample>0?AoFine(depth,p,eye*r,r*dot(eye,frame.forward.xyz),n):1;
    float traced=1;
    if(frame.rays>0){
        const float3 origin=frame.position.xyz+eye*max(r-(frame.offset.x+frame.offset.y*r),0);
        const float radius=min(frame.radius,frame.radius_share*r);
        const uint count=min(frame.rays,RT_AO_RAYS_MOST);float met=0;
        [loop]for(uint k=0;k<count;++k){
            RayDesc ray;ray.Origin=origin;ray.Direction=AoCosine(n,RtRandom2(uint2(p),frame.seed,RT_AO_SALT+2*k));ray.TMin=frame.offset.z;
            ray.TMax=radius*sqrt(RtRandom2(uint2(p),frame.seed,RT_AO_SALT+2*k+1).x);
            if(ray.TMax>ray.TMin && RtOccluded(scene,table,rows,frame.materials!=0,RtMaskViewBits,ray,wrap))met+=1;}
        traced=1-met/float(count);}
    // The last frame's terms at the pixel's reprojected place: the four texels around it, each kept when its surface's distance
    // agrees with this pixel's, weighted bilinearly; the count the kept taps' weighted mean.
    float2 history=0;float frames=0,weight=0;
    if(frame.history!=RT_AO_NONE){
        Texture2D<float4> last=ResourceDescriptorHeap[frame.history];
        const float2 uv=(float2(p)+0.5)/float2(frame.width,frame.height);
        const float4 h=uv.x*frame.current_to_previous[0]+uv.y*frame.current_to_previous[1]+d*frame.current_to_previous[2]+frame.current_to_previous[3];
        const float2 previous=h.xy/h.w;
        const float2 at=previous*float2(frame.width,frame.height)-0.5;const float2 base=floor(at),f=at-base;
        [unroll]for(uint k=0;k<4;++k){const int2 q=int2(base)+int2(k&1,k>>1);
            if(any(q<0) || q.x>=int(frame.width) || q.y>=int(frame.height))continue;
            const float4 tap=last.Load(int3(q,0));
            const float w=((k&1)?f.x:1-f.x)*((k>>1)?f.y:1-f.y);
            if(!(tap.z>0) || !AoAgrees(tap.y,r) || !(w>0))continue;
            history+=w*tap.xw;frames+=w*tap.z;weight+=w;}}
    if(weight>1e-3){history/=weight;frames=min(frames/weight,float(max(frame.frames,1u))-1);}else{history=float2(fine,traced);frames=0;}
    const float total=frames+1;
    float2 terms=lerp(history,float2(fine,traced),1/total);
    // The fine term off this frame (fine_sample 0: without rt-ao.flag (D-0308), an area whose SSAO the original does not draw, or the file's 0): its lane 1 at
    // once, never faded through the history, as the former stage dropped its history on such a frame; the traced lane unchanged.
    if(!(frame.fine_sample>0))terms.x=1;
    return float4(isfinite(terms.x)?saturate(terms.x):1,r,total,isfinite(terms.y)?saturate(terms.y):1);
}
static const float kAoGauss[3]={1.0,0.6065,0.1353};   // exp(-x^2 / 2), x = 0, 1, 2
[RootSignature(AoRoot)]
float4 filter(Out i):SV_Target{
    const int2 p=int2(i.position.xy);
    Texture2D<float4> history=ResourceDescriptorHeap[frame.history];
    const float4 centre=history.Load(int3(p,0));
    if(!(centre.z>0))return 1;   // no surface
    float term=(frame.mode&RT_AO_FINE)?centre.x:1;
    if(frame.mode&RT_AO_TRACED){
        const int step=max(int(frame.step),1);const int2 last=int2(frame.width,frame.height)-1;
        float sum=0,weights=0;
        [unroll]for(int y=-2;y<=2;++y){[unroll]for(int x=-2;x<=2;++x){
            const int2 q=p+int2(x,y)*step;
            if(any(q<0) || any(q>last))continue;
            const float4 tap=history.Load(int3(q,0));
            if(!(tap.z>0) || !AoAgrees(tap.y,centre.y))continue;
            const float w=kAoGauss[abs(x)]*kAoGauss[abs(y)]*min(tap.z,8.0);
            sum+=w*tap.w;weights+=w;}}
        const float mean=weights>0?sum/weights:centre.w;
        term*=pow(saturate(1-frame.strength*(1-mean)),max(frame.power,1e-3));}
    return term;
}
