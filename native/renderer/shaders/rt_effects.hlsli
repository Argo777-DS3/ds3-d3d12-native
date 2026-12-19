// I-0149 T5 (DESIGN §6.1): the effect cards read by the rays. Included by rt_reflect.hlsl after its `wrap` sampler (it reads that
// file's `frame`, `fogs` and FogDensityOf). The cards are the frame before's classic effect draws drawn again through
// shaders/effect_card_gs.hlsl into an atlas, their triangles in world space under a top level of their own (effect_cards.*);
// frame.effects holds its slots (x the top level, y the atlas, z the card buffer's raw view, w 1, or 2 the witness: rt-effects-witness.flag,
// the cards' light alone; w 0 none: the cards off (no-rt-effects.flag), the
// cards not built on the frame before). The constants mirror effect_cards.h's kEffectCard* (effect_cards_test.cpp compares them).
#define EFFECT_CARD_CAPACITY 16384u
#define EFFECT_CARD_ATLAS_W 4096.0
#define EFFECT_CARD_ATLAS_H 2048.0
#define EFFECT_CARD_POSITIONS 64u
#define EFFECT_CARD_RECORDS (EFFECT_CARD_POSITIONS+EFFECT_CARD_CAPACITY*36u)
#define EFFECT_CARD_FOG_ALPHA (1u<<23)
#define EFFECT_CARD_LAYER (1u<<24)
#define EFFECT_CARD_COVERAGE (1u<<25)
#define EFFECT_CARD_NEAREST 8      // the cards composed in depth order; the rest folded behind them in the order evicted (the design review's M3)
#define EFFECT_CARD_CANDIDATES 96  // the candidates a ray visits at most (then its walk stops: a dense cloud's far cards left out, counted nowhere)

// A blend factor as f0 + f1 d over the destination d (its alpha taken as 1): effect_cards.cpp's FactorOf, per channel (D3D12_BLEND's values).
void EffectCardFactor(uint f,float3 s,float a,out float3 f0,out float3 f1){
    f0=1;f1=0;
    if(f==1u)f0=0;                     // ZERO
    else if(f==3u)f0=s;                // SRC_COLOR
    else if(f==4u)f0=1-s;              // INV_SRC_COLOR
    else if(f==5u)f0=a;                // SRC_ALPHA
    else if(f==6u)f0=1-a;              // INV_SRC_ALPHA
    else if(f==8u)f0=0;                // INV_DEST_ALPHA (the destination alpha 1)
    else if(f==9u){f0=0;f1=1;}         // DEST_COLOR
    else if(f==10u){f0=1;f1=-1;}       // INV_DEST_COLOR
    else if(f==11u)f0=0;}              // SRC_ALPHA_SAT: min(a, 1 - 1); ONE, DEST_ALPHA and the blend factor 1
// One blend's 13 bits (effect_cards.h's EffectCardBlendBits) as A + B d: effect_cards.cpp's BlendAffine; false for MIN and MAX.
bool EffectCardBlendAffine(uint bits,float3 s,float a,out float3 A,out float3 B){
    float3 f0,f1,g0,g1;EffectCardFactor(bits&31u,s,a,f0,f1);EffectCardFactor((bits>>5)&31u,s,a,g0,g1);   // g's own f1 dropped (no bank entry)
    A=0;B=1;const uint op=(bits>>10)&7u;
    if(op==1u){A=s*f0;B=s*f1+g0;return true;}     // ADD
    if(op==2u){A=s*f0;B=s*f1-g0;return true;}     // SUBTRACT
    if(op==3u){A=-s*f0;B=g0-s*f1;return true;}    // REV_SUBTRACT
    return false;}
// What one card does to its stack, per channel (effect_cards.h's EffectCardAffine): a full-size card to (E, T), E' = a + p E, T' = p T (u 0,
// q p); a layer card to the layer's (Le, La), Le' = a + p Le, La' = u + q La. False when it changes nothing (an identity, a coverage cut,
// MIN or MAX).
bool EffectCardAffine(uint code,uint flags,float3 s,float alpha,out float3 a,out float3 p,out float3 u,out float3 q){
    a=0;p=1;u=0;q=1;
    if((flags&EFFECT_CARD_COVERAGE)!=0u && !(alpha>=0.5))return false;
    float3 ca,cb;if(!EffectCardBlendAffine(code&0x1FFFu,s,alpha,ca,cb))return false;
    if((flags&EFFECT_CARD_LAYER)!=0u){float3 ta,tb;if(!EffectCardBlendAffine((code>>13)&0x1FFFu,alpha.xxx,alpha,ta,tb))return false;a=ca;p=cb;u=ta;q=tb;}
    else{a=ca;p=cb;u=0;q=cb;}
    const float e=1e-4;
    return !(all(abs(a)<e) && all(abs(p-1)<e) && all(abs(u)<e) && all(abs(q-1)<e));}
