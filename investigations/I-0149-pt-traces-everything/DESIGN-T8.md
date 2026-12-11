# I-0149 T8: a window's light and the caustics (study, no code)

Written 2026-12-08 (Paris) by lane B on the coordinator's request (its choice on Thomas's delegation, not his word): « prépare
l'étude de la prochaine étape de 12.3 (caustiques et vitraux colorés, Anor Londo en vue cible) en document seulement, sans code ».
It extends [DESIGN.md](DESIGN.md) §6's T8 paragraph and §5.1's « what this does not trace ». Nothing here is built; the choices
marked **Thomas** are his to settle before code (§7).

## 1. What the game has (OBSERVED: the census [t4/CENSUS-DIELECTRICS.md](t4/CENSUS-DIELECTRICS.md), T4's sheets)

- **Glass is a lit alpha card** (`GXFlver_ColDifSpcBumpTrIbl`, blend 2, class 2): the eye sees `α × lit colour + (1 − α) × behind`.
  In the game's own model the light behind a pane passes **untinted**; the pane's colour is its own lit layer. Stained glass's
  coloured light on a floor is therefore not in the original at all: it is an addition (D-0334's « bold departures as options »).
- **Anor Londo's window is pale, not coloured.** The target view `m37glass` (`aims.json`: Aldrich's cathedral, 25 to 28 m from
  `m010060` `ガラス2` and `m010085`) shows a rose and lancets of near-white, bluish leaded panes (T4's sheet
  `evidence/I-0149/artifacts/t4/sheets/i149-t4gac-m37glass-crop-3.png`). m37's other windows are `Interior` cards (37 materials, all
  m37: an emissive room drawn by parallax, no transmission).
- **Coloured stained glass in the data**: m51_00 (the Ringed City) alone among the blend-2 glass, 7 FLVERs `ステンドグラス`.
  m45's `ステンドグラス` is opaque emissive (`EmiIbl`); the Grand Archives' stained glass is named in the light table (29 window
  lights, `RESULT-03-tranches-3-4.md`), its material class not read.
- **The light behind Anor Londo's glass is the moon's and the eclipse's** (`RESULT-02-tranche-2.md:405`), weak against a sunlit
  zone: whatever passes through will be dim and cold.
- **Water**: five families, a flat mesh with normal maps, no displacement (the census; 13a's). Anor Londo's save shows no water;
  the water witness is `farronsw` (block V of T7).

## 2. What the renderer does today (OBSERVED in the code, branch `claude/b-i149-t7f`)

- The sun's shadow rays **stop** at a glass slice that casts (`RtSliceCasts`, `rt_scene.cpp:257`: a transparent class casts; the
  slice answers `RtMaskSun`/`RtMaskLocal`, `RtSliceKeep`): a pane, alpha-tested by `RtKeeps` only, casts a full, untinted shadow, like
  DS3's cascades (a depth map; INFERRED for the original).
- The GI's and the paths' rays **cross** glass untinted (`RtMaskViewBits`; a forward-only slice gets `RtMaskForward` instead of the
  view bit, `RtInstanceMask`): the sky through a window reaches the room uncoloured (I-0144 RESULT-05 « Tranche 4's windows »).
- So the two halves disagree: the sky's light enters, the sun's (or moon's) does not.
- Visibility is a boolean everywhere: `RtOccluded` (`rt_material.hlsli:620`, first hit ends the search), `Occluded` in
  `rt_reflect.hlsl`, the paths' sun at a hit (`rt_path.hlsli:315`, `:324`) and the local lights' (`:273`); the eye's surfaces take the
  sun through `PathPixelSun`, which reads the RT level's one-channel sun mask (`rt_shadow.hlsl`, the game's mask format).
- No pass sends light through a specular chain: NEE cannot find the sun behind water or curved glass (DESIGN §6).

## 3. Two different things under one word

1. **A window's light (thin glass)**: a flat pane neither focuses nor bends light; it filters it. The exact answer is a coloured
   **transmittance on the shadow ray** (and on the path's legs): the product of the panes crossed. No photons, no caustic. This is
   what stained glass on a floor is, and almost all of DS3's glass is thin (the census's row 1).
2. **Caustics proper**: light focused by a curved specular surface: the water's ripples (on the bed below and, reflected, on the
   walls above), the crystals, polished metal. These need light traced **from** the source (photons) or guided toward it; NEE with a
   transmittance cannot make them.

