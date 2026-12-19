#pragma once
// I-0149 T7a (DESIGN-T7 §3, §6, §7; rt-path-medium.flag, fog_dims.w's value 1, on top of rt-path.flag): the CPU mirror of
// rt_reflect.hlsl's FogLeg's arithmetic, the medium (I-0144's traced fog) on a reflected leg of the integrator, which the unit tests (rt_scene_test.cpp's
// PathMedium) run: the taps along the leg, DS3's weights over them, a tap's light turned toward the leg, the validity-weighted means, the
// matter's composition and the output. Pure arithmetic: no device. Lane B's header (D-0332: the fog's side, its textures and constants,
// is lane A's code).
#include "rt_fog.h"
namespace ds3native {
// kRtFogPathMedium (fog_dims.w's value 1, the medium on the paths' legs) is rt_fog.h's, lane A's (D-0332).
// The taps on a mirror-like leg (§3 step 2; fewer with the roughness once the reference arm gives the rule: until then K for every leg).
inline constexpr uint32_t kRtPathMediumTaps=6;
inline constexpr uint32_t kRtPathMediumRefTaps=32;   // the reference arm's K (DESIGN-T7 §2.3 (a), rt_reflect.hlsl's RT_PATH_MEDIUM_REF_TAPS, the build compares them)
// Tap i of K at the jitter u in [0, 1) on a leg of `length` metres: the stratum's (i + u) / K of it.
inline float RtPathMediumTap(uint32_t i,uint32_t taps,float u,float length) noexcept {return (float(i)+u)/float(taps)*length;}
// FogFinite's rule (rt_reflect.hlsl): a colour with a component not finite is 0, else its components at least 0; a scalar alike.
inline std::array<float,3> RtPathMediumFinite(const std::array<float,3>& v) noexcept {
    if(!std::isfinite(v[0]) || !std::isfinite(v[1]) || !std::isfinite(v[2]))return {0.f,0.f,0.f};
    return {(std::max)(v[0],0.f),(std::max)(v[1],0.f),(std::max)(v[2],0.f)};}
inline float RtPathMediumFinite(float v) noexcept {return std::isfinite(v)?(std::max)(v,0.f):0.f;}
// The fog's phase as the shader's FogPhase takes it (rt_reflect.hlsl): rt_fog.h's RtFogPhase, HG normalised to a mean of 1, its base at least 1e-6 since
// I-0144 12.1 suite 9 (T7a's final review L1: the copy dropped).
inline float RtPathMediumPhase(float g,float c) noexcept {return RtFogPhase(g,c);}
// §3 step 3, §6 point 1: the sun's visibility in a cell with the fog's phase divided out, V = S / (Phi(g, c_eye) / 4); S <= 0 or not finite gives 0;
// Phi at least 1e-6 (at |g| < 1, HG is at least (1 - |g|) / (1 + |g|)^2 > 0).
inline float RtPathMediumVisibility(float sun,float g,float c_eye) noexcept {
    if(!(sun>0.f) || !std::isfinite(sun))return 0.f;
    const float phi=RtPathMediumPhase(g,c_eye);return sun/((std::isfinite(phi) && phi>1e-6f?phi:1e-6f)*0.25f);}
// A tap's light turned toward the leg: J = Col0 V Phi(g, c_leg) / 4 + A + Loc (`ambient` A, `local` the local lights as fog_solve adds them), FogFinite's rule.
inline std::array<float,3> RtPathMediumLight(const std::array<float,3>& col0,float visibility,float g,float c_leg,const std::array<float,3>& ambient,
    const std::array<float,3>& local) noexcept {
    const float s=visibility*RtPathMediumPhase(g,c_leg)*0.25f;
    return RtPathMediumFinite(std::array<float,3>{col0[0]*s+ambient[0]+local[0],col0[1]*s+ambient[1]+local[1],col0[2]*s+ambient[2]+local[2]});}
// §3 step 2: DS3's weights of stratum i along the leg O + t l (t in [i L / K, (i + 1) L / K], `l` normalised here), the eye at O for the distance (its
// horizontal metric, RtForwardFog's `eye`), the frame's camera height for the height ramp (RtForwardFog's camera_y). `e` ExtFogParam, `hp` HeightFogParam,
// `k` the density. wd: the authored transmittance's drop over the stratum, (1 - d)^k at its near face minus at its far face, at least 0 (their sum d(L) - d(0),
// the forward fog's d at H when DistOffset >= 0; the leg starts at O, t = 0, where fog_solve's column starts at its first face, 0.5 m); wh: the ramp's
// rise, the first stratum also taking the ramp at O (fog_solve's rule; the sum the forward fog's h at H on a ramp that does not fall along the leg).
// The authored law only: under rt-fog-uniform.flag (a test tool) the eye's solve takes the uniform law and the legs keep the authored one (§3 step 1).
struct RtPathMediumWeight {float d{},h{};};
inline RtPathMediumWeight RtPathMediumWeightOf(const std::array<float,4>& e,const std::array<float,4>& hp,float origin_y,float camera_y,const std::array<float,3>& direction,
    float length,uint32_t i,uint32_t taps,float k=1.f) noexcept {
    const float n=std::sqrt(direction[0]*direction[0]+direction[1]*direction[1]+direction[2]*direction[2]);
    const std::array<float,3> l=n>0.f?std::array<float,3>{direction[0]/n,direction[1]/n,direction[2]/n}:std::array<float,3>{0.f,0.f,0.f};
    const float horizontal=std::sqrt(l[0]*l[0]+l[2]*l[2]);
    const auto clear=[&](float t){const float d=RtFogDistance(RtFogLaw::Authored,e,t*horizontal,t);return k==1.f?1.f-d:std::pow(RtFogSaturate(1.f-d),k);};
    const auto ramp=[&](float t){const float a=RtFogHeight(hp,origin_y+t*l[1],camera_y);return k==1.f?a:1.f-std::pow(RtFogSaturate(1.f-a),k);};
    const float t0=float(i)/float(taps)*length,t1=float(i+1)/float(taps)*length;
    return {(std::max)(clear(t0)-clear(t1),0.f),(std::max)(ramp(t1)-ramp(t0),0.f)+(i==0?ramp(0.f):0.f)};}
// §3 step 4: the taps' means of J, a normalised convolution: a cell of count 0 holds 0 in the light textures (DESIGN-T7 §6 point 1, written each frame),
// so a tap's trilinear J is already c times its valid cells' light, c the trilinear validity (the local light's alpha, 0 or 1 per cell: a fraction at a
// hidden cell's border). J_d = sum w_d J / sum c w_d, J_h alike; a tap of validity at most 0 (or not finite) is skipped, a validity above 1 read as 1; over
// the shortest of the three lists; a term whose sum c w is at most 1e-6 takes its reference (ref_d, ref_h).
struct RtPathMediumMeans {std::array<float,3> d{},h{};bool counted_d{},counted_h{};};
inline RtPathMediumMeans RtPathMediumMeansOf(const std::vector<std::array<float,3>>& light,const std::vector<RtPathMediumWeight>& weight,
    const std::vector<float>& validity,const std::array<float,3>& ref_d,const std::array<float,3>& ref_h) noexcept {
    std::array<double,3> sd{},sh{};double wd=0,wh=0;
    const size_t taps=(std::min)(light.size(),(std::min)(weight.size(),validity.size()));
    for(size_t i=0;i<taps;++i){const double v=std::isfinite(validity[i])?(std::min)(double(validity[i]),1.0):0.0;if(!(v>0.0))continue;
        for(int c=0;c<3;++c){sd[c]+=double(light[i][c])*weight[i].d;sh[c]+=double(light[i][c])*weight[i].h;}wd+=v*weight[i].d;wh+=v*weight[i].h;}
    RtPathMediumMeans m;m.counted_d=wd>1e-6;m.counted_h=wh>1e-6;
    for(int c=0;c<3;++c){m.d[c]=m.counted_d?float(sd[c]/wd):ref_d[c];m.h[c]=m.counted_h?float(sh[c]/wh):ref_h[c];}
    return m;}
// §3 step 5: the matter along the leg, tap by tap: `sigma_f` (the dust and the mist, the fog's phase), `sigma_b` (the banks, FogBankPhase), each tap's
// sun visibility V, ambient A, local lights Loc, the banks' sun visibility V e^(-tau_sun) (the matter texture's one read, multiplied out where fog_solve
// writes it: two trilinear reads multiplied are not linear in c) and up factor (on A alone, FogBankCell's); dt the stratum's length. A tap's scattered
// light (albedo_f sigma_f J_f + albedo_b sigma_b J_b) / (sigma_f + sigma_b), J_f = Col0 V Phi_f / 4 + A + Loc (RtPathMediumLight's), J_b = Col0
// (V e^(-tau_sun)) Phi_b / 4 + A up + Loc, each FogFinite's rule; an extinction not finite or negative counts 0. Returns rgb Mbar (the normalised
// convolution of the means: sum w' x the tap's light / sum c w', w' = e^(-tau_<i) (1 - e^(-sigma_i dt)), tau_<i the depth before the tap; the trilinear
// V, V e^(-tau_sun), A and Loc already c times the valid cells', A up not (the up factor 1 at count 0: DESIGN-T7 §6 point 1's named limit); a tap of
// validity at most 0 skipped for the light, its extinction counted whatever the validity; sum c w' at most 1e-6: 0), a the leg's optical depth tau (rgb
// and tau 0 for dt <= 0 or not finite).
struct RtPathMediumMatterTap {float sigma_f{},sigma_b{},visibility{},bank_visibility{},up_bank{1.f};std::array<float,3> ambient{},local{};float validity{};};
inline std::array<float,4> RtPathMediumMatter(const std::vector<RtPathMediumMatterTap>& taps,float dt,const std::array<float,3>& col0,float g,float c_leg,
    float albedo_f,float albedo_b) noexcept {
    const float phi_b=RtFogBankPhase(c_leg)*0.25f;
    double tau=0,weight=0;std::array<double,3> sum{};
    if(!(dt>0.f) || !std::isfinite(dt))return {0.f,0.f,0.f,0.f};
    for(const auto& t:taps){
        const double sf=RtPathMediumFinite(t.sigma_f),sb=RtPathMediumFinite(t.sigma_b),sigma=sf+sb;
        const double v=std::isfinite(t.validity)?(std::min)(double(t.validity),1.0):0.0,w=std::exp(-tau)*-std::expm1(-sigma*dt);
        if(v>0.0 && sigma>0.0){
            const auto jf=RtPathMediumLight(col0,t.visibility,g,c_leg,t.ambient,t.local);std::array<float,3> jb{};
            for(int c=0;c<3;++c)jb[c]=col0[c]*t.bank_visibility*phi_b+t.ambient[c]*t.up_bank+t.local[c];
            jb=RtPathMediumFinite(jb);
            for(int c=0;c<3;++c)sum[c]+=w*(double(albedo_f)*sf*jf[c]+double(albedo_b)*sb*jb[c])/sigma;
            weight+=v*w;}
        tau+=sigma*dt;}
    std::array<float,4> out{};for(int c=0;c<3;++c)out[c]=weight>1e-6?float(sum[c]/weight):0.f;out[3]=float(tau);return out;}
// §3 step 6: the leg's output, FogEval's order: (arrived (1 - d)(1 - h) + C_d d (1 - h) + C_h h) e^(-tau) + Mbar (1 - e^(-tau)).
inline std::array<float,3> RtPathMediumOutput(const std::array<float,3>& arrived,float d,float h,const std::array<float,3>& colour_d,const std::array<float,3>& colour_h,
    const std::array<float,4>& matter) noexcept {
    const float t=std::exp(-matter[3]);std::array<float,3> out{};
    for(int c=0;c<3;++c)out[c]=(arrived[c]*(1.f-d)*(1.f-h)+colour_d[c]*d*(1.f-h)+colour_h[c]*h)*t+matter[c]*(1.f-t);
    return out;}
// I-0149 T7a (DESIGN-T7 §2.3 (c), the final review's L8): FogLeg end to end, line for line: the leg's amounts at each stratum's faces, the taps read
// through `read` (the volumes' trilinear reads at a world point; false outside the volume: no light, no extinction), the means, the colours
// (FogTermColours: rho over the term's reference, the bound, the far light, Contrast), the matter and the output; a leg of length 0, negative
// or not finite takes RtPathMediumForward (RtForwardFog's, FogLeg's own fallback). `rows` the hit's fog set's six rows (FogCol row 1, ExtFogParam
// row 2, HeightFogParam row 3, HeightFogCol row 4), `k` the density (FogDensityOf), `u` the leg's jitter, `sun` toward the sun (unit), `g` the
// fog's phase (fog_slices.w), `luma` FogContrastLuma's (below 0: no Contrast), `identity` RT_FOG_IDENTITY (J = j_ref), `far_light`
// RT_FOG_FAR_LIGHT, `matter` fog_path.z set.
struct RtPathMediumTapRead {std::array<float,4> light{},local{},matter{};};   // `lights` (A, V), `locals` (Loc, c), `matters` (sigma_f, sigma_b, V e^(-tau_sun), up)
struct RtPathMediumRefs {std::array<float,3> j_ref{},ref_d{},ref_h{};float bound{};std::array<float,3> amb_d{},amb_h{};};   // FogTermReferences' (amb_d, amb_h: the references' ambient parts, T7b's: rt_reflect.hlsl's FogLegOutAmbient)
struct RtPathMediumLegIn {
    std::array<float,3> arrived{},origin{},hit{},col0{},col0_m{},sun{};std::array<std::array<float,4>,6> rows{};
    float camera_y{},k{1.f},u{},g{},luma{-1.f};RtPathMediumRefs refs{};bool identity{},far_light{},matter{};uint32_t taps{kRtPathMediumTaps};
    // T7b (DESIGN-T7 §4, RT_PATH_MEDIUM_OUT): the outside strata's light; `u_out` the outside point's draw in [0, 1) over the interval from the first outside tap's stratum's
    // start to the hit, `out_visibility` the sun's visibility traced from it (FogSunShare's, given: no ray here), `out_point` where that point is written (a test's check), if set.
    bool out{};float u_out{},out_visibility{};std::array<float,3>* out_point{};};
inline float RtPathMediumDense(float a,float k) noexcept {return k==1.f?a:1.f-std::pow(RtFogSaturate(1.f-a),k);}   // rt_material.hlsli's RtFogDenseAmount
// RtForwardFog (rt_material.hlsli), transcribed: `eye` the horizontal distance's origin, `camera_y` the height term's.
inline std::array<float,3> RtPathMediumForward(const std::array<float,3>& c,const std::array<float,3>& p,const std::array<float,3>& eye,float camera_y,
    const std::array<std::array<float,4>,6>& fog,float k) noexcept {
    const float l=c[0]*0.29891f+c[1]*0.58661f+c[2]*0.11448f-1.f;
    const float h=RtPathMediumDense(RtFogSaturate(RtFogSaturate((p[1]-camera_y+fog[3][3]-fog[3][1])*fog[3][2])*fog[3][0]),k);
    const float x=std::sqrt((eye[0]-p[0])*(eye[0]-p[0])+(eye[2]-p[2])*(eye[2]-p[2]));
    const float d=RtPathMediumDense(RtFogSaturate(fog[2][0]-fog[2][0]*std::exp2(-(x-fog[2][1])*fog[2][2])),k);
    std::array<float,3> out{};
    for(int i=0;i<3;++i){const float near_colour=c[i]+d*(fog[1][i]*(fog[1][3]*l+1.f)-c[i]);out[i]=near_colour+h*(fog[4][i]*(fog[4][3]*l+1.f)-near_colour);}
    return out;}
template<class Read> std::array<float,3> RtPathMediumLeg(const RtPathMediumLegIn& in,Read&& read) {
    const std::array<float,3> span{in.hit[0]-in.origin[0],in.hit[1]-in.origin[1],in.hit[2]-in.origin[2]};
    const float len=std::sqrt(span[0]*span[0]+span[1]*span[1]+span[2]*span[2]);
    if(!(len>0.f) || !std::isfinite(span[0]) || !std::isfinite(span[1]) || !std::isfinite(span[2]))return RtPathMediumForward(in.arrived,in.hit,in.origin,in.camera_y,in.rows,in.k);
    const std::array<float,3> l{span[0]/len,span[1]/len,span[2]/len};const float dt=len/float(in.taps),horizontal=std::sqrt(l[0]*l[0]+l[2]*l[2]);
    const float c_sun=in.sun[0]*l[0]+in.sun[1]*l[1]+in.sun[2]*l[2],phi_f=RtPathMediumPhase(in.g,c_sun)*0.25f,phi_b=RtFogBankPhase(c_sun)*0.25f;
    const auto amounts=[&](float t){
        const float y=in.origin[1]+l[1]*t;
        return std::array<float,2>{RtPathMediumDense(RtFogSaturate(in.rows[2][0]-in.rows[2][0]*std::exp2(-(horizontal*t-in.rows[2][1])*in.rows[2][2])),in.k),
            RtPathMediumDense(RtFogSaturate(RtFogSaturate((y-in.camera_y+in.rows[3][3]-in.rows[3][1])*in.rows[3][2])*in.rows[3][0]),in.k)};};
    std::array<double,3> sd{},sh{},ms{};double wd=0,wh=0,mw=0,tau=0,out_d=0,out_h=0;int out_first=-1;
    std::array<float,2> before=amounts(0.f);const float ramp0=before[1];
    for(uint32_t i=0;i<in.taps;++i){
        const std::array<float,2> after=amounts(float(i+1)*dt);
        const float w_d=(std::max)(after[0]-before[0],0.f),w_h=(std::max)(after[1]-before[1],0.f)+(i==0?ramp0:0.f);before=after;
        const float t=(float(i)+in.u)*dt;RtPathMediumTapRead r;
        if(!read(std::array<float,3>{in.origin[0]+l[0]*t,in.origin[1]+l[1]*t,in.origin[2]+l[2]*t},r)){if(in.out){out_d+=w_d;out_h+=w_h;if(out_first<0)out_first=int(i);}continue;}
        const float v=std::isfinite(r.local[3])?(std::min)(r.local[3],1.f):0.f;
        if(v>0.f){const auto j=RtPathMediumFinite(std::array<float,3>{in.col0[0]*r.light[3]*phi_f+r.light[0]+r.local[0],in.col0[1]*r.light[3]*phi_f+r.light[1]+r.local[1],
                in.col0[2]*r.light[3]*phi_f+r.light[2]+r.local[2]});
            for(int c=0;c<3;++c){sd[c]+=double(j[c])*w_d;sh[c]+=double(j[c])*w_h;}wd+=double(v)*w_d;wh+=double(v)*w_h;}
        if(in.matter){const double sf=std::isfinite(r.matter[0])?(std::max)(r.matter[0],0.f):0.f,sb=std::isfinite(r.matter[1])?(std::max)(r.matter[1],0.f):0.f,sigma=sf+sb;
            const double w=std::exp(-tau)*-std::expm1(-sigma*dt);
            if(v>0.f && sigma>0.0){std::array<float,3> jf{},jb{};
                for(int c=0;c<3;++c){jf[c]=in.col0_m[c]*r.light[3]*phi_f+r.light[c]+r.local[c];jb[c]=in.col0_m[c]*r.matter[2]*phi_b+r.light[c]*r.matter[3]+r.local[c];}
                jf=RtPathMediumFinite(jf);jb=RtPathMediumFinite(jb);
                for(int c=0;c<3;++c)ms[c]+=w*(double(kRtFogDustAlbedo)*sf*jf[c]+double(kRtFogBankAlbedo)*sb*jb[c])/sigma;mw+=double(v)*w;}
            tau+=sigma*dt;}}
    // T7b: the outside interval's light, J = Col0 V Phi_f / 4 + the reference's ambient, on the outside strata's weights (validity 1), no matter there.
    if(in.out && out_first>=0 && out_d+out_h>0){const float t0=float(out_first)*dt,t=t0+(len-t0)*in.u_out;
        if(in.out_point)*in.out_point={in.origin[0]+l[0]*t,in.origin[1]+l[1]*t,in.origin[2]+l[2]*t};
        const float sun=in.out_visibility*phi_f;
        const auto jd=RtPathMediumFinite(std::array<float,3>{in.col0[0]*sun+in.refs.amb_d[0],in.col0[1]*sun+in.refs.amb_d[1],in.col0[2]*sun+in.refs.amb_d[2]});
        const auto jh=RtPathMediumFinite(std::array<float,3>{in.col0[0]*sun+in.refs.amb_h[0],in.col0[1]*sun+in.refs.amb_h[1],in.col0[2]*sun+in.refs.amb_h[2]});
        for(int c=0;c<3;++c){sd[c]+=double(jd[c])*out_d;sh[c]+=double(jh[c])*out_h;}wd+=out_d;wh+=out_h;}
    std::array<float,3> j_d{},j_h{};
    for(int c=0;c<3;++c){j_d[c]=in.identity?in.refs.j_ref[c]:wd>1e-6?float(sd[c]/wd):in.refs.ref_d[c];j_h[c]=in.identity?in.refs.j_ref[c]:wh>1e-6?float(sh[c]/wh):in.refs.ref_h[c];}
    // FogTermColours: rho over each term's reference, the largest channel bounded; colour = rho J; the far light (not under the identity); Contrast.
    std::array<float,3> rho_d{},rho_h{};
    for(int c=0;c<3;++c){rho_d[c]=in.rows[1][c]/in.refs.ref_d[c];rho_h[c]=in.rows[4][c]/in.refs.ref_h[c];}
    const float top_d=(std::max)(rho_d[0],(std::max)(rho_d[1],rho_d[2])),top_h=(std::max)(rho_h[0],(std::max)(rho_h[1],rho_h[2]));
    for(int c=0;c<3;++c){rho_d[c]*=top_d>in.refs.bound?in.refs.bound/top_d:1.f;rho_h[c]*=top_h>in.refs.bound?in.refs.bound/top_h:1.f;}
    std::array<float,3> cd{},ch{},od{},oh{};
    for(int c=0;c<3;++c){cd[c]=rho_d[c]*j_d[c];ch[c]=rho_h[c]*j_h[c];od[c]=rho_d[c]*in.refs.ref_d[c];oh[c]=rho_h[c]*in.refs.ref_h[c];}
    if(in.far_light && !in.identity){cd=RtFogFarLight(cd,od,len);ch=RtFogFarLight(ch,oh,len);}
    const float fd=RtFogContrastFactor(in.rows[1][3],in.luma),fh=RtFogContrastFactor(in.rows[4][3],in.luma);
    for(int c=0;c<3;++c){cd[c]*=fd;ch[c]*=fh;}
    const float d=before[0],h=before[1];std::array<float,3> out{};
    for(int c=0;c<3;++c)out[c]=in.arrived[c]*((1.f-d)*(1.f-h))+cd[c]*(d*(1.f-h))+ch[c]*h;
    if(in.matter){const float t=std::exp(-float(tau));for(int c=0;c<3;++c)out[c]=out[c]*t+(mw>1e-6?float(ms[c]/mw):0.f)*(1.f-t);}
    return out;}
// I-0149 T7c (DESIGN-T7 §5, rt_reflect.hlsl's FogLegMatter): the matter alone on a leg from `origin` to `hit`, line for line: kRtPathMediumLegsTaps taps at
// (i + u) / K, each read through `read` (false outside the volume: no extinction, no light), the extinctions, the scattered light turned toward the leg (`col0_m`
// the medium's Col0, `sun` unit toward the sun, `g` the fog's phase), the weights exp(-tau before) (1 - exp(-sigma dt)) and the normalised convolution over the
// counted taps. Returns (Mbar rgb, tau); (0, 0, 0, 0) for a leg of length 0, negative or not finite, or wholly past `reach` of `camera`. A caller composes value exp(-tau) + Mbar (1 - exp(-tau)).
inline constexpr uint32_t kRtPathMediumLegsTaps=2;
// The final review's H1 (rt_reflect.hlsl's FogLegsSpan, RT_PATH_MEDIUM_LEGS_REACH): the taps stratify the leg's part within `reach` of `camera` (the matter's
// reach: the banks', mist's and dust's, 80 m), [t0, t1]; none when t1 <= t0.
inline constexpr float kRtPathMediumLegsReach=(std::max)(kRtFogBankReach,(std::max)(kRtFogMistReach,kRtFogDustReach));   // the step review's L1: from rt_fog.h's, as the shader's
inline std::array<float,2> RtPathMediumLegsSpan(const std::array<float,3>& origin,const std::array<float,3>& l,float len,const std::array<float,3>& camera,float reach){
    const float oc[3]{origin[0]-camera[0],origin[1]-camera[1],origin[2]-camera[2]};const float b=oc[0]*l[0]+oc[1]*l[1]+oc[2]*l[2],c=oc[0]*oc[0]+oc[1]*oc[1]+oc[2]*oc[2]-reach*reach,disc=b*b-c;
    if(!(disc>0.f))return {0.f,0.f};const float sq=std::sqrt(disc);return {(std::max)(-b-sq,0.f),(std::min)(-b+sq,len)};}
template<class Read> std::array<float,4> RtPathMediumLegMatter(const std::array<float,3>& origin,const std::array<float,3>& hit,float u,const std::array<float,3>& col0_m,
    const std::array<float,3>& sun,float g,const std::array<float,3>& camera,float reach,Read&& read) {
    const std::array<float,3> span{hit[0]-origin[0],hit[1]-origin[1],hit[2]-origin[2]};
    const float len=std::sqrt(span[0]*span[0]+span[1]*span[1]+span[2]*span[2]);
    if(!(len>0.f) || !std::isfinite(span[0]) || !std::isfinite(span[1]) || !std::isfinite(span[2]))return {0.f,0.f,0.f,0.f};
    const std::array<float,3> l{span[0]/len,span[1]/len,span[2]/len};const auto inside=RtPathMediumLegsSpan(origin,l,len,camera,reach);
    if(!(inside[1]>inside[0]))return {0.f,0.f,0.f,0.f};const float dt=(inside[1]-inside[0])/float(kRtPathMediumLegsTaps);
    const float c_sun=sun[0]*l[0]+sun[1]*l[1]+sun[2]*l[2],phi_f=RtPathMediumPhase(g,c_sun)*0.25f,phi_b=RtFogBankPhase(c_sun)*0.25f;
    std::array<double,3> ms{};double mw=0,tau=0;
    for(uint32_t i=0;i<kRtPathMediumLegsTaps;++i){
        const float t=inside[0]+(float(i)+u)*dt;RtPathMediumTapRead r;
        if(!read(std::array<float,3>{origin[0]+l[0]*t,origin[1]+l[1]*t,origin[2]+l[2]*t},r))continue;
        const float v=std::isfinite(r.local[3])?(std::min)(r.local[3],1.f):0.f;
        const double sf=std::isfinite(r.matter[0])?(std::max)(r.matter[0],0.f):0.f,sb=std::isfinite(r.matter[1])?(std::max)(r.matter[1],0.f):0.f,sigma=sf+sb;
        const double w=std::exp(-tau)*-std::expm1(-sigma*dt);
        if(v>0.f && sigma>0.0){std::array<float,3> jf{},jb{};
            for(int c=0;c<3;++c){jf[c]=col0_m[c]*r.light[3]*phi_f+r.light[c]+r.local[c];jb[c]=col0_m[c]*r.matter[2]*phi_b+r.light[c]*r.matter[3]+r.local[c];}
            jf=RtPathMediumFinite(jf);jb=RtPathMediumFinite(jb);
            for(int c=0;c<3;++c)ms[c]+=w*(double(kRtFogDustAlbedo)*sf*jf[c]+double(kRtFogBankAlbedo)*sb*jb[c])/sigma;mw+=double(v)*w;}
        tau+=sigma*dt;}
    std::array<float,4> out{};for(int c=0;c<3;++c)out[c]=mw>1e-6?float(ms[c]/mw):0.f;out[3]=float(tau);return out;}
}  // namespace ds3native
