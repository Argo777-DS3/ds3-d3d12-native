#pragma once
// I-0144 tranche 5 (DESIGN §3, §5, §6, §8, §9): the traced volumetric fog's constants and the CPU mirror of its arithmetic, which the
// unit tests (rt_scene_test.cpp's Fog()) run: the volume's dimensions and slices, the phase, the two distance laws, the height term, the
// solve's means along a column, the colours and the output's blend. rt_reflect.hlsl's RT_FOG_* values are these constants (the build
// compares them: Build-GameBootstrap.ps1). Pure arithmetic: no device. Step 5a.1 (the mirror) and 5a.2 (the constants' names).
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
namespace ds3native {
// The first slice's view depth, the last's, the near offset of the logarithmic law (metres of view depth), the slices, the history's
// samples at most (a running mean's N), the phase's g, the random salt (free between the AO's 0x6000 and the paths' 0x8000), the
// albedo's bound (§5.3): 1 by default (D-0320, the ratio of the pixel's light to the reference light at most 1), kRtFogAlbedoFree 16 with
// rt-fog-albedo-free.flag (5a's bound, the way back).
inline constexpr float kRtFogNear=0.5f,kRtFogFar=1024.0f,kRtFogOffset=4.0f,kRtFogG=0.2f,kRtFogAlbedoBound=1.0f,kRtFogAlbedoFree=16.0f;
// I-0144 tranche 5d (DESIGN-SHAFTS §1, §2; bounded runs' test flags): the near medium's factor n of the record's starting density (rt-fog-near.flag 1, rt-fog-near-2.flag 2, rt-fog-near-4.flag 4; 0 none, fog_medium.w)
// and the phase's g 0.6 of rt-fog-g6.flag (a haze's forward lobe; fog_slices.w; refused under rt-fog-g0.flag and no-rt-fog.flag).
inline constexpr float kRtFogNear1=1.0f,kRtFogNear2=2.0f,kRtFogNear4=4.0f,kRtFogG6=0.6f;
inline constexpr uint32_t kRtFogSlices=64,kRtFogHistory=16,kRtFogSalt=0x7000;
// Step 5a.5 (§5.3): the reference sky's fixed directions of the upper hemisphere (fog_sky, one thread each) and the smoothing's 1 / this a frame.
inline constexpr uint32_t kRtFogSkyDirections=64,kRtFogSkySmooth=16;
// I-0144 12.1 step 3 (STUDY-MEDIUM's M2, D-0333; the default since D-0335, no-rt-fog-place.flag the way back; with the albedo bound kRtFogAlbedoFree): the place's own reference light (rt_reflect.hlsl's
// RT_FOG_PLACE*, fog_place): fog_dims.w's bit, the view's grid of samples (columns, rows), the sky buffer's bytes (its 16, then the place's: 16 distance, 32 height, 48 written, 52 missed, 56 samples; 60 the openness, 64 the medium's Col0, 80 to 95 the roof check's counters),
// the smoothing's time constant in seconds (fog_misc.w's weight 1 - exp(-dt / it), RtFogPlaceWeight).
inline constexpr uint32_t kRtFogPlace=0x10000,kRtFogPlaceX=32,kRtFogPlaceY=18,kRtFogSkyBytes=96;
// I-0144 12.1 step 3 (D-0335, D-0336; kRtFogLocalPlayDose by default, rt-fog-local-100, -50, -25, -12.flag bounded runs' test tools): the local lights' dose in the medium, 2^-k with k
// (mode & kRtFogLocalDoseMask) >> kRtFogLocalDoseShift, 0 to 3 (fog_solve's FogLocal term times it; the place's reference follows it, the term being in the means).
inline constexpr uint32_t kRtFogLocalDoseShift=17,kRtFogLocalDoseMask=0x60000;
// I-0144 12.1 step 3 (D-0336, Thomas 2026-12-04): k of the local lights' dose in play by default (the dose 2^-k), without a dose flag.
inline constexpr uint32_t kRtFogLocalPlayDose=0;   // Thomas, 11:35: « Non 1/1 plutôt » (the physical dose)
inline constexpr float RtFogLocalDose(uint32_t mode) noexcept {return 1.0f/float(1u<<((mode&kRtFogLocalDoseMask)>>kRtFogLocalDoseShift));}
inline constexpr float kRtFogPlaceSeconds=1.0f;
// The smoothing's weight of a frame `dt_ms` after the last (a steady clock's): 1 - exp(-dt / kRtFogPlaceSeconds), dt clamped to 0 .. kRtFogPlaceGapMs (a pause, a load or a
// debugger's stop past it counts as that gap: the value then moves 98 % of the way, never a jump of a frozen clock's hours; 0 or a non-finite dt: weight 0, the
// value kept; the first frame and a cut take the new value whole in the shader, `written` false or RT_FOG_RESET; the second step review's H1).
inline constexpr double kRtFogPlaceGapMs=4000.0;
inline float RtFogPlaceWeight(double dt_ms) noexcept {const double dt=std::isfinite(dt_ms)?(std::min)((std::max)(dt_ms,0.0),kRtFogPlaceGapMs):0.0;return float(1.0-std::exp(-dt/(1000.0*kRtFogPlaceSeconds)));}
// The place's layout in the sky buffer (rt_reflect.hlsl's RT_FOG_PLACE_*_BYTE, compared by the build): the distance means, the height means, the written flag (a float, 1 once written),
// the frames fog_place wrote nothing (a uint, cumulative; the final review's M1) and the last frame's finite samples (a uint, of kRtFogPlaceX x kRtFogPlaceY).
inline constexpr uint32_t kRtFogPlaceDByte=16,kRtFogPlaceHByte=32,kRtFogPlaceWrittenByte=48,kRtFogPlaceMissedByte=52,kRtFogPlaceSamplesByte=56;
// The sky buffer's resource (bytes; its views and the readback take kRtFogSkyBytes of it) and the CPU's copy of those bytes (floats).
inline constexpr uint32_t kRtFogSkyBufferBytes=256,kRtFogSkyFloats=kRtFogSkyBytes/4;
static_assert(kRtFogPlaceDByte>=16 && kRtFogPlaceHByte>=kRtFogPlaceDByte+16 && kRtFogPlaceWrittenByte>=kRtFogPlaceHByte+16 && kRtFogPlaceMissedByte>=kRtFogPlaceWrittenByte+4 && kRtFogPlaceSamplesByte>=kRtFogPlaceMissedByte+4 && kRtFogPlaceSamplesByte+4<=kRtFogSkyBytes && kRtFogSkyBytes<=kRtFogSkyBufferBytes);
// fog_apply's reference light under M2, per channel: Col0 x S_place + A_place (`place`: rgb A, [3] S), at least 1e-6; the lit colour is then RtFogLitColour(record, light, this, bound).
inline std::array<float,3> RtFogPlaceReference(const std::array<float,3>& col0,const std::array<float,4>& place) noexcept {
    return {(std::max)(col0[0]*place[3]+place[0],1e-6f),(std::max)(col0[1]*place[3]+place[1],1e-6f),(std::max)(col0[2]*place[3]+place[2],1e-6f)};}
// I-0144 12.1 (the level-only arm; rt-fog-place-level.flag, a bounded run's test tool, off by default): fog_dims.w's bit (rt_reflect.hlsl's RT_FOG_PLACE_LEVEL, compared by the
// build), with kRtFogPlace only. The place's reference sets the level alone: each channel takes the Rec. 709 luminance of RtFogPlaceReference (at least 1e-6), so rho keeps the
// record's hue and the fog takes the hue of the light it receives, where the per-channel reference divides the place's hue out (a warm place: a blue fog under another light). FogEval's: fog_apply's and the veil test tools' (rt-fog-veil-sky, -water) alike.
inline constexpr uint32_t kRtFogPlaceLevel=0x80000;
inline std::array<float,3> RtFogPlaceReferenceLevel(const std::array<float,3>& col0,const std::array<float,4>& place) noexcept {
    const auto r=RtFogPlaceReference(col0,place);const float l=(std::max)(r[0]*0.2126f+r[1]*0.7152f+r[2]*0.0722f,1e-6f);return {l,l,l};}
// I-0144 12.1, D-0339 F2 (the far light; rt-fog-far-light.flag, a bounded run's test flag, off by default; none in a cutscene's frame; step 1's arms i144-fd1 to fd4: the Road's
// far veil is the fog's in-scattered light at distance, not the GI): fog_dims.w's bit (rt_reflect.hlsl's RT_FOG_FAR_LIGHT, compared by the build). FogEval holds each term's
// lit colour rho x J, past kRtFogFarLightNear metres along the pixel's ray, to at most the Rec. 709 luminance of rho x ref (DS3's own veil, its albedo bound applied), the
// colour's hue kept: (rho x J) x lerp(1, min(1, Y(rho x ref) / Y(rho x J)), s), s = saturate((r - kRtFogFarLightNear) / kRtFogFarLightSpan). The far plane takes DS3's veil level
// where the traced light is brighter (the step review's M1: the level of the coloured product, not of J alone, which would leave rho's hue against J's off DS3's level), a far
// cell in shadow keeps its darker light, nothing changes before kRtFogFarLightNear (the near shafts). Not the forward rows' fog (rt-fog-forward, a test tool: no pixel distance
// there; the step review's L2, a named limit). `lit` = rho x J, `own` = rho x ref, per channel.
inline constexpr uint32_t kRtFogFarLight=0x2000000;
inline constexpr float kRtFogFarLightNear=40.0f,kRtFogFarLightSpan=80.0f;
// I-0144 12.1, D-0339 F7 (a default since 2026-12-06 on Thomas's word, no-rt-fog-contrast.flag the way back, a bounded run's test flag; in a cutscene's frame too since 2026-12-06 12:02 (Thomas's « Oui »); only with the traced fog): DS3's Contrast in the traced fog. The
// original composite (GXLightComposite_ppo, study/DS3-FOG-AND-LIGHT-CREATORS.md §1.2) colours each term's fog FogCol x (1 + Contrast x (L - 1)), L the lit pixel's luminance (the weights
// kRtFogContrastLuma*), Contrast the record's row 1.w (distance) and row 4.w (height): a dark wall takes a dark fog, so a far silhouette stays drawn. fog_apply, blended onto the lit HDR,
// cannot read that pixel: under the flag the lit HDR is copied before it (the rt_fog_lit_copy pass, keyed by its declaration rt_fog_lit (scene_pass_frame.cpp's graph Declare, no bit)) and FogEval multiplies each term's colour by
// RtFogContrastFactor(Contrast, L), held at 0 or above (DS3's lerp has no floor; inert in DS3's data: the 728 Fog rows of the 168 GPARAM dumps hold Contrast 0 to 1, so
// 1 + C (L - 1) >= 1 - C >= 0 for L >= 0). The measure behind it: RESULT « D-0339 F7 », `evidence/I-0144/artifacts/tranche-6/contrast-f7/road-f5a-box.tsv`.
inline constexpr uint32_t kRtFogContrast=0x8000000;
inline constexpr float kRtFogContrastLumaR=0.29891f,kRtFogContrastLumaG=0.58661f,kRtFogContrastLumaB=0.11448f;
// fog_apply's L: the weighted sum held at 0 or above; -1 (no Contrast) on a non-finite pixel.
inline float RtFogContrastLuma(const std::array<float,3>& lit) noexcept {
    if(!std::isfinite(lit[0]) || !std::isfinite(lit[1]) || !std::isfinite(lit[2]))return -1.f;
    return (std::max)(lit[0]*kRtFogContrastLumaR+lit[1]*kRtFogContrastLumaG+lit[2]*kRtFogContrastLumaB,0.f);}
inline float RtFogContrastFactor(float contrast,float luma) noexcept {return luma<0.f?1.f:(std::max)(1.f+contrast*(luma-1.f),0.f);}   // luma -1: no Contrast (FogEval's luma>=0 gate)
inline std::array<float,3> RtFogFarLight(const std::array<float,3>& lit,const std::array<float,3>& own,float r) noexcept {
    const float s=(std::min)((std::max)((r-kRtFogFarLightNear)/kRtFogFarLightSpan,0.f),1.f);
    const float yl=lit[0]*0.2126f+lit[1]*0.7152f+lit[2]*0.0722f,yo=own[0]*0.2126f+own[1]*0.7152f+own[2]*0.0722f;
    const float k=1.f+s*((yl>yo && yl>0.f?yo/yl:1.f)-1.f);return {lit[0]*k,lit[1]*k,lit[2]*k};}
// I-0144 12.1 (Farron's doorway, i144-d35): fog_place's weights of one view sample (rt_reflect.hlsl's RT_FOG_PLACE_FLOOR, compared by the build), its fog's share of the picture as
// FogEval composes it: the distance mean's d (1 - h), the height mean's h, each plus kRtFogPlaceFloor (a view without fog: the area mean). The shader passes d = h = 0
// for a sample whose traced fog the player does not see (no surface, a sky instance's): a shader-only branch, not unit-tested. The place is then the light where the fog is
// seen, not the area mean that let an interior's dark walls set the reference of the fog seen through its doorway.
inline constexpr float kRtFogPlaceFloor=0.0001f;
inline std::array<float,2> RtFogPlaceSampleWeights(float d,float h) noexcept {return {d*(1.f-h)+kRtFogPlaceFloor,h+kRtFogPlaceFloor};}
// RtReflectConstants::fog_dims.w (rt_reflect.hlsl's RT_FOG_RESET ...): bit 1 free (5a's on bit, set and read by nothing, removed in 5b.1), reset (all counts 0 this frame), the uniform law, the identity
// (the means replaced by the reference light), no culling of the hidden cells, the local lights in the medium (kRtFogLocal: by default in play since D-0336, fog_solve; with their shadow ratio since 5b.2, fog_light), a sky instance has a surface slice (kRtFogSky, I-0144 5f: fog_apply's ray only then); bits 8 to 11 the diagnostic view (0 none).
inline constexpr uint32_t kRtFogReset=2,kRtFogUniform=4,kRtFogIdentity=8,kRtFogNoCull=16,kRtFogLocal=32,kRtFogLocalUnshadowed=64,kRtFogSky=0x80,kRtFogViewShift=8,kRtFogViewMask=0xF00;
// I-0144 tranche 5b.2: kRtFogLocalUnshadowed (rt-fog-local-unshadowed.flag, with kRtFogLocal): no shadow ratio, 5b.1's unshadowed term. kRtFogRatioHistory: the shadow ratio's running mean N (PLAN-5B 5b.2).
inline constexpr uint32_t kRtFogRatioHistory=8;
// The distance term's law: the authored amounts (DS3's expression, the flag's base) or the uniform medium (rt-fog-uniform.flag).
enum class RtFogLaw : uint32_t {Authored,Uniform};
// DESIGN §3: a cell about 12 render pixels, multiples of 8 (ER's), 160 x 96 x 64 at 1920 x 1080.
struct RtFogDims {uint32_t width{},height{},depth{};};
inline constexpr RtFogDims RtFogDimsOf(uint32_t render_width,uint32_t render_height) noexcept {
    const auto cells=[](uint32_t pixels,uint32_t low,uint32_t high){const uint32_t n=8u*((pixels+95u)/96u);return n<low?low:n>high?high:n;};
    return {cells(render_width,64,256),cells(render_height,32,144),kRtFogSlices};}
// The slice law z(k) = (zn + o) R^(k / D) - o, R = (zf + o) / (zn + o): the view depth of face k (0 to D; a continuous k is allowed), and
// its inverse, SliceW(z) = log((z + o) / (zn + o)) / log(R), 0 at zn and 1 at zf. Computed in double.
inline float RtFogSliceZ(float k) noexcept {
    const double ratio=(double(kRtFogFar)+kRtFogOffset)/(double(kRtFogNear)+kRtFogOffset);
    return float((double(kRtFogNear)+kRtFogOffset)*std::pow(ratio,double(k)/kRtFogSlices)-kRtFogOffset);}
inline float RtFogSliceW(float z) noexcept {
    const double ratio=(double(kRtFogFar)+kRtFogOffset)/(double(kRtFogNear)+kRtFogOffset);
    return float(std::log((double(z)+kRtFogOffset)/(double(kRtFogNear)+kRtFogOffset))/std::log(ratio));}
// The radical inverse of `index` in `base` (the fog's Halton sequence: bases 2, 3, 5 on the frame's seed).
inline float RtFogHalton(uint32_t index,uint32_t base) noexcept {
    double result=0,fraction=1.0/base;
    for(uint32_t i=index;i;i/=base,fraction/=base)result+=fraction*double(i%base);
    return float(result);}
// Henyey-Greenstein's phase normalised to a mean of 1 over the sphere: Phi(c) = (1 - g^2) / (1 + g^2 - 2 g c)^1.5, c = dot(toward the
// light, the unit vector from the eye to the cell).
inline float RtFogPhase(float g,float c) noexcept {
    const double d=std::max(1.0+double(g)*g-2.0*double(g)*c,1e-6);   // I-0144 12.1 suite 9: the shader's FogPhase floor (g 1, c 1 gave 0 / 0; I-0149 T7a's review)
    return float((1.0-double(g)*g)/std::pow(d,1.5));}
// §5.3 (step 5a.5): direction i of the reference sky's Fibonacci spiral over the upper hemisphere, uniform in solid angle: the height
// (i + 0.5) / 64 (y up), the azimuth i x the golden angle. fog_sky's directions.
inline std::array<float,3> RtFogSkyDirection(uint32_t i) noexcept {
    const double y=(double(i)+0.5)/kRtFogSkyDirections,r=std::sqrt(1.0-y*y),phi=double(i)*2.399963229728653;
    return {float(r*std::cos(phi)),float(y),float(r*std::sin(phi))};}
// §3's cell geometry (CellPoint and VolumeOf, the shaders' twin): a camera's rows (RtViewConstants': right, up, forward, position, the w words
// the near, the far, the two lens scales). CellPoint: the world point of the cell (x, y, k) at the offset f inside it, no jitter; VolumeOf: the
// volume coordinates (u, v, SliceW) of a world point as seen from a camera, `valid` when its view depth passes half the near and the three lie in [0, 1].
struct RtFogCamera {std::array<float,4> right{},up{},forward{},position{};};
inline float RtFogDot3(const std::array<float,4>& a,const std::array<float,3>& b) noexcept {return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];}
inline std::array<float,3> RtFogCellPoint(const RtFogCamera& camera,const RtFogDims& dims,uint32_t x,uint32_t y,uint32_t k,float fx,float fy,float fz) noexcept {
    const float ndc_x=2.f*((float(x)+fx)/float(dims.width))-1.f,ndc_y=1.f-2.f*((float(y)+fy)/float(dims.height));
    const float z=RtFogSliceZ(float(k)+fz),cx=ndc_x/camera.forward[3],cy=ndc_y/camera.position[3];
    std::array<float,3> p{};for(int i=0;i<3;++i)p[i]=camera.position[i]+z*(cx*camera.right[i]+cy*camera.up[i]+camera.forward[i]);
    return p;}
