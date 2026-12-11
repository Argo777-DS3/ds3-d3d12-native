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
// The cover's dose by place: a listed place's factor on the configured dose (D-0328's 1), 1 elsewhere; a step at a seamless border (no fade, as the mist's default). Only at the default dose (the scene pass's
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
inline constexpr uint32_t RtLocalNoAddedViewFamilies(uint32_t area_a,uint32_t area_b) noexcept {return RtLocalNoAddedPlaceListed(area_a)?RtLocalNoAddedPlaceFamilies(area_a):RtLocalNoAddedPlaceFamilies(area_b);}
}
