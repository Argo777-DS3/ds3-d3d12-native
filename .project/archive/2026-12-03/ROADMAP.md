# Roadmap (archived 2026-12-03, before the regrouping by theme, D-0332): everything left, phase by phase, workstream by workstream

The general plan Thomas accepted on 2026-11-12 (D-0273, D-0274): five phases, twenty-one numbered workstreams, in the advised
order. A finished step keeps one line here; its account is in its investigation's RESULT. The longer text of 2026-11-15 is in
[archive/2026-11-15/ROADMAP.md](../../archive/2026-11-15/ROADMAP.md) (D-0291), the earlier ones in tag `archive/pre-roadmap-2026-11-12`
([ARCHIVE.json](../../ARCHIVE.json)). Current position: [STATE](../../STATE.md); programme contract: the [native
mandate](../../NATIVE-D3D12-RESET-MANDATE.md); method: [WORKFLOW](../../WORKFLOW.md); RT/PT design (historical): [RT-PT-PLAN](../../RT-PT-PLAN.md);
D-0228's list (historical): [FINISH-LINE](../../FINISH-LINE.md). Sizes (S, M, L, XL) are estimates; « (plan) » marks a step the plan
added and Thomas accepted with it.

## Capabilities

- **C1**, reproducible analysis baseline: acquired 2026-09-19 (DS3 1.15.2.0, K-0001/K-0002; [decompiled/README](../../../decompiled/README.md)).
- **C2**, the original D3D11 renderer's map: a read-only reference, recovered only for a named native decision.
- **C3**, the native D3D12 backend, « Dark Souls III: Rekindled »: **current**, phases 0 to 2. First milestone accepted with
  reserves on 2026-10-19 (D-0194). Final acceptance: the complete game and its DLC with the original D3D11 renderer unavailable.
- **C5**, the release: phase 3.

## Rules that govern every workstream

- No D3D11 bridge, wrapper, translation or fallback (D-0096); Elden Ring's architecture, improved, without its known defects
  (D-0195); families and engine mechanisms, never one asset (D-0150, D-0161); resolution and presentation are inputs
  (D-0151); every supported language (D-0153); existing native components reused (D-0154).
