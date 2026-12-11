// I-0149 T1 (workstream 12.3, DESIGN §4): the PT level's path integrator. Included by one line at the end of rt_reflect.hlsl, so that
// it uses that file's hit functions (TraceSurface, SkyRadiance, HitAmbient, LightCell, Occluded, the light stops) without moving them.
// One estimator per light path: the sun, the local lights, the sky, the emissive hits and the bounces through one BSDF (§4.3; the local
// lights' direct light through DS3's own terms by default since T2, RT_PATH_DS3_SPECULAR), the
// pixel's light split by its two lobes (the diffuse demodulated by GB2 for GXLightCmbAlbedo); the cover's fills stay the `fills` pass's
// at the pixel (D-0328, D-0331), with their rays.
#ifndef RT_PATH_HLSLI
#define RT_PATH_HLSLI
// Included by the integrator's eight builds alone (RT_PATH_ROWS 1: path_trace, path_compose, path_distance, path_mask, path_water, path_glass, path_crystal and path_ser's library), which
// alone declare the Reflect block's `path` rows (896 bytes since T7's `fog_path`); every other rt_reflect build declares the 864-byte block (main's, T5's `effects`, T7's `fog_path`) (T1's fifth review M1; the
// comparison in I-0149's RESULT), and behaves as main's where no record carries RT_RECORD_CRYSTAL, T4c's branches in rt_material.hlsli
// being compiled into every build (the final review's L2). The integrator's code only in the builds with the paths (RT_PATHS 1: path_trace, path_water, path_glass, path_crystal, path_ser; the
// review's L5): path_compose, path_distance and path_mask compile alone.
#if RT_PATHS

// --- The BSDF (DESIGN §4.3) -----------------------------------------------------------------------------------------------------
// GGX's distribution for the half vector's cosine `nh` and α (the roughness squared).
float PathGgxD(float nh,float alpha){const float a2=alpha*alpha,d=nh*nh*(a2-1)+1;return a2/max(3.14159265*d*d,1e-12);}
// Smith's Λ for GGX at the cosine `c` (Heitz 2014): the height-correlated masking-shadowing is 1 / (1 + Λ(v) + Λ(l)).
float PathSmithLambda(float c,float alpha){const float c2=max(c*c,1e-8);return 0.5*(sqrt(1+alpha*alpha*(1-c2)/c2)-1);}
float PathSmithG1(float c,float alpha){return 1/(1+PathSmithLambda(c,alpha));}
float PathSmithG2(float nv,float nl,float alpha){return 1/(1+PathSmithLambda(nv,alpha)+PathSmithLambda(nl,alpha));}
// Schlick's Fresnel with DS3's grazing weight `w` (I-0149 T2, the chair's sheen): DS3's region draws weight Schlick's climb toward 1
// by the gloss squared, E = f0 + (1 − f0)(1 − N·V)⁵ g² (GXEnvMapRegion's, rt_reflect.hlsl's SpecularTerm, on a pre-integrated term
// at N·V); the integrator weights its per-microfacet climb at v·h the same (RESULT « The chair's grazing sheen »: DIAG2, WALL5), the
// sun's direct light too: DS3's DirSpecular takes the climb whole but on a bounded Blinn-Phong lobe, and GGX at a grazing view with the
// whole climb is the chair's sheen's carrier (T2's final review M3 and its step review: the sun's rim at grazing a departure, open).
float3 PathFresnel(float3 f0,float c,float w){return f0+(1-f0)*pow(1-saturate(c),5)*w;}
// The GGX lobe's own directional albedo (this file's D, G2 and Schlick's F; DESIGN §4.3): a 24 x 24 table of S, the lobe's albedo
// at F = 1, and W, Schlick's weight's share, by stratified VNDF Monte Carlo (360 000 samples a cell;
// evidence/I-0149/artifacts/furnace/t2/lut_t2.py 24 24 sqrtr sqrt): E(F0) = F0 (S − W) + W. Both axes on square roots so the cells
// crowd where the albedo bends (smooth lobes, grazing views): node i at roughness (i / 23)², node j at μ = N·V (j / 23)² (sampled
// no lower than 0.01), α = max(r², 1e-3) as the lobes'. T2's furnace (furnace_t2.py: 2500 points, roughness and N·V 0.02 to 1): a
// white metal reflects 0.993 to 1.005, a white dielectric 0.999 to 1.008 (T1's 16 x 16 linear table: up to 1.034 at grazing). RR's
// EnvBRDFApprox2 fit, tried first, is up to 25 % off this lobe at grazing rough angles (RESULT « T1 »).
static const float kPathGgxAlbedo[1152]={   // [roughness node i][mu node j]: S, W
    0.9942,0.9434,0.9942,0.9434,0.9942,0.9434,0.9981,0.9149,0.9994,0.8565,0.9999,0.7846,0.9999,0.7027,1.0000,0.6149,1.0000,0.5247,1.0000,0.4356,1.0000,0.3507,1.0000,0.2729,1.0000,0.2042,1.0000,0.1460,1.0000,0.0988,1.0000,0.0627,1.0000,0.0366,1.0000,0.0192,1.0000,0.0087,1.0000,0.0032,1.0000,0.0009,1.0000,0.0001,1.0000,0.0000,1.0000,0.0000,
    0.9942,0.9434,0.9942,0.9434,0.9942,0.9434,0.9981,0.9149,0.9994,0.8565,0.9999,0.7846,0.9999,0.7027,1.0000,0.6149,1.0000,0.5247,1.0000,0.4356,1.0000,0.3507,1.0000,0.2729,1.0000,0.2042,1.0000,0.1460,1.0000,0.0988,1.0000,0.0627,1.0000,0.0366,1.0000,0.0192,1.0000,0.0087,1.0000,0.0032,1.0000,0.0009,1.0000,0.0001,1.0000,0.0000,1.0000,0.0000,
    0.9942,0.9434,0.9942,0.9434,0.9942,0.9434,0.9981,0.9149,0.9994,0.8565,0.9999,0.7846,0.9999,0.7027,1.0000,0.6149,1.0000,0.5247,1.0000,0.4356,1.0000,0.3507,1.0000,0.2729,1.0000,0.2042,1.0000,0.1460,1.0000,0.0988,1.0000,0.0627,1.0000,0.0366,1.0000,0.0192,1.0000,0.0087,1.0000,0.0032,1.0000,0.0009,1.0000,0.0001,1.0000,0.0000,1.0000,0.0000,
    0.9942,0.9434,0.9942,0.9434,0.9942,0.9434,0.9981,0.9149,0.9994,0.8565,0.9999,0.7846,0.9999,0.7027,1.0000,0.6149,1.0000,0.5247,1.0000,0.4356,1.0000,0.3507,1.0000,0.2729,1.0000,0.2042,1.0000,0.1460,1.0000,0.0988,1.0000,0.0627,1.0000,0.0366,1.0000,0.0192,1.0000,0.0087,1.0000,0.0032,1.0000,0.0009,1.0000,0.0001,1.0000,0.0000,1.0000,0.0000,
    0.9942,0.9434,0.9942,0.9434,0.9942,0.9434,0.9981,0.9149,0.9994,0.8565,0.9999,0.7846,0.9999,0.7027,1.0000,0.6149,1.0000,0.5247,1.0000,0.4356,1.0000,0.3507,1.0000,0.2729,1.0000,0.2042,1.0000,0.1460,1.0000,0.0988,1.0000,0.0627,1.0000,0.0366,1.0000,0.0192,1.0000,0.0087,1.0000,0.0032,1.0000,0.0009,1.0000,0.0001,1.0000,0.0000,1.0000,0.0000,
    0.9709,0.9149,0.9709,0.9149,0.9709,0.9149,0.9898,0.9032,0.9970,0.8522,0.9989,0.7824,0.9994,0.7015,0.9999,0.6143,0.9999,0.5243,0.9999,0.4354,1.0000,0.3506,1.0000,0.2728,1.0000,0.2041,1.0000,0.1459,1.0000,0.0988,1.0000,0.0627,1.0000,0.0366,1.0000,0.0192,1.0000,0.0087,1.0000,0.0032,1.0000,0.0009,1.0000,0.0001,1.0000,0.0000,1.0000,0.0000,
    0.9192,0.8466,0.9192,0.8466,0.9192,0.8466,0.9592,0.8625,0.9860,0.8354,0.9944,0.7744,0.9974,0.6972,0.9987,0.6117,0.9992,0.5228,0.9996,0.4344,0.9998,0.3501,0.9999,0.2726,0.9999,0.2040,1.0000,0.1459,1.0000,0.0989,1.0000,0.0627,1.0000,0.0366,1.0000,0.0193,1.0000,0.0088,1.0000,0.0032,1.0000,0.0009,1.0000,0.0001,1.0000,0.0000,1.0000,0.0000,
    0.8916,0.7817,0.8916,0.7817,0.8916,0.7817,0.9130,0.7916,0.9564,0.7918,0.9803,0.7516,0.9906,0.6848,0.9951,0.6045,0.9972,0.5185,0.9983,0.4318,0.9990,0.3486,0.9992,0.2717,0.9995,0.2036,0.9998,0.1458,0.9999,0.0989,0.9999,0.0628,0.9999,0.0367,1.0000,0.0193,1.0000,0.0088,1.0000,0.0033,1.0000,0.0009,1.0000,0.0001,1.0000,0.0000,1.0000,0.0000,
    0.9035,0.7325,0.9035,0.7325,0.9035,0.7325,0.8916,0.7225,0.9159,0.7217,0.9501,0.7034,0.9728,0.6557,0.9850,0.5872,0.9913,0.5081,0.9947,0.4256,0.9966,0.3449,0.9978,0.2697,0.9984,0.2026,0.9989,0.1454,0.9992,0.0988,0.9994,0.0629,0.9996,0.0369,0.9999,0.0195,0.9999,0.0089,0.9999,0.0033,1.0000,0.0009,1.0000,0.0001,1.0000,0.0000,1.0000,0.0000,
    0.9270,0.6777,0.9270,0.6777,0.9270,0.6777,0.9007,0.6610,0.8927,0.6467,0.9139,0.6333,0.9419,0.6036,0.9636,0.5527,0.9776,0.4863,0.9859,0.4122,0.9908,0.3369,0.9938,0.2651,0.9957,0.2002,0.9970,0.1443,0.9978,0.0985,0.9983,0.0630,0.9988,0.0372,0.9990,0.0197,0.9992,0.0091,0.9993,0.0035,0.9995,0.0010,0.9999,0.0002,1.0000,0.0000,1.0000,0.0000,
    0.9471,0.6104,0.9471,0.6104,0.9471,0.6104,0.9205,0.5956,0.8944,0.5753,0.8923,0.5574,0.9090,0.5347,0.9320,0.4990,0.9524,0.4485,0.9675,0.3874,0.9777,0.3214,0.9844,0.2559,0.9888,0.1952,0.9917,0.1419,0.9937,0.0976,0.9951,0.0629,0.9961,0.0375,0.9967,0.0201,0.9973,0.0095,0.9976,0.0037,0.9980,0.0011,0.9982,0.0002,0.9983,0.0000,0.9983,0.0000,
    0.9612,0.5346,0.9612,0.5346,0.9612,0.5346,0.9392,0.5231,0.9094,0.5040,0.8916,0.4838,0.8906,0.4616,0.9031,0.4336,0.9217,0.3962,0.9403,0.3493,0.9557,0.2957,0.9675,0.2398,0.9759,0.1858,0.9819,0.1370,0.9861,0.0956,0.9891,0.0624,0.9913,0.0377,0.9929,0.0206,0.9940,0.0099,0.9949,0.0040,0.9955,0.0012,0.9961,0.0003,0.9964,0.0000,0.9966,0.0000,
    0.9709,0.4563,0.9709,0.4563,0.9709,0.4563,0.9532,0.4475,0.9259,0.4314,0.9024,0.4125,0.8888,0.3911,0.8875,0.3666,0.8963,0.3371,0.9110,0.3015,0.9272,0.2603,0.9423,0.2156,0.9549,0.1706,0.9649,0.1284,0.9725,0.0914,0.9782,0.0609,0.9825,0.0376,0.9857,0.0211,0.9881,0.0105,0.9899,0.0044,0.9913,0.0015,0.9924,0.0004,0.9933,0.0001,0.9940,0.0000,
    0.9769,0.3806,0.9769,0.3806,0.9769,0.3806,0.9626,0.3735,0.9392,0.3603,0.9157,0.3440,0.8964,0.3250,0.8850,0.3033,0.8825,0.2788,0.8880,0.2509,0.8990,0.2194,0.9126,0.1851,0.9265,0.1498,0.9392,0.1155,0.9502,0.0842,0.9592,0.0577,0.9663,0.0367,0.9720,0.0213,0.9765,0.0110,0.9799,0.0049,0.9826,0.0018,0.9848,0.0005,0.9865,0.0001,0.9879,0.0000,
    0.9803,0.3112,0.9803,0.3112,0.9803,0.3112,0.9684,0.3053,0.9483,0.2943,0.9266,0.2806,0.9061,0.2644,0.8894,0.2460,0.8788,0.2255,0.8750,0.2030,0.8777,0.1785,0.8853,0.1525,0.8960,0.1255,0.9081,0.0990,0.9202,0.0742,0.9314,0.0523,0.9413,0.0344,0.9498,0.0208,0.9568,0.0113,0.9626,0.0053,0.9674,0.0021,0.9712,0.0007,0.9743,0.0001,0.9769,0.0000,
    0.9820,0.2502,0.9820,0.2502,0.9820,0.2502,0.9713,0.2452,0.9534,0.2360,0.9335,0.2245,0.9133,0.2110,0.8947,0.1957,0.8795,0.1788,0.8689,0.1607,0.8637,0.1414,0.8637,0.1215,0.8682,0.1011,0.8760,0.0811,0.8858,0.0622,0.8966,0.0452,0.9074,0.0307,0.9176,0.0194,0.9269,0.0111,0.9352,0.0056,0.9423,0.0024,0.9484,0.0008,0.9535,0.0002,0.9579,0.0000,
    0.9821,0.1986,0.9821,0.1986,0.9821,0.1986,0.9719,0.1943,0.9549,0.1865,0.9360,0.1768,0.9162,0.1656,0.8969,0.1531,0.8793,0.1394,0.8646,0.1248,0.8536,0.1098,0.8468,0.0944,0.8444,0.0790,0.8458,0.0640,0.8506,0.0499,0.8578,0.0371,0.8666,0.0261,0.8762,0.0171,0.8860,0.0102,0.8956,0.0055,0.9046,0.0025,0.9128,0.0009,0.9201,0.0003,0.9267,0.0000,
    0.9811,0.1565,0.9811,0.1565,0.9811,0.1565,0.9706,0.1527,0.9534,0.1460,0.9343,0.1379,0.9143,0.1285,0.8943,0.1182,0.8751,0.1072,0.8576,0.0956,0.8426,0.0838,0.8306,0.0719,0.8221,0.0603,0.8171,0.0492,0.8156,0.0387,0.8172,0.0293,0.8213,0.0211,0.8275,0.0142,0.8351,0.0089,0.8437,0.0050,0.8526,0.0025,0.8616,0.0010,0.8703,0.0003,0.8786,0.0000,
    0.9790,0.1230,0.9790,0.1230,0.9790,0.1230,0.9675,0.1196,0.9491,0.1138,0.9289,0.1069,0.9076,0.0991,0.8862,0.0907,0.8652,0.0817,0.8453,0.0725,0.8271,0.0632,0.8111,0.0541,0.7976,0.0453,0.7869,0.0369,0.7792,0.0293,0.7745,0.0223,0.7726,0.0163,0.7733,0.0113,0.7762,0.0073,0.7809,0.0043,0.7870,0.0023,0.7942,0.0010,0.8021,0.0003,0.8104,0.0000,
    0.9758,0.0970,0.9758,0.0970,0.9758,0.0970,0.9629,0.0939,0.9423,0.0889,0.9198,0.0829,0.8964,0.0763,0.8727,0.0693,0.8492,0.0620,0.8266,0.0547,0.8052,0.0474,0.7854,0.0403,0.7676,0.0336,0.7520,0.0274,0.7387,0.0217,0.7280,0.0166,0.7198,0.0123,0.7140,0.0086,0.7106,0.0057,0.7094,0.0035,0.7102,0.0019,0.7127,0.0009,0.7167,0.0003,0.7219,0.0000,
    0.9716,0.0771,0.9716,0.0771,0.9716,0.0771,0.9568,0.0744,0.9331,0.0698,0.9075,0.0646,0.8809,0.0590,0.8539,0.0531,0.8272,0.0471,0.8011,0.0411,0.7762,0.0354,0.7526,0.0299,0.7305,0.0247,0.7103,0.0201,0.6920,0.0158,0.6757,0.0122,0.6615,0.0090,0.6494,0.0064,0.6394,0.0043,0.6314,0.0027,0.6254,0.0015,0.6213,0.0007,0.6189,0.0003,0.6181,0.0000,
    0.9666,0.0622,0.9666,0.0622,0.9666,0.0622,0.9493,0.0597,0.9218,0.0554,0.8922,0.0508,0.8615,0.0459,0.8304,0.0409,0.7996,0.0359,0.7695,0.0310,0.7403,0.0264,0.7125,0.0221,0.6862,0.0181,0.6614,0.0146,0.6383,0.0115,0.6169,0.0088,0.5974,0.0065,0.5795,0.0046,0.5635,0.0031,0.5491,0.0020,0.5364,0.0012,0.5254,0.0006,0.5159,0.0002,0.5079,0.0000,
    0.9607,0.0511,0.9607,0.0511,0.9607,0.0511,0.9405,0.0486,0.9085,0.0447,0.8741,0.0404,0.8386,0.0361,0.8027,0.0317,0.7671,0.0275,0.7323,0.0235,0.6986,0.0198,0.6663,0.0163,0.6355,0.0133,0.6063,0.0106,0.5787,0.0082,0.5528,0.0063,0.5286,0.0046,0.5060,0.0033,0.4850,0.0022,0.4655,0.0014,0.4475,0.0008,0.4308,0.0004,0.4155,0.0002,0.4015,0.0000,
    0.9539,0.0428,0.9539,0.0428,0.9539,0.0428,0.9304,0.0404,0.8933,0.0366,0.8536,0.0327,0.8126,0.0287,0.7714,0.0249,0.7307,0.0213,0.6909,0.0179,0.6524,0.0148,0.6155,0.0121,0.5803,0.0097,0.5469,0.0077,0.5154,0.0059,0.4857,0.0045,0.4578,0.0033,0.4316,0.0023,0.4071,0.0016,0.3842,0.0010,0.3628,0.0006,0.3429,0.0003,0.3242,0.0001,0.3069,0.0000};
