# Census of the game's dielectrics (T4 input), static, read-only

Sources: `evidence/I-0063/artifacts/scan/{mtd,flver}.tsv`, `evidence/I-0066/queries/mtd-bits/mtd-policy-bits.tsv`, `evidence/I-0063/artifacts/program-resources.tsv`, the 664 `*_Fwd.ppo` / `*_Fwd_[A].ppo` of `C:/Users/User/.codex/I0063-cache/programs` disassembled with fxc 10.0.26100 (`.asm` in `C:/Users/User/AppData/Local/Temp/claude/s/468034884390/scratchpad/t4census/`, line numbers below are lines of those `.asm` files), `ClassifyModelMaterial` (`native/content/model_parameters.cpp` ~507-513). OBSERVED = read in those; INFERRED = reasoned; GK = general knowledge.
MTD names carry the `[ARSN]` placeholder in the scan (the real names are Japanese); I keep the scan's spelling.

## 0. Findings in short

1. Only **two** pixel-programme groups among 664 Fwd programmes read a scene copy: **water** (t54 reflection + t55 `g_RefractionTexture`, 5 families, see STUDY-WATER-FAMILIES) and **`RecursiveCrystal`** (t45, a scene-colour copy). No glass family exists: glass is a plain alpha-blended lit material (`GXFlver_ColDifSpcBumpTrIbl` blend 2) with **no refraction, no Fresnel on alpha, no tint other than the diffuse texture** (OBSERVED, section 2).
2. **"Tr" in `TrIbl` = translucency** (back-light term `FC_TranslucencyScale` x vertex colour .y), not transparency. Opaque-blend `TrIbl` MTDs are candles/wax, banners, leaves (names `Candle`, `Candle_Melt`, `base1`). Only the `*_tr_al` / `*_al_tr` variants (blend 2) carry glass: 37 + 2 materials.
3. `FC_IOR` is declared in `cbMtdParam` (offset 128) of every forward programme but is **[unused] in all 592 programmes that declare it** (OBSERVED, fxc reflection of all 664): the game has no IOR input at all. IOR is ours to choose.
4. Concrete witnesses: **m51_00 stained glass** (7 FLVERs, TrIbl al), **m37_00 `Glass`/`ガラス2`** (TrIbl al), **m37_00 Interior-mapped windows** (`Interior`, an emissive fake room, not glass), **c3100 crystal lizard** (RecursiveCrystal, 3 materials), **Ariandel ice is opaque lit/emissive** (no transmissive material).

## 1. MTDs that are see-through solids (class by the native rule)

Native rule (verified in `PrepareModelMaterialPolicy`: `transparent |= blend_raw != 0`, blend = max): class 2 = blend != 0 or flag 0x200000; then 0x80 forward; 0x100 emissive (0x8000); else 4/1.

| MTD (scan spelling) | .spx | blend | policy word | bits | class | what it is |
|---|---|---|---|---|---|---|
| `M[ARSN]_tr_al`, `m32_M[ARSN]_tr_al` | GXFlver_ColDifSpcBumpTrIbl | 2 | 0x00000000 | none | **2** | glass panes, stained glass, sky cards (`sky_cloud_*` in o008940/o008950/o369000) |
| `M[ARSN]_al_tr` | GXFlver_ColDifSpcBumpTrIbl | 2 | 0 | none | **2** | m37 `Material #277` x2 + 4 o4521xx objects (`Material #39`) |
| `C[Crystal]`, `M[Crystal]` | RecursiveCrystal | 0 | 0x00208004 | 2,15,21 | **2 via 0x200000** | crystals, scene copy (only `C[Crystal]` is used: 5 materials) |
| `M[ARSN]_Water`, `_Water_3normaltet`, `_Water_DL`, `m33_00_Water` | GXFlver_WaterBumpTri / GXFlver_Water | 0 / 2 / 2 / 2 | 0x70 (`_DL` 0x40070) | 4,5,6 (+18) | `_Water` blend 0: **1/4**; others **2** | water seen in depth, cite STUDY-WATER-FAMILIES (reflection t54, refraction t55, depth t56) |
| `M[Interior]` | Interior | 0 | 0x00008000 | 15 | **0x100** (emissive) | interior-mapped windows, not transmissive (3.3) |
| `C[CustomEnvRefract]` | CustomizedEnvMapWithRefract | 0 | 0 | none | 1 | **dead**: 0 FLVER materials, no programme in the cache |
| (no MTD) | Crystal (`Crystal__Crystal_*`) | - | - | - | - | **dead**: programmes exist, no MTD names it (reads cube t1 + IBL, no t45) |
| `M[ARSN]_al` (GXFlver_ColDifSpcBumpIbl, 50 mats) | | 2 | 0x0C000000 | 26,27 | 2 | generic alpha card; only glass-ish names are `最遠景_水` (far-distance water, 5 maps) |
| `M[A]_al` (ColDif, 22 mats) | | 2 | 0x00100000 | 20 | 2 | cloud cards `積雲1/2`, `TransCloud`, `RopeFray`; m37 `窓の格子_光量調整用` (window-lattice light-adjust card) |

