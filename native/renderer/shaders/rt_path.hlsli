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
// caller's cache term there, the replaced chain's PathFrom's rule: T1's step review M4 b).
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
#define RT_PATH_GLASS_LIGHT 2097152u     // I-0149 T8a (DESIGN-T8 §4, rt-path-glass-light.flag, a test tool until Thomas's sheet): the shadow rays at the
                                         // paths' hits cross glass filtered (PathTransmitted), each leg takes the glass it crosses (PathGlassAlong)
#define RT_PATH_GLASS_HUE 4194304u       // (rt-path-glass-hue.flag): the filter T = (1 - a) + a x tint; without it and RT_PATH_GLASS_SATURATED the game's
                                         // model T = 1 - a (DESIGN-T8 §7, the coordinator's default until Thomas's sheet)
#define RT_PATH_GLASS_SATURATED 8388608u // (rt-path-glass-saturated.flag): the bold option, T = (1 - a) + a tint² / max(tint) (the colour deepened,
                                         // its brightest channel kept; T8a's step review M3: weighted by the coverage)
#define RT_PATH_GLASS_WITNESS 536870912u // (rt-path-glass-witness.flag, T8a's positive control, with RT_PATH_GLASS_LIGHT alone): every pane kept passes
                                         // pure red (1, 0, 0) whatever its coverage, so light that crossed glass shows red where it lands (bit 29: the
                                         // sites of path_ser's bisection take bits 24 to 28)
#define RT_PATH_CAUSTICS 1073741824u     // I-0149 T8b (DESIGN-T8 §4; D-0359's default since step 4): the sun at the paths' vertices scaled by the
                                         // caustics' grid (CausticFactor; every integrator build; bit 30)
#define RT_PATH_CAUSTICS_LEVELS 2147483648u // « Next » 7's diagnostic (rt-path-caustics-levels.flag, with the caustics' witness): the witness's
                                         // colours by the read's finest level (CausticLevels; bit 31)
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
// I-0149 T8s (its design review's M3): the falloffs alone, `fd` the diffuse lobe's and `fs` the specular lobe's, before the light's colours: PathLightIncident's own first half, factored out
// for the water's glints (PathWaterTexel takes the light's 1/d^2 irradiance `fd` in its specular colour). False where the light does not reach `x` (a spot's cone), `l` set either way.
bool PathLightFalloff(RtLight light,float3 x,out float3 l,out float fd,out float fs){
    const float3 to=light.position.xyz-x;const float d2=dot(to,to);l=to*rsqrt(max(d2,1e-12));fd=0;fs=0;
    if(!(d2>0))return false;
    const uint kind=light.kind&RT_LIGHT_KIND;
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
    return true;}
bool PathLightIncident(RtLight light,float3 x,out float3 l,out float3 ed,out float3 es){
    float fd,fs;ed=0;es=0;
    if(!PathLightFalloff(light,x,l,fd,fs))return false;
    ed=light.diffuse.rgb*fd;es=PathSpecularColour(light.diffuse.rgb,light.specular.rgb)*fs;
    return any(ed+es>0);}
// A local light's sphere (the soft shadow's), its stop and its shadow segment: the twins of rt_lights.hlsl's RtLightSphere, RtLightStop,
// RtLightAim and RtLightSeen on this pass's constants (the sphere's share frame.sun.w here, frame.offset.w there; the split's bit
// RT_REFLECT_ADDED_SPLIT through RtLightShadowMask): change both. I-0144 RESULT-23 (D-0356 at the PT level): frame.sun.w is the share times
// the spheres' scale (SceneRenderer::rt_light_sphere_scale: 0.15 by default, x1 under rt-light-sphere-full.flag), as offset.w on the RT level's
// RR frames, and PathLightSphere RtLightSphereAt's twin at it: a flame's own radius and the 0.5 m cap scaled with the share (at the unscaled
// share RT_REFLECT_SPHERE_SHARE the radius and the cap themselves, untouched by any arithmetic); the stop keeps the unscaled share's sphere
// (RtReflectLightStop, RtLightStop's rule: a smaller sphere changes the penumbra alone, not where the rays end).
float PathLightSphere(RtLight light){
    const float share=frame.sun.w;if(!(share>0))return 0;
    const float unscaled=float(RT_REFLECT_SPHERE_SHARE);   // float operands throughout (the step review's L3)
    if((light.kind&RT_LIGHT_FLAME)!=0)return share==unscaled?light.to_light[0].x:light.to_light[0].x*(share/unscaled);
    const float reach=(light.kind&RT_LIGHT_PHYSICAL)?f16tof32(light.kind>>16):(light.kind&RT_LIGHT_KIND)==RT_LIGHT_SPOT?light.position.w:rsqrt(max(light.position.w,1e-12));
    return min(share*reach,share==unscaled?float(RtLightRadiusMax):float(RtLightRadiusMax)*(share/unscaled));}
float PathLightStop(RtLight light){return RtReflectLightStop(light);}
float3 PathLightAim(RtLight light,PathVertex x,float3 origin,float2 u){
    float radius=PathLightSphere(light);float3 aim=light.position.xyz;
    if(radius>0){const float3 to=aim-x.position;radius=min(radius,min(abs(dot(x.geometric,to)),abs(dot(x.normal,to))));
        aim=RtDiscSample(aim,normalize(aim-origin),radius,u);}
    return aim;}
// A candidate glass texel: its alpha test, or where the record has none the diffuse texel's alpha above 0 (a texel of alpha 0 passed over:
// the census's cards are drawn by alpha), the record's own copy changed, not the record (its other rays keep their rule). Not for a crystal
// (T4c's step review M3: its t4.a is the transmission's weight, not a coverage; neither of its programmes discards).
bool PathGlassKeeps(RtMaterialRecord record,float4 scroll,uint primitive,float2 bary){
    if(!(record.flags&(RT_RECORD_ALPHA|RT_RECORD_CRYSTAL)) && record.textures[RT_DIFFUSE]!=RT_NONE && record.uv_stride){record.flags|=RT_RECORD_ALPHA|RT_RECORD_ALPHA_TEXTURE;record.ref=0.5/255;}
    return RtKeeps(record,scroll,primitive,bary,wrap);}
// --- I-0149 T8a, a window's light (DESIGN-T8 §3 and §4, rt-path-glass-light.flag) ------------------------------------------------
// Compiled in the arms' builds alone (RT_PATH_MEDIUM_ARMS 1, rt_reflect.hlsl: path_trace's and path_glass's, the flag accepted with SER off;
// the final review's M2): every other build keeps main's rule for this light (their DXIL no longer main's since T8b step 4's caustics). So under the flag path_water's and
// path_crystal's layers (their default builds; path_water's arms build retired at T8b step 4) keep main's rule (a casting pane stops the sun and the local lights, their legs cross glass
// untinted): a limit of the test tool (the step review's M1);
// a default would move this code into the default builds, with its cost measured (DESIGN-T8 §4).
#if RT_PATH_MEDIUM_ARMS
// A thin pane filters the light that crosses it: its transmittance, from its coverage `a` (the diffuse texel's alpha x COLOR1's, as its
// alpha test reads them; the instance's factor not read) and its tint (the texel's rgb x FC_DifMapMulCol, the record's albedo), by the
// variant the flags name. The CPU's mirror RtPathGlassTransmit (rt_scene.h) and its unit tests. The product over the panes a ray crosses
// is order-free, so the traversal's order serves. Glass is a dielectric slice that is not a crystal (T8c: no thick glass traced).
float3 PathGlassTransmit(float a,float3 tint,uint flags){
    if(flags&RT_PATH_GLASS_WITNESS)return float3(1,0,0);
    a=saturate(a);tint=saturate(tint);
    if(flags&RT_PATH_GLASS_SATURATED){const float m=max(tint.r,max(tint.g,tint.b));return (1-a)+a*(m>0?tint*tint/m:0);}
    if(flags&RT_PATH_GLASS_HUE)return (1-a)+a*tint;
    return 1-a;}
// A pane whose material is unread (no RT_RECORD_MATERIAL: its diffuse view refused, rt_scene.cpp, or never resolved by the collect) or
// whose texel cannot be read (no diffuse view or no UVs: the collect keeps the material without TEXCOORD0), or whose diffuse is the
// white stand-in of a texture bound with no data yet (RT_RECORD_DIFFUSE_STAND_IN), is not one: main's caster (the final review's L5, the
// arms step reviews' L1 and H1, D-0197: no white texel standing in for its texture).
bool PathGlassPane(RtMaterialRecord record){return (record.flags&(RT_RECORD_DIELECTRIC|RT_RECORD_MATERIAL))==(RT_RECORD_DIELECTRIC|RT_RECORD_MATERIAL) && !(record.flags&RT_RECORD_CRYSTAL) &&
    record.textures[RT_DIFFUSE]!=RT_NONE && record.uv_stride!=0 && !(record.flags&RT_RECORD_DIFFUSE_STAND_IN);}
float3 PathGlassFilter(RtMaterialRecord record,float4 scroll,uint primitive,float2 bary){
    ByteAddressBuffer buffer=ResourceDescriptorHeap[NonUniformResourceIndex(record.buffer)];
    const uint3 i=RtTriangle(buffer,record,primitive);const float3 w=RtWeights(bary);
    float4 texel=1;
    if(record.textures[RT_DIFFUSE]!=RT_NONE && record.uv_stride){float2 a,b,c;RtUvs(buffer,record,i,scroll,a,b,c);
        Texture2D<float4> diffuse=ResourceDescriptorHeap[NonUniformResourceIndex(record.textures[RT_DIFFUSE])];
        texel=diffuse.SampleLevel(wrap,RtTiled(a*w.x+b*w.y+c*w.z,record.tiling[RT_DIFFUSE]),0);}
    float a=texel.w;
    if(record.colour_format)
        a*=RtColourAlpha(buffer,record.colour_offset+i.x*record.colour_stride,record.colour_format)*w.x+
            RtColourAlpha(buffer,record.colour_offset+i.y*record.colour_stride,record.colour_format)*w.y+
            RtColourAlpha(buffer,record.colour_offset+i.z*record.colour_stride,record.colour_format)*w.z;
    return PathGlassTransmit(a,texel.rgb*record.albedo.rgb,frame.path[0].w);}
// T8a's step review M1: the geometries are built without NO_DUPLICATE_ANYHIT_INVOCATION, so the traversal may present a candidate twice;
// a pane counts once: its (instance, geometry, primitive) kept among the last PATH_GLASS_SEEN panes counted (a ray crossing more panes than
// that may count a repeat of an older one).
#define PATH_GLASS_SEEN 6
bool PathGlassFirst(inout uint3 seen[PATH_GLASS_SEEN],inout uint n,uint3 id){
    [unroll]for(uint k=0;k<PATH_GLASS_SEEN;++k)if(k<n && all(seen[k]==id))return false;
    seen[n%PATH_GLASS_SEEN]=id;++n;return true;}
// A shadow ray's share of light along [origin, origin + dir far] through the casters of `mask`: Occluded's answer without the flag; with
// it, Occluded first (nothing on the segment: 1), then, only where something is, every candidate taken non-opaque: a glass pane kept by
// its coverage (PathGlassKeeps) multiplies the share, any other caster as RtOccluded takes it (an opaque instance's triangle, or the
// slice answering `mask` and kept by its alpha test) ends the ray at 0. A candidate past the instance's records is an opaque one.
float3 PathTransmitted(uint mask,float3 origin,float3 dir,float far){
    if(!Occluded(mask,origin,dir,far))return 1;
    if(!(frame.path[0].w&RT_PATH_GLASS_LIGHT) || !frame.materials)return 0;
    RayDesc ray;ray.Origin=origin;ray.Direction=dir;ray.TMin=frame.offset.z;ray.TMax=far;
    RayQuery<RAY_FLAG_FORCE_NON_OPAQUE|RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH> query;query.TraceRayInline(scene,RAY_FLAG_NONE,mask,ray);
    float3 share=1;uint3 seen[PATH_GLASS_SEEN];uint counted=0;
    while(query.Proceed()){
        const RtInstanceRow row=RtRowOf(rows,query.CandidateInstanceIndex());const uint geometry=query.CandidateGeometryIndex();
        if(geometry>=row.count){query.CommitNonOpaqueTriangleHit();continue;}
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+geometry];
        if(PathGlassPane(record)){if(RtAnswers(record,mask) && PathGlassKeeps(record,row.scroll,query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics()) &&
               PathGlassFirst(seen,counted,uint3(query.CandidateInstanceIndex(),geometry,query.CandidatePrimitiveIndex())))
            share*=PathGlassFilter(record,row.scroll,query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics());
            if(!any(share>0))query.Abort();continue;}
        if(!(row.lit.x&2u) || (RtAnswers(record,mask) && RtKeeps(record,row.scroll,query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics(),wrap)))
            query.CommitNonOpaqueTriangleHit();}
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT?0:share;}
// The glass a path's leg crosses on [tmin, tmax] (the forward slices: glass is forward-only, RtInstanceMask), its filter's product; 1
// without the flag. No commit: the leg's own hit is TraceSurface's.
float3 PathGlassAlong(float3 origin,float3 dir,float tmin,float tmax){
    if(!(frame.path[0].w&RT_PATH_GLASS_LIGHT) || !frame.materials)return 1;
    RayDesc ray;ray.Origin=origin;ray.Direction=dir;ray.TMin=tmin;ray.TMax=tmax;
    RayQuery<RAY_FLAG_FORCE_NON_OPAQUE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskForwardBits,ray);
    float3 share=1;uint3 seen[PATH_GLASS_SEEN];uint counted=0;
    while(query.Proceed()){
        const RtInstanceRow row=RtRowOf(rows,query.CandidateInstanceIndex());const uint geometry=query.CandidateGeometryIndex();if(geometry>=row.count)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+geometry];
        if(PathGlassPane(record) && RtAnswers(record,RtMaskForwardBits) && PathGlassKeeps(record,row.scroll,query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics()) &&
           PathGlassFirst(seen,counted,uint3(query.CandidateInstanceIndex(),geometry,query.CandidatePrimitiveIndex()))){
            share*=PathGlassFilter(record,row.scroll,query.CandidatePrimitiveIndex(),query.CandidateTriangleBarycentrics());if(!any(share>0))query.Abort();}}
    return share;}
// The local light's share: Occluded's 0 or 1, or with RT_PATH_GLASS_LIGHT the glass's filter (PathTransmitted). PathLightSeen its first
// channel, for the positive control (rt-path-ds3-lobes is refused with the glass's flag). Without the arms main's PathLightSeen.
float3 PathLightThrough(float3 origin,RtLight light,float3 aim,float stop){
#else
float PathLightSeen(float3 origin,RtLight light,float3 aim,float stop){
#endif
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
#if RT_PATH_MEDIUM_ARMS
    return PathTransmitted(RtLightShadowMask(light),origin,dir,min(far,d));}
float PathLightSeen(float3 origin,RtLight light,float3 aim,float stop){return PathLightThrough(origin,light,aim,stop).x;}
#else
    return Occluded(RtLightShadowMask(light),origin,dir,min(far,d))?0:1;}
#endif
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
#if RT_PATH_MEDIUM_ARMS
// I-0149 T8a step 2 (DESIGN-T8 §4 « the eye's surfaces », §8 step 2): with RT_PATH_GLASS_LIGHT the same trace with a glass pane
// (PathGlassPane, kept by PathGlassKeeps, counted once by PathGlassFirst) multiplying its filter where FogSunShare would take it as a card's
// share or a caster; every other candidate as FogSunShare takes it (its record read as FogSunShare reads it). The sun pass already traces
// this ray a pixel, so no second target nor second ray: the choice §4 left to the cost settles itself. Without the flag FogSunShare alone.
// The ray forced non-opaque, as PathTransmitted's (step 2's review H2: a piece of glass alone without an alpha test is an opaque instance,
// its pane else committed by the traversal before the loop sees it): a candidate past the instance's records, or of an opaque instance that
// is not a pane, is committed as the traversal would have (the cost: every opaque candidate runs the loop, with the flag only).
float3 PathPixelSunThrough(RayDesc ray,float card){
    RayQuery<RAY_FLAG_FORCE_NON_OPAQUE|RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskSunBits,ray);
    float3 pass=1;uint3 seen[PATH_GLASS_SEEN];uint counted=0;
    while(query.Proceed()){
        const uint instance=query.CandidateInstanceIndex(),geometry=query.CandidateGeometryIndex(),primitive=query.CandidatePrimitiveIndex();
        const float2 bary=query.CandidateTriangleBarycentrics();const RtInstanceRow row=RtRowOf(rows,instance);
        if(geometry>=row.count){query.CommitNonOpaqueTriangleHit();continue;}
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+geometry];
        if(PathGlassPane(record)){
            if(RtAnswers(record,RtMaskSunBits) && PathGlassKeeps(record,row.scroll,primitive,bary) && PathGlassFirst(seen,counted,uint3(instance,geometry,primitive)))
                pass*=PathGlassFilter(record,row.scroll,primitive,bary);
            if(!any(pass>0))query.Abort();   // PathTransmitted's rule (H2's re-review M1): a small product kept, the card's cutoff below
            continue;}
        if(!(row.lit.x&2u)){query.CommitNonOpaqueTriangleHit();continue;}   // an opaque instance's triangle: FogSunShare's traversal commits it
        if(!RtAnswers(record,RtMaskSunBits) || !RtKeeps(record,row.scroll,primitive,bary,wrap))continue;
        if((record.flags&RT_RECORD_ALPHA)==0){query.CommitNonOpaqueTriangleHit();continue;}   // a caster that stops it: the search ends
        pass*=card;
        if(all(pass<0.5/255)){pass=0;query.Abort();}}
    return query.CommittedStatus()==COMMITTED_TRIANGLE_HIT?0:pass;}