float2 PathGgxAlbedo(float roughness,float nv){   // bilinear after the mapping x = sqrt(r) * 23, y = sqrt(N.V) * 23
    const float x=sqrt(saturate(roughness))*23,y=sqrt(saturate(nv))*23;const uint i=min(uint(x),22u),j=min(uint(y),22u);const float fx=x-i,fy=y-j;
    const uint a=(i*24+j)*2,b=a+48;   // the cells (i, j), (i, j + 1), (i + 1, j), (i + 1, j + 1): j + 1 is 2 floats on, i + 1 is 48
    const float2 c00=float2(kPathGgxAlbedo[a],kPathGgxAlbedo[a+1]),c01=float2(kPathGgxAlbedo[a+2],kPathGgxAlbedo[a+3]);
    const float2 c10=float2(kPathGgxAlbedo[b],kPathGgxAlbedo[b+1]),c11=float2(kPathGgxAlbedo[b+2],kPathGgxAlbedo[b+3]);
    return lerp(lerp(c00,c01,fy),lerp(c10,c11,fy),fx);}
// The lobe's albedo for PathFresnel's weight `w`: F = f0 (1 − w s) + w s, s Schlick's (1 − c)⁵, so E = f0 (S − w W) + w W.
float3 PathSpecularAlbedo(float3 f0,float roughness,float nv,float w){const float2 sw=PathGgxAlbedo(roughness,nv);return saturate(f0*(sw.x-w*sw.y)+w*sw.y);}
// Multiple scattering's energy compensation (Fdez-Agüera 2019's form of Kulla-Conty): 1 + F0 (1 / E_ss − 1), E_ss the lobe's albedo at
// F = 1 (S).
float3 PathMultiScatter(float3 f0,float roughness,float nv){return 1+f0*(1/max(PathGgxAlbedo(roughness,nv).x,1e-3)-1);}
// The diffuse lobe's share: what the specular lobe with its compensation does not reflect (energy conserving between the lobes).
float3 PathDiffuseShare(float3 f0,float roughness,float nv,float w){return 1-saturate(PathSpecularAlbedo(f0,roughness,nv,w)*PathMultiScatter(f0,roughness,nv));}

// A vertex of a path: its surface. `albedo` the diffuse lobe's as the BSDF evaluates it, `pick` the one the lobe choice weighs: the
// same at a hit; at the pixel (vertex 0) `albedo` is 1, so that the diffuse estimate comes out demodulated (GXLightCmbAlbedo multiplies
// it by GB2), while the choice still sees GB2's albedo (a black diffuse never drawn). `translucency` DS3's t (GB1.y at the pixel; at a
// hit its record's, T6b), I-0149 T6; `far` where the rays toward the sheet's far side leave from
// (PathFarSide at the pixel: past the sheet, or past the solid it closes).
struct PathVertex {float3 position,geometric,normal,albedo,pick,f0,far;float roughness,grazing,translucency;uint set;};   // grazing: PathFresnel's w, the gloss²

// --- I-0149 T6, translucency (DESIGN §5.2) ---------------------------------------------------------------------------------------
// A thin translucent sheet's transmission lobe, DS3's sun back-light (GXLightAcc_DDirLightShadowed1: 10 t × Col × sat(L·(−V))^32 ×
// ((max(V·N + 1, 0)) / 2)²) made a lobe with its cosine, for l on the far side of the sheet (g·l < 0, g the geometric normal toward the
// eye): f_t |N·l| = (10 t / π) sat(l·(−v))^32 b(v)² |N·l|, × the albedo and the diffuse share S(v) = 1 − E·MS (what leaves through the
// front interface). Under the sun (E = π Col) at normal incidence it gives DS3's 10 t Col × S(v) (S about 0.96; DS3's occlusion weight
// w₀ is 1 at the PT level, where rt_ao does not run: D-0308). Its directional albedo τ(v) is 0.589 t at N·v = 1 with N = g
// (evidence/I-0149/artifacts/t6/lobe.py), at most PATH_TRANSMIT_MOST × t = (20 / 33) t whatever the bump (the lobe's whole integral,
// the design review's L1), (20 / 33) t N·v b² within 3.5 % down to N·v = 0.3 (the lobe choice's weight), so that the diffuse reflection
// takes 1 − PATH_TRANSMIT_MOST × t (energy kept, none created; at oblique views more is taken than the lobe sends: GB1.y ≤ 1 keeps it
// positive). RT_PATH_TRANSLUCENCY_DIFFUSE (rt-path-translucency-diffuse.flag, a test tool): the lobe Lambertian,
// PATH_TRANSMIT_MOST × t max(−N·l, 0) / π, the lobe's most energy at every view where N = g, less where the bump tilts N (a leaf's
// diffuse transmission instead of DS3's glow toward the light).
#define RT_PATH_NO_TRANSLUCENCY 512u       // rt-path-no-translucency.flag: t read as 0 (the integrator before T6, the way back)
#define RT_PATH_TRANSLUCENCY_OPEN 1024u    // rt-path-translucency-open.flag: the back-light's direct light unshadowed, as DS3's (what the ray changes)
#define RT_PATH_TRANSLUCENCY_DIFFUSE 2048u // rt-path-translucency-diffuse.flag: the transmission lobe Lambertian at the same most energy
#define PATH_TRANSMIT_MOST (20.0/33)
#define PATH_THICK_MOST 1.0   // PathFarSide's probe: a solid thicker than this, a thin sheet (m)
float PathTransmitShare(float t){return 1-PATH_TRANSMIT_MOST*t;}   // the diffuse reflection's share beside the transmission
// The lobe's f_t |N·l| at `l` (the caller has checked g·l < 0), before the albedo and S(v).
float PathTransmitLobe(PathVertex x,float3 v,float3 l){
    const float nl=abs(dot(x.normal,l));
    // the Lambertian test lobe: max(−N·l, 0), the cosine draw's own support (the second step review's M-a: |N·l| left a wedge, g·l < 0
    // with N·l > 0, never drawn where the bump tilts N off g)
    if(frame.path[0].w&RT_PATH_TRANSLUCENCY_DIFFUSE)return PATH_TRANSMIT_MOST*x.translucency*max(-dot(x.normal,l),0)/3.14159265;
    const float b=max(dot(x.normal,v)+1,0)*0.5;
    return 10*x.translucency/3.14159265*RtPow(saturate(dot(l,-v)),32)*(b*b)*nl;}
float3 PathTransmit(PathVertex x,float3 v,float3 l){
    return saturate(x.albedo)*PathDiffuseShare(x.f0,x.roughness,dot(x.normal,v),x.grazing)*PathTransmitLobe(x,v,l);}
// The sun's (the step review's M2): DS3's back-light takes Vec_0 as the set gives it inside its power (dp3_sat(Vec_0, −V)^32: |Vec_0|^32,
// its colour unscaled), the lobe's cosine on the unit direction; equal to PathTransmit at |Vec_0| = 1 (its value not read in evidence:
// RESULT « T1 »'s L1).
float3 PathTransmitSun(PathVertex x,float3 v,float3 l0){
    // the Lambertian test lobe scaled by |Vec_0| as the sun's reflection (the second step review's L-b)
    const float3 l=normalize(l0);if(frame.path[0].w&RT_PATH_TRANSLUCENCY_DIFFUSE)return PathTransmit(x,v,l)*length(l0);
    const float b=max(dot(x.normal,v)+1,0)*0.5;
    return saturate(x.albedo)*PathDiffuseShare(x.f0,x.roughness,dot(x.normal,v),x.grazing)*(10*x.translucency/3.14159265)*RtPow(saturate(dot(l0,-v)),32)*(b*b)*abs(dot(x.normal,l));}
// The lobe's draw and density: DS3's lobe as a normalised Phong lobe of exponent 32 about −v (pdf 33 / (2π) cos³² α: the lobe's own
// angular factor cancels in f / pdf); the Lambertian variant's a cosine draw about −N, its value max(−N·l, 0) (f / pdf bounded). Both
// lobes' values vanish on the eye's side of the plane (PathBsdf's g·l < 0), so a draw there is lost, not biased (the first step
// review's M3: no longer folded, the fold left a wedge undrawn: the second's M-a); the Lambertian's energy (20/33) t where N = g, less
// where the bump tilts N off g.
float3 PathTransmitSample(PathVertex x,float3 v,float2 u){
    if(frame.path[0].w&RT_PATH_TRANSLUCENCY_DIFFUSE)return Cosine(-x.normal,u);
    float3 t,b;RtBasis(-v,t,b);const float c=pow(u.x,1.0/33),s=sqrt(max(1-c*c,0)),phi=6.2831853*u.y;
    return normalize(t*(s*cos(phi))+b*(s*sin(phi))-v*c);}
float PathTransmitPdf(PathVertex x,float3 v,float3 l){
    if(frame.path[0].w&RT_PATH_TRANSLUCENCY_DIFFUSE)return max(-dot(x.normal,l),0)/3.14159265;
    return 33/6.2831853*RtPow(saturate(dot(l,-v)),32);}
// The lobe's directional albedo for the lobe choice (the approximation above; the Lambertian variant's at N = g, its bound).
float PathTransmitAlbedo(PathVertex x,float nv){
    if(frame.path[0].w&RT_PATH_TRANSLUCENCY_DIFFUSE)return PATH_TRANSMIT_MOST*x.translucency;
    const float b=(nv+1)*0.5;return 20.0/33*x.translucency*nv*b*b;}
// The diffuse reflection's share at the vertex: the specular's rest × the transmission's rest.
float3 PathReflectShare(PathVertex x,float nv){return PathDiffuseShare(x.f0,x.roughness,nv,x.grazing)*PathTransmitShare(x.translucency);}
// The rays' start on the sheet's far side (the integrator's offset away from the eye's side: g faces the eye).
float3 PathFarOrigin(PathVertex x){return x.far;}
// T1's step review M3: a shading normal turned from the eye (GB0's bump past the silhouette, a hit's interpolated normal) would take no
// light at all (the BSDF's N·V > 0); bent toward the eye `v` until N·V = 0.01 (before its normalisation), the rest of the lobe kept.
float3 PathFaceEye(float3 n,float3 v){const float nv=dot(n,v);return nv>=0.01?n:normalize(n+v*(0.01-nv));}
// The BSDF times the cosine at the vertex `x` for the unit directions `v` (toward the eye) and `l` (toward the light), split into its
// diffuse and specular parts, neither demodulated.
// I-0149 T6: on a translucent vertex the far side's directions (g·l < 0) take the transmission lobe, into the diffuse part.
void PathBsdf(PathVertex x,float3 v,float3 l,out float3 diffuse,out float3 specular){
    diffuse=0;specular=0;
    const float nl=dot(x.normal,l),nv=dot(x.normal,v);
    if(x.translucency>0 && nv>0 && dot(x.geometric,l)<0){diffuse=PathTransmit(x,v,l);return;}
    if(!(nl>0) || !(nv>0) || !(dot(x.geometric,l)>0))return;
    const float alpha=max(x.roughness*x.roughness,1e-3);const float3 h=normalize(v+l);
    const float3 f=PathFresnel(x.f0,dot(v,h),x.grazing);
    specular=f*(PathGgxD(saturate(dot(x.normal,h)),alpha)*PathSmithG2(nv,nl,alpha)/(4*nv))*PathMultiScatter(x.f0,x.roughness,nv);   // × nl / nl
    diffuse=saturate(x.albedo)*PathReflectShare(x,nv)*(nl/3.14159265);}
