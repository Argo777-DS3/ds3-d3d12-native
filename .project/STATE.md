# Project state

Updated: 2026-12-19 (Paris): `claude/h-public-export` (I-0155, the public copy's export and sweep; Thomas's B, D-0371) merged at `9bf296405`, start check passed.

This file holds the current position and the resume conditions only (D-0291): method in [WORKFLOW](WORKFLOW.md), the plan in
[ROADMAP](ROADMAP.md), Thomas's principles in [PRINCIPLES](PRINCIPLES.md), decisions in [IN-FORCE](../decisions/IN-FORCE.md),
[DEFAULTS](../decisions/DEFAULTS.md) and the [LOG](../decisions/LOG.md), claims in the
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
| Pilot branch | Handoff thread: none open; `claude/h-public-export` (I-0155) merged at `9bf296405`; `claude/h-firelink-music` (the compilation page's music, I-0152) merged at `e3198cc63`; `claude/h-public-build` (a public clone builds alone, I-0154) merged at `40226bf70`, `claude/h-kit-coldstart` (I-0153) at `845207ef6`, `claude/h-precompile-bg` (the second picture, I-0151) at `a6f982c54`, `claude/h-precompile-screen` at `295500a72`; one branch an item. Lanes A and B stopped (the handoff plan); R, the tour, E: none. Merged, Thomas's to delete with their worktrees: `claude/h-public-export` (`sharp-hofstadter-9bc13f`), `claude/h-firelink-music`, `claude/h-public-build` (`nice-goldberg-a4fd61`), `claude/h-kit-coldstart`, `claude/h-precompile-bg`, `claude/h-free-sky` (`recursing-pascal-32fa23`), `claude/h-eyes-wet` (`hopeful-wilbur-b08129`); lane A's `claude/a-i144-r41`, `claude/a-i148-s16`, `-s15`, `-s14`, `claude/a-i144-r39`, `-r38`, `-r37`, `-r36`, `-r35`, `-r31` (`funny-brattain-c7bff8`, `priceless-hawking-185cfe`, `vigorous-hopper-22538b`, `upbeat-rosalind-c394ee`, `quirky-benz-3a7c35`, `jovial-kepler-7eda96`, `nifty-driscoll-fda819`, `vibrant-euclid-41dcf0`); lane B's `claude/b-i149-t8y`, `-t8x`, `-t8w`, `-t8v`, `-t8u`, `-t8t`, `-t8r`, `-t8q`, `-t8p`, `-t8o`, `-t8m` (`charming-mccarthy-61c829`, `sharp-gagarin-68e4d9`, `peaceful-kilby-dc0034`, `nervous-bell-ad87bb`). `claude/r-i147-h3s` kept (workstream 15's cherry-pick); `tmp/d0314-gate-test` not merged (Thomas's call). |
| Active workstream | The open-source handoff until 2027-01-10 ([ROADMAP](ROADMAP.md)'s first section): week 1 workstream 12's close (item (a), the eyes wet in the water, open ([I-0149 RESULT-23](../investigations/I-0149-pt-traces-everything/RESULT-23-eyes-wet.md)); item (b), the free mode's double sky light, taken apart, Thomas's A/B/C pending ([I-0144 RESULT-43](../investigations/I-0144-physical-light-sources/RESULT-43-12.1-free-mode-sky.md)); D-0370 kept); week 2 done (17's compilation screen [I-0151](../investigations/I-0151-precompile-screen/RESULT.md) and its Firelink music [I-0152](../investigations/I-0152-precompile-firelink-music/RESULT.md); the kit's check and the cold-start docs [I-0153](../investigations/I-0153-kit-xrefs-cold-start/RESULT.md); a public clone builds alone [I-0154](../investigations/I-0154-public-clone-builds/RESULT.md)); week 3 the public copy's export and security sweep ([I-0155](../investigations/I-0155-public-copy-export/RESULT.md), started 12-19), Thomas's push and ChatGPT test. Everything else deferred to the next maintainer (the list in ROADMAP). E: paused (D-0332). |
| Second pilot | None: one handoff thread until 2027-01-10 (Thomas, 2026-12-16); lanes A and B (D-0332, D-0351) stopped, their briefs in [ROADMAP](ROADMAP.md) 12 kept for the next maintainer. E paused. The open points of the RT workstreams closed on 2026-11-09 are in I-0132's R11-PLAN §6. |
| Programme | Wave 1: [I-0066](../investigations/I-0066-independent-native-startup/RESULT.md) « DS3 DX12 Vague 1 », complete (D-0194). Wave 2, the remaster « Dark Souls III: Rekindled » ([ROADMAP](ROADMAP.md), D-0273), current, under its first rule D-0195 (Elden Ring's architecture, without ER's known defects). Static preparations I-0067 to I-0069 complete. |
| Working baseline | `C:/Users/User/Desktop/DS3 Decompilation`, branch `main`. Each workstream runs in its own worktree branch and merges into `main` when its code is written and reviewed (D-0129, D-0198, D-0283). Full production (D-0227): no gate before a merge; after every merge the launcher's module is rebuilt from `main` (unit tests) and the one-minute start check runs (D-0229, `scripts/Invoke-StartCheck.ps1`). |
| What runs natively | DS3 plays natively in D3D12, no D3D11 device: menus, movies, the world, effects, our post chain (I-0138), the exposure (D-0264, D-0280), TAA or DLSS (D-0265), the screen modes. By default the rays (D-0253): the traced sun and local lights with their shadows, reflections, water, GI; at the PT level (D-0346) I-0149's path integrator, a frame it does not draw the RT level's (D-0349); the traced occlusion at the RT level (D-0308), every local light casting (D-0318), the traced fog (D-0320), the effects in the reflections (D-0341), the Peak's sun at 45° (D-0326 to D-0329), RR where DLSS runs, SER on the integrator; no raster lighting, no fallback (D-0262); the cover at dose 1, m37 and m45 half, faded at their borders; no mist at m30, m32, m37, m45 (D-0348 to D-0355). Frame generation a setting (off; the V-sync held off while it runs); FMOD audio natively; tessellation behind `native-tess.flag`. |
| Last finished | The public copy's export and sweep ([I-0155](../investigations/I-0155-public-copy-export/RESULT.md)), merged `9bf296405`, start check passed: the export of `f1d0a2dd6` and its `--all` scan clean; no new High; H1 accepted by Thomas (B, D-0371: no online guard, the documents and launchers leave Steam's offline mode to the player); Backup-Repo's owner marker. |
| Next action | Item (a), the eyes wet, open ([I-0149 RESULT-23](../investigations/I-0149-pt-traces-everything/RESULT-23-eyes-wet.md) « What is left »). Item (b): Thomas's A/B/C pending, A meanwhile. The page's music merged ([I-0152](../investigations/I-0152-precompile-firelink-music/RESULT.md); not run: a page ending before the title's request, a held page into play). Week 3's export done early ([I-0155](../investigations/I-0155-public-copy-export/RESULT.md)): the snapshot `70435e4` of `6fc5dae35` scanned clean, waiting for the push. Thomas: the push (delete and recreate the repository, then I-0155's command, the snapshot's branch alone), the public switch, the ChatGPT test (`QUESTIONS.md`). Thomas: his retest ([RETEST](RETEST.md)), the disk rotation's `-Apply` (410 GB). |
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
