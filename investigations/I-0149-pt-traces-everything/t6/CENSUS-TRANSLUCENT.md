# I-0149 T6: who carries translucency (GB1.y) and skin's SSS

Written at T6's opening (2026-12-06, lane B) from two sources: a census of the game's files (a Sonnet subagent, its scripts in
[census/](census/), its tables in `evidence/I-0149/artifacts/t6/census/`: `SUMMARY.md`, `materials.tsv`, `gbuf_o1y.tsv`) and the
G-buffer's own GB1.y read back in earlier runs (`gbuffer-pictures.flag`, `evidence/I-0066/artifacts/i149-t2*`; the masks
`evidence/I-0149/artifacts/t6/gb1y_*.png`). Where the two disagree, the G-buffer wins. Corrected the same day by a second reading
(« The programmes' input and the brick » below): the two do not disagree.

## What the programmes write (OBSERVED, fxc /dumpbin of the 676 `*Gbuf*.ppo`)

GB1.y = 0.1 × FC_TranslucencyScale × a vertex colour's green, written by 136 programmes (62 family keys): every
ColDifSpcBump*DOL variant (the lightmap family, most map pieces), ColDifSpcPom*DOL, ColDifSpcBumpTrIbl and its twins, SSSIbl*,
SSSEmiIblGlow*, SkinSSSIbl_Bloody, FgFaceSSSIbl_Bloody, HairSSSIbl*, HairIbl2, Slime, Veill_Curtain. 0 in Grass*, the blends
(MultiBlend, FourBlend, BloodBlend, RockBlend), SkinIbl, SAT_Equip* (SAT_Equip_SSS included), SSSLightmap and WaterBump*.

## The files' census (map, character and parts containers; objects not opened)

45 356 materials of 9 781 FLVERs. Its « expected GB1.y » takes the vertex colour of semantic index 1 as COLOR1, which the
programmes confirm (below). A first reading here called it refuted by Firelink's brick (GB1.y 0); that was premature: Firelink's
`o329210_brick` has COLOR1 green 0 on every vertex (which brick the chair's view shows is not mapped). Its other results stand as
file facts:

- GX05 (FC_TranslucencyScale) is 1.0 on almost every material; 4 to 5 on a few TrIbl and SSSIbl ones (m32_00's pieces m000500
  and m000600, characters c1130, c1220, c2170, c3140, c3141), so that t reaches 0.4 to 0.5 there.
- Skin: 976 materials carry an SSS profile (g_SSSWidth with GX15): 894 SkinSSSIbl_Bloody (the player's and NPCs' faces and
  heads: width 0.012, strength 0.48, 0.41, 0.28 in the MTD, GX15 1, 1, 1, which the native takes), 82 others (width 0.025).
  The faces' translucency is about 0 (their green at most 0.063: t ≤ 0.006): **skin is SSS, not translucency** (T6c's, not T6a's).
- Candles, banners and most props are objects (`obj/*.objbnd`), not opened by the census: the G-buffer answers for them.

## The programmes' input and the brick (a second reading, 2026-12-06; scripts in [t6b/](t6b/), outputs in `evidence/I-0149/artifacts/t6/t6b/`: the four programmes' listings and `obj_materials.tsv`; Dump.ps1's and Order.ps1's outputs, the brick's figures and the byte order, were not kept: those figures are the reading's report, to rerun before a decision rests on them)

- ColDifSpcBumpDOL's and ColDifSpcBumpTrIbl's G-buffer programmes (fxc /dumpbin): the vertex programme passes its input COLOR index 1
  straight to o3 (the only colour in its signature), the pixel programme writes o1.y = v3.y × cb2[1].x × 0.1, cb2 = cbMatDynParam
  (b2), offset 16 = FC_TranslucencyScale. The other writers: « The hits' predicate » below.
- The native's FC_TranslucencyScale: GX05's first word where the material has the item (`18_resource_admission.inc:549`, flag
  +0xE0, value +0x108), 0 without it (`09_model_admission.inc:964-973`, `if(!flag)word=0`).
- Firelink's brick: `M[ARSN]_l.mtd`, ColDifSpcBumpDOL, GX05 1.0; its pieces have one colour, COLOR1 (Byte4C); `o329210_brick`
  (pieces 004020, 004022, 004032, 004052) green 0 on every vertex, so GB1.y 0 as read; the other `brick` (pieces 900284 to 900315)
  green 0.61 to 0.76 on average. The FLVER's byte order checked (the second byte is the programme's .y). Of m40's 1 089 ColDifSpcBump*
  materials, 56 have green > 0 (2.3 % of their vertices; m30 2.7 %).
- The objects (all 1 170 `obj/*.objbnd.dcx`, 3 464 materials, `obj_materials.tsv`): candle candidates with t up to 0.5, GX05 5
  (`o000800`, `o302518` `S[ARSN]_tr.mtd`; `o001240`, `o301240` `M[ARSN]_tr.mtd`), not yet tied to Firelink's MSB; the banners not
  identified.
- The ray-tracing records carry COLOR1 only for alpha-tested slices (`12_scene_collect.inc:3184-3214`, its .w) and no
  FC_TranslucencyScale: T6b's input to add.

## The hits' predicate (T6b's second and third step reviews, 2026-12-06; [t6b/MakeVertexList.py](t6b/MakeVertexList.py), [t6b/DumpVertex.ps1](t6b/DumpVertex.ps1), [t6b/VertexColour1.py](t6b/VertexColour1.py) and [t6b/PnColour1.py](t6b/PnColour1.py), outputs in `evidence/I-0149/artifacts/t6/t6b/`: `vertex/` the 394 vertex listings, `vertex-list.txt`, `vertex-colour1.txt`; `tess/` the 30 PN hull and domain listings, `tess-list.txt`, `tess-colour1.txt`)

- The 136 G-buffer pixel programmes that use FC_TranslucencyScale (`gbuf_o1y.tsv`, the I-0119 census's listings), by their COLOR1
  input: 128 read its y (at v3, v4 or v5) and write o1.y = 0.1 × FC_TranslucencyScale × COLOR1.y; 4 declare COLOR1 and read only its
  z and w (HairIbl2, its Phantom and their [A] forms): o1.y = 0.1 × FC_TranslucencyScale; 4 have no COLOR1 (Veill_Curtain and its
  cloth, their [A] forms): o1.y = 0.1 × FC_TranslucencyScale × cb2[40].w, a generated factor. The [A] forms zero the whole G-buffer
  where their alpha condition holds (`movc o1.y, r0.x, l(0), ...`, as o0 and o2): the records' alpha test, not t.
- The vertex programmes of their bodies (MakeVertexList.py: the listings whose name starts with the pixel programme's body up to
  `_Gbuf`, a Phantom form's without « _Phantom »: 394, every variant, Ins, Skin, PN, FT, [cl]): 362 copy COLOR1.y straight to their
  COLOR1 output (`mov oN.<mask>, vM.<swizzle>`, the y from the y); 20 have no COLOR1 (Veill_Curtain's); 12 are PN forms
  (ColDifSpcBumpMulMaskDOL and its Env form, with their Skin, Ins and [cl] variants) that pass the input COLOR1 straight under
  TEXCOORD6 (PnColour1.py, every PN vertex listing). HairSSSIbl_Bloody_Cm and its Cloth form (4 of the 128 green-form pixel
  programmes) have no vertex programme of their own in the cache: the native's selector (`SelectModelPrograms`, by the recipe's
  name) finds none, so the slice has no G-buffer record and no t; no material of the census (`materials.tsv`) uses them.
- The PN (tessellated) forms, ten bodies with a `_GBuf_PN` hull and domain, and Slime's displacement form `_GBuf_PN_D` (which the
  native never builds) (PnColour1.py, `tess-colour1.txt`, every check passed): the vertex programme copies COLOR1 by one identity
  `mov` (under COLOR1, or TEXCOORD6 for the two MulMask bodies), the hull's control-point phase copies it by one identity `mov`, and
  the domain programme's COLOR1 output is the chain `mul`, `mad`, `mad` of the three control points, each weighted by a distinct
  component of vDomain (the patch's barycentrics): the same linear interpolation over the original triangle as the flat programme's. So a PN slice's GB1.y is the flat
  form's; the native's predicate reads the flat G-buffer recipe (NativeRecipe 6) for both.
- The water interaction floor (`GXFlver_WaterBumpTriInteractionFloatObj_Gbuf` and its [A]) writes GB1.y from g_WaterInteractTexture
  without FC_TranslucencyScale: no t at a hit.
- So T6b's predicate, on the flat G-buffer recipe: FC_TranslucencyScale used, COLOR1 declared by the pixel programme; its y read,
  the vertex programme reading COLOR1's y and declaring it at its output: the green form (a PN slice the same, above); its y unread: the
  constant form; no COLOR1, or no vertex programme passing it: no t.

## The G-buffer (OBSERVED: GB1's green in four views of T2 and T4's runs)

| View | Pixels with t > 0 | Values | Where (the masks) |
|---|---|---|---|
| `m40chair` (Firelink, the chair) | 0.4 % | 0.49 (126 / 255), the edges 0.08 to 0.09 | the candles' wax bodies; the brick 0 |
| `m30` (High Wall, the bonfire's yard) | 0.7 % | 0.098 (25 / 255) | the red banners against the sky, lit from behind |
| `m37hall` (Irithyll's hall) | 0 | | |
| `m30water` | under 0.1 % | 0.1 to 0.5 | a few props |

So T6's witnesses: **the candles** (thick, closed wax bodies with t ≈ 0.5, lit by their own flames: the design review's H1, the far
side's probe) and **the banners** (thin cloth, t ≈ 0.1, back-lit by the sun). The leaves of the file census (m33's « root », trees
of m30, m31, m35) carry t ≤ 0.1 where their colour allows; a view of them is still to be found. Skin goes to T6c.

Reproducing it: `census/Run-Census.ps1` writes `materials.tsv`; `census/Summarize.py` reads a `rows.pkl` made from it by a one-off step,
and `gbuf_o1y.tsv` came from the programmes' census by a reader, neither kept (the merged tree's final review L4).