// The lobes' weights at the vertex (the luminances the lobe choice is drawn from): the diffuse's `pick` × (1 − E·MS) × (1 − (20/33) t),
// the specular's E·MS, the transmission's (T6) `pick` × (1 − E·MS) × τ(v).
void PathLobeWeights(PathVertex x,float nv,out float3 wd,out float3 ws,out float3 wt){
    ws=PathSpecularAlbedo(x.f0,x.roughness,nv,x.grazing)*PathMultiScatter(x.f0,x.roughness,nv);wd=saturate(x.pick)*PathReflectShare(x,nv);
    wt=x.translucency>0?saturate(x.pick)*PathDiffuseShare(x.f0,x.roughness,nv,x.grazing)*PathTransmitAlbedo(x,nv):0;}
// The BSDF's sample at the vertex: one lobe drawn by the weights' luminances (`u.x` against the diffuse's share, then rescaled), one
// direction (cosine for the diffuse, GGX's visible normals for the specular); f cos / pdf over the mixture's pdf of `l` (both lobes'
// densities: one-sample MIS between the lobes), its diffuse and specular parts apart (`wd`, `ws`: each an unbiased estimate of its
// own lobe's share, the first vertex's split for RR), false when the direction is under the surface. `specular` the lobe drawn, `pd`
// the diffuse lobe's probability, `horizon` true where the diffuse lobe was drawn and its direction left the geometric surface (the
// caller's cache term there, PathFrom's rule: T1's step review M4 b).
// I-0149 T6: `pt` the transmission lobe's probability; its directions (g·l < 0) and the reflection lobes' (g·l > 0, the only ones
// PathSample keeps from them) lie on opposite sides, so that the mixture's density at `l` is the side's own lobes'.
float PathPdf(PathVertex x,float3 v,float3 l,float pd,float pt){
    const float nl=dot(x.normal,l),nv=dot(x.normal,v);if(!(nv>0))return 0;
    if(dot(x.geometric,l)<0)return pt>0?pt*PathTransmitPdf(x,v,l):0;
    if(!(nl>0))return 0;
    const float alpha=max(x.roughness*x.roughness,1e-3);const float3 h=normalize(v+l);
    const float ps=PathSmithG1(nv,alpha)*PathGgxD(saturate(dot(x.normal,h)),alpha)/(4*nv);
    return pd*nl/3.14159265+(1-pd-pt)*ps;}
// `through` (T6): the transmission lobe drawn (its direction on the sheet's far side: the caller's next ray leaves from PathFarOrigin);
// its estimate goes into `wd_out`, the diffuse's (DS3 puts its back-light in the diffuse target).
bool PathSample(PathVertex x,float3 v,float3 u,out float3 l,out float3 wd_out,out float3 ws_out,out bool specular,out float pdf,out float pd,out bool horizon,out bool through){
    l=0;wd_out=0;ws_out=0;specular=false;pdf=0;pd=0;horizon=false;through=false;
    const float nv=dot(x.normal,v);if(!(nv>0))return false;
    float3 wd,ws,wt;PathLobeWeights(x,nv,wd,ws,wt);const float ld=RtLuma(wd),ls=RtLuma(ws),lt=RtLuma(wt);if(!(ld+ls+lt>0))return false;
    pd=ld/(ld+ls+lt);const float pt=lt/(ld+ls+lt);through=!(u.x<1-pt);specular=!(u.x<pd) && !through;
    if(through)l=PathTransmitSample(x,v,u.yz);
    else if(!specular)l=Cosine(x.normal,u.yz);
    else{const float3 m=GgxNormal(x.normal,v,max(x.roughness*x.roughness,1e-3),u.yz);l=2*dot(v,m)*m-v;}
    if(through){if(!(dot(x.geometric,l)<0))return false;}   // a draw on the eye's side: lost (the lobe's share there, a grazing view's)
    else{if(!specular && !(dot(x.geometric,l)>0)){horizon=true;return false;}
        if(!(dot(x.geometric,l)>0))return false;}
    pdf=PathPdf(x,v,l,pd,pt);if(!(pdf>0))return false;
    float3 fd,fs;PathBsdf(x,v,l,fd,fs);wd_out=fd/pdf;ws_out=fs/pdf;return all(isfinite(wd_out+ws_out));}

// --- The sources (DESIGN §4.2 step 2) ----------------------------------------------------------------------------------------------
// DS3's light colours are a radiance times π (its diffuse term is Col × N·L × albedo, Lambert's 1 / π folded into the colour; the
// Blinn-Phong normalisation n' / 8 + 1 / 4 the same): the integrator's incident light is π × colour (a directional light's irradiance
// E = π Col, a local light's intensity I = π Col with DS3's falloff of its kind), so that a white Lambert surface keeps DS3's brightness
// under the physical BSDF and the direct light stays in the bounce's, the sky's and the emission's unit (the review's H2).
#define PATH_PI 3.14159265
#define RT_PATH_ONE_COLOUR 1u   // path[0].w (rt-path-one-colour.flag, DESIGN §9 decision 1 (c), a test tool): the diffuse colour on both lobes (refused at the start without rt-path-physical-specular: option b's local specular takes DS3's specular colour)
#define RT_PATH_DS3_LOBES 2u    // (rt-path-ds3-lobes.flag, the positive control, review M10): the sources through DS3's own terms (HitLight's), not the BSDF
#define RT_PATH_SINGLE 4u       // one path a pixel, its lobe drawn by weight (the default since T2's sheet; rt-path-two.flag, a test tool: two at the pixel, one a lobe)
#define RT_PATH_NO_BOUNCE 8u    // T1's third review M4, a frame's share variant (kShareRendererNoGi): the pixel's diffuse path not followed (its bounce out)
#define RT_PATH_NO_SPECULAR 16u // (kShareRendererNoSpecular): the pixel's specular path not followed (its traced specular out; the sources' kept, as SpecularAcc's)
#define RT_PATH_HALF 32u        // I-0149 T2 (rt-path-half.flag, H1's positive control): the pixel's diffuse path followed with probability ½ and weighted 2 (the same mean, more noise)
#define RT_PATH_WATER_HALF 256u  // I-0149 T4 (rt-path-water-half.flag, H6's positive control, the step review's M3): path_water's own texels (read
                                  // from the screen or traced, not DS3's C1 left as it was) kept with probability ½ and weighted 2 (the same mean, more noise in the layer RR sees after its snapshot)
#define RT_PATH_DS3_SPECULAR 128u // the chair's sheen's option b (the default since T2's sheet; rt-path-physical-specular.flag, a test tool, the GGX lobe):
                                  // the local lights' direct light as DS3's, its specular through DS3's lobe × F0, its diffuse × (1 − F0 / 2)
#define RT_PATH_STENCIL_ALL 64u // (rt-path-stencil-all.flag, T2's paired capture): every pixel as the stencil bit 0x08's (T1's coverage), path_mask not drawn
#define RT_PATH_MEDIUM_WITNESS 4096u // I-0149 T7a (rt-path-medium-witness.flag, T7a's positive witness, with rt-path-medium.flag): on a frame FogLeg runs (FogLegOn), the
                                     // integrator's own light out but each leg FogLeg fogs, drawn as PathMediumWitness (its difference against DS3's forward fog on that leg);
                                     // read in the bias check's sums (rt-gi-mean.flag, before RR and the composite), the screen mixing the other passes in
bool PathMediumWitnessOn(){return FogLegOn() && (frame.path[0].w&RT_PATH_MEDIUM_WITNESS)!=0;}
#define RT_PATH_MEDIUM_EYE 16384u   // I-0149 T7a (DESIGN-T7 §2.3 (b), rt-path-medium-eye.flag with the witness): the eye arm, PathMediumEye in place of the pixel's paths
#define RT_PATH_SALT_BASE 0xC0000000u   // the integrator's draws: the pixel's path (0 diffuse or single, 1 specular) in bit 28, the vertex in bits
                                         // 24 to 27, the purpose below 0x100, a light's pick at 0x100 + its index
// The specular lobe's colour of a light whose colours are `col` and `spc` (§9 decision 1 (b), the default: DS3's specular colour as the
// artistic factor on the specular lobe; (c) under RT_PATH_ONE_COLOUR).
float3 PathSpecularColour(float3 col,float3 spc){return (frame.path[0].w&RT_PATH_ONE_COLOUR)?col:spc;}
// A local light's incident colours at `x` (before π and the visibility): toward it `l`, its centre's distance `d`, `ed` the diffuse
// lobe's, `es` the specular lobe's: DS3's falloffs by kind (rt_lights.hlsli's RtLocalLight: the physical window, the spot's cone and
// falloffs by its ShadingMode, the legacy point's, the point's: the diffuse's max(1/d² − 1/R², 0), the specular's 1 − sat(d²/R²)), its
// lobes' shapes left out (the BSDF's own; DESIGN §4.3; under RT_PATH_DS3_SPECULAR, the default, PathDirect takes the specular whole from
// RtLocalLight instead, `es` then only deciding with `ed` whether the light reaches `x`).
bool PathLightIncident(RtLight light,float3 x,out float3 l,out float3 ed,out float3 es){
    const float3 to=light.position.xyz-x;const float d2=dot(to,to);l=to*rsqrt(max(d2,1e-12));ed=0;es=0;
    if(!(d2>0))return false;
    const uint kind=light.kind&RT_LIGHT_KIND;
    float fd=0,fs=0;
    if(light.kind&RT_LIGHT_PHYSICAL){const float w=d2*light.position.w,window=saturate(1-w*w);fd=window*window/max(d2,1e-4);
        if(kind==RT_LIGHT_SPOT){const float4 q4=float4(x,1);if(!(dot(light.to_light[2],q4)>0))return false;
            const float2 q=float2(dot(light.to_light[0],q4),dot(light.to_light[1],q4))/dot(light.to_light[3],q4);const float cone=max(1-dot(q,q),0);
            fd*=light.trans.w>0?cone:cone*cone;}
        fs=fd;}
    else if(kind==RT_LIGHT_SPOT){const float4 q4=float4(x,1);if(!(dot(light.to_light[2],q4)>0))return false;
        const float qw=dot(light.to_light[3],q4);const float2 q=float2(dot(light.to_light[0],q4),dot(light.to_light[1],q4))/qw;
        const float cone=max(1-dot(q,q),0),range=light.position.w,far=saturate(1-qw/range);
        if(light.trans.w>0){fd=max(1/d2-1/(range*range),0)*cone;fs=(1-min(d2/(range*range),1))*cone;}else{fd=far*far*cone*cone;fs=fd;}}
    else if(kind==RT_LIGHT_LEGACY){const float f=1-sqrt(saturate(d2*light.position.w));fd=f*f;fs=fd;}
    else{fd=max(1/d2-light.position.w,0);fs=1-saturate(d2*light.position.w);}
    ed=light.diffuse.rgb*fd;es=PathSpecularColour(light.diffuse.rgb,light.specular.rgb)*fs;
    return any(ed+es>0);}
// A local light's sphere (the soft shadow's), its stop and its shadow segment: the twins of rt_lights.hlsl's RtLightSphere, RtLightStop,
// RtLightAim and RtLightSeen on this pass's constants (the sphere's share frame.sun.w here, frame.offset.w there; the split's bit
// RT_REFLECT_ADDED_SPLIT through RtLightShadowMask): change both.
float PathLightSphere(RtLight light){
    if((light.kind&RT_LIGHT_FLAME)!=0)return frame.sun.w>0?light.to_light[0].x:0;
    const float reach=(light.kind&RT_LIGHT_PHYSICAL)?f16tof32(light.kind>>16):(light.kind&RT_LIGHT_KIND)==RT_LIGHT_SPOT?light.position.w:rsqrt(max(light.position.w,1e-12));
    return frame.sun.w>0?min(frame.sun.w*reach,RtLightRadiusMax):0;}
float PathLightStop(RtLight light){return (light.kind&RT_LIGHT_FLAME)!=0?light.to_light[0].y:max(PathLightSphere(light),0.1);}
float3 PathLightAim(RtLight light,PathVertex x,float3 origin,float2 u){
    float radius=PathLightSphere(light);float3 aim=light.position.xyz;
    if(radius>0){const float3 to=aim-x.position;radius=min(radius,min(abs(dot(x.geometric,to)),abs(dot(x.normal,to))));
        aim=RtDiscSample(aim,normalize(aim-origin),radius,u);}
    return aim;}
float PathLightSeen(float3 origin,RtLight light,float3 aim,float stop){
    const float3 to=aim-origin;const float d=length(to);if(!(d>0))return 1;const float3 dir=to/d;
    float far;
    if((light.kind&RT_LIGHT_KIND)==RT_LIGHT_SPOT){
        const float zs=dot(light.to_light[2],float4(origin,1)),zl=dot(light.to_light[2],float4(aim,1));
        if(!(zs>0))return 1;
        far=zl<0?d*zs/(zs-zl):d;
        if(stop>0 && (light.kind&RT_LIGHT_SHADOWED)==0)far=min(far,d-stop);}
    else{const float n=(light.kind&RT_LIGHT_SHADOWED)!=0?light.trans.w:0;
        if(!(n>0)){if(!(stop>0))return 1;
            if((light.kind&RT_LIGHT_FLAME)!=0){const float3 oc=origin-light.position.xyz;const float b=dot(oc,dir),c=dot(oc,oc)-stop*stop,h=b*b-c;
                far=c<=0?0:h>0?-b-sqrt(h):d;}
            else far=d-stop;}
        else{const float3 o=origin-light.position.xyz;
            const float3 oa=float3(dot(o,frame.right.xyz),dot(o,frame.up.xyz),dot(o,frame.forward.xyz));
            if(!(max(abs(oa.x),max(abs(oa.y),abs(oa.z)))>n))return 1;
            const float3 inv=1/float3(dot(dir,frame.right.xyz),dot(dir,frame.up.xyz),dot(dir,frame.forward.xyz));
            const float3 t1=(-n-oa)*inv,t2=(n-oa)*inv,lo=min(t1,t2),hi=max(t1,t2);
            const float enter=max(lo.x,max(lo.y,lo.z)),leave=min(hi.x,min(hi.y,hi.z));
            far=enter<=leave && enter>0?enter:d;}}
    if(!(far>frame.offset.z))return 1;
    return Occluded(RtLightShadowMask(light),origin,dir,min(far,d))?0:1;}