Excluded as effects/overlays/hair/cloth/ghost (blend != 0 but not solids): `p_ghost_*`, `*_veil*`, `Veill*`, hair `SAT_HairIbl2`, `Fujir_*_OpacityBlend`, `*_nolight` cards, `GXFlver_Sword` (phantom swords, blend 4), grass.

## 2. What the programmes compute (Fwd, OBSERVED unless marked)

### 2.1 `GXFlver_ColDifSpcBumpTrIbl_Fwd` (`gxflvershader__GXFlver_ColDifSpcBumpTrIbl_Fwd.asm`, 990 lines; `_Bloody` and `_Cloth` variants have the same structure, 1018 lines)
- Textures: t0 diffuse, t1 specular/gloss, t3 bump, t30/t31 IBL cubes, t33 SSAO, t44 `g_RLRTexture` (screen-space reflection), t59-t62 light lists (local lights). **No t45/t54/t55, no scene copy** (resources line 313-337; samples lines 424-571).
- Alpha: `o0.w = tex0.a * v3.w (vertex alpha) * cb4[inst+7].w` (lines 443-446, 985-988). Nothing else touches alpha: **no Fresnel, no FC_ colour w multiplier on alpha, no scene read**.
- Tint: `rgb = tex0.rgb * FC_DifMapMulCol(cb3[0].xyz)` (line 446). No separate absorption colour.
- Lit: yes. Directional + IBL + RLR + local-light loops (t59-t62, lines 734-844), fog at the end (lines 962-985).
- Translucency: `v3.y * FC_TranslucencyScale (cb2[1].x)` (line 436; reused lines 585, 788, 894) feeds the light terms, INFERRED a back-lit/wrap diffuse (the "Tr"). It is a scattering fudge, not transmission of the background.
- Fresnel: only inside the specular/IBL part (standard), not on alpha.
=> **Thin alpha-blended sheet**: the game shows the background by plain `SrcAlpha` blending of the card's own lit colour.

### 2.2 `RecursiveCrystal_Fwd` (`RecursiveCrystal__RecursiveCrystal_Fwd.asm`, 947 lines)
Resources (lines 304-331): t4 albedo, t3 normal, t5 gloss/spec, t1 emissive-ish, **t45 `RecursiveCrystal_snp_0_Texture2D_0` = the scene-colour copy**, sampler s11 `SS_ClampAniso`; t41/t42 decal; IBL t30/t31; t44 RLR; light lists. Parameter layout (cbMatDynParam, FLVER material values; header offsets 624-668): `color_0` cb2[39].xyz, `color_1` cb2[40].xyz, `float_0_0` cb2[41].x, `float_2_0` cb2[41].z, `float_3_0` cb2[41].w.
- **Refraction UV** (lines 440-441): `uv = SV_Position.xy / FC_ScreenSize.xy + float_2_0 * N.xy`, with `N` the normalised bump-perturbed normal built from v1 (tangent), v2 (normal), cross (lines 417-433, same basis as the sun dot at 469). Whether `N` is world or view space: INFERRED world (the lights are dotted against it directly, lines 469, 676-706); so the offset is a plain screen-space shift by two normal components, **not** a Snell refraction. `float_2_0` per material is not extracted.
- **Weight** (line 438 `r1.w = tex4.a * float_0_0`, line 920): `colour = lerp(lit*tint, (1-F) * scene(uv), tex4.a * float_0_0)`.
- **Fresnel** (lines 470-489): `F = F0 + (1-F0) * g * (1-N.V)^(1+4g)`, `g = gloss/(gloss+30)`, `gloss = exp(13 * gloss_tex)`, `F0 = t5.rgb * float_3_0`. A gloss-dependent Schlick; refracted light is scaled by `(1-F)` (line 917, `r14 = F`).
- **Tint**: `lit * color_0 (cb2[39].xyz)` on the base (line 439) and the refracted scene is **not** tinted (only `(1-F)`); `color_1` (cb2[40].xyz) times t1 is added as emission (line 920) and goes to the glow target `o1 = t_emissive * FC_GlowScale (cb3[9])`.
- Lit: yes (IBL, RLR, local lights t59-t62, loop lines 840-910). Output alpha `o0.w = instance alpha cb4[..].w` (line 945; draw is "opaque-looking" over the copy, class 2 only for ordering after the copy).
=> **Thick-looking, fake**: a screen shift of the already drawn scene, no absorption, no thickness; the "recursive" part is the scene copy taken before the draw (bit 21; NPC-FAMILIES-NATIVE C4, native 6/6 drawn at W5).