inline bool RtFogVolumeOf(const RtFogCamera& camera,const std::array<float,3>& point,std::array<float,3>& uvw) noexcept {
    const std::array<float,3> c{point[0]-camera.position[0],point[1]-camera.position[1],point[2]-camera.position[2]};
    const float z=RtFogDot3(camera.forward,c);uvw={0.f,0.f,0.f};
    if(!(z>kRtFogNear*0.5f))return false;
    const float ndc_x=RtFogDot3(camera.right,c)/z*camera.forward[3],ndc_y=RtFogDot3(camera.up,c)/z*camera.position[3];
    uvw={(ndc_x+1.f)*0.5f,(1.f-ndc_y)*0.5f,RtFogSliceW(z)};
    return uvw[0]>=0.f && uvw[0]<=1.f && uvw[1]>=0.f && uvw[1]<=1.f && uvw[2]>=0.f && uvw[2]<=1.f;}
inline float RtFogSaturate(float v) noexcept {return v<0.f?0.f:v>1.f?1.f:v;}
// The distance term's amount: `e` the record's ExtFogParam (row 2: a = e[0], DistOffset = e[1], 1 / Dist = e[2]), `x` the horizontal
// distance (the authored law: GXLightComposite's expression, RtForwardFog's), `s` the distance along the ray (the uniform law, whose cap
// is a clamp, not a scale: DESIGN §1 F2).
inline float RtFogDistance(RtFogLaw law,const std::array<float,4>& e,float x,float s) noexcept {
    if(law==RtFogLaw::Uniform)return (std::min)(1.f-std::exp2(-s*e[2]),RtFogSaturate(e[0]));
    return RtFogSaturate(e[0]-e[0]*std::exp2(-(x-e[1])*e[2]));}
// I-0144 tranche 5d (DESIGN-SHAFTS §1): the near medium's transmittance along a ray, `s` the distance along it (measured along the 3D ray, so the medium we add is a sphere; DS3's own fog-free region under its horizontal metric is a vertical cylinder of radius DistOffset, not a sphere): the medium-free sphere of radius DistOffset
// (e[1]) is filled with the record's own starting density, sigma0 = n a ln2 / Dist (a = max(e[0], 0), NOT clamped to 1: DS3's d = sat(a - a P) has the slope a ln2 / Dist just past DistOffset even for a > 1; e[2] = 1 / Dist), so that the medium is continuous at DistOffset at n = 1 on a horizontal ray, where s is DS3's horizontal x (on a slanted ray the sphere's edge at s = DistOffset falls inside DS3's cylinder, x < DistOffset, where DS3's own medium is still 0: a step there, and DS3's slope begins further along the ray; step review 3's L6) (n = 2 and 4 step by design: n sigma0 inside against sigma0 outside):
// exp(-sigma0 min(s, max(DistOffset, 0))). rt_reflect.hlsl's FogNearTransmittance; n 0 gives 1.
inline float RtFogNearTransmittance(const std::array<float,4>& e,float s,float n) noexcept {
    const float sigma0=n*(std::max)(e[0],0.f)*0.69314718f*e[2];
    return std::exp(-sigma0*(std::min)(s,(std::max)(e[1],0.f)));}
// The height term's amount (RtForwardFog's, GXLightComposite's): `h` the record's HeightFogParam (row 3: x, y the base, z the slope,
// w the camera's height when the record was built), `y` the point's height, `camera_y` the frame's camera's.
inline float RtFogHeight(const std::array<float,4>& h,float y,float camera_y) noexcept {
    return RtFogSaturate(RtFogSaturate((y-camera_y+h[3]-h[1])*h[2])*h[0]);}
// The record's colour: the parameter squared (FogRecord's p[0]^2 ... p[14]^2).
inline float RtFogColourOf(float parameter) noexcept {return parameter*parameter;}
// The distance along a ray at which the uniform law reaches its cap a (Dist * log2(1 / (1 - a))); infinite when a >= 1 or a <= 0.
inline float RtFogUniformCap(const std::array<float,4>& e) noexcept {
    const float a=RtFogSaturate(e[0]);return a>0.f && a<1.f && e[2]>0.f?std::log2(1.f/(1.f-a))/e[2]:INFINITY;}