// The light a vertex receives from the sources with their rays, through the BSDF toward `v` (NEE, DESIGN §4.2 step 2), the diffuse and
// the specular lobes apart: the sun (the set's light 0, Vec_0, Col_0 and Spc_0; its shadow along one direction in frame.sun's cone through RtMaskSun; no FC_ShadowColor
// floor, D-0262; GB1.z's baked sun mask not applied: the review's M5, judged on the interior sheet) and one local light drawn by RIS
// over the vertex's cell of the light grid (the draw keyed by the light's index as HitLight's; its target under RT_PATH_DS3_SPECULAR,
// the default, the diffuse's luminance × max(N·L, 0) plus DS3's specular's, else the cheap luminance of its colours × max(N·L, 0), the
// BSDF evaluated for the drawn light alone: the review's M2), one ray to a point of its sphere. The cover's
// fills are not here: D-0331, none at the rays' hits; at the pixel the `fills` pass draws them with their rays (Thomas 2026-12-02, DS3's
// own terms: the cover is D-0328's, its shape kept; the review's H1 and M7). `origin` the rays' start, `salt` the vertex's.
// `sun_mask`: 1 at the pixel; at a hit HitLight's (PathSunMask: the witness bits RT_REFLECT_HIT_NO_SUN, HIT_SUN_MASK, HIT_LIGHTMAP_MASK).
// `pixel`: the visible pixel (vertex 0), its sun seen as today's sun pass sees it (PathPixelSun below); else a hit's, as HitLight's.
// The pixel's sun visibility as today's sun pass draws it (rt_shadow.hlsl's trace with its default bits 8 and 32: no plane test, each
// alpha-tested card kept by its alpha test lets frame.fog_medium.x through, the sun pass's share EncodeRtPath copies, D-0318's 0.8;
// 0 without the foliage pass, then any caster stops it): FogSunShare, the fog's copy of RtSunFoliage (T1's last step review H1, M1).
// The sun pass traces only the pixels with the G-buffer's stencil bit 0x08 and lights the others without a ray (its `fill`: w 1):
// PathPixel takes this sun only where path_mask found the bit, else 1 without a ray (I-0149 T2, T1's final review M1; every pixel traced
// under RT_PATH_STENCIL_ALL, the paired capture's). The integrator runs only on the frames the traced sun serves (RtPathFrame, T2: T1's
// last step review M1). Its limits: the sun pass's test bits 1 and 2 (FogSunShare's own limit), 16 (the split) and its caster witness
// (bit 4) are not mirrored, nor rt-shadow-witness.flag's 0.5 on surfaces turned from the sun.
float PathPixelSun(float3 origin,float3 toward){
    RayDesc ray;ray.Origin=origin;ray.Direction=toward;ray.TMin=frame.offset.z;ray.TMax=1.0e5;
    return FogSunShare(ray,frame.fog_medium.x);}
// `pixel_ray`: at the pixel, whether its sun is traced (the stencil bit 0x08), else seen whole as the sun pass's `fill` lights it.
void PathDirect(PathVertex x,float3 v,float3 origin,uint2 p,uint salt,float sun_mask,bool pixel,bool pixel_ray,out float3 diffuse,out float3 specular){
    diffuse=0;specular=0;
    float3 fd,fs;
    if((frame.mode&RT_REFLECT_SUN) && sun_mask>0){float3 toward=frame.sun.xyz;
        if(frame.cone>0)toward=RtConeSample(toward,frame.cone,RtRandom2(p,frame.seed,salt+1));
        // T1's final review M2: shaded along the set's own light 0 (Vec_0), as DS3's pass 1 and HitLight shade it, its length kept for
        // the diffuse as theirs (dot(Vec_0, N) unnormalised: the step review's M1; a zero Vec_0 no sun; the specular scaled the same way,
        // the integrator's convention; |Vec_0| as the sets give it, its value not read in evidence: the last step review's L1); frame.sun's
        // cone for the shadow ray alone. At a hit the ray is gated by the plane as HitLight's (its M2), the plane tested on that direction
        // alone, not on Vec_0 (the next step review's M1: PathBsdf's own test passed by the vertex's copy); at the pixel no plane test and
        // the foliage's share, as today's pixel sun (PathPixelSun; the last step review's H1 and M1).
        const float3 l0=SetRow(x.set,0).xyz;const float l0_length=length(l0);
        // I-0149 T6: a translucent vertex with Vec_0 behind its plane (g, the design review's M1: the plane decides the side, the shading
        // normal enters the cosine alone) takes the transmission lobe at Vec_0 with Col_0, its ray in frame.sun's cone from the far side
        // (PathFarOrigin) where that direction is behind the plane too (at a hit only there, as HitLight's plane gate), else from the eye's
        // side; under RT_PATH_TRANSLUCENCY_OPEN unshadowed, as DS3's back-light (its occlusion weight r6.x and GB1.z's mask not mirrored: M5's).
        if(x.translucency>0 && l0_length>0 && dot(x.geometric,l0)<0 && (pixel || dot(toward,x.geometric)<0)){
            fd=PathTransmitSun(x,v,l0);const float3 col=SetRow(x.set,4).rgb;
            if(any(fd*col>0)){const float3 o=dot(toward,x.geometric)<0?PathFarOrigin(x):origin;
                const float seen=(frame.path[0].w&RT_PATH_TRANSLUCENCY_OPEN)?1:pixel?(pixel_ray?PathPixelSun(o,toward):1):(Occluded(RtMaskSunBits,o,toward,1.0e5)?0:1);
                diffuse+=PATH_PI*sun_mask*seen*fd*col;}}
        // The reflection's gate as without T6, at any t: at a hit the cone sample in front of the plane (HitLight's gate), at the pixel
        // none (`pt0` and DS3's pass 1: the bumped N's own cosine decides); the transmission above added to it where both are taken (the
        // pixel), as DS3 adds its back-light to its Lambert, and never both at a hit (the transmission's cone sample is behind the plane).
        // Its diffuse × the reflection share (PathBsdf's PathReflectShare). The merged tree's final review M1a and its step review M1: a
        // plane test on Vec_0 had dropped the reflection at t > 0 and kept it at t = 0, a step at t = 0+.
        if(l0_length>0 && (pixel || dot(toward,x.geometric)>0)){PathVertex y=x;y.geometric=l0/l0_length;PathBsdf(y,v,l0/l0_length,fd,fs);
            const float3 col=l0_length*SetRow(x.set,4).rgb,spc=l0_length*PathSpecularColour(SetRow(x.set,4).rgb,SetRow(x.set,8).rgb);
            if(any(fd*col+fs*spc>0)){const float seen=pixel?(pixel_ray?PathPixelSun(origin,toward):1):(Occluded(RtMaskSunBits,origin,toward,1.0e5)?0:1);
                diffuse+=PATH_PI*sun_mask*seen*fd*col;specular+=PATH_PI*sun_mask*seen*fs*spc;}}}
    uint first=0,count=frame.lights;const bool cell=LightCell(x.position,first,count);
    // T2, the chair's sheen's option b (RT_PATH_DS3_SPECULAR, the default): the local lights' direct light as HitLight draws it. The
    // specular is RtLocalLight's lobe × F0 (DS3's Blinn-Phong, no 1 / N·V, its colour and falloff DS3's), the diffuse Lambert × (1 − F0 / 2),
    // DS3's share, not 1 − E·MS (step review M1), wherever the BSDF would light the vertex (N·L, N·V and the geometric normal's test). The
    // pick's target covers the DS3 specular's support: its reflection lobe (the legacy point, and the spot without its ShadingMode,
    // physical or not) has no N·L, so a light just under the horizon still lights a grazing view there, as
    // HitLight's own pick takes it (M2, L4). The gloss is the vertex's, saturated as the G-buffer's UNORM stores it at the pixel; at a hit
    // a material's gloss above 1 is clamped where HitLight keeps it (L1). The normal is the eye-bent one (PathFaceEye), GB0's except
    // where N·V < 0.01 (L2).
    // I-0149 T6, a translucent vertex (t > 0): under option b RtLocalLight's terms with t, its wrapped diffuse and its back-light (TL.x,
    // TL.y) × (1 − F0 / 2) × the albedo, DS3's `pt`'s, both in the target and both × the light's ray, which leaves from the sheet's far side
    // where the light is behind the sheet's plane (g·l < 0; RtRayOrigin's rule on the geometric plane), else from the eye's side; its
    // specular kept for a light behind the plane, at the pixel and at a hit alike, as `pt` and HitLight keep it (the merged tree's final
    // review M1b and its step review M1), × that ray: from the far side at t > 0, from the eye's side at t = 0 (and in HitLight), so its
    // visibility steps at t = 0+ (the sheet no longer shadows it), as `pt`'s RtRayOrigin does; the sun's reflection at the pixel is
    // traced from the eye's side (the second step review's M1, an open departure). Under RT_PATH_TRANSLUCENCY_OPEN
    // the back-light of every candidate is added unshadowed, as `pt` adds it, and left out of the target. Under option a the BSDF's
    // transmission lobe (PathBsdf) for a light behind the plane, its target the lobe's luminance × π. t = 0: T2's terms unchanged.
    const bool ds3=(frame.path[0].w&RT_PATH_DS3_SPECULAR)!=0,translucent=x.translucency>0,open=(frame.path[0].w&RT_PATH_TRANSLUCENCY_OPEN)!=0;
    RtLitSurface ls;ls.position=x.position;ls.eye=-v;ls.normal=x.normal;ls.gloss=sqrt(x.grazing);ls.translucency=x.translucency;
    float sum=0,chosen=0;uint pick=0;float3 sd=0,sdd=0,unshadowed=0;
    for(uint j=0;j<count;++j){const uint index=cell?light_grid.Load(4*(first+j)):j;float3 l,ed,es;
        if(!PathLightIncident(lights[index],x.position,l,ed,es))continue;
        float target;float3 s=0,dd=0;
        if(ds3){float3 dl,tl,sl;RtLocalLight(lights[index],ls,dl,tl,sl);s=max(sl,0)*x.f0;
            if(translucent){
                const float3 back=dot(x.geometric,l)<0?max(tl,0)*(1-x.f0*0.5)*saturate(x.albedo):0;if(open)unshadowed+=back;   // the step review's L1: the plane decides
                dd=max(dl,0)*(1-x.f0*0.5)*saturate(x.albedo)+(open?0:back);target=RtLuma(dd)+RtLuma(s);}
            else target=RtLuma(ed)*max(dot(x.normal,l),0)+RtLuma(s);}
        else{target=RtLuma(ed+es)*max(dot(x.normal,l),0);
            if(translucent && dot(x.geometric,l)<0)target=RtLuma(ed*PathTransmit(x,v,l))*PATH_PI;}
        if(!(target>0))continue;
        sum+=target;if(RtRandom2(p,frame.seed,salt+0x100+index).x*sum<target){pick=index;chosen=target;sd=s;sdd=dd;}}
    diffuse+=unshadowed;
    if(sum>0){const RtLight light=lights[pick];float3 l,ed,es;PathLightIncident(light,x.position,l,ed,es);
        const float3 o=translucent && dot(x.geometric,l)<0?PathFarOrigin(x):origin;
        if(ds3 && translucent){fd=0;fs=0;}   // its terms whole in sdd and sd
        else if(ds3){const float nl=dot(x.normal,l);
            fd=nl>0 && dot(x.normal,v)>0 && dot(x.geometric,l)>0?saturate(x.albedo)*(1-x.f0*0.5)*(nl/PATH_PI):0;fs=0;}
        else PathBsdf(x,v,l,fd,fs);
        if(any(fd*ed+fs*es+sd+sdd>0)){const float seen=PathLightSeen(o,light,PathLightAim(light,x,o,RtRandom2(p,frame.seed,salt+3)),PathLightStop(light));
            const float w=PATH_PI*seen*sum/chosen;diffuse+=fd*ed*w+sdd*(w/PATH_PI);
            specular+=ds3?sd*(w/PATH_PI):fs*es*w;}}}
// The positive control's sources at the pixel (RT_PATH_DS3_LOBES, review M10): DS3's own terms as today's chain draws them, the sun
// as DDirLightShadowed1's light 0 (DirLights' first light, its visibility traced) and the local light as HitLight's draw (diffuse ×
// (1 − F0 / 2), specular × F0, before the albedo), so that the integrator's direct light can be compared with today's sun and `pt`.
void PathDirectDs3(PathVertex x,float3 v,float3 origin,float gloss,uint2 p,uint salt,bool pixel_ray,out float3 diffuse,out float3 specular){
    diffuse=0;specular=0;
    if(frame.mode&RT_REFLECT_SUN){float3 toward=frame.sun.xyz;
        if(frame.cone>0)toward=RtConeSample(toward,frame.cone,RtRandom2(p,frame.seed,salt+1));
        // today's pixel sun: no plane test, the foliage's share (rt_shadow.hlsl's trace; the last step review's H1); `fill`'s 1 off the bit 0x08 (T2)
        const float seen=pixel_ray?PathPixelSun(origin,toward):1;
        const float4 l0=SetRow(x.set,0);const float nl=dot(l0.xyz,x.normal);
        diffuse+=SetRow(x.set,4).rgb*seen*(1-x.f0)*saturate(nl);specular+=SetRow(x.set,8).rgb*seen*DirSpecular(l0,x.normal,v,x.f0,gloss,nl);
        // I-0149 T6: DDirLightShadowed1's back-light where t > 0, unshadowed (its occlusion weight r6.x not mirrored), no (1 − F0)
        if(x.translucency>0){const float b=max(dot(v,x.normal)+1,0)*0.5;diffuse+=SetRow(x.set,4).rgb*(10*x.translucency)*RtPow(saturate(dot(l0.xyz,-v)),32)*(b*b);}}
    // T6: RtLocalLight with t (the wrapped diffuse), each light's back-light added unshadowed × (1 − F0 / 2), as `pt` adds it
    RtLitSurface ls;ls.position=x.position;ls.eye=-v;ls.normal=x.normal;ls.gloss=gloss;ls.translucency=x.translucency;
    uint first=0,count=frame.lights;const bool cell=LightCell(x.position,first,count);
    float sum=0,chosen=0;uint pick=0;float3 cd=0,cs=0;
    for(uint j=0;j<count;++j){const uint k=cell?light_grid.Load(4*(first+j)):j;float3 dl,tl,sl;RtLocalLight(lights[k],ls,dl,tl,sl);diffuse+=max(tl,0)*(1-x.f0*0.5);dl=max(dl,0)*(1-x.f0*0.5);sl=max(sl,0)*x.f0;
        const float target=RtLuma(dl+sl);if(!(target>0))continue;
        sum+=target;if(RtRandom2(p,frame.seed,salt+0x100+k).x*sum<target){pick=k;chosen=target;cd=dl;cs=sl;}}
    // T6's step review M1: the chosen light's ray from RtRayOrigin's side, as `pt` (a translucent surface lit from behind along N: from
    // its light's side, moved along ±N; else the eye's side)
    if(sum>0){const RtLight light=lights[pick];float3 o=origin;
        if(x.translucency>0){const float lit_side=dot(x.normal,light.position.xyz-x.position);
            if(dot(x.normal,v)*lit_side<0)o=x.position+(lit_side<0?-x.normal:x.normal)*(frame.offset.x+frame.offset.y*length(x.position-frame.position.xyz));}
        const float seen=PathLightSeen(o,light,PathLightAim(light,x,o,RtRandom2(p,frame.seed,salt+3)),PathLightStop(light));
        diffuse+=cd*seen*sum/chosen;specular+=cs*seen*sum/chosen;}}

// The sun's factor at a hit as HitLight takes it (T1's third review M4: the live witness bits reach the integrator's hits too).
float PathSunMask(RtSurface h,RtInstanceRow row){
    if(frame.mode&RT_REFLECT_HIT_NO_SUN)return 0;
    return h.ambient==RT_AMBIENT_DOL?((frame.mode&RT_REFLECT_HIT_LIGHTMAP_MASK)?saturate(h.lightmap_sun):1):(frame.mode&RT_REFLECT_HIT_SUN_MASK) && (row.lit.x&1u)!=0?saturate(row.mask.x):1;}
