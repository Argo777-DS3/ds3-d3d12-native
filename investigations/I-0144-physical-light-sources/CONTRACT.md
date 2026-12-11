# I-0144 - Les sources de lumière physiques et le brouillard tracé (ROADMAP chantier 12)

Capability: C3

## Question

ROADMAP workstream 12: with the lighting traced and no lighting cheat left (D-0262), which real sources, occlusions and medium
must the rays take so that each place keeps the original's mood (its cold ambient, its dark shade, its warm fires) and gains
depth from the lighting itself, instead of a picture that is flatter, brighter or darker than the original's? Thomas's aim
(2026-11-25): « donner de la profondeur avec l'éclairage », the original's ambience, DLSS 5's depth the reference; never a
flatter or a brighter picture.

## Scope

Included, tranche by tranche (each merged alone once written and reviewed, D-0227; the levers behind test flags until Thomas
has seen their sheets, D-0268):

- **Tranche 1, the occlusions first** (Thomas, 2026-11-25: « a missing occlusion (sun shadows, AO, specular), the possible
  one cause of the strong sun and metal reflections, checked before any intensity »): every occlusion term of the original's
  lighting against what each traced term receives natively (static, then one short capture slot at his witnesses); each
  missing occlusion given its traced answer or recorded with why not; no intensity touched. With it, the study's tranche 1
  where it costs no run: the ambient's witness (GB4 against the traced GI, STUDY §3.4).
- Tranche 2: the sky as a source at its authored strength (D-0307, STUDY §3.3 A), the area's ambient for the characters and
  the dark interiors; Father Ariandel's witness. With it (Thomas, 2026-11-26; RESULT « Thomas's requests of 2026-11-26 »):
  the sun's direction checked zone by zone, a fixed hour by zone, no day and night cycle; ahead of it, the light that
  emanates from the character named in the code, cut behind a test flag and shown with and without it; at the tranche's end
  that light removed natively by default (D-0311).