// §6: the means along one column over the slices, front to back. `wdir` the offset a metre of view depth makes (c.x right + c.y up +
// forward: not unit), `eye_y` the camera's height (also the height term's camera_y), `e` and `h` the column's record (rows 2 and 3),
// `light[j]` the cell j's (A rgb, S) and `count[j]` its sample count (null: every cell counted; a cell of count 0 is skipped). Texel j
// of `mean_d` and `mean_h` holds the mean up to the cell's far face, weighted by the distance fog's profile and by the height ramp's;
// `k` the density (fog_medium.z, 1 by default): the profiles of the medium k times as dense. `near_n` (5d, DESIGN-SHAFTS; fog_medium.w, 0 by default; the authored law only): the near medium's factor,
// the authored transmittance a t + 1 - a times RtFogNearTransmittance(e, z |wdir|, n), then ^k; 0 is today's solve. `near_n` is ignored when the matter path is taken (`matter` non-null: the weights come from clear(), the authored distance term alone, as in tranche 5m; the near medium and the matter are not combined, and the startup refuses the pair).
struct RtFogLight {std::array<float,4> value{};};   // rgb the ambient part A, a the sun part S
inline void RtFogSolve(RtFogLaw law,const std::array<float,4>& e,const std::array<float,4>& h,float eye_y,const std::array<float,3>& wdir,
    const std::array<RtFogLight,kRtFogSlices>& light,const std::array<uint8_t,kRtFogSlices>* count,
    std::array<RtFogLight,kRtFogSlices>& mean_d,std::array<RtFogLight,kRtFogSlices>& mean_h,float k=1.f,
    const std::array<float,kRtFogSlices>* matter=nullptr,std::array<float,kRtFogSlices>* ratio=nullptr,float near_n=0.f) noexcept {
    const float horizontal=std::sqrt(wdir[0]*wdir[0]+wdir[2]*wdir[2]),full=std::sqrt(wdir[0]*wdir[0]+wdir[1]*wdir[1]+wdir[2]*wdir[2]);
    const auto transmittance=[&](uint32_t face){const float z=RtFogSliceZ(float(face)),x=z*horizontal,s=z*full;
        if(law==RtFogLaw::Uniform){const float t=(std::max)(std::exp2(-s*e[2]),1.f-RtFogSaturate(e[0]));return k==1.f?t:std::pow(t,k);}
        const float p=std::exp2(-(std::max)(x-e[1],0.f)*e[2]),t=(std::max)(p,1.f-1.f/(std::max)(e[0],1.f));
        if(near_n>0.f){const float full_t=RtFogSaturate(e[0]*t+1.f-e[0])*RtFogNearTransmittance(e,s,near_n);return k==1.f?full_t:std::pow(full_t,k);}   // 5d: (a t + 1 - a) T_near, then ^k (rt_reflect.hlsl's FogTransmittance)
        return k==1.f?t:std::pow(RtFogSaturate(e[0]*t+1.f-e[0]),k);};   // the density k: (1 - d)^k, 1 - d = a t + 1 - a (rt_reflect.hlsl's FogTransmittance)
    const auto ramp=[&](uint32_t face){const float a=RtFogHeight(h,eye_y+RtFogSliceZ(float(face))*wdir[1],eye_y);
        return k==1.f?a:1.f-std::pow(RtFogSaturate(1.f-a),k);};   // FogRamp's FogDense
    // I-0144 tranche 5m (DESIGN-MATTER §2; `matter` the density factor m of each cell, null: today's solve, unchanged): Clear(z) the transmittance the authored distance
    // term leaves along the column, (a t + 1 - a)^k (uniform: t^k), tau its optical depth; the cells' own depth tau' accumulates m_j times the authored increment, the
    // weights are T'_j - T'_(j+1), T' = exp(-tau'); `ratio` (null: none) takes R_j = tau'_(j+1) / tau(z_(j+1)), m_j where that tau is below 1e-6.
    const auto clear=[&](uint32_t face){const float z=RtFogSliceZ(float(face)),x=z*horizontal,s=z*full;
        if(law==RtFogLaw::Uniform){const float t=(std::max)(std::exp2(-s*e[2]),1.f-RtFogSaturate(e[0]));return k==1.f?t:std::pow(t,k);}
        const float p=std::exp2(-(std::max)(x-e[1],0.f)*e[2]),t=(std::max)(p,1.f-1.f/(std::max)(e[0],1.f)),c=RtFogSaturate(e[0]*t+1.f-e[0]);
        return k==1.f?c:std::pow(c,k);};
    const auto tau_of=[&](uint32_t face){return -std::log((std::max)(clear(face),1e-6f));};
    float tau_here=matter?tau_of(0):0.f,tau_prime=tau_here;   // the first 0.5 m (the eye to the first face) keep the authored amount: tau' starts at tau(z_0), so that m = 1 gives R = 1 under the uniform law too
    std::array<float,4> sum_d{},sum_h{};float weight_d=0,weight_h=0;
    for(uint32_t j=0;j<kRtFogSlices;++j){
        const auto& l=light[j].value;
        float wd_matter=0;
        if(matter){const float tau_next=tau_of(j+1),delta=(*matter)[j]*(tau_next-tau_here),next=tau_prime+delta;
            wd_matter=std::exp(-tau_prime)*-std::expm1(-delta);if(ratio)(*ratio)[j]=tau_next<1e-6f?(*matter)[j]:next/tau_next;
            tau_prime=next;tau_here=tau_next;}
        if(!count || (*count)[j]){
            const float wd=matter?wd_matter:transmittance(j)-transmittance(j+1),wh=(std::max)(ramp(j+1)-ramp(j),0.f)+(j==0?ramp(0):0.f);
            for(int c=0;c<4;++c){sum_d[c]+=l[c]*wd;sum_h[c]+=l[c]*wh;}
            weight_d+=wd;weight_h+=wh;}
        for(int c=0;c<4;++c){mean_d[j].value[c]=weight_d>1e-6f?sum_d[c]/weight_d:l[c];mean_h[j].value[c]=weight_h>1e-6f?sum_h[c]/weight_h:l[c];}}}
// I-0144 tranche 5 (the pilot's decision, step 5a.7; fog_light's history read): the previous light read as a manual trilinear over the 8 texels around
// the cell's reprojected centre, each weight multiplied by (that texel's count > 0) and renormalised by their sum; the previous count the same weighted
// mean of the counts; no valid neighbour: count 0 and a zero value. A texel with a non-finite value component is not valid either (the HLSL read's all(isfinite(value))). A texel holding no sample (a voided, a hidden or a new cell) so does not darken the
// result beside a lit one. Corner i: bit 0 the x neighbour, bit 1 y, bit 2 z; `t` the fractions (0 the base texel).
struct RtFogHistory {std::array<float,4> value{};float count{};};
inline RtFogHistory RtFogHistoryOf(const std::array<std::array<float,4>,8>& light,const std::array<float,8>& count,const std::array<float,3>& t) noexcept {
    RtFogHistory result{};float weight_sum=0;
    for(int corner=0;corner<8;++corner){
        if(!(count[corner]>0.f))continue;
        if(!(std::isfinite(light[corner][0]) && std::isfinite(light[corner][1]) && std::isfinite(light[corner][2]) && std::isfinite(light[corner][3])))continue;
        const float weight=((corner&1)?t[0]:1.f-t[0])*((corner&2)?t[1]:1.f-t[1])*((corner&4)?t[2]:1.f-t[2]);
        for(int c=0;c<4;++c)result.value[c]+=light[corner][c]*weight;
        result.count+=count[corner]*weight;weight_sum+=weight;}
    if(weight_sum>0.f){for(int c=0;c<4;++c)result.value[c]/=weight_sum;result.count/=weight_sum;}
    else result={};
    return result;}
// §4 point 2 (step 5a.6): a hidden cell keeps its history with its count minus one, at least 0.
inline float RtFogHiddenCount(float count) noexcept {return count>1.f?count-1.f:0.f;}
// I-0144 tranche 5b.2 (the step review's L7; rt_reflect.hlsl's FogRatioHistory and fog_light's ratio update, mirrored): the local lights' shadow ratio, a pair
// (the ratio, its count). Its history: the 8 texels around the reprojected centre, each weight times (its count > 0 and both values finite), renormalised; no
// valid texel: (1, 0). Its step: a drawn visibility `seen` (0 or 1; below 0 none drawn) raises the count to at most `n` and moves the ratio by 1 / count
// toward it; a hidden cell without a draw loses one of its count, at least 0; stored as (1, 0) once its count is 0 (fog_solve's ratio is then 1).
struct RtFogRatio {float ratio{1.f};float count{};};
inline RtFogRatio RtFogRatioHistoryOf(const std::array<RtFogRatio,8>& texels,const std::array<float,3>& t) noexcept {
    float weight_sum=0,ratio=0,count=0;
    for(int corner=0;corner<8;++corner){const auto& texel=texels[corner];
        if(!(texel.count>0.f) || !std::isfinite(texel.ratio) || !std::isfinite(texel.count))continue;
        const float weight=((corner&1)?t[0]:1.f-t[0])*((corner&2)?t[1]:1.f-t[1])*((corner&4)?t[2]:1.f-t[2]);
        ratio+=texel.ratio*weight;count+=texel.count*weight;weight_sum+=weight;}
    return weight_sum>0.f?RtFogRatio{ratio/weight_sum,count/weight_sum}:RtFogRatio{};}
inline RtFogRatio RtFogRatioStep(RtFogRatio r,float seen,bool hidden,uint32_t n) noexcept {
    if(seen>=0.f){r.count=(std::min)(r.count+1.f,float((std::max)(n,1u)));r.ratio+=(seen-r.ratio)*(1.f/r.count);}   // lerp(x, seen, 1 / count), the shader's
    else if(hidden)r.count=(std::max)(r.count-1.f,0.f);
    return r.count>0.f?r:RtFogRatio{};}
// Step 5a.7 (the step review's point 5): the albedo bound's count, on the CPU, per sampling. A set's rho before the bound is the record's colour over the
// reference light per channel, J_ref = max(Col0 / 4 + the reference sky, 1e-6) (fog_apply's); the bound is met when its largest channel exceeds `bound`.
// `RtFogRhoRow`: one distinct record's FogCol.rgb, the Col0.rgb of its first set and the resulting rho (unbounded). `RtFogAlbedo`: the sets examined, the
// sets whose FogCol (row 1) and whose HeightFogCol (row 4) meet the bound, the rows kept (16 at most), the reference sky used, `serial` the sampling's number.
struct RtFogRhoRow {std::array<float,3> fog_col{},col0{},rho{};};
struct RtFogAlbedo {uint32_t sets{},met{},met_height{},rows_used{};uint64_t serial{};std::array<float,3> sky{};std::array<RtFogRhoRow,16> rows{};bool by_place{};float bound{};};   // by_place (12.1 step 3): rho against the place's reference (D-0335's default), not Col0 / 4 + sky; bound: the albedo bound counted against (the shader's)
inline std::array<float,3> RtFogRhoOf(const std::array<float,3>& colour,const std::array<float,3>& col0,const std::array<float,3>& sky) noexcept {
    std::array<float,3> rho{};
    for(int c=0;c<3;++c)rho[c]=colour[c]/(std::max)(col0[c]*0.25f+sky[c],1e-6f);
    return rho;}
inline bool RtFogBoundMet(const std::array<float,3>& rho,float bound) noexcept {return (std::max)(rho[0],(std::max)(rho[1],rho[2]))>bound;}
// §5.3: the lit fog colour of a pixel: the record's colour times the ratio of the light its path receives to the area's open-air
// reference light, per channel, the ratio bounded (max over channels at most `bound`: scaled down together). `light` and `reference` the
// two lights (Col0 x mean S + mean A and Col0 / 4 + sky_ref).
inline std::array<float,3> RtFogLitColour(const std::array<float,3>& record,const std::array<float,3>& light,const std::array<float,3>& reference,float bound) noexcept {
    double rho[3];double top=0;
    for(int c=0;c<3;++c){rho[c]=double(record[c])/(std::max<double>)(reference[c],1e-6);top=(std::max)(top,rho[c]);}
    const double scale=top>bound?double(bound)/top:1.0;
    return {float(rho[0]*scale*light[0]),float(rho[1]*scale*light[1]),float(rho[2]*scale*light[2])};}
// §5.5: what fog_apply returns, rgb (C_d d (1 - h) + C_h h) and alpha ((1 - d)(1 - h)), blended ONE, SRC_ALPHA onto the lit colour c:
// out = c (1 - d)(1 - h) + C_d d (1 - h) + C_h h, the composite's two lerps in its order (Contrast 0). Not mirrored: a sky instance's surface past the
// volume (I-0144 5f, RT_INSTANCE_SKY), for which fog_apply returns (0, 0, 0, 1), the lit colour kept (step review 4's L2).
inline std::array<float,4> RtFogOutput(float d,float h,const std::array<float,3>& colour_d,const std::array<float,3>& colour_h) noexcept {
    return {colour_d[0]*(d*(1.f-h))+colour_h[0]*h,colour_d[1]*(d*(1.f-h))+colour_h[1]*h,colour_d[2]*(d*(1.f-h))+colour_h[2]*h,(1.f-d)*(1.f-h)};}
inline std::array<float,3> RtFogBlend(const std::array<float,3>& lit,const std::array<float,4>& applied) noexcept {
    return {lit[0]*applied[3]+applied[0],lit[1]*applied[3]+applied[1],lit[2]*applied[3]+applied[2]};}
// I-0144 tranche 5m (DESIGN-MATTER, the fog's matter; rt_reflect.hlsl's RT_FOG_*, compared by the build): the mode bits of the matter's levers in fog_dims.w (bounded runs' test flags: rt-fog-noise,
// rt-fog-noise-strong (with the noise's bit), rt-fog-ground, rt-fog-self-shadow; rt-fog-matter sets the first three), the noise's amplitude A (0.8, 1.0 strong), the first octave's lattice wavelength
// (metres) and the ratio of the next (2.7), the octaves' gain, the ground ray's reach (12 m), the layer's top (1 m: 1.7 m, a standing eye's height, until 2026-11-30, held nearly every low view ray's path, the third-person camera riding about 2 m up) and the density's e-folding (H = 1 / ln 2.5 = 1.091 m), its bounds (1, 2.5), the view depths over which it fades
// to 1 (80 to 160 m), the factor m's upper bound; the wind W (m/s) and the third octave's rise.
inline constexpr uint32_t kRtFogNoise=0x1000,kRtFogGround=0x2000,kRtFogSelfShadow=0x4000,kRtFogNoiseStrong=0x8000;
inline constexpr uint32_t kRtFogNoiseSize=64,kRtFogNoisePeriod=8,kRtFogOctaves=3;   // the texture's size, its period in lattice cells, the octaves
inline constexpr float kRtFogNoiseA=0.8f,kRtFogNoiseAStrong=1.0f,kRtFogGain=0.5f,kRtFogLambda=24.0f,kRtFogLacunarity=2.7f,kRtFogGroundTMax=12.0f,kRtFogGroundEye=1.0f,kRtFogGroundScale=1.091357f,
    kRtFogGroundLow=1.0f,kRtFogGroundHigh=2.5f,kRtFogGroundFade0=80.0f,kRtFogGroundFade1=160.0f,kRtFogMMax=4.0f,kRtFogWind=0.8f,kRtFogRise=0.15f;
// The octaves' fixed rotations (row-major 3 x 3 each: the identity, Rz(37) Ry(21) Rx(53) and Rz(71) Ry(49) Rx(13) degrees; rt_reflect.hlsl's RT_FOG_ROT_NUMBERS, compared by the build) and their
// offsets (in the texture's periods; CPU only, they enter the phases RtFogWindPhase gives the shader), the wind's horizontal direction (x, z) and each octave's factor.
inline constexpr float kRtFogRotNumbers[27]={1.000000f,0.000000f,0.000000f,0.000000f,1.000000f,0.000000f,0.000000f,0.000000f,1.000000f,
    0.745590f,-0.133608f,0.652874f,0.561843f,0.652874f,-0.508025f,-0.358368f,0.745590f,0.561843f,
    0.213592f,-0.866012f,0.452107f,0.620316f,0.477747f,0.622066f,-0.754710f,0.147581f,0.639244f};