// --- The path (DESIGN §4.2) --------------------------------------------------------------------------------------------------------
// The sun's disc in the sky's forward slices is the sun NEE already counts: a path ray that misses within the sun's cone takes no sky
// (the review's H4; the drawn disc INFERRED within the cone, at least half a degree: cos 0.5° = 0.99996).
bool PathInSun(float3 dir){return (frame.mode&RT_REFLECT_SUN) && dot(dir,frame.sun.xyz)>=min(frame.cone>0?frame.cone:1,0.99996);}
// One path from the pixel (its rays' `origin`, its distance `start` from the eye) along its first direction `l` (drawn by the caller), the first vertex's lobe weights `wd` and
// `ws`: the light arriving along `l` (the next vertex's sources, its emission, its own bounces, the cache's answer at the last traced
// vertex), added to `diffuse` × wd and to `specular` × ws, the specular's share fogged along its first leg as today's reflections are
// (RtForwardFog from the hit's set, the review's L2; the diffuse's not: DS3's fog is the eye's, R7a). `distance` the first hit's
// (RT_REFLECT_FAR a miss). Every later vertex draws its lobe from the mixture (PathSample). D-0256's count: frame.bounces traced hits.
// I-0149 T4a: PathFollow's walk alone (PathArrive): the light arriving along `l` at `origin` (its first ray from `first_tmin`; `first_met`
// not RT_PATH_TRACE: that ray's result already traced by the caller, `first_h`, `first_row` and `first_t` TraceSurface's), unfogged, with the first leg's sky, the first
// hit's specular term, the first hit's point and light set (`first_surface` false on a miss or an unread hit) and RR's first-hit distance;
// PathFollow weighs and fogs it for the pixel, the water's refraction (path_water) fogs it from the eye.
// I-0149 T6, the design review's H1: a translucent pixel's surface is a thin sheet (a banner, a leaf) or the near face of a solid (a
// candle's wax: GB1.y 0.49 at Firelink, t6/CENSUS-TRANSLUCENT.md). One closest-hit probe from just past the sheet along −g, up to
// PATH_THICK_MOST: a back face of a surface that is not alpha-tested met first means the pixel closes a solid, and the light behind it
// reaches it through its body, the far side's rays then leaving from that exit point moved off it (so that the solid does not shadow
// itself toward a light behind it, nor bring its far face's light back through the cache; a light between its front and back
// planes, a candle's own flame, still sends the ray back into it: only the luminaire rule keeps that wax from casting: under
// local_all_casters, a placed object (an o model, or an m model of kind 0) with an emissive slice, its box at most kNativeLuminaireExtent
// a side, not already a local caster (12_scene_collect.inc; not checked for Firelink's candles: an effect's flame beside a plain wax
// model would be shadowed by it), the final review's L3 and the merged tree's L5); else (a miss, a front face, an alpha-tested card) from just
// past the sheet. The solid's inside is not traced (a medium, T7's). The step reviews' M4 and M-b: the probe meets only the pixel's own
// instance (a first, bare ray along the eye's line through the pixel names it: RtFirstInstance, no material read, the second's L-c;
// over r ± 8 offsets, the third's L2 and the fourth's M1: ray geometry standing before the raster's depth not passed, an occluder
// nearer the eye that the raster did not draw there (a near-plane clip, a dithered fade, an alpha texel kept at another mip) not
// named beyond 8 offsets; within them it still is, the far side then just past the sheet: the fifth's L1), the probe's candidates its alone (every
// triangle a candidate under `only`: the third's H1), so that another instance inside or against the solid (a holder, a fused candle,
// a wick of its own) neither hides the exit nor lends one; a sheet lying on a board of the same instance (a map piece's geometries)
// still exits past the board. That first ray reaches a few offsets past the pixel (the ray geometry behind the raster's depth); where
// it meets nothing, the probe takes any instance's back face (the first rule). The facing needs the vertex normal, as RtMaterialAt decides it, so the probe stays a TraceSurface (L4
// left). PATH_THICK_MOST a chosen bound (L6): a solid deeper than 1 m keeps the far side's rays just past its face (its own back
// occludes them).
// T6b: the probe itself, `instance` the surface's own (RT_NONE: any instance's back face, the first rule); `r` the vertex's distance
// from the eye (the offset's scale). A hit's instance is TraceSurface's own (met_instance), no naming ray.
float3 PathFarProbe(PathVertex x,uint instance,float r){
    const float back=frame.offset.x+frame.offset.y*r;const float3 o=x.position-x.geometric*back;const float cone=2*frame.jitter.w/frame.position.w;
    RtSurface h;RtInstanceRow row;float t;
    RayDesc ray;ray.Origin=o;ray.Direction=-x.geometric;ray.TMin=0;ray.TMax=PATH_THICK_MOST;
#if RT_SER_REORDER==2 || RT_PATH_PROBE   // path_ser's hang's bisection (rt_reflect.hlsl's RT_SER_REORDER 2); the other builds keep the line below as it was (their DXIL byte for byte: the step review's M1)
    RT_SER_SITE_SET(RT_SER_SITE_PROBE)const uint met=TraceSurface(ray,r,cone,h,row,t,instance);RT_SER_SITE_SET(RT_SER_SITE_OTHER)
    if(met==RT_MET_SURFACE && h.back && !(met_flags&RT_RECORD_ALPHA))return h.position-h.geometric*back;
#else
    if(TraceSurface(ray,r,cone,h,row,t,instance)==RT_MET_SURFACE && h.back && !(met_flags&RT_RECORD_ALPHA))return h.position-h.geometric*back;
#endif
    return o;}
float3 PathFarSide(PathVertex x,float3 v,float r){
    const float back=frame.offset.x+frame.offset.y*r;
    RayDesc own;own.Origin=frame.position.xyz;own.Direction=-v;own.TMin=max(r-8*back,0);own.TMax=r+8*back;
    return PathFarProbe(x,RtFirstInstance(own),r);}
#define RT_PATH_TRACE 0xFFFFFFFFu
// I-0149 T6: `first_through` the first leg leaves a translucent sheet's far side (its transmission lobe drawn). A transmission leg
// whose hit is the back face of an opaque surface (not alpha-tested) has started inside a solid (a wall's vertex colour, a body): the
// sheet is no thin sheet there and the leg brings nothing (a thick volume is T7's), rather than the light of the solid's far face.
#if RT_PATH_MEDIUM_ARMS
// T7c (its step review M1): PathArrive's last call's first leg met nothing (the sky's branch); false for a hit, a hit without its records or material (D-0197) and T6's
// inside-a-solid break, which take no matter on that leg (PathFollow's diffuse share). The arms' builds only (the default programmes' PathArrive unchanged).
static bool path_first_missed=false;
#endif
float3 PathArrive(uint2 p,uint path,float3 origin,float start,float3 l,bool diffuse_leg,float first_tmin,uint first_met,RtSurface first_h,RtInstanceRow first_row,float first_t,
    out float3 first_sky,out float3 first_glossy,out float3 first_hit,out uint first_set,out bool first_surface,out float distance,bool first_through=false,uint first_instance=RT_NONE){
    distance=RT_REFLECT_FAR;
    const uint last=PathVertices();const bool cache=!(frame.mode&RT_REFLECT_PATH_NO_CACHE);const bool ds3=(frame.path[0].w&RT_PATH_DS3_LOBES)!=0;
    const float cone=2*frame.jitter.w/frame.position.w;
    float3 through=1,arrived=0;first_hit=0;first_set=0;first_surface=false;
    // The fifth review's M2 and L3: the first leg's sky and the first hit's specular term, kept apart for the diffuse estimate alone (wd's:
    // the GI's tools, rt-sky-diffuse-x and rt-gi-no-glossy, act on the diffuse bounce's first leg and hit, never on the pixel's specular
    // estimate); a later diffuse leg's sky is scaled in both estimates, as PathFrom scales it in trace_hit and the GI.
    first_sky=0;first_glossy=0;bool through_leg=first_through;
#if RT_PATH_MEDIUM_ARMS
    path_first_missed=false;
#endif
    [loop]for(uint k=1;k<=last;++k){
        const uint salt=RT_PATH_SALT_BASE|(path<<28)|(k<<24);
        RayDesc ray;ray.Origin=origin;ray.Direction=l;ray.TMin=k==1?first_tmin:frame.offset.z;ray.TMax=1.0e5;
        RtSurface h;RtInstanceRow row;float t;
        // T6b: the hit's instance for PathFarProbe (a first hit handed in by the water's or the crystal's layer: `first_instance`, their
        // TraceSurface's met_instance; the step review's L5)
        uint met,instance=RT_NONE;if(k==1 && first_met!=RT_PATH_TRACE){met=first_met;h=first_h;row=first_row;t=first_t;instance=first_instance;}else{RT_SER_SITE_SET(k==1?RT_SER_SITE_FIRST:RT_SER_SITE_LATER)met=TraceSurface(ray,start,cone,h,row,t);RT_SER_SITE_SET(RT_SER_SITE_OTHER)instance=met_instance;}
        if(k==1)distance=met==RT_MET_SURFACE?min(t,RT_REFLECT_FAR):RT_REFLECT_FAR;   // a miss or a hit without its records: far, as trace_hit (the re-review's M-B)
        if(met==RT_MET_NOTHING){float3 sky=0;
            if(!(frame.mode&RT_REFLECT_GI_NO_SKY) && !PathInSun(l))SkyRadiance(ray,start,cone,sky);
            if(k==1)first_sky=sky;else if(diffuse_leg)sky*=frame.sky_diffuse.x;   // I-0144 tranche 2's test tool (1 by default), PathFrom's diffuse leg's
#if RT_PATH_MEDIUM_ARMS
            if(k==1)path_first_missed=true;
            [branch]if(k>1 && FogLegsOn())sky=FogLegMatterOn(sky,FogLegMatter(origin,origin+l*frame.fog_slices.y,p,salt));   // T7c: a later leg's miss through the matter (to the volume's far plane)
#endif
            arrived+=through*sky;break;}
        if(met!=RT_MET_SURFACE)break;   // a hit without its records or material: nothing (D-0197)
        if(through_leg && h.back && !(met_flags&RT_RECORD_ALPHA))break;   // T6: inside a solid (above)
        PathVertex n;n.position=h.position;n.geometric=h.geometric;n.normal=PathFaceEye(h.normal,-l);n.albedo=h.albedo;n.pick=h.albedo;n.f0=h.f0;
        n.roughness=h.roughness;n.grazing=saturate(h.gloss)*saturate(h.gloss);n.set=row.lit.w<frame.sets?row.lit.w:0;
        // T6b (DESIGN §5.2): the hit's t (its record's: the G-buffer programme's GB1.y), the same lobe as at the pixel, its far side
        // probed in its own instance; none under the control (its hits are today's chain's: HitLight without t) or without translucency
        n.translucency=(ds3 || (frame.path[0].w&RT_PATH_NO_TRANSLUCENCY))?0:h.translucency;
        n.far=n.translucency>0?PathFarProbe(n,instance,length(h.position-frame.position.xyz)):n.position;   // t 0: never read (the merged tree's final review L7)
        if(k==1){first_surface=true;first_hit=h.position;first_set=n.set;}
#if RT_PATH_MEDIUM_ARMS
        // T7c (rt_reflect.hlsl's FogLegMatter): a leg past the first through the matter, its scattered light on the throughput before it, the rest attenuated
        // (the first leg's is PathFollow's: FogLeg on its specular share, FogLegMatter on its diffuse share)
        [branch]if(k>1 && FogLegsOn()){const float4 mm=FogLegMatter(origin,h.position,p,salt);const float kept=exp(-mm.w);arrived+=through*mm.rgb*(1-kept);through*=kept;}
#endif
        const float3 nv=-l;
        float3 norigin=h.position+h.geometric*(frame.offset.x+frame.offset.y*length(h.position-frame.position.xyz));
        float3 light=HitEmission(h);
        if(ds3){float3 direct,glossy;HitLight(h,row,l,p,salt,direct,glossy);light+=h.albedo*direct+glossy;if(k==1)first_glossy=glossy;}
        else{float3 dd,ds;PathDirect(n,nv,norigin,p,salt,PathSunMask(h,row),false,true,dd,ds);light+=dd+ds;if(k==1)first_glossy=ds;}
        // The last traced vertex: the cache's answer for the rest, on the diffuse lobe's share as at a horizon end below (the BSDF's energy;
        // PathFrom weighs it by the albedo alone: T1's re-review M-C, one weight at both places).
        if(k==last){if(cache)light+=saturate(h.albedo)*PathReflectShare(n,dot(n.normal,nv))*HitAmbient(h,t);
            arrived+=through*light;break;}
        arrived+=through*light;
        // The next direction from the mixture; a black vertex or a specular draw under the surface ends the path (its share lost, a
        // microfacet sample's); a diffuse draw under the geometric surface ends it with the cache's answer over the diffuse lobe's
        // probability (PathFrom's rule, the cache update's: T1's step review M4 b).
        const float3 u=float3(RtRandom2(p,frame.seed,salt+4),RtRandom2(p,frame.seed,salt+5).x);
        float3 nl,bd,bs;bool drew_specular,horizon,drew_through;float pdf,pd;
        if(!PathSample(n,nv,u,nl,bd,bs,drew_specular,pdf,pd,horizon,drew_through)){
            if(horizon && cache && pd>0)arrived+=through*saturate(h.albedo)*PathReflectShare(n,dot(n.normal,nv))/pd*HitAmbient(h,t);
            break;}
        through*=bd+bs;diffuse_leg=!drew_specular;through_leg=drew_through;
        if(drew_through)norigin=PathFarOrigin(n);
        // I-0132 R11a's Russian roulette (never on the reference's paths).
        if(cache && (frame.mode&RT_REFLECT_ROULETTE)){const float q=min(max(through.r,max(through.g,through.b)),1);
            if(!(RtRandom2(p,frame.seed,salt+6).x<q))break;
            through/=q;}
        origin=norigin;l=nl;start+=t;}
    return arrived;}
