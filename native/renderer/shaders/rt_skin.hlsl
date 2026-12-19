// I-0117 (R2 T2): a skinned instance's world positions for its BLAS, one vertex a thread, one slice a group row (SV_GroupID.y),
// as DS3's FLVER vertex programmes place them (their DXBC, the programme cache of I-0063): rigid (the non-_Skin programmes:
// row NORMAL.w of the palette), blended (the _Skin programmes: the four BLENDINDICES' rows weighted by BLENDWEIGHT over its
// sum, at least 0.001), and for the programmes that read VS b12 (cbClothCancelObjMatrix) the cancel rows blended alike and
// applied first: p = (Σ ŵ·b5[i]) · (Σ ŵ·b12[i]) · v. The palette base (cbInstanceData matricesData.x) is the native's 0. An
// index past a palette's rows reads a zero row, as a bounded CBV read past its view (the native binds each palette at its own
// size, C4-1b). T2c: a cloth mesh's simulated copy (model space, in its slot 0) by the instance's world row, as the _cloth
// programmes take VC_World (cbvModelParam) when VC_isEnableCloth is set. I-0117 T6: then the wind, as the Grass programmes move a
// vertex after placing it (Wind, below). I-0143 tranche 3: its vertex frame (NORMAL, TANGENT, TANGENT1) rotated by the same rows'
// 3x3 (the _GBuf_Skin programmes rotate NORMAL and TANGENT.xyz by the blended rows, TANGENT.w passed; the rigid ones by their row;
// the cancel's 3x3 first, then the palette's: SAT_Equip_Gbuf_Skin.vpo and C_ARSN_cinder_Gbuf_Skin.vpo, OBSERVED; the cloth's and
// mode 3's world row as for the positions, INFERRED: no _cloth programme read for the frame), for the rays'
// shading normal (StoreFrame, below). I-0149 T8v: the worms' vertex displacement (FlowmapVertexOffset_Gbuf.vpo and _Gbuf_Skin.vpo, OBSERVED):
// the placed position moved along the rotated, not normalised NORMAL by the displacement map sampled at mip 0 (Displace, below), times
// TEXCOORD1.x and the height; the sampler (the game's s8 state not read) linear wrap, INFERRED. Compiled by dxc at build time (Build-GameBootstrap.ps1).
#define SkinRoot "RootFlags(CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED), RootConstants(num32BitConstants=12, b0), SRV(t0), SRV(t1), SRV(t2), SRV(t3), SRV(t4), UAV(u0), StaticSampler(s0, filter=FILTER_MIN_MAG_MIP_LINEAR, addressU=TEXTURE_ADDRESS_WRAP, addressV=TEXTURE_ADDRESS_WRAP, addressW=TEXTURE_ADDRESS_WRAP)"
// `source`: which of the instance's vertex sources t0 is this dispatch (0 the storage, k a physics stream): its slices only;
// `frames`: the byte of the skinned frames in `positions` (~0: none written); I-0149 T8v: `time` FC_GlobalTime, `scroll` the instance's
// VC_TexScroll_0 (xy scale, zw offset) for the displacement's UV.
struct Rows {uint current;uint auxiliary;uint cancel;uint slices;uint source;uint frames;float time;uint pad;float4 scroll;};
#define RECORD_BYTES 128
ConstantBuffer<Rows> rows:register(b0);
ByteAddressBuffer source:register(t0);      // the slices' vertices: the model storage's, or a physics stream's
ByteAddressBuffer slices:register(t1);      // RtSkinRecord, 128 bytes each, then the instance's world row (3x4), then T6 its wind block
ByteAddressBuffer current:register(t2);     // the pose's current rows (3x4, 48 bytes each)
ByteAddressBuffer auxiliary:register(t3);   // its auxiliary rows (the cloth route), or the current rows when not bound
ByteAddressBuffer cancel:register(t4);      // its cancel rows, or the current rows when not bound
RWByteAddressBuffer positions:register(u0); // float3 a vertex, the instance's slices one after the other; then their frames (12 bytes a vertex)