- The lighting is traced: no raster lighting, no lighting cheat, no fallback without DXR (D-0235, D-0237, D-0251, D-0262; D-0328's cover);
  judged by its truth, not by the original's pixels (D-0249); the open-gaps work corrects only what stays visible with the
  rays (D-0250).
- Full production: no gate before a merge, a one-minute start check after it, the full control every three days (D-0227,
  D-0229, D-0230). Thomas's eye is the judge of a look (D-0268).

## The phases

| Phase | What it delivers | Workstreams | Pilots |
|---|---|---|---|
| **0. Close what is open** | R12 finished, I-0132 and I-0113 closed, the full control read | 1 to 3 | R, E, the control's thread |
| **1. The finish line (D-0228)** | The whole game natively with no fault and no missing effect, checked zone by zone; the compatibility probes | 4 to 10 | R, E, robustness, the game's tour |
| **2. The modern picture** | YEBIS replaced, HDR10, physical light sources, traced volumetric fog, remade textures | 11 to 13, 13a to 13d | Opus 5.5 (12), Fable 5.2 (11's 1 to 6), Opus (11's 7, 8), Opus, Sonnet (13) |
| **3. The release (C5)** | Resolutions, languages, controls, optimisation, final review, publication, `rekindled.dll`; NVIDIA cards first, AMD's FSR and Intel's XeSS after (D-0274, D-0302) | 14 to 18 | Opus |
| **4. Game additions** | ER-like animations and gameplay, ER's effects, game options, wishes | 19 to 21 | Fable to confirm (19) |

Phases 0 and 1 follow each other. Phase 2 starts with its study during phase 1 (read-only, no PC). Phase 3 waits for phase 2
for the optimisation and the final review; its compatibility probes come in phase 1 (workstream 10). Phase 4 holds studies
only before the release, unless Thomas decides otherwise. **The public release comes after phase 2** (Thomas, D-0273); the
installer with it, in workstream 18 (D-0300).

## Phase 0: close what is open

### 1. The full control every three days (D-0230)

- Every three days (D-0230). The last 2026-11-24 (I-0141 RESULT): PASS as an experiment's verdict (memory leg rerun alone;
  the gate's own INCONCLUSIVE), no fault; next due 2026-11-27.

### 2. Finish R12 and close I-0132 (pilot R): closed 2026-11-21

- I-0132 complete, its leftovers in workstreams 7 and 8; [archive](../../archive/2026-11-21/ROADMAP-workstream-2.md).

### 3. Open gaps: tranche 41, then close I-0113 (pilot E)

- Done 2026-11-12: I-0113 complete, the final table of the 27 gaps at the head of its
  [RESULT](../../../investigations/I-0113-open-gaps/RESULT.md); open and carried to workstream 5: gaps 16, 17, 23.
- (plan) One session of Thomas in play on the « fixed, never validated » gaps: still to hold, its list after the RESULT's table.

## Phase 1: the finish line (D-0228)

Workstreams 4 to 8 are independent and run at the same time, one game launched at a time.

### 4. Robustness: « skip the object and go on » everywhere

- **Closed 2026-11-13** with [I-0137](../../../investigations/I-0137-robustness/RESULT.md); its left items to workstream 16; A1 with
  the game in a second Steam library never checked live, before the installer ([archive](../../archive/2026-12-01/ROADMAP-workstreams-4-5-7-13.md)).

### 5. The effect and draw families not yet native (pilot E, [I-0140](../../../investigations/I-0140-effect-families/RESULT.md))

- Only what shows with the rays (D-0250). Steps, by family, from
  [STUDY-NOT-YET-NATIVE](../../../investigations/I-0113-open-gaps/STUDY-NOT-YET-NATIVE.md):
  1. Done but for Thomas's eye on the shafts 10003's brightness: pass 0x21 drawn, 0x20 never met (I-0140 t2, t24); 10003 (t10);
     the GPU particles' SH ones; the spot effect lights 11000 by the map's spot path (t27; identity INFERRED, m33 unseen).
  2. Decals: done (I-0140 tranches 6, 35); closed by Thomas (tranche 47): remade after ER (workstream 20).
  3. Single-model NPC phantoms; the burn MTD parameters.
  4. Gap 16 at 2560x1440 (blocked: the OLED unplugged); gap 3 (not reproduced, t30); menu views (D-0301, D-0305, D-0306;
     t28 to t41, [archive](../../archive/2026-11-26/ROADMAP-workstream-5-step-4.md)). Sheets: gap 16, portrait (26), mist (25).
  5. Cast natively beside the original (I-0140 tranches 13 to 24): done but Thomas's eye on tranches 13 to 21's strips (D-0181);
     its open rows in the [archive](../../archive/2026-12-01/ROADMAP-workstreams-4-5-7-13.md).
- Not here: YEBIS's refusals (cutscenes, exposure, glare, depth of field) go to workstream 11.
- Pilot: E, Opus 5.5 high; `ghidra-research` for targeted decompilation. Size L.

### 6. The tour of the whole game (plan, [I-0139](../../../investigations/I-0139-game-tour/RESULT.md)): closed 2026-11-15

- 433 reference runs (D-0284); rows not reached: workstream 16; replayed at the end; [archive](../../archive/2026-11-16/ROADMAP-workstream-6.md).

### 7. RT/PT leftovers after R12 (pilot R)

- Steps, in this order:
  1. The DLC arrivals: closed 2026-11-27 ([I-0146](../../../investigations/I-0146-dlc-arrivals/RESULT.md)).
  2. FINISH-LINE 8 ter (D-0255), the change-driven collect: closed 2026-11-28 ([I-0147](../../../investigations/I-0147-change-driven-collect/RESULT.md); H3 and 4b to 15).
  3. Closed: [I-0143](../../../investigations/I-0143-rt-material-families/RESULT.md), [I-0145](../../../investigations/I-0145-spell-model-emitters/RESULT.md).
  4. Never looked at in the zones' tour: Ray Reconstruction's local-light noise (the ReSTIR DI condition), the lit cumulus,
     a size off 16:9, NRD 0.8 darker; the probes' origin under the floor (I-0147 « Next »).
  5. Frame generation: screen-mode changes with it on (I-0131), its value on the OLED; V-sync forced off while it runs, the
     choice restored after (Thomas 2026-11-27, not urgent; the advice in the [archive](../../archive/2026-12-01/ROADMAP-workstreams-4-5-7-13.md)).
  6. R11b's leftovers (I-0132 R12h step 2): the interior PT cost, SER's unit test and second GPU, the pipelines made at first use,
     a cold driver cache with SER, NIS's first sharpened frame.
  7. The cutscenes' lighting, [I-0141](../../../investigations/I-0141-cutscene-lighting/RESULT.md) (tranches 1 to 35; D-0279, D-0282,
     D-0293, D-0294, D-0297). Left: 32000010's storm state (hold 4's veil, I-0144 « Tranche 6's rest: t26.a again »); 32000020 darker; the valley's set 300; the Road of
     Sacrifices darker and 41000000's body brighter (workstream 12's, INFERRED); m32's 8 models; 34010010 lighter, 41000060 cut 0
     darker (I-0138 t10). Earlier: [archive](../../archive/2026-11-25/ROADMAP-workstream-7.md).
