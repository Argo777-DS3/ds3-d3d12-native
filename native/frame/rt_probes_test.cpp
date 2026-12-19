// I-0129 R9a: the traced probes' CPU side (rt_probes.h): the rows from a frame's sums (a uniform sky, an upper hemisphere, a coloured
// direction, too few rays, a value not finite), the sun's share, the cell keys and their boxes, the states' first answer, blend,
// frame bits and drop.
#include "../renderer/rt_probes.h"
#include "../renderer/cover_light.h"   // I-0144 5j
#include <cmath>
#include <cstdio>
#include <cstring>
#include <random>
#include <stdexcept>

using namespace ds3native;
namespace {
void Require(bool v,const char* m){if(!v)throw std::runtime_error(m);}
bool Near(float a,float b,float e){return std::abs(a-b)<=e;}
// The GPU's sums for N uniform directions and a radiance function (rgb) of the direction.
template<class F> RtProbeResult Sums(uint32_t n,F radiance,uint32_t seed=7){
    std::mt19937 g(seed);std::uniform_real_distribution<float> u(0.f,1.f);RtProbeResult r;
    for(uint32_t i=0;i<n;++i){const float z=1.f-2.f*u(g),phi=6.2831853f*u(g),s=std::sqrt(std::max(0.f,1.f-z*z));
        const float w[3]{s*std::cos(phi),z,s*std::sin(phi)};   // y up
        const auto l=radiance(w);for(int c=0;c<3;++c)r.sum[c]+=l[c];r.sum[3]+=1.f;
        for(int k=0;k<3;++k){r.red[k]+=l[0]*w[k];r.green[k]+=l[1]*w[k];r.blue[k]+=l[2]*w[k];}}
    return r;}
float Eval(const std::array<float,12>& rows,int c,const float n[3]){return std::max(0.f,rows[4*c]*n[0]+rows[4*c+1]*n[1]+rows[4*c+2]*n[2]+rows[4*c+3]);}
}
int main(){try{
    std::array<float,12> rows{};
    // A uniform sky of 1: the rows (0, 0, 0, 1) within the sampling's noise.
    Require(RtProbeRowsOf(Sums(200000,[](const float*){return std::array<float,3>{1,1,1};}),rows),"uniform: rows");
    for(int c=0;c<3;++c)Require(Near(rows[4*c+3],1.f,1e-6f) && Near(rows[4*c],0,0.01f) && Near(rows[4*c+1],0,0.01f) && Near(rows[4*c+2],0,0.01f),"uniform: (0, 0, 0, 1)");
    // An upper hemisphere of 1: 1 up, 0 down, 0.5 sideways (the exact cosine-weighted means).
    Require(RtProbeRowsOf(Sums(400000,[](const float* w){return w[1]>0?std::array<float,3>{1,1,1}:std::array<float,3>{0,0,0};}),rows),"hemisphere: rows");
    const float up[3]{0,1,0},down[3]{0,-1,0},side[3]{1,0,0};
    Require(Near(Eval(rows,0,up),1.f,0.01f) && Near(Eval(rows,1,down),0.f,0.01f) && Near(Eval(rows,2,side),0.5f,0.01f),"hemisphere: 1 up, 0 down, 0.5 sideways");
    // A red light from +x only: the red rows lean to +x, green and blue zero.
    Require(RtProbeRowsOf(Sums(400000,[](const float* w){return w[0]>0?std::array<float,3>{2,0,0}:std::array<float,3>{0,0,0};}),rows),"red: rows");
    Require(Near(Eval(rows,0,side),2.f,0.02f) && Near(rows[4],0,1e-6f) && Near(rows[11],0,1e-6f),"red: +x lit, the others zero");
    // Too few valid rays, a value not finite: no rows.
    {RtProbeResult r=Sums(kRtProbeRaysLeast-1,[](const float*){return std::array<float,3>{1,1,1};});Require(!RtProbeRowsOf(r,rows),"too few rays");
     r=Sums(64,[](const float*){return std::array<float,3>{1,1,1};});r.red[0]=NAN;Require(!RtProbeRowsOf(r,rows),"not finite");}
    // The sun's share.
    {RtProbeResult r;r.red[3]=16;r.green[3]=64;Require(RtProbeSunOf(r) && Near(*RtProbeSunOf(r),0.25f,1e-6f),"sun: 16 of 64");
     r.green[3]=0;Require(!RtProbeSunOf(r),"sun: no rays");}
    // The cell keys: a cell's points share a key, its box holds them, neighbours differ, negative coordinates, the object tag.
    {const float a[3]{10.2f,-3.7f,0.f},b[3]{10.9f,-3.1f,0.99f},c[3]{11.0f,-3.7f,0.f};
     Require(RtProbeCellKey(a)==RtProbeCellKey(b) && RtProbeCellKey(a)!=RtProbeCellKey(c) && (RtProbeCellKey(a)>>63),"cells: shared, apart, tagged");
     const auto box=RtProbeCellRequest(RtProbeCellKey(a),3);
     Require(box.lo[0]==10 && box.hi[0]==11 && box.lo[1]==-4 && box.hi[1]==-3 && box.lo[2]==0 && box.hi[2]==1 && box.set==3,"cells: the box");}
    // The states: the first answer whole, then the blend; the frame's bits decide what Find gives; the drop after kRtProbeKeep.
    {auto states=std::make_shared<RtProbeStates>();
     const auto one=Sums(64,[](const float*){return std::array<float,3>{1,1,1};}),three=Sums(64,[](const float*){return std::array<float,3>{3,3,3};});
     RtProbeResult sun=one;sun.red[3]=64;sun.green[3]=64;
     const uint64_t keys[2]{5,6};const RtProbeResult first[2]{sun,one};
     states->Deliver(keys,first,kRtProbeAmbient|kRtProbeSun,1000,states->Epoch());
     auto s=states->Find(5,1000);Require(s && s->ambient && Near(s->rows[3],1.f,1e-5f) && s->sun_valid && Near(s->sun,1.f,1e-6f),"states: the first answer whole");
     Require(states->Find(6,1000) && !states->Find(6,1000)->sun_valid,"states: no sun rays, no sun");
     const RtProbeResult second[1]{three};states->Deliver({keys,1},second,kRtProbeAmbient|kRtProbeSun,1000,states->Epoch());
     s=states->Find(5,1000);Require(s && Near(s->rows[3],1.f+kRtProbeBlend*2.f,1e-5f) && !s->sun_valid,"states: blended; a sun frame without its rays clears the share (the final review's H1)");
     states->Deliver({keys,1},second,kRtProbeSun,1000,states->Epoch());
     {const RtProbeResult lit[1]{sun};states->Deliver({keys,1},lit,kRtProbeSun,1000,states->Epoch());}
     s=states->Find(5,1000);Require(s && !s->ambient && s->sun_valid,"states: a frame without the GI gives no ambient");
     states->Deliver({keys,1},second,kRtProbeAmbient|kRtProbeSun,1000,states->Epoch());
     Require(states->Find(5,1000) && states->Find(5,1000)->ambient && Near(states->Find(5,1000)->rows[3],1.f+kRtProbeBlend*2.f+kRtProbeBlend*(3.f-1.f-kRtProbeBlend*2.f),1e-4f),"states: the GI again, the rows kept");
     states->Deliver({},{},0,1000,states->Epoch());Require(!states->Find(5,1000),"states: a frame tracing nothing gives none");
     {auto edge=std::make_shared<RtProbeStates>();const uint64_t k6[1]{6};const RtProbeResult r6[1]{one};const uint64_t k7[1]{7};
      edge->Deliver(k6,r6,kRtProbeAmbient,1000,edge->Epoch());   // key 6 delivered, then key 7 alone
      for(uint64_t i=0;i<kRtProbeRecent-1;++i)edge->Deliver(k7,r6,kRtProbeAmbient,1000,edge->Epoch());
      Require(edge->Find(6,1000).has_value(),"recent: a key delivered kRtProbeRecent - 1 deliveries ago answers");
      edge->Deliver(k7,r6,kRtProbeAmbient,1000,edge->Epoch());Require(edge->Find(6,1000).has_value(),"recent: kRtProbeRecent ago answers");
      edge->Deliver(k7,r6,kRtProbeAmbient,1000,edge->Epoch());Require(!edge->Find(6,1000),"recent: kRtProbeRecent + 1 ago does not");}
     for(uint64_t i=0;i<kRtProbeRecent+1;++i)states->Deliver({keys,1},second,kRtProbeAmbient,1000,states->Epoch());
     Require(states->Find(5,1000) && !states->Find(6,1000) && states->Size()==2,"states: a key not delivered lately answers nothing (kept a while)");
     for(uint64_t i=0;i<kRtProbeKeep+32;++i)states->Deliver({keys,1},second,kRtProbeAmbient,1000,states->Epoch());
     Require(states->Find(5,1000) && !states->Find(6,1000) && states->Size()==1,"states: the unseen dropped");
     Require(states->Find(5,1000+kRtProbeStaleMs) && !states->Find(5,1001+kRtProbeStaleMs),"states: stale past kRtProbeStaleMs");
     const uint64_t before=states->Epoch();states->Clear();Require(!states->Find(5,1000) && states->Size()==0 && states->Epoch()==before+1,"states: cleared");
     states->Deliver({keys,1},second,kRtProbeAmbient,1000,before);Require(!states->Find(5,1000) && states->Size()==0,"states: an answer from before the clear dropped");}
    // ClearAmbient (I-0141 tranche 34; the third step review's L3): the ambient dropped, the sun share kept, the answers in flight
    // dropped, the next answer taken whole.
    {auto states=std::make_shared<RtProbeStates>();const uint64_t key[1]{5};
     const auto one=Sums(64,[](const float*){return std::array<float,3>{1,1,1};}),three=Sums(64,[](const float*){return std::array<float,3>{3,3,3};});
     RtProbeResult sun=one;sun.red[3]=32;sun.green[3]=64;const RtProbeResult lit[1]{sun},bright[1]{three};
     states->Deliver(key,lit,kRtProbeAmbient|kRtProbeSun,1000,states->Epoch());
     const uint64_t before=states->Epoch();states->ClearAmbient();auto s=states->Find(5,1000);
     Require(s && !s->ambient && s->sun_valid && Near(s->sun,0.5f,1e-6f) && states->Size()==1 && states->Epoch()==before+1 && s->epoch==before+1,"clear ambient: the sun kept, the ambient dropped, Find's epoch the new one");
     states->Deliver(key,bright,kRtProbeAmbient|kRtProbeSun,1000,before);s=states->Find(5,1000);
     Require(s && !s->ambient && s->sun_valid,"clear ambient: an answer from before it dropped");
     states->Deliver(key,bright,kRtProbeAmbient,1000,states->Epoch());s=states->Find(5,1000);
     Require(s && s->ambient && Near(s->rows[3],3.f,1e-5f) && s->rows==s->mean,"clear ambient: the next answer whole");}
    // I-0144 RESULT-33: a cutscene's request flagged kRtProbeRequestNoAmbient (its own bit, apart from NoSun; the GPU's `probe` entry then
    // traces no ambient ray, so its answer's sums are 0, its sun's rays counted: the answer built here, not the shader's; rt_reflect.hlsl
    // tests the same bit as the literal 2u, which nothing here ties to the enum). Such answers alone never drop an
    // ambient a state holds (RtProbeRowsOf refuses 0 rays: the state keeps its rows), which is why 13b drops every state's ambient at the
    // cutscene test's edge; after that drop they give the sun alone, its share moving to theirs.
    {static_assert(kRtProbeRequestNoAmbient!=kRtProbeRequestNoSun && (kRtProbeRequestNoAmbient&kRtProbeRequestNoSun)==0);
     auto states=std::make_shared<RtProbeStates>();const uint64_t key[1]{6};
     RtProbeResult played=Sums(64,[](const float*){return std::array<float,3>{2,2,2};});played.red[3]=64;played.green[3]=64;const RtProbeResult before_cut[1]{played};
     states->Deliver(key,before_cut,kRtProbeAmbient|kRtProbeSun,1000,states->Epoch());{const auto p=states->Find(6,1000);Require(p && p->ambient,"no ambient: play's answer");}
     RtProbeResult sun_only{};sun_only.red[3]=16;sun_only.green[3]=64;const RtProbeResult cut[1]{sun_only};
     states->Deliver(key,cut,kRtProbeAmbient|kRtProbeSun,1000,states->Epoch());auto s=states->Find(6,1000);
     Require(s && s->ambient && Near(s->rows[3],2.f,1e-5f),"no ambient: a 0-ray answer keeps the state's ambient (the edge's drop is needed)");
     states->ClearAmbient();
     for(int i=0;i<200;++i)states->Deliver(key,cut,kRtProbeAmbient|kRtProbeSun,1000,states->Epoch());
     s=states->Find(6,1000);Require(s && !s->ambient && s->sun_valid && Near(s->sun,0.25f,kRtProbeStepSun),"no ambient: the sun alone after the edge, its share the answers'");}
    // The hysteresis (the step review's M2): small moves of the average leave what a state gives; a larger one moves it.
    {auto states=std::make_shared<RtProbeStates>();const uint64_t key[1]{9};
     const auto at=[](float l){return Sums(64,[l](const float*){return std::array<float,3>{l,l,l};});};
     const RtProbeResult a[1]{at(1.f)},b[1]{at(1.1f)},c[1]{at(2.f)};
     states->Deliver(key,a,kRtProbeAmbient,1000,states->Epoch());
     for(int i=0;i<2;++i)states->Deliver(key,b,kRtProbeAmbient,1000,states->Epoch());   // the average about 1.01: under 3 %
     auto s=states->Find(9,1000);Require(s && s->rows[3]==1.f && s->mean[3]>1.f,"hysteresis: a small move kept");
     states->Deliver(key,c,kRtProbeAmbient,1000,states->Epoch());s=states->Find(9,1000);Require(s && s->rows[3]>1.05f && s->rows[3]==s->mean[3],"hysteresis: a large move given");}
    // The quantization: within 0.1 %, idempotent, zero and a value not finite.
    for(const float x:{1.f,0.3333f,-2.7183f,1e-4f,123.456f}){const float q=RtProbeQuantize(x);Require(std::abs(q-x)<=std::abs(x)*1e-3f && RtProbeQuantize(q)==q,"quantize: near and idempotent");}
    Require(RtProbeQuantize(0.f)==0.f && RtProbeQuantize(NAN)==0.f && RtProbeQuantize(1.0004f)==RtProbeQuantize(1.0002f),"quantize: zero, not finite, a small move");
    // I-0144 5c.1 (PLAN-5C): the fog terms of a state: the first result whole, the blend and the settle step, the frame bit, an invalid result.
    {const auto fogOf=[](float s){RtFogProbeResult r;r.d={0.2f*s,0.3f*s,0.4f*s,0.25f};r.h={0.1f*s,0.1f*s,0.2f*s,0.5f};r.sky={0.5f*s,0.6f*s,0.7f*s,1.f};return r;};
     const auto one=Sums(64,[](const float*){return std::array<float,3>{1,1,1};});
     auto states=std::make_shared<RtProbeStates>();const uint64_t key[1]{11};const RtProbeResult res[1]{one};
     const RtFogProbeResult f1[1]{fogOf(1.f)};
     states->Deliver(key,res,kRtProbeFog,1000,states->Epoch(),f1);
     Require(!states->Find(11,1000),"fog: a fog-only state is none for the readers that do not ask for the fog (step review 18's M2)");
     auto s=states->Find(11,1000,true);Require(s && s->fog_valid && !s->ambient && !s->sun_valid && s->fog[0]==0.2f && s->fog[3]==0.25f && s->fog[7]==0.5f && s->fog[8]==0.5f && s->fog[10]==0.7f && s->fog==s->fog_mean,"fog: the first result whole");
     const RtFogProbeResult f101[1]{fogOf(1.01f)};states->Deliver(key,res,kRtProbeFog,1000,states->Epoch(),f101);
     s=states->Find(11,1000,true);Require(s && s->fog_valid && s->fog[0]==0.2f && s->fog_mean[0]>0.2f,"fog: a 1 % difference settled (what it gives unchanged)");
     const RtFogProbeResult f150[1]{fogOf(1.5f)};
     {auto st=std::make_shared<RtProbeStates>();st->Deliver(key,res,kRtProbeFog,1000,st->Epoch(),f1);st->Deliver(key,res,kRtProbeFog,1000,st->Epoch(),f150);
      auto t=st->Find(11,1000,true);Require(t && Near(t->fog_mean[0],0.2f*(1.f+kRtProbeBlend*0.5f),1e-6f) && t->fog[0]==0.2f,"fog: a 50 % delivery moves the mean by the blend (2.5 %), below the step: what it gives unchanged");
      for(int i=0;i<3;++i)st->Deliver(key,res,kRtProbeFog,1000,st->Epoch(),f150);
      t=st->Find(11,1000,true);Require(t && t->fog[0]>0.2f && t->fog_mean[0]>t->fog[0]-1e-6f,"fog: enough deliveries move what it gives");}
     RtFogProbeResult bad=fogOf(1.f);bad.sky[3]=0.f;const RtFogProbeResult fb[1]{bad};
     {auto st=std::make_shared<RtProbeStates>();st->Deliver(key,res,kRtProbeFog,1000,st->Epoch(),fb);Require(!st->Find(11,1000,true),"fog: an invalid result (sky.w 0) on a fresh key gives nothing");
      RtFogProbeResult nan=fogOf(1.f);nan.d[1]=NAN;const RtFogProbeResult fn[1]{nan};st->Deliver(key,res,kRtProbeFog,1000,st->Epoch(),fn);Require(!st->Find(11,1000,true),"fog: a value not finite gives nothing");}
     states->Deliver(key,res,kRtProbeFog,1000,states->Epoch(),fb);s=states->Find(11,1000,true);Require(s && s->fog_valid && s->fog[0]==0.2f,"fog: an invalid result leaves the state's fog as it was");
     states->Deliver(key,res,kRtProbeAmbient,1000,states->Epoch());s=states->Find(11,1000,true);Require(s && !s->fog_valid && s->ambient,"fog: a frame without the bit gives no fog");
     states->Deliver(key,res,0,1000,states->Epoch());Require(!states->Find(11,1000,true),"fog: no ambient, sun or fog bit: none");}
    // Step review 19's L2: every set of the three bits, a result whose rows and sun hold and one whose rows fail (no ray): the readers that do not ask for the fog
    // get what the expression before 5c.1 gave (ambient or sun, the fog bit aside), the fog's reader that or a valid fog term.
    {const auto fogOf=[](){RtFogProbeResult r;r.d={0.2f,0.3f,0.4f,0.25f};r.h={0.1f,0.1f,0.2f,0.5f};r.sky={0.5f,0.6f,0.7f,1.f};return r;};
     RtProbeResult lit=Sums(64,[](const float*){return std::array<float,3>{1,1,1};});lit.red[3]=16;lit.green[3]=64;   // rows and a sun share (step review 20's M1)
     const RtProbeResult kinds[2]{lit,RtProbeResult{}};uint32_t met_ambient=0,met_sun=0,met_fog=0;
     for(const auto& kind:kinds)for(uint32_t b8=0;b8<8;++b8){
        const uint32_t set_bits=((b8&1)?kRtProbeAmbient:0u)|((b8&2)?kRtProbeSun:0u)|((b8&4)?kRtProbeFog:0u);
        std::array<float,12> kind_rows{};const bool want_ambient=(set_bits&kRtProbeAmbient) && RtProbeRowsOf(kind,kind_rows);const bool want_sun=(set_bits&kRtProbeSun) && RtProbeSunOf(kind).has_value();
        auto bst=std::make_shared<RtProbeStates>();const uint64_t fk[1]{7};const RtProbeResult rs[1]{kind};const RtFogProbeResult fs[1]{fogOf()};
        bst->Deliver(fk,rs,set_bits,1000,bst->Epoch(),fs);
        const auto plain=bst->Find(7,1000),asked=bst->Find(7,1000,true);
        Require(plain.has_value()==(want_ambient || want_sun),"fog bits: Find without the fog gives what it gave before 5c.1");
        Require(!plain || (plain->ambient==want_ambient && plain->sun_valid==want_sun),"fog bits: its ambient and sun as before");
        Require(asked.has_value()==(want_ambient || want_sun || (set_bits&kRtProbeFog)!=0) && (!asked || asked->fog_valid==((set_bits&kRtProbeFog)!=0)),"fog bits: Find with the fog adds a valid fog term");
        Require(!asked || (asked->ambient==want_ambient && asked->sun_valid==want_sun),"fog bits: Find with the fog keeps the ambient and sun as without");
        Require(!asked || !plain || (asked->rows==plain->rows && asked->sun==plain->sun),"fog bits: and their values (step review 21's L2)");
        Require(!plain || !want_sun || Near(plain->sun,0.25f,1e-6f),"fog bits: the sun's share delivered (16 of 64)");
        Require(!asked || !asked->fog_valid || (asked->fog[0]==0.2f && asked->fog[7]==0.5f),"fog bits: the fog's values arrived");
        met_ambient+=want_ambient?1u:0u;met_sun+=want_sun?1u:0u;met_fog+=(asked && asked->fog_valid)?1u:0u;}
     Require(met_ambient>0 && met_sun>0 && met_fog>0,"fog bits: the ambient, the sun and the fog each met (not vacuous)");}
    // I-0144 5c.1: RtFogForwardEntry. Identity (S_d = S_h = 0.25, A = sky): J = Col0 / 4 + sky = J_ref, so rho J is the authored colour.
    {uint8_t light[96]{},entry[96]{},before[96]{};const float col0[3]{2.f,1.f,0.5f};std::memcpy(light+64,col0,12);
     for(int i=0;i<96;++i)entry[i]=uint8_t(i*7+3);
     float tmp[4]{0.2f,0.3f,0.1f,9.f};std::memcpy(entry+16,tmp,16);const float tmp2[4]{0.1f,0.15f,0.05f,8.f};std::memcpy(entry+64,tmp2,16);
     std::memcpy(before,entry,96);
     const float sky[3]{0.4f,0.5f,0.6f};std::array<float,11> fog{};
     for(int c=0;c<3;++c){fog[c]=sky[c];fog[4+c]=sky[c];fog[8+c]=sky[c];}fog[3]=fog[7]=0.25f;
     bool met=false;Require(RtFogForwardEntry(light,96,fog,1.f,entry,&met) && !met,"fog entry: identity gives true, the bound not met");
     float o1[4]{},o4[4]{};std::memcpy(o1,entry+16,16);std::memcpy(o4,entry+64,16);
     for(int c=0;c<3;++c)Require(Near(o1[c],tmp[c],tmp[c]*2e-3f) && Near(o4[c],tmp2[c],tmp2[c]*2e-3f),"fog entry: identity gives the record's colours");
     Require(o1[3]==0.f && o4[3]==0.f,"fog entry: Contrast zero");
     for(int i=0;i<96;++i){const bool row=(i>=16&&i<32)||(i>=64&&i<80);if(!row)Require(entry[i]==before[i],"fog entry: the other rows untouched");}
     // A FogCol whose rho exceeds the bound: scaled so that its largest rho is the bound (rho J_ref with J_d = J_ref: the largest channel is bound * J).
     std::memcpy(entry,before,96);const float big[4]{4.f,0.3f,0.1f,9.f};std::memcpy(entry+16,big,16);met=false;
     Require(RtFogForwardEntry(light,96,fog,1.f,entry,&met) && met,"fog entry: a rho above the bound gives met");
     std::memcpy(o1,entry+16,16);const float jref0=col0[0]*0.25f+sky[0];Require(Near(o1[0],jref0,jref0*2e-3f) && o1[1]<o1[0],"fog entry: the row scaled to the bound");
     // A short record, a bad bound, a value not finite: false, the entry unchanged.
     std::memcpy(entry,before,96);
     Require(!RtFogForwardEntry(light,79,fog,1.f,entry) && std::memcmp(entry,before,96)==0,"fog entry: 79 bytes of light gives false, the entry unchanged");
     Require(!RtFogForwardEntry(light,96,fog,0.f,entry) && !RtFogForwardEntry(nullptr,96,fog,1.f,entry) && std::memcmp(entry,before,96)==0,"fog entry: no bound or no light gives false");
     auto nanfog=fog;nanfog[5]=NAN;Require(!RtFogForwardEntry(light,96,nanfog,1.f,entry) && std::memcmp(entry,before,96)==0,"fog entry: a value not finite gives false, the entry unchanged");}
    // I-0144 5c.3: RtFogVeilRows. The floats at bytes 32 and 48 zero, every other byte as it was, Col0 from the light's byte 64; short or not finite: false, the outputs untouched.
    {uint8_t fog[96]{},light[80]{},zeroed[96]{},keep[96]{};for(int i=0;i<96;++i)fog[i]=uint8_t(i*5+1);
     const float row2[4]{0.7f,10.f,0.05f,3.f},row3[4]{0.9f,-2.f,0.25f,1.5f},col0[3]{2.f,1.f,0.5f};std::memcpy(fog+32,row2,16);std::memcpy(fog+48,row3,16);std::memcpy(light+64,col0,12);
     float out0[3]{};std::memset(zeroed,0xAB,96);std::memcpy(keep,zeroed,96);
     Require(RtFogVeilRows(fog,96,light,80,zeroed,out0),"veil rows: a full record gives true");
     float r2[4]{},r3[4]{};std::memcpy(r2,zeroed+32,16);std::memcpy(r3,zeroed+48,16);
     Require(r2[0]==0.f && r2[1]==10.f && r2[2]==0.05f && r2[3]==3.f && r3[0]==0.f && r3[1]==-2.f && r3[2]==0.25f && r3[3]==1.5f,"veil rows: only row 2.x and row 3.x zero");
     for(int i=0;i<96;++i){const bool zero=(i>=32&&i<36)||(i>=48&&i<52);if(!zero)Require(zeroed[i]==fog[i],"veil rows: every other byte as DS3's");}
     Require(out0[0]==2.f && out0[1]==1.f && out0[2]==0.5f,"veil rows: Col0 is the light's three floats at 64");
     Require(fog[32]!=0 || fog[33]!=0 || fog[34]!=0 || fog[35]!=0,"veil rows: the input is not modified");
     uint8_t shortzero[96];std::memcpy(shortzero,keep,96);float shortcol[3]{9.f,9.f,9.f};
     Require(!RtFogVeilRows(fog,95,light,80,shortzero,shortcol) && !RtFogVeilRows(fog,96,light,79,shortzero,shortcol) && !RtFogVeilRows(nullptr,96,light,80,shortzero,shortcol) && !RtFogVeilRows(fog,96,nullptr,80,shortzero,shortcol),"veil rows: a short or missing input gives false");
     const float nan3[3]{NAN,1.f,1.f};uint8_t nanlight[80]{};std::memcpy(nanlight+64,nan3,12);
     Require(!RtFogVeilRows(fog,96,nanlight,80,shortzero,shortcol) && std::memcmp(shortzero,keep,96)==0 && shortcol[0]==9.f && shortcol[1]==9.f,"veil rows: a Col0 not finite gives false, the outputs untouched");
     const float inf3[3]{1.f,INFINITY,1.f};std::memcpy(nanlight+64,inf3,12);Require(!RtFogVeilRows(fog,96,nanlight,80,shortzero,shortcol),"veil rows: an infinite Col0 gives false");}
    {   // I-0144 5j: ScaleFillRows (the cover light's dose on a set's fill rows 5, 6, 7, 9, 10, 11: xyz scaled, w kept, every other row untouched)
        uint8_t set[288],half[288],one[288];for(int i=0;i<288;++i)set[i]=0;
        float values[72];for(int i=0;i<72;++i)values[i]=float(i)+1.f;std::memcpy(set,values,288);   // row r lane k: 4r+k+1
        std::memcpy(half,set,288);std::memcpy(one,set,288);
        for(const int r:{5,6,7,9,10,11}){std::memset(half+16*r,0xFF,16);std::memset(one+16*r,0xFF,16);}   // step review 22's L3: the fill rows come from the source, not the destination
        ScaleFillRows(half,set,0,0.5f);ScaleFillRows(one,set,0,1.f);
        for(int r=0;r<18;++r)for(int k=0;k<4;++k){float a,b,c;std::memcpy(&a,set+16*r+4*k,4);std::memcpy(&b,half+16*r+4*k,4);std::memcpy(&c,one+16*r+4*k,4);
            const bool fill=r==5||r==6||r==7||r==9||r==10||r==11;
            Require(c==a,"cover scale: the dose 1 keeps every float");
            Require(b==(fill && k<3?a*0.5f:a),"cover scale: the fill rows' xyz halved, their w and every other row identical");}
        uint8_t twice[576];std::memcpy(twice,set,288);std::memcpy(twice+288,set,288);ScaleFillRows(twice,twice,288,0.5f);   // in place, the second set alone
        Require(std::memcmp(twice,set,288)==0 && std::memcmp(twice+288,half,288)==0,"cover scale: in place, the set at the offset alone");
        uint8_t odd[288];std::memcpy(odd,set,288);const float bad[4]{-3.f,INFINITY,NAN,-1.f};for(const int r:{5,9,11})std::memcpy(odd+16*r,bad,16);   // its step review's M3: negative, infinite, NaN
        uint8_t none[288];std::memcpy(none,odd,288);ScaleFillRows(none,odd,0,0.f);   // D-0328's final review L7: a dose of 0 clears the fill rows whole
        for(int r=0;r<18;++r){const bool fill=r==5||r==6||r==7||r==9||r==10||r==11;uint8_t zero[16]{};
            Require(fill?std::memcmp(none+16*r,zero,16)==0:std::memcmp(none+16*r,odd+16*r,16)==0,"cover scale: the dose 0 clears the fill rows' 16 bytes, every other row identical");}
        uint8_t pair[576];std::memcpy(pair,odd,288);std::memcpy(pair+288,odd,288);ScaleFillRows(pair,pair,288,0.f);   // its second step review L3: in place, the second set alone
        Require(std::memcmp(pair,odd,288)==0 && std::memcmp(pair+288,none,288)==0,"cover scale: the dose 0 in place clears the second set's fill rows alone");}
    std::printf("PASS rt probes: the rows (a uniform sky, an upper hemisphere, a coloured side, too few rays, not finite), the sun's share, the cells, the states (first, blend, bits, the sun cleared, recent, drop, stale, clear and its epoch, hysteresis), ClearAmbient (the sun kept, its epoch, the next answer whole), an answer without ambient rays, built by hand (RESULT-33), the fog terms (first, settle, blend, bit, invalid), RtFogForwardEntry, RtFogVeilRows (5c.3), the quantization\n");
    return 0;
}catch(const std::exception& e){std::printf("FAIL %s\n",e.what());return 1;}}
