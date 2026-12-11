# I-0149 - Workstream 12.3: the PT traces everything (Le PT trace tout)

Capability: C3. ROADMAP workstream 12.3 (was 13d, D-0332), lane B (R's line), Opus 5.5 high, Sonnet 5.5 for the mechanical work
(D-0312). Opened 2026-12-04 17:55 (Paris) from main `23b7f9a84`, branch `claude/b-i149-pt`. No study thread report guides it; its
sources are Thomas's words as ROADMAP 12.3 and its archives carry them (2026-11-25 14:22, 2026-11-26 01:58 to 05:09, 2026-12-02
11:50), the PT level as I-0128, I-0132 and I-0148 left it, and the design this investigation writes first ([DESIGN](DESIGN.md)).

## Question

What must the PT level become so that it is a true path tracer and not the RT level with more rays (Thomas, 2026-11-26: « je veux
tout tracer avec le PT »), and in which order can it be built on DS3's data without a lighting cheat (D-0262, D-0328's cover
apart), within a frame time the RTX 4070 Ti Super holds at the PT level's render size?

## Steps

1. **The design** (read-only, no PC): the PT level's current passes and costs, the target integrator, its materials (opaque,
   metal, dielectric, skin and wax, leaves), its sources (the sun, the sky, the local lights, the cover's fills with their rays,
   the emissive hits, the effects), its media (lane A's fog), its outputs to Ray Reconstruction, the RT level's three
   sub-settings, the tranches with their exit criteria, the boundary with lanes A and E. Reviewed by a fresh Opus before any code.
2. **The tranches** the design orders, each written, step-reviewed, shown to Thomas on before/after sheets where the picture
   changes (D-0268), merged when written and reviewed (D-0227).

## Scope

Included: the PT level's integrator and the new files it needs (a path programme apart from `rt_reflect.hlsl` where possible:
ROADMAP 12 « Two lanes »), the material classes the rays read (`rt_material.hlsli`, the records' flags in `rt_scene.*`), the
effects' geometry in the rays, the RT level's three sub-settings in the backend (their files and flags), the runners and
diagnostics of this investigation (run labels `i149-`), 12.2's rest when a tranche needs it (I-0148 « Next » 2 to 4: RELAX, H1's
positive control, the PT cost on the merged tree).

Excluded: 12.1's files and matters (the fog's medium and density, the cover's dose, the sun, the bloom, the cutscenes, the emissive
surfaces as sources: lane A's); the materials' own look (13, 13a to 13c: the water's surface, the leaves as materials, the
particles remade); the menu rows (E's, paused, unless Thomas gives them to this lane); the RT presets' values (workstream 15's
measure at the end); workstream 15's culls and fewer rays (D-0304).

## Inputs

- Decisions: D-0235, D-0237, D-0249, D-0251, D-0252, D-0253, D-0256, D-0262, D-0265, D-0308, D-0318, D-0328, D-0332, D-0333,
  D-0334 (IN-FORCE).
- Records: [I-0128](../I-0128-rt-path-tracing/RESULT.md) (R8: paths, the grid, ReSTIR GI), [I-0132](../I-0132-rt-optimisation-zones/RESULT.md)
  (R11, SER), [I-0143](../I-0143-rt-material-families/RESULT.md) (the rays' materials), [I-0144](../I-0144-physical-light-sources/RESULT.md)
  (the sources, the fog, the cover), [I-0145](../I-0145-spell-model-emitters/RESULT.md), [I-0148](../I-0148-rt-picture-leftovers/RESULT.md).
- Tools: the pinned RTXDI library (ReSTIR DI, GI and PT, `third-party/rtxdi-library-f12037fa`), SHaRC 1.6.5, NRD 4.17.3, Streamline
  2.14.16 (Ray Reconstruction's guides), clangd, the module's build, `rt-gpu-measure.flag`.

## Hypotheses

Stated in the [DESIGN](DESIGN.md) § « What has to be shown », each with what would refute it.

## Expected evidence

Per tranche: the unit tests, a step review, before and after stills (`-Still`, the same frames) at the witness views, the GPU zones
(`native_rt_gpu`) in a whole-PC slot where a cost is claimed, the bias check against a long-path reference where an estimator
changes.

## Exit conditions

- Success: every item of Thomas's list traced at the PT level or closed on evidence, the RT level's three sub-settings in the
  backend, the PT level's frame within the design's budget, Thomas's eye on the sheets.
- Refuted: an item that cannot be traced within the budget is recorded with its measure and left to workstream 15 or abandoned on
  Thomas's word.
- Stagnation: two failed local fixes on one defect open an RCA (WORKFLOW).
- Budget: ten iterations (tranches); renewed under the same scope.

## Safety and human interaction

Live runs under D-0116, D-0117: announced, offline, restored by hash, every slot through the coordinator (lane A first on the ASUS;
cost measures in a whole-PC slot). No game file changed. The OLED only with Thomas.
