// I-0149 T5 (DESIGN §6.1): the effect cards' CPU side. The generated geometry programmes' input and output signatures against the
// census table (effect_card_table.h, the bytes fxc wrote); the record's code (the blend bits, the write mask); the ray side's
// composition (EffectCardAffine, which rt_effects.hlsli mirrors) against a screen simulation of every entry of the stage's blend bank,
// full-size (over the scene, the destination alpha 1) and in the 0x31 layer (cleared to (0, 0, 0, 1), composited as L.rgb + scene x L.a);
// the hull programmes' output primitive; the clip-to-world inverse. T5b: the VFX signatures' pass_<Lxx> (its output the census
// signature, its input the stream's layout), the stream-output declaration and stride, a geometry programme's dcl_maxout, the inverse
// over clip x, y and w (a point in front of the eye and one behind it; the geometry programme's |w| size rule is HLSL, untested here), the atlas' columns,
// the regions' history (EffectCardStreamUpdate) and the ray's walk over the cards (EffectCardsCompose, rt_effects.hlsli's EffectsOver).
#include "../renderer/effect_cards.h"
#include "../renderer/effect_card_table.h"
#include "../renderer/effect_stage.h"
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>
#include "effect_card_gs_L01.dxbc.h"
#include "effect_card_gs_L02.dxbc.h"
#include "effect_card_gs_L03.dxbc.h"
#include "effect_card_gs_L04.dxbc.h"
#include "effect_card_gs_L05.dxbc.h"
#include "effect_card_gs_L06.dxbc.h"
#include "effect_card_gs_L07.dxbc.h"
#include "effect_card_gs_L08.dxbc.h"
#include "effect_card_gs_L09.dxbc.h"
#include "effect_card_gs_L10.dxbc.h"
#include "effect_card_gs_L11.dxbc.h"
#include "effect_card_gs_L12.dxbc.h"
#include "effect_card_gs_L13.dxbc.h"
#include "effect_card_gs_L14.dxbc.h"
#include "effect_card_gs_L15.dxbc.h"
#include "effect_card_gs_L16.dxbc.h"
#include "effect_card_gs_L21.dxbc.h"
#include "effect_card_gs_L22.dxbc.h"
#include "effect_card_gs_L23.dxbc.h"
#include "effect_card_gs_L25.dxbc.h"
#include "effect_card_gs_L24.dxbc.h"
#include "effect_card_gs_L26.dxbc.h"
#include "effect_card_gs_L27.dxbc.h"
#include "effect_card_vs_L24.dxbc.h"
#include "effect_card_vs_L26.dxbc.h"
#include "effect_card_vs_L27.dxbc.h"