inline constexpr float kRtFogOctaveOffsets[3][3]={{0.13f,0.71f,0.37f},{0.58f,0.24f,0.89f},{0.31f,0.93f,0.52f}};
// The self-shadow's samples toward the sun (metres) and the widths they stand for (rt_reflect.hlsl's RT_FOG_SHADOW_STEPS and RT_FOG_SHADOW_WIDTHS, compared by the build): each step the middle of its width, 24 m in all.
inline constexpr float kRtFogShadowSteps[4]={1.5f,4.5f,9.0f,18.0f},kRtFogShadowWidths[4]={3.0f,3.0f,6.0f,12.0f};
inline constexpr float kRtFogWindDirection[2]={0.8f,0.6f},kRtFogWindFactors[3]={1.0f,1.6f,2.4f};
// The octave o's lattice wavelength (metres): 24 / 2.7^o.
inline float RtFogOctaveLambda(uint32_t octave) noexcept {return float(double(kRtFogLambda)/std::pow(double(kRtFogLacunarity),double(octave)));}
// The wind phase of the octave o at the game's time t (seconds), the offset included: the fractional part, in the texture's periods (one period 8 lattice cells), of the octave's offset
// minus R_o (W_o t) / (8 lambda_o) (the shader samples N(R_o P / (8 lambda_o) + phase) = N(R_o (P - W_o t) / (8 lambda_o)): a feature moves along +W_o, the third octave's rising), W_o the wind (horizontal, direction x factor; the third octave rising by 0.15 m/s), wrapped in double from the float time the renderer has (the time itself is a float, so a session of many hours moves the drift in steps: its own precision, not this function's); the shader adds it to
// R_o P / (8 lambda_o).
inline std::array<float,3> RtFogWindPhase(uint32_t octave,double t) noexcept {
    const double w[3]={double(kRtFogWind)*kRtFogWindFactors[octave]*kRtFogWindDirection[0],octave==2?double(kRtFogRise):0.0,double(kRtFogWind)*kRtFogWindFactors[octave]*kRtFogWindDirection[1]};
    const double scale=1.0/(double(kRtFogNoisePeriod)*double(RtFogOctaveLambda(octave)));
    std::array<float,3> phase{};
    for(int i=0;i<3;++i){const double drift=(double(kRtFogRotNumbers[9*octave+3*i])*w[0]+double(kRtFogRotNumbers[9*octave+3*i+1])*w[1]+double(kRtFogRotNumbers[9*octave+3*i+2])*w[2])*t*scale,moved=double(kRtFogOctaveOffsets[octave][i])-drift;
        phase[i]=float(moved-std::floor(moved));}
    return phase;}
// The ground layer's factor g(y) at the distance y down to the surface below (12 on a miss): g = clamp(exp(-(y - 1) / H), 1, 2.5), H = 1 / ln 2.5: 2.5 at the surface, the authored density from the layer's top (1 m) up, never below it.
inline float RtFogGroundFactor(float y) noexcept {
    const float g=std::exp(-(y-kRtFogGroundEye)/kRtFogGroundScale);return g<kRtFogGroundLow?kRtFogGroundLow:g>kRtFogGroundHigh?kRtFogGroundHigh:g;}
// The same faded to 1 between the view depths 80 and 160 m (z the cell's view depth).
inline float RtFogGroundFaded(float y,float z) noexcept {
    const float w=RtFogSaturate((z-kRtFogGroundFade0)/(kRtFogGroundFade1-kRtFogGroundFade0));return RtFogGroundFactor(y)*(1.f-w)+w;}
// The tileable 3D gradient noise (Perlin's improved gradients on a lattice of 8 cells a side, a fixed hash: the seed), at the lattice point (x, y, z) (period 8 on each axis).
inline uint32_t RtFogNoiseHash(uint32_t x,uint32_t y,uint32_t z) noexcept {
    uint32_t h=0x9E3779B1u^(x*0x85EBCA6Bu)^(y*0xC2B2AE35u)^(z*0x27D4EB2Fu);h^=h>>15;h*=0x2C1B3C6Du;h^=h>>12;h*=0x297A2D39u;h^=h>>15;return h;}
inline double RtFogNoiseRaw(double x,double y,double z) noexcept {
    const double fx=std::floor(x),fy=std::floor(y),fz=std::floor(z);
    const double rx=x-fx,ry=y-fy,rz=z-fz;
    const auto cell=[](double v){const int64_t i=int64_t(v)%int64_t(kRtFogNoisePeriod);return uint32_t(i<0?i+int64_t(kRtFogNoisePeriod):i);};
    const uint32_t ix=cell(fx),iy=cell(fy),iz=cell(fz),jx=(ix+1)%kRtFogNoisePeriod,jy=(iy+1)%kRtFogNoisePeriod,jz=(iz+1)%kRtFogNoisePeriod;
    const auto fade=[](double t){return t*t*t*(t*(t*6.0-15.0)+10.0);};
    const auto gradient=[&](uint32_t gx,uint32_t gy,uint32_t gz,double dx,double dy,double dz){
        switch(RtFogNoiseHash(gx,gy,gz)%12u){
            case 0:return dx+dy;case 1:return -dx+dy;case 2:return dx-dy;case 3:return -dx-dy;
            case 4:return dx+dz;case 5:return -dx+dz;case 6:return dx-dz;case 7:return -dx-dz;
            case 8:return dy+dz;case 9:return -dy+dz;case 10:return dy-dz;default:return -dy-dz;}};
    const double u=fade(rx),v=fade(ry),w=fade(rz);
    const auto lerp=[](double a,double b,double t){return a+(b-a)*t;};
    const double x00=lerp(gradient(ix,iy,iz,rx,ry,rz),gradient(jx,iy,iz,rx-1,ry,rz),u),x10=lerp(gradient(ix,jy,iz,rx,ry-1,rz),gradient(jx,jy,iz,rx-1,ry-1,rz),u),
        x01=lerp(gradient(ix,iy,jz,rx,ry,rz-1),gradient(jx,iy,jz,rx-1,ry,rz-1),u),x11=lerp(gradient(ix,jy,jz,rx,ry-1,rz-1),gradient(jx,jy,jz,rx-1,ry-1,rz-1),u);
    return lerp(lerp(x00,x10,v),lerp(x01,x11,v),w);}
// The noise texture's 64^3 values n, x fastest then y then z, texel i at the lattice coordinate 8 i / 64: the raw noise less its mean over the texture, divided by the largest |value| (so
// that max |n| = 1 and the mean is 0). RtFogNoiseBytes stores (n + 1) / 2 as R8_UNORM.
inline std::vector<float> RtFogNoiseValues() {
    const uint32_t size=kRtFogNoiseSize;std::vector<double> raw(size_t(size)*size*size);double sum=0;
    const double step=double(kRtFogNoisePeriod)/double(size);
    for(uint32_t z=0;z<size;++z)for(uint32_t y=0;y<size;++y)for(uint32_t x=0;x<size;++x){const double v=RtFogNoiseRaw(x*step,y*step,z*step);raw[(size_t(z)*size+y)*size+x]=v;sum+=v;}
    const double mean=sum/double(raw.size());double top=0;for(auto& v:raw){v-=mean;top=(std::max)(top,std::fabs(v));}
    std::vector<float> values(raw.size());for(size_t i=0;i<raw.size();++i)values[i]=float(raw[i]/top);
    return values;}
// I-0144 12.1, D-0339 F5 (Thomas 2026-12-05 18:30, « de la poussière environnante dans les intérieurs fermés et sombres », 18:31 « Typiquement les grandes archives »; PLAN-D0339; bounded runs'
// test flags rt-fog-dust, rt-fog-dust-2, rt-fog-dust-4, off by default): the dust of closed places, a medium of its own added to DS3's (matter, not a light). fog_dims.w's level
// (mode & kRtFogDustMask) >> kRtFogDustShift, 0 none, 1 to 3 the extinction kRtFogDustSigma x 1, 2, 4 a metre (RtFogDustLevel); none in a cutscene's frame (D-0334, the scenes faithful).
// The place's openness: the share of fog_sky's 64 upward rays from the camera that meet no surface the view keeps before the sky (the walls' ray; the step review's H1: SkyRadiance alone saw
// the sky through the walls), smoothed as the reference sky (1 / kRtFogSkySmooth a frame; taken whole on its first write and on a cut), written only with the dust's or the motes' bits, at the sky
// buffer's byte kRtFogOpenByte as 1 + the openness (0, the buffer's creation, unwritten: RtFogOpenRead gives 1, open, no dust; 1 where the rays are not traced); the dust's share of its level RtFogDustClosed(open): 1 below kRtFogOpenLo, 0 above kRtFogOpenHi, linear
// between. The dust's density at a point: level x sigma x closed x max(0, 1 + kRtFogDustA n), n one octave of the noise texture at the wavelength kRtFogDustLambda (metres; faded out as
// FogNoiseValue's octaves where its lattice cell is not twice the fog cell's extent, n then 0: the far dust uniform), drifting at kRtFogDustWind m/s along the wind's direction, its phase
// fog_wind[13..15] (RtFogDustPhase). fog_solve integrates it along each column (RtFogDustSolve: its optical depth and the mean traced light over its weights, into the dust texture); fog_apply
// puts it in front of DS3's medium: out = (DS3's fogged colour) T + kRtFogDustAlbedo J (1 - T), T = exp(-tau) at the pixel's depth: a grey dust lit by the light it receives, its colour
// not DS3's records (they hold no dust); invisible in the dark, seen in the shafts and around the flames.
inline constexpr uint32_t kRtFogDustShift=20,kRtFogDustMask=0x300000,kRtFogOpenByte=60;
inline constexpr float kRtFogDustSigma=0.006f,kRtFogDustA=0.9f,kRtFogDustLambda=2.5f,kRtFogDustWind=0.05f,kRtFogOpenLo=0.02f,kRtFogOpenHi=0.06f,kRtFogDustAlbedo=0.8f,kRtFogDustReach=40.0f,kRtFogDustFade=10.0f;
// The dust's reach (the step review's M3: the camera's openness alone would let a closed room's dust fill the open air seen through its doorway, lit by the
// sun): the extinction x saturate((kRtFogDustReach - d) / kRtFogDustFade), d the cell's distance along the ray (metres): whole to 30 m, none past 40 m.
// Applied per fog cell at its centre's distance (a cell straddling 40 m keeps a little dust up to its far face).
inline float RtFogDustReach(float d) noexcept {const float f=(kRtFogDustReach-d)/kRtFogDustFade;return f<0.f?0.f:f>1.f?1.f:f;}
// The openness from the stored word (1 + openness once written; below 1, unwritten or not finite: 1, open).
inline float RtFogOpenRead(float stored) noexcept {return stored>=1.f && stored<=2.f?stored-1.f:1.f;}
static_assert(kRtFogOpenByte>=kRtFogPlaceSamplesByte+4 && kRtFogOpenByte+4<=kRtFogSkyBytes);
// D-0339 F3's RCA (rt_reflect.hlsl's FogMediumCol0): the medium's Col0 (the dust's, the mist's and the grains' sun colour in fog_solve), one for the view: fog_sky's mean of the
// Col0 of the surfaces at fog_place's grid, smoothed as the sky, at the sky buffer's byte kRtFogMediumCol0Byte (rgb, then 1 once written); written with the dust, the mist or the grains.
inline constexpr uint32_t kRtFogMediumCol0Byte=64;
static_assert(kRtFogMediumCol0Byte>=kRtFogOpenByte+4 && kRtFogMediumCol0Byte+16<=kRtFogSkyBytes);
// I-0144 12.1 suite 8 (rt-fog-roof-check.flag, a bounded run's test tool; the roof step review's M3/M4): fog_roof's value against fog_solve's own FogRoofOf, four uint counters
// from this byte (cumulative from the buffer's creation): the cells compared, those that differ, those whose kind differs, the largest difference between two distances (a float's bits).
inline constexpr uint32_t kRtFogRoofCheckByte=80;
static_assert(kRtFogRoofCheckByte>=kRtFogMediumCol0Byte+16 && kRtFogRoofCheckByte+16<=kRtFogSkyBytes);
inline constexpr float RtFogDustLevel(uint32_t mode) noexcept {const uint32_t k=(mode&kRtFogDustMask)>>kRtFogDustShift;return k?float(1u<<(k-1)):0.f;}
inline float RtFogDustClosed(float open) noexcept {return RtFogSaturate((kRtFogOpenHi-open)/(kRtFogOpenHi-kRtFogOpenLo));}
// The dust's extinction a metre from the noise value n (in [-1, 1]; 0 where faded), the openness and the mode.
inline float RtFogDustSigmaOf(uint32_t mode,float open,float n) noexcept {return RtFogDustLevel(mode)*kRtFogDustSigma*RtFogDustClosed(open)*(std::max)(1.f+kRtFogDustA*n,0.f);}
// The dust's phase at the game's time t (seconds), in the texture's periods: the fractional part of 0.47 - W t d / (8 lambda), d the wind's horizontal direction (x, z; y 0), the identity
// rotation (the shader samples N(P / (8 lambda) + phase)); wrapped in double as RtFogWindPhase.
inline std::array<float,3> RtFogDustPhase(double t) noexcept {
    const double scale=double(kRtFogDustWind)*t/(double(kRtFogNoisePeriod)*double(kRtFogDustLambda)),moved[3]={0.47-scale*kRtFogWindDirection[0],0.47,0.47-scale*kRtFogWindDirection[1]};
    return {float(moved[0]-std::floor(moved[0])),float(moved[1]-std::floor(moved[1])),float(moved[2]-std::floor(moved[2]))};}
