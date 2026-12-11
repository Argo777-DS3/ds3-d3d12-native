// I-0149 T5 (DESIGN §6.1): see effect_cards.h.
#include "effect_cards.h"
#include "effect_card_table.h"
#include "effect_stage.h"
#include "backend.h"            // the pipeline cache
#include "raytracing_base.h"    // the bindless heap
#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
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
#include "effect_card_args_cs.dxbc.h"

namespace ds3native {
// The far depth's texel in the template, after the card buffer's image: a placed footprint's offset is a multiple of 512
// (D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT; the step review's H1).
constexpr uint64_t kFarTexelOffset=(uint64_t(kEffectCardBufferBytes)+D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT-1)/D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT*D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT;
static_assert(kFarTexelOffset%D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT==0 && kFarTexelOffset>=kEffectCardBufferBytes);
static_assert(EffectCards::kSlots==max_frame_slots);   // the readbacks one a frame slot
// T5b: the stream cells' zeros in the template, after the far depth's texel; the readback: the header at 0, the cells at 1024.
constexpr uint64_t kCellsTemplateOffset=kFarTexelOffset+256;
constexpr uint32_t kCellsBytes=kEffectCardStreamDraws*kEffectCardStreamCell,kReadbackCells=1024,kReadbackBytes=kReadbackCells+kCellsBytes;
static_assert(kCellsTemplateOffset%256==0 && kCellsBytes<=1024);
namespace {
using Microsoft::WRL::ComPtr;
// The geometry programmes, in kEffectCardSignatures' order (Build-GameBootstrap.ps1 compiles effect_card_gs.hlsl's entries).
struct CardProgramme {const void* bytes;size_t size;};
#define CARD_GS(id) CardProgramme{effect_card_gs_##id##_dxbc,sizeof(effect_card_gs_##id##_dxbc)}
const CardProgramme kProgrammes[]{CARD_GS(L01),CARD_GS(L02),CARD_GS(L03),CARD_GS(L04),CARD_GS(L05),CARD_GS(L06),CARD_GS(L07),CARD_GS(L08),
    CARD_GS(L09),CARD_GS(L10),CARD_GS(L11),CARD_GS(L12),CARD_GS(L13),CARD_GS(L14),CARD_GS(L15),CARD_GS(L16),CARD_GS(L21),CARD_GS(L22),
    CARD_GS(L23),CARD_GS(L25),CARD_GS(L24),CARD_GS(L26),CARD_GS(L27)};
#undef CARD_GS
static_assert(std::size(kProgrammes)==std::size(kEffectCardSignatures));
// T5b: the VFX signatures' pass_<Lxx> (their streamed vertices read back), in the same order; none for a classic signature.
#define CARD_VS(id) CardProgramme{effect_card_vs_##id##_dxbc,sizeof(effect_card_vs_##id##_dxbc)}
constexpr CardProgramme kNone{nullptr,0};
const CardProgramme kPassProgrammes[]{kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,kNone,
    CARD_VS(L24),CARD_VS(L26),CARD_VS(L27)};
#undef CARD_VS
static_assert(std::size(kPassProgrammes)==std::size(kEffectCardSignatures));

constexpr uint32_t FourCC(const char (&c)[5]) noexcept {return uint32_t(uint8_t(c[0]))|uint32_t(uint8_t(c[1]))<<8|uint32_t(uint8_t(c[2]))<<16|uint32_t(uint8_t(c[3]))<<24;}
bool Word(const uint8_t* base,size_t size,size_t at,uint32_t& value) noexcept {if(!base || at>size || size-at<4)return false;std::memcpy(&value,base+at,4);return true;}
// The first chunk whose code is one of `codes`: its code, its data's offset and length.
bool Chunk(const uint8_t* base,size_t size,std::initializer_list<uint32_t> codes,uint32_t& code,size_t& data,uint32_t& length) noexcept {
    uint32_t magic{},chunks{};
    if(!Word(base,size,0,magic) || magic!=FourCC("DXBC") || !Word(base,size,28,chunks) || chunks>256)return false;
    for(uint32_t i=0;i<chunks;++i){uint32_t offset{};
        if(!Word(base,size,32+4*size_t(i),offset) || !Word(base,size,offset,code) || !Word(base,size,size_t(offset)+4,length))return false;
        if(std::find(codes.begin(),codes.end(),code)==codes.end())continue;
        data=size_t(offset)+8;return data<=size && length<=size-data;}
    return false;
}
D3D12_HEAP_PROPERTIES HeapOf(D3D12_HEAP_TYPE type) noexcept {D3D12_HEAP_PROPERTIES h{};h.Type=type;return h;}
D3D12_RESOURCE_DESC BufferOf(uint64_t bytes,D3D12_RESOURCE_FLAGS flags) noexcept {
    D3D12_RESOURCE_DESC d{};d.Dimension=D3D12_RESOURCE_DIMENSION_BUFFER;d.Width=bytes;d.Height=1;d.DepthOrArraySize=1;d.MipLevels=1;
    d.SampleDesc.Count=1;d.Layout=D3D12_TEXTURE_LAYOUT_ROW_MAJOR;d.Flags=flags;return d;}
void Check(HRESULT hr,const char* what) {if(FAILED(hr))throw std::runtime_error(what);}
void Transition(ID3D12GraphicsCommandList* list,ID3D12Resource* resource,D3D12_RESOURCE_STATES& state,D3D12_RESOURCE_STATES after) {
    if(state==after)return;D3D12_RESOURCE_BARRIER b{};b.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;b.Transition={resource,D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,state,after};
    list->ResourceBarrier(1,&b);state=after;}
constexpr D3D12_RESOURCE_STATES kReadable=D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
uint64_t Align(uint64_t v,uint64_t a) noexcept {return (v+a-1)/a*a;}
D3D12_PRIMITIVE_TOPOLOGY_TYPE TypeOf(uint32_t topology) noexcept {
    if(topology>=D3D_PRIMITIVE_TOPOLOGY_1_CONTROL_POINT_PATCHLIST)return D3D12_PRIMITIVE_TOPOLOGY_TYPE_PATCH;
    if(topology==D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST || topology==D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP)return D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    return D3D12_PRIMITIVE_TOPOLOGY_TYPE_UNDEFINED;}   // points, lines, adjacency: not carded
}

bool EffectCardReadSignature(const uint8_t* base,size_t size,bool output,std::vector<EffectCardSignatureElement>& out) {
    out.clear();uint32_t code{},length{};size_t data{};
    const bool found=output?Chunk(base,size,{FourCC("OSGN"),FourCC("OSG5"),FourCC("OSG1")},code,data,length):Chunk(base,size,{FourCC("ISGN"),FourCC("ISG1")},code,data,length);
    if(!found)return false;
    const bool plain=code==FourCC("OSGN") || code==FourCC("ISGN");
    const size_t stride=plain?24:code==FourCC("OSG5")?28:32,lead=(plain || code==FourCC("ISG1"))?0:4;   // ISG1: no stream word, a precision word last
    const size_t row=code==FourCC("ISG1")?28:stride;
    uint32_t count{},first{};
    if(length<8 || !Word(base,size,data,count) || !Word(base,size,data+4,first) || first>length || count>(length-first)/row)return false;
    for(uint32_t e=0;e<count;++e){const size_t at=data+first+size_t(e)*row+lead;
        uint32_t name{},index{},system{},component{},reg{},masks{};
        if(!Word(base,size,at,name) || !Word(base,size,at+4,index) || !Word(base,size,at+8,system) || !Word(base,size,at+12,component) ||
           !Word(base,size,at+16,reg) || !Word(base,size,at+20,masks) || name>=length)return false;
        const char* text=reinterpret_cast<const char*>(base+data+name);const size_t room=length-name;
        const size_t n=strnlen(text,room);if(n==room)return false;
        out.push_back({std::string(text,n),index,reg,uint8_t(masks&0xFF),system,component});}
    return true;
}
int EffectCardMatch(const std::vector<EffectCardSignatureElement>& elements) noexcept {
    for(size_t s=0;s<std::size(kEffectCardSignatures);++s){const auto& sig=kEffectCardSignatures[s];
        if(sig.count!=elements.size())continue;
        bool same=true;
        for(uint32_t i=0;i<sig.count && same;++i){const auto& a=sig.elements[i];const auto& b=elements[i];
            same=_stricmp(a.name,b.name.c_str())==0 && a.index==b.index && a.reg==b.reg && a.mask==b.mask && a.system==b.system && a.component==b.component;}
        if(same)return int(s);}
    return -1;
}
bool EffectCardHullNotTriangles(const uint8_t* base,size_t size) noexcept {
    uint32_t code{},length{};size_t data{};
    if(!Chunk(base,size,{FourCC("SHEX"),FourCC("SHDR")},code,data,length) || length<8)return true;
    // The programme's tokens after its version and length: each declaration's length in bits 24 to 30 of its opcode token (0: the
    // extended forms this decoder does not walk, refused); dcl_tessellator_output_primitive is opcode 0x97 (0x96 the partitioning's:
    // checked on fxc's output, 2026-12-06), its primitive in bits 11 to 13 (1 point, 2 line, 3 triangle_cw, 4 triangle_ccw).
    const size_t end=data+length;size_t at=data+8;
    while(at+4<=end){uint32_t token{};if(!Word(base,size,at,token))return true;
        const uint32_t opcode=token&0x7FF,words=(token>>24)&0x7F;
        if(opcode==0x97)return ((token>>11)&7)<3;
        if(!words)return true;
        at+=size_t(words)*4;}
    return true;
}
bool EffectCardInverse(const float* view,const float* projection,std::array<float,16>& rows) noexcept {
    double m[4][4]{};
    for(int r=0;r<4;++r)for(int c=0;c<4;++c){double s=0;for(int k=0;k<4;++k)s+=double(projection[4*r+k])*double(view[4*k+c]);m[r][c]=s;}
    double a[4][8]{};for(int r=0;r<4;++r){for(int c=0;c<4;++c)a[r][c]=m[r][c];a[r][4+r]=1;}
    for(int c=0;c<4;++c){int p=c;for(int r=c+1;r<4;++r)if(std::abs(a[r][c])>std::abs(a[p][c]))p=r;
        if(!(std::abs(a[p][c])>1e-12))return false;
        if(p!=c)for(int k=0;k<8;++k)std::swap(a[p][k],a[c][k]);
        const double d=a[c][c];for(int k=0;k<8;++k)a[c][k]/=d;
        for(int r=0;r<4;++r)if(r!=c){const double f=a[r][c];for(int k=0;k<8;++k)a[r][k]-=f*a[c][k];}}
    for(int r=0;r<4;++r)for(int c=0;c<4;++c){const double v=a[r][4+c];if(!std::isfinite(v))return false;rows[4*r+c]=float(v);}
    return true;
}
uint64_t EffectCardStreamUpdate(const std::vector<EffectCardStreamRead>& regions,std::unordered_map<uint64_t,EffectCardSeen>& seen,uint64_t read,uint64_t& vertices,uint64_t* cut) {
    struct Frame {uint64_t most{};bool full{};};std::unordered_map<uint64_t,Frame> keys;uint64_t full=0;vertices=0;if(cut)*cut=0;
    for(const auto& r:regions){if(!r.stride)continue;const uint64_t got=std::min<uint64_t>(r.filled,r.bytes)/r.stride;vertices+=got;
        auto& k=keys[r.key];k.most=std::max(k.most,got/3);
        if(uint64_t(r.filled)+3ull*r.stride>r.bytes){++full;if(r.bytes==r.asked && r.asked<r.worst)k.full=true;else if(r.bytes<r.asked && cut)++*cut;}}
    for(const auto& [key,k]:keys){
        if(k.full){seen.erase(key);continue;}
        auto& s=seen[key];s.most=std::max(k.most,s.most-s.most/32);s.read=read;}
    if(read%64==0)std::erase_if(seen,[&](const auto& e){return e.second.read+256<read;});
    return full;
}
bool EffectCardInverseXyw(const float* vp,std::array<float,16>& rows) noexcept {
    // clip (x, y, w) = R p + t, R the rows 0, 1 and 3 of vp without their fourth column, t that column: p = R^-1 ((x, y, w) - t).
    const int from[3]{0,1,3};double m[3][3]{},t[3]{};
    for(int r=0;r<3;++r){for(int c=0;c<3;++c)m[r][c]=vp[4*from[r]+c];t[r]=vp[4*from[r]+3];}
    const double det=m[0][0]*(m[1][1]*m[2][2]-m[1][2]*m[2][1])-m[0][1]*(m[1][0]*m[2][2]-m[1][2]*m[2][0])+m[0][2]*(m[1][0]*m[2][1]-m[1][1]*m[2][0]);
    if(!(std::abs(det)>1e-18) || !std::isfinite(det))return false;
    double inv[3][3]{};
    for(int r=0;r<3;++r)for(int c=0;c<3;++c){   // the adjugate's transpose over the determinant
        const int r1=(c+1)%3,r2=(c+2)%3,c1=(r+1)%3,c2=(r+2)%3;inv[r][c]=(m[r1][c1]*m[r2][c2]-m[r1][c2]*m[r2][c1])/det;}
    for(int r=0;r<3;++r){const double shift=-(inv[r][0]*t[0]+inv[r][1]*t[1]+inv[r][2]*t[2]);
        const double row[4]{inv[r][0],inv[r][1],shift,inv[r][2]};   // over (x, y, 1, w)
        for(int c=0;c<4;++c){if(!std::isfinite(row[c]))return false;rows[4*r+c]=float(row[c]);}}
    rows[12]=0;rows[13]=0;rows[14]=1;rows[15]=0;
    return true;
}
uint32_t EffectCardGsMaxOut(const uint8_t* base,size_t size) noexcept {
    uint32_t code{},length{};size_t data{};
    if(!Chunk(base,size,{FourCC("SHEX"),FourCC("SHDR")},code,data,length) || length<8)return 0;
    // As EffectCardHullNotTriangles' walk: dcl_maxout is opcode 0x5E (D3D10_SB_OPCODE_DCL_MAX_OUTPUT_VERTEX_COUNT), its count the next
    // token; a custom-data block (opcode 0x35: dcl_immediateConstantBuffer) gives its length in tokens in the next token.
    const size_t end=data+length;size_t at=data+8;
    while(at+4<=end){uint32_t token{};if(!Word(base,size,at,token))return 0;
        const uint32_t opcode=token&0x7FF;uint32_t words=(token>>24)&0x7F;
        if(opcode==0x5E){uint32_t count{};return at+8<=end && Word(base,size,at+4,count)?count:0;}
        if(opcode==0x35 && !Word(base,size,at+4,words))return 0;
        if(!words)return 0;
        at+=size_t(words)*4;}
    return 0;
}
bool EffectCardStreamOf(int signature,EffectCardStream& out) {
    out={};
    if(signature<0 || size_t(signature)>=std::size(kEffectCardSignatures) || !kEffectCardSignatures[signature].vfx)return false;
    const auto& sig=kEffectCardSignatures[signature];uint32_t offset=0;
    for(uint32_t n=0;n<sig.count;++n){const auto& e=sig.elements[n];
        uint32_t count=0;while(count<4 && (e.mask>>count&1u))++count;
        if(!count || e.mask!=(1u<<count)-1u)return false;   // contiguous from x (the census' VFX masks: 15, 7 and 3)
        static constexpr DXGI_FORMAT kFloat[4]{DXGI_FORMAT_R32_FLOAT,DXGI_FORMAT_R32G32_FLOAT,DXGI_FORMAT_R32G32B32_FLOAT,DXGI_FORMAT_R32G32B32A32_FLOAT};
        static constexpr DXGI_FORMAT kUint[4]{DXGI_FORMAT_R32_UINT,DXGI_FORMAT_R32G32_UINT,DXGI_FORMAT_R32G32B32_UINT,DXGI_FORMAT_R32G32B32A32_UINT};
        static constexpr DXGI_FORMAT kSint[4]{DXGI_FORMAT_R32_SINT,DXGI_FORMAT_R32G32_SINT,DXGI_FORMAT_R32G32B32_SINT,DXGI_FORMAT_R32G32B32A32_SINT};
        const DXGI_FORMAT format=e.component==D3D_REGISTER_COMPONENT_UINT32?kUint[count-1]:e.component==D3D_REGISTER_COMPONENT_SINT32?kSint[count-1]:
            e.component==D3D_REGISTER_COMPONENT_FLOAT32?kFloat[count-1]:DXGI_FORMAT_UNKNOWN;
        if(format==DXGI_FORMAT_UNKNOWN)return false;
        out.entries.push_back({0,e.name,e.index,0,static_cast<BYTE>(count),0});
        out.elements.push_back({"CARDV",n,format,0,offset,D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,0});
        offset+=4*count;}
    out.stride=offset;return true;
}
std::array<float,4> EffectCardFirstChoice(const std::array<uint32_t,4>& asked,const EffectCardLayout& layout) noexcept {
    std::array<float,4> out{};
    for(int k=0;k<4;++k){const float sent=k<3?std::max(0.f,float(asked[k+1])-float(EffectCardRoom(layout,k+1))):0.f;
        out[k]=std::max(0.f,float(asked[k])-sent);}
    return out;
}
EffectCardLayout EffectCardColumns(const std::array<float,4>& demand) noexcept {
    std::array<double,4> need{};double total=0;
    for(int k=0;k<4;++k){const double size=double(8u<<k);need[k]=std::isfinite(demand[k])?std::max(0.0,double(demand[k]))*size*size:0.0;total+=need[k];}
    if(!(total>0))return kEffectCardDefaultLayout;
    std::array<uint32_t,4> units{};uint32_t given=0;int most=0;constexpr uint32_t spare=kEffectCardColumnUnits-4;
    for(int k=0;k<4;++k){units[k]=1+uint32_t(std::floor(double(spare)*need[k]/total));given+=units[k];if(need[k]>need[most])most=k;}
    units[most]+=kEffectCardColumnUnits-given;   // the units the rounding left
    EffectCardLayout out{};uint32_t left=0;
    for(int k=0;k<4;++k){out[k]=EffectCardColumn(left,units[k]);left+=units[k];}
    return out;
}
double EffectCardUnplaced(const std::array<float,4>& demand,const EffectCardLayout& layout) noexcept {
    double out=0;
    for(int k=0;k<4;++k){const double size=double(8u<<k),asked=std::isfinite(demand[k])?std::max(0.0,double(demand[k])):0.0;
        out+=std::max(0.0,asked-double(EffectCardRoom(layout,k)))*size*size;}
    return out;
}
EffectCardLayout EffectCardNextColumns(const std::array<float,4>& demand,const EffectCardLayout& current) noexcept {
    const auto next=EffectCardColumns(demand);if(next==current)return current;
    double total=0;for(int k=0;k<4;++k){const double size=double(8u<<k);total+=(std::isfinite(demand[k])?std::max(0.0,double(demand[k])):0.0)*size*size;}
    const double atlas=double(kEffectCardAtlasWidth)*double(kEffectCardAtlasHeight);
    return EffectCardUnplaced(demand,current)>EffectCardUnplaced(demand,next)+kEffectCardColumnsMargin*std::min(total,atlas)?next:current;
}
namespace {
// A blend factor as f0 + f1 d over the destination d (its alpha taken as 1); the blend factor (never set by the effects) D3D12's 1.
struct Factor {float f0,f1;};
Factor FactorOf(uint32_t f,float s,float a) noexcept {
    switch(f){case D3D12_BLEND_ZERO:return {0,0};case D3D12_BLEND_ONE:return {1,0};case D3D12_BLEND_SRC_COLOR:return {s,0};case D3D12_BLEND_INV_SRC_COLOR:return {1-s,0};
        case D3D12_BLEND_SRC_ALPHA:return {a,0};case D3D12_BLEND_INV_SRC_ALPHA:return {1-a,0};case D3D12_BLEND_DEST_ALPHA:return {1,0};case D3D12_BLEND_INV_DEST_ALPHA:return {0,0};
        case D3D12_BLEND_DEST_COLOR:return {0,1};case D3D12_BLEND_INV_DEST_COLOR:return {1,-1};case D3D12_BLEND_SRC_ALPHA_SAT:return {0,0};   // min(a, 1 - 1)
        default:return {1,0};}}
// One blend's 13 bits (EffectCardBlendBits) as a + b d: false for an operation outside the bank's.
bool BlendAffine(uint32_t bits,float s,float a,float& out_a,float& out_b) noexcept {
    const Factor f=FactorOf(bits&31u,s,a),g=FactorOf(bits>>5&31u,s,a);   // g's own f1 dropped (no destination factor DEST_COLOR in the bank)
    switch(bits>>10&7u){
        case D3D12_BLEND_OP_ADD:out_a=s*f.f0;out_b=s*f.f1+g.f0;return true;
        case D3D12_BLEND_OP_SUBTRACT:out_a=s*f.f0;out_b=s*f.f1-g.f0;return true;
        case D3D12_BLEND_OP_REV_SUBTRACT:out_a=-s*f.f0;out_b=g.f0-s*f.f1;return true;
        default:return false;}}
}
void EffectCardsCompose(const std::vector<EffectCardMet>& met,float& E,float& T,uint32_t* evicted_new,uint32_t* evicted_kept) noexcept {
    const auto apply=[](const EffectCardMet& c,float& e,float& t,float& le,float& la){
        if(c.layer){le=c.map.a+c.map.p*le;la=c.map.u+c.map.q*la;}else{e=c.map.a+c.map.p*e;t=c.map.u+c.map.q*t;}};
    std::array<EffectCardMet,kEffectCardNearest> kept{};uint32_t count=0;
    float fold_e=0,fold_t=1,fold_le=0,fold_la=1;
    for(const auto& c:met){
        EffectCardMet out=c;const bool evicted=count==kEffectCardNearest;
        if(count<kEffectCardNearest || c.t<kept[kEffectCardNearest-1].t){
            if(count==kEffectCardNearest){out=kept[count-1];if(evicted_kept)++*evicted_kept;}else ++count;
            uint32_t i=count-1;
            for(;i>0 && kept[i-1].t>c.t;--i)kept[i]=kept[i-1];
            kept[i]=c;}
        else if(evicted_new)++*evicted_new;
        if(evicted)apply(out,fold_e,fold_t,fold_le,fold_la);}
    float le=fold_le,la=fold_la;E=fold_e;T=fold_t;
    for(int i=int(count)-1;i>=0;--i)apply(kept[i],E,T,le,la);
    E=le+la*E;T=la*T;}

bool EffectCardAffine(uint32_t code,uint32_t flags,float s,float a,EffectCardMap& m) noexcept {
    m={};
    if((flags&kEffectCardFlagCoverage) && !(a>=0.5f))return false;   // alpha to coverage at one sample: the texel not covered
    float ca{},cb{};if(!BlendAffine(code&0x1FFFu,s,a,ca,cb))return false;
    if(flags&kEffectCardFlagLayer){float ta{},tb{};if(!BlendAffine(code>>13&0x1FFFu,a,a,ta,tb))return false;m={ca,cb,ta,tb};}
    else m={ca,cb,0.f,cb};
    constexpr float e=1e-4f;
    return !(std::abs(m.a)<e && std::abs(m.p-1)<e && std::abs(m.u)<e && std::abs(m.q-1)<e);
}

size_t EffectCards::KeyHash::operator()(const Key& k) const noexcept {
    uint64_t h=0xCBF29CE484222325ull;const auto mix=[&](uint64_t v){h=(h^v)*0x100000001B3ull;h^=h>>29;};
    for(const uint64_t v:{k.vs,k.hs,k.ds,k.ps,k.layout,uint64_t(k.topology_type),uint64_t(k.signature)})mix(v);return size_t(h);}

bool EffectCards::Prepare(ID3D12Device5* device,BindlessHeap& heap,uint64_t completed) {
    if(ready_ || failed_)return ready_;
    try{
        const auto def=HeapOf(D3D12_HEAP_TYPE_DEFAULT),up=HeapOf(D3D12_HEAP_TYPE_UPLOAD);
        // The atlas.
        D3D12_RESOURCE_DESC a{};a.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;a.Width=kEffectCardAtlasWidth;a.Height=kEffectCardAtlasHeight;a.DepthOrArraySize=1;a.MipLevels=1;
        a.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;a.SampleDesc.Count=1;a.Flags=D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;
        Check(device->CreateCommittedResource(&def,D3D12_HEAP_FLAG_NONE,&a,D3D12_RESOURCE_STATE_RENDER_TARGET,nullptr,IID_PPV_ARGS(&atlas_)),"card atlas");atlas_state_=D3D12_RESOURCE_STATE_RENDER_TARGET;
        // The card buffer, and its template (counters zero, positions NaN, records zero) copied over it each frame.
        const auto b=BufferOf(kEffectCardBufferBytes,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        Check(device->CreateCommittedResource(&def,D3D12_HEAP_FLAG_NONE,&b,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&buffer_)),"card buffer");buffer_state_=D3D12_RESOURCE_STATE_COMMON;
        const auto t=BufferOf(kCellsTemplateOffset+kCellsBytes,D3D12_RESOURCE_FLAG_NONE);   // T5b: the stream cells' zeros last
        Check(device->CreateCommittedResource(&up,D3D12_HEAP_FLAG_NONE,&t,D3D12_RESOURCE_STATE_GENERIC_READ,nullptr,IID_PPV_ARGS(&template_)),"card template");
        {uint8_t* p{};const D3D12_RANGE none{};Check(template_->Map(0,&none,reinterpret_cast<void**>(&p)),"card template map");
            std::memset(p,0,size_t(t.Width));const uint32_t nan=0x7FC00000u;
            for(uint32_t i=0;i<kEffectCardCapacity*9;++i)std::memcpy(p+kEffectCardPositions+4*size_t(i),&nan,4);
            const float one=1.f;std::memcpy(p+kFarTexelOffset,&one,4);   // the far depth's texel, copied once
            template_->Unmap(0,nullptr);}
        // The far depth: 1x1 R32_FLOAT holding 1.0 (the depth's clear: the soft programmes' fade reads it as nothing in front).
        D3D12_RESOURCE_DESC f=a;f.Width=1;f.Height=1;f.Format=DXGI_FORMAT_R32_FLOAT;f.Flags=D3D12_RESOURCE_FLAG_NONE;
        Check(device->CreateCommittedResource(&def,D3D12_HEAP_FLAG_NONE,&f,D3D12_RESOURCE_STATE_COPY_DEST,nullptr,IID_PPV_ARGS(&far_)),"card far depth");
        // The structures: the bottom level over the capacity, the top level over one instance; their scratch.
        D3D12_RAYTRACING_GEOMETRY_DESC geometry{};geometry.Type=D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES;geometry.Flags=D3D12_RAYTRACING_GEOMETRY_FLAG_NO_DUPLICATE_ANYHIT_INVOCATION;
        geometry.Triangles.VertexFormat=DXGI_FORMAT_R32G32B32_FLOAT;geometry.Triangles.VertexCount=kEffectCardCapacity*3;geometry.Triangles.VertexBuffer={buffer_->GetGPUVirtualAddress()+kEffectCardPositions,12};
        D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS bottom{D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL,D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_BUILD,1,D3D12_ELEMENTS_LAYOUT_ARRAY};
        bottom.pGeometryDescs=&geometry;
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO bs{};device->GetRaytracingAccelerationStructurePrebuildInfo(&bottom,&bs);
        D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS top{D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL,D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_BUILD,1,D3D12_ELEMENTS_LAYOUT_ARRAY};
        D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO ts{};device->GetRaytracingAccelerationStructurePrebuildInfo(&top,&ts);
        if(!bs.ResultDataMaxSizeInBytes || !ts.ResultDataMaxSizeInBytes)throw std::runtime_error("card structures' prebuild");
        const auto make=[&](ComPtr<ID3D12Resource>& r,uint64_t bytes,D3D12_RESOURCE_STATES state,const char* what){
            const auto d=BufferOf(Align(std::max<uint64_t>(bytes,256),256),D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
            Check(device->CreateCommittedResource(&def,D3D12_HEAP_FLAG_NONE,&d,state,nullptr,IID_PPV_ARGS(&r)),what);};
        make(bottom_,bs.ResultDataMaxSizeInBytes,D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE,"card bottom level");
        make(bottom_scratch_,bs.ScratchDataSizeInBytes,D3D12_RESOURCE_STATE_COMMON,"card bottom scratch");   // a buffer is created in COMMON (the debug layer refuses another state): promoted by the build
        make(top_,ts.ResultDataMaxSizeInBytes,D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE,"card top level");
        make(top_scratch_,ts.ScratchDataSizeInBytes,D3D12_RESOURCE_STATE_COMMON,"card top scratch");
        // The atlas' render-target view, the far depth's view (a CPU heap: the effect stage copies it into its tables).
        D3D12_DESCRIPTOR_HEAP_DESC rh{D3D12_DESCRIPTOR_HEAP_TYPE_RTV,1,D3D12_DESCRIPTOR_HEAP_FLAG_NONE,0};Check(device->CreateDescriptorHeap(&rh,IID_PPV_ARGS(&rtvs_)),"card rtv heap");
        atlas_rtv_=rtvs_->GetCPUDescriptorHandleForHeapStart();device->CreateRenderTargetView(atlas_.Get(),nullptr,atlas_rtv_);
        D3D12_DESCRIPTOR_HEAP_DESC vh{D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,1,D3D12_DESCRIPTOR_HEAP_FLAG_NONE,0};Check(device->CreateDescriptorHeap(&vh,IID_PPV_ARGS(&cpu_views_)),"card view heap");
        far_view_=cpu_views_->GetCPUDescriptorHandleForHeapStart();
        D3D12_SHADER_RESOURCE_VIEW_DESC fv{};fv.Format=DXGI_FORMAT_R32_FLOAT;fv.ViewDimension=D3D12_SRV_DIMENSION_TEXTURE2D;fv.Shader4ComponentMapping=D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;fv.Texture2D.MipLevels=1;
        device->CreateShaderResourceView(far_.Get(),&fv,far_view_);
        // The rays' bindless views: the top level, the atlas, the card buffer (raw).
        top_slot_=heap.Allocate(completed);atlas_slot_=heap.Allocate(completed);records_slot_=heap.Allocate(completed);
        if(top_slot_==UINT32_MAX || atlas_slot_==UINT32_MAX || records_slot_==UINT32_MAX)throw std::runtime_error("card bindless slots");
        D3D12_SHADER_RESOURCE_VIEW_DESC tv{};tv.ViewDimension=D3D12_SRV_DIMENSION_RAYTRACING_ACCELERATION_STRUCTURE;tv.Shader4ComponentMapping=D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
        tv.RaytracingAccelerationStructure.Location=top_->GetGPUVirtualAddress();device->CreateShaderResourceView(nullptr,&tv,heap.Cpu(top_slot_));
        D3D12_SHADER_RESOURCE_VIEW_DESC av{};av.Format=a.Format;av.ViewDimension=D3D12_SRV_DIMENSION_TEXTURE2D;av.Shader4ComponentMapping=D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;av.Texture2D.MipLevels=1;
        device->CreateShaderResourceView(atlas_.Get(),&av,heap.Cpu(atlas_slot_));
        D3D12_SHADER_RESOURCE_VIEW_DESC rv{};rv.Format=DXGI_FORMAT_R32_TYPELESS;rv.ViewDimension=D3D12_SRV_DIMENSION_BUFFER;rv.Shader4ComponentMapping=D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
        rv.Buffer.NumElements=kEffectCardBufferBytes/4;rv.Buffer.Flags=D3D12_BUFFER_SRV_FLAG_RAW;device->CreateShaderResourceView(buffer_.Get(),&rv,heap.Cpu(records_slot_));
        for(auto& r:readbacks_){const auto d=BufferOf(kReadbackBytes,D3D12_RESOURCE_FLAG_NONE);const auto rb=HeapOf(D3D12_HEAP_TYPE_READBACK);
            Check(device->CreateCommittedResource(&rb,D3D12_HEAP_FLAG_NONE,&d,D3D12_RESOURCE_STATE_COPY_DEST,nullptr,IID_PPV_ARGS(&r)),"card readback");}
        readback_written_.fill(false);slot_layouts_.fill(kEffectCardDefaultLayout);layout_=kEffectCardDefaultLayout;demand_={};
        ready_=true;}
    catch(const std::exception& e){stats_.last_failure=e.what();failed_=true;Close(&heap,completed);}
    // T5b: the stream ring, its cells and the draws' arguments (buffers: created in COMMON), the arguments' programme
    // (shaders/effect_card_args.hlsl: t0 the cells, u0 the arguments, b0 the strides and rooms, root views); a failure turns the
    // particles' cards off alone (StreamsReady), the classic draws' kept (its step review's M1: the 32 MB ring here, not with the atlas).
    if(ready_)try{
        const auto def=HeapOf(D3D12_HEAP_TYPE_DEFAULT);
        const auto ring=BufferOf(kEffectCardStreamBytes,D3D12_RESOURCE_FLAG_NONE),cells=BufferOf(kCellsBytes,D3D12_RESOURCE_FLAG_NONE),
            args=BufferOf(kCellsBytes,D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
        Check(device->CreateCommittedResource(&def,D3D12_HEAP_FLAG_NONE,&ring,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&ring_)),"card stream ring");
        Check(device->CreateCommittedResource(&def,D3D12_HEAP_FLAG_NONE,&cells,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&cells_)),"card stream cells");
        Check(device->CreateCommittedResource(&def,D3D12_HEAP_FLAG_NONE,&args,D3D12_RESOURCE_STATE_COMMON,nullptr,IID_PPV_ARGS(&args_)),"card stream arguments");
        D3D12_ROOT_PARAMETER p[3]{};
        p[0].ParameterType=D3D12_ROOT_PARAMETER_TYPE_SRV;p[1].ParameterType=D3D12_ROOT_PARAMETER_TYPE_UAV;p[2].ParameterType=D3D12_ROOT_PARAMETER_TYPE_CBV;
        for(auto& q:p){q.Descriptor.ShaderRegister=0;q.ShaderVisibility=D3D12_SHADER_VISIBILITY_ALL;}
        const D3D12_ROOT_SIGNATURE_DESC d{3,p,0,nullptr,D3D12_ROOT_SIGNATURE_FLAG_NONE};ComPtr<ID3DBlob> blob,error;
        Check(D3D12SerializeRootSignature(&d,D3D_ROOT_SIGNATURE_VERSION_1,&blob,&error),"card arguments root serialization");
        Check(Pipelines().Root(device,blob->GetBufferPointer(),blob->GetBufferSize(),args_root_.ReleaseAndGetAddressOf()),"card arguments root");
        D3D12_COMPUTE_PIPELINE_STATE_DESC c{};c.pRootSignature=args_root_.Get();c.CS={effect_card_args_cs_dxbc,sizeof(effect_card_args_cs_dxbc)};
        Check(Pipelines().Compute(device,c,args_pipeline_.ReleaseAndGetAddressOf()),"card arguments pipeline");}
    catch(const std::exception& e){args_pipeline_.Reset();args_root_.Reset();ring_.Reset();cells_.Reset();args_.Reset();stats_.streams_off=true;stats_.stream_failure=e.what();}
    return ready_;
}
void EffectCards::Begin(ID3D12GraphicsCommandList* list,uint64_t serial,const std::array<float,3>& eye,uint32_t slot) {
    if(!ready_ || slot>=kSlots)return;
    ++stats_.frames;slot_=slot;
    if(open_serial_!=serial)buffer_state_=D3D12_RESOURCE_STATE_COMMON;   // Open not run this frame: the buffer decayed (the step review's H2)
    // The header this slot's previous frame copied (complete: its slot is reused).
    if(readback_written_[slot]){void* p{};const D3D12_RANGE range{0,kReadbackBytes};
        if(SUCCEEDED(readbacks_[slot]->Map(0,&range,&p))){uint32_t h[6]{};std::memcpy(h,p,24);
            std::array<uint32_t,kCellsBytes/4> cells{};std::memcpy(cells.data(),static_cast<const uint8_t*>(p)+kReadbackCells,kCellsBytes);
            const D3D12_RANGE none{};readbacks_[slot]->Unmap(0,&none);
            ++stats_.read;stats_.triangles=std::min(h[4],kEffectCardCapacity);stats_.triangles_most=std::max(stats_.triangles_most,stats_.triangles);stats_.dropped+=h[5];
            // A class's counter keeps counting past its room (the GS then tries the next smaller): its tiles are at most its room (the
            // second review's low), under the columns that frame used (T5b).
            // class_asked the counter itself (the final review's M5: a class asked past its room, its triangles cut to a smaller tile).
            const auto& used=slot_layouts_[slot];const std::array<uint32_t,4> asked{h[0],h[1],h[2],h[3]};
            for(int k=0;k<4;++k){stats_.class_most[k]=std::max(stats_.class_most[k],std::min(h[k],EffectCardRoom(used,k)));stats_.class_asked[k]=std::max(stats_.class_asked[k],h[k]);}
            // T5b: the columns follow the demand (first choices, the most of the frames before decaying by 5 % a frame read).
            const auto first=EffectCardFirstChoice(asked,used);
            for(int k=0;k<4;++k)demand_[k]=std::max(first[k],demand_[k]*0.95f);
            // The particles' regions that frame: the vertices they streamed, the regions found full.
            uint64_t vertices=0;std::vector<EffectCardStreamRead> read;   // each key's history (EffectCardStreamUpdate, its test)
            for(size_t i=0;i<slot_streams_[slot].size() && i<kEffectCardStreamDraws;++i){const auto& r=slot_streams_[slot][i];
                read.push_back({r.key,r.bytes,r.asked,r.worst,r.stride,cells[i*kEffectCardStreamCell/4]});}
            uint64_t cut=0;stats_.regions_full+=EffectCardStreamUpdate(read,stream_seen_,stats_.read,vertices,&cut);stats_.regions_ring_cut+=cut;
            stats_.streamed_vertices=vertices;stats_.streamed_most=std::max(stats_.streamed_most,vertices);}
        readback_written_[slot]=false;}
    {const auto next=EffectCardNextColumns(demand_,layout_);if(next!=layout_){layout_=next;++stats_.layouts;}stats_.layout=layout_;slot_layouts_[slot]=layout_;}
    // T5b: the stream buffers decayed to COMMON at the end of the frame before (buffers); this frame's regions none yet.
    ring_state_=cells_state_=args_state_=D3D12_RESOURCE_STATE_COMMON;cells_zeroed_=false;streams_.clear();ring_used_=0;
    // The far depth's texel, the first frame (its state COPY_DEST until then).
    if(!far_copied_){D3D12_TEXTURE_COPY_LOCATION to{},from{};to.pResource=far_.Get();to.Type=D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
        from.pResource=template_.Get();from.Type=D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
        from.PlacedFootprint.Offset=kFarTexelOffset;from.PlacedFootprint.Footprint={DXGI_FORMAT_R32_FLOAT,1,1,1,256};
        list->CopyTextureRegion(&to,0,0,0,&from,nullptr);
        D3D12_RESOURCE_STATES s=D3D12_RESOURCE_STATE_COPY_DEST;Transition(list,far_.Get(),s,kReadable);far_copied_=true;}
    Transition(list,buffer_.Get(),buffer_state_,D3D12_RESOURCE_STATE_COPY_DEST);
    list->CopyBufferRegion(buffer_.Get(),0,template_.Get(),0,kEffectCardBufferBytes);
    Transition(list,buffer_.Get(),buffer_state_,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    Transition(list,atlas_.Get(),atlas_state_,D3D12_RESOURCE_STATE_RENDER_TARGET);
    begun_serial_=serial;eye_=eye;
}
int EffectCards::SignatureOf(const NativeEffectDraw& draw) {
    const auto& last=draw.ds.bytes?draw.ds:draw.vs;
    if(const auto found=signatures_.find(last.key);found!=signatures_.end())return found->second;
    std::vector<EffectCardSignatureElement> elements;int s=-1;
    if(last.bytes && EffectCardReadSignature(last.bytes->data(),last.bytes->size(),true,elements))s=EffectCardMatch(elements);
    // T5b's step review (M2): a VFX output signature is a particle draw's alone (its card programme reads x, y and w under the x-y-w
    // inverse); a classic draw ending on one (VS_VFX_OptStandardParticle, no GS) is refused, as before T5b.
    if(s>=0 && kEffectCardSignatures[s].vfx)s=-1;
    signatures_.emplace(last.key,s);return s;
}
bool EffectCards::Eligible(const NativeEffectDraw& draw) {
    if(!ready_ || begun_serial_==UINT64_MAX)return false;
    if(draw.op!=NativeEffectOp::Draw)return false;   // a copy, a clear, E07's particles: not a draw (not counted: the step review's low)
    if(draw.target){++stats_.refused_target;return false;}
    if(draw.gs.bytes){++stats_.refused_gs;return false;}
    for(const auto& t:draw.textures)if(t.kind==NativeEffectTextureKind::SceneCopy || t.kind==NativeEffectTextureKind::Target || t.kind==NativeEffectTextureKind::Object){
        ++stats_.refused_textures;return false;}
    if(TypeOf(draw.topology)==D3D12_PRIMITIVE_TOPOLOGY_TYPE_UNDEFINED || (draw.hs.bytes && !draw.ds.bytes)){++stats_.refused_lines;return false;}
    if(draw.hs.bytes){auto found=hulls_.find(draw.hs.key);
        if(found==hulls_.end())found=hulls_.emplace(draw.hs.key,EffectCardHullNotTriangles(draw.hs.bytes->data(),draw.hs.bytes->size())).first;
        if(found->second){++stats_.refused_lines;return false;}}
    D3D12_BLEND_DESC blend{};if(!NativeEffectBankBlend(draw.blend,blend) || !blend.RenderTarget[0].RenderTargetWriteMask){++stats_.refused_mask;return false;}
    if(SignatureOf(draw)<0){++stats_.refused_signature;return false;}
    return true;
}
ID3D12PipelineState* EffectCards::Pipeline(ID3D12Device* device,const NativeEffectDraw& draw,ID3D12RootSignature* root) {
    const int s=SignatureOf(draw);if(s<0 || !root || !draw.layout || !draw.vs.bytes || !draw.ps.bytes)return nullptr;
    const Key key{draw.vs.key,draw.hs.key,draw.ds.key,draw.ps.key,draw.layout->key,uint32_t(TypeOf(draw.topology)),uint32_t(s)};
    if(const auto found=pipelines_.find(key);found!=pipelines_.end())return found->second.Get();
    if(const auto failed=failed_pipelines_.find(key);failed!=failed_pipelines_.end())return nullptr;
    D3D12_GRAPHICS_PIPELINE_STATE_DESC d{};d.pRootSignature=root;
    d.VS={draw.vs.bytes->data(),draw.vs.bytes->size()};d.PS={draw.ps.bytes->data(),draw.ps.bytes->size()};
    if(draw.hs.bytes)d.HS={draw.hs.bytes->data(),draw.hs.bytes->size()};
    if(draw.ds.bytes)d.DS={draw.ds.bytes->data(),draw.ds.bytes->size()};
    d.GS={kProgrammes[s].bytes,kProgrammes[s].size};
    d.BlendState.RenderTarget[0].RenderTargetWriteMask=D3D12_COLOR_WRITE_ENABLE_ALL;   // blend off: the texel the PS writes
    d.SampleMask=UINT_MAX;
    d.RasterizerState.FillMode=D3D12_FILL_MODE_SOLID;d.RasterizerState.CullMode=D3D12_CULL_MODE_NONE;d.RasterizerState.DepthClipEnable=FALSE;
    d.DepthStencilState.DepthEnable=FALSE;d.DepthStencilState.StencilEnable=FALSE;
    std::vector<D3D12_INPUT_ELEMENT_DESC> elements;
    for(const auto& e:draw.layout->elements)elements.push_back({e.semantic.c_str(),e.index,e.format,0,e.offset,D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,0});
    d.InputLayout={elements.data(),static_cast<UINT>(elements.size())};
    d.PrimitiveTopologyType=TypeOf(draw.topology);
    d.NumRenderTargets=1;d.RTVFormats[0]=DXGI_FORMAT_R16G16B16A16_FLOAT;d.DSVFormat=DXGI_FORMAT_UNKNOWN;d.SampleDesc.Count=1;
    ComPtr<ID3D12PipelineState> pipeline;const HRESULT hr=Pipelines().Graphics(device,d,&pipeline);
    if(FAILED(hr)){char why[96]{};sprintf_s(why,"card pipeline 0x%08X",static_cast<unsigned>(hr));failed_pipelines_.emplace(key,why);stats_.last_failure=why;++stats_.pipeline_failures;return nullptr;}
    ++stats_.pipelines;auto* raw=pipeline.Get();pipelines_.emplace(key,std::move(pipeline));return raw;
}
bool EffectCards::Constants(const NativeEffectDraw& draw,const NativeEffectFrame& frame,bool layer,const std::array<float,2>& extent,std::array<uint32_t,kEffectCardRootConstants>& out) {
    // The last vertex stage's constant block (DSCommonBuffer when the draw's DS has one, else VSCommonBuffer: GXFfxtessellatePointSprite's
    // DS has none, its matrices in VS b0; the design review's M5): the view-projection at 0, the view at 64, the projection at 128,
    // four registers each.
    const auto& block=draw.ds.bytes && draw.constants[EffectDsB0].size>=192?draw.constants[EffectDsB0]:draw.constants[EffectVsB0];
    if(block.size<192 || uint64_t(block.offset)+192>frame.arena.size()){++stats_.refused_matrix;return false;}
    float vp[16]{},view[16]{},projection[16]{};const uint8_t* b=frame.arena.data()+block.offset;
    std::memcpy(vp,b,64);std::memcpy(view,b+64,64);std::memcpy(projection,b+128,64);
    // Another view's draw (an orthographic projection, or a view whose eye is not the frame's camera: the menus', a screen
    // programme's) is not carded: its triangles would be put in the world at the wrong place.
    if(std::abs(projection[15])>0.5f && std::abs(projection[14])<1e-6f){++stats_.refused_view;return false;}
    {float eye[3]{};for(int i=0;i<3;++i)eye[i]=-(view[i]*view[3]+view[4+i]*view[7]+view[8+i]*view[11]);   // -R^T t (the rows' rotation, orthonormal)
        const float dx=eye[0]-eye_[0],dy=eye[1]-eye_[1],dz=eye[2]-eye_[2],d=std::sqrt(dx*dx+dy*dy+dz*dz);
        if(!(d<=1.f)){++stats_.refused_view;if(std::isfinite(d))stats_.worst_eye=std::max(stats_.worst_eye,d);return false;}}
    std::array<float,16> rows{};if(!EffectCardInverse(view,projection,rows)){++stats_.refused_matrix;return false;}
    {float worst=0,scale=0;   // the journal's count: a view-projection that is not the product (the census' one outlier DS reads it)
        for(int r=0;r<4;++r)for(int c=0;c<4;++c){float s=0;for(int k=0;k<4;++k)s+=projection[4*r+k]*view[4*k+c];worst=std::max(worst,std::abs(s-vp[4*r+c]));scale=std::max(scale,std::abs(s));}
        if(worst>1e-3f*std::max(scale,1.f))++stats_.view_projection_differs;}
    D3D12_BLEND_DESC blend{};NativeEffectBankBlend(draw.blend,blend);const auto& rt=blend.RenderTarget[0];
    int32_t fog_mode=0;const auto& ps=draw.constants[EffectPsB0];
    if(ps.size>=448 && uint64_t(ps.offset)+448<=frame.arena.size())std::memcpy(&fog_mode,frame.arena.data()+ps.offset+444,4);   // PSCommonBuffer's g_ps_FogMultMode
    std::memcpy(out.data(),rows.data(),64);
    out[16]=EffectCardCode(rt);
    out[17]=(fog_mode>0?kEffectCardFlagFogAlpha:0u)|(layer?kEffectCardFlagLayer:0u)|(blend.AlphaToCoverageEnable?kEffectCardFlagCoverage:0u);
    std::memcpy(&out[18],extent.data(),8);
    std::memcpy(&out[20],layout_.data(),16);   // T5b: the columns
    return true;
}
// T5b (DESIGN §6.1 « T5b »): E07's GPU particles.
size_t EffectCards::StreamKeyHash::operator()(const StreamKey& k) const noexcept {
    uint64_t h=0xCBF29CE484222325ull;const auto mix=[&](uint64_t v){h=(h^v)*0x100000001B3ull;h^=h>>29;};
    for(const uint64_t v:{k.vs,k.gs,k.ps,uint64_t(k.signature),uint64_t(k.stream)})mix(v);return size_t(h);}
int EffectCards::GsSignatureOf(const NativeEffectDraw& draw) {
    if(!draw.gs.bytes)return -1;
    if(const auto found=gs_signatures_.find(draw.gs.key);found!=gs_signatures_.end())return found->second;
    std::vector<EffectCardSignatureElement> elements;int s=-1;
    if(EffectCardReadSignature(draw.gs.bytes->data(),draw.gs.bytes->size(),true,elements))s=EffectCardMatch(elements);
    if(s>=0 && !kEffectCardSignatures[s].vfx)s=-1;   // a classic signature out of a geometry programme: not one of the census' VFX outputs
    gs_signatures_.emplace(draw.gs.key,s);return s;
}
bool EffectCards::ParticleEligible(const NativeEffectDraw& draw) {
    if(!StreamsReady() || begun_serial_==UINT64_MAX || draw.op!=NativeEffectOp::DrawIndirect)return false;
    if(draw.target){++stats_.particle_refused_target;return false;}
    for(uint32_t i=0;i<4;++i){const auto kind=draw.textures[i].kind;   // the particle root's PS t0..t3
        if(kind==NativeEffectTextureKind::SceneCopy || kind==NativeEffectTextureKind::Target || kind==NativeEffectTextureKind::Object){++stats_.particle_refused_textures;return false;}}
    D3D12_BLEND_DESC blend{};if(!NativeEffectBankBlend(draw.blend,blend) || !blend.RenderTarget[0].RenderTargetWriteMask){++stats_.particle_refused_mask;return false;}
    if(!draw.vs.bytes || !draw.ps.bytes || GsSignatureOf(draw)<0){++stats_.particle_refused_signature;return false;}
    if(streams_.size()>=kEffectCardStreamDraws){++stats_.particle_refused_cap;return false;}
    return true;
}
ID3D12PipelineState* EffectCards::StreamPipeline(ID3D12Device* device,const NativeEffectDraw& draw,ID3D12RootSignature* root) {
    const int s=GsSignatureOf(draw);if(s<0 || !root || !draw.vs.bytes || !draw.gs.bytes)return nullptr;
    const StreamKey key{draw.vs.key,draw.gs.key,0,uint32_t(s),true};
    if(const auto found=stream_pipelines_.find(key);found!=stream_pipelines_.end())return found->second.Get();
    if(stream_failed_.contains(key))return nullptr;
    EffectCardStream stream;if(!EffectCardStreamOf(s,stream)){stream_failed_.emplace(key,true);return nullptr;}
    D3D12_GRAPHICS_PIPELINE_STATE_DESC d{};d.pRootSignature=root;
    d.VS={draw.vs.bytes->data(),draw.vs.bytes->size()};d.GS={draw.gs.bytes->data(),draw.gs.bytes->size()};
    // The geometry programme's stream 0 into slot 0, every element at its mask's width in order (the stride the signature's); nothing
    // rasterized (no pixel programme, no target).
    d.StreamOutput={stream.entries.data(),static_cast<UINT>(stream.entries.size()),&stream.stride,1,D3D12_SO_NO_RASTERIZED_STREAM};
    d.SampleMask=UINT_MAX;d.RasterizerState.FillMode=D3D12_FILL_MODE_SOLID;d.RasterizerState.CullMode=D3D12_CULL_MODE_NONE;d.RasterizerState.DepthClipEnable=TRUE;
    d.DepthStencilState.DepthEnable=FALSE;d.PrimitiveTopologyType=D3D12_PRIMITIVE_TOPOLOGY_TYPE_POINT;d.SampleDesc.Count=1;
    ComPtr<ID3D12PipelineState> pipeline;const HRESULT hr=Pipelines().Graphics(device,d,&pipeline);   // a stream-output description goes direct (backend.cpp's Encode)
    if(FAILED(hr)){char why[96]{};sprintf_s(why,"card stream pipeline 0x%08X",static_cast<unsigned>(hr));stream_failed_.emplace(key,true);stats_.stream_failure=why;return nullptr;}   // each draw it refuses counted by the stage (refused_other)
    ++stats_.stream_pipelines;auto* raw=pipeline.Get();stream_pipelines_.emplace(key,std::move(pipeline));return raw;
}
ID3D12PipelineState* EffectCards::ParticlePipeline(ID3D12Device* device,const NativeEffectDraw& draw,ID3D12RootSignature* root) {
    const int s=GsSignatureOf(draw);if(s<0 || !root || !draw.ps.bytes || !kPassProgrammes[s].bytes)return nullptr;
    const StreamKey key{0,0,draw.ps.key,uint32_t(s),false};
    if(const auto found=stream_pipelines_.find(key);found!=stream_pipelines_.end())return found->second.Get();
    if(stream_failed_.contains(key))return nullptr;
    EffectCardStream stream;if(!EffectCardStreamOf(s,stream)){stream_failed_.emplace(key,true);return nullptr;}
    D3D12_GRAPHICS_PIPELINE_STATE_DESC d{};d.pRootSignature=root;
    d.VS={kPassProgrammes[s].bytes,kPassProgrammes[s].size};d.GS={kProgrammes[s].bytes,kProgrammes[s].size};d.PS={draw.ps.bytes->data(),draw.ps.bytes->size()};
    d.BlendState.RenderTarget[0].RenderTargetWriteMask=D3D12_COLOR_WRITE_ENABLE_ALL;   // blend off, as a classic draw's card
    d.SampleMask=UINT_MAX;d.RasterizerState.FillMode=D3D12_FILL_MODE_SOLID;d.RasterizerState.CullMode=D3D12_CULL_MODE_NONE;d.RasterizerState.DepthClipEnable=FALSE;
    d.DepthStencilState.DepthEnable=FALSE;d.InputLayout={stream.elements.data(),static_cast<UINT>(stream.elements.size())};
    d.PrimitiveTopologyType=D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    d.NumRenderTargets=1;d.RTVFormats[0]=DXGI_FORMAT_R16G16B16A16_FLOAT;d.DSVFormat=DXGI_FORMAT_UNKNOWN;d.SampleDesc.Count=1;
    ComPtr<ID3D12PipelineState> pipeline;const HRESULT hr=Pipelines().Graphics(device,d,&pipeline);
    if(FAILED(hr)){char why[96]{};sprintf_s(why,"card particle pipeline 0x%08X",static_cast<unsigned>(hr));stream_failed_.emplace(key,true);stats_.stream_failure=why;return nullptr;}
    ++stats_.particle_pipelines;auto* raw=pipeline.Get();stream_pipelines_.emplace(key,std::move(pipeline));return raw;
}
bool EffectCards::ParticleConstants(const NativeEffectDraw& draw,const NativeEffectFrame& frame,bool layer,const std::array<float,2>& extent,std::array<uint32_t,kEffectCardRootConstants>& out) {
    // GS b9, gcbSceneParam (EFFECTS-E07 §4; the census' disassembly): m_gCameraPosition at 80, m_gViewProjMatrix's four rows at 208.
    const auto& block=draw.constants[EffectGsB9];
    if(block.size<272 || uint64_t(block.offset)+272>frame.arena.size()){++stats_.particle_refused_matrix;return false;}
    const uint8_t* b=frame.arena.data()+block.offset;float camera[3]{},vp[16]{};std::memcpy(camera,b+80,12);std::memcpy(vp,b+208,64);
    // Another view's (an orthographic projection: no w row; a camera that is not the frame's) is not carded.
    if(std::abs(vp[12])<1e-6f && std::abs(vp[13])<1e-6f && std::abs(vp[14])<1e-6f){++stats_.particle_refused_view;return false;}
    {const float dx=camera[0]-eye_[0],dy=camera[1]-eye_[1],dz=camera[2]-eye_[2],d=std::sqrt(dx*dx+dy*dy+dz*dz);
        if(!(d<=1.f)){++stats_.particle_refused_view;if(std::isfinite(d))stats_.worst_eye=std::max(stats_.worst_eye,d);return false;}}
    std::array<float,16> rows{};if(!EffectCardInverseXyw(vp,rows)){++stats_.particle_refused_matrix;return false;}
    D3D12_BLEND_DESC blend{};NativeEffectBankBlend(draw.blend,blend);const auto& rt=blend.RenderTarget[0];
    int32_t fog_mode=0;const auto& ps=draw.constants[EffectPsB0];
    if(ps.size>=448 && uint64_t(ps.offset)+448<=frame.arena.size())std::memcpy(&fog_mode,frame.arena.data()+ps.offset+444,4);   // PSCommonBuffer's g_ps_FogMultMode
    std::memcpy(out.data(),rows.data(),64);
    out[16]=EffectCardCode(rt);
    out[17]=(fog_mode>0?kEffectCardFlagFogAlpha:0u)|(layer?kEffectCardFlagLayer:0u)|(blend.AlphaToCoverageEnable?kEffectCardFlagCoverage:0u);
    std::memcpy(&out[18],extent.data(),8);std::memcpy(&out[20],layout_.data(),16);
    return true;
}
bool EffectCards::StreamRegion(ID3D12GraphicsCommandList* list,const NativeEffectDraw& draw,uint64_t bound,D3D12_STREAM_OUTPUT_BUFFER_VIEW& view) {
    view={};
    const int s=GsSignatureOf(draw);if(s<0)return false;
    auto stride=stream_strides_.find(s);
    if(stride==stream_strides_.end()){EffectCardStream stream;stride=stream_strides_.emplace(s,EffectCardStreamOf(s,stream)?stream.stride:0u).first;}
    if(!stride->second)return false;
    auto maxout=maxouts_.find(draw.gs.key);
    if(maxout==maxouts_.end())maxout=maxouts_.emplace(draw.gs.key,EffectCardGsMaxOut(draw.gs.bytes->data(),draw.gs.bytes->size())).first;
    stats_.maxout_last=maxout->second;
    if(!bound || maxout->second<3){++stats_.particle_refused_bound;return false;}
    // Its triangles at most: a point's strip of maxout vertices gives maxout - 2 (a restarted strip fewer), written as a list.
    const uint64_t primitive=3ull*stride->second;
    const uint64_t worst=std::min<uint64_t>(bound*uint64_t(maxout->second-2),kEffectCardStreamTriangles);
    // Its step review's M3: the worst case reserved a region per pool's capacity, so a few draws filled the ring. Sized now from what
    // this key streamed on the frames read back (twice the most, at least kEffectCardStreamFloor), the worst case until then and after
    // a region found full while its own estimate was the limit (Begin; a region the ring's room cut keeps the key's history): a burst
    // past it is cut for the frames until the read back (counted, regions_full).
    const uint64_t key=(draw.vs.key*0x9E3779B97F4A7C15ull)^draw.gs.key^(bound<<1);
    const auto seen=stream_seen_.find(key);
    const uint64_t triangles=seen==stream_seen_.end()?worst:std::min(worst,std::max<uint64_t>(2*seen->second.most,kEffectCardStreamFloor));
    const uint64_t offset=Align(ring_used_,256);
    if(offset>=kEffectCardStreamBytes){++stats_.particle_refused_room;return false;}
    const uint64_t bytes=std::min(triangles*primitive,(kEffectCardStreamBytes-offset)/primitive*primitive);   // the ring's room last
    if(!bytes){++stats_.particle_refused_room;return false;}
    if(!cells_zeroed_){   // the frame's first region: the cells zero (the GPU appends at the filled size), the ring and cells streamed into
        Transition(list,cells_.Get(),cells_state_,D3D12_RESOURCE_STATE_COPY_DEST);
        list->CopyBufferRegion(cells_.Get(),0,template_.Get(),kCellsTemplateOffset,kCellsBytes);
        Transition(list,cells_.Get(),cells_state_,D3D12_RESOURCE_STATE_STREAM_OUT);
        Transition(list,ring_.Get(),ring_state_,D3D12_RESOURCE_STATE_STREAM_OUT);cells_zeroed_=true;}
    const uint32_t index=static_cast<uint32_t>(streams_.size());
    view={ring_->GetGPUVirtualAddress()+offset,bytes,cells_->GetGPUVirtualAddress()+uint64_t(index)*kEffectCardStreamCell};
    streams_.push_back({offset,bytes,stride->second,key,worst*primitive,triangles*primitive});ring_used_=offset+bytes;++stats_.particle_streamed;
    return true;
}
bool EffectCards::StreamArgs(ID3D12GraphicsCommandList* list,uint8_t* upload_cpu,D3D12_GPU_VIRTUAL_ADDRESS upload_gpu) {
    if(streams_.empty() || !StreamsReady() || !upload_cpu)return false;
    // b0: the count, then a draw's stride and room in vertices, two draws a register (effect_card_args.hlsl's StreamArgs).
    std::array<uint32_t,4+2*kEffectCardStreamDraws> words{};words[0]=static_cast<uint32_t>(streams_.size());
    for(size_t i=0;i<streams_.size();++i){words[4+2*i]=streams_[i].stride;words[5+2*i]=static_cast<uint32_t>(streams_[i].bytes/streams_[i].stride);}
    static_assert(sizeof(words)<=1024);std::memcpy(upload_cpu,words.data(),sizeof(words));
    Transition(list,ring_.Get(),ring_state_,D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);
    Transition(list,cells_.Get(),cells_state_,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    Transition(list,args_.Get(),args_state_,D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    list->SetComputeRootSignature(args_root_.Get());list->SetPipelineState(args_pipeline_.Get());
    list->SetComputeRootShaderResourceView(0,cells_->GetGPUVirtualAddress());list->SetComputeRootUnorderedAccessView(1,args_->GetGPUVirtualAddress());
    list->SetComputeRootConstantBufferView(2,upload_gpu);
    list->Dispatch(1,1,1);   // 64 threads, a draw each
    Transition(list,args_.Get(),args_state_,D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT);
    return true;
}
D3D12_VERTEX_BUFFER_VIEW EffectCards::StreamVertices(uint32_t index) const noexcept {
    if(index>=streams_.size() || !ring_)return {};
    const auto& r=streams_[index];return {ring_->GetGPUVirtualAddress()+r.offset,static_cast<UINT>(r.bytes),r.stride};
}
void EffectCards::End(ID3D12GraphicsCommandList4* list,uint8_t* instance_cpu,D3D12_GPU_VIRTUAL_ADDRESS instance_gpu,uint64_t serial) {
    if(!ready_ || failed_ || begun_serial_!=serial)return;   // failed_: the cards' root refused (NoteFailure)
    begun_serial_=UINT64_MAX;
    // The structures rebuilt below were read by this frame's rays (built on the frame before): their reads finished first (the step
    // review's M1; the scene's top level does the same before its build).
    {D3D12_RESOURCE_BARRIER read[2]{};for(auto& b:read)b.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;read[0].UAV.pResource=bottom_.Get();read[1].UAV.pResource=top_.Get();
        list->ResourceBarrier(2,read);}   // the two structures alone (the second review's L-e)
    Transition(list,atlas_.Get(),atlas_state_,kReadable);
    // The positions read by the build (NON_PIXEL_SHADER_RESOURCE), the records by the rays (both).
    Transition(list,buffer_.Get(),buffer_state_,kReadable);
    D3D12_RAYTRACING_GEOMETRY_DESC geometry{};geometry.Type=D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES;geometry.Flags=D3D12_RAYTRACING_GEOMETRY_FLAG_NO_DUPLICATE_ANYHIT_INVOCATION;
    geometry.Triangles.VertexFormat=DXGI_FORMAT_R32G32B32_FLOAT;geometry.Triangles.VertexCount=kEffectCardCapacity*3;geometry.Triangles.VertexBuffer={buffer_->GetGPUVirtualAddress()+kEffectCardPositions,12};
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC build{};
    build.Inputs={D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL,D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_BUILD,1,D3D12_ELEMENTS_LAYOUT_ARRAY};
    build.Inputs.pGeometryDescs=&geometry;build.DestAccelerationStructureData=bottom_->GetGPUVirtualAddress();build.ScratchAccelerationStructureData=bottom_scratch_->GetGPUVirtualAddress();
    list->BuildRaytracingAccelerationStructure(&build,0,nullptr);
    D3D12_RESOURCE_BARRIER uav{};uav.Type=D3D12_RESOURCE_BARRIER_TYPE_UAV;uav.UAV.pResource=bottom_.Get();list->ResourceBarrier(1,&uav);
    D3D12_RAYTRACING_INSTANCE_DESC instance{};instance.Transform[0][0]=instance.Transform[1][1]=instance.Transform[2][2]=1.f;instance.InstanceMask=0xFF;
    instance.AccelerationStructure=bottom_->GetGPUVirtualAddress();std::memcpy(instance_cpu,&instance,sizeof(instance));
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC top{};
    top.Inputs={D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL,D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_BUILD,1,D3D12_ELEMENTS_LAYOUT_ARRAY};
    top.Inputs.InstanceDescs=instance_gpu;top.DestAccelerationStructureData=top_->GetGPUVirtualAddress();top.ScratchAccelerationStructureData=top_scratch_->GetGPUVirtualAddress();
    list->BuildRaytracingAccelerationStructure(&top,0,nullptr);
    uav.UAV.pResource=top_.Get();list->ResourceBarrier(1,&uav);
    // The header (the counters) into this slot's readback, read when the slot comes back (Begin).
    if(slot_<kSlots && readbacks_[slot_]){Transition(list,buffer_.Get(),buffer_state_,D3D12_RESOURCE_STATE_COPY_SOURCE);
        list->CopyBufferRegion(readbacks_[slot_].Get(),0,buffer_.Get(),0,24);Transition(list,buffer_.Get(),buffer_state_,kReadable);readback_written_[slot_]=true;
        // T5b: the particles' cells (their filled sizes) beside it, with the regions they belong to.
        if(!streams_.empty() && cells_){Transition(list,cells_.Get(),cells_state_,D3D12_RESOURCE_STATE_COPY_SOURCE);
            list->CopyBufferRegion(readbacks_[slot_].Get(),kReadbackCells,cells_.Get(),0,kCellsBytes);}
        slot_streams_[slot_]=streams_;}
    built_serial_=serial;++stats_.builds;stats_.given=given_frames_;
}
// The frame's list before the lighting, before any ray reads the cards (the step review's H2): the card buffer, a buffer, decays to COMMON at the end of
// every submission, so its state is COMMON here; when the rays of this frame will read the cards (built on the frame just before) it is
// moved explicitly to the readable states (no implicit promotion, whose state Begin could not know), else left in COMMON.
void EffectCards::Open(ID3D12GraphicsCommandList* list,uint64_t serial) {
    if(!ready_ || failed_)return;
    open_serial_=serial;buffer_state_=D3D12_RESOURCE_STATE_COMMON;
    if(built_serial_!=UINT64_MAX && built_serial_+1==serial){Transition(list,buffer_.Get(),buffer_state_,kReadable);readable_serial_=serial;}
}
std::array<uint32_t,4> EffectCards::Slots(uint64_t serial) const noexcept {
    if(!ready_ || failed_ || built_serial_==UINT64_MAX || built_serial_+1!=serial || readable_serial_!=serial)return {};
    // The frames whose constants were given the cards (the step review's L3; the second review's L-a: given to every constants block,
    // the fog's and the GI's too, not a proof that a reflection read them; published at the next End).
    if(given_serial_!=serial){given_serial_=serial;++given_frames_;}
    return {top_slot_,atlas_slot_,records_slot_,witness_?2u:1u};
}
void EffectCards::Close(BindlessHeap* heap,uint64_t ticket) noexcept {
    if(heap && heap->IsOpen())for(uint32_t* slot:{&top_slot_,&atlas_slot_,&records_slot_})if(*slot!=UINT32_MAX){try{heap->Release(*slot,ticket);}catch(...){}}
    top_slot_=atlas_slot_=records_slot_=UINT32_MAX;
    atlas_.Reset();buffer_.Reset();template_.Reset();far_.Reset();bottom_.Reset();bottom_scratch_.Reset();top_.Reset();top_scratch_.Reset();rtvs_.Reset();cpu_views_.Reset();
    for(auto& r:readbacks_)r.Reset();readback_written_.fill(false);
    ring_.Reset();cells_.Reset();args_.Reset();args_root_.Reset();args_pipeline_.Reset();stream_pipelines_.clear();stream_failed_.clear();streams_.clear();stream_seen_.clear();stream_strides_.clear();stats_.streams_off=false;stats_.stream_failure.clear();
    for(auto& s:slot_streams_)s.clear();
    pipelines_.clear();failed_pipelines_.clear();ready_=false;far_copied_=false;built_serial_=begun_serial_=open_serial_=readable_serial_=UINT64_MAX;
}
void EffectCards::QuarantineToProcessExit() noexcept {
    // std::addressof: ComPtr's own operator& would release.
    for(ComPtr<ID3D12Resource>* r:{std::addressof(atlas_),std::addressof(buffer_),std::addressof(template_),std::addressof(far_),std::addressof(bottom_),std::addressof(bottom_scratch_),
        std::addressof(top_),std::addressof(top_scratch_),std::addressof(ring_),std::addressof(cells_),std::addressof(args_)})(void)r->Detach();
    (void)args_root_.Detach();(void)args_pipeline_.Detach();
    for(auto& [key,pipeline]:stream_pipelines_){(void)key;(void)pipeline.Detach();}
    stream_pipelines_.clear();
    for(ComPtr<ID3D12DescriptorHeap>* h:{std::addressof(rtvs_),std::addressof(cpu_views_)})(void)h->Detach();
    for(auto& r:readbacks_)(void)r.Detach();
    for(auto& [key,pipeline]:pipelines_){(void)key;(void)pipeline.Detach();}
    pipelines_.clear();ready_=false;top_slot_=atlas_slot_=records_slot_=UINT32_MAX;built_serial_=begun_serial_=UINT64_MAX;
}
}