using namespace ds3native;
namespace {
void Require(bool v,const std::string& m){if(!v)throw std::runtime_error(m);}
bool Near(float a,float b,float e){return std::abs(a-b)<=e*(1+std::abs(b));}
struct Programme {const char* id;const unsigned char* bytes;size_t size;};
#define GS(id) Programme{#id,reinterpret_cast<const unsigned char*>(effect_card_gs_##id##_dxbc),sizeof(effect_card_gs_##id##_dxbc)}
const Programme kProgrammes[]{GS(L01),GS(L02),GS(L03),GS(L04),GS(L05),GS(L06),GS(L07),GS(L08),GS(L09),GS(L10),GS(L11),GS(L12),GS(L13),GS(L14),
    GS(L15),GS(L16),GS(L21),GS(L22),GS(L23),GS(L25),GS(L24),GS(L26),GS(L27)};
#undef GS
#define VS(id) Programme{#id,reinterpret_cast<const unsigned char*>(effect_card_vs_##id##_dxbc),sizeof(effect_card_vs_##id##_dxbc)}
const Programme kPasses[]{VS(L24),VS(L26),VS(L27)};
#undef VS

// A D3D12 blend factor written out from its definition (an independent copy of the rule, not effect_cards.cpp's): the source colour s
// and alpha a, the destination colour d and alpha da.
float FactorValue(uint32_t f,float s,float a,float d,float da){
    switch(f){case D3D12_BLEND_ZERO:return 0;case D3D12_BLEND_ONE:return 1;case D3D12_BLEND_SRC_COLOR:return s;case D3D12_BLEND_INV_SRC_COLOR:return 1-s;
        case D3D12_BLEND_SRC_ALPHA:return a;case D3D12_BLEND_INV_SRC_ALPHA:return 1-a;case D3D12_BLEND_DEST_ALPHA:return da;case D3D12_BLEND_INV_DEST_ALPHA:return 1-da;
        case D3D12_BLEND_DEST_COLOR:return d;case D3D12_BLEND_INV_DEST_COLOR:return 1-d;case D3D12_BLEND_SRC_ALPHA_SAT:return std::min(a,1-da);
        default:throw std::runtime_error("a blend factor outside the test's: "+std::to_string(f));}}
float BlendValue(bool enable,uint32_t src,uint32_t dst,uint32_t op,float s,float a,float d,float da){
    if(!enable)return s;
    const float x=s*FactorValue(src,s,a,d,da),y=d*FactorValue(dst,s,a,d,da);
    switch(op){case D3D12_BLEND_OP_ADD:return x+y;case D3D12_BLEND_OP_SUBTRACT:return x-y;case D3D12_BLEND_OP_REV_SUBTRACT:return y-x;
        case D3D12_BLEND_OP_MIN:return std::min(s,d);case D3D12_BLEND_OP_MAX:return std::max(s,d);default:throw std::runtime_error("a blend operation outside D3D12's");}}

void Signatures(){
    Require(std::size(kProgrammes)==std::size(kEffectCardSignatures),"a programme a signature");
    for(size_t i=0;i<std::size(kProgrammes);++i){const auto& p=kProgrammes[i];
        Require(std::strcmp(p.id,kEffectCardSignatures[i].id)==0,std::string("the programmes' order: ")+p.id);
        std::vector<EffectCardSignatureElement> in,out;
        Require(EffectCardReadSignature(p.bytes,p.size,false,in),std::string(p.id)+": its input signature unread");
        Require(EffectCardReadSignature(p.bytes,p.size,true,out),std::string(p.id)+": its output signature unread");
        Require(EffectCardMatch(in)==int(i),std::string(p.id)+": its input signature is not the census'");
        Require(EffectCardMatch(out)==int(i),std::string(p.id)+": its output signature is not the census'");}
    std::vector<EffectCardSignatureElement> none;const unsigned char junk[64]{};
    Require(!EffectCardReadSignature(junk,sizeof(junk),false,none) && none.empty(),"a container that is not one is refused");
    Require(!EffectCardReadSignature(kProgrammes[0].bytes,40,false,none),"a cut container is refused");
    std::printf("effect cards: %zu programmes' signatures equal the census'\n",std::size(kProgrammes));}

void Code(){
    D3D12_RENDER_TARGET_BLEND_DESC b{};b.BlendEnable=FALSE;b.SrcBlend=D3D12_BLEND_SRC_ALPHA;b.DestBlend=D3D12_BLEND_ONE;b.BlendOp=D3D12_BLEND_OP_ADD;
    b.SrcBlendAlpha=D3D12_BLEND_ONE;b.DestBlendAlpha=D3D12_BLEND_ZERO;b.BlendOpAlpha=D3D12_BLEND_OP_ADD;b.RenderTargetWriteMask=15;
    const uint32_t off=EffectCardBlendBits(false,0,0,0);
    Require(off==(2u|1u<<5|1u<<10),"blend off reads ONE, ZERO, ADD");
    Require(EffectCardCode(b)==((off|off<<13)<<3),"blend off: both parts ONE, ZERO, ADD");
    b.BlendEnable=TRUE;
    Require(EffectCardCode(b)==(((5u|2u<<5|1u<<10)|(2u|1u<<5|1u<<10)<<13)<<3),"the colour and alpha blends' bits");
    b.RenderTargetWriteMask=7;
    Require(EffectCardCode(b)==(((5u|2u<<5|1u<<10)|kEffectCardKeep<<13)<<3),"mask 7: the alpha keeps its destination");
    Require((EffectCardCode(b)&7u)==0 && (EffectCardCode(b)>>29)==0,"the code in bits 3 to 28");
    Require((kEffectCardFlagFogAlpha|kEffectCardFlagLayer|kEffectCardFlagCoverage)>>23==7u,"the flags in bits 23 to 25 (the tile's y ends at bit 22)");
    Require(kEffectCardRecords+kEffectCardCapacity*8==kEffectCardBufferBytes && kEffectCardPositions+kEffectCardCapacity*36==kEffectCardRecords,"the buffer's layout");
    std::printf("effect cards: the record's code and flags\n");}

// Every bank entry: the card's map against the blend done on the screen.
void Composition(){
    const float sources[][3]{{0,0,0},{0.25f,0.5f,1},{1,1,1},{2.5f,0.1f,0.7f}};const float alphas[]{0,0.2f,0.49f,0.5f,0.8f,1};
    const float behinds[]{0,0.3f,1,4};
    uint32_t entries=0,checked=0,skipped=0;
    for(uint32_t offset=0x08;offset<=0x1D0;offset+=8){D3D12_BLEND_DESC desc{};if(!NativeEffectBankBlend(offset,desc))continue;++entries;
        const auto& rt=desc.RenderTarget[0];
        Require(rt.BlendOp!=D3D12_BLEND_OP_MIN && rt.BlendOp!=D3D12_BLEND_OP_MAX && rt.BlendOpAlpha!=D3D12_BLEND_OP_MIN && rt.BlendOpAlpha!=D3D12_BLEND_OP_MAX,
            "a bank entry with MIN or MAX (the composition refuses them): "+std::to_string(offset));
        if(!(rt.RenderTargetWriteMask&7u))continue;   // mask 0: not carded (effect_cards.cpp's refused_mask)
        const uint32_t code=EffectCardCode(rt)>>3;
        for(const bool layer:{false,true})for(const auto& s:sources)for(const float a:alphas){
            const uint32_t flags=(layer?kEffectCardFlagLayer:0)|(desc.AlphaToCoverageEnable?kEffectCardFlagCoverage:0);
            for(int c=0;c<3;++c){EffectCardMap m;const bool changes=EffectCardAffine(code,flags,s[c],a,m);
                for(const float behind:behinds){
                    float expected;
                    if(desc.AlphaToCoverageEnable && a<0.5f)expected=behind;   // one sample, not covered
                    else if(!layer)expected=BlendValue(rt.BlendEnable,rt.SrcBlend,rt.DestBlend,rt.BlendOp,s[c],a,behind,1);
                    else{const float lc=(rt.RenderTargetWriteMask&(1u<<c))?BlendValue(rt.BlendEnable,rt.SrcBlend,rt.DestBlend,rt.BlendOp,s[c],a,0,1):0;
                        const float la=(rt.RenderTargetWriteMask&8u)?BlendValue(rt.BlendEnable,rt.SrcBlendAlpha,rt.DestBlendAlpha,rt.BlendOpAlpha,a,a,1,1):1;
                        expected=lc+behind*la;}
                    // The stack from (E, T) = (0, 1), one card: E' = a, T' = u + q; the light E' + T' behind (full-size: u 0, q p).
                    if(changes && !layer)Require(m.u==0 && m.q==m.p,"a full-size card's transmittance is its colour's factor");
                    const float value=changes?m.a+(m.u+m.q)*behind:behind;
                    Require(Near(value,expected,1e-5f),"bank entry "+std::to_string(offset)+(layer?" in the layer":" full-size")+": channel "+std::to_string(c)+
                        " source "+std::to_string(s[c])+" alpha "+std::to_string(a)+" behind "+std::to_string(behind)+": "+std::to_string(value)+" for "+std::to_string(expected));
                    ++checked;}
                if(!changes)++skipped;}}}
    Require(entries>=40,"the bank's entries read");
    // Two cards stacked full-size (an alpha card over an additive one) against the screen: E, T composed by the maps.
    {D3D12_RENDER_TARGET_BLEND_DESC alpha{},add{};alpha.BlendEnable=add.BlendEnable=TRUE;alpha.RenderTargetWriteMask=add.RenderTargetWriteMask=15;
        alpha.SrcBlend=D3D12_BLEND_SRC_ALPHA;alpha.DestBlend=D3D12_BLEND_INV_SRC_ALPHA;add.SrcBlend=D3D12_BLEND_SRC_ALPHA;add.DestBlend=D3D12_BLEND_ONE;
        alpha.BlendOp=add.BlendOp=alpha.BlendOpAlpha=add.BlendOpAlpha=D3D12_BLEND_OP_ADD;alpha.SrcBlendAlpha=add.SrcBlendAlpha=D3D12_BLEND_ONE;alpha.DestBlendAlpha=add.DestBlendAlpha=D3D12_BLEND_ZERO;
        EffectCardMap back_card,front_card;Require(EffectCardAffine(EffectCardCode(add)>>3,0,0.8f,0.5f,back_card) && EffectCardAffine(EffectCardCode(alpha)>>3,0,0.2f,0.6f,front_card),"two cards");
        float E=0,T=1;E=back_card.a+back_card.p*E;T=back_card.u+back_card.q*T;E=front_card.a+front_card.p*E;T=front_card.u+front_card.q*T;
        const float behind=0.7f,screen=BlendValue(true,5,6,1,0.2f,0.6f,BlendValue(true,5,2,1,0.8f,0.5f,behind,1),1);
        Require(Near(E+T*behind,screen,1e-5f),"two cards stacked");
        // A layer card with a full-size one (the step review's M2): rt_effects.hlsli's two stacks, the layer's (Le, La) from (0, 1) over the
        // full-size cards' (E, T): E + T behind = Le + La (E + T behind), against the screen (the full-size card into the scene, the layer's
        // card over (0, 0, 0, 1), composited as L.rgb + scene x L.a), whichever card is nearer.
        D3D12_RENDER_TARGET_BLEND_DESC veil=alpha;veil.SrcBlendAlpha=D3D12_BLEND_ZERO;veil.DestBlendAlpha=D3D12_BLEND_INV_SRC_ALPHA;
        EffectCardMap layer_card;Require(EffectCardAffine(EffectCardCode(veil)>>3,kEffectCardFlagLayer,0.2f,0.6f,layer_card),"a layer card");
        const float full_e=back_card.a,full_t=back_card.p,le=layer_card.a,la=layer_card.u+layer_card.q;
        const float lc=BlendValue(true,5,6,1,0.2f,0.6f,0,1),lt=BlendValue(true,1,6,1,0.6f,0.6f,1,1);
        const float mixed=lc+BlendValue(true,5,2,1,0.8f,0.5f,behind,1)*lt;
        Require(Near(le+la*(full_e+full_t*behind),mixed,1e-5f),"a layer card over a full-size one");}
    std::printf("effect cards: %u bank entries, %u values against the screen (%u maps that change nothing)\n",entries,checked,skipped);}

// rt_effects.hlsli's walk (EffectCardsCompose, its C++ mirror) against a sorted reference (each stack composed from the farthest), where
// it is exact: up to kEffectCardNearest cards in any order; more, the ones beyond the nearest met farthest first and the nearest in any
// order between them (both eviction branches with cards whose order matters: its step review's M2); more additive cards in any order.
// A new card tying the farthest kept is the one evicted (L1). An opaque nearest card hides every full-size card behind it.
void Stacks(){
    uint32_t seed=12345;const auto next=[&seed]{seed=seed*1664525u+1013904223u;return float(seed>>8)/float(1u<<24);};
    const auto pick=[&next](uint32_t n){return std::min<uint32_t>(uint32_t(next()*float(n)),n-1);};
    const auto reference=[](std::vector<EffectCardMet> cards,float& E,float& T){
        std::stable_sort(cards.begin(),cards.end(),[](const EffectCardMet& x,const EffectCardMet& y){return x.t>y.t;});
        float le=0,la=1;E=0;T=1;
        for(const auto& c:cards){if(c.layer){le=c.map.a+c.map.p*le;la=c.map.u+c.map.q*la;}else{E=c.map.a+c.map.p*E;T=c.map.u+c.map.q*T;}}
        E=le+la*E;T=la*T;};
    // A full-size card over the scene (alpha: a + (1 - a) d), a layer card's colour and alpha (La' = a a + (1 - a) La, u not 0: L2).
    const auto card=[&](float t,bool additive){EffectCardMet c;c.t=t;c.layer=!additive && next()<0.3f;const float s=next(),a=next();
        c.map=additive?EffectCardMap{s*a,1,0,1}:c.layer?EffectCardMap{s*a,1-a,a*a,1-a}:EffectCardMap{s*a,1-a,0,1-a};return c;};
    uint32_t evicted_new=0,evicted_kept=0;
    const auto check=[&](const std::vector<EffectCardMet>& met,const std::string& what){float E,T,rE,rT;EffectCardsCompose(met,E,T,&evicted_new,&evicted_kept);reference(met,rE,rT);
        Require(Near(E,rE,1e-5f) && Near(T,rT,1e-5f),"the cards' stacks: "+what);};
    constexpr uint32_t most=2*kEffectCardNearest+4;   // the rounds evict whatever the count (L4)
    uint32_t cases=0;
    for(uint32_t round=0;round<15*most;++round){
        const uint32_t n=1+round%most;const bool additive=round%3==0;
        std::vector<EffectCardMet> cards;for(uint32_t k=0;k<n;++k)cards.push_back(card(1+float(k)+0.5f*next(),additive));   // nearest first, no tie
        std::vector<EffectCardMet> met;
        if(additive || n<=kEffectCardNearest){met=cards;for(uint32_t k=n;k>1;--k)std::swap(met[k-1],met[pick(k)]);}
        else{std::vector<EffectCardMet> closest(cards.begin(),cards.begin()+kEffectCardNearest),beyond(cards.rbegin(),cards.rend()-kEffectCardNearest);   // not near/far: windows.h's macros
            for(uint32_t k=kEffectCardNearest;k>1;--k)std::swap(closest[k-1],closest[pick(k)]);
            size_t a=0,b=0;while(a<closest.size() || b<beyond.size())met.push_back((b==beyond.size() || (a<closest.size() && next()<0.5f))?closest[a++]:beyond[b++]);}
        check(met,std::to_string(n)+" cards, round "+std::to_string(round));++cases;}
    Require(evicted_new>0 && evicted_kept>0,"both eviction branches run in the exact rounds (the review's L2)");
    {std::vector<EffectCardMet> met;for(uint32_t k=0;k<kEffectCardNearest;++k){met.push_back(card(1+float(k),false));met.back().layer=false;}
        EffectCardMet tie=card(float(kEffectCardNearest),false);tie.layer=false;met.push_back(tie);   // ties the farthest kept: evicted, behind it
        float E,T,rE,rT;EffectCardsCompose(met,E,T);met.back().t+=0.5f;reference(met,rE,rT);
        Require(Near(E,rE,1e-5f) && Near(T,rT,1e-5f),"a new card tying the farthest kept");++cases;}
    {std::vector<EffectCardMet> met;for(uint32_t k=0;k<most;++k){met.push_back(card(2+float(k),false));met.back().layer=false;}   // nearest first: the far ones evicted (full-size: a layer card would compose over it)
        EffectCardMet opaque;opaque.t=1;opaque.map={0.4f,0,0,0};met.insert(met.begin()+5,opaque);
        float E,T;EffectCardsCompose(met,E,T);Require(Near(E,0.4f,1e-6f) && Near(T,0,1e-6f),"an opaque nearest card");++cases;}
    std::printf("effect cards: %u ray compositions against a sorted reference\n",cases);}

void Hulls(){
    // The quad domain (the census' families) for triangles and points; lines exist only in the isoline domain (fxc refuses them in a quad).
    const auto compile=[](const char* topology){
        const bool line=std::string(topology)=="line";
        const std::string text=std::string("struct CP{float4 p:POSITION;};")+(line
            ?"struct PC{float e[2]:SV_TessFactor;};PC Const(InputPatch<CP,1> ip){PC o;o.e[0]=o.e[1]=2;return o;}[domain(\"isoline\")]"
            :"struct PC{float e[4]:SV_TessFactor;float i[2]:SV_InsideTessFactor;};"
             "PC Const(InputPatch<CP,1> ip){PC o;o.e[0]=o.e[1]=o.e[2]=o.e[3]=2;o.i[0]=o.i[1]=2;return o;}[domain(\"quad\")]")
            +"[partitioning(\"integer\")][outputtopology(\""+topology+"\")][outputcontrolpoints(1)][patchconstantfunc(\"Const\")]"
            "CP main(InputPatch<CP,1> ip,uint i:SV_OutputControlPointID){return ip[0];}";
        Microsoft::WRL::ComPtr<ID3DBlob> code,errors;
        if(FAILED(D3DCompile(text.data(),text.size(),"hull",nullptr,nullptr,"main","hs_5_0",0,0,&code,&errors)))throw std::runtime_error(std::string("a test hull: ")+topology+": "+(errors?static_cast<const char*>(errors->GetBufferPointer()):"no message"));
        return code;};
    for(const char* topology:{"triangle_cw","triangle_ccw"}){const auto c=compile(topology);
        Require(!EffectCardHullNotTriangles(static_cast<const uint8_t*>(c->GetBufferPointer()),c->GetBufferSize()),std::string("a triangle hull is carded: ")+topology);}
    for(const char* topology:{"line","point"}){const auto c=compile(topology);
        Require(EffectCardHullNotTriangles(static_cast<const uint8_t*>(c->GetBufferPointer()),c->GetBufferSize()),std::string("a hull without triangles is refused: ")+topology);}
    const unsigned char junk[16]{};Require(EffectCardHullNotTriangles(junk,sizeof(junk)),"an unreadable hull is refused");
    std::printf("effect cards: the hulls' output primitive (integer partitioning; the census' quad domain, an isoline for the line)\n");}

void Inverse(){
    // A view (a turn about y and a translation; the rows as the vertex stage's dp4 reads them) and a perspective projection.
    const float c=std::cos(0.6f),s=std::sin(0.6f);
    const float view[16]{c,0,-s,3, 0,1,0,-2, s,0,c,5, 0,0,0,1};
    const float n=0.1f,f=500.f,t=1.f/std::tan(0.5f);
    const float projection[16]{t/1.777f,0,0,0, 0,t,0,0, 0,0,f/(f-n),-n*f/(f-n), 0,0,1,0};
    std::array<float,16> rows{};Require(EffectCardInverse(view,projection,rows),"the inverse");
    const float world[4]{1.5f,-0.25f,7,1};float clip[4]{},eye[4]{},back[4]{};
    for(int r=0;r<4;++r)for(int k=0;k<4;++k)eye[r]+=view[4*r+k]*world[k];
    for(int r=0;r<4;++r)for(int k=0;k<4;++k)clip[r]+=projection[4*r+k]*eye[k];
    for(int r=0;r<4;++r)for(int k=0;k<4;++k)back[r]+=rows[4*r+k]*clip[k];
    for(int i=0;i<3;++i)Require(Near(back[i]/back[3],world[i],1e-4f),"clip back to world");
    const float singular[16]{};Require(!EffectCardInverse(view,singular,rows),"a singular projection is refused");
    std::printf("effect cards: the clip-to-world inverse\n");}

// T5b: the VFX signatures' stream (declaration, stride, the pass programmes' signatures) and the geometry programmes' maxout.
void Streams(){
    const struct {const char* id;uint32_t stride;} strides[]{{"L24",148},{"L26",40},{"L27",108}};   // the census: L24 4x4+4+4x4+3x3 floats, L26 4+4+2, L27 4+3+4x5
    uint32_t vfx=0;
    for(size_t i=0;i<std::size(kEffectCardSignatures);++i){EffectCardStream stream;const bool made=EffectCardStreamOf(int(i),stream);
        Require(made==kEffectCardSignatures[i].vfx,std::string(kEffectCardSignatures[i].id)+": a stream for the VFX signatures alone");
        if(!made)continue;++vfx;
        const auto* expected=std::find_if(std::begin(strides),std::end(strides),[&](const auto& x){return std::strcmp(x.id,kEffectCardSignatures[i].id)==0;});
        Require(expected!=std::end(strides) && stream.stride==expected->stride,std::string(kEffectCardSignatures[i].id)+": its stride");
        Require(stream.entries.size()==kEffectCardSignatures[i].count && stream.elements.size()==kEffectCardSignatures[i].count,"an entry and an element a signature element");
        const auto* pass=std::find_if(std::begin(kPasses),std::end(kPasses),[&](const Programme& p){return std::strcmp(p.id,kEffectCardSignatures[i].id)==0;});
        Require(pass!=std::end(kPasses),std::string(kEffectCardSignatures[i].id)+": its pass programme");
        // pass_<Lxx>'s output: the census signature (the card's geometry programme reads it as the VFX programme's); its input: CARDV<n>
        // in order, each at its element's width and type, as the input layout gives them.
        std::vector<EffectCardSignatureElement> in,out;
        Require(EffectCardReadSignature(pass->bytes,pass->size,true,out) && EffectCardMatch(out)==int(i),std::string(pass->id)+": its output is not the census'");
        Require(EffectCardReadSignature(pass->bytes,pass->size,false,in) && in.size()==stream.elements.size(),std::string(pass->id)+": its input");
        for(size_t n=0;n<in.size();++n){const auto& e=kEffectCardSignatures[i].elements[n];
            Require(_stricmp(in[n].name.c_str(),"CARDV")==0 && in[n].index==n && in[n].mask==e.mask && in[n].component==e.component,std::string(pass->id)+": its input element "+std::to_string(n));
            Require(_stricmp(stream.entries[n].SemanticName,e.name)==0 && stream.entries[n].SemanticIndex==e.index && stream.entries[n].StartComponent==0 &&
                stream.entries[n].ComponentCount==uint32_t(std::popcount(unsigned(e.mask))),std::string(pass->id)+": its declaration's entry "+std::to_string(n));}}
    Require(vfx==3,"three VFX signatures");
    EffectCardStream none;Require(!EffectCardStreamOf(-1,none) && !EffectCardStreamOf(int(std::size(kEffectCardSignatures)),none),"a signature out of range is refused");
    // The maximum output count: our card programmes declare 3; a compiled programme of 40 (GS_VFX_Spark's) and one with an immediate constant buffer before it.
    for(const auto& p:kProgrammes)Require(EffectCardGsMaxOut(p.bytes,p.size)==3,std::string(p.id)+": its maxout");
    const auto compile=[](const char* text){Microsoft::WRL::ComPtr<ID3DBlob> code,errors;
        if(FAILED(D3DCompile(text,std::strlen(text),"gs",nullptr,nullptr,"main","gs_5_0",0,0,&code,&errors)))throw std::runtime_error(std::string("a test geometry programme: ")+(errors?static_cast<const char*>(errors->GetBufferPointer()):"no message"));
        return code;};
    const auto forty=compile("struct V{float4 p:SV_Position;};[maxvertexcount(40)] void main(point V v[1],inout TriangleStream<V> s){for(int i=0;i<40;++i){V o=v[0];o.p.x+=i;s.Append(o);}}");
    Require(EffectCardGsMaxOut(static_cast<const uint8_t*>(forty->GetBufferPointer()),forty->GetBufferSize())==40,"a maxout of 40");
    const auto table=compile("static const float k[5]={1,2,3,4,5};struct V{float4 p:SV_Position;};[maxvertexcount(8)] void main(point V v[1],uint id:SV_PrimitiveID,inout TriangleStream<V> s){"
        "for(int i=0;i<8;++i){V o=v[0];o.p.x+=k[(id+i)%5];s.Append(o);}}");
    Require(EffectCardGsMaxOut(static_cast<const uint8_t*>(table->GetBufferPointer()),table->GetBufferSize())==8,"a maxout after an immediate constant buffer");
    const unsigned char junk[16]{};Require(EffectCardGsMaxOut(junk,sizeof(junk))==0,"an unreadable programme gives 0");
    std::printf("effect cards: %u VFX streams (declarations, strides, pass programmes), the geometry programmes' maxout\n",vfx);}

// T5b: the world position from clip x, y and w (the VFX programmes' z their own), in front of the eye and behind it.
void InverseXyw(){
    const float c=std::cos(0.6f),s=std::sin(0.6f);
    const float view[16]{c,0,-s,3, 0,1,0,-2, s,0,c,5, 0,0,0,1};
    const float n=0.1f,f=500.f,t=1.f/std::tan(0.5f);
    // A jittered perspective (its step review's L5): the offsets in the third column (x and y shifted by a multiple of w; larger than
    // a sub-pixel jitter, about ten pixels at 1080p, the inverse exact for any).
    const float projection[16]{t/1.777f,0,0.01f,0, 0,t,-0.02f,0, 0,0,f/(f-n),-n*f/(f-n), 0,0,1,0};
    float vp[16]{};for(int r=0;r<4;++r)for(int col=0;col<4;++col)for(int k=0;k<4;++k)vp[4*r+col]+=projection[4*r+k]*view[4*k+col];
    std::array<float,16> rows{};Require(EffectCardInverseXyw(vp,rows),"the x, y, w inverse");
    for(const auto& world:{std::array<float,4>{1.5f,-0.25f,7,1},std::array<float,4>{-2,0.5f,-9,1}}){   // the second behind the eye
        float clip[4]{};for(int r=0;r<4;++r)for(int k=0;k<4;++k)clip[r]+=vp[4*r+k]*world[k];
        const float q[4]{clip[0],clip[1],1,clip[3]};float back[4]{};   // the card programme's (x, y, 1, w); z replaced as the VFX programme's
        for(int r=0;r<4;++r)for(int k=0;k<4;++k)back[r]+=rows[4*r+k]*q[k];
        Require(Near(back[3],1,1e-6f),"its fourth row gives 1");
        for(int i=0;i<3;++i)Require(Near(back[i],world[i],1e-4f),"x, y, w back to world, w "+std::to_string(clip[3]));}
    const float flat[16]{1,0,0,0, 0,1,0,0, 0,0,0,1, 0,0,0,1};Require(!EffectCardInverseXyw(flat,rows),"an orthographic view-projection (no w row) is refused");
    std::printf("effect cards: the clip x, y, w inverse (in front of the eye and behind it)\n");}

// T5b: the columns from the classes' demand.
void Columns(){
    const auto check=[](const EffectCardLayout& l,const char* what){uint32_t left=0;
        for(int k=0;k<4;++k){const uint32_t at=l[k]&0xFFu,width=l[k]>>8&0xFFu;Require(at==left && width>=1,std::string(what)+": the columns side by side, one unit at least");left+=width;}
        Require(left==kEffectCardColumnUnits,std::string(what)+": the atlas filled");};
    Require(EffectCardColumns({0,0,0,0})==kEffectCardDefaultLayout,"no demand: T5a's columns");
    for(int k=0;k<4;++k)Require(EffectCardRoom(kEffectCardDefaultLayout,k)==(1024u>>(3+k))*(2048u>>(3+k)),"T5a's rooms");
    check(kEffectCardDefaultLayout,"T5a's");
    const auto even=EffectCardColumns({4096,1024,256,64});check(even,"an even demand");   // the same area a class: 16 units each
    for(int k=0;k<4;++k)Require((even[k]>>8&0xFFu)==16,"an even area: even columns");
    const auto big=EffectCardColumns({100,10,5,2000});check(big,"a demand of large tiles");
    Require(EffectCardRoom(big,3)>=2000 || (big[3]>>8&0xFFu)>=60,"the large tiles' column widened");
    const auto one=EffectCardColumns({0,0,0,1});check(one,"a single class asked");
    Require((one[3]>>8&0xFFu)==61,"a single class: every unit but the others' one");
    // First choices: a class's counter less the triangles the class above sent down when full.
    const auto first=EffectCardFirstChoice({100,50,600,10},kEffectCardDefaultLayout);   // 32: room 2048, nothing sent; 64: 512, nothing
    Require(first[0]==100 && first[1]==50 && first[2]==600 && first[3]==10,"nothing sent down");
    const auto sent=EffectCardFirstChoice({300,8292,900,600},kEffectCardDefaultLayout);   // 64 past 512 by 88 into 32; 16 past 8192 by 100 into 8
    Require(sent[3]==600 && sent[2]==812 && sent[1]==8292 && sent[0]==200,"the overflow taken from the class below");
    // The columns kept (the final review's M1): a demand the current columns hold, or a small change of an oversubscribed one, keeps
    // them; a demand they leave much more of unplaced moves them.
    Require(EffectCardUnplaced({100,50,600,10},kEffectCardDefaultLayout)==0,"T5a's columns hold a small demand");
    Require(EffectCardUnplaced({0,0,0,600},kEffectCardDefaultLayout)==88.0*64*64,"the large tiles past their room");
    Require(EffectCardNextColumns({100,50,600,10},kEffectCardDefaultLayout)==kEffectCardDefaultLayout,"a demand held: the columns kept");
    const auto heavy=EffectCardColumns({40000,9000,2500,700});
    Require(EffectCardNextColumns({41000,8800,2550,690},heavy)==heavy,"a small change of an oversubscribed demand: the columns kept");
    Require(EffectCardNextColumns({0,0,0,2000},kEffectCardDefaultLayout)!=kEffectCardDefaultLayout,"a demand far past the columns: moved");
    Require(EffectCardNextColumns({0,0,0,0},heavy)==heavy,"no demand: kept");
    // The margin itself (its step reviews' M1 and M2): d large tiles past a room of 512 move the columns once d - 512 > 0.05 d, d > 538.9:
    // 538 kept (needs a margin of 26/538 or more), 539 moved (needs one under 27/539). A NaN, an infinite and a negative demand beside
    // either give the same columns as without it. With a filter taken out: EffectCardColumns' is caught by the NaN and the negative
    // moved cases (such a total gives T5a's columns), EffectCardUnplaced's by the infinite moved case, EffectCardNextColumns' total by
    // the NaN and infinite moved cases and the negative kept case; the NaN rests on std::max(0.0, x)'s argument order as much as on
    // std::isfinite.
    const float inf=std::numeric_limits<float>::infinity(),nan=std::numeric_limits<float>::quiet_NaN();
    const auto moved=EffectCardNextColumns({0,0,0,539},kEffectCardDefaultLayout);
    Require(EffectCardNextColumns({0,0,0,538},kEffectCardDefaultLayout)==kEffectCardDefaultLayout,"just under the margin: kept");
    Require(moved!=kEffectCardDefaultLayout,"just over the margin: moved");
    Require(EffectCardNextColumns({nan,0,0,539},kEffectCardDefaultLayout)==moved,"a NaN demand counts as none");
    Require(EffectCardNextColumns({inf,0,0,539},kEffectCardDefaultLayout)==moved,"an infinite demand counts as none");
    Require(EffectCardNextColumns({-1e6f,0,0,539},kEffectCardDefaultLayout)==moved,"a negative demand counts as none (moved)");
    Require(EffectCardNextColumns({-1e6f,0,0,538},kEffectCardDefaultLayout)==kEffectCardDefaultLayout,"a negative demand counts as none (kept)");
    Require(EffectCardNextColumns({nan,0,0,538},kEffectCardDefaultLayout)==kEffectCardDefaultLayout,"a NaN demand counts as none (kept)");
    Require(EffectCardNextColumns({inf,0,0,538},kEffectCardDefaultLayout)==kEffectCardDefaultLayout,"an infinite demand counts as none (kept)");
    // A demand past the atlas: the margin the atlas' share, not the demand's (M1): 672 more large tiles placed is a move.
    const EffectCardLayout wide{EffectCardColumn(0,8),EffectCardColumn(8,8),EffectCardColumn(16,8),EffectCardColumn(24,40)};
    Require(EffectCardNextColumns({0,0,0,16384},wide)!=wide,"the large tiles at capacity: moved");
    std::printf("effect cards: the atlas' columns from the demand\n");}
}