struct Matrix34 {float4 r0,r1,r2;};
Matrix34 Row(uint palette,uint index){
    Matrix34 m;m.r0=m.r1=m.r2=float4(0,0,0,0);
    const uint count=palette==0?rows.current:palette==1?rows.auxiliary:rows.cancel;
    if(index>=count)return m;
    const uint at=48*index;
    if(palette==0){m.r0=asfloat(current.Load4(at));m.r1=asfloat(current.Load4(at+16));m.r2=asfloat(current.Load4(at+32));}
    else if(palette==1){m.r0=asfloat(auxiliary.Load4(at));m.r1=asfloat(auxiliary.Load4(at+16));m.r2=asfloat(auxiliary.Load4(at+32));}
    else{m.r0=asfloat(cancel.Load4(at));m.r1=asfloat(cancel.Load4(at+16));m.r2=asfloat(cancel.Load4(at+32));}
    return m;
}
Matrix34 Blend(uint palette,uint4 index,float4 weight){
    const Matrix34 a=Row(palette,index.x),b=Row(palette,index.y),c=Row(palette,index.z),d=Row(palette,index.w);
    Matrix34 m;
    m.r0=a.r0*weight.x+b.r0*weight.y+c.r0*weight.z+d.r0*weight.w;
    m.r1=a.r1*weight.x+b.r1*weight.y+c.r1*weight.z+d.r1*weight.w;
    m.r2=a.r2*weight.x+b.r2*weight.y+c.r2*weight.z+d.r2*weight.w;
    return m;
}
float3 Apply(Matrix34 m,float3 p){const float4 v=float4(p,1);return float3(dot(m.r0,v),dot(m.r1,v),dot(m.r2,v));}
uint4 Indices(uint at,uint format){
    if(format==0){const uint w=source.Load(at);return uint4(w&0xFF,(w>>8)&0xFF,(w>>16)&0xFF,w>>24);}
    const uint2 w=source.Load2(at);return uint4(w.x&0xFFFF,w.x>>16,w.y&0xFFFF,w.y>>16);
}
float4 Weights(uint at,uint format){
    if(format==0){const uint w=source.Load(at);return float4(w&0xFF,(w>>8)&0xFF,(w>>16)&0xFF,w>>24)/255.0;}
    if(format==3)return asfloat(source.Load4(at));
    const uint2 w=source.Load2(at);
    if(format==1)return float4(w.x&0xFFFF,w.x>>16,w.y&0xFFFF,w.y>>16)/65535.0;
    const int4 s=int4(int(w.x<<16)>>16,int(w.x)>>16,int(w.y<<16)>>16,int(w.y)>>16);
    return max(float4(s)/32767.0,-1.0);
}