// fog_solve's dust along one column, front to back (the shader's twin): `sigma[j]` the dust's extinction a metre at cell j's centre (times RtFogDustReach at the cell centre's distance along the ray, here as there), `length` the metres of path a metre of view depth makes
// (|wdir|), `light[j]` the cell's traced light J (rgb, the set's Col0 x S + A, the local lights in it), `counted[j]` (null: all) whether the cell holds a sample. Texel j: rgb the mean of J over
// the dust's weights up to the cell's far face (T_j (1 - exp(-sigma_j ds_j)), a cell not counted adding its extinction and no light; no weight yet: the cell's own J), a the optical depth up to
// that face. The first 0.5 m (the eye to the first face) hold no dust.
inline void RtFogDustSolve(const std::array<float,kRtFogSlices>& sigma,float length,const std::array<std::array<float,3>,kRtFogSlices>& light,const std::array<uint8_t,kRtFogSlices>* counted,
    std::array<std::array<float,4>,kRtFogSlices>& out) noexcept {
    float tau=0,weight=0;std::array<float,3> sum{};
    for(uint32_t j=0;j<kRtFogSlices;++j){
        const float z0=RtFogSliceZ(float(j)),z1=RtFogSliceZ(float(j+1)),step=sigma[j]*(z1-z0)*length*RtFogDustReach(0.5f*(z0+z1)*length),w=std::exp(-tau)*-std::expm1(-step);
        if(!counted || (*counted)[j]){for(int c=0;c<3;++c)sum[c]+=light[j][c]*w;weight+=w;}
        tau+=step;
        for(int c=0;c<3;++c)out[j][c]=weight>1e-6f?sum[c]/weight:light[j][c];
        out[j][3]=tau;}}
// fog_apply's composite with the dust: DS3's output `applied` (rgb the in-scattering, a the transmittance; RtFogOutput's) behind the dust's (`dust`: rgb its mean J, a its optical depth).
inline std::array<float,4> RtFogWithDust(const std::array<float,4>& applied,const std::array<float,4>& dust) noexcept {
    const float t=std::exp(-dust[3]),s=kRtFogDustAlbedo*(1.f-t);
    return {applied[0]*t+dust[0]*s,applied[1]*t+dust[1]*s,applied[2]*t+dust[2]*s,applied[3]*t};}
// I-0144 12.1, D-0339 F6 (Thomas 2026-12-05 18:33, « Ouais je veux bien les grains »; his reference: fine white grains of one or two pixels, sparse, seen only in a torch's cone; the test flag
// rt-fog-motes, off by default; none in a cutscene's frame): the dust's motes, drawn by fog_apply, no particle system and no asset. The world cut into cubes of kRtFogMoteCell metres; a cube holds a mote with
// the probability kRtFogMoteShare (RtFogMoteHash's x below it; kRtFogMoteShare / cell^3 motes a cubic metre), at a point of the cube (the hash's y, z, w over its middle 70 %), the whole field drifting
// by fog_wind[0..2].w (RtFogMoteDrift: metres, kRtFogMoteDrift m/s along the wind's direction and sinking at a fifth of it, wrapped every kRtFogMoteWrap metres); fog_apply walks the pixel's ray
// through the cubes up to kRtFogMoteReach metres (and the surface), at most kRtFogMoteSteps cubes; a mote at distance t whose distance to the ray is q adds kRtFogMoteGain x J x
// exp(-(q / (kRtFogMoteSize x t x a))^2 / 2), a the pixel's angle (2 / (H x the lens scale)): a grain of about one pixel at any distance, J the DIRECT light at its cell (the sun's share x Col0 and the
// local lights with their shadow ratio; not the ambient: a grain shows where a beam or a flame lights it, unseen in the ambient's dimness), fog_solve's per-cell texture (fog_ratio.w its UAV, fog_noise.w
// its SRV), faded over the last metre of the reach. The place's closedness (F5's) scales the gain: no motes in the open.
inline constexpr uint32_t kRtFogMotes=0x400000,kRtFogMoteSteps=48;
// The motes' gain level (a bounded run's test tool: rt-fog-motes-4.flag, rt-fog-motes-16.flag, rt-fog-motes-fine.flag, each with the motes): (mode & kRtFogMoteGainMask) >> kRtFogMoteGainShift, the gain
// x 1, 4, 16; level 3 the fine arm: x 64 and a mote in up to kRtFogMoteShareFine of a cloud's cubes (RtFogMoteCluster), kept to beams and flames by RtFogMoteBeam (below), each mote's own brightness, twinkle and swirl (RtFogMoteFine*).
// Its history: the bold arm (the coordinator's ask 2026-12-05 21:02: denser, brighter grains), then Thomas 2026-12-06 00:24 on its sheets, « on dirait de la neige »
// (cmsg_01WS3kM3ZoUH1zM6HanT1et64ZHcVUvcJESytAwtoA11fF; 00:25 « la base est plutôt convaincante »): the grains too big, too even, too white; real dust is tiny faint points of
// varied size and brightness that glint now and then, seen almost only in a beam or against a source: the bold arm replaced by the fine one (no bold left).
inline constexpr uint32_t kRtFogMoteGainShift=23,kRtFogMoteGainMask=0x1800000;
inline constexpr float RtFogMoteGainOf(uint32_t mode) noexcept {const uint32_t k=(mode&kRtFogMoteGainMask)>>kRtFogMoteGainShift;return k==0?1.f:k==1?4.f:k==2?16.f:64.f;}
inline constexpr float kRtFogMoteShareFine=0.9f;   // the swarm (below): the share in a cloud's core
// The fine arm's mote (level 3): u = its hash x over kRtFogMoteShareFine (below the cloud's value, RtFogMoteCluster: the brightest only in the clouds' cores), its brightness kRtFogMoteFineFloor + kRtFogMoteFineTop u^12 (most
// seen, the brightest few percent near 1.75: mean about 0.37, the grains v4: hundreds seen, not a few); its twinkle kRtFogMoteTwinkleBase + kRtFogMoteTwinkleRise g, g = ((1 + sin(time w + 2 pi p)) / 2)^2, w = kRtFogMoteTwinkleRate +
// kRtFogMoteTwinkleSpread r (rad/s), r and p the x and y of the cube's second hash (RtFogMoteFineOwn: the cube moved by kRtFogMoteOwn*): a soft rise and fall, mean about 0.94 (the grains v6: slower and shallower, Thomas « plus fluide »); its size kRtFogMoteSizeFine
// (the grains v3: a soft Gaussian, its sigma in pixels, wider near the eye, RtFogMoteFineSize below; how TAA renders it is for the films to show, not measured); its home over the cube's
// [kRtFogMoteHomeLo, kRtFogMoteHomeLo + kRtFogMoteHomeSpan) of its cube of kRtFogMoteCellFine metres (3 cm of margin) moved by RtFogMoteSwirl (below) and the field's drift times kRtFogMoteDriftFine.
inline constexpr float kRtFogMoteFineFloor=0.25f,kRtFogMoteFineTop=1.5f,kRtFogMoteSizeFine=0.7f,kRtFogMoteSwirl=0.025f,kRtFogMoteHomeLo=0.3f,kRtFogMoteHomeSpan=0.4f,kRtFogMoteDriftFine=10.0f;   // the swarm: 8 cm/s (Thomas 02:23 « plus vite »), 20 cm/s since the grains v6 (06:34 « ça bouge pas assez »); the size 0.7 px since v6 (a sigma under 0.7 pixel pulses as a grain crosses the pixels' centres)
inline constexpr float kRtFogMoteTwinkleRate=0.6f,kRtFogMoteTwinkleSpread=1.0f,kRtFogMoteTwinkleBase=0.75f,kRtFogMoteTwinkleRise=0.5f;   // the grains v3: a soft rise and fall ((1 + sin) / 2)^2, not a glint; v6 slower and shallower (no blink)
inline constexpr int32_t kRtFogMoteOwnX=7919,kRtFogMoteOwnY=104729,kRtFogMoteOwnZ=1299709;
// The swirl's frequencies (rad/m) and rates (rad/s): an ABC flow, each axis the mean of a sine of one other coordinate and a cosine of the third (x: y and z; y: z and x; z: x and y),
// so no axis depends on its own coordinate (divergence-free) and neighbouring motes turn together in eddies; within kRtFogMoteSwirl on each axis. In order: the sines' frequencies (x, y, z),
// their rates, the cosines' frequencies, their rates (rt_reflect.hlsl's RT_FOG_MOTE_SWIRL_K, compared by the build).
inline constexpr float kRtFogMoteSwirlK[12]={2.1f,1.7f,1.9f,4.65f,4.05f,3.45f,1.3f,1.1f,1.5f,2.85f,3.15f,2.55f};   // the swarm: the rates x 5, x 10 since the grains v4 (half the amplitude: about 6 cm/s of eddy kept, the v4 review's M1), x 1.5 since v6 (about 9 cm/s)
inline float RtFogMoteFineBright(float u) noexcept {const float u2=u*u,u4=u2*u2;return kRtFogMoteFineFloor+kRtFogMoteFineTop*u4*u4*u4;}
inline float RtFogMoteFineTwinkle(float time,float rate01,float phase) noexcept {
    const float b=0.5f+0.5f*std::sin(time*(kRtFogMoteTwinkleRate+kRtFogMoteTwinkleSpread*rate01)+6.2831853f*phase),b2=b*b;return kRtFogMoteTwinkleBase+kRtFogMoteTwinkleRise*b2;}
inline std::array<float,3> RtFogMoteSwirl(const std::array<float,3>& p,float time) noexcept {
    const float* k=kRtFogMoteSwirlK;
    return {kRtFogMoteSwirl*0.5f*(std::sin(p[1]*k[0]+time*k[3])+std::cos(p[2]*k[6]+time*k[9])),kRtFogMoteSwirl*0.5f*(std::sin(p[2]*k[1]+time*k[4])+std::cos(p[0]*k[7]+time*k[10])),
        kRtFogMoteSwirl*0.5f*(std::sin(p[0]*k[2]+time*k[5])+std::cos(p[1]*k[8]+time*k[11]))};}
// The fine arm's beam gate (the coordinator's ask 2026-12-05 23:17, i144-fs6: the bold arm ungated, the Grand Archives' hall a uniform field of grains): a grain's light times
// smoothstep(lo, hi, q), q its cell's direct light's Rec. 709 luminance over the cell's ambient's (fog_solve writes the ambient's in the direct volume's .w): kRtFogMoteBeamLo and Hi
// (none below kRtFogMoteBeamLo times the ambient, whole from kRtFogMoteBeamHi times it, 4 and 16 again since the grains v4, 2 and 8 in v3; the coordinator 2026-12-06 00:20 after i144-fs8: at 1 to 4 the Grand Archives' hall kept a spread field outside
// the window's beam), or with kRtFogMoteStrict (rt-fog-motes-strict.flag, with the fine arm only; the coordinator 00:20: « monte encore jusqu'à ce qu'il n'en reste presque plus
// en dehors ») kRtFogMoteBeamStrictLo and Hi. Levels 0 to 2 ungated.
inline constexpr uint32_t kRtFogMoteStrict=0x4000000;
inline constexpr float kRtFogMoteBeamLo=4.0f,kRtFogMoteBeamHi=16.0f,kRtFogMoteBeamStrictLo=12.0f,kRtFogMoteBeamStrictHi=48.0f;
inline float RtFogMoteBeam(float direct_y,float ambient_y,bool strict=false) noexcept {   // a non-finite ambient: 0 (no grain), as the shader
    if(!std::isfinite(ambient_y))return 0.f;
    const float lo=strict?kRtFogMoteBeamStrictLo:kRtFogMoteBeamLo,hi=strict?kRtFogMoteBeamStrictHi:kRtFogMoteBeamHi;
    const float q=direct_y/(std::max)(ambient_y,1e-4f),x=(std::min)((std::max)((q-lo)/(hi-lo),0.f),1.f);return x*x*(3.f-2.f*x);}