float3 PathPixelSun(float3 origin,float3 toward){
    RayDesc ray;ray.Origin=origin;ray.Direction=toward;ray.TMin=frame.offset.z;ray.TMax=1.0e5;
    if((frame.path[0].w&RT_PATH_GLASS_LIGHT) && frame.materials)return PathPixelSunThrough(ray,frame.fog_medium.x);
    return FogSunShare(ray,frame.fog_medium.x);}
#else
float PathPixelSun(float3 origin,float3 toward){
    RayDesc ray;ray.Origin=origin;ray.Direction=toward;ray.TMin=frame.offset.z;ray.TMax=1.0e5;
    return FogSunShare(ray,frame.fog_medium.x);}
#endif
// --- I-0149 T8b step 3, the water's caustics (DESIGN-T8 §4 as its second review amended it); T8b step 4 (D-0359): on by default on the
// integrator's frames, every integrator build (path_ser's libraries included) reading the maps --------------------------------------------
// The sun's photons refracted by the drawn water (WaterBumpTri's three normal layers, CausticWaterNormal) and by its interpolated vertex
// normal (the flat water), each landing on the first surface below; their landings splatted into flux maps on the reference plane (the
// plane at the reference level caustic_shape.y, a point's coordinate q there the point carried up the sun: CausticDq, from the camera's),
// RT_CAUSTIC_LEVELS levels of RT_CAUSTIC_TEXELS² texels of CausticTexel(k) metres (1, 2, 4, 8 cm), world-anchored and toroidal (rt_scene.h's
// RtCausticPlaceOf, RtCausticSlotOf), the history keyed by each texel's world texel (CausticKey: a slot that wrapped starts afresh). A texel keeps the
// nearest landing to the sun (its s, the distance along the sun: CausticS) and counts only the landings within their tolerance of it
// (DESIGN-T8 §4's two-pass deposit), so that two surfaces on one sun line do not mix their flux. The sun at a vertex is scaled by the ratio of
// the two fluxes there (CausticFactor: the drawn water's light over what the flat water passes, which NEE already gives, the water not casting:
// the mean kept, the pattern added), read where the vertex lies within its tolerance of the texel's landing, else 1. Not made: the light
// the water reflects onto the walls, the water's absorption, the Interaction variants' t57 and t58 (unread: an open gap), Fresnel's slope term.
#define RT_CAUSTIC_TEXELS 1024u   // rt_scene.h's kRtCausticTexels (the build compares them)
#define RT_CAUSTIC_LEVELS 4u      // rt_scene.h's kRtCausticLevels
#define RT_CAUSTIC_UNIT 256u      // rt_scene.h's kRtCausticUnit: a photon's weight in the counts (fixed point)
#define RT_CAUSTIC_HEIGHT 500.0   // the photons start this high above the reference plane, up the sun's way (500 / sun.y along it)
#define RT_CAUSTIC_DEPTH 50.0     // and land within this distance below the water
#define RT_CAUSTIC_SUN_LOW 0.342  // sin 20°: under it no caustics (no photon, a factor 1)
#define RT_CAUSTIC_SUN_FULL 0.5   // sin 30°: the read faded in from 20° to 30° (the second design review's L1: no hard cut)
// rt-path-caustics-local-low.flag (a bounded run's test tool, caustic_local.z's bit 1, set with the local family's bit 0): the local family's own cut and fade
// lowered to 5° (none) and 10° (full), to tell whether DESIGN-T8 M5's fade (20° to 30° of the light's elevation) is what hides a hand-held light's caustics;
// the sun's family keeps RT_CAUSTIC_SUN_LOW and RT_CAUSTIC_SUN_FULL (CausticLocalLow below, and CausticReadLocal's fade).
#define RT_CAUSTIC_LOCAL_LOW_TEST 0.0872   // sin 5°
#define RT_CAUSTIC_LOCAL_FULL_TEST 0.1736  // sin 10°
#define RT_CAUSTIC_FADE 0.2       // a level's outer fifth, faded to the coarser level's (the coarsest's to 1)
#define RT_CAUSTIC_LEVEL_STEP 8.0 // rt_scene.h's kRtCausticLevelStep: the reference level's step (the keys' level/step; the build compares them)
// T8b step 4 Part B (DESIGN-T8 « T8b step 4 », Part B as its review amended it): a second family of levels, the local lights' (levels 4 to 7
// of the same maps, RT_CAUSTIC_LEVELS a family), keyed by the vertical: a point's q its x and z, its s its height above the reference level.
// A level index K below names both: its family K / RT_CAUSTIC_LEVELS, its texel CausticTexel(K) the family's level K % RT_CAUSTIC_LEVELS.
#define RT_CAUSTIC_FAMILIES 2u    // rt_scene.h's kRtCausticFamilies (the build compares them)
#define RT_CAUSTIC_LOCAL_TOP 32.0     // the local family's photons start this high above the camera, straight down (the design review's L4
#define RT_CAUSTIC_LOCAL_BOTTOM 128.0 // not made: the collect keeps no water instance's box), and search down to this far under it: a water
                                      // more than 32 m above or 128 m under the camera gets no local photon (Part B's step review, M1)
#define RT_CAUSTIC_SLICES 3u      // the local photon's water slices down its vertical (its design review's M3)
// The local family's light-elevation cut (a sine): DESIGN-T8 M5's 20°, or under rt-path-caustics-local-low.flag (caustic_local.z's bit 1) the test's 5°;
// CausticReadLocal's fade takes the matching full elevation (30° or the test's 10°) itself.
float CausticLocalLow(){return (frame.caustic_local.z&2u)?RT_CAUSTIC_LOCAL_LOW_TEST:RT_CAUSTIC_SUN_LOW;}
// Level k's texel (metres), its place (rt_scene.h's RtCausticPlace: two levels a row), a point's q from the camera's (`d` the point minus the
// camera) and its distance along the sun (s; larger nearer the sun), a world texel's slot along one axis, a local texel's index in the
// level-major maps and its key (world texel, level, reference level; odd, never 0, the cleared history's).
float CausticTexel(uint k){return frame.caustic_shape.x*float(1u<<(k%RT_CAUSTIC_LEVELS));}
float2 CausticCentre(uint k){const float4 r=frame.caustic_centre[k>>1];return (k&1u)?r.zw:r.xy;}
int2 CausticOrigin(uint k){const int4 r=frame.caustic_origin[k>>1];return (k&1u)?r.zw:r.xy;}
// `a` the family's axis (CausticAxis: the sun's toward it, the local family's up): q the point carried along it to the reference plane, s its
// distance along it from that plane (the local family's: the height above it).
float3 CausticAxis(uint k){return k>=RT_CAUSTIC_LEVELS?float3(0,1,0):frame.sun.xyz;}
float2 CausticDq(float3 d,float3 a){return d.xz-a.xz*(d.y/a.y);}
float CausticS(float3 d,float3 a){return (d.y+frame.position.y-frame.caustic_shape.y)/a.y;}   // from the reference level (the step review's L4: a kept s not moved by the camera's height)
float2 CausticLocal(float2 dq,uint k){return CausticCentre(k)+dq/CausticTexel(k);}
uint CausticSlotOf(int w){const int n=int(RT_CAUSTIC_TEXELS);return uint(((w%n)+n)%n);}
uint CausticIndex(int2 j,uint k){const int2 w=CausticOrigin(k)+j;return (k*RT_CAUSTIC_TEXELS+CausticSlotOf(w.y))*RT_CAUSTIC_TEXELS+CausticSlotOf(w.x);}
uint CausticKey(int2 j,uint k){const int2 w=CausticOrigin(k)+j;
    uint h=(uint(w.x)*73856093u)^(uint(w.y)*19349663u)^((k+1u)*83492791u)^(uint(int(floor(frame.caustic_shape.y/RT_CAUSTIC_LEVEL_STEP)))*2654435761u);
    h^=h>>16;h*=0x7feb352du;h^=h>>15;h*=0x846ca68bu;h^=h>>16;return h|1u;}
// The local family's water height of a texel's kept landing (the design review's M2): the fifth buffer (caustic_local.x), its first
// RT_CAUSTIC_LEVELS × RT_CAUSTIC_TEXELS² words the local levels' texels in CausticIndex's order, then a slice a local level of its photons'
// own water heights (CausticPhotonSurface; the optimisation pass: a slice a level, the levels' photons with no barrier between them).
uint CausticSurfaceIndex(uint index){return index-RT_CAUSTIC_LEVELS*RT_CAUSTIC_TEXELS*RT_CAUSTIC_TEXELS;}
uint CausticPhotonSurface(uint k,uint index){return k*RT_CAUSTIC_TEXELS*RT_CAUSTIC_TEXELS+index;}   // k a local level (RT_CAUSTIC_LEVELS up)
// The optimisation pass: the photons' landings, two a photon, a block a level (the levels' photons with no barrier between them).
uint CausticLanding(uint k,uint index,uint kind){return 2*(k*RT_CAUSTIC_TEXELS*RT_CAUSTIC_TEXELS+index)+kind;}
// The optimisation pass: the read's tiles (the sixth buffer, caustic_local.y), a word a level's 8 × 8 slots (the resolve's group), this
// frame's stamp (caustic_local.w, never 0) where one of its slots' history holds a flat flux at or over the read's floor less a thousandth (an older stamp or 0
// elsewhere). Every tap the read averages is under the floor in a tile without the stamp, and so is their weighted mean: a level whose taps'
// tiles all lack it is a level the read could not find, skipped unread (meant to change no picture: the held pictures within the noise of two
// launches, I-0149 RESULT-14 slot p2; a smaller change not excluded).
uint CausticTile(int2 w,uint k){const uint m=RT_CAUSTIC_TEXELS/8u;return (k*m+(CausticSlotOf(w.y)>>3))*m+(CausticSlotOf(w.x)>>3);}
bool CausticTilesEmpty(int2 j,uint k){RWStructuredBuffer<uint> tiles=ResourceDescriptorHeap[frame.caustic_local.y];const int2 w=CausticOrigin(k)+j;
    const uint s=frame.caustic_local.w;
    return tiles[CausticTile(w,k)]!=s && tiles[CausticTile(w+int2(1,0),k)]!=s && tiles[CausticTile(w+int2(0,1),k)]!=s && tiles[CausticTile(w+int2(1,1),k)]!=s;}
// I-0149 T8r's optimisation pass: each level's box, after the tiles in the sixth buffer: two sets (the frame's stamp's parity, caustic_local.w & 1) of four words a level, the
// local texels' (j, the level's coordinate from its origin: the read's j, the resolve's CausticSlotOf(slot - origin)) bounds of the slots whose new flat flux is at or over the read's
// floor less a thousandth (the tiles' own test): x_max + 1, y_max + 1, N - x_min, N - y_min, raised by InterlockedMax (0: no such slot); the resolve clears the other set's words for
// the next frame. A read whose four taps (j and j + 1 on each axis) all lie outside its level's box finds every tap under that floor, so their weighted mean under the read's own floor:
// the level is one the read would pass over (`continue`), skipped before its tiles are read (the same picture, the tiles' scattered loads left out for the points away from the flux).
uint CausticBox(uint set,uint k){return RT_CAUSTIC_FAMILIES*RT_CAUSTIC_LEVELS*(RT_CAUSTIC_TEXELS/8u)*(RT_CAUSTIC_TEXELS/8u)+(set*RT_CAUSTIC_FAMILIES*RT_CAUSTIC_LEVELS+k)*4u;}
bool CausticBoxMisses(int2 j,uint k){RWStructuredBuffer<uint> tiles=ResourceDescriptorHeap[frame.caustic_local.y];const uint b=CausticBox(frame.caustic_local.w&1u,k);
#if RT_PATH_WATER_IDENTITY
    return false;   // rt-path-water-identity.flag's own pixel-shader build (kind 25): every level read, the box off (the default builds' code unchanged: the identity's second step review's M2)
#endif
    const uint4 box=uint4(tiles[b],tiles[b+1],tiles[b+2],tiles[b+3]);if(!box.x)return true;   // no slot at the floor in the level
    const int2 lo=int2(RT_CAUSTIC_TEXELS,RT_CAUSTIC_TEXELS)-int2(box.zw),hi=int2(box.xy)-1;
    return j.x+1<lo.x || j.x>hi.x || j.y+1<lo.y || j.y>hi.y;}
// A landing's s as an order key (rt_scene.h's RtCausticOrder: the cleared 0 below every key) and back.
uint CausticOrder(float s){const uint u=asuint(s);return (u&0x80000000u)?~u:(u|0x80000000u);}
float CausticOrderValue(uint k){return asfloat((k&0x80000000u)?(k&0x7FFFFFFFu):~k);}
// The s tolerance of a surface of geometric normal `g` read at texel h (the second design review's M3): the shadow ray's offset and 4 cm,
// along the sun, and a texel and a half of the surface's run along the sun across a texel (tan of its normal's angle to the sun, at most 4).
float CausticTolerance(float3 g,float h,float3 a){const float c=abs(dot(g,a));
    return (0.04+frame.offset.x)/max(a.y,0.3)+1.5*h*min(sqrt(max(1-c*c,0))/max(c,0.25),4.0);}
// The ratio at `p` (a surface point, `g` its geometric normal), the levels read from the coarsest to the finest, each faded in over its
// outer fifth: at each level the bilinear taps whose key is the texel's world texel and whose landing lies within the tolerance, their two
// fluxes' ratio (rt_scene.h's RtCausticRatio: a sixteenth of a photon added to each, at most the ceiling; none under a quarter photon of flat
// flux; both scaled by the photons a texel a frame, caustic_grid.z's bits 24 up, « Next » 7: the same fractions of a texel's mean flux).
// `inside`: in a level's extent; `found`: a level read there.
// T8b step 4 Part B: one family's levels (0 the sun's, 1 the local lights'); the local family's taps also need the drawn light's centre
// height `above` over the texel's kept water height (CausticSurfaceIndex, its design review's M2): a tap whose water is at or over the light
// is left out and the others renormalised, no tap left the level not read (its step review's L4). `water`: the finest level read's water
// height, its taps' weighted mean (the local family's; the sun's 0).
float CausticReadLevels(float3 p,float3 g,uint family,float above,out bool inside,out bool found,out float water){
    inside=false;found=false;water=0;float f=1;
    RWStructuredBuffer<uint4> history=ResourceDescriptorHeap[frame.caustics.z];RWStructuredBuffer<float> surface=ResourceDescriptorHeap[frame.caustic_local.x];
    const float3 a=CausticAxis(family*RT_CAUSTIC_LEVELS);
    const float3 d=p-frame.position.xyz;const float2 dq=CausticDq(d,a);const float s=CausticS(d,a);
    const float photons=float(max(frame.caustic_grid.z>>24,1u));
    const float most=abs(frame.caustic_shape.z),prior=photons*float(RT_CAUSTIC_UNIT)/16,least=photons*float(RT_CAUSTIC_UNIT)/4,span=0.5*float(RT_CAUSTIC_TEXELS)-1.5;
    for(int i=int(min(frame.caustic_grid.y,RT_CAUSTIC_LEVELS))-1;i>=0;--i){const uint k=uint(i)+family*RT_CAUSTIC_LEVELS;
        const float2 u=CausticLocal(dq,k),c=CausticCentre(k);
        const float edge=saturate((span-max(abs(u.x-c.x),abs(u.y-c.y)))/(RT_CAUSTIC_FADE*span));if(!(edge>0))continue;
        inside=true;const float tolerance=CausticTolerance(g,CausticTexel(k),a);
        const float2 b=u-0.5;const int2 j=int2(floor(b));const float2 t=b-floor(b);float2 sum=0;float weight=0,height=0;
        if(CausticBoxMisses(j,k) || CausticTilesEmpty(j,k))continue;   // the optimisation pass: no tap at or over the floor there (CausticTile); T8r: its level's box first (CausticBox)
        [unroll]for(uint q=0;q<4;++q){const int2 o=int2(q&1u,q>>1);const float w=(o.x?t.x:1-t.x)*(o.y?t.y:1-t.y);
            const uint at=CausticIndex(j+o,k);const uint4 h=history[at];
            if(!(w>0) || h.w!=CausticKey(j+o,k) || !(abs(asfloat(h.z)-s)<tolerance))continue;
            const float kept=family?surface[CausticSurfaceIndex(at)]:0;if(family && !(above>kept))continue;
            sum+=w*asfloat(h.xy);weight+=w;height+=w*kept;}
        if(!(weight>0))continue;sum/=weight;if(!(sum.y>=least))continue;
        found=true;water=height/weight;f=lerp(f,min((sum.x+prior)/(sum.y+prior),most),edge);}
    return f;}
