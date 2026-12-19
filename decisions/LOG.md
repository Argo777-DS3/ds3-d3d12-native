# Decision log

Consequential decisions only. Summarised on 2026-10-13 (D-0177): each decision still
in force keeps a short statement of its rule; consumed or superseded decisions keep
their title. The full texts are in Git tags `archive/pre-cleanup-2026-10-13` (D-0001
to D-0176) and `archive/pre-cleanup-2026-10-02` (D-0029 to D-0083). D-0003 to D-0028
(timing, LTF/TRTF) are in [timing/decisions/DECISIONS.md](../timing/decisions/DECISIONS.md) (D-0196), with their own numbers.

**Read [IN-FORCE](IN-FORCE.md) first** (D-0291): one line per decision in force, grouped by theme, from D-0001 to the last; this
log keeps every full text; its own « In force » section below is the summary begun on 2026-10-13, kept as it was and no
longer maintained (IN-FORCE is current).

## In force

### Governance and method

- **D-0001** (2026-09-19): the project runs on persistent state, a capability roadmap,
  evidence-backed claims, bounded investigations and consequential decisions; work alone
  by default.
- **D-0002** (2026-09-19): no DS3 claim becomes canonical without provenance tied to the
  build, input identity, experiment and artifact location or hash.
- **D-0040** (2026-09-25): the architectural frame challenge of [WORKFLOW](../.project/WORKFLOW.md#architectural-frame-challenge-anti-tunnel)
  runs at consequential gates.
- **D-0195** (Thomas, 2026-10-20, first rule of wave 2): the native backend copies the architecture of Elden Ring's D3D12
  engine (FromSoftware already modernised this engine with DX12), recovered by deep decompilation, and improves it later;
  the data stay DS3's (effects, graphics parameters, models, shaders) and are verified on DS3. The existing work is
  transformed, not thrown away. Replaces D-0060. ER's known defects (stutters) are not copied (Thomas, 2026-10-21; WORKFLOW).
- **D-0197** (Thomas, 2026-10-21): a streamed resource not ready delays its model's appearance by a few frames, never a
  stand-in texture (no pop-in); the game clock untouched.
- **D-0198** (Thomas, 2026-10-21): Fable only on Thomas's explicit agreement; Opus reviews at each step and in full at the
  merge, never reduced by the weekly limit (replaces D-0176 and D-0181's quota rule).
- **D-0217** (Thomas, 2026-10-25): STATE's resume rows rewritten at each checkpoint with a « Pilot branch » row; WORKFLOW in the
  present tense; procedures as project skills, reviewers as subagents. Its stop guard removed by D-0234.
- **D-0234** (Thomas, 2026-10-29): no stop hook; a thread waits by ending its turn.
- **D-0218** (replaced by D-0227) (Thomas, 2026-10-26): the replayed path gate on one screen, the ASUS (the OLED added when justified, clarified at
  its merge; D-0209's two screens ended); its memory leg only when the branch touches the memory, the loadings or the streaming; the final review by
  a fresh Opus at xhigh stays required.
- **D-0227** (Thomas, 2026-10-28): full production: no measurement gate, thresholds, calibration, series or night endurance;
  tranches and workstreams chained in the ROADMAP's order and merged once written and reviewed; after every merge the module
  builds (unit tests) and the game starts to the world with it. Replaces D-0202's gate requirement, D-0204's endurance, D-0206,
  D-0207, D-0218 and D-0226; the gate and its readers stay as tools, used on request.
- **D-0228** (Thomas, 2026-10-28): one ordered list to the finish line, without waves or versions
  ([FINISH-LINE](../.project/FINISH-LINE.md), ROADMAP) (its « NVIDIA's technologies last » replaced by D-0235); replaces D-0224's order; « je prends le PC »
  stops builds and live runs until his « fini ».
- **D-0229** (Thomas, 2026-10-28): no live run before a merge; after a merge the launcher's module is rebuilt from `main` with
  its unit tests and a one-minute start check (two at most: launched, to the world, closed; `scripts/Invoke-StartCheck.ps1`)
  replaces D-0227's (updates D-0227).
- **D-0230** (Thomas, 2026-10-28): every three days, at the first clean checkpoint, the full control as before D-0227 (the
  replayed path gate with its memory leg, the night endurance, the resolutions), while Thomas sleeps or works, on the ASUS alone.
- **D-0235** (Thomas, 2026-10-30): full RT/PT ([RT-PT-PLAN](../.project/RT-PT-PLAN.md)): FINISH-LINE line 1 and I-0105 first, then R0 to R11, then
  T1 the textures; the raster lighting hidden behind the test launcher, removed category by category once Thomas accepts the traced
  equivalent; replaces « NVIDIA last » and « the raster stays the reference »; completes D-0178 (the settings of the plan's section 6).
- **D-0237** (Thomas, 2026-10-30 04:55): the raster lighting is removed, not hidden (option A: the D3D11 original is the
  reference); the traced shadows (R5) come right after R2.
- **D-0238** (Thomas, 2026-10-30 05:25): RTX Mega Geometry no longer planned by default; R2 in standard DXR (one BLAS a mesh, refits, a TLAS a frame),
  Mega Geometry back only if the measured build cost, memory or LOD hitches call for it; replaces the rule of 2026-10-14.
- **D-0239** (Thomas, 2026-10-30 06:37, confirmed 06:40): a study thread merges its documentation-only commits into `main` itself (no code, no
  rebuild), when no pilot is merging or rebuilding; replaces WORKFLOW's « never merges into main » for the study thread.
- **D-0240** (Thomas, 2026-10-30 08:21-08:28): Reflex stays a player option (never the frame's only clock); LTF and TRTF are experimental, studied
  for the unlocked frame rate, not copied as they are; the unlock by a variable step after an impact study (I-0112); the cadence by the
  modern D3D12 loop, not Elden Ring's; the order R1, the cadence (Reflex plugged into it), the unlock, then R2.
- **D-0242** (Thomas, 2026-10-30 23:39): the cadence by the modern loop and Reflex are done inside the unlocked frame rate's
  workstream (I-0114), measured not to take the clock while the logic stays at 60; `main`'s pacer kept meanwhile; amends D-0240's order.
- **D-0219** (Thomas, 2026-10-26): the display-grid cadence (I-0097 tranche 6) abandoned without merging its native code (no gain
  measured); the cadence returns after the pop-in workstream as « Cadence, méthode DX12 moderne », a workstream studied ahead.
- **D-0060** (2026-09-29): replaced by D-0195.
- **D-0114, D-0159, D-0163** (Thomas): Opus 5.5 at high effort is the pilot and sole
  technical owner; Haiku 5.5 does bounded checkable work at an effort Opus chooses; Fable
  is replaced by Opus 5.5 high for its tasks, the pre-merge review included; any Fable use
  needs Thomas's prior agreement (D-0152).
- **D-0118** (Thomas): new sessions and investigations are pre-authorised; Remote Control
  is turned on at session start.
- **D-0129** (Thomas): a workstream that meets its exit criteria is merged into `main` and
  the next one starts without waiting; mid-workstream merges still go to Thomas.
- **D-0176** (Thomas, 2026-10-13): replaced by D-0198 (a review at every step and the full one at the merge).
- **D-0177** (Thomas, 2026-10-13): repository cleanup; see below.
- **D-0181** (Thomas, 2026-10-16): its visual rule stays: a visual workstream closes only after a side-by-side comparison
  with the original at every witness zone, shown to Thomas; its usage-quota rule is replaced by D-0198.
- **D-0199** (Thomas, 2026-10-21): every process a thread starts in the background runs hidden, no visible cmd or console
  window on the PC (headless Ghidra included); [WORKFLOW](../.project/WORKFLOW.md#background-processes-on-thomass-pc-thomas-2026-10-21-d-0199).
- **D-0200** (Thomas, 2026-10-21): the order of the next workstreams: « Saccades, tranche 2 », the minidumps with the two
  I-0080 holes, the replayed path with its threshold, the DX12 pitfalls audit, the night endurance test (ROADMAP); the
  engine thread's third tranche, not placed by Thomas, follows them by default.
- **D-0201** (Opus, 2026-10-21, under D-0200): every native fault leaves a minidump and a report (controller-written), DRED
  on by default, the D3D12 debug layer only on request (`debug-layer.flag`) and tolerated when absent (I-0082).
- **D-0202** (replaced by D-0227 for the gate) (Opus, 2026-10-21, under D-0200): the replayed path gate blocks every merge into `main` that changes native code:
  two measure runs and one validation run of the recorded Firelink path, thresholds from `main`'s spread that only go down
  (a rise is Thomas's), its record required by `Test-Project` on `main` (I-0083, [REPLAY-GATE.json](../.project/REPLAY-GATE.json)).
- **D-0203** (Opus, 2026-10-21, under D-0200): the video memory budget is read each pacing window and acted on with the
  backend's own spare memory only, never what the game keeps (D-0197), the frame's targets at high residency priority; every
  pipeline and root signature of the game path goes through the pipeline store (I-0084).
- **D-0204** (its night endurance and memory leg replaced by D-0227) (Thomas, 2026-10-22, « Lance les 4 », relayed by the coordinator): the replayed path gate adds a memory leg (since
  D-0218 only with `-Memory`, when the branch touches the memory, the loadings or the streaming)
  (one zone loaded four times, the title's private memory per visit against a filed threshold), and a short endurance runs on
  the latest `main` every night Thomas does not play; a model layout leaves with its material (I-0085).
- **D-0206** (replaced by D-0227) (Thomas, 2026-10-23): the gate's memory leg loads its zone eight times and judges the Theil-Sen slope of the
  titles after visits 2 to 8 (threshold 40 MB a visit).
- **D-0207** (replaced by D-0227) (Thomas, 2026-10-23, relayed by the coordinator): after each merge that improves the frame times, the gate is
  recalibrated on `main` (`-Calibrate`): its frame thresholds go down toward the level reached, with the formula's noise margin.
- **D-0208** (Opus, 2026-10-23, I-0097, the order relayed from Thomas): the gate's « frames held two refreshes » count (biased
  low, I-0095) is replaced by the display's repeated refreshes (`display_repeats`, DXGI PresentRefreshCount minus frames shown,
  per window), threshold 24 from `i97-cal2`; the gate is inconclusive below three quarters of the display windows or off 60 Hz.
- **D-0209** (Thomas, 2026-10-24, I-0098): the replayed path gate is independent of the screen: one base per screen (« WxH@Hz »,
  never mixed, a pass on every required base: the 1920x1080 60 Hz and the 2560x1440 279.96 Hz, the ASUS alone since D-0218), limits relative to the run's
  frame period (1.5 P and 2.04 P), the period guarded, and the display count from PresentMon (Intel's, unelevated); the 60 Hz base's display limit starts from the native's current state (Thomas's « Oui d'accord »).
- **D-0210** (Opus, 2026-10-24, I-0097 tranche 3, Thomas's order): the native present pacer paces every frame by hand to its
  deadline, then presents with the DXGI sync interval where the screen is a whole multiple of 60 Hz (a labelled deviation from
  the original's Present(1) at once at 60 Hz): a composed 60 Hz screen's dropped frames 110-125 to 11-19 a run (K-0480).
- **D-0211** (Thomas, 2026-10-24 18:56, I-0097 tranche 4): the modern method for streamed content: the native part (textures,
  models, GPARAM, the map's pipelines) is prepared ahead and found in a cache in play, no pop-in (D-0197 stays, as a last
  resort); DS3's own loading is not forced to preload; a longer draw distance later (ROADMAP).
- **D-0212** (Thomas, 2026-10-24 15:55-16:05, I-0097 tranche 4): one pacing rule on every screen, as modern games do: paced to
  the deadline, then the screen's refreshes as the DXGI interval where they fit the cadence, Present(1) on other rates (a VRR
  screen shows each frame as it arrives), Present(0) on a slower screen; the game's V-sync off as a launcher option until the
  options menu (Present(0), tearing allowed: the screen's VRR and the driver's V-sync decide).
- **D-0213** (Thomas, 2026-10-25 01:16, I-0097 tranche 5): the replayed paths beyond Firelink are Ariandel (Epsilon), Archdragon
  Peak (Eta, travelled there in its own save copy), the Undead Settlement (Beta) and Lothric Castle (Beta, its own copy); study
  bases outside the blocking gate at first; D-0211's preparation may add up to 1 s to a zone load.
- **D-0214** (Thomas, 2026-10-25 03:02): the repository is the only reference for the working rules (WORKFLOW « Standing
  rules », the coordinator's sheet points to it); a study thread always runs one workstream ahead, read-only.
- **D-0215** (Thomas, 2026-10-25 07:55-07:58, I-0097 tranche 5): the Firelink gate's turn made a real mouse turn after the
  Nsight study, the bases recalibrated; a coherent raise decided by the pilot, its numbers in its own entry; a fresh thread at
  every clean checkpoint.
- **D-0216** (Thomas, 2026-10-25, his D-0215 delegation; the pilot's raise): the gate's thresholds after its Firelink path gained
  the real mouse turn (`i97-t5-turncal`): ASUS display_late 21 to 22; OLED frames over 2.04 P 5 to 7, over 1.5 P 27 to 30,
  display_late 15 to 16 (the numbers below).
- **D-0196** (Thomas, 2026-10-21): the original D3D11 renderer is measured as the engine thread's reference, not copied; the
  timing project (LTF/TRTF) is back under [timing/](../timing/IMPORT.md) with its own numbers (I-0005 to I-0014, K-0010 to
  K-0064, D-0003 to D-0028), its raw captures left in the Desktop folder.

### Live tests and data

- **D-0116, D-0117** (Thomas): Opus launches and drives DS3 itself for every
  investigation: protocol written and announced in chat first, game offline, protected
  files backed up and restored by hash, nothing installed in the game folder, a crash
  diagnosed before another run. Online play and game-file changes go to Thomas.
- **D-0142** (Thomas): no raw artifact retention by default; keep only what reproduces,
  audits or falsifies a claim. Retention scope: [EVIDENCE-RETENTION.json](../.project/EVIDENCE-RETENTION.json).
- **D-0260** (Thomas, 2026-11-08): the disk guard: builds drop their `.obj`, `scripts/Clear-DiskCache.ps1` rotates the
  evidence store's builds and raw frames at each merge, run save backups beyond 100 move to D:, no build under 10 GB free.
- **D-0166** (Thomas, 2026-10-12): every level of every graphics setting is tested live;
  the pilot may change Thomas's options, restored and checked by fingerprint after each run.
- **D-0174** (Thomas, 2026-10-13): zone witnesses through the Shebang save, one character
  other than Alpha per zone, saved there and kept as a hashed test save; Alpha never modified.

### Architecture of the native backend

- **D-0084, D-0096** (Thomas): the production target is a fully native D3D12 renderer;
  D3D11 is a reference only; no call translation, wrapper, bridge or fallback.
- **D-0115** (Thomas): native rendering may be developed incrementally inside the running
  game; the production target is unchanged.
- **D-0119, D-0120**: development-only observation of the original's GX and D3D11 calls
  (programme identity, constant bytes, draws) is an oracle for checking native producers,
  never production architecture.
- **D-0150, D-0161** (Thomas): coverage by families: offline inventory, representative
  witnesses; native rules are written per family or engine mechanism, never per asset.
- **D-0151** (Thomas): resolution, aspect ratio, display mode, HDR and scaling are inputs
  each frame supplies, never constants.
- **D-0153** (Thomas): every game-supported language stays in native UI coverage.
- **D-0154, D-0155** (Thomas): reuse existing native components; the engine feeds an
  integrated autonomous native backend; adaptation scaffolding is over.
- **D-0156** (Thomas): no crash-driven mini-workstreams; the direct connection design
  restarted from the Elden Ring method study716.
- **D-0157** (Thomas): DS3's engine architecture may change to follow ER's
  engine-to-D3D12 method, with explicit engine control of resource states, commands,
  submission, synchronisation and lifetime; DS3 data, layouts and ABIs evidenced
  independently.
- **D-0158**: explicit native feature-off material values replace the old MatDyn arena's
  implicit contents where authored activation is proved disabled.
- **D-0160**: native execution publishes the engine's own scene root class without its
  device members; the engine's device-absent branches apply.
- **D-0162**: native velocity follows the original's YEBIS configuration; upscaler-ready
  motion vectors come from a native resolve at render resolution.
- **D-0164**: phase C closed with R9 and R6; R7 waits for a Tier 1/2 requirement; R8a's
  gain moved to workstream K.
- **D-0168**: the render worker and the worker prepare are the default
  (`inline-render.flag`, `inline-prepare.flag` for A/B).
- **D-0171**: the frame graph drives the barriers by default (`hand-barriers.flag` for A/B).
- **D-0173**: the effect GX module reads a native effect display through 252 redirected
  sites; its GPU objects are native records.
- **D-0175** (Thomas, 2026-10-13): YEBIS is not a dependency; our own D3D12 passes
  reproduce its passes with its values, checked against the library hosted natively in
  record-only mode, each later replaceable by a modern technique among the remaster's
  options.

### Scope and sequencing

- **D-0165** (Thomas): temporal upscaling through Streamline in manual mode, an optional
  module behind a neutral interface, everything off by default, DLLs supplied by the user. (« Everything off by default » superseded: the rays and the TAA are the defaults, D-0253, D-0265. « DLLs supplied by the user » stands for the distributed mod: no NVIDIA DLL is distributed, D-0274; the development build links them, D-0252.)
- **D-0167, D-0169** (Thomas): 60 frames/s first; the unlocked frame rate comes later as a
  remaster option; the game clock is not touched; universal rules per mechanism.
- **D-0170** (Thomas): borderless window and other aspect ratios later; before the
  remaster, a static whole-menu audit and resolution/full-screen witnesses under one
  universal rule (1080p, 1440p, 4K, one odd resolution).
- **D-0172** (Thomas): shaders and pipelines precompiled into a checked disk cache with a
  loading screen and a "reload shaders" entry, after the families' pipelines are stable.

## D-0177 - Repository cleanup: keep the waves, their preparations and the decompiled code (Thomas, 2026-10-13)

Thomas (project chat, 21:39-21:40 Paris): keep only wave 1 and wave 2, their preparations
and the decompiled code, to lighten the context each session rereads; the older
investigations no longer matter. Done: tag `archive/pre-cleanup-2026-10-13` on `main`
823437f3; investigations I-0001 to I-0065 removed from `main`; I-0066 (« DS3 DX12
Vague 1 ») and its static preparations I-0067, I-0068 and I-0069 kept (the native build
reads I-0067's quality table, and the wave documents link all three); STATE, ROADMAP and
this log summarised; `native/`, `decompiled/`, `scripts/`, the ledger and the external
Evidence Store untouched. `Test-Project.ps1` counts links into removed investigations as
archived ([ARCHIVE.json](../.project/ARCHIVE.json)). Never restore the removed directories
into `main` automatically.

## Consumed or superseded (titles only)

| ID | Title |
|---|---|
| D-0029 – D-0083 | Phase, extension and integration decisions of I-0015 to I-0035 (index in tag `archive/pre-cleanup-2026-10-02`) |
| D-0085 | Native scene/pass ownership with separate lifecycle/resource entries |
| D-0086 | Accept I-0036 and implement genuine native DS3 content next |
| D-0087 | Own one whole current model's native geometry inspection pass |
| D-0088 | Acquire fresh CPU source at the later resource factory |
| D-0089 | Accept genuine native content and pursue the actual game frame here |
| D-0090 | Own a coherent native scene-to-game-frame responsibility |
| D-0091 | Complete native rendering remains the programme target |
| D-0092 | Replace the selected final-output pass and its lifecycle |
| D-0093 | Own the complete selected scene preparation/recording transaction |
| D-0094 | The next live test must be exclusively D3D12 from startup (superseded by D-0115) |
| D-0095 | Own the enclosing GraphicsStep initialization transaction |
| D-0097 | Own the GraphicsStep CPU lifecycle before registration |
| D-0098 | Complete required replacements before making D3D11 unavailable |
| D-0099 | Complete normal-game coverage, offline development and binary cutover (partly superseded by D-0115) |
| D-0100 | Common renderer envelope with incremental offline family implementation |
| D-0101 | Native scene work production next within the common owner |
| D-0102 | Coherent ordered primitive pass under the existing native frame owner |
| D-0103 | Astra may assist directly in targeted decompilation (replaced by D-0152, D-0163) |
| D-0104 | One live acquisition; crash is data, without automatic RCA |
| D-0105 | Preserve all new directions in main and transfer after a clean checkpoint |
| D-0106 | Integrate this branch into main before the new conversation |
| D-0107 | Bounded real startup acquisition after texture ownership checkpoint |
| D-0108 | Native process-entry delivery acquisition before original startup |
| D-0109 | Admit Windows system DLLs and acquire once after validation |
| D-0110 | Own the native startup transaction and retain the original CPU integration gate |
| D-0111 | One targeted original startup-code acquisition |
| D-0112 | Own loading-window extent transitions |
| D-0113 | Stop technical work and merge the preserved continuation |
| D-0121 – D-0128 | I-0041 to I-0045 integrations and next workstreams |
| D-0130 – D-0141, D-0143 – D-0148 | I-0045 to I-0062 complete, merged, successor opened |
| D-0149 | Coverage zones and the level-83 save slot (succeeded by D-0174) |
| D-0152 | Fable only on Thomas's word, except the pre-merge review (kept through D-0163) |

## D-0178 - Wave 2 is the definitive version: remastered settings replace the original ones (Thomas, 2026-10-14)

Thomas (project chat, 02:03-02:04 Paris): wave 1 is finished first as a base identical to
the original; wave 2, built on it, is the definitive version. Its remastered settings
replace the original settings with their own adjustment levels, and the original is no
longer kept as an option. One exception: the colorimetry keeps the original option (it
touches the art direction) beside a new one inspired by Dark Souls Remastered and Elden
Ring. This replaces, for wave 2, D-0175's "each later replaceable among the remaster's
options" reading of keeping both; wave 1's passes stay bit-identical to the original.

## D-0179 - The shader and pipeline cache moves to wave 2 (Thomas, 2026-10-14)

Thomas (project chat, 02:56 Paris): the shader preloading of modern games (D-0172: the
checked on-disk cache, its loading screen and the "reload shaders" entry) belongs to
wave 2. Wave 1 keeps compiling pipelines as it does now.

## D-0180 - The sun shadow mask and the SSAO join wave 1 (Thomas, 2026-10-16)

Thomas (thread « Statique régression d'image », 08:57 Paris): the screen-space sun shadow
(mask t32, with its composite and blur) and the SSAO are added to wave 1. Reason: the
static analysis (IMAGE-REGRESSION-STATIC-LEADS) shows the native scene 3 times brighter on
upward-facing surfaces (Firelink ash white, Village veiled) because the sun is unshadowed
and the AO neutral; wave 1 is the identical base and cannot match the original without
them. The shadow atlas casters needed by the mask come with it. The wave-2 remaster passes
built on them (D-0178) are unchanged. ROADMAP wave 1 and wave 2 carry the move; the ready
sheets are SSAO-WAVE1-READY, SHADOWS-WAVE1-READY, SSAO-D3D12-DESIGN-NATIVE, SHADOWS-NATIVE.

## D-0181 - Step reviews while usage allows, and side-by-side image validation (Thomas, 2026-10-16)

Thomas (project chat, 05:26 Paris, relayed by the coordinator): back to the review practice in force
before D-0176 (a light Opus review after each step, the full Opus review at the workstream's final
merge) while the weekly usage limit is low; around 60 % of the limit, D-0176's single review at the
merge again. Kept from the coordinator's proposal: before a visual workstream closes, its final image
is compared with the original side by side at every witness zone, in both sky states where the
progression changes the light (Firelink and the Undead Settlement have early and late states), and
the captures are shown to Thomas. D-0163 itself only names the reviewer (Opus 5.5 high in place of
Fable); this decision carries the cadence. WORKFLOW's pre-merge review rule carries it.

## D-0182 - Wave 2 is « Dark Souls III: Rekindled »; a launcher for Thomas (Thomas, 2026-10-14 to 16)

Thomas (project chat, during the pause of 14-16 October, relayed by the coordinator): the remaster
is named « Dark Souls III: Rekindled ». Its title screen follows Thomas's mock-up (project chat,
2026-10-15; the image, uploaded by Thomas on 2026-11-08: [title-screen-mockup.png](../.project/design/title-screen-mockup.png)): the original logo, « REKINDLED » letter-spaced in ember colour between two rules; the
title appears as in the original, then a glow crosses REKINDLED and fades; behind it, rising ember
particles, discreet smoke and glow, all sober. The start logos are on a black background, in the
manner of Elden Ring, in place of the white Bandai Namco screen. HDR10 output with only two
settings: maximum nits and paper white. Separately, now: a simple double-click launcher so that
Thomas can start the game himself on the native D3D12 renderer, without instrumentation. ROADMAP
wave 2 carries the remaster items.

## D-0183 - The sun shadow is on by default; 60 frames/s comes back through the cascade cache (Thomas, 2026-10-16)

Thomas (thread « Tests des menus », 18:23 Paris), following the recommendation: the screen-space
sun shadow (D-0180) is on by default, since the lit image then matches the original at every zone
witness, although the native renders 55-56 frames/s at the High Wall and the Undead Settlement
(m40 60; m45 22, 30 without the shadow). The next workstream restores 60 frames/s by the original's
mechanism: the cascade cache (SHADOWS-NATIVE 1.4: a cascade is kept while the camera slice stays
inside its previous volume), then the m45 collect cost. `no-sun-shadow.flag` opts out.

## D-0184 - The sun casters follow the original's selection, not a cascade cache (Opus, 2026-10-16)

D-0183's next workstream assumed the original reaches 60 frames/s by keeping its cascades (SHADOWS-NATIVE 1.4). Measured in the
original (K-0452), the cache never acts: all four cascades are redrawn every frame. Its lower cost comes from its casters: only the
G-buffer-category entities in the cascades (K-0453), where the native drew every map piece of its boxes. The native shadow walk
now visits that category; no cascade cache is built (it would also freeze moving characters' shadows, which the original does not
do). Result: 60 frames/s at m40, m37, m50, 59.9 at m30, 59.5 at m31; m45 (31) is bound by its collect, the next workstream.

## D-0185 - The FFX draws run the original's own draw side, captured at the GX context wrappers (Opus, 2026-10-17)

The classic FFX effects (E01 first) are drawn natively by running the original's draw side as it is (the scene-control draw, the
pass slot 4 recording, the command callbacks 299E40, the renderers and builders, slot 27) against native GX contexts, and
capturing every GX statement at the GX context wrappers (19202xx-1921xxx) into draw records the D3D12 stage encodes. Rejected:
transcribing slot 27 and the three builders (thousands of lines each) or faking a D3D11 context. What the draw side needs that
wave 1 left out is supplied by general mechanisms: the FFX textures and the shader set's programmes as native tokens through the
engine's own lookups, the update list's CPU particle simulation run in the native update, the pass context's view volume, frame
copy and depth. On by default with the effect system (`no-ffx-draw.flag` opts out); the GPU particles (E07) stay skipped. Evidence:
FFX-DRAW §2 (Reference1925-1972, Native1928-1972); side by side with the original: the bonfires of m37, m40 and m30, the m30 tower torch and the torch of the Argo save before Vordt's arena (Native1965-1966, 1968, 1972).

## D-0186 - The GPU particles (E07) are on by default (Opus, 2026-10-17)

The GXVfx standard particle appearances run their own simulation (2A6A30) and draw (2A7E70) against the native GX contexts, as
D-0185's classic draws do; their compute, copy, clear and indirect statements are encoded in D3D12 with hidden UAV counters taking
the binds' initial counts. Evidence: the original and the native simulation agree per system (emissions, particle count, the CPU
images of the constant blocks; Reference2001, Native2002), the live count is the original's (2-5 embers at the m37 and m40
bonfires and at m45, m31, m50), no fault and no frame-rate change (Native2002-2012; m45 59.0 against 59.1 frames/s), side by side at m37, m40, m45, m31, m50 (Native/Reference2003, 2005-2008). On by
default with the effect draws; `no-ffx-gpu.flag` opts out. The m37 falling snow, attributed to E07 by the plan, is not a GPU
particle system (FFX-DRAW "E07: the alive count answered"): it stays open in the classic family.

## D-0187 - Two frames in flight by default (Thomas, Opus, 2026-10-18)

Thomas (2026-10-18, before the resolutions): two frames in flight by default, as in modern games; the launcher must play that
configuration. The module now opens two frame slots and the waitable three-buffer chain unless `one-frame-slot.flag` or
`no-waitable-present.flag` is present; the launcher removes every flag and places only `measure.flag` and `no-debug-layer.flag`,
so it plays the default. This replaces the D-5 verdict of phase D (one slot until the frame got shorter). The kept draws (C4-2)
now hold one table copy per slot for the draws with bounded CBVs, without which two slots halved the frame rate at m45.
Evidence: PERSISTENT-RECORDS-DESIGN "C4-2 with frame slots" (Native2096-2104: m45 59 frames/s at two slots; m40 and m37 0 debug
errors and side by side with the original).
Complement (Thomas, 2026-10-18 09:54-09:59 Paris): two frames in flight in every case, wave 2 included (no option for three:
two is the D3D12 base); NVIDIA Reflex comes in wave 2 with Off, On and On + Boost.

## D-0188 - Wave 1 closes early; the final review corrects the remaining gaps (Thomas, 2026-10-18)

Thomas (2026-10-18 18:43-18:47 Paris): finish wave 1 earlier and rely on the final control review (Fable 5.1, high effort) to
correct the remaining gaps in one pass; the review also gives optimisation axes without running the optimisation workstream.
The darker native scene at Crucifixion Woods (Native2161 / Reference2160) goes to that review undiagnosed. The thread « Sang sur
persos, eau, siège » therefore stops after the Handmaid chair's identification: the water planar reflection (WT-6/WT-7), the
Crucifixion Woods cross and the chair's correction are handed to the review with their evidence
([FABLE-REVIEW-PREP](../investigations/I-0066-independent-native-startup/FABLE-REVIEW-PREP.md)).
Outcome (2026-10-18 21:25 Paris, [FABLE-REVIEW](../investigations/I-0066-independent-native-startup/FABLE-REVIEW.md)): the m33
darkness (bank group lookup through the area's live layers), the Crucifixion Woods cross (zero-bounds entities kept), the output
extent (the engine's size S at any resolution) and six code findings corrected; the water planar reflection view coded opt-in
(`water-reflection.flag`, witnessed at the lake); the Handmaid chair stays open with its evidence; the optimisation axes (§5)
and the D-0157 architecture reading (§6) are the brief of the next workstream.

## D-0189 - The water planar reflection is on by default (Thomas, 2026-10-18)

Thomas (2026-10-18 21:58 Paris, following the coordinator's recommendation): the native planar reflection view (WT-6/WT-7,
[FABLE-REVIEW](../investigations/I-0066-independent-native-startup/FABLE-REVIEW.md) 1.7) is enabled by default, as the
original always has it; `no-water-reflection.flag` opts out. Known gap to correct in the next workstream: the mirrored view
carries no sun shadow (its reflection reads a little brighter than the original's where the sun shadows the reflected scene),
and its cost (about 3 ms of collect at the lake, 45.9 against 53.3 frames/s in the lake windows) belongs to the optimisation
axes (kept draws for the view, the culler walk).

## D-0190 - Wave 2: native effect contracts replace the FFX statement replay (Thomas, 2026-10-18)

Thomas (project chat, 2026-10-18 23:07 Paris): for wave 2, replace the FFX statement-replay layer inherited from GX/D3D11
(D-0185/D-0186, [FABLE-REVIEW](../investigations/I-0066-independent-native-startup/FABLE-REVIEW.md) 6.2) by semantic effect
contracts produced by the DS3 engine (create, simulate, update, draw, destroy; emission, parameters, events, lifetime) and
consumed by the native D3D12 backend, which owns the particle buffers, UAV counters, transitions, compute, indirect draws and
synchronisation. The GPU components already built (resources, shaders, simulation) are reused; the replay is removed family by
family once each family matches the original, with no GX fallback left. ER is an architectural reference only. Not coded in
wave 1; performance gains are measured, not assumed.

## D-0191 - Wave 1 closes after two cleanups; wave 2 starts with the backend redesign (Thomas, 2026-10-19)

Thomas (project chat, 2026-10-19 05:49 Paris, agreeing with the coordinator's recommendation): after the optimisation
workstream merges, a documentation cleanup then a code cleanup, then wave 1 closes without chasing each remaining small gap
(the gaps stay listed in STATE). Wave 2 then starts with the backend redesign: bindless binding, pipeline states, several
queues and the native FFX effects (D-0190). Order of performance work (Thomas, 05:42): remove redundant work first, measure,
then parallelise what remains; the measures report the collect and the p99 frame time, not only the average.

## D-0192 - Wave-1 closure tests (Thomas, 2026-10-19)

Thomas (project chat, 2026-10-19 07:13-07:16 Paris): the wave-1 closure adds one full-screen test and nothing else; the movie
sound is acquired if the intro cinematic plays with its sound; the resolutions are acquired (small windows and 1080p were
tested), only a resolution change from the game's menu stays a reserve; the graphics levels and the DX12 launcher become wave-1
reserves treated during wave 2; the complete game and DLC without D3D11 stays the mandate's acceptance condition. Thomas runs
the last tests himself after the code cleanup. Untended Graves joins the side-by-side witnesses (07:27). Closure note:
[WAVE1-CLOSURE](../investigations/I-0066-independent-native-startup/WAVE1-CLOSURE.md).

## D-0193 - Before the wave-1 closure: the texture hitches and the D2 paint (Thomas, 2026-10-19)

After his closure tests (WAVE1-CLOSURE §2.3-2.4), Thomas (16:58 Paris): correct the native-only texture-admission hitches
(the original is smooth in D3D11) and the character paint D2 (requests received, none painted) before wave 1 closes. Full
screen goes to wave 2 with the borderless window (full screen first). Archdragon Peak's frame rate stays with wave 2's scene
data persistence (recommended: a second measurement scene beside m45).

## D-0194 - Wave 1 closed: the first milestone reached with reserves (Thomas, 2026-10-19)

Thomas (thread « Nettoyage du code », 2026-10-19 22:22 Paris, « Oui je valide »): the first milestone of C3, « jeu jouable en
natif » (DS3 starts, loads saves and plays with the native D3D12 renderer and no D3D11 device at the witness zones), is
reached, with the reserves of [WAVE1-CLOSURE](../investigations/I-0066-independent-native-startup/WAVE1-CLOSURE.md) §2. His two
conditions of 16:59 are settled: the character paint D2 is shown live (D-0193, DECALS-PAINT-READY §8) and the texture
hitches, measured as fresh model re-admission while the world streams, go to wave 2's scene data persistence. Wave 1
(I-0066) closes; the final acceptance (the complete game and DLC without D3D11) stays the mandate's condition. Wave 2 opens
with scene data persistence (ROADMAP C3, measurement scenes m45, Archdragon Peak and the Firelink walk).

## D-0195 - Wave 2 follows the architecture of Elden Ring (Thomas, 2026-10-20)

Thomas (thread « V2 : persistance des données de scène » and project chat, 2026-10-20 00:39-00:44 Paris), after I-0070's first
tranche: « Fusionne déjà ce travail mais on va quand même largement s'appuyer sur Elden Ring, FromSoftware a déjà réussi à
moderniser son moteur avec DX12 alors on va copier (et améliorer plus tard) »; « On copie juste l'architecture, évidemment que
les données (effets, paramètres graphiques, modèles 3D, shaders etc) ne seront pas les mêmes »; « On ne jette pas pour autant
notre travail, on le transforme »; « A noter comme règle principale pour ce début de la Phase 2 »; « Et supprimer ce qui
contredit cette règle pour pas qu'elle soit noyée ni ignorée ». Rule: every wave-2 design starts from the Elden Ring engine's
D3D12 architecture recovered by deep static decompilation (Sonnet 5.5 may carry it, Opus checks the sources it relies on);
the native backend copies that architecture, then improves it; DS3's data and behaviour are verified on DS3. The rule replaces
D-0060 (« ER an architectural witness, never DS3 evidence ») and the WORKFLOW wording that weighed ER against DS3-only work.
I-0070 merged as its first tranche; I-0071 studies ER's scene persistence, texture binding and distant fades.
Nuance (Thomas, 2026-10-21: « ER a des soucis de stuttering, à nous de ne pas recopier bêtement ces soucis mais de les
déduire »): ER's known defects are not copied; each design names where ER has the defect and what the native backend does
better (WORKFLOW, first rule).

## D-0196 - The timing project comes back; the original is the reference for the engine thread (Thomas, 2026-10-21)

Thomas, 2026-10-20 22:23 and 2026-10-21 00:05-00:06 Paris (« comme étude, pas forcément pour copier vu que c'est DX11 »;
« il peut intégrer les connaissances et la décompilation de mon dossier LTF TRTF au dépôt main »; « c'est moi, c'était un projet
Codex/GPT »). The original D3D11 renderer is measured as a reference for the engine thread's cost (I-0078: its main thread works
about 4.7 ms a frame at m45), not copied. The timing project (LTF/TRTF, I-0005 to I-0014, moved out on 2026-10-02) returns under
`timing/` with its documents and decompilation, its own numbers kept; its raw captures stay in the Desktop folder (D-0142).

## D-0197 - A streamed resource not ready delays its model's appearance, never a stand-in (Thomas, 2026-10-21)

Thomas (project chat, 2026-10-21 04:15 Paris, « Je choisis la seconde aussi, le pop in c'est moche »): if the native backend
stops making DS3's engine wait for a texture's creation (ER's polled loading, I-0079 ER-STUDY and I-0073), a texture not yet
resident delays the appearance of the models that use it by a few frames, as ER publishes a texture only once complete; a
neutral stand-in texture (visible pop-in) is never drawn. The game's clock stays untouched (D-0167). Done only if the
measurement after I-0079's creation fix still shows slow frames from the engine waiting on creations.

## D-0198 - Fable only on Thomas's word; reviews never reduced (Thomas, 2026-10-21)

Thomas (project chat, 2026-10-21 05:13 Paris), settling two WORKFLOW rules an audit found contradictory: 1) « Tu me proposes
et je tranche ou c'est moi qui demande directement de l'utiliser, comme il est cher » : Fable 5.1 is never started without his
explicit agreement (Opus proposes, Thomas decides, or Thomas asks); 2) « On ne limite plus rien, je veux éviter les erreurs de
code » : the Opus reviews are never reduced by the weekly usage limit: a light review at each step and the full review at
the workstream's final merge, always. Replaces D-0176 and D-0181's quota rule; D-0181's visual rule stays.

## D-0199 - Background processes run hidden on Thomas's PC (Thomas, 2026-10-21)

Thomas (2026-10-21, relayed by the coordinator with the documentation cleanup he validated): the processes and builds a
thread starts in the background run hidden, without opening a visible cmd or console window on the PC, headless Ghidra
included. Rule and means in [WORKFLOW](../.project/WORKFLOW.md#background-processes-on-thomass-pc-thomas-2026-10-21-d-0199); the
game during an announced live test is the exception.

## D-0200 - The order of the next workstreams (Thomas, 2026-10-21)

Thomas (2026-10-21, relayed by the coordinator with the documentation cleanup he validated; the stability tools « je valide
les 4 » and « Saccades, tranche 2 » before the minidumps were his earlier words of the same day, ROADMAP): after the
documentation cleanup, « Saccades, tranche 2 »; then the automatic minidumps together with the two holes I-0080 found (the
D3D12 debug layer on by default when `no-debug-layer.flag` is missing; a GPU hang that closes the game with no message and
no dump); then the path replayed identically with a blocking threshold at the merge; then the « audit des pièges DX12 »
(from I-0080 ER-STUDY section 8); then the night endurance test. The engine thread's third tranche toward 120 frames/s, which this
order does not place, is kept after them by default until Thomas says otherwise. No pop-in stays the rule for streamed
resources (D-0197).

## D-0201 - Crash dumps and GPU loss reported; the debug layer on request (Opus, 2026-10-21, under D-0200)

I-0082 ([RESULT](../investigations/I-0082-crash-dumps-gpu-loss/RESULT.md)), the first stability tool of D-0200: every native
fault (a fatal exception, a refusal, a native failure, a removed device, a GPU hang at the 5 s completion deadline, a
`std::terminate`) leaves a minidump and a symbolized report written by the controller from outside the game, and in play a
message to the player; DRED breadcrumbs and page faults are on by default (`no-dred.flag` opts out; no cost measurable on the
Firelink walk). The D3D12 debug layer is on only with `debug-layer.flag` or `gpu-validation.flag` (replacing 1118's
`no-debug-layer.flag`), and its absence is tolerated; validation runs keep it through the runner (unless `-NoDebugLayer`).
The pre-existing exit heap fault at a quit is logged, not dumped (`exit-dump.flag` to dump it for its diagnosis). Amended 2026-10-29 (I-0099 STUDY step 4, the fix VERIFIED by K-0484): natively every fatal exception at a quit is dumped and fails the start check and the memory leg (through the controller's crash record), `exit-dump.flag` removed; the Reference, the unmodified original that still raises the fault, logs a heap corruption as `reference_heap_corruption` instead of dumping it.

## D-0202 - The replayed path gate at every merge (Opus, 2026-10-21, under D-0200)

I-0083 ([RESULT](../investigations/I-0083-replayed-path-gate/RESULT.md)), the second stability tool of D-0200: the Firelink path
(walk, sprint, camera turn) recorded once in `scripts/replay/firelink.path.json` and replayed from one process. Before a merge
into `main` that changes `native/`, `scripts/Invoke-ReplayGate.ps1` (an announced live run) builds the committed tree and runs
two measure runs and one validation run; it fails on a fault, on the mean of the two measure runs over a threshold (frames over
34 and 25 ms at the frame end, frames held two refreshes, game steps over 34 ms) or on the standstill picture departing from the
reference. The thresholds come from `main`'s own spread (four runs, the formula in the record); a recalibration after an
improvement lowers them, a rise is Thomas's decision. A pass writes the record that `scripts/Test-Project.ps1` requires on
`main`. The original's numbers on the same path are filed beside the thresholds as the reference, not as the threshold.

## D-0203 - The video memory budget and one pipeline store (Opus, 2026-10-21, under D-0200)

I-0084 ([RESULT](../investigations/I-0084-dx12-pitfalls-audit/RESULT.md), [PITFALLS-AUDIT](../investigations/I-0084-dx12-pitfalls-audit/PITFALLS-AUDIT.md)),
the DX12 pitfalls audit: ER reads the video memory budget once and never reacts (I-0080). The native backend reads the local and
non-local usage and budget each pacing window; over a budget it releases, down to the excess, only the memory it holds on its
own account (free placed heaps for the card, idle staging chunks for system memory), never a resource the game keeps (D-0197:
no stand-ins, no pop-in), and the frame's targets carry a high residency priority so a demotion takes streamed textures first.
Every pipeline and root signature of the game path (the stages, the native lighting, velocity, composition, movie and FaceGen
passes included) goes through the one pipeline store, so they are kept in its library and precompiled with its list, as ER keeps
one cache per device. WARP keeps a library of its own.

## D-0204 - The memory leg, the nightly endurance and the layouts' lifetime (Thomas, 2026-10-22)

I-0085 ([RESULT](../investigations/I-0085-night-endurance/RESULT.md)), the night endurance test of D-0200, found the process's
private memory rising 151 MB a zone visit (7.4 to 15.4 GB over 54 visits, i85-long-2) and every zone's late frames rising with
it, while the 15-minute replayed path gate had passed: about 1,100 model layouts a load were keyed by their material object
(new at each FLVER load) and never retired, since the native path skips the engine's resolver cache that owns them in the
original. Rule (Opus, under D-0200): a layout leaves with its material, its engine prefix reused by the next build. Thomas
(2026-10-22, « Lance les 4 », to the coordinator's proposals): the replayed path gate adds a memory leg (Beta m31 loaded four
times from the title in one process; the title's private memory after the fourth visit against after the second, per visit,
over `memory_mb_per_visit` fails; filed at 40 MB, not calibrated from a spread), and a short endurance (30 minutes of the five
witness zones) runs on the latest `main` every night Thomas does not play, its regressions opened as workstreams
([WORKFLOW](../.project/WORKFLOW.md)).

## D-0205 - A test version with invincibility and revived bosses, never in the play version (Thomas, Opus, 2026-10-22)

Thomas (2026-10-22): to bring back the bosses already defeated in his end-game save (Shebang), all or chosen ones, and to be
invincible on F4, for his tests ([I-0089](../investigations/I-0089-test-tools/RESULT.md)). Rule (Opus, under D-0084): these are
tools of a separate test launcher (`tools/Launch-DS3-DX12-Test.ps1`, its own folder, `test-tools.flag`), absent from the play
launcher; the module code stays inert without that flag file. The saves are a sandbox: copied first, restored file by file by
SHA-256 when the game exits, a pending-restore marker refusing the next start if the console was closed early. The boss flags
are cleared through the game's own setter on a loaded world, so the boss returns when the zone reloads; no `.sl2` edit. The test
launcher never goes online.

## D-0206 - The gate's memory leg judges a robust slope over eight visits (Thomas, Opus, 2026-10-23)

The replayed path gate's memory leg (D-0204) judged the title's private memory after the fourth visit against after the second
(per visit). On 2026-10-22/23 the title's memory toggled by about 100 MB between visits, in `main` and in I-0092 alike (eight-visit
legs `i92-mem8-main`, `i92-mem8-pool`), which that two-point estimate read as +-50 MB a visit: the gate `i92-final` failed on it,
`main` failed the same leg once. Thomas (2026-10-23 01:51): make the leg robust, as severe against a real leak. Rule: eight visits;
the slope is the median of the pairwise slopes (Theil-Sen) of the titles after visits 2 to 8; the threshold stays 40 MB a visit.
Checked: both eight-visit legs pass (12.3 and 15.2), 0 false failures in 200 simulated flat legs with the 100 MB state, a 60 MB a
visit growth failing 196 of 200 ([I-0092 RESULT](../investigations/I-0092-effects-update-parallel/RESULT.md)). The gate takes
about 30 minutes.

## D-0207 - The gate's thresholds follow each performance merge down (Thomas, Opus, 2026-10-23)

The replayed path gate's frame thresholds (D-0202) were calibrated once, on 2026-10-21 (`i83-cal-m1..m4`), before the bottleneck
workstreams; since then the passing gates measure far fewer frames held two refreshes (62 allowed, 14.5 measured at
`i93-final`), so a regression of most of that gain would still pass. Thomas (2026-10-23, relayed by the
coordinator): after each merge that improves the frame times, lower the thresholds toward the level reached, with a noise margin.
Rule: after such a merge into `main`, the gate is recalibrated on `main`'s committed tree (`Invoke-ReplayGate.ps1 -Calibrate`, four
measure runs, the validation run and the memory leg, announced as a live test); the existing formula sets each threshold (the
highest of mean + 3 sd / sqrt(2), mean + 3 sqrt(mean / 2) and the highest run) and lowers it only when the new runs are lower
beyond twice their combined standard error; a threshold never rises without Thomas's decision; the memory threshold stays filed
(40 MB a visit). The calibration is recorded in `.project/REPLAY-GATE.json` with its runs.
First application (`i94-cal`, 2026-10-23 06:00, `main` with I-0094): frames held two refreshes 62 to 22 (runs 13, 11, 16, 16);
frames over 34 ms kept at 22 (mean 13 against 13.75 on 2026-10-21: not lower), game steps over 34 ms kept at 6 (1.5 against
1.75), frames over 25 ms kept at 105 (the formula gives 113: the mean rose from 84 to 92.5, a rise refused). The bottleneck
workstreams raised the unlocked frame rate (125 to 144 frames/s at m45) but did not lower the slow frames of the capped path:
those belong to the stutter workstream.

## D-0208 - The gate counts the display's repeated refreshes (Opus, 2026-10-23, I-0097, Thomas's stutter order)

The coordinator relayed Thomas's plan for the stutter workstream (2026-10-23): first correct the count of frames held two
refreshes, then recalibrate its threshold. I-0095 found it biased low: it kept a DXGI statistics sample only when PresentCount
advanced by exactly one, which misses most late frames. Rule: the gate's metric `held` is replaced by `display_repeats`, the
refreshes on which the display repeated a frame. It is read from the swap chain's frame statistics after each Present, as the
PresentRefreshCount advance minus the PresentCount advance, summed per 120-frame window (`display_refreshes` rows, with the
refresh rate). The same code reads the original's chain in its probe. The original's chain is windowed blt-model (swap effect
0), and DXGI returns `DXGI_ERROR_UNSUPPORTED` for it, so the original's display still needs PresentMon (an elevated session,
Thomas's decision). Threshold: 24, calibrated on `i97-cal2` (2026-10-23 17:31, the I-0097 branch with only the instrument
changed, runs 15, 17, 15, 15). The other thresholds were kept, because the new means were not significantly lower (frames over
34 ms 12.5, over 25 ms 74, game steps over 34 ms 0.5). The gate is inconclusive when a segment holds fewer than three quarters
of its display windows, or when the display is not at 59-60 Hz (at 120 Hz every 60 frames/s frame holds two refreshes). A
launch refused before the module ran (`prefix_refused`) is launched once more. On the walk, the display repeats about one
refresh at each area crossing, and the engine side's 25-34 ms band mostly does not reach the screen as a repeat (I-0097 RESULT).
## D-0209 - The gate is independent of the screen (Thomas, 2026-10-24, I-0098)

Thomas (2026-10-24 04:58-05:04, relayed by the coordinator: « dans l'idéal ce serait sur une base illimitée, il existe plein
de configurations différentes et justement j'ai deux écrans bien différents »): the replayed path gate no longer assumes a
60 Hz screen. Rule: `.project/REPLAY-GATE.json` holds one base per screen, keyed by its desktop mode (« 1920x1080@60 »,
« 2560x1440@280 », `scripts/Get-Screens.ps1`), each with its thresholds, calibration, reference picture and last pass; bases
are never mixed, and a merge needs a pass on every required base (`Test-Project`). Each gate places two measure runs on each
screen (the pilots move the game's window there); the validation run and the memory leg, which do not depend on the screen,
run once. The measures are relative to the run's frame period P (the median over its 120-frame windows of the mean of the
frames within 1.5 times the window's median): frames over 2.04 P and 1.5 P at the native frame end (34 and 25 ms at 60
frames/s: on 16 runs at 60 Hz the counts equal the fixed ones, 64 of 64), game steps over 2.04 P, and P itself (period_ms, a
uniformly slower run). The display count comes from PresentMon (Thomas's choice, 2026-10-24 06:09: he joined the Performance
Log Users group and installed Intel's PresentMon 2.6.0, so it runs unelevated): DXGI's frame statistics proved unreliable with
two screens (`i98-c1`: on the 60 Hz secondary screen they kept the 279.96 Hz screen's count and almost stopped; on the OLED
frames « held » 0 or 3 refreshes at 60 frames/s), and NVIDIA FrameView's PresentMon does not run outside its service. The
count is the display changes beyond the screen's cadence, in frame periods (one per repeat at 60 Hz). The 60 Hz base kept its
thresholds under the relative names, then its calibration on the new setup lowered frames over 2.04 P from 22 to 8 (D-0207);
its former display limit (20, DXGI, a single primary screen) is retired, display_late calibrated anew on each base; on the 60 Hz screen that starts from the native's defect there (K-0479), which Thomas accepted (2026-10-24 07:19, « Oui d'accord », to « sur l'ASUS, le point de départ sera donc mauvais (environ 260) »), the goal being the original's level in the stutter's tranche 3, after which D-0207 lowers it
(`i98-cal`: 1920x1080@60 8/36/137/6, 2560x1440@280 9/40/18/7, period 16.76 ms).
## D-0210 - The present pacer paces first, then syncs (Opus, 2026-10-24, I-0097 tranche 3, Thomas's order)

The cR4 pacer copied the original's rule (K-0009): at 59/60 Hz the frame goes to DXGI at once with Present(1), elsewhere it
waits for its deadline and presents with 0. Under PresentMon (I-0098) the native's presents on a composed 60 Hz screen left when
the render worker finished (14-19 ms apart), and the screen dropped 110-125 frames a run against the original's 26-79 (late
display 75-101 frame periods against 28-43). Rule: every frame waits for its deadline (anchor + interval / 60 s), then presents
with the DXGI interval x multiple where the screen is a whole multiple of 60 Hz within 1 Hz (Present(1) at 60 Hz, so an
exclusive full screen does not tear), with 0 elsewhere; a synced frame that woke within 1 ms of its deadline anchors there and steps by the screen's exact refresh period (its display path's rational rate) when within 2 % of the nominal one.
Measured: presents at 16.667 ms, 11-19 dropped a run, late display 12-17 on the ASUS windowed, the native under the original's
late display in every screen mode measured (K-0480). Two buffers, one frame in flight and the swap chain made on the target
screen did not help. The screen chosen at launch (`display-screen.txt`, the window placed before its swap chain is made) stays as the mechanism of the launcher's screen option Thomas asked for (2026-10-24 08:32).

## D-0211 - Streamed content prepared ahead, found in a cache in play (Thomas, 2026-10-24, I-0097 tranche 4)

Thomas (project chat, 2026-10-24 18:56 Paris, « On suit la méthode moderne donc », after the pop-in study
[`POPIN-RULE-STUDY-2026-10-24.md`](../investigations/I-0100-popin/POPIN-RULE-STUDY-2026-10-24.md) §5, first in the project files): as modern games do, the native part of streamed content (texture
decodes and uploads, model storages and buffers, GPARAM, the map's pipelines) is prepared ahead (during the loading screen, or
kept from DS3's earlier loads of the same content) and found by a cache lookup when DS3 asks for it in play, so DS3's loading
step, which the engine thread joins, keeps only DS3's own work. No pop-in: D-0197 stays (no stand-in, a model not ready
appears later) as the last resort. DS3's own loading policy (its FLVER CPU loads, FXR registration, map parts) is not forced
to preload (its game logic, enemies, collision and network). A longer draw distance is tried later (ROADMAP), not now.
I-0097 tranche 4 measured why (i97-t4-orig-prof-1 against i97-t4-prof-1): the joined step cost 2,549 samples natively against
the original's 1,371, the native admissions the difference.

## D-0212 - One pacing rule on every screen, and the game's V-sync as an option (Thomas, 2026-10-24, I-0097 tranche 4)

Thomas (2026-10-24 15:55 « C'est pas mieux une fonction universelle ? Comment font les jeux modernes? », 16:00 « une option on/off
pour la v-sync du jeu serait bien »): D-0210's rule depended on the screen (Present(interval x multiple) at whole multiples of
60 Hz, Present(0) elsewhere, so a fixed-rate exclusive full screen at 279.96 Hz tore). Rule: every frame paced by hand to its
deadline; with V-sync (the default) the screen's refreshes that fit the interval within 2 % are the DXGI interval (Present(1)
at 59.94-60 Hz as before, Present(2) at 120 Hz: an early frame still waits), Present(1) on any other rate (a VRR screen, G-Sync,
shows each frame as it arrives; a fixed one at the next refresh), Present(0) on a screen slower than the cadence (the original's
rule; Present(1) would queue the game down to the screen's rate). Without V-sync (`vsync-off.flag`, the launcher's `-NoVsync`,
until the remaster's options menu, ROADMAP) Present(0) on a chain allowed to tear. Measured (`i97-t4p`): the ASUS 11.1 and 15.8
late display periods, the OLED 8.3 and 9.0, V-sync off on the OLED 8.8; the gate's thresholds unchanged. Thomas's OLED has
G-Sync for full screen only (15:54): its windowed runs are not under VRR, a measuring condition of that base.

## D-0213 - The replayed paths beyond Firelink (Thomas, 2026-10-25, I-0097 tranche 5)

Thomas (thread « Étude tranche 5 », 2026-10-25 01:16 Paris, recorded in `investigations/I-0097-stutter/TRANCHE5-STUDY.md` §7):
the streaming path is the Undead Settlement with Beta (`shebang-zones-beta-m31`); Archdragon Peak with Eta, travelled there by
the bonfire in its own copy of the Shebang save, rested and saved, that copy kept hashed and installed at every run (Eta's m40
save unchanged, Alpha untouched); Lothric Castle the same way with Beta as a fourth path; Ariandel with Epsilon. The new paths
are study bases outside the blocking gate at first (Opus's advice). D-0211's preparation during the loading screen may add up
to 1 s to a zone load, to start with.

## D-0214 - The repository is the only reference for the working rules (Thomas, 2026-10-25)

Thomas (2026-10-25 03:02 Paris, relayed by the coordinator: « Tu as raison pour ta suggestion », « vaut mieux se référer au
dépôt »): the rules the coordinator kept on its own sheet are written in WORKFLOW (« Standing rules », with the Codex command for
the GitHub copy) and the sheet only points to them. A study thread always runs one workstream ahead: read-only, no merge, no
load on the PC during a live test.
## D-0215 - The gate's camera turn, and a fresh thread at every clean checkpoint (Thomas, 2026-10-25, I-0097 tranche 5)

Thomas (2026-10-25 07:55 Paris, « Ok pour tout », relayed by the coordinator): the Firelink gate's « turn » segment, which
turns nothing (the L key, RESULT tranche 5 second step item 2), is corrected in tranche 5 right after the Nsight Systems study
of the camera turn's cadence: a real turn by the mouse, the bases recalibrated on both screens. A limit may rise without
him when it is coherent (Thomas, 07:58: « Vous pouvez gérer les hausses sans moi, tant que c'est cohérent »): a changed path or
measure, never a regression, each raise with its numbers in its own entry of this log (named by `-AllowRaise`) and reported to
him. The working thread changes at every clean checkpoint, without waiting for it to be loaded (WORKFLOW,
Continuity, after every merge, item 4); a read-only study thread prepares the pop-in workstream meanwhile, respecting the
announced live tests.

## D-0216 - The gate's thresholds with the real camera turn (the pilot's raise under D-0215, 2026-10-25, I-0097 tranche 5)

The Firelink gate path's « turn » segment (the L key, which turned nothing) became the mouse turn of the study paths (two 10 s
cycles, 200 moves of 20 units in 8 s each; `scripts/replay/firelink.path.json`, path object b97181e7), so the path is 8 s longer
and now holds a real camera turn. Calibration `i97-t5-turncal` (2026-10-25 12:21-13:10, the committed tree of
`claude/quizzical-wiles-08d28d`, whose native change is the inert `cadence-trace.flag` only: `main`'s behaviour; four measure
runs a screen, a validation run, the memory leg -10.8 MB a visit, the exit heap fault 0xC0000374 at the leg's close, DS3's own).
Per-run values (frames over 2.04 P / over 1.5 P / display_late / game steps over 2.04 P): ASUS 1, 2, 4, 3 / 16, 17, 20, 18 /
9.0, 12.0, 17.48, 16.04 / 0, 1, 4, 3; OLED 4, 3, 3, 2 / 21, 20, 20, 18 / 11.97, 7.4, 8.81, 7.07 / 3, 2, 3, 0. The formula's
rises, applied (coherent: a changed path, no native change): ASUS display_late 21 to 22; OLED frames over 2.04 P 5 to 7, over
1.5 P 27 to 30, display_late 15 to 16. Kept: every other limit (the ASUS frames over 2.04 P at 8 and the OLED game steps at 7,
the new means not significantly lower; the periods). Reported to Thomas.

## D-0217 - The repository audit's cleanup: a short resume checkpoint, rules in the present tense, the stop guard on the pilot only (Thomas, 2026-10-25)

Thomas approved every suggestion of the repository audit (« J'approuve tout », 2026-10-25 21:29 Paris, on the audit,
`.project/AUDIT-2026-10-25.md`, removed 2026-11-09 with Thomas's yes, in Git's history before `56358b69`). STATE's resume rows are rewritten at each checkpoint, never appended to (`Test-Project` warns over 300 words a
row), with a « Pilot branch » row; the stop guard holds only that branch, every other thread ends its turn freely; WORKFLOW states
the rules in force in the present tense, their dated wording kept in tag `archive/pre-cleanup-2026-10-25`; repeated procedures
are the project's skills and its reviewers subagents (`.claude/skills/`, `.claude/agents/`, tracked); a study that guides a
workstream is copied into its investigation; the live-run know-how lives in `.project/LIVE-RUN-NOTES.md`, not in a private
memory; the repository's commits are signed « Thomas (DS3 Rekindled) ». Deletions of branches stay Thomas's to run (WORKFLOW).

## D-0218 - The gate on one screen, its memory leg only where it matters (Thomas, 2026-10-26)

Thomas (2026-10-26 00:09-00:10 Paris, relayed by the coordinator: « C'est encore obligé le seuil bloquant ? », « Je pense que la
relecture Opus xhigh suffit », « Je suis ta recommandation »), on the coordinator's recommendation: the replayed path gate stays,
lightened. It runs on one screen, the ASUS (1920x1080 at 60 Hz, its base already calibrated), unless the pilot justifies the
OLED (a change that only its rate, G-SYNC or full screen shows); the OLED's base is kept in `REPLAY-GATE.json`, no longer
required. Clarified at the branch's final review (2026-10-26, told to Thomas): `Test-Project` requires the ASUS's base, so a
justified OLED gate is run in addition to the ASUS (`-Screens 1920x1080@60,2560x1440@280`), never instead of it. The memory leg (eight Beta m31 visits, D-0204, D-0206) runs only when the branch touches the memory, the loadings or
the streaming (`Invoke-ReplayGate.ps1 -Memory`). The validation run under the debug layer stays. The final review of the branch by
a fresh Opus at xhigh (D-0198) stays required before every merge. Replaces D-0209's two screens for the gate; applied from I-0097
tranche 6.

## D-0219 - The display-grid cadence abandoned; the cadence by the modern DX12 method after the pop-in (Thomas, 2026-10-26)

Thomas (2026-10-26 00:31 Paris, relayed by the coordinator: « Je suis d'avis de suivre la méthode moderne des jeux DX12 plutôt
que de continuer de bricoler, après le chantier pop in »), after two control series of I-0097 tranche 6 without gain (RESULT
tranche 6 items 5, 7 and 8: the grid not engaged, then engaged and worse than `main`'s pacer, 10 and 4 frames held in the turn
against 4 and 1). The tranche stops: no third series; its native code (the engine's wait on a vertical blank grid, the vblank
thread, the presents on the grid) does not go into `main` and stays on tag `archive/i97-t6-display-grid`; `main`'s pacer
and its gate record stand. Its studies, D-0218's lighter gate, the start time past midnight of the runners and the notes merge.
The cadence comes back after the pop-in workstream as its own workstream, « Cadence, méthode DX12 moderne » (ROADMAP): the
frame pacing of modern D3D12 games (a waitable swap chain, a controlled frame latency), Elden Ring's D3D12 architecture checked on
DS3 (D-0195), studied ahead.

## D-0220 - The pop-in workstream: DS3's draw decision first, then the modern layer, without any stand-in (Thomas, 2026-10-25 and 2026-10-26)

Thomas (project chat, 2026-10-25 08:25-08:27 Paris, relayed by the coordinator: « on fera mieux que ER en supprimant ces défauts
de pop in pour se rapprocher des jeux modernes sous UE5, même si nous on a pas nanite », then « Ok, on fera la méthode moderne
alors, vu que c'est mieux ? »; recorded in [POPIN-STUDY](../investigations/I-0097-stutter/POPIN-STUDY.md) §8), and the order he
validated for [I-0100](../investigations/I-0100-popin/CONTRACT.md) (2026-10-26, relayed at 01:02): the pop-in is removed in the
whole game in two steps: first the native's draw decision brought back to DS3's (T2a, the comparison base), then a modern layer
on top (T2b: dithered fades, a margin against flicker, distant characters drawn every frame, preparation ahead), to do better
than DS3 and Elden Ring; never a stand-in (D-0197, D-0211): an object not ready appears a few frames later. The order: the
pipeline library's correction (POPIN-STUDY C5: a stamp of the module, adapter, driver and runtime, the library reset with every
new build), then T0 `popin-observe.flag` with the camera turn's first admissions, then the evaluation of preparing every model
of a zone at its load.

## D-0221 - The spot lights and local-light shadows, a workstream of its own after the pop-in (Thomas, 2026-10-26)

Thomas (project chat, 2026-10-26 17:01 Paris, relayed by the coordinator: « Et oui d'accord pour le chantier à part »), on the
proposal of I-0100 tranche 3 step 1 (RESULT): the map's spot lights are not drawn natively (45 at the Anor Londo bonfire, 46 at
Central Irithyll), nor any local-light shadow (the selection SW-7 only, opt-in), and the Anor Londo stairs' shadows are very
likely a local light's. They become the workstream « Spots et ombres locales », after the design of
[SHADOWS-WAVE1-READY](../investigations/I-0066-independent-native-startup/SHADOWS-WAVE1-READY.md) §1.5 and §3 (the spots'
per-frame items and the deferred `DSpotLight*` programmes, then the local atlas, the face passes 9..0x38 with the category 0x04
casters and the shadowed programmes), in its own thread after the pop-in workstream unless Thomas says otherwise; I-0100 does not
take them (ROADMAP).

## D-0222 - Option A: the launch LOD scale kept through the session; the order after the pop-in workstream (Thomas, 2026-10-27)

Thomas (project chat, 2026-10-27 02:05 Paris, relayed by the coordinator: « Va pour A, après tout c'est un remaster, pas une copie
de l'original »; 03:47: « la règle universelle, pas de cas par cas »), after the LOD scale study (I-0100 RESULT « The LOD scale
study »): DS3's views take their reference {height, fov} from a global its camera rewrites every frame ({720, 55°} until then), so
its LOD and draw distances are farther from a launch to the first death or travel than after it (1.32 times at a 720 client, about
2.6 times at 1440: the reference height 720 against the render's); Elden Ring sets its reference once (43°, height 0). The native
renderer keeps DS3's global at its launch pair by default (its writer 6E770 skipped: every view of every load made as at a launch,
one rule at any resolution; `no-lod-launch-scale.flag` gives DS3's own behaviour; the Reference mode stays the original unless
`lod-launch-scale.flag`). A change beyond the original (T2b): its cost not measurable at 60 Hz on the CPU and in memory at a
1280x720 client on the ASUS; its GPU cost at 1440 and 280 Hz on the OLED, where the distances are about 2.6 times B's, not
measured, to read with Thomas present. Thomas also set the order after the pop-in workstream (2026-10-27 00:20): « Spots et
ombres locales » (D-0221), then the exit heap fault I-0099, then « Cadence, méthode DX12 moderne » (D-0219).

## D-0223 - The camera turn's first admissions: made cheap, not prepared at the load (the pilot, 2026-10-27, I-0100 tranche 7)

I-0100's contract (scope item 3) asked whether preparing every model of a zone during its loading screen (D-0211) removes the
camera turn's first admissions, measured before it is built. Tranche 7 measured their cost (RESULT tranche 7): the layouts'
programme sets built at first sight, almost all of it work that depends on the effect, programme path and layout type alone.
Decision: that work is kept per recipe set (recipes, analyses, block plans, the effect found by name), as Elden Ring keeps the
shader choice beside the material (I-0071 ER-STUDY A); no preparation pass at the load. Measured: the Settlement turn's longest
admission 24-25 to under 5.3 ms, its frames over 25 ms 5-6 to 1. What a first sight still costs (about 50-60 ms of pool time on
the Settlement path, mostly a pre-existing rescan of absent loose programmes) would only move to the load. D-0211 stays the rule
for streamed content (textures, storages); this decision reverses ROADMAP's « justified by the camera turn's first admissions ».

## D-0224 - The order after the pop-in workstream, and opinions go to Thomas directly (Thomas, 2026-10-27)

Thomas (project chat, 2026-10-27 20:54 Paris, relayed by the coordinator: « les plantages de ce soir passent en 2, ensuite le
crash à la fermeture I-99 là, les spots et ombres locales, et enfin la cadence »), after three refusals in his evening play (STATE
« Open gaps »: the non-finite pose at Iudex Gundyr's death, the model method at Archdragon Peak, the lost exclusive full screen):
after I-0100, those three faults, then the exit heap fault I-0099, then « Spots et ombres locales » (D-0221), then « Cadence,
méthode DX12 moderne » (D-0219). Replaces D-0222's order. Also (Thomas, 20:48, « Pourquoi tu ne m'as pas donné ton avis ici
mais plutôt en privé au coordinateur ? »): every opinion or proposal that concerns Thomas goes to him in the thread; the private
notes to the coordinator carry only test times and « PC libre ».

## D-0225 - More delegation to Sonnet, grouped live runs, measures checked before they are believed (Thomas, 2026-10-27)

Thomas (project chat, 2026-10-27 21:59 Paris, relayed by the coordinator: « Va pour les 3, ce serait bien aussi de déléguer
davantage je pense, pour économiser de la mémoire au pilote. Les Sonnet sont de très bons assistants. Haiku j'ai moins
confiance »): a study thread opens on the three refusals of his evening play (read-only, never the game, no Ghidra during the
pilot's announced tests); the pilot groups its live runs into fewer, fuller slots; a measuring tool and a reader are checked
(a short trial, one journal read by hand) before their numbers are believed; the pilot delegates more to Sonnet subagents
(journals, analyses, reviews of documents), Haiku only for trivial mechanical work. Written in WORKFLOW « Roles and delegation »
and « Live game rule ».

## D-0226 - Lighter tests per tranche (Thomas, 2026-10-27; replaced by D-0227)

Thomas (2026-10-27 23:26 Paris: « c'est une perte de temps de voir le personnage courir dans le vide à Firelink pendant 30min à
chaque étape »; 23:28, « Je suis ton avis », on the middle way the coordinator relayed from the pilot's proposal): each tranche's
merge keeps the replayed path gate's two measure runs judged on the thresholds and its run under the debug layer (about 15-20
minutes), plus the tranche's own controls on the paths it changes (three sizes); the memory leg and a night endurance only at a
workstream's last merge (before the GitHub copy), at the latest every third tranche, and at once when a tranche touches the
cadence, the display or the memory; live runs grouped (D-0225). Given up: a slow memory growth is caught up to three tranches
later. Replaces D-0218's « memory leg when the branch touches the memory, the loadings or the streaming ».

## D-0227 - Full production: no measurement gate, one start check after each merge (Thomas, 2026-10-28)

Thomas (project chat, 2026-10-28 00:27 Paris: « Sérieusement c'est long, il passe plus de temps à tester qu'à avancer »; « Oui » to
stop the gate's calibration; 00:28: « Bon c'est risqué mais j'assume, je préfère vraiment que ça avance, fini les tests et les
seuils, on passe en full production »; 00:29, « D'accord » to keeping only the check that the game starts after each merge; in the
pilot's thread at 00:30: « J'autorise », « full production »). Rule: no replayed path gate, thresholds, calibration, measure
series, night endurance or memory leg before a merge; the pilot chains tranches and workstreams in the ROADMAP's order and merges
each into `main` once its code is written and reviewed (D-0198 unchanged); after every merge the module is built from `main` (its
unit tests run) and the game is launched once with it to the world (a short announced run, offline, the saves restored by hash,
D-0116/D-0117 unchanged). A measure is taken only when a fix cannot be written without it (said to Thomas) or on his request.
Replaces D-0226, D-0218, D-0207, D-0206, D-0204's night endurance and the gate requirement of D-0202; `Test-Project` no longer
requires a gate record. Risk accepted by Thomas: regressions of cadence, memory or pictures are found later, in play.

## D-0228 - One list to the finish line, without waves; « je prends le PC » (Thomas, 2026-10-28)

Thomas (project chat, 2026-10-28 01:03-01:08 Paris, relayed by the coordinator: « les FFX font partis de ça, il manque plein
d'effets », « ça couvre deux choses, une manière de les couvrir et les effets manquants », « j'ai plus trop envie de découper ça
par vague », « les technologies Nvidia, ce sera en dernier », « ça marche », « faut juste retirer ma session de jeu », « voilà, et
là on ne s'arrête plus »), on the study thread « ligne d'arrivée » (its page copied as [FINISH-LINE](../.project/FINISH-LINE.md)):
the arrival is the whole game and its two DLC natively without a known fault, a missing effect or a known defect the original
lacks; one ordered list of 12 to 18 workstreams (FINISH-LINE, ROADMAP « The finish line »), the pilot chaining them without
waiting; Thomas's own play session is not in it; the zones never seen natively are checked by the pilot (line 8); NVIDIA's
technologies come last, after the arrival's other items. Replaces D-0224's order (and D-0222's, D-0200's). Also (Thomas,
00:58, relayed): on « je prends le PC » the pilot only reads and writes code, no build and no live run, until his « fini »
(WORKFLOW « Thomas plays »).

## D-0229 - No live run before a merge, a one-minute start check after it (Thomas, 2026-10-28; updates D-0227)

Thomas (project chat, 2026-10-28 02:48 Paris, relayed by the coordinator with his message): asked whether I-0101's last live run
(the close-box quit after TryResizeBuffers, a fix never run) could be skipped and the branch merged with only the start check,
« oui on s'en passe et pas de contrôle ». Rule: a fix is merged once written and reviewed (D-0198 unchanged) without a live run to
verify it, and the start check D-0227 put after every merge is dropped; after a merge the launcher's module is still rebuilt from
`main` in the main checkout, its unit tests included. The coordinator read it as « no more live runs by the pilot »; live runs the
finish line itself needs (FINISH-LINE line 8, the zones never seen natively) are asked of Thomas when that line comes. A fault met
later in play is noted and fixed then. Risk accepted by Thomas: a fix that fails at run time is found in play.
Amended the same night (project chat, 03:33, to the coordinator's case for a one-minute check after each merge: « Une minute je
veux bien, pas dix »): after every merge the game is started once with the launcher's rebuilt module, carried to the world and
closed, one minute aimed at and two at most, announced in one line, no measure and no other input
(`scripts/Invoke-StartCheck.ps1`: the Firelink path's save, 60 s from the attach, offline, restored by hash).

## D-0230 - The full control every three days (Thomas, 2026-10-28; completes D-0227)

Thomas (project chat, 2026-10-28 04:25 Paris, to the coordinator's proposal of a full control every three days at the first
clean checkpoint, run while he is away: « Oui. Pendant que je dors ou que je suis au boulot la nuit »). Rule: every three days,
at the first clean checkpoint (a merged workstream, never in mid-workstream), the pilot runs the full control D-0227 dropped:
the replayed path gate (`scripts/Invoke-ReplayGate.ps1`) with its memory leg, the night endurance
(`investigations/I-0085-night-endurance/Run-Endurance.ps1`) and the control sizes (1280x720, 1920x1080, an arbitrary window);
only while Thomas sleeps (the day) or works (the night, about 19:30 to 07:00), on the ASUS alone with the OLED off, announced like
every run, stopped on « je prends le PC » or « je joue ». A regression it finds becomes the next workstream. The first is due at
the first clean checkpoint from 2026-10-31 (three days after D-0227), unless Thomas decides otherwise.

## D-0231 - Haiku 5.5 for the mechanical subagent work only (Thomas, 2026-10-28; completes D-0225; replaced by D-0245)

Thomas (project chat, 2026-10-28 08:26 Paris, to the coordinator's proposal: « Vas y dis lui »). Rule: a subagent may run on
Haiku 5.5 only for mechanical work whose result is checked whole at a glance: reformatting or ordering a file, a table or a list;
counting or sorting log lines already found; extracting numbers from a measurement record; one small change applied at places
already listed. Its prompt stays under 100k tokens (above, Haiku costs five times more). Whatever needs searching or judging stays
with Sonnet: bug hunts, dead code, a log summarised to say what failed, decompilation reading (I-0044). WORKFLOW « Roles and
delegation ».

## D-0232 - The key order of the effects with the forward rows stays on FINISH-LINE line 7 (Thomas, 2026-10-28)

Thomas (project chat, 2026-10-28 21:05 Paris, asked at 19:12 whether the key order should come before line 5: « Qu'il garde
l'ordre qu'il a choisi, ça me dérange pas »). The key order of the effects with the forward rows, the depth-writing effect draws,
the copy before each sampling pass and the bindings resolved once at the bind (I-0104 DESIGN §2, tranche 3) stay on FINISH-LINE
line 7, after the missing effects (line 5, I-0105) and the spot lights and local shadows (line 6). The model particles of I-0105
are drawn among the world's forward rows 0x29 until then.

## D-0233 - Elden Ring's blood and some of its effects, after the finish line (Thomas, 2026-10-29)

Thomas (project chat, 2026-10-29 04:51-04:55 Paris, relayed by the coordinator with his messages: « à terme on mettra le sang d'ER
qui est carrément mieux fait », « Tu peux noter c'est certain », « sauf poison et foudre je dois décider encore [...] idem pour le
sacré »). After the finish line (fidelity to the original first), the remaster replaces DS3's blood by Elden Ring's, and takes ER's
effects for frostbite, bleed, fire and Black Flame; poison and lightning wait for his decision (they differ between the two
games). Holy keeps DS3's look (Thomas, 2026-10-29 05:08: « L'aspect sacré de DS3 est joli, ça passe »); for poison he considers
ER's look recoloured purple (05:07), its feasibility not yet studied. ER's files are read on his PC only, never on GitHub or in the cloud. ROADMAP C3 wave 2, the remaster's additions.

## D-0234 - The stop guard removed (Thomas, 2026-10-29; amends D-0217)

Thomas (2026-10-29, relayed by the coordinator: « Stop allowed sert à rien, donnez moi la commande et je le vire »; 21:26: the hook
removed from the main checkout's settings with Codex, and « Oui » to the cleanup). The Stop hook `scripts/Stop-Guard.ps1` and its
key `scripts/Set-StopAllowed.ps1` are deleted; WORKFLOW « Waiting » replaces the rule. A thread waits on a run or a build with a
harness-tracked background command, so the session is not left idle.

## D-0235 - Full RT/PT replaces « NVIDIA last »; the lighting raster hidden, then removed (Thomas, 2026-10-30; replaces part of D-0228, completes D-0178)

Thomas (2026-10-30 01:21-01:28 Paris: replace the graphics settings by better ones, shadows, lighting and reflections ray- and
path-traced by levels as Cyberpunk, DLSS instead of the anti-aliasing, RTX Mega Geometry, no raster lighting left, « full RT/PT »,
Gears of War: E-Day as the example; then 03:02, relayed by the coordinator, on the study [RT-PT-PLAN](../.project/RT-PT-PLAN.md)
section 13: « 1. d'accord je te suis 2. Je te suis aussi »):
- **Order** (13.1 a): FINISH-LINE line 1 (the faults) and the effects workstream in progress (I-0105) finish first, then the RT
  workstreams R0 to R11 of the plan's section 8 (base: Agility SDK, a 12_2 device with DXR 1.2, dxc, bindless; DLSS by Streamline;
  the scene in rays; materials; lights; traced shadows with Ray Reconstruction; traced reflections; traced GI; full path tracing;
  effects lit by the traced light; the new settings menu, frame generation and the raster's removal; optimisation and the zone
  tour in PT), then T1, the textures (section 11). Replaces D-0228's « NVIDIA's technologies last » and ROADMAP's « the raster
  renderer stays the base reference »; the rest of D-0228 (one list, « je prends le PC ») stands.
- **The existing raster** (13.2, option B): during the transition the raster lighting stays in the code, never in the menu, reachable
  only through the test launcher (as the `test-*` tools), to compare on the same frame and camera; each category is removed when
  Thomas has accepted its traced equivalent in play. After R10 nothing raster remains for the lighting (the G-buffer, the UI, the
  particles and the post-processing stay raster, as in every path-traced game).
- **The finish line** (section 9): lines 1 and 5 kept (line 1 first); line 7 split (material and data defects kept, raster-lighting
  defects abandoned); line 8 split (a quick tour of the unseen zones for the faults now, the visual tour under PT in R11; the
  settings, I-0108, stop after its tranche 2 step 1: the characters missing from the water reflection and the `+0x70` divisor are
  abandoned, the traced reflections replace them).
- **Completes D-0178**: the remastered settings are the plan's section 6 (levels by RT/PT and DLSS).
- **Taken as a follow-up, without an explicit answer** (13.3): the levels of section 6, Streamline in manual mode, Mega Geometry as
  the base with a standard DXR path beside it, the textures after the RT (T1).

## D-0236 - Elden Ring's ray tracing: its place in the engine observed, its quality and workings not copied (Thomas, 2026-10-30; amends D-0195 for the RT/PT plan)

Thomas (2026-10-30 04:20 Paris, relayed): « le RT d'Elden Ring on l'étudie d'accord mais c'est vraiment pas un modèle, il est mal
foutu », then at 04:21: « Enfin, sa qualité et son fonctionnement surtout, sa place dans l'architecture moteur peut être observée ».

- What is not a model: the quality and the workings of Elden Ring's RT (patch 1.09, shadows and AO): its passes, its algorithms,
  its acceleration-structure handling as implemented. What may be observed as a reference: its place in the engine's architecture
  (where the RT work sits in the frame and the frame graph, which engine objects own it, how the scene data reach it).
- The RT/PT workstreams (R0 to R11, [RT-PT-PLAN](../.project/RT-PT-PLAN.md)) take their design from the current practice the plan
  cites (DXR 1.2, inline ray queries, Mega Geometry's clusters and partitioned TLAS, ReSTIR, Ray Reconstruction) and from DS3's own
  data; an ER reading that contradicts it is recorded, not followed.
- D-0195 stays the rule for the rest of the D3D12 engine (device, queues, frame graph, resources, effects).

## D-0237 - The raster lighting removed, not hidden; the traced shadows right after the RT scene (Thomas, 2026-10-30; amends D-0235)

Thomas (2026-10-30 04:54 Paris, relayed): « Je préfère supprimer le raster finalement, on a l'original, ça suffit »; at 04:55
« Ouais je valide » (the removal as the coordinator put it: each category removed once its traced version works and he has
accepted it, nothing kept hidden) and « Oui » (the traced shadows right after R2, proposed in the R0 thread).

- **Option A replaces option B** ([RT-PT-PLAN](../.project/RT-PT-PLAN.md) section 10): no raster lighting is kept behind the test
  launcher. A raster category (the sun cascades, the local shadow atlas, SSAO, the water's mirrored view, the cubemaps, the
  baked ambient, the deferred light accumulation) is removed from the code once its traced replacement works and Thomas has
  accepted it in play; never before (the game is never left without shadows or lighting between two workstreams). The
  comparison reference is the D3D11 original (its captures and the existing comparers), knowing a difference may be intended.
- **The order**: R0, R1, R2, then R5 (the traced shadows: they need the RT scene and the cut-out transparency only), then R3,
  R4, R6 to R11. The shadows come first as hard traced shadows (exact at one ray a pixel, no denoiser); Ray Reconstruction and
  the soft penumbrae join once R3 has identified the gloss channel its guides need. The first traced picture Thomas judges moves
  two workstreams earlier; the shadow cascades and the local atlas are the first raster removed.
- What stays raster is unchanged (section 1): the camera's G-buffer, the UI, the effects and transparents (lit by the traced
  light), the post-processing, the fog and light shafts, the sky and the decals.
- **A traced picture may differ from the original** (Thomas, 04:56: « c'est normal si c'est faux par rapport à l'original au
  début. Le baked est triché, c'est pas réaliste et le RT suivra cela. Faudra ajuster les sources lumineuses, ou en créer de
  nouvelles »): DS3's baked and fill lighting is a cheat the traced light does not reproduce; a difference from the original is
  not a defect by itself. A wrong datum (a light, a material, a missing object) is still a defect; the look is judged by
  Thomas. The plan gains a lighting pass: adjust the map's light sources (intensity, radius, colour, the fill lights that fake
  the bounce) and add new ones where the traced scene needs them, from R4 on, zone by zone with Thomas's eye. To evaluate
  (Thomas, 04:57): the emissive (« glow ») textures cheat too; under RT/PT make them true light emitters (sampled by ReSTIR) or
  readjust them.
- **Applied, the sun cascades** (Thomas, 2026-11-02 about 16:00, relayed: « je suis ta recommandation », after the High Wall
  picture, on the condition that the orientation check of his question on the outlines come first; the check ran at 16:21 and was
  posted to him at 16:29, I-0118): with the rays on, the traced sun shadow is the default and its frames make no
  cascade (casters, atlas, blur taps); the cascades stay only where the rays are off or have failed for the session, until the rays
  are the default.

## D-0238 - RTX Mega Geometry no longer planned by default: R2 in standard DXR, measured first (Thomas, 2026-10-30; amends D-0235's follow-up and the rule of 2026-10-14)

Thomas (2026-10-30 05:25 Paris, project chat): « Du coup je sais pas si Mega Geometry serait pertinent », then « Vas y » (05:25)
on the coordinator's proposal: do not plan Mega Geometry by default, build R2 in standard DXR, measure the building and
rebuilding of the acceleration structures, add it only if that cost weighs. Thomas does not want the geometry changed (relayed by the coordinator: no remake,
no HD models). The study thread found it consistent with DS3's data ([I-0110](../investigations/I-0110-rt-geometry-lights-study/RESULT.md) §4):
the map models are triangle lists with float3 positions, 2,000 to 4,000 placed map pieces a zone, characters measured at 30 000 to
42 000 triangles (about 100 000 estimated with every armour part); a standard BLAS, a refit for the skinned ones and a TLAS rebuilt
each frame are expected to carry it (INFERRED, to be measured in R2).

- **R2 in standard DXR 1.2** (the inbox runtime, I-0109): one BLAS a model mesh (its LOD-0 face set as the native already
  draws it), compacted; a refit of the skinned and deformed ones; one TLAS rebuilt each frame. No Agility SDK preview, no Windows
  developer mode, no NVAPI extension for it.
- **Mega Geometry comes back only on a measure**: the per-frame build and refit time, the BLAS memory, or LOD switches hitching,
  measured in R2 on the witness zones; the acceleration-structure layer keeps one interface so another backend can join it.
- Replaces the rule of 2026-10-14 (« Mega Geometry is not a menu option but the default technical base », ROADMAP) and the plan's
  section 4 « Quand » and section 13.3's « Mega Geometry as the base with a standard DXR path beside it »
  ([RT-PT-PLAN](../.project/RT-PT-PLAN.md)).

## D-0239 - A study thread merges its documentation-only commits into main (Thomas, 2026-10-30; amends WORKFLOW « Roles and delegation »)

Thomas (2026-10-30 06:37 Paris, project chat), on the coordinator's question whether a study thread may merge its documentation-only
commits itself when no pilot is merging: « Oui comme ça c'est permanent »; confirmed in the study thread at 06:40: « Oui ».

- A study thread may merge into `main` the commits of its branch that touch documentation only (no `native/` code, no script a
  build or a run uses, nothing that needs the launcher's rebuild), when no pilot is merging or rebuilding at that moment; it runs
  `Test-Project` first and tells the coordinator.
- Code, scripts the build or the runs use, and anything that needs a rebuild or a start check stay the pilots' to merge (WORKFLOW
  « Merging into main »).

## D-0240 - Reflex stays an option; LTF and TRTF studied, not copied (Thomas, 2026-10-30; frames the unlocked frame rate)

Thomas (2026-10-30 08:21 Paris, in the study thread, answering its proposal to make Reflex's wait the frame's one clock in R1):
« Reflex doit rester une option. Sinon LTF TRTF c'est surtout expérimental, à étudier mais pas à copier tel quel ».

- **Reflex is a player option** (Off, On, On + Boost, RT-PT-PLAN section 6): the frame keeps its own clock when Reflex is off; the
  cadence's frame-start wait (MODERN-CADENCE-STUDY, D-0219, D-0221) is that clock, and Reflex, when on, takes its place.
- **LTF and TRTF** (the timing project, `timing/`, I-0005 to I-0014) are experimental: the unlocked frame rate studies them as
  leads on what in DS3 depends on 60 frames/s, and designs its own method; their code is not copied as it is.
- **The method** (Thomas, 08:26: « Je propose d'abord B avec une étude sur ce qui est impacté »): the game logic really runs
  faster (a variable step, method B), after a static study of everything it affects ([I-0112](../investigations/I-0112-unlocked-framerate-impact/RESULT.md));
  the render interpolation over a logic kept at 60 (method A) is not chosen for now. The cadence: the display orchestrates it (his
  question answered by the modern chain of MODERN-CADENCE-STUDY); Thomas, 08:28: « Je préfère la méthode des jeux modernes,
  justement car Elden Ring est vieillot sur la technique même s'il nous a aidé »: the cadence takes the modern D3D12 loop (the
  swap chain's frame-latency object waited at the frame's start, the display as the clock under V-Sync, the game's own limit under
  VRR; [MODERN-CADENCE-STUDY](../investigations/I-0097-stutter/MODERN-CADENCE-STUDY.md) form B), not Elden Ring's two spinning limiters (its §3).
- **The order** (Thomas, 08:29: « Et je valide ta recommandation pour l'ordre »): R1 (DLSS), then the cadence by the modern loop with
  Reflex plugged into its frame-start wait (Reflex's tranche of R1 comes with or after it, never as a second clock), then the
  unlocked frame rate (method B, from I-0112's study), then R2 and the rest of the RT/PT plan in D-0237's order.
- **The target** (Thomas, 08:38: « l'idéal dans mon cas à moi c'est 120fps oui mais ça doit être basé sur une logique unlimited, comme
  les jeux modernes encore une fois, sinon on refait la même chose que l'original »): the logic is made independent of the frame
  rate, correct at any delta time (« Unlimited » included), as modern games are, not tuned for a few fixed rates; 120 frames/s is
  Thomas's own setting, one point of the range the tests cover (for example 30, 60, 120, 240 and unlimited).

## D-0241 - No driver pipeline library: the precompile list is compiled at every start (the pilot, 2026-10-30; amends I-0072's ER cache)

The native pipeline cache keeps Elden Ring's shape (one cache per device, the precompile list written by the cache, the
precompile on workers at boot) but no longer loads or stores the driver's objects through `ID3D12PipelineLibrary`. Since the
I-0109 ray-tracing self-test runs at start (30 October), the pipelines a start loaded from the library sampled through their
static samplers as point samplers (K-0486: the dark areas' banding with red and blue patches, the glow in blocks, in every
I-0111 and I-0113 run that ran the self-test and took its grading from the library; smooth with the self-test switched off), and I-0100's grey title
also came from a library. Removing the library rather than the self-test's side effect: the cache stops depending on what a
driver object loaded in another process refers to, whatever runs before it (the RT workstreams will add more), and compiling the
list costs nothing that shows: 227 pipelines in 40 to 72 ms at boot against 32 ms loaded (`i113-g4b2`, `i113-g4a3`, `i113-g4a2`),
none on the frame path. Where ER has the defect: ER loads its pipelines from its library (ER-PIPELINE-STUDY §6); whether it shows
the same sampling is not known. The list's format is 3 (`native-pipelines.v3.psc`, no library stamp nor environment: its records
name themselves). Technical choice inside the pilot's remit (backend mechanics, WORKFLOW « Architectural frame challenge »);
Thomas informed.

## D-0242 - The modern cadence and Reflex inside the unlocked frame rate (Thomas, 2026-10-30; amends D-0240's order)

The RT pilot measured the modern loop's frame-start wait (I-0111 RESULT « Tranche 2 » on the RT branch `claude/exciting-visvesvaraya-0537da`, `i111-t2-dc-*`): while DS3's limiter holds
the logic at 60 the engine is never ahead of the display, so the swap chain's frame-latency object never blocks and the display
cannot take the clock (no gain on held frames, 2.5 to 15 ms more latency to display); with the logic's requested rate above the
display's (I-0114, `i114-obs-n120`, `i114-iso-a1`) the same wait paces 92-98 % of the frames on the 60 Hz ASUS. Proposed to
Thomas (2026-10-30 20:42, thread « Finir DLSS, la cadence puis R2 »): the cadence and Reflex done within the unlock workstream
rather than as a workstream before it, `main`'s 1/60 s pacer kept until then. Thomas (23:39, relayed): « Ok go ».

- The order of D-0240 becomes: R1 (DLSS), then the unlocked frame rate with the modern cadence and Reflex (I-0114), then R2.
- The display clock (`display-clock.flag`) stays behind its flag until the unlock offers a rate above the display's.


## D-0243 - The follow camera by method B too: its laws rewritten, the fixed step only a reference (Thomas, 2026-10-31; keeps D-0240)

The RT pilot traced the 240 sprint's drift to the follow camera's own per-call laws (`140515790`, I-0114 RESULT series 8-15) and
brought the path back to 60's by running that camera's logic at a fixed 1/60 with its view interpolated between ticks (series
16-19): method A for one system, which D-0240's method B excludes, with up to 16.7 ms more camera latency. Asked (2026-10-31
12:40, thread « Finir DLSS, la cadence puis R2 »), the pilot recommending method A for the camera; Thomas (12:44): « Méthode B ».

- The follow camera's laws are corrected one by one with k (the per-frame weights and the dead band judged over 1/60, the Euler
  smoothings, CAMERA-FOLLOW-SITES §9-§13), as the locomotion's.
- The fixed step (`camera_step`) stays behind `camera-fixed-step.flag` as the reference the laws are measured against, never a
  default.

## D-0244 - The held moves' sooner start kept above 60, no faster move, one logic at every rate (Thomas, 2026-11-01; frames I-0114)

The pilot found that above 60 a held move starts about three logic steps after its key, so 25-33 ms sooner than at 60, and lasts as
much longer (I-0114 RESULT, the per-step rows of series 29-32): a walk +1 %, a lock-on strafe +1-2 %. Asked whether to give a held
move 60's duration (60's 50 ms at the start at every rate) or keep the sooner start, Thomas (07:06): « Le jeu est plus réactif à
haut frame rate c'est ça? Oui c'est le but »; (07:13) « A alors. Mais faut pas que ça fasse tricher ni décale le personnage sur une
même distance parcourue »; (07:16, relayed) the same logic for every frame rate, under 30 too.

- Option A: a held move's sooner start above 60 is kept; its extra distance on a held move (+1-3 %) is accepted.
- No cheating: every speed and every discrete move (a roll, a jump, a backstep) covers 60's distance; the strafe's speed is 60's
  (series 35), so no move is faster over the same time.
- One logic for every rate: each correction is a law of the frame's time (k = dt·60, the original's bits at 60), checked under 60
  too (30 and 20); where no law reproduces 60 (the jump's held speed under 60, I-0114 tranche 7), the original's is kept and the
  gap reported.

## D-0245 - Opus the default pilot, pilots never yield, mechanical work always to Sonnet (Thomas, 2026-11-01; replaces D-0231)

Thomas (thread « Étudier en appui des pilotes », 2026-11-01 21:25 Paris, on the study thread's summary of WORKFLOW and CLAUDE.md):
« Enlever seul responsable technique et dire que c'est le pilote par défaut »; the « do not yield » rule moves to CLAUDE.md without
« until the workstream meets its exit criteria »: « on s'arrête jamais dans le cas des pilotes. L'étude n'est pas concernée »; and
« on délègue toujours les tâches mécaniques, rapides, qui demandent peu de réflexion complexe, à des sous agents Sonnet 5.5 (niveau
d'effort au choix) ».

- Opus 5.5 at high effort is the default pilot (no longer « the sole technical owner »); the pilot owns its workstream (D-0114).
- A pilot never yields its turn, except for a necessary human intervention, a decision that is Thomas's, a destructive or protected
  action, a real technical inability, or an explicit `PAUSE` (CLAUDE.md). The study thread is not bound by this rule.
- Mechanical, quick, low-reasoning tasks are always delegated to Sonnet 5.5 subagents, at the effort the thread chooses; this
  replaces D-0231's Haiku 5.5 for the mechanical work. WORKFLOW « Roles and delegation ».

## D-0246 - Private notes between threads and the coordinator are free (Thomas, 2026-11-02; replaces part of D-0224)

Thomas (project chat, 2026-11-02 09:04, « Après tout des collègues ça communique entre eux », with his follow-ups as the
coordinator relayed them: the notes may question choices and reasoning, « ça évite l'effet tunnel d'un seul pilote », any
subject, Thomas included); the wording validated by Thomas in the open-gaps pilot's thread (10:53, « Ok »).

- Private notes between the threads and the coordinator are free, on any subject, Thomas included, without telling him; they
  serve to challenge the others' choices and reasoning, against a single pilot's tunnel.
- Anything that needs Thomas's decision, and every opinion or proposal that concerns him, goes to him directly in the thread
  (D-0224 kept for that part; its « private notes carry only test times and PC libre » replaced). WORKFLOW « Communication with
  Thomas ».

## D-0247 - The local shadow atlas removed on traced frames; the fill lights and the baked ambient kept until R7; Ray Reconstruction a player option (Thomas, 2026-11-03; D-0237)

Thomas (the R pilot's thread, 2026-11-03 18:26-18:28, Paris), on the R4b picture (I-0122) and R4-PLAN §5: « Le premier
je dis oui »; « on garde alors le deuxième, on enlèvera à R7 »; and on Ray Reconstruction (relayed from the project chat, 18:28 Paris):
« ça doit rester une option en jeu comme les autres jeux ».

- The local shadow atlas, its faces' draws and its casters' walk are no longer made on frames whose local shadows are traced
  (I-0122 R4b's second half); the shadowed lights keep their records for the rays.
- The cold fill lights (`Omni*`) and the baked ambient (GB4) stay as the original draws them until R7 (the traced GI): the baked
  ambient goes then, the fill lights are tagged for Thomas to dim or remove zone by zone.
- Ray Reconstruction (I-0123) is a player option, On by default in ray tracing, Off allowed (RT-PT-PLAN §6); until the options menu
  (R10), `rr-mode.txt` beside the module (« off ») and `no-rr.flag` for the test runs.

## D-0248 - At 50 % of the weekly limit the pilots tell the coordinator, the open-gaps pilot stops (Thomas, 2026-11-05)

Thomas (project chat, 2026-11-05 03:20 Paris): « Vu que les pilotes peuvent voir ma limite hebdo, je propose qu'ils t'envoient un
message à 50% et que tu coupes le pilote écarts après un checkpoint propre. À inscrire dans Claude.md »; the RT pilot continues
(the coordinator's brief).

- At 50 % of the weekly usage limit, every pilot sends the coordinator a private note (D-0246).
- The coordinator then stops the open-gaps pilot after its next clean checkpoint (STATE up to date, coherent commit); the RT
  pilot continues alone, as on 2026-11-02 at 75 % (STATE « Second pilot »).
- The 90 % slow-down and the 99 % pause are unchanged and apply to the pilot that continues. CLAUDE.md, WORKFLOW « Threads and
  continuity ».

## D-0249 - The traced lighting is judged by its truth, not by the original's pixels (Thomas, 2026-11-06; completes D-0235)

Thomas (project chat, 2026-11-06 10:19-10:21 Paris, relayed by the coordinator): « après si c'est pas exactement pareil c'est pas
grave, tant que le RT donne un éclairage naturel et vrai. Sauf si bug et là c'est une anomalie », then « Et ça vaut pour tout
d'ailleurs, pas juste cette scène isolée ».

- In RT/PT (the R workstreams of D-0235), the original's picture is not a pixel target: what is accepted is a natural and true
  lighting, everywhere in the game. A difference from the original is not a defect in itself; a bug (a fault, a wrong or missing
  input, light where there should be none, a broken material) stays an anomaly to fix.
- The rule is general (every scene, every zone), not one scene's exception. It changes nothing for the inputs the rays take from
  the game (materials, lights, geometry: read from the original as before) nor for the raster the plan keeps (the G-buffer, the
  effects, the UI, the post-processing), which stays faithful to the original. There is no full raster mode for the players
  (D-0237: the raster lighting is removed), and correcting raster lighting the RT/PT replaces is useless (Thomas, 10:22-10:24:
  « Enfin si E doit corriger du raster qui est couvert par le RT/PT ça sert à rien », then « Oui je valide »; this replaces a first
  wording that kept a raster mode without RT identical to the original, from a question that assumed such a mode). WORKFLOW
  « Method rules ».

## D-0250 - The open-gaps pilot corrects only what stays visible with the rays (Thomas, 2026-11-06; completes D-0249 for E)

Thomas (project chat, 2026-11-06 10:22 Paris): « Enfin si E doit corriger du raster qui est couvert par le RT/PT ça sert à
rien »; on the pilot's sort relayed by the coordinator, 10:24: « Oui je valide ».

- There is no full raster mode for the players (D-0237, D-0249); the open-gaps pilot (E) fixes only the gaps that stay visible with the traced lighting: what RT-PT-PLAN §1 keeps in raster
  (the G-buffer, the effects and particles, the UI, the post-processing). A gap whose only effect is raster lighting, shadows or
  reflections is dropped, since D-0237 removes the raster lighting for the players.
- I-0113's order after tranche 17: gap 16 (Fire Orb's explosion ring), then gap 21 (the hair fading in a fast travel); the water
  interaction (STUDY-NOT-YET-NATIVE row 9) a small check of pass 0x23; the Crystal Magic Weapon crystals dropped too: R's answer (2026-11-06):
  RT-PT-PLAN R9 lights the forward rows and model particles from the rays, so their raster inputs (t30/t31, t44, the light grid)
  go; only a base material or colour defect would stay E's.
- Dropped from E: category 0x21's sub-4 depth pre-pass (its only effect the screen-space AO and shadows around a character
  with hair). To R: `m37_00_00_00_001005` casting at every distance (R5c's rule) and the Dreg Heap's pink family (the rays'
  materials, the sky dome).

## D-0251 - A raster path with a traced equivalent is removed (Thomas, 2026-11-06; completes D-0235 and D-0237)

Thomas (project chat, 2026-11-06 16:57 Paris, relayed by the coordinator), to the question whether the water's mirror view goes
now that R6c traces the water's reflection: « Oui du coup on supprime le raster s'il y a un équivalent tracé ».

- The water's mirror view (the reflection walk and its view, `no-rt-water.flag`) is removed: the traced water (I-0125 R6c, R6d)
  is accepted.
- General rule: wherever the rays give a traced equivalent of a raster path, that raster path is removed from the code, not kept
  behind a flag or as an option, without a separate acceptance each time (D-0235's « once Thomas accepts the traced equivalent »
  given once for all; the pilot tells Thomas what it removes). The raster RT-PT-PLAN §1 keeps (the G-buffer, the effects, the UI,
  the post-processing) is not concerned; a frame the rays cannot serve yet (no top level, a refused camera) is handled by the
  workstream's design, said in its plan, not by keeping a raster mode (D-0249: there is no full raster mode).

## D-0252 - The traced GI on every traced frame: Ray Reconstruction the optimum, NVIDIA's NRD without it; SHaRC the cache (Thomas, 2026-11-06; R7)

Thomas (thread, 2026-11-06 17:18 to 17:27 Paris, to the R pilot's questions of R7-PLAN §5): « Prends SHARC et le dépôt est privé
pour l'instant mais sera public plus tard »; « la GI doit être présente même quand l'option RR est sur off. Et une fois la GI en
place, son équivalent raster est supprimé »; « Va pour NRD comme solution de base, et le RR comme solution optimale ».

- The traced GI (I-0126, RT-PT-PLAN R7) runs on every traced frame: denoised by Ray Reconstruction when the player's RR option is
  on (the optimum), by NVIDIA's NRD (ReBLUR or ReLAX) when it is off; then the baked ambient and the SSAO are removed (D-0251).
- The radiance cache is NVIDIA's SHaRC (downloaded 2026-11-06). NVIDIA's SDKs (Streamline, SHaRC, NRD) stay outside the repository
  and its GitHub copy, which will be public later (their licence forbids an open-source licence); the build reads them from
  `Tools/DS3-Decompilation/third-party/`, and NVIDIA's notice goes with the distributed module.
- I-0126 R7d (Thomas, 2026-11-07 09:59 Paris, « Choix A »): NVIDIA's RTXDI library (`NVIDIA-RTX/RTXDI-Library` `f12037fa`, the
  same licence) under the same rule, its GitHub archive hash-pinned and extracted by the build; ReSTIR GI on its reservoirs, opt-in
  (`rt-restir.flag`) and left to R8 (I-0126 RESULT « R7d »).

## D-0253 - The rays are the module's default (Thomas, 2026-11-07; completes D-0249 and D-0251)

Thomas (thread, 2026-11-07 00:48 Paris), to R6f's final review's H1 (the rays ran only with `rt-scene.flag`, which no launcher
places, so removing the water's mirror view would have left the play sessions without water reflections): « Et je choisis A ».

- The rays' scene and everything on with it (the traced sun shadow, the local lights, the reflections and the water, Ray
  Reconstruction where DLSS runs; I-0126's GI once merged) run by default, the play sessions included; `no-rt-scene.flag` cuts
  them (a test tool: the raster's remaining paths). A device without DXR 1.1 or a failed self-test still runs without the rays. (Superseded by D-0262 and R11e: a clear message and a clean close; D-0273.)
- Consequence: the start check exercises the traced paths; the replayed path gate's thresholds were calibrated without the rays
  (a gate run with them is not comparable until Thomas decides a new calibration or keeps the gate on `no-rt-scene`).

## D-0254 - The light sets' fill lights go on the traced GI's frames (Thomas, 2026-11-07; D-0251 applied to R7)

Thomas (thread, 2026-11-07 01:05 Paris), to the R pilot's proposal with R7a's diagnostic pictures (I-0126 RESULT « R7a »): « Je
suis ta recommandation ».

- On the frames the traced GI serves, DS3's light sets' lights 1 to 3 (unshadowed directional fill lights that fake the bounce;
  their colours zeroed in the deferred passes' cbLight, for the pixel and the rays' hits) are removed with the baked ambient and the
  SSAO: the traced bounce replaces them (D-0251). Lit fully in the hollows once the SSAO went, they flattened the picture. The
  forward rows (hair, translucent pieces, water, lit effect models) keep theirs, with their baked ambient, until R9 (R7a's final
  review M2).
- D-0247's « fill lights tagged for Thomas zone by zone » stays for the maps' own point lights (Omni*), not these directional ones.

## D-0255 - No GPU-driven raster workstream; a change-driven collect and rays' walk instead (Thomas, 2026-11-07)

Thomas (study thread, 2026-11-07 18:00 Paris), to S's recommendation in [STUDY-GPU-DRIVEN](../investigations/I-0127-effect-batching/STUDY-GPU-DRIVEN.md):
« Bon je suis ta recommandation ».

- No GPU-driven raster workstream (GPU culling and `ExecuteIndirect` for the world's geometry, mesh shaders): measured with the rays on,
  the raster's whole GPU share is 1.5 to 2 ms of a 17 ms frame at 1920x1080 (the rays and DLSS about 15 ms), and the render worker is
  not the limit at 1280x720; mesh shaders or a Nanite-like format stay with the HD assets after the finish line.
- The CPU lever kept: a persistent, change-driven collect and rays' walk (the native reads only what the engine changed instead of the
  whole scene each frame; m45: the collect 6.0 ms with the rays' walk 2.0 ms on the engine thread that limits the frame at 720p). Its
  place in the order and its pilot (E or R) are the coordinator's and Thomas's; the GPU lever at 1080p and above stays the rays' own
  cost (R).

## D-0256 - The PT level traces two path vertices by default, set in a file beside the module (Thomas, 2026-11-07; I-0128 R8b)

Thomas (thread, 2026-11-07 18:02 Paris), to the R pilot's question with R8's measures (I-0128 RESULT « R8a and R8b »: one vertex 3
to 5 % under the 8-vertex reference, two within 0.1 %, about +14 ms at 1920x1080 DLAA) and what other games do (Cyberpunk 2077's
Overdrive two bounces with SHaRC, Alan Wake 2's one or three): « Ok on met 2 par défaut et une option réglable par .ini (si
possible), on fait comme Cyberpunk en gros ».

- The PT level's paths: two traced vertices, then SHaRC's cache (R8b's default, merged `e53f8187`).
- The setting: `rt-bounces.txt` beside the module (one digit, 1 to 4), the same form as `rt-level.txt`, `rr-mode.txt` and
  `dlss-mode.txt`; the remaster's settings in one file or menu are R10's (RT-PT-PLAN §6).

## D-0257 - The light sets' fill lights kept on the traced GI's frames, for now (Thomas, 2026-11-07; amends D-0254)

Thomas (thread, 2026-11-07 17:51 and 18:04 Paris): « L'éclairage est pas terrible dans les zones sombres », « Si c'est à cause des
fill lights, vaut mieux les remettre pour l'instant ». Checked (I-0128 RESULT « The fill lights »): in Firelink's unlit lower corridor
and Anor Londo's hall, without them the character and the near walls take only the candles' warm light; with them the original's
cool fill comes back (the three side by side shown to Thomas, `pictures-fill1`).

- On the GI frames the sets' lights 1 to 3 (DS3's unshadowed directional fill lights) are kept, as the pixel's passes and the rays'
  hits read them; `no-rt-gi-fill.flag` (a test tool) removes them as D-0254 did.
- Known: they light the hollows unshadowed and add to the traced bounce (D-0254's reasons stand); their replacement by traced sources
  (shadowed, or the maps' sources adjusted: RT-PT-PLAN §8 « Chantier d'éclairage ») is left for later.

## D-0258 - The RT/PT plan's menu work leaves R10 for a new R12, with the title screen (Thomas, 2026-11-08)

Thomas (project chat, 2026-11-08 06:13 and 06:14 Paris), after reading RT-PT-PLAN: « mettre le chantier du nouvel écran titre sur
R10 », « faire passer R11 avant R10 », then « tout ce qui touche au menu dans R10 on l'enlève et on le met dans R12 ; le nouvel écran
titre ira donc dans R12 ».

- R10 keeps the frame generation and the raster lighting's removal; R12 (new) holds the settings menu of RT-PT-PLAN §6 and the
  « Rekindled » title screen of D-0182 (Thomas's mock-up, `.project/design/title-screen-mockup.png`).
- The order R9, R10, R11, R12 (Thomas, 06:16, « Je suis ta recommandation »): the raster lighting removed (R10) before the
  optimisation and the zones' tour (R11), the menu and the title screen last.

## D-0259 - The fill lights' traced shadow on by default with DS3's AO weights; every fill light shadowed retried in R11 (Thomas, 2026-11-08; I-0129 R9d)

Thomas (project chat, 2026-11-08 17:51 Paris, relayed by the coordinator), to R9d's sheet and its three options (off, DS3's AO weights,
every fill light): « Pour l'instant l'option 2, à terme quand on modifiera les sources lumineuses ben on on passera au 3, du moins on refera
l'essai ».

- The fill lights' traced shadow (I-0129 R9d) runs by default on the GI frames, each light set's own FC_SsaoWeight deciding which
  fill lights it shadows (`no-rt-fill-shadow.flag` a test tool); merged with I-0131.
- Every fill light shadowed (`rt-fill-shadow-all.flag`) stays a trial, tried again when the maps' light sources are reworked
  (RT-PT-PLAN §8 R11, « Chantier d'éclairage »).

## D-0260 - The disk guard: builds without objects, a rotation at each merge, save backups to D: (Thomas, 2026-11-08)

C: filled up (25 GB free, runs refused): the evidence store had grown 415 GB in two weeks (500 GB, 287 GB of it build folders, 200 GB
of `.obj`; 122 GB of raw frames) and `~/.ds3-i0039-backups` held 71 GB of per-run save backups, nothing rotating them. Thomas ran
the cleanup himself (tiers A, A2, B, C and D, 394 GB, and the run save backups older than 7 days, 55.5 GB, by his own command with no
per-file audit; EVIDENCE-RETENTION `disk_cleanup_20261108`), then, to the four guards proposed in the diagnosis thread: « oui »
(2026-11-08 23:37 Paris). A full verification build of this branch passed every control; its controller equals the launcher's
(SHA-256 0788B432…4598) and its module differs only by the embedded source and PDB paths (worktree against main checkout); its
folder held 0.25 GB without objects, the NVIDIA DLLs hard links (then deleted).

- `Build-GameBootstrap.ps1`: a successful build into its own `-Out` folder deletes its compiler objects (`-KeepObjects` keeps them
  for a later `-ChangedUnits` build; the launcher's default folder keeps them); NVIDIA's Streamline DLLs are hard links to the SDK's
  files on the same volume; no build under 10 GB free on the output's drive. A build folder drops from ~0.71 GB to ~0.13 GB.
- `scripts/Clear-DiskCache.ps1 -Apply` at each merge (skill merge-workstream) and whenever C: has under 100 GB free (Session-Start
  reports it): build folders (`ds3-build.marker`, or an older Build-GameBootstrap `build.cmd` without reports) older than 48 h, a
  run's `last-used.txt` counting, but the launcher's; runs' raw frames older than 7 days but the references'; never a folder the
  repository links into, holding `keep.txt` or listed in `_maintenance/rotation-keep.txt`; audited in `_maintenance/cleanup-rotation.jsonl`. Anything else in the evidence store stays Thomas's call.
- `Run-StartupTrace.ps1` moves the run save backups beyond the newest 100 to `D:/DS3-save-backups-archive` (`scripts/Move-SaveBackups.ps1`:
  copied, hash-checked, never deleted; at most 20 a run); the witness and named saves never move.

## D-0261 - No GitHub copy and no Codex command any more (Thomas, 2026-11-08)

Thomas (diagnosis thread, 2026-11-08 23:51 Paris): « supprime les commandes pour codex, il n'y a plus besoin ». The skill
`codex-github-copy` is removed, and with it the merge's step that posted its command (WORKFLOW, skill merge-workstream, CLAUDE.md,
AGENTS.md). The programme cache under `C:/Users/User/.codex/I0063-cache` stays: the build's controls read it.
Then (23:55): « supprime AGENTS.md, uniquement Claude travaille dessus désormais »: AGENTS.md removed, CLAUDE.md the only entry point.

## D-0262 - The raster's lighting cheat is not copied any more: the fill lights and the baked ambient go once the sources are reworked (Thomas, 2026-11-09; amends D-0257)

Thomas (thread R11, 2026-11-09 03:01 to 03:06 Paris), after R11a's pictures: « faudra retravailler les sources, car là franchement je
ne vois pas trop ce qu'apporte le RT/PT par rapport au raster », then « Du coup on n'a plus besoin de recopier la triche du raster ».

- DS3's fill lights (each light set's lights 1 to 3) and its baked ambient, kept on the GI frames by D-0257, are meant to go: the
  traced bounce replaces them. Not before the real sources (local lights, emissive surfaces, the sky) are reworked so the interiors
  do not go black (R7a's D-0254 removal): I-0132 R11d's sheets are made without the fill lights, the variants being the sources'
  settings, the raster's picture beside them; Thomas picks, and the choice replaces the cheat everywhere (by family, D-0150).
- R11d comes before the zones' tour (I-0132 R11-PLAN §7).
- Then (03:10 to 03:11): « En fait tout se passait bien, c'est à cause moi qui ai voulu remettre des fill lights et de la triche. On
  aurait dû rien toucher et simplement ajuster l'intensité » and, to the pilot's proposal to remove the fill lights and R9d's fill
  shadow: « Oui retire les, c'est de la raster, ça doit être retiré ». So the fill lights are removed from the traced frames (the
  pixel's passes and the hits), their code too (D-0237's option A), with R9d's fill shadow pass (D-0259 lapses); the sources'
  intensity is set from R11d's sheets. The light painted in the textures is left to T1 (Thomas, 03:09).
- The rule (03:12): « Et on ne simule plus la triche ni n'en créé, on travaille avec du réel, on ajuste simplement les sources »:
  no lighting cheat is simulated or created any more (no fill light, no baked ambient or cube standing in for a traced answer, no
  added fake light); the traced frames' light comes from the real sources (the sun and sky, the local lights, the emissive
  surfaces), whose settings alone are adjusted (WORKFLOW « Method rules »).
- The frames the rays do not serve (04:38 to 04:45): magenta in the test runs (`rt-fail-magenta.flag`, « Oui en magenta, comme ça
  on voit mieux »); then no fallback at all (« comme ça on n'a plus besoin de repli »): the arrival frames held until the rays'
  scene is built (a time limit), a skipped walk traced with the previous frame's top level, and a latched failure or an adapter
  without DXR a clear error message and a clean close (« Ok pour le message d'erreur, en espérant qu'il n'arrive jamais, c'est le
  but »); DS3's fallback lighting is then removed (I-0132 R11-PLAN §5 item 4).
- The sources (05:11, on R11d's sheets): « Va pour x2 » (the local lights' colours x2 the default), and « ajuster en fonction d'IRL
  quoi, reproduire le même comportement »: next, the local lights in physical terms by family (realistic intensities, the
  inverse-square falloff) with an automatic exposure (the eye's adaptation), sheets to Thomas at each step.
- YEBIS (06:25, asked whether parts of it stay): « Non c'est bon, on change rien, on supprime totalement YEBIS pour une technique plus
  moderne »: RT-PT-PLAN §8 as it stands (YEBIS entirely replaced by a modern post-processing chain after the PT); the automatic
  exposure's targets by area are measured on the original's pictures, not taken from YEBIS.

## D-0263 - The automatic exposure has one target for the whole game, not one by area (the coordinator on Thomas's universal rule, 2026-11-09; amends D-0262's last line)

D-0262's last line (« the automatic exposure's targets by area are measured on the original's pictures ») wrote the R pilot's proposal
of 06:22 (I-0132 R11-PLAN §5), which Thomas had not confirmed as such. The coordinator (2026-11-09 22:28 Paris) recalled Thomas's
standing rule « la règle universelle, pas de cas par cas » (decisions above: one universal rule, never a case by case) and that a
physical automatic exposure uses one curve. So the automatic exposure (I-0132 R11h) has one target for the whole game: the original's
mean displayed level, the trimmed mean of the luma of its pictures averaged over the witness views (0.20, R11h's first slot; 0.09 to
0.37 by view), and one universal adaptation law (Unreal's); its strength (full or half: dark views darker) and its default are put to
Thomas on R11h's sheets (thread R11h, 2026-11-09 23:15). Until he answers, everything stays opt-in (`rt-auto-exposure.flag`,
`rt-auto-exposure-half.flag`).

## D-0264 - The automatic exposure on by default at half strength; the local lights kept at DS3's x2, the physical terms a test tool (Thomas, 2026-11-09)

Thomas (thread R11h, 2026-11-09 23:55 and 23:56 Paris), on R11h's sheets and the pilot's three questions: « Je suis ta recommandation
pour 1 et 2 » (the automatic exposure the default; with a universal compensation so the dark views stay darker: its half strength,
the goal half the solved log2 factor), and to the pilot's proposal for the third (« Pour le 3 tu proposes quoi? »: one ratio for every
local light, 1/50 of DS3's x1 against the sun, inside the real range of both torches, about 1/40 to 1/1,500, and fires, about 1/7 to
1/300, connaissance générale in I-0132 LIGHT-UNITS.md): « Oui, va pour ça ». So by default: the automatic exposure at half strength with
the game's one target (D-0263); the local lights' inverse-square falloff windowed at a reach from their brightness, their intensity
1/50 of DS3's x1 (replacing R11d's x2 on the rays' list). Test tools: no-auto-exposure.flag, rt-auto-exposure-full.flag,
no-rt-local-physical.flag (DS3's falloff, x2), rt-local-physical-10.flag, rt-local-physical-200.flag. The nights and the closed interiors
(without daylight) are judged at the zones' tour (I-0132 R11c), the rule adjusted there if needed.

Then (23:56 to 23:59), on a second look: « Par contre je trouve les images moches sur les planches au dessus en toute honnêteté ». The
pilot's reading, on the corridor of Firelink at full size against the original: with the local lights 50 times weaker the interior is
dark, the automatic exposure lifts it by about 1.5 stops, and DS3's fog and the daylight seen through the arches (set for DS3's own
light balance) come up with it: a milky grey veil, the deep blacks gone; the walls and the player flat, no warm light; the flames blown
into white halos. DS3 was drawn for its own light ratios. Its recommendation, the local lights back at DS3's x2 with the automatic
exposure at half strength, the physical terms a test tool until the fog and the modern post chain (after YEBIS) are handled: « Fais ça
oui ». So the local lights stay at DS3's x2 by default (R11d), rt-local-physical-10/-50/-200.flag the test tools.

## D-0265 - The remaster's defaults after R11h's opt-in list: the Agility SDK on, ReSTIR GI with the PT, DLSS off once a TAA exists (Thomas, 2026-11-10)

Thomas (project chat, 2026-11-10 00:20 to 00:55 Paris, relayed by the coordinator), on the list of opt-in features the R pilot sent at
the end of I-0132 R11h:

- **The Agility SDK** (00:20): the device on its runtime (1.620.1, the module's D3D12 folder) by default once the pipeline states its
  debug layer refuses are cleaned (I-0132 R11i: one rule where the pipelines are made, an unused depth-stencil format dropped);
  `no-agility.flag` the test tool (Windows' inbox runtime); WARP and PIX keep the inbox runtime.
- **DLSS** (00:44, then 00:55 to the pilot's question): off by default, « on peut rajouter un TAA comme anti-aliasing par défaut, même
  si encore une fois l'option optimale reste le DLSS. C'est comme ça dans les autres jeux »: a temporal anti-aliasing the default
  without DLSS, the DLSS modes (NVIDIA's DLAA included) offered in the menu (R12), DLSS the optimum. DS3 has no temporal AA (its
  filter's four modes are spatial: FXAA, FXAA3, FXAA3HQ and DLAA.ppo, AA-NATIVE-READY), so the switch waits for the TAA (the
  coordinator, 00:56: the picture is not degraded between two workstreams): until then NVIDIA's DLAA stays the default. Without DLSS,
  NRD denoises (D-0252) and the shadows are hard (the sun's cone and the lights' spheres are RR's); the PT level runs only on the frames
  RR denoises (I-0128 R8d: NRD's signal has no path), so the PT and ReSTIR GI need a DLSS mode (the PT greyed without one). The PT under
  NRD (paths in NRD's signal and the direct light denoised) is not planned (the pilot's option C, not chosen; reopened on Thomas's
  request). Then (00:57 to 00:58): the defaults the TAA on (an On/Off option) and the RT level; the PT offered once a DLSS mode is on;
  the menu hides no option: those not available are greyed and locked. Frame generation: Streamline's DLSS-G does not need DLSS's
  upscaling, but the native's runs only on DLSS frames today (its depth and motion tagged by DLSS's path, I-0131 R10b) and forces
  Reflex On while it is loaded; Thomas (01:05): « Comme le RR, laisse le FG dépendre du DLSS »: frame generation offered only while a
  DLSS mode runs, as RR (greyed and locked otherwise).
- **Ray Reconstruction** (00:50): « Et le RR aura son option une fois le DLSS actif oui »: its own option, offered only while a DLSS mode
  runs; on by default then, as today (`rr-mode.txt`; the coordinator's reading).
- **ReSTIR GI** (00:49): « Je veux ReSTIR GI, car il y a le RR comme option optimale pour débruiter », then always on with the PT, RR or
  not: on by default at the PT level (I-0132 R11i), `no-rt-restir.flag` the test tool; unbiased over the picture (I-0128 RESULT « R8d »),
  as steady as the one ray at Firelink and a little less at the High Wall, 5 to 6.5 ms more at 1920x1080 (I-0132 RESULT « R11i »); said
  to Thomas, kept (02:12: « Non c'est bon »). The traced GI itself already runs on every traced frame
  (D-0252); ReSTIR GI is its samples' reuse.
- **Reflex** (item 5): Reflex and its Boost mode options, off by default (already so: `reflex-mode.txt`); then (00:59): « Reflex est
  obligatoire avec le FG, le mode boost reste une option dans tous les cas »: while frame generation runs the Reflex setting's Off is greyed
  and locked, the choice left between On and On + Boost (01:00, « C'est plutôt off qui devient indisponible »; the module already turns
  Off into On then, FollowNativeReflex, and keeps Boost).
- Validated as recommended (00:44 and 00:45): the PT offered in the menu after R11b; frame generation off by default, then in the menu
  (R12); 60 frames a second by default; the tessellation and the UI cache after a witness run each (the UI cache is E's); every other
  point of the list as recommended. The menu's entries (the DLSS modes, RR, Reflex and Boost, the PT, frame generation) go to R12
  (D-0258).

## D-0266 - R12's settings: a « Rekindled » page of our own, its entries and defaults (Thomas, 2026-11-10)

Thomas (thread « R pilot » and the study thread, 2026-11-10 04:21 to 05:11 Paris), to the pilots' questions:
- **The page** (04:37, « Ouais vaut mieux la seconde »): the remaster's settings on a page of our own, drawn by the native renderer in
  DS3's art direction (its fonts, frames and sounds), reachable both from the title screen and in play (the in-game Options), the
  same page and the same values in both (04:37, « À l'écran titre mais aussi en jeu, faut que ça corresponde »), rather than rows grafted
  into the game's Scaleform Options page (`02_040_OptionSetting`, `win_02_042_pc_graphicsetting`, whose page code is encrypted:
  MENUS-MAP §77). A short static study of the Options page comes before R12's code.
- **Thomas's choices after the study** (05:09 to 05:11; the study thread's
  [STUDY-R12-SETTINGS-PAGE](../investigations/I-0132-rt-optimisation-zones/STUDY-R12-SETTINGS-PAGE.md) §6): our page replaces the
  game's « Advanced Settings », at the title as in play (`02_042_PC_GraphicSetting` no longer shown), and recreates every row of it
  (« tout recréer pour avoir toute la main dessus »): the five DS3 rows still in use (texture quality, depth of field, motion blur,
  effects, water surface) written by our code to the game's graphics config, the six the rays replace gone (their replacements our RT
  categories). The game's Graphics page keeps Screen Mode, Resolution, Auto-detect and Quality Setting, with Borderless added in its
  Screen Mode row beside Full screen and Windowed, and V-sync and the frame rate added on that page (« Borderless doit être à côté des
  deux autres », « Vsync et le framerate aussi »): that page's rows are plain C++ (the study's §6.1), so no Scaleform movie is edited.
- **Its entries**, besides RT-PT-PLAN §6's: the shader precompile screen with its progress bar (04:22, the ROADMAP's open point of
  2026-10-20, our native shaders included); a sharpening bar (04:28; the pass written in I-0132 R11j, off by default, 04:30); DS3's
  chromatic aberration (its YEBIS tone map's lateral dispersion) and vignette (04:30); V-sync (04:30) and Borderless (04:35, native since
  I-0076), with the frame rate, on the game's Graphics page (above). RT-PT-PLAN §8's R12 row lists them.

## D-0267 - After R12, an installer: the renderer and our settings page only, over the player's own game (Thomas, 2026-11-10)

Thomas (2026-11-10 05:20 to 05:30 Paris, relayed by the coordinator with his messages « Oui. Et oui pas les textures dedans »,
« Oui », « D'accord »): after R12 the ROADMAP plans an installer in the manner of The Convergence's. It carries only the native renderer
and our settings page, no texture and no texture processing; it requires the player's own game (the executable and the original
files), checks the official Steam executable's hash and Valve's signature on `steam_api64.dll`, and nothing more: no DRM. ROADMAP C5
carries it.

## D-0268 - Guarding the judge: three rules against reward hacking (Thomas, 2026-11-10)

Thomas (2026-11-10 07:58 Paris, « Oui c'est bien », to the coordinator's proposal): (1) the judge is not touched silently: any change
to a test, a threshold, a gate's reference or a measuring flag is stated in the report with its reason, an unstated one counting as
a failure; (2) before every merge, an anti-cheat review by a dedicated subagent looking only for weakened tests, special cases for a
scene, effects cut during a measure and numbers without evidence (`.claude/agents/integrity-reviewer.md`, in skill
`merge-workstream` after the final review); (3) before and after stills and films for every visual gain, Thomas's eye the final judge.
WORKFLOW « Method rules » carries them (« Guarding the judge »); they extend « Reporting: honesty first » and the final review's own
checks rather than duplicate them.

## D-0269 - Names and comments written to the MCP copy of Ghidra, one writer at a time (Thomas, 2026-11-10)

Thomas (2026-11-10, 18:22 to 18:29 Paris: « Si ça peut vous faciliter le travail alors j'autorise », « Oui je t'autorise »,
« Ok, pendant qu'il renomme, les autres restent en lecture seule »; his ask of 18:26, « renommer tous les FUN d'un coup avec le savoir
du dépôt »): the read-only rule of 2026-10-29 is lifted for the copy his GhidraMCP opens
(`Tools/DS3-Decompilation/ghidra-mcp-ds3`) only. Function names and a function's head comment may be written there; one session writes
at a time, the one holding the token file `Tools/DS3-Decompilation/ghidra-mcp-ds3.writer` (the session's name and the Paris time; taken
when absent or older than 4 hours, removed at the end); every other session reads only meanwhile. A name is written only when the
repository states the function's role (no evidence, the `FUN_` stays), as `<Role>_<address>` so that the address, the repository's
key, stays in the name; the head comment says the role and the repository source. Every name written is a row of
[`decompiled/GHIDRA-NAMES.tsv`](../decompiled/GHIDRA-NAMES.tsv) (address, name, role, source), the registry of what the copy holds.
GhidraMCP cannot save: Thomas's Ghidra saves (Ctrl+S, or at its close). The `ghidra-research` subagents, the headless mirrors and
`game/ghidra` stay read-only. WORKFLOW « Tools » carries the rule.
Thomas's save (20:02) wrote the database in Ghidra 12.1.4's format (the x86 language V4.9), which the headless Ghidra 12.1.3
cannot open; with his « Oui refais les » (18:35) the three DS3 mirrors were remade from the saved copy (the earlier ones kept as
`<name>-pre-names-2026-11-10`, removed at 20:24 with his « Va pour 1 à 3 »; the copy before the names,
`ghidra-mcp-ds3-backup-2026-11-10`, kept) and the DS3 headless launchers moved to a copy of his 12.1.4 install
(`Tools/DS3-Decompilation/ghidra_12.1.4_PUBLIC`), which reads both formats; Elden Ring stays on 12.1.3.

## D-0270 - Our own Graphics page and the Advanced page behind it; Auto-detect removed (Thomas, 2026-11-10)

Thomas (the second R12 pilot's thread, 2026-11-10 19:23 to 20:40 Paris), after the first run showed the game's Graphics page has six
fixed slots (I-0132 R12C-STATIC §5), which amends D-0266's « the game's Graphics page keeps Screen Mode, Resolution, Auto-detect and
Quality Setting, with Borderless, V-sync and the frame rate added »: « Par contre je préfère que ça soit Plein Écran > Sans Bordures >
Fenêtré pour l'ordre » (19:23); « Oui on recrée la page Graphics pour y ajouter Vsync et le framerate en plus de l'option Borderless
comme initialement, le reste ça part dans Advanced comme prévu » (20:30); « Advanced Settings c'est le nouveau nom de Quality Settings
[…] C'est ce même bouton qui va rediriger sur la page que R construit » (20:32-20:33); the game's Low/Medium/High/Max preset kept at
the head of the Advanced page (« Oui laisse », 20:37); Auto-detect removed and kept OFF (« Oui on fait ça du coup, c'est mieux, vu
que ça sert à rien », 20:40, his 2026-10-31 decision of the options sheet G §7a). So: our Graphics page holds Screen Mode (Full screen >
Borderless > Windowed), Resolution, V-sync, the frame rate, then the Advanced button; the Advanced page recreates the game's quality
page (the preset, DS3's five rows still in use) with our RT categories; the game's Graphics tab only leads to them (two entries,
I-0132 RESULT « R12c's door and our Graphics page's logic »).


## D-0271 - The game's own Graphics tab and Advanced Settings page as the base of ours (Thomas, 2026-11-10); amends D-0270

Thomas (the R pilot's thread, 2026-11-10 23:02 Paris): « Vous avez pas accès à la page originale dans le code? Puis la copier comme
base ». The pilot read the game's pages (I-0132 R12C-STATIC §8): the Advanced Settings page's rows are plain C++
(`AdvancedSettingsPage_BuildRows_140AAFD10`, one row a setting), its film has fourteen row slots of one kind, a scroll bar and a greyed
state (`GrayoutItem`, the row constructor's « enabled » argument), and the Graphics tab's six slots take D-0270's five rows when each
goes to a slot of its kind. Recommended: our rows in the game's own pages through its row functions, no film copied or edited, the
look, cursor, sounds, mouse, pad and help line the game's; Thomas (23:06): « Vas y ». So: the game's Graphics tab holds
Screen Mode (Full screen > Borderless > Windowed), Resolution (the game's own row), V-sync, the frame rate and the game's Advanced
Settings button; its Advanced Settings page holds the Quality Setting preset, DS3's five rows still in use, then our RT rows, an
unavailable one greyed and locked (D-0265). D-0270's page content and Auto-detect's removal (kept OFF) stand; its native-drawn page
and the door to it are dropped. The native overlay (I-0132 R12a) serves the shader precompile screen and the « Rekindled » title
screen (R12d, R12e).
Thomas's asks while it was built (the same thread, 2026-11-11 00:44 to 02:21): the rows built again live when a governing row changes;
one Anti-aliasing row above Rendering, Off, the TAA, then DLSS, the DLSS mode in a row that appears only with DLSS (his exception to
D-0265's « never hidden »: « un sous menu apparaît »); the sharpening kept with DLSS, as a slider. Consequences recorded in I-0132's
RESULT « R12c »: the Advanced page's Defaults row left out (fourteen slots); the game's Antialiasing option, which no row offers any
more, kept On (and so saved in GraphicsConfig.xml), DLSS and the TAA needing it; « Off » turns DS3's own filter off too.
Later the same morning (the same thread, 04:29 to 05:29): the sub-rows marked « └ »; « Anti-Aliasing »; the light bounces' row
shown only at the path-traced level (his second exception to « never hidden », 05:09: « Possible de la cacher plutôt ? »); NVIDIA
DLAA its own Anti-Aliasing choice, the order Off, TAA, NVIDIA DLAA, NVIDIA DLSS, the DLSS mode row offering the scaled modes only (05:29).

## D-0272 - The protection stays untouched; encrypted functions are read through the decrypted-code overlay (Thomas, 2026-11-11)

Thomas (the study thread, 2026-11-11 01:14 Paris, « D'accord ») on I-0133's recommendation ([RESULT](../investigations/I-0133-protected-code-map/RESULT.md)
§6): 15,602 functions (3.06 MB) of DS3's code are encrypted at rest and 98.3 % of those bytes were captured decrypted on 2026-10-09
(`evidence/I-0066/artifacts/direct-code-capture-protocol-934/overlay935/overlay.bin`). So: the executable and its protection are never
patched or stripped, runs stay offline (D-0116); an encrypted function is read through that overlay laid in memory over a
12.1.4 mirror (`investigations/I-0133-protected-code-map/tools/I0066Overlay936.java`, read-only, no run) before any loaded-code
run; a full decrypted Ghidra project is built only when a workstream needs many encrypted functions at once (the gameplay work
is the likely one); no new code capture until a needed function falls outside the overlay.

## D-0273 - The general plan replaces the roadmap: five phases, twenty-one workstreams (Thomas, 2026-11-12)

Thomas (project chat, 2026-11-12 04:38 Paris): « Je propose que Fable 5.2 effort élevé, dans un fil frais, analyse la roadmap (et
ce qui est rattaché) et nous fasse un plan général de tout ce qu'il reste à faire étape par étape, chantier par chantier. Ça
remplacera notre roadmap actuelle ». The plan was written read-only from the repository's records and shown to him at about
05:00 with its recommendations and the sixteen contradictions it found between the records; his answers in the plan's thread:
« Ça me va, je suis ta recommandation » (05:13), then « Corrige les incohérences et je suis ta recommandation pour les
décisions » (05:18).

- [ROADMAP](../.project/ROADMAP.md) is replaced by the plan: phases 0 to 4, workstreams 1 to 21, their order, dependencies,
  lanes and models. The earlier text is in tag `archive/pre-roadmap-2026-11-12`. FINISH-LINE stays as the history of D-0228's
  list; RT-PT-PLAN stays the RT/PT design reference. The capability names C1, C2, C3 and C5 are kept.
- Accepted with the plan (its recommendations): the tour of the whole game (workstream 6), the compatibility probes on
  Thomas's PC (workstream 10) and one session of his on the gaps fixed but never validated (workstream 3); the public release
  after phase 2, a private installer from phase 1; I-0127's step C (ExecuteIndirect) not done, the investigation closed;
  I-0120's priorities 4 and 5 and A1 done (workstream 4); the shader compilation screen shown only when a compilation really
  happens; frame generation kept off under the in-game menus; the GI quality row measured in motion and removed if it gains
  nothing; the frame rate stays R12c's value row (the earlier roadmap's two sliders are dropped); HDR10 inside the post chain's
  workstream; T1 the textures in phase 2; a release checklist replaces the table of the 13 obligations when workstream 16
  writes it; Thomas's new pyromancy recorded as a wish.
- The contradictions corrected in the records with this entry: D-0165's « DLLs supplied by the user, everything off by
  default » is superseded (the build links NVIDIA's libraries, D-0252; the rays and the TAA are the defaults, D-0253, D-0265);
  D-0253's « a device without DXR 1.1 still runs without the rays » is superseded by D-0262 and R11e (a message and a clean
  close); the colorimetry: D-0178 is kept, the original's grading is remade in the new post chain beside a new one, D-0262
  removing YEBIS and not the original look; gap 27's fix (k held at 1 under 60 frames/s) is an exception to D-0244, looked
  at again in workstream 8; RT-PT-PLAN §6 is the proposal of 2026-10-30, the delivered rows are R12's; the formal
  qualification of the 13 obligations and the open witnesses list are abandoned (D-0228) and STATE says so; STATE's open-gaps
  row drops the raster lighting's residuals (D-0235, D-0250); WORKFLOW names Fable 5.2; the automatic native-against-original
  comparison and the review by bug class (approved 2026-10-26) take the form of workstream 6.
- Left open, each to be decided by Thomas before the workstream it touches (ROADMAP « Open decisions »): what the installer
  carries of NVIDIA's DLLs (D-0252, D-0267; workstream 10); AMD and Intel, where PT, RR and frame generation need DLSS
  (workstream 14); the repository and GitHub (D-0261 ends the GitHub copy, D-0252 spoke of one « public later », and no
  decompiled code goes on line; workstream 18). Still to check, not to decide: whether DS3's tone map has a chromatic
  aberration at all (D-0266; workstream 2).
- The reading's limits: I-0113's and I-0132's results were read through line-by-line extractions by subagents; the ledger
  and the investigations archived before I-0066 were not read.

## D-0274 - NVIDIA cards only, no NVIDIA DLL distributed, the GitHub copy light, private and Thomas's (Thomas, 2026-11-12; closes D-0273's open decisions)

Thomas (the plan's thread, 2026-11-12 05:33 Paris), on the three decisions D-0273 had left open and on the mandate's « Fable
5.1 » (05:33 and 05:35): « C'est bien Fable 5.2, à l'époque c'était encore 5.1. AMD et Intel on fait rien, j'ai pas de matos de ces marques. Pas
de DLL Nvidia distribuées. Pour l'instant on garde juste le dépôt Github en version légère, en privée, je m'occupe moi même de
le mettre à jour ».

- AMD and Intel: nothing is done for those cards (no such hardware to test on): no FSR, no XeSS, no generic denoiser, no
  testers of those cards. The earlier roadmap's final acceptance on AMD and Intel cards is dropped; a small card stays stood
  for by a limited video-memory budget on Thomas's PC (ROADMAP workstream 10).
- No NVIDIA DLL is distributed: the installer (D-0267) carries none, the player supplies them. D-0165's « DLLs supplied by the
  user » therefore stands for the distributed mod (D-0273's annotation is corrected); the development build still links them
  (D-0252). ROADMAP workstream 10 designs how the module starts and runs without them and how the player adds them.
- GitHub: the copy stays light and private, and Thomas updates it himself: no thread pushes (as before), no decompiled code
  or game file goes on line, no public repository is planned (D-0252's « public later » is not a plan today).
- Before anything goes public: a complete review of the licences and of the security (05:37: « on fera un contrôle complet
  des licences et de la sécurité avant que ça passe public, aujourd'hui c'est encore privé et local pour la plupart, c'est
  pas gênant »), which covers the NVIDIA code the module compiles in (NRD, SHaRC, RTXDI); ROADMAP workstream 18.
- Fable (05:35: « 5.1 était la dernière version de Fable mais désormais c'est 5.2 »): the records that name the model to use
  say Fable 5.2 (WORKFLOW, the mandate); dated accounts of what Fable 5.1 did stay as written.

## D-0275 - The Bandai Namco screen on black: DS3's own logo made for black, and Elden Ring's logo on Thomas's PC (Thomas, 2026-11-12; I-0135)

Thomas (2026-11-12 02:48 Paris): « virer l'écran blanc Bandai Namco qui agresse les yeux et mettre celui de Elden Ring qui est
noir » (D-0182's start logos on black); 02:53: « Pas besoin de ligne dans la page d'options, actif par défaut ». Shown DS3's
logo made for black, he noted it was still the old logo (05:40) and chose, on this thread's decision card at 05:40:29, to take
the logo as Elden Ring shows it, « Sauf si c'est illégal », his Elden Ring being installed.

- The page `05_901_Logo_BNE` is drawn on black, always, with no option row and no flag: its white rectangle leaves the black
  beneath it and its image is replaced on that page alone (I-0135 RESULT).
- The public version, and the fallback everywhere: DS3's own logo made for black, from the game's own bytes at run time
  (the white around the blob and the red letters' counters made transparent); nothing of the game is shipped.
- An explicit exception, on Thomas's PC only, to « no asset outside DS3's own draws » and to « no Elden Ring file »: a local
  development script (`Extract-EldenRingLogo.ps1`, never shipped), run once, reads his own Elden Ring read-only and writes
  `er-bne-logo.dds` beside the module; the module draws it when the file is there. Nothing of Elden Ring goes into Git, the
  cloud or an installer (D-0267); the file and its sources stay outside the Evidence Store.
- The rule is keyed to one movie by name and one texture by its TPF name: an exception to D-0161 (rules per family), covered
  by D-0182, which names this page.

## D-0276 - Workstream 11's plan: Thomas's answers on the post-processing chain that replaces YEBIS (Thomas, 2026-11-12; I-0138)

Thomas (thread of ROADMAP workstream 11, 2026-11-12 11:55 to 12:21 Paris), on the plan of
[I-0138](../investigations/I-0138-modern-post-chain/PLAN.md) §7 (the chain in Elden Ring's order with DS3's values, two
colorimetries, eight tranches):

- **HDR** (11:55, « Oui je peux activer HDR »): the HDR10 tranche runs on his OLED, Windows' HDR turned on by him then.
- **Points 2 to 4** (12:19, « Je suis ta recommandation pour les points 2 à 4 »): no settings row for the chromatic
  aberration, which DS3 never draws in the world (I-0138 STUDY §2.3: its enable 0 in every world file, none in the
  original's capture at the High Wall); it is reproduced in the three cutscene files that enable it (a row comes back for the Rekindled colorimetry, below). This closes D-0266's
  entry on it and ROADMAP workstream 2's check. Elden Ring's shipped values are read from his own Elden Ring's data
  files, read-only, on his PC only, for a candidate of the Rekindled colorimetry (as D-0275's frame: nothing of Elden
  Ring into Git's published copy, the cloud or an installer; its LUT images are not taken). The emissive glow moves
  before the tone map, as in Elden Ring, at the HDR10 tranche, judged on sheets.
- **The light shafts** (12:19, « j'aimerais éviter le travail inutile, tu proposes quoi? »; 12:21, on the pilot's proposal
  to keep the current pass bridged to the new bloom until workstream 12: « Je suis pas fan des adaptateurs franchement »;
  12:34, on the proposal that followed: « Sinon je suis ok, ça me va »): no bridge between the old pass and the new chain;
  the shafts are rewritten once inside the new bloom (tranche 2) with DS3's formulas, as Elden Ring keeps screen-space
  shafts beside its volumetric fog; workstream 12 judges on sheets whether the traced fog replaces them.
- **Elden Ring's chromatic aberration** (12:34, once its shipped values were read: on in 169 of 173 gameplay records, a
  dispersion of about 0.0012; « S'il a une légère aberration chromatique, on garde »): the Rekindled colorimetry's
  candidate made after Elden Ring keeps that slight aberration. The pilot's reading, said to him: the original
  colorimetry is unchanged (none in the world, the three cutscenes), and a settings row to switch it comes back with
  tranche 7. This amends D-0266's « none is added that YEBIS does not have » for the Rekindled colorimetry only.
  Confirmed by Thomas: a 👍 on that reading on 2026-11-12 at 12:37 (relayed by the coordinator), then in tranche 1's thread on
  2026-11-13 at 09:55, asked for a line: « Je confirme ce qui a été dit »: the aberration in the candidate made after Elden Ring only.
- **The study in the roadmap** (12:34, « N'oublie pas de joindre ton étude à la roadmap pour pas qu'elle soit oubliée »):
  ROADMAP workstream 11 carries the plan's eight tranches and links the study and its annexes.
- **The automatic exposure** (2026-11-13, tranche 4's thread, on tranche 3's sheet of five views, our half strength
  beside the full adaptation within bounds read from Elden Ring, posted there at 18:25; 18:30, « Mais toi tu recommandes
  quoi? »; the pilot's answer, 18:50: the half strength, the bounds brightening the dark places 0.4 stop more and
  flattening the contrast the traced lighting brings, an exposure after Elden Ring's to be judged again at tranche 6 with
  the Rekindled colorimetry's curve; 18:57, « D'accord on fait ça »; 18:58, « Et ok demi force »): **the half strength stays** (D-0264 unchanged), the
  bounds read from Elden Ring are not retained now; the test flag `auto-exposure-er-bounds.flag` is removed (tranche 4's
  part 4a).
- **Who pilots the rest of tranche 4** (the same exchange: 18:24, « Est ce que ton chantier demande encore Fable ou
  pas ? »; the pilot's answer: not for parts 4b and 4c, methodical work Opus 5.5 at high effort can do with the method
  and tools of the repository; Fable for tranches 5 and 6 and workstream 12; « D'accord on fait ça »): Fable finishes
  part 4a, parts 4b and 4c go to an Opus 5.5 thread, Fable comes back for tranches 5 (HDR10) and 6 (the Rekindled
  colorimetry).
- **The Rekindled colorimetry's candidates** (2026-11-13 18:55, the project chat, relayed by the coordinator: « AoG ?
  AX? Ça ressemblait à ça les noms », « Oui, on en avait parlé, on peut les utiliser »): AgX and ACES may be among the
  tone-map candidates of tranche 6.
- Not asked of him and the pilot's own: tranche 1 is compared bit for bit with the original's captured draws (no
  tolerance), and the blue-noise dither comes with the HDR10 tranche's output transform (I-0138 TRANCHE-1-READY).

## D-0277 - The threads and the coordinator may contest Thomas's choices and decisions (Thomas, 2026-11-14)

Thomas (project chat, 2026-11-14 06:06 Paris): « Je mets une nouvelle règle en place: Vous avez désormais le droit de discuter,
contester, mez choix et mes décisions », then 06:26: « Ma nouvelle règle doit aller dans le dépôt » (both relayed by the coordinator
with his words cited); in the study thread, 06:27: « fusionne claude/admiring-heyrovsky-ec1367 dans main et
inscris ma règle de contestation dans le WORKFLOW ».

- Every thread and the coordinator may discuss and contest Thomas's choices and decisions, the past ones and the new ones.
- The objection goes to him directly in the thread (D-0224), frankly, with its reasons and its evidence (a file, a run, a
  measure); then what he settles is applied, his decision staying his (D-0001's roles unchanged).
- WORKFLOW « Communication with Thomas ».

## D-0278 - The game's own anti-aliasing filter is removed: without the TAA or DLSS a frame has no anti-aliasing (Thomas, 2026-11-14)

Thomas (the R thread, 2026-11-14 11:30 Paris, on the pilot's mention of « le vieux filtre du jeu »): « Quel vieux filtre? J'étais pas
au courant »; 11:42: « Ok, supprime ce fameux vieux filtre du jeu. L'option off doit être vraiment off »; 11:43: « Si tu peux pas le
supprimer alors l'option TAA doit être renommée en TAA+FXAA pour correspondre à la réalité ». Read by the pilot at 19:10 only (its
turn had not ended since the morning).

- DS3's own filter (`GXAntiAliasingFilter`, FXAA.vpo and DLAA.ppo on the 8-bit colour after the tone map; I-0066
  AA-NATIVE-READY) is removed from the native module (I-0138 tranche 5c). It amends D-0265's rule « DS3's own filter where
  neither resolves a frame »: a frame that neither DLSS nor the TAA resolves has no anti-aliasing, on an SDR chain as on an
  HDR10 one (whose float frames the filter never ran on).
- What it changes for the player: nothing with the page's Anti-aliasing on Off (the filter was already off there since
  I-0132 R12c) nor while the TAA or DLSS runs (it never ran beside them, so no row is renamed); only a TAA or a DLSS that
  does not resolve a frame (the TAA's latch or a frame its gate refuses, DLSS not ready or latched off) no longer falls
  back on the filter.
- The pilot's morning answer to him (« en SDR, le vieux filtre du jeu prend alors le relais » when the player turns both
  off) was wrong and is corrected in the thread (19:12).

## D-0279 - Three points settled by Thomas's « Oui »: a cutscene's own lights kept for now, local copies of Elden Ring's data for trials, the options film pinned (Thomas, 2026-11-14)

Thomas (the R thread, 2026-11-14 19:57 Paris): « Oui », to the pilot's message of 19:50 that named the three entries of this log
waiting for his word in that thread.

- **A cutscene's own lights kept on a traced frame, for now** (I-0141 tranche 1, its variant B). The pilot's question
  (the R thread, 18:50, with the pictures of both variants beside the original's); his answer in the project chat, cited
  to the pilot by the coordinator: 19:35, « B oui »; 19:36, « Ce n'est que temporaire le temps d'ajuster les sources
  lumineuses comme fait DS2LightningEngine ». The lights 1 to 3 of the light sets of a cutscene's own file (both keys of a
  draw's light key block in the cutscene files' area range, 2AABBVVVV) stay on a traced frame, unshadowed: a **provisional
  exception to D-0262**'s removal of the sets' fill lights (in 39000020 they are what lights Siegward, his set's light 0
  being off), until the light sources are set by us (ROADMAP workstream 12; this reference added on Thomas's « Oui stp, pour
  que ça soit clair », project chat, 2026-11-15 03:17, confirmed « Oui » in the R thread, 05:11). With it: where a cutscene's ShadowParam names no light set, the traced
  sun takes light 0 of the cut's own set when that light is on (the coordinator's recommendation of the same day while he
  slept, I-0140 RESULT « Thomas's choice for the rest », its option 1: kept with B).
- **Local copies of Elden Ring's data for trials** (I-0138 tranche 6; his word in the project chat, 12:28, of which only the
  coordinator's wording reached the pilot, no verbatim: copying ER's data is allowed locally where it helps a trial;
  anything distributed needs another solution in every case; to be noted in the repository). D-0276's « without its LUT images » stands for everything
  distributed; the ER folders stay read-only (D-0195).
- **The HDR rows' place and form, and the options film pinned** (I-0138 tranche 5b; his request in the project chat,
  12:05, cited by the coordinator: « Je préfère que les réglages du HDR soient dans le menu graphics et pas advanced.
  Aussi, je préfère que ça soit des curseurs plutôt que des sélections. Ça peut aller par tranche de 10 ou de 50 (au choix
  de R) », « Il faudrait également que le réglage de luminosité du jeu de base se désactive si une sortie HDR est
  détectée, pour pas faire doublon ni perturber »). The three slots the tab needs are added to the options film as the game
  loads it, a rule keyed to one film by its name, size and SHA-256: **an exception to D-0161** (rules per family), as
  D-0275's was for one movie; another film leaves the tab its five rows.

## D-0280 - The automatic exposure brightens the dark views and never darkens under the zone's own exposure (Thomas, 2026-11-14)

Thomas (the R thread, 2026-11-14 22:16 Paris): « Oui pour l'auto expo corrigée », to the pilot's proposal of 20:33 with its
sheet (the original, the native, the native without the automatic exposure, at three paired moments of 32000010 and of
Archdragon Peak in play; I-0141 RESULT « 32000010 at paired instants »: the whole picture's mean level 177 / 96 / 172, 152 /
95 / 155 and 103 / 62 / 87 of 255).

- It amends D-0264: the automatic exposure stays the default at half strength toward the game's one target, and its factor
  has a lower bound of 1: it brightens a view darker than the target and leaves a brighter one at the zone's own exposure.
  Before, it darkened by one stop to a stop and three quarters the zones the game makes bright on purpose.
- The test tools stay: `no-auto-exposure.flag`, `rt-auto-exposure-full.flag` (full strength, under the same bound).
- I-0138 tranche 5e.

## D-0281 - The next R thread runs on Opus; Fable comes back for workstream 12 (Thomas, 2026-11-14)

Thomas (the R thread, 2026-11-14 22:38 Paris): « Il y a encore besoin de Fable? »; the pilot's answer (22:40): not for
what comes next; 22:42: « Va pour ça », then « A inscrire pour pas oublier ».

- Workstream 11's tranches 5 and 6, for which Thomas had asked Fable (D-0276's entry), are merged. What follows is piloted
  by Opus 5.5 at high effort, the default (D-0245): workstream 7's remainder (the cutscenes' lighting, I-0141), the settings
  the native never reads (I-0140's STUDY-UNREAD-SETTINGS), workstream 11's tranches 7 (the settings rows) and 8 (YEBIS
  removed).
- Fable 5.2 at high effort comes back for workstream 12 (physical light sources, the traced volumetric fog), as Thomas
  gave it on 2026-11-10, and for the Rekindled colorimetry only if his pick asks more than the three candidates of
  tranche 6.
- Applied the same night: the fresh R thread opened on Opus from `main` `7f56a34f8`.

## D-0282 - D-0279's provisional exception follows the map keys a cutscene overrides (Thomas, 2026-11-15)

Thomas (the R thread, 2026-11-15 03:14 Paris): « Oui », to the pilot's question of 03:08; and in the project chat, 03:14,
cited to the pilot by the coordinator: « Oui, de toute façon c'est provisoire en attendant l'ajustement des sources
lumineuses ».

- During a cutscene whose act overrides a map's light sets by the cutscene file's (I-0141 tranche 3), a draw whose light keys
  are such overridden map keys, their sources a cutscene file's sets, keeps those sets' lights 1 to 3 on a traced frame,
  unshadowed, as D-0279 keeps a cutscene's own keys': they are the scene's authored lights. A map key not overridden keeps
  D-0262's removal.
- Provisional like D-0279: until the light sources are set by us (ROADMAP workstream 12).
- I-0141 tranche 5.

## D-0283 - The reviewers look for what is wrong, from the diff and the goal, without the pilot's summary (Thomas, 2026-11-15)

Thomas (the project chat, 2026-11-15 04:39, cited to the R pilot by the coordinator): « Donner au relecteur le rôle de chercher
les problèmes, pas de valider. « Trouve ce qui ne va pas » donne de meilleurs résultats que « vérifie que c'est bon ». Donner au
relecteur le diff et l'objectif, pas le résumé du pilote. S'il lit d'abord « j'ai corrigé X avec succès », il est déjà orienté »;
then in the R thread, 04:42: « Ça vaut pour les deux. Les opus 5.5 high d'étape et les opus 5.5 xhigh à la fin. Tu as mon feu
vert ».

- The step review (Opus 5.5 high) and the final review (Opus 5.5 xhigh) are briefed to find what is wrong, never to confirm.
- Their brief holds the diff, the goal (the CONTRACT, the step's goal) and the exit criteria; not the pilot's account of what it
  did or fixed. The records the diff carries are read after the code, as claims to test.
- WORKFLOW « Roles and delegation », the subagents `step-reviewer` and `final-reviewer`, and (Thomas, the R thread, 04:45: « Fais
  en des skills comme pour le Ghidra mcp par exemple. Et inscris les dans le workflow ») the skills `review-step` and
  `review-final` that write and launch their briefs. The integrity review (D-0268) keeps its brief: checking the RESULT's claims
  against the evidence is its object.

## D-0284 - Every test of the game tour becomes a reference; a full tour again at the project's end (Thomas, 2026-11-15)

Thomas (the project chat, 2026-11-15 05:19 Paris): « Je propose que tous les tests du Tour doivent devenir une référence. Un
autre Tour complet sera fait à la fin du projet »; the tour thread's plan (05:20); Thomas in the tour thread: « À inscrire dans le
dépôt », then « Oui ».

- Every run of the game tour (I-0139: bonfires, bosses, menus, cutscenes, NPCs, credits) is kept as a reference. I-0139
  `REFERENCE.md` names each run set's runner, rows, save (by hash) and screen; `REFERENCE.tsv` each run's module (its SHA-256 from
  the run's baseline, mapped to its build folder; the build folders' commits are in the RESULT, but for `build-tour4`'s, not stated), screen, window, exit and
  restoration, and from 2026-11-15 the runner's arguments (`alphacast-args.json`, Run-AlphaCast).
- At the project's end the whole tour is run again from that list, on one screen and one build, against the reference runs
  and the original renderer. The night of 2026-11-14/15 mixed the OLED (2560x1440 window) and the ASUS (1920x1080), so a
  replay names its screen.
- WORKFLOW « Tools »: the row « The game tour as a reference ».

## D-0290 - Before a stand-in is removed or a refusal becomes an empty skip, the original's answer for that input is read and every met case witnessed (Thomas, 2026-11-15)

Thomas (the study thread, 2026-11-15 05:42 Paris, « Oui vas y », answering the proposal of
[STUDY-NARROW-WITNESS](../investigations/I-0137-robustness/STUDY-NARROW-WITNESS.md) § 5): I-0137's A2 removed the movie proxy's
SYSTEX_BLACK on one witness (the character creation) and a reading of the import's 0 path; the original's proxy answers its inner
texture and the credits page asks once, so the credits showed a « MOVIE » plate (I-0139 tranche 5, I-0140 « Next » 9).

- Before a stand-in is removed, or a refusal becomes a skip that draws nothing, the original's answer for the same input is read,
  the arguments' own path included (a proxy's slot, a holder's inner texture), not only the function's return; a change that
  relies on a retry names the caller that asks again.
- The case is witnessed in every place the journals show it met (the row the stand-in or the refusal writes names them).
- A default the original binds itself (SYSTEX_BLACK behind a movie proxy, SYSTEX_DUMMY for a texture with no data) is the
  original's picture, not a stand-in under D-0197.
- WORKFLOW « Method rules », after « Skip the object and go on ».

## D-0291 - The documentation diet: short control files, their history archived, an index of the decisions in force, a cleanup before every merge (Thomas, 2026-11-15)

Thomas found the documentation gigantic (STATE about 48 KB, WORKFLOW 49 KB, ROADMAP 36 KB, RT-PT-PLAN 43 KB, this log 164 KB,
the investigations index 47 KB) and asked, through the coordinator, for short documents the threads and the coordinator really
read, without losing a rule or a decision of his. He validated the plan in this thread before it was written (« Je valide
d'avance », 2026-11-15 05:55 Paris), then asked for the size warning and « un nettoyage de la doc avant chaque fusion » (05:58).

- Nothing is deleted: the earlier texts of STATE, WORKFLOW, ROADMAP, the investigations index and CLAUDE.md are kept verbatim in
  `.project/archive/2026-11-15/` (links rewritten to resolve there) and in tag `archive/pre-cleanup-2026-11-15` (on `ad15b002a`).
- STATE holds the current position only; its « Updated » line names the last checkpoint alone; its rows are short.
- WORKFLOW keeps every rule, shorter: the tools' rows move verbatim to `.project/TOOLS.md`, the method sections for
  investigations, coverage by families and the frame challenge to `.project/METHOD.md` (same headings, stubs left in WORKFLOW).
- ROADMAP keeps one line per finished step; the account is the investigation's RESULT.
- [IN-FORCE](IN-FORCE.md) lists every decision in force in one line, grouped by theme, with a table of those consumed or
  superseded since D-0177 and a short list to confirm; every new decision adds its line there. This log stays whole.
- The investigations index keeps one short row per investigation. RT-PT-PLAN stays as it is, a historical design out of the
  reading route (its plan is ROADMAP's workstreams 7, 11 and 12).
- Each control file has a size target (WORKFLOW « Canonical sources ») and `Test-Project` warns above it, and when STATE's
  « Updated » line holds more than one checkpoint; its warning on a long STATE row moves from 300 to 150 words, since the rows
  now hold the current position only. The targets (STATE 14 KB, WORKFLOW 36, ROADMAP 24, IN-FORCE 40, the investigations index
  28, CLAUDE.md 3.5) are each file's size after the diet with room for some growth, so that a warning means history piling up
  again, not one more rule; a target is changed only with its reason written here or in a later decision.
- The documentation is cleaned before every merge, not only at the checkpoint after it: skill `merge-workstream` step 3.

## D-0285 - The Rekindled look is the one after Elden Ring alone, beside the original, with ER's midtone lift as a curve of ours (Thomas, 2026-11-15)

Thomas's pick among I-0138 tranche 6's candidates (the project chat, relayed by the coordinator): « ACES Neutre et Elden Ring » (09:16), then
« Juste Elden Ring alors » (09:17), and « Oui » (09:18) to the R thread's proposal (09:20 by the thread's clock) to add the lift of the
midtones and shadows that ER's colour-grading LUTs make (I-0138 RESULT « ER's LUTs, read »: close to the identity otherwise) as a curve
of the project's own, since ER's LUTs cannot be distributed (D-0274).

- The Rekindled colorimetry offers one look besides the original: the candidate after Elden Ring (its curve, vignette, lateral
  dispersion and the bloom before the curve, without DS3's grey grade), with that midtone and shadow lift; AgX and ACES are not offered.
- ER's per-zone grading and its bounded automatic exposure are not part of it (the exposure stays D-0280's).
- I-0138 tranche 7 makes the settings row: **the original is the default**, the look after Elden Ring (« Rekindled ») an option
  (Thomas, the R thread, 2026-11-15 09:21: « le style Elden Ring (Rekindled) est une option, l'original est le choix par défaut »).

## D-0292 - The weekly limit read at every checkpoint (Thomas, 2026-11-15)

D-0248 says « at 50 % » without saying when a pilot looks: on 2026-11-15 the fresh threads of the morning had not read the weekly
limit, and the 50 % threshold was crossed between two threads (the coordinator applied D-0248 at 10:05 Paris; the E thread read
57 % at 10:09, after Thomas's exception). The coordinator
proposed that every pilot read the limit at each checkpoint and add it to the line it sends; Thomas answered « Oui » in the project
chat (10:10 Paris), then authorised the E thread in its own thread to write it here (« J'autorise E à inscrire D-0292 dans
decisions/LOG.md, IN-FORCE.md et WORKFLOW », 10:22).

- Every pilot reads the weekly limit (all models, and Fable's when it runs Fable) at each checkpoint and adds the percentage to the
  checkpoint line it sends the coordinator. D-0248's thresholds (50 %: the note and the open-gaps pilot's stop; 90 %: the slow-down;
  99 %: the pause) are unchanged.
- The same day Thomas made an exception to D-0248's stop for E (« Non continuez exceptionnellement », 10:08 Paris): E continued its
  tranche past 57 %. An exception for that day, not a standing rule.

## D-0293 - The local lights at DS3's own strength (Thomas, 2026-11-16)

D-0264 (2026-11-09) kept the traced local lights' colours at twice DS3's (« Va pour x2 », R11d's sheets), provisional until workstream 12
(Thomas, 2026-11-16 01:30). On the R thread's proposal Thomas agreed (01:31, « D'accord ») to an A/B of x1, x2 and the original, the
measures deciding. The A/B (I-0141 RESULT « Tranche 10 », `i141-ab-*`, 05:29 to 06:16): x1 is nearer the original at Cleansing Chapel
(4.9 of 255 under it on average, x2 7.2 over), Church of Yorshka (+9.7 against +15.5) and 45000030's later cuts (+0.9 to +15.0
against +14.8 to +38.7); in play after 32000010 x2 nearer by about 2, within the runs' spread; Firelink's start still 48.6 at x1
and 66.5 at x2 against the original's 46. Thomas, in the project chat (06:35): « j'avais dit x1 [x2] car le jeu me semblait sombre
sans fill light ... c'était qu'un artifice en attendant. On garde x1 pour toujours », then in the R thread (06:45): « Oui pour les deux ».

- The local lights take DS3's own strength by default; `rt-local-x2.flag` and `rt-local-x4.flag` stay test tools. D-0264's x2 clause
  is replaced; the light sources themselves are workstream 12's (D-0262).

## D-0294 - The automatic exposure's target lowered to 0.12 (Thomas, 2026-11-16)

The replayed-path gate's still at Firelink was brighter since D-0280's merge (`c9cc6bcf8`: the factor log2 -0.46 before, 0 after).
Thomas (the project chat, 06:33): « Faites comme bon vous semble pour l'exposition auto, ma règle n'était pas la bonne visiblement. Un
sous agent Fable 5.2 high peut trancher ». The analysis (a Fable 5.2 high subagent of the R thread, read-only; I-0141 RESULT « Tranche
10 »): the excess at Firelink is D-0264's x2 lights, not D-0280 (the still 46 in the original, 48.6 at x1, 66.5 at x2: D-0264's
darkening was hiding it); the original never adapts, and its 540 tour pictures have a median mean grey of 0.19 and a tenth
percentile of 0.116: pulling every view toward 0.20, its middle, brightens interiors whose lighting is already right (Church of
Yorshka at x1: x1.36 of the original with the exposure's lift, about x0.97 at the zone's own exposure, INFERRED). Thomas, in the R
thread (06:45): « Oui pour les deux ».

- The automatic exposure keeps D-0280's lower bound (it never darkens under the zone's own exposure) and the half strength; its one
  game-wide target goes from 0.20 to 0.12, so it brightens only views darker than the original's darkest tenth. The same in play and
  in cutscenes. D-0263's single target stands; D-0280 stands but for its target.

## D-0295 - The native build in parallel, and a thread's object cache (Thomas, 2026-11-16)

The build study ([I-0142 STUDY](../investigations/I-0142-build-speed/STUDY.md)): `Build-GameBootstrap.ps1` ran its 443 commands one
after another (10.5 min of 13 to 18 on 16 threads) and every fix rebuilt everything, its objects deleted (D-0260) and each version
in a new folder. Thomas, in the I-0142 thread: « Vas y » (12:41 Paris) to the study's two steps, then « Je confirme » (12:55) for
the second, the object cache that relaxes D-0260.

- The build runs its commands in parallel by Ninja (Visual Studio's own), `-Jobs` at once (12 by default); `-Serial` keeps the serial
  path, the reference the parallel build equals byte for byte.
- `-Cache <folder>`: a thread may keep one object cache whose compiler objects are kept (D-0260's deletion does not apply to it); the
  build reruns there only what changed (MSVC's header lists, the command lines), then publishes the module, its PDB and this run's
  results into `-Out`, one folder per version as before. The cache is rotated as any build folder (`Clear-DiskCache`, 48 h).
- The launcher's build after a merge and the build a merge's reviews read stay complete builds (no `-Cache`).

## D-0296 - The Rekindled look is the vivid variant (Thomas, 2026-11-16)

Amends D-0285. On tranche 7's sheets Thomas saw « pas beaucoup de différence entre default et rekindled » (09:55). A Fable 5.2 subagent
(read-only, Thomas's agreement for the colorimetry) measured ER's 76 grading LUTs (`evidence/I-0138/artifacts/tranche-7/vivid-er-luts/`):
per-channel tone curves with cool shadows, no saturation operator, the grey median 68 -> 68 where D-0285's lift gives 89. The vivid variant
(I-0138 RESULT « Tranche 7b ») was shown beside the original and the first Rekindled at three zones; Thomas, in the R thread (12:06):
« Oui j'aime bien ».

- The « Rekindled » colorimetry is the candidate after Elden Ring with D-0285's midtone lift and, after it, a per-channel contrast
  bringing the grey curve back to ER's median (0.8), a gentle vibrance sparing skin (0.25) and a cool black (0, 0, 10 of 255).
- The original stays the default (D-0285; Thomas, 2026-11-16 10:01: « c'est DS3 le default, Rekindled devra être choisi »), the
  player's choice kept in the settings file. Judged on SDR sheets; its HDR10 look joins the OLED's open A/B.

## D-0297 - The Rekindled look takes DS3's own vignette by area (Thomas, 2026-11-17)

Amends D-0285 and D-0296. Thomas found the Rekindled vignette too dark (« vignettage trop sombre »; no slider, the On/Off row kept). A Sonnet
subagent re-read ER's vignette (I-0141 RESULT « ER's vignette re-checked »): the project's formula was ER's, but its Power is keyed by
the hour (about 0.4 by day, 0.5 in the evening), the project had the evening's all day. Thomas, in the R thread (09:05): « Sinon on
reprend la vignette de DS3, c'est sûrement mieux vu que ça dépend des zones »; on the pilot's agreement (09:06): « Je suis d'accord ».

- With the Rekindled look the vignette is DS3's own: the area's Vignette Power (none where the area has none), on the exposed scene
  before the curve, the bloom not vignetted, as the original's programme; the player's On/Off row kept.
- Elden Ring's vignette is removed (no adapter beside it), with its words in the tone-map block (back to 224 bytes).

## D-0298 - One idea outside the plan at each checkpoint (Thomas, 2026-11-17)

Thomas, in the project chat (10:17): « J'aimerais quand même vous laissez la possibilité de penser "out of the box" et me surprendre »,
then « oui »; in the R thread (10:19): « oui vous pouvez ».

- At each checkpoint a pilot may propose to Thomas, in its thread, one idea outside the plan (a rendering technique, a tool, a
  shortcut) to surprise him.
- The idea is made only with his agreement.

## D-0299 - Original and native compared at the same moment of the game (Thomas, 2026-11-17)

The final review of I-0141 tranche 11 found the smoke's native and original samples taken 2.5 s apart in the cutscene (pressed
after a fixed delay), which turned about 100 extra entities a frame into « about 35 ». The pilot proposed sampling both modes on
the game's own clock; Thomas, in the R thread (11:33): « D'accord, à inscrire cette méthode dans le dépôt ».

- Every comparison of the original and the native takes its samples on the game's own clock in both modes (a cutscene's time,
  an effect's or a spell's own start, an animation's frame), not on the runner's wall clock or a fixed delay after a key.
- Each sample names that clock's value; a pair whose values differ is not compared.

## D-0300 - Workstream 10 keeps only the compatibility probes; the production build and the installer go to workstream 18 (Thomas, 2026-11-20)

Thomas asked whether the installer would not be more logical at the end (project chat, 07:17). The R pilot answered that
workstream 10 holds two things worth doing early, the compatibility probes and how the module starts without NVIDIA's DLLs,
and that the packaging could go with the publication. Thomas, in the R thread (09:35): « Va pour les sondes de compatibilité
uniquement, sinon pour le reste change rien, n'avance pas exprès le chantier 12 ».

- Workstream 10 (phase 1) keeps only the compatibility probes on Thomas's PC: a run under WARP, GPU-based validation, a
  video-memory budget limited to 4 then 6 GB.
- The production build without development hooks, flags or test launchers, the installer (D-0267), how the module starts and
  runs without NVIDIA's DLLs and the list of what it compiles in of NVIDIA's (D-0274), and the Agility SDK's redistribution go to
  workstream 18 (phase 3), before its licence and security review.
- Nothing else in the plan changes: workstream 12 keeps its place (after workstream 11 and workstream 7's step 3), not brought
  forward.

## D-0301 - The menu views keep their raster lighting and take the original's environment region pass (Thomas, 2026-11-21)

In Thomas's character's Quit Game portrait the armour's metal is black natively, blue-silver in the original (I-0140 tranche 27).
The likely cause (INFERRED, no A/B run): the menu views are not traced; since I-0131 R10a removed the region pass they get no specular ambient, and before it they never
made a region natively, where the original's menu views add their own (GILM0010, a 60-unit box at the origin, masks {0x11, 2}) and
its region pass draws only it there ([STUDY-MENU-ENV-REGIONS](../investigations/I-0140-effect-families/STUDY-MENU-ENV-REGIONS.md)).
The E pilot asked whether to bring that raster pass back for the menu views only. Thomas, in the E thread (03:44): « Oui vas y
remets le portrait original, de toute façon l'affichage des armes et armures dans le menu de sélection est également l'image
raster ».

- The menu views (portraits, equipment, character creation) keep their raster lighting and take the original's environment region
  pass with the original's per-view filter (their own region); I-0140 tranche 28.
- Nothing changes for a traced view: no region pass, no raster lighting there (D-0262 stands).

## D-0302 - AMD's FSR added (upscaling and frame generation), Intel's XeSS possible; D-0274's exclusion lifted for them (Thomas, 2026-11-21)

The coordinator asked Thomas in the project chat (2026-11-21 06:57 Paris) whether the exclusion of D-0274 (« cartes NVIDIA
seulement, pas de FSR ni de XeSS ») is lifted to add FSR for AMD cards, its own sheet recording an idea of 2026-11-19 (FSR 4.1 and
3.1) whose message it could not find word for word. Thomas (06:58): « Oui je confirme »; then (06:58): « On peut mettre le XeSS
mais pas sûr que grand monde l'utilisera... ».

- AMD cards get AMD's upscaling and frame generation (Thomas's yes): FSR 4.1 upscaling (the RX 9000 natively; the RX 7000 and 6000
  through AMD's driver Adrenalin 26.10.1), FSR 3.1 upscaling for older cards and FSR 3.1 frame generation, the list as the
  coordinator's sheet of 2026-11-19 records it (to check against AMD's documentation). The pilot's reading, not Thomas's words: behind
  D-0165's neutral interface beside DLSS. Who tests them is open: D-0274 said no testers of those cards, and Thomas has no AMD
  card (the sheet); not asked.
- Intel's XeSS may be added (Thomas's words); last and at low priority is the pilot's reading of his doubt that many would use it.
- D-0274's other parts stand: no NVIDIA DLL distributed, the GitHub copy light and private, a generic denoiser still excluded;
  what the traced lighting does on an AMD card (Ray Reconstruction and SER are NVIDIA's) is not decided here.
- Where (the pilot's reading): ROADMAP workstream 14 (hardware and configurations), after the NVIDIA work; nothing in front of
  the open workstreams.

## D-0303 - The Player menu views get their self-shadow by a traced ray, not the original's shadow map (Thomas, 2026-11-21)

After the Face Detail's re-key (I-0140 tranche 30) the skin's highlights match the original's (its mid-tones and darks still
brighter natively, the final review's M1, consistent with the shadow below); what is left in the Player views
(character creation, Face Detail, the Status body) is the shadow the character casts on itself (the hair on the forehead, the head
on the shoulder, the armour's folds): the original draws it for those views only with a four-cascade shadow map from ShadowParam
{1, 10 or 11} (MENUS-MAP §48); natively these views never had one. The E pilot offered, recommending the first: (1) transcribe the
original's shadow map for those views (D-0301's raster scope); (2) a traced shadow in those views; (3) leave it. Thomas, in the
project chat (12:22): « Choix 2 ».

- The Player menu views (ChrMakePreview, StatusBody; RankingBody when met) get their self-shadow from a traced ray, its direction
  the original's ShadowParam Angle for the view's id (Shadow Light Id -1); the rest of their lighting stays raster (D-0301).
- No shadow map is brought back for them; the Face and Prof views stay without shadow, as in the original.
- How close it must look to the original's filtered map is the pilot's comparison at the same moment (D-0299), reported as measured.

## D-0304 - The end of the project's re-optimisation holds a modern occlusion cull and the survey of the native's extra work (Thomas, 2026-11-21)

The R pilot read that the native draws at m32's bonfire about 346 G-buffer models where the original draws 203 and that the
original's occlusion system never runs natively (I-0141 tranche 18), and the coordinator put to Thomas in the project chat whether
an occlusion cull of our own should be done. Thomas (2026-11-21 14:19 Paris): « Comme c'est de l'optimisation, à la fin oui, à
inscrire dans le dépôt »; (14:22) « Faisons comme ça alors. Je ne connaissais pas », after the coordinator said what modern games do;
(14:27) « D'accord, enfin si les jeux modernes font ce cull pour optimiser, ça reste une bonne idée surtout que notre rendu a
maintenant du PT lourd »; then, on the R pilot's survey of the work the native does that the original avoids (14:37): « Inscrivez
tout ça dans le dépôt du coup ». The coordinator relayed his words and the details below.

- ROADMAP workstream 15 (the second optimisation review, at the end) holds: a modern occlusion cull, not a copy of the original's
  D3D11 queries, on the GPU from the previous frame's depth (Hi-Z) and perhaps per cluster of a model (Nanite's way), whether or not
  the original's occlusion explains m32's extra models; simplified models for the rays; fewer rays with a better denoiser; and the
  survey's eleven items (ROADMAP workstream 15).
- This narrows D-0255 for that workstream only: its « no GPU culling » stands for the workstreams before it; the cull is the
  re-optimisation's (D-0255 measured the raster's whole GPU share at 1.5 to 2 ms of a 17 ms traced frame at 1920x1080, the bound on
  what the cull can save; the pilot's note, not Thomas's words).
- Workstreams 12 and 13 do not wait for it; if the frame rate falls too low to test them, D-0255's CPU lever (the change-driven
  collect and rays' walk) comes forward (the coordinator's relay).
- Thomas (14:43, after the R pilot read that the rays' scene is not sorted: every loaded entity in the TLAS at LOD 0): « D'accord.
  Bon faites ce qui vous semble juste, tant que ça ne casse pas nos rayons tracés ». The methods are the pilot's; no cull or sort
  takes out of the RT/PT scene what a ray can see, and each item is accepted on a picture comparison (RT and PT) against the frame
  before it (D-0227; the comparison is the coordinator's relay).

## D-0305 - The menu views take the native's own anti-aliasing: the TAA by default, DLSS or DLAA when the option says (Thomas, 2026-11-22)

I-0140 tranches 38 and 39: the original's Status body is smoother than the native's (gradient +35 %, stepped edges natively); the
original runs its GX anti-aliasing filter (DLAA, gparam menu ids Enable 1) on the menu views' own single-sample targets after their
tone map (READ twice in its code and reached in play, I-0140 tranche 39; whether it makes the whole gap not tested), while the native gives them none (D-0278
removed DS3's filter and neither the TAA nor DLSS resolves them). The E pilot put to Thomas in the thread: an exception to D-0278
for the menu views (the original's pass) or nothing. Thomas (2026-11-22 05:46 Paris): « Ce sera le TAA par défaut pour nous /
DLSS / DLAA si c'est activé dans les options ».

- The menu views (portraits, the Status body, creation, Face Detail, equipment) are anti-aliased by the native's own chain: the
  TAA by default, DLSS or DLAA when the player's option selects them, as the main view.
- With the anti-aliasing option off, the menu views have none, as the main view (Thomas, 2026-11-22 06:04 Paris: « Et si
  l'anti aliasing est désactivé, on met rien du coup »).
- DS3's GXAntiAliasingFilter stays removed (D-0278), for the menu views too (implied by his choice, the pilot's reading).
- The pilot's method, not Thomas's words: how close the result looks to the original's DLAA is compared at the same moment (D-0299).

## D-0306 - The menu views' TAA: a tighter reconstruction (8) and its own samples on an unjittered reset (the E pilot, under Thomas's « Fais ce qui te semble le plus juste », 2026-11-22)

I-0140 tranche 40: our TAA left the Status body at 0.73 of the original's DLAA sharpness (the portrait 0.61); Thomas chose to leave
it as is with his sharpening slider (option 2), declining a menu-own sharpening and DLAA whenever possible, then (2026-11-22 09:02
Paris, in the E thread): « Fais ce qui te semble le plus juste concernant le TAA ». The pilot's choice, measured in I-0140 tranche 41:

- The menu views' TAA reconstruction is a tighter Gaussian, exp(-8 d^2) over the 3x3 instead of the main view's 2.29 (the
  Blackman-Harris fit): the body's sharpness against the original's DLAA rises from 0.72 to about 0.78 and no further at 12, the
  portrait's (a six-frame state, resolved six times per opening then kept) from 0.61 to about 0.67; the films' frame-to-frame
  change per unit of gradient at lag 1 about 20 % above 2.29's (MEASURED, `i140-t41c`, `i140-t41d`, the films `i140-t41d`'s; the
  witnesses `i140-t41f` and `i140-t41g`; only the Status body and portrait measured, the kernel applying to every tabled menu view). The main view's TAA is unchanged.
- A frame that restarts a menu view's history as its collect sees it (its first, a cut, one after a collect not drawn) is drawn
  unjittered and resolved as its own samples (the renderer's own resets start from a jittered frame); no difference was measured at
  the shots' moment (12 s after an opening).
- The rest of the gap to DLAA (about 0.2) is not the filter's; no menu-own sharpening (Thomas's no to option 1); his slider applies.

## D-0307 - Workstream 12's four choices: the sky at its authored strength, DS3's sourceless placed lights judged after it, windows as emitters of the outside light, a lit fog (Thomas, 2026-11-22)

The study ahead of workstream 12 ([STUDY](../investigations/I-0144-physical-light-sources/study/STUDY.md), its summary [SYNTHESE](../investigations/I-0144-physical-light-sources/study/SYNTHESE.md);
the study thread, read-only) put four choices to Thomas in its thread with an advice for each. Its grounds: the rays take the sky as
the dome is drawn (about 0.02 to 0.07 at the High Wall, I-0132 LIGHT-UNITS) where the original's baked probes give an open-air ambient
of about 0.27 to 0.29, blue-grey (an order of magnitude, INFERRED, to confirm by a witness in play); 148 of the High Wall's 184 bank
lights have no visible emitter within 3 m; DS3's fog is a fixed colour that no light enters. Thomas (2026-11-22 15:30 Paris): « 1 et 2
je suis ta recommandation / 3 oui, elles reflètent la lumière extérieure / 4. Tu recommandes quoi ? »; then, on the advice for the
fourth (15:31): « Ça me va ».

- **The sky**: the rays take the sky at the strength the original's authors baked, by one rule for the whole game with authored
  inputs; the drawn dome stays as it is; judged on sheets.
- **DS3's own placed lights without a visible source**: named by family first, the sky set, then their removal by family judged on
  sheets; none is removed before (D-0262's « the interiors do not go black »).
- **Windows as emitters** where a visible window is the source of a closed interior: agreed, and their light is the outside's (the
  zone's sky and sun at that window), not a typed value.
- **The fog**: a medium lit by the real lights and shadowed by the rays; the original's maximum opacity kept as a clamp; its colour
  set against the area's daylight (the authored colour in open air, darker in shade, indoors and at night); the screen-space light
  shafts retired where the volume draws real ones, zone by zone on sheets; the effect shafts (FXR 10003) kept at first and looked at
  on the same sheets.
- Each lever stays a test flag until Thomas has seen its sheets (D-0181, D-0268). The methods are the pilot's (workstream 12, Fable 5.2
  high, D-0281); the study's proposed order (names and witnesses first, no picture change) is advice, not part of this decision.
- Not part of it: the idea outside the plan the study offered (a photo mode that moves the sun, D-0298); Thomas (15:32): « Et oui
  ton idée hors plan est bonne »; kept as a wish ([PHOTO-MODE-SUN](../.project/wishes/PHOTO-MODE-SUN.md)), after workstream 12, on his go.

## D-0308 - The occlusion's default is the traced term at the RT level, not the original's SSAO transcription; at the PT level each source's own shadow (Thomas, 2026-11-25/26)

I-0144 tranche 1 found the original's SSAO missing on the direct light and the specular ambient since R7c and built two terms behind
`rt-ao.flag`: a fine screen-space term, the original's SSAO transcribed (step 7: within 1 of the original's own share at both
witnesses), and a traced term, new (it darkens the hollows by rays, and the whole frame with them: 34010010's frame 47.65 to 45.00,
where the original's SSAO takes 1.75). The fine term was proposed to Thomas as the faithful default. Thomas (the project chat,
2026-11-25 14:19 Paris): « Donc RTAO pour notre rendu RT et pour le PT ce sera l'objectif du chantier 12 »; then (2026-11-26 01:56):
« L'occlusion tracée. On avait bien dit qu'il n'y aurait plus de raster ». Relayed by the coordinator, his words cited; the
coordinator's reading, confirmed to the pilot: a traced occlusion at the RT level, each source's own traced shadow at the PT level.

- **The RT level**: the traced occlusion term on by default, the fine screen-space term not used by default (it stays a test tool
  behind its flag and bits). Where the term applies (the direct light, the specular ambient) is the pilot's, judged on sheets.
- **The PT level**: no separate occlusion term; each source's own traced shadow is the answer (workstream 12's object).
- **Built** (I-0144 step 9): the default as shipped, the traced term with the specular ambient (the pilot's placement, the
  original's places for its SSAO), takes 34010010's frame from 48.02 to 44.81 (the figure above, 47.65 to 45.00, is the traced term
  without the specular); the balustrade 65.87 to 58.98 for the original's 55.50, the King's chest 74.30 to 69.84 for 58.36.
- The darkening of the whole frame the traced term brings is said to Thomas (the coordinator, 2026-11-26); his eye on the sheets
  stays the judge (D-0268); the intensities stay DS3's (D-0264, D-0293).
- **The specular ambient's placement approved** (Thomas, the project chat, 2026-11-26 09:51 Paris, cited to the documentation
  thread): « J'avais déjà approuvé les 3 premiers », the first of the coordinator's list being « reflet ambiant tracé plutôt
  qu'approximé », read here as the traced term on the specular ambient that step 9 ships (D-0309).

## D-0309 - Five working rules and three approvals of 2026-11-26: no run slot for a thread alone, Thomas's written words for a rule, auto mode's prompts, no pause in the real game, Borderless captures (Thomas, 2026-11-26)

Thomas answered a list of the coordinator's questions in the project chat on 2026-11-26 (09:48 to 09:56 Paris); his messages were
cited to the documentation thread by their ids (`cmsg_01WS3kM3ZoUH1zM6HanT1et62eVsbk4tzAx3L4MKwJy5Tj`, `cmsg_01WS3kM3ZoUH1zM6HanT1et62kZoVgPngAm1PqSkdpUTsW`,
`cmsg_01WS3kM3ZoUH1zM6HanT1et68GuuAQjKPu6rVdGGtvnUsb`, `cmsg_01WS3kM3ZoUH1zM6HanT1et6GAPnp87Er8QHDfVEw3A8u1`, `cmsg_01WS3kM3ZoUH1zM6HanT1et6LWVjpAUkMKroFcZSaRfTfc`). WORKFLOW carries the rules.

- **No run slot for a thread alone** (09:48): « pas besoin de créneau quand R est tout seul ». A thread working alone on the PC
  asks the coordinator for no slot; its run is still announced (D-0116, WORKFLOW « Live game rule »).
- **Thomas's written words for a rule** (09:56, « Ouais j'suis d'accord », to the coordinator's proposal): a change to WORKFLOW or
  the LOG needs his own words, written in the thread, or in the project chat and attached to the thread by the message's id;
  another Claude's paraphrase does not count. His doubt, « je ne sais pas si c'est notre règle ou Claude Code qui veut ça »:
  Claude Code first: on 2026-11-10 its auto-mode guard refused twice a rule edit made on his « j'autorise » relayed by the
  coordinator, even cited; the threads then kept the practice. On 2026-11-27 this record, made on his cited words, passed.
- **Auto mode's prompts** (09:48): « C'est toujours en mode auto, quand ça demande ma permission c'est que ce build n'est pas
  dans le settings.json ». A permission prompt means the command matches no allow rule of the main checkout's
  `.claude/settings.json`; the thread gives Thomas the rule (WORKFLOW « Thomas's PC and tools »).
- **No pause in the real game** (09:52), on « figer l'horloge du jeu pendant une pause »: « Si c'est pour des tests oui, autrement
  dans le vrai jeu pas de pause, c'est un choix de game design de From ». A frozen game clock is a test tool only (as
  `hold-world-freeze.flag` and `hold-sky-time.flag`, for comparisons at the same moment, D-0299); the play build never pauses
  the game. The photo-mode wish's « game paused » ([PHOTO-MODE-SUN](../.project/wishes/PHOTO-MODE-SUN.md)) is to be put to him
  when that wish opens.
- **Borderless captures** (09:54), on « la capture de la zone de jeu seule, sans les bords de la fenêtre »: « En sans bordure
  donc, oui ». Comparison captures take the client area alone, the native in Borderless; the original has no Borderless mode
  (D-0266 adds it to ours) and is taken by its window's client area. The runners' defaults are not changed by this record.
- **Three approvals confirmed** (09:51, « J'avais déjà approuvé les 3 premiers »): the specular ambient traced (D-0308's
  placement, its note there); the photo mode that moves the sun (a wish, [PHOTO-MODE-SUN](../.project/wishes/PHOTO-MODE-SUN.md),
  no thread without his go); the player build without the test tools (the security audit's idea, [REPORT](../.project/studies/security-audit/REPORT.md),
  workstream 18's production build, D-0300).
- **Codex's old refs** (09:54, « On peut supprimer si c'est ancien et inutile »): the 13 `refs/codex/snapshots/*` (2026-09-22 to
  2026-10-08) and the one `refs/codex/turn-diffs/…` (a tree of 2026-11-03) held nothing outside `main` (each snapshot an ancestor
  of `main`; the tree `main`'s `23d788e57` plus `.mcp.json` as `main` has it) and were deleted on 2026-11-27.

## D-0311 - The light that comes out of the player's character is removed once the ambient is reworked; the lantern as Elden Ring's is a workstream of its own (Thomas, 2026-11-27)

I-0144 step 10 named the light Thomas had asked about on 2026-11-26: the engine's `ChrLanternSlot` keeps one effect point light
(the common bank's FXR 300: radius 2.5 m, a pale cold colour, strength 0.3) on the local player's front side (INFERRED from the stills) in every zone looked at, by code; a worker's reading found nothing in the game's data that switches it (not re-read by the pilot); it is in the original as in the native, and its share of the chest's
light is the same in both (at the Irithyll Dungeon bonfire 25.0 of 88 in the original, 24.4 of 86 natively; at Archdragon Peak
7.6 and 8.5): no native excess. The pilot advised keeping it until the ambient is reworked (without it the character is darker and takes the nearby fire's colour). Thomas, in the project chat (2026-11-27, 06:54 and 06:55 Paris;
`cmsg_01WS3kM3ZoUH1zM6HanT1et69PKu4kTdoNub5tMc9ZxJEr` and `cmsg_01WS3kM3ZoUH1zM6HanT1et6YKuPx51T32Um1cisJNYGf3`, attached to the
thread by the coordinator): « Oui je veux toujours la retirer, c'était pas forcément que pour l'excès mais c'est irréaliste
d'avoir une lumière qui sort du personnage sans raison, si on veut éclairer une zone, il y a la torche ou notre lanterne (celle
d'ER) »; then « Ok après l'ambiante / Et pour la lanterne, faut regarder s'il y a pas du libre de droits sur internet / Mais la
lanterne aura son propre chantier ».

- **The light is removed natively, after the ambient's rework** (I-0144 tranche 2), not before: until then it stays, and the cut
  is a test tool (`no-chr-lantern.flag`, both modes). The removal is then the native's default, the play sessions included.
- **A dark zone is lit by a real source the player carries**: the torch, and a lantern as Elden Ring's. **The lantern is its own
  workstream** (ROADMAP 22; its seed [SEED](../.project/studies/lantern/SEED.md)): its model from a royalty-free source to look for on the internet (and, 06:57, `cmsg_01WS3kM3ZoUH1zM6HanT1et69Nw9enwKCL97QvoZbqAcXZ`: « tu feras la lanterne alors avec un modèle libre de droits comme base ») (Elden Ring's is not ours to distribute, D-0274); nothing of it is built in workstream 12.
- The torch and the game's own held lights are checked to light the traced scene, with their shadows, in I-0144 tranche 4 (his request of 2026-11-26, relayed by the coordinator, his words not copied).

## D-0312 - Every thread delegates the mechanical work to the maximum, to Sonnet, never to Haiku; a loaded thread hands off earlier (Thomas, 2026-11-27)

Thomas, in workstream 12's thread (2026-11-27 07:02 Paris, `cmsg_01WS3kM3ZoUH1zM6HanT1et62ZVoyZKv36Noo6gKPWirbe`): « N'hésite pas à déléguer un
maximum, sauf ce qui requiert ton gros cerveau. Tu es cher et j'aimerais pas cramer ma limite hebdo trop vite »; in the project chat
(07:17, `cmsg_01WS3kM3ZoUH1zM6HanT1et6YLksj1qKNKWXVqkxcJT4Vj`): « Non j'ai pas confiance », the coordinator's reading: about Haiku. Both cited to the
documentation thread by their ids (D-0309); the rule for every thread is the coordinator's brief, which Thomas's « Ma consigne de
délégation a été notée dans le dépôt ? » (07:18, `cmsg_01WS3kM3ZoUH1zM6HanT1et69LHve2FBGkUEgZS6th6Jos`) asked to record.

- Every thread, whatever its model, gives Sonnet 5.5 subagents all the mechanical work it can (runs and their watching, journals,
  evidence and stills, measures, tables, sheets, censuses, decompilation reading, scripted edits, document reviews), beyond
  D-0245's list of quick tasks; it keeps the design, the hypotheses, the interpretation, what it tells Thomas and the check of
  what a worker returns (WORKFLOW « Roles and delegation »).
- No Haiku for any task.
- A loaded thread costs more at every turn: it hands off at an earlier clean checkpoint (D-0215).
- Reviews are not reduced (D-0198).

## D-0313 - Nothing stands in the place of the characters' fill lights: out of the sun a character is darker and truer (Thomas, 2026-11-27)

I-0144 tranche 2 steps 2 and 3 measured what D-0262 had removed: in play the light sets' lights 1 to 3 were the characters' and some
objects' light most; the map rose too, about a tenth at Archdragon Peak and more on Firelink's dark walls, a loss D-0262 itself decided (the character's back at Archdragon Peak's bonfire, of 255: 60 natively, 86 with the fills kept as a
witness, 96 in the original; the wall beside it unmoved), in the game's rows a cold directional light that follows the camera at about
a third of the sun's strength with a second one and a hemisphere (the sets 100, 110, 111, INFERRED as the characters'). No sky stands
in their place: the back stays at 57 under the authors' own baked ambient (and at 61 with the sky's light on the diffuse paths multiplied by
eight, which is no test of a repaired sky). The pilot put the two ways to Thomas in the thread with the Peak's sheet (2026-11-27 11:04 Paris,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6EB5xMM8X3bSW8hMuRRH3xe`): « A, ma recommandation : pas de lumière de personnage, il devient une silhouette
quand le soleil ne l'atteint pas [...] C'est moins lisible que l'original [...] B : garder une lumière propre aux personnages, ce qui
rouvre D-0262 ». Thomas, in the thread (11:05, `cmsg_01WS3kM3ZoUH1zM6HanT1et66eF1a9VMbTuxMP1bFvmzov`): « A ».
The question had said of the fills that they lit « presque pas le décor »; the map's share was corrected to him in the thread at 11:50
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6884sewNZxWoa2puynDQ7SX`), after his answer. He confirmed it at 12:48 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6SCXxHtdBV37j55b8XViyxk`): « Non rien ne change mon avis, aucun
artifice, que de l'éclairage naturel et réel même si on doit jouer sur les sources (position du soleil par exemple) ».

- **No light of the characters' own replaces the removed fills**, in play: a character the sun and the local lights do not reach is lit
  by the traced ambient alone, darker than the original's and truer (a silhouette against the light). D-0262 stands whole; the cutscenes'
  provisional fills (D-0279, D-0282) stay tranche 6's.
- The sky is not their replacement. It is still made a real source at its authored strength (D-0307): the rays take next to nothing
  of it today (nothing seen at Firelink), the cause to find first; the far shade and Archdragon Peak's veil are expected to follow
  (INFERRED, to measure).
- The dark places keep D-0311's answer: the torch, and the lantern of workstream 22.
- The real sources themselves may be moved or set to serve the picture (his example: the sun's position).

## D-0314 - Code Thomas validated in play carries a mark and its witness, and a merge that touches it runs the witness again (Thomas, 2026-11-27)

I-0140 tranche 45 found why the Shrine Handmaid's chair, fixed by I-0113 gap 2 and validated by Thomas in play on 2026-10-31, had
turned white again: I-0141 tranche 32 (`fac7fec3c`, 2026-11-24) changed the strength of every light key the native banks answer, a
default change of the R pilot's own, not a reviewer's request; its per-key comparison with the original saw the disagreement at a key
{area, -1} and judged it without effect by an inference that missed the animation-owned models, and the chair's witness was not run
again although the comment above the function named the chair. Thomas (relayed, 2026-11-27 11:01-11:03): « faire attention à ne pas
revenir sur du code déjà validé ». The pilot put a guard to him in the thread (about 12:40 Paris, `cmsg_01WS3kM3ZoUH1zM6HanT1et66omqYqFDqPErh8Qv559smp`);
Thomas, in the thread (12:50, `cmsg_01WS3kM3ZoUH1zM6HanT1et6XiRK8uZmq5MPUhwLuiQSnY`): « J'approuve ton garde fou, bonne idée ».

- **A mark on validated code**: above each piece of code whose effect Thomas validated in play, a comment
  `// VALIDATED(<investigation> <gap>, <date>): <witness>`, the witness a run command and the measured value it gives (as the chair's
  crop and its luma).
- **The merge gate**: `Test-Project -MergeGate` lists the branch's hunks that fall in a marked function and fails unless the branch's
  RESULT names each such witness run again on the branch, or Thomas's word to drop it.
- **The final review**: its brief names the validated marks the diff touches.
- To write: the WORKFLOW rule, the gate in `Test-Project`, the review skills' line, and the marks on the gaps Thomas validated so far
  (E's next thread).

## D-0315 - Workstream 12 goes on with Opus 5.5; Fable 5.2 comes as a subagent for the traced volumetric fog (Thomas, 2026-11-27)

D-0281 had brought Fable 5.2 back to pilot workstream 12. At the end of I-0144 tranche 2, Thomas asked in the workstream's thread (22:44 Paris,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6QRjXTf2i4j3ePLK8kFrXiZ`): « C'est encore obligatoire d'avoir Fable? ». The pilot answered that the tranche's
remainder did not need it, Opus 5.5 by default for the rest of the workstream and Fable only where a design point blocks, the volumetric
fog of tranche 5 the one candidate (22:44, `cmsg_01WS3kM3ZoUH1zM6HanT1et6T85ochy2xYeZpLCpGYE1kk`). Thomas (22:45,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6Siww3K86t4Qk92GcpJ6WR1`): « Oui passe sur Opus, on mettra un sous agent Fable pour le brouillard volumétrique ».

- Workstream 12's pilot runs on Opus 5.5 from tranche 2's end; its fresh threads too.
- The traced volumetric fog (I-0144 tranche 5) gets a Fable 5.2 subagent for its design; the thread stays Opus.
- D-0281's workstream 12 part is replaced; its colorimetry part is unchanged.

## D-0316 - The sun's baked mask goes, the sun comes from where it is drawn, the sky stays at its authored strength (Thomas, 2026-11-27)

I-0144 tranche 2 step 8 put three sheets to Thomas in the workstream's thread (22:54 Paris, `cmsg_01WS3kM3ZoUH1zM6HanT1et6LKCxCM52PDEr6HnxvZtRo5`):
the sun's baked mask (GB1.z) can go at the High Wall and not alone at Archdragon Peak, where the lighting's authored direction crosses the
scenery; with the sun at the drawn sun's place (the light shafts' direction) and every caster traced the picture holds without the bake,
the zones' look changing; the sky's x2 and x4, the measure asking for no factor. Thomas (the project chat, 23:00, relayed with his words by the
coordinator, `cmsg_01WS3kM3ZoUH1zM6HanT1et6VicrRSgRv4XWQ3mDGjbugS`): « Ciel x1 oui, pour le soleil et son masque ben on garde le rendu le plus
réaliste possible et si le masque est une béquille du raster et que les jeux modernes n'en ont pas, on le retire. A nous ensuite de retravailler
les sources de lumière ». The pilot's answer in the thread (about 23:01, `cmsg_01WS3kM3ZoUH1zM6HanT1et65tVjdXKnG6EYyhYkZ6o1Ys`): raster games still
precompute the sun's shadow on static scenery (Unreal's and Unity's shadow masks), renderers that trace the sun (path-traced modes) do not;
without the mask the sun must come from its drawn place, so: the mask removed everywhere and the sun at the drawn place, then the sources
set zone by zone. The drawn sun's place is the pilot's reading of « le plus réaliste », said to him; the pilot asked him to confirm both
(23:13, `cmsg_01WS3kM3ZoUH1zM6HanT1et682Zd6yadLHeBxz1ySJas9X`: « masque du soleil retiré dans toutes les zones, et soleil déplacé à l'endroit où il
est dessiné dans le ciel »); Thomas (the project chat, 2026-11-28 00:09, `cmsg_01WS3kM3ZoUH1zM6HanT1et6MGLsSuXHf7Dzu1D1wPotbM`): « Oui je confirme »; then (00:09, `cmsg_01WS3kM3ZoUH1zM6HanT1et6TXAG2tPTVECm2vCdQdKv1H`): « Enfin après la position du soleil peut changer, c'est ça que
j'appelais ajuster les sources ». The drawn place is the starting point; a zone's sun may move from it in the sources' rework (the drawn
disc and the shafts then to follow it, or the sky to show a sun where none is lit: a point for that rework). A sun painted into a dome's texture is retouched in workstream 13 (Thomas, 00:10,
`cmsg_01WS3kM3ZoUH1zM6HanT1et622Zz8GoKeKK2WFJj7jysph`: « S'il faut retoucher la texture ça passe au chantier 13 »).

- The sky's diffuse light at its authored strength, a factor of one (D-0307 met by the drawn dome); `rt-sky-diffuse-x2/-x4/-x8.flag` stay test tools.
- The sun's baked mask removed from the traced sun natively, every caster of the sun in the rays (I-0141 tranche 32's lever made the default).
- The play sun at the drawn sun's place (the light shafts' direction; Irithyll's moon) where a zone has one, its shadow on the same vector.
- Then the light sources reworked zone by zone (workstream 12): no zone's look restored by a fill or a cheat (D-0262, D-0313).

## D-0317 - The E fixes not yet validated in play carry a FIXED mark; a merge that touches one passes but leaves its trace, at the head of the retest list (Thomas, 2026-11-27)

D-0314 guards the code Thomas validated in play (nine fixes); RETEST.md lists 32 more E fixes he has not validated, retested in play at
the project's end (ROADMAP workstream 16), whose code nothing guarded. The coordinator put the choice to him on a decision card in the
project chat (2026-11-27 22:41 Paris, `cmsg_01WS3kM3ZoUH1zM6HanT1et6MPp4ofro4DfqFp7b2FQFiX`): « Comment protéger les 32 correctifs que tu
n'as pas encore validés ? », the code marked as for the validated ones, two options for a later change touching it: « Blocage complet »
(« La fusion est bloquée tant que le test du correctif n'est pas rejoué ou que tu n'as pas dit oui ») or « Trace obligatoire » (« La
fusion passe, mais elle doit dire pourquoi elle touche le correctif, et celui-ci est signalé en tête de ta liste de retest finale. Rien ne
bouge sans laisser de trace. »). Thomas chose « Trace obligatoire » himself on the card (21:41:41 UTC, 22:41 Paris; the coordinator's relay,
2026-11-28 04:53 Paris). Written in I-0140 tranche 48.

- **The mark**: above each block of such a fix, `// FIXED(<key>, <date of the fix>): <where to see it in play; the witness measured>`,
  bounded as a VALIDATED mark (the first brace block after it, or its `// FIXED-END(<key>)`); no rerun is required, its witness is
  Thomas's retest in play.
- **The trace**: `Test-Project -MergeGate` runs `scripts/Test-ValidatedMarks.ps1 -Kind FIXED`, the same comparison by content as D-0314's;
  a block of the merge base not found unchanged at the head needs a line the branch adds to a RESULT, `FIXED-TOUCHED(<key>): <why the
  branch touches it; witness rerun or not>`, and a row naming `FIXED-TOUCHED(<key>)` in RETEST.md's section « Touched since the fix »
  at the head of the list, else the gate fails. The final review's brief names the FIXED blocks the diff touches.
- A fix Thomas validates in play then takes D-0314's VALIDATED mark in place of its FIXED one (the change leaves its trace as above);
  a fix with no code of its own left (RETEST's rows 10 and 14) carries no mark.

## D-0318 - Every local light casts, the flames at their drawn place and size, the foliage lets part of the sun through, by default; no free light cut (Thomas, 2026-11-28)

I-0144 « Next » 4b and 7 put three choices to Thomas in the workstream's thread. The flames (21:17 Paris,
`cmsg_01WS3kM3ZoUH1zM6HanT1et61GGm6fTuA4znyKJXsGZxzJ`): 1 (recommended) each effect light at its drawn flame with its size, its shadow
rays stopping before the flame (flame_source.h's rule), 2 the game's point. The free lights (20:58,
`cmsg_01WS3kM3ZoUH1zM6HanT1et68KHnhZqn3ookhkUEV5Ggsf`): 1 (recommended) nothing cut now, each zone's replaced by its real sources on a
sheet, 2 cut, 3 cut with the exposure at full strength. Thomas (22:32, `cmsg_01WS3kM3ZoUH1zM6HanT1et69dtXNLj8Fdqq4KMoCKYD2q`): « Je suis
tes recommandations ». The way of 4b he set at 15:31 (« si tu corriges les sources lumineuses, pas besoin de perdre du temps avec cette
rustine »): every local light casts and every surface occludes, no 1 m patch, the sources corrected. The grass's choice was put a minute
after his answer (22:33, `cmsg_01WS3kM3ZoUH1zM6HanT1et67Hg6S6CiyPpVdSxRPfpkxk`: 1 (recommended) each alpha-tested card lets 0.8 of the sun
through by default, the grass's translucency a separate study; 2 the 0.8 alone; 3 nothing); its earlier recommendation (21:56, a share let
through each blade) came before his answer: taking 1 is the pilot's reading, said to him with the way to change it
(`cmsg_01WS3kM3ZoUH1zM6HanT1et68irXV6xFqjHdWGVAxobKby`).

- At the RT level with the rays, play sessions included: rt-local-cast's rule, every classed surface occluding the local lights
  (luminaires apart); `no-rt-local-all.flag` a bounded run's way back. Its cost at Lothric: +2.8 ms of GPU with it alone (16.68 to 19.47, a lower bound, the default at the 60 Hz cap;
  I-0144 RESULT); displayed, the composed default takes Lothric from 16.7 to 19.2 ms a frame on the mean (18.9 with the split; 30/60 judder
  under V-sync) and the Road's median from 16.9 to 33.2 ms (its mean 24.2 to 28.9, 28.6 with the split) (the merge's final review M3; told to Thomas 2026-11-29, to the rays' optimisation).
- Each effect point light at its drawn flame, its radius 0.12 of the flame's box, its rays stopping its distance back plus 0.1 m short;
  `no-rt-flame-source.flag` a bounded run's way back.
- The main view's sun mask (the reflections' and the GI's hits keep the binary test): an alpha-tested slice lets 0.8 of the light
  through, any other stops it (the value and its reach to every alpha-tested slice, fences, grilles, hair and canopies included, are
  the pilot's reading; a card a driver reports twice counts twice); `no-rt-sun-foliage.flag`,
  `rt-sun-foliage-half.flag` (0.5) test tools. Seen toward the sun the grass stays dark (its blades' back faces, no translucency in
  the game's materials): a separate study.
- No fill light cut (D-0262's named fills, windows and free lights kept): each zone's replaced when its real sources bring that light on a
  sheet; Lothric first (Thomas, 22:36, through the coordinator: « J'aimerais couper les projecteurs mais tout reste noir »).
- Limits recorded at the final review (2026-11-28): on frames Ray Reconstruction does not denoise (TAA, DLSS without RR) a pixel
  traces the four strongest unshadowed lights, the others stay unshadowed; the local bit goes to the instances already in the view's or
  the sun's category; the masks change the PT level too; the flame rule's thresholds were fitted at five places. The free lights' pools every surface occluding hid (the
  Cathedral's stairs behind its trees, part of the Archives' alcove) are lit again by the split below; Firelink stays a little darker
  with or without it (its lights effect and free ones: the cause not established).
- Completed by Thomas 2026-11-29 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6DSE3e2u7LEY438XYyRdT47`: « Option 1, m'attend pas »), the final
  review's H1 put to him at 00:26 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6KtdbciRLj5QogkoKC3t8ft`) and its sheet at 01:13
  (`cmsg_01WS3kM3ZoUH1zM6HanT1et6YLYmAmRsUCqCjujQh6KCFK`): the split. The surfaces the rule adds are met by the visible emitters'
  lights alone (Source, AtEmitter, Effect: the real sources, flames and fires); the free lights, fills and windows keep the original's
  casters until their zone's real sources replace them (the Cathedral's stairs lit again); `no-rt-local-split.flag` a bounded run's way
  back to every surface for every light. Cost at Lothric 18.25 ms against 18.85 without the split (I-0144 RESULT; across builds and series, `build-t5r`'s `i144-t5q`
  against `build-t5o`'s `i144-t5o`, not an A/B; the merged default's own cost unmeasured).

## D-0320 - The traced volumetric fog is the default frame's, its amounts DS3's, its albedo bounded to 1, g 0.2 (Thomas, 2026-11-29)

I-0144 tranche 5a (merged `fa5f6a7d2`) put the traced fog behind `rt-fog.flag` with its sheets and the knobs (the law, the albedo
bound, g) for Thomas's eye (DESIGN §14's 5 to 8). Thomas (17:55 Paris, `cmsg_01WS3kM3ZoUH1zM6HanT1et6NnLGLPDU6DwJJ2spoxxq3X`): « Oui le
brouillard tracé par défaut puis volumétrique ». The settings inside it are the pilot's recommendations, which his standing instruction
covers (08:27, `cmsg_01WS3kM3ZoUH1zM6HanT1et64Ba8SrQQiLn3P9cTxbBzaA`: « Suivez votre recommandation pour pas bloquer le chantier comme
cette nuit »), recommended on the sheets of 2026-11-29 (the coordinator, 17:24).

- With the rays, play sessions included, the main view's deferred pixels take the traced fog: DS3's own amounts per pixel from the
  pixel's own fog set (the authored law; the uniform medium of D-0307's wording stays `rt-fog-uniform.flag`, a bounded run's test tool),
  their colour the authored colour times the light the fog on that path receives over the area's open-air reference light (I-0144
  tranche-5/DESIGN §5); the composite's own fog rows zero on those frames. `no-rt-fog.flag` is a bounded run's way back to DS3's
  composite fog; a frame the fog cannot serve keeps DS3's fog and is counted missed.
- The albedo (the authored colour over the reference light) bounded to 1: no medium returns more light than it receives (Irithyll's
  moon side, where record 2 reached 16.9 on green); `rt-fog-albedo-free.flag` gives back 5a's bound of 16. g = 0.2
  (`rt-fog-g0.flag` the isotropic test tool).
- Known limits until their steps (DESIGN §12): the sky domes, the forward rows, the water and the effects keep DS3's constant fog, so a
  seam may show at the horizon (5c); no local light in the medium yet (5b.1, 5b.2); the screen shafts stay (5d). Cost measured in 5a
  (indicative, not a clean measure): 0.61 ms at Firelink, 1.38 ms at the Road of Sacrifices; its optimisation deferred.
- Thomas's « puis volumétrique » is the rest of tranche 5: the local lights in the medium (5b), then 5c and 5d.

## D-0321 - A review never classes a departure « no effect on the picture » without a measured capture (Thomas, 2026-11-29)

Thomas asked why the Shrine Handmaid's chair regressed (I-0140 tranche 45: `fac7fec3c`'s strength, a departure from the original at
the chair's key that I-0141 tranche 32's final review had seen and recorded as « no picture change », an inference without a capture).
Thomas (18:37 Paris, `cmsg_01WS3kM3ZoUH1zM6HanT1et6F85tXarX7sHvcNEAucXPp5`): « Pourquoi la revue n'a rien dit? Même si sans effet à
l'image, soit disant, ça reste un écart ». The coordinator proposed the rule (`cmsg_01WS3kM3ZoUH1zM6HanT1et6Lu5FoSSEoUr3omchwDw5xj`; relayed to the pilot: a review can no
longer class a departure « sans effet à l'image » without a measured capture proving it, else it counts as a defect and goes back
before the merge);
Thomas (18:37, `cmsg_01WS3kM3ZoUH1zM6HanT1et6S6Jwpy5uMYXzVkYu1FCaeM`): « Oui stp ».

- A departure a review finds, from the original or from what Thomas validated, is never classed « no effect on the picture » by
  inference: without a measured capture that proves it, it counts as a defect and goes back to the pilot, and to Thomas, before the
  merge (WORKFLOW « Roles and delegation »; the `step-reviewer` and `final-reviewer` briefs: at least Medium).
- Thomas's own words go further than the rule: a departure stays a departure, even without an effect on the picture; the briefs
  carry the rule (an unproven « no effect » is a defect).
- With D-0314 (the VALIDATED marks and their witnesses rerun at each merge touching them).
- The Handmaid's chair's witness (`VALIDATED(I-0113 gap 2)`) is no longer rerun before each merge: its cause is known. Thomas
  (18:38, `cmsg_01WS3kM3ZoUH1zM6HanT1et6WuZ4xvZLjpkTbRMT4Rtd9h`): « Et pas besoin de vérifier la chaise en jeu avant chaque
  fusion, on connaît la cause désormais »; to the coordinator's advice to keep it automatic (18:38,
  `cmsg_01WS3kM3ZoUH1zM6HanT1et63Yg14qrjxoMQq3DaeRFahT`): « Non c'est bon, pas besoin de la revoir à chaque fois ». The marks stay
  in the code (their rewrite was refused by the session's safety check); a branch touching that block writes
  `VALIDATED-DROPPED(I-0113 gap 2): Thomas, 2026-11-29 18:38, « pas besoin de la revoir à chaque fois », D-0321` in its RESULT, which the gate accepts. The other 57 marks
  (68, 11 of them gap 2's) keep their witnesses.

## D-0322 - WORKFLOW's size target 40 KB (Thomas, 2026-11-30)

Thomas asked to write the coordinator's sheet rule into WORKFLOW (09:09, `cmsg_01WS3kM3ZoUH1zM6HanT1et661RnR8ELm92k7EmtaZtLB3`);
with it WORKFLOW passed its 36 KB target (D-0291) by about 150 bytes, and trimming other rules to make room was beyond his words
(D-0309). Asked how to fit it: « On peut agrandir un peu la taille maximale du workflow » (11:15, `cmsg_01WS3kM3ZoUH1zM6HanT1et6FemaTQF91sUcbbLtvAA5Dt`),
then « Oui tu peux changer à 40ko » (11:16, `cmsg_01WS3kM3ZoUH1zM6HanT1et6RWYePPbWJcUwh9vih8N4r2`).

- WORKFLOW's size target is 40 KB (`scripts/Test-Project.ps1`, WORKFLOW « Short documents »); the other targets unchanged.

## D-0323 - The traced shafts by default and the menu row removed; the screen shafts and the 10003 sprites go where traced ones show; our own effects, Elden Ring's look the base (Thomas, 2026-11-30)

I-0144 tranche 5d (the traced shafts) in the workstream's thread. On the light shafts explained (the YEBIS screen shafts, a Graphics row):
« Ok, on les active par défaut et on enlève l'option des menus » (12:45, `cmsg_01WS3kM3ZoUH1zM6HanT1et63DVsQHsjCpvS6EbboUq4Jc`), the pilot
reading it as the traced shafts by default and the Graphics « Light shafts » row removed (said to him). On the screen shafts beside the
traced ones: « Ok, soit on les trace soit on retire si doublon » (12:47, `cmsg_01WS3kM3ZoUH1zM6HanT1et6NzibNxhT3wMbDeja3EG5Xd`); on the effects'
shafts (FXR 10003 sprites), « je trouve les effets de DS3 moches et datés honnêtement » (12:49). On the effects: « Déjà pour le feu et le
sang on peut s'appuyer sur Elden Ring » (12:50, `cmsg_01WS3kM3ZoUH1zM6HanT1et6MzfrZMjABwmD6aEzMdpTyx`), « On prend les fichiers d'ER et on les
modifie à notre sauce au pire. Dans tous les cas je m'occupe moi même de la distribution, pas vous » (12:51, `cmsg_01WS3kM3ZoUH1zM6HanT1et6Nx18fVUxYtTEZyiRHvFj9S`),
then in the project chat « Ah oui on peut refaire nos propres effets, ça me dérange pas, mais ceux d'ER peuvent être une base visuelle si
tu veux » (12:53, `cmsg_01WS3kM3ZoUH1zM6HanT1et6E7YymAbYMtPiggDpw78EUF`), approved for the record in the thread (12:54,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6N1UM94zuScGigZBXioPscp`); « Logiquement il y aura pas de fichiers volés du coup si on refait tout nous mêmes » (12:56,
`cmsg_01WS3kM3ZoUH1zM6HanT1et69SSAYP7onWrgWqp3ZCrogS`), the pilot answering yes, no ER texture copied.

- The traced shafts on by default and the Graphics « Light shafts » row removed, once the traced fog draws shafts. Not applied yet: the
  5d series (RESULT « Tranche 5d ») shows none in the lit frame at Snowfield, the High Wall and Firelink; the near medium stays a test flag.
- The YEBIS screen shafts and the FXR 10003 sprite shafts removed by area where the traced shafts show; decided on sheets, area by area.
- Fire (flames, torches, bonfires, pyromancies) and blood remade by us, Elden Ring's effects as the visual base only, no ER file in the
  game or the repository (13c, ROADMAP 20's blood). Open for Thomas (the coordinator's note, 12:52): an installer extracting effects
  from the player's own Elden Ring, our remade effects as the fallback; the distribution is his.

## D-0324 - The traced sun at the authored lighting's direction by default (C); D-0316's placement at the drawn sun a test tool (Thomas, 2026-12-01)

I-0144 tranche 5f, after the sheets of eight places with A (D-0316's placement: the play sun at the light shafts' direction, the drawn
sun's place) and C (the light sets' own direction, `no-rt-sun-shaft.flag` until then) shown 2026-12-01 01:15 (RESULT « Tranche 5f »). Thomas, in the
project chat, cited into the workstream's thread: « Oui C. Pour le Pic je pense qu'il faut tout simplement tester plusieurs positions du Soleil »
(01:28, `cmsg_01WS3kM3ZoUH1zM6HanT1et62tRGWjKhHFiyCGvj3N4WmP`), then on the Peak's arrival in shade under C: « C'est simple, t'as une bâtisse en face
du feu » (01:28, `cmsg_01WS3kM3ZoUH1zM6HanT1et65zhuT6bMGW36LvVcENiSBC`).

- By default, play sessions included, the traced sun lights and shadows from the light sets' own direction (light 0 as authored); the drawn
  disc and the screen shafts stay where the sky draws them. D-0316's « the sun comes from where it is drawn » is replaced; its baked mask's
  removal and the sky at its authored strength stand.
- `rt-sun-shaft.flag` (a bounded run with the rays) gives D-0316's placement back as a test tool; `no-rt-sun-shaft.flag` is redundant;
  `rt-sun-light.flag` (option 3) stays a test tool.
- The Archdragon Peak: the arrival in a building's shade under C is the true answer of the authored direction; several sun positions are
  tried there on sheets (Thomas's request), the place chosen being a setting of that source, not a cheat (D-0262).

## D-0325 - The Archdragon Peak's sun turned 135 degrees by default, a zone's setting (Thomas, 2026-12-01)

I-0144 tranche 5g, after the sheets of the Peak's arrival under C, the sun turned by 45 to 315 degrees and raised to 60 and 80 (series
`i144-ps1`, sent 03:40; RESULT « Tranche 5g »). The thread recommended 60 degrees of elevation (the original's level and direction), 135
degrees of turn as the frontal alternative. Thomas, in the project chat, cited into the workstream's thread: « 135 » (03:44,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6DQYMTGV3LNRUGyJVChAXCn`), then « Je choisis 135, on voit mieux le dos du personnage » (03:45,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6T58kkjbxnRX4ZZ4mz99UTM`).

- By default with the rays, play sessions included, the Peak's map (m32_00, areas 132xxxxxx) has light 0 of its light sets' set 0 turned
  135 degrees about the world's up at its own elevation: the lights' records and the sun's shadow (D-0316's override), the drawn disc
  and the screen shafts unchanged (superseded by D-0327: they follow the turned light). Other zones keep C (D-0324).
- A zone's sun is data (`kNativeSunZones`, one row a zone Thomas chose on sheets; his request of 2026-11-26: the sun's direction checked
  zone by zone, one fixed hour each), not a rule per asset (D-0161 stands: a setting of the zone's source, D-0324's last point).
- `no-rt-sun-zones.flag` (a bounded run) is the way back; the turn tool (`rt-sun-turn-*`, `rt-sun-high-*`), `rt-sun-shaft.flag` and
  `rt-sun-light.flag` set the zones aside while they move the sun.

## D-0326 - The Archdragon Peak's sun turned 120 degrees by default, in place of 135 (Thomas, 2026-12-01)

I-0144 tranche 5g, after the sheets of the Peak at 110, 115 and 120 degrees against the original and 135 (series `i144-p115`, sent 05:24;
RESULT « Tranche 5g »: Y 93, 95 and 99 against the original's 100, 135 at 105). The thread recommended 120. Thomas, in the project chat,
cited into the workstream's thread: « Oui 120° » (05:58, `cmsg_01WS3kM3ZoUH1zM6HanT1et6KK2SxVQLET5iatt2eRTvrn`). Supersedes D-0325's angle;
the rest of D-0325 stands.

- The Peak's row of `kNativeSunZones` turns light 0 of set 0 by 120 degrees about the world's up, at its own elevation.
- Thomas, the same minute (`cmsg_01WS3kM3ZoUH1zM6HanT1et6RYKVrQit7epQTQoavCc4EX`): « Sinon je pense qu'il faut ajuster la position du soleil
  pour chaque zone »: the open-sky zones' suns are set zone by zone on sheets against the original (a row each in `kNativeSunZones`),
  his request of 2026-11-26 carried out over every zone.

## D-0327 - The drawn sun or moon follows the turned light; the eclipse never moves (Thomas, 2026-12-01)

I-0144 tranche 5j. Thomas, cited into the workstream's thread: « Il faut également déplacer l'astre dans le ciel en même temps que la
position physique du Soleil, sinon c'est bizarre et incohérent » and « A Irirhyll et Anor Londo il fait nuit, c'est donc la Lune » (09:30,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6PijFXLhKNQ8eoR1SMkp7uJ`), then « Ah oui la position de l'éclipse est artistique donc on y touche pas, c'est
pour les autres maps que je dis ça, soleil comme lune » (09:31, `cmsg_01WS3kM3ZoUH1zM6HanT1et6QKVZCNprav8C1pJp882gzd`). Supersedes
D-0325's « the drawn disc and the screen shafts unchanged ».

- Wherever the sun is turned (the zones' rows, by default the Peak; the turn tool; option 3), the drawn disc turns with it and the
  screen shafts aim at it; an eclipse sky (o008960, o008961) never moves.
- Irithyll and Anor Londo are lit by the moon; its drawn mesh is not found yet, so it does not follow (RESULT « Tranche 5j »).
- The disc keeps DS3's own offset to its light (at the Peak about 26 degrees below): raising it to the light is Thomas's, on sheets.

## D-0328 - The authored light under cover at 100 % by default; the Peak at 120 degrees confirmed; the Peak's disc raised to its light (Thomas, 2026-12-01)

I-0144 tranche 6. The coordinator asked Thomas three questions in the project chat (2026-12-01 18:41 Paris, the sheets of tranches 5j and 5g
attached): the authored light under trees and roofs at 100 % by default (the Road 29 to 48 for the original's 60, the Cathedral 16 to 28 for 35,
the Cemetery's black grass gone; back on D-0262's removal of the fills), the Peak's angle kept at 120 degrees, and the Peak's disc raised to its light.
Thomas, 18:42 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6G9Enhn2LvzZiAGdJtsxE1k`): « 1. Oui 2. Oui 3. Oui ».

- I-0144 5j's cover tool at dose 1 is the default with the rays, play sessions included: the light sets' fill lights (lights 1 to 3) and GB4's
  baked diffuse ambient added back on the main view's traced frames, the traced GI composed as before. `no-rt-cover-light.flag` (a bounded run) is
  the way back, `rt-cover-light-50.flag` the half dose. Supersedes D-0262 in part (its « no fill light, no baked ambient » for the main view's
  traced frames) and D-0313 where the sets' fills light the characters.
- The Peak's sun stays turned 120 degrees (D-0326 confirmed).
- A `yaw` sky's disc (the Peak's dome o328120 and its copy o531000) is turned onto its light's elevation too, about the horizontal through its
  row's origin, after the azimuth turn: the disc stands on the light that casts the shadows; the row's lower dome and moon tilt with it (one row).
  `rt-sun-disc-yaw-only.flag` (a bounded run) keeps DS3's own elevation. Supersedes D-0327's last clause.

## D-0329 - The Archdragon Peak's sun turned 45 degrees by default, in place of 120, under the cover (Thomas, 2026-12-02)

I-0144 tranche 6's rest. With D-0328's cover on, the Peak's view stood about 15 % above the original (120 degrees had been chosen at Y 100 before
the cover existed). Series `i144-pc1` (the turn tool's angles under the cover; RESULT « Tranche 6's rest »): the original 99.5 (relative relief
0.196), 120 degrees 114.7 (0.182), 45 degrees 107.5 (0.192), 60 108.7, 75 107.2, 90 108.3, 30 80.0 (the bonfire's view in the building's shade);
the stairs in full sun only at 120. The thread recommended 45 (08:51), then 120 when Thomas wrote « Perso je préfère les escaliers au soleil »
(08:55, `cmsg_01WS3kM3ZoUH1zM6HanT1et6CmRBkRWZHto54tZrRdEQz8`). Thomas, in the workstream's thread, 08:59
(`cmsg_01WS3kM3ZoUH1zM6HanT1et615av5WBSfXdtCefrb3mE22`): « Va pour 45° vas y si c'est le plus proche de l'original ».

- The Peak's row of `kNativeSunZones` turns light 0 of set 0 by 45 degrees about the world's up, at its own elevation; the drawn disc follows
  it (D-0327, D-0328's raise). Supersedes D-0326's angle and D-0328's second clause; the rest of D-0325 and D-0328 stands.

## D-0330 - A cutscene's view takes the original's sun casters; play keeps D-0316's (Thomas, 2026-12-02)

I-0144 tranche 6's rest. 32000010's hold 9 (cut 5, frame 140.2) stood at 125.9 for the original's 149.5: the temple behind the King is shaded
by the arena's own map pieces (`m32_00_00_00_0xxxxx`), which D-0316's rule adds to the traced sun's casters and the engine's category byte keeps
out of the original's (series `i144-h9c`, RESULT « Tranche 6's rest »; with them out 170.8). The coordinator put the choice to Thomas
(2026-12-02 17:17 Paris, `cmsg_01WS3kM3ZoUH1zM6HanT1et6VvR4p3Pq9ZEBPXJGGtojZ9`): 1 keep the real shade, 2 give the cutscenes the original's
shadows, play keeping the full ones; the coordinator recommended 2. Thomas, 19:09 Paris (`cmsg_01WS3kM3ZoUH1zM6HanT1et6AswETS84ezkHw8oc4gdA7v`):
« Ouais option 2 ».

- A cutscene's view takes the original's sun casters: the engine's bits, GB1.z on the traced sun where it drew (`rt-sun-masked.flag`'s
  state, in that view alone). In code (the pilot's reading of « the cutscenes »): a view whose ShadowParam key A names a cutscene file's area
  (`CutsceneArea`, D-0279's test); a cutscene act's map-keyed window (the ceremony 32000000 between cuts 20 and 35) is not yet covered
  (I-0144 RESULT). The main view in play and behind a menu keeps D-0316's rule (the Player menu views never took it). The share
  bit 32768 gives D-0316's rule back to a cutscene's view (a bounded run's comparison).

## D-0331 - The cutscenes' fill lights follow the common rule, no exception (Thomas, 2026-12-02)

I-0144 tranche 6 removed in code the cutscenes' provisional fills (D-0279's fill clause, D-0282): a cut's own light sets lose their
lights 1 to 3 as every set, the cover (D-0328) at dose 1 standing in on the pixels, none in the rays' hits (RESULT « Tranche 6 »,
the `cutfill` sheets). The coordinator asked Thomas for his agreement; Thomas, 2026-12-02 19:13 Paris, in the project chat
(`cmsg_01WS3kM3ZoUH1zM6HanT1et62DaK5DaZiqmjq5yWMff9aH`), its first point: « Ok ».

- The cutscenes have no lighting exception left: their fill lights follow the common rule (D-0262, D-0328). D-0279's fill clause and
  D-0282 are consumed; D-0279's sun clause (a cut whose ShadowParam names no light set: light 0 of the cut's own set) stands.

## D-0332 - The ROADMAP grouped by theme: all RT/PT in workstream 12, run by two lanes; materials in 13; E paused longer (Thomas, 2026-12-02 and 12-03)

Thomas, 2026-12-02 22:50 and 22:51 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6DLScZ6gtavZuNfxPHRVvRB`,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6Mw8jVYkEdkiCZ4qc2hkPWM`, relayed to the planning thread by id): « Tout ce qui concerne le RT/PT c'est
mieux de les mettre dans le chantier 12, pour pas trop s'éparpiller / Tout ce qui est matériaux donc textures etc, ça va dans le 13 »,
then « Oui bien sûr après tu peux en faire des sous-chantiers mais on regroupe tout par thème, c'est surtout ça ». Thomas, 2026-12-03
08:29 Paris, in the planning thread (`cmsg_01WS3kM3ZoUH1zM6HanT1et6PDRLxQt4yMhxtKgiiLuBop`): the open-gaps workstream « ne reprendra
pas. Il sera mis en pause un peu plus longtemps. On va se concentrer uniquement sur le chantier 12 », cut into sub-workstreams « et
que au moins 2 fils travaillent sur le chantier 12, sur des choses différentes bien sûr, sans se marcher dessus »; 08:31
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6Fu467Ny3qsnw5t8DMWHpL4`): today the organisation only, workstream 12 resumes on Friday at 05:00.

- Workstream 12 holds every RT/PT item: workstream 7's steps 4 to 7 and 13d moved in. Three sub-workstreams (the planning thread's
  cut, from the coordinator's proposal of 2026-12-02): 12.1 light and fog (I-0144 continued: tranche 6's rest, the cutscenes'
  lighting I-0141 left, the emissive sources, the zones' tour), 12.2 the RT picture's leftovers (Ray Reconstruction's noise, NRD,
  the probes, R11b's costs, frame generation; a new investigation), 12.3 the PT traces everything (after 12.2).
- Workstream 13 holds the materials and textures; 13a to 13c are the matter, their traced transport 12.3's.
- Two lanes, a thread each: A on 12.1, B on 12.2 then 12.3; each with its own files, branch, build folder and run labels, the PC
  shared through the coordinator's slots, one merge at a time ([ROADMAP](../.project/ROADMAP.md) 12, with each lane's brief).
- E (workstream 5) is paused until Thomas's word, with its share of 32000010's storm state. D-0248's 50 % stop named E; asked which
  lane stops in its place, Thomas, 2026-12-03 08:39 Paris (`cmsg_01WS3kM3ZoUH1zM6HanT1et66KTuN4JgwAnurg4XHSKa41`): « Aucun
  s'arrêtera exceptionnellement »: at 50 % no lane stops; the 90 % slow-down and the 99 % pause stand.

## D-0333 - The traced fog is a modern medium of its own, the original's art direction kept, not its numbers (Thomas, 2026-12-04)

Thomas, 2026-12-04 06:59 and 07:00 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et63EZHCmqQT3eUv6wqVuxDpt`,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6BNA2G4pYmcBrTF23w99YfU`, relayed to lane A by id), on Archdragon Peak's bridge fog (`crop-bridge-br4.png`):
« Le brouillard va rester moche ou il va changer ? », then « Faut pas juste recopier l'original, faut créer un meilleur matériau, plus
beau, plus moderne. Le truc à copier à la limite c'est l'artistique ». Context: lane A had just measured 34010010 darker than the
original because the traced fog scatters almost nothing in its dark cathedral, where DS3's composite fog gives the original's bluish
veil (I-0144 « 12.1, 34010010 darker »).

- The traced fog (D-0320) is not tuned to reproduce the original's fog numerically: it is worked as a better, more modern participating
  medium (its density, its scattering, its colour, its light), and what is kept from the original is the art direction: each place's
  mood, the veil's colour and where it lies, how far one sees.
- The original stays the reference for that intent on the sheets beside it (D-0181), not a target to match by luma; Thomas picks the
  default on the sheets (12.1).

## D-0334 - Artistic carte blanche: finished render proposals, not step-by-step questions (Thomas, 2026-12-04)

Thomas, 2026-12-04 07:03 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et62BKVBmA8bU3At5KcMpFiPT`, relayed to lane A by id):
« N'hésitez pas à me faire des propositions de rendu plutôt que de me demander étape par étape lors du processus de création. Vous
avez carte blanche concrètement. Oui je sais ça implique des décisions, une autonomie, de la création avec un aspect artistique mais
n'ayez pas peur d'oser ».

- In the picture's creative work (the traced fog's medium under D-0333, the light, the materials' look), the pilots design, choose and
  build on their own, artistic choices included, and bring Thomas finished render proposals (sheets beside the original), not a
  question at each step.
- A default that changes the game's picture still goes to Thomas on a sheet before it becomes the default (the coordinator's reading,
  to be confirmed by him); the test flags and the work in progress need no question.

Thomas, 2026-12-04 07:06 Paris (`cmsg_01WS3kM3ZoUH1zM6HanT1et6QSYvRnJm6tWS16Xy5VZ9vN`, relayed by id): « Ah! Oui, c'est un remaster
mais on peut se permettre des libertés, moi même j'en ai demandé avec la colorimétrie similaire à ER plutôt que le grisâtre original.
Mais en option ».

- Liberties with the original are allowed; a strong departure from its look (as the Elden Ring-like colour preset) is an option the
  player chooses, the default staying close to the original's art direction.

Thomas, 2026-12-04 07:10 Paris (`cmsg_01WS3kM3ZoUH1zM6HanT1et6JDdZBajCatJ4mubgqMt1uA`, relayed by id): « Concrètement les
cinématiques je préfère la fidélité (sans pour autant effacer nos effets et materiaux modernes), en jeu par contre on peut s'offrir plus
de libertés ».

- Cutscenes: fidelity to the original's picture (framing, mood, light's direction), the modern effects and materials kept; play: more
  liberties (a medium, a light, a look of our own).

## D-0335 - The traced fog's place reference (M2) becomes the default once the bridge confirms it; the local lights in the medium a play option (Thomas, 2026-12-04)

Thomas, 2026-12-04 10:35 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6QsXfrLdUUxLyX74ssEgcX5`, relayed to lane A by id), on
`c34/sheet-medium-proposal.png` (34010010's four held moments: the original, today, M2, M2 with the local lights): « Oui M2 est bien. Les
lumières locales c'est quoi exactement ? ». Lane A's proposal (10:35, in its thread): M2 the default everywhere, cutscenes and play, once the
Peak bridge confirms it in play; the local lights in the medium an option over it in play. Thomas, 10:36 Paris
(`cmsg_01WS3kM3ZoUH1zM6HanT1et65t4vMNd5jcxEC2hrxKQW4d`): « Oui d'accord ».

- The traced fog's colour takes the place's own reference light (I-0144 12.1 step 3, M2, today `rt-fog-place.flag`) by default, in
  cutscenes and in play, after the bridge's run shows it in play; D-0320's albedo bound 1 gives way to M2's (16) with it.
- The local lights in the medium (`rt-fog-local.flag`) become a play option at a dose to find (too bright at the physical dose on
  34010010); cutscenes keep the default (D-0334).

## D-0336 - The local lights in the traced fog's medium on by default in play at their physical dose; cutscenes M2 alone (Thomas, 2026-12-04)

Thomas, 2026-12-04 10:38 Paris, in the project chat, on 34010010's M2 with the local lights: « En vrai c'est mieux avec lumières locales, la
fenêtre là c'est bien », then « Oui » to the coordinator's plan (the local lights at a tuned dose the play's default target, a sheet for
him). On `c34/sheet-medium-dose.png` and `c34/sheet-medium-dose-p5.png` (the doses 1, 1/2, 1/4, 1/8; lane A's recommendation 1/2, the
window's shaft visible, the rest +3 to +12 over the original; 1/4 the original's level), the coordinator's recommendation of 1/2
(`cmsg_01WS3kM3ZoUH1zM6HanT1et651s3WpuH56AaKtwQADq8g6`), Thomas, 11:34 Paris (`cmsg_01WS3kM3ZoUH1zM6HanT1et64xBpWsiqudz87WstBSAuWu`): « Oui », then 11:35
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6UpvTW98AkeUFrCsTBvBUBR`): « Non 1/1 plutôt ».

- In play the local lights enter the traced fog's medium by default (fog_solve's FogLocal term), at their physical dose
  (`kRtFogLocalPlayDose` 0, the dose 2^0), over M2 (D-0335); `no-rt-fog-local.flag` (a bounded run's test tool) the way back.
- A cutscene's view (its key A a cutscene file's area, D-0330's test) keeps M2 alone (D-0334: faithful); `rt-fog-local.flag` keeps the
  local lights there too, a test tool; `rt-fog-local-100`, `-50`, `-25`, `-12.flag` the dose's test tools.

## D-0337 - Every run in a borderless window, whatever the screen (Thomas, 2026-12-05)

Thomas, 2026-12-05 01:52 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6A5RyjDeNWWSxgPXCMJm2NN`, relayed to lane A by id), after the
correction of the seven-view hue table (the original's window measured with its white title bar): « Faudrait faire vos runs en
borderless window désormais, à noter dans le workflow. Peu importe l'écran utilisé »; 01:53
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6GiS9FJ8NCb5HGA2nWSoru5`): « Normalement le robot des fils passe, Windows reste actif en borderless », then
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6UJCfGS6ypDWcsgMEMpsNVN`) « Je pense ».

- Every live run of the native (measures, witnesses, start checks, tours) runs in a borderless window (`borderless.flag` with the
  runner's full-screen mode at the screen's resolution: under `ScreenMode=WINDOW` the flag does nothing, I-0144 step 10), on whichever
  screen the run uses; the runners' keys and captures work there and Windows stays usable (Thomas's expectation, to check on the
  first such run).
- The original has no borderless mode (D-0309): it stays in its window, measured on its client area (the 31 rows of title bar and the
  8 columns of frame cropped), until Thomas decides whether a runner may take its window's frame off (a window style, not the
  executable, D-0272).
- Completed 2026-12-05 03:43 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6TYXTCpc9xErSAifEpPw3ku`, relayed to lane A by id),
  answering the coordinator's proposal to take the original's frame off by a window style after the launch: « Oui pour l'original du
  coup m, chez nous pas besoin ». The runner takes the original's caption and frame off once its window is placed (Pilot-Game
  `-Action unframe` from `Run-AlphaCast -Borderless`: Windows' window styles, the window set at the screen's size; nothing in the
  game changed), so both modes are captured alike; the native keeps its own borderless mode.
- Runs recorded before this decision keep their windowed captures, measured on the client area.

## D-0338 - In cutscenes, the traced rays' hits without the sun (Thomas, 2026-12-05)

Thomas, 2026-12-05 13:00 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6FDCt9xwLzZJaUYKWWNGiES`, relayed to lane A by id),
answering the A/B put to him with the sheets `sheet-vsh-32000010.jpg` and `sheet-vsh-32000020.jpg` (I-0144 RESULT « m32's veils: the sun
at the traced hits »): « Oui A ».

- m32's veils (I-0141 tranches 28 to 35, Thomas « trop clairs » 11-23, status quo 11-24) are mostly the sun bounced by the traced light
  onto the characters and the foreground; with the hits' sun out (the share variant's bit 256), the native meets the original within
  2.5 of luma at 32000010's cuts 1 and 5 and 32000020's cut 4; 3.1 at 32000010's cut 4, 3.5 at 32000020's cut 2 and 10.5 at its
  cut 3 (i144-vsh, i144-vsi; corrected 2026-12-05 on Thomas's « Tu peux corriger le log », `cmsg_01WS3kM3ZoUH1zM6HanT1et6Gb2Y8sTtmPdqG3LadEDZMW`,
  after the veils' integrity review).
- A cutscene's frame (the frame's `rt_cutscene`, as D-0336: a cutscene's view or a Remo cutscene playing) traces its hits without the
  sun: `kRtReflectHitNoSun` on the passes bit 256 reaches (the GI's rays, the specular's on NRD's frames, the cache's update, the path
  integrator's), the pixels' own direct sun kept. Play is unchanged.
- The way back is `rt-hit-sun-cutscene.flag` (a bounded run's test tool): the cutscenes' hits keep the sun (the look before this
  decision).

## D-0339 - Finish the traced fog whole: its matter and its amount, freely (Thomas, 2026-12-05)

Thomas, 2026-12-05 in the project chat, after step 4's sheets (I-0144 « Step 4 »): 17:29 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6Aopj9PVGwnRrT7z8iKkFfb`)
« Notre version est bien, par contre l'arrière plan, le château, est comme voilé, bizarre / Mais les ombres sont carrément mieux chez
nous par exemple »; 17:30 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6CftjAZnuncz7QovijNkfTc`) « La route aussi, première scène »; 17:34
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6NgaWEmrm9EEZ3m8SYnvn9u`) « Ok, donc faudrait terminer le brouillard au complet, matière, quantité / Et
comme dit, vous avez carte blanche, vous pouvez oser, me proposer ».

- 12.1 does not close before the traced fog is finished whole: its matter (I-0144 tranche 5m, stopped on 2026-11-30 as too faint,
  its code behind test flags) taken up again with a clear effect, and its amount, which may leave DS3's own records (the distance and
  height terms, x1 under D-0320) where the picture gains: the far veil Thomas sees at the High Wall's castle and the Road's first view
  is the first case.
- Under D-0334 (carte blanche, bold proposals): finished renders behind a flag, put to Thomas on sheets beside the original and the
  current default; a new default only on his word. Cutscenes stay faithful (D-0334).
- 2026-12-06, F7 a default: the coordinator asked Thomas (04:42 Paris) whether the Road's veil fix (F7, DS3's Contrast in the traced fog,
  I-0144 « D-0339 F7 ») becomes the default; Thomas, 05:53 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6DWx691H6HCEqUQfVgdgmua`): « Oui par défaut ».
  F7 is on wherever the traced fog is, `no-rt-fog-contrast.flag` the way back (a bounded run's flag); none in a cutscene's frame.
- 2026-12-06, the mist normal a default: the final mist sheets (I-0144 `i144-fm14` to `fm16`: the current default, normal, strong)
  put to Thomas by the coordinator; Thomas, 11:04 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6SBzJYSfLnDucpZqQMTZYy8`) « Oui normal mais elle reste
  fine et faible », then (`cmsg_01WS3kM3ZoUH1zM6HanT1et6PaxA1k2SCDeGxc9wuCt92h`) « Dans son aspect », and 11:05
  (`cmsg_01WS3kM3ZoUH1zM6HanT1et6G5qieJCPfXfC1S3CTFHD8Q`) « Elle est trop fine justement, c'est encore la même que le jeu original.
  L'éclairage par contre me convient »: the normal level (`kRtFogMistDefault` 1) on wherever the traced fog is, `no-rt-fog-mist.flag`
  the way back, none in a cutscene's frame; its look still too thin, too close to the original's: a mist with a visible matter of its
  own (contrasted wisps, a density varying in space, a denser layer on the ground), without the strong level's milky far veil, is
  12.1's next step. Its light suits him.
- 2026-12-06, F7 in the cutscenes too (the final review's M1 of 12.1's checkpoint): the coordinator asked Thomas (12:02 Paris,
  `cmsg_01WS3kM3ZoUH1zM6HanT1et6GgPPtEfXGbbb4NnN8SyaSa`) whether F7, on in play and withheld in the cutscenes, goes on in them too, since
  it reproduces the original's own composite; Thomas, 12:02 (`cmsg_01WS3kM3ZoUH1zM6HanT1et689wy7DNTV43a1KJDjixCez`): « Oui ». F7 is on in a
  cutscene's frame as in play (RtFogDustMode keeps its bit alone there; the other proposals stay out of the cutscenes, D-0334), the way back
  unchanged.
- 2026-12-06, the mist by place (F3 v3, the fog banks): shown the banks beside the original and the default (`sheet-mist-v3-*.jpg`,
  `film-mist-v3-*.mp4`, the thread's message `cmsg_01WS3kM3ZoUH1zM6HanT1et6TAHR3AiyzPGsiKjWfGwNtB`), Thomas, 14:55
  (`cmsg_01WS3kM3ZoUH1zM6HanT1et6PCFKVRJgTKBSCASjsFoNQZ`): « Brume 3 dans la road et brume 1 au haut mur ». The mist's level becomes a
  place's choice: the banks (level 3) at the Road of Sacrifices, the normal mist (level 1) at the High Wall; the other places proposed to
  him on sheets, level 1 until he chooses.
  Shown the Road's walk film (`film-mist-place-road-walk.mp4`), Thomas kept it, 16:41 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6CpWhGW4aUiChXWN5LwCvLj`):
  « Ok, pareil ». Asked (`cmsg_01WS3kM3ZoUH1zM6HanT1et6WxYCVV9RbdURVdhbZQeNfj`) whether Farron Keep keeps the banks (the Road's map m33_00,
  one key at both bonfires) and the other places level 1 (their sheets `sheet-mist-place-*.jpg`: little difference from the bonfires),
  Thomas, 17:19 (`cmsg_01WS3kM3ZoUH1zM6HanT1et64if6og6ZbFUMUT1kEKQJkC`): « Ouais d'accord avec vous ». The banks at the Road and Farron
  Keep, level 1 everywhere else (the default's). Not in his words: the banks and the mist none under a roof (`7798cdd79`, `2408ccc32`,
  the validated witness I-0113 gap 2's cause), shown to him on `sheet-mist-under-roof-firelink.jpg` 2026-12-06 17:40 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6VFtgXiMVvFNsKT55bHMLHW`); Thomas, 18:06
  (`cmsg_01WS3kM3ZoUH1zM6HanT1et6Bmi1SdLGazVWT5KSwMTiSc`): « On corrige oui ».

## D-0340 - An unpacked copy of the game outside its folder, for DSMapStudio and the other tools (Thomas, 2026-12-06)

Thomas, 2026-12-06 11:10 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6XgcMPaw4dEyEtJmvVREbhL`, relayed to the DSMapStudio
thread by id), answering the coordinator's « On fait la copie dépaquetée pour DSMapStudio ? » after his own « Bah non c'est pas bon puisque
vous êtes dehors » (`cmsg_01WS3kM3ZoUH1zM6HanT1et66qeA6fDtVAHjEbWcfj6M1R`: the Grand Archives' teleport points fell outside): « Oui faites,
ce sera plus simple à l'avenir ».

- The game's archives are unpacked into a copy OUTSIDE the game folder, `C:/Users/User/Tools/DS3-Decompilation/game-unpacked`, by
  `tools/Unpack-GameCopy.ps1` (the project's BinderTool 0.5.2 extractor, pinned, with UXM's DS3 dictionary pinned by hash; UXM's layout).
  The game folder is only read: never unpacked in place, patched or written (D-0116, D-0272 unchanged); the script checks it before and after
  (its files by hash, the seven BDTs by size and write time). No executable is copied (an empty placeholder names the game for DSMapStudio).
- The tools that need loose files (DSMapStudio first; esdtool and DarkScript3 when used) read that copy; DSMapStudio's project folder is apart from it, so nothing it saves lands in the copy.
  The copy is for reading (teleport points on a floor and inside rooms, the maps' parts, the scripts); a modded file never goes back into
  the game folder.
- The copy holds licensed bytes: it stays outside the repository and the evidence store, never redistributed. A game update means a new copy.

## D-0341 - The effect cards on by default at both levels, a part of the reflections (Thomas, 2026-12-06)

Thomas, 2026-12-06 14:56 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et65B1W4y4FETueAJ3fL98PWh`), answering the coordinator's
« On les active en PT seulement ? » after I-0149 T5b's sheet (`t5/sheet-t5b-puddle.png`) and cost (4.0 ms at RT, 2.6 to 2.8 ms at PT):
« RT aussi »; then (`cmsg_01WS3kM3ZoUH1zM6HanT1et62a1b2Qmx787PZmdcPfZy3G`) « RT chez nous c'est Ombres, reflets, ambiant » and
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6MhtNALzJLcCui5QLgMRZM9`) « Comme cyberpunk ».

- The effect cards (I-0149 T5a and T5b: the classic effects and E07's GPU particles in the specular rays) are on by default at the PT
  level and the RT level, play sessions included; `no-rt-effects.flag` (a bounded run's test tool) the way back.
- At the RT level they belong to the Reflections sub-setting (the RT level being Shadows, Reflections and Ambient lighting, as Cyberpunk
  2077's menu): they enter the reflected rays alone. Their place in Reflections' Medium and Low comes with those levels' own values and
  menu rows (workstream 15, I-0149 « Next » 2); until then they run at every Reflections level.

## D-0342 - Skin's traced subsurface (I-0149 T6c) after the PT level's default switch; T6 is translucency alone (Thomas, 2026-12-07; the coordinator on his delegation, 2026-12-06)

Thomas, 2026-12-06 18:06 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6WNhYPr6CMXDJfZsFEbQHRT`, relayed to lane B by id),
before going to sleep, delegating to the coordinator the evening's choices: « Je vais dormir, choisis à ma place ». That this covers lane
B's later question is the coordinator's reading, not his words. Lane B asked him afterwards (its thread, 19:41 Paris) « T6c plus tard »
or « T6c maintenant », on a
reading of DS3's skin blur (I-0149 DESIGN « T6c, what it would change »): a screen-space blur, 17 taps a direction, the material's
profile, which at the PT level already runs on the integrator's light, direct and indirect; a traced gather would only correct the
screen's errors (silhouettes, parts hidden from the camera, distant faces), at about eight surface probes a skin pixel and a change
to the lighting pass that lane A also changes. The coordinator chose for him, 19:41 Paris: « T6c plus tard ».

- I-0149's T6 is translucency alone: T6a (the back-light at the pixel) and T6b (at the paths' hits). Skin's traced subsurface (T6c)
  waits for the PT level's default switch, and is built only if a sheet of skin at the PT level (a still close-up, a silhouette lit
  from behind) shows the screen blur's errors.
- A cut to Thomas's 12.3 scope (« skin and leaves », DESIGN §8). Thomas confirmed it in his own words, 2026-12-07 00:23 Paris, in lane
  B's thread (`cmsg_01WS3kM3ZoUH1zM6HanT1et61eF8q35YumT5UzEjrvgDLq`): « T6c plus tard ».

## D-0343 - Sparing the weekly limit, quality unchanged: the start kit, an earlier handoff, the effort by thread, the delegation's grain, size targets (Thomas, 2026-12-07)

Thomas, 2026-12-07 00:33 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6H3A5PGbRyGW1s1FzL4e6Yx`): « Tu peux lancer une
étude sur comment limiter et économiser l'utilisation de tokens? Dans notre projet. Pour la limite hebdo ». The study thread's report,
[`.project/studies/usage-limit/STUDY.md`](../.project/studies/usage-limit/STUDY.md) (read-only study; Anthropic's documentation and
prices read 2026-12-07, its « Sources »), listed five points that touch his rules; Thomas, 00:56 Paris, in the project chat, relayed
to the study thread by id (`cmsg_01WS3kM3ZoUH1zM6HanT1et66jze7t65pvxuntAB7ALirj`): « J'ai approuvé les 5 ».

- **The start kit.** A fresh thread, and every thread after a context compression, reads [THREAD-RULES](../.project/THREAD-RULES.md)
  (each rule that binds every thread in one line, with its source), STATE's resume rows, its lane's workstream section of ROADMAP
  and the IN-FORCE themes its work touches; INDEX, the mandate and the rest of WORKFLOW, ROADMAP and IN-FORCE when a question needs
  them, and always the WORKFLOW section and skill a step names before that step (skill `resume-thread`). It replaces the six-file
  reread of 2026-10-09 (about 139 KB, some 40,000 tokens, carried in every later request of the thread). THREAD-RULES changes in the
  commit that changes a rule it digests; the full texts win.
- **An earlier handoff.** A thread changes at every clean checkpoint (D-0215) and at the latest at the first clean checkpoint past
  about 200,000 tokens of context, never during a run: every request re-reads the whole conversation.
- **The effort by thread.** Opus 5.5 pilots at high effort for design, diagnosis and interpretation, at medium for a thread that only
  merges, cleans the documentation or studies documents (D-0245's effort clause). On Opus 5.5 an effort change keeps the prompt cache.
- **The delegation's grain.** Sonnet 5.5 takes the mechanical work that is long or verbose (journals, evidence, censuses, batches,
  sweeps); a check of two or three commands the thread runs itself, a subagent starting from nothing (D-0312's « all it can »).
- **Size targets.** An investigation's RESULT past 200 KB is split by tranche (a short `RESULT.md` index, one file per tranche) and a
  script past 60 KB into a shared module and short runners, by the lane that owns them at a clean checkpoint, never while a series
  calls them; `Test-Project` gets their warning with the first split. First: I-0144's RESULT (855 KB), `Run-I144Fog.ps1` (148 KB)
  and `Run-I144Step10.ps1` (79 KB), lane A's.
- Unchanged: the reviews (D-0198, D-0268, D-0283), Fable on his word (D-0198), the weekly limit's thresholds (D-0248, D-0292).

## D-0344 - The colour grading's two LUTs blended over the fade by default (Thomas, 2026-12-07)

Thomas, 2026-12-07 12:50 Paris, in this thread (`cmsg_01WS3kM3ZoUH1zM6HanT1et6H7hdpVDVNyrDXxkE2RxN4W`), to the question « j'active le
mélange des LUT d'étalonnage par défaut ? » with the sheet `s10-blend-sheet.jpg` (I-0144 RESULT-12): « Oui vas y ».

- While the ColorGrading keys fade (0 < weight < 1), the native grading volume is the fade's « from » strip blended toward its « to »
  strip by the weight, as the original's LutBlend2DTo3DCs (FUN_1400E5110, read); the one-frame LUT switch at the fade's end is gone
  (the walked Road → m31 border, `walkblend`). `no-grading-lut-blend.flag` is the way back (word 1's strip, the switch); the former
  opt-in `grading-lut-blend.flag` is retired (refused with a row).

## D-0345 - The runs on D:, their raw frames rotated after 2 days; the runs' leftover temporary files removed (Thomas, 2026-12-08; amends D-0260)

C: fell to 6.9 GB free and blocked both lanes' builds and runs. The read-only study of the disk (the disk study thread, 2026-12-08, its report
[`.project/studies/disk-c/REPORT.md`](../.project/studies/disk-c/REPORT.md)) found 334 GB of the runs' raw frames written from 12-04 to 12-08 (some 80 GB a day,
I-0149 and I-0144), which D-0260's rotation keeps 7 days (a dry run that morning would have freed 0.3 GB; 72 GB at 3 days, 242 GB at
1), and 1,564 files `%TEMP%\DL<hex>.tmp` of 10 MiB of zeros, 15.3 GB: one a run since 11-30, the count equal each day to the runs'
folders (233 of 233 on 12-01, 319 of 319 on 12-05), `DarkSoulsIII.exe` importing `GetTempFileNameW` (the game creates it and keeps
it when the runner stops its process: plausible, not proven). To the report's « passer la rétention des images brutes à 1 ou 2 jours
en modifiant D-0260, et que le lanceur supprime son `DL*.tmp` à chaque fin de run », Thomas, 2026-12-08 05:20 Paris, in that thread
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6WdPRGnS1zay6rxArumMkFJ`): « Oui je veux bien modifier »; the coordinator's advice in the project chat
was 2 days. Then (05:20): « ER reste dans C/ » (Elden Ring is not moved).

- `scripts/Clear-DiskCache.ps1` rotates the runs' raw frames older than 2 days (`-RawDays 2`, was 7), the `.r10g10b10a2`, `.rg16f`
  and `.r8` frames counted with the others; a run whose frames a later analysis reads gets a `keep.txt`; everything D-0260 spares is still spared (links, reports, `keep.txt`, `rotation-keep.txt`, protected
  folders).
- `scripts/Remove-GameTempFiles.ps1` deletes only a file of the user's TEMP named `DL<hex>.tmp`, exactly 10,485,760 bytes and all zeros (read
  whole first), never while the game runs: `Run-StartupTrace.ps1` calls it once its game is gone for the files created since its
  launch (its line in the run's `game-temp.txt`), `Clear-DiskCache.ps1` for any such file older than 10 minutes (counted in its dry
  run, not audited: zeros).
- The deletions that morning, a separate yes: the auto mode refused the rotation on the rule's yes alone. Thomas, 05:22 Paris
  (`cmsg_01WS3kM3ZoUH1zM6HanT1et67B8fGo3hDgG1FGKdG2BGV7`): « J'approuve tout sauf pour ER qui reste dans C/, j'approuve aussi les
  suppressions effectuées par toi », and 05:24 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6369K5c11B83LurLMe3kNQh`): « Oui tu peux supprimer ». The
  rotation at 2 days and the report's items 4, 5, 7 and 13 were run (EVIDENCE-RETENTION `disk_cleanup_20261208`, the exact account):
  about 241 GB deleted and, at the same time, the compression below; C: 267.5 GB free at 05:39 Paris (6.9 before). The items whose column says Thomas (Windows settings, Steam, his applications, the app's transcripts) stay his; the NVIDIA
  app's UpdateFramework (its plugins and catalogue, not only downloads), the Ghidra copies in Downloads (his GUI may run from them),
  the Claude scratchpads (live sessions) and the archive of October-November runs to D: were left.
- The journals compressed. To the report's NTFS compression of the closed runs' text files (~80 GB), Thomas, 2026-12-08 05:21 Paris
  (`cmsg_01WS3kM3ZoUH1zM6HanT1et66LAEBeqpjkJ8h8ymJupXyE`): « Et tu peux compresser les journaux ». `scripts/Compress-EvidenceText.ps1`
  compresses in place with `compact.exe` the text files (.jsonl .json .txt .csv .log .tsv .h, 64 KiB or more, not written for a day)
  of the store and of `D:/DS3_evidences`, without marking folders: same paths, names and bytes for every reader, unlike the 2026-11-17
  gzip that renamed the journals and broke builds; `compact /u` undoes it. Its first run that morning reported at most 9,480 of the
  20,049 files (82 GB in all; counted by compact's exit code, which hides a failed file: 8,572 found compressed afterwards) before a
  lane's build stopped it (it stops when a compiler or the game starts); it is resumed by hand when the
  PC is free.
- The runs on D: (397 GB free that morning). To the coordinator's « écrire désormais les images brutes des runs sur D: » in the project
  chat, Thomas, 2026-12-08 05:26 Paris (`cmsg_01WS3kM3ZoUH1zM6HanT1et6K9jhQEvbxMggtYUePoidNh`): « Ah oui pas bête de les mettre sur D: ».
  The native module writes its raw frames next to the run's pictures, so `Run-StartupTrace.ps1` makes the whole run folder on
  `D:/DS3_evidences/I-0066/artifacts/<run>` and a junction to it at its usual place in the evidence store: every reader keeps its
  path, and the run's PNG, journals and sheets go to D: with the frames (the store stays C:'s `DS3_evidences`, its links unchanged).
  On C: with `-RunFolderOnC`, or with a warning when D: is missing, not a fixed NTFS drive or under 20 GB free; the folder used is
  written to the run's `run-folder.txt`. `Clear-DiskCache.ps1` reads `D:/DS3_evidences` under the same relative paths (the junctions
  themselves are skipped) and reports D:'s free space; Session-Start reports D: and asks for the rotation under 100 GB free there too;
  `tools/Backup-Repo.ps1` copies `D:/DS3_evidences` as its own pair, without the raw frames (robocopy's `/XJ` skips the junctions;
  with its default destination on D: that copy guards against a deletion, not against D: failing). `baseline.json` gains `run_folder`
  and `run_folder_fallback`. A PowerShell `-Recurse`
  started above a run folder does not enter the junction (Python and a walk started at the run folder do); the existing run folders
  stay where they are. D: is a SATA SSD where C: is NVMe and the module writes each raw frame synchronously: a timing compared
  across this change is first checked by a pair of the same run with and without `-RunFolderOnC` (not measured, D-0227).

## D-0346 - The PT is one choice, the RT setting's Ultra: no levels and no sub-settings of its own (Thomas, 2026-12-08)

Thomas, in the project chat (2026-12-08 06:27 and 06:28 Paris, his words, cited to lane B by the coordinator by their ids,
`cmsg_01WS3kM3ZoUH1zM6HanT1et68xmaCRksrmBJyraibYs1Wz` and `cmsg_01WS3kM3ZoUH1zM6HanT1et6F8C5tEXGk9C7MRSfkjvJDC`): « Le PT n'a pas de
niveau, que le RT, idem pour les 3 sous réglages », then « Le PT c'est déjà le réglage Ultra en soit ». The RT setting has its
levels (Low, Medium, High, workstream 15's presets) and its three sub-settings (the RT lighting, the shadows, the reflections:
I-0149 T3's backend keys, their menu rows at workstream 15); the PT has neither: it is a single choice, in itself the RT setting's
Ultra, where everything is traced (I-0149, ROADMAP 12.3). It sharpens the 2026-11-25 words « the PT the mode above them »
([archive](../.project/archive/2026-11-26/ROADMAP-workstream-15.md)). The records' « the PT level » names that choice. Open, to
confirm with Thomas at workstream 15: his 2026-11-26 02:03 words put the rays a pixel and the bounces in the advanced settings « at
the RT and the PT levels »; whether the PT keeps those two advanced values is not settled by these words.

## D-0347 - The built-in light sets' sun as the original's: the engine's casters and the class-0 mask, by default (Thomas, 2026-12-08)

Thomas, 2026-12-08 09:11 Paris, in lane A's thread (`cmsg_01WS3kM3ZoUH1zM6HanT1et6FuAxoqwZyc27AKWCzu76EK`), to the question « est-ce
que je fais de la règle « soleil intégré + masque de classe 0 (GB1.z) » le comportement par défaut, à la place de
`rt-sun-builtin.flag` ? » with the census and its sheets (I-0144 RESULT-15, `g1-*` and `g2-*`): « Oui ».

- A pixel whose light set is the engine's built-in record (a key {area, -1} no act overrides: Smouldering Lake's lava, the
  Handmaid's chair, 16 other models seen) meets the engine's sun casters alone, not D-0316's added ones, and takes the original's
  stencil-class-0 mask on that light (GB1.z x FC_Mult.z + FC_Add.z, where D-0316's composite override drops it), as the original
  shadows it. D-0316 unchanged for every other set. `i144-g3`: the lava 228 to 232 (the original 227 to 229, 152 to 155 before),
  the chair's witness PASS 46.7; the RtSun zone +0.15 ms at the lava.
- `no-rt-sun-builtin.flag` is the way back (a bounded run's test tool); `rt-sun-builtin.flag` retired. Refused beside the path
  integrator (`rt-path.flag`, whose pixel sun meets every caster): its own treatment of these sets is open.
- The census covers the areas the runs on record visited; an area never run natively may hold another such key.
- Open (RESULT-15 « Leads left »): the rule assumes a built-in pixel is stencil class 0 (the chair's; a class-0x10 pixel would be
  darkened where the original lights it, its writer unknown); the mask's double rounding where the foliage share makes w fractional
  (under one step of 255, unmeasured, told Thomas at the merge); the reflections, GI and paths still meet every caster for these sets.

## D-0348 - The fog's sun stopped by the alpha-tested cards; no mist at Archdragon Peak; the Road's trees keep their traced shade (Thomas, 2026-12-08)

Thomas, 2026-12-08 16:30 Paris, in lane A's thread (`cmsg_01WS3kM3ZoUH1zM6HanT1et6SRYJqZwJbsBusW7N2JA6X2`): « 1 B oui », to the
two choices put at 16:09 (I-0144 RESULT-17 « Where it stands », sheets `s14-road/road-sheet.jpg` and `peak-sheet.jpg`) and the
waiting sheet `s13-haze/h7-sheet.jpg` (RESULT-16 « Where it stands »).

- « oui »: the traced fog's sun stops at every alpha-tested card (the surfaces' sun pass unchanged, D-0318's 0.8 a card there):
  the Road's square of lit haze becomes shafts through the canopy's gaps. `rt-fog-sun-cards-pass.flag` the way back (a bounded
  run's test tool).
- « 1 »: the Road of Sacrifices keeps the two map-piece trees (`m33_00_00_00_331003`, `331004`) in the sun's casters, as D-0316
  traces every caster: their trunks' and limbs' shade is real, the Road stays under the original on census96's ring (the original's cascades do
  not draw them): 12.9 luma under before « oui » (`i144-r1`), 15.8 under with it (`i144-r6`, 53.7 against 69.5; I-0144 RESULT-17). No exception to D-0316.
- « B »: no mist at Archdragon Peak (m32_00): a row of the mist by place (D-0339) at none there, the level 1 elsewhere
  unchanged; its veil made +4.8 of the Peak's +5.6 over the original. D-0329's turned sun unchanged.

## D-0349 - The PT level's default switches to the integrator, with the cover traced and shadowed (Thomas, 2026-12-09)

Thomas, 2026-12-09 04:27 Paris, in lane B's thread (`cmsg_01WS3kM3ZoUH1zM6HanT1et6PpawQS3WsDetv9ivKu1L1y`): « Pour l'instant bascule »,
to the sheet posted 2026-12-08 at about 20:30 (I-0149 [RESULT-09-SWITCH](../investigations/I-0149-pt-traces-everything/RESULT-09-SWITCH.md),
`planche-bascule-pt.png`) and its three choices (« bascule », « bascule mais dose plus forte », « on garde »).

- The PT level's default becomes I-0149's integrator (one path, option b, T4's dielectrics, T6's translucency), with the cover's
  fills traced and shadowed, which the integrator requires (`rt-fill-traced`, `rt-cover-shadowed` today). At the sheet's views the
  integrator's own share of the mean was 0.2 of 255 at most and the GPU frame at m30 30.1 ms against 19.9; the darkening (the Road
  −10.5, Firelink −7.9 of 255) is the shadowed cover's. The cover's dose unchanged (« bascule », not « dose plus forte »).
- « Pour l'instant »: the choice may be revisited on his eye in play; the dose of the cover is the named remedy if too dark.
- The chain the integrator replaces at the PT level (the sun's pass, `pt`, the GI, trace_hit) goes off in the switch's own tranche,
  without adapters (Thomas, 2026-11-12: no bridge keeping an old pass beside the new chain); the RT level and its cover unchanged.

## D-0350 - Irithyll without the mist and the cover at half dose; the Painted World of Ariandel the same, its effect lights on the original's casters (Thomas, 2026-12-09)

Thomas, 2026-12-09 05:06 Paris, in lane A's thread (`cmsg_01WS3kM3ZoUH1zM6HanT1et6XafuSyedMSVAuioDppVFut`): « Je suis ta recommandation », to
the three choices put on 2026-12-09 00:05 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6MVCr5FQ2GrHrdM3pLEBwfu`; I-0144 RESULT-18 « For Thomas », sheets
`s18-zones/sheet-*-candidate.jpg`), the recommendation « oui aux trois, avec 1 limité à la chapelle ».

- Irithyll (m37_00): no mist (D-0339's level 1 there) and the cover (D-0328) at dose 0.5: +9.0 to +2.2 over the original on census96's ring.
- Snowfield: the same, +17.2 to +10.1; the rest the GI's sky (D-0316's factor of one, unchanged).
- The Ariandel chapel: the effect lights (its floor fires) keep the original's casters, the other lights D-0318's; elsewhere D-0318 unchanged:
  -12.3 to +5.4.
- The pilot's reading (2026-12-09): the place rule reads the view's ShadowParam keys (D-0339's), and Snowfield and the chapel read the same
  one (145000000, m45_00, runs `i144-z1`): the three rows apply to the whole Painted World of Ariandel, the chapel included (its mist's share
  0.3, the cover's half dose there not run). The code's control run measures both places with the three rows together; a result that
  departs from the sheets goes back to Thomas.
- Thomas, 2026-12-09 05:27 Paris (`cmsg_01WS3kM3ZoUH1zM6HanT1et64Rf2XmmxxbCvoP1iDNWoQX`), asked the scope (the chapel not told from the rest of m45_00 by the keys,
  Anor Londo in m37_00 with Irithyll): « A pour l'instant, on verra plus tard si on peut isoler »: the three rows on the whole of m45_00 and m37_00, Anor Londo included
  (measured in the control, part zones116); isolating the chapel left for later.

## D-0351 - Workstream 12.1 and 12.2 joined in lane A; lane B on 12.3 alone; two threads at once (Thomas, 2026-12-11; amends D-0332)

Thomas, 2026-12-11 10:38 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6EPbDXFJX9Hon1iocSA959C`), on the coordinator's list of what
is left: « Tu peux regrouper 12.1 et 12.2, je pense »; the coordinator's answer (lane A takes 12.1 and 12.2 together, lane B the PT, 12.3),
his « Oui » (10:39, `cmsg_01WS3kM3ZoUH1zM6HanT1et6VKJeL9yxWLuKNu34eaDbFh`), then « J'autorise deux fils en parallèle du coup » (10:39,
`cmsg_01WS3kM3ZoUH1zM6HanT1et63P63UJmAgmjLm66vppXi7o`).

- Lane A holds 12.1 (light and fog, I-0144) and 12.2 (the RT picture's leftovers, I-0148 « Next » 2 to 4), in the order its pilot judges best;
  12.2's files (ROADMAP 12.2) become lane A's. Lane B holds 12.3 alone (I-0149). D-0332's other rules stand: own branches, own build folders
  and run labels, the shared files' rule, one game and one merge at a time, every slot through the coordinator.
- Two threads at once: the pilot's reading (2026-12-11) is one thread a lane, A and B working at the same time again after the week's pause
  (2026-12-09 05:17); not two threads inside lane A.

## D-0352 - No mist at the High Wall of Lothric and in Lothric Castle (Thomas, 2026-12-12)

Thomas, 2026-12-12 08:42 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et64nVyXQwGGKQUFdHo9WzLEc`): « Oui on coupe », to the coordinator's
line naming what still waited on him, the High Wall's and Lothric's mist (I-0144 RESULT-19: the recommendation « none in both, as m37, m45 and the Peak »).

- The mist by place (D-0339 F3 v3) reads none (rt_fog.h's kRtFogMistPlaceNone) at the High Wall of Lothric (m30_00, keys 130000000) and in Lothric Castle
  (m30_01, keys 130010000), as at Archdragon Peak (D-0348), Irithyll and the Painted World (D-0350): on census96's ring the mist made 8.2 of the High
  Wall's +11.3 and about 7 of Lothric's +10.2 over the original (runs `i144-n1-highwall-122*`, `i144-f1-lothric-124*`). Cutscenes keep the frame's own
  rule (none in a cutscene's frame); the courtyard's smoke wisps are the map's particles, not the mist, and stay. Way back in a bounded run: `rt-fog-mist.flag`
  (level 1 everywhere).

## D-0353 - In play the original is a reference of mood, not a target: closer to it is no criterion of success (Thomas, 2026-12-12)

Thomas, 2026-12-12 08:45 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6EQfwqz1MNR5KxYewEam25Q`, relayed to lane A by id):
« Vous avez toujours en tête que c'est pas obligé de recopier l'original ? »; then (`cmsg_01WS3kM3ZoUH1zM6HanT1et69zZ5t2v3KK7394a7adeTte`):
« Oui merci du rappel, à inscrire car ça ne semble pas très explicite ».

- In play, a sheet, a measure or a default is never judged by how close it comes to the original's picture: the aim is the most
  beautiful and the most natural picture (relief, contrast, credible shadows and light); the original is a reference of the place's
  mood (its time of day, its colours' intent, what it shows), never a number to match. A difference from the original is a finding to
  look at, not a defect by itself.
- Cutscenes stay faithful to the original (D-0334).
- It makes D-0333's and D-0334's spirit explicit for every judgement of the picture; the defaults still go to Thomas on a sheet (D-0334).

## D-0354 - The documentation reworked: Thomas's principles read first, IN-FORCE split into the working rules and DEFAULTS (Thomas, 2026-12-12; amends D-0291, D-0343)

Thomas, 2026-12-12 08:46 Paris, in the project chat, after D-0353's reminder (`cmsg_01WS3kM3ZoUH1zM6HanT1et6B892a44P8EDiPXZZ91GXHS`):
« Peut être que les décisions sont trop nombreuses et mangent leur contexte »; on the coordinator's proposal of a short page of his
principles: « Ouais, et pas que ça, un rework de la doc » (08:46, `cmsg_01WS3kM3ZoUH1zM6HanT1et64JEBkG4Eszzf66KN7xAUc6`). The rework's
thread posted its plan (08:48, `cmsg_01WS3kM3ZoUH1zM6HanT1et64Zps55j1WFM2CcEos89bah`: a principles page in French read first, IN-FORCE
split, a shorter start kit, the memory's notes made pointers, nothing deleted, a table of every change, his yes worth his written words
for WORKFLOW and the LOG); Thomas, 09:10 Paris (`cmsg_01WS3kM3ZoUH1zM6HanT1et6HL4ZZrrH4a7ayNnjNrhzqT`): « J'approuve ».

- [`.project/PRINCIPLES.md`](../.project/PRINCIPLES.md), in French with his sentences quoted, each line sourced, is a digest of the
  decisions (their texts win) and the start kit's first page (D-0343's kit: PRINCIPLES, THREAD-RULES, STATE's rows, the lane's
  ROADMAP section, the IN-FORCE themes and DEFAULTS subjects the work touches); a line of it changes only with his words (D-0309).
- The decisions in force are indexed in two files: [IN-FORCE](IN-FORCE.md) the working rules (governance, communication, delegation,
  live tests, architecture, how the picture is judged, plan, interface), [DEFAULTS](DEFAULTS.md) the picture's and the backend's
  defaults and test flags; several decisions on one subject may share one line; the rows to confirm keep their mark where they
  stand. IN-FORCE as it stood: `.project/archive/2026-12-12/IN-FORCE.md`; every change of place or wording:
  `.project/archive/2026-12-12/REWORK-CHANGES.md`.
- Size targets (D-0291's rule that a target changes only with its reason): IN-FORCE 32 KB (was 40; the working rules alone, with room
  to grow), DEFAULTS 20 KB, PRINCIPLES 7 KB, THREAD-RULES 8 KB (short pages read at every start).
- Claude's own memory keeps only what the repository does not (lessons, pitfalls, local setup, thread statuses); its notes that
  repeated a rule become pointers or are removed (WORKFLOW « Threads and continuity »: memory files only point to the repository).

## D-0355 - The cover's factor by place faded at a border, not stepped (the coordinator, delegated by Thomas, 2026-12-12)

Thomas, 2026-12-12 08:47 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6E7DMHE61dgNUT4ayZTZjFt`, relayed to lane A by id):
« J'te laisse continuer sans moi, tu redeviens chef d'équipe ». The coordinator's choice under that delegation (09:06 Paris, its note to lane A):
the fade by default, « la correction d'un saut visible, pas un choix artistique », the way back kept; to be shown to Thomas on his return
(lane A's question of 09:10 in its thread, `cmsg_01WS3kM3ZoUH1zM6HanT1et6L2uU84JCdvUdWD1Nto235y`, with the film and the curves).

- The cover's place factor (D-0350: m37 and m45 at half) moves toward the new place's over `kRtCoverFadeSeconds` (3 s a unit, 1.5 s for
  the half step) instead of in one frame, play sessions included; a cutscene's frame or a keyless one keeps the configured dose and
  drops the faded factor. Evidence: I-0144 RESULT-20 « The run `border127` » (the m37 border's +1.9 one-frame pop is the cover's step;
  the faded arms have none and end at the same picture).
- Way back in a bounded run: `no-rt-cover-fade.flag` (the step).

## D-0356 - The local lights' spheres at x0.15 under RR (Thomas, 2026-12-12)

Thomas, 2026-12-12 14:39 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6Laq811zfHDiQBA7HWyVEhg`, relayed to lane A by id):
« Je suis ta recommandation et tant pis pour le TAA, il ne peut pas être aussi performant que le DLSS, c'est normal ». The
recommendation he follows (I-0144 RESULT-20 « The spheres' intermediate radii », lane A to the coordinator 09:50): x0.15 by default
with DLAA's RR; the TAA as RR not as it is (grainy at every radius, no denoiser on its frames).

- The traced local lights' spheres on the frames that use them (RR's) at 0.15 of their former radius (the share, a flame's own
  radius and the 0.5 m cap scaled), play sessions included: the character's shadow keeps its silhouette with a soft edge (by eye on
  `vue9-128.jpg`; −29 % and −33 % against x1 on spheres125's mask). The rays' stops unchanged.
- The TAA's frames keep their sharp shadows (no sphere): « tant pis pour le TAA ». Read so by lane A (the recommendation he says he
  follows); the coordinator's first relay read « the same radius everywhere, the grain accepted », its own reading withdrawn at 14:41
  (« Ta lecture est la bonne »); the question left to Thomas in lane A's thread.
- Not the PT level's integrator (`rt_path.hlsli` `PathLightSphere`, its spheres at x1 still): open, a step of its own with its measure.
- Way back in a bounded run: `rt-light-sphere-full.flag` (x1); `rt-light-sphere-half`, `-quarter`, `-15`, `-10` stay test tools.

## D-0357 - The PT level's spheres at D-0356's x0.15 (the coordinator, delegated by Thomas, 2026-12-12)

Thomas, 2026-12-12 08:47 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6E7DMHE61dgNUT4ayZTZjFt`, as D-0355 cites it):
« J'te laisse continuer sans moi, tu redeviens chef d'équipe ». The coordinator's choice under his delegation (18:54 Paris, its note to
lane A, Thomas asleep; it also names his delegation of 12-04 and his rule that the PT follows the RT's settings): x0.15 at the PT level,
the way back `rt-light-sphere-full`, « je lui montre la planche à son réveil et il garde le dernier mot »; lane A's sheets shown to him
in its thread at 18:57 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6YBwpVTyF1gqmzhHGsC42Cq`, x0.15 recommended).

- The PT level's path integrator (`rt_path.hlsli` `PathLightSphere`) takes D-0356's scale on the frames it draws (RR's): its spheres at
  0.15 of their radius by default, its stops (`RtReflectLightStop`) at the unscaled share. Evidence: I-0144 RESULT-23 « D-0356 at the PT
  level » (the run `spheres133`: the character's shadow on the chapel's pillar and his feet's at Firelink sharp as the RT level's at
  x0.15, soft and faint at x1; the frames' mean luma at or a little above the runs' own spread, 2.8 of 255 against 2.1).
- Replaces D-0356's open point (« Not the PT level's integrator ... open »). Way back in a bounded run: `rt-light-sphere-full.flag`
  (x1 at both levels). Thomas's word to confirm or change it.

## D-0358 - The far-pixel fill on by default, play and cutscenes, drawn by its own pass (Thomas, 2026-12-13)

Thomas, 2026-12-13 10:45 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6YMdawrGgkGsjWmwGjgjf79`, relayed to lane A by id):
« Oui d'accord », in answer to the coordinator's recommendation as its note to lane A gives it: the fill by default in cutscenes, and
everywhere since nothing of it shows in play (I-0144 RESULT-29's sheet: 32000020's band the original's within 1 to 5 of 255 with it;
RESULT-30's sheets: the Peak, the High Wall and Lothric unchanged by it, the sky covering the background).

- The world's pixels without a surface take the view's Setting Info BG Color, unfogged, as the original's OutputColor draws it before
  GXLightComposite (1072C0): on by default in play and in cutscenes, the main view only (the menu views keep their own quad).
- Drawn by its own pass after the composite (`EncodeBackgroundFill`: depth 1 alone, RGBA, BG Color's alpha with it), whatever the traced
  fog serves; fog_apply keeps those pixels (I-0144 RESULT-31, RESULT-29's final review M2 and M3).
- Way back: `no-background-fill.flag`; `background-fill.flag` retired (its row says so).

## D-0359 - The clear water and the caustics by default at the PT level (Thomas, 2026-12-13)

Thomas, 2026-12-13 10:45 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et64bXTPPMSkMAWWf4LBByhxt`, relayed to lane B by id), to
the coordinator's « x1 par défaut, caustiques éteintes, ça te va ? »: « Par contre on garde les caustiques, de la magie peut éclairer
l'eau »; then 10:46 (`cmsg_01WS3kM3ZoUH1zM6HanT1et62avVTU4WQ86APhxoP6cnA8`) « Oui » to the coordinator's « On part sur l'eau claire x1
avec les caustiques actives par défaut, et on vérifie qu'elles réagissent bien aux lumières locales ».

- The PT level's integrator draws the clear water on its frames by default (`kRtWaterClear`: DS3's tint none, Schlick's Fresnel for
  water, pure water's absorption at its own scale, x1), play sessions included. Evidence: I-0149 RESULT-12-T8b, slots k2 and l1 (the
  sheets: DS3's milky sheet gone, the bed seen; slot l1's written bound failed at its three views read, the water darker at the crabs' lake
  and the Cathedral's pond, x0.79 and x0.88) and m1 (the default's control: the clear arm's picture,
  its way back DS3's water). Way back: `no-rt-path-water-clear.flag` (DS3's tinted water, accepted in play); `rt-path-water-turbid-10`
  stays a test tool.
- The water's caustics on by default at the PT level, and they answer the local lights and the spells as well as the sun (« de la
  magie peut éclairer l'eau »). Today they are the sun's alone (T8b step 3) and built in the arms' libraries only (SER refused): their
  move into the default libraries, path_ser included, and the local lights' photons are I-0149 « Next » 7's tranche, checked on a
  sheet with a light above the water. The clear water's code reaches main with that tranche, not before (the pilot's sequencing, not
  Thomas's words: play never shows the clear water without the caustics); until then `rt-path-caustics.flag` turns them on in a bounded run.
- The RT level unchanged.

## D-0360 - All mechanical and repetitive work to Sonnet 5.5, even short (Thomas, 2026-12-13)

Thomas, 2026-12-13 12:10 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6WaDG7Yh4QQQpCqmyvH48tL`, relayed to lane B by id), to
the coordinator's report that the threads delegate reviews to fresh Opus but do most short mechanical work themselves, and its « je leur
demande de passer à Sonnet tout ce qui est répétitif, même court »: « Oui à inscrire dans le dépôt, la mécanique à Sonnet 5.5 ».

- Every thread gives to Sonnet 5.5 subagents all mechanical or repetitive work, short included: runner and tool edits, journal reading,
  sheets, figures, scripted edits, sweeps. This replaces D-0343's grain (« a check of two or three commands the thread runs itself »).
- The thread keeps the design, the interpretation, what it tells Thomas and the check of what a worker returns; the reviews stay fresh
  Opus (D-0198, D-0283); never Haiku (D-0312).

The models by work: Thomas, 12:11 Paris, « D'accord » (`cmsg_01WS3kM3ZoUH1zM6HanT1et6EJ9zh94MjSqh1T2ZFFHezd`) to the coordinator's split
(`cmsg_01WS3kM3ZoUH1zM6HanT1et63yGgNGcxdoaxWRxFf2M3F3`), then 12:12 « A inscrire » (`cmsg_01WS3kM3ZoUH1zM6HanT1et6PavF8mmcuJiYMEJFERgEvW`):

- Opus 5.5 at high effort: the threads' lead (design, reading the decompiled code, interpreting measures, choosing the cause) and the
  independent reviews; medium for a thread that only follows up (a merge, a small check).
- Sonnet 5.5: all the rest (scripts, runners, sheets, CSVs and journals, censuses, documentation updates, cleaning). Its effort
  (Thomas, 12:18, « D'accord, à inscrire », `cmsg_01WS3kM3ZoUH1zM6HanT1et6FvhNjTJSRnXrbMBZWpxJcQ`, to the coordinator's
  `cmsg_01WS3kM3ZoUH1zM6HanT1et6XXhaqJqCGZ98Hes3H6Qday`): medium by default; low for the very simple (reading a journal, sorting files);
  high for a delicate edit (a runner of six tables, a measure's CSV to interpret). Searches in large files (a long RESULT, long
  runners, the code) go to a Sonnet that reports the useful passages; the start reading (the rules, STATE, the decisions) stays the
  pilot's (Thomas, 12:19, « D'accord », `cmsg_01WS3kM3ZoUH1zM6HanT1et6AwREjzxjKARzD1aKQkyVsL`, to the coordinator's
  `cmsg_01WS3kM3ZoUH1zM6HanT1et6S47gBGVnceAtmrhDc4StfK`).
- Fable 5.2: only as an occasional reinforcement for a very hard problem (an unreadable shader, a crash not found); it costs twice
  Opus. Thomas, 12:13 Paris, « Oui » (`cmsg_01WS3kM3ZoUH1zM6HanT1et6WPq3nryok2oBtwwpip2L7n`) to the coordinator's « Tu veux une
  autorisation générale, du genre "Fable en sous-agent quand le pilote est vraiment bloqué, sans me demander" ? Mon avis : oui, mais
  limité aux vrais blocages, car il coûte le double d'Opus » (`cmsg_01WS3kM3ZoUH1zM6HanT1et6BgV227UNi8TNgpCrbug2EE`): a pilot that is
  truly blocked may take a Fable 5.2 subagent without asking him, on that block alone (it says so to the coordinator); anything else
  with Fable still asks him. This softens D-0198's ask. The block's measure: Thomas, 12:13, « J'autorise au bout de deux échecs »
  (`cmsg_01WS3kM3ZoUH1zM6HanT1et6UADuciBhGpj86XKgHifzdc`): two failures on the same problem; at the second, the Fable subagent.
- The coordinator: Opus at low effort. The pilots of lanes A and B stay at high.

The language: Thomas, 12:30 Paris (`cmsg_01WS3kM3ZoUH1zM6HanT1et67VoYPVZ9sNseQxM2bsdXiy`), after the coordinator's note that English
costs the fewest tokens: « Alors pour la réflexion d'Opus et de Fable je propose que ça se fasse en anglais si c'est pas déjà le cas, de
toute façon ce n'est pas pour communiquer avec moi alors on s'en fiche »; then 12:30 « Je suis d'accord »
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6BiZDZwVZmrSCpj2WtLV7ZR`) to the coordinator's proposal to extend it
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6PQ4XM3vjdHAhMhmeLYBeUL`). All that is not for Thomas in English: Opus's and Fable's reasoning, the
subagents' briefs and reports, the notes between the threads and the coordinator; the messages Thomas reads stay in French; the
repository's documents were already in English. His words: when the repository cites a decision of Thomas, his exact original French
words stay in quotes, never replaced by a translation (an English gloss may follow): Thomas, 12:32, « Oui je suis d'accord »
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6XGaXPdVdmvY298uB4ge389`, to `cmsg_01WS3kM3ZoUH1zM6HanT1et61HTsVL7wDWgsc3S4tzNA1H`), 12:33 « A préciser
quand même dans le dépôt au cas où » (`cmsg_01WS3kM3ZoUH1zM6HanT1et661EDEjzXijfJVLprTYyD9V`).
## D-0361 - D-0347's built-in sets' rule at the rays' hits by default (Thomas, 2026-12-14)

Thomas, 2026-12-14 00:51 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et69meoBSqN2MJFqrsseCyR4k`, relayed to lane A by id):
« Oui », in answer to the coordinator's post (`cmsg_01WS3kM3ZoUH1zM6HanT1et6LEKA4JJLrZpkJFV6y5kSf1`) asking whether the rule « lava and
chair lit apart » goes by default at the reflections and the bounce too, its sheet in lane A's thread (I-0144 RESULT-34,
`r34-lava-chair-sheet-v2.png`: the stone by the lava +2 levels in R and 1 in G and B, the chair unchanged).

- A hit of the rays (GI, reflections, the radiance cache, water, probes, the fog's light: rt_reflect.hlsl's HitLight) on a surface of a
  built-in light set takes the sun as D-0347 gives that surface's pixels: through the engine's casters alone, times the original's
  class-0 mask from the hit's own GB1.z; every other hit as D-0316. The RT level's frames; the PT integrator keeps its own (lane B's).
- Way back: `no-rt-hit-builtin.flag` (a bounded run's test tool); `rt-hit-builtin.flag` retired.

## D-0362 - A cutscene keeps DS3's own ambient: the traced probes' ambient off in cutscene frames (Thomas, 2026-12-14)

Thomas, 2026-12-14 00:57 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et62JBFW2n2dbS14s9b2KbypA`, relayed to lane A by id),
after « Oui vu que c'est une cinématique » (`cmsg_01WS3kM3ZoUH1zM6HanT1et6Bnw4ZTgs1AvvQnyc5rAwog`) to an inverted question, made clear:
« Il y a que en jeu où j'autorise la liberté, pour l'instant les cinématiques on laisse l'ambiance d'origine. Sinon ça peut être une
option ». On I-0144 RESULT-33's sheet (`evidence/I-0144/artifacts/r33-sheet/planche-r33-cutscene-ambiant.jpg`).

- In a cutscene's frame (the collect's cutscene test, `NativeSelectedScene::cutscene`: the view keyed on a cutscene file's area or a
  Remo cutscene playing, D-0336's and D-0338's), the traced probes ask no ambient rays (kRtProbeRequestNoAmbient) and every reader keeps
  DS3's own ambient: the forward models' instance rows (ApplyNativeRtProbe) and the lit effects' SH rows (the effects' gate, INFERRED:
  DS3 queries its probes for non-additive effects alone, none seen natively); 13b drops the states' ambient at each edge. The probes'
  sun share still applies. Play unchanged.
- Way back: `rt-probe-cutscene-traced.flag` (a bounded run's test tool); `rt-probe-cutscene-ds3.flag` retired (its row says so).
- Thomas's « ça peut être une option »: the traced ambient in cutscenes may become a player's option later, not done. Thomas, 2026-12-14
  01:05 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6YWZcFiUM6CHVJABuCUkYug`, relayed to lane A by id), on that option:
  « Pas que la sonde en soit, tout le rendu RT et PT en option ». Not built by this decision: the cutscenes' other traced defaults
  (D-0330's casters traced, D-0338's hits, D-0335 and D-0339's traced fog) stand until Thomas says what « en option » makes their
  default (asked through the coordinator).

## D-0363 - The water's surface traced at the PT level by default (Thomas, 2026-12-14)

Thomas, 2026-12-14 05:08 Paris, in lane B's thread (`cmsg_01WS3kM3ZoUH1zM6HanT1et6JmPzTHgr2LYyYRQvQE149d`): « Oui », to lane B's ask
for his yes or no on the torch's sheet at play's x0.15 spheres (`cmsg_01WS3kM3ZoUH1zM6HanT1et665A8LX3fFP3mm4Cue8fh5k`:
`evidence/I-0149/t8/s3/planche-torche-x015.png` and its zoom; the cost written on it, +4.8 ms a frame for the surface, +6.7 ms for the
caustics, one launch an arm), « Si c'est oui, la surface devient le défaut ».

- On the integrator's frames with the clear water (D-0359), path_water shades the water's surface itself by default (I-0149 T8s,
  RESULT-15): one rippled normal from the three WaterBumpTri layers scaled by 0.5, the water's exact Fresnel, the traced refraction and
  reflection, the sun's and one local light's glints; DS3's Fresnel, specular lights and distortion patched off on its surface rows,
  t54 skipped; with the eye under the water the frame keeps the way back on screen. D-0359's condition (a sheet with a light above
  the water) met by this sheet.
- Way back: `no-rt-path-water-surface.flag` (accepted in play); `rt-path-water-surface.flag`, the hour's option while it was off
  (the coordinator's call, 2026-12-14 04:45), retired.

## D-0364 - Cutscenes: the original's lighting by default, as far as the rays allow; play's freedom a player's option (Thomas, 2026-12-14)

Thomas, 2026-12-14 03:22 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et69avBUJsTXhE5myCSaHZoSN`, relayed to lane A by id),
answering the coordinator's question on D-0362's « tout le rendu RT et PT en option » (after lane A's study, I-0144 RESULT-35: no raster
world is left in the native, D-0251 and D-0262 removed it): « Oui A. Le défaut c'est l'éclairage fidèle au jeu d'origine, ce qu'on cherche
à faire depuis le début pour les cinématiques concrètement. L'option c'est qu'au lieu de respecter la fidélité, on prend la même liberté
que le reste du jeu ».

- The default in a cutscene's frame: the lighting faithful to the original's, made with the rays (no raster path brought back: D-0251,
  PRINCIPLES 9): the original's casters (D-0330), its fills (D-0331), its ambient (D-0362), the fog's cutscene rules (D-0336, D-0339), and
  wherever a cutscene still departs from the original's light (I-0144 RESULT-35: 31000010's shaded ground), the departure is corrected
  toward the original. Confirms D-0334's « cutscenes faithful ».
- The option (a player's setting, not yet built): cutscenes take play's freedom, every cutscene-specific lighting rule off (the readers
  of the cutscene test that change the light: D-0330's casters, D-0331, D-0336, D-0338's hits without the sun, D-0362's ambient, the
  cover's and the fog's cutscene rules), so a cutscene is lit as play would light the same view. Its row is the menus' (workstream 17,
  E's); lane A provides the switch.
- Thomas, 2026-12-14 09:08 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6KTiWdf9ncZBCpVy6kruWLS`, relayed to lane A by id),
  after lane A's plateau sheet (I-0144 RESULT-36): « Oui l'option libre c'est libre, on ne cherche pas à ce que l'éclairage suive le jeu
  d'origine. Tant qu'il est correct et beau », then at 09:09 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6AvTMVH9wQQwFZz6RjNC5ue`): « D'accord, à
  inscrire pour pas oublier ». So the option is never tuned toward the original's light; it only has to be correct and beautiful, as play.

## D-0366 - No byte of the game's code and no key of the game in the tree: checks by SHA-256, keys read from the player's copy, the GitHub copy rebuilt (Thomas, 2026-12-14)

Thomas, 2026-12-14 00:52 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et63KtJCMyJ3s4q6KNmJxQ1oU`), after the coordinator told him
that the public GitHub copy `Argo777-DS3/ds3-d3d12-native` carries the game's AES keys and its instruction bytes in about eighteen
`native/` files (the study thread's inventory, the open-source handover, `claude/s-oss-handoff`): « Enlever ça du dépôt github alors ». The rule below is the cleanup thread's
reading of « ça » (the keys, the game's code bytes and the decompiler's text pasted in docs), applied to the whole tree so that every
export of it stays clean.

- No literal of the game's code bytes in a tracked file of the module, its build or its tools: a check of the game's code compares the
  bytes it reads (in memory, or in the player's executable at build time) with their SHA-256 written in the source; code the module
  moves (the field of view's two instructions) is copied from the game after that check. Instruction encodings our own code emits (stubs,
  jumps) are ours and stay. The 252 effect display sites keep their RVAs, checked by their form and target and by one SHA-256 of their
  joined bytes (`ffx_display_sites.h`, `effect_system.cpp`, the build). Docs say instruction bytes in words (the writing rule of the open-source handover, `claude/s-oss-handoff`), and
  the decompiler's output in our words: no Ghidra local, helper, cast or statement quoted; addresses (`FUN_`, `DAT_`) and argument
  positions (`param_1`) kept. What stays in the private tree and out of every public export: `decompiled/`, `timing/evidence/`,
  the tables of observed game data (`*.tsv`) and the images.
- No key of the game in a tracked file: `tools/GameKeys.ps1` finds the regulation key in the player's executable by its SHA-256 (no offset written),
  the save key (absent in clear from the executable's file) from a 16-byte file outside the repository (`$env:DS3_SAVE_KEY_FILE`, else
  `<user folder>/Tools/DS3-Decompilation/keys/ds3-save.key`); `tools/ds3_keys.py` the same for Python; each key checked by its SHA-256.
- The GitHub copy is rebuilt rather than force-pushed (a force-push leaves the old commit readable by its id): Thomas deletes and recreates
  the repository and pushes the new orphan snapshot that `kit/tools/Export-LightCopy.ps1 -Public` stages from `main` (the open-source handover, `claude/s-oss-handoff`); the
  deletion, the recreation and the push are his. The historical timing project's code under `timing/evidence/` (prologue bytes in its
  probes, D-0196) stays out of a public tree rather than being rewritten.
- The gate: `scripts/Find-GameBytes.py` finds either key in any spelling and every byte run a file spells, looked up in the player's
  executable and in the decrypted code the evidence store captured; a run read and found harmless (a public table, our constants, game
  data) is allowed by its SHA-256 in `scripts/game-bytes-allowed.txt` with its reason; the export runs it on its snapshot and stops on
  any finding.

## D-0367 - A future open-source handover prepared without decompiled code: the executable pinned, a writing rule, the kit's names by script, the encrypted functions left out, a cold-start test (Thomas, 2026-12-13; amends D-0269)

Thomas, 2026-12-13, in the project chat (relayed to the study thread by id) and in that thread, Paris times:

- 13:04 (`cmsg_01WS3kM3ZoUH1zM6HanT1et67YM5KvG98WFN4y4HS8vR1E`): « Sinon est ce que tu penses que c'est possible de guider la future
  IA qui prendra en charge le projet open source sans forcément upload le code decompilé? En lui donnant des repères peut être »;
  to the coordinator's answer (13:04, `cmsg_01WS3kM3ZoUH1zM6HanT1et68haQAJutXQQoGuapHV2pbA`, its words: our own code, landmarks in
  our own words, a reconstruction kit each user runs on their own Steam copy), 13:05 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6HZA13xsQpF1ysftGPziVYN`)
  « Oui on peut dans un nouveau fil », and 13:05 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6KnbPQLRw6eLFEdGpihBL66`) « Par contre faut bien
  spécifier la version du lanceur sur laquelle on a travaillé ».
- The study thread's four questions (13:24, `cmsg_01WS3kM3ZoUH1zM6HanT1et6W62pMw8aANekEtSvMkHpcr`, its words): « 1. Par « lanceur »,
  tu voulais dire l'exe du jeu, ou notre lanceur et notre module ? […] 2. Est-ce que tu acceptes une règle d'écriture dès
  maintenant ? Dans les nouvelles docs, on décrirait une fonction du jeu avec des mots plutôt que de coller du code décompilé.
  3. Est-ce que tu autorises le kit à poser nos noms par script dans un projet Ghidra neuf ? D-0269 ne le permet aujourd'hui que
  dans ta copie MCP. 4. Es-tu d'accord pour laisser les fonctions chiffrées hors du kit ? »; his answers, 13:37
  (`cmsg_01WS3kM3ZoUH1zM6HanT1et61sUUDiWGChAohAsg2ZCw3K`): « 1. Oui l'exe pardon 2. Oui 3. Oui 4. Oui ça sera moins lourd ».
- 13:39 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6WAGR8Lv8sjvZpoaNZXVKJs`): « On fera un test si une IA extérieure au projet arrive à s'en
  sortir »; to the coordinator's proposal (a fresh Claude first, then ChatGPT as a counter-check), « Un autre Claude ou Chatgpt ? »
  and « D'accord, par contre j'ai que ChatGPT gratuit, pas d'accès aux meilleurs modèles » (13:39 and 13:40,
  `cmsg_01WS3kM3ZoUH1zM6HanT1et6Pe1rCVdoQ4MwfEDz3yB3o5`, `cmsg_01WS3kM3ZoUH1zM6HanT1et6RYVvZpxxvsqXbjh39jBEC7`).
- 13:46 to 13:49 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6NriyAyr36ebjKt68AuErpk`, `cmsg_01WS3kM3ZoUH1zM6HanT1et64i6ud5R8KVzWNP9espBFKj`, the
  thread; `cmsg_01WS3kM3ZoUH1zM6HanT1et6S2JkQrNvULUxxuaM8FackN`, the chat): « J'autorise le push sur github actualisé avec le kit
  dedans », « Oui je voulais dire mettre à jour la copie légère et y mettre le kit dedans une fois prêt », « Tout ça en une fois »,
  « On testera le kit plus tard, via github justement, je vais me reposer ».

Decided (his words; the design, its kit and the test's protocol are the study thread's proposal,
[.project/studies/open-source-handoff/DESIGN.md](../.project/studies/open-source-handoff/DESIGN.md)):

- The version pinned is the game executable's: `DarkSoulsIII.exe` 1.15.2.0, 88,960,032 bytes, SHA-256
  `EF5E07C55222F14FFDDECF2C724A0C2A95CEF0D4DA0E075B0DE0BB108B69498C`, Steam BuildID 10167187 (K-0001, K-0002); every kit script
  checks it before reading the executable further.
- From now on a doc says in words what the game's code does and links its file, no pasted decompiled code past a few lines
  (WORKFLOW « Method rules », THREAD-RULES); read by the study thread as covering the game's shader programmes too (their
  disassembly is decompiled code in the question's sense). Old pasted excerpts are rewritten when a public tree is prepared.
- The kit may write our names and head comments by script, only into a fresh Ghidra project of the user's own executable, under
  D-0269's other rules (a name only where the repository states the role); never into the GhidraMCP copy, a mirror or `game/ghidra`.
  Amends D-0269's « MCP copy only ».
- The functions encrypted at rest (D-0272) stay out of the kit; the docs describe them in words.
- A cold-start test: an AI with no context of the project takes it up from the light copy alone; a fresh Claude the main test,
  ChatGPT's free tier a counter-check of the docs by Thomas's hand; later, through GitHub. Planned, not run.
- The kit goes into the light copy (`Argo777-DS3/ds3-d3d12-native`, found public on 2026-12-13), in one delivery: the study thread stages that copy's content outside the repository
  (`kit/tools/Export-LightCopy.ps1`: the kit, our code, the filtered docs, nothing decompiled), `security-reviewer` reads it; the
  push stays Thomas's (`git push` is in the settings' deny list).
- D-0274 stands otherwise: no decompiled code or game file on line, no public repository planned until Thomas decides.

## D-0369 - The new water at the RT level by default (Thomas, 2026-12-15)

Thomas, 2026-12-15 02:45 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6GRuG1TFXfmNzZChkCF2pdX`): « Oui pour l'eau »,
answering the coordinator's list of his pending choices at 02:34 (`cmsg_01WS3kM3ZoUH1zM6HanT1et655ExA8nw19fFNdn6n2EYQL`: « l'eau au
niveau RT (ma reco : oui) »), on I-0149 T8t's sheets (`evidence/I-0149/t8/t8t/`, [RESULT-17](../investigations/I-0149-pt-traces-everything/RESULT-17-T8t.md);
the cost there about +3.7 ms a frame at the held view, one launch an arm).

- On the RT level's frames (the integrator armed, not drawing them), path_water draws the water as at the PT level: D-0359's clear
  water and D-0363's surface, an off-screen or hidden leg lit by the RT level's one bounce, DS3's surface stand-ins patched away and
  t54's mirror skipped; no caustics there. A cutscene's frame keeps DS3's water and t54 (PRINCIPLES 3, D-0334), unless the player frees the cutscenes' lighting (D-0364's option: then drawn as play).
- Way back: `no-rt-water-surface.flag` (accepted in play); `rt-water-surface.flag`, the option while it was off, retired.

## D-0368 - Cutscenes in the faithful mode: every miss without the sky; the free mode keeps the traced sky (Thomas, 2026-12-15)

Thomas, 2026-12-15 02:43 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6UA7oJTb5qTm4ELNQjf1scg`, relayed to lane A by id),
answering the coordinator on I-0144 RESULT-36's sheet `r36/ciel-31000010.jpg` (holds 0, 3, 5: the original, the default, the tool, the share
variant's bit 4): « Oui 4eme colonne pour le mode fidélité ». Then, asked what the free mode does (`cmsg_01WS3kM3ZoUH1zM6HanT1et6TZENDWx4Pw6nKXcb64ymHZ`,
« Pour le mode libre c'est quoi? »), on the coordinator's answer (the free mode keeps the traced sky and its water reflections; the double
lighting that turns High Wall's rocks green and too bright fixed at its cause there too; a sheet for him): « Oui d'accord »
(`cmsg_01WS3kM3ZoUH1zM6HanT1et6D1sGRoKfmpDvQK8gvE3ECp`).

- The default (D-0364's faithful mode): a cutscene's frame traces every miss without the sky, the GI's rays, NRD's signal, the radiance
  cache's update, RR's `trace_hit` and the path integrator alike (RESULT-37's rule, `rt_sky_cutscene_all_off`); the way back
  `rt-sky-cutscene-keep.flag`, a bounded run's test tool; `rt-sky-cutscene-all-off.flag` retired (a row, never read). Measured at the RT level (RESULT-37: TAA+NRD and DLAA+RR); the
  integrator's half (the PT level, its water, glass and crystal copies) follows from the code, not pictured: under `rt-pt` and DLAA+RR the faithful cutscene's frames at 31000010 never reached the integrator (I-0144 RESULT-42).
- The free mode (D-0364's option): the cutscene test is play's, so the traced sky stays; the double lighting there is a defect to fix at
  its cause (lane A's next step after this one), shown to Thomas on a sheet.

## D-0370 - D-0338 on RR's frames too: a cutscene's trace_hit without the sun at its hits (Thomas, 2026-12-15)

Thomas, 2026-12-15 02:47 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6UBtbvv65Q3zWu2V29mW2Mn`, relayed to lane A by id), answering
the coordinator on I-0144 RESULT-38's sheet `r38/sheet-d0338rr-32000010.jpg` (the Nameless King's armour and sword too bright, near golden,
under DLAA+RR; the tool's column gives back the original's look) and its proposal (« oui par défaut, avec un retour arrière possible »):
« Ok, tant que la qualité n'est pas impactée ».

- The default: a cutscene's frame in the faithful mode (D-0364) traces RR's `trace_hit` hits without the sun as well, as D-0338 already
  did for the GI's, NRD's, the cache's and the integrator's rays (`RtCutsceneHitBits` in trace_hit's mode); RESULT-38's
  `rt-hit-sun-cutscene-rr.flag` retired (a row, never read); the way back `rt-hit-sun-cutscene.flag` for both.
- His condition: the quality not impacted. The rule acts on a cutscene's frames that trace_hit draws: RR's, and any RT-level frame without NRD (the GI
  failed or off), which so match NRD's frames (play and the free mode unchanged); a check on
  other cutscenes under RR is owed before the merge's record says it holds.

## D-0371 - No online guard in the mod: staying offline is the player's responsibility (Thomas, 2026-12-19)

Thomas, 2026-12-19 05:04 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et618egfzUgc8VqYB2hSHrBpL`, relayed to the handoff thread by id), on the security
audit's H1 (nothing keeps a player offline), A (the module ends the game while its Steam session is online) or B (publish with
H1 stated): « Par contre B, je ne veux pas contrôler, on s'est déjà déchargés dans le readme et dans la présentation ».

- No block, guard or check of the online state in the module or the launchers; H1 accepted, not owed.
- The public documents (README, START-HERE, the kit's README) and both launchers say it: Steam in its offline mode before
  playing, nothing in the mod stops online play, staying offline is the player's own responsibility.
- The guard written meanwhile (I-0155, `573a14ab8` to `d77b190fc`) stays in that branch's history only.

## D-0372 - The public copy under the MIT licence (Thomas, 2026-12-19)

Thomas, 2026-12-19 07:12 Paris, in the project chat (`cmsg_01WS3kM3ZoUH1zM6HanT1et6JToaBmtyeAgMuAhVqbuvFS`, relayed to the handoff thread by id), after the
choice between MIT and the GPL-3 was put to him: « va pour MIT ».

- `LICENSE` at the root, the MIT text as published, « Copyright (c) 2026 Argo777-DS3 » (his GitHub name, not his own name).
- It covers the project's own code, shaders, scripts and documents only: nothing of Dark Souls III, and not the third-party
  code and libraries, which keep their licences (`native/THIRD-PARTY-NOTICES.md`); README and START-HERE say so.
- The public copy is exported again with it (I-0155).