inline constexpr float kRtFogMoteCell=0.25f,kRtFogMoteReach=6.0f,kRtFogMoteShare=0.05f,kRtFogMoteSize=0.6f,kRtFogMoteGain=1.0f,kRtFogMoteDrift=0.02f,kRtFogMoteWrap=256.0f;
inline constexpr float RtFogMoteShareOf(uint32_t mode) noexcept {return ((mode&kRtFogMoteGainMask)>>kRtFogMoteGainShift)==3u?kRtFogMoteShareFine:kRtFogMoteShare;}
// The mote hash of an integer cube (x, y, z): four values in [0, 1) (PCG3D, Jarzynski and Olano 2020, the shader's FogMoteHash twin).
inline std::array<float,4> RtFogMoteHash(int32_t x,int32_t y,int32_t z) noexcept {
    uint32_t v[3]={uint32_t(x)*1664525u+1013904223u,uint32_t(y)*1664525u+1013904223u,uint32_t(z)*1664525u+1013904223u};
    v[0]+=v[1]*v[2];v[1]+=v[2]*v[0];v[2]+=v[0]*v[1];v[0]^=v[0]>>16;v[1]^=v[1]>>16;v[2]^=v[2]>>16;v[0]+=v[1]*v[2];v[1]+=v[2]*v[0];v[2]+=v[0]*v[1];
    const uint32_t w=v[0]^v[1]^v[2];
    return {float(v[0]>>8)/16777216.f,float(v[1]>>8)/16777216.f,float(v[2]>>8)/16777216.f,float(w>>8)/16777216.f};}
// The fine arm's second hash of a cube: the hash of the cube moved by kRtFogMoteOwn* (in unsigned arithmetic, as the shader's int3 sum wraps).
inline std::array<float,4> RtFogMoteFineOwn(int32_t x,int32_t y,int32_t z) noexcept {
    return RtFogMoteHash(int32_t(uint32_t(x)+uint32_t(kRtFogMoteOwnX)),int32_t(uint32_t(y)+uint32_t(kRtFogMoteOwnY)),int32_t(uint32_t(z)+uint32_t(kRtFogMoteOwnZ)));}
// D-0339 F6, the swarm (Thomas 2026-12-06 02:23, cmsg_01WS3kM3ZoUH1zM6HanT1et6Xsjp3yrA3GyGiVGajE7Qeq: « plus des artefacts que de la poussière, faudrait les faire bouger plus vite [...] et
// plus les grouper »): the fine arm's motes gathered in clouds. A cube (x, y, z) holds a mote when its hash x is below kRtFogMoteShareFine x RtFogMoteCluster(x, y, z, time): a value noise
// on a lattice of kRtFogMoteClusterCubes cubes (each node the w of the cube hash moved by kRtFogMoteClusterOff*), trilinear with smoothstep weights, sampled kRtFogMoteClusterRise of a node a
// second higher (the clouds sink, about 8 cm/s in the field's frame: 0.16 of a 0.5 m node since the grains v4, 0.08 (4 cm/s) since v6 so that fewer motes are born and die, and form and dissolve as the motes drift through), through smoothstep(kRtFogMoteClusterLo, kRtFogMoteClusterHi); the mote fades in over kRtFogMoteFade of the
// core's share (RtFogMoteFade: no pop as a cloud's edge passes). Its brightness keeps u = x / kRtFogMoteShareFine: the brightest motes in the clouds' cores.
inline constexpr float kRtFogMoteClusterCubes=5.0f,kRtFogMoteClusterLo=0.55f,kRtFogMoteClusterHi=0.7f,kRtFogMoteClusterRise=0.08f,kRtFogMoteFade=0.35f;   // v6: the fade 0.35 (a birth or a death over a wider edge)
inline constexpr int32_t kRtFogMoteClusterOffX=31337,kRtFogMoteClusterOffY=7331,kRtFogMoteClusterOffZ=1013;
inline float RtFogSmoothStep(float lo,float hi,float x) noexcept {const float t=(std::min)((std::max)((x-lo)/(hi-lo),0.f),1.f);return t*t*(3.f-2.f*t);}   // HLSL's smoothstep
inline float RtFogMoteClusterValue(int32_t x,int32_t y,int32_t z,float time) noexcept {   // the value noise before its smoothstep
    const float n[3]={float(x)/kRtFogMoteClusterCubes,float(y)/kRtFogMoteClusterCubes+time*kRtFogMoteClusterRise,float(z)/kRtFogMoteClusterCubes};   // a node every kRtFogMoteClusterCubes cubes
    int32_t b[3]{};float f[3]{};for(int i=0;i<3;++i){const float fl=std::floor(n[i]),t=n[i]-fl;b[i]=int32_t(fl);f[i]=t*t*(3.f-2.f*t);}
    float v=0.f;
    for(int corner=0;corner<8;++corner){
        const float w=((corner&1)?f[0]:1.f-f[0])*(((corner>>1)&1)?f[1]:1.f-f[1])*(((corner>>2)&1)?f[2]:1.f-f[2]);
        v+=w*RtFogMoteHash(int32_t(uint32_t(b[0]+(corner&1))+uint32_t(kRtFogMoteClusterOffX)),int32_t(uint32_t(b[1]+((corner>>1)&1))+uint32_t(kRtFogMoteClusterOffY)),
            int32_t(uint32_t(b[2]+((corner>>2)&1))+uint32_t(kRtFogMoteClusterOffZ)))[3];}
    return v;}
inline float RtFogMoteCluster(int32_t x,int32_t y,int32_t z,float time) noexcept {return RtFogSmoothStep(kRtFogMoteClusterLo,kRtFogMoteClusterHi,RtFogMoteClusterValue(x,y,z,time));}
// D-0339 F6, the grains v3 (Thomas 2026-12-06 03:02, 03:03: « ça fait encore comme des artefacts », « plus petits et plus regroupés aussi, plus nombreux »; the coordinator's reading: a sharp
// one-pixel point that jumps reads as a screen defect): the fine grain a soft Gaussian of kRtFogMoteSizeFine pixels (sigma), wider near the eye (x (1 + kRtFogMoteDefocus) at 0 m, none
// past kRtFogMoteFocusNear metres: out of focus), its peak x (kRtFogMoteSizeRef / size)^2 at most 1 (a wider grain dimmer); drawn along its path
// over a short blur (v3's; removed at 12.1's optimisation pass, v4 drawing one sharp tap); the twinkle
// a soft rise and fall; denser, smaller clouds (kRtFogMoteShareFine, kRtFogMoteCluster*); the beam gate lowered to 2..8 (raised again in v4, below). GPU: rt_reflect.hlsl's FogMotes.
// D-0339 F6, the grains v4 (Thomas 2026-12-06 05:39, cmsg_01WS3kM3ZoUH1zM6HanT1et6Ddtta59sN5RDnjnrkQobc3: « beaucoup moins flous, plus denses et compactés, et augmenter leur nombre »; the
// coordinator with his yes: hundreds of tiny sharp points, close, lit only in the beam or by the flame, black around): no motion blur (one tap), a defocus only within
// kRtFogMoteFocusNear (0.5 m), the fine arm's own cube of kRtFogMoteCellFine metres (15.6 times the cubes of kRtFogMoteCell), walked to kRtFogMoteReachFine metres in at most
// kRtFogMoteStepsFine cubes (since the grains v5, to kRtFogMoteReachFine + kRtFogMoteSeam, below); clouds of kRtFogMoteClusterCubes cubes (0.5 m), the beam gate 4..16 again, the brightness's floor raised.
inline constexpr float kRtFogMoteCellFine=0.1f,kRtFogMoteReachFine=4.0f;
inline constexpr uint32_t kRtFogMoteStepsFine=128;
// The grains v5 (the Dungeon's film of v4, run i144-fg6: the flame 4 to 5 m from the camera, past kRtFogMoteReachFine, so the grains filled only the space between the camera and the
// character): the fine arm's far band, cubes of kRtFogMoteCellFar metres (twice kRtFogMoteCellFine) from kRtFogMoteReachFine to kRtFogMoteReachFar, at most kRtFogMoteStepsFar; each
// keeps the mote of one of its eight sub-cubes of kRtFogMoteCellFine, picked by the hash of the cube moved by kRtFogMoteFar* (the same mote the near band draws there: the v5 review's M1,
// no pop at the seam); the near band walks to kRtFogMoteReachFine + kRtFogMoteSeam, a kept mote its own to kRtFogMoteReachFine, the others faded out over kRtFogMoteReachFine
// +- kRtFogMoteSeam; the fade over the far band's last metre. From about 2.9 m (1080p, v6's 0.7 px; 4 m at v5's 0.5) a grain's footprint passes the margin a swirled mote keeps from its cube's faces: where
// it does, in either band, a cube visited also takes the motes of its face, edge and corner neighbours on the sides the ray passes within that footprint of, a mote counted only from the cube
// holding its nearest ray point (rt_reflect.hlsl's FogMotes; the v5 reviews' M1, the fourth's H1 and M1). The footprint kRtFogMoteFootprint sigmas: the cut kRtFogMoteCut (3.32 sigmas) within it.
inline constexpr float kRtFogMoteCellFar=0.2f,kRtFogMoteReachFar=10.0f,kRtFogMoteSeam=0.5f,kRtFogMoteCut=0.004f,kRtFogMoteFootprint=3.4f;
inline constexpr uint32_t kRtFogMoteStepsFar=64;
inline constexpr int32_t kRtFogMoteFarX=92821,kRtFogMoteFarY=68917,kRtFogMoteFarZ=40503;
inline constexpr float kRtFogMoteSizeRef=0.5f,   // v6: v5's in-focus energy (size^2 x peak 0.25) kept at the size 0.7 (its step review's M1)
    kRtFogMoteDefocus=1.0f,kRtFogMoteFocusNear=0.5f;
inline float RtFogMoteFineSize(float tm) noexcept {return kRtFogMoteSizeFine*(1.f+kRtFogMoteDefocus*(std::min)((std::max)((kRtFogMoteFocusNear-tm)/kRtFogMoteFocusNear,0.f),1.f));}
inline float RtFogMoteFade(float hash_x,float cluster) noexcept {return (std::min)((std::max)((kRtFogMoteShareFine*cluster-hash_x)/(kRtFogMoteFade*kRtFogMoteShareFine),0.f),1.f);}
// D-0339 (Thomas 2026-12-06 02:24, cmsg_01WS3kM3ZoUH1zM6HanT1et6CvA66CJfvzE66RAJ5FgGXH: « je pensais plutôt à l'intérieur des bâtiments, pas dehors »; rt-fog-covered.flag, a bounded run's
// test flag with the dust or the fine arm, none in a cutscene's frame): the dust and the fine arm's motes only where covered. The dust: the ray straight up from a cell's point meets, within
// kRtFogCoverReach metres, a surface the view keeps that is not a sky's (rt_reflect.hlsl's FogCovered, cut-outs a cover, a ray a dust cell within the dust's reach). The motes (12.1 suite 11,
// the grains only indoors: Thomas's « intérieurs en bois comme les archives », the single ray let run i144-fg12's grains into the Archives' courtyard): the mist's roof rule at the grain's
// own point (FogPointRoofed: an opaque roof over the point and over a side point on each world axis, kRtFogCoverSpread, kRtFogCoverInset; cut-outs no roof) after four rays tilted
// kRtFogMoteConeSin off straight up (FogMoteEnclosed: the roof rule alone let the grains under the courtyard's cornice, run i144-gs1-archives-hall-nat), one to thirteen rays a pixel
// for each grain that would be added there, drawn or not (the verdict made again in every pixel of its footprint). GPU only, no twin. The place's closedness (the camera's) still gates both. The mist's and the banks' roof test, a default, is that rule from the cell's seen air (FogCellCovered,
// below), so with this flag one cell may be covered for the dust and not for the mist.
inline constexpr uint32_t kRtFogCovered=0x10000000;
// D-0339 F6, the grains v6 (Thomas 2026-12-06 06:36, cmsg_01WS3kM3ZoUH1zM6HanT1et6P7qGw7fW29NcgbggfbYoCW: « je préfère que ça soit concentré dans des intérieurs en bois comme
// les archives »): the motes only in the listed map areas, by the view's ShadowParam keys (A or B: the view context's +0x3FA8 and +0x3FB0). A map's key reads 1AABBxxxx
// there (OBSERVED, run i144-fg8: 134010000 in the Grand Archives' library, 135000000 at the Cleansing Chapel, 140000000 at Firelink; the light keys' AABBxxxx accepted too);
// a cutscene file's area (2xxxxxxxx), 0xFFFFFFFF (no key) or none is no place. The Grand Archives (m34_01) alone for now; another place is one more AABB here.
inline constexpr uint32_t kRtFogMotePlaces[]={3401u};
inline constexpr uint32_t RtFogAreaAabb(uint32_t area) noexcept {   // a view key's map block AABB (1AABBxxxx and AABBxxxx alike), 0 for none (a cutscene file's area 2xxxxxxxx, no key)
    return area<1000000u || area>=200000000u?0u:(area/10000u)%10000u;}
inline constexpr bool RtFogMotePlace(uint32_t area) noexcept {
    const uint32_t aabb=RtFogAreaAabb(area);
    for(const uint32_t place:kRtFogMotePlaces)if(aabb && place==aabb)return true;
    return false;}
