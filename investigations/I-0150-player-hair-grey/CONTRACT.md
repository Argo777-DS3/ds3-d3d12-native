# I-0150 - The player's hair grey natively at the Road of Sacrifices

Capability: C3 · an écart (E), opened 2026-12-09 on Thomas's « Perso ce qui me dérange c'est les cheveux gris du personnage à la
route » (2026-12-09 04:25, project chat), relayed by the coordinator. Pilot Opus 5.5 high, branch `claude/e-i150-hair`.

## Question

Why is the witness character's black hair grey natively at the Road of Sacrifices, where the original's is near black, and what
change of ours (behind a test flag) brings it back?

## Scope

Included: the player's hair (`P[ChrCustom_Hair]_al.mtd`, family `SAT_HairIbl2`, a forward transparent row: the run journals'
`native_asm_part_class_gate` rows, `forward:true`, `transparent:true`), at the RT level (the default) and the PT level with the
integrator (lane B's switch arm, whose sheet shows it grey-white). Andre's grey hair (I-0140 RESULT, « Seen in passing ») where the
same cause reaches it.

Excluded: the textures' rework (workstream 13), the deferred skin's colour, the hair's geometry.

## Inputs

- Evidence: lane B's switch sheet `evidence/I-0149/artifacts/switch/sheet-switch-road-{now,pt}.png`; lane A's Road sweeps
  `i144-r1-road-105o-turn` (original) and `i144-r6-road-111d-turn` (native).
- Code: the traced probes (`native/renderer/rt_probes.h`, `ApplyNativeRtProbe` in `05_selected_scene.inc`), the forward hair's
  constants (`native/world/producers.cpp` 244-249), t33 (`g_SSAOTexture`, SYSTEX_WHITE natively: `04b_pass_witnesses.inc` 835).
- I-0067 MENUS-MAP's eyebrow list (5905-5935): black albedo, strong hair specular and rim light read as grey strands.

## Hypotheses

- H1: the forward hair's ambient (its instance record's `aSh` rows, from the traced probe since I-0129 R9a) is too strong or too
  blue at the head: the probe's rays leave the hair's box unoccluded by the head (back faces dropped) and see the sky.
- H2: t33 white natively: DS3's SSAO no longer darkens the forward hair's ambient (`FC_SSAOParam`).
- H3: the rim or IBL terms (t30/t31, `FC_RimLightingParam`) brighter than the original's.
- H4: the hair colour (FC_SkinMatchColor, the part's appearance colour) not applied (refuted for the raster portraits, I-0066).

## Expected evidence

Paired pictures (original, RT, RT `no-rt-probes`, PT, PT `no-rt-probes`) at the Road with the same save; the hair's traced rows
(`rt-probe-observe.flag`). H1 holds if `no-rt-probes` brings the hair near the original's colour in both levels.

## Exit conditions

- Success: a flagged change whose sheet brings the hair to the original's look, for Thomas's eye (a default changes only on his eye).
- Refuted: every hypothesis tested without the hair moving: an RCA.
- Stagnation: two failed local fixes (CLAUDE.md).

## Safety and human interaction

Live runs under WORKFLOW « Live game rule », announced, offline, the Road's Eta copy restored by hash (never Alpha live).