// The fog's two amounts at `at` seen from `eye` (RtForwardFog's d and h, rt_material.hlsli; the density's factor FogDensityOf).
void EffectCardFogAmounts(float3 at,float3 eye,float4 fog[6],out float d,out float h){
    const float k=FogDensityOf();
    h=RtFogDenseAmount(saturate(saturate((at.y-frame.position.y+fog[3].w-fog[3].y)*fog[3].z)*fog[3].x),k);
    d=RtFogDenseAmount(saturate(fog[2].x-fog[2].x*exp2(-(length(eye.xz-at.xz)-fog[2].y)*fog[2].z)),k);}
// The card `prim` met at barycentrics `bary` and distance `t` along the ray: its map, its texel shaded by the effect's own pixel programme
// (unfogged: the card draw's b6 the zero block) and fogged here from the ray's origin by the set `fog` (the multiplied mode scales its
// alpha by the fog's transmittance, the other draws its colour toward the fog's, as the programme does on the screen); `layer` its stack
// (pass 0x31's layer). False: nothing.
bool EffectCardMapOf(Texture2D<float4> atlas,ByteAddressBuffer records,uint prim,float2 bary,float3 origin,float3 dir,float t,float4 fog[6],
    out float3 a,out float3 p,out float3 u,out float3 q,out bool layer){
    a=0;p=1;u=0;q=1;
    const uint2 w=records.Load2(EFFECT_CARD_RECORDS+prim*8u);layer=(w.x&EFFECT_CARD_LAYER)!=0u;
    const float size=float(8u<<(w.y&7u));
    const float2 texel=float2(float(w.x&0xFFFu),float((w.x>>12)&0x7FFu))+1.5+bary*(size-6);   // the GS's inner triangle (CardWeights)
    float4 c=atlas.SampleLevel(wrap,texel/float2(EFFECT_CARD_ATLAS_W,EFFECT_CARD_ATLAS_H),0);
    if(!all(isfinite(c)))return false;
    const float3 at=origin+dir*t;
    if((w.x&EFFECT_CARD_FOG_ALPHA)!=0u){float d,h;EffectCardFogAmounts(at,origin,fog,d,h);c.a*=(1-d)*(1-h);}
    else c.rgb=RtForwardFog(c.rgb,at,origin,frame.position.y,fog,FogDensityOf());
    return EffectCardAffine(w.y>>3,w.x,c.rgb,c.a,a,p,u,q);}