inline constexpr float kRtFogCoverReach=60.0f;   // the cover's reach, the test flag's and the mist's and banks' roof test's (a default)
inline constexpr float kRtFogCoverClear=1.0f;   // the roof test's least distance off the plane of the column's surface, metres
inline constexpr float kRtFogCoverSpread=1.5f;   // the roof test's side points off its point, metres: covered when its ray and a side point on each world axis (kRtFogCoverInset short of a surface stopping its path) meet a roof
inline constexpr float kRtFogCoverInset=0.1f;   // a stopped side point's distance short of the stop, metres; a stop within it takes the point's own answer (no side ray)
inline constexpr float kRtFogMoteConeSin=0.5f;   // the grains' cone rays under the covered flag: the sine of their tilt off straight up (30 degrees), at the four diagonal azimuths, each to the height kRtFogCoverReach
// The mist's and the banks' roof test (rt_reflect.hlsl's FogCellCovered, the roof step reviews): FogCovered, only opaque surfaces a roof (no cut-out), from the cell's centre raised
// to the seen point in the surface's cell and moved kRtFogCoverClear off the plane of the surface its column's pixel sees (FogSeenOf, once a column), never down off a face that is
// no ceiling; a hidden cell, a sky pixel and the no-cull test flag the centre; covered when its ray and, on each world axis, a side point kRtFogCoverSpread off it (kRtFogCoverInset short of a wall, a slope or anything that stops its path; a stop within the inset the point's own answer) meet a roof (the limits there).
// Binary, a cell in or out; GPU only, no twin.
// D-0339 F3 (Thomas 2026-12-05, D-0339: the matter « a clear effect »; plan PLAN-D0339.md F3; since 2026-12-06 a default at kRtFogMistDefault, none in a cutscene's frame): the
// mist, a medium of its own added in front of DS3's (the dust's volume: its extinction summed with the dust's, lit by the same traced light, rt_reflect.hlsl's FogMistSigma). Its extinction a
// metre kRtFogMistSigma (x kRtFogMistStrongK strong) x RtFogMistShape(n, above): a ground layer exp(-above / kRtFogMistH) (above: the distance down to the ground from the cell's top less its height, a floor in the cell 0, one ground ray a cell within the reach and none under a roof (FogCellCovered); the mist v2: twice
// the amount of the first, 0.015, its wisps' floor 0.25 to 0.1 and 8 m to 6 m, its layer no longer from the column's visible surface, whose froxel steps showed along walls) times
// wisps kRtFogMistFloor + (1 - kRtFogMistFloor) smoothstep(kRtFogMistLo, kRtFogMistHi, n), n in [-1, 1] two octaves of the noise texture at kRtFogMistLambda metres drifting with the wind
// (kRtFogMistWindX, kRtFogMistRise, kRtFogMistWindZ m/s, kRtFogWindDirection's direction at 0.6 m/s); to kRtFogMistReach metres, faded over the last kRtFogMistFade. Unlike 5m's matter (a ratio that keeps DS3's amount per pixel),
// the mist adds its own amount near the eye, where DS3's records often leave the air empty.
inline constexpr uint32_t kRtFogMist=0x20000000,kRtFogMistStrong=0x40000000;
// D-0339 F3, a default on Thomas's word (2026-12-06 11:04 Paris, decisions/LOG.md D-0339: the normal level; its look still too thin, the original's: a visible matter next): the mist normal wherever the traced fog is (1 normal, 2 strong); rt-fog-mist.flag (1) and rt-fog-mist-2.flag (2) pick a level in a
// bounded run (rt-fog-mist.flag level 1 everywhere, the by-place levels off), no-rt-fog-mist.flag the way back (a bounded run's test tool); none under rt-fog-identity.flag, none in a cutscene's frame (RtFogDustMode). At the default, a listed place's level in its place
// (kRtFogMistPlaces, Thomas 2026-12-06 14:55: the Road the matter).
inline constexpr uint32_t kRtFogMistDefault=1u;
inline constexpr float kRtFogMistSigma=0.03f,kRtFogMistStrongK=2.5f,kRtFogMistH=2.5f,kRtFogMistFloor=0.1f,kRtFogMistLo=-0.1f,kRtFogMistHi=0.35f,kRtFogMistLambda=6.0f,
    kRtFogMistWindX=0.48f,kRtFogMistWindZ=0.36f,kRtFogMistRise=0.05f,kRtFogMistReach=80.0f,kRtFogMistFade=20.0f;
inline float RtFogMistShape(float n,float above) noexcept {return std::exp(-above/kRtFogMistH)*(kRtFogMistFloor+(1.f-kRtFogMistFloor)*RtFogSmoothStep(kRtFogMistLo,kRtFogMistHi,n));}
// On the GPU the normal and strong mist are also none in a cell under a roof (rt_reflect.hlsl's FogCellCovered, as the banks; the witness I-0113 gap 2, runs i144-wc1 on; no twin).
inline float RtFogMistSigmaOf(uint32_t mode,float n,float above) noexcept {   // the normal and strong law alone: 0 under the matter (both bits, RtFogBankSigmaOf's)
    return (mode&(kRtFogMist|kRtFogMistStrong)) && (mode&(kRtFogMist|kRtFogMistStrong))!=(kRtFogMist|kRtFogMistStrong)?kRtFogMistSigma*((mode&kRtFogMistStrong)?kRtFogMistStrongK:1.f)*RtFogMistShape(n,above):0.f;}
// D-0339 F3 v3, the mist's matter (Thomas 2026-12-06 11:05: the normal mist « trop fine, c'est encore la même que le jeu original », a visible matter wanted: contrasted wisps, a density varying in
// space, a layer on the ground, without the strong level's milky veil, « le plus important, c'est le relief et le contraste »; D-0334's carte blanche). rt-fog-mist-3.flag (level 3, kRtFogMistMatter:
// both level bits) and rt-fog-mist-4.flag (level 4, its bold arm, kRtFogMistBold): bounded runs' test flags; level 3 a default only in its places (kRtFogMistPlaces); none in a cutscene's frame (RtFogDustMode); outdoors only. In place of
// the normal and strong law (RtFogMistShape), fog banks (rt_reflect.hlsl's FogBankSigma, FogBankCell): a ground layer of extinction kRtFogBankSigma whose top rolls between kRtFogBankTop0 and
// Top0 + Top1 metres (n_low, a slow wide noise on the horizontal plane), its edge kRtFogBankEdge either side, broken into banks and gaps (nb, smoothstep(kRtFogBankBreakLo, Hi)), to kRtFogBankReach
// faded over kRtFogBankFade and in from kRtFogBankNear0 to Near1 metres (none through the eye), its edge at least the cell's vertical half-extent and at most the top (the column's mass kept); and sparse wisps above it (ns over smoothstep(kRtFogBankWispLo, Hi), extinction kRtFogBankWispSigma, exp(-above / kRtFogBankWispH) capped by kRtFogBankWispTop), warped
// and flattened, to kRtFogBankWispReach faded over kRtFogBankWispFade, and faded in from kRtFogBankWispNear0 to Near1 metres (none through the eye). Every octave fades to 0 where the cell cannot hold it (FogNoiseValue's rule; the wisps' on their lattice squeezed by the flattening and the warp, kRtFogBankWarpGrad the noise's 99th-percentile per-axis gradient, the squeeze above the warp's measured Jacobian), so far away the layer keeps its mean and the
// wisps vanish: no uniform veil. Lit by the cell's traced light with its own shadow toward the sun and under itself (kRtFogBankShadow*, kRtFogBankUp*, kRtFogBankUpK), a droplets' phase
// (RtFogBankPhase) and its albedo kRtFogBankAlbedo. The bold arm: the top x kRtFogBankBoldTop, the wisps from kRtFogBankBoldLo (a fuller field, not a scale alone), both extinctions x kRtFogBankBoldK.
inline constexpr uint32_t kRtFogMistMatter=0x60000000u,kRtFogMistBold=0x80000000u;
static_assert(kRtFogMistMatter==(kRtFogMist|kRtFogMistStrong));
inline constexpr float kRtFogBankSigma=0.12f,kRtFogBankTop0=0.3f,kRtFogBankTop1=1.2f,kRtFogBankEdge=0.3f,kRtFogBankLowLambda=16.0f,kRtFogBankLowY=3.1f,kRtFogBankBreakLambda=12.0f,
    kRtFogBankFineLambda=4.0f,kRtFogBankFineW=0.5f,kRtFogBankBreakLo=-0.1f,kRtFogBankBreakHi=0.25f,kRtFogBankWispSigma=0.25f,kRtFogBankWarpLambda=10.0f,kRtFogBankWarp=3.0f,kRtFogBankWarpY=0.35f,kRtFogBankWarpGrad=2.0f,
    kRtFogBankWarpShift=17.3f,kRtFogBankWispLambda=12.0f,kRtFogBankDetailLambda=4.0f,kRtFogBankDetailW=0.35f,kRtFogBankFlat=1.8f,kRtFogBankWispLo=0.18f,kRtFogBankWispHi=0.4f,kRtFogBankWispH=3.0f,
    kRtFogBankWispTop=8.0f,kRtFogBankWispCap=4.0f,kRtFogBankReach=80.0f,kRtFogBankFade=30.0f,kRtFogBankWispReach=45.0f,kRtFogBankWispFade=15.0f,kRtFogBankWispNear0=2.0f,kRtFogBankWispNear1=8.0f,kRtFogBankNear0=1.0f,kRtFogBankNear1=5.0f,kRtFogBankWindX=0.8f,kRtFogBankWindZ=0.6f,
    kRtFogBankDriftLow=0.25f,kRtFogBankDriftBreak=0.4f,kRtFogBankFineDrift=1.5f,kRtFogBankDriftWarp=0.3f,kRtFogBankDriftWisp=0.7f,kRtFogBankAlbedo=0.9f,kRtFogBankG1=0.55f,kRtFogBankG2=-0.15f,kRtFogBankLobe=0.75f,
    kRtFogBankUpK=0.5f,kRtFogBankBoldK=1.8f,kRtFogBankBoldTop=1.4f,kRtFogBankBoldLo=0.05f;
inline constexpr float kRtFogBankShadowSteps[3]={0.6f,1.8f,4.2f},kRtFogBankShadowWidths[3]={1.2f,1.2f,3.6f},kRtFogBankUpSteps[2]={0.8f,2.4f},kRtFogBankUpWidths[2]={1.6f,1.6f};
// The mist's mode bits from its level (0 none, 1 normal, 2 strong, 3 the matter, 4 its bold arm); the matter is both level bits.
inline constexpr uint32_t RtFogMistBits(uint32_t level) noexcept {return level==1u?kRtFogMist:level==2u?kRtFogMistStrong:level==3u?kRtFogMistMatter:level>=4u?(kRtFogMistMatter|kRtFogMistBold):0u;}
inline constexpr bool RtFogBankOn(uint32_t mode) noexcept {return (mode&kRtFogMistMatter)==kRtFogMistMatter;}
// D-0339 F3 v3, the mist by place (Thomas 2026-12-06 14:55 Paris, cmsg_01WS3kM3ZoUH1zM6HanT1et6PCFKVRJgTKBSCASjsFoNQZ: « Brume 3 dans la road et brume 1 au haut mur »; decisions/LOG.md D-0339):
// with the mist at its default (no level flag, the scene pass's rt_fog_mist_by_place), its level in the listed map areas by the view's ShadowParam keys, read as RtFogMotePlace reads them
// (area A first, then B); elsewhere the default's level (kRtFogMistDefault): Thomas 17:19, « Ouais d'accord avec vous », the banks at the Road and Farron Keep and level 1 elsewhere. m33_00 is one map for the Road of Sacrifices and Farron Keep:
// its keys do not tell them apart (OBSERVED, the place rows native_rt_fog_mist_place: 133000000 at the Road, runs i144-rs1 and i144-rw1, and at Farron Keep's bonfire, run i144-mp4),
// so the Road's level holds in Farron Keep too, as Thomas chose (17:19). The Cemetery of Ash reads Firelink's 140000000 (m40_00), Lothric Castle 130010000 (m30_01: not the High
// Wall's 3000). Another place is one more row here. D-0348 (Thomas 2026-12-08 16:30 Paris, « 1 B oui »; I-0144 RESULT-17): none at Archdragon Peak (m32_00, its keys 132000000), the
// level kRtFogMistPlaceNone, which RtFogMistFrameLevel reads as no mist (its veil made the Peak's +4.8 of +5.6 over the original, run i144-r4's 109m).
// D-0350 (Thomas 2026-12-09 05:06 Paris, « Je suis ta recommandation »; I-0144 RESULT-18): none at Irithyll (m37_00, its keys 137000000; Anor Londo's map too) and in the
// Painted World of Ariandel (m45_00, 145000000 at Snowfield and at the chapel alike): the mist made 3.8 of Irithyll's +9.0 and 2.7 of Snowfield's +17.2 (runs i144-z1, i144-z2);
// the cover's half dose and m45's effect lights there are place_rules.h's. D-0352 (Thomas 2026-12-12 08:42 Paris, « Oui on coupe »; I-0144 RESULT-19): none at the High Wall (m30_00,
// its keys 130000000) and in Lothric Castle (m30_01, 130010000): the mist made 8.2 of the High Wall's +11.3 and about 7 of Lothric's +10.2 over the original on census96's ring (runs
// i144-n1 highwall122, i144-f1 mist124); the courtyard's smoke wisps are the map's particles, untouched.
struct RtFogMistPlace{uint32_t aabb,level;};
inline constexpr uint32_t kRtFogMistPlaceNone=0xFFu;   // a listed place without the mist (0 in the table would read as unlisted: the default's level)
inline constexpr RtFogMistPlace kRtFogMistPlaces[]={{3300u,3u},{3000u,kRtFogMistPlaceNone},{3001u,kRtFogMistPlaceNone},{3200u,kRtFogMistPlaceNone},{3700u,kRtFogMistPlaceNone},{4500u,kRtFogMistPlaceNone}};   // the Road of Sacrifices and Farron Keep (m33_00) the matter; the High Wall (m30_00) and Lothric Castle (m30_01) none (D-0352), Archdragon Peak (m32_00), Irithyll (m37_00) and the Painted World of Ariandel (m45_00) none
inline constexpr uint32_t RtFogMistPlaceLevel(uint32_t area) noexcept {   // the listed place's level (kRtFogMistPlaceNone: none there), 0 unlisted (a cutscene file's area 2xxxxxxxx, no key, an unlisted map)
    const uint32_t aabb=RtFogAreaAabb(area);
    for(const RtFogMistPlace& place:kRtFogMistPlaces)if(aabb && place.aabb==aabb)return place.level;
    return 0u;}
