# I-0143 - Les familles sans matériau dans les rayons (ROADMAP chantier 7 étape 3)

Capability: C3

## Question

ROADMAP workstream 7 step 3: which G-buffer families keep no material in the rays today, what each one's G-buffer programme
writes (albedo, F0, gloss, normal, emission), and how the rays take each one as the original's programme does, so that a ray
hitting them meets their own surface instead of the neutral grey (albedo 0.5, roughness 1, the triangle's normal) and their own
emission. Workstream 12 waits on this step (ROADMAP 12, D-0300): its emissive sources need these families' emission in the rays.

## Scope

Included, tranche by tranche (each merged alone, D-0227):

- Tranche 1: the census of the programmes the collect's gate refuses (I-0119's census disassemblies, `symx.py`), each
  family's outputs; then the single-texture families whose shape the census reads plainly: `GXFlver_ColDif` (albedo
  t0 x FC_DynamicDiffuseColor), `GXFlver_Col`, `GXFlver_ColSh` and their twins (albedo 0, emission t0 x FC_DynamicDiffuseColor),
  `GXFlver_EmiGlow` and `GXFlver_Emi` (albedo 0, emission t6 x FC_EmissiveColor), as the census names their bodies.
- Then, by the census's shares: `Veill_Curtain` (cbModelParam's FC_DifColMul), the eyes (t0.a at a parallax UV), the blends left
  (`_mt1`, `_p`, `_em`, the unlit ones, BloodBlend, Sand), the skinned family `o000250` (`native_rt_skin_unsupported`, why shape),
  the Dreg Heap's pink surface's family (to identify).

Excluded:

- New light sources, emissive triangles sampled as lights (next event estimation), the fill lights and the baked ambient
  (workstream 12; D-0262, D-0307).
- The layer-0 approximations already in force (the Mul `_Bloody`, `_SnowLt`, `_Cloth`, Ghost, Emi, Pom variants, DirtMask, Pom,
  SnowLt) unless the census shows a large share; the wet and blood blocks.
- The forward families (the sky's, R6d's) and the effects (E's, I-0140).

## Inputs

- I-0119 RESULT (R3a to R3c), its census `evidence/I-0119/artifacts/census/` (687 disassemblies, `symx.py`, `step3_cls.json`);
  I-0132 R11-PLAN §6's I-0119 row; I-0126 R7b (the emission at the hits).
- Code: `native/frame/game_bootstrap/12_scene_collect.inc` (the material sets, the gate), `native/renderer/rt_scene.*`,
  `native/renderer/shaders/rt_material.hlsli`, `rt_reflect.hlsl`, `rt_view.hlsl` (the control view).
- Tools: the census programmes and fxc; the control view (`rt-view.flag`, `native_rt_material_check`); `ghidra-research` only if
  a constant's writer must be read.

## Hypotheses

- H1: the refused single-texture families are a few programme shapes, each readable from its disassembly and its constants'
  writers already in the module (FC_DynamicDiffuseColor: NativeDynamicDiffuseColour; FC_EmissiveColor: R7b's block).
- H2: their hits today are lit as neutral grey and emit nothing; taking their own albedo and emission changes the traced
  bounces and reflections near them (a visible change where they are large: windows, lamps, glowing surfaces).

## Expected evidence

The census table (programme, body, outputs, refused or taken, why); for each family taken, its rule read from the programme
and a unit test of the record; in a run, the control view's comparison of the traced albedo against the G-buffer for the
families with an albedo, and the counts of the slices taken by family; before and after stills where a family is large
(D-0268).

## Exit conditions

- Success: every refused family of a measurable share is taken by its programme's rule or recorded with why not; the
  workstream-12 families (the emissive ones) in the rays.
- Refuted: a family's programme cannot be expressed by the rays' record without a new record shape: recorded, a design step.
- Insufficient information: a constant's writer not read; recorded with what would read it.
- Stagnation: no new discriminating evidence after two cycles on one family.
- Budget exhausted: close the tranche and replan under `.project/WORKFLOW.md`; renew a bounded budget automatically within
  unchanged authorized scope and existing protected boundaries.

## Safety and human interaction

Live runs (the control view, before and after stills) under D-0116/D-0117, each slot asked of the coordinator, announced, offline,
restored by hash, on the ASUS. No change to the game's files. No new light source (workstream 12).
