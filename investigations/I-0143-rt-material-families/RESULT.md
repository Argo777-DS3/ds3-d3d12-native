# I-0143 result: the families without a material in the rays (workstream 7 step 3)

## Conclusion

Step 3 closes with tranche 5 (branch `claude/r-i143-t5`): the bodies' glow and rim take the Pg and Pr words the raster's
admission binds for that entity (every main-view admission publishes them, cloth parts and streamed models too), checked at every
walk, a model's set shared by its entities unless one's words differ (that one's set its own); the rim of SAT_Equip, its `_cloth` and SSS bodies is taken by its programmes; tranche
4's final review leftovers L3, L4, L5 and L9 are fixed; `_mt1` and `_p_lightmap` go to the Refuted exit (a second mask, a
parallax march). Met in play: C_ARSN_cinder's rim, SAT_Equip's at Pr x Mr 0 (Pr 0, Mr 2.5 OBSERVED; not embered INFERRED from it), and the
embered rim on the TestAnim save (SAT_Equip and its `_cloth` Pr 1, Mr 2.5, the rim taken, four sets of the entity's own: the
integrity review's H1); no remake of a set at its own key for a changed word in the walks logged, so the remake and the glows rest
on the programmes and the code (the unit test covers the rim record's encoding only). RockBlend's tranche 3 to 4 gap INFERRED the camera's (the same
code 0.84 and 0.98 at the two cameras, which saw other views). Tranche 4 (branch
`claude/r-i143-t4`): the emissive families named by tranche 3 recorded by their programmes. The
`_em_Mask2` blends (m38) carry their emission x the programme's pulse by the game's time; the `_em_Mask` blend names a programme
the game does not ship (the native raster draws nothing of it; the original's drawing of it not observed) and leaves the rays instead of showing grey; C_ARSN_em's glow and the
embers' rim of C_ARSN_cinder, `_cinder_em`, SAT_Equip_em and their `_cloth` twins are recorded by their programmes. Met in play:
the Mask2 blend's shape and C_ARSN_cinder's rim at m38 (their witnesses; the glows and SAT_Equip_em's rim never met), the control view's families within 0.0007; the emission
itself not compared (not in the control view). Same-camera stills: RockBlend_lightmap at m50 (0 to 429574 samples), the skinned
frame at m30 (ColDif 39.9 to 9.1 degrees). The head's fixes (`5b1920c56` on) built and unit-tested (`build-t4c`, `build-t4d`),
not run live. Under the Refuted exit, a design step each: the bodies of their own shapes (Fur_FDP, FlowmapVertexOffset, the Veill
bodies, SAT_MultiBlend2_BlendOpacity_Equip).

Tranche 3 (branch `claude/r-i143-t3`, merged into `main`): `RockBlend(_lightmap)` in the rays by its programme (m50: 1.32 M samples, albedo 0.97,
normal 0.98 on `build-t3e`; tranche 4's held camera on the merged code 0.84 and 0.92; the Dreg Heap's old « pink » surface without a material INFERRED to be its); `Interior` (its atlas by interior mapping
as the emission; m37: 10752 samples, albedo, gloss and normal within tolerance, the emission not compared); the characters' bodies `C_ARSN_*` and `SAT_Equip_em(_cloth)` by the
equipment's rows; the CONTRACT's leftovers closed (`o000250` a transient refusal, BloodBlend and Sand below a share, the transparent
bodies' forward programmes read: Sword's record must not count as a light in workstream 12). The emissive blends' gap is INFERRED
not to be their rule: the A/B at m45 (the rule against the emissive blend read as the plain one) gave their albedo share 0.36 and
0.54, but on other pixels of other frames (calls 600 to 1200 against 1200), where the same code's gloss and normal moved by 0.1
too; their pixels are a small patch of far ground seen through a doorway (OBSERVED), INFERRED to be the distance's texture
levels. The skinned vertex frame: the skinned families' normal share at the High Wall rises from 0.07 to 0.62 to 0.71 to 1.00
(ColDif 39.6 degrees to 8.2), the placed ones within 0.02 (`i143-t3c-m30` against `i143-t2-after-m30`: other builds, other
cameras, one check against two; INFERRED the frame's), then the same camera in tranche 4 (0.08 to 0.65).

Tranche 2 (branch `claude/r-i143-t2`, merged into `main`): the bodies' share in the scanned game files (`Veill_Curtain` named by no MTD: dropped;
the four colour bodies no MTD names lose tranche 1's rules); `GXFlver_Sword` an emitter of its MTD colour, as `ColZFeather` (both
transparent bodies keep their G-buffer programme's rule, their forward programme not read); the emissive map blends `MultiBlend2_et1_em` and `_em_lightmap` (m38, m45) taken by
their programme's rule, caught at m45 but below the plain blends in the control view (cause not found); ColDif's 40° INFERRED to
come from skinned instances (their triangle's normal), the test of tranche 3's skinned frame.

Tranche 1 (branch `claude/r-i143-t1`, merged into `main`): the census of the programmes the collect's gate refuses, and seven
bodies taken by their programmes' rule, read from their pixel and vertex programmes (below). In four zones only `GXFlver_ColDif` was
met; its control-view comparison agrees but cannot tell the rule from a black surface (below, M2), and its normal is 40° off the
G-buffer's. `GXFlver_Col` (36 MTDs, mostly the skies) was met only as R6d's forward slices (m37, m40, m45), none on the G-buffer
path this rule covers, and `GXFlver_ColZFeather` (2 MTDs, transparent) not at all;
`ColSh`, `ColShZFeather`, `EmiGlow` and `Emi` are named by no MTD of the game (their rules removed in tranche 2).

## Tranche 1

### The census (`evidence/I-0143/artifacts/census/`)

- **Source**: I-0119's 687 census disassemblies (`symx.py`), read again by `census_shapes.py` (programmes.tsv, shapes.tsv,
  summary.md: each G-buffer programme's albedo, F0, gloss and emission as expressions of its constants and textures), then
  `gate.py` (gate.tsv), which applies the collect's material gate (`reference`: FC_DifMapMulCol used and the skin, hair or face body
  or FC_SkinMatchColor unused, with a `g_DiffuseTexture` register by name) to the 347 G-buffer programmes.
- **Outcome**: 193 taken by the reference shape, 145 without a `g_DiffuseTexture` by name (the SAT, Fur, Dragon, Veill, Sand, SSS,
  Pom families and the rest: the shapes the collect's other paths take or later tranches read), 9 refused although they name
  `g_DiffuseTexture`: `GXFlver_Col`, `GXFlver_ColDif`, `GXFlver_ColSh`, `GXFlver_EmiGlow`, `GXFlver_EyeIbl` (and its Phantom),
  `GXFlver_EyeIbl_Bloody`, `Veill_Curtain` and its cloth twin. Three more pass the gate but are taken wrongly, their t0 written as
  emission and not albedo: `GXFlver_ColZFeather`, `GXFlver_ColShZFeather` (emission t0 x FC_DifMapMulCol) and `GXFlver_Sword`.
  `GXFlver_Emi` names no `g_DiffuseTexture` (emission t6 x FC_EmissiveColor).
- **The programmes' outputs** (summary.md's emission-only groups and gate.tsv): `ColDif` albedo t0 x FC_DynamicDiffuseColor, F0 0,
  gloss 0, no emission; `Col` and `ColSh` albedo 0, emission t0 x FC_DynamicDiffuseColor; `ColZFeather`, `ColShZFeather` albedo 0,
  emission t0 x FC_DifMapMulCol (their soft-volume alpha aside); `EmiGlow`, `Emi` albedo 0, emission t6 x FC_EmissiveColor.

### The rule (`1e37fc8c9`)

- `12_scene_collect.inc`, `NativeRtSliceMaterial`: a table of these seven bodies by name and kind. For each, the slice's earlier
  textures are dropped and one texture is resolved by name: `g_DiffuseTexture` for ColDif, Col, ColSh and the ZFeathers,
  `g_EmissiveTexture` for EmiGlow and Emi; ColDif's goes to the diffuse role with FC_DynamicDiffuseColor as its albedo
  (`NativeRtForwardColour`), the others' to the emissive role with albedo 0 and as emission FC_DynamicDiffuseColor (Col, ColSh),
  FC_DifMapMulCol (the ZFeathers) or R7b's FC_EmissiveColor (EmiGlow, Emi). An emission-only slice is a material when its emissive
  texture resolves. The slices whose colour is FC_DynamicDiffuseColor are re-checked each walk (`forward_materials`, now with
  whether the colour is the albedo or the emission).
- `rt_scene.cpp`, the record writer: an emission-only slice (albedo 0, an emissive texture) keeps the record's material flag when
  its emissive view is bound (no diffuse view needed).
- `rt_scene_test.cpp`, `EmissionOnly`: five slices (an emission-only one with its view, one without, a reference slice with only an
  emissive view, a reference slice of albedo 0 with only its emissive view, one with only its diffuse view): the first kept with its
  emissive view, albedo 0 and its colour, the last kept by its diffuse view, the three others without a material; `SameMaterials`
  tells `emits_only` apart.
- The vertex programmes (`evidence/I-0143/artifacts/vpo/`, the six bodies' `_GBuf.vpo` from I-0063's programme cache, fxc): the
  pixel's TEXCOORD4 is UV0 (int16) × VC_TexScroll_0.xy / 2048 + .zw and its TEXCOORD0 the NORMAL (uint8, (v - 127) / 127) through
  VC_aObjMatrix, as the reference's: the record's UV and normal as the collect reads them for every family (OBSERVED, read after the
  run, at the final review's M2).
- Witness (`rt-view.flag`): `native_rt_colour_body`, 48 rows by body, outcome and whether its colour is zero.

### Step reviews

- **First** (fresh Opus, high, `81f9a4e8d..1e37fc8c9`): no High. M1 the six emission-only bodies took the SH ambient where their
  programmes write GB4 = 0 (`mov o4, r2.wwwz`, EmiGlow `mov o4.xyz, l(0)`): fixed, RtAmbientNone for them, ColDif keeps the SH's
  (`50788449c`). M2 the per-walk colour check now covers every Col, ColSh and ColDif set, a change remaking the whole set (a scaling
  risk if the colour moves, not measured): a counter added, `native_rt_materials`' `colour_remade` (the run below reads it). L1
  emission-only read from the values in the record writer: an explicit `RtMaterialSlice::emits_only`, set by the collect and compared
  in `SameSlice`, the unit test given an albedo-0 reference slice with only its emissive view (no material) and one with its diffuse
  view (a material). L2 the role loop's tallies counted twice: given back. L3 the stale comments: rewritten. L4 the unit test reads
  the record writer only, not the collect's colour kinds (left: the collect needs the game's programmes; the control run checks
  it). L5 ColDif's albedo.w overwritten: kept, then undone after the second review's H1.
- **Second** (fresh Opus, high, `1e37fc8c9..50788449c`): H1 keeping ColDif's albedo.w made the per-walk check (all four components
  against FC_DynamicDiffuseColor) fail every walk, ColDif's sets remade each walk and counted as colour changes: fixed (`d5d1f4271`),
  ColDif's albedo the whole colour again (its w unread without a bump texture, which ColDif never has). L1 EmiGlow's t0 counted
  named under the diffuse though only t6 resolves: stated in a comment. L2 `colour_remade` counts candidates (two chunks may count
  one change): stated. L3 `SameMaterials` did not test `emits_only`: a line added.
- **Third** (fresh Opus, high, `50788449c..d5d1f4271`): no High, no Medium. L1 RtMaterialSlice's albedo comment: completed. L2 a
  forward-class `GXFlver_Col` slice without its read Fwd programme, or a forward-class ColSh, now takes the colour block's emission
  from its G-buffer programme (reflection and GI rays meet it): left, the module's convention for every family (the G-buffer
  programme stands in where no Fwd programme is read; I-0125 R6d), not counted in the data. L3 the per-walk check calls
  `NativeDynamicDiffuseColour`, which may call the engine provider's vtable +0x70 from the pool's threads, now for every ColDif, Col
  and ColSh set (before: the sky's forward slices since R6d): left, Insufficient information (that query's functions not read; what
  would settle it: the providers' +0x70 targets read in Ghidra, or the colour taken from the admission's own block 0x180).

### The bodies' share in the game's materials

- I-0063's scan of the game's 512 MTDs (`evidence/I-0063/artifacts/scan/mtd.tsv`): `GXFlver_ColDif` behind `M[A]`, `M[A]_e` (alpha
  128), `M[A]_add` and `M[A]_al` (blends 4 and 2); `GXFlver_Col` behind the skies (`m30_00_sky` and the others: forward, R6d), the
  `NoLight` ones (`M[A]_NoLight`, `M[A]_NoLight_e`, `M[A]_al_NoLight`, the regions' `[A]_NoLight`), the suns and moons (blend 2),
  `S[A]`, `S[A]_e`, `S[A]_add`, `S[A]_al`; `GXFlver_ColZFeather` behind `S[A]_add_Soft` and `S[A]_al_Soft` (blends 4 and 2, the
  transparent class). No MTD names `GXFlver_ColSh`, `GXFlver_ColShZFeather`, `GXFlver_EmiGlow` or `GXFlver_Emi`: their rules are
  in place for the programmes' sake, their share in the game's materials zero. The game's emissive surfaces are elsewhere: the
  `ColDifSpcBumpEmi*` bodies (taken by the reference shape and R7b since I-0126), `ColDifSpcBumpEmiMulIblGhost` (26 MTDs) and
  `SSSEmiIblGlow_Bloody` (6), for workstream 12 and the later tranches.

### Runs (`runs-t1.log`, `read-t1-after.txt`)

- **Announced** 03:10 to about 03:24 (Paris), the coordinator's slot; `Run-T1Control.ps1` (I-0119's zone tour), the ASUS
  `\\.\DISPLAY1`, offline, each Shebang save restored by hash (`restoration ok: True` eight times), `test-no-ai`, `world-pictures`,
  `rt-scene`, `rt-view`, 60 s and three looks. After: `build-t1c` (`d5d1f4271`), runs `i143-t1-after-m40`, `-m30`, `-m45`, `-m37`
  (03:10-03:15); before: a copy of the launcher's module built from `main` (`build-main`), runs `i143-t1-before-*` (03:15-03:20). No
  fault, no crash, no `graph_barrier_mismatch`. Three of eight walks lost their looks (the foreground was Explorer: after-m30,
  before-m40, before-m45), their pictures the arrival's view only. Not a measurement (no timing read).
- **The slices taken** (`native_rt_materials`, call 1200, before → after): Firelink 1,258 → 1,261 material slices, the High Wall
  4,708 → 4,729, Ariandel 4,578 → 4,754, Anor Londo 8,395 → 8,456; the named diffuses left unresolved 11, 7, 2 and 2. These are totals:
  that the deltas are ColDif's slices is INFERRED from the witness `native_rt_colour_body`, which logs the first row by body, outcome
  and zero colour and met `GXFlver_ColDif` alone in the four zones (kind 1, a material, albedo FC_DynamicDiffuseColor's 1, 1, 1, or 0, 0, 0
  at the High Wall, its block unwritten, INFERRED); no G-buffer Col, ColSh, ZFeather, EmiGlow or Emi slice met (the witness sits
  after the forward paths' return: the forward Col slices of m37, m40 and m45 are in `native_rt_forward_slice`, R6d's).
- **The control view**: `GXFlver_ColDif` at the High Wall, 45,405 pixels over 16 samples (about 0.3 % of the frame a sample):
  albedo, F0 and gloss all within 8 steps with every error and bias exactly 0, and the ambient's log2 error exactly 0
  (`ambient_close` 1.0), where every other family of the run has non-zero errors; before the tranche these pixels had no material
  and no row. An exact match beside a 40° normal gap points (INFERRED: the High Wall's witness logged a 1, 1, 1 and a 0, 0, 0 ColDif row,
  which slices make the pixels not shown) to a black surface on both sides (the witness's zero colour at the High Wall: FC_DynamicDiffuseColor's block unwritten, the raster's albedo 0 too) and a zero SH: the comparison does not tell the rule
  apart from « everything zero » (the final review's M2). The normal 40.1° off on average (7.6 % within 10°): the rays' shading
  normal is the vertex normal through the instance's rotation, flipped on a back face, as the programme makes it (GB0 =
  `normalize(v1.xyz)` flipped on `!SV_IsFrontFace`, v1 the NORMAL through VC_aObjMatrix); its cause not found. Before the tranche
  an unread hit gave radiance 0 (rt_reflect.hlsl), so this normal was not used; now ColDif's hits are lit with it in reflections
  and GI (a black albedo where the block is unwritten, as the raster). The control view's agreeing shares unchanged (Firelink 0.9975 → 0.9974, the High Wall 0.9544 → 0.9534, Ariandel
  and Anor Londo 0.9994 and 0.9996 both; the Firelink, High Wall and Ariandel pairs with different looks, one walk of each losing its
  looks).
- **The run's build**: `build-t1c` (`d5d1f4271`, its module's hash in every after-run's `baseline.json`); the merged code's
  behaviour changes after it (`2e7d873c3`: the rgb-only check, the emissive tally of any channel) were built and unit-tested
  (`build-t1d`), not run live: the runs' figures are `d5d1f4271`'s (its `emissive` counts the red-only tally's).
- **The per-walk check** (the first review's M2): `colour_remade` 0 at walks 600 and 1200 of each after-run (the row is written at
  walks 1 to 3, where no set exists yet, and every 600th): 8 walks, the risk of a set remade every walk not measured beyond them.
- **Stills** (D-0268): none composed, the family taken is about 0.3 % of the frame where it was met; the runs' `walk-*.png` and
  `world-*` pictures are kept beside their journals.

### Reviews at the merge

- **Final review** (fresh Opus, xhigh, `main...5ce7c7f15`): no High. M1 the records said the six other bodies were named by no
  MTD (Col has 36, ColZFeather 2): corrected (the Conclusion, STATE, the index). M2 ColDif's only live comparison is exact on every
  channel and cannot tell the rule from a black surface, and the UV and normal sources were not read: the six bodies' vertex
  programmes read (`evidence/I-0143/artifacts/vpo/`: UV0 × VC_TexScroll_0, NORMAL through VC_aObjMatrix, as the reference's;
  `2e7d873c3`'s comment); the comparison's limit and the normal now used in the rays recorded above; ColDif kept (its inputs the
  programme's, its colour the raster's; the normal's cause to find, tranche 2). M3 « colour_remade 0 in every walk » overclaimed:
  reworded (8 walks). L1 the unresolved diffuses per zone: corrected. L2 the RESULT's « Not merged », STATE's shortened full-control
  verdict (its gate's own INCONCLUSIVE restored after the integrity review's L3), status.json's time: corrected. L3 the per-walk check compared FC_DynamicDiffuseColor's .w (a global the G-buffer
  programmes do not read): the G-buffer entries compare rgb alone (`2e7d873c3`). L4 the emissive tally counted red only: any channel.
  L5 the ZFeathers resolved twice (the role loop, then the colour block) and `named_register` beside the Mul block's lookup: left,
  diagnostics and lookups only, one resolution kept by the rollback. L6 ColDif's transparent MTDs: recorded (Uncertainty). L7 the
  engine provider's call per candidate per walk: as the third step review's L3, Insufficient information (01_state.inc's « natively
  no parameter object exists » makes the branch likely unreachable, INFERRED); the repeated reads per placement left. L8 the stale
  comments and the test's slice count: corrected. L9 the counts by family are totals, their attribution INFERRED: stated above.
- **The code fixes' step review** (fresh Opus, high, `5ce7c7f15..2e7d873c3`): no High, no Medium. L1 to L3 the comments (ColDif's
  check, the emissive count's declaration, ColShZFeather's vertex programme not read): corrected. L4 a ColDif albedo .w or a Col
  emissive .w kept from the set's creation makes a revalidated set compare different in `RtSameMaterials` if the global at
  image+0x492994C moved (its records re-encoded, nothing visible changed): left, bandwidth only and rare. Built `build-t1d`
  (`2e7d873c3`), its unit tests passed.
- **Integrity review** (fresh Opus, `main...986b074cf` and this RESULT): no High, no Medium; the tests not weakened, no scene keyed
  rule, the before and after runs comparable, the numbers as the journals give them. L1 Col « not met » stronger than the journals
  (forward Col slices at m37, m40, m45): corrected. L2 the merged code not run live: stated (« The run's build »). L3 STATE without
  the gate's own INCONCLUSIVE: restored. L4 the albedo's source and the black-surface reading not marked INFERRED: marked. L5 the
  different looks for three pairs: stated.

### Merge

- Merged `5e3122249` (2026-11-25 04:00 Paris); the launcher's module rebuilt from `main`, its unit tests passed
  (`build-main-5e3122249.log`); start check `start-5e3122249` passed (04:20-04:21, 358 world frames, the arrival ready at 2.9 s,
  restored); Clear-DiskCache 1.2 GB (5 build folders older than 48 h), this tranche's own `build-t1`, `build-t1b`, `build-main` copy
  and cache deleted (`build-t1c`, the runs' module, and `build-t1d` kept for the rotation).

## Tranche 2 (branch `claude/r-i143-t2`)

### The bodies' real share (`evidence/I-0143/artifacts/share/`)

I-0063's scan crossed: each MTD's body (`mtd.tsv`), the FLVER materials naming it (`flver.tsv`), and the MSB parts placing those
FLVERs (`msb.tsv`), by `share.py` into `bodies.tsv` (181 bodies: MTDs, FLVER materials, meshes, placements by map piece, object and
character, maps). 77 bodies are named by no FLVER material of the scan (Dragon_FDP, the pom, SATTest, SandBlend, Rotten and
others): no rule is written for them. The scan's limits (`unmatched.txt`): the effect models of the ffxbnd are not in it (11 sfx
FLVER materials only: `GXFlver_ColZFeather`, counted 0 here, is Lightning Spear's s03000, I-0105, so its rule stays); maps without
their own FLVERs are matched to a sibling map (m31_01 to m31_09 and m31_90 through m31_00); 22166 of 65608 object placements and
the 140 Player rows, 3960 of 61085 map-piece placements, 361 of 2947 Enemy and 92 of 777 DummyEnemy rows are not linked to a
FLVER (every placement count below is a lower bound); characters spawned by events and the worn equipment are outside the MSB (Ghost's 4
placements and the eyes' 0 are undercounts). `Veill_Curtain` is named by no MTD of the game (the census's programme only):
dropped. The bodies the rays still read wrong or not at all, by placements:

- `GXFlver_ColDif`: 270 meshes, 1811 map-piece and 448 object placements, 28 maps; taken since tranche 1, its normal 40° off (below).
- `RockBlend_lightmap` (m50, m51: 1424 map-piece and 2 object placements) and `RockBlend` (m51: 188 and 7); refused by the gate.
- `Interior` (m37, Irithyll): 594 map-piece placements; an interior-mapped emissive atlas (below), a later tranche.
- `MultiBlend2_et1_em_lightmap` (m45, 511) and `MultiBlend2_et1_em` (m38 and m45, 419); `_em_Mask` and `_em_Mask2` (m38, 54 each):
  the emissive map blends (below; tranche 4: Mask2's pulse rows scrolled by FC_GlobalTime, `_em_Mask` no programme shipped).
- The characters' bodies: `FlowmapVertexOffset` (207 placements), `Fur_FDP` (82), `SAT_MultiBlend2_BlendOpacity_Equip_Cm` (76 and
  20 cloth), `C_ARSN_em` (60), `C_ARSN_cinder` (49) and `_em` (33), the Veill bodies (`Veill`, `Veill_cloth`, `Veill_NoLight`:
  about 130), `SAT_Equip_em` (56 meshes, the player's equipment); later tranches.
- `GXFlver_Sword`: 6 meshes, 83 object placements; its 8 MTDs all transparent (blend 2, 4 or 5). The eyes: `EyeIbl` 36 meshes (the player's), `EyeIbl_Bloody` 6 (7 placements).
- `ColDifSpcBumpEmiMulIblGhost` (306 meshes, 4 character placements) and `SSSEmiIblGlow_Bloody` (9 meshes, 24 placements) already
  pass the reference shape with R7b's emission: only their first layer is read (Ghost's t13 mask and t7 Mul not); left for
  workstream 12 with the emissive surfaces.

### The programmes read (`evidence/I-0143/artifacts/vpo/`, the census's `asm/`)

- `GXFlver_Sword_GBuf`: GB2, GB3 and GB4 zero (no albedo, no specular, no ambient), GB5 = t0 (row 0, UV0 scrolled by
  VC_TexScroll_0) × FC_DifMapMulCol; the falloff (1 − N.z + FC_Falloff_Offset, by the height fade, × the instance row's +7 .w) goes
  to o2.w always and to the .w of o0, o1, o3, o4 and o5 only when cbMtdParam +0x58 is set (else 0, 0, env/255, 1 and 0). Its vertex
  programme reads UV0 and NORMAL as the colour bodies' do. Its MTDs are all transparent: the raster draws it with a forward
  programme, not read, so no rule (the final review's M1).
- `GXFlver_EyeIbl_GBuf` (and `_Skin`): the skin's curve on t0 (sat(√t0 + FC_SkinMatchColor × t0.a)²) × FC_DifMapMulCol, t0 read at
  UV0 shifted by a parallax (normalize(B.z, T.z, N.z).xy × (t3.w × FC_ParallaxParam.x + .y): world-space vectors), bump t3, F0
  √t1, gloss (g_SpecularPower/256)² × bump.z, SH ambient; FC_ParallaxParam is the material's GX09 item. Small share (the player's
  eyes, a few pixels): not written this tranche.
- `MultiBlend2_et1_em` and `_em_lightmap`: two layers (diffuse rows 1 and 2, specular 5 and 6, bump 13 and 14), the mask t11 (row
  0) at UV × P2, the emissions t5 (row 3, layer 0's) and t4 (row 4, layer 1's), parameters P0 to P3 at cbMatDynParam 624 to 636
  (`_snp_0_float_0_0` to `3_0`). Specular, bump and emission take the masked weight w = sat((W − (mask + 0.01)·P0·(1 − W))·(1 + P1·COLOR.w));
  the albedo takes the weight without the mask, sat((W − 0.01·P0·(1 − W))·(1 + P1·COLOR.w)) (the plain `MultiBlend2_et1` takes the
  masked one for all four); the emission is lerp(t5, t4, w) × P3.
- `Interior`: albedo 0, F0 √t2, gloss from t4.z, bump t4; GB5 an atlas t3 of six faces sampled along the view vector in tangent
  space (interior mapping) × (1 − F0) × an snp colour (624 to 632), parameters at 640 to 656. For a ray the view vector is the
  ray's direction; left to a later tranche (workstream 12's windows, D-0307).

### ColDif's normal

A hypothesis, INFERRED, not traced. m30_00's MSB places ColDif FLVERs as map pieces (14 FLVERs) and objects (among them
`o304852_s` 51 placements, `o304815_s` 35, `o304816_s` 14, `o302050` and `o302052` 5 each, `o300499` 2; `o008960`, `o300390_s`,
`o302570`, `o309400` too). ColDif's programmes read their NORMAL as the reference's do (`gxflvershader__GXFlver_ColDif_GBuf.vpo.asm`:
(NORMAL − 127)/127 by the palette row NORMAL.w). A pose of more than one row makes an instance skinned in the rays (the walk at
m30 counts up to 285 skinned instances, `startup.jsonl`), and a skinned instance without frame rows takes its triangle's normal
(I-0119's known limitation): if the ColDif pixels in view are such instances, low-poly ones, 40° follows. Neither the pixels'
instances nor their pose rows were counted per family, and the FLVERs' vertex layouts were not read for this (an earlier wording,
« BLENDWEIGHT and BLENDINDICES » and « one map piece », and the commit `f76a45cb0`'s « traced », were not supported: the final
review's M2). Tranche 3's skinned frame is the test: ColDif's angle falls if this is the cause.

### The rule (`f0b494343`)

- `GXFlver_Sword` joins the colour bodies as `ColourEmitMtd` (`ColZFeather`'s rule: albedo 0, RtAmbientNone, its g_DiffuseTexture
  in the emissive role, the MTD's g_DiffuseMapColor its emission); the falloff is not in the record. Its MTDs, as `ColZFeather`'s,
  are all transparent: forward slices, their Fwd programme not read, so the G-buffer programme's rule (tranche 1's convention);
  without it the reference gate gave them an albedo the programme does not write. Only the shadow rays meet such a slice (when it
  casts, its alpha test alone): the view's rays (reflection, GI) trace the view bit, which a non-surface slice's keep lacks, and the
  forward rays pass over a record without a forward kind; no production ray reads its emission.
  Tranche 1's `ColSh`, `ColShZFeather`, `EmiGlow` and `Emi` (no MTD names them) lose their rules and their kind (`a8a0569df`).
- `MultiBlend2_et1_em` and `MultiBlend2_et1_em_lightmap`, by name: two layers (rows 1, 2, 5, 6, 13, 14 and the mask 0), rows 3
  and 4 their emissions, exactly the four snp parameters P0 to P3 from the generated words (refusal bit 128: row 3 or 4 missing).
  Layer 0's emission in the slice's emissive role, P3 its emissive colour, the second layer's record as the plain blend's, and a
  record after it holding layer 1's emission (`RtMaterialSlice::blend_emissive`, `RtRecordBlendEmissive`, 65536). The shader
  (`rt_material.hlsli`) lerps the albedo by the weight without the mask and the specular, bump and emission by the masked one, the
  emission read at `extension + layers - 1`. One of the two emissions not resolved or waiting (no stand-in drawn as light, D-0197), or P3 not above 0: no emission, both
  roles and their kept textures given back, the flag kept (the unmasked albedo weight); a word P0 to P3 not finite refuses the
  blend (bit 64). The blend
  witness row gains `emissive` and `p3`.
- Unit test `EmissiveBlend` (`rt_scene_test.cpp`): the flag, the extension, the extra record, a plain blend beside it; SameSlice
  tells the two apart.
- Not done here: the eyes (small share), `Interior`, the `_em_Mask` blends (FC_GlobalTime), the skinned instances' frame.

### Step review (`d1826c7da..f0b494343`; the fixes `bdf07d047`)

No High. M1: a waiting emission with the raster's white stand-in emits white × P3, where the comment said no emission: kept (the
raster's GB5 draws the same stand-in), the comment now says so. L1: one layer's emission view refused by the heap gave layer 0's
emission over the whole surface: Encode now drops the emission (the unmasked albedo weight kept). L2: the flag set without the
record after the layers would read another set's record: Encode clears the flag and the emission then (unit test). L3: P3 not
checked finite: no emission otherwise. L4: comments (the parameters' count, bit 64, the legend, Sword's falloff also in GB1.w):
fixed, the RESULT's Sword line too.

The fixes' step review (`f0b494343..bdf07d047`): no High. M1: `bdf07d047` did not build under /WX (a local hiding another): fixed in
`7058ef1ca`. L1: the shader's comment still described a lone layer 0 emission: now says Encode leaves both views or neither. L2:
Sword's falloff also reaches GB3.w and GB4.w when cbMtdParam +0x58 is set: the comment and the RESULT say so. L3: the collect's
refusals dropped the flag and with it the unmasked albedo weight: the flag and the record after the layers are kept, only the
emission is dropped. L4: P3 must also be above 0 (as R7b's colour). L5: a non-finite P3 is written `null` in the witness row; the
row still says nothing of the emission's fate (the witness precedes the textures' resolve): left. L6: the unit test now covers a
second emission without a view (flag kept, no emission view).

### Runs (`runs-t2.log`; `scripts/Run-T2Control.ps1`, `read_t2.py`)

`build-t2c` (`7058ef1ca`: the rule and the first step review's fixes), 194 PASS. The branch's head was not run live: the fixes'
step review's L3 to L6 and the reviews at the merge (`a8a0569df`, `347af4710`) came after every run. They change what an edge case
gives (no emission while a texture waits, a non-finite blend word refused, the four bodies no MTD names) and Sword's path back and
forth; at m45 nothing waited (pending 0) and no word was non-finite, so the same numbers are expected, unchecked. The « before » is tranche 1's after runs (`i143-t1-after-*`, the same flags). `i143-t2-after` m45, m30, m37
(05:16-05:20 Paris) and `i143-t2-after90-m45` (90 s, 05:23-05:24): clean exits, no crash, restored by hash, the game in the
foreground each time (the 90 s run's journal ends at the network stop without its `native_closed` row, exit 0).

- m45's first run: the map arrived late (its BLAS at 253 models up to frame 1860, 651 by 2460 at tranche 1), the walk's rows at
  600 and 1200 missing and the control view empty; the 90 s run measured.
- Both emissive blends caught at m45 (`why` 0, two layers, four generated words; P3 0.45 and 1, then 0.36 and 1 for other
  materials). `MultiBlend2_et1_em_lightmap` in the control view (call 2400, 3874 pixels): albedo share 0.65 (error 7.96), gloss 0.58
  (10.66), normal 0.70 (9.35°), ambient close 0.81; the plain `MultiBlend2_et1_lightmap` beside it 0.88, 0.95, 0.97 (2.11°). Their
  vertex programmes are the same instructions (`vpo/`), their pixel programmes differ only by the unmasked albedo weight and the
  emission: the gap's cause not found (the generated words per material, COLOR0's format and the mask's level unchecked).
  `MultiBlend2_et1_em` not in view. Emission is not compared (GB5 is not bound in `rt_view`).
- m30 and m37 against tranche 1: every family's errors within 1 but four of 2 to 24 pixels (the skin and face bodies: noise).
  `GXFlver_Sword` met at m30 as forward slices (`o001030` at tranche 1, `o001033` here), its witness row `material` false (its
  texture not taken: why not read), not in the control view.
- m45's tally against tranche 1's, at the same call (1200): `blends` 1447 to 2168 and `emissive` 206 to 927 (+721 each), pending
  0: the collect gave 721 more slices an emission (the table's records not checked).
- Stills (D-0268): none composed; the emissive blend in view is 3874 pixels of the control view's 1920×1080 (about 0.2 %).

### Reviews at the merge

The final review (`main...33b2d243a`, main `d1826c7da`): no High.

- M1, Sword made an opaque emitter though its 8 MTDs are transparent (forward slices, Fwd programme not read): its rule was removed
  (`a8a0569df`), then put back (`347af4710`) because without it the reference gate gives Sword the albedo its programme does not
  write (the fixes' step review M1); recorded with `ColZFeather` in Uncertainty, Sword's forward reading left (R6d's route).
- M2, ColDif's cause written « traced » with two unsupported facts (BLENDWEIGHT, « one map piece »): « ColDif's normal », the
  Conclusion and the index reworded as INFERRED, the facts corrected; the commit message `f76a45cb0` stays as written.
- M3, rules kept for bodies absent from the game: `ColSh`, `ColShZFeather`, `EmiGlow` and `Emi` (no MTD names them) removed with
  their kind (`a8a0569df`); `ColZFeather` kept, the census being wrong there (an effect model's body the FLVER scan does not reach,
  Lightning Spear's s03000, I-0105): the share section says so.
- M4, the emissive blends' gap untested: put first in « Suggested next step », with its two cheap checks.
- L1 Sword's falloff (o2.w always, the others only with cbMtdParam +0x58): checked on the disassembly, the comment and the RESULT
  corrected. L2 RockBlend's share: corrected. L3 the scan's limits: stated in the share section. L4 a refused emission kept its
  second role and kept textures: given back. L5 the flag on a record without a material: cleared. L6 P0 to P2 not checked finite:
  every word read must be finite (bit 64), the witness writes `null` for one that is not. L7 the unit test could not tell the roles
  apart: the mask and both emissions each their own texture and slot. L8 the records: the artifacts list, the layer numbering, the
  stills, the head's builds and the tally added; the shader's « both views or neither » holds with the shader's own gate (the
  extra record's view kept when the heap refuses layer 0's: no emission read then). L9 a waiting emission drawn from the white
  stand-in: no emission while either waits. L10 the CONTRACT's BloodBlend, `o000250` and the Dreg Heap's pink surface: not done in
  this tranche, recorded in « Suggested next step ».
- The fixes' step review (`33b2d243a..a8a0569df`): no High. M1, Sword without the table fell through the reference gate (albedo t0
  × g_DiffuseMapColor, the SH ambient): Sword back as `ColZFeather` (`347af4710`). M2, the reason given for Sword applied to
  `ColZFeather` too: both now under one stated convention. L1, Encode cleared the material flag on a refused view but not the
  emissive blend's: cleared. L2, the unit test proves the three slots distinct, not which texture sits in which (slots keyed by
  the texture's pointer, one shared SRV): left, the records' positions carry the order. L3, the GI comment named `ColZFeather`,
  which writes no G-buffer: `Col` alone.
- The second fixes' step review (`a8a0569df..347af4710`): no High. M1, the GI comment named `Col`, drawn forward, never a G-buffer
  pixel: the comment names no body. L1, the comment's rays for the transparent bodies (corrected again by the third review). L2, Sword tagged tranche 2, its TEXCOORD6 named. L3, a unit test case for
  a flagged slice without its diffuse view (neither flag). All in `ed413f5c9`.
- The third fixes' step review (`2c2efa4b6..ed413f5c9`): no High. M1, « met by the reflection rays » false: the reflection and GI
  rays trace `RtMaskViewBits` (rt_reflect.hlsl `TraceSurface`), which a non-surface slice's keep lacks; only the shadow rays meet the
  transparent bodies (when they cast), so their emission is read by no production ray (and the final review's M1, « kept in
  reflection and forward rays », did not hold either): the comment, « The rule » and Uncertainty corrected, tranche 1's line on
  ColDif's transparent MTDs too. L1, the GI comment: « no diffuse GI traced where GB2's albedo is 0 ». L2, the comment reflowed.
  All in the commit after `ed413f5c9` (comments only, no further review: its diff holds no code line).

The integrity review (`main...6407aa9a8`): no High. Medium, « Sword met in no run » was false (m30's forward slices `o001030`,
`o001033`, its witness row `material` false): corrected in « Runs » and Uncertainty. Low: the tally said records where it counts
the collect's slices; the head not run live was implicit; the scan's unlinked map pieces and enemies were not named: all three
corrected. The judge, the tests, scene-specific cases and the measures' work: nothing found.

`build-t2d` (`33b2d243a`, the head before the final review), 194 PASS; `build-t2e` (`a8a0569df`), 194 PASS; `build-t2f` (`ed413f5c9`), 194 PASS; `build-t2g` (`0c5446193`, comments since `ed413f5c9`), 194 PASS.

Merged into `main` as `0dc8d715d` (2026-11-25); the launcher rebuilt there, 194 PASS (`build-main-0dc8d715d.log`); start check
`start-0dc8d715d` passed (06:34-06:36 Paris, the arrival ready at 4.5 s, restored). Clear-DiskCache 1.7 GB (4 build folders older
than 48 h); this tranche's `build-t2`, `build-t2d`, `build-t2e`, `build-t2f` and `cache-t2` deleted (`build-t2c`, the runs'
module, and `build-t2g`, the head's, kept for the rotation).

## Tranche 3 (branch `claude/r-i143-t3`)

### The emissive blends' gap (`a80eb880a`; `runs-t3.log`, `scripts/Run-T3Control.ps1`)

Tools (test only): `rt-blend-em-plain.flag` reads an emissive blend as the plain one (no emission, its albedo by the masked
weight); the blend witness names a row by family and P0 to P3 (48 rows); the control view's classes picture draws an emissive
blend's agreeing pixels green. Build `build-t3a` (`a80eb880a`), its copy `build-t3a-plain` with the flag; runs `i143-t3a-m45`
(the rule) and `i143-t3b-m45` (the flag), 90 s each from the tranche 2 save (06:55-06:58 Paris, exit 0, no crash, restored).

- OBSERVED: the witness's first 48 rows (its cap, reached) name 26 `_em_lightmap` and 5 `_em` materials at m45, P0 0.1 to 5, P1
  0.5 to 5.5, P2 1 or 2, P3 0.05 to 1: no outlier among them.
- OBSERVED: `MultiBlend2_et1_em_lightmap` in the control view (call 2400): A albedo 0.535 (error 9.75), gloss 0.435, normal 0.547
  (13.0 degrees), 1930 pixels; B albedo 0.365 (error 23.0), gloss 0.551, normal 0.645 (10.8 degrees), 3317 pixels. The plain
  `MultiBlend2_et1_lightmap`: albedo 0.88 and 0.84, gloss 0.95 and 0.92, normal 0.97 and 0.96.
- OBSERVED: the programmes (the census's `asm/`): `_em_lightmap`'s GB2 (the albedo) lerps t10 and t6 by the unmasked weight, its
  GB3 (sqrt F0) t3 and t2 by the masked one, its GB0 and GB1.x (the bump, its z the gloss) t8 and t7 by the masked one, the same
  rows (cb1 1, 2, 5, 6, 13, 14, the mask row 0 at P2) as the plain programme; the two vertex programmes are identical
  (`vpo/`). The rays' code is the programme's.
- OBSERVED: every emissive-blend pixel was sampled between calls 600 and 1200 (serials 1860 to 2460), none after; the classes
  picture at serial 2100 shows them green as a patch of about 250 pixels of far ground through the doorway behind the character,
  where the plain blends are the near floor.
- INFERRED: the em rule is right (B's albedo, with the plain weight, is further); the gloss and normal gap, common to every channel
  and shared by both runs, belongs to these few far pixels (the rays' cone level against the raster's derivatives on a minified
  mask tiled by P2), not to the blend. Not shown: a near emissive blend in view. Their emission stays unmeasured (GB5 not bound in
  the control view).

### The skinned vertex frame

The skinned instances took their triangle's normal (`RtSurface::skinned`): no smooth normal, no bump. `rt_skin.hlsl` now writes,
after the positions, each vertex's NORMAL, TANGENT and TANGENT1 (slot 0: NORMAL R8G8B8A8_UINT or R16G16B16A16_FLOAT, the tangents
R8G8B8A8_UINT) rotated by the rows that place it as the vertex programmes rotate them (`_GBuf_Skin`: the blended rows' 3x3 after the
cancel's, TANGENT.w passed; rigid: its row; mode 3: the world row), normalised and stored as R8G8B8A8_UINT (12 bytes a vertex; an
element the slice lacks 0x7F7F7F7F, a zero vector). `RtSkinRecord` grows to 80 bytes (the elements' bytes and formats); the
frames' byte goes in the rows buffer's word before the instance's bases (`RtInstance::frames`, ~0 none); `RtMaterialAt` reads them
for a skinned instance without wind rows (a placed model moved by the wind keeps its placement's frame: no frames written). A NORMAL
in slot 1 or another format keeps the triangle's normal. Unit tests: `SkinRecords` (the elements kept or dropped), `SkinnedFrames`
(a rigid quad turned by its row, a blended triangle's half NORMAL halfway, a framed instance without frames).

Step review (`a80eb880a..46fa46f78`): no High, no Medium; five Low. L1 the material side and the cancel's order untested: a cancel
test whose two turns do not commute added (`dc1edd242`); the material side left to the live run below (the frames word and its
decoding read by every skinned hit there), no unit test. L2 the framed sub-test is RtSkinner's gate on a posed instance, not a
collected wind instance: its comment says so. L3 the frame normalised per vertex before the interpolation (the raster
interpolates the blended, unnormalised vector): kept, stated in the shader, the 8 bits need a unit vector. L4 stale comments
(RtInstance::frame, RtSkinRecords, the rows buffer in `rt_view.hlsl` and `rt_reflect.hlsl`): rewritten. L5 the cancel's and
mode 3's frame rest on the positions' rule, no cancel-reading or `_cloth` programme read: marked INFERRED in the code. The first
build (`build-t3b`) stopped on MSVC's C4456 (a shadowed `bytes`), which clangd did not report: fixed.

Run `i143-t3c-m30` (`build-t3c`, `46fa46f78` with the C4456 fix; 194 PASS; 07:15-07:17 Paris, 60 s, the close as every earlier
60 s run, restored), against tranche 2's `i143-t2-after-m30` (normal share, degrees): `GXFlver_SkinSSSIbl_Bloody` 0.62 to 1.00
(9.5 to 0.4), `SAT_Equip` 0.54 to 0.97 (12.6 to 1.6), `ColDifSpcBumpIbl|128` 0.41 to 0.86 (15.7 to 5.4), `ColDifSpcBumpTrIbl|128`
0.14 to 0.93 (27.2 to 3.4), `GXFlver_ColDif` 0.07 to 0.71 (39.6 to 8.2), `ColDifSpcBumpIbl_Bloody_Cloth` 0.24 to 0.97 (21.7 to 2.3),
`ColDifSpcBumpEmiIblGlow` 0.18 to 0.96 (24.3 to 2.4), `ColDifSpcBumpEmiIbl` 0.44 to 0.98; the placed families within 0.02 (their
code unchanged); albedo and gloss unchanged. ColDif's 40 degrees were its skinned instances' triangle normal: INFERRED (the
integrity review's L2: the before is `build-t2c`, mid tranche 2, the cameras differ, the after reached one check, the before two);
its remaining 0.29 not read.

### RockBlend (`7fa8a59f8`)

The programmes (OBSERVED: `RockBlend_lightmap_Gbuf.ppo` and `RockBlend_Gbuf.ppo` in the census's `asm/`, their `_Gbuf.vpo` read
with fxc into `vpo/`): the bump t3 (tiling row 13) overlaid per channel by a detail t2 (row 14), d >= 0.5 ? 1 - 2 (1 - b)(1 - d) :
2 b d, then x 2 - 1 in the vertex frame as every bump (x along B, y along T), its blue the gloss (GB1.x, no scale); the albedo
(GB2) t4 (row 1) lerped to t1 (row 2) by saturate((dot(N, D) - 0.01 P0 (1 - dot(N, D))) (1 + P1)), N the bumped normal; GB3
sqrt of a constant F0; GB4 the lightmap's (RockBlend_lightmap: t26, t27 at TEXCOORD1 / 2048 x atlasUvScaleOffset) or the SH's
(RockBlend), both x (1 - F0). The parameters are cbMatDynParam's `_snp_0_color_0_0` to `_0_2` (F0, bytes 624 to 632),
`_snp_0_float_0_0` (P0, 640), `_snp_0_float_1_0` (P1, 644), `_snp_0_float3_1_0` to `_1_2` (D, 648 to 656). The vertex programmes
rotate NORMAL (four floats) and TANGENT (uint8) by the vertex's palette row (`cb5[NORMAL.w + matricesData.x]`), taken as the
instance's world as for every placed family, so N and D in the world (INFERRED); TEXCOORD0 two floats / 2048, no scroll, as the map
blends'.

The rule: the collect takes the two bodies by name, only with rows 1, 2, 13 and 14 sampled and no other (26 and 27 apart), the
eight parameters named, used and the only `_snp_` ones used, read from the material's generated words at their own offsets
(finite); layer A's diffuse and the bump in the slice's roles, a layer record with B's diffuse, the detail in its bump role, F0
and P0 in its albedo, D and P1 in its emissive (not an emission); the flag `RtRecordRock` (no blend layers flag). The encode keeps
the flag and the material only with the four textures' views (else no material, never A alone). The shader overlays the detail,
bumps N, lerps the albedo by the weight and takes F0 from the layer record. RockBlend_lightmap's lightmap UV is read as the
lightmapped blends' (before: its ambient counted missing). A witness (`rt-view.flag`, `native_rt_rock_shape`): the parameters by
family. Unit test `Rock` (the probe on the quad): D toward the normal gives B's albedo, away from it A's, at half with P0 50 and
P1 1 half of each; F0 the constant, the gloss the bump's blue; B's view missing: no material. The overlay itself is not tested
(the probe's quad has no vertex frame).

Step review (`d24eb49a2..7fa8a59f8`): no High; one Medium, five Low. M1 a texture of the four not resolved kept A's diffuse (a
material of A alone, or B's layer empty): the collect now keeps the four or none (a texture still loading keeps the set pending).
L1 the test's detail could not show an overlaid blue: its blue is 1 now, the gloss stays the bump's only if the overlay leaves the
blue alone. L2 a rock without UV0 or with a row's tiling unwritten was taken: refused (witness bits 16 and 32). L3 the bumped normal
computed twice (once for the weight, once for the surface): left, one more `RtBumped` per rock hit for one code path. L4 the
witness's statics not in `thread-affinity-allow.json`: left, the checker does not scan `NativeRtSliceMaterial` (its other witnesses
are not listed either) and the set is under its lock. L5 the comment named the instance's rows for the palette row: reworded,
INFERRED. The fixes are in the next commit, with Interior.

Runs (`runs-t3.log`, 07:48-07:51 Paris, restored): `i143-t3d-before-m50` (`build-t3c`) and `i143-t3d-after-m50` (`build-t3d`,
`7fa8a59f8`, 194 PASS). The witness caught both RockBlend_lightmap materials met (F0 0.04, P0 2, P1 5, D (0, 0.5, 0) and (0.1,
0.2, 0); why 0). The after run's rays arrived late (8.5 s against 6.0) and its control view reached no check (fewer than 600 calls
in 60 s), as `i143-t2-after-m45` once did: no comparison; rerun at 90 s.

Run `i143-t3e-after90-m50` (`build-t3e`, `4f1283b4d`, 195 PASS; 08:05-08:07 Paris, 90 s, restored) against `i143-t3d-before-m50`
(samples, then the shares within tolerance): `RockBlend_lightmap` 0 to 1.32 M samples (albedo 0.97, gloss 1.00, normal 0.98, 1.2
degrees), the third family of the view by samples; the other families within 0.05 (`MultiBlend3_et1_lightmap`'s normal 0.96 to 0.92
and albedo 0.88 to 0.84 on other camera frames: the rays arrived later, the frames compared differ). The Dreg Heap's large surface
without a material (I-0119 R3c's « pink » one, its hue the instance's) is INFERRED to be RockBlend_lightmap's: the zone's largest
family that had none (1424 map-piece placements); the two runs' pictures are not at the same camera (`rock-m50-traced.png`).

### Interior

The programmes (OBSERVED: `Interior_Gbuf.ppo` in the census's `asm/`, `Interior__Interior_Gbuf.vpo` read with fxc into `vpo/`):
albedo 0; F0 t2 (row 2); the bump t4 (row 0) the normal, its blue x (FC_SpcParam.x / 256)^2 the gloss; the ambient the SH's x
(1 - F0); GB5 (the emission) the atlas t3 (row 1, untiled) at the interior mapping's coordinate x (1 - F0) x `_snp_0_color_0_0`
to `_0_2` (624 to 632). The mapping: the view vector in the frame (B, T, -N), its xy scaled by the rooms' tiling `_snp_0_float2_1_0`,
`_1_1` (652, 656) and offset by the bump's xy x `_snp_0_float2_0_0`, `_0_1` (644, 648); the room's cell frac(tiling x UV0); the
nearest of the side, floor and ceiling walls, or the back wall at `_snp_0_float_3_0` (640) along z (5000 when the view leaves);
each face a sixth of the atlas's column. `_snp_0_color_0_3` is declared, not used (eight `_snp_` used). The vertex programme: UV0
int16 x VC_TexScroll / 2048 (the reference's), NORMAL and TANGENT uint8.

The rule: the collect takes the body by name, only rows 0 to 2 sampled, the eight parameters named, used and the only `_snp_` ones
used, read from the generated words (finite), UV0 read, rows 0 and 2 written; the bump, F0 and the atlas all resolved or none; the
slice an emission-only material (albedo 0, the gloss scale kept) with the flag `RtRecordInterior` and one layer record (the offset
scale and the tiling in its albedo, the depth in its emissive's x). The encode keeps the flag and the material only with the three
views and the layer record. The shader (`RtInteriorUv`, the programme's instructions in order) samples the atlas along the ray, its
level from UV0's density x tiling / 6 (INFERRED: the raster takes its derivatives); no frame (no tangent): no emission. A witness
(`native_rt_interior_shape`). Unit test `Interior` (the records): the flag, the layer record, the colour and gloss scale; without
the bump's or F0's view or the layer record, no material. The mapping itself is not unit-tested (the probe's quad has no vertex
frame); the windows as light sources stay workstream 12's.

Step review (`7fa8a59f8..4f1283b4d`, RockBlend's fixes and Interior): no High; one Medium, five Low. M1 a stand-in atlas (a
texture bound with no data, the white fallback) kept the flag and emitted a flat colour: a stand-in among the three now leaves no
material and the set pending (D-0197, the emissive blends' rule). L1 the atlas sampled twice per hit (at UV0, then at the mapping's
coordinate): sampled once. L2 the rows taken by their remap without the programme's registers: Interior's rows 0, 1, 2 must be at
t4, t3, t2 and RockBlend's 1, 2, 13, 14 at t4, t1, t3, t2 (witness bit 64). L3 the frame's comment not INFERRED: reworded as
RockBlend's. L4 an Interior slice without a vertex frame keeps its material, black in the rays (albedo 0, no emission): left, the
programme's own result without the frame is undefined and a hit is more honest than a hole in the façade; the m37 run counts it.
L5 the atlas's missing view untested: a fifth slice in `Interior`. The reviewer checked `RtInteriorUv` against the programme
instruction by instruction (the comparisons, the constants, the parameters' offsets, the view vector's sign): held.

Runs `i143-t3e-before-m37` (`build-t3d`) and `i143-t3e-after-m37` (`build-t3e`, `4f1283b4d`: before the step review's fixes; 08:07-08:10
Paris, 90 s, restored): `Interior` 0 to 10752 samples, albedo 0.9997, gloss 0.996, normal 0.997 (0.3 degrees); the slices with an
emission 5 to 572 (Interior's albedo is 0 by its rule and in GB2: that match says nothing); the large families within 0.01, small
ones moved 0.03 to 0.04 (`ColDifSpcBumpDOL|128` normal 0.842 to 0.884, `ColDif|128` albedo 0.437 to 0.471). Sixteen Interior
materials named by the witness (its cap), all caught (why 0): colours 0.05 to 7.5, depths 0.5 to 2, offsets 0.05 to 1, rooms (1,
1), once (0.4, 1) and once (0, 1) (a zero tiling: its cell frac(0) = 0, the mapping's walls by the view alone). The emission itself
is not compared (GB5 is not bound in the control view). Both 90 s m37 runs ended with the game's own exit 0 (`closed` 0), the 60 s
ones and the m50 runs with the controller's close: the two builds alike, not this tranche's (not read).

### The characters' bodies (tranche 2's share)

The programmes (OBSERVED, the census's `asm/` and `shapes.tsv`, the vertex programmes in `vpo/`): `C_ARSN_cinder`,
`C_ARSN_cinder_cloth`, `C_ARSN_em`, `C_ARSN_cinder_em`, `C_ARSN_cinder_em_cloth`, `SAT_Equip_em` and `SAT_Equip_em_cloth` sample
the diffuse row 5, the specular row 3 and the bump row 4 as SAT_Equip (their textures named `_snp_0_Texture2D_<row>`), at UV0
scrolled (`C_ARSN_cinder_Gbuf_Skin.vpo` the same instructions as SAT_Equip's). The C_ARSN bodies multiply the diffuse by
FC_DifMapMulCol and the bump's blue by (FC_SpcParam.x / 256)^2 (the reference's scales); SAT_Equip_em neither (SAT_Equip's). Taken
by the equipment's rule (the three rows or no material), the C_ARSN ones keeping the MTD's colour and gloss scale. Not applied:
the blood decal (the equipment's convention) and their GB5 (the embers' rim glow, its noise and atlas by FC_GlobalTime, C_ARSN_em's
row 6 x two parameters): taken in tranche 4. Not taken: `Fur_FDP` (5 x a colour x two textures' product), `FlowmapVertexOffset` (two
flow-distorted samples blended by time), `SAT_Equip_Veill` and `Veill` (a view-dependent falloff between a colour and the
texture), `Veill_NoLight` (an emission of the same falloff), `SAT_MultiBlend2_BlendOpacity_Equip*` (a two-layer blend by a mask
and the vertex alpha): each its own shape, none in the record's. The control view met none of these bodies in the witness runs
(no material check row in `i143-t1`, `t2`, `t3` at m30, m37, m40, m45, m50): the rule rests on the programmes.

Step review (`4f1283b4d..02495c8cf`, Interior's fixes and the characters' rows): no High, no Medium; four Low. L1 the rows witness's
32 keys too few for thirteen bodies: 64. L2 the Interior witness said caught for a slice refused as a stand-in: its key and row carry
`material` now. L3 the comment said every C_ARSN vertex programme is SAT_Equip's: C_ARSN_em's differs but for its UV0 path, the
cloth and cinder_em ones not read: reworded. L4 the test's comment lagged its fifth slice: rewritten; the collect's stand-in and
register checks have no unit test (the collect is not unit-testable today): left. Its observation: `chosen != 0` is also the `_l`
package (the texture's own low-resolution data), so an Interior piece whose full package never streams lost its whole material
(its emission held the material) while the raster draws it from `_l`: changed at the merge (the final review's M2, below).

### The CONTRACT's leftovers

- `o000250` (m37's commonest object, 74 placements; CENSUS-BTL-FAMILIES): its `native_rt_skin_unsupported` row (`shape`, no
  family) is a first sighting before the raster admitted its layout's programmes. The skinned counter (`native_rt_skin`'s
  `unsupported`) falls at m37 from 100 at call 600 to 0 at call 1200 (`i143-t2-after-m37`): every skinned slice's count, not
  `o000250`'s alone, so taken once admitted is INFERRED for it (the final review's L6). The
  lasting refusals elsewhere (m45 41 slices through call 2400, m40 9, m30 3, m50 1) are not named by that witness (its first 32
  sightings only): it now names again a slice still refused 600 walks after its first (`"still": true`), for the next runs.
- BloodBlend (4 object placements, no map piece) and the Sand blends (3 placements): below a measurable share, no rule (the
  CONTRACT's exit). `_mt1` (14), `_p_lightmap` (47, a parallax blend), `_em_Mask` and `_em_Mask2` (54 each, m38, scrolled by
  FC_GlobalTime): left, recorded here.
- The transparent bodies' forward programmes (OBSERVED, read with fxc into `vpo/`): `GXFlver_ColZFeather_Fwd.ppo` is
  `GXFlver_Col_Fwd.ppo` but for its colour, FC_DifMapMulCol (the MTD's) in place of FC_DynamicDiffuseColor, and its alpha x the soft
  volume's depth fade (FC_SoftVolume against the depth buffer); its vertex programmes `_Fwd` and `_Fwd_Skin` are Col's, instruction
  for instruction. Its drawn colour is t0 x FC_DifMapMulCol x mulCol: the record's emission (the G-buffer rule's t0 x the MTD's
  colour) without the instance's mulCol and the soft volume. `GXFlver_Sword_Fwd.ppo` samples no texture: a view falloff between
  FC_Falloff_InsideColor and FC_Falloff_OutsideColor (FC_Falloff_Offset, FC_Falloff_EdgePower), faded by FC_Falloff_HeightFade, x
  mulCol, fogged: its record's emission (t0 x FC_DifMapMulCol) is not what the raster draws. Neither is made a forward record (the
  forward records serve the sky's layers behind a reflection ray that met no surface). For workstream 12: ColZFeather's record
  emission is its forward colour up to mulCol and the soft volume; Sword's record must not be counted as a light source.

### Stills (D-0268)

`stills-m30-2700.png` (the High Wall, `i143-t2-after-m30` left, `i143-t3c-m30` right) and `stills-m50-2700.png` (the Dreg Heap,
`i143-t3d-before-m50` left, `i143-t3e-after90-m50` right), each the displayed frame above the traced albedo, at call 2700: the
control runs' camera is not the same at the same call (the player's start and the camera differ between runs, every pair
checked), so they show the families in the rays, not a before and after of one view. Same-camera stills need a run that holds the
camera: tranche 4's runs.

### Reviews at the merge

- **Final review** (fresh Opus, xhigh, `main...fbfd7ae03`): one High, three Medium, eight Low. H1 the records closed the step on
  the CONTRACT's success while its second clause (the emissive families in the rays) is not met (the `_em_Mask` blends, the
  bodies' GB5) and the bodies of their own shapes are its Refuted exit: the step kept open, tranche 4 named (the Conclusion,
  STATE, ROADMAP, the index, status.json). M1 RockBlend kept the raster's white stand-in (a texture bound with no data) as one of
  its four textures: the resolve now marks a stand-in apart (`slice_fallback`), and a stand-in among the four leaves no material,
  the set pending. M2 Interior took the `_l` package (the texture's own low-resolution data) as a stand-in and lost its whole
  material: only the white stand-in refuses it now, the `_l` package taken as the raster draws it; the emissive blends the same
  (their emission no longer dropped for `_l`). M3 the stills: composed, their limit stated (above). L1 the cancel's order OBSERVED
  in the `_Gbuf_Skin` programme (SAT_Equip's and C_ARSN_cinder's are byte for byte one): the code's comments and the Uncertainty
  reworded. L2 Rock's bumped normal computed twice per hit:
  once now; the third `_snp_` lookup beside `generated_words` and the blends' `offset_of`, and the two witnesses alike: left
  (merging them changes the plain blends' path for no reader's gain). L3 the `rt-blend-em-plain.flag` tool after its A/B: removed.
  L4 Rock refused only without B's diffuse in the test: three record-only cases added (A's diffuse, A's bump, B's bump); a CPU
  copy of `RtInteriorUv` not added (it would test the copy; the step review read the function against the programme instruction by
  instruction). L5 the Conclusion read as an emission measured: reworded. L6 `o000250`'s OBSERVED on an aggregate counter:
  INFERRED. L7 a zero rooms tiling gives the atlas level 0 and divides by zero in the mapping: left, the programme's own arithmetic
  (the raster does the same) and a material met at m37 has rooms (0, 1) (the witness capped at 16 rows). L8 the commits
  `02495c8cf` to `7639a254e` do not build (C4457), and `build-t3g` was a cached build: `build-t3h` (`62f1cb261`) complete, its
  unit tests passed (the PASS lines as `main`'s, the new Rock cases among them).
- **The fixes' step review** (fresh Opus, high, `fbfd7ae03..62f1cb261`): no High, no Medium; four Low. L1 the stand-in flag also
  takes the white of a name the game binds with no data for good (`dummy128`, a `SYSTEX_Dummy*` not found), which RockBlend now
  refuses for good, its set remade every 30 walks: left, the journals of the t1 to t3 runs (1093 white-fallback rows) name no
  RockBlend MTD and only Interior's register t1, which its programme does not sample. L2, L3 stale comments (the test's four sets;
  the resolve's « drawn »; `_l` called a stand-in): corrected. L4 no unit test of the collect's stand-in rules: left (the collect is
  not unit-testable today).
- **Integrity review** (fresh Opus, `main...62f1cb261` and this RESULT): no test weakened, no scene-keyed rule, no work cut during a
  measure. M1 the m45 A/B stated as settled while its runs sampled other pixels of other frames: the Conclusion now INFERRED with
  why. M2 the head not built nor run when written: `build-t3h` since, not run live (the Conclusion). L1 the witness counts (35 and
  6; five Interior materials) above the journals' capped rows: corrected (26 and 5 of 48; sixteen). L2 the m30 frame's OBSERVED
  across builds, cameras and checks: INFERRED. L3 Interior's albedo match trivial, small families moved 0.03 to 0.04: stated. L4
  the PASS counts (194 against 195: the same lines as `main`'s) and the two byte-identical vertex programmes: noted here and above.
- **The merge** (`a7df0c990`, 2026-11-25): the launcher rebuilt from `main` (`build-main-a7df0c990.log`, its unit tests passed);
  the start check `start-a7df0c990` passed (343 world frames, the RT self-test passed, no refusal, restored by hash); the disk
  rotation deleted nothing (no build folder older than 48 h to remove).

## Tranche 4 (branch `claude/r-i143-t4`)

### The rule (`41cf9e116`, `f52bfdc1a`, `5b1920c56`)

- **The pulsed emissive blends** (OBSERVED, `MultiBlend2_et1_em_Mask2_Gbuf.ppo` and its `_lightmap`, read 2026-11-25; the Mask2
  `_Gbuf.vpo` in `vpo/`, its inputs INFERRED the plain emissive blend's, whose vertex programme is not stored): the plain emissive blend's emission x a pulse, lerp(row 11's .x at
  UV + T (P7, P8), row 8's .x at UV + T (P5, P6), a² (3 - 2a)) for a = |2 frac(P4 T) - 1|, T FC_GlobalTime (cbPerFrame +0xB0,
  `cb9[11].x`), P4 `_snp_0_float_4_0` and P5 to P8 `_snp_0_float2_0_0` to `_1_1`, right after P3. A record after the emission's
  (`RtRecordBlendPulse`), its views rows 8 and 11; a missing one leaves no emission, the rest of the material kept.
- **`MultiBlend2_et1_em_Mask`** (the other MTD of `m38_00_00_00_004006`) names a programme the game does not ship (I-0063's
  programme cache; the journals' `native_model_programs_by_name` resolved false): the native raster draws nothing of it, its
  admission taking the same build (read in the code; what the original draws for that MTD not observed: matching it INFERRED). Its slices now answer no ray (keep 0, the instance non-opaque) instead of a neutral grey surface
  (`unbuilt`, counted and named by `native_rt_unbuilt_slice`); a failure recorded for its layout keeps them hidden, whatever the
  registry's generation, through a retry the build budget defers or the admission's gate skips, until a build succeeds or the
  record is purged (two revalidation periods without a retry, or a load); the retry gated by the generation and the expiry.
- **The bodies' GB5** (OBSERVED, the census's `asm/` and `vpo/`): `C_ARSN_em`'s glow (row 6 x Pg x the MTD's Mg), and the embers'
  rim of `C_ARSN_cinder`, `C_ARSN_cinder_em`, `SAT_Equip_em` and their `_cloth` twins (their pixel programmes byte for byte the
  twins'): rim = max(0, 1 - pow(max(sat(N.-dir) + Mf, 0), Mp)) x the atlas (row 0, level 0) at (noise (row 1) x Mn + frac(Mt T),
  clamp((1 - TEXCOORD1.x) x Mv, Mlo, Mhi)) x Pr x Mr x (1 - sat(lum(F0) x Ms)), N the bumped normal. The MTD values by the names
  the raster's fallback gives them (`ProduceMtdParams`; INFERRED that no SPX declaration writes them otherwise), Pg and Pr the
  material's generated words. A layer record (`RtRecordRim`); a part missing or a stand-in emits nothing (the material kept).
- The shader reads the game's time: `RtMaterialAt` takes it, the reflect and GI passes give `frame.time` (FC_GlobalTime), the
  control view and the probe 0 (they do not show emission). Unit test `PulseAndRim` (seven slices, 19 records).

### Step review (`44b553d75..41cf9e116`; the fixes `5b1920c56`)

Fresh Opus, high: no High; two Medium, seven Low.

- **M1** Pg and Pr are the authored generated words, while the raster animates them (`AnimateModelGeneratedParameters`,
  `09_model_admission.inc`: « the embered armour's cinder glow », `_snp_0_float_4_0` is Pr) and 22E930 may write them per draw:
  the rays keep the authored value for every placement. Left, recorded INFERRED in the code: workstream 12's (its emitters' values
  read at each walk as FC_DynamicDiffuseColor's), below.
- **M2** the same rim sits in SAT_Equip, SAT_Equip_cloth, SAT_Equip_SSS(_cloth), SAT_Equip_Df, the Veill and Dragon_FDP bodies and
  c5280LastBoss_em (the census's `asm/`), the commonest armour among them with a material and no rim. Left, recorded in the code:
  their rim needs M1's animated Pr (INFERRED 0 unless embered) and their MTD names read; workstream 12, below.
- **L1** a slice known unbuildable became grey when its retry was deferred by the budget: `known` keeps it hidden, the record kept
  one revalidation period past its expiry. **L2** a comment trailed `rim`: its own line. **L3** `41cf9e116` does not build (C4456):
  `f52bfdc1a`. **L4** the `_cloth` bodies' TEXCOORD1 pass-through unread and a stale comment: INFERRED in the code, reworded.
  **L5** the MTD values derived a second time beside the plan's `mtd_variables`: left (per set make, not per walk; the plan's words
  are the same fallback). **L6** the blend witness keyed by P0 to P3 hid pulse rows: keyed by P0 to P8. **L7** a comment omitted
  the census surface's 0: named.
- **The fixes' step review** (fresh Opus, high, `41cf9e116..5b1920c56`): no High; one Medium, three Low. M1 `known` asked the
  failure's registry generation, which moves at every shader, effect and material admitted: a known slice turned grey on a
  deferred retry after any bump. `known` now asks the record and its layout alone, the generation kept in the retry's gate
  (`refused`). L1 the comment's « their Pr animated » did not tell the left bodies from the taken ones and stated it unread:
  « their MTD names not read », the animation INFERRED. L2 a known slice turned grey when the admission's gate skipped the build:
  hidden. L3 the blend witness's key prints six digits and leaves out the refusal: left (a witness of shapes, its `why` in the row).
- **The second fixes' step review** (fresh Opus, high, `5b1920c56..ea23124ca`): no High, no Medium; two Low. L1 the record is
  purged two revalidation periods after the failure, retried or not, and a load clears them all: a slice starved of budget that
  long turns grey again; the comment claimed hidden until a build succeeds: reworded to that bound (unlikely, about 600 walks of
  starvation). L2 two chunks may retry one layout in the same walk (older code): left, the walk's budget bounds it.

### Runs (`runs-t4.log`; `scripts/Run-T4Control.ps1`, `read_t3.py`)

Six runs of 90 s, 2026-11-25 10:36 to 10:45 (Paris), the ASUS, offline, each restored by hash, no crash: before and after at
m38 (the Smouldering Lake's Demon Ruins bonfire, save `eta-r11c-smouldering-20261110-085415`; before `build-t3h`, after
`build-t4b`), m50 (before `build-t3c`) and m30 (before `build-t2c`), the camera held (`-Look ''`: the displayed frames of a pair
differ by 1 to 3 levels at call 2700). These runs are `f52bfdc1a`'s: the fixes after it (the unbuilt slices' `known`, the
purge) were not run live.

- **m38**: `native_rt_blend_shape` caught MultiBlend2_et1_em_Mask2 (P0 to P2 [1, 3.15, 1], P3 9, P4 to P8 [0.2, 0.001, 0.001,
  -0.001, -0.001]); `native_rt_unbuilt_slice` named `m38_00_00_00_004006`'s MultiBlend2_et1_em_Mask; `native_rt_glow_shape`
  C_ARSN_cinder and its `_cloth` taken (why 0, Pr x Mr 2; Mt, Mn, Mv, Mlo, Mhi, Mf, Mp, Ms [0.03, 1, 1.2, 0.1, 0.9, 0.6, 2, 1]). The emissive materials (the counter now counting the rim slices too, which have no rgb emission; the
  rise's split between the Mask2 emissions and the rims not measured, most of it INFERRED the rims as the slices rose by 21) 157 to
  362, the unbuilt slices 21, the slices 1649 to 1670; the control view's families within 0.0007 (`read-t4-m38.txt`). The green roots in view are the
  plain MultiBlend2_et1_em (the Mask2 slices not in view at that camera); the emission itself is not compared (not in the control
  view).
- **m50**: RockBlend_lightmap 0 to 429574 samples (albedo 0.84, gloss 0.998, normal 0.92, 4.55 degrees), where before showed a
  surface without a material; the other families within 0.005. Against tranche 3's 0.97, 0.98 and 1.2 degrees (`build-t3e`, another
  camera, before its stand-in rule and Rock's single normal): lower; whether from the camera or those fixes not separated
  (tranche 5: the head at both cameras).
- **m30** (the skinned frame against `build-t2c`, before it): SkinSSSIbl_Bloody's normal 0.62 to 0.998 (9.43 to 0.42 degrees),
  SAT_Equip 0.55 to 0.97, ColDif 0.08 to 0.65 (39.9 to 9.1 degrees), Bloody_Cloth 0.20 to 0.97, ColDifSpcBumpTrIbl|128 0.13 to
  0.92, ColDifSpcBumpIbl|128 0.40 to 0.86; the placed families within 0.01 to 0.02.

### Stills (D-0268)

`stills-t4-m38-2700.png`, `stills-t4-m50-2700.png`, `stills-t4-m30-2700.png`: the displayed frame before | after above the traced
albedo before | after, at call 2700, one camera per pair (tranche 3's limit lifted).

### Refuted: the bodies of their own shapes

`Fur_FDP` (5 x a colour x two textures' product), `FlowmapVertexOffset` (two flow-distorted samples blended by time),
`SAT_Equip_Veill` and `Veill` (a view-dependent falloff between a colour and the texture), `Veill_NoLight` (an emission of the same
falloff) and `SAT_MultiBlend2_BlendOpacity_Equip*` (a two-layer blend by a mask and the vertex alpha): each a shape the record
cannot express without a new one (the CONTRACT's Refuted exit), a design step each; none met by the control view in the witness
runs (tranche 3). `_mt1` (14 placements) and `_p_lightmap` (47, a parallax blend): their programmes read in tranche 5, taken or
refuted (the final review's L7).

### Reviews at the merge

- **Final review** (fresh Opus, xhigh, `main...25acbd776`): no High; two Medium, ten Low. M1 Pr and Pg taken as authored while
  the raster animates them (AnimateModelGeneratedParameters, a writer read: not the Insufficient-information exit the records
  named), and SAT_Equip's rim not taken: step 3 kept open, tranche 5 named (the Conclusion, the Suggested next step, STATE,
  ROADMAP, the index, status.json); its « SAT_Equip_em not in the table » does not hold (`glowing[]` has it and its `_cloth`).
  M2 the head's fixes not run live and `build-t4d` not in the records: both stated (the Conclusion, Runs, Evidence). L1 the rule's
  « known this generation » stale: rewritten. L2 « within 0.0005 »: 0.0007 (ColDifSpcBumpIbl|128's albedo, `read-t4-m38.txt`).
  L3 the rim's base clamped at 0 where the programme's pow gives NaN, written 0, for a negative base (Mf < 0; m38's Mf 0.6): tranche
  5. L4 the pulse's flags kept when only its views are missing (the shader emits nothing then): tranche 5. L5 the generated words,
  the weights' formats and the MTD values looked up in two or three places: tranche 5 (one helper each). L6 tranche 2's and 3's
  « scrolled by FC_GlobalTime » lines: corrected to tranche 4's account. L7 `_mt1` and `_p_lightmap` without an exit: tranche 5.
  L8 the vertex programmes « byte for byte » with the plain one's not stored: narrowed (here and in the code, INFERRED). L9 a reused
  walk keeps the last input's time (the pulse and rim frozen up to the 2 s reuse window): tranche 5. L10 the glow paths never met
  in play: stated (the Uncertainty, since the integrity review's M1), an embered witness in tranche 5 if a save holds one.
- **Integrity review** (fresh Opus, `main...815122a5d` and this RESULT): no test weakened, no scene-keyed rule, no work cut during
  a measure; no High, three Medium, five Low. M1 the L10 answer pointed at an Uncertainty line that was not there, the glows and
  SAT_Equip_em's rim never met in play: written (the Uncertainty, the Conclusion, STATE). M2 RockBlend's 0.97 and 0.98 (tranche 3)
  beside the held camera's 0.84 and 0.92 unreconciled: both stated, the cause not separated, tranche 5. M3 the emissive counter
  now counting the rim slices, unstated: stated with the rise's split unmeasured. L1 STATE's « step 3's last »: corrected. L2 « Met
  in play » for the Mask2 blend: its shape caught (the witness writes before the views resolve). L3 m50's other families « within
  about 0.002 »: 0.005. L4 tranche 3's integrity line « not run live (the Conclusion) »: that Conclusion sentence was replaced, its
  head `build-t3h` since run as tranche 4's before at m38 (its module hash). L5 « the raster draws nothing » is the native raster's,
  read in the code: the original's not observed, matching it INFERRED.
- **The merge** (`237ffa5d8`, 2026-11-25): the launcher rebuilt from `main` (`build-main-237ffa5d8.log`, 194 PASS); the start
  check `start-237ffa5d8` passed (346 world frames, no refusal, restored by hash); the disk rotation deleted 4 build folders older
  than 48 h (1.7 GB).

## Tranche 5 (branch `claude/r-i143-t5`)

### The rule (`ab5d6e5d5`, `96f11abe3`, `59d61283a`)

- **The bodies' Pg and Pr as the raster binds them** (tranche 4's final review M1): the glow's Pg and the rim's Pr are the
  cbMatDynParam words the raster's main-view model admission last bound for that entity's mesh (`09_model_admission.inc`: the
  generated words after AnimateModelGeneratedParameters, the damage, wet and phantom writes and 22E930's generator values),
  published by every main-view admission whatever its record's outcome (`native_admitted_meshes`, `08_model_programmes.inc`: a
  cloth part or a streamed model keeps no record), matched by the mesh's ordinal and engine material and the candidate's model;
  with none the material's authored generated word, as before. Checked at every walk as FC_DynamicDiffuseColor's colours are
  (`NativeRtMaterialEntry::glowed`): a changed word makes the set again (`glow_remade` in the walk's log, beside
  `colour_remade`). A model's set is shared by its entities while an entity's words are the set's (or it has none admitted); an
  entity whose words differ takes a set of its own (its key {entity, channel + 2}), so the player and an NPC in the same armour,
  one embered, each see their own words without a set by entity for armours whose words agree (the final review's M1). The
  remakes for a changed word and the entities' own sets are counted since the start (`glow_remade_total`, `glow_entity_made` in
  the walk's `native_rt_materials` row), the glow witness logs Pr and Mr, and a mesh the admission bound at another LOD than the
  rays' LOD 0 is found by its engine material (INFERRED the same words: they come from the material's parameter animations). Pr is checked only where a rim can be apart from it (its rows, values and TEXCOORD1,
  Mr not 0), and a rim at Pr x Mr 0 carries no layer.
- **SAT_Equip's rim** (tranche 4's step review M2; OBSERVED, the census's `SAT_Equip_Gbuf.ppo`, `SAT_Equip_cloth`,
  `SAT_Equip_SSS` and `SAT_Equip_SSS_cloth` programmes, I-0119's `asm/`): the instructions of SAT_Equip_em's rim, their registers
  one lower, the same `_snp_` names (Pr `_snp_0_float_4_0`, rows 0 the atlas and 1 the noise), no glow: taken for the four.
  `SAT_Equip_Df` and `_Df_cloth` carry the same rim (rows 0 and 1 at t9 and t8) but keep no material, their base not taken
  either: 8 and 6 meshes in 2 FLVERs each and no placement found by tranche 2's scan (`share/bodies.tsv`), below a measurable
  share (the CONTRACT's Success exit). Its Pr INFERRED 0 unless the character is embered (the admission's comment), so the rim shows on an
  armour worn embered alone (any armour, once an ember is used: Thomas, 2026-11-25). The SSS and `_cloth` programmes' registers checked by the pilot only (the step review read SAT_Equip's).
- **The final review's leftovers**: L3 the rim emits nothing where its base (sat(N.-dir) + Mf) is negative, as the programme's
  pow (NaN, written 0) does, instead of the clamped base's full rim. L4 the pulse's views missing take its flag
  (`RtRecordBlendPulse`) with its emissive texture (unit test `PulseAndRim`). L5 the blend weight's and the rim layer's TEXCOORD
  formats through one mapping (`weight_of`); the generated words and the MTD values still read in two places each: left, made
  once per set, not per walk. The two readers differ (the final review's L8): the blends and the forward slices read the authored
  words, the bodies' glow and rim the admitted ones first (the only words tranche 4's final review M1 named animated). L9 the
  reflect pass takes this frame's FC_GlobalTime (`NativeModelFrameInput::rt_time`, the scene's simulation time) instead of its
  rays' scene's, which a reuse holds up to 2 s; the scene's time when unknown, offscreen views unchanged.

### Step reviews

- **Step review** (fresh Opus, high, `69e034358..ab5d6e5d5`): no High; two Medium, four Low. M1 the words read from the model
  record, which cloth parts and streamed models never get (the four `_cloth` bodies taken here): every main-view admission now
  publishes its meshes in a store of their own. M2 per-entity words in a per-model set (two entities of one model remaking it at
  every walk, or one keeping the other's words): a glowing model's set kept by entity. L1 the record's slot emptied while an
  admission runs (a set made then took the authored words): the new store is never emptied. L2 a rim layer traced at Pr x Mr 0:
  none. L3 the record read for every set made: at the first glowing slice. L4 two stale comments: rewritten.
- **The fixes' step review** (fresh Opus, high, `ab5d6e5d5..96f11abe3`): no High, no Medium; six Low. L1 Pr tracked where no rim
  can be (per-entity sets for nothing): only where one can. L2 a second shard lock for every candidate: the redirect followed
  inside the lookup. L3 the admitted meshes read twice on a glow remake: once. L4 a candidate without an entity would undo the
  redirect: left, no candidate source gives one (the synthetic keys included). L5 comments (the store's 120 to 239 collects,
  « record », the shared set): rewritten. L6 the reset counter read late: at the admission's start.
- **The second fixes' step review** (fresh Opus, high, `96f11abe3..59d61283a`): no High, no Medium; three Low. L1 Pg tracked where
  no glow can be (its row, Pg or Mg missing, Mg 0): only where one can. L2 three comments: rewritten. L3 a reset between the
  admission's start and its publish's lock (a load in that window) still publishes: left, the records' own window, inherited.
  Noted, not measured then: a per-entity set for every armour whose Mr is not 0, embered or not (the final review's M1 below).
- **The third fixes' step review** (fresh Opus, high, `59d61283a..e082c4bd0`): no High, no Medium; three Low. L1 and L2 comments
  (the words' -1 also « not checked »; bit 32 only with TEXCOORD1 read): rewritten (`70928182e`). L3 Mg read after Pg at a make
  (a Pg changed with Mg 0 makes the set again once): left, a make only.

### Refuted: `_mt1` and `_p_lightmap` (tranche 4's final review L7)

- `MultiBlend{2,3,4}_et1_mt1(_lightmap)` (14 placements; OBSERVED, I-0119's `asm/`): the blend weight is a mask (t10, + 0.01) x P1
  folded with a second mask (t9 x P0, `cb2[39].x`) and the vertex weight, then scaled by 1 + the vertex alpha x P2: a second
  mask the record's weight cannot carry without a new field.
- `MultiBlend{2,3,4}_et1_p_lightmap` (47; OBSERVED): parallax marches, one per layer (two in MultiBlend2, on `Texture2D_13` and `_14`, t6 and t5; three and four in MultiBlend3 and 4: `loop`s of `sample_d`)
  displace each layer's UV before the blend: parallax occlusion the rays' record does not express. Both under the CONTRACT's
  Refuted exit, a design step each; their slices keep no material.

### Runs (`runs-t5.log`; `scripts/Run-T5Control.ps1`, `read_t3.py`)

Three runs of 90 s, 2026-11-25 12:15 to 12:20 (Paris), the ASUS, offline, each restored by hash, no crash, on `build-t5b`
(`96f11abe3`; the fixes after it, `59d61283a` to `6fb36f6cc`, built and unit-tested by `build-t5c`, not run): m38 and m50 with the camera held
(`-Look ''`), then m50 at tranche 3's turning camera.

- **The words**: `native_rt_glow_shape` named C_ARSN_cinder and its `_cloth` at m38 (why 0, rim 2, as tranche 4) and SAT_Equip
  (m38, m50) and SAT_Equip_cloth (m50) with why 32: their rim taken by the rule and Pr x Mr 0, no layer (the save's armour not
  embered: the witness did not log then which of Pr and Mr is 0, the final review's runs below give Pr 0; Mf 0.4, Ms 5). `glow_remade` 0 in every walk logged (6, 6
  and 7, of which 3 a run before the scene: a per-walk count logged every 600 walks), so no remake was seen, which does not show
  that none happened (the final review's M2); the remake rests on the code alone. The embered rim: the witness run below (`i143-t5g-embered`).
- **The control view** (`read-t5-m38.txt`, `read-t5-m50.txt`): at m38 against `i143-t4-after-m38` the families within 0.006
  (GXFlver_ColDifSpcBumpIbl|128's albedo) but GXFlver_ColDifSpcBumpEmiIblGlow's 616 to 1116 pixels (gloss 0.015, normal 0.019),
  SAT_Equip within 0.0004; at m50 held against `i143-t4-after-m50` within 0.005, RockBlend_lightmap
  0.8408, 0.9976, 0.9221 (4.55 degrees), as tranche 4's 0.8402, 0.9976, 0.9231. At the turning camera against `i143-t3e-after90-m50`
  (tranche 3's `build-t3e`) RockBlend_lightmap 0.9843, 0.9998, 0.991 (0.70 degrees) against 0.9693, 0.9995, 0.9828 (1.16), over
  3.47 M samples against 1.32 M (MultiBlend2_lightmap 16.0 M against 10.0 M: the two turning runs did not see the same views): the
  same code reads 0.84 and 0.92 at the held camera and 0.98 and 0.99 at the turning one, so tranche 4's lower numbers are INFERRED
  the camera's (tranche 4's integrity review M2), not its fixes'.

The final review's fixes (`build-t5f`, `1292cf73f`; the head differs by a comment): two runs of 90 s, 2026-11-25 13:25 to 13:28
(Paris), m38 and m50, the camera held, the ASUS, offline, restored by hash, no crash (`runs-t5f.log`, `read-t5f.txt`):

- **The sets** at m38 back to tranche 4's: 46 sets, 300 material records, capacity 640 (`build-t5b`'s 53, 622, 1216), the walk's
  mean 0.62 ms (0.69; its skinned part 0.33 against 0.38; one run each); m50 unchanged (200 sets, 1318 records in all three).
  `glow_remade_total` and `glow_entity_made` 0 in both: no remake and no set by entity counted in these runs (since the start; the totals miss a
  swept shared set made again by an entity whose words differ, the third fixes' step review's L2: the 46 sets, tranche 4's, say
  no more sets either).
- **The witness**: SAT_Equip and SAT_Equip_cloth Pr 0, Mr 2.5 (OBSERVED; the save's character not embered INFERRED from Pr 0);
  C_ARSN_cinder and its `_cloth` Pr 1, Mr 2.
- **The control view** against `build-t5b`'s runs: m38 within 0.015 (GXFlver_ColDifSpcBumpMulMaskIbl's normal; SAT_Equip within
  0.0005), m50 within 0.009 (GXFlver_ColDifSpcBumpEmiIblGlow's gloss), RockBlend_lightmap 0.8402, 0.9977, 0.9234.

No stills: no change in the picture is claimed (no word moved in play, the rims of this save carry no layer).

The embered witness (the embered state any armour takes once an ember is used, Thomas 2026-11-25; the integrity review's H1; `Run-T5Embered.ps1`, `runs-t5g.log`, `read-t5g.txt`): the TestAnim save (its
embered character, [WAVE1-LAST-EFFECTS §2b](../I-0066-independent-native-startup/WAVE1-LAST-EFFECTS.md)) natively on `build-t5f`,
90 s, the camera held, the same flags, 2026-11-25 13:42 to 13:46 (Paris), the ASUS, offline, restored by hash, no crash.
OBSERVED: `native_rt_glow_shape` logs SAT_Equip and SAT_Equip_cloth first at Pr 0, Mr 2.5 (why 32, no layer), then at Pr 1,
Mr 2.5 (why 0, rim 2.5: the layer taken); `glow_entity_made` 4 from the walk logged at 600 on, `glow_remade` and
`glow_remade_total` 0; 223 sets, 1070 records; the still `world-3300-display.png` shows the embered orb and the armour's lit
cracks. INFERRED: the first rows the admission's words before the parameter animation raised Pr (22E5C0's v += (t - v) * s), the
shared set made with them, then the player's four armour models each taking a set of its own when their words came to differ
(the rule's other path, no remake at the shared key); which entities the four are is not logged. The glows (`_em`) still met
in no run.

### Reviews at the merge

- **Final review** (fresh Opus, xhigh, `main...6fb36f6cc`, built as `build-t5c`): no High; four Medium, ten Low. M1 a set by
  entity for every glowing armour, embered or not (build-t5b's journals at m38: 46 to 53 sets, 300 to 622 material records, 640
  to 1216 capacity against tranche 4's, the walk's mean 0.63 to 0.69 ms, one run each) called « not measured »: the model's set
  shared, an entity's own only when its admitted words differ (`03180690c`, then its step reviews below), the numbers stated.
  M2 « no word changed in play » from a per-walk count logged every 600 walks: totals since the start (`glow_remade_total`,
  `glow_entity_made`) and the records reworded to « no remake seen ». M3 the unit test cited for what it does not test (the
  lookup, the shared or own sets, the remake, L3's base): reworded to « the code » (no unit test of the collect). M4 workstream
  11 closed in STATE and ROADMAP while I-0138 said active: I-0138's closing section, status and index written (`93a0a48ef`),
  STATE's sheet item dropped. L1 ROADMAP committed CRLF with a stray CR: back to LF. L2 « not embered » as fact: INFERRED until the
  witness logged Pr and Mr (Pr 0, Mr 2.5 at the fixes' runs). L3 `_p_lightmap`'s marches: one per layer, two to four. L4 `build-t5c` not listed: listed. L5 the
  rays' LOD-0 slices against an admission at another LOD: the admitted mesh found by engine material then. L6 the store written
  by every main-view admission (map pieces, the rays off): left, bounded by its sweep (120 to 239 collects), the rays on by
  default (D-0253). L7 Df's « why not » circular: its share stated (no placement). L8 the two readers of the generated words:
  recorded. L9 the turning runs' views: their sample counts stated. L10 the inherited reset window: left, as recorded above.
- **The final review's fixes' step review** (fresh Opus, high, `93a0a48ef..03180690c`): no High; one Medium, six Low. M1 the
  first entity to remake an expired shared set sets its words, so agreeing entities could each fork: an entity whose words
  differ from the expiring set's takes its own (`56a33c53e`). L1 a set found replaced by another chunk counted as a remake: not
  counted. L2 the totals' meaning: `glow_entity_made` an entity's set made where it had none, the comments say so. L3 the
  witness's rows by body and outcome hid Pr 0 against Mr 0: both in its key. L4 a stale comment: rewritten. L5 two firsts of one
  model in one walk's static chunks hand the second the first's words for that walk: left (one walk, the skinned firsts made in
  order in one job). L6 an entity's set equal to the shared one kept apart: it reuses the shared object.
- **The second fixes' step review** (fresh Opus, high, `46be8518d..56a33c53e`): no High; one Medium, four Low. M1 every lookup
  refreshed the shared entry's `seen`, so a shared set no entity agrees with was never swept: `seen` refreshed only where an
  entry is used (`1292cf73f`). L1 the comment on entities without admitted words (they remake an expired shared set with the
  authored words): written. L2 the shared object swapped back for an equal own one at the stored key: kept. L3 the same-walk race
  (L5 above): left. L4 Pr and Mr logged only with every rim value read: once both are read.
- **The third fixes' step review** (fresh Opus, high, `56a33c53e..1292cf73f`): no High, no Medium; four Low. L1 the entry's
  comment (« dropped two walks after the walk last met it »): « used » (`930fa60ce`). L2 a shared set swept and made again by an
  entity whose words differ is counted by `alpha_made` alone, not by the glow totals: left, recorded (the totals undercount that
  path). L3 a lone entity whose own set reused the shared object makes the shared key again once after the sweep, a new equal
  object: left (once). L4 the witness's Pr and Mr 0 when not read: its `why` bit 4 marks those rows: left.
- **Integrity review** (`main...1154a73b1`, with this RESULT): one High, four Low. H1 « no embered save exists » contradicted by
  the TestAnim save (WAVE1-LAST-EFFECTS §2b): its witness run above, the records rewritten. L1 « not embered » labelled OBSERVED:
  Pr 0 OBSERVED, not embered INFERRED. L2 (I-0138) « 100 fits hold 6 best » against its table (75 the closest): corrected. L3 the
  totals cited without their known undercount: the caveat written. L4 the t5f runs' command not kept: `Run-T5fControl.ps1`.
  Held: no test weakened (`PulseAndRim` strengthened), no scene-specific case, no work cut during a run, the numbers checked.

Merged into `main` as `a7b20b5c5` (2026-11-25 13:55 Paris); the launcher rebuilt there, 195 PASS (`build-main-a7b20b5c5.log`);
start check `start-a7b20b5c5` passed (14:01-14:02, 358 world frames, the arrival ready at 4.75 s, restored;
`start-check-a7b20b5c5.log`). Clear-DiskCache 1.8 GB (6 build folders older than 48 h); this tranche's `build-t5a` to `build-t5f`
left to the rotation.

## Evidence

- Tranche 5: the build logs `build-t5a.log` (`ab5d6e5d5`), `build-t5b.log` (`96f11abe3`), `build-t5c.log` (`6fb36f6cc`'s
  native tree, complete), `build-t5d.log`, `build-t5e.log`, `build-t5f.log` (the final review's fixes and their step reviews',
  cached; `build-t5f` `1292cf73f`), `runs-t5.log`, `runs-t5f.log`, `read-t5f.txt`, `runs-t5g.log`, `read-t5g.txt`, `read-t5-m38.txt`,
  `read-t5-m50.txt`, `scripts/Run-T5Control.ps1`; the runs `evidence/I-0066/artifacts/i143-t5-*`.
- Tranche 4: the build logs `build-t4a.log` (C4456), `build-t4b.log`, `build-t4c.log` (cached, `cache-t4`), `build-t4d.log`
  (complete, `75786a1f4`; the head differs by a comment), `runs-t4.log`, `read-t4-m38.txt`,
  `stills-t4-m30-2700.png`, `stills-t4-m38-2700.png`, `stills-t4-m50-2700.png`, `vpo/` (the Mask2 and C_ARSN_cinder_em programmes
  read); the runs `evidence/I-0066/artifacts/i143-t4-*`.
- Tranche 3: the build logs `build-t3a.log` to `build-t3e.log`, `build-t3f-c4457.log` and `build-t3g.log`, `runs-t3.log`, `rock-m50-traced.png`,
  `stills-m30-2700.png`, `stills-m50-2700.png`, `vpo/` (the RockBlend,
  Interior, C_ARSN, SAT_Equip_em and forward programmes read); the runs `evidence/I-0066/artifacts/i143-t3*`.
- `evidence/I-0143/artifacts/census/` (the census); the build logs `build-t1.log`, `build-t1b.log`, `build-t1c.log`; `runs-t1.log`,
  `read-t1-after.txt`; the runs `evidence/I-0066/artifacts/i143-t1-*`.
- Tranche 2: `share/` (the bodies' share: `share.py`, `bodies.tsv`, `unmatched.txt`), `vpo/` (the vertex programmes read), the
  build logs `build-t2.log`, `build-t2c.log`, `build-t2d.log`, `build-t2e.log`, `runs-t2.log`;
  the runs `evidence/I-0066/artifacts/i143-t2-after-*` and `i143-t2-after90-m45`.

## Uncertainty / unresolved questions

- The ZFeathers' soft-volume alpha (their depth-faded opacity) is not in the record: the rays see them opaque where alpha-tested.
- The glows of C_ARSN_em, `_cinder_em` and SAT_Equip_em and SAT_Equip_em's rim were met in no run (tranche 5's witnesses:
  C_ARSN_cinder's rim, SAT_Equip's at Pr x Mr 0 and embered at Pr 1), nor a remake at a set's own key for a changed word: they rest
  on the programmes, the admission's writers read and the code; the `PulseAndRim` unit test covers the rim record's encoding only,
  not the admitted words' lookup, the shared or own sets nor the remake (no unit test of the collect: the final review's M3).
  SAT_Equip's Pr 0 in the zone saves, 1 on the embered TestAnim (OBSERVED).
- Emission is not compared by the control view (GB5 is not bound in `rt_view`); the emission-only bodies (`GXFlver_Col` on the
  G-buffer path, `ColZFeather`) were met in no run: their rules rest on the programmes and the unit test alone.
- `GXFlver_ColDif`'s normal: 8 degrees off at the High Wall after the skinned frame (0.71 within tolerance), the rest not read.
- The skinned frame through the cloth's world row and mode 3: INFERRED (the positions' rule; no `_cloth` programme read); the
  cancel's 3x3 before the palette's is OBSERVED in `SAT_Equip_Gbuf_Skin.vpo` and `C_ARSN_cinder_Gbuf_Skin.vpo`.
- The emissive blends' gap to the plain blends in the control view: INFERRED to be their few far pixels at m45 (tranche 3), not
  shown on a near one; their emission unmeasured, the Mask2 pulse's too (its slices not in view at m38's camera).
- The same rim in SAT_Equip_Df and `_Df_cloth`, the Veill and Dragon_FDP bodies and c5280LastBoss_em is not taken (they keep no
  material); the `_cloth` bodies' TEXCOORD1 pass-through INFERRED from their twins'; the MTD values INFERRED to be the raster's
  fallback's (no SPX declaration read).
- `GXFlver_Sword` met at m30 only as forward slices without a material (its texture not taken, why not read); never in view.
- ColDif's transparent MTDs (`M[A]_add`, blend 4; `M[A]_al`, blend 2) have no Fwd programme read (only `GXFlver_Col`'s is): their
  slices' records are lit, textured materials, met only by the shadow rays (non-surface slices: tranche 2's third fixes' step review).
- `ColZFeather`'s and `GXFlver_Sword`'s MTDs are transparent (blends 2, 4 and 5): without a read Fwd programme their slices keep
  the G-buffer programme's rule (tranche 1's convention): records of an emitter of albedo 0, met only by the shadow rays as
  alpha-tested occluders; their emission read by no production ray today (workstream 12 must not count them sources).
- FC_EmissiveColor is read when the slice is made (R7b's rule), not re-checked each walk.
- The eyes, the `_mt1` and `_p_lightmap` blends (Refuted, tranche 5), BloodBlend and Sand (small shares), the characters' bodies of their own shapes
  (Fur_FDP, FlowmapVertexOffset, the Veill bodies, SAT_MultiBlend2_BlendOpacity_Equip) keep no material; the lasting skinned
  refusals (m45's 41 slices) are not named yet.

## Artifacts produced or modified

- `native/frame/game_bootstrap/08_model_programmes.inc`, `09_model_admission.inc`, `13b_prepare_model_frame.inc`, `native/renderer/model_frame.h`, `native/renderer/scene_pass_frame.cpp` (tranche 5), `native/frame/game_bootstrap/12_scene_collect.inc`, `native/renderer/rt_scene.cpp`, `native/renderer/rt_scene.h`,
  `native/renderer/shaders/rt_material.hlsli`, `native/renderer/shaders/rt_reflect.hlsl` (the game's time), `native/renderer/shaders/rt_probe.hlsl`, `native/renderer/shaders/rt_skin.hlsl`,
  `native/renderer/shaders/rt_view.hlsl`, `native/frame/rt_scene_test.cpp`.
- `evidence/I-0143/artifacts/census/`, `evidence/I-0143/artifacts/scripts/Run-T1Control.ps1`, `read_t1.py`, `Run-T2Control.ps1`,
  `read_t2.py`, `Run-T3Control.ps1`, `read_t3.py`, `Run-T4Control.ps1`, `Run-T5Control.ps1`, `Run-T5fControl.ps1`, `Run-T5Embered.ps1`, `evidence/I-0143/artifacts/share/share.py`.

## Suggested next step

Step 3 closed. The spells' models (their `ffxbnd` FLVERs) scanned for the ones that emit light, before workstream 12 (Thomas's
yes, 2026-11-25); then workstream 7 step 1. The `_em` glows still wait for a witness wearing them.
Workstream 12 opens after workstream 11 and this step (D-0300).