// I-0117 T6: the wind, as the Grass G-buffer vertex programmes move a vertex after placing it (GXFlver_Grass*_GBuf and _GBuf_Skin,
// Eclipse_grass_Gbuf: one body, read 2026-11-03 with fxc, its literals by their bits): from the world position w and TEXCOORD1 t
// (x a phase, y the bend's weight, z a time scale), cbvModelParam's VC_ForceParam (rows 8 to 72: the loops' counts, then by wind its
// force and time, a point wind's place and time, force, the directional winds' place and range, the gusts' noise, the point winds'
// noise, direction and attraction) and VC_ModelSizeParam (row 75); the block after the world row (RtWindBlock: its row k at
// 16 (k - 8), the size row at 0x410).
float4 WindRow(uint row){return asfloat(slices.Load4(RECORD_BYTES*rows.slices+48+16*(row-8)));}
float SignedFrac(float x){const float f=frac(abs(x));return x>=-x?f:-f;}
// A gust's strength: its noise row's range (.x to .y) by a smoothed wave of the wind's time (.z its rate) and the distance from the
// world's axis (.w its rate).
float Gust(float4 noise,float time,float distance){
    const float a=SignedFrac((time*noise.z+distance*noise.w)*asfloat(0x39E7C943u))*asfloat(0x40C90FDBu)+asfloat(0xC0490FDBu);
    const float s=sin(a)*0.5+0.5;
    return s*s*s*(s*(s*6-15)+10)*(noise.y-noise.x)+noise.x;
}
float3 Wind(float3 w,float3 t){
    const float two_pi=asfloat(0x40C90FDBu),inverse_two_pi=asfloat(0x3E22F983u);
    const float4 size=asfloat(slices.Load4(RECORD_BYTES*rows.slices+48+0x410));
    const float scale=1/sqrt(size.y);
    const int2 loops=min(asint(slices.Load2(RECORD_BYTES*rows.slices+48)),int2(8,8));
    const float distance=sqrt(dot(w.xz,w.xz));
    float2 bend=float2(0,0);
    // The directional winds: a force along its direction, waving with the vertex's phase, faded by its range from its place.
    for(int i=0;i<loops.x;++i){
        const float4 force=WindRow(9+i),place=WindRow(33+i),noise=WindRow(41+i);
        const float3 f=Gust(noise,force.w,distance)*force.xyz;
        const float3 d=w-place.xyz;const float d2=dot(d,d);const float reach=d2>0?sqrt(d2):0;
        const float fade=place.w>0?max(1-reach/max(asfloat(0x38D1B717u),place.w),0):1;
        const float f2=dot(f,f);const float3 along=f2>0?f*rsqrt(f2):float3(0,0,0);
        const float phase=t.z*force.w*10+(t.x*two_pi-dot(along,w));
        const float wave=sin(SignedFrac(phase*inverse_two_pi)*two_pi);
        const float2 o=wave*f.xz*fade+fade*f.xz*t.y*10;
        if(force.w>0)bend+=o*scale;
    }
    // The point winds: a push from its place (or along its direction), faded by its force's .y as a range, waving with the distance.
    for(int j=0;j<loops.y;++j){
        const float4 place=WindRow(17+j),force=WindRow(25+j),noise=WindRow(49+j),aim=WindRow(57+j),attraction=WindRow(65+j);
        const float3 g=Gust(noise,place.w,distance)*force.xyz;
        const float3 d=w-place.xyz;const float d2=dot(d,d);const bool apart=d2>0;
        const float2 flat=apart?d.xz*rsqrt(dot(d.xz,d.xz)):float2(0,0);
        const float3 radial=apart?float3(sqrt(d2),d.xz*rsqrt(d2)):float3(0,d.xz);
        const bool aimed=aim.w>0;
        const float2 aim_xz=dot(aim.xyz,aim.xyz)>0?aim.xz*rsqrt(dot(aim.xz,aim.xz)):float2(0,0);
        const float cone=saturate(dot(aim_xz,flat)*asfloat(0x3F4CCCCDu)+asfloat(0x3E4CCCCDu));
        const float2 push=aimed?aim_xz:flat;
        const float3 lean=aimed?float3(aim_xz,cone):float3(radial.yz,1);
        const float fade=lean.z*(1-min(radial.x/max(g.y,asfloat(0x3A83126Fu)),1));
        const float wave=sin(SignedFrac((10*place.w-2*radial.x)*inverse_two_pi)*two_pi);
        const float2 lean_bend=lean.xy*10*t.y;
        float2 o=push*(g.x*fade);
        o=o*(g.z*(1-wave)+wave)+g.x*lean_bend*fade;
        o=lean_bend*attraction.x*fade+o;
        if(fade>0 && apart && place.w>0)bend+=o*scale;
    }
    // The bend leans the vertex on a sphere: x and z each a / sqrt(a² + 1), y lowered to keep the length, by the weight and size.
    const float2 v=bend/sqrt(bend*bend+1);
    const float y=sqrt(max(1-dot(v,v),0))-1;
    return w+float3(v.x,y,v.y)*(t.y*size.y);
}
// TEXCOORD1 by its format (RtWind*): 1 float3, 2 half4, 3 R8G8B8A8_UNORM, 4 B8G8R8A8_UNORM.
float3 TexCoord1(uint at,uint format){
    if(format==1)return asfloat(source.Load3(at));
    if(format>=3){const uint b=source.Load(at);const float3 v=float3(b&0xFF,(b>>8)&0xFF,(b>>16)&0xFF)/255.0;return format==4?v.zyx:v;}
    const uint2 h=source.Load2(at);return float3(f16tof32(h.x),f16tof32(h.x>>16),f16tof32(h.y));
}
// The placed position, moved by the wind when the slice has one (r3.z its TEXCOORD1's format, r3.w its byte in the vertex); a moved
// position not finite (the programme's own, where the rasterizer drops the triangle) keeps the placed one, which a refit can keep.
void Store(uint vertex,uint at,uint4 r0,uint4 r3,float3 w){
    if(r3.z){const float3 moved=Wind(w,TexCoord1(at+r3.w,r3.z));if(all(isfinite(moved)))w=moved;}
    positions.Store3(12*(r0.w+vertex),asuint(w));
}
// I-0143 tranche 3: a frame element as the vertex programmes decode it: R8G8B8A8_UINT (v - 127) / 127, or R16G16B16A16_FLOAT.
float4 FrameElement(uint at,uint format){
    if(format==2){const uint2 h=source.Load2(at);return float4(f16tof32(h.x),f16tof32(h.x>>16),f16tof32(h.y),f16tof32(h.y>>16));}
    const uint b=source.Load(at);return (float4(b&0xFF,(b>>8)&0xFF,(b>>16)&0xFF,b>>24)-127)/127;
}
// Rotated and normalised (the pixel programmes normalise after the interpolation; here before, for the 8 bits), then encoded as
// R8G8B8A8_UINT for rt_material.hlsli's RtUint8; w as read (TANGENT's sign). Zero or not finite: 0x7F7F7F7F (a zero vector: the
// material's triangle normal).
uint Encode(float3x3 m,float4 v){
    float3 r=mul(m,v.xyz);const float l=dot(r,r);
    if(!(l>0) || !all(isfinite(r)))return 0x7F7F7F7Fu;
    r*=rsqrt(l);const uint4 b=uint4(round(clamp(float4(r,v.w),-1,1)*127+127));
    return b.x|(b.y<<8)|(b.z<<16)|(b.w<<24);
}
// The slice's frame (r4: NORMAL's, TANGENT's and TANGENT1's bytes in the vertex, their formats in r4.w's bit pairs) by `m`.
void StoreFrame(uint vertex,uint at,uint4 r0,uint4 r4,float3x3 m){
    if(rows.frames==0xFFFFFFFFu)return;
    uint3 frame=uint3(0x7F7F7F7Fu,0x7F7F7F7Fu,0x7F7F7F7Fu);
    if(r4.w&3)frame.x=Encode(m,float4(FrameElement(at+r4.x,r4.w&3).xyz,0));
    if((r4.w>>2)&3)frame.y=Encode(m,FrameElement(at+r4.y,(r4.w>>2)&3));
    if((r4.w>>4)&3)frame.z=Encode(m,FrameElement(at+r4.z,(r4.w>>4)&3));
    positions.Store3(rows.frames+12*(r0.w+vertex),frame);
}
float3x3 Rotation(Matrix34 m){return float3x3(m.r0.xyz,m.r1.xyz,m.r2.xyz);}

