# I-0148 - Workstream 12.2: the RT picture's leftovers (Les restes de l'image RT)

Capability: C3. ROADMAP workstream 12.2 (D-0332), lane B (R's line), Opus 5.5 high, Sonnet 5.5 for the mechanical work (D-0312).
Opened 2026-12-04 05:04 (Paris) from main `d3682ced2`, branch `claude/b-i148-rt-leftovers`. No study thread report guides this
step; its sources are the open points below, read where they were left: I-0132 [R11-PLAN §6](../I-0132-rt-optimisation-zones/R11-PLAN.md)
and [RESULT « R12h step 2 »](../I-0132-rt-optimisation-zones/RESULT.md), [I-0128](../I-0128-rt-path-tracing/RESULT.md) (R8-PLAN §2's
ReSTIR DI condition, R8d's L12), [I-0147 « Next »](../I-0147-change-driven-collect/RESULT.md), [I-0131](../I-0131-rt-raster-removal-frame-gen/RESULT.md).
After 12.2, the same lane designs 12.3 (the PT traces everything), read-only first.

## Question

Which of the traced picture's open defects (noise Ray Reconstruction leaves on the local lights, NRD's frames darker than RR's,
the probes' rays from under the floor, a size off 16:9) are real on the current tree, what causes each, and which fix removes it
without a lighting cheat (D-0262); then which of R11b's and frame generation's leftovers still cost or break something.

## Steps (ROADMAP 12.2, in this order)

1. **The picture** (was 7 step 4): Ray Reconstruction's local-light noise (R8-PLAN §2: ReSTIR DI's reuse only if a picture shows a
   local-light noise RR leaves); NRD's displayed frames 0.8 steps darker than RR's with the same GI estimate (I-0128 R8d's L12:
   « NRD's output against its input, or DLAA against RR »); a size off 16:9 (I-0125, D-0151); the traced probes' origin under the
   floor (I-0147 « Next »: 15 to 17 % of the probes' rays meet nothing at Firelink, mean direction y −0.71 to −0.73).
2. **R11b's leftovers** (was 7 step 6; I-0132 R12h step 2): the interior PT cost; SER's unit test and a second GPU; the native
   passes' pipelines made at first use on an empty store (the final review's M1: through `Pipelines()` in R12d's warm-up); a cold
   driver cache with SER (needs Thomas's NVIDIA cache emptied: his); NIS's first sharpened frame.
3. **Frame generation** (was 7 step 5): the screen-mode changes with it on (I-0131); its value on the OLED (Thomas there); V-sync
   forced off while it runs and the player's choice restored after (Thomas, 2026-11-27).

## Scope

Included: the files ROADMAP 12.2 names (`streamline_host.*`, `rt_denoise.*`, `shaders/rr_guides.hlsl`, `raytracing_base.*`,
`rt_probes.h`, `shaders/rt_lights.hlsl` and `.hlsli`, `upscaler.h`, frame generation in `backend.*` and `02_frame_lifecycle.inc`;
in `rt_reflect.hlsl` the GI, NRD compose, ReSTIR GI, cache, probe and SER entries), the shared files in small hunks of this lane's
own (ROADMAP 12 « Two lanes »), the runners and diagnostics this investigation writes (run labels `i148-`).

Excluded: 12.1's files (the fog, the cover, the sun, the bloom, the cutscenes, lane A's); the materials (13); the gaps and menus
(E's, paused); workstream 15's fewer rays and occlusion cull (D-0304); other aspect ratios as a game feature (workstream 14, D-0170):
here only whether the traced passes hold at such a size.

## Hypotheses (from the static reading of 2026-12-04, before any run)

- **H1, RR's local-light noise.** At the PT level and on every RR frame since D-0318 the local lights go through `pt`
  (rt_lights.hlsl): one light a pixel picked with probability p̂ / Σp̂ among every light of its 128-pixel tile, one shadow ray to a
  point of its sphere, weight Σp̂ / p̂ × v. The estimate's luminance is Σp̂ × v, bounded by the unshadowed sum: no firefly, the
  noise only from visibility and colour. It is therefore visible only where several lights of comparable strength see the pixel
  with different visibilities (inside several overlapping penumbrae, a candle cluster's shadows), and RR may leave it there.
  ReSTIR DI's spatial and temporal reuse shares visibility between pixels and frames, which R4-PLAN §7 found darkening beside
  shadows and lagging under a moving caster; the cheaper unbiased lever is a split estimator: the K strongest lights of the pixel
  each with its own ray and one RIS sample among the rest (the RT level's `shade` already traces the four strongest, but leaves
  the rest unshadowed). Refuted if pictures at a candle-lit and a many-light view show no difference in temporal noise between
  `pt` and an exact reference (every light its ray).
- **H2, NRD's frames darker.** Since R8d (2026-11-08) much changed: the local lights at the RT level differ between the two frame
  kinds (RR: `pt`, every light cast, soft spheres; NRD: `shade`, the four strongest cast sharp, the others unshadowed, so NRD's
  should be brighter, not darker), the sun's penumbra (RR only), the TAA (R11j) beside DLAA. The darker part, if it is still there,
  is INFERRED from REBLUR's temporal history clamping on a one-ray, heavy-tailed GI signal (a clamp to the neighbourhood's moments
  pulls rare bright samples down: energy lost). Discriminated by measuring NRD's output mean against its input mean on the same
  frames (a diagnostic reduction of both signals), then the displayed frames of both kinds at one still view.
- **H3, the probes.** `probe` (rt_reflect.hlsl) starts each ray where it leaves the object's box (`ProbeExit`); a box reaching
  under the floor sends its downward rays from beneath the slab, where they meet nothing and are counted as the sky's radiance
  (or meet the terrain's underside). The characters' and props' ambient then gets light from below that the floor should block.
  Discriminated by a witness of the rays' origins against the static world above them (a segment from the sample point inside
  the box to its exit, static casters only).
- **H4, a size off 16:9.** No traced pass assumes 16:9 (no aspect constant in the renderer's passes; the lens scales are per axis,
  NRD and RR take the render extent). The game makes every window 16:9 (`r12e-final-1610`: 1680x1050 asked, 1680x945 made), so
  a live witness needs workstream 14's other aspect ratios; here a static check and, if one can be made, a test-tool size.

## Expected evidence

Static readings with file and line; for each picture claim, stills or films of the same game moment (D-0299), before and after,
on Thomas's ASUS by default, the measures by ffmpeg signalstats or the module's own reductions (never by eye); a diagnostic flag
for each measure (stated in the RESULT, D-0268). Runs announced through the coordinator, lane A first on the ASUS.

## Exit conditions

- Success: each of steps 1 to 3's points fixed and reviewed, or shown not to be a defect on the current tree with its evidence,
  or carried with its reason (a run only Thomas can make); merged into `main` by tranche (D-0227), the launcher rebuilt and the
  start check passed after each merge.
- Refuted: a hypothesis the evidence refutes is recorded as such and its fix not written.
- Insufficient information: a point that needs Thomas (the OLED, his NVIDIA cache) is carried with what it needs.
- Stagnation: no new discriminating evidence after two cycles on one point: an RCA (WORKFLOW « Method rules »).
- Budget exhausted (8 iterations): close the tranche and replan under `.project/WORKFLOW.md`.

## Safety and human interaction

Live runs on Thomas's PC under D-0116/D-0117, announced through the coordinator, offline, the save restored by hash; a measuring run
with the whole PC free. Thomas's hand: the OLED runs (frame generation's value), his NVIDIA shader cache emptied for the cold-cache
run, his eye on the sheets. No Windows, NVIDIA or security setting changed by this thread.