- Emissive surfaces as light sources (lava, crystals) belong to workstream 12.
- Pilot: R, Opus 5.5 high. Size L.

### 8. Cadence and the unlocked frame rate: the leftovers

- Steps ([I-0114](../../../investigations/I-0114-unlocked-framerate/RESULT.md) left them to « a cadence workstream »): the follow
  camera's drift at 240; the witnesses never taken (stairs, lock-on, ledges, ramps, the jump's takeoff under 60, the 30
  frames/s events); UNLOCK-READY §5's physics, effects, post and interface rows; the OLED's 280 Hz clock never paced, Reflex's
  latency never measured; the 60 frames/s path through the installed corrections compared with the original's; gap 27 (k
  held at 1 under 60: an exception to D-0244's « one logic at every rate », recorded as such by D-0273 and looked at again
  here).
- PC: the OLED on and Thomas present, measure runs (the whole PC). Pilot: Opus 5.5 high, numbers by `measure-tools`. Size M.

### 9. I-0127, the effects' batching: closed 2026-11-12 without step C (D-0273, [archive](../../archive/2026-11-27/ROADMAP-workstream-9.md))

### 10. The compatibility probes (D-0300)

- The probes on Thomas's PC: a run under WARP, GPU-based validation, a video-memory budget limited to 4 then 6 GB. The production
  build and the installer moved to workstream 18 (D-0300).
- After workstream 2 and workstream 4's A1. Pilot: Opus 5.5 high. Size S.

## Phase 2: the modern picture

Thomas's order (D-0264): the post-processing chain first, the physical sources after it.

### 11. The modern post-processing chain in YEBIS's place (D-0262, [I-0138](../../../investigations/I-0138-modern-post-chain/RESULT.md)): closed 2026-11-25

- Tranches 1 to 10; closed by Thomas 2026-11-25 12:29 (the bloom YEBIS's until 12 and 13): [text](../../archive/2026-11-25/ROADMAP-workstream-11.md).
- After workstreams 12 and 13 (Thomas, 2026-11-16 09:56 and 09:58, « Et si on les réécrit ? », « Cool »): our own grading LUTs by DS3
  area for the Rekindled colorimetry, over its global base (the vivid variant): generated by a script from a few settings an area
  (temperature, tint, saturation, contrast, tinted shadows and highlights) that mark each area's dominant colour (Thomas, 10:06:
  « le bleu froid pour Irithyll ou encore le violet pour le bastion de Farron », examples), into 16x256 strips (the Rekindled entries, which draw no LUT today, take one first), judged by
  Thomas on before/after sheets from the tour's references, in batches; ER's LUTs a style reference only, none of their values
  (D-0274). The tool may be prepared before. Size M.
- After workstream 13 (Thomas, 2026-11-16 05:55 and 05:57): on an HDR10 chain, a gentle widening of the colours from Rec. 709
  toward BT.2020 inside the « Rekindled » colorimetry (its vivid colours after Elden Ring), not an option of its own, after what
  Elden Ring's HDR mode does (read in its Ghidra project, read-only); it makes more sense once the textures are de-lit. Size S.
- Open (STUDY §6, PLAN §6): which records each cut of a cutscene selects beyond 32000010 and 32000020 (8g).

### 12. Physical light sources and the traced volumetric fog

- The end of the lighting cheat (D-0262), in part reversed (D-0328: fills and GB4 under cover).
- Steps: the CONTRACT's tranches. Archived: [11-25](../../archive/2026-11-25/ROADMAP-workstream-12.md), [11-26](../../archive/2026-11-26/ROADMAP-workstream-12.md).
- The spells' models ([I-0145](../../../investigations/I-0145-spell-model-emitters/RESULT.md)): Divine Pillars of Light's pillar.
- [I-0144](../../../investigations/I-0144-physical-light-sources/RESULT.md): 1 to 4 (D-0308 to D-0318); 5a to 5j, 5c as its RESULT says
  (5m stopped; test flags as STATE lists them); tranche 6: D-0328, D-0282 consumed. WS 13: painted light.
  [STUDY](../../../investigations/I-0144-physical-light-sources/study/STUDY.md), [THOMAS-WITNESSES](../../../investigations/I-0144-physical-light-sources/study/THOMAS-WITNESSES.md).