### 2.3 `Interior_Fwd` (`Interior__Interior_Fwd.asm`, 922 lines)
t4 normal, t2 mask (`1 - t2.rgb` multiplies the room, line 489-493), **t3 room atlas read with 1/6-UV cell steps along the view ray (interior mapping, lines 460-489, constants 0.166667/0.5/0.6667, 5000 clamp)**, no scene copy. Result `room * (1 - mask) * color_0`, emissive class (bit 15). Windows of Irithyll show a fake lit room, **no glass layer is drawn above it**.

### 2.4 Water
`GXFlver_Water*` (5 families): reflection t54, refraction t55 twice, depth t56. Refraction UV `u' = u + dot(N,B)*FC_WaterFogParam0.w*K`, reflection `u += N.x*FogParam0.z*10/(10+depth)`, `F=(1-|N.V|)^5*FC_WaterFresnel.x+.y`, final `lerp(t55, fogged, shoreline mask)`, a/rgb details: **cited from `investigations/I-0125-rt-reflections/STUDY-WATER-FAMILIES.md` sections 1-2, not redone.** `GXFlver_Slime` (c3000) and `ColDifSpcBumpFlowDisplacement` (Crystalball c1320; also c3140, c3141, c1321) read no scene copy (resources: t0-t3, t17 flow, IBL, RLR).

## 3. Usage (materials per container)

### 3.1 `TrIbl` family (all MTDs)
| family | materials | containers |
|---|---|---|
| GXFlver_ColDifSpcBumpTrIbl | 136 in 101 FLVERs | 107 obj, 29 map (m51_01 2, m30_00/01, m32_00 6, m37_00, m51_00) |
| ...TrIbl_Bloody | 20 | chr only (10 FLVERs) |
| ...TrIbl_Bloody_Cloth | 35 | 24 obj, 8 map, 3 chr |
Non-alpha ones (`_tr`, `_e_tr`: 62+24 mats) are candles (`Candle`, `Candle_Melt`), `base1` objects (o001030-034), lanterns (`o2400_4`): translucent wax, not see-through.

### 3.2 Glass witnesses (blend 2 TrIbl, class 2)
| map (GK names: m37 = Irithyll of the Boreal Valley / Anor Londo area per repo notes; m51 = Ringed City) | FLVER (suffix) : material | notes |
|---|---|---|
| m51_00 | 000271, 000274, 000275, 000301, 000341, 000452, 000453 : `ステンドグラス` (stained glass) | 7 materials, MTD `M[ARSN]_tr_al`; all identical-class, best stained-glass witness |
| m37_00 | 000214 and 000295 : `Glass`; 010060 : `ガラス2`; 000810, 003100, 003105 : `Material #2857` (x3); 010300 : #268 and #277; 010085 : #257; 010020 : #44; 010100 : #277; 010109 : #269 | `m37_00_00_00_000214` also holds an opaque `WindowLine` (ColDifSpcBumpIbl) |
| objects | o008940, o008950 `sky_cloud_*`, o369000 `m36_00_sky`, o452160-452169 `Material #39/#40` | sky cards, not glass |

### 3.3 Interior-mapped windows
`M[Interior]`: 37 materials, **all in m37_00** (FLVERs such as 000720 `窓A`, 000731 `窓A`, 000721 `ガラス`, 010100 `interia_glass`, 010010 `インテリア`, most others `Material #NN`). These are the "windows are opaque emissive cards" case: class 0x100, room drawn by parallax, nothing transmissive. For T4, a glass layer over the card would be an addition, not a conversion.

### 3.4 Crystals
`C[Crystal]` (RecursiveCrystal, 5 materials, 2 FLVERs): **c3100** (crystal lizard per repo notes) : `Mouth_Crystal_Inside`, `crystal`, `headcrystal`; **c6020** : `#01# WPcry`, `#11# WPcry` (names suggest crystal weapon; NPC identity not checked). `M[Crystal]` has no FLVER. Emissive-glow "crystal" materials on c2150 (`#00#/#01# crystal`), c6210/c6211 (`Crystal`) use `GXFlver_ColDifSpcBumpEmiIblGlow_Bloody` (opaque, class 0x100): not transmissive. `c1320 Crystalball` uses FlowDisplacement (opaque). Other "crystal" names in effects (E03 model particles `s04020-22`, Crystal Magic Weapon) are FFX, out of scope.

