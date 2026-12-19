// I-0144 RESULT-36 to -38, D-0368, D-0370: the cutscene sun and sky rules' pure functions (renderer/rt_cutscene_sky.h): the frame's latch, the bits each pass ORs in, the kind and its flip,
// and the radiance cache's clear. Compile-time rows (static_assert) and run-time sequences.
#include "../renderer/rt_cutscene_sky.h"
#include <cstdio>
#include <stdexcept>

using namespace ds3native;
// Compile-time rows.
static_assert(RtCutsceneHitBitsOf(RtCutsceneLatchOf(true,true,false,false,false))==kRtReflectHitNoSun);
static_assert(RtCutsceneHitBitsOf(RtCutsceneLatchOf(true,true,true,false,false))==0u);
static_assert(RtCacheHitKind(0u,0.f)==kRtReflectGiNoSky && !RtCacheClearsFor(kRtReflectGiNoSky,kRtReflectGiNoSky,1.f));
namespace {
void Require(bool v,const char* m){if(!v)throw std::runtime_error(m);}
constexpr uint32_t kSun=kRtReflectHitNoSun,kSky=kRtReflectGiNoSky;

// One frame as ScenePass latches it (scene_pass_frame.cpp): the latch, its kind, the flip against `last`, and `last` stepped on a main lit frame.
struct Frame {RtCutsceneLatch l;uint32_t kind;bool flip;};
Frame Step(uint32_t& last,bool main_lit,bool cutscene,bool keep_sun,bool sky_off,bool sky_all,uint32_t diagnostic=0){
    Frame f{};f.l=RtCutsceneLatchOf(main_lit,cutscene,keep_sun,sky_off,sky_all);f.kind=RtCutsceneKind(f.l,diagnostic);
    f.flip=RtCutsceneStep(main_lit,f.kind,last);return f;}
}
int main(){try{
    // The default (D-0338, D-0370, D-0368: sky_all on unless rt-sky-cutscene-keep): a cutscene's frame has the hits' and the sky's bits in every pass's, trace_hit's included.
    {const auto l=RtCutsceneLatchOf(true,true,false,false,true);
        Require(l.hits && !l.sky && l.sky_all,"default cutscene latch: the hits and every miss");
        Require(RtCutsceneHitBitsOf(l)==(kSun|kSky) && RtCutsceneSkyBitsOf(l)==kSky,"default cutscene: HitNoSun and GiNoSky in the hit bits (trace_hit's too)");
        const auto p=RtCutsceneLatchOf(true,false,false,true,true);
        Require(!p.hits && !p.sky && !p.sky_all && RtCutsceneHitBitsOf(p)==0,"a play frame (or the free mode's cutscene): no bits whatever the tools");
        const auto s=RtCutsceneLatchOf(false,true,false,true,true);
        Require(!s.hits && !s.sky && !s.sky_all,"a frame that is not the main lit one: no latch");}
    // rt-sky-cutscene-keep (D-0368's way back): the hits bit only.
    {const auto l=RtCutsceneLatchOf(true,true,false,false,false);
        Require(l.hits && !l.sky && !l.sky_all && RtCutsceneHitBitsOf(l)==kSun && RtCutsceneSkyBitsOf(l)==0,"sky kept: HitNoSun alone");}
    // rt_hit_sun_cutscene keep: no HitNoSun anywhere.
    {const auto l=RtCutsceneLatchOf(true,true,true,false,false);
        Require(!l.hits && RtCutsceneHitBitsOf(l)==0,"keep: no HitNoSun anywhere");}
    // rt_sky_cutscene_off (a test tool beside the keep): the diffuse sky alone (sky_diffuse.x), no mode bit.
    {const auto l=RtCutsceneLatchOf(true,true,false,true,false);
        Require(l.hits && l.sky && !l.sky_all && RtCutsceneHitBitsOf(l)==kSun,"sky off: the sky's x, no GiNoSky bit");}
    // Every miss with the sun kept: the sky alone.
    {const auto k=RtCutsceneLatchOf(true,true,true,false,true);
        Require(RtCutsceneHitBitsOf(k)==kSky,"all off with keep: the sky only");}
    // The kind: the sun is 1, the sky 2 (the latch's or the share variant's bits); 4 and 8 trace_hit's sun and sky (the latch's alone).
    {Require(RtCutsceneKind({},0)==0 && RtCutsceneKind({true,false,false},0)==5 && RtCutsceneKind({true,true,false},0)==7 && RtCutsceneKind({false,false,true},0)==10 && RtCutsceneKind({true,false,true},0)==15,"kinds of the latch");
        Require(RtCutsceneKind({},kSun)==1 && RtCutsceneKind({},kSky)==2 && RtCutsceneKind({},kSun|kSky)==3 && RtCutsceneKind({true,false,false},kSun)==5,"kinds of the diagnostic bits");}
    // The flip: entering and leaving a cutscene, the sky kind changing alone, steady frames, a frame that is not a main lit one.
    {uint32_t last=0;
        Require(!Step(last,true,false,false,false,true).flip,"play: no flip");
        Require(!Step(last,true,false,false,false,true).flip,"play, steady: no flip");
        Require(Step(last,true,true,false,false,true).flip && last==15,"entering a cutscene (the default): flip, kind 15");
        Require(!Step(last,true,true,false,false,true).flip,"in the cutscene, steady: no flip");
        Require(!Step(last,false,true,false,false,true).flip && last==15,"a non-main frame neither flips nor steps");
        Require(Step(last,true,false,false,false,true).flip && last==0,"leaving the cutscene: flip back");
        Require(Step(last,true,true,false,false,false).flip && last==5,"the sky kept: kind 5");
        Require(Step(last,true,true,true,false,true).flip && last==10,"the sun kept, the sky out: kind 10");
        Require(!Step(last,true,true,true,false,true).flip,"steady sky kind: no flip");
        Require(Step(last,true,true,false,true,false).flip && last==7,"sky off (diffuse) with the hits: kind 7");
        Require(Step(last,true,true,false,false,false).flip && last==5,"the diffuse tool gone, the hits stay: kind 7 to 5");
        // The share variant's diagnostic already holds the sun out (bit 1): a cutscene's edge still changes trace_hit's sun, kind 4 flips it.
        last=0;Require(Step(last,true,false,false,false,false,kSun).flip && last==1,"the diagnostic's HitNoSun on a play frame: kind 1");
        Require(Step(last,true,true,false,false,false,kSun).flip && last==5,"then a cutscene's edge: trace_hit's sun out, flip to 5");
        Require(!Step(last,true,true,false,false,false,kSun).flip && Step(last,true,true,false,false,true,kSun).flip && last==15,"every miss on top: flip to 15");
        Require(Step(last,true,false,false,false,true,kSun).flip && last==1,"leaving: flip back to 1");
        // The diagnostic's GiNoSky (bit 2): a cutscene's edge changes trace_hit's sky, kind 8 flips it.
        last=0;Require(Step(last,true,false,true,false,true,kSky).flip && last==2,"the diagnostic's GiNoSky on a play frame: kind 2");
        Require(Step(last,true,true,true,false,true,kSky).flip && last==10,"then a cutscene's edge, the sun kept: trace_hit's sky out, flip to 10");}
    // The cache's clear: the kind of an update, both sky forms (the mode's GiNoSky bit and sky_diffuse.x 0), and equality.
    {Require(RtCacheHitKind(0,1.f)==0 && RtCacheHitKind(kSun,1.f)==kSun && RtCacheHitKind(kSky,1.f)==kSky && RtCacheHitKind(0,0.f)==kSky && RtCacheHitKind(kSun,0.f)==(kSun|kSky),"the cache's kind");
        Require(RtCacheHitKind(kSun|kSky,0.f)==(kSun|kSky) && RtCacheHitKind(kRtReflectCache|kRtReflectGiMean|kRtReflectGiNoAmbient,1.f)==0,"other mode bits do not enter the kind");
        Require(!RtCacheClearsFor(0,0,1.f) && !RtCacheClearsFor(kSun,kSun|kRtReflectCache,1.f) && !RtCacheClearsFor(kSky,kSky,1.f) && !RtCacheClearsFor(kSky,0,0.f) && !RtCacheClearsFor(kSun|kSky,kSun,0.f),"equal kinds: no clear");
        Require(RtCacheClearsFor(0,kSun,1.f) && RtCacheClearsFor(kSun,0,1.f),"the sun gained or lost: clear");
        Require(RtCacheClearsFor(0,kSky,1.f) && RtCacheClearsFor(0,0,0.f) && RtCacheClearsFor(kSky,0,1.f) && RtCacheClearsFor(kSky,kSun,0.f)==true,"the sky gained or lost, either form: clear");
        Require(!RtCacheClearsFor(kSky,kSky,0.f) && !RtCacheClearsFor(kSky,0,0.f),"the two sky forms alike: no clear between them");
        // A cutscene's sequence, as the update sees it: play, the hits' cutscene, the sky tool's x 0, back.
        uint32_t last=0;bool cleared[4]{};const uint32_t modes[4]={0,kSun,kSun,0};const float x[4]={1.f,1.f,0.f,1.f};
        for(int i=0;i<4;++i){const uint32_t before=last;cleared[i]=RtCacheStep(last,modes[i],x[i]);Require(cleared[i]==RtCacheClearsFor(before,modes[i],x[i]) && last==RtCacheHitKind(modes[i],x[i]),"the cache's step: its clear and its kind");}
        Require(!cleared[0] && cleared[1] && cleared[2] && cleared[3],"the cells clear at every change of kind");}
    std::printf("PASS rt cutscene sky: the latch, the hit and sky bits (the default, play, the keeps, the diffuse tool), the kind and its flip (trace_hit's bits 4 and 8), the cache's clear (both sky forms)\n");
    return 0;
}catch(const std::exception& e){std::printf("FAIL %s\n",e.what());return 1;}}