// The cards along the ray (`origin`, unit `dir`, from `tmin` to `tmax`: the leg's own hit or its miss's far): the light arriving at
// `origin` is E + T x the leg's own (`behind`). Every candidate visited (none committed), each card's texel read; the EFFECT_CARD_NEAREST
// nearest composed from the farthest, the others folded behind them in the order evicted (an evicted card is farther than the kept ones
// when it leaves; a new card that ties the farthest kept is the one evicted). Two stacks, as on the screen (the step review's M2): the full-size cards' (E, T) over the leg's light, then the layer's
// (Le, La), drawn over (0, 0, 0, 1) and composited as Le + La x the scene, over everything: E = Le + La E, T = La T. False when no card
// changes anything (E 0, T 1). Its C++ mirror, tested: effect_cards.h's EffectCardsCompose (T5b).
bool EffectsOver(float3 origin,float3 dir,float tmin,float tmax,float4 fog[6],out float3 E,out float3 T){
    E=0;T=1;
    if(frame.effects.w==0u || !(tmax>tmin))return false;
    RaytracingAccelerationStructure cards=ResourceDescriptorHeap[frame.effects.x];
    Texture2D<float4> atlas=ResourceDescriptorHeap[frame.effects.y];
    ByteAddressBuffer records=ResourceDescriptorHeap[frame.effects.z];
    float kept_t[EFFECT_CARD_NEAREST];uint kept_prim[EFFECT_CARD_NEAREST];float2 kept_bary[EFFECT_CARD_NEAREST];uint count=0,seen=0;
    float3 fold_e=0,fold_t=1,fold_le=0,fold_la=1;bool any_card=false;
    RayDesc ray;ray.Origin=origin;ray.Direction=dir;ray.TMin=tmin;ray.TMax=tmax;
    RayQuery<RAY_FLAG_FORCE_NON_OPAQUE|RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES> query;query.TraceRayInline(cards,RAY_FLAG_NONE,0xFF,ray);
    while(query.Proceed()){
        if(++seen>EFFECT_CARD_CANDIDATES){query.Abort();break;}
        const float t=query.CandidateTriangleRayT();const uint prim=query.CandidatePrimitiveIndex();const float2 bary=query.CandidateTriangleBarycentrics();
        float3 a,p,u,q;bool layer;
        if(!EffectCardMapOf(atlas,records,prim,bary,origin,dir,t,fog,a,p,u,q,layer))continue;
        any_card=true;
        // Kept sorted nearest first; a full list evicts its farthest (the new card when it is the farthest or ties it), folded at once.
        float out_t=t;uint out_prim=prim;float2 out_bary=bary;bool evicted=count==EFFECT_CARD_NEAREST;
        if(count<EFFECT_CARD_NEAREST || t<kept_t[EFFECT_CARD_NEAREST-1]){
            if(count==EFFECT_CARD_NEAREST){out_t=kept_t[count-1];out_prim=kept_prim[count-1];out_bary=kept_bary[count-1];}else ++count;
            uint i=count-1;
            [loop]for(;i>0 && kept_t[i-1]>t;--i){kept_t[i]=kept_t[i-1];kept_prim[i]=kept_prim[i-1];kept_bary[i]=kept_bary[i-1];}
            kept_t[i]=t;kept_prim[i]=prim;kept_bary[i]=bary;}
        if(evicted){if(out_prim!=prim && !EffectCardMapOf(atlas,records,out_prim,out_bary,origin,dir,out_t,fog,a,p,u,q,layer))continue;
            if(layer){fold_le=a+p*fold_le;fold_la=u+q*fold_la;}else{fold_e=a+p*fold_e;fold_t=u+q*fold_t;}}}
    if(!any_card)return false;
    float3 le=fold_le,la=fold_la;E=fold_e;T=fold_t;
    [loop]for(int i=int(count)-1;i>=0;--i){float3 a,p,u,q;bool layer;
        if(EffectCardMapOf(atlas,records,kept_prim[i],kept_bary[i],origin,dir,kept_t[i],fog,a,p,u,q,layer)){
            if(layer){le=a+p*le;la=u+q*la;}else{E=a+p*E;T=u+q*T;}}}
    E=le+la*E;T=la*T;
    return all(isfinite(E)) && all(isfinite(T));}
// The cards' weight on a specular leg by its surface's linear roughness (the design review's M1): whole up to 0.2, none from 0.5 (a rough
// lobe's one ray would draw a sharp spark into a blur the denoiser cannot spread).
float EffectCardWeight(float roughness){return saturate((0.5-roughness)/0.3);}
// The leg's light `behind` (its hit's or its miss's, already fogged along the leg) with the cards in front of it, weighed by `weight`:
// (1 - w + w T) behind + w E, never below 0. `set` the fog set the cards take (the pixel's own; the water's mirror set 0).
float3 EffectsComposed(float3 origin,float3 dir,float tmin,float tmax,uint set,float weight,float3 behind){
    if(frame.effects.w==0u)return behind;
    if(!(weight>0))return frame.effects.w==2u?0:behind;   // the witness: a rough leg takes no card, drawn black
    float4 fog[6];const uint s=set<frame.sets?set:0;[unroll]for(uint k=0;k<6;++k)fog[k]=asfloat(fogs.Load4(96*s+16*k));
    float3 E,T;const bool any=EffectsOver(origin,dir,tmin,tmax,fog,E,T);
    if(frame.effects.w==2u)return any?max(weight*E,0):0;   // the witness (a test tool): the cards' light alone, the leg's own dropped
    if(!any)return behind;
    return max((1-weight+weight*T)*behind+weight*E,0);}