// I-0149 T5 (the cards, D-0341): `cards` the effect cards' weight on the specular share (EffectCardWeight of the pixel's roughness; 0 none),
// composed over the fogged light `seen` (the diffuse's never: H4), `set` their fog set (the pixel's).
void PathFollow(uint2 p,uint path,float3 origin,float start,float3 l,float3 wd,float3 ws,bool diffuse_leg,
    inout float3 diffuse,inout float3 specular,out float distance,float cards=0,uint set=0,bool through=false){
    const float3 eye_origin=origin;float3 first_sky,first_glossy,first_hit;uint first_set;bool first_surface;
    const float3 arrived=PathArrive(p,path,origin,start,l,diffuse_leg,frame.offset.z,RT_PATH_TRACE,(RtSurface)0,(RtInstanceRow)0,0,first_sky,first_glossy,first_hit,first_set,first_surface,distance,through);
    if(!all(isfinite(arrived)))return;
    // I-0149 T7a's positive witness (RT_PATH_MEDIUM_WITNESS): the leg's diffuse share out, its specular share PathMediumWitness alone where FogLeg runs.
    const bool witness=PathMediumWitnessOn();
#if RT_PATH_MEDIUM_ARMS
    // T7c: the first leg's diffuse share through the matter (to its hit, or to the volume's far plane on a miss; none on a hit without its records or inside a solid:
    // the step review's M1), its salt the first vertex's
    float3 arrived_d=arrived+(frame.sky_diffuse.x-1)*first_sky-((frame.mode&RT_REFLECT_GI_NO_GLOSSY)?first_glossy:0);
    [branch]if(!witness && FogLegsOn() && any(wd>0) && (first_surface || path_first_missed))arrived_d=FogLegMatterOn(arrived_d,FogLegMatter(eye_origin,first_surface?first_hit:eye_origin+l*frame.fog_slices.y,p,RT_PATH_SALT_BASE|(path<<28)|(1u<<24)));
    if(!witness)diffuse+=wd*arrived_d;
#else
    if(!witness)diffuse+=wd*(arrived+(frame.sky_diffuse.x-1)*first_sky-((frame.mode&RT_REFLECT_GI_NO_GLOSSY)?first_glossy:0));
#endif
    float3 seen=arrived;
    if(first_surface){float4 fog[6];[unroll]for(uint j=0;j<6;++j)fog[j]=asfloat(fogs.Load4(96*first_set+16*j));
        // I-0149 T7a (DESIGN-T7 §3; rt-path-medium.flag): the medium on the specular leg (FogLeg, its draw at the vertex bits 15) where its result is used (any(ws > 0): the
        // step review's M1, a pixel without the specular path or the diffuse path under rt-path-two pays none), else DS3's forward fog (`seen` reaches the pixel through ws alone).
        const uint first_row=first_set<frame.sets?first_set:0;
        // A [branch] if, not ?: (whose short-circuit is HLSL 2021's alone): the default programmes run RtForwardFog only.
        [branch]if(FogLegOn() && any(ws>0)){seen=FogLeg(arrived,eye_origin,first_hit,fog,SetRow(first_row,4).rgb,p,RT_PATH_SALT_BASE|(path<<28)|(15u<<24)|0x30u);
            // The witness: the leg's difference, not weighted by ws (each fogged leg's own, the pixel's share apart), the cards not composed.
            [branch]if(witness){specular+=PathMediumWitness(seen,RtForwardFog(arrived,first_hit,eye_origin,frame.position.y,fog,FogDensityOf()));return;}}
        else seen=RtForwardFog(arrived,first_hit,eye_origin,frame.position.y,fog,FogDensityOf());}
    if(witness)return;   // a leg FogLeg did not fog: a miss, or ws 0 (rt-path-two's diffuse path; a pixel off the stencil bit 0x08 or a transmission draw: no specular weight); under one path a diffuse draw has ws > 0 and is fogged: nothing drawn
    // The witness (rt-effects-witness.flag) on every specular leg, a rough one included, so that it draws what the specular rays carry
    // from the cards alone (the final review's M2); the direct lights' specular (PathDirect) stays, as at RT.
    if(any(ws>0) && (cards>0 || frame.effects.w==2u))seen=EffectsComposed(eye_origin,l,frame.offset.z,distance,set,cards,seen);
    specular+=ws*seen;}
// I-0149 T7a's eye arm (DESIGN-T7 §2.3 (b); rt-path-medium-eye.flag, a bounded run's test tool, with the witness: RT_PATH_MEDIUM_EYE): FogLeg along the eye's own ray (the camera
// to the pixel's surface; `lit` the pixel's direct light as the arrived light, Contrast's L) against FogEval at that pixel (fog_apply's expression, its rows on the integrator's
// constants that frame: RtPathMediumRows), drawn as the witness draws a leg (PathMediumWitness: red FogLeg's rise, blue its drop, green FogEval's luma / 4), the pixel's paths
// not followed. A check of the plumbing, not of the turn; its known non-zero parts: FogAmounts' near medium and the matter's ratio (FogLeg's amounts the authored law alone),
// the medium's e^(-tau) over 6 taps against the 64 slices' sum (the dust's and mist's in FogEval, the matter texture's in FogLeg), FogEval's means at the pixel's cell against
// FogLeg's taps along the ray (each tap's own cell, the sun turned to the ray's direction), and the far light at the leg's length (FogEval's at r: the same here).
// Not fog_apply's own Contrast (the step review's L10): fog_apply takes L from the lit HDR's copy (or clears Contrast without it); here both sides take L from the
// pixel's direct light alone, the same L for both, so Contrast cancels out of the difference only as far as the two expressions agree.
float3 PathMediumEye(uint2 p,float3 eye,float r,uint set,float3 lit){
    float4 fog[6];[unroll]for(uint j=0;j<6;++j)fog[j]=asfloat(fogs.Load4(96*set+16*j));const float3 col0=SetRow(set,4).rgb;
    const float3 leg=FogLeg(lit,frame.position.xyz,frame.position.xyz+eye*r,fog,col0,p,RT_PATH_SALT_BASE|(15u<<24)|0x31u);
    const float4 f=FogEval(p,eye,r,0,set,fog,col0,FogContrastLuma(min(lit,65504)));
    return PathMediumWitness(leg,lit*f.a+f.rgb);}
// The pixel's paths: false where the pixel has no surface or nothing is traced (its outputs 0). `diffuse` the light leaving the pixel's
// surface by its diffuse lobe divided by GB2's albedo alone (light target 0's unit: GXLightCmbAlbedo multiplies it by GB2; the lobe's
// 1 − E·MS stays in it: the review's H3 a), `specular` the light leaving it by its specular lobe, whole (light target 1's: the composite
// adds it as is; H3 b), `distance` RR's specular hit distance (the specular path's first hit). One path drawn from the mixture under
// RT_PATH_SINGLE, the default since T2's sheet (its distance the path's first hit where it drew the specular, else 0: nothing traced);
// two under rt-path-two.flag, one a lobe (the diffuse's cosine draw, the specular's visible normals, each over its own lobe's density:
// today's two paths' rays, the specular's distance where the pixel is marked (the stencil bit 0x08 by T2's path_mask, every pixel under
// RT_PATH_STENCIL_ALL), 0 elsewhere and on the specular share variant's frames: the review's M2).
// RR's specular hit distance as trace_hit writes it (T1's step review M4 a): from the surface to the hit (the ray leaves from `origin`,
// moved toward the eye), RT_REFLECT_FAR for a miss; 0 where nothing is traced (a specular draw under the surface: trace_hit's under
// rt-spec-horizon.flag; its default takes the mirror direction instead).
float PathHitDistance(float3 surface,float3 origin,float3 l,float t){return t>=RT_REFLECT_FAR?RT_REFLECT_FAR:min(length(origin+l*t-surface),RT_REFLECT_FAR);}
// I-0149 T2: `marked` the pixel's G-buffer stencil bit 0x08 (path_mask's, PathStore's read; T1's final review M1): off it, as today's chain
// there, the sun is seen whole without a ray (the sun pass's `fill`) and no specular path is followed (trace_hit's stencil test: no
// traced specular, RR's distance 0); its diffuse path kept (the GI has no stencil test). `albedo` GB2's (the bias check's estimate,
// PathStore). Under RT_PATH_HALF (H1's positive control) the diffuse path of the two at the pixel is followed with probability ½ and
// weighted 2: the same mean, a known larger noise; the specular path, and with it RR's hit distance guide, untouched (nothing under
// RT_PATH_SINGLE).
bool PathKeptHalf(uint2 p,uint salt){return !(frame.path[0].w&RT_PATH_HALF) || RtRandom2(p,frame.seed,salt+7).x<0.5;}
bool PathPixel(uint2 p,bool marked,out float3 diffuse,out float3 specular,out float distance,out float3 albedo){
    diffuse=0;specular=0;distance=0;albedo=0;
    float3 eye;float r;
    if(!(frame.mode&RT_REFLECT_TRACED) || !frame.materials || !PixelSurface(p,eye,r))return false;
    Texture2D<float4> gb0=ResourceDescriptorHeap[frame.gb0],gb1=ResourceDescriptorHeap[frame.gb1],gb2=ResourceDescriptorHeap[frame.gb2],gb3=ResourceDescriptorHeap[frame.gb3];
    const float4 g3=gb3.Load(int3(p,0));const float2 g1=gb1.Load(int3(p,0)).xy;const float gloss=g1.x;
    PathVertex x;x.position=frame.position.xyz+eye*r;x.normal=normalize(gb0.Load(int3(p,0)).xyz*2-1);
    x.geometric=ReflectPlaneNormal(p,x.position,x.normal);x.albedo=1;x.pick=gb2.Load(int3(p,0)).rgb;x.f0=g3.rgb*g3.rgb;
    x.roughness=RtRoughnessOf(gloss);x.grazing=saturate(gloss)*saturate(gloss);x.set=min(uint(g3.w*255),max(frame.sets,1u)-1);albedo=x.pick;
    x.translucency=(frame.path[0].w&RT_PATH_NO_TRANSLUCENCY)?0:saturate(g1.y);   // I-0149 T6: DS3's t (GB1.y, UNORM: at most 1, the lobe's energy kept)
    const float3 v=-eye;const bool ds3=(frame.path[0].w&RT_PATH_DS3_LOBES)!=0;
    // The pixel's rays leave from the surface moved toward the eye (the depth's precision, the raster's LOD against the rays').
    const float3 origin=frame.position.xyz+eye*max(r-(frame.offset.x+frame.offset.y*r),0);
    const uint salt=RT_PATH_SALT_BASE;
    if(ds3)PathDirectDs3(x,v,origin,gloss,p,salt,marked,diffuse,specular);   // DS3's own terms on GB0's normal as today's chain (the control)
    x.normal=PathFaceEye(x.normal,v);   // T1's step review M3 (the BSDF's paths and sources; the plane above from GB0's own)
    if(dot(x.geometric,v)<0)x.geometric=-x.geometric;   // the re-review's L-3: a visible pixel's plane faces the eye (GB0 may turn it away)
    // T6: the control's paths carry no transmission (its direct terms above took t: the design review's M4); the far side's start probed
    if(ds3)x.translucency=0;
    x.far=x.translucency>0?PathFarSide(x,v,r):x.position;
    if(!ds3)PathDirect(x,v,origin,p,salt,1,true,marked,diffuse,specular);
#if RT_PATH_MEDIUM_ARMS   // the eye arm in the pixel shader builds alone (rt_reflect.hlsl's RT_PATH_MEDIUM_ARMS)
    if(PathMediumWitnessOn()){const float3 lit=x.pick*diffuse+specular;diffuse=0;specular=0;   // I-0149 T7a's positive witness: the pixel's direct light out, its fogged legs alone (PathFollow)
        [branch]if(frame.path[0].w&RT_PATH_MEDIUM_EYE){specular=PathMediumEye(p,eye,r,x.set,all(isfinite(lit))?max(lit,0):0);return true;}}   // the eye arm (above): its leg alone
#else
    if(PathMediumWitnessOn()){diffuse=0;specular=0;}   // I-0149 T7a's positive witness: the pixel's direct light out, its fogged legs alone (PathFollow)
#endif
    const bool no_bounce=(frame.path[0].w&RT_PATH_NO_BOUNCE)!=0,no_specular=(frame.path[0].w&RT_PATH_NO_SPECULAR)!=0 || !marked;
    const float nv=dot(x.normal,v);
    if(!(nv>0))return true;   // unreachable after PathFaceEye but for a NaN normal: its direct light alone
    if(frame.path[0].w&RT_PATH_SINGLE){
        const float3 u=float3(RtRandom2(p,frame.seed,salt+4),RtRandom2(p,frame.seed,salt+5).x);
        float3 l,wd,ws;bool drew_specular,horizon,through;float pdf,pd;
        // The fourth review's M1: one mixture draw estimates both lobes; a share variant zeroes its lobe's weight, the other's kept.
        // T6: a transmission draw (`through`) estimates the diffuse, its path leaving from the sheet's far side.
        if(PathSample(x,v,u,l,wd,ws,drew_specular,pdf,pd,horizon,through)){if(no_bounce)wd=0;if(no_specular)ws=0;
            if(any(wd>0) || any(ws>0)){float hit;PathFollow(p,0,through?PathFarOrigin(x):origin,r,l,wd,ws,!drew_specular,diffuse,specular,hit,EffectCardWeight(x.roughness),x.set,through);if(drew_specular && marked)distance=PathHitDistance(x.position,origin,l,hit);}}}
    else{const float alpha=max(x.roughness*x.roughness,1e-3);float3 wd,ws,wt;PathLobeWeights(x,nv,wd,ws,wt);   // T6: no transmission path here (its NEE alone)
        const float half_weight=(frame.path[0].w&RT_PATH_HALF)?2:1;
        // The diffuse path: Lambert's cosine draw, its weight f_d cos / p = 1 − E·MS (the albedo 1 at the pixel).
        if(RtLuma(wd)>0 && !no_bounce && PathKeptHalf(p,salt)){const float3 l=Cosine(x.normal,RtRandom2(p,frame.seed,salt+4));
            if(dot(x.geometric,l)>0){float hit;PathFollow(p,0,origin,r,l,half_weight*PathReflectShare(x,nv),0,true,diffuse,specular,hit);}}
        // The specular path: GGX's visible normals, its weight f_s cos / p = F G2 / G1 × the multiple scattering's factor.
        if(!no_specular){const float3 m=GgxNormal(x.normal,v,alpha,RtRandom2(p,frame.seed,(salt|(1u<<28))+4));const float3 l=2*dot(v,m)*m-v;
            const float nl=dot(x.normal,l);
            if(nl>0 && dot(x.geometric,l)>0){
                const float3 w=PathFresnel(x.f0,dot(v,m),x.grazing)*(PathSmithG2(nv,nl,alpha)/PathSmithG1(nv,alpha))*PathMultiScatter(x.f0,x.roughness,nv);
                float hit;PathFollow(p,1,origin,r,l,0,w,false,diffuse,specular,hit,EffectCardWeight(x.roughness),x.set);distance=PathHitDistance(x.position,origin,l,hit);}}}
    if(!all(isfinite(diffuse)))diffuse=0;if(!all(isfinite(specular)))specular=0;
    diffuse=max(diffuse,0);specular=max(specular,0);
    return true;}
