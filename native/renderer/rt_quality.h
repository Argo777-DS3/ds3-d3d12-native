#pragma once
// I-0149 T3 (DESIGN §8; ROADMAP 12.3, Thomas 2026-11-26: three sub-settings at the RT level, « comme Cyberpunk fait »): what each level of
// the RT level's lighting, shadows and reflections sub-settings runs, as levers the renderer already has. High is today's frame, lever
// for lever (the default: settings::Quality::High); Medium and Low trade samples for time without a stand-in or a removed source
// (D-0262: no lighting cheat, no fallback; D-0249: a bias the rays answer is not added): fewer rays of the same estimator, or a shadow
// ray left out where the light is then summed unshadowed (the water's rule since I-0144: its hits' local lights). Their values are
// provisional until workstream 15's measure (the cost of each lever and the picture it gives); the menu rows and the presets are 15's.
// At the PT level the three are not read (its own estimator: the SceneRenderer latches High when the PT level is asked and DLSS runs
// that frame; settings::Effective says it from the settings; when DLSS does not run the RT level runs and they are read). Header-only: unit-tested alone
// (rekindled_settings_test), no D3D.
//
// - Lighting: the occlusion term's rays a pixel (RtAoSettings::rays, 2; Medium and Low 1); Low also the local lights at the bounce
//   hits (the GI's, the cache's, the probes' and the fog's rays: every hit but the specular lobe's) summed unshadowed, without their
//   one shadow ray (D-0318's cast at the hits).
// - Shadows: the strongest unshadowed lights a pixel traces under `shade`'s cast (rt_lights.hlsl RT_LIGHTS_CAST_MOST, 4; Medium 2, Low
//   1; past them a light is unshadowed, D-0318's limit on the frames `shade` draws). Only the frames Ray Reconstruction does not
//   denoise: on its frames the RT level's local lights are `pt`'s, one light and one ray a pixel already, and the three levels give the
//   same frame there (the step review's M1; a lever there is workstream 15's to find). The sun's penumbra is not a lever: a sharp sun
//   is another estimator, a bias, not a ray left out (the step review's M2).
// - Reflections: the specular lobe's hits' local lights summed unshadowed (Medium and Low), the bounce hits' rule above. The water's
//   mirror hits share the specular lobe's salt but never cast (EncodeRtWater clears kRtReflectLocalCast), so the bit does not reach them.
#include <cstdint>

namespace ds3native {
// The level of a sub-setting, settings::Quality's order (Low 0, Medium 1, High 2).
enum class RtQualityLevel : uint8_t {Low,Medium,High};
inline constexpr uint32_t kRtQualityCastMost=4;   // rt_lights.hlsl RT_LIGHTS_CAST_MOST (rt_scene.h's kRtLightsCastMostMask carries it)
struct RtQualityLevers {
    uint32_t ao_rays_most{};          // 0: the occlusion term's own rays (RtAoSettings::rays); else at most this many a pixel
    bool bounce_hits_cast{true};      // the bounce hits' local light with its shadow ray (false: summed unshadowed; kRtReflectBounceLean)
    uint32_t cast_most{kRtQualityCastMost};   // `shade`'s strongest unshadowed lights traced a pixel (1 to kRtQualityCastMost)
    bool specular_hits_cast{true};    // the specular lobe's hits' local light with its shadow ray (false: summed; kRtReflectSpecularLean)
    constexpr bool operator==(const RtQualityLevers&) const = default;
};
constexpr RtQualityLevers RtQualityOf(RtQualityLevel lighting,RtQualityLevel shadows,RtQualityLevel reflections) noexcept {
    RtQualityLevers l{};
    if(lighting!=RtQualityLevel::High)l.ao_rays_most=1;
    if(lighting==RtQualityLevel::Low)l.bounce_hits_cast=false;
    l.cast_most=shadows==RtQualityLevel::High?kRtQualityCastMost:shadows==RtQualityLevel::Medium?2u:1u;
    if(reflections!=RtQualityLevel::High)l.specular_hits_cast=false;
    return l;}
// A level from its index (settings::Quality's value), High for anything else.
constexpr RtQualityLevel RtQualityLevelOf(uint32_t index) noexcept {return index==0?RtQualityLevel::Low:index==1?RtQualityLevel::Medium:RtQualityLevel::High;}
// The three levels packed in one word (the engine thread to the renderer: lighting bits 0 to 7, shadows 8 to 15, reflections 16 to 23,
// each settings::Quality's value); one layout, these helpers the word's only writers and readers (the final review's L2; the
// test flags' own word in NativeRtQualityRequested is that function's alone).
constexpr uint32_t RtQualityPack(uint32_t lighting,uint32_t shadows,uint32_t reflections) noexcept {
    return (lighting&0xFFu)|((shadows&0xFFu)<<8)|((reflections&0xFFu)<<16);}
inline constexpr uint32_t kRtQualityPackedHigh=RtQualityPack(2,2,2);
// Sub-setting `which` (0 lighting, 1 shadows, 2 reflections) of a packed word.
constexpr RtQualityLevel RtQualityLevelAt(uint32_t packed,uint32_t which) noexcept {return RtQualityLevelOf((packed>>(8*which))&0xFFu);}
constexpr RtQualityLevers RtQualityOfPacked(uint32_t packed) noexcept {
    return RtQualityOf(RtQualityLevelAt(packed,0),RtQualityLevelAt(packed,1),RtQualityLevelAt(packed,2));}
}