float CausticRead(float3 p,float3 g,out bool inside,out bool found){
    inside=false;found=false;
    if(!(frame.path[0].w&RT_PATH_CAUSTICS) || !frame.caustic_grid.x || !(frame.sun.y>RT_CAUSTIC_SUN_LOW))return 1;
    float water;const float f=CausticReadLevels(p,g,0,0,inside,found,water);
    return lerp(1,f,saturate((frame.sun.y-RT_CAUSTIC_SUN_LOW)/(RT_CAUSTIC_SUN_FULL-RT_CAUSTIC_SUN_LOW)));}
// T8b step 4 Part B: the local family's ratio at `p` for a drawn local light whose centre is `light`: none (1) on a frame whose local
// photons did not run (caustic_local.z's bit 0), or where the light stands under 20 degrees above the water over the point (its design
// review's M5: the sun's cut-off, faded in from 20 to 30 degrees as the sun's; 5 and 10 degrees with caustic_local.z's bit 1, CausticLocalLow). The elevation is taken where the photons drew it, at the
// water (the read's kept height over p: its step review's M3), not from the bed, which sees the light higher; the bed's own first, a
// cheaper cut that never passes a light the water's would refuse (the bed under the water point sees it higher).
float CausticReadLocal(float3 p,float3 g,float3 light,out bool inside,out bool found){
    inside=false;found=false;
    if(!(frame.path[0].w&RT_PATH_CAUSTICS) || !frame.caustic_grid.x || !(frame.caustic_local.z&1u))return 1;
    float3 to=light-p;if(!(to.y*rsqrt(max(dot(to,to),1e-12))>CausticLocalLow()))return 1;
    float water;const float f=CausticReadLevels(p,g,1,light.y,inside,found,water);if(!found)return 1;
    to=light-float3(p.x,water,p.z);const float e=to.y*rsqrt(max(dot(to,to),1e-12));
    return lerp(1,f,(frame.caustic_local.z&2u)?saturate((e-RT_CAUSTIC_LOCAL_LOW_TEST)/(RT_CAUSTIC_LOCAL_FULL_TEST-RT_CAUSTIC_LOCAL_LOW_TEST)):saturate((e-RT_CAUSTIC_SUN_LOW)/(RT_CAUSTIC_SUN_FULL-RT_CAUSTIC_SUN_LOW)));}
// « Next » 7's diagnostic (rt-path-caustics-levels.flag, with the witness): CausticRead's levels at `p` told apart by colour. The finest
// level inside whose extent a bilinear tap of positive weight has its texel's key (a keyed tap): no keyed tap at any level, blue; that level's
// keyed taps all outside their s tolerance, cyan (a keyed texel whose s is NaN, filled by the splat but named by no landing of its own cell,
// fails that test too: cyan says no tap of the read's, another surface or no landing of its own); some within it but the averaged flat flux under a quarter photon (times the photons a texel a frame), orange; else read there:
// red at level 0 (1 cm), yellow at 1, magenta at 2, white at 3. (CausticRead itself blends the levels found from the coarsest to the finest:
// this names only the finest level a key reaches and what happened there.)
float3 CausticLevels(float3 p,float3 g){
    if(!(frame.path[0].w&RT_PATH_CAUSTICS) || !frame.caustic_grid.x || !(frame.sun.y>RT_CAUSTIC_SUN_LOW))return 1;
    RWStructuredBuffer<uint4> history=ResourceDescriptorHeap[frame.caustics.z];
    const float3 d=p-frame.position.xyz;const float2 dq=CausticDq(d,frame.sun.xyz);const float s=CausticS(d,frame.sun.xyz);   // the sun's family alone (Part B's not shown)
    const float least=float(max(frame.caustic_grid.z>>24,1u))*float(RT_CAUSTIC_UNIT)/4,span=0.5*float(RT_CAUSTIC_TEXELS)-1.5;   // CausticRead's floor
    float3 colour=float3(0,0,1);bool inside=false;
    for(int k=int(min(frame.caustic_grid.y,RT_CAUSTIC_LEVELS))-1;k>=0;--k){
        const float2 u=CausticLocal(dq,k),c=CausticCentre(k);
        if(!(span-max(abs(u.x-c.x),abs(u.y-c.y))>0))continue;
        inside=true;const float tolerance=CausticTolerance(g,CausticTexel(k),frame.sun.xyz);
        const float2 b=u-0.5;const int2 j=int2(floor(b));const float2 t=b-floor(b);float flat=0,weight=0;uint keyed=0;
        [unroll]for(uint q=0;q<4;++q){const int2 o=int2(q&1u,q>>1);const float w=(o.x?t.x:1-t.x)*(o.y?t.y:1-t.y);
            const uint4 h=history[CausticIndex(j+o,k)];
            if(w>0 && h.w==CausticKey(j+o,k)){++keyed;if(abs(asfloat(h.z)-s)<tolerance){flat+=w*asfloat(h.y);weight+=w;}}}
        if(!keyed)continue;
        colour=!(weight>0)?float3(0,1,1):!(flat/weight>=least)?float3(1,0.5,0):k==0?float3(1,0,0):k==1?float3(1,1,0):k==2?float3(1,0,1):float3(1,1,1);}
    return inside?colour:(1.0).xxx;}
// The factor on the sun at `p`. The positive control (rt-path-caustics-witness.flag, caustic_shape.z negative): in the maps' extent a
// read texel's sun pure red, twice its factor (where the photons landed, their pattern), none read pure blue (the extent); outside 1, as the
// read. With it PathDirect lights green, at the pixel, a read point the sun leaves unlit (slot e10's diagnostic).
float3 CausticFactor(float3 p,float3 g){
    if(frame.caustic_shape.z<0 && (frame.path[0].w&RT_PATH_CAUSTICS_LEVELS))return CausticLevels(p,g);   // « Next » 7's diagnostic
    bool inside,found;const float f=CausticRead(p,g,inside,found);
    if(frame.caustic_shape.z<0 && inside)return found?float3(2*f,0,0):float3(0,0,1);
    return f.xxx;}
bool CausticFound(float3 p,float3 g){bool inside,found;CausticRead(p,g,inside,found);return found;}
// T8b step 4 Part B: the factor on a drawn local light (centre `light`) at `p`; the witness in its own colours (yellow twice the factor
// where read, cyan in the local family's extent where none; slot p1: the sun's red and blue could not tell the families apart), on the local light's term.
float3 CausticFactorLocal(float3 p,float3 g,float3 light){
    bool inside,found;const float f=CausticReadLocal(p,g,light,inside,found);
    if(frame.caustic_shape.z<0 && inside)return found?float3(2*f,2*f,0):float3(0,1,1);   // the local family's witness: yellow where read, cyan inside (the sun's red, blue)
    return f.xxx;}
// `pixel_ray`: at the pixel, whether its sun is traced (the stencil bit 0x08), else seen whole as the sun pass's `fill` lights it.
void PathDirect(PathVertex x,float3 v,float3 origin,uint2 p,uint salt,float sun_mask,bool pixel,bool pixel_ray,out float3 diffuse,out float3 specular){
    diffuse=0;specular=0;
    float3 fd,fs;
    if((frame.mode&RT_REFLECT_SUN) && sun_mask>0){float3 toward=frame.sun.xyz;
        float3 caustic=-1;   // the optimisation pass: CausticFactor read once a vertex, the back-lit and the reflected lobes sharing it (never negative)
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
            if(any(fd*col>0)){const float3 o=dot(toward,x.geometric)<0?PathFarOrigin(x):origin;if(caustic.x<0)caustic=CausticFactor(x.position,x.geometric);
#if RT_PATH_MEDIUM_ARMS
                const float3 seen=((frame.path[0].w&RT_PATH_TRANSLUCENCY_OPEN)?(1.0).xxx:pixel?(pixel_ray?PathPixelSun(o,toward):(1.0).xxx):PathTransmitted(RtMaskSunBits,o,toward,1.0e5))
                    *caustic;   // T8b (its step review M1): the back-lit lobe takes the cell's pattern as the reflected one
#else   // T8b step 4: the default builds take the factor as the arms' do
                const float3 seen=((frame.path[0].w&RT_PATH_TRANSLUCENCY_OPEN)?1:pixel?(pixel_ray?PathPixelSun(o,toward):1):(Occluded(RtMaskSunBits,o,toward,1.0e5)?0:1))
                    *caustic;
#endif
                diffuse+=PATH_PI*sun_mask*seen*fd*col;}}
        // The reflection's gate as without T6, at any t: at a hit the cone sample in front of the plane (HitLight's gate), at the pixel
        // none (`pt0` and DS3's pass 1: the bumped N's own cosine decides); the transmission above added to it where both are taken (the
        // pixel), as DS3 adds its back-light to its Lambert, and never both at a hit (the transmission's cone sample is behind the plane).
        // Its diffuse × the reflection share (PathBsdf's PathReflectShare). The merged tree's final review M1a and its step review M1: a
        // plane test on Vec_0 had dropped the reflection at t > 0 and kept it at t = 0, a step at t = 0+.
        if(l0_length>0 && (pixel || dot(toward,x.geometric)>0)){PathVertex y=x;y.geometric=l0/l0_length;PathBsdf(y,v,l0/l0_length,fd,fs);
            const float3 col=l0_length*SetRow(x.set,4).rgb,spc=l0_length*PathSpecularColour(SetRow(x.set,4).rgb,SetRow(x.set,8).rgb);
#if RT_PATH_MEDIUM_ARMS
            if(any(fd*col+fs*spc>0)){if(caustic.x<0)caustic=CausticFactor(x.position,x.geometric);
                const float3 seen=(pixel?(pixel_ray?PathPixelSun(origin,toward):(1.0).xxx):PathTransmitted(RtMaskSunBits,origin,toward,1.0e5))*caustic;   // T8b
#else   // T8b step 4: the default builds take the factor as the arms' do
            if(any(fd*col+fs*spc>0)){if(caustic.x<0)caustic=CausticFactor(x.position,x.geometric);
                const float3 seen=(pixel?(pixel_ray?PathPixelSun(origin,toward):1):(Occluded(RtMaskSunBits,origin,toward,1.0e5)?0:1))*caustic;
#endif
                diffuse+=PATH_PI*sun_mask*seen*fd*col;specular+=PATH_PI*sun_mask*seen*fs*spc;}}}
    // T8b's control (slot e10's diagnostic, its step reviews): at the pixel, a point whose cell holds photons and whose sun terms
    // above came to zero is lit green, a fixed level independent of its set: no sun in its set (Vec_0 or Col_0 zero), a shadow, a
    // face turned from the sun sharing a lit cell (fd 0), or a sun with no red (the witness keeps red alone). A found cell the sun
    // lights reads red inside the square, its plain sun past the square's edge or under a 20° sun (green there only when unlit). On
    // screen times GB2's green, through path_water's screen read and DS3's water programme under water; path_water's traced bottom
    // (not a pixel vertex) shows none.
    if(pixel && all(diffuse==0) && (frame.path[0].w&RT_PATH_CAUSTICS) && frame.caustic_grid.x && frame.caustic_shape.z<0
        && CausticFound(x.position,x.geometric))diffuse=float3(0,4,0);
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
                const float3 back=dot(x.geometric,l)<0?max(tl,0)*(1-x.f0*0.5)*saturate(x.albedo):0;   // the step review's L1: the plane decides
                if(open)unshadowed+=back*CausticFactorLocal(x.position,x.geometric,lights[index].position.xyz);   // T8b step 4 (its design review's L6): as the sun's open back-light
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
#if RT_PATH_MEDIUM_ARMS
        // T8b step 4 Part B: the drawn light's share times the local family's caustic factor (CausticFactorLocal: 1 off the water's bed)
        if(any(fd*ed+fs*es+sd+sdd>0)){const float3 seen=PathLightThrough(o,light,PathLightAim(light,x,o,RtRandom2(p,frame.seed,salt+3)),PathLightStop(light))
                *CausticFactorLocal(x.position,x.geometric,light.position.xyz);
            const float3 w=PATH_PI*seen*sum/chosen;diffuse+=fd*ed*w+sdd*(w/PATH_PI);   // T8a's step review H1: the filter's three channels
#else
        if(any(fd*ed+fs*es+sd+sdd>0)){const float3 seen=PathLightSeen(o,light,PathLightAim(light,x,o,RtRandom2(p,frame.seed,salt+3)),PathLightStop(light))
                *CausticFactorLocal(x.position,x.geometric,light.position.xyz);
            const float3 w=PATH_PI*seen*sum/chosen;diffuse+=fd*ed*w+sdd*(w/PATH_PI);
#endif
            specular+=ds3?sd*(w/PATH_PI):fs*es*w;}}}