The product of transmittances is order-independent: a shadow ray can multiply its panes in whatever order the traversal gives them.

## 4. Proposal

### T8a: the window's light (coloured transmission), first

- **Filter**: one function `RtGlassFilter(record, uv)` gives a pane's transmittance from what the material has: coverage `α` (the
  game's own: texture × vertex × instance, as the eye's blend) and tint `τ` (diffuse × `FC_DifMapMulCol`). Proposed
  `T = (1 − α) + α · τ̂`, with `τ̂` the tint normalised to its brightest channel (keeps the hue, a clear pane passes everything, a
  dark leading line blocks). The plain physical alternative `T = 1 − α` keeps the game's untinted model; a saturated variant is the
  bold option (§7, **Thomas**). Leading and frames that are opaque (`WindowLine`, alpha-tested lattices) keep blocking.
- **Shadow rays** (the sun at a hit, the local lights' NEE, the probes' sun): `Occluded` becomes `Transmitted` → `float3`. Two
  queries: today's opaque one with glass skipped (still first-hit, still cheap); only if it is clear, a glass query over the same
  segment multiplying every kept glass candidate (no commit, no sort). Glass is told apart by a record flag (`RT_RECORD_GLASS`): the
  instance mask's eight bits are all taken (`rt_scene.h:344`).
- **The eye's surfaces**: the sun mask is one channel. Either the RT level writes a second, RGB target (the filter of the sun's ray,
  1 where no glass was met) that `PathPixelSun` multiplies, or the pixel's sun is traced again at the PT level for pixels whose sun
  ray met glass. The first keeps one ray a pixel; to decide on the cost at step 2.
- **Path legs crossing glass**: the throughput of a leg that crosses a forward-only pane (today untinted) takes the same filter: the
  sky's light through a window turns the pane's colour. Same glass query, on the leg.
- **What does not change**: the eye's view through glass (the game's blend, T4's `path_glass` reflection), the RT level's
  lighting outside the integrator's frames (DS3's scalar mask: the course is RT/PT, raster lighting to be removed, Thomas 2026-10-30), cutscenes'
  faithfulness (D-0334: play freer).
- **Flag**: `rt-path-glass-light.flag` (test), on by default only on Thomas's sheet.

### T8b: the water's caustics, second

- A photon pass at the PT level, per frame: rays from the sun's (moon's) direction over a camera-centred square (side and count to
  measure, NVIDIA's single-bounce water approach: water needs one refraction or reflection) that meet the water (`RtMaskWater`,
  the surface's normal from its record's normal maps) are refracted to their first opaque hit below and reflected to their first hit
  above; each deposits its power, weighted by the hit's diffuse, into a world hash grid (SHaRC's addressing and levels, already used
  by the cache, R7b).
- The integrator reads the grid at diffuse vertices (the pixel's and the paths') as an added term, with temporal accumulation and
  a small spatial gather; Ray Reconstruction denoises what is left (Thomas 2026-12-08: the denoiser is RR).
