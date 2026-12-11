# Roadmap: everything left, phase by phase, workstream by workstream

The general plan Thomas accepted on 2026-11-12 (D-0273, D-0274): five phases, numbered workstreams, in the advised order;
grouped by theme since 2026-12-03 (D-0332): every RT/PT item in workstream 12, every material and texture in 13. A finished step
keeps one line here; its account is in its investigation's RESULT. Earlier texts: [2026-12-03](archive/2026-12-03/ROADMAP.md)
(before the regrouping), [2026-11-15](archive/2026-11-15/ROADMAP.md), tag `archive/pre-roadmap-2026-11-12`. Position:
[STATE](STATE.md); method: [WORKFLOW](WORKFLOW.md); history: [RT-PT-PLAN](RT-PT-PLAN.md), [FINISH-LINE](FINISH-LINE.md). Sizes
(S, M, L, XL) are estimates; « (plan) » marks a step the plan added and Thomas accepted with it.

## Capabilities

- **C1**, reproducible analysis baseline: acquired 2026-09-19 (DS3 1.15.2.0, K-0001/K-0002; [decompiled/README](../decompiled/README.md)).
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
| **1. The finish line (D-0228)** | The whole game natively with no fault and no missing effect, checked zone by zone; the compatibility probes | 4 to 10 | E (paused), robustness, the game's tour |
| **2. The modern picture** | YEBIS replaced, HDR10; all the traced lighting, RT and PT (12.1 to 12.3); the materials and textures (13, 13a to 13c) | 11 to 13 | Opus 5.5, two lanes (12); Opus, Sonnet (13) |
| **3. The release (C5)** | Resolutions, languages, controls, optimisation, final review, publication, `rekindled.dll`; NVIDIA cards first, AMD's FSR and Intel's XeSS after (D-0274, D-0302) | 14 to 18 | Opus |
| **4. Game additions** | ER-like animations and gameplay, ER's effects, game options, wishes | 19 to 21 | Fable to confirm (19) |

Phase 3 waits for phase 2 for the optimisation and the final review; its probes come in phase 1 (10). Phase 4 holds studies
only before the release, unless Thomas decides otherwise. **The public release comes after phase 2** (Thomas, D-0273); the
installer with it, in workstream 18 (D-0300).

## Phase 0: close what is open

### 1. The full control every three days (D-0230)

- Every three days (D-0230); the last 2026-11-24 (I-0141 RESULT: PASS, no fault); STATE carries the next due date.

### 2. Finish R12 and close I-0132 (pilot R): closed 2026-11-21

- Its leftovers in 12 and 8; [archive](archive/2026-11-21/ROADMAP-workstream-2.md).

### 3. Open gaps: tranche 41, then close I-0113 (pilot E)

- Done 2026-11-12: I-0113 complete, the final table of the 27 gaps at the head of its
  [RESULT](../investigations/I-0113-open-gaps/RESULT.md); open and carried to workstream 5: gaps 16, 17, 23.
- (plan) One session of Thomas in play on the « fixed, never validated » gaps: still to hold, its list after the RESULT's table.

## Phase 1: the finish line (D-0228)

