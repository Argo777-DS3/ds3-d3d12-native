# I-0147 - The change-driven collect and rays' walk (ROADMAP 7 step 2)

Capability: C3. Workstream 7 (R), step 2: FINISH-LINE line 8 ter, D-0255 (« the CPU lever kept: a persistent, change-driven
collect and rays' walk »), STUDY-GPU-DRIVEN option 1 ([I-0127](../I-0127-effect-batching/STUDY-GPU-DRIVEN.md), the study that
guides this step; already in the repository, linked rather than copied). Opened 2026-11-27 (pilot R, Opus 5.5 high, Sonnet for the
mechanical work, D-0312).

## Question

Where does the native collect still re-read or re-make, every frame, what the engine did not change, and which of it can be kept
between frames and redone only on its inputs' change, without a missed change ever drawing or tracing stale data?

## Today's costs (OBSERVED, the journals; before any change)

From 28 runs of 2026-11-23 to 2026-11-27 (harvest in `evidence/I-0147/journal-costs/`, `collect-costs.md` and its `harvest.py`,
one mean checked by hand), all at 60 Hz:

- **The engine thread's collect** (`native_collect_sections`): 1.6 to 2.7 ms at Firelink, the High Wall and the tour's zones, 3.3 ms
  in the Rope Bridge cave, 4.7 to 6.2 ms in the cutscenes of I-0141 tranches 22 to 32. Section 1 (the main walk and its admission)
  is 75 to 80 % of it; the rays' walk runs beside it since R11g and the join waits 0.01 to 0.26 ms (`rays_wait_ms`).
- **The admission's own split** (`native_collect_split`, measure runs; self time summed over the pool's threads, 3.6 to 5.5 times
  the wall time): `MeshBlocks` leads everywhere: 4.2 of 8.5 ms at the gate's Firelink row (130 models, 118 of them reused from their
  records), 28.1 of 41.6 ms in a cutscene row of `i141-t32cost-nat` (1,101 models, 1,091 reused, collect 7.6 ms). In both, the reused
  models' path (`PlanNativeProgramTables`, which a reused model still calls for every mesh) packs 671 and 913 scene and view blocks a
  collect (`SharedBlocksBuilt`) and `SceneTablesCarried` is 0: the scene and view tables are carried only while the camera's 960
  constant bytes stay the same, so every moving frame rebuilds them for every programme met, one programme at a time under
  `tables_lock` (I-0097 saw the workers queue there).
- **Volatile models** (`native_model_records`): about 3.5 a collect with dynamic or cloth streams and 1 to 2.6 with a FaceGen slot,
  re-admitted from nothing every frame (128 meshes a collect through the whole mesh loop at the gate's first row).
- **The rays' walk** (`native_rt_walk`, on its own worker): 1.0 to 2.2 ms (226 to 2,051 instances), 4.7 to 4.9 ms as a run's mean in
  the Rope Bridge cave and at Z68 (their static instances 2.8 to 3.2 ms); the instance list, its materials' lookups, ambient rows
  and masks are made again for every instance every walk, and the renderer builds the top level from scratch every frame.

## What Elden Ring does (the records; D-0195)

ER keeps its scene (layers, AABB tree, maintained by add, remove and update-draw-mask events), geometry, materials' CPU blocks and
shader tables persistent, and rebuilds every draw record every frame without a change test (I-0071, I-0086 ER-STUDY); its view
constants are one block per pass entry, re-uploaded only when changed (I-0086 ER-STUDY §2). Its rays (I-0109) register their BLAS
instances world-wide in `GXRtWorld`, apart from the camera's lists, and build the top level whole every frame. The native already
goes past ER on the draws (records kept, I-0070; kept draws, I-0090). This step follows ER's two persistent shapes where the native
still rebuilds: the constants packed once per kind of block, not per programme; the rays' instances kept between walks.

## Scope

Included, in tranches, each measured before and after with `measure.flag` (STUDY's rule, I-0132 R11g's method):

1. The scene (b8 `cbSceneParam`) and view (b0 `cbMatrixWVP`) blocks: packed once a collect for each block size and readiness, from
   the camera's and view's constants; each programme's entry keeps only what does not depend on them (its size, its readiness for
   the constants' written words), so the tables are carried between collects while the written words stay the same. Equivalence
   by construction and by a unit test against `PackShaderRegisterPlan`.
2. The volatile models: their meshes' outputs that do not depend on the streams, the cloth or the FaceGen slot kept in their
   records; only what does re-read each frame.
3. The rays' static instances kept by candidate between walks, made again only when their inputs change (placement, storage and
   its generation, material set, group's rows, light key, category and suppress bytes).
4. Then, read again from the measures: one traversal for both walks, the top level's update in place.

Excluded: the GPU-driven raster and mesh shaders (D-0255), the occlusion cull (workstream 15, D-0304), the effects' record
(I-0127), the gaps and menus (E's, Thomas 2026-11-25); any change of what is drawn or traced.

## Hypotheses

- H1: most of `MeshBlocks` on a reused model is the scene and view tables rebuilt each moving frame (their packs and the lock);
  carrying them cuts section 1 by about a third at Firelink and by more in the dense cutscenes.
- H2: the volatile models' stable outputs can be kept without a missed change (their stream, cloth and FaceGen inputs re-read).
- H3: the rays' static instances can be kept by candidate; the traversal stays the change detector (I-0117 « Not a static cache »:
  what decides whether an entity is drawn is re-read each frame).

## Expected evidence

Per tranche: the split's counters (`SharedBlocksBuilt`, `SceneTablesCarried`, the records' outcomes, the walk's
`static_ms_mean`), `native_collect_sections` and `collect_ms` before and after at the same places (Firelink's gate path, a dense
view), three render sizes for the control (WORKFLOW « Measures »); `record-revalidation.flag`'s guard (a kept result compared with a
fresh one, every mismatch a row) on the kept paths; pictures unchanged (no draw or trace changes by design).

## Exit conditions

- Success: each tranche's gain measured and kept (or reverted when within the noise), no guard mismatch, reviewed and merged.
- Refuted: a hypothesis whose gain is within the noise: said so, its code not kept.
- Insufficient information: what the counters cannot split, named, and how to split it.
- Stagnation: no new discriminating evidence after two cycles.

## Safety and human interaction

Live runs (the measures, the start check) announced, through the coordinator's slot, offline, the test saves restored by hash, on
the ASUS with the PC quiet during a measure. No game file, no Windows or NVIDIA setting changed.