- Pilot: **Opus 5.5** (D-0315); Fable 5.2 the fog's design.

### 13. T1, the textures

- Thomas's own copy de-lit and upscaled; he publishes them himself, outside the installer.
- Steps: the replacement folder read by the renderer; the tool chain (chaiNNer, Real-ESRGAN, texconv) and a per-zone
  procedure; one pilot zone judged by Thomas; the rest of the game in batches; the real texture-quality row and the
  anisotropy apart ([wish](../../wishes/TEXTURE-QUALITY.md)); DirectStorage only if the loads ask for it.
- The characters first (Thomas, 2026-11-16): the skin, hair and faces after Elden Ring, its shaders and material settings read
  in its Ghidra project (read-only) and remade as ours; its files only as local trials, nothing distributed (D-0279); the
  quotations in the [archive](../../archive/2026-12-01/ROADMAP-workstreams-4-5-7-13.md).
- The de-lighting is judged after workstream 12; the tooling may be prepared before. The upscale holds the GPU: never during
  a measure. Pilot: Opus 5.5 high for the chain, Sonnet 5.5 for the batches. Size L.
- A dome's painted glow, which nothing in 12 moves (option 3, `rt-sun-light.flag`, turns only the disc meshes; DESIGN-SUN §4), is retouched here.
- After the pilot zone, judged on the same zone (Thomas, 2026-12-01 00:42, `cmsg_01WS3kM3ZoUH1zM6HanT1et69PPneLhfYcZdb8cMNgBk68`): the
  normal maps redone or strengthened (the fine relief, what reads flat), and DS3's specular and gloss maps taken up again for the
  traced, physical lighting (roughness, shine).