// The positive control's sources at the pixel (RT_PATH_DS3_LOBES, review M10): DS3's own terms as today's chain draws them, the sun
// as DDirLightShadowed1's light 0 (DirLights' first light, its visibility traced) and the local light as HitLight's draw (diffuse ×
// (1 − F0 / 2), specular × F0, before the albedo), so that the integrator's direct light can be compared with today's sun and `pt`.
void PathDirectDs3(PathVertex x,float3 v,float3 origin,float gloss,uint2 p,uint salt,bool pixel_ray,out float3 diffuse,out float3 specular){
    diffuse=0;specular=0;
    if(frame.mode&RT_REFLECT_SUN){float3 toward=frame.sun.xyz;
        if(frame.cone>0)toward=RtConeSample(toward,frame.cone,RtRandom2(p,frame.seed,salt+1));
        // today's pixel sun: no plane test, the foliage's share (rt_shadow.hlsl's trace; the last step review's H1); `fill`'s 1 off the bit 0x08 (T2)
#if RT_PATH_MEDIUM_ARMS
        const float seen=pixel_ray?PathPixelSun(origin,toward).x:1;   // one channel: rt-path-ds3-lobes is refused with the glass's light
#else
        const float seen=pixel_ray?PathPixelSun(origin,toward):1;
#endif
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
    // estimate); a later diffuse leg's sky is scaled in both estimates, as the replaced chain's PathFrom scaled it (removed, I-0149 tranche 10).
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
#if RT_PATH_MEDIUM_ARMS
        // T8a: the leg's glass (DESIGN-T8 §4); on a miss only where its sky is taken (below; the second step review's L4: else `through` multiplies 0)
        if((frame.path[0].w&RT_PATH_GLASS_LIGHT) && (met==RT_MET_SURFACE || (met==RT_MET_NOTHING && !(frame.mode&RT_REFLECT_GI_NO_SKY) && !PathInSun(l))))
            through*=PathGlassAlong(ray.Origin,l,ray.TMin,met==RT_MET_SURFACE?t:ray.TMax);
#endif
        if(k==1)distance=met==RT_MET_SURFACE?min(t,RT_REFLECT_FAR):RT_REFLECT_FAR;   // a miss or a hit without its records: far, as trace_hit (the re-review's M-B)
        if(met==RT_MET_NOTHING){float3 sky=0;
            if(!(frame.mode&RT_REFLECT_GI_NO_SKY) && !PathInSun(l))SkyRadiance(ray,start,cone,sky);
            if(k==1)first_sky=through*sky;else if(diffuse_leg)sky*=frame.sky_diffuse.x;   // I-0144 tranche 2's test tool (1 by default), on a diffuse leg; first_sky as it arrives (I-0144 RESULT-36's second sky review L4: `through` below 1 made (x-1) x sky overshoot below 0 at x 0)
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
        // the replaced chain's PathFrom weighed it by the albedo alone: T1's re-review M-C).
        if(k==last){if(cache)light+=saturate(h.albedo)*PathReflectShare(n,dot(n.normal,nv))*HitAmbient(h,t);
            arrived+=through*light;break;}
        arrived+=through*light;
        // The next direction from the mixture; a black vertex or a specular draw under the surface ends the path (its share lost, a
        // microfacet sample's); a diffuse draw under the geometric surface ends it with the cache's answer over the diffuse lobe's
        // probability (the replaced chain's PathFrom's rule, the cache update's: T1's step review M4 b).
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
// I-0149 T8w (rt-path-depth-witness.flag, a bounded run's test tool; rt_scene.h's kRtDepthWitness, frame.water_surface.w's bit 8, set on every integrator frame by EncodeRtPath): whether the rays'
// scene holds each pixel's surface where the raster G-buffer's depth puts it. The eye's own ray (the camera, the pixel's direction PixelSurface gives, TMin 0, TMax 1.05 r + 0.5 m) through
// TraceSurface (the integrator's traversal and alpha test), t the closest traced hit, r the raster's distance, tol 0.001 r + 0.005 m: green |t - r| <= tol (the rays' surface where the raster's is),
// red t < r - tol (traced geometry in front of the raster's surface), blue t > r + tol or nothing met (the raster's surface missing or recessed in the rays), yellow a hit without its records or
// material (RT_MET_UNREAD). A pixel with no surface (the depth's 1: the sky) is left as the paths made it. Returns the colour the pixel's SPECULAR output takes (PathStore: the diffuse 0, the
// distance 0), the light target 1 the composite adds as it is (the diffuse is multiplied by GB2's albedo first, the specular is not): RT_DEPTH_WITNESS_LEVEL the lit channel's value, far above the
// scene's. Still added to the pixel (the step reviews' M1): its emission (GB5), light target 0's ambient and the traced fills' diffuse (albedo-tinted), the fills' specular (light target 1, as
// is: rt_lights.hlsl's fills), the traced fog (fog_apply, its contrast term reading this luma) or DS3's composite fog on a frame the traced fog does not serve, every forward layer drawn over it
// (path_water's refraction and surface, path_glass, path_crystal, the effects); after the HDR picture, the post chain (RR with its hit distance 0 here, DoF, motion blur, the exposure, bloom,
// the tone map, NIS, the emissive glow, the grading). The measure is the HDR picture before RR (Analyse-T8Depth.py), its boxes on opaque, non-emissive surfaces away from water and glass. Compiled in the arms' pixel shader builds alone
// (RT_PATH_MEDIUM_ARMS: every default programme's DXIL unchanged, path_ser's included: the step review's L5), so its runs are with no-rt-ser.
#define RT_DEPTH_WITNESS 256u         // rt_scene.h's kRtDepthWitness (the build compares them): frame.water_surface.w's bit 8
#define RT_DEPTH_WITNESS_LEVEL 256.0
#if RT_PATH_MEDIUM_ARMS
bool PathDepthWitness(uint2 p,out float3 colour){
    colour=0;float3 eye;float r;
    if(!(frame.mode&RT_REFLECT_TRACED) || !frame.materials || !PixelSurface(p,eye,r))return false;
    // T8w slot w1: 0.005 r + 0.02 m hid the worms' displacement (at most 5 cm along the normal, the words 0.04 to 0.05 times the map and the lift): 1 mm a metre and 5 mm
    const float tolerance=0.001*r+0.005,cone=2*frame.jitter.w/frame.position.w;
    RayDesc ray;ray.Origin=frame.position.xyz;ray.Direction=eye;ray.TMin=0;ray.TMax=r*1.05+0.5;
    RtSurface h;RtInstanceRow row;float t;const uint met=TraceSurface(ray,0,cone,h,row,t);
    float3 seen=float3(0,0,1);   // nothing met within the reach, or a hit beyond r + tol: the raster's surface missing or recessed in the rays
    if(met==RT_MET_UNREAD)seen=float3(1,1,0);
    else if(met==RT_MET_SURFACE){if(abs(t-r)<=tolerance)seen=float3(0,1,0);else if(t<r-tolerance)seen=float3(1,0,0);}
    colour=seen*RT_DEPTH_WITNESS_LEVEL;return true;}
#endif
// The pixel's paths into the scratch targets (path[0]'s UAV slots: the diffuse, the specular, the distance): path_ser reordered (SER:
// TraceSurface's MaybeReorderThread), path_trace the pixel shader's build where SER is off; path_compose adds them into the light targets.
// I-0149 T2: the stencil bit 0x08 read from the diffuse target's alpha (path_mask's, this frame's) before it is overwritten; the bias
// check (rt-gi-mean.flag on an integrator frame, H2) takes the pixel's light as the composite adds it (GB2 × the diffuse + the specular).
void PathStore(uint2 p){
    RWTexture2D<float4> td=ResourceDescriptorHeap[frame.path[0].x],ts=ResourceDescriptorHeap[frame.path[0].y];RWTexture2D<float> tr=ResourceDescriptorHeap[frame.path[0].z];
    const bool marked=(frame.path[0].w&RT_PATH_STENCIL_ALL)!=0 || td[p].a>0.5;
    RT_PROBE(RT_PROBE_ENTER)float3 d,s,albedo;float distance;PathPixel(p,marked,d,s,distance,albedo);RT_PROBE(RT_PROBE_PATHS)   // path_ser's hang's probe (rt_reflect.hlsl's RtProbe)
    // I-0149 T8w (rt-path-depth-witness.flag, PathDepthWitness above): a pixel with a surface takes the witness's colour in its specular output, its diffuse and its distance 0, the paths' light out.
#if RT_PATH_MEDIUM_ARMS
    if(frame.water_surface.w&RT_DEPTH_WITNESS){float3 seen;if(PathDepthWitness(p,seen)){d=0;s=seen;distance=0;}}
#endif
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
#endif
// I-0149 T8r's optimisation pass: the water's reordered library (rt_path_water_ser, RT_RAYGEN 1 and RT_PATH_WATER_SER 1, its export path_water_ser alone) compiles
// the blocks below as the pixel shaders' builds do; path_ser's libraries (RT_PATH_WATER_SER 0) still skip them, their DXIL unchanged.
#if !RT_RAYGEN || RT_PATH_WATER_SER
#if !RT_RAYGEN
[RootSignature(ReflectRoot)]
void path_trace(Out i){PathStore(uint2(i.position.xy));}
#endif
// --- I-0149 T4a, the water's refraction (DESIGN §5.1 item 1 as its review amended it: H1, H2, H3, M5) ----------------------------------
// On the integrator's frames DS3's water programmes read t55, the scene copy C1 taken right after WatDpt (its alpha 0 the refraction mask)
// and before the surface draws; path_water writes, for every texel of C1, a texel of its output (path[0].y, C1's format): C1's own where
// its alpha is not 0, else the light that the refracted ray of that pixel brings, alpha kept 0; the caller copies the output back into C1,
// so that the programme's distorted read, its shore's lerp and its depth tint find the screen they expect (their look kept: 13a's). Read:
// C1 at path[0].x, the opaque depth from the readable copy t56 (frame.depth: WatDpt writes no depth into the copy, M5).
// The water's surface at the eye's ray (PathWaterHit, defined with the photons' reader below: I-0149 T8s's one query, the nearest water slice before the opaque depth, T4a's step review L3:
// a skinned or unread slice is no water here, the pixel keeps C1's own texel).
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
#define PATH_WATER_IOR 1.333   // rt_scene.h's kRtWaterIor (the build compares them). FC_IOR is declared by DS3's programmes and read by none (the census): general knowledge
#define PATH_LAYER_WATER 2u    // path_water's salts: the path index 2 in bits 28-29 (the pixel's paths 0 and 1; DESIGN §5.1's L1)
// I-0149 « Next » 7: the clear water's absorption (rt_scene.h's kRtWaterAbsorb in path_water's path[0].z, the scale in bits 8 to 15).
// Pure water's absorption coefficients per metre at 610, 550 and 470 nm (Pope and Fry 1997, general knowledge: one wavelength a primary,
// not a band's mean), the light's way under the water from `w` (the surface point the eye's ray meets) to `x` (the bed's point): the
// refracted view leg |x - w|, and the sun's leg from the surface down to x's depth below w along the water's up (frame.plane), refracted
// (Snell's, PATH_WATER_IOR, for every sun above the horizon: its cosine at least about 0.66, the critical angle's, a leg at most 1.51 times
// the depth; under the horizon, where the sun lights no bed, that bound faded to a vertical leg over about 6°; vertical where the frame has
// no sun), every light at the bed taken as the sun's way (the sky's and the bounces' own ways not
// traced; with an in-scatter flag on and PathWaterScatters' frame-wide conditions met, the bed's attenuation uses PathWaterExtinction's s_e, below); no scattering in the water by default (I-0149 T8y: behind rt-path-water-inscatter.flag, -low and -high the sun's single scattering along the refracted leg, PathWaterInscatter below: the sun only, the sky's in-scatter none). Beside C1's traced, absorbed texel (which the surface's alpha weighs), the surface lets 1 - alpha
// of the HDR target's unrefracted bed through, unabsorbed (rt_scene.h's kRtWaterAbsorb). The eye under the water (`above` false) is not modelled: no absorption there. Not absorbed either:
// a texel outside WatDpt's mask, a water slice the rays do not hold, a frame whose rays have no scene or material table, a frame whose
// path_water draw was refused after WatDpt (rt_scene.h's kRtWaterClear: the frame's gate), a non-finite path on a pixel with no opaque depth
// under it (C1's texel), and a refracted ray meeting no surface: the sky's light as PathArrive brings it, unfogged with the surface off or the eye under the water, else fogged over tw (T8s; a hit without records
// black, D-0197; a non-finite result takes PathWaterTexel's fallback, absorbed along the eye's ray where an opaque depth lies under the pixel). That last case left open (the step reviews' M1 of 18ee784e2 and M2 of
// 8a82cb394): nothing in the rays tells unbounded water (black, the in-scatter not modelled unless T8y's flags) from a ray that leaves the water again (the
// sky), the water's underside not in the view's rays; slot n1 found none at five waters (the miss witness below). The exponent bounded at 80 (a transmittance above 0).
// Simplification: the screen branch's texel (and the non-finite fallback's) is C1's composite, its fog in it, so they absorb the fog's in-scatter along with the bed's light (the traced
// branch absorbs before its fog); at a few metres that in-scatter is small, a fogged water view not measured (the step review's M1 of 6a30dccd7).
#define RT_WATER_ABSORB 1u   // rt_scene.h's kRtWaterAbsorb (the build compares them)
#define RT_WATER_MISS_WITNESS 2u   // rt_scene.h's kRtWaterMissWitness (the build compares them): « Next » 7's measure of the ray meeting nothing
#define RT_WATER_INSCATTER_SHIFT 16u   // I-0149 T8y: rt_scene.h's kRtWaterInscatterShift (the build compares them): path[0].z's bits 16 to 23, the water's scattering s_s in thousandths per metre (0: no in-scatter; the flags' 50, 20, 150)
#define RT_WATER_SURFACE_ON 1u   // rt_scene.h's kRtWaterSurfaceOn (the build compares them): frame.water_surface.w's bit 0, the water's surface traced this frame (T8s)
#define RT_WATER_GLINT_OFF 2u    // rt_scene.h's kRtWaterGlintOff (the build compares them): frame.water_surface.w's bit 1, rt-path-water-glint-off.flag
// I-0149 T8r: rt-path-water-cost-cycle.flag's cuts, water_surface.w's bits 2 to 7 (rt_scene.h's kRtWaterCost*: the build compares them; a measuring run's, the picture wrong on purpose)
#define RT_WATER_COST_NO_REFLECT 4u        // R not traced: 0
#define RT_WATER_COST_NO_REFLECT_PATH 8u   // R's traced branch: an off-screen or hidden hit's PathArrive and its fog skipped, R 0 there
#define RT_WATER_COST_NO_LOST 16u          // the footprint's lost variance not read (0)
#define RT_WATER_COST_NO_FOG 32u           // C1's fogs skipped (T's, R's, and airT, the eye-to-water transmittance the glints and the in-scatter share)
#define RT_WATER_COST_NO_REFRACT_PATH 64u  // T's traced branch: an off-screen or hidden hit's PathArrive, absorption and fog skipped, T 0 there
#define RT_WATER_COST_NO_NORMAL 128u       // the rippled normal not read (the flat one, no lost)
static const float3 PATH_WATER_ABSORPTION=float3(0.264,0.0565,0.0106);
// C1's texel before the absorption's factor, with the clear water alone (the step reviews' L1 of 18ee784e2 and 8a82cb394, M1 of bfe44231a: a
// default frame's texel untouched): a NaN channel 0, the others bounded to [0, 65504] (an inf glint at the half range's top, not black).
float3 PathWaterFinite(float3 c){if(!(frame.path[0].z&RT_WATER_ABSORB))return c;const float3 b=clamp(c,0,65504);return float3(isnan(c.x)?0:b.x,isnan(c.y)?0:b.y,isnan(c.z)?0:b.z);}
// I-0149 T8y (the step review's M2): the one effective extinction per metre of the water, PathWaterAbsorb's exponent and PathWaterInscatter's k both from it so that they cannot drift. In-scatter byte 0 or PathWaterScatters false: the absorption alone times the scale (the
// default water, bit for bit); else s_e = absorption * scale + (1 - g) * s_s, g 0.9 the in-scatter's lobe: a named single-scattering approximation, the forward lobe's scattered light kept on its way (only the (1 - g) part of s_s counts as lost), the sun's and
// the bed's light attenuated alike.
#define PATH_WATER_G 0.9   // I-0149 T8y: the in-scatter's Henyey-Greenstein asymmetry (PathWaterInscatter's phase, PathWaterExtinction's (1 - g))
// I-0149 T8y (the seventh step review's M1): the in-scatter's frame-wide conditions, one helper for its light and its extinction: a flag's s_s, the clear water's absorption, a traced sun
// above the water's plane, the surface on. PathWaterInscatter's own conditions stay its alone: the eye under the water and an unbounded leg not going down attenuate nothing by s_e
// (PathWaterAbsorb returns 1 under the water; a missed leg has no bed); the entry point's sun visibility (its shadow ray, its cone sample under the plane), the water row's set's Vec_0 or Col_0 zero
// (`wset`'s sun: frame-wide where every water set has none), the non-finite fallback and a hit without its records do attenuate the bed by s_e without the scattered light: named limits of a test tool.
bool PathWaterScatters(){return ((frame.path[0].z>>RT_WATER_INSCATTER_SHIFT)&255u)!=0 && (frame.path[0].z&RT_WATER_ABSORB)!=0 && (frame.mode&RT_REFLECT_SUN)!=0
    && (frame.water_surface.w&RT_WATER_SURFACE_ON)!=0 && dot(frame.sun.xyz,frame.plane.xyz)>0;}
float3 PathWaterExtinction(){
    const float scale=float(max((frame.path[0].z>>8)&255u,1u));const uint ss=(frame.path[0].z>>RT_WATER_INSCATTER_SHIFT)&255u;
    const float3 a=PATH_WATER_ABSORPTION*scale;
    return PathWaterScatters()?a+(1-PATH_WATER_G)*float(ss)*0.001:a;}   // the sixth and seventh step reviews: the scattering's extinction only under the in-scatter's frame-wide conditions
float3 PathWaterAbsorb(float3 w,float3 x,bool above){
    if(!(frame.path[0].z&RT_WATER_ABSORB) || !above)return 1;
    const float3 up=frame.plane.xyz;const float depth=max(dot(w-x,up),0);
    const float s=(frame.mode&RT_REFLECT_SUN)?dot(frame.sun.xyz,up):1;
    const float critical=sqrt(1-1/(PATH_WATER_IOR*PATH_WATER_IOR));   // Snell's cosine at a grazing sun (the step reviews' L3 of dce6652d9, M2 of 8266befb7: Snell's kept for every lit sun, the step moved under the horizon)
    const float c=s>0?sqrt(max(1-(1-s*s)/(PATH_WATER_IOR*PATH_WATER_IOR),critical*critical)):lerp(critical,1,saturate(-s/0.1));
    return exp(-min(PathWaterExtinction()*(length(x-w)+depth/c),80));}   // I-0149 T8y (M2): the extinction's one helper (the absorption alone with the in-scatter byte 0: the same product as before)
// I-0149 T8s (DESIGN-T8 « T8s » and its design review): the water's surface at the PT level. The caustics' water reader (below, in the photons' block: its struct moved here, its functions declared here) is
// called for the eye's ray as for the photons: one query (PathWaterHit: the tw of the eye's ray and the CausticWater the normal's reader takes, M6), the three layers' summed slopes scaled by one s
// (frame.water_surface.x: the photons take the same), the footprint's variance `lost` into the glints' roughness (M4).
// The struct is declared once, here; PathWaterHit and CausticWaterNormalLost are defined below with these signatures.
struct CausticWater {float t;RtMaterialRecord record;RtInstanceRow row;uint instance;uint primitive;float2 bary;float3x4 world;};
bool PathWaterHit(RayDesc ray,out CausticWater w,out float3 g);
bool CausticWaterNormalLost(CausticWater w,float3 toward,float h,bool want_lost,out float3 rippled,out float3 flat,out float lost);
// T8s: the exact unpolarised Fresnel reflectance of a dielectric of index PATH_WATER_IOR seen from the air (n1 = 1; no total internal reflection from that side) at the incidence cosine `c`
// (saturated): F = (rs^2 + rp^2) / 2, rs = (c - n ct) / (c + n ct), rp = (n c - ct) / (n c + ct), ct = sqrt(1 - (1 - c^2) / n^2). F(1) = ((n - 1) / (n + 1))^2 = 0.0204, F(0) = 1.
float PathWaterFresnel(float c){
    const float n=PATH_WATER_IOR;c=saturate(c);const float ct=sqrt(max(1-(1-c*c)/(n*n),0));
    const float rs=(c-n*ct)/max(c+n*ct,1e-6),rp=(n*c-ct)/max(n*c+ct,1e-6);return 0.5*(rs*rs+rp*rp);}
// T8s: the water's glints' lobe at the surface normal `N` for the eye's `V` and the light's `L` (both away from the surface), roughness alpha `a` (PathGgxD's): the water's Fresnel at v . h, D, Smith's G2,
// over 4 N.V: PathBsdf's convention (the cosine N.L already in it, L1 of the design review: never multiplied again). 0 where either cosine is not positive.
float PathWaterLobe(float3 N,float3 V,float3 L,float a){
    const float nl=dot(N,L),nv=dot(N,V);if(!(nl>0) || !(nv>0))return 0;
    const float3 hv=V+L;const float hh=dot(hv,hv);if(!(hh>0))return 0;const float3 H=hv*rsqrt(hh);
    return PathWaterFresnel(dot(V,H))*PathGgxD(saturate(dot(N,H)),a)*PathSmithG2(nv,nl,a)/(4*max(nv,1e-4));}
// T8s: `lit` seen through the fog the composite adds from the eye to a virtual point `virtual_r` along the eye's ray `eye` (a refracted or reflected leg's hit seen at its optical distance from the
// water's point, the review's H2 of T4a; or the water's point itself, tw, for a leg's miss), the hit's fog set `set`: on a frame the traced medium served its FogEval (fog_apply's, path[1].x 1: T4a's step review M2), else DS3's forward fog (RtForwardFog).
float3 PathWaterFogged(uint2 p,float3 eye,float3 lit,uint set,float virtual_r){
    float4 fog[6];[unroll]for(uint j=0;j<6;++j)fog[j]=asfloat(fogs.Load4(96*set+16*j));
    if(frame.path[1].x){const float4 f=FogEval(p,eye,virtual_r,0,set,fog,SetRow(set<frame.sets?set:0,4).rgb,FogContrastLuma(min(lit,65504)));return lit*f.a+f.rgb;}   // fog_apply's blend (ONE, SRC_ALPHA)
    return RtForwardFog(lit,frame.position.xyz+eye*virtual_r,frame.position.xyz,frame.position.y,fog,FogDensityOf());}
// T8s: the transmittance alone of PathWaterFogged's fog (its factor on `lit`, no in-scatter: the glints'; FogEval's alpha, (1 - d)(1 - h) with the dust's, which no luma enters; else RtForwardFog's
// own amounts, its d and h with the medium's density factor, the colour's coefficient (1 - d)(1 - h): its fog colours' luma term is in-scatter, left out).
float PathWaterTransmittance(uint2 p,float3 eye,uint set,float virtual_r){
    float4 fog[6];[unroll]for(uint j=0;j<6;++j)fog[j]=asfloat(fogs.Load4(96*set+16*j));
    if(frame.path[1].x)return saturate(FogEval(p,eye,virtual_r,0,set,fog,SetRow(set<frame.sets?set:0,4).rgb,-1).a);
    float d,h;EffectCardFogAmounts(frame.position.xyz+eye*virtual_r,frame.position.xyz,fog,d,h);return (1-d)*(1-h);}   // RtForwardFog's amounts, one copy (the fifth step review's L1)
// T8s: the pixel's final value kept finite and non-negative (PathWaterFinite's rule: a NaN channel 0, the others in [0, 65504]).
float3 PathWaterClean(float3 c){const float3 b=clamp(c,0,65504);return float3(isnan(c.x)?0:b.x,isnan(c.y)?0:b.y,isnan(c.z)?0:b.z);}
// I-0149 T8t (the CONTRACT as amended 2026-12-14: the new water at the RT level): on a frame that is not the PT level's (frame.mode without RT_REFLECT_PT: path_water drawn on an RT-level frame,
// scene_pass_path.cpp's ArmRtWaterLevel), a refracted or reflected leg that leaves the screen or meets a hidden surface is answered by the RT level's one bounce in PathArrive's place: its first hit
// (traced by the caller, TraceSurface's `met`, `h`, `row`, `t`) lit as the RT level's reflections and its old t54 mirror light theirs (HitRadiance: the hit's direct light, its specular toward the leg,
// its emission, the cache's ambient where the frame resolved it), a miss the forward sky (SkyRadiance, the sun's disc left out as PathArrive leaves it: the glints take the sun), a hit without its records
// or material black (D-0197). Its outputs PathArrive's that the callers read: the hit's point, its fog set, whether it was a surface, the leg's distance (RT_REFLECT_FAR for a miss). The salt PathArrive's
// first vertex's (`path` in bits 28-29, the vertex 1), the pixel the caller's (the reflection's p + (width, 0)): the same random streams as the PT level's first vertex.
float3 PathWaterBounce(uint2 p,uint path,RayDesc ray,float start,uint met,RtSurface h,RtInstanceRow row,float t,out float3 hit,out uint set,out bool surface,out float distance){
    hit=0;set=0;surface=false;distance=RT_REFLECT_FAR;
    if(met==RT_MET_NOTHING){float3 sky=0;if(!(frame.mode&RT_REFLECT_GI_NO_SKY) && !PathInSun(ray.Direction))SkyRadiance(ray,start,2*frame.jitter.w/frame.position.w,sky);return sky;}
    if(met!=RT_MET_SURFACE)return 0;
    surface=true;hit=h.position;set=row.lit.w<frame.sets?row.lit.w:0;distance=min(t,RT_REFLECT_FAR);
    return HitRadiance(h,row,ray.Direction,p,RT_PATH_SALT_BASE|(path<<28)|(1u<<24),t);}
// I-0149 T8y (RESULT-22-T8y « The plan: the water's in-scatter »; rt-path-water-inscatter.flag, -low and -high, a bounded run's test tools, s_s 0.05, 0.02, 0.15 per metre, spectrally flat: a particle scattering, one rule for every water, never per scene):
// the sun's single scattering inside the clear water along the refracted leg from `w` (the surface point the eye's ray meets) in the unit direction `leg` (the refracted ray's, down), length `len` (|x - w| to the bed's hit; negative: the leg meets
// nothing, unbounded water), added by the callers to the absorbed bed light (and, unbounded, to the sky the missed ray takes). The surface taken flat at `w` (frame.plane), so the leg's depth grows linearly along it and the integral is analytic per channel:
// L_s = s_s p E (1 - exp(-k len)) / k, k = s_e (1 + mu_v / mu_s), s_e = PathWaterExtinction() = PATH_WATER_ABSORPTION * scale + (1 - g) s_s (the step review's M2: the one effective extinction, PathWaterAbsorb's exponent too, so that the bed's light and the in-scatter's legs
// are attenuated alike; the (1 - g) a named single-scattering approximation, the forward lobe's light kept on its way; s_s itself stays the scattering coefficient of the gain), mu_v the cosine of `leg` to the vertical, mu_s that of the sun's refracted way (Snell's, PATH_WATER_IOR),
// both at least 0.05; unbounded, len infinite: s_s p E / k (the water's own colour). p Henyey-Greenstein, g 0.9, normalised over the sphere (its mean 1 form `phase` over 4: the fog's FogPhase / 4), of the cosine between the sun's way in the water and the way
// to the eye along the leg (-leg). E is the sun's light as PathDirect takes it (|Vec_0| times Col_0, SetRow(set, 0) and (set, 4) of the water row's set: its `col`, the radiance a white Lambertian facing the sun reads, so E / pi, and s_s p E_perpendicular = s_s phase col / 4),
// times the surface's transmission at the sun's incidence, 1 - PathWaterFresnel(s) (s = the sun's cosine to the up), times s / mu_s (the refracted beam's perpendicular irradiance: the same power over the same horizontal footprint, its cross-section wider by mu_s / s);
// times the sun's visibility at the entry point: one shadow ray toward the sun, in frame.sun's cone, from `origin` (the caller's `w` lifted by the rays' usual offset, the glints' rule), Occluded(RtMaskSunBits,...), traced here (no visibility of the water's own point at hand
// where the glints did not trace one) and only where the other factors are above 0: a bridge's shadow inside the water's volume is not drawn (the sun's visibility is the entry point's for the whole leg). No in-scatter: the eye under the water (`above` false, as the absorption), a sun under the plane's horizon or a frame
// without a sun or without the sun's colour (Vec_0 zero), a flag off (the bits above 0), the clear water's absorption off, the surface off (frame.water_surface.w's RT_WATER_SURFACE_ON: DS3's surface programme would weigh it by its own Fresnel and alpha; the flags refused with no-rt-path-water-surface.flag), an unbounded leg that does not go down (it leaves the water), the sky's in-scatter (the sun only, named), the leg's own bounces and the fog's
// in-scatter inside the water. The RT level's water (T8t) runs PathWaterTexel too, so the same term there, with the surface on.
// The in-scatter leaves the water divided by n^2 (PATH_WATER_IOR squared, the n-squared law: a radiance born of an irradiance inside the water; the fifth step review's M1): physical on every branch, the sky it joins on a miss rightly without it (light that entered and left). The bed's diffuse light (PathArrive's, PathWaterBounce's at the RT level, the screen's C1 texel) is born of an irradiance too and is not divided: an open point of the clear water's default (a default's change, on Thomas's sheet; RESULT-22), so on a bounded leg the in-scatter reads 1 / n^2 of its weight against that bed until then. The exit's (1 - F) is PathWaterTexel's (1 - F) T, with the surface on only: with it off no in-scatter (below).
// Fog (the step review's M1, the second review's L1 and L2: one rule for every branch): the in-scatter leaves the water at `w` and crosses only the eye-to-water air, so PathWaterTexel multiplies it by airT, PathWaterTransmittance over tw (the glints' rule: the
// transmittance alone, the fog's own in-scatter not added twice; RT_WATER_COST_NO_FOG skips it), computed once per pixel and shared with the glints, and adds it AFTER the bed's light is fogged (the traced hit's PathWaterFogged, the miss's), never before it: the leg's own
// distance past `w` is water, not fogged air; the screen branch's C1 texel carries the composite's fog already, the in-scatter not in it. The surface programme's own fog then acts on path_water's output at the water's point, on the in-scatter as on T, R and G (the water texel's convention, unchanged; the fourth review's L7). Cost (L1): with the flag on the glints' shadow ray toward the same cone
// is traced separately (salts 20 and 23), one more shadow ray per water pixel beside the glints', and airT's transmittance (a FogEval on the traced medium's frames, EffectCardFogAmounts otherwise) where the glints did not compute it (the glints off, a pixel without a glint): costs with the flag on only. No in-scatter either (L2): PathWaterTexel's non-finite fallback (the screen's own texel absorbed along the eye's ray) and a hit
// without its records (RT_MET_UNREAD, black as PathArrive's D-0197). The unbounded limit (L3, this head comment's open case above) applies to every missed refracted ray, a ray that would leave the water through a side the rays do not hold (the water's underside, the
// sky it would meet) included: nothing in the rays tells it from unbounded water, so its leg is taken unbounded, a bounded run's approximation.
float3 PathWaterInscatter(uint2 p,float3 w,float3 leg,float len,bool above,uint set,float3 origin){
    const uint ss=(frame.path[0].z>>RT_WATER_INSCATTER_SHIFT)&255u;
    if(!PathWaterScatters() || !above)return 0;   // I-0149 T8y: the frame-wide conditions (PathWaterScatters: the fourth review's M2, the surface off, none), then the eye under the water
    const float3 up=frame.plane.xyz,sun=frame.sun.xyz;const float s=dot(sun,up);
    const float3 l0=SetRow(set,0).xyz;const float l0_length=length(l0);
    if(!(s>0) || !(l0_length>0) || (len<0 && !(dot(leg,up)<0)))return 0;   // s > 0 defensive (PathWaterScatters requires it)
    const float3 ds=refract(-sun,up,1/PATH_WATER_IOR);   // I-0149 T8y: the sun's way in the water (s > 0: never a total reflection)
    const float mu_s=max(-dot(ds,up),0.05),mu_v=max(-dot(leg,up),0.05);
    const float sigma=float(ss)*0.001,g=PATH_WATER_G;
    const float3 k=PathWaterExtinction()*(1+mu_v/mu_s);   // I-0149 T8y (M2): s_e = absorption * scale + (1 - g) s_s, the bed's absorption's own extinction; the gain keeps s_s
    const float3 reach=len<0?1/k:(1-exp(-min(k*len,80)))/k;
    const float c=dot(ds,-leg),phase=(1-g*g)/pow(max(1+g*g-2*g*c,1e-6),1.5);
    const float3 e=l0_length*SetRow(set,4).rgb*((1-PathWaterFresnel(s))*s/mu_s);
    const float3 gain=0.25*sigma*phase*e*reach/(PATH_WATER_IOR*PATH_WATER_IOR);   // I-0149 T8y: the in-scatter before the sun's visibility, divided by n^2 as it leaves the water (the head comment)
    if(!any(gain>0))return 0;
    float3 toward=sun;if(frame.cone>0)toward=RtConeSample(sun,frame.cone,RtRandom2(p,frame.seed,(PATH_LAYER_WATER<<28)+23));   // I-0149 T8y: salt 23 beside the glints' 20 to 22
    if(dot(toward,up)>0 && !Occluded(RtMaskSunBits,origin,toward,1.0e5))return gain;
    return 0;}
// The water as the integrator draws it (layer: true for the traced texel, C1 read at its hit or PathArrive's, H6's control acting there alone; false for the copy's own texel, the non-finite fallback and the miss
// witness's paint). With the eye above the water and the surface on (frame.water_surface.w's bit 0, EncodeRtPathWater's gate: the clear water traced this frame), T8s's rule: ONE normal N (the drawn
// water's rippled one, CausticWaterNormalLost at the eye's pixel footprint, else the triangle's flat one), F = PathWaterFresnel(N . V), the refraction T along refract(V, N) held under the plane (L3),
// the reflection R along reflect(V, N) held above it, the lights' glints G: (1 - F) T + F R + G, alpha 0 (WatDpt's mask kept). Otherwise (the surface off, or the eye under the water) the flat normal's
// refraction or total reflection alone, as T4a drew it.
float4 PathWaterTexel(uint2 p,out bool layer){layer=false;
    Texture2D<float4> copy=ResourceDescriptorHeap[frame.path[0].x];
    const float4 base=copy.Load(int3(p,0));
    if(base.a!=0 || !(frame.mode&RT_REFLECT_TRACED) || !frame.materials)return base;
    const float3 eye=PathEyeOf(p);float3 unused;float opaque;
    if(!PixelSurface(p,unused,opaque))opaque=1.0e5;   // no surface under the water's pixel: the ray's far end
    RayDesc ray;ray.Origin=frame.position.xyz;ray.Direction=eye;ray.TMin=0;ray.TMax=opaque;
    CausticWater water;float3 g;if(!PathWaterHit(ray,water,g))return base;   // no water slice in the rays there: the screen's copy, as the programme expects
    const float tw=water.t;
    // The surface's normal toward the eye; the eye above the water when that normal is the water's up's side (frame.plane), Snell's ratio
    // n1 / n2 then 1 / PATH_WATER_IOR; from below PATH_WATER_IOR, a total internal reflection taking the mirror direction (the review's L4).
    float3 n=dot(g,eye)<0?g:-g;const bool above=dot(n,frame.plane.xyz)>=0;
    const float3 up=frame.plane.xyz,V=-eye;const bool surface=above && (frame.water_surface.w&RT_WATER_SURFACE_ON)!=0;
    const float cone=2*frame.jitter.w/frame.position.w;
    // T8s: N, the drawn water's rippled normal (the caustics' reader: fwd_WaterBumpTri.asm 373 to 447, its parallax and its three layers, scaled by s) where the record carries it and it faces the eye,
    // else the triangle's flat normal `n` (the same rule otherwise: a water slice without the bump); `lost` the variance the footprint's mip took out of the slopes (M4), into the glints' roughness;
    // the footprint `h` the cone times the distance over |g . V| (M5: not an isotropic circle at a grazing view, the over-blur across the view goes into lost).
    float lost=0;const uint cost=frame.water_surface.w;   // T8r's cuts (RT_WATER_COST_*; none outside rt-path-water-cost-cycle.flag's measuring runs)
    if(surface && (water.record.flags&RT_RECORD_WATER_BUMP) && !(cost&RT_WATER_COST_NO_NORMAL)){float3 rippled,flat;
        if(CausticWaterNormalLost(water,V,cone*tw/max(abs(dot(g,V)),0.1),!(cost&RT_WATER_COST_NO_LOST),rippled,flat,lost) && any(rippled!=0) && dot(rippled,V)>0)n=rippled;else lost=0;}
    float3 l=refract(eye,n,above?1/PATH_WATER_IOR:PATH_WATER_IOR);const bool through=any(l!=0);if(!through)l=reflect(eye,n);
    // T8s (L3): an upward refracted ray (a steep slope's) is mirrored under the water's plane, bounded as the reflected one above it
    if(surface && through && dot(l,up)>0)l=normalize(l-2*dot(l,up)*up);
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
    const uint wset=water.row.lit.w<frame.sets?water.row.lit.w:0;   // I-0149 T8y: the water row's set, moved up from the reflection's block (the in-scatter's sun)
    float airT=1;bool air_known=false;   // I-0149 T8y (second review's L1, L4): the eye-to-water air's transmittance, computed lazily once (the in-scatter's and the glints'; RT_WATER_COST_NO_FOG: 1)
    const bool ahead=through && opaque-tw>usual+frame.offset.x+frame.offset.y*opaque;
    const float lift=ahead?usual:min(usual,0.5*tw);
    const float3 origin=w+(ahead?eye:-eye)*lift;
    // Screen first (the review's H3): the refracted ray's first surface, projected into C1 and read there when it is on screen and not
    // hidden (its distance from the eye against the readable depth's at that pixel): the composite's own pixel, its fills, decals and fog.
    float3 T;bool screen=false;
    RayDesc refracted;refracted.Origin=origin;refracted.Direction=l;refracted.TMin=0;refracted.TMax=1.0e5;
    RtSurface h;RtInstanceRow row;float t;const uint met=TraceSurface(refracted,tw,cone,h,row,t);
    if(met==RT_MET_SURFACE){uint2 q;
        if(PathPixelOf(h.position,q)){float3 e;float r;const float dist=length(h.position-frame.position.xyz);
            if(PixelSurface(q,e,r) && abs(r-dist)<=0.02*dist+0.05){screen=true;
                float3 inscattered=PathWaterInscatter(p,w,l,length(h.position-w),above,wset,w+up*usual);   // I-0149 T8y: C1's texel carries the composite's fog at the hit's distance, the in-scatter not in it: airT below, the one rule of every branch (the head comment)
                if(any(inscattered>0)){if(!air_known){airT=(cost&RT_WATER_COST_NO_FOG)?1:PathWaterTransmittance(p,eye,wset,tw);air_known=true;}inscattered*=airT;}
                T=PathWaterFinite(copy.Load(int3(q,0)).rgb)*PathWaterAbsorb(w,h.position,above)+inscattered;}}}   // a tuned tolerance (2 % + 5 cm), not a depth-precision model (the step review's L5)
    if(!screen){
        // Off screen or hidden: traced (PathArrive: the bottom's sources, its bounces and the cache), fogged as the composite fogs a pixel, from the
        // eye over the eye-to-water and the inside distances on the eye's ray, at that virtual point with the hit's set (the review's H2): on a frame
        // the traced medium served, its FogEval (fog_apply's, path[1].x 1: T4a's step review M2), else DS3's forward fog (RtForwardFog).
        // « Next » 7's measure (rt-path-water-miss-witness.flag): the ray `l` (refracted, or mirrored at a total internal reflection) not returning a surface, written flat in path_water's output: green where the
        // face seen is the water's upper side (`above`, the plane's side, not the eye's height), magenta its underside (refracted up, into the air),
        // cyan a total internal reflection's ray (down into the water), blue a hit without its records or material (TraceSurface's RT_MET_UNREAD,
        // PathArrive's black); `layer` false, so that H6's control leaves it whole (the step review's M1 of the witness). Its share read on a capture
        if((frame.path[0].z&RT_WATER_MISS_WITNESS) && met!=RT_MET_SURFACE)return float4(met!=RT_MET_NOTHING?float3(0,0,64):!through?float3(0,64,64):above?float3(0,64,0):float3(64,0,64),0);
        float3 first_sky,first_glossy,first_hit;uint set;bool hit_surface;float distance;
        if((cost&RT_WATER_COST_NO_REFRACT_PATH) && met==RT_MET_SURFACE){T=0;}else{   // T8r's cut
        float3 arrived;   // T8t: the PT level's path, else the RT level's one bounce (PathWaterBounce)
        if(frame.mode&RT_REFLECT_PT)arrived=PathArrive(p,PATH_LAYER_WATER,origin,tw,l,false,refracted.TMin,met,h,row,t,first_sky,first_glossy,first_hit,set,hit_surface,distance,false,met_instance);
        else arrived=PathWaterBounce(p,PATH_LAYER_WATER,refracted,tw,met,h,row,t,first_hit,set,hit_surface,distance);
        if(!all(isfinite(arrived)))return float4(PathWaterFinite(base.rgb)*(opaque<1.0e5?PathWaterAbsorb(w,frame.position.xyz+eye*opaque,above):1),0);   // the screen's own texel, absorbed along the eye's ray to the opaque depth where there is one (the step review's M3)
        if(hit_surface){arrived=arrived*PathWaterAbsorb(w,first_hit,above);   // « Next » 7: the clear water's absorption, before the fog along the eye's way
            if(!(cost&RT_WATER_COST_NO_FOG))arrived=PathWaterFogged(p,eye,arrived,set,tw+length(first_hit-w));
            float3 inscattered=PathWaterInscatter(p,w,l,length(first_hit-w),above,wset,w+up*usual);   // I-0149 T8y (second review's L2): the sun's in-scatter along the leg, added AFTER the bed's fog, times the eye-to-water air's transmittance alone
            if(any(inscattered>0)){if(!air_known){airT=(cost&RT_WATER_COST_NO_FOG)?1:PathWaterTransmittance(p,eye,wset,tw);air_known=true;}arrived+=inscattered*airT;}}
        else if(met==RT_MET_NOTHING){
            if(surface && !(cost&RT_WATER_COST_NO_FOG))arrived=PathWaterFogged(p,eye,arrived,wset,tw);   // the third step review's M1: with the surface, a missed refracted ray's sky over tw with the water row's set, as the reflection's miss (the surface off or the eye under the water: T4a's, unchanged)
            float3 inscattered=PathWaterInscatter(p,w,l,-1,above,wset,w+up*usual);   // I-0149 T8y (second review's L1, L2): the unbounded leg's in-scatter (the limit), times airT, added after the sky's fog (the surface on, the in-scatter's own condition)
            if(any(inscattered>0)){if(!air_known){airT=(cost&RT_WATER_COST_NO_FOG)?1:PathWaterTransmittance(p,eye,wset,tw);air_known=true;}arrived+=inscattered*airT;}}
        T=max(arrived,0);}}
    layer=true;
    if(!surface)return float4(T,0);
    // --- T8s: the reflection and the glints at the water's point ---
    const float F=PathWaterFresnel(dot(n,V));
    // R (the reflection): reflect(V, N) held above the plane (a steep slope's mirror under the surface is a ray the next wave meets: a bounded simplification), from the water's point lifted along the
    // up by the rays' usual offset. Screen first as the refraction (its hit projected into C1, read there when not hidden: the composite's own pixel, its fog the eye's, no absorption), else PathArrive at
    // the pixel p + (width, 0) (a random stream of its own: the glass's second leg's precedent, p + (0, height)), its first hit this TraceSurface's, its sky on a miss (the sun's disc left out as PathArrive
    // leaves it: the glints below take the sun), fogged over tw + |hit - w| as the refraction's traced branch, a miss's sky over tw (as the refraction's miss). Then, on both branches, the effect cards (the design review's H1: C1
    // is copied before the effects and PathArrive composes none, t54's water() composed them, rt_reflect.hlsl; a mirror's weight 1, the water row's set).
    float3 r=reflect(eye,n);if(dot(r,up)<0)r=normalize(r-2*dot(r,up)*up);
    const float3 origin_r=w+up*usual;
    float3 R=0;
    if(!(cost&RT_WATER_COST_NO_REFLECT)){   // T8r's cut
    RayDesc mirrored;mirrored.Origin=origin_r;mirrored.Direction=r;mirrored.TMin=0;mirrored.TMax=1.0e5;
    RtSurface hr;RtInstanceRow row_r;float t_r;const uint met_r=TraceSurface(mirrored,tw,cone,hr,row_r,t_r);const uint instance_r=met_instance;
    float hit_r=met_r==RT_MET_SURFACE?min(t_r,RT_REFLECT_FAR):RT_REFLECT_FAR;bool screen_r=false;
    if(met_r==RT_MET_SURFACE){uint2 q;
        if(PathPixelOf(hr.position,q)){float3 e;float rd;const float dist=length(hr.position-frame.position.xyz);
            if(PixelSurface(q,e,rd) && abs(rd-dist)<=0.02*dist+0.05){screen_r=true;R=PathWaterFinite(copy.Load(int3(q,0)).rgb);}}}
    if(!screen_r && (cost&RT_WATER_COST_NO_REFLECT_PATH) && met_r==RT_MET_SURFACE)R=0;   // T8r's cut
    else if(!screen_r){float3 sky_r,glossy_r,point_r;uint set_r;bool surface_r;float distance_r;
        if(frame.mode&RT_REFLECT_PT)R=PathArrive(p+uint2(frame.width,0),PATH_LAYER_WATER,origin_r,tw,r,false,mirrored.TMin,met_r,hr,row_r,t_r,sky_r,glossy_r,point_r,set_r,surface_r,distance_r,false,instance_r);
        else R=PathWaterBounce(p+uint2(frame.width,0),PATH_LAYER_WATER,mirrored,tw,met_r,hr,row_r,t_r,point_r,set_r,surface_r,distance_r);   // T8t: the RT level's one bounce
        hit_r=distance_r;
        if(!all(isfinite(R)) || (cost&RT_WATER_COST_NO_FOG))R=all(isfinite(R))?R:0;else if(surface_r)R=PathWaterFogged(p,eye,R,set_r,tw+length(point_r-w));
        else if(met_r==RT_MET_NOTHING)R=PathWaterFogged(p,eye,R,wset,tw);}   // a hit over tw + |hit - w|, the sky a missed ray sees over tw with the water row's set, the screen-first R C1's texel as is (fogged by the composite already). C1 holds the surface's light as the eye would see it without the programme, fogged over the whole path as DS3's refraction texture t55 always held the fogged scene: the traced hits at tw + |hit - w| (T4a's convention), the reflected sky and the glints over tw. DS3's surface programme fogs its output again at the water's point (cbFog, fwd_WaterBumpTri.asm 792 to 809), DS3's own double fog of its refraction, kept so that its shoreline lerp back to the raw C1 (its depth mask, 810 to 819) meets a C1 fogged like the shore; one fog only would need the programme's fog patched off on the surface rows (an open point, with T4a's). Not one rule either (the third step review's M2, open with them): the screen-first T and R carry the composite's fog at the hit's own distance and height, the traced hits
        // the fog at the virtual point eye*(tw + |hit - w|) (for R below the water, where the height fog is denser), and the screen-first T is absorbed after its fog, the traced T before: a fog step where a reflected
        // bank leaves the screen.
    R=EffectsComposed(origin_r,r,frame.offset.z,min(hit_r,RT_REFLECT_FAR),wset,1,R);
    if(!all(isfinite(R)))R=0;}
    // G (the glints, the lights' reflection; none under rt-path-water-glint-off.flag): the GGX lobe on N with the water's Fresnel at v . h, roughness alpha = sqrt(alpha0^2 + lost) (alpha0 = frame.water_surface.y,
    // a calm water's micro-roughness, chosen: the slot looks at it; no diffuse term, the water's own albedo is its volume). The sun (the set's light 0 as PathDirect takes it: Vec_0's length times Spc_0
    // through PathSpecularColour, the disc's centre for the lobe (L2), one shadow ray in frame.sun's cone) and one local light drawn by RIS over the water point's cell (PathDirect's loop: the target the
    // light's 1 / d^2 irradiance `fd` (M3) in its specular colour times the lobe, the lobe's roughness widened by the sphere's (Karis's, M3)), one ray to a point of its sphere. Salts (PATH_LAYER_WATER << 28)
    // + 20 to 22 (+ 0x100 + the light's index for the pick), the reflection's PathArrive having its own pixel.
    float3 G=0;
    if(!(frame.water_surface.w&RT_WATER_GLINT_OFF)){
        const uint salt=PATH_LAYER_WATER<<28;const float alpha0=asfloat(frame.water_surface.y),alpha=saturate(sqrt(alpha0*alpha0+lost));   // the final step review's L3: at most 1 for the sun's lobe as for the local light's (a2 below)
        if(frame.mode&RT_REFLECT_SUN){const float3 l0=SetRow(wset,0).xyz;const float l0_length=length(l0);const float3 L=frame.sun.xyz;
            if(l0_length>0 && dot(L,up)>0){const float lobe=PathWaterLobe(n,V,L,alpha);
                if(lobe>0){float3 toward=L;if(frame.cone>0)toward=RtConeSample(L,frame.cone,RtRandom2(p,frame.seed,salt+20));
                    const float3 spc=l0_length*PathSpecularColour(SetRow(wset,4).rgb,SetRow(wset,8).rgb);
                    const float vis=dot(toward,up)>0 && !Occluded(RtMaskSunBits,origin_r,toward,1.0e5)?1:0;
                    G+=PATH_PI*vis*lobe*spc;}}}
        uint first=0,count=frame.lights;const bool cell=LightCell(w,first,count);
        float sum=0,chosen=0,value=0;uint pick=0;float3 eg=0;
        for(uint j=0;j<count;++j){const uint index=cell?light_grid.Load(4*(first+j)):j;float3 ll;float fd,fs;
            if(!PathLightFalloff(lights[index],w,ll,fd,fs) || !(dot(ll,up)>0))continue;   // under the water's plane: no glint
            const float d=length(lights[index].position.xyz-w);const float a2=saturate(alpha+PathLightSphere(lights[index])/(2*max(d,1e-3)));
            const float3 e=PathSpecularColour(lights[index].diffuse.rgb,lights[index].specular.rgb)*fd;const float v=PathWaterLobe(n,V,ll,a2);const float target=RtLuma(e)*v;
            if(!(target>0))continue;
            sum+=target;if(RtRandom2(p,frame.seed,salt+21+0x100+index).x*sum<target){pick=index;chosen=target;eg=e;value=v;}}
        if(sum>0){const RtLight light=lights[pick];PathVertex x=(PathVertex)0;x.position=w;x.geometric=up;x.normal=n;
            const float seen=PathLightSeen(origin_r,light,PathLightAim(light,x,origin_r,RtRandom2(p,frame.seed,salt+22)),PathLightStop(light));
            G+=PATH_PI*seen*eg*value*(sum/chosen);}}
    // The glints through the fog over the eye-to-water leg, tw, with the water row's set, as T and R (above). Only their transmittance: the in-scatter of that leg is the pixel's, already in the fogged T and R
    // (adding it to G alone would put a fog-coloured halo on the glints' pixels; the fog colours' luma term too, which scales with G's luminance: the third step review's H1), so G times the transmittance alone.
    if(any(G>0)){if(!air_known){airT=(cost&RT_WATER_COST_NO_FOG)?1:PathWaterTransmittance(p,eye,wset,tw);air_known=true;}G*=airT;}   // I-0149 T8y (second review's L4): the same airT as the in-scatter's (identical arguments), computed once
    return float4(PathWaterClean((1-F)*T+F*R+G),0);}
void PathWaterStore(uint2 p){if(any(p>=uint2(frame.width,frame.height)))return;
    RWTexture2D<float4> written=ResourceDescriptorHeap[frame.path[0].y];bool layer;float4 v=PathWaterTexel(p,layer);
    if((frame.path[0].w&RT_PATH_WATER_HALF) && layer)v.rgb*=RtRandom2(p,frame.seed,(PATH_LAYER_WATER<<28)+11).x<0.5?2:0;   // H6's control
#if RT_PATH_WATER_IDENTITY
    // T8r's final review M1 (rt-path-water-identity.flag's own pixel-shader build, kind 25, drawn after path_water_ser's dispatch): the texel path_water_ser wrote, then this one,
    // into path[1].y's and path[1].z's UAVs (the output's format: both quantised alike), read back beside the picture (scene_pass_frame.cpp's RecordPixels) and compared
    // offline; the output left as path_water_ser wrote it (the frame's picture the SER one: its step review's M1)
    {RWTexture2D<float4> ser=ResourceDescriptorHeap[frame.path[1].y],pixel=ResourceDescriptorHeap[frame.path[1].z];ser[p]=written[p];pixel[p]=v;return;}
#endif
    written[p]=v;}
// T8r's optimisation pass: path_water reordered (SER, as path_ser: TraceSurface's MaybeReorderThread at the refracted and the reflected
// rays' hits and at every later vertex of their paths) on the frames SER is on and its library made (EncodePathWater), the pixel shader
// elsewhere: the same texel a pixel (the same code, the same random streams, which take the pixel alone), the threads' order alone changed.
#if RT_RAYGEN
[shader("raygeneration")]
void path_water_ser(){PathWaterStore(DispatchRaysIndex().xy);}
#else
[RootSignature(ReflectRoot)]
void path_water(Out i){PathWaterStore(uint2(i.position.xy));}
#endif
// T8s's `under` pass (kRtWaterSurface, on by default with the clear water (D-0363, Thomas's « Oui » to its x0.15 sheet, 2026-12-14); once rt-path-water-under.flag, a bounded run's test tool): the surface rows (0x27) blend their output SRC_ALPHA / INV_SRC_ALPHA over the lit HDR, whose texel under a water pixel is
// still the straight, unrefracted bed (WatDpt's tint over it), while their t55 read (C1) holds path_water's refracted one; so the surface's alpha (its scrolling diffuse map's) mixes two images of the bed.
// Drawn right after path_water's output is copied back into C1 and before the surface rows, into the lit HDR (RGBA16F, write mask RGB, no blend): C1's texel (path_water's, path[0].x)
// where its alpha is 0 (WatDpt's refraction mask, kept 0 by path_water), nothing elsewhere (discard), so that the surface's alpha mixes one image of the bed with itself.
// The HDR's alpha is not written (the mask): the other passes read it as WatDpt left it.
[RootSignature(ReflectRoot)]
float4 path_water_under(Out i):SV_Target0{
    Texture2D<float4> copy=ResourceDescriptorHeap[frame.path[0].x];
    const float4 v=copy.Load(int3(int2(i.position.xy),0));
    if(v.a!=0)discard;
    return float4(v.rgb,0);}
#if !RT_RAYGEN || RT_PATH_WATER_SER   // T8b step 4 (its design review's L5): the photons' passes, compute builds of their own (not in path_ser's libraries; T8r: the water's reordered library takes the water's reader from here, its export path_water_ser alone)
// I-0149 T8b step 3: the water slice a photon meets down the sun (the water's instances, a record flagged RT_RECORD_WATER_BUMP, whatever
// its keep; its hit kept for the drawn normal).
uint CausticCount(RtInstanceRow row){return row.count?row.count:(row.lit.x>>8);}   // a photons-only set's records (rt_scene.cpp's Encode)
bool CausticWaterAt(RayDesc ray,out CausticWater w){
    // Every candidate shown (RAY_FLAG_FORCE_NON_OPAQUE: an opaque water instance no longer committed unseen, the fifth step review's H1); a
    // set made for the photons alone keeps its count in lit.x's bits 8 up (row.count 0 for every other ray).
    w=(CausticWater)0;RayQuery<RAY_FLAG_FORCE_NON_OPAQUE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskWaterBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        if(query.CandidateGeometryIndex()>=CausticCount(RtRowOf(rows,query.CandidateInstanceIndex())))continue;
        if(table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()].flags&RT_RECORD_WATER_BUMP)query.CommitNonOpaqueTriangleHit();}
    if(query.CommittedStatus()!=COMMITTED_TRIANGLE_HIT)return false;
    w.t=query.CommittedRayT();w.instance=query.CommittedInstanceIndex();w.row=RtRowOf(rows,w.instance);const uint geometry=query.CommittedGeometryIndex();
    w.record=table[query.CommittedInstanceContributionToHitGroupIndex()+geometry];
    w.primitive=query.CommittedPrimitiveIndex();w.bary=query.CommittedTriangleBarycentrics();w.world=query.CommittedObjectToWorld3x4();
    return w.row.positions==RT_NONE && geometry<CausticCount(w.row) && w.record.buffer!=RT_NONE && w.record.position_stride;}
// I-0149 T8s (its design review's M6, DESIGN-T8 « Every drawn water, photons-only sets included »): the eye's water query for path_water, the nearest water slice on `ray` (PathWaterAt and CausticWaterAt merged:
// one traversal gives both the distance and the CausticWater the normal's reader takes). Every candidate shown (RAY_FLAG_FORCE_NON_OPAQUE, as CausticWaterAt) of the water instances (RtMaskWaterBits), below
// the instance's records' count (CausticCount: a photons-only set's records, its count in lit.x's bits 8 up, are water here as the photons see them), committed where it answers the water mask or carries the
// drawn water's bump (RT_RECORD_WATER_BUMP; a water slice without it gives the flat normal). `g` the triangle's geometric normal from a placed instance's positions (T4a's step review L3, D-0197: a
// skinned or unread slice is no water here: false, the pixel keeps C1's own texel).
bool PathWaterHit(RayDesc ray,out CausticWater w,out float3 g){
    w=(CausticWater)0;g=frame.plane.xyz;RayQuery<RAY_FLAG_FORCE_NON_OPAQUE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskWaterBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const uint geometry=query.CandidateGeometryIndex();
        if(geometry>=CausticCount(RtRowOf(rows,query.CandidateInstanceIndex())))continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+geometry];
        if(RtAnswers(record,RtMaskWaterBits) || (record.flags&RT_RECORD_WATER_BUMP))query.CommitNonOpaqueTriangleHit();}
    if(query.CommittedStatus()!=COMMITTED_TRIANGLE_HIT)return false;
    w.t=query.CommittedRayT();w.instance=query.CommittedInstanceIndex();w.row=RtRowOf(rows,w.instance);const uint geometry=query.CommittedGeometryIndex();
    w.record=table[query.CommittedInstanceContributionToHitGroupIndex()+geometry];
    w.primitive=query.CommittedPrimitiveIndex();w.bary=query.CommittedTriangleBarycentrics();w.world=query.CommittedObjectToWorld3x4();
    if(!(w.row.positions==RT_NONE && geometry<CausticCount(w.row) && w.record.buffer!=RT_NONE && w.record.position_stride))return false;
    ByteAddressBuffer buffer=ResourceDescriptorHeap[NonUniformResourceIndex(w.record.buffer)];const uint3 i=RtTriangle(buffer,w.record,w.primitive);
    const float3 p0=mul(w.world,float4(asfloat(buffer.Load3(w.record.position_offset+i.x*w.record.position_stride)),1));
    const float3 p1=mul(w.world,float4(asfloat(buffer.Load3(w.record.position_offset+i.y*w.record.position_stride)),1));
    const float3 p2=mul(w.world,float4(asfloat(buffer.Load3(w.record.position_offset+i.z*w.record.position_stride)),1));
    const float3 e=cross(p1-p0,p2-p0);if(!(dot(e,e)>0))return false;g=normalize(e);return true;}