// I-0149 T8v: the worms' displacement. world = M p + h (M3x3 n), n = NORMAL (v - 127) / 127 not normalised (the half4 as read), h = D(uvd, mip 0).x
// x TEXCOORD1.x x height, uvd = (uv + time x speed) x tiling.xy + tiling.zw, uv = TEXCOORD0 (two signed 16-bit) x scroll0.xy / 2048 + scroll0.zw.
// r5: the map's heap slot (~0: none), TEXCOORD0's byte, TEXCOORD1's byte and format; `tiling` the map's row; sh (speed, height); `m` the placing 3x3.
// A moved position not finite keeps the placed one.
SamplerState displace_sampler:register(s0);
float3 Displace(uint at,uint4 r4,uint4 r5,float4 tiling,float2 sh,float3x3 m,float3 w){
    if(r5.x==0xFFFFFFFFu || (r4.w&3)==0)return w;
    const float3 n=FrameElement(at+r4.x,r4.w&3).xyz;
    const uint t=source.Load(at+r5.y);const float2 uv=float2(int(t<<16)>>16,int(t)>>16)*rows.scroll.xy/2048.0+rows.scroll.zw;
    const float2 uvd=(uv+rows.time*sh.x)*tiling.xy+tiling.zw;
    const float lift=TexCoord1(at+r5.z,r5.w).x;
    Texture2D<float4> d=ResourceDescriptorHeap[r5.x];
    const float h=d.SampleLevel(displace_sampler,uvd,0).x*lift*sh.y;
    const float3 moved=w+h*mul(m,n);
    return all(isfinite(moved))?moved:w;
}

