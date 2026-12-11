# I-0149 result, part: T5b, E07's GPU particles in the rays

One part of [I-0149's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane B): the conclusion, the
evidence, the uncertainty, the artifacts and « Next » stay in the index; the text below is moved unchanged.

## T5b, E07's GPU particles in the rays (2026-12-06, branch `claude/b-i149-t5b`, from `main` `549937629`)

- The design with the code (DESIGN §6.1 « T5b »): each eligible particle draw drawn a second time right after the screen's, its VS
  and GS streamed out into a region of a 32 MB ring under the particle cards' root; a compute programme of ours turns each region's
  filled size into a DRAW command's arguments; the card section draws each region back through `pass_<Lxx>`, `card_<Lxx>` and the
  draw's PS. The VFX GS's own z is left out: the world position from clip x, y and w (`EffectCardInverseXyw`). The review's M7
  checked (PS_VFX_SoftTexture with `cbFog` zero: no fog, no scattering, no NaN). T5a's limits answered: the triangles behind or across
  the eye's plane kept (|w| for the size class), the columns placed each frame from the classes' demand (b13's four new constants;
  the atlas itself still too small at the bonfire, its final review's M1 below),
  the classic draws the screen skipped no longer carded. Journal: `native_rt_effects_particles` beside `native_rt_effects_state`.
- fxc refused the geometry programme's early returns once its loop read the columns (X4580, `build-t5b1` to `build-t5b2`): one exit
  now (`made`), the generator's output compiled for every entry by hand before the build.
- The spell in the water: Run-I149T5's blocks EC and ECV (Iota in Farron Keep's swamp, EW's teleport, the copy
  `iota-m33-pyro30-20261206` made by New-StatsCopy with Attunement, Intelligence and Faith 30, `87BFADEB…`; the Pyromancy Flame given
  and put in hand, Fireball, Fire Orb and Firestorm attuned and cast in turn).
- Two more of T5a's limits: PT glass's reflected leg now takes the cards (`path_glass`: EffectsComposed by the pane's roughness, in
  the pane's fog set, the witness too; `3d7d18189`), and the zone walk closes a borderless window by its message (`206a71f6a`).
- The step review (step-reviewer, `549937629..921258ba4`): no High; three Medium, six Low. **M1** (the 32 MB ring, its cells and
  the arguments made with the atlas: a failure there closed the classic cards too): made with the arguments' programme, a failure
  there the particles' alone (`streams_off`). **M2** (a classic draw ending on a VFX signature, VS_VFX_OptStandardParticle without a
  GS, would take the x-y-w card programme under the classic inverse): refused as before T5b (`SignatureOf`). **M3** (each region
  the worst case, bound x (maxout - 2), so about five L24 draws filled the ring): a region now twice what its key (programmes and
  bound) streamed on the frames read back, at least 1,024 triangles, the worst case until then and after a region found full
  (a burst past it cut until the read back, counted `regions_full`). **L1** (the runner's test files written outside its try):
  inside, a file left after the removal logged. **L2** (`seen` with the cards off): not made. **L3** (refusals uncounted or in
  the classic counters): `refused_other`, `pipelines` and `why` of their own in `native_rt_effects_particles`. **L4** (the
  stride rebuilt per draw): cached per signature. **L5** (the tests' claims): the jitter in the projection's third column, the
  header no longer claims the |w| rule; the input layout's formats and `kPassProgrammes`' order left (the pass VS compiled
  against the census and the draw's pipeline creation check them). **L6** (C++ and HLSL constants): `static_assert`s on 64
  draws and the 64-texel unit. In `build-t5b6` (every test passing).
- The fixes' review (step-reviewer, `921258ba4..97ab4ec76`): one High, two Medium, four Low. **H1** (two draws of one key, one
  full and one not: the later one undid the full one's return to the worst case, the cut lasting the effect's life): the regions
  reduced per key first (the most, any full), then one update a key. **M1** (a refused pipeline and a card section that cannot
  draw uncounted; the pipelines' failures in the classic counter): `refused_other` per draw and per region left, the failures
  in `why` alone. **M2** (the cards' root failed with `off` false): `off` set. **L1** (the key map never evicted): a key not read
  back for 256 frames read forgotten. **L2**, **L3** (a test comment's « sub-pixel »; End's comment without path_glass): reworded.
  **L4** (the sheet's crops cut past seven): wrapped into rows. In `build-t5b7`.
- The second fixes' review (`97ab4ec76..6c7df6dc1`): no High, one Medium, four Low. **M1** (a region the ring's room cut, full,
  reset its key to the worst case, which fills the ring sooner: cards coming and going): a reset only where the region's own
  estimate was the limit; the ring's cuts counted apart (`ring_cut`). **L1** (one counter for refusals before and after the
  stream): `undrawn` for the regions streamed but not drawn. **L2** (`off` never cleared): cleared at Close. **L3** (the sweep's
  comment): 256 to 320 frames. **L4** (the history untested): `EffectCardStreamUpdate`, a pure function, and its test (two draws
  of one key, a ring cut, the decay, the sweep). In `build-t5b9` (`build-t5b8` refused by its own test: two expected values wrong).
- One more of T5a's limits: the generated programme and table compared with the generator's output from the census, byte for
  byte, at every build (`Make-EffectCardShaders.py --check`, Build-GameBootstrap.ps1; a checkout without the census warns). A
  copy with one entry renamed was refused (exit 1, before the difference's exit became 3); the committed files pass (23 signatures).
- The slot p1 (10:20 to about 10:55 Paris, `build-t5b7`, blocks E, EV, EC, ECV, log `evidence/I-0149/artifacts/runs-t5.log`): every
  run closed clean (no fault, no `native_failure`, restoration by hash). **No particle carded**: every bonfire particle draw refused
  for its bound (`refused_bound` one a frame, `streamed` 0); the classic cards ran (no drop, the columns adapted). **EC cast
  nothing**: Iota's copy loads seated at the Crucifixion Woods bonfire, its menu stayed over the give, the attunes and the casts
  (`attune-1.png`, `cast-*.png`: the « Pyromancy Flame » window never closed, no catalyst in hand). Answers: the bound read from the
  view's count, else its buffer's bytes over its stride, journaled (`bound_views`, `bound_last`, `maxout_last`; `75127ddb3`,
  `build-t5b10`); Run-AlphaCast `-LeaveBonfire` (Esc after the load, `left.png`), EC uses it (`64cdbfafd`). Both run in p2 (below).
- The bound's and the generator check's review (`6c7df6dc1..75127ddb3`): no High, one Medium, six Low. **M1** (the fallback read
  any parent as a buffer): the parent's kind checked. **L1** (two comments: every full region back to the worst case): the ring's
  cuts named. **L2** (a comment on the wrong method): moved. **L3** (« 256 to 320 »): more than 256, up to 320. **L4** (the ring
  cut tested twice, the counter untested): counted by `EffectCardStreamUpdate` (`cut`) and asserted. **L5** (a missing python
  reported as a difference): python checked first, a difference exit 3, any other exit reported as a failure to run. **L6**
  (records): this entry; `build-t5b8` corrected above. In `build-t5b11`.
- Their review (`75127ddb3..1175aad20`): no High, one Medium, three Low. **M1** (-LeaveBonfire's Esc unchecked: a standing
  character's Esc opens the in-game menu, slot p1's failure again, unseen): a new `02_000_IngameTop` row after it logged and closed
  by one more Esc. **L1** (RESULT's exit 1): corrected. **L2** (a Store install of python refused): the first python that runs.
  **L3** (the Esc after -QuitPortrait and -StatusView): refused with them. Runner and build script only (`fb3f0bdc9`).
- The slot p2 (11:06 to 11:26 Paris, `build-t5b11`, 7 runs) and p3 (12:02 to 12:08, `build-t5b12`, E and EC `pteff`): every run closed
  clean, restoration by hash. p2: -LeaveBonfire stood the character up (`left.png`), but the give's E rested it again (`given.png`);
  the particles still refused, no view found (`bound_views` 0). p3, with the walk out of the prompt (`13c40f878`) and the unordered
  views read (`0d11e71e9`): **the particles carded** (`bound_seen` 0x3434: both vertex resources effect records made as unordered views;
  `bound_last` 128; `streamed` = `drawn` 1,540 at the bonfire and 4,561 in the swamp, `vertices_most` 66 and 60, nothing refused,
  no region full); **the spells cast** (the Pyromancy Flame in hand, Fireball, Fire Orb, Firestorm in the swamp: `cast-*.png`).
- Their review (`2f12e0586..13c40f878`): no High, one Medium, four Low. **M1** (the walk out of the prompt not checked): left, stated
  in the runner (the trace's page rows are first advances only, a rest again leaves none; `left.png` and `given.png` show it; tuned
  on Iota at Crucifixion Woods). **L1** (two lookups a resource): one. **L2** (the byte packing unguarded): a `static_assert`. **L3**
  (a raw view counts words, not records): raw views not counted. **L4** (the stats comment): `bound_seen` named. In `build-t5b13`.
- The slot p4 (12:23 to 12:45 Paris, `build-t5b13`, blocks E, EV, EC, ECV, arms `rteff`, `pt`, `pteff`, `ptwit`, 8 runs): every run
  closed clean (no fault, no `native_failure`), restoration by hash. **The particles carded in every card arm**: `streamed` = `drawn`
  every frame from the load (1,533 at the bonfire's `rteff`, 4,564 in the swamp's `pteff`), `vertices_most` 54 to 60, nothing refused,
  no region full, no ring cut, `bound_seen` 0x3434, `bound_last` 128. Their weight is small: one particle draw a frame, at most 54 to 60
  vertices in a frame (`vertices_most`), 0 to 48 in the frames the state rows read (`vertices`; the bonfire's sparks); the spells are classic draws, carded as at T5a (`layer` from 6 to 8,897 while they burn).
  **The bonfire's puddle** (the streak box, `Analyse-T5-Pictures.py`'s, mean of the display pictures 1800 to 3600): `pt` 159.3,
  `pteff` 160.9, the witness 154.7, `rteff` 160.8; a control box on the tower (x 1300..1499, y 300..499) 68.8, 68.9, 67.4, 70.5:
  T5a's figures again (159.4, 160.7, 154.5), the particles adding nothing measurable there. **The spells in the water**
  (`t5/sheet-t5b-spells.png`, casts 1 to 3 at 900 and 1,600 ms): every arm casts; under Firestorm the swamp's water shows the flame
  in every PT arm, `pt` included (the reflected leg meets the lit character), and the camera-look shots do not align (the pose at a
  given time differs between runs), so no card's share is read from them. Fire Orb's burst at 900 ms (a flame cloud at the screen's
  left) is in all three PT runs with cards (`pteff` p3 and p4, `ptwit` p4) and in neither of the two others (`pt`, `rteff` p4). Its
  cause is open: the cards enter only the specular legs (the water's mirror and the glass's leg, `EffectsComposed`'s four callers) and
  the cloud stands over the sky and rough bark, so not a card's reflection by that reading; the burst's phase (in the runs without it
  the character is further on in the cast at 900 ms), a timing effect of the cards' cost, or the particles' second, streamed draw are
  not told apart; a still view would test it (the integrity review's L-2).
- T5a's last named limits. The two stacks and the eviction (tested only in HLSL): a C++ mirror of `EffectsOver`'s composition after its
  walk, `EffectCardsCompose`, tested against a sorted reference (up to eight cards in any order, more met farthest first, more
  additive ones in any order: exact; an opaque nearest card hides every full-size card behind it), the nearest count compared by the build (`5b2ef6f8f`).
  Left as named limits, to be judged on the cost and the sheet: the walk reads each candidate's texel when met and the kept ones'
  again when it composes them (up to eight more reads a ray, inside the cost measured below); the smallest size class (8 texels) for
  a far or small card, its reflection presumably coarse (inferred, not measured).
- Its review (`2576bcf6f..5b2ef6f8f`): no High, two Medium, four Low. **M1** (« the evicted composed in the order met »: in the order
  evicted, which differs): corrected in effect_cards.h and rt_effects.hlsli. **M2** (the new card evicted never tested with cards whose
  order matters): the cards beyond the nearest met farthest first, the nearest shuffled among them, exact by construction, both branches
  run. **L1** (ties): a new card tying the farthest kept is the one evicted, stated and tested. **L2** (the layer cards' u 0): a real
  alpha map. **L3** (the build's comparison passing when both reads fail): both checked, compared as numbers. **L4** (the counts fixed):
  from kEffectCardNearest.
- Its fixes' review (`5b2ef6f8f..c6ae8b7ab`): no High, one Medium, three Low. **M1** (the define's comment still « the order met »):
  corrected. **L1** (the walk's comment without the tie): « or ties it ». **L2** (300 rounds whatever the count; nothing asserting both
  branches ran): 15 x (2 N + 4) rounds, both evictions counted and required. **L3** (« hides the rest »: a layer card behind still
  composes over it): « every full-size card behind it ». The build of the first fixes (`build-t5b15`) refused the test: two variables
  named `near` and `far`, windows.h's macros; renamed. In `build-t5b16` (every test passing, 302 compositions).
- The cost (slot p5, 14:22 to 14:36 Paris, `build-t5b16`, block EG: the bonfire, 1920x1080, GPU zones, two repeats, PC whole, every
  run clean and restored; `t5/Analyse-T5-Cost.py`, the first 600-frame window dropped, means weighted by frames; about 105 s a run, so
  2 windows of 600 frames for RT with cards, 3 for RT without, 4 for each PT arm, against T5a's 8 to 13: its runs went on to the
  timeout, the close click refused, fixed since by `206a71f6a`; the arms of one slot of equal length), in µs, repeat 1 / 2:
  | arm | frame | rt_reflect |
  |---|---|---|
  | RT, cards off | 24,720 / 24,924 | 17,394 / 17,490 |
  | RT, cards | 28,771 / 28,938 | 21,046 / 21,103 |
  | PT, cards off | 15,820 / 15,856 | 5,340 / 5,363 |
  | PT, cards | 18,668 / 18,411 | 7,877 / 7,672 |
  The cards cost 4.0 ms a frame at RT (T5a: 2.1 to 2.3) and 2.6 to 2.8 ms at PT (T5a: 2.1 to 2.5), mostly in the rays' walk
  (rt_reflect +3.6 ms at RT, +2.4 ms at PT). The cards grew from about 3,200 triangles a frame to about 4,000 (`native_rt_effects_state`,
  `triangles`; T5b keeps the triangles behind or across the eye's plane and adds the particles' few), more candidates on each ray; the
  RT level traces a specular ray from every pixel, hence its larger rise (inferred from the counts, not split by measure). The cards
  off cost what they cost before T5b, inferred, not measured (the cards' code runs only with them on: the stream pass under
  `all.cards`). Thomas's rule (2026-12-06): no cheaper walk at a
  loss of quality; none is proposed.
- The default (D-0341): Thomas, 14:56 Paris, « RT aussi » (the coordinator had asked « en PT seulement ? »), then « RT chez nous c'est
  Ombres, reflets, ambiant », « Comme cyberpunk »: the cards on at both levels, play sessions included (`20_startup_phases.inc`),
  `no-rt-effects.flag` a bounded run's way back (Run-StartupTrace accepts it; Run-I149T5's arms without cards take it); the witness
  stays a bounded run's. Other runners' RT and PT arms now carry the cards: their baselines move by the cards' cost.
- `build-t5b4`, then `build-t5b5` (with the glass leg): every test passing (`effect_cards_test`: the stream declarations against the census, the maxout read, the x-y-w
  inverse, the columns). Run live since (slots p1 to p4 above); the cost in p5 (above).

### T5b's reviews at the merge

- The final review (final-reviewer, `main...3d13d7b0d`, `main` `3a9a23e70`, the tree built as `build-t5b17`): no High, four Medium,
  seven Low.
  - **M1** (the columns « answered »: at the bonfire classes 16 to 64 still asked past their room, and the columns moved every few
    frames): both true. At the bonfire (`i149-t5ep4r1-*`, `i149-t5egp5r1-*`) the 16-, 32- and 64-texel classes asked up to 1,328,
    1,352 and 2,430 triangles against rooms of 512 to 1,024, 640 and 1,856: the demand's tile area (about 11.8 M texels) is past the
    atlas' (8.4 M), so the columns cannot hold it; the overflow takes the next smaller tile (the GS), its texels coarser; a limit,
    stated (a larger atlas or smaller tiles at a distance: not done). In the swamp (`i149-t5ecp4r1-*`) every class held, yet the
    columns moved 1,543 to 1,784 times in about 4,000 to 4,600 frames: now kept unless the new ones leave less of the demand's area
    unplaced by more than 5 % of it (`EffectCardNextColumns`, tested; `c3a0ec3f3`).
  - **M2** (four constants written twice, uncompared: the columns' unit, the particles' cell and draw count, the b13 size): the
    build compares them, the b13 size by HLSL's packing (`c3a0ec3f3`; each comparison made to fail once by hand).
  - **M3** (the final code, default on and lane A's `rt_reflect` merged in, never run): run in the slot p6 (16:42 to 16:58 Paris,
    `build-t5b22`, the head `58b074f8b`'s tree; every run clean, no fault, restored by hash). Block E: `rt` (`no-rt-effects.flag`)
    journals `native_rt_effects` off by the flag; `rteff` and `pteff`, no card flag at all, journal it on and card the particles
    every frame (`streamed` = `drawn` 1,573 and 2,173, nothing refused), the columns moved once from T5a's in the whole run
    (`layouts` 1, against 26 to 58 at the bonfire in p4: the margin), the large classes still asked past their room (M1's limit).
    EG, one repeat (`rtgpu`, `rtgpueff`; 3 and 2 windows): the frame 25,064 against 27,577 µs, the cards 2.5 ms at RT
    (`rt_reflect` 17,433 against 19,543, +2.1 ms), below p5's 4.0 on `build-t5b16`; one repeat, short runs: not read as a gain.
  - **M4** (the default on changes the pictures under the validated witnesses that frame an effect): the one witness with an entry,
    `I-0113 gap 2` (the Firelink chair), run on `build-t5b22`: chair_yavg 51.4 with the cards (default), 52.1 without
    (`no-rt-effects.flag`, the same walk by Run-ZoneWalk), and 50.5 on `main`'s launcher build (`3a9a23e70`'s module, built 11:52);
    the band 30 to 50, the mark 39.1. The cards do not move it (within the runs' spread, about 1.5 between two runs of the same
    code); `main` itself is past the band (46.6 on 2026-12-02, I-0144), a drift before this branch, told to the coordinator for lane
    A and Thomas; not this branch's to fix (`i149-t5b-witness-chair`, `-nocards`, `-main`). No VALIDATED block is touched (the gate).
- After the merge (`1e7fb7174`): the launcher rebuilt, the start check `start-1e7fb7174` passed; `Clear-DiskCache -Apply`: 8 build
  folders older than 48 h, 3.1 GB, 158.8 GB free on C:.
  - **L1** (no row for the flags refused outside a bounded run, « refused » for the way back, no row without rays): a refusal row
    for each, « off » for `no-rt-effects.flag` and without rays (`c3a0ec3f3`). **L2** (stale records: the investigations' index,
    DESIGN §6.1's flag and limits, two « wait for a slot », STATE's « What runs natively »): rewritten. **L3** (the vertices' figures
    contradicting): `vertices_most` and `vertices` told apart. **L4** (« the flag off is unchanged »): labelled inferred. **L5**
    (`-LeaveBonfire` with `-LookSweep` or `-TalkKeeper`, which start from the spot at the bonfire): refused (`c3a0ec3f3`).
    **L6** (only the L24 particle signature streamed live; L26 and L27 never ran): left, a limit. **L7** (the generator check only
    warns when the census is absent, a checkout without the evidence junction): left, by design (the census is evidence, not code).
- The step review of its code fixes (step-reviewer, `3d13d7b0d..c3a0ec3f3`): no High, three Medium, three Low. **M1** (the margin a
  share of the demand: past the atlas it grew to about half of it, so a layout placing a third of the atlas more was refused): a share
  of the demand's area or the atlas', the smaller. **M2** (the test's oversubscribed case kept by the strict comparison alone, the
  margin untested, NaN and infinite demands untested): cases just under and over the margin, past the atlas, and NaN, infinite and
  negative demands. **M3** (the refusal rows only with rays; the witness dropped without a row beside `no-rt-effects.flag`): out of
  the rays' branch, and a row for the witness so refused. **L1** (`-HitKeeper` without `-KeyPath` also starts at the bonfire;
  `-LookSweep` after a travel does not): refused and accepted accordingly. **L2** (the b13 parser fooled by a block comment): every
  comment stripped from the file first. **L3** (an empty cbuffer against a zero constant would pass): at least one field required.
- The second step review (step-reviewer, `c3a0ec3f3..4a8851eb5`): no High, one Medium, four Low. **M1** (the margin's cases 19 and 61
  tiles from it, pinning it only between 0.015 and 0.147): 535 kept and 545 moved, pinning it between 0.043 and 0.061. **L1** (the NaN,
  infinite and negative cases passing with their filters out): one case each beside the moved one (corrected by the third review).
  **L2** (a `/*` inside a line comment): both comments stripped in one pass, whichever opens first. **L3** (`-LeaveBonfire`'s comment):
  the new refusals listed. **L4** (with rays, the refusal rows now precede `native_rt_path` and `native_rt_effects`): stated, no reader
  depends on the order.
- The third step review (step-reviewer, `4a8851eb5..1f62ed944`): no High, one Medium, three Low. **M1** (the comment's claim of which
  case catches which filter true for EffectCardColumns alone; NextColumns' negative clamp guarded by none): the claim per function,
  a negative demand beside the kept case. **L1** (535 and 545 pin the margin to 0.043..0.061 only): 538 and 539, 0.0483..0.0501.
  **L2** (the odd demands only checked against T5a's columns): against the clean case's columns. **L3** (« -LookSweep before a
  travel » where it is also refused without one): « without a travel or before one ».
- The fourth step review (step-reviewer, `1f62ed944..3e44b94e3`): no High, no Medium, three Low. **L1** (NaN and infinite tested
  beside the moved case only): beside the kept one too. **L2** (« the NaN, the infinite and the negative kept cases »: there were
  no NaN or infinite kept cases): the moved and kept cases named. **L3** (the decimals rounded the permissive way): the fractions
  alone.
- The fifth step review (step-reviewer, `3e44b94e3..0cb493368`): no High, no Medium, one Low. **L1** (the infinite moved case also
  catches EffectCardColumns' filter, unnamed): left; it gets there only through a NaN converted to an integer (undefined behaviour)
  and the rounding's fix-up, nothing a test should be counted on for; the comment names the cases that catch each filter by design.
- The integrity review (integrity-reviewer, `main...1836d04a0` with this section): no High, no Medium, four Low; every figure checked
  reproduced from the evidence (the cost table's eight cells, T5a's 2.1 to 2.3, the triangles, p1 to p4's counts, the puddle and the
  control box, the final review's M1 figures; every run clean and restored). **L-1** (the cost runs much shorter than T5a's, unsaid):
  the windows and the cause stated with the table. **L-2** (Fire Orb's cloud in 3 of 3 PT runs with cards, 0 of 2 without, called
  « not a card » by reasoning): the pattern stated, the cause left open. **L-3** (the sheet shown before D-0341 without a record; PT
  only): its origin in « Evidence », the RT half named as Thomas's word and the cost. **L-4** (the oversubscribed test case not
  testing the margin): the step review's M2, answered there. Its note that the final tree had not run live: M3 above; the summary's
  cost now names `build-t5b16`.