// The drawn water's normal at the photon's hit (RT_RECORD_WATER_BUMP: its layer record at `extension`, rt_scene.h's RtMaterialSlice::water_bump),
// as fwd_WaterBumpTri.asm 373 to 447 makes it (OBSERVED; the second design review's M1, M5): N, T the interpolated NORMAL and TANGENT0 rotated
// by the placement, B = normalize(cross(N, T) × T.w); UV0 = TEXCOORD0.xy × VC_TexScroll_0, .zw × VC_TexScroll_1, UV1 = TEXCOORD1.xy ×
// VC_TexScroll_2 (WaterBumpTri_Fwd.vpo.asm 202 to 208; the rows' tail at frame.water_surface.z since T8s's review H2); the parallax offset with the sun's way in the
// asm's view vector's place: o = h × P.x + P.y, h the three layers' heights (t3.a, t10.a, t16.a at their scrolled UVs) screened, each UV
// moved by the tangent-space sun's xy × o; then xy = Σ (2 t.xy − 1) over t3 at (UV0.xy + S.xy T) tiled by row 3, t10 at (UV0.zw + S.zw T)
// row 10, t16 at (UV1 + M.xy T) row 16 (S FC_WaterNormalUvScrollSpeed, M FC_WaterMiddleUvScrollSpeed, T FC_GlobalTime), the normal
// normalize(B x + T y + N' sqrt(1 − min(|xy|², 1))), N' the vertex normal on the sun's side (the programme's front face). The textures read at
// the level of the photons' spacing (`h`, RtSampleCone with each UV set's density: the second design review's M6). `flat`: N' (the flat
// reference refracted by the interpolated vertex normal, its L5). False: no drawn normal (a part unread), no photon.
// T8b step 4 Part B (its design review's M2): the water's interpolated vertex normal at the photon's hit, turned up (+y), not toward a
// light: the side the local family's lights must stand on. False: no water layer or no normal there.
bool CausticWaterUp(CausticWater w,out float3 up){
    up=0;if(!(w.record.flags&RT_RECORD_WATER_BUMP))return false;
    const RtMaterialRecord e=table[w.record.extension];
    ByteAddressBuffer buffer=ResourceDescriptorHeap[NonUniformResourceIndex(w.record.buffer)];
    const uint3 i=RtTriangle(buffer,w.record,w.primitive);const float3 b=RtWeights(w.bary);
    float3 n=mul((float3x3)w.world,RtUint8(buffer.Load(e.normal_offset+i.x*e.normal_stride)).xyz*b.x+RtUint8(buffer.Load(e.normal_offset+i.y*e.normal_stride)).xyz*b.y+
        RtUint8(buffer.Load(e.normal_offset+i.z*e.normal_stride)).xyz*b.z);
    if(!(dot(n,n)>0))return false;n=normalize(n);up=n.y<0?-n:n;return up.y>0;}
