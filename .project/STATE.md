# Project state

Updated: 2026-12-09 07:00 (Paris): D-0350 merged (`46bcce4c8`, lane A), the launcher rebuilt (186 PASS), the start check passed; the project paused for the week (Thomas, 05:17: no new thread).

This file holds the current position and the resume conditions only (D-0291): method in [WORKFLOW](WORKFLOW.md), the plan in
[ROADMAP](ROADMAP.md), decisions in [IN-FORCE](../decisions/IN-FORCE.md) and the [LOG](../decisions/LOG.md), claims in the
[ledger](../knowledge/LEDGER.md), each result in its investigation ([index](../investigations/README.md)). The earlier texts of
this file are in [archive/2026-11-15/STATE.md](archive/2026-11-15/STATE.md) (the checkpoints since 2026-11-02, one per line)
and in Git tags `archive/pre-cleanup-2026-10-25` and earlier ([ARCHIVE.json](ARCHIVE.json)).

C3 (the native D3D12 backend) is the current capability and is not yet accepted; what is left is the general plan of
[ROADMAP](ROADMAP.md) (D-0273); the formal qualification of the 13 obligations is abandoned (D-0228;
[below](#coverage-of-the-13-production-obligations)). The first milestone (real startup, a genuine zone rendered
independently) was accepted with reserves on 2026-10-19 (D-0194, « jeu jouable en natif »); the final acceptance (the
complete game and DLC without D3D11) stays the mandate's condition.

## Current resume checkpoint

Each row is rewritten at every checkpoint, never appended to, and stays short (`Test-Project` warns over 150 words a row):
a workstream's history goes to its RESULT and the investigations index.

| Item | Current position |
|---|---|
| Pilot branch | R: none (`claude/r-i147-h3s` kept, workstream 15's cherry-pick). Workstream 12 (D-0332): 12.1 none (lane A's next thread writes its own; `claude/a-i144-place` (holding `claude/a-i144-zones`) merged 2026-12-09 `46bcce4c8`, both to delete; `claude/a-i144-road` merged 2026-12-08 and `claude/a-i144-haze` under it, to delete, as `claude/a-i144-border`, `-mist-normal`, `-mist-strong`, superseded), 12.2 none, 12.3 none (lane B's next thread writes its own; `claude/b-i149-t7f` merged 2026-12-08 and the other merged `claude/b-i149-*`, to delete). The DSMapStudio thread's `claude/epic-swartz-701e90` merged, to delete. The tour: none. E: none. To delete, merged (Thomas): every branch `git branch --merged main` lists (`claude/b-i149-t3` the last), S's `claude/confident-hofstadter-e7438c`, the ROADMAP threads' `claude/roadmap-*`, `tmp/d0314-gate-test`; their worktrees as `git worktree list` shows them. |
| Active workstream | Workstream 12, cut by D-0332 into 12.1 (lane A, I-0144), 12.2 (lane B, [I-0148](../investigations/I-0148-rt-picture-leftovers/RESULT.md) merged, its rest in « Next » 2 and 4) and 12.3 (lane B, [I-0149](../investigations/I-0149-pt-traces-everything/RESULT.md): T1 to T7a merged as its RESULT says, T4, T6, T7a partial and T7b to T7d behind their flags (RESULT-08-T7); D-0341, D-0342): [I-0144](../investigations/I-0144-physical-light-sources/RESULT.md) tranches 1 to 6, 12.1 steps 1 and 3, step 2's D-0338, step 4's runs, the lava (D-0347), suite 15 (D-0348), D-0350, as its RESULT says (its defaults and test flags there; D-0335, D-0336, D-0338, D-0348, D-0350). Left: the lava's surroundings and traced bounce (RESULT-15 « Leads left »); step 2's open cuts and other cutscenes (ROADMAP 12.1); the chapel told from the rest of m45, D-0350 at PT and at borders (RESULT-18). E: paused until Thomas's word (D-0332); [I-0140](../investigations/I-0140-effect-families/RESULT.md) tranches 1 to 50 merged. |
| Second pilot | Two lanes on workstream 12 from 2026-12-04 05:00 (D-0332): A (12.1) and B (12.2, then 12.3; R's line); their files, the PC's sharing and their briefs in [ROADMAP](ROADMAP.md) 12, A first on the ASUS. E paused until Thomas's word. At 50 % of the weekly limit no lane stops, exceptionally (Thomas, 2026-12-03, D-0332). The open points of the RT workstreams closed on 2026-11-09 are in I-0132's R11-PLAN §6. |
| Programme | Wave 1: [I-0066](../investigations/I-0066-independent-native-startup/RESULT.md) « DS3 DX12 Vague 1 », complete (D-0194). Wave 2, the remaster « Dark Souls III: Rekindled » ([ROADMAP](ROADMAP.md), D-0273), current, under its first rule D-0195 (Elden Ring's architecture, without ER's known defects). Static preparations I-0067 to I-0069 complete. |
| Working baseline | `C:/Users/User/Desktop/DS3 Decompilation`, branch `main`. Each workstream runs in its own worktree branch and merges into `main` when its code is written and reviewed (D-0129, D-0198, D-0283). Full production (D-0227): no gate before a merge; after every merge the launcher's module is rebuilt from `main` (unit tests) and the one-minute start check runs (D-0229, `scripts/Invoke-StartCheck.ps1`). |
| What runs natively | DS3 starts, loads saves and plays natively in D3D12, no D3D11 device: menus, movies, the world, its lighting, effects, our post chain (I-0138), the exposure (D-0264, D-0280), TAA or DLSS (D-0265), the frame graph, the screen modes. By default the rays (D-0253): the traced sun and local lights with their shadows, reflections, water, GI (ReSTIR at the PT, the RT setting's Ultra, D-0346), the traced occlusion at the RT level (D-0308), every local light casting (D-0318), the traced volumetric fog (D-0320), the effects in the reflections (D-0341), the Peak's sun at 45° (D-0326 to D-0329), RR where DLSS runs, SER on the PT level; no raster lighting, no fallback (D-0262); the sets' fills and GB4's baked ambient under the cover at dose 1 at both levels, m37, m45 half (D-0350). Frame generation behind `fg-mode.txt` (off; the V-sync held off while it runs); FMOD audio natively; tessellation behind `native-tess.flag`. |
| Last finished | D-0350's code (lane A, merged `46bcce4c8`, the start check passed 06:58, [RESULT-18](../investigations/I-0144-physical-light-sources/RESULT-18-12.1-zones.md) « D-0350's code and its control »): in m37_00 and m45_00 no mist, the cover at half dose, m45's effect lights on the original's casters; the control `i144-z4` meets Thomas's sheets (Irithyll +2.2, Snowfield +10.1, the chapel +5.1 from -12.3), Anor Londo +3.5 from +8.9. Before it 12.1 suite 15 (merged `846cba608`, D-0348) and 12.3 lane B's T7b to T7d behind their flags (merged `c754c72c4`, [RESULT-08-T7](../investigations/I-0149-pt-traces-everything/RESULT-08-T7.md)). |
| Next action | Workstream 12, the lanes' briefs in [ROADMAP](ROADMAP.md) 12: Paused for the week (Thomas, 2026-12-09 05:17), then: A, 12.1 (a fresh thread): the lit cumulus in the reflections; the chapel told from the rest of m45 (D-0350); Thomas's: the Peak bridge's base (D-0335, D-0329). B, 12.3: the sheet for the PT level's default switch to the integrator (I-0149 « Next » 1, Thomas's « Oui » 2026-12-08); then Thomas's choices in DESIGN-T8 §7 (T8: a window's light, the caustics) and his eye on T7a's §8 sheet (RESULT-08-T7); then T7's sheets' mask and a water repeat; 12.2's rest (I-0148 « Next » 2, 4). E: paused; when it resumes, [I-0150](../investigations/I-0150-player-hair-grey/RESULT.md)'s run 3 and fixes (the player's hair grey at the Road). Thomas: I-0144's waiting sheets and questions (its RESULT « Uncertainty » and « Next » 13, RESULT-11's roof sheets, the grains' band); his retest, [RETEST](RETEST.md). Live runs: the ASUS. |
| Thomas's sessions | None announced. On « je joue » or « je prends le PC », builds and live runs stop until his « fini » (WORKFLOW). If he asks: the test launcher with `-NoAi` and `-PopinObserve` ([USAGE](../investigations/I-0089-test-tools/USAGE.md)). |
| Open gaps | The 27 gaps' final statuses head [I-0113's RESULT](../investigations/I-0113-open-gaps/RESULT.md): 16 open in workstream 5 (1920x1080 alike by measure, Thomas's eye pending; 2560x1440 not compared; 17 closed by Thomas, 23 fixed under the TAA by I-0140 tranche 12 and validated by Thomas 2026-11-17), with the menus' portrait cases; nine fixed gaps wait for Thomas's eye in play. Launches refused at start: 4 of about 370 native runs. The menu tests (Asian and Cyrillic languages, resolutions) are workstream 14's; the launcher (D-0182) not yet tried live by Thomas. Residuals: WAVE1-LAST-EFFECTS §4, §5 and §8; the families the native skips or draws wrong ([I-0103 CENSUS](../investigations/I-0103-effects-census/CENSUS.md)); step 5's audit (I-0140 tranches 13 to 24, its strips for Thomas's eye): all workstream 5's. Every known or suspected departure from the original, ranked: [STUDY-ALL-GAPS](../investigations/I-0140-effect-families/STUDY-ALL-GAPS.md). |
| Open witnesses | The list is abandoned (D-0228); what still matters is carried by ROADMAP: the movie and NPC dialogue audio by workstream 16 (the tour, closed, did not check it), the pacer by workstream 8, GPU-based validation by workstream 10, resolutions and languages by workstream 14. |
| Live environment | Live runs under D-0117 through `Run-LiveWitness.ps1`; the rules in [WORKFLOW](WORKFLOW.md#live-game-rule), the know-how in [LIVE-RUN-NOTES](LIVE-RUN-NOTES.md). Screens: the ASUS 1920x1080 at 60 Hz (secondary, composed by Windows, no G-SYNC) and the OLED 2560x1440 at 279.96 Hz (primary, Independent Flip, G-SYNC in full screen only); hardware-accelerated GPU scheduling and the optimisations for windowed games on; NVIDIA's overlay frame counter on in the OLED PresentMon runs, the driver's frame limit 277 frames/s, RTSS not running. Night endurance: last `full-1116-night` (2026-11-16, 92 minutes, 54 loads, clean). Windows Defender: no exclusion unless it removes a module again (WORKFLOW); the controller's `Wacatac.B!ml` detection (a false positive, INFERRED) allowed by Thomas by threat ID, machine-wide (2026-11-23). Security: the [audit](studies/security-audit/REPORT.md) merged (`c728e936c`); next its H1 in a fresh thread, with the play-launcher check its « Left » names. |
| Tools | [TOOLS](TOOLS.md); pilots and readers in [I-0066](../investigations/I-0066-independent-native-startup/); `native/frame/Build-GameBootstrap.ps1` builds the module (its commands in parallel by Ninja, `-Jobs`; a fix's build through a thread's object cache, `-Cache <folder> -Out <new folder>`, 9 s to about 3 min without the tests, D-0295; once in seven its module differed, unexplained, [I-0142](../investigations/I-0142-build-speed/RESULT.md)) and runs the unit tests; clangd for `native/` ([WORKFLOW](WORKFLOW.md#native-code-navigation-clangd)). |

## Storage and recovery

Canonical evidence: `C:/Users/User/Desktop/DS3_evidences`, outside Git, exposed by
the ignored `evidence/` junction. In a new checkout run
`pwsh -NoProfile -File scripts/Connect-EvidenceStore.ps1` before using evidence.
Retention keeps I-0050 onward ([EVIDENCE-RETENTION.json](EVIDENCE-RETENTION.json));
never restore removed evidence automatically (historical binary captures of I-0050 to I-0065
were removed on purpose; reports, measurements, comparison images, scripts and the I-0065
capture-host-test fixture stay; I-0066 is excluded). New evidence needs an external backup.
Disk guard (D-0260, D-0345): builds drop their `.obj`; `scripts/Clear-DiskCache.ps1 -Apply` at each merge and under 100 GB
free (builds past 48 h, raw frames past 2 days, the runs' `DL*.tmp`); run save backups beyond 100 go to `D:/DS3-save-backups-archive`;
new run folders on `D:/DS3_evidences` behind junctions.
Retired-worktree evidence is under `_retired-worktrees/2026-10-08/` in the external store
(provenance in its `index.json`); identical archived files are deduplicated by SHA-256,
unique files consolidated, differing versions preserved. Investigations I-0001 to I-0065 are in
the archive tag only; read them with `git show` when a question needs them, never
restore them into `main`.

## Coverage of the 13 production obligations

The formal qualification of these 13 obligations is abandoned (D-0228, FINISH-LINE) and production acceptance stays unmet. The table is kept as what the release checklist of ROADMAP workstream 16 must cover; it leaves this file when that checklist is written (D-0273). Native in-game execution is reached
for startup, menus, loading, world, characters, lighting, effects and presentation;
complete normal-game and DLC coverage, display modes, transitions and streaming remain
to qualify. Claim scope is in the [ledger](../knowledge/LEDGER.md).

| # | Obligation | Remaining qualification |
|---|---|---|
| 1 | Process startup and rendering entry | Complete entry routes. |
| 2 | Window/configuration, input, lifecycle | Full screen, borderless and resolution changes natively (I-0076); other aspect ratios (D-0170); full lifecycle. |
| 3 | Engine graphics service contract | Complete direct contract. |
| 4 | Device, queues, presentation startup | Complete startup envelope. |
| 5 | CPU loading, progression, cancellation | Complete progression and cancellation. |
| 6 | Models, materials, shaders, textures | Every family at every witness zone; the pipeline cache is in place (I-0072), a pipeline's first encounter on a PC still compiles. |
| 7 | Menus, UI, fonts, movies | Other languages, end credits, phantom variants ([MENUS-NATIVE-GAPS](../investigations/I-0067-static-menus-subsystems-map/MENUS-NATIVE-GAPS.md)), whole-menu audit (D-0170). |
| 8 | Timing, input, camera, world update | Pacer under D-0167/D-0169. |
| 9 | Scene preparation, culling, scheduling | Native selected-zone execution at every witness zone. |
| 10 | Effects, passes, composition | Wave-2 shadowed local lights and tessellation passes; native effect contracts (D-0190). |
| 11 | Transitions, scene changes, streaming | Independent native coverage. |
| 12 | Presentation, resize, repeated frames | Witnessed on one 1920x1080 monitor (I-0076); 1440p, 4K, an odd resolution, two monitors (D-0170). |
| 13 | Shutdown, drain, retirement, window release | Complete lifecycle and resource retirement. |

Use PowerShell 7 for `scripts/Test-Project.ps1`.