// T5b (the fixes' reviews: H1, M1, L1, L4): the particles' regions' history. Two draws of one key, one full under its own estimate and
// one not: the key forgotten (its next draw the worst case); a region the ring cut, full: no reset; the decay; the sweep.
void StreamUpdate(){
    std::unordered_map<uint64_t,EffectCardSeen> seen;uint64_t vertices=0;
    seen[7]={500,10};seen[9]={3200,10};
    // key 7: A full under its estimate (bytes == asked < worst), B with few; key 9: full but cut by the ring (bytes < asked).
    const std::vector<EffectCardStreamRead> frame{{7,3000,3000,30000,10,3000},{7,3000,3000,30000,10,300},{9,1200,6000,30000,10,1200}};
    uint64_t cut=9;Require(EffectCardStreamUpdate(frame,seen,11,vertices,&cut)==2,"two regions found full");
    Require(cut==1,"one of them the ring cut (key 9), the other full under its own estimate (key 7)");
    Require(vertices==300+30+120,"the vertices streamed");
    Require(!seen.contains(7),"a key with one region full under its own estimate is forgotten, whatever its other draws streamed");
    Require(seen.contains(9) && seen[9].most==3200-3200/32 && seen[9].read==11,"a region the ring cut asks no reset: its key decays");
    const std::vector<EffectCardStreamRead> next{{9,6000,6000,30000,10,2400}};   // 80 triangles
    EffectCardStreamUpdate(next,seen,12,vertices);
    Require(seen[9].most==3100-3100/32,"the most decays by 1/32 a frame read, a smaller frame below it");
    const std::vector<EffectCardStreamRead> big{{9,6000,6000,30000,10,5100}};   // 170 triangles, not full
    EffectCardStreamUpdate(big,seen,13,vertices);Require(seen[9].most==std::max<uint64_t>(170,3004-3004/32),"the decay kept above a smaller frame");
    const std::vector<EffectCardStreamRead> huge{{9,600000,600000,3000000,10,120000}};   // 4000 triangles, not full
    EffectCardStreamUpdate(huge,seen,14,vertices);Require(seen[9].most==4000,"a frame above the decayed most raises it");
    seen[5]={100,0};EffectCardStreamUpdate({},seen,256,vertices);Require(seen.contains(5),"a key read 256 frames ago is kept");
    const std::vector<EffectCardStreamRead> late{{9,6000,6000,30000,10,300}};EffectCardStreamUpdate(late,seen,300,vertices);
    EffectCardStreamUpdate({},seen,320,vertices);Require(!seen.contains(5) && seen.contains(9),"a key not read for more than 256 frames is swept (every 64), one read lately kept");
    std::printf("effect cards: the particles' regions' history (a key full under its estimate forgotten, a ring cut kept, the decay, the sweep)\n");}

int main(){
    try{Signatures();Code();Composition();Hulls();Inverse();Streams();InverseXyw();Columns();StreamUpdate();Stacks();std::printf("effect_cards_test: PASS\n");return 0;}
    catch(const std::exception& e){std::printf("effect_cards_test: FAIL: %s\n",e.what());return 1;}
}