// T8b step 4 Part B: the local light a photon of level k leaves from, at the water point `w` (its upward normal `up`): one of w's cell of the
// light grid (LightCell, the paths' own) drawn by RIS with the target RtLuma(ed) × (up · l) (PathLightIncident's ed: the light's own falloff
// and cone), no light under 20 degrees above the water's plane (its design review's M5; 5 degrees with caustic_local.z's bit 1); a point of its sphere (PathLightSphere, as NEE
// aims at it) seen from w (PathLightSeen with its stop: the paths' own shadow rule). `toward`: from w to that point. False: none lit.
// No weight: each light drawn with probability E_i / ΣE at w, the counts from light i follow its irradiance there (DESIGN-T8 Part B 2).
bool CausticLocalLight(float3 w,float3 up,uint2 id,uint k,out float3 toward){
    toward=0;uint first=0,count=frame.lights;const bool cell=LightCell(w,first,count);
    const uint salt=0x7C00u+k+((frame.caustic_grid.z>>16)&255u)*256u;
    float sum=0;uint pick=0;
    for(uint j=0;j<count;++j){const uint index=cell?light_grid.Load(4*(first+j)):j;float3 l,ed,es;
        if(!PathLightIncident(lights[index],w,l,ed,es))continue;
        const float c=dot(up,l);if(!(c>CausticLocalLow()))continue;
        const float target=RtLuma(ed)*c;if(!(target>0))continue;
        sum+=target;if(RtRandom2(id,frame.seed,0x01000000u+(((frame.caustic_grid.z>>16)&255u)<<20)+(k<<16)+(index&0xFFFFu)).x*sum<target)pick=index;}   // its step review's L7
    if(!(sum>0))return false;
    const RtLight light=lights[pick];float radius=PathLightSphere(light);float3 aim=light.position.xyz;
    if(radius>0){radius=min(radius,abs(dot(up,aim-w)));aim=RtDiscSample(aim,normalize(aim-w),radius,RtRandom2(id,frame.seed,salt+1));}   // as PathLightAim (its step review's L3)
    if(!(PathLightSeen(w+up*frame.offset.x,light,aim,PathLightStop(light))>0))return false;
    const float3 to=aim-w;if(!(dot(to,to)>0))return false;toward=normalize(to);return dot(toward,up)>0;}