- An idea for after this workstream (Thomas, 2026-12-01 00:44, `cmsg_01WS3kM3ZoUH1zM6HanT1et6NhrHXJ8gnsyTcqbQ2sjjaK`, « prendre la
  base et l'améliorer »): the geometry improved without being redrawn, the angular silhouettes smoothed by subdivision and real
  relief from the textures (displacement), tuned by family of objects so that sharp edges stay sharp, judged on sheets; its cost
  weighed with the end-of-project optimisation.

### 13a. The water redone (2026-11-26, after 13)

- The water looks dated, « 2016 »: rework the surface, the waves, the transparency by depth, the refraction and the foam at the
  edges. The traced reflections already work: keep them.

### 13b. The vegetation (2026-11-26)

- Light through the leaves (translucency), soft shadows, wind. The grass first (I-0144 « Tranche 4's rest »).

### 13c. The particles (2026-11-26)

- Fire, sparks, mist and the spells' effects modernised and lit by the traced lighting; fire and blood remade by us, ER's look the
  base, no ER file (Thomas 2026-11-30 12:51 to 12:56); the 10003 shaft sprites go where traced shafts show (12:47).
- Pilot for 13a to 13d: Opus 5.5 high.

### 13d. The PT traces everything (2026-11-26)

- Thomas's RT presets (Low, Medium, High; the PT above), for the end: [archive](../../archive/2026-11-26/ROADMAP-workstream-15.md).
- The cover's fills occluded by the rays at the PT level here (Thomas, 2026-12-02 11:50).
- **The PT traces everything** (Thomas, 2026-11-26 02:00 to 05:09: « je veux tout tracer avec le PT »); the PT is true path tracing, not a modified RT; at the RT level three
  sub-settings (RT lighting, shadows, reflections). His list of what is traced:
  reflections (water, metal, wet floors); refraction and transparency (glass, crystal, water seen in depth); light through skin,
  wax and leaves; caustics (water, glass); fog and volumes (light shafts with real shadows); particles and effects (flames and
  spells that really light and reflect).

## Phase 3: the release (C5)

### 14. Hardware and configurations

- NVIDIA first; then AMD's FSR 4.1 upscaling (RX 9000; RX 7000/6000 through Adrenalin 26.10.1, to check), FSR 3.1 upscaling
  and frame generation; Intel's XeSS possible (D-0302; « last » the pilot's reading); who tests them open; the rays on AMD not
  decided. A small card is stood for by workstream 10's limited video-memory budget.
- Steps: resolutions (4K, odd sizes, ultrawide, 16:10), two monitors, Resizable BAR; every language of the game; keyboard and
  mouse; the Xbox and PS5 button icons. Pilot: Opus 5.5 high. Size M.

### 15. The second optimisation review

- The aim of about 120 frames/s (Thomas noted « 20fps en PT 4 rebonds »), after phase 2, which changes the costs. It holds
  the engine thread's leftovers (the frame step under the native renderer, DS3's spinning frame limiter replaced by a timed
  wait, the render worker's frame at m45) and, from I-0113, the TAA's reactive forms' GPU cost and the Firelink walls'
  follow effect asking the game again once a frame; from I-0138 tranche 9, the TAA's mip bias 0 under the jitter, its clip's test,
  the stone's 0.85 to 0.79 of 2026-11-11; I-0147's H3 and 4b. PC: measures. Size M.
- D-0304's extra work: [OPTIMISATION-SURVEY](../../OPTIMISATION-SURVEY.md) (eleven items); text in
  [archive](../../archive/2026-11-26/ROADMAP-workstream-15.md).

### 16. The complete review and the cleanup

- A fresh code review of all `native/` (as I-0120); the reviews' « recorded, left » points; I-0137's left items; I-0139's rows not reached (its RESULT « Suggested next step »)
  and the movie and NPC dialogue audio the tour did not check; the
  development flags and tools; the worktrees and branches (deletions are Thomas's to run); **a short release checklist that
  replaces the table of the 13 obligations** in STATE, which stays there until the checklist is written. Size M.
- **Thomas's retest in play** (no scripted witnesses meanwhile): [RETEST.md](../../RETEST.md).

### 17. Interface finishing

- The start logos on black as ER's, the help texts in every language, what the game's tour found in the menus. Size S.
- Thomas, 2026-11-30 12:57 and 12:59: the shader compilation screen's music a sound of the game's own files; the Bandai Namco
  logo the original on black (the recent one is no base-game file). E's or 17's.
- Thomas, 2026-11-25 10:04: a « Return to Desktop » button beside « Quit Game » in the in-game options, as Elden Ring's System page (his capture): copy ER's option, saving first; ER may be decompiled;
  the title bonfire sound reviewed (a poor second sound under the crackle, too loud); the artificial
  fire taken off the shader compilation screen. E's or 17's, whichever comes first.
- Thomas, 2026-11-25 12:04 to 12:06: the bloom's slider replaced by a bloom on/off switch, its strength the fixed one (YEBIS's
  today, 12:29; reviewed after workstreams 12 and 13); a lens flare on/off option added. E's. Thomas, 2026-11-30 23:01 to
  23:03: the lens flares around the sun, an exception he accepts to « no artifice », on by default, a menu option; the sun's
  alone, never under the eclipse or the moon (Irithyll, Anor Londo; 2026-12-01 09:33)
  (`cmsg_01WS3kM3ZoUH1zM6HanT1et6RnNqp6niE6PPTXBQorqsPL`, `cmsg_01WS3kM3ZoUH1zM6HanT1et6JjYkWRAoESonFph2U9f8vS`,
  `cmsg_01WS3kM3ZoUH1zM6HanT1et62Bm9t46XLJSA2Y1AncbqRS`, `cmsg_01WS3kM3ZoUH1zM6HanT1et6TNC5gvYjrFx9yMsyDzsnSu`).
- Thomas, 2026-11-26 04:40: replace the button icons: PC, PlayStation, Xbox, Nintendo, by the controller plugged in,
  adjustable in options, live switch on the last device used. Both ER and DS3 stay on Xbox icons whatever the device (Thomas,
  04:47): the switch and the sets are Rekindled's addition.

### 18. Publication

- First (D-0300, from workstream 10): the production build without development hooks, flags or test launchers; the installer
  (D-0267: the renderer and the settings page only, over the player's own game, the original executable required, no texture,
  game fixes as options); no NVIDIA DLL distributed (D-0274): how the module starts and runs without them, how the player adds
  them, what the module compiles in of NVIDIA's (NRD, SHaRC, RTXDI, D-0252); the Agility SDK's redistribution.
- **A complete review of the licences and of the security before anything goes public** (Thomas, D-0274: NVIDIA's code
  compiled into the module, the SDKs, the installer, what the repository holds); Thomas's decisions (where, when, in what
  form); the final installer; **last of all, `game_bootstrap.dll` renamed `rekindled.dll`**. The GitHub copy stays light and
  private and Thomas updates it himself (D-0274): no thread pushes, no decompiled code or game file goes on line, no public
  repository is planned.