// The pixel's paths into the scratch targets (path[0]'s UAV slots: the diffuse, the specular, the distance): path_ser reordered (SER:
// TraceSurface's MaybeReorderThread), path_trace the pixel shader's build where SER is off; path_compose adds them into the light targets.
// I-0149 T2: the stencil bit 0x08 read from the diffuse target's alpha (path_mask's, this frame's) before it is overwritten; the bias
// check (rt-gi-mean.flag on an integrator frame, H2) takes the pixel's light as the composite adds it (GB2 × the diffuse + the specular).
void PathStore(uint2 p){
    RWTexture2D<float4> td=ResourceDescriptorHeap[frame.path[0].x],ts=ResourceDescriptorHeap[frame.path[0].y];RWTexture2D<float> tr=ResourceDescriptorHeap[frame.path[0].z];
    const bool marked=(frame.path[0].w&RT_PATH_STENCIL_ALL)!=0 || td[p].a>0.5;
    RT_PROBE(RT_PROBE_ENTER)float3 d,s,albedo;float distance;PathPixel(p,marked,d,s,distance,albedo);RT_PROBE(RT_PROBE_PATHS)   // path_ser's hang's probe (rt_reflect.hlsl's RtProbe)
    // Every return of PathPixel sanitised here (T1's step review L1: its early return skipped the check).
    d=all(isfinite(d))?max(d,0):0;s=all(isfinite(s))?max(s,0):0;distance=isfinite(distance)?max(distance,0):0;
    // T7a's witness: its non-finite sentinel (1e6) kept from the screen chain (path_compose adds `ts` into an R11G11B10 target, then the composite
    // and the exposure: 1024 saturates the screen without reaching their limits), the sums taking it whole (the third review's L1, the fourth's M1)
    const bool witness=(frame.path[0].w&RT_PATH_MEDIUM_WITNESS)!=0;
    td[p]=float4(d,0);ts[p]=float4(witness?min(s,1024):s,0);tr[p]=distance;
    // T7a's witness (the fixes' step review M1): on a frame the medium was refused (FogLegOn false) its sums take nothing (the pixel's whole light would enter them),
    // its restart kept (the third review's M1)
    if(!witness || FogLegOn())GiMean(p,saturate(albedo)*d+s);else GiMeanSkip(p);
    RT_PROBE(RT_PROBE_DONE)}
#if RT_RAYGEN
[shader("raygeneration")]
void path_ser(){const uint2 p=DispatchRaysIndex().xy;if(any(p>=uint2(frame.width,frame.height)))return;PathStore(p);}
#else
[RootSignature(ReflectRoot)]
void path_trace(Out i){PathStore(uint2(i.position.xy));}
// --- I-0149 T4a, the water's refraction (DESIGN §5.1 item 1 as its review amended it: H1, H2, H3, M5) ----------------------------------
// On the integrator's frames DS3's water programmes read t55, the scene copy C1 taken right after WatDpt (its alpha 0 the refraction mask)
// and before the surface draws; path_water writes, for every texel of C1, a texel of its output (path[0].y, C1's format): C1's own where
// its alpha is not 0, else the light that the refracted ray of that pixel brings, alpha kept 0; the caller copies the output back into C1,
// so that the programme's distorted read, its shore's lerp and its depth tint find the screen they expect (their look kept: 13a's). Read:
// C1 at path[0].x, the opaque depth from the readable copy t56 (frame.depth: WatDpt writes no depth into the copy, M5).
// The water's surface at the eye's ray: the nearest water slice before the opaque depth (RtMaskWater, as WaterAt; a candidate past its
// instance's records refused), its triangle's geometric normal from a placed instance's positions. T4a's step review L3 (D-0197, no stand-in):
// a skinned or unread slice is no water here (false: the pixel keeps C1's own texel).
bool PathWaterAt(RayDesc ray,out float t,out float3 g){
    t=0;g=frame.plane.xyz;RayQuery<RAY_FLAG_NONE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskWaterBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        if(query.CandidateGeometryIndex()>=RtRowOf(rows,query.CandidateInstanceIndex()).count)continue;
        if(RtAnswers(table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()],RtMaskWaterBits))query.CommitNonOpaqueTriangleHit();}
    if(query.CommittedStatus()!=COMMITTED_TRIANGLE_HIT)return false;
    t=query.CommittedRayT();
    const RtInstanceRow row=RtRowOf(rows,query.CommittedInstanceIndex());const uint geometry=query.CommittedGeometryIndex();
    const RtMaterialRecord record=table[query.CommittedInstanceContributionToHitGroupIndex()+geometry];
    if(!(row.positions==RT_NONE && geometry<row.count && record.buffer!=RT_NONE && record.position_stride))return false;
    {
        ByteAddressBuffer buffer=ResourceDescriptorHeap[NonUniformResourceIndex(record.buffer)];const float3x4 world=query.CommittedObjectToWorld3x4();
        const uint3 i=RtTriangle(buffer,record,query.CommittedPrimitiveIndex());
        const float3 p0=mul(world,float4(asfloat(buffer.Load3(record.position_offset+i.x*record.position_stride)),1));
        const float3 p1=mul(world,float4(asfloat(buffer.Load3(record.position_offset+i.y*record.position_stride)),1));
        const float3 p2=mul(world,float4(asfloat(buffer.Load3(record.position_offset+i.z*record.position_stride)),1));
        const float3 e=cross(p1-p0,p2-p0);if(!(dot(e,e)>0))return false;g=normalize(e);}
    return true;}
// The unit eye ray through the pixel `p` (PixelSurface's, with the frame's jitter) and its pixel back from a world point (`q`, false off
// screen or behind the eye).
float3 PathEyeOf(uint2 p){
    const float2 ndc=float2((p.x+0.5)*frame.jitter.z*2-1,1-(p.y+0.5)*frame.jitter.w*2)-frame.jitter.xy;
    return normalize(ndc.x/frame.forward.w*frame.right.xyz+ndc.y/frame.position.w*frame.up.xyz+frame.forward.xyz);}
bool PathPixelOf(float3 x,out uint2 q){
    q=0;const float3 v=x-frame.position.xyz;const float z=dot(v,frame.forward.xyz);if(!(z>1e-4))return false;
    const float2 ndc=float2(dot(v,frame.right.xyz)/z*frame.forward.w,dot(v,frame.up.xyz)/z*frame.position.w)+frame.jitter.xy;
    const float2 f=float2((ndc.x+1)/(2*frame.jitter.z),(1-ndc.y)/(2*frame.jitter.w));
    if(any(f<0) || f.x>=float(frame.width) || f.y>=float(frame.height))return false;
    q=uint2(f);return true;}
#define PATH_WATER_IOR 1.333   // FC_IOR is declared by DS3's programmes and read by none (the census): general knowledge
#define PATH_LAYER_WATER 2u    // path_water's salts: the path index 2 in bits 28-29 (the pixel's paths 0 and 1; DESIGN §5.1's L1)
float4 PathWaterTexel(uint2 p,out bool layer){layer=false;   // layer: the texel read from the screen or traced (H6's control acts there alone)
    Texture2D<float4> copy=ResourceDescriptorHeap[frame.path[0].x];
    const float4 base=copy.Load(int3(p,0));
    if(base.a!=0 || !(frame.mode&RT_REFLECT_TRACED) || !frame.materials)return base;
    const float3 eye=PathEyeOf(p);float3 unused;float opaque;
    if(!PixelSurface(p,unused,opaque))opaque=1.0e5;   // no surface under the water's pixel: the ray's far end
    RayDesc ray;ray.Origin=frame.position.xyz;ray.Direction=eye;ray.TMin=0;ray.TMax=opaque;
    float tw;float3 g;if(!PathWaterAt(ray,tw,g))return base;   // no water slice in the rays there: the screen's copy, as the programme expects
    // The surface's normal toward the eye; the eye above the water when that normal is the water's up's side (frame.plane), Snell's ratio
    // n1 / n2 then 1 / 1.333; from below 1.333, a total internal reflection taking the mirror direction (the review's L4).
    const float3 n=dot(g,eye)<0?g:-g;const bool above=dot(n,frame.plane.xyz)>=0;
    float3 l=refract(eye,n,above?1/PATH_WATER_IOR:PATH_WATER_IOR);const bool through=any(l!=0);if(!through)l=reflect(eye,n);
    // T4a's step reviews' M1: the origin moved off the surface along the eye's ray itself, by the rays' usual offset: through the surface
    // where the column the pixel sees (the water point to the opaque depth) leaves an offset beyond it (below), else back toward the eye by
    // at most half the eye-to-water distance (a thin column, or a total reflection): a segment that holds no other surface, so that a
    // shallow or sloping shore's refracted ray never starts under its bottom. The refracted ray starts there with TMin 0 (the third step review's H1: any positive TMin, taken along the refracted
    // direction, can step past a thin or rising bottom): the origin lies off every surface the view's rays answer, and the water slice it
    // leaves is not one of them (water slices are forward-only records). The fourth and fifth step reviews' M1: an origin inside the column
    // lies above the bottom only while the error between t56's reconstruction and the traced geometry stays below the column minus the lift;
    // that error is bounded as the rays' usual offset bounds it at each surface's own distance (frame.offset: the depth's precision, the
    // raster's LOD against the rays', PathPixel's rule, a chosen bound, not a measured one). So the origin enters the column, by the offset
    // at the water, only where the column exceeds that offset plus the bottom's (the sixth step review's L2); elsewhere it stays on the
    // eye's side of the water point, inside the clear eye-to-water segment, and the refracted ray meets the bottom from there.
    const float3 w=frame.position.xyz+eye*tw;
    const float usual=frame.offset.x+frame.offset.y*tw;
    const bool ahead=through && opaque-tw>usual+frame.offset.x+frame.offset.y*opaque;
    const float lift=ahead?usual:min(usual,0.5*tw);
    const float3 origin=w+(ahead?eye:-eye)*lift;
    // Screen first (the review's H3): the refracted ray's first surface, projected into C1 and read there when it is on screen and not
    // hidden (its distance from the eye against the readable depth's at that pixel): the composite's own pixel, its fills, decals and fog.
    const float cone=2*frame.jitter.w/frame.position.w;
    RayDesc refracted;refracted.Origin=origin;refracted.Direction=l;refracted.TMin=0;refracted.TMax=1.0e5;
    RtSurface h;RtInstanceRow row;float t;const uint met=TraceSurface(refracted,tw,cone,h,row,t);
    if(met==RT_MET_SURFACE){uint2 q;
        if(PathPixelOf(h.position,q)){float3 e;float r;const float far=length(h.position-frame.position.xyz);
            if(PixelSurface(q,e,r) && abs(r-far)<=0.02*far+0.05){layer=true;return float4(copy.Load(int3(q,0)).rgb,0);}}}   // a tuned tolerance (2 % + 5 cm), not a depth-precision model (the step review's L5)
    // Off screen or hidden: traced (PathArrive: the bottom's sources, its bounces and the cache), fogged as the composite fogs a pixel, from the
    // eye over the eye-to-water and the inside distances on the eye's ray, at that virtual point with the hit's set (the review's H2): on a frame
    // the traced medium served, its FogEval (fog_apply's, path[1].x 1: T4a's step review M2), else DS3's forward fog (RtForwardFog).
    float3 first_sky,first_glossy,first_hit;uint set;bool surface;float distance;
    float3 arrived=PathArrive(p,PATH_LAYER_WATER,origin,tw,l,false,refracted.TMin,met,h,row,t,first_sky,first_glossy,first_hit,set,surface,distance,false,met_instance);
    if(!all(isfinite(arrived)))return base;
    if(surface){float4 fog[6];[unroll]for(uint j=0;j<6;++j)fog[j]=asfloat(fogs.Load4(96*set+16*j));const float virtual_r=tw+length(first_hit-w);
        if(frame.path[1].x){const float4 f=FogEval(p,eye,virtual_r,0,set,fog,SetRow(set<frame.sets?set:0,4).rgb,FogContrastLuma(min(arrived,65504)));arrived=arrived*f.a+f.rgb;}   // fog_apply's blend (ONE, SRC_ALPHA)
        else arrived=RtForwardFog(arrived,frame.position.xyz+eye*virtual_r,frame.position.xyz,frame.position.y,fog,FogDensityOf());}
    layer=true;return float4(max(arrived,0),0);}
[RootSignature(ReflectRoot)]
void path_water(Out i){const uint2 p=uint2(i.position.xy);if(any(p>=uint2(frame.width,frame.height)))return;
    RWTexture2D<float4> written=ResourceDescriptorHeap[frame.path[0].y];bool layer;float4 v=PathWaterTexel(p,layer);
    if((frame.path[0].w&RT_PATH_WATER_HALF) && layer)v.rgb*=RtRandom2(p,frame.seed,(PATH_LAYER_WATER<<28)+11).x<0.5?2:0;   // H6's control
    written[p]=v;}
// --- I-0149 T4b, the glass's reflection (DESIGN §5.1 item 2 as its review amended it: H1, M3, M4) ------------------------------------
// On the integrator's frames DS3's glass programmes (the TrIbl family at blend 2) read t44 g_RLRTexture, DS3's screen-space reflection, as
// ibl × (1 − rlr.a) + rlr.rgb × spec; path_glass writes that target at the forward block's start: at each pixel whose eye ray meets a glass
// slice (RT_RECORD_DIELECTRIC) before the opaque depth (frame.depth, the main depth: no forward row drawn yet), rgb the light the nearest
// one reflects toward the eye (one GGX sample of its lobe, the review's M3: rough glass stays rough), fogged along the reflected leg as the
// pixel paths' specular is, a = 1 (the programme's own spec weighs it, the cube's share 0); (0, 0, 0, 0) elsewhere, SYSTEX_ZERO's value.
// The nearest layer only (M4: stacked glass shares it). The glass programme fogs its own output from the eye.
#define PATH_LAYER_GLASS 3u    // path_glass's salts: the path index 3 in bits 28-29 (the pixel's paths 0 and 1, path_water's 2)
// A candidate glass texel: its alpha test, or where the record has none the diffuse texel's alpha above 0 (a texel of alpha 0 passed over:
// the census's cards are drawn by alpha), the record's own copy changed, not the record (its other rays keep their rule). Not for a crystal
// (T4c's step review M3: its t4.a is the transmission's weight, not a coverage; neither of its programmes discards).
bool PathGlassKeeps(RtMaterialRecord record,float4 scroll,uint primitive,float2 bary){
    if(!(record.flags&(RT_RECORD_ALPHA|RT_RECORD_CRYSTAL)) && record.textures[RT_DIFFUSE]!=RT_NONE && record.uv_stride){record.flags|=RT_RECORD_ALPHA|RT_RECORD_ALPHA_TEXTURE;record.ref=0.5/255;}
    return RtKeeps(record,scroll,primitive,bary,wrap);}
bool PathGlassAt(RayDesc ray,float cone,out RtSurface h,out float t,out uint set){
    h=(RtSurface)0;t=0;set=0;RayQuery<RAY_FLAG_FORCE_NON_OPAQUE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskForwardBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtInstanceRow row=RtRowOf(rows,query.CandidateInstanceIndex());if(query.CandidateGeometryIndex()>=row.count)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if((record.flags&RT_RECORD_DIELECTRIC) && RtAnswers(record,RtMaskForwardBits) &&
           PathGlassKeeps(record,row.scroll,query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics()))query.CommitNonOpaqueTriangleHit();}
    if(query.CommittedStatus()!=COMMITTED_TRIANGLE_HIT)return false;
    t=query.CommittedRayT();const RtInstanceRow row=RtRowOf(rows,query.CommittedInstanceIndex());const uint geometry=query.CommittedGeometryIndex();
    h=RtMaterialAt(table,table[query.CommittedInstanceContributionToHitGroupIndex()+geometry],row,rows,geometry,query.CommittedObjectToWorld3x4(),
        query.CommittedPrimitiveIndex(),query.CommittedTriangleBarycentrics(),ray.Direction,t*cone,frame.anisotropy,frame.texture_bias,wrap,frame.time);
    set=row.lit.w<frame.sets?row.lit.w:0;   // I-0149 T5b: the pane's fog set (PathArrive's hits' rule), the effect cards' on its reflected leg
    return h.material;}   // an unread glass slice: nothing (D-0197)