[RootSignature(SkinRoot)]
[numthreads(64,1,1)]
void main(uint3 group:SV_GroupID,uint thread:SV_GroupIndex){
    if(group.y>=rows.slices)return;
    // RtSkinRecord: source vertex offset, stride, vertex count, first output vertex, mode (1 rigid, 2 blended), index offset and
    // format, weight offset and format, palette (0 current, 1 auxiliary), cancel (1: the cancel rows), source; T5: the blend elements'
    // stream (offset, stride); T6: the wind (TEXCOORD1's format, its byte in the vertex); I-0143 tranche 3: the frame's elements; I-0149 T8v: the
    // displacement (r5: map slot, TEXCOORD0's byte, TEXCOORD1's byte and format; r6 the map's tiling; r7 speed, height).
    const uint at_record=RECORD_BYTES*group.y;
    const uint4 r0=slices.Load4(at_record),r1=slices.Load4(at_record+16),r2=slices.Load4(at_record+32),r3=slices.Load4(at_record+48),r4=slices.Load4(at_record+64);
    const uint4 r5=slices.Load4(at_record+80);const float4 r6=asfloat(slices.Load4(at_record+96));const float2 r7=asfloat(slices.Load2(at_record+112));   // I-0149 T8v: the displacement
    const uint vertex=64*group.x+thread;
    if(vertex>=r0.z || r2.w!=rows.source)return;
    const uint at=r0.x+vertex*r0.y;
    const float3 p=asfloat(source.Load3(at));
    const uint mode=r1.x,palette=r2.y,use_cancel=r2.z;
    if(mode==3){const uint at_world=RECORD_BYTES*rows.slices;Matrix34 world;world.r0=asfloat(slices.Load4(at_world));world.r1=asfloat(slices.Load4(at_world+16));
        world.r2=asfloat(slices.Load4(at_world+32));Store(vertex,at,r0,r3,Apply(world,p));StoreFrame(vertex,at,r0,r4,Rotation(world));return;}
    float3 q=p;float3x3 c=float3x3(1,0,0,0,1,0,0,0,1);
    // Rigid: the one row NORMAL.w names, as the programme reads it (no other row read: a row not finite elsewhere changes nothing).
    if(mode==1){const uint bone=Indices(at+r1.y,r1.z).w;if(use_cancel){const Matrix34 k=Row(2,bone);q=Apply(k,q);c=Rotation(k);}
        const Matrix34 m=Row(palette,bone);const float3 w=Apply(m,q);   // T8v: displaced only without the cancel (the programme has none)
        Store(vertex,at,r0,r3,use_cancel?w:Displace(at,r4,r5,r6,r7,Rotation(m),w));StoreFrame(vertex,at,r0,r4,mul(Rotation(m),c));return;}
    // T5: the blend elements in the second stream (r3: its first vertex's byte, its stride; the storage's, bound as t0 with it).
    const uint blend_at=r3.y?r3.x+vertex*r3.y:at;
    const uint4 index=Indices(blend_at+r1.y,r1.z);float4 weight=Weights(blend_at+r1.w,r2.x);weight/=max(dot(weight,float4(1,1,1,1)),0.001);
    if(use_cancel){const Matrix34 k=Blend(2,index,weight);q=Apply(k,q);c=Rotation(k);}
    const Matrix34 m=Blend(palette,index,weight);const float3 w=Apply(m,q);
    Store(vertex,at,r0,r3,use_cancel?w:Displace(at,r4,r5,r6,r7,Rotation(m),w));StoreFrame(vertex,at,r0,r4,mul(Rotation(m),c));
}