- Budget: 0.5 to 2 ms (NVIDIA's measure for their water caustics), to verify on the 4070 Ti Super; quality first (Thomas 2026-12-06).
- The splat alternative (RTG II ch. 30's photon footprints drawn by the raster against depth) is sharper but adds a raster pass; the
  grid fits the integrator's world-space reads and the PT-only course. To compare on a sheet if the grid blurs the ripples.

### T8c: curved glass and crystals: not proposed

No curved glass in the data (the census); crystals are rare (c3100, Friede's, no save holds one: T4c's note). AAPS (RTG II ch. 30)
would be the method; left out unless a witness appears.

## 5. Witnesses and sheets

- **Anor Londo, `m37glass`** (the target): the rose and lancets. Step 0 checks before any code whether the moon's direction enters
  through those panes onto a surface in view: today's sun mask at that view shows the panes' shadow or not (a still of the RT level's
  mask, `-Still`, no new code). If the moon does not enter, T8a's change there is the sky's light through the panes (tinted pale blue),
  and the floor pool needs a view where it does (another nave window, Thomas's choice).
- **The Ringed City's stained glass (m51)**, the only coloured blend-2 glass: needs a teleport point where the player does not fall
  (T4's m51 run fell), read from the MSB near `c0000_0002`.
- **The Grand Archives**: read its stained glass's material class first (a census row); a witness only if it is blend-2 glass.
- **Water**: `farronsw` (T7's block V), a same-arm repeat for the floor and a mask of the pixels that move between repeats (vines,
  water), as T7's sheets lacked.
- Each sheet: before/after at the PT level, `-Still`, held and aimed views, the same-arm floor from a repeat, the cost
  (`native_rt_gpu`, the whole PC) written on it (D-0334: finished renders, options side by side).

## 6. Risks

- The filter is an inference: DS3's pane colour is a lit, reflected colour, not a measured transmission; `τ̂` may wash out or
  over-saturate. The sheet settles it, not a number.
- Double light: a pane drawn emissive or very bright already lights nothing (forward-only), so no double count from the pane
  itself; the `Interior` cards stay surfaces that do not transmit.
- Anor Londo's moonlight may be too weak for a visible pool; the eclipse's direction may not enter the nave (step 0).
- Cost: the second query runs only on clear shadow rays that cross glass candidates; most rays meet no glass. T8b's pass is a
  fixed cost per frame.
- The water's flat mesh: caustics from normal maps alone give the ripple pattern, not the waves' focus; 13a's displacement would
  change them.

## 7. Choices for Thomas

1. **Target**: Anor Londo's glass is pale; coloured stained glass exists at the Ringed City only (and maybe the Grand Archives).
   Proposed: keep Anor Londo as the view for « a window's light » (pale moonlight through the panes, the floor if step 0 allows),
   and add m51 for the colour.
2. **The filter**: the game's untinted model (`1 − α`), the proposed hue-kept tint (`τ̂`), or a saturated « cathedral » option;
   proposed: the three on one sheet, D-0334.
3. **Scope**: T8a at the PT level only (the RT level keeps DS3's scalar shadow), T8b after it, T8c dropped. Proposed as written.

## 8. Steps and exit

0. Step 0 (no code): the sun mask at `m37glass`; the m51 teleport point; the Grand Archives' glass class. One slot.
1. T8a's filter and the two-query transmittance at hits and on legs, its CPU mirror and unit tests (a pane order test, a clear pane,
   a dark lead line), behind the flag; the default DXIL unchanged with it off.
2. T8a at the eye's pixels (the RGB sun filter target or the re-trace, chosen on cost).
3. T8a's sheets (§5), the reviews, Thomas's look; the default switch on his word.
4. T8b's photon pass and grid read, behind `rt-path-caustics.flag`; its sheet at `farronsw`, its cost.

Exit: the sheets at Anor Londo, m51 and the water, before/after with their floors, the costs written on them, Thomas's word on the
defaults.

Sources: [RTG II ch. 30, Real-Time Ray-Traced Caustics (preprint)](https://developer.download.nvidia.com/ray-tracing-gems/rtg2-chapter30-preprint.pdf);
[NVIDIA, ray-traced caustics in UE4, part 2](https://developer.nvidia.com/blog/generating-ray-traced-caustic-effects-in-unreal-engine-4-part-2/)
(water: one bounce, 0.5 to 2 ms); [NVIDIA, water caustics in DXR](https://developer.nvidia.com/blog/working-with-ray-traced-water-caustics-in-dxr/).
