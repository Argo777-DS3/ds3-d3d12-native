# I-0144 result, part: 12.1 suite 12 (the lava's look)

One part of [I-0144's RESULT](RESULT.md) (the index), lane A, branch `claude/a-i144-lava12` from `main` `fdf4048cb`.

The brief (the coordinator, 2026-12-07, ROADMAP 12.1 A): Thomas's « Non c'est mieux comme l'original » (2026-12-07 19:38 Paris) on
[RESULT-13](RESULT-13-12.1-suite-11.md)'s lava (`82a`: natively darker, redder, black patches, ring bubbles, the character less warmly
lit): the original's look back, an even bright orange, by its cause, not a patch; no crust option. The lava's native material and
emissive against `82a`'s witness on a shared clock; the arms emission x4 and the free lights cut; the G-buffer pictures; the crystals
if time allows.

## The lava's ray material (commits `c74f89d5b`, `0c2f05628`, `572af7dc4`)

OBSERVED (the census's `asm/`, `evidence/I-0144/artifacts/s12-lava/vpo/`): the lava is `FlowmapVertexOffset_em`
(`M[FlowVertexOffset]_em.mtd`), pieces `m38_00_00_00_001580` and `001581`. Its `_Gbuf.ppo` scrolls UV0 by `_snp_0_float2_2_0`/`_2_1`,
reads a flow map (t3, row 4), and samples each of its four textures at two UVs along the flow, lerped by the phase: albedo t1 (row 6,
raw), F0 t6 (row 1), bump t4 (row 3, the gloss its .z raw), emission t5 (row 2) x `_snp_0_float_7_0` x TEXCOORD2.rgb (the vertex
programme's `mov o5, v5`). Until this suite the rays had no record for it: its hits were RT_MET_UNREAD (no light, D-0197), so the
lava neither lit nor was seen lit by any ray.

The code: `RtRecordFlow` (rt_scene.h, bit 16777216), its record and extension (the flow map, the speed, strength and scroll, TEXCOORD2's
element) encoded by rt_scene.cpp whole or not at all; `12_scene_collect.inc`'s `flow_body` takes the shape by name and by registers
(refusal bits 1 to 128 in its comment) and resolves its five textures, a stand-in among them leaving the set pending;
`rt_material.hlsli` samples each role at the two flow UVs and multiplies the emission by TEXCOORD2. The witness `native_rt_flow_shape`
(rt-view.flag) keys and prints the parameters, whether the material was taken, the vertex programme's seven wave words and TEXCOORD1's
format. The unit tests `Flow` (nine slices: the whole shape and each refusal) and `FlowTraced` (two instances traced on the hardware
device, the probe returning the hit's emission). The vertex programme's displacement along the normal (TEXCOORD1) is not in the
rays' mesh; its bound, from the `_Gbuf.vpo`: |TEXCOORD1.y x float3_0_1| x (|float2_1_1| + |float2_0_1|).

### A defect found on the way: the unrolled texel loop failed `FlowTraced`'s emission check (commit `ee38416da`)

OBSERVED (builds `s12h` to `s12o`, `FlowTraced` through `rt_probe.hlsl`, the RTX 4070 Ti Super): inside `RtMaterialAt`, the
`[unroll]` loop over the four texture roles left the emissive role's texel at 0, where the same `RtSampleCone` call with the loop's
own arguments outside the loop read 1, and the same loop under `[loop]` read 1. Those builds' test copied its textures at 256-byte
offsets (out of D3D12's 512-byte placement alignment, the third step review's M1), so their « 0 » is not a valid observation. With
the copies at 512 and an emissive texel not white, `build-s12r` (`[unroll]`) fails the emission's check and `build-s12s` (`[loop]`)
passes; the value the unrolled loop read there is not recorded. The cause in the compiler or the driver not found. The loop is now
`[loop]` (with its comment); its cost against the unrolled loop and its effect on the game's other emissive surfaces were then
read at Firelink alone (part `loopab`, below: no difference there), not elsewhere. Whether play's hits read their textured emission wrong before this commit is not shown.

### Its step reviews

1. Fresh Opus, high, `5a2834484~2..c74f89d5b`. M1: the vertex displacement not bounded: answered by the witness's wave words
   (`0c2f05628`), then keyed and its format logged (`572af7dc4`). M2: no ray traced through the lava with its emission: answered by
   `FlowTraced` (`0c2f05628`). L1: two refusals untested: added to `Flow`. L2 (a control view at time 0) and L3 (a sibling family,
   a duplicate lookup): left, the lava's shape is taken by its name and its registers alone, and the control view compares GB0 to
   GB4 (the flow's emission is GB5's).
2. Fresh Opus, high, `c74f89d5b..0c2f05628`. M1: the wave words not in the witness's key: fixed (`572af7dc4`). M2: TEXCOORD1's format
   and the bound's formula: fixed (`572af7dc4`: `lift_format`, the comment; TEXCOORD1's largest .y over the vertices not read, its
   format UNORM8 bounding it by 1, below). L1 (the wave words read through the pixel programme's reflection, not checked as used by
   the vertex programme; an animated material would show its authored words): left, a witness's reading, no material decision
   depends on it. L2 (the words read before the `fresh` test): now needed by the key (M1). L3 (texture copy offsets under 512 bytes):
   fixed in `FlowTraced` (`ee38416da`), in Rock's and Materials' too (the third review's answers' commit).
3. Fresh Opus, high, `0c2f05628..572af7dc4` (the loop and the witness): one High, four Medium, three Low. H1 (`FlowTraced`'s
   emissive texel white, as a role left at its default 1): fixed, the texel (0xC0, 0x80, 0x40) / 255 and the expectation from its
   blue (TEXCOORD2's red and green stay 0: only the blue channel tells, said in the test's comment). M1 (the `[unroll]` finding
   recorded with copies at 256-byte offsets, out of D3D12's placement alignment): settled, `build-s12r` (`[unroll]`, the copies at
   512, the texel above) fails the emission's check, `build-s12s` (`[loop]`, the same test) passes; the comment says so. M2 (the
   loop's cost and pictures for every material not measured): left, the comment says so; the defect it removes was a wrong emission
   for every textured emissive hit (INFERRED from the probe, not shown in play), and a cost reading waits for a measuring run. M3 (the
   key without `why`, `row` and TEXCOORD2's format): fixed. M4 (the bound without the instance's scale): fixed in the comment, the
   scale not logged. L1 (an unconditional sentence on the bound): fixed. L2 (unread parameters printed as 0): fixed, `null`. L3 (the
   comment's wording): rewritten.
4. Fresh Opus, high, `572af7dc4..e9dd37ea5` (the third review's answers): no High, two Medium, four Low. M1 (the bound claimed from
   the witness alone, the instance's scale not logged; RESULT-14's 0.12 units without it): fixed in the comment and above. M2 (the
   same unrolled bindless form in `RtForwardBlendMaskAt`, its fourth role the mask, untested): that loop not unrolled either (undone in review 6), with a
   comment (the three-role loops' first answer, « Rock's traced test reads them right », was false: review 5's M1). L1 (TEXCOORD2's DXGI format not logged): logged
   (`tint_format`) and keyed. L2 (8 rows over all families, the wording « by family »): 16 rows, the wording fixed. L3 (the cause
   placed in the compiler or the driver; `s12r`'s tree not kept): the comment says « not found, our code not excluded »;
   `s12-lava/s12r-unroll.patch` keeps that tree. L4 (`lava84`'s comment: the emission x4 premise from `main`'s build, no same-build
   default, « every » local light): rewritten, a default arm `84a` added, « the five named families ».
5. Fresh Opus, high, `e9dd37ea5..a9ff4cde4`: no High, three Medium, two Low. M1 (the three-role loops kept unrolled on a false
   claim: no traced test enters them): first made loops (`0f0c55459`), then unrolled again (review 6). M2 (RtForwardBlendMaskAt's change without a measure or a
   test): see review 6, the change undone. M3 (`lava84`'s comment
   silent on the effects' own lights, which no flag cuts): fixed. L1 (« the condition written otherwise changed nothing » without
   its build): dropped. L2 (the bound's figure without the normal's length): fixed above.
6. Fresh Opus, high, `a9ff4cde4..0f0c55459`: no High, one Medium, three Low. M1 (three production loops changed form with no
   capture, test or cost reading; « the departure is the faulty form's » unshown): answered by going back, only the observed loop
   (RtMaterialAt's texel loop) stays not unrolled; RtForwardBlendMaskAt's and the three-role loops are unrolled again as before
   this suite (review 4's M2 and review 5's M1 are thus answered by the lead below, not by a change). L1 (a heading glued to a list
   item): fixed. L2 (a sentence the code comment dropped still here): dropped here too. L3 (« the same form »): the sentence gone.
7. Fresh Opus, high, `0f0c55459..8264cd0d5`: criteria 1 to 5 held (one loop's attribute differs from `main`, RtMaterialAt's
   texel loop, the one FlowTraced reaches; the others as on `main`; no body changed; the comment's claims and RESULT-14's loop set
   consistent); no High, one Medium, three Low. M1 (the `[loop]` texel loop in production without a capture of its effect on the
   game's emissive surfaces away from the lava, nor its cost): answered by part `loopab` of the run `i144-lv7` at one view (no cost
   and no picture difference at Firelink, below; other views not read). L1 (the heading and the « every hit read 0 » inference resting on the 256-byte builds):
   fixed (the heading, the paragraph). L2 (an unwrapped line): fixed. L3 (« s12r against s12s » without which was unrolled):
   fixed in the comment.

## The run `i144-lv5` (parts `lava83` and `lava83fix`)

Announced in the thread (20:37 for 20:43 to 21:05 Paris), the PC lent by the coordinator (« RUN lv5 à toi », 20:33). `lava83` on
`main`'s build, `lava83fix` on `build-s12q` (`572af7dc4`'s code); 20:45 to 21:03 Paris, five launches at `82a`'s point (turn
`1,250,3,200`, held 60 s), each teleport applied at its point, every save restored by hash, no fault, exit 0
(`evidence/I-0144/artifacts/s12-lava/run-lv5-*.log`). Not a measure. The arms' shots are not on the game's clock (the original arm
keeps none): two arms' shots of one name are not one moment of the lava's animation (D-0299), so the spreads are read, not pairs.

OBSERVED, the shots (`Read-I144Lava.py`, `s12-lava/lv5-regions.tsv`, sRGB 0 to 255, three shots each):

| arm | lava region | stone | hair | lava-orange share |
|---|---|---|---|---|
| `83a-orig` (the original) | 224 to 227, 101 to 104, 63 to 65 | 31 to 32 | 68 to 80, 38 to 43 | 0.366 to 0.372 |
| `83a-gb` (`main`) | 151 to 153, 43 to 45, 21 to 22 | 21 to 22 | 39 to 46 | 0.192 to 0.197 |
| `83a-free` (the free lights cut) | 159 to 163, 48 to 53, 24 to 26 | 22 | 42 to 49 | 0.198 to 0.205 |
| `83a-emis4` (the hits' emission x4) | 146 to 153, 40 to 46, 20 to 22 | 22 | 45 to 51 | 0.197 to 0.202 |
| `83a-fix` (the ray material) | 152 to 159, 43 to 53, 22 to 26 | 22 | 38 to 43 | 0.198 to 0.203 |

OBSERVED, the witness (`s12-lava/lv5-flow-witness.jsonl`): one row, `FlowmapVertexOffset_em`, caught, the material taken (why 0),
speed -0.1, strength 0.75, emission 0.95, scroll 0.04 and 0.04, TEXCOORD2's format 1, wave words 1.15, 0.7, 0.4, 0.5, 0.4, 0.1, 0.5,
TEXCOORD1 DXGI format 28 (R8G8B8A8_UNORM: TEXCOORD1.y within [0, 1], the displacement at most 0.1 x 1.2 = 0.12 units times |M n|,
the instance's scale times the normal's length (about 1 for a unit normal), which the witness does not log).

OBSERVED, the G-buffer (`Read-I144LavaGb.py`, `s12-lava/lv5-gbuffer.tsv`, the lava in view from world frame 5700; the lava region,
`83a-gb` frame 6600 and `83a-fix` frame 7200 alike within the frames' spread): GB2 (albedo) 0.64, 0.23, 0.077; GB4 (the baked ambient)
0; GB5 (the emissive) 0.055 to 0.060, 0.005 to 0.006, 0; the lit HDR 0.10 to 0.11, 0.011 to 0.012, 0.0003; the glow's source 0.71 to
0.77, 0.064 to 0.076, 0. The black patches are where GB5 is near 0 (`world-6600.rgba.png` of `83a-gb`); the original's same places are
orange (`lv5-orig-vs-fix.jpg`).

INFERRED: neither the rays' view of the lava (its material, its emission x4) nor the free lights moves the lava on screen or the
hair beyond the arms' spread; the native lava is its own emission (GB5) and little light on its albedo (HDR minus GB5 about 0.05 in
red, about 0.006 in green), where the original's patches show a lit albedo. The cause of the look is therefore in the light the
lava's albedo receives (or in a term of the original's composite the native lacks), not in its ray material. Part `lava84` (below)
asks which light.

## The run `i144-lv6` (part `lava84`): which light the lava's albedo misses

Announced in the thread (21:55 for 22:00 to 22:20 Paris), the PC lent by the coordinator (« RUN lv6 à toi », 21:54 Paris). The first
launch (22:00, `run-lv6-lava84.log`) stayed on the game's network notice: its save never loaded (no `loaded=True`), the runner
threw (EXIT 99) after restoring the save by hash (ok); the thread was told and the series run again as `i144-lv6b`, 22:10 to 22:27
Paris (`run-lv6b-lava84.log`), on `build-s12u` (built 21:43 to 21:50 from the tree of `a9ff4cde4`), five launches at `82a`'s point
(turn `1,250,3,200`, held 60 s), each teleport applied at its point, every save restored by hash, no fault, exit 0. Not a measure;
no original arm (the arms are native against native, one build).

OBSERVED, the shots (`Read-I144Lava.py`, same regions, `s12-lava/lv6-regions.tsv`, sRGB 0 to 255, the three `after-1` shots each):

| arm | flags | lava region | stone | hair |
|---|---|---|---|---|
| `84a` (the default) | none | 146 to 150, 39 to 40, 20 | 21 to 27 | 41 to 46, 27 to 29, 24 to 25 |
| `84a-x4` | `rt-local-x4` | 151 to 157, 43 to 46, 22 to 23 | 21 to 22 | 43 to 51 |
| `84a-nocover` | `no-rt-cover-light` | 179 to 188, 62 to 67, 32 to 35 | 13, 5, 3 | 51 to 62, 23 to 27, 14 to 17 |
| `84a-nolocal` | the five `rt-no-light-*` families | 153 to 156, 44 to 46, 22 to 23 | 21 | 37 to 44 |
| `84a-emis16` | `rt-emissive-x16` | 159 to 164, 43 to 49, 23 to 25 | 26 | 37 to 43 |

OBSERVED, the G-buffer (`Read-I144LavaGb.py`, `s12-lava/lv6-gbuffer.tsv`; means over world frames 5700 to 7200, the lava in view;
`84a-x4`'s camera stood elsewhere until 6300, its means not comparable):

| arm | lava HDR | lava GB5 | stone HDR (left wall) | auto exposure (`log2_factor`, mean against the target 0.12) |
|---|---|---|---|---|
| `84a` | 0.098, 0.0105, 0.0003 | 0.0558, 0.0051, 0 | 0.0051, 0.0051, 0.0049 | 0, mean 0.147 |
| `84a-nocover` | 0.112, 0.0124, 0.0003 | 0.0556, 0.0051, 0 | 0.0002, 0.00004, 0.00003 | 1.28 to 1.30, mean 0.079 |
| `84a-nolocal` | 0.108, 0.0120, 0.0003 | 0.0555, 0.0051, 0 | 0.0051, 0.0051, 0.0049 | |
| `84a-emis16` | 0.126, 0.0123, 0.0003 | 0.0557, 0.0051, 0 | 0.0077, 0.0053, 0.0049 | 0, mean 0.168 |

At the lava, in every arm: GB2 (the albedo) 0.62 to 0.63, 0.22, 0.074 (an orange field: `world-6000-gb2.rgba8.png`, the look of the
original's lava), GB4 0, GB3 0.21 and GB1's first channel 0.002. OBSERVED, the pictures (`84a-nocover`'s `world-6000.rgba.png`): without
the cover the corridor and the character's back are black against the lava, the lava brighter and more orange than the default's
(the exposure 1.3 stops up).

OBSERVED (STATIC), DS3's composite (`evidence/I-0125/artifacts/dxbc/GXLightComposite_ppo.asm`, `GXLightCmbAlbedo_ppo.asm`,
`GXEnvMapRegion_ppo.asm`): the picture before fog is `g_IrradianceTexture` + `g_SpecularAccTexture` + `g_EmissiveAccTexture`, the
irradiance the diffuse light times GB2 (CmbAlbedo); the environment region pass draws one target from its cube `g_IBLTexture`
(its `g_envMapDiffuseColorScale` unused: no diffuse from the cubes in this pass).

INFERRED: the lights the arms cut or raise (the local lights x4 or cut, the hits' emission x16) move the lava and the wall by a few
units, the cover's fills by 0.005 on the wall; none brings the original's lit albedo. Through the rays the lava lights the wall
next to it by 0.0002 (the `nocover` arm; x16 adds 0.0026, i.e. about 0.00017 a unit), against its own GB5 of 0.056: in the
traced picture the lava is a dim red source. The original shows the albedo lit near full level (its lava region 224 to 227, 101 to
104, 63 to 65); the term that lights it there is not GB4 (0) and not a diffuse from the region cubes (the pass has none); which of
the original's diffuse sources (its light buffer's lights) or whether its specular from the region cube (the cube baked over a
lava-lit cave) makes the orange field is not read yet. Next: the original's baked cubes of m38 around the point (their level
against GB5) and the regions that hold the point.

OBSERVED (a Sonnet worker, read-only, the game's files; `evidence/I-0144/artifacts/s12-lava/gilm/`, its scripts in `suite-12/`):
m38's eighteen cubes `m38_00_GILM0100` to `0703` are in `map/m38/m38_envmap.tpf.dcx` (BC6H, 128 x 128, 7 mips; decoded by a port
of bcdec's BC6H, face 0 matched Pillow's within 1/255). The MSB's `Env_Box702` (ID 16, GILM0702) holds the point if its box rises
from its position, `Env_Point702` 27 m away. GILM0702's texels are dim and bluish: the face means 0.001 to 0.009, its lower
hemisphere 0.0049, 0.0066, 0.0072, its brightest texel 0.07, 0.12, 0.12; m38's Env Map rows scale the cubes by 0.5 to 1.2 (row 16:
1). The view's light set keys natively are (138000000, 0) and (138000000, 100); m38_00_0000's LightSet 0 has no hemisphere (0),
LightSet 100 the hemisphere up 0.5 grey at 0.22, down 0.5 grey at 1 (`gparam_lightset_env_rows.tsv`).

INFERRED: the region pass's specular from GILM0702 is dim and blue, so it does not make the original's orange field; the lava's
programme writes GB4 = its SH ambient x (1 - F0) (the asm read in this suite), and if its key is one of the view's two sets that
ambient is grey and small in the original too (the key of the lava's instance not read). Neither baked term found so far lights
the lava's albedo near full. Next read: the point lights of m38's BTL near the point and the lava's surface height under them
(DS3's point lights cast no shadow in the original's light buffer; natively every local light casts, D-0318).

## The run `i144-lv7` (parts `lava85` and `loopab`), 2026-12-07 23:10 to 23:26

Part `lava85` (`build-s12w`, the turn and hold of `lava84`; `Read-I144Lava.py`, sRGB 0 to 255, the three hold shots' range):

| Arm | Lava (r, g, b) | Stone | Hair (r, g) |
|---|---|---|---|
| `85a-orig` (the original) | 226 to 228, 103.5 to 104.8, 64 to 65 | 31.5 to 31.8 | 69.6 to 71.8, 38.8 to 39.7 |
| `85a` (the default) | 157.7 to 159.9, 47.8 to 49.2, 23.5 to 24.5 | 22 | 44 to 48.6 |
| `85a-noall` (`no-rt-local-all`) | 150 to 160.5, 42 to 51, 21 to 25 | 22 | 40 to 45 |

OBSERVED: the local lights' casters given back to the original's (`noall`) leave the lava, the stone and the hair where the default
has them; the surfaces D-0318 made casters do not hide the lava's light.

OBSERVED (`85a`'s `world-6000`, `Read-I144LavaGb.py`): GB4 is 0 at the lava and at the stone; over the frame it is non-zero on
13 % of the pixels, all of them on the character (red, its mean 0.0002 at the hair), against 32 % of the pixels at Firelink's
`wc1` to `wc7` (p99 0.012 to 0.020). GB2 at the lava is the original's lava picture (the fine orange crust); GB5, the emission, is
the streaked red field with the dark patches the native shows. The view's Dominant Light rows are the built-in ones (keys
(138000000, 0) twice, colour scale 1, the pass row scale 1); the area's one bound light file is `m38_00_0000`. The lava's part
`m001581_9000` has the MSB LightID 0: its key's set 0 has no hemisphere in `m38_00_0000` (0) and in `m38_00_0100`, a grey one up
x 7.4 and down x 6.3 in `m38_00_0002` (`gparam_lightset_env_rows.tsv`).

INFERRED, to check: the original lights the lava's albedo near full with its key's instance SH (GB4 = SH x (1 - F0)), which
natively is 0; whether the original's rows for that key are not 0 (another file bound, or rows the native does not give) is what
part `lava86` reads (light-observe.flag on both sides).

Part `loopab` (Firelink, `rt-gpu-measure`, `measure` and `debug_layer_disabled` true in both baselines; `main`'s launcher build,
the texel loop as before this suite, against `build-s12w`, the texel loop not unrolled): the frame 18.48 to 18.75 ms against 18.49
to 18.93 ms over the eleven windows, `rt_reflect` 11.81 to 12.06 against 11.84 to 12.27 ms, the other zones within 0.03 ms; the
world pictures of the same serials, 3000 to 4800 (2700 is the fade-in), differ by a mean of 0.62 to 0.87 / 255 (p99 6 to 10, the frame's noise), the means of the
channels by at most 0.25. OBSERVED at this one Firelink view: no cost and no picture difference; other views and materials not read
(the final review's L1); the seventh step review's M1 is answered at this view.

## The run `i144-lv8` (part `lava86`), 2026-12-07 23:44 to 23:50: the lava's key

light-observe.flag on both sides at `lava85`'s turn and hold (`build-s12w`); each model's light key and its key a's instance SH
rows, the original's engine's (`reference_model_light_key`, 503 rows) against the native's (`native_model_light_key`, 464 rows).

| Key a | Original's rows (band 0 a channel) | Native's |
|---|---|---|
| (138000000, 0), most map pieces and the character | 0 | 0 |
| (138000000, 100) | 0.1527, band 1's y -0.0973 | the same |
| (-1, -1) | 0, strength 0 | the same |
| (138000000, -1), the lava `m38_00_00_00_001581` alone | **0.25**, strength 1 | **0**, strength 1 |

OBSERVED: the one key whose rows differ is the lava's, a key with no gparam id. The original's Reference run `i141-t32lk-orig`
(I-0141 tranche 32) has the same rows, 0.25, at {132000000, -1}: the original's registered node of such a key holds the class's
default values, whose rows by 1495F0 (READ, its form: band 0 = c x (up^2 x up.w + down^2 x down.w); c = 0.5 from set 100's rows, not read) are those of a hemisphere 0.5 grey at
1 up and down. Natively such a key took default.gparam's {1, 0} set (I-0113 gap 2's rule), whose hemisphere is 0: the lava's
GB4 0, its albedo unlit.

INFERRED: with 0.25, the lava's GB4 is about 0.25 x (1 - F0) and its albedo (linear about 0.35, 0.04, 0.007) lit by it is of the
order of its emission (GB5 0.054): the original's orange crust over the native's red field. The fix (commit `136aa1328`): such a
key without an act's override takes the rows of 1495F0 over the engine's own record for the key (32A80's), the strength the
engine's as before. Its run, part `lava87` (the lava with the fix's build; Firelink's start on both sides for the other {area, -1}
keys, the Handmaid's chair's among them, D-0161).

### Its step reviews

8. Fresh Opus, high, `73fb97134..136aa1328`: one High, two Medium, four Low. H1 (the Handmaid's chair, I-0113 gap 2, VALIDATED:
   the header said its rows matched through the key): the i113-chair2 journals show the chair `o404854` animation-owned with a
   probe record (`owned` 1), its key a's rows 0 natively and 0.25 in the original, its written rows equal on both sides; the header
   rewritten (`584c8f422`); the witness rerun is due (below). M1 (the premise as fact): marked INFERRED. M2 (an act's node read and
   cached after its override ended): fixed, the built-in record (+0x700) always. L1 (a dead test): simplified. L2 (a stale
   comment): fixed. L3 (the decals' path reads 32A80's +0x290 directly): left, a lead (below). L4: moot with M2's fix.
9. Fresh Opus, high, `73fb97134..584c8f422`: criteria 1 to 4 held; one Medium, three Low. M1 (VALIDATED code changed, the witness
   not rerun, D-0314): open, the witness in the next run. L1 to L3 (the chair's rows and the SH block's route, the stale comments,
   the default record's rows already read by OPTIMISATION-REVIEW 1.4, 32A80's {1, 0} fallback): fixed in the comments (`6f38eaa40`).

## The run `i144-lv9` (part `lava87`, `build-s12x`), 2026-12-08 00:06 to 00:15

OBSERVED: with the fix the lava's key a rows are the original's, [0, 0, 0, 0.25] a channel (`native_model_light_key`), and the lava
is unchanged: its regions 152.8 to 160.9, 43.9 to 50.2, 21.7 to 24.9 (`85a`'s 157.7 to 159.9, 47.8 to 49.2, 23.5 to 24.5), its GB4
0. The lava's instance rows as written are 0 on both sides: `m38_00_00_00_001581` is animation-owned (`owned` 1) with rows 0 in the
original's `reference_instance_rows` (`86a-orig`) and in the native's `native_instance_rows`, as every m38 map piece logged there
(61 models in the original, all owned, rows 0). So the key's rows do not reach the lava, in the original either: **the lead of
`i144-lv8` is refuted for the lava**; the fix stays a parity of the key's rows (the SH block's route and the draws without an
owning animation), its picture effect not seen yet. At Firelink's start (`87f-orig`, `87f`) no {area, -1} key is drawn; in
`i113-chair2` every {140000000, -1} object with written rows is owned, equal on both sides.

OBSERVED (STATIC, the `_Gbuf.ppo` in `evidence/I-0119/artifacts/census/asm/`; the FLVER, `vpo/REPORT.md`): GB5 = the emission's
two flow samples x `_snp_0_float_7_0` x TEXCOORD2.rgb, TEXCOORD2 a grey a vertex (`m001581`: 0 to 239 / 255, mean 47); GB4 =
max(aSh . (n, 1), 0) x (1 - F0). The native's emission field (streaks along the triangles, dark patches) is the shape such a
vertex mask gives; that the original's lava looks even therefore comes from another term (the effects drawn over it, its light
buffer or its post chain): part `lava88` takes the effects out on each side.

## The run `i144-lv10` (part `lava88`, `build-s12y`), 2026-12-08 00:23 to 00:31

Part `lava88` (`Read-I144Lava.py`, the last hold shot `after-1-3`, sRGB 0 to 255; the arms with effects from `i144-lv8`):

| Arm | Lava (r, g, b) | Stone | Hair (r, g) | Orange share |
|---|---|---|---|---|
| `86a-orig` (the original) | 226.6, 103.3, 64.5 | 31.6 | 69.6, 38.9 | 0.366 |
| `88a-orig-noffx` (`reference-no-ffx-draw`) | 224.0, 99.0, 63.3 | 31.0 | 65.0, 37.2 | 0.370 |
| `86a` (the native) | 155.1, 45.9, 22.6 | 22.2 | 50.7, 30.1 | 0.201 |
| `88a-noffx` (`no-ffx-draw`) | 135.4, 32.3, 16.3 | 20.8 | 34.7, 25.5 | 0.174 |

OBSERVED: without its effect draws the original keeps its even orange lava (`s12-lava/lv10-orig-vs-native-noffx.jpg`: the lit crust with its
cracks, the bright flow streaks over it); the native without its own loses a little and shows the emission's streaks on black. The
effect draws are not the term (the effects' own lights stay on in both: no flag cuts them). `88a-noffx` logged two
`graph_barrier_mismatch` rows at serial 5180 (the depth's state at `velocity_resolve` and `taa`, expected 224), which no other native
run of this suite shows: the test flag's own, the chain stopped after the part's last run.

OBSERVED (STATIC, GhidraMCP, `BuildVSModelParams` 5B3D0): for the draw types 0, 3 and 4 the instance's rows (+0x80..+0xAF) are the
key pair's light-set rows (+0x290..+0x2BF, blended by +0x108) or, for an owning animation (+0x170 set), the block's rows q+0x130..+0x15F;
the lava's only logged draw is type 3, owned, rows 0 (`86a-orig`). So the original's lava has GB4 = 0 too, as `i144-lv9` read; the
`[A]` G-buffer programme differs from the plain one by the dither discard alone. The original's lava albedo is therefore lit by the
light buffer (the sets' lights or the local lights). m38_00_0000's sets 0 and 100 (the view's keys) hold no sun (its w 0) and bluish
fills of 0.08 and 1.0; the native's nearest local lights (`native_light_near`) include a free bank light of reach 20, strength 6,
colour (0.96, 0.45, 0.25) 29 m from the camera; every bank light here is of the free family (56, strength 76.5), which `84a-nolocal`
cut without moving the lava. The BTL dump (`s12-lava/lights/btl_lights.tsv`) measured its distances in the file's own frame (all
877 m and more from the world point), so it does not place them. Part `lava89` (the next run): the local lights unshadowed
(`rt-local-all-unshadowed`, DS3's point lights cast no shadow) and x4 at this hold.

VALIDATED-RERUN(I-0113 gap 2): `i144-lv10-chair`, `build-s12y`: chair YAVG 46.7, mark 39.1, band 30 to 50, PASS (the witness dropped
from the merge gate since D-0321; run for the ninth step review's M1, which this answers).

## The run `i144-lv11` (part `lava89`, `build-s12y`), 2026-12-08 00:44 to 00:47

The arm `89a-unshadowed` was refused by `Run-StartupTrace` before any launch: `rt-local-all-unshadowed` is a retired local-light
diagnostic (2026-11-29); the part keeps `89a-x4` alone. `89a-x4` (`rt-local-x4`, the last hold shot `after-1-3`): lava 155.5, 46.7,
22.9, stone 22.0, hair 42.0, 27.2, orange share 0.201, against `86a` 155.1, 45.9, 22.6 and 0.201. OBSERVED: the native's local lights
times four leave the lava unchanged, as `84a-nolocal` cutting them did; the native lava gets no light from them at this place.

## The lava's light: its key's default sun under the sun's casters (static reading, then the run `i144-lv12`)

OBSERVED (STATIC): `GXLightAcc_DDirLightShadowed1` picks each pixel's set as ftoi(GB3.w x 255) (18 rows a set) and multiplies the set's
light 0 (Col_0) by t32's z and by w x FC_ShadowColor + 1 - FC_ShadowColor (cb8[29]; the shadow colour black, so FC_ShadowColor 1 and
the factor the mask's w); the lava's `_Gbuf.ppo` writes GB3.w = envData / 255. Natively (`i144-lv8-smouldering-86a`, `world-6000`) the
lava's GB3.w is 0: entry 0, the key {138000000, -1}, whose set (`native_light_set`) is the class's default values, light 0 white of
strength 1 at (0.707, 0.707, 0); the view's other sets, (138000000, 0) and (138000000, 100), have light 0 at strength 0 (the stone's
GB3.w is 2/255). The mask's w is 0 at the lava and at the stone (the traced sun blocked in the cavern), its x 0.98, y and z 1.
`19FB20` takes the shadowed programme only on a frame whose mask layer runs (pass+0x710 = 3), else `DDirLight1` with the engine's
white texture. INFERRED: the original's crust is lit by that default white sun, which nothing shadows there; natively D-0316's rule
(every caster the view's or local rays meet casts the sun's shadow) makes the cavern its caster.

Part `lava90` (`build-s12y`, 2026-12-08 01:06 to 01:13, two launches, every save restored by hash, no fault; the last hold shot
`after-1-3`):

| Arm | Lava (r, g, b) | Stone | Hair (r, g) | Orange share |
|---|---|---|---|---|
| `86a-orig` (the original, `i144-lv8`) | 226.6, 103.3, 64.5 | 31.6 | 69.6, 38.9 | 0.366 |
| `90a` (the default) | 161.2, 50.7, 25.1 | 21.7 | 40.4, 26.7 | 0.197 |
| `90a-masked` (`rt-sun-masked`: the original's sun casters) | 227.9, 103.9, 64.6 | 30.2 | 82.6, 43.7 | 0.375 |

OBSERVED: with the original's sun casters the mask's w is 1 at the lava and at the stone (0 in `90a`), and the native lava is the
original's: the lit crust, its level and hue within 1.3 units a channel (`s12-lava/lv12-orig-default-masked.jpg`). The hair is
brighter than the original's (82.6 against 69.6); INFERRED, not measured: the lit lava's bounce in the traced GI, which the original has not. **The cause of
the dark lava is D-0316's added sun casters against the lava's default sun.** Asked of Thomas (2026-12-08 01:20): a view whose own sun
is off (strength 0 in its set) keeps the original's sun casters, as a cutscene's view since D-0330; D-0316 unchanged where the view
has a sun.

### The rule behind a test flag (commits `f61d9ff37`, `6f66d1130`, `d2d7e6fca`, `b99e1c843`, `9cd1716af` and the next) and its step reviews

Until Thomas answers, `rt-sun-off-masked.flag` (a bounded run): a view whose ShadowParam record names light sets (a LightSet or Blend
answer) all with light 0 off (SunLightOn false) takes the original's sun casters, as a cutscene's view since D-0330
(`NativeSunAllCastersAt`, `CollectNativeShadowState`'s `view_sun_off` from `ShadowSunDirection`'s own records); the share bit 32768
gives D-0316's rule back; rows `native_sun_off_casters` (the view's own answer), `native_sun_all_casters`'s `sun_off_in_effect`
(whether the walk's casters changed, since `7e2316a56`), `native_sun_casters`'s `sun_off_masked`. Part `lava91`: the lava under it, Firelink's start with and without it (D-0161).

Run `i144-lv13` (part `lava91`, `build-s12z3` = `d2d7e6fca`, 2026-12-08 01:42 to 01:51, three launches, every save restored by
hash, no fault). OBSERVED:

| Arm | Lava (r, g, b), `after-1-1` to `-3` | Stone | Rule's rows |
|---|---|---|---|
| `86a-orig` (the original, `i144-lv8`) | 226.6, 103.3, 64.5 (`after-1-3`) | 31.6 | |
| `90a-masked` (`i144-lv12`) | 227.9 to 230.7, 103.4 to 106.1, 64.5 to 65.7 | 29.9 to 30.2 | |
| `91a` (the lava, the rule) | 227.5 to 229.5, 102.2 to 103.5, 64.0 to 64.9 | 29.6 to 29.8 | {138000000, 0} Blend, `view_sun_off` true (`d2d7e6fca`'s field: the answer under the flag); the walk `on` false |

Firelink's start (`91f` without the flag, `91f-off` with it): the collect's row for {140000000, 0} says `view_sun_off` false, the
walks stay `on` true; the five hold shots differ by 1.2 to 1.3 on average (p99 9 to 10), the display pictures from frame 3000 on by
0.5 (p99 6 to 9), run-to-run noise. Frame 2700 is black in `91f` (the arrival's fade, all four bands under 0.4) and lit in `91f-off`:
the arrival's timing, not the rule. The rule gives the lava the original's light and leaves a lit view as it was (D-0161: one
sibling, Firelink, seen).

Caveats (the final review's M3, L3, L8): the original's arm keeps no game clock, so the lava's rows compare unpaired spreads (the
original's three shots 226.6 to 228.7 red, 103.3 to 105.9 green; `91a`'s 227.5 to 229.5, 102.2 to 103.5), not D-0299's pairs on one
game time; the stone's red alone is in the table: `91a`'s stone is (29.7, 23.7, 22.0) against the original's (31.6, 30.4, 30.0), a red
cast, INFERRED (not measured) to be the lit lava's bounce in the traced GI (as the hair's); the rule takes both ends of a ShadowParam blend dark, so entering a
sun-off area flips the casters when the blend completes (only static holds run).

10. Fresh Opus, high, `3634805e0..f61d9ff37`: one High, one Medium, four Low. H1 (the range's tip did not build: C4456, a buffer
    hiding `row`): fixed in `6f66d1130`. M1 (four statics not in `thread-affinity-allow.json`): the cache removed with L2, the three
    row statics listed (`d2d7e6fca`). L1 (the cache's staleness both ways, keyed without the bank) and L2 (the sets built twice): the
    answer now comes from the records `ShadowSunDirection` builds for the direction (`sets_dark`), no cache. L3 (a comment narrower
    than SunLightOn): fixed. L4 (the startup row without a refusal note, the live row without the rule): both added.
11. Fresh Opus, high, `6f66d1130..d2d7e6fca`: no High, one Medium, five Low. M1 (under the flag the PT integrator would leave a
    sun-off view's frames by its reason 2, a cutscene's, unmeasured): the flag refused beside `rt-path.flag`, the startup row's
    `sun_off_refused` says so (`b99e1c843`). L1 (comments left by the third state): updated. L2 (the startup row true where the rule
    changes nothing, under `rt-sun-masked.flag`): it reports the rule in effect. L3 (the row's key a hash, the source not keyed): an
    exact struct with the source. L4 (`sets_dark` untested): `glow_bank_test` checks the LightSet, same-set, two-set Blend and Angle
    answers. L5 (the keys read twice): one read.
12. Fresh Opus, high, `d2d7e6fca..b99e1c843`: no High, one Medium, four Low. M1 (`sets_dark` never seen true: the test's sets
    all lit, `dark` primed at the expected value once): `glow_bank_test` overrides {area, 0} through a light blend that zeroes light
    0's colour alpha (default holds no dark set), and checks a dark light set, the same dark set twice (both dark) and the two mixed
    blends (not dark); each check primes `dark` at the opposite value (`9cd1716af`). L1 (the rows true where the rule changes
    nothing): `native_sun_all_casters` carries `sun_off_in_effect` (its +4 state), the view's own answer staying in `view_sun_off`
    (its first form in `9cd1716af` read the share bit apart from the walk: the next review's M1, below). L2 (the allow list's
    wording): fixed. L3 (the direction compared in one case): every case compares it with a call that does not ask `sets_dark`. L4
    (this section behind its commit): updated.
13. Fresh Opus, high, `b99e1c843..9cd1716af`: no High, one Medium, four Low. M1 (`view_sun_off` folded the share bit at the collect,
    the walk read it again: one walk could take D-0316's casters in a sun-off view on a share toggle): `view_sun_off` is the view's
    own answer again, and `NativeSunAllCastersAt` gives the walk's casters and `sun_off_in_effect` from one load of the share bit;
    the collect's row keeps the answer alone. L1 (the two areas' sets not checked lit before the override): checked. L2 (records read
    after a failed build): zeroed, the checks under `if(built)`. L3 (comments with +4's old meaning): reworded. L4 (the row's answer
    gated): the comment states why it is the answer (true only on a LightSet or Blend return) (`7e2316a56`).
14. Fresh Opus, high, `9cd1716af..7e2316a56`: no High, no Medium, three Low, all wording: L1 (the latch's allow-list entry without
    +4), L2 (two comments naming `view_sun_off` as the live state), L3 (this section's rows, lv13's fields of `d2d7e6fca`): fixed in
    the next commit, comments and records only. The tip's rows are not yet seen in a run; its casters are `d2d7e6fca`'s (the review's
    criterion 1).

### Thomas's answer, and another way: the built-in sets' sun (commit `25171e39c`, `rt-sun-builtin.flag`)

Thomas (2026-12-08 03:05, told that the sun-off rule moves every view without a sun, not the lava alone): « Alors non, vaut mieux
trouver une autre voie ». The sun-off rule stays a test tool (`rt-sun-off-masked.flag`).

The other way, by the mechanism and not by the place: the lava's set is the engine's built-in light record (its key {138000000, -1}
has no area file's id, so the native banks leave it to the engine's lookup, whose built-in record holds the class's white light 0).
That light is no sun of the map's parameters; the original shadows it with its cascades, which its own sun casters draw. Under
`rt-sun-builtin.flag` (a bounded run's test tool until Thomas settles its scope): `CollectNativeLightBlocks` marks the sets whose
light record (both ends of a blend) is the built-in one (`NativeGparamRecords::BuiltInLight`: not resolved by the native rule and
not overridden by an act); the walk marks the engine's sun casters in the instances' ids (`kRtInstanceSunEngine`, bit 21: the
candidate's RtMaskSun from the engine's category before D-0316's rule, joined over duplicates); the sun pass reads each pixel's set
in GB3.w and, for a built-in set, traces against those casters alone (`RtSunEngineOnly`), every other pixel as D-0316. The lava's
GB1.z is 1 (`i144-lv11`'s `89a-x4`, `world-6000-gb1`), so the composite's GB1.z term (dropped under D-0316) does not move it.

OBSERVED (the run journals since I-0100, `native_model_light_key` rows with a key {area, -1}, light-observe.flag's runs only; not
the whole game): 18 models seen with such a key, all of which the rule would touch where D-0316's added casters shade them:
`o401380`, `o404854` (the Handmaid's chair, I-0113 gap 2), `o000200`, `o001120`, `o401172`, `m40_00_00_00_002050` (Firelink,
140000000); `o000100` (the bonfire) at 139000000 and 141000000; `c5030`, `c5010`, `o000200` (Archdragon Peak, 132000000);
`m45_00_00_00_010703`, `m45_00_00_00_089000`, `o452250` (the Painted World, 145000000); `c5260`, `o393000` (139000000);
`o314011` (131000000); the lava `m38_00_00_00_001581` (138000000). The MSB parts' `LightID` is not the source of the -1: every part of
the 36 maps has `LightID` 0 or more, the lava's 0 (SoulsFormats, a static census).

Its step review (`ab8577160..25171e39c`, fresh Opus): H1 (`RtSunEngineOnly` read a material record for every candidate under
`RAY_FLAG_FORCE_NON_OPAQUE`, an opaque instance's and a triangle beyond its row's records among them: another instance's record, so
a caster the default traversal commits could be passed or cut out by another mesh's alpha): fixed in `9f932deb8`, the row's
`lit.x` bit 1 now its desc's FORCE_NON_OPAQUE (bit 0 still the SH rows' read), an opaque instance committed unread, `SunShadow`
given a table. M1 (the PT integrator's pixel sun meets every caster): the flag refused beside
`rt-path.flag`. L4 (bit 21 written three times): checked at build. L7 (no refusal reason): `builtin_refused` in the startup row.
L2 (the row's comment said keys): the comment corrected. Left: L1 (a resident or overridden key whose bank record is missing falls
to the engine's lookup but keeps its bit clear: rare, logged as `native_gparam_record_unavailable`); L3 (the row's mutex-guarded
statics outside Test-ThreadAffinity's scope, safe); L5 (no check that an instance index stays below bit 21: thousands of instances
against 2^21, as the sky's bit 22 has none); L6 (bit 21 shows in the default runs' `native_rt_sky_instance` ids and rt_probe's answers,
no reader indexing with it); L8 (the built-in pixels' traversal cost not measured: before any promotion). The fix's own step review
(`1e816c2e3..9f932deb8`): H1 (a third reader of `lit.x`, `rt_reflect.hlsl`'s hit sun mask under share bit 1024, still read it as a
boolean: a run without the flag changed there), M1 (a count test the default traversal lacks: a skinned engine caster whose positions'
view the heap refused would have been committed), M2 and L1 (the test's opaque row had no record, so the count test alone passed it; its
« non-opaque » caster opaque in its desc), L2 (RESULT's wording): fixed in `71e3b0f21` (the reader masked, the count test dropped, the
opaque row naming a record that does not answer the sun, a third top level whose caster's desc is FORCE_NON_OPAQUE, both sets' rays
then passing it). Its step review (`1e816c2e3..71e3b0f21`): no High, no Medium; L1 (the build check's rt_scene.h half a plain substring, which a comment could satisfy, as the sky's check beside it) and L2 (no test case of a FORCE_NON_OPAQUE row without records, the removed count test's return) left for the next touch of the check and the test. The run `i144-lv14` used `build-s12z8` (`71e3b0f21`, its unit tests passed).

### The run `i144-lv14` (part `lava94`, the chair), `build-s12z8`, 2026-12-08 03:55 to 04:08

Four launches (`94a` the lava under `rt-sun-builtin.flag`, `94a-def` without it; the chair (`Run-I113Chair.ps1`) native under the
flag with the original, then native without it), every save restored by hash, no crash, the window 1920x1080 on DISPLAY1. The flagged
chair arm journals 5 `graph_barrier_mismatch` rows (« The GB3 read under the plan executor » below). OBSERVED:

| Arm | Lava (r, g, b), `after-1-1` to `-3` | Stone (r, g, b) | Hair (r) |
|---|---|---|---|
| `86a-orig` (the original, `i144-lv8`) | 226.6 to 228.7, 103.3 to 105.9, 64.5 to 65.5 | 31.6 to 31.9, 30.4, 30.0 to 30.1 | 68.1 to 74.3 |
| `94a-def` (no flag) | 150.5 to 152.5, 41.8 to 44.0, 21.1 to 21.6 | 21.5 to 21.9, 20.7 to 20.9, 20.0 to 20.1 | 37.5 to 45.4 |
| `94a` (the built-in sets' sun) | 220.5 to 225.9, 97.6 to 101.3, 61.9 to 63.7 | 27.0 to 27.7, 22.3 to 22.6, 20.5 to 20.7 | 67.7 to 75.9 |

The rows: `native_sun_casters` `builtin` true; `native_sun_builtin_sets` one set, entry 0, key {138000000, -1} at both ends. The rule
gives the lava back the original's lit crust, a few units under it on each channel (unpaired spreads: no shared clock, D-0299); the
stone stays redder and darker than the original's grey, as under the sun-off rule (INFERRED: the lava's bounce, L3 above). Sheet:
`evidence/I-0144/artifacts/s12-lava/lv14-lava-orig-default-builtin.jpg`.

The Handmaid's chair (o404854, a built-in set too): its crop of walk-5 (70x150 at 483, 420) reads YAVG 86.8 under the flag, the
white chair of I-0113 gap 2 before its fix (white 79 to 86), against 46.9 without it and 41.9 in the original's walk-5 (its walk-6
looks elsewhere this time, 32.3). Sheet: `evidence/I-0144/artifacts/s12-lava/lv14-chair-default-builtin-orig.jpg`. The rule as it
stands cannot become a default: the engine's casters alone leave the chair lit by the built-in white light where the original keeps it
dark. INFERRED, not read: the original's chair is dark through GB1.z on that sun (the deferred chain's stencil class 0 term, dropped
under D-0316), which the lava does not feel (its GB1.z 1); the next step gives a built-in set's pixels that term too, then reads both.

VALIDATED-RERUN(I-0113 gap 2): `i144-lv14-chair-d-native`, `build-s12z8` (`71e3b0f21`): chair YAVG 46.9, mark 39.1, band 30 to 50, PASS
(without the flag, the default the merge carries; the runner `Run-I113Chair.ps1`, not `Invoke-ValidatedWitness.ps1`: flags
`chr-positions,world-pictures,gbuffer-pictures` against `rt-scene`, `-Shots 3 -Seconds 300`, walk-5 the same view, the teleport and four
looks; nothing in `native/` reads `rt-scene.flag` and chr-positions only observes).

#### The GB3 read under the plan executor (the integrity review's M1)

`i144-lv14-chair-b-native` (the chair under the flag) journals 5 rows `graph_barrier_mismatch` `use_state`, pass `rt_sun_shadow`,
resource `gb3`, graph 192, hand 4, `executed` true, at serials 2448, 2520, 2700, 2871 and 2910; no other `lv14` arm has one. The cause,
read in the code: the frame graph's executor (E3) keys its cached plans on the frame's structure word and declarations, not on the new
GB3 read, so a frame with a built-in set could be driven by a plan cached on a frame without one: the hand transition of GB3 to the
read state (the lighting start) is then suppressed and the plan moves GB3 only before its first read the plan declares, a later pass, so **the sun pass read GB3
while it was still a render target on the GPU** (a real state hazard, one frame per row: the mismatch evicts the plan). Fixed
(`ff529a033`): the read is the second word of the plan key (`GraphShadow::Execute`'s `more`, bit 0, every bit of the first word taken),
declared on exactly the frames the key says (`rt_sun_builtin_now_`, whatever path draws the mask), and the executor's test covers the
second word. Walk-5 (the chair's crop) falls well after the last row: from the files' times and the velocity frames' rate (about 59 frames
a second, `velocity-2250` at 04:03:30.4) walk-5 (04:03:55.5) is near serial 3700, 800 frames past serial 2910; INFERRED, not read
from a serial: the chair's 86.8 is not that hazard's. The default (no flag) never declares the read.
Its step review (`17aae4652..ff529a033`): no High, no Medium; L1 (the test proved only that the second word enters the key, frame
102's rows unchecked, no first-word frame after it), L2 (a comment true on compared frames only) and L3 (two comments run together):
fixed (`99cdcd0d1`). Its second step review (`5167c50ef..99cdcd0d1`): no High; M1 (frames 102 and 103 pass even if the second
word were ignored, and cannot tell which plan drives 103), M2 (frame 103 sampled out, unsaid), L1 (« compared » and « executed »
overlap): fixed (`0dce6c9e2`), the checks reading the compared and sampled-out counts the review traced after each frame (11, 12 and
12; 90 and 91), so the build's unit test settles them. The final tree (`aa26f9741`) built as `build-s12z9`, every unit test passed (the frame
graph's executor test with the second word, `SunShadow` at probe 40 included); the raw frames of the `i144-lv14-*` runs deleted on Thomas's
word (2026-12-08 05:08, 4.21 GB: `.rgba16f`, `.rgba`, `.r11g11b10`; PNGs, journals and sheets kept).

## Reviews at the merge

The final review (fresh Opus xhigh, `main...e9b8b2f9c` and `fe752bb65`, on the tree `build-s12z8` built): no High.
- M1 (the instance rows of a key {area, -1} from the engine's built-in record, unflagged, the picture effect not measured where it
  acts): left, with its reason: the rows move to the original's (OBSERVED equal on both sides at the lava and the chair, `i144-lv9`,
  both animation-owned with rows 0; the chair's witness 46.9 PASS on this tree); which of the 18 models draw non-owned is a lead for
  the next step's run, a capture of one against the original.
- M2 (the built-in sun's tests at probe 0 only, no record answering the sun): `SunShadow` gains the production probe (40, the foliage
  share) with a record answering the sun, not alpha-tested (`665b63360`); the alpha-tested foliage share inside the built-in path is
  still untested (a vertex buffer and a texture to make): a lead.
- M3 (the flow tests at time 0 on 1x1 textures): left, already a lead below (a time not zero, a gradient texture, the asm's two
  samples).
- M4 (the flagged rule drops GB1.z for the built-in pixels, the chair white): the rule stays a test tool; the next step is that term.
- R1 (ROADMAP and the index said the lava's look was reached behind flags, its default Thomas's): rewritten (the look only under a
  flag that whitens the chair, GB1.z next).
- L1 (`loopab`'s « no cost and no picture difference away from the lava » from one view): narrowed above. L3 (the sky's uncast kept
  the engine sun's bit): cleared there (`665b63360`). L5 and L6 (two stale comments): fixed. L7 (the built-in sets copied only when
  the camera's inverse succeeded): written every frame. L2 (the built-in path's traversal cost), L4 (BuiltInLight against Build on a
  missing bank record or no banks), L8 (the flow family's siblings not read against their asm), L9 (the build check's substring, the
  index under 2^21, no test of a set past 31), L10 (the rule acts on the sun mask alone, the reflections, GI and paths still meeting
  every caster): left as leads, the rule a test tool.
- The integrity review (fresh Opus, `main...b498b683d`, with this RESULT): no High, no weakened test, no scene special case, no work
  cut during a measure. M1 (5 barrier rows in the flagged chair arm, unreported): a real defect, fixed (`ff529a033`, « The GB3 read
  under the plan executor » above). M2 (the tip `665b63360` unbuilt, its new test never run): true at the review; the final tree
  builds with its unit tests before the merge. L1 (`90a-masked`'s red from 227.9): fixed. L2 (the evidence list without `lv14` and four
  sheets): fixed in RESULT.md. L3 (the rerun's runner unnamed): named. L4 (the hair's and the stone's bounce, the crystals' « no
  light » under OBSERVED): marked INFERRED, or « by eye, no region measured ».
- The step review of these fixes (`71e3b0f21..665b63360`): no High; M1 (the new case gives the same picture at probe 0 and 40 and
  whatever the path: only the commit of an answering slice tested, the alpha-tested foliage share inside the built-in path not):
  the test's comment says so, the share a lead (a record with an alpha the test can make); L1 and L2 (two comments): fixed.

## The merge

Merged 2026-12-08 (`dbd589a6a`, `Test-Project -MergeGate` passed on the branch); the launcher's module rebuilt in the main checkout,
its unit tests passed (`evidence/I-0144/artifacts/launcher-dbd589a6a.log`); the start check passed at 06:11 (to the world in 3.2 s, no
refusal, the save restored). The disk rotation: the store was cleaned just before by Thomas's disk plan (the coordinator's thread,
C: 268 GB free); `Clear-DiskCache.ps1 -Apply` not run again (auto mode refused it here at 04:40).

## The crystals' witness (runs `i144-cr1` and `i144-cr2`, `build-s12z5`, 2026-12-08 02:32 to 02:52)

RESULT-09's INFERRED (m51_00's crystals lit, lightmapped surfaces, no source) had no picture. Parts `crystal92` and `crystal93`
(the Ringed City Streets' kept save, Z70; the original then the native; a teleport, then the camera turned round in twelve steps of
120; four launches, every save restored by hash, no fault, each teleport applied at its point).

- `cr1` from the MSB's player start `c0000_0006` beside the bonfire `o000100_9500`: the start stands inside the bonfire's hall, no
  crystal in any view. The twelve views' means 38.7 (original) and 37.2 (native), each within 0.5 to 2 except view 6 (47.5, 42.7).
- `cr2` from the invasion point `510003_0000` (-508.48 -117.34 -444.63), 13 m from `m020050_6000` and `m020051_6000`: the crystals in
  views 1, 10 and 12 on both sides (`s12-lava/cr2-crystals-orig-native.jpg`, views 12 and 1).

OBSERVED by eye on the sheet's two views, no region measured: no glow on the water, the stone or the walkway beside the crystals on
either side; natively they are brighter, but so is the whole view (the twelve views' means 39.8 against 47.2; the crystals'
regions of views 12 and 1, 52 against 65 and 37 against 49, the framings a few pixels apart). Natively the walkway of view 12 carries
the tree's sun shadows, which the original's picture has not (D-0316's traced casters). INFERRED: the crystals are no source on
either side, as RESULT-09 read from their materials; nothing to build on lane A's side. Their level follows the view's, a gap of
this outdoor view (about +19 %) that the zones' tour did not list; it is the view's light, not the crystals' (a lead below).

## Leads left

- The next step, GB1.z on the built-in sets' sun: `i144-lv14`'s G-buffer pictures (serial 1500) show the bonfire, not the chair; a chair
  run with `gbuffer-pictures` taken in front of the chair reads its GB1.z first (and the lava's, 1 as read); then a built-in set's
  pixels take the original's class-0 term (GB1.z x FC_Mult.z + FC_Add.z, the composite's own words, on the traced sun's w), the lava
  and the chair read together; then the census list and both sheets to Thomas, the default his.
- A sibling flow family without a ray material: `C[FlowVertexOffset].mtd` (`FlowmapVertexOffset.spx`, no `_em`) on four characters
  (c1090, c1220, c2060, c5110; I-0063's `scan/mtd.tsv`, `scan/flver.tsv`); `flow_body` matches `FlowmapVertexOffset_em` alone, so
  their flow slices' hits stay RT_MET_UNREAD (no albedo, emission or light in the rays). Its `_Gbuf.ppo` reads the speed at
  `cb2[39].z`; not read further (the final review's M1).
- `FlowTraced` (and `Flow`) probe at time 0 with 1x1 textures: the flow map's value, P3, the phases, the lerp weight, the offset's
  sign, the scroll and the tiling move no assertion; the shader matches the asm today (the final review read it line by line), but a
  regression there would pass. A probe time constant, a texture of four distinct texels and a flow map not neutral, checked against
  the asm formula on the CPU at a time not zero (the final review's M2).
- The suite's SoulsFormats readers (`suite-12/Dump-BtlLights.ps1`, `Dump-EnvRegions.ps1`, `Read-LavaFlver.ps1`) load the DLL without
  the hash check `Get-GparamValues-Invariant2.ps1` makes (the final review's L10).

- The Ringed City Streets' outdoor view (`i144-cr2`) is about 19 % brighter natively than the original (the twelve views' means 39.8
  and 47.2), the crystals with it; not in the zones' tour's list of gaps; not measured further.

- The decals' instance rows (`12_scene_collect.inc` ~4256) read 32A80's +0x290 directly, 0 for the built-in record natively: a decal
  with a key {area, -1} would miss the original's 0.25 (the eighth step review's L3); no such decal shown.
- The other role loops over `ResourceDescriptorHeap` in `rt_material.hlsli` (the layers' at the `RT_RECORD_LAYERS` blend, the Mul
  second layer's, `RtForwardBlendMaskAt`'s, `RtForwardOpacityAt`'s) are not entered by any traced test under either form; whether the
  unrolled form reads their roles right on the hardware is unknown. A probe test per family (a layered slice hit, a Mul record, the two
  forward records), each role a texel not white, under both forms, then the faster correct form (reviews 4, 5 and 6).