float4 PathGlassTexel(uint2 p){
    if(!(frame.mode&RT_REFLECT_TRACED) || !frame.materials)return 0;
    const float3 eye=PathEyeOf(p);float3 unused;float opaque;
    if(!PixelSurface(p,unused,opaque))opaque=1.0e5;   // no surface behind the pixel: the ray's far end
    const float cone=2*frame.jitter.w/frame.position.w;
    RayDesc ray;ray.Origin=frame.position.xyz;ray.Direction=eye;ray.TMin=0;ray.TMax=opaque;
    RtSurface h;float tg;uint pane_set;if(!PathGlassAt(ray,cone,h,tg,pane_set))return 0;
    // One GGX sample of the glass's lobe about its shading normal (toward the eye), the mirror where the sample dips under it.
    const float3 v=-eye;const float3 n=PathFaceEye(h.normal,v);
    const float3 m=GgxNormal(n,v,h.roughness*h.roughness,RtRandom2(p,frame.seed,RT_PATH_SALT_BASE|(PATH_LAYER_GLASS<<28)|1));
    // Above both the shading and the geometric planes (T4b's step reviews' L5 and L1: a bumped pane at a grazing view would send the sample
    // through the glass): the sample, else the shading mirror, else the geometric one, else back toward the eye (v is above both).
    const float3 g=h.geometric;float3 l=2*dot(v,m)*m-v;
    if(dot(l,n)<=0 || dot(l,g)<=0)l=2*dot(v,n)*n-v;
    if(dot(l,n)<=0 || dot(l,g)<=0)l=2*dot(v,g)*g-v;
    if(dot(l,n)<=0 || dot(l,g)<=0)l=v;
    const float3 origin=h.position+h.geometric*(frame.offset.x+frame.offset.y*tg);   // off the glass toward the eye's side (the geometric normal faces the ray)
    float3 first_sky,first_glossy,first_hit;uint set;bool surface;float distance;
    float3 arrived=PathArrive(p,PATH_LAYER_GLASS,origin,tg,l,false,frame.offset.z,RT_PATH_TRACE,(RtSurface)0,(RtInstanceRow)0,0,
        first_sky,first_glossy,first_hit,set,surface,distance);
    if(!all(isfinite(arrived)))return 0;
    if(surface){float4 fog[6];[unroll]for(uint j=0;j<6;++j)fog[j]=asfloat(fogs.Load4(96*set+16*j));
        [branch]if(FogLegOn()){const float3 fogged=FogLeg(arrived,origin,first_hit,fog,SetRow(set<frame.sets?set:0,4).rgb,p,RT_PATH_SALT_BASE|(PATH_LAYER_GLASS<<28)|(15u<<24)|0x30u);   // I-0149 T7a: the medium (FogLeg)
            // T7a's positive witness: the pane's reflected leg drawn as its difference (no cards composed); a named limit (its step review's M1): DS3's glass programme
            // weighs this texel by its `spec` (rlr.rgb x spec, above) and composes it over what is behind, and the bias check's sums do not hold it: on screen alone
            [branch]if(PathMediumWitnessOn())return float4(min(PathMediumWitness(fogged,RtForwardFog(arrived,first_hit,origin,frame.position.y,fog,FogDensityOf())),65504),1);
            arrived=fogged;}
        else arrived=RtForwardFog(arrived,first_hit,origin,frame.position.y,fog,FogDensityOf());}   // the reflected leg's (PathFollow's specular rule)
    else if(PathMediumWitnessOn())return float4(0,0,0,1);   // the witness: a leg FogLeg did not fog (the sky) drawn black
    // I-0149 T5b (T5a's named limit, its final review's L6): the effect cards on the reflected leg as on PathFollow's specular legs, by the
    // pane's roughness (EffectCardWeight), in the pane's fog set; the witness (rt-effects-witness.flag) here too.
    if(frame.effects.w!=0u)arrived=EffectsComposed(origin,l,frame.offset.z,distance,pane_set,EffectCardWeight(h.roughness),arrived);
    return float4(min(max(arrived,0),65504),1);}   // the target's half floats (the review's L5: no Inf into the glass rows)
[RootSignature(ReflectRoot)]
void path_glass(Out i){const uint2 p=uint2(i.position.xy);if(any(p>=uint2(frame.width,frame.height)))return;
    RWTexture2D<float4> written=ResourceDescriptorHeap[frame.path[0].y];written[p]=PathGlassTexel(p);}
// --- I-0149 T4c, the crystals' refraction (DESIGN §5.1 item 3 as its review amended it: M1, M2, H3; t4/PLAN-T4C.md) -------------------
// DS3's crystal programme (RecursiveCrystal_Fwd) reads t45, the scene copy, at its pixel's uv shifted by float_2_0 x its normal's world xy,
// weighed by t4.a x float_0_0 and (1 - F). On the integrator's frames path_crystal writes the crystals' own t45 (path[0].y, the copy's
// format) whole: the copy (path[0].x) at every texel, and at a texel q where the eye meets a crystal (RT_RECORD_CRYSTAL, before the main
// depth: the copy's) the light that crystal refracts toward the eye's pixel p = q - float_2_0 x n(q).xy (the shift inverted to first order,
// the review's M2), so that the programme's shifted read at p lands on it (p without a crystal: q's own). In at 1.55 (Snell), traced
// inside against the crystals' own records to the exit (at most four inside reflections, a total internal reflection the mirror), out,
// then the surface that ray meets read from the copy where it is on screen and not hidden (H3's screen first, path_water's rule), traced
// otherwise (PathArrive), fogged as path_water's fallback over the eye's, the inside and the leg's distances. Its salts: path_glass's path
// index (3) with the pixel moved down by the frame's height (the random numbers' key alone), so that a crystal's t44 and t45 draw apart.
// An inside ray that meets no face of the crystal (a culled back face or an open mesh) leaves along its inside direction. The programme's own (1 - F),
// weight and shift kept; no absorption added (the programme tints the crystal's lit layer, not its read).
#define PATH_CRYSTAL_IOR 1.55   // general knowledge (FC_IOR is read by no programme: the census)
#define PATH_CRYSTAL_INSIDE 4u  // the inside reflections at most
// The nearest crystal on `ray` (its record decoded: RT_RECORD_MATERIAL), either face; its record for float_2_0 (emissive.w).
bool PathCrystalAt(RayDesc ray,float cone,out RtSurface h,out RtMaterialRecord found,out float t){
    h=(RtSurface)0;found=(RtMaterialRecord)0;t=0;RayQuery<RAY_FLAG_FORCE_NON_OPAQUE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskForwardBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtInstanceRow row=RtRowOf(rows,query.CandidateInstanceIndex());if(query.CandidateGeometryIndex()>=row.count)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if((record.flags&RT_RECORD_CRYSTAL) && (record.flags&RT_RECORD_MATERIAL) && RtAnswers(record,RtMaskForwardBits) &&
           RtKeeps(record,row.scroll,query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics(),wrap))query.CommitNonOpaqueTriangleHit();}
    if(query.CommittedStatus()!=COMMITTED_TRIANGLE_HIT)return false;
    t=query.CommittedRayT();const RtInstanceRow row=RtRowOf(rows,query.CommittedInstanceIndex());const uint geometry=query.CommittedGeometryIndex();
    found=table[query.CommittedInstanceContributionToHitGroupIndex()+geometry];
    h=RtMaterialAt(table,found,row,rows,geometry,query.CommittedObjectToWorld3x4(),query.CommittedPrimitiveIndex(),query.CommittedTriangleBarycentrics(),
        ray.Direction,t*cone,frame.anisotropy,frame.texture_bias,wrap,frame.time);
    return h.material;}
float4 PathCrystalTexel(uint2 q){
    Texture2D<float4> copy=ResourceDescriptorHeap[frame.path[0].x];
    const float4 base=copy.Load(int3(q,0));
    if(!(frame.mode&RT_REFLECT_TRACED) || !frame.materials)return base;
    const float cone=2*frame.jitter.w/frame.position.w;
    // q's crystal: its normal and its record's shift
    float3 unused;float opaque;
    if(!PixelSurface(q,unused,opaque))opaque=1.0e5;
    RayDesc ray;ray.Origin=frame.position.xyz;ray.Direction=PathEyeOf(q);ray.TMin=0;ray.TMax=opaque;
    RtSurface h;RtMaterialRecord record;float t;if(!PathCrystalAt(ray,cone,h,record,t))return base;   // no crystal: the copy, as the programme expects
    // The eye's pixel p whose shifted read lands on q (to first order: q's own normal for p's), the uv shift in pixels; p's own crystal,
    // else q's.
    const float2 at=float2(q)+0.5-record.emissive.w*h.normal.xy*float2(frame.width,frame.height);
    uint2 p=q;
    if(all(at>=0) && at.x<float(frame.width) && at.y<float(frame.height) && any(uint2(at)!=q)){
        const uint2 c=uint2(at);float op;if(!PixelSurface(c,unused,op))op=1.0e5;
        RayDesc r2;r2.Origin=frame.position.xyz;r2.Direction=PathEyeOf(c);r2.TMin=0;r2.TMax=op;
        RtSurface h2;RtMaterialRecord record2;float t2;if(PathCrystalAt(r2,cone,h2,record2,t2)){p=c;h=h2;t=t2;}}
    const float3 eye=PathEyeOf(p);
    // In: Snell at 1 / 1.55 about the crystal's normal toward the eye (its geometric normal faces the ray: the origin moved against it,
    // inside, by the rays' usual offset at that distance).
    float3 n=PathFaceEye(h.normal,-eye);float3 g=dot(h.geometric,eye)<0?h.geometric:-h.geometric;
    float3 l=refract(eye,n,1/PATH_CRYSTAL_IOR);if(!any(l!=0))l=reflect(eye,n);
    float3 origin=h.position-g*(frame.offset.x+frame.offset.y*t);float inside=0;
    // Inside: the crystal's own records to the exit, out at 1.55, a total internal reflection the mirror (at most four).
    [loop]for(uint k=0;k<=PATH_CRYSTAL_INSIDE;++k){
        RayDesc inner;inner.Origin=origin;inner.Direction=l;inner.TMin=0;inner.TMax=1.0e5;
        RtSurface e;RtMaterialRecord unused_record;float te;
        if(!PathCrystalAt(inner,cone,e,unused_record,te))break;   // no exit met (an open mesh): out along the inside direction
        inside+=te;const float3 ge=dot(e.geometric,l)<0?e.geometric:-e.geometric;const float3 ne=PathFaceEye(e.normal,-l);
        const float3 leaving=refract(l,ne,PATH_CRYSTAL_IOR);
        const float lift=frame.offset.x+frame.offset.y*(t+inside);
        if(any(leaving!=0) || k==PATH_CRYSTAL_INSIDE){if(any(leaving!=0))l=leaving;origin=e.position-ge*lift;break;}   // out (the last bounce leaves as it is)
        l=reflect(l,ne);origin=e.position+ge*lift;}
    // Screen first (H3): the surface the leaving ray meets, read from the copy where it is on screen and not hidden.
    RayDesc leg;leg.Origin=origin;leg.Direction=l;leg.TMin=0;leg.TMax=1.0e5;
    RtSurface s;RtInstanceRow row;float ts;const uint met=TraceSurface(leg,t+inside,cone,s,row,ts);
    if(met==RT_MET_SURFACE){uint2 v;
        if(PathPixelOf(s.position,v)){float3 e;float r;const float far=length(s.position-frame.position.xyz);
            if(PixelSurface(v,e,r) && abs(r-far)<=0.02*far+0.05)return float4(copy.Load(int3(v,0)).rgb,base.a);}}   // path_water's tolerance
    float3 first_sky,first_glossy,first_hit;uint set;bool surface;float distance;
    float3 arrived=PathArrive(p+uint2(0,frame.height),PATH_LAYER_GLASS,origin,t+inside,l,false,0,met,s,row,ts,first_sky,first_glossy,first_hit,set,surface,distance,false,met_instance);
    if(!all(isfinite(arrived)))return base;
    if(surface){float4 fog[6];[unroll]for(uint j=0;j<6;++j)fog[j]=asfloat(fogs.Load4(96*set+16*j));const float virtual_r=t+inside+length(first_hit-origin);
        if(frame.path[1].x){const float4 f=FogEval(p,eye,virtual_r,0,set,fog,SetRow(set<frame.sets?set:0,4).rgb,FogContrastLuma(min(arrived,65504)));arrived=arrived*f.a+f.rgb;}
        else arrived=RtForwardFog(arrived,frame.position.xyz+eye*virtual_r,frame.position.xyz,frame.position.y,fog,FogDensityOf());}
    return float4(min(max(arrived,0),65504),base.a);}
[RootSignature(ReflectRoot)]
void path_crystal(Out i){const uint2 p=uint2(i.position.xy);if(any(p>=uint2(frame.width,frame.height)))return;
    RWTexture2D<float4> written=ResourceDescriptorHeap[frame.path[0].y];written[p]=PathCrystalTexel(p);}
#endif
#endif
// I-0149 T1: the integrator's light added where DS3's sun pass and the local lights' pass add theirs (inside the local lights' pass,
// after GXLightDeferredAO, which overwrites the light targets: the review's H3 c), with their additive blend: target 0 the diffuse
// (demodulated), target 1 the specular. path_distance: RR's specular hit distance written where trace_hit writes it. Both read path[1]'s
// SRV slots; in the integrator's builds alone (RT_PATH_ROWS 1, without RT_PATHS: no rays).
struct PathComposeOut {float4 diffuse:SV_Target0;float4 specular:SV_Target1;};
[RootSignature(ReflectRoot)]
PathComposeOut path_compose(Out i){
    const int3 p=int3(i.position.xy,0);
    Texture2D<float4> d=ResourceDescriptorHeap[frame.path[1].x],s=ResourceDescriptorHeap[frame.path[1].y];
    PathComposeOut o;o.diffuse=float4(d.Load(p).rgb,0);o.specular=float4(s.Load(p).rgb,0);return o;}
// I-0149 T2 (T1's final review M1): the G-buffer stencil bit 0x08 into the diffuse target's alpha before the paths, by two draws under
// the stencil test against 0xFF with the read mask 0x08 (kinds 19 EQUAL and 20 NOT_EQUAL, the sun pass's `trace` and `fill`; early, so
// a failing pixel runs nothing): path[1].w the value written (1, 0). Not drawn under RT_PATH_STENCIL_ALL.
[RootSignature(ReflectRoot)][earlydepthstencil]
void path_mask(Out i){RWTexture2D<float4> td=ResourceDescriptorHeap[frame.path[0].x];td[uint2(i.position.xy)]=float4(0,0,0,frame.path[1].w?1:0);}
[RootSignature(ReflectRoot)]
float path_distance(Out i):SV_Target{Texture2D<float> r=ResourceDescriptorHeap[frame.path[1].z];return r.Load(int3(i.position.xy,0));}

#endif