### 3.5 Ice (Ariandel m45_00, Ringed City m51_00)
All opaque lit: `氷の塊`/`氷（大）エミッシブ` (`ColDifSpcBumpEmiDOL`, class 0x100, 11), `氷塊/ice blend/IceBlend/ice_b` (`MultiBlend2_et1_em[_lightmap]`, 30), `氷柱B` (`RockBlend`, MultiBlend2_et1_em), `Ice01` in o459000 (`ColDifSpcBumpIbl`), `樹氷` (rime). **No ice material is blended or reads a scene copy**: ice is opaque with an emissive/spec look, so a path tracer can only choose to *upgrade* it (INFERRED design choice, no game data).

### 3.6 Windows elsewhere
`windows_0x` in objects o331xxx/o332010 (`GXFlver_ColDifSpcBumpDOL`, 200 mats, policy 0x401, blend 0): opaque lit; m45 `窓_自己発光` and m37 `側面窓2` (`GXFlver_Col`, opaque emissive); m45_00 `ステンドグラス` FLVER 010500 (`EmiIbl`, opaque emissive). **Only m37_00 and m51_00 have see-through glass.**

### 3.7 Water
Counts by map: STUDY-WATER-FAMILIES; from the scan, `M[ARSN]_Water_DL` 41 materials (m39_00 `water` 8, m50_00 `泥水` mud water, m30_00, m31_00, m51_00...), `3normaltet` 17, plus `m33_00_Water` (the swamp zone).

## 4. Ranked proposal for T4 (family, treat, IOR, why)

| rank | family / MTD | thin or thick | IOR | tint source | reason |
|---|---|---|---|---|---|
| 1 | TrIbl `*_tr_al` (stained glass m51_00, m37_00 Glass) | **thin** (no bending, single-surface) | 1.5 (GK, window/stained glass) | diffuse texture rgb * FC_DifMapMulCol; coverage = tex.a * vertex alpha * instance alpha (the game's own alpha, OBSERVED 2.1) | original is a plain alpha card, panes are sheets; refraction would invent geometry; keep Fresnel from IOR for the specular |
| 2 | RecursiveCrystal (`C[Crystal]`, c3100, c6020) | **thick** (bending, Beer absorption inside the mesh) | 1.55 (GK, quartz/crystal) | `color_0` (cb2[39].xyz) as absorption colour; weight = t4.a * `float_0_0`; Fresnel is IOR-derived (the game's is gloss-based) | the only family the game itself treats as a see-through solid with a scene copy; closed meshes (lizard crystals); the original's `float_2_0 * N.xy` shift is a screen fudge that a ray replaces |
| 3 | Water (`GXFlver_Water*`, `_DL`, `3normaltet`) | **thick** at depth (existing study) | 1.333 (GK) | game's own fog params `FC_WaterFogParam0/1` (depth fog) | already designed in I-0125; shoreline fade uses t56 depth |
| 4 | TrIbl opaque (`_tr`, `_e_tr`, Candle) | neither: **opaque with translucency** | n/a (wax ~1.45 only if a subsurface model is added) | `FC_TranslucencyScale` (cb2[1].x) times vertex .y | not see-through, do not trace as dielectric |
| 5 | Interior (m37_00) | keep as emissive card; optional thin glass layer IOR 1.5 on top | - | - | no glass in the data, would be an addition |
| 6 | Ariandel/Ringed City ice (`氷*`, `ice*`) | optional thick, **no game data** | 1.31 (GK) | diffuse texture | only if Thomas wants ice upgraded; original is opaque emissive |
| - | `CustomizedEnvMapWithRefract`, `Crystal` (non-recursive) | dead | - | - | no FLVER/MTD uses them |

Gaps (not done): FLVER material-parameter values (`float_0_0`, `float_2_0`, `color_0`, FogParam, translucency scale) per material are not extracted in this census (they live in the FLVER, not the MTD); native policy word for MTD names with `[ARSN]` placeholder were matched by name, not by the real Japanese filename; map names beyond the repo's m37/m45/m51 notes are GK.


Note (pilot, 2026-12-05): the design review found the scratchpad's `GXFlver_Slime_Fwd.asm` byte-identical to the TrIbl one; the Slime line of §2.4 is unsupported (not load-bearing).
