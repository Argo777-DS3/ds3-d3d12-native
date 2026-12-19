#pragma once
// I-0144 12.1, D-0350 (Thomas 2026-12-09 05:06 Paris, « Je suis ta recommandation »; decisions/LOG.md D-0350, RESULT-18): the rules by place beside the mist's
// (rt_fog.h's kRtFogMistPlaces), read by the view's ShadowParam keys' map block (rt_fog.h's RtFogAreaAabb), area A first, then B, as the mist's.
// Irithyll of the Boreal Valley (m37_00, its keys 137000000, run i144-z1) and the Painted World of Ariandel (m45_00, 145000000 at Snowfield and at the
// Ariandel chapel alike, run i144-z1: the keys do not tell the two apart, so a row holds for the whole map): the cover (D-0328) at half its dose, and in
// m45_00 the effect lights (LightFamily::Effect, the chapel's floor fires) on the original's casters (kRtLightNoAdded), the other lights on D-0318's.
// Anor Londo is drawn in m37_00 too (its view keys 137000000, run i139-t1-z40-anor-londo-nat): the rows hold there as well (Thomas 2026-12-09 05:27, « A »).
// A cutscene keeps the defaults (D-0328's dose 1, D-0318's split), as before D-0350: the callers take the frame's cutscene test (a cutscene's view keys, its file's area
// 2AABBxxxx, which RtFogAreaAabb reads as no place, or a Remo cutscene playing on a map-keyed view: 13b's rt_cutscene, the mist's and the hits' sun's test), so a cut in m37
// or m45 steps from the place's rows to the defaults (not measured; the fix reviews' M1: holding the rows through a cutscene would change cutscenes Thomas has not seen).
#include <cstdint>
#include "rt_fog.h"
namespace ds3native {
// The cover's dose by place: a listed place's factor on the configured dose (D-0328's 1), 1 elsewhere; faded at a seamless border since D-0355 (RtCoverFadeStep below; the mist's place level still steps by default, its fade rt_fog.h's RtFogMistFade a test tool). Only at the default dose (the scene pass's
// cover_by_place: no test dose asked, rt-cover-light-100.flag the way back, dose 1 everywhere).
struct RtCoverPlace{uint32_t aabb;float factor;};
inline constexpr RtCoverPlace kRtCoverPlaces[]={{3700u,0.5f},{4500u,0.5f}};   // Irithyll (m37_00) and the Painted World of Ariandel (m45_00): half the dose
inline constexpr float RtCoverPlaceFactor(uint32_t area) noexcept {   // the listed place's factor, a negative value unlisted (a cutscene file's area 2xxxxxxxx, no key, an unlisted map)
    const uint32_t aabb=RtFogAreaAabb(area);
    for(const RtCoverPlace& place:kRtCoverPlaces)if(aabb && place.aabb==aabb)return place.factor;
    return -1.f;}
inline constexpr float RtCoverViewFactor(uint32_t area_a,uint32_t area_b) noexcept {const float a=RtCoverPlaceFactor(area_a);if(a>=0.f)return a;const float b=RtCoverPlaceFactor(area_b);return b>=0.f?b:1.f;}
// The frame's dose: the configured one (0 off or after a failure) times the place's factor where the cover is by place.
inline constexpr float RtCoverFrameDose(float dose,bool by_place,float factor) noexcept {return by_place && dose>0.f?dose*factor:dose;}
// The view's dose (the scene pass's CoverDoseAt): a cutscene's frame keeps the configured dose (the place's rules are play's; the D-0350 final review's L6, its unit test).
inline constexpr float RtCoverViewDose(float dose,bool by_place,bool cutscene,uint32_t area_a,uint32_t area_b) noexcept {return RtCoverFrameDose(dose,by_place && !cutscene,RtCoverViewFactor(area_a,area_b));}
// I-0144 RESULT-20 (the m37 border's pop, run i144-g1's 360d against its control 360c: +2 luma in one frame as the walk crosses Irithyll's doorway into
// the Abandoned Tomb's keys): the place's factor faded, a unit of factor a kRtCoverFadeSeconds (m37's and m45's half: 1.5 s), instead of stepped (by default with the cover by place since D-0355;
// no-rt-cover-fade.flag, a bounded run, the step). `current` the factor carried from frame to frame (outside 0 .. 1: none yet, the target taken whole); `dt_ms` the
// steady clock's time since the last main frame, clamped as RtFogMistFade's (a gap of kRtFogPlaceGapMs or more, a load's, takes the target whole).
inline constexpr float kRtCoverFadeSeconds=kRtFogMistFadeSeconds;
static_assert(kRtFogPlaceGapMs>=1000.0*double(kRtCoverFadeSeconds),"a gap of the cover fade's length must take the new factor whole");
inline float RtCoverFadeStep(float current,float target,double dt_ms) noexcept {
    if(!(target>=0.f && target<=1.f))return target;
    if(!(current>=0.f && current<=1.f))return target;
    const double dt=std::isfinite(dt_ms)?(std::min)((std::max)(dt_ms,0.0),kRtFogPlaceGapMs):0.0;
    if(dt>=kRtFogPlaceGapMs)return target;
    const float step=float(dt/(1000.0*double(kRtCoverFadeSeconds)));
    return target>current?(std::min)(current+step,target):(std::max)(current-step,target);}
// The local lights' families on the original's casters by place (the light records' kRtLightNoAdded under D-0318's split): a bit per
// ds3light::LightFamily (1 << family; the collect static_asserts the Effect bit against the enum), 0 unlisted. Only with the split on and
// no-rt-local-place.flag absent (01's rt_local_noadded_by_place).
inline constexpr uint32_t kRtLocalPlaceEffect=1u<<6u;   // ds3light::LightFamily::Effect
struct RtLocalPlace{uint32_t aabb,families;};
inline constexpr RtLocalPlace kRtLocalNoAddedPlaces[]={{4500u,kRtLocalPlaceEffect}};   // the Painted World of Ariandel (m45_00): its effect lights
inline constexpr uint32_t RtLocalNoAddedPlaceFamilies(uint32_t area) noexcept {
    const uint32_t aabb=RtFogAreaAabb(area);
    for(const RtLocalPlace& place:kRtLocalNoAddedPlaces)if(aabb && place.aabb==aabb)return place.families;
    return 0u;}
inline constexpr bool RtLocalNoAddedPlaceListed(uint32_t area) noexcept {
    const uint32_t aabb=RtFogAreaAabb(area);
    for(const RtLocalPlace& place:kRtLocalNoAddedPlaces)if(aabb && place.aabb==aabb)return true;
    return false;}
// The tables' rows checked at compile time (the D-0350 final review's L5): a listed place's map block non-zero (RtFogAreaAabb's 0 is no place) and below 10000
// (RtFogAreaAabb's range), not listed twice in its table (the first row would hide the second), a cover factor in (0, 1] (0 would read as off, above 1
// is not a « half dose » rule) and at least one family, none beyond the Effect bit (the only family a row names; widen the mask with a new one).
inline constexpr bool RtPlaceTablesValid() noexcept {
    for(const RtCoverPlace& place:kRtCoverPlaces){if(place.aabb==0u || place.aabb>=10000u || !(place.factor>0.f && place.factor<=1.f))return false;
        int same=0;for(const RtCoverPlace& other:kRtCoverPlaces)same+=other.aabb==place.aabb?1:0;if(same!=1)return false;}
    for(const RtLocalPlace& place:kRtLocalNoAddedPlaces){if(place.aabb==0u || place.aabb>=10000u || place.families==0u || (place.families & ~kRtLocalPlaceEffect)!=0u)return false;
        int same=0;for(const RtLocalPlace& other:kRtLocalNoAddedPlaces)same+=other.aabb==place.aabb?1:0;if(same!=1)return false;}
    return true;}
static_assert(RtPlaceTablesValid(),"place_rules.h: a place row with a map block of 0 or of 10000 or more, a place listed twice, a cover factor outside (0, 1], no family or one beyond Effect");
inline constexpr uint32_t RtLocalNoAddedViewFamilies(uint32_t area_a,uint32_t area_b) noexcept {return RtLocalNoAddedPlaceListed(area_a)?RtLocalNoAddedPlaceFamilies(area_a):RtLocalNoAddedPlaceFamilies(area_b);}
}