## Phase 4: game additions

Nothing here is on the way to the release unless Thomas says so; studies may run before.

### 19. ER-like animations and gameplay ([I-0130](../../../investigations/I-0130-animation-study/RESULT.md))

- Steps: a run playing an edited c1100 clip (loose-file loading in the native module or Mod Engine 2: Thomas's decision);
  the standing-jump prototype; then one by one: jump on A/X, jump attacks, power stance, combos, guard counter, crouch,
  posture; the full decrypted Ghidra project when the gameplay needs it (D-0272); ER's clips need extraction tools (Thomas's
  decision).
- Pilot: Fable 5.2 high, to be confirmed by Thomas (D-0198). Size XL.

### 20. Effects and game options

- The blood remade after ER's (D-0233; Thomas, 2026-11-27 22:42), no ER file in the game, as 13's skin; ER's other effects
  (D-0233, feasibility not studied); the draw-distance option; the study of the off-screen
  enemies' update; the original's LOD defects (low priority).

### 21. Wishes

- [The NPC « Claude »](../../wishes/NPC-CLAUDE.md), [Thomas's new pyromancy](../../wishes/NEW-PYROMANCY.md),
  [the texture-quality row](../../wishes/TEXTURE-QUALITY.md), [a dynamic HUD as ER's](../../wishes/DYNAMIC-HUD.md), [a photo mode that moves the sun](../../wishes/PHOTO-MODE-SUN.md). No thread without Thomas's go.

### 22. The lantern (D-0311)

- A belt lantern as Elden Ring's for the dark zones (the character's own light goes after workstream 12's ambient): a
  royalty-free model, a traced light, a switch; [SEED](../../studies/lantern/SEED.md).

## What runs at the same time

| Lane | Now | Next | PC |
|---|---|---|---|
| R (RT/PT) | 7 (step 2) | support of 12 | short runs |
| E (open gaps) | 5 (I-0140) | as the coordinator says | short runs |
| The game's tour | 6 closed (I-0139); the full control (D-0230) next | its replay at the project's end | the ASUS at night |
| Cadence | 8 when Thomas and the OLED are there | 15 | measures, the whole PC |
| Fable | 12's fog (D-0315) | 19 if Thomas confirms | short runs |
| Study (S) | the animation clip | as Thomas says | nothing |
| Probes | 10 (A1's second-library check) | 18 (the installer, D-0300) | start checks |

The real limits: one game launched at a time (the ASUS's run queue is the bottleneck, above all with workstream 6), the whole
PC quiet during a measure, the main checkout exclusive for each merge, the weekly limit (D-0248). About five lanes at once is
the useful maximum.

## Models

- Opus 5.5 at high effort pilots every workstream by default (D-0245); final review at xhigh, `integrity-reviewer` before
  each merge (D-0268). Sonnet 5.5 does the mechanical work: targeted decompilation, measures, the tour's sheets, the texture
  batches.
- Fable 5.2 at high effort: workstream 12's tranches 1 and 2 (then D-0315) and workstream 11's tranches 1 to 6, done (Thomas, 2026-11-10; D-0281: the rest of
  workstream 11 and workstream 7's remainder by Opus 5.5 high); workstream 19 to confirm. Anything else case by case, on
  Thomas's word each time (D-0198).

## Open decisions

None: D-0273, D-0274 and D-0276 settled the plan's.

## Abandoned or outside this plan

- By FINISH-LINE: the measuring apparatus of before D-0227, the pop-in's leftovers unless a defect is seen, the small
  luminance residuals, the formal qualification of the 13 obligations and the open witnesses list.
- By decisions: any raster path with a traced equivalent (D-0251), the GPU-driven raster (D-0255, but D-0304's cull), RTX Mega Geometry
  (D-0238), the top level on async compute (3 % at most), the settings page of our own (D-0271), the Firelink walls' row,
  the two frame-rate sliders of the earlier roadmap (R12c's value row stays).
- Not planned: a generic denoiser (D-0274); a public repository (D-0274); a PT under NRD
  as a goal; a frame-generation multiplier above x2 (Thomas's card offers x2 only).