- Tranche 3: the light families named in the collect (STUDY §2.4); the covered places: the placed lights without a source
  judged by family on sheets (D-0307), nothing cut before Thomas's choice. The visible windows as emitters of the outside light
  moved to tranche 4 (the final review's L12): the bank's window lights change nothing seen (RESULT, tranche 3); the visible
  windows are surfaces.
- Tranche 4: the flames' shapes (a source size by family, STUDY §2.5); the visible windows as emitters of the outside light;
  the emissive triangles as sources where a witness asks
  (the Smouldering Lake's lava, crystals, STUDY §2.6; Divine Pillars of Light's pillar, I-0145). With it (Thomas,
  2026-11-26): the pyromancy flame, the torch and the flaming or glowing weapons checked to light the traced scene, with
  shadows.
- Tranche 5: the volumetric fog as a lit medium (STUDY §4.3, ER's shape, D-0195), the screen-space shafts retired where it
  draws real ones (D-0307); m32's slot-0 shafts under PT (I-0138 RCA-SHAPE3 §5).
- Tranche 6: the cutscenes' provisional fills removed (D-0279, D-0282), I-0141's carried points (`t26.a`, 32000010,
  34010010), the bloom's strength seen again (I-0138), the zones' tour and the sheets beside the original (D-0181).

Excluded:

- Any change of a light's intensity before tranche 1 has answered (Thomas, 2026-11-25); the physical-ratio experiment
  (D-0264, D-0293: DS3's own strengths stay the baseline).
- The menus and the open gaps (E's, Thomas 2026-11-25); the menu views' raster lighting (D-0301, D-0303).
- Light painted in the textures, the de-lighting (workstream 13); our grading LUTs (after 12 and 13); workstream 15's
  optimisation (D-0304), but what a tranche needs to stay testable.
- A lighting cheat of any kind: no fill light, no baked ambient or cube as a light, no added invisible light (D-0262); but D-0328
  (Thomas, 2026-12-01): the light sets' authored fills and GB4's baked ambient brought back under the rays (« the cover ») at dose 1 by
  default, at the RT and PT levels (the PT level since `i144-cp1`, RESULT « The cover at the PT level »).

## Inputs

- The study ahead (S, 2026-11-22), moved here at the opening: [STUDY](study/STUDY.md), its summary
  [SYNTHESE](study/SYNTHESE.md), its six annexes; Thomas's witnesses and references
  [THOMAS-WITNESSES](study/THOMAS-WITNESSES.md). Its tables outside Git: `C:/Users/User/Tools/DS3-Decompilation/study-ws12/`.
- Decisions: D-0235, D-0237, D-0249, D-0251, D-0262, D-0263, D-0264, D-0279, D-0280, D-0282, D-0293, D-0294, D-0307.
- Records: I-0126 (the GI, the SSAO's removal R7c, STUDY-R7-DS3-AMBIENT), I-0132 (R11d the sources' first rework, LIGHT-UNITS,
  R11-PLAN §6), I-0141 (the cutscenes' light shares, tranches 26 to 35), I-0138 (RCA-SHAPE3 §5, holds 6 and 9), I-0140
  (STUDY-ALL-GAPS), I-0143 (the emissive families in the rays).
- Code: `native/renderer/shaders/rt_shadow.hlsl`, `rt_lights.hlsl`, `rt_lights.hlsli`, `rt_reflect.hlsl`, `rt_probe.hlsl`,
  `rt_material.hlsli`, `native/renderer/scene_pass_lighting.cpp`, `rt_scene.*`, `native/frame/game_bootstrap/07_scene_lighting.inc`,
  `12_scene_collect.inc`.
- Tools: the journals and the HDR stills' readers, RenderDoc for the original's targets, `ghidra-research` for a reader or a
  writer to find; the pair sheets.

## Hypotheses (tranche 1)

- H1: the original multiplies its direct light (the sun's, the local lights') and its ambient by a screen-space occlusion and
  by baked masks the traced frame no longer applies, and no traced term stands in their place for the direct light; the
  sunlit and fire-lit creases, the contacts and the metal's highlights are therefore brighter natively.
- H2: the traced terms themselves lose occlusion at the small scale (the rays' offsets, the cache's cell, the denoiser) or by
  rule (local lights unshadowed at the RT level, at the hits), so that the shade is even where the original's was modelled.
- H3: no occlusion is missing; the gaps are the missing sky (STUDY §3.2) and the removed fills alone.

## Expected evidence

The table of the original's occlusion terms (each read in its programme's disassembly) against the native's (read in the
code); at Thomas's witnesses, the native's intermediate targets beside the original's (the mask's channels, the direct and
the ambient sums) on pairs taken at the same moment (D-0299), which tell H1, H2 and H3 apart by region (sunlit metal, a
shaded crease, a contact); before and after stills for every answer built (D-0268).

## Exit conditions

- Success (tranche 1): every occlusion term is classed kept, replaced by a traced answer, or missing; each missing one has
  its traced answer built behind a flag with its sheets, or its reason recorded; Thomas judges the sheets.
- Refuted: no occlusion missing (H3): recorded, tranche 2 next.
- Insufficient information: a term's consumer not read, or a pair not comparable (D-0299): recorded with what would read it.
- Stagnation: no new discriminating evidence after 2 cycles: an RCA from the observations.
- Budget exhausted: close the tranche and replan under `.project/WORKFLOW.md`; renew a bounded budget automatically within
  unchanged authorized scope and existing protected boundaries.

## Safety and human interaction

Live runs under D-0116 and D-0117 through the coordinator's slots (the R thread runs on the same PC), announced, offline,
restored by hash, on the ASUS; RenderDoc on the original never on Thomas's save. No intensity, no default and no option row
changes without his eye on the sheets. The weekly limit: a clean stop near 98 % (the coordinator's note, 2026-11-25).
