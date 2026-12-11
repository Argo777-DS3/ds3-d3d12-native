#pragma once
// I-0144 tranche 4 (Thomas, 2026-11-28 15:31: the light sources corrected, a point on the visible flame and a size for each flame,
// in place of a rule a metre short of the light). An effect's point light stands at its effect object's origin (1402B2E30, READ:
// decompiled/DS3-1152-F-002B2E30.c); the drawn flame is other objects of the same effect instance, each with a particle box
// (INFERRED: the particles' extent, their sprites' size included). Measured (I-0144 RESULT « The flames' place and size », series
// i144-t4y, calls 600 and 1200, each box one measurement, an object's box changing between the two): a candle's box 0.19 to 0.29 m
// with the light at its top and the cluster's other candles 0.23 to 0.55 m off; a torch's 0.80 to 0.86 m whose centre is 0.4 m
// from the light at the Archives and Lothric; at a bonfire, two fire boxes (counts 6, Firelink's 6 and 12) of 1.03 to 1.33 m 0.18 to 0.33 m from
// the light, boxes of 1.34 to 1.71 m 0.44 m and more off (one object 1.41 m at call 600 and 1.63 m at 1200), one of 1.63 to 1.95 m
// 0.23 to 0.38 m off (INFERRED its glow) and one of 3.64 m, and one of 0.30 to 0.79 m whose centre lies inside the fire boxes
// (INFERRED its embers; at Firelink's call 1200 nearer the light than the fire). FlameSourceOf: the box nearest the light (the sixth step review's
// H1: a union of a cluster's candles would put the point between them) once the boxes nested in a much larger one are left out (the
// eighth's M1: the embers within the fire, without a memory of earlier updates; one fire box or the other may be taken from one
// update to the next, their centres 1 to 10 cm apart); the point its centre, the radius a share of its
// largest side. On the ten measured bonfire trees it takes a fire box; on every candle and torch row, the nearest box (two Irithyll
// candle lights stand outside every candle box, 0.26 m from the nearest's centre).
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace ds3light {

struct FlameBox {float lo[3]{},hi[3]{};};
// offset: the flame's point minus the light's (world, metres); radius: the flame's (the source's sphere); stop: how far short of
// the point its rays end (the distance back to where the game put the light, plus kFlameHousingMetres); boxes: those usable
struct FlameSource {float offset[3]{};float radius{},stop{};uint32_t boxes{};};
// A box with a side this long or longer is left out (the seventh step review's H1): above every fire box measured (1.33 m), under
// the glow's (1.63 m and more); the boxes between them in size stood 0.44 m and more from the light, farther than the fire's.
inline constexpr float kFlameGlowMetres=1.5f;
// A usable box whose centre lies inside a usable box this many times larger (largest sides) is left out: between one fire box
// within the other (at most 1.07 times larger) and the embers within the fire (at least 1.38 times; the ninth step review's M1).
// The tightest margin is below (the tenth's L2): Firelink's fire boxes lie inside its 1.34 to 1.48 m boxes, 1.05 to 1.17 times
// larger (call 1200: 1.479 over 1.267); both fire boxes at 1.18 m or less beside a 1.48 m box would leave them out.
inline constexpr float kFlameNestRatio=1.25f;
inline constexpr float kFlameRadiusShare=0.12f;   // the radius over the flame box's largest side (candle 2.3 to 3.5 cm, torch 10 cm, bonfire's fire 12 to 16 cm)
// The rays end short of the flame's point by its distance back to where the game put the light (the effect's origin, on its
// fixture) plus this housing (the 0.1 m floor of RtLightStop's max(sphere, 0.1 m) for the other lights), never under the flame's
// radius, in every direction, the ball centred on the flame's point (RtLightSeen, not on a sphere sample: the thirteenth step
// review's L3). The intent: the fixture the game's light stood on casts no shadow of the flame (option 1 put to Thomas 2026-11-28
// 19:08, the pilot's recommendation, to be shown to him; the twelfth step review's M1), OBSERVED at one fixture, the Archives
// gargoyle's lantern (0.4 m off): with the radius alone (i144-t5b) and a quarter of the box's side, 0.2 m (i144-t5e), its cage still
// shadowed the wall; with half of it, 0.41 m (i144-t5d), it did not. Measured stops (i144-t4y's trees): a torch 0.49 to 0.52 m, a
// bonfire 0.28 to 0.40 m (under the 0.5 m a body stands at), a candle 0.18 to 0.24 m and 0.36 m at the two Irithyll lights outside
// their boxes, 0.11 to 0.12 m for the reach-5 lights' 0.82 to 0.86 m boxes at the light (Firelink, Irithyll). The cost (the thirteenth's M2): within that ball nothing casts a shadow of the flame, a body within 0.5 m of a wall
// torch's flame or a thin wall that close included; a ball, not the fixture's shape (a capsule from the flame to the game's point
// would not hold the lantern's cage, which stands around the flame).
inline constexpr float kFlameHousingMetres=0.1f;
inline constexpr float kFlameRadiusMin=0.01f;     // a side under 1.5 m keeps the radius under 0.18 m: no upper clamp
// A flame box whose centre stands farther from the light is not taken, the light kept at the game's point (the thirteenth step
// review's M1: the stop is that distance plus 0.1 m, so at most 0.6 m): the farthest measured flame 0.415 m (Lothric's torches), none
// between 0.5 and 1.5 m on i144-t4y's trees; a family farther, not measured, is not moved.
inline constexpr float kFlameOffsetMax=0.5f;

namespace flame_detail {
// Whether a box is usable (each bound finite, none inverted, every side under kFlameGlowMetres), with its largest side.
inline bool Usable(const FlameBox& b,float& side) noexcept {
    side=0;
    for(int k=0;k<3;++k){if(!std::isfinite(b.lo[k]) || !std::isfinite(b.hi[k]) || !(b.lo[k]<=b.hi[k]) || !(b.hi[k]-b.lo[k]<kFlameGlowMetres))return false;
        if(b.hi[k]-b.lo[k]>side)side=b.hi[k]-b.lo[k];}
    return true;
}
}  // namespace flame_detail

// The source of a light at `light` (world) from its effect's boxes: among the usable boxes, those whose centre lies inside no larger
// usable box kFlameNestRatio times larger (the largest is never left out), the one whose centre is nearest the light; false (out untouched) when there is none, or its
// centre stands farther than kFlameOffsetMax from the light. The stop is never under the radius (binding only
// for a flame box over 0.83 m standing within a few centimetres of the light).
inline bool FlameSourceOf(const FlameBox* boxes,size_t count,const float light[3],FlameSource& out) noexcept {
    using flame_detail::Usable;
    if(!std::isfinite(light[0]) || !std::isfinite(light[1]) || !std::isfinite(light[2]))return false;
    float best_offset[3]{},best_distance{},best_side{};uint32_t usable=0;bool found{};
    for(size_t i=0;i<count;++i){const FlameBox& b=boxes[i];float side{};if(!Usable(b,side))continue;
        ++usable;float centre[3]{};for(int k=0;k<3;++k)centre[k]=(b.lo[k]+b.hi[k])*0.5f;
        bool nested{};
        for(size_t j=0;j<count && !nested;++j){if(j==i)continue;const FlameBox& c=boxes[j];float outer{};
            nested=Usable(c,outer) && outer>side && outer>=kFlameNestRatio*side && c.lo[0]<=centre[0] && centre[0]<=c.hi[0] && c.lo[1]<=centre[1] &&
                centre[1]<=c.hi[1] && c.lo[2]<=centre[2] && centre[2]<=c.hi[2];}
        if(nested)continue;
        float offset[3]{};for(int k=0;k<3;++k)offset[k]=centre[k]-light[k];
        const float distance=std::sqrt(offset[0]*offset[0]+offset[1]*offset[1]+offset[2]*offset[2]);
        if(!found || distance<best_distance){for(int k=0;k<3;++k)best_offset[k]=offset[k];best_distance=distance;best_side=side;found=true;}}
    if(!found || !(best_distance<=kFlameOffsetMax))return false;
    for(int k=0;k<3;++k)out.offset[k]=best_offset[k];
    out.radius=best_side*kFlameRadiusShare<kFlameRadiusMin?kFlameRadiusMin:best_side*kFlameRadiusShare;
    out.stop=best_distance+kFlameHousingMetres<out.radius?out.radius:best_distance+kFlameHousingMetres;out.boxes=usable;return true;
}

}  // namespace ds3light