// I-0149 T8s: the summed slopes xy scaled by s (frame.water_surface.x: kRtWaterSlopeDefault, or a test tool's, on frames whose surface predicate holds, 1 on every other frame: DS3's maps' summed rms slope is a gale's sea's, 0.26 to 0.6, not a pond's), the
// parallax offset by s too (its design review's M4), before the normal is built: N ~ B (s x) + T (s y) + n sqrt(1 - min(s^2 |xy|^2, 1)); the rows' VC_TexScroll_2 tail read from frame.water_surface.z
// (RT_NONE: none), never from caustic_grid.w (the review's H2: that word is 0 on a frame whose caustics were skipped or failed). `want_lost` (the eye's, never the photons': they pay nothing): `lost` the
// variance of the slopes the footprint's level took out, s^2 |xy at the finest level - xy at `h`|^2 (both axes: a Beckmann-equivalent slope variance, one sample a frame; its expectation over the pixel's
// jitter the variance the filter took), the three layers read again at the same parallaxed UVs with footprint 0 (RtSampleCone's level 0).
float WaterSlope(){const float s=asfloat(frame.water_surface.x);return s>0?s:1;}
bool CausticWaterNormalLost(CausticWater w,float3 toward,float h,bool want_lost,out float3 rippled,out float3 flat,out float lost){
    rippled=0;flat=0;lost=0;
    if(!(w.record.flags&RT_RECORD_WATER_BUMP) || frame.water_surface.z==RT_NONE)return false;
    const RtMaterialRecord e=table[w.record.extension];
    ByteAddressBuffer buffer=ResourceDescriptorHeap[NonUniformResourceIndex(w.record.buffer)];
    const uint3 i=RtTriangle(buffer,w.record,w.primitive);const float3 b=RtWeights(w.bary);const float3x3 rotation=(float3x3)w.world;
    float3 n=mul(rotation,RtUint8(buffer.Load(e.normal_offset+i.x*e.normal_stride)).xyz*b.x+RtUint8(buffer.Load(e.normal_offset+i.y*e.normal_stride)).xyz*b.y+
        RtUint8(buffer.Load(e.normal_offset+i.z*e.normal_stride)).xyz*b.z);
    const float4 ta=RtUint8(buffer.Load(e.tangent_offset+i.x*e.tangent_stride)),tb=RtUint8(buffer.Load(e.tangent_offset+i.y*e.tangent_stride)),
        tc=RtUint8(buffer.Load(e.tangent_offset+i.z*e.tangent_stride));
    float3 t=mul(rotation,ta.xyz*b.x+tb.xyz*b.y+tc.xyz*b.z);const float sign=ta.w*b.x+tb.w*b.y+tc.w*b.z;
    if(!(dot(n,n)>0) || !(dot(t,t)>0))return false;n=normalize(n);t=normalize(t);
    float3 bt=cross(n,t)*sign;if(!(dot(bt,bt)>0))return false;bt=normalize(bt);
    // The UVs at the three vertices, their interpolation and each set's texel density (its UV area over the triangle's world area).
    const float4 s0=w.row.scroll,s1=w.row.scroll1,s2=asfloat(rows.Load4(frame.water_surface.z+16*w.instance));
    float4 a[3];float2 c[3];float3 p[3];
    [unroll]for(uint v=0;v<3;++v){const uint at=e.uv_offset+i[v]*e.uv_stride;
        a[v]=float4(RtUv(buffer,at,e.uv_format)*s0.xy+s0.zw,RtUv(buffer,at+4,e.uv_format)*s1.xy+s1.zw);
        c[v]=RtUv(buffer,e.lightmap_offset+i[v]*e.lightmap_stride,e.lightmap_format)*s2.xy+s2.zw;
        p[v]=mul(w.world,float4(asfloat(buffer.Load3(w.record.position_offset+i[v]*w.record.position_stride)),1));}
    float4 uv=a[0]*b.x+a[1]*b.y+a[2]*b.z;float2 uv1=c[0]*b.x+c[1]*b.y+c[2]*b.z;
    const float area=0.5*length(cross(p[1]-p[0],p[2]-p[0]));if(!(area>0))return false;
    const float4 da=a[1]-a[0],db=a[2]-a[0];const float2 dc=c[1]-c[0],dd=c[2]-c[0];
    const float d3=0.5*abs(da.x*db.y-da.y*db.x)/area,d10=0.5*abs(da.z*db.w-da.w*db.z)/area,d16=0.5*abs(dc.x*dd.y-dc.y*dd.x)/area;
    Texture2D<float4> t3=ResourceDescriptorHeap[NonUniformResourceIndex(e.textures[RT_DIFFUSE])];
    Texture2D<float4> t10=ResourceDescriptorHeap[NonUniformResourceIndex(e.textures[RT_SPECULAR])];
    Texture2D<float4> t16=ResourceDescriptorHeap[NonUniformResourceIndex(e.textures[RT_BUMP])];
    const float4 r3=e.tiling[RT_DIFFUSE],r10=e.tiling[RT_SPECULAR],r16=e.tiling[RT_BUMP];
    const float k3=d3*abs(r3.x*r3.y),k10=d10*abs(r10.x*r10.y),k16=d16*abs(r16.x*r16.y);
    const float time=frame.time;const float4 speed=e.albedo;const float2 middle=e.emissive.xy,parallax=e.emissive.zw;
    // The parallax: the sun's way in the frame (B, T, N unflipped: the programme's r5), its heights screened (the programme's r2.w).
    const float2 sun_ts=normalize(float3(dot(bt,toward),dot(t,toward),dot(n,toward))).xy;
    const float h3=RtSampleCone(t3,wrap,RtTiled(uv.xy+speed.xy*time,r3),k3,h).w,h10=RtSampleCone(t10,wrap,RtTiled(uv.zw+speed.zw*time,r10),k10,h).w;
    const float h16=RtSampleCone(t16,wrap,RtTiled(uv1+middle*time,r16),k16,h).w;
    const float screened=1-(1-h3)*(1-h10);const float o=(1-(1-screened)*(1-h16))*parallax.x+parallax.y;
    const float s=WaterSlope();
    uv+=sun_ts.xyxy*(o*s);uv1+=sun_ts*(o*s);
    float2 xy=(RtSampleCone(t3,wrap,RtTiled(uv.xy+speed.xy*time,r3),k3,h).xy*2-1)+(RtSampleCone(t10,wrap,RtTiled(uv.zw+speed.zw*time,r10),k10,h).xy*2-1)+
        (RtSampleCone(t16,wrap,RtTiled(uv1+middle*time,r16),k16,h).xy*2-1);
    if(want_lost){const float2 fine=(RtSampleCone(t3,wrap,RtTiled(uv.xy+speed.xy*time,r3),k3,0).xy*2-1)+(RtSampleCone(t10,wrap,RtTiled(uv.zw+speed.zw*time,r10),k10,0).xy*2-1)+
            (RtSampleCone(t16,wrap,RtTiled(uv1+middle*time,r16),k16,0).xy*2-1);
        const float2 d=fine-xy;lost=s*s*dot(d,d);}
    xy*=s;
    flat=dot(n,toward)<0?-n:n;
    const float3 drawn=bt*xy.x+t*xy.y+flat*sqrt(1-min(dot(xy,xy),1));
    if(!(dot(drawn,drawn)>0))return false;
    rippled=normalize(drawn);
    if(!(dot(rippled,toward)>0))rippled=0;   // a slope turned from the sun: that photon's drawn landing none (its flat one kept: the wave's own shade)
    return true;}