Workstreams 4 to 8 are independent and run at the same time, one game launched at a time (7's rest is in 12 since D-0332).

### 4. Robustness: « skip the object and go on » everywhere

- **Closed 2026-11-13** with [I-0137](../investigations/I-0137-robustness/RESULT.md); its left items to workstream 16; A1 with
  the game in a second Steam library never checked live, before the installer ([archive](archive/2026-12-01/ROADMAP-workstreams-4-5-7-13.md)).

### 5. The effect and draw families not yet native (pilot E, [I-0140](../investigations/I-0140-effect-families/RESULT.md))

- Only what shows with the rays (D-0250). Steps, by family, from
  [STUDY-NOT-YET-NATIVE](../investigations/I-0113-open-gaps/STUDY-NOT-YET-NATIVE.md) (each step's state in the [archive](archive/2026-12-03/ROADMAP.md)):
  1. Done but for Thomas's eye on the shafts 10003's brightness (I-0140 t2, t10, t24, t27).
  2. Decals: done, closed by Thomas (tranche 47): remade after ER (workstream 20).
  3. Single-model NPC phantoms; the burn MTD parameters.
  4. Gap 16 at 2560x1440 (blocked: the OLED unplugged); gap 3 (not reproduced, t30); menu views (D-0301, D-0305, D-0306).
  5. Cast natively beside the original (tranches 13 to 24): done but Thomas's eye on tranches 13 to 21's strips (D-0181).
- Not here: YEBIS's refusals (cutscenes, exposure, glare, depth of field) go to workstream 11.
- **Paused, for longer** (Thomas, 2026-12-03, D-0332), with its share of 32000010's storm state (the
  effects' veil at hold 4, the classic builders' by I-0144 12.1 step 1, which withdrew the blade's lightning; the warm light seen without them): it resumes on Thomas's word.
- Pilot: E, Opus 5.5 high; `ghidra-research` for targeted decompilation. Size L.

### 6. The tour of the whole game (plan, [I-0139](../investigations/I-0139-game-tour/RESULT.md)): closed 2026-11-15

- 433 reference runs (D-0284); rows not reached: workstream 16; replayed at the end; [archive](archive/2026-11-16/ROADMAP-workstream-6.md).

### 7. RT/PT leftovers after R12: moved into workstream 12 (D-0332)

- Closed here: the DLC arrivals ([I-0146](../investigations/I-0146-dlc-arrivals/RESULT.md)), the change-driven collect
  ([I-0147](../investigations/I-0147-change-driven-collect/RESULT.md)), [I-0143](../investigations/I-0143-rt-material-families/RESULT.md),
  [I-0145](../investigations/I-0145-spell-model-emitters/RESULT.md). Its steps 4 to 6 are 12.2's, its step 7 (the cutscenes'
  lighting, [I-0141](../investigations/I-0141-cutscene-lighting/RESULT.md)) 12.1's; the R lane is lane B.

### 8. Cadence and the unlocked frame rate: the leftovers

- Steps ([I-0114](../investigations/I-0114-unlocked-framerate/RESULT.md) left them to « a cadence workstream »; in full in the
  [archive](archive/2026-12-03/ROADMAP.md)): the follow camera's drift at 240; the witnesses never taken (stairs, lock-on, ledges, ramps, the jump under 60,
  the 30 frames/s events); UNLOCK-READY §5's rows; the OLED's 280 Hz never paced, Reflex's latency never measured; the 60
  frames/s path against the original's; gap 27 (an exception to D-0244, D-0273).
- PC: the OLED on and Thomas present, measure runs (the whole PC). Pilot: Opus 5.5 high, numbers by `measure-tools`. Size M.

### 9. I-0127, the effects' batching: closed 2026-11-12 without step C (D-0273, [archive](archive/2026-11-27/ROADMAP-workstream-9.md))

### 10. The compatibility probes (D-0300)

- The probes on Thomas's PC: a run under WARP, GPU-based validation, a video-memory budget limited to 4 then 6 GB. The production
  build and the installer moved to workstream 18 (D-0300).
- After workstream 2 and workstream 4's A1. Pilot: Opus 5.5 high. Size S.

## Phase 2: the modern picture

Thomas's order (D-0264): the post-processing chain first, the physical sources after it.

### 11. The modern post-processing chain in YEBIS's place (D-0262, [I-0138](../investigations/I-0138-modern-post-chain/RESULT.md)): closed 2026-11-25

