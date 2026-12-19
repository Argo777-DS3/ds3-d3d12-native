# Roadmap: everything left, phase by phase, workstream by workstream

The general plan Thomas accepted on 2026-11-12 (D-0273, D-0274): five phases, numbered workstreams, in the advised order;
grouped by theme since 2026-12-03 (D-0332): every RT/PT item in workstream 12, every material and texture in 13. A finished step
keeps one line here; its account is in its investigation's RESULT. Earlier texts: [2026-12-03](archive/2026-12-03/ROADMAP.md)
(before the regrouping), [2026-11-15](archive/2026-11-15/ROADMAP.md), tag `archive/pre-roadmap-2026-11-12`. Position:
[STATE](STATE.md); method: [WORKFLOW](WORKFLOW.md); history: [RT-PT-PLAN](RT-PT-PLAN.md), [FINISH-LINE](FINISH-LINE.md). Sizes
(S, M, L, XL) are estimates; « (plan) » marks a step the plan added and Thomas accepted with it.

## Until 2027-01-10: the open-source handoff (the plan in force)

Thomas, project chat, 2026-12-16 02:14 to 02:19 Paris: « Sache que j'ai résilié mon abonnement, ça se terminera le 10
janvier »; « Et oui le but c'est de faire une passation propre, gratuite et open source »
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6SZhmjJG31rfDL4ngS71UiB`); « On fera la pub du dépôt en ligne sur reddit » (the public copy
`ds3-d3d12-native`; the coordinator drafts the English post). One pilot thread (Opus 5.5 high, Sonnet 5.5 workers, Opus reviews, Fable after two failures on the
same problem), merging each item into `main` when written and reviewed; the weekly quota resets each Friday 05:00 Paris, the
work stops at 98 %. The rest waits for the next maintainer.

| Week (Paris) | Items, in order | Done when |
|---|---|---|
| 1. 12-18 to 12-25 | **12's close**: (a) the eyes wet in the water (I-0149 RESULT-22's plan, behind a flag; Thomas wants them wet): merged as test tools, open ([RESULT-23](../investigations/I-0149-pt-traces-everything/RESULT-23-eyes-wet.md) « What is left »); (b) the free mode's double sky light at its cause (RESULT-42's green stones at 31000010; the traced sky kept): taken apart, open ([RESULT-43](../investigations/I-0144-physical-light-sources/RESULT-43-12.1-free-mode-sky.md)): the traced sky the green and the bulk at holds 3, 5, 6, the cover's double a warm white; Thomas's choice A, B or C pending (A the interim stance); (c) D-0370 stays the default (Thomas, 12-15 05:18: « Je vois pas de différence », `cmsg_01WS3kM3ZoUH1zM6HanT1et6WMMt6FpSnqvU5gxUvmQTz6`), recorded | each merged, its sheet sent |
| 2. 12-25 to 01-01 | **17's compilation screen** (moved up): done, [I-0151](../investigations/I-0151-precompile-screen/RESULT.md) (his eye on the sheet open), its Firelink music: done, [I-0152](../investigations/I-0152-precompile-firelink-music/RESULT.md); **the kit**'s xrefs as sets and **the cold-start docs**: done, [I-0153](../investigations/I-0153-kit-xrefs-cold-start/RESULT.md); **a public clone builds alone**: done, [I-0154](../investigations/I-0154-public-clone-builds/RESULT.md); the longer row [archived](archive/2026-12-19/ROADMAP.md) | each merged |
| 3. 01-01 to 01-08 | **The public copy**: `Export-LightCopy.ps1 -Public` from `main`, `Find-GameBytes.py --all`, `security-reviewer` sweep of the staged tree, findings fixed; Thomas pushes and makes it public; his ChatGPT cold-start test (DESIGN §8 item 5), its misses fixed in the docs; the coordinator's Reddit post | the copy public, the test's account written |
| 01-08 to 01-10 | Buffer: STATE's last rows for the next maintainer; nothing new started | a clean `main` |

Deferred to the next maintainer, said here so no thread starts them: 12.1's rest (41000000's chest and back's sun, the Peak's PT,
the cutscenes' other cuts), 12.2's rest, 12.3's rest after the eyes (« Next » 7, the bed's n², RESULT-21), workstream 13 and
everything after it, E's open gaps, 8, 10 and 14 to 22 (17's other requests included). The sheets waiting for Thomas's eye: STATE.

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
  6. From I-0144 RESULT-19 `mist124`: a black rectangle in Lothric's sky (native only); the courtyard's smoke paler.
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
  lighting, [I-0141](../investigations/I-0141-cutscene-lighting/RESULT.md)) 12.1's; both lane A's (D-0351).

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
2. The cutscenes' lighting left by [I-0141](../investigations/I-0141-cutscene-lighting/RESULT.md): RESULT-22 to -42 (D-0358, D-0362, D-0364, D-0368, D-0370; the option's row E's). Open: D-0368's PT picture; the free mode's double sky light (31000010, RESULT-43, Thomas's A/B/C pending); 41000000's chest, the gap outside the sun before D-0368, the back's sun a quarter larger (RESULT-41); the Peak's PT.
3. The traced fog as a modern medium (D-0333 to D-0347): done as RESULT-07 to -15 say. The lava's bounce: D-0361 (RESULT-34; 0.85 ms, RESULT-35); Thomas's eye on the grains' band and D-0335's haze; the grains' cost, pop.
4. The zones' tour (D-0181): done (RESULT-18 to -23, D-0352, D-0355, D-0356, D-0357). Left: the mist's step vs the cover's fade (RESULT-20 L6).
   Earlier: [archive](archive/2026-12-05/ROADMAP-12.1-steps.md).

- Its files: [archive](archive/2026-12-18/ROADMAP.md) (12.1's and 12.2's file lists).

#### 12.2 The RT picture's leftovers (lane A with 12.1, D-0351; [I-0148](../investigations/I-0148-rt-picture-leftovers/RESULT.md) continued)

1. H1 not shown, left there; H2's GI share at m40 shown (S15), RELAX at its defaults not told apart (S16, the tool retired): the GI branch left; H3 closed; 16:9 off: workstream 14 (I-0148 « Next » 1 to 3).
2. R11b's leftovers (RESULT-22): left the pipelines the list lacks (a zone's first visit), NIS's first frame (I-0148 « Next » 4).
3. Frame generation: screen modes and mid-play switch, `fgdisp` and `fgcyc` (run on the ASUS, I-0148); x3 and x4 up to the adapter's answer (I-0144 RESULT-31); the OLED value Thomas's; the V-sync lock E's (I-0148 « Next » 4).
4. The effects' probe light (I-0144 RESULT-35 to -39): none at Firelink, the Road, the High Wall; m45's haze queries it once a region, unexplained by the gate (RESULT-40); then the param-driven billboards.

#### 12.3 The PT traces everything (was 13d; lane B, D-0351)

- Thomas, 2026-11-26 (« je veux tout tracer avec le PT »): a true path tracer, not a modified RT; the traced list: [archive](archive/2026-12-18/ROADMAP.md).
- The PT the RT setting's Ultra, no levels or sub-settings of its own (D-0346); the cover's fills occluded by the rays at the PT
  (Thomas, 2026-12-02); his RT presets at the end ([archive](archive/2026-11-26/ROADMAP-workstream-15.md)).
- [I-0149](../investigations/I-0149-pt-traces-everything/RESULT.md), size XL, tranches T1 to T9 (DESIGN §8), its state in RESULT's Conclusion and
  « Next » (T1 to T8v).
- From 12.2 (I-0148 « Next » 4): SER's unit test, a 2nd GPU, its cold cache, interiors' PT cost.

#### Two lanes without stepping on each other (D-0332)

The lanes' rules and briefs (worktrees, the PC, the quota, A's and B's briefs), the lanes stopped: [archive](archive/2026-12-18/ROADMAP.md).

### 13. Materials and textures (T1)

- Thomas's own copy de-lit and upscaled, published by him outside the installer; the characters first; judged after 12.1; Opus 5.5 high for the chain, Sonnet 5.5 for the batches, size L. The steps, his words and ids: [archive](archive/2026-12-18/ROADMAP.md).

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
  shader compilation screen's music from the game's own sounds and no artificial fire (done, I-0151); the Bandai Namco logo the original on
  black; « Return to Desktop » beside « Quit Game » as Elden Ring's System page (saving first); the title bonfire's second
  sound reviewed; the bloom an on/off switch at its fixed strength (12.1 reviews the strength); a lens-flare option, on by
  default, the sun's alone (never the eclipse or the moon: Irithyll, Anor Londo); the button icons by the controller plugged
  in, adjustable, switching live (ER and DS3 keep Xbox's).

### 18. Publication

- First (D-0300): the production build without development hooks, flags or test launchers; the installer (D-0267: the
  renderer and the settings page over the player's own game, no texture); no NVIDIA DLL distributed (D-0274): how the module
  runs without them, how the player adds them, what it compiles in (NRD, SHaRC, D-0252); the Agility SDK's redistribution.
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

Until 2027-01-10 one handoff thread runs the plan at the top of this file; the lanes below are stopped.

| Lane | Now | Next | PC |
|---|---|---|---|
| Handoff (one thread) | the plan at the top: 12's close, 17's compilation screen, the kit and docs, the public copy | the next maintainer | short runs, the ASUS |
| A (12.1 and 12.2, D-0351) | stopped (the handoff thread's item (b), open, RESULT-43) | the next maintainer | nothing |
| B (12.3; R's line) | stopped (the handoff thread does the wet eyes) | the next maintainer | nothing |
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