bool CausticWaterNormal(CausticWater w,float3 toward,float h,out float3 rippled,out float3 flat){float lost;return CausticWaterNormalLost(w,toward,h,false,rippled,flat,lost);}
// A photon's landing: the first surface along `ray` the eye's rays would meet (TraceSurface's candidates: RtAnswers and RtKeeps), its
// distance and its triangle's normal, without the material (the second design review's L3: a lean trace). False: nothing met, or a hit
// whose triangle is unread.
bool CausticLand(RayDesc ray,out float t,out float3 g){
    t=0;g=0;RayQuery<RAY_FLAG_NONE> query;query.TraceRayInline(scene,RAY_FLAG_NONE,RtMaskViewBits,ray);
    while(query.Proceed()){
        if(query.CandidateType()!=CANDIDATE_NON_OPAQUE_TRIANGLE)continue;
        const RtMaterialRecord record=table[query.CandidateInstanceContributionToHitGroupIndex()+query.CandidateGeometryIndex()];
        if(RtAnswers(record,RtMaskViewBits) && RtKeeps(record,RtRowOf(rows,query.CandidateInstanceIndex()).scroll,query.CandidatePrimitiveIndex(),
            query.CandidateTriangleBarycentrics(),wrap))query.CommitNonOpaqueTriangleHit();}
    if(query.CommittedStatus()!=COMMITTED_TRIANGLE_HIT)return false;
    t=query.CommittedRayT();const RtInstanceRow row=RtRowOf(rows,query.CommittedInstanceIndex());const uint geometry=query.CommittedGeometryIndex();
    if(geometry>=row.count)return false;
    const RtMaterialRecord record=table[query.CommittedInstanceContributionToHitGroupIndex()+geometry];if(record.buffer==RT_NONE)return false;
    ByteAddressBuffer buffer=ResourceDescriptorHeap[NonUniformResourceIndex(record.buffer)];const uint3 i=RtTriangle(buffer,record,query.CommittedPrimitiveIndex());
    float3 p0,p1,p2;
    if(row.positions!=RT_NONE){ByteAddressBuffer positions=ResourceDescriptorHeap[NonUniformResourceIndex(row.positions)];const uint base=rows.Load(row.bases+4*geometry);
        p0=asfloat(positions.Load3(12*(base+i.x)));p1=asfloat(positions.Load3(12*(base+i.y)));p2=asfloat(positions.Load3(12*(base+i.z)));}
    else{if(!record.position_stride)return false;const float3x4 world=query.CommittedObjectToWorld3x4();
        p0=mul(world,float4(asfloat(buffer.Load3(record.position_offset+i.x*record.position_stride)),1));
        p1=mul(world,float4(asfloat(buffer.Load3(record.position_offset+i.y*record.position_stride)),1));
        p2=mul(world,float4(asfloat(buffer.Load3(record.position_offset+i.z*record.position_stride)),1));}
    const float3 e=cross(p1-p0,p2-p0);if(!(dot(e,e)>0))return false;g=normalize(e);return true;}
// I-0149 T8b step 3: the photons of level k (caustic_grid.z's bits 0 to 7, its pass bits 16 to 23; EncodeCaustics: N² threads, eight by eight a group), one a texel
// of the level at its local coordinate plus this frame's offset (caustic_view.xy: a regular grid, the maps' own texel density on the
// reference plane, the second design review's M6), its line through that point of the reference plane along the sun's direction jittered within its
// disc (frame.cone, its L4), from RT_CAUSTIC_HEIGHT above: down to the first water slice (CausticWaterAt), kept if nothing that casts the
// sun is above it (Occluded: the sun's NEE's own test), refracted there by the drawn normal (kind 0) and by the flat one (kind 1), each
// landing (CausticLand) stored (its local coordinate, s and tolerance; the landings' buffer, two a photon) and its texel's nearest landing
// raised to it (InterlockedMax of its order key). Every level casts its whole square (the step review's M2: a coarser level's core left
// out lost the landings refraction carries out of it, the bed down-sun of its water, and the read stepped at the finer level's fade).
[RootSignature(ReflectRoot)]
[numthreads(8,8,1)]
void path_caustics(uint3 id:SV_DispatchThreadID){
    const uint n=frame.caustic_grid.x;if(!n || any(id.xy>=n))return;
    RWStructuredBuffer<float4> landings=ResourceDescriptorHeap[frame.caustics.w];const uint index=id.y*n+id.x;const uint k=frame.caustic_grid.z&255u;
    landings[CausticLanding(k,index,0)]=float4(0,0,0,-1);landings[CausticLanding(k,index,1)]=float4(0,0,0,-1);   // none (a negative tolerance)
    if(!frame.materials)return;
    const bool local=k>=RT_CAUSTIC_LEVELS;const float h=CausticTexel(k);const float3 a=CausticAxis(k);
    const float2 dq=(float2(id.xy)+frame.caustic_view.xy-CausticCentre(k))*h;
    CausticWater water;float3 toward=0,w=0;
    if(!local){
        if(!(frame.mode&RT_REFLECT_SUN))return;
        const float3 sun=frame.sun.xyz;if(!(sun.y>RT_CAUSTIC_SUN_LOW))return;   // a sun under 20 degrees: no photons (CausticRead's same cut-off)
        toward=sun;if(frame.cone>0)toward=RtConeSample(sun,frame.cone,RtRandom2(id.xy,frame.seed,0x7A11u+k+((frame.caustic_grid.z>>16)&255u)*256u));   // « Next » 7: a pass's own jitter (bits 16 to 23, 0 with one photon)
        if(!(toward.y>0))return;
        // The step review's H1: the reference plane's point whose q is the camera's plus dq (the camera's q its centre, RtCausticQ): the camera
        // carried down the sun to the plane, then dq.
        const float up=RT_CAUSTIC_HEIGHT/toward.y;const float3 at=frame.position.xyz+float3(dq.x,0,dq.y)+sun*((frame.caustic_shape.y-frame.position.y)/sun.y);
        RayDesc ray;ray.Origin=at+toward*up;ray.Direction=-toward;ray.TMin=0;ray.TMax=2*up;
        if(!CausticWaterAt(ray,water) || Occluded(RtMaskSunBits,ray.Origin,-toward,water.t))return;
        w=ray.Origin-toward*water.t;}
    else{
        // T8b step 4 Part B: the local family's photon of the texel's point (the camera's x and z plus dq), down its vertical from
        // RT_CAUSTIC_LOCAL_TOP above the camera to the first water slice (every candidate shown: a roof over the water does not stop the
        // search), up to RT_CAUSTIC_SLICES slices, each searched again from under the last, the first whose draw finds a lit local light kept.
        if(!(frame.caustic_local.z&1u))return;
        RayDesc ray;ray.Origin=float3(frame.position.x+dq.x,frame.position.y+RT_CAUSTIC_LOCAL_TOP,frame.position.z+dq.y);ray.Direction=float3(0,-1,0);
        ray.TMin=0;ray.TMax=RT_CAUSTIC_LOCAL_TOP+RT_CAUSTIC_LOCAL_BOTTOM;bool lit=false;
        for(uint slice=0;slice<RT_CAUSTIC_SLICES && !lit;++slice){
            // Part B's step review, L2: a slice met but unreadable (CausticWaterAt false with its t set) passed over, the search going on under it
            if(!CausticWaterAt(ray,water)){if(!(water.t>0))return;ray.TMin=water.t+frame.offset.x;continue;}
            w=ray.Origin+ray.Direction*water.t;float3 up;
            lit=CausticWaterUp(water,up) && CausticLocalLight(w,up,id.xy,k,toward);
            ray.TMin=water.t+frame.offset.x;}
        if(!lit)return;
        RWStructuredBuffer<float> surface=ResourceDescriptorHeap[frame.caustic_local.x];surface[CausticPhotonSurface(k,index)]=w.y;}   // the splat's copy for a kept landing (the design review's M2)
    float3 rippled,flat;if(!CausticWaterNormal(water,toward,h,rippled,flat))return;
    RWStructuredBuffer<uint> nearest=ResourceDescriptorHeap[frame.caustics.y];
    [unroll]for(uint kind=0;kind<2;++kind){const float3 normal=kind?flat:rippled;if(!any(normal!=0))continue;
        const float3 l=refract(-toward,normal,1/PATH_WATER_IOR);if(!any(l!=0))continue;
        RayDesc down;down.Origin=w+l*frame.offset.x;down.Direction=l;down.TMin=0;down.TMax=RT_CAUSTIC_DEPTH;
        float t;float3 g;if(!CausticLand(down,t,g))continue;
        const float3 d=down.Origin+l*t-frame.position.xyz;const float2 f=CausticLocal(CausticDq(d,a),k);
        if(!all(f>=1) || !all(f<float(n)-1))continue;   // its splat's four texels inside the level
        // I-0149 T8s (its design review's M2: the sun counted twice, the bed taking the whole sun while the surface now reflects F of it): with the surface on, the drawn landing carries the entry loss 1 - F at its
        // rippled normal toward the light (the sun's or the local light's way: `toward`), the flat one 1; the weight rides in the low eight bits of the landing's tolerance (255 = 1; the tolerance
        // keeps its sign and 15 of its 23 mantissa bits, a relative 3e-5: the read's thresholds are unchanged), CausticSplatWeight's mirror below. The surface off writes the tolerance whole.
        const float s=CausticS(d,a);float tolerance=CausticTolerance(g,h,a);
        if(frame.water_surface.w&RT_WATER_SURFACE_ON){const float entry=kind?1:1-PathWaterFresnel(dot(rippled,toward));tolerance=asfloat((asuint(tolerance)&~255u)|uint(round(saturate(entry)*255)));}
        landings[CausticLanding(k,index,kind)]=float4(f,s,tolerance);
        InterlockedMax(nearest[CausticIndex(int2(f),k)],CausticOrder(s));}}
// A landing's bilinear splat in fixed point (rt_scene.h's RtCausticSplat, its mirror): the texels floor(f - 0.5) + {0, 1}², the weights
// floored in the order (0,0), (1,0), (0,1), the fourth the remainder: RT_CAUSTIC_UNIT in all (the flux kept; the second design review's L1).
uint4 CausticSplat(float2 f){const float2 t=f-0.5-floor(f-0.5);const float u=float(RT_CAUSTIC_UNIT);
    const uint a=uint(floor(u*(1-t.x)*(1-t.y))),b=uint(floor(u*t.x*(1-t.y))),c=uint(floor(u*(1-t.x)*t.y));
    return uint4(a,b,c,RT_CAUSTIC_UNIT-min(a+b+c,RT_CAUSTIC_UNIT));}
// I-0149 T8b step 3: the splat of level k's landings (caustic_grid.z's bit 8), one thread a photon: each landing within its tolerance of its
// texel's nearest (the second design review's M2: one surface's flux a texel, the nearest to the sun) added into the counts of its kind.
[RootSignature(ReflectRoot)]
[numthreads(8,8,1)]
void path_caustics_splat(uint3 id:SV_DispatchThreadID){
    const uint n=frame.caustic_grid.x;if(!n || any(id.xy>=n))return;
    RWStructuredBuffer<float4> landings=ResourceDescriptorHeap[frame.caustics.w];RWStructuredBuffer<uint> nearest=ResourceDescriptorHeap[frame.caustics.y];
    RWStructuredBuffer<uint> counts=ResourceDescriptorHeap[frame.caustics.x];
    const uint k=frame.caustic_grid.z&255u,index=id.y*n+id.x;
    [unroll]for(uint kind=0;kind<2;++kind){float4 a=landings[CausticLanding(k,index,kind)];if(!(a.w>=0))continue;
        // T8s (path_caustics writes it): with the surface on the tolerance's low eight bits hold the landing's weight (255 = 1) and are cleared before the tolerance is compared
        float entry=1;if(frame.water_surface.w&RT_WATER_SURFACE_ON){const uint bits=asuint(a.w);entry=float(bits&255u)/255.0;a.w=asfloat(bits&~255u);}
        const uint at=CausticIndex(int2(a.xy),k),top=nearest[at];if(!top || !(CausticOrderValue(top)-a.z<=a.w))continue;
        // T8b step 4 Part B (its design review's M2): the local family's texel keeps the water height of its nearest landing's photon
        if(k>=RT_CAUSTIC_LEVELS && top==CausticOrder(a.z)){RWStructuredBuffer<float> surface=ResourceDescriptorHeap[frame.caustic_local.x];surface[CausticSurfaceIndex(at)]=surface[CausticPhotonSurface(k,index)];}
        const uint4 weights=CausticSplat(a.xy);const int2 j=int2(floor(a.xy-0.5));
        [unroll]for(uint q=0;q<4;++q){const uint wq=entry<1?uint(round(float(weights[q])*entry)):weights[q];if(wq)InterlockedAdd(counts[2*CausticIndex(j+int2(q&1u,q>>1),k)+kind],wq);}}}
// I-0149 T8b step 3: the maps' resolve, one thread a slot of each level (id.z): this frame's two counts into the slot's history (an
// exponential mean, weight caustic_shape.w) when its key is the slot's world texel now (else the history starts afresh: a slot that wrapped
// as the maps moved, or a new reference level), its s this frame's nearest landing (else the history's, or none: NaN, never read), the counts and the nearest cleared;
// with caustic_shape.w negative every word cleared. The optimisation pass: the slot's 8 × 8 tile (its group) stamped (caustic_local.w) when
// its new flat flux is at or over the read's floor less a thousandth (CausticTile; the stamp raised by InterlockedMax: no word to clear first).
[RootSignature(ReflectRoot)]
[numthreads(8,8,1)]
void path_caustics_resolve(uint3 id:SV_DispatchThreadID){
    const uint n=frame.caustic_grid.x;if(!n || any(id.xy>=n) || id.z>=RT_CAUSTIC_FAMILIES*RT_CAUSTIC_LEVELS || id.z%RT_CAUSTIC_LEVELS>=min(frame.caustic_grid.y,RT_CAUSTIC_LEVELS))return;   // both families (Part B; its step review's L1)
    RWStructuredBuffer<uint> counts=ResourceDescriptorHeap[frame.caustics.x];RWStructuredBuffer<uint> nearest=ResourceDescriptorHeap[frame.caustics.y];
    RWStructuredBuffer<uint4> history=ResourceDescriptorHeap[frame.caustics.z];
    const uint at=(id.z*n+id.y)*n+id.x;
    RWStructuredBuffer<uint> tiles=ResourceDescriptorHeap[frame.caustic_local.y];const uint tile=CausticTile(int2(id.xy),id.z);   // id.xy a slot (CausticSlotOf its own)
    // T8r: the slot (0, 0) of each level clears its level's box words, both sets on a clear, the next frame's set otherwise (CausticBox)
    const uint set=frame.caustic_local.w&1u;
    if(frame.caustic_shape.w<0){counts[2*at]=0;counts[2*at+1]=0;nearest[at]=0;history[at]=0;tiles[tile]=0;
        if(all(id.xy==0)){[unroll]for(uint q=0;q<4;++q){tiles[CausticBox(0,id.z)+q]=0;tiles[CausticBox(1,id.z)+q]=0;}}
        return;}
    if(all(id.xy==0)){[unroll]for(uint q=0;q<4;++q)tiles[CausticBox(set^1u,id.z)+q]=0;}
    // T8r's optimisation pass: every word written only when its value changes (a zero over a zero, a history unchanged: no store), the
    // values themselves those of every word written (the same history, counts and nearest after the resolve); most slots of the eight
    // levels hold no flux and keep their key from frame to frame, so most of the resolve's stores are left out.
    const uint2 cw=uint2(counts[2*at],counts[2*at+1]);const float2 c=float2(cw);if(any(cw!=0)){counts[2*at]=0;counts[2*at+1]=0;}
    const uint top=nearest[at];if(top)nearest[at]=0;
    const int2 o=CausticOrigin(id.z);const int2 j=int2(CausticSlotOf(int(id.x)-o.x),CausticSlotOf(int(id.y)-o.y));
    const uint key=CausticKey(j,id.z);const uint4 old=history[at];const bool same=old.w==key;
    const float2 r=same?lerp(c,asfloat(old.xy),frame.caustic_shape.w):c;
    const uint s=top?asuint(CausticOrderValue(top)):same?old.z:0x7FC00000u;
    const uint4 next=uint4(asuint(r),s,key);if(any(next!=old))history[at]=next;
    // CausticReadLevels' `least`, less a thousandth (the step review's M1: the read's mean of taps all under it can round up to it)
    const bool floor_met=r.y>=0.999*float(max(frame.caustic_grid.z>>24,1u))*float(RT_CAUSTIC_UNIT)/4;
    if(WaveActiveAnyTrue(floor_met)){
        // T8r: the level's box (CausticBox) over the wave's slots at the floor, j their local texels
        const int2 lo=WaveActiveMin(floor_met?j:int2(n,n)),hi=WaveActiveMax(floor_met?j:int2(-1,-1));
        if(WaveIsFirstLane()){InterlockedMax(tiles[tile],frame.caustic_local.w);const uint b=CausticBox(set,id.z);
            InterlockedMax(tiles[b],uint(hi.x+1));InterlockedMax(tiles[b+1],uint(hi.y+1));InterlockedMax(tiles[b+2],n-uint(lo.x));InterlockedMax(tiles[b+3],n-uint(lo.y));}}}
#endif
// --- I-0149 T4b, the glass's reflection (DESIGN §5.1 item 2 as its review amended it: H1, M3, M4) ------------------------------------
// On the integrator's frames DS3's glass programmes (the TrIbl family at blend 2) read t44 g_RLRTexture, DS3's screen-space reflection, as
// ibl × (1 − rlr.a) + rlr.rgb × spec; path_glass writes that target at the forward block's start: at each pixel whose eye ray meets a glass
// slice (RT_RECORD_DIELECTRIC) before the opaque depth (frame.depth, the main depth: no forward row drawn yet), rgb the light the nearest
// one reflects toward the eye (one GGX sample of its lobe, the review's M3: rough glass stays rough), fogged along the reflected leg as the
// pixel paths' specular is, a = 1 (the programme's own spec weighs it, the cube's share 0); (0, 0, 0, 0) elsewhere, SYSTEX_ZERO's value.
// The nearest layer only (M4: stacked glass shares it). The glass programme fogs its own output from the eye.
#define PATH_LAYER_GLASS 3u    // path_glass's salts: the path index 3 in bits 28-29 (the pixel's paths 0 and 1, path_water's 2)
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