- Tranches 1 to 10; closed by Thomas 2026-11-25 12:29 (the bloom YEBIS's until 12 and 13): [text](archive/2026-11-25/ROADMAP-workstream-11.md).
- After 12 and 13 (Thomas, 2026-11-16): our own grading LUTs by DS3 area for the Rekindled colorimetry, generated by a script
  from a few settings an area that mark its dominant colour, judged by Thomas on before/after sheets (ER's LUTs a style
  reference only, D-0274; the tool may be prepared before; size M); then, on an HDR10 chain, a gentle widening from Rec. 709
  toward BT.2020 after Elden Ring's HDR mode (size S). His words in the [archive](archive/2026-12-03/ROADMAP.md).
- Open (STUDY §6, PLAN §6): which records each cut of a cutscene selects beyond 32000010 and 32000020 (8g).

### 12. The traced lighting, RT and PT, all of it (D-0332)

- Every RT/PT item of the plan, by theme (Thomas, 2026-12-02: « on regroupe tout par thème »): 7's rest and 13d came in; the
  materials are 13's, their traced transport 12.3's. The end of the lighting cheat (D-0262), in part reversed (D-0328). Two
  lanes, a thread each, never on the same sub-workstream (Thomas, 2026-12-03); Opus 5.5 high (D-0315), Fable only on Thomas's
  word. Archived: [11-25](archive/2026-11-25/ROADMAP-workstream-12.md), [11-26](archive/2026-11-26/ROADMAP-workstream-12.md).
- Done: [I-0144](../investigations/I-0144-physical-light-sources/RESULT.md) tranches 1 to 4, 5a to 5j, 5c.2, 5c.3, tranche 6's
  start and part of its rest (D-0307 to D-0331; defaults and test flags in STATE, Thomas's sheets in its « Next action »).

#### 12.1 Light and fog (lane A, I-0144 continued)

1. Tranche 6's rest: done (I-0144 « 12.1 step 1 »).
2. The cutscenes' lighting left by [I-0141](../investigations/I-0141-cutscene-lighting/RESULT.md): measured (I-0144 « Step 2's first
   measure »); m32's veils: D-0338 applied, 32000010 cuts 1 and 5 meet the original; open 32000010 cut 4 (the back lit), 32000020
   cuts 1 and 3 (the cover, a pale veil), cut 2 unplaced; left too the valley's set 300, the Road and 41000000's body, m32's 8 models.
3. The traced fog as a modern medium (D-0333 to D-0347): done as RESULT-07 to -15 say. Left: the lava's surroundings and its traced bounce (RESULT-15 « Leads left »); the grains' band (Thomas's eye), cost and pop; D-0335's haze reference (Thomas's eye; the Peak bridge base +14/+25).
4. The zones' tour (D-0181): done (I-0144); the Road, the Peak (D-0348), the chapel, Snowfield, Irithyll (D-0350), Farron
   settled; the cumulus alike on `build-a4a`, reflections open; D-0350's PT, borders, Effect
   casters elsewhere (RESULT-18). Earlier: [archive](archive/2026-12-05/ROADMAP-12.1-steps.md).

- Its files: `rt_fog.h`, `place_rules.h`; in `shaders/rt_reflect.hlsl` the fog entries (`FogEval` to `fog_probe`, `fog_density` to `fog_solve`);
  `cover_light.h`, `shaders/cover_scale.hlsl`, `scene_pass_lighting.cpp`, `game_bootstrap/07_scene_lighting.inc`, the lights'
  and the sun's parts of `12_scene_collect.inc`, the bloom (`glare_stage.*`, `post_glare*`), I-0144's runners. Size L.

#### 12.2 The RT picture's leftovers (lane B, a new investigation)

1. Ray Reconstruction's local-light noise (the ReSTIR DI condition, I-0128), NRD 0.8 darker, a size off 16:9, the probes'
   origin under the floor (I-0147 « Next »): was 7 step 4.
2. R11b's leftovers (I-0132 R12h step 2): the interior PT cost, SER's unit test and second GPU, the pipelines made at first use, a
   cold driver cache with SER, NIS's first sharpened frame: was 7 step 6.
3. Frame generation: screen-mode changes with it on (I-0131), its value on the OLED (Thomas there), V-sync forced off while it
   runs and the choice restored after (Thomas 2026-11-27; the advice in the
   [archive](archive/2026-12-01/ROADMAP-workstreams-4-5-7-13.md)): was 7 step 5.

- Its files: `streamline_host.*`, `rt_denoise.*`, `shaders/rr_guides.hlsl`, `raytracing_base.*`, `rt_probes.h`,
  `shaders/rt_lights.hlsl` and `.hlsli` (the sampling), `upscaler.h`, frame generation in `backend.*` and
  `02_frame_lifecycle.inc`; in `rt_reflect.hlsl` the GI, NRD compose, ReSTIR GI, cache, probe and SER entries (`GiMean` to
  `spec_compose`, `GiTemporal` to `probe`, the `_ser` entries). Size M.

#### 12.3 The PT traces everything (was 13d; after 12.2, by lane B)

- Thomas, 2026-11-26 (« je veux tout tracer avec le PT »): a true path tracer, not a modified RT; three sub-settings at the RT
  level (lighting, shadows, reflections); traced: reflections, refraction and transparency, light through skin, wax and leaves,
  caustics, volumes with real shadows, particles and spells that light and reflect (13a to 13c's traced side).
- The PT the RT setting's Ultra, no levels or sub-settings of its own (D-0346); the cover's fills occluded by the rays at the PT
  (Thomas, 2026-12-02 11:50); his RT presets at the end ([archive](archive/2026-11-26/ROADMAP-workstream-15.md)).
- [I-0149](../investigations/I-0149-pt-traces-everything/RESULT.md), size XL, tranches T1 to T9 (DESIGN §8), their state in its RESULT: T1 to
  T3, T5a and T5b (on by default, D-0341) and T6 merged; T4 and T7a partial; the PT's switch to the integrator Thomas's.

#### Two lanes without stepping on each other (D-0332)

- Each lane: its own worktree branch from `main` (STATE « Pilot branch », one entry a lane), its own build folder and object
  cache (`-Out`, `-Cache`), its own run labels (`i144-` for A, the new investigation's for B). Shared files (`rt_reflect.hlsl`
  outside both lists, `scene_pass_frame.cpp`, `scene_pass.h`, `rt_scene.*`, `01_state.inc`, `Build-GameBootstrap.ps1`,
  `rt_scene_test.cpp`): small hunks in a lane's own block, `main` merged into the branch before each merge, the second to merge
  resolves. If both must reshape `rt_reflect.hlsl` the same week, A first moves the fog's entries into `shaders/rt_fog.hlsli`
  (a pure move, merged alone).
- The PC: one game at a time, every slot through the coordinator; during a measuring run the other lane builds nothing (no
  Ghidra, no clangd, no heavy agent); one merge at a time, the merging lane's launcher rebuild and start check passed before
  the other merges. A has priority on the ASUS; B's OLED runs when Thomas is there, its cost measures in a whole-PC slot.
- At 50 % of the weekly limit no lane stops, exceptionally (Thomas, 2026-12-03 08:39; D-0248's 90 % and 99 % stand).
- **Lane A's brief** (2026-12-04 05:00): 12.1, I-0144 continued, Opus 5.5 high; `resume-thread`; its own branch; only 12.1's files.
- **Lane B's brief**: 12.3, I-0149 continued, Opus 5.5 high; `resume-thread`; its own branch; its tranches in DESIGN §8's order (RESULT
  « Next »); only 12.3's files and one-line hooks in lane A's.

### 13. Materials and textures (T1)

- Thomas's own copy de-lit and upscaled; he publishes them himself, outside the installer.
- Steps: the replacement folder read by the renderer; the tool chain (chaiNNer, Real-ESRGAN, texconv) and a per-zone
  procedure; one pilot zone judged by Thomas; the rest of the game in batches; the real texture-quality row and the
  anisotropy apart ([wish](wishes/TEXTURE-QUALITY.md)); DirectStorage only if the loads ask for it.
- The characters first (Thomas, 2026-11-16): skin, hair and faces after Elden Ring's shaders and material settings, read
  read-only and remade as ours, its files local trials only (D-0279).
- The de-lighting is judged after 12.1; the tooling may be prepared before. The upscale holds the GPU: never during a measure.
  Pilot: Opus 5.5 high for the chain, Sonnet 5.5 for the batches. Size L.
- A dome's painted glow, which nothing in 12 moves (option 3, `rt-sun-light.flag`, turns only the disc meshes; DESIGN-SUN §4), is retouched here.
- After the pilot zone (Thomas, 2026-12-01 00:42 and 00:44): the normal maps redone or strengthened and DS3's specular and
  gloss maps taken up for the traced lighting; then the geometry improved without being redrawn (subdivision, displacement by
  family, sharp edges kept), its cost weighed in 15. Quotations and message ids in the [archive](archive/2026-12-03/ROADMAP.md).
- Open: the altar cloth (I-0144, D-0339 F2).
- 13a to 13c are the matter, what the rays do with it 12.3's (13d moved there, D-0332).

#### 13a. The water (2026-11-26)

- The water looks dated, « 2016 »: rework the surface, the waves, the transparency by depth and the foam at the edges; the
  traced reflections already work, kept; the refraction and caustics traced in 12.3.

#### 13b. The vegetation (2026-11-26)

- Translucent leaves and grass as materials, wind; the grass first (I-0144 « Tranche 4's rest »); the light through them and
  their soft shadows traced in 12.3.

#### 13c. The particles (2026-11-26)

- Fire, sparks, mist and the spells' effects modernised; fire and blood remade by us, ER's look the base, no ER file (Thomas
  2026-11-30 12:51 to 12:56); the 10003 shaft sprites go where traced shafts show (12:47); their light and reflections traced
  in 12.3.

## Phase 3: the release (C5)

### 14. Hardware and configurations

- NVIDIA first; then AMD's FSR 4.1 upscaling (RX 9000; RX 7000/6000 through Adrenalin 26.10.1, to check), FSR 3.1 upscaling
  and frame generation; Intel's XeSS possible (D-0302; « last » the pilot's reading); who tests them open; the rays on AMD not
  decided. A small card is stood for by workstream 10's limited video-memory budget.
- Steps: resolutions (4K, odd sizes, ultrawide, 16:10), two monitors, Resizable BAR; every language of the game; keyboard and
  mouse; the Xbox and PS5 button icons. Pilot: Opus 5.5 high. Size M.

### 15. The second optimisation review

- The aim of about 120 frames/s (Thomas noted « 20fps en PT 4 rebonds »), after phase 2, which changes the costs: the engine
  thread's leftovers, I-0113's TAA reactive forms and Firelink walls' follow effect, I-0138 tranche 9's TAA points, I-0147's H3
  and 4b (in full in the [archive](archive/2026-12-03/ROADMAP.md)). PC: measures. Size M.
- D-0304's extra work: [OPTIMISATION-SURVEY](OPTIMISATION-SURVEY.md) (eleven items); text in
  [archive](archive/2026-11-26/ROADMAP-workstream-15.md).

### 16. The complete review and the cleanup

- A fresh code review of all `native/` (as I-0120); the reviews' « recorded, left » points; I-0137's left items; I-0139's rows
  not reached and the movie and NPC dialogue audio; the development flags and tools; the worktrees and branches (deletions
  Thomas's); **a short release checklist in place of STATE's table of the 13 obligations**. Size M.
- **Thomas's retest in play** (no scripted witnesses meanwhile): [RETEST.md](RETEST.md).

### 17. Interface finishing

- The start logos on black as ER's, the help texts in every language, what the game's tour found in the menus. Size S.
- Thomas's requests (2026-11-25 to 12-01, his words and ids in the [archive](archive/2026-12-03/ROADMAP.md)), E's or 17's, whichever comes first: the
  shader compilation screen's music from the game's own sounds and no artificial fire; the Bandai Namco logo the original on
  black; « Return to Desktop » beside « Quit Game » as Elden Ring's System page (saving first); the title bonfire's second
  sound reviewed; the bloom an on/off switch at its fixed strength (12.1 reviews the strength); a lens-flare option, on by
  default, the sun's alone (never the eclipse or the moon: Irithyll, Anor Londo); the button icons by the controller plugged
  in, adjustable, switching live (ER and DS3 keep Xbox's).

### 18. Publication

- First (D-0300): the production build without development hooks, flags or test launchers; the installer (D-0267: the
  renderer and the settings page over the player's own game, no texture); no NVIDIA DLL distributed (D-0274): how the module
  runs without them, how the player adds them, what it compiles in (NRD, SHaRC, RTXDI, D-0252); the Agility SDK's redistribution.
- **A complete review of the licences and of the security before anything goes public** (D-0274); Thomas's decisions (where,
  when, in what form); **last of all, `game_bootstrap.dll` renamed `rekindled.dll`**. The GitHub copy stays light and private,
  updated by Thomas alone (D-0274): no thread pushes, no decompiled code or game file on line, no public repository planned.

## Phase 4: game additions

Nothing here is on the way to the release unless Thomas says so; studies may run before.

### 19. ER-like animations and gameplay ([I-0130](../investigations/I-0130-animation-study/RESULT.md))

- Steps: a run playing an edited c1100 clip (the loading way Thomas's); the standing-jump prototype; then jump on A/X, jump
  attacks, power stance, combos, guard counter, crouch, posture (D-0272; ER's clips' extraction tools Thomas's decision).
- Pilot: Fable 5.2 high, to be confirmed by Thomas (D-0198). Size XL.

### 20. Effects and game options

- The blood remade after ER's (D-0233; Thomas, 2026-11-27 22:42), no ER file in the game, as 13's skin; ER's other effects
  (D-0233, feasibility not studied); the draw-distance option; the study of the off-screen
  enemies' update; the original's LOD defects (low priority).

### 21. Wishes

- [The NPC « Claude »](wishes/NPC-CLAUDE.md), [Thomas's new pyromancy](wishes/NEW-PYROMANCY.md),
  [the texture-quality row](wishes/TEXTURE-QUALITY.md), [a dynamic HUD as ER's](wishes/DYNAMIC-HUD.md), [a photo mode that moves the sun](wishes/PHOTO-MODE-SUN.md). No thread without Thomas's go.

### 22. The lantern (D-0311)

- A belt lantern as Elden Ring's for the dark zones (the character's own light goes after workstream 12's ambient): a
  royalty-free model, a traced light, a switch; [SEED](studies/lantern/SEED.md).

## What runs at the same time

| Lane | Now | Next | PC |
|---|---|---|---|
| A (12.1, light and fog) | 12.1 steps 1, 3, 4, m32's veils, D-0339 | 12.1's close | short runs, the ASUS first |
| B (12.2, 12.3; R's line) | 12.2; 12.3 to T7a (partial) merged; T7b, T7c, T7d's PT half on `claude/b-i149-t7f` | Thomas's word on its merge and T7d's RT half, his eye on T7a's sheet; T7's sheets at DESIGN-T7 §8's views (I-0149 « Next » 6) | short runs; the OLED with Thomas; whole-PC cost measures |
| E (open gaps) | paused for longer (Thomas, 2026-12-03) | 5 on Thomas's word | nothing |
| The game's tour | 6 closed (I-0139); the full control (D-0230) next | its replay at the project's end | the ASUS at night |
| Cadence | 8 when Thomas and the OLED are there | 15 | measures, the whole PC |
| Study (S) | the animation clip | as Thomas says | nothing |
| Probes | 10 (A1's second-library check) | 18 (the installer, D-0300) | start checks |

The real limits: one game launched at a time (the ASUS's run queue is the bottleneck), the whole PC quiet during a measure, the main checkout exclusive for each merge, the weekly limit (D-0248). About five lanes at once is
the useful maximum.

## Models

- Opus 5.5 pilots, effort high or medium (D-0245, D-0343); final review at xhigh, `integrity-reviewer` before
  each merge (D-0268). Sonnet 5.5 does the mechanical work: targeted decompilation, measures, the tour's sheets, the texture
  batches.
- Fable 5.2 at high effort: workstream 12's tranches 1 and 2 and its fog's design, workstream 11's tranches 1 to 6, done
  (Thomas, 2026-11-10; D-0281, D-0315: the rest by Opus 5.5 high); workstream 19 to confirm. Anything else case by case, on
  Thomas's word each time (D-0198).

## Open decisions

None: D-0332 settled the lanes'.

## Abandoned or outside this plan

- By FINISH-LINE: the measuring apparatus before D-0227, the pop-in's leftovers, the small luminance residuals, the 13
  obligations' qualification, the open witnesses list.
- By decisions: any raster path with a traced equivalent (D-0251), the GPU-driven raster (D-0255, but D-0304's cull), RTX Mega Geometry
  (D-0238), the top level on async compute (3 % at most), the settings page of our own (D-0271), the Firelink walls' row,
  the two frame-rate sliders of the earlier roadmap (R12c's value row stays).
- Not planned: a generic denoiser (D-0274); a public repository (D-0274); a PT under NRD
  as a goal; a frame-generation multiplier above x2 (Thomas's card offers x2 only).
