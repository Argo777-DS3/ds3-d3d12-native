#pragma once
// I-0144 RESULT-36/-37/-38: the pure rules of a cutscene's sun and sky tools, out of the big GPU functions so that a unit test (frame/rt_cutscene_sky_test.cpp)
// can hold them. ScenePass (scene_pass_frame.cpp's per-frame latch, scene_pass.h's RtCutscene*Bits) and RtReflections::EncodeCache (the cells' clear) call them.
#include "rt_scene.h"
#include <cstdint>

namespace ds3native {

// The frame's three latched booleans (the main view's lit frame, input.rt_cutscene, and the tools' atomics read once).
struct RtCutsceneLatch {bool hits{},sky{},sky_all{};};

// hits: D-0338's default (a cutscene's hits without the sun unless rt_hit_sun_cutscene keeps it); sky: RESULT-36's rt_sky_cutscene_off (a test tool);
// sky_all: RESULT-37's rt_sky_cutscene_all_off (the default since D-0368; rt-sky-cutscene-keep.flag clears it).
constexpr RtCutsceneLatch RtCutsceneLatchOf(bool main_lit,bool rt_cutscene,bool keep_sun,bool sky_off,bool sky_all_off) noexcept {
    const bool on=main_lit && rt_cutscene;
    return {on && !keep_sun,on && sky_off,on && sky_all_off};}

// The frame's kind (the flip's key): 1 the hits' sun out, 2 the misses' sky out, either by the latch or by the share variant's diagnostic bits;
// 4 and 8 trace_hit's sun and sky out (the latch's alone: the diagnostic's HitNoSun and GiNoSky (the share variant's bits 256 and 4) never reach trace_hit, so with them on a cutscene's
// edge changes trace_hit's light while bits 1 and 2 stay: RESULT-38's final review L1, kept since D-0370 and D-0368 made the latch's bits trace_hit's).
constexpr uint32_t RtCutsceneKind(const RtCutsceneLatch& l,uint32_t diagnostic) noexcept {
    return ((l.hits || (diagnostic&kRtReflectHitNoSun))?1u:0u)|((l.sky || l.sky_all || (diagnostic&kRtReflectGiNoSky))?2u:0u)|(l.hits?4u:0u)|(l.sky_all?8u:0u);}

// The flip on a main lit frame: its kind differs from the last main lit frame's (a frame that is not a main lit one neither flips nor updates `last`).
constexpr bool RtCutsceneFlip(bool main_lit,uint32_t kind,uint32_t last) noexcept {return main_lit && kind!=last;}
// The frame's step as ScenePass takes it: the flip, and `last` moved to this kind on a main lit frame alone.
constexpr bool RtCutsceneStep(bool main_lit,uint32_t kind,uint32_t& last) noexcept {const bool flip=RtCutsceneFlip(main_lit,kind,last);if(main_lit)last=kind;return flip;}

constexpr uint32_t RtCutsceneSkyBitsOf(const RtCutsceneLatch& l) noexcept {return l.sky_all?kRtReflectGiNoSky:0u;}
// The bits every traced pass ORs in on a cutscene's frame: the GI's, NRD's signal, the cache's update, the path integrator's and, since
// RESULT-38 (D-0338 on RR's frames, D-0370, Thomas 2026-12-15: « Ok, tant que la qualité n'est pas impactée »), trace_hit's.
constexpr uint32_t RtCutsceneHitBitsOf(const RtCutsceneLatch& l) noexcept {return (l.hits?kRtReflectHitNoSun:0u)|RtCutsceneSkyBitsOf(l);}

// The radiance cache's kind of one update (RtReflections::EncodeCache): the hits' sun bit and the misses' sky, in the mode or as sky_diffuse.x 0.
// The cells are cleared first when it differs from the last update's.
constexpr uint32_t RtCacheHitKind(uint32_t mode,float sky_diffuse_x) noexcept {
    return (mode&(kRtReflectHitNoSun|kRtReflectGiNoSky))|(sky_diffuse_x==0.f?kRtReflectGiNoSky:0u);}
constexpr bool RtCacheClearsFor(uint32_t last_kind,uint32_t mode,float sky_diffuse_x) noexcept {return RtCacheHitKind(mode,sky_diffuse_x)!=last_kind;}
// The update's step as EncodeCache takes it: true when the cells are to be cleared, `last` moved to this update's kind then.
constexpr bool RtCacheStep(uint32_t& last,uint32_t mode,float sky_diffuse_x) noexcept {const uint32_t kind=RtCacheHitKind(mode,sky_diffuse_x);if(kind==last)return false;last=kind;return true;}

}