inline constexpr uint32_t RtFogMistViewLevel(uint32_t area_a,uint32_t area_b) noexcept {const uint32_t a=RtFogMistPlaceLevel(area_a);return a?a:RtFogMistPlaceLevel(area_b);}
// The frame's mist level: the place's (place_mist, 0 unlisted; kRtFogMistPlaceNone none there) where the mist is by place and on (level the startup's, 0 off), else the startup's.
inline constexpr uint32_t RtFogMistFrameLevel(uint32_t level,bool by_place,uint32_t place_mist) noexcept {return level && by_place && place_mist?(place_mist==kRtFogMistPlaceNone?0u:place_mist):level;}
// D-0339, the place level's step (the mist by place's final review M2: the view's keys flip at a map change, the Undead Settlement's or the Cathedral's level 1 to the Road's banks, from
// one frame to the next, and the volume keeps no history of its extinction): between the normal mist (level 1, kRtFogMist alone) and the banks (level 3, kRtFogMistMatter) the frame's
// mist fades over kRtFogMistFadeSeconds, linear in the banks' weight. `share` that weight, carried from frame to frame (outside 0 .. 1: none yet, the level taken whole); `dt_ms` the steady
// clock's time since the last frame, clamped as RtFogPlaceWeight's (a load's or a pause's gap moves it by that gap, at most kRtFogPlaceGapMs: a gap of the fade's length or more takes the new level whole, a shorter one, a short warp's, ends the fade after it: the step review's L2). While
// the weight lies strictly between 0 and 1 the frame takes the banks' bits and `other` = 1 - share, the normal mist's share fog_solve adds beside the banks' (rt_reflect.hlsl's
// FogMistOther; RtReflectConstants::veil_col0[3], the veil's record's spare lane); otherwise `other` 0 and the bits unchanged. A frame at another level (none: a cutscene's frame,
// the mist off; 2; 4, the test flags) resets the weight: the next level 1 or 3 is taken whole (a cut is a cut). The fade runs only with rt-fog-mist-fade.flag (a bounded run's test tool, with the mist by place) until it is seen on screen at a walked border (suite 7's final review M1; 12.1 suite 8's final review H1: a teleport's load takes the new level whole, part border2): by default the step.
inline constexpr float kRtFogMistFadeSeconds=3.0f;
static_assert(kRtFogPlaceGapMs>=1000.0*double(kRtFogMistFadeSeconds),"a gap of the fade's length must take the new level whole (RtFogMistFade's clamp; the fix review's L2)");
inline uint32_t RtFogMistFade(uint32_t mode,float& share,double dt_ms,float& other) noexcept {
    other=0.f;
    const uint32_t bits=mode&(kRtFogMistMatter|kRtFogMistBold);
    if(bits!=kRtFogMist && bits!=kRtFogMistMatter){share=-1.f;return mode;}
    const float target=bits==kRtFogMistMatter?1.f:0.f;
    if(!(share>=0.f && share<=1.f)){share=target;return mode;}
    const double dt=std::isfinite(dt_ms)?(std::min)((std::max)(dt_ms,0.0),kRtFogPlaceGapMs):0.0;
    const float step=float(dt/(1000.0*double(kRtFogMistFadeSeconds)));
    share=target>share?(std::min)(share+step,target):(std::max)(share-step,target);
    const uint32_t rest=mode&~(kRtFogMistMatter|kRtFogMistBold);
    if(!(share>0.f))return rest|kRtFogMist;   // the weight decides, not the frame's level: a frame of dt 0 right after a change keeps the level it stood at
    if(!(share<1.f))return rest|kRtFogMistMatter;
    other=1.f-share;return rest|kRtFogMistMatter;}
// FogBankSigma's twin over its noise values (each already faded by its LOD, in [-1, 1]): n_low the top's, nb the break-up's (its two octaves mixed), ns the wisps' (mixed, at the warped point);
// `above` the point's height over the ground, `d` its cell's distance along the ray; 0 without the matter's bits.
inline float RtFogBankSigmaOf(uint32_t mode,float n_low,float nb,float ns,float above,float d,float hv=0.f) noexcept {   // hv: the cell's vertical half-extent (the top's edge at least hv, at most the top)
    if(!RtFogBankOn(mode))return 0.f;
    const bool bold=(mode&kRtFogMistBold)!=0;
    const float top=(kRtFogBankTop0+kRtFogBankTop1*RtFogSaturate(0.5f+n_low))*(bold?kRtFogBankBoldTop:1.f);
    const float edge=(std::min)((std::max)(kRtFogBankEdge,hv),top);
    const float profile=(1.f-RtFogSmoothStep(top-edge,top+edge,above))*RtFogSaturate((kRtFogBankReach-d)/kRtFogBankFade)*RtFogSmoothStep(kRtFogBankNear0,kRtFogBankNear1,d);
    const float layer=profile>0.f?kRtFogBankSigma*profile*RtFogSmoothStep(kRtFogBankBreakLo,kRtFogBankBreakHi,nb):0.f;
    const float envelope=std::exp(-above/kRtFogBankWispH)*(1.f-RtFogSmoothStep(kRtFogBankWispTop-kRtFogBankWispCap,kRtFogBankWispTop,above))*RtFogSaturate((kRtFogBankWispReach-d)/kRtFogBankWispFade)*RtFogSmoothStep(kRtFogBankWispNear0,kRtFogBankWispNear1,d);
    const float wisp=envelope>0.f?kRtFogBankWispSigma*envelope*RtFogSmoothStep(bold?kRtFogBankBoldLo:kRtFogBankWispLo,kRtFogBankWispHi,ns):0.f;
    return (layer+wisp)*(bold?kRtFogBankBoldK:1.f);}
// The droplets' phase, two Henyey-Greenstein lobes (G1 forward, weight kRtFogBankLobe; G2 back), a mean of 1 over the sphere (RtFogPhase's normalisation).
inline float RtFogBankPhase(float c) noexcept {return kRtFogBankLobe*RtFogPhase(kRtFogBankG1,c)+(1.f-kRtFogBankLobe)*RtFogPhase(kRtFogBankG2,c);}
// The place's share of the banks: none indoors (openness below kRtFogOpenLo), whole above kRtFogOpenHi (RtFogDustClosed's complement); on the GPU also none in a cell under a roof
// (rt_reflect.hlsl's FogCellCovered, from the seen air of the cell, tested where the banks have matter: a great hall reads open at the eye, runs i144-mp5; no twin).
inline float RtFogBankOutdoors(float open) noexcept {return 1.f-RtFogDustClosed(open);}
// The field's drift at the game's time t (seconds): kRtFogMoteDrift t along the wind's direction (x, z) and down by a fifth of it, each wrapped to [0, kRtFogMoteWrap) in double.
inline std::array<float,3> RtFogMoteDrift(double t) noexcept {
    const double d=double(kRtFogMoteDrift)*t,v[3]={d*kRtFogWindDirection[0],-0.2*d,d*kRtFogWindDirection[1]};std::array<float,3> out{};
    for(int i=0;i<3;++i)out[i]=float(v[i]-std::floor(v[i]/kRtFogMoteWrap)*kRtFogMoteWrap);
    return out;}
// A mote's weight in a pixel: q its distance to the pixel's ray, t its distance along it, `angle` the pixel's angle.
inline float RtFogMoteWeight(float q,float t,float angle) noexcept {const float s=kRtFogMoteSize*t*angle;return s>0.f?std::exp(-0.5f*(q/s)*(q/s)):0.f;}
// I-0149 T7 (DESIGN-T7 §6, lane A's side; rt-path-medium.flag, a bounded run's test tool with rt-path.flag): fog_dims.w's value 1 (bit 1, free since 5b.1; rt_reflect.hlsl's RT_FOG_PATH_MEDIUM, the
// build compares them). fog_solve's build fog_solve_medium also writes, every cell of every column each frame, three volumes the paths' legs read (RtReflectConstants::fog_path): the light (rgb the ambient A
// before the local lights, a the sun's visibility V = S / (Phi(sun . v) / 4), the fog's phase toward the eye divided out, Phi at least 1e-6; S <= 0 or not finite: 0), the local light (rgb Loc as
// fog_solve adds it, a the validity: 1 in a counted cell) and, with the medium (the dust or the mist in the frame's bits), the matter (the extinctions a metre sigma_f, the dust's and the normal mist's,
// and sigma_b, the banks'; the banks' sun visibility V exp(-w tau_sun); their up factor). A cell of count 0: the light, the local light and the banks' sun visibility 0, the extinctions kept, the up
// factor 1. RtFogPathMediumCellOf is the CPU mirror of one cell's three values (the unit tests').
inline constexpr uint32_t kRtFogPathMedium=1u;
static_assert((kRtFogPathMedium&(kRtFogReset|kRtFogUniform|kRtFogIdentity|kRtFogNoCull|kRtFogLocal|kRtFogLocalUnshadowed|kRtFogSky|kRtFogViewMask|kRtFogPlace|kRtFogLocalDoseMask|kRtFogPlaceLevel|
    kRtFogNoise|kRtFogGround|kRtFogSelfShadow|kRtFogNoiseStrong|kRtFogDustMask|kRtFogMotes|kRtFogMoteGainMask|kRtFogFarLight|kRtFogMoteStrict|kRtFogContrast|kRtFogCovered|kRtFogMist|kRtFogMistStrong|kRtFogMistBold))==0u,
    "the medium on the paths takes a free fog_dims.w value");
struct RtFogPathMediumCell {std::array<float,4> light{},local{},matter{};};
// `sun` the cell's S (fog_light's), `c_eye` the cosine of the sun with the column's direction, `sigma_f`, `sigma_b` the extinctions a metre, `bank_sun` and `bank_up` FogBankCellParts' factors (1 where
// it does not march); the matter's values meaningful only with the medium.
inline RtFogPathMediumCell RtFogPathMediumCellOf(bool counted,const std::array<float,3>& ambient,float sun,float g,float c_eye,const std::array<float,3>& local,float sigma_f,float sigma_b,
    float bank_sun,float bank_up) noexcept {
    const auto finite=[](float x){return std::isfinite(x)?std::max(x,0.f):0.f;};
    const bool ambient_ok=std::isfinite(ambient[0]) && std::isfinite(ambient[1]) && std::isfinite(ambient[2]);
    const float v=counted && sun>0.f && std::isfinite(sun)?sun/(std::max(RtFogPhase(g,c_eye),1e-6f)*0.25f):0.f;
    RtFogPathMediumCell cell;
    if(counted){cell.light={ambient_ok?std::max(ambient[0],0.f):0.f,ambient_ok?std::max(ambient[1],0.f):0.f,ambient_ok?std::max(ambient[2],0.f):0.f,v};cell.local={local[0],local[1],local[2],1.f};}
    cell.matter={finite(sigma_f),finite(sigma_b),counted?v*bank_sun:0.f,counted?bank_up:1.f};
    return cell;}
inline std::vector<uint8_t> RtFogNoiseBytes() {
    const auto values=RtFogNoiseValues();std::vector<uint8_t> bytes(values.size());
    for(size_t i=0;i<values.size();++i){const float stored=(values[i]+1.f)*0.5f*255.f;bytes[i]=uint8_t(stored<0.f?0.f:stored>255.f?255.f:stored+0.5f);}
    return bytes;}
}
