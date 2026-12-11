# I-0144 result, part: 12.1 suite 8 (D-0343's split, then ROADMAP 12.1's leftovers)

One part of [I-0144's RESULT](RESULT.md) (the index), lane A, branch `claude/a-i144-split` from `main` `1f212b5f2` (main
`c0b33182c` merged in, lane B's T6; then `f7e6de719`, lane B's split of I-0149's RESULT).

## 12.1 suite 8: D-0343's split (2026-12-07, lane A)

D-0343 (Thomas, 2026-12-07): an investigation's RESULT past 200 KB is split by tranche, a script past 60 KB into a shared module
and short runners, by the lane that owns them at a clean checkpoint, never while a series calls them; lane A's first: this RESULT,
`Run-I144Fog.ps1`, `Run-I144Step10.ps1` (STATE named `Run-AlphaCast.ps1` too, done here). No series ran during the split.

- **The RESULT** (868 KB): `RESULT.md` keeps the conclusion, Thomas's requests, the evidence, the uncertainty and the artifacts
  (42 KB) with a table « Parts » naming each part's headings; nine parts `RESULT-01-tranche-1.md` to `RESULT-09-12.1-lava-fog-mist.md`
  (48 to 123 KB) take the sections in their order, moved unchanged. Check (OBSERVED): the non-empty lines of the index and the parts
  (their five head lines aside), in order, equal the former file's, 6,238 of 6,238. No link in the repository carried an anchor
  or a line number into the RESULT (searched); every « section » cited elsewhere is found through the index's table, which lists
  every `##` and `###` heading of each part (since the step review's M2).
- **The scripts.** Whole top-level statements moved into pieces dot-sourced by the runner at their former place (the same scope,
  so the parameters, `$add`, `$plan`, `$current` and the functions stay the runner's); the runners keep their names, parameters and
  heads. `Run-I144Fog.ps1` 153 KB to 43 KB (its head keeps the parts' notes) with `I144Fog-PartsA.ps1` (the first plans, 18 KB),
  `I144Fog-PartsB.ps1` (29 KB), `I144Fog-Preflight.ps1` (the build and folder checks, 11 KB) and `I144Fog-RunChecks.ps1` (each run's
  journal checks, 49 KB at the split, about 56 KB with suite 8's checks); `Run-I144Step10.ps1` 79 KB to 18 KB with `I144Step10-Parts.ps1` (33 KB) and `I144Step10-Runs.ps1` (24 KB);
  `Run-AlphaCast.ps1` 104 KB to 47 KB (its parameter block, 22 KB of it, stays whole) with `AlphaCast-PilotA.ps1` (24 KB) and
  `AlphaCast-PilotB.ps1` (30 KB), its pilot's `try` body cut in two between statements. Not a module (`.psm1`): a module's own
  scope would have changed what each piece sees; this departs from D-0343's words (« a shared module and short runners »), see the
  step review's M3 below. Checks (OBSERVED): each runner with its pieces inlined back at their lines is byte-identical to the former file (the
  three); every piece parses alone, and `tools/Test-DotSourcedPieces.ps1` finds no `return`, `break`, `continue` or `exit` outside a
  loop, switch, function or block of the piece's own, and no `$MyInvocation`, `$PSCommandPath`, `$PSBoundParameters`, `$PSCmdlet`,
  `$args` or `$input` (BAD 0); `tools/Compare-RunnerDryRuns.ps1` ran every part in `-DryRun`, old against new; the step review's
  rerun is below. Not checked
  by a run: the journal checks (`I144Fog-RunChecks.ps1`) and Run-AlphaCast's pilot, moved byte for byte; the next live run (this
  suite's fade) goes through them.
- `scripts/Test-Project.ps1` warns over D-0343's targets (a tracked investigation RESULT past 200 KB, a `.ps1`, `.psm1` or `.py`
  past 60 KB): at the split I-0113's, I-0132's, I-0138's, I-0140's, I-0141's and I-0149's RESULTs (I-0149's split since, `f7e6de719`) and `native/frame/Build-GameBootstrap.ps1`
  (178 KB), their lanes' at their next clean checkpoint. The method's row is in [TOOLS](../../.project/TOOLS.md).

### The split's step review (fresh Opus, high, `c0b33182c..adbfca1a3`)

The reviewer's findings as it gave them, each answered in `15d58338b` unless said otherwise.

- **High: none.**
- **M1** (Medium): the pieces were parsed only when execution reached them, after the launch (Run-AlphaCast's pilot pieces inside
  its `try`, after the trace job's start; Run-I144Fog's run checks after each run, and read again at each run, so an edit during a
  series would have changed them); Test-Project parses only `scripts/` and `tools/`. Fixed: Run-AlphaCast checks, right after its
  parameters, that each pilot piece exists and parses (else it throws before anything starts); Run-I144Fog reads its run checks once,
  before the loop, as a script block (a parse error throws there) and dot-sources that block at each run.
- **M2** (Medium): the index's table named the `###` sections of three parts only, while the index and this part said every cited
  section was found through it. Fixed: the table is generated from every part's `##` and `###` headings (« within: » for the
  latter), and both sentences say so.
- **M3** (Medium): D-0343 says « a shared module and short runners »; the delivery is dot-sourced pieces a runner, no module, the
  save tables, `$add` and the run checks still duplicated between Run-I144Fog and Run-I144Step10, and this part called the pieces
  D-0343's « shared module ». Left as a departure, said as such above, for Thomas (the index's « Uncertainty »): a module's own
  scope would change what the moved code sees (the runner's parameters, `$plan`, `$current`, `$say`), which a byte-for-byte move
  avoids; factoring the shared parts into a real module is a rewrite of their interface, to do when a runner is next reworked.
- **L1** (Low): Run-I144Fog's 105-line head (the parts' notes) had moved into `I144Fog-PartsA.ps1`, so « byte-identical (the three) »
  and « the runners keep their heads » were false for it (comments only). Fixed: the notes are back in the runner's head; with its
  pieces inlined, the runner equals `c0b33182c`'s apart from this suite's additions (the border and irithyll notes and plans,
  their preflight lines, the run-checks block; OBSERVED, a diff).
- **L2** (Low): `Compare-RunnerDryRuns.ps1` counted as « same » a part where both copies failed alike, printed « PARTS 0 » for a
  runner without `-Part`, and did not check its stub. Fixed: it throws on an empty set or when a copy's `Run-AlphaCast.ps1`
  (`-Cast` or the I-0066 sibling) is not a small throwing stub, and reports « FAILED » (not compared) for a part where either copy
  printed CAUGHT, EXIT 99 or an exception. Its rerun found the earlier `Run-I144Step10` comparison unsound: passed `-MainBuild`,
  which that runner lacks, both copies had failed alike on all 45 parts.
- **L3** (Low): `Test-DotSourcedPieces.ps1` accepted an `exit` inside a block (it would end the piece, not the runner) and did not
  look for `$_`, `$PSItem`, `$this` or `$PSScriptRoot`. Fixed: any `exit` is a finding; those four are looked for (`$_` and
  `$PSItem` in a catch of the piece's own are its locals). BAD 0 on the eight pieces (OBSERVED).
- **L4** (Low): the dry-run comparison had no artifact. Fixed: rerun from new mirror folders kept in
  `evidence/I-0144/artifacts/s8-dryruns/` (`old/`: `c0b33182c`'s runners; `new/`: `15d58338b`'s; the I-0066 sibling a throwing stub
  in both), outputs `fog.txt`, `s10.txt` and `out-*/` (OBSERVED): `Run-I144Fog.ps1` 70 of 71 parts the same plan and log on
  `build-s7e`/`build-a9c`, DIFF 0, the 71st (`mistcost`) refused alike by its own guard on a by-place build, and the same on
  `build-a9c` (`out-fog/mistcost-a9c-*.txt`, identical); `Run-I144Step10.ps1` 45 of 45 the same on `build-s7e` (DIFF 0, FAILED 0).

## 12.1 suite 8: the place level's fade at a border (2026-12-07, lane A)

Suite 7 left the fade (RtFogMistFade, 3 s between the normal mist and the Road's banks) behind `rt-fog-mist-fade.flag`, never seen on
screen (`mapstep`'s walk stopped at the rocks). Thomas's choices delegated (the coordinator's brief, 2026-12-07 02:04: a default changes
only behind a flag back, with its sheet): the fade becomes the default, `rt-fog-mist-step.flag` (bounded) the step back, the old flag
retired (code `e06abe072`: the startup's `rt_fog_mist_snap`, the stale-flag list, rt_fog.h's and scene_pass.h's comments; RtFogMistFade
itself unchanged, its unit tests as they were).

*The border by teleport* (part `border`, `Run-I144Fog.ps1`): from the Road's bonfire (Eta's Road save, place 133000000, level 3) the
player is teleported to m31_00's player start `c0000_0006` (61.49, -156.52, -593.92; the Undead Settlement, an unlisted place: level 1)
and held there 15 s, then back to the Road's bonfire start `c0000_0020` (-1.00, -213.71, -673.45) for 8 s, filmed from a harmless key
(`L`) through both teleports (`keys.mp4`), chr-positions on so that the chain's checks hold (each hop applied, released at its point,
no fall). The MSB frame is the teleport frame (LIVE-RUN-NOTES); the Road's start matches the player's journaled position at that
bonfire (`i144-ms1`: -0.88, -213.68, -673.74), and m31's and m33's MSBs share the frame (both read with SoulsFormats 1.0.1 from the
unpacked copy, D-0340). Two arms on one build: the fade (default) and the step. The runner checks each run's place rows: a level 1
view (place_level 0) after a level 3 one, `snap` false and `fade_frames` above 0 for the fade, `snap` true and 0 for the step.
`suite-8/Make-I144BorderSheet.py` finds the two cuts in each film (the largest YDIF, then the largest 5 s away) and sets frames from
0.5 s before to 6 s after each cut side by side, one row an arm.

*The runs* (OBSERVED, `build-s8a` = `e06abe072`'s native, 2026-12-07 02:37 to 02:48, offline, borderless on the ASUS, every save
restored by hash, no fault; logs `suite-8/runs-bd1.log`, `runs-bd2.log`): `i144-bd1-road-border-fade` and `i144-bd2-road-border-step`
(`i144-bd1-road-border-step` never started: Run-StartupTrace.ps1's flag pattern did not know `rt-fog-mist-step`, the trace job refused
it at its parameters and the pilot waited for no game; fixed in `41a91c482`, which also makes Run-AlphaCast check the run's flags
against that pattern before anything starts). Both arms crossed the border: place levels 3, 3, 0, 0, 3, 0 in the rows; the fade's
`snap` false and its last row's `fade_frames` 93, the step's `snap` true and 0.

*What the films show* (OBSERVED, `evidence/I-0144/artifacts/s8-border/`: `border-to-settlement.jpg`, `border-to-road.jpg`,
`border-curves.tsv`; cuts at 8.60 and 25.57 s, 8.65 and 25.73 s): the arrival at the Settlement holds under its bonfire's timber
structure, the camera turning behind the player; at the same moments the two arms differ by -4.4 to +1.0 in whole-frame YAVG
(0.5 to 6 s; -14 at 0.25 s, the black after the cut not lifted alike), no bank visible in either: the place's openness at that start (fog_sky's, under the structure) gives no banks, so the
banks' fade-out has nothing to show there (INFERRED from the pictures; the openness not read). The return teleport killed the player
in both arms: the frames after the second cut look down a cliff over the Road's trees and « YOU DIED » shows from about 4 s
(INFERRED: m33's ground not loaded under the bonfire start after 15 s in m31; the respawn at the same bonfire put the player back
at the last point released, so the chain's checks held). So the fade ran (its rows) but is still not seen on screen. Next: one-way
runs from the Road's bonfire to an open spot of the Settlement (a start or a point with open sky, level 1, the banks fading out in
view), the camera held still; the return leg dropped.

*border2, one way* (OBSERVED, `build-s8c`, 2026-12-07 03:31 to 03:38, 2 runs, every save restored by hash, EXIT 0; `suite-8/runs-bd3.log`;
`evidence/I-0144/artifacts/s8-border2/border-to-settlement.jpg`): from the Road's bonfire to m31_00's start `c0000_0001` (200.18, -194.89, -714.08,
the graveyard front), held 20 s, no return. Both arms crossed (place levels 3, 3, 0, 0), the player alive at the point; the fade's `snap` false and its
largest row's `fade_frames` 73, the step's `snap` true and 0. The film after the cut shows the map streaming in for about 3 s
(the sky first, buildings and props floating, then the ground), then the player beside a timber scaffold, the camera on its wall; the two arms
differ by the load's timing (whole-frame YAVG 87.2 against 113.4 at 0.5 s, still 36.4 and 4.7 apart at 3 and 4 s), then agree within 1.5 (88.4 and 89.9 at 6 s). So a teleport cannot show
the fade: its 3 s are spent while the destination loads (INFERRED from the frames). So the sheet the default needed does not show the fade's look:
the final review's H1 (below) put the step back as the default (`d8bf98a8b`: `rt-fog-mist-fade.flag` again, bounded, taken only with the mist by
place, its startup field `mist_fade` and refusal rows; `rt-fog-mist-step.flag` retired; parts `border` and `border2` run the step as the default arm).
Left: the fade seen on a walked border (no load: the listed Road to an unlisted map in one streamed view), then the default chosen with that sheet.

## 12.1 suite 8: Irithyll's distance, the default's two terms apart (2026-12-07, lane A)

« 12.1: Farron's doorway » left Irithyll's distance hazier under the default (D-0335's place reference and D-0336's local lights in the medium) than
under D-0320's pair (+4.5 on a region of the distance). Part `irithyll` (`Run-I144Fog.ps1`) sets the two terms apart on one build: the default (`d36`),
without the local lights in the medium (`nolocal`, `no-rt-fog-local`), without the place's reference (`noplace`, `no-rt-fog-place`) and D-0320's pair
(`sky`, both off), the sheets' front and back views from Irithyll's save, the AI frozen; `suite-8/Make-I144IrithyllSplit.py` takes the three holds'
mean of each run, its whole frame's, upper and lower half's luma (Rec. 709 on the 8-bit values), and sets hold 2 side by side with the original
(`i144-f5b-irithyll-orig[-back]`, 5a's, another build and day: a guide only).

*The runs* (OBSERVED, `build-s8a`, 2026-12-07 02:48 to 03:11, offline, borderless on the ASUS, 8 runs, every save restored by hash, no fault, EXIT 0;
`suite-8/runs-ir1.log`). *The luma* (OBSERVED, `evidence/I-0144/artifacts/s8-irithyll/`: `irithyll-luma.json`, `sheet-irithyll-split-front.jpg`,
`-back.jpg`), whole frame (upper half, lower half):

| View | Original (guide) | Default | No local lights | No place reference | D-0320 (both off) |
|---|---|---|---|---|---|
| Front | 87.5 (104.2, 70.9) | 95.8 (107.4, 84.2) | 95.7 (107.5, 83.8) | 93.8 (104.6, 82.9) | 93.5 (104.7, 82.3) |
| Back | 68.0 (72.8, 63.3) | 73.3 (75.0, 71.7) | 73.0 (74.8, 71.2) | 72.2 (73.5, 70.9) | 71.9 (73.3, 70.5) |

The default's excess over D-0320's is +2.4 front and +1.4 back on the whole frame, +2.8 and +1.7 on the upper half (the distance, the sky and the
cathedral); without the place's reference it falls to +0.3 and +0.3 (upper half 0.0 and +0.2), without the local lights it stays (+2.2, +1.1). So the
distance's added haze is the place's reference (D-0335), the local lights' share in the medium about 0.2 (OBSERVED on these two views; one run an arm, the run-to-run spread not measured here, so the 0.2 may be noise). Both native arms stay well above the original (front +6 to +8 on the whole frame,
+11 to +13 on the lower half; back +4 to +5 and +7 to +8), which neither term explains: the lower half's lift is the native lighting of the ground and the character, not the fog
(INFERRED from the pictures). No default changed: the place's reference is Thomas's D-0335, the distance's +2.8 is for his eye on this sheet (the
index's « Uncertainty »). The Peak bridge's base (the other leftover) already reads the same way in « 12.1 steps 1 and 3 » (RESULT-07: `i144-brm4`, steps 13 and 14):
M2 alone (no local lights) 138.1 and 140.6, the default 136.5 and 139.7, D-0320's 129.5 and 131.9: there too the place's reference carries the milkier
base, the local lights none (READ from that table; no new run). So both leftovers come down to one question for Thomas: D-0335's reference lifts the
fog where the place's mean light A is low against the sun's part (Irithyll's A fell from 0.072 to 0.041 with the final review's fix, the bridge's from
0.091 to 0.079: RESULT-07), and whether the distance there may stay hazier than D-0320's (a lever, such as the reference's rho no higher than the
sky's, would be a new rule behind a flag with its sheet; not built: no word of Thomas on these sheets yet).

## 12.1 suite 8: the roof test one thread a cell (2026-12-07, lane A)

D-0339's roof test (none of the mist or the banks under a roof) ran inside fog_solve, cell after cell along each column (0.32 to 0.64 ms, suite 7's
`roofcost`). Its one-thread-a-cell form (ROADMAP 12.1's leftover), code `ffefc65f7`, behind `rt-fog-roof-cells.flag` (bounded, with the mist):
`FogRoofOf` gives one value a cell for both media (RT_FOG_ROOF_COVERED -2 under a roof, else the ground ray's distance from the cell's top, -1 a miss,
RT_FOG_ROOF_NONE -3 where neither medium reads it), with the same predicates as fog_solve's calls (the banks within their reach, outdoors, the roof test
only where their extinction is positive; the mist within its reach, alone or with the fade's share); the fade's two media share one ground ray and one
roof test. `fog_roof` (numthreads 4 x 4 x 4, after fog_sky, each group's sixteen columns reading their seen surface once into group memory) writes an
R32_FLOAT volume (slot 26, the veil record's spare lane x in the fog's frames), read by fog_solve through the same UAV after a UAV barrier; without the
flag fog_solve calls FogRoofOf itself. `build-s8b` EXIT 0, 186 PASS.

### The roof step review (fresh Opus, high, `41a91c482..ffefc65f7`)

No High. As the reviewer gave them, each answered in `a1ce98a93` unless said otherwise:
- **M1** (Medium): with the flag absent fog_solve's inline FogRoofOf evaluated the banks' extinction and FogBankCell evaluated it again (the RayQuery
  between them keeps the compiler from merging them): up to about 14 noise samples more a bank cell in play's default. Fixed: FogRoofOf returns the
  extinction it computed (`bank_sigma`, -1 when not computed) and FogBankCell takes it as `known` (the same inputs in the same kernel); its cost is
  measured by part `roofcells` against the default (not yet run).
- **M2** (Medium): no journal field for the flag and no refusal row when present but not taken. Fixed: the startup row's `roof_cells` (and `roof_check`),
  a `native_test_flag` refusal row for `rt-fog-roof-cells` without the mist and `rt-fog-roof-check` without the roof cells; the run checks compare both
  fields with the run's marks.
- **M3** (Medium): the two kernels' values never compared (fog_roof's `along`, the extinction's gate and the roof test's origin computed in another
  shader). Answered by a test tool, `rt-fog-roof-check.flag` (bounded, with `rt-fog-roof-cells`): fog_solve traces its own FogRoofOf beside the value it
  reads and counts in the sky buffer (bytes 80 to 95, `kRtFogSkyBytes` 96) the cells compared, those that differ (any bit), those of another kind
  (a cover, a miss, none, a distance) and the largest difference between two distances; `native_rt_fog_reference` carries them. Part `roofcheck`.
- **M4** (Medium): play's path reworked with no capture against the build before. Part `roofab`: the default on `build-s8a` (`e06abe072`, before the
  pre-pass) and on `build-s8c`, alternated twice at the Road's bonfire and Firelink, the same build's pair the noise floor
  (`suite-8/Make-I144RoofAB.py`).
- **L1** (Low): fog_roof's pipeline made after recording began (EncodeFog's contract: throw before recording). Fixed: made with the other pipelines
  before anything is recorded; the dispatch throws a logic error if it is missing.
- **L2** (Low): « once » was once a group (16 groups along a column's 64 slices). The comment says so; the deeper group left (FogSeenOf's 16 reads a
  column, to weigh with the cost).
- **L3** (Low): fog_roof dispatched in frames without traced rays. Fixed: no slot unless the rays are traced (the traced mode and the materials).
- **L4** (Low): slot 0 doubles as « off ». Left: the existing 0-as-none convention of the veil lanes, latent.
- **L5** (Low): the new macros unparenthesised negatives. Fixed: `(-2.0)`, `(-3.0)`.

### The fixes' step review (fresh Opus, high, `ffefc65f7..a1ce98a93`)

As the reviewer gave them, each answered in `0a5a6cdec`:
- **H1** (High): `RtFogConstants`' `materials` is never filled (only RtReflections' own copies set it, in Bind), so L3's gate left the roof volume's
  slot 0 in every frame: fog_roof never dispatched, the check never compared a cell, and a cost run « with » the flag would have measured the default
  twice. Confirmed by a run before the review's answer reached it: `i144-rc1-road-roofcheck` (`build-s8c`, 03:27 to 03:30, restored by hash) stopped
  at its check, « no cell compared ». Fixed: Bind's own rule in its place (the scene, the material table and the rows); the frames that dispatched
  fog_roof counted (`native_rt_fog_state`'s `roof_frames`) and the run checks require it above 0 exactly under `rt-fog-roof-cells` (and the field
  under that flag).
- **M1** (Medium): roofab's old arms were refused only on a build with the check's row; `build-s8b` would have passed with the reworked path already in.
  Fixed: refused on any build that knows `rt-fog-roof-cells.flag`.
- **L1** (Low): the fog probes' constants carried the roof lanes. Fixed: zeroed there. **L2** (Low): the 32-bit counters wrap after about 140 s of fog
  frames. Fixed: a run whose `roof_differ` exceeds `roof_checked` stops (the holds are 30 s). **L3** (Low): no refusal row for the roof flags without the
  traced fog. Fixed. **L4** (Low): the layout comments. Fixed.

`build-s8d` (`0a5a6cdec`'s native) EXIT 0, 186 PASS.

### The check's runs (part `roofcheck`, OBSERVED)

`i144-rc2` (`build-s8d`, 2026-12-07 03:40 to 03:48, offline, borderless on the ASUS, 3 runs, every save restored by hash, EXIT 0; `suite-8/runs-rc2.log`),
`rt-fog-roof-cells` with `rt-fog-roof-check`, the counts over each run (the loading included):

| Run | Cells compared | Differ (any bit) | Of another kind | Largest distance difference |
|---|---|---|---|---|
| The Road's bonfire, front | 923,740,104 | 1,760,236 (0.19 %) | 6,889 (0.0007 %) | 0.60 m |
| The Road's bonfire, back | 1,231,482,504 | 2,848,340 (0.23 %) | 9,302 (0.0008 %) | 2.66 m |
| Firelink | 1,539,224,904 | 1,311,216 (0.09 %) | 0 | 0.00003 m |

So the two kernels do not give bit-identical values (the review's M3 was right to ask): 0.09 to 0.23 % of the cells differ, at Firelink by float rounding
(its largest 3e-5 m; at the Road only the largest difference is recorded, 2.66 m, not how the others spread), and at the Road about one in 130,000 changes kind (a cover, a miss, none or a distance) or its ground ray lands on
another surface (up to 2.66 m). INFERRED, not isolated: the gates the review named (a cell at the reach, an extinction near 0, a ray grazing an edge
or an alpha-tested leaf's border, `RtKeeps`) decided differently by a rounding in the other kernel. Neither value is the truer: both are the same rule;
the picture's effect of so few cells is measured by no run here (roofab compares the default path, not the flag). Until a picture A/B under the flag,
`rt-fog-roof-cells` stays a test tool whatever its cost.

### The default against the build before (part `roofab`, OBSERVED)

`i144-ra1` (2026-12-07 03:49 to 04:11, 8 runs, every save restored by hash, EXIT 0; `suite-8/runs-ra1.log`): the default on `build-s8a` (`e06abe072`,
before the pre-pass: its dll knows no roof flag, checked before the launch) and on `build-s8d`, alternated old, new, old, new at the Road's bonfire (the
banks by place) and Firelink; `suite-8/Make-I144RoofAB.py` on the three holds' mean luma (`evidence/I-0144/artifacts/s8-roofab/`: `roofab.json`,
`roofab-road.jpg`, `roofab-firelink.jpg`):

| Place | Whole-frame luma, old 1, old 2, new 1, new 2 | Mean abs. difference, the same build's pairs | The four cross pairs |
|---|---|---|---|
| The Road | 49.36, 49.13, 49.34, 49.12 | 1.27, 1.32 | 0.94 to 1.43 |
| Firelink | 44.80, 44.75, 44.76, 44.71 | 1.07, 1.05 | 0.98 to 1.31 |

At the Road three of the four cross pairs (0.94, 1.10, 1.18) lie under its same-build pairs (1.27, 1.32), one above (1.43); at Firelink three of
the four (1.23, 1.26, 1.31) lie above its same-build pairs (1.05, 1.07); two launches a build; the Road's difference picture shows the flame, the
player's idle outline and the grass in the wind, Firelink's the flames and embers. So no change of the reworked default path (the roof test ahead of the banks' extinction, FogRoofOf's shared value, the extinction
reused) shows on these two views, but with two launches a build the evidence does not separate the effects' own motion from a small change
(the final review's L2; the code read as the same rule, gate by gate). Not shown here: a third pair, or a difference masked off the effects. Its cost against the build before is not measured (part `roofcells` measures the flag
against the default; `roofcost`'s figures were taken on the path before the rework).

## Reviews at the merge

### The final review (fresh Opus, xhigh, `main` `f7e6de719` ... `efbea1165`)

Its verdict: not ready as delivered. Its findings and their answers:

- **H1** The fade became play's default with no capture of its look (the border sheets show the map's load, no walked border filmed;
  the ROADMAP's « Left » dropped it; no LOG line). Fixed (`d8bf98a8b`): the step the default again, the fade behind `rt-fog-mist-fade.flag`
  (bounded, taken only with the mist by place), `rt-fog-mist-step.flag` retired; parts `border`, `border2` run the step as the default arm;
  ROADMAP's « Left » names the walked border. No LOG line: no default changed.
- **M1** « At no greater cost » not shown: fog_solve held the roof read and check branches beside play's path (registers kept a kernel), its cost
  against the build before not measured. Fixed in part (`d8bf98a8b`): the read and the check in a build of their own, `fog_solve_roof`
  (`RT_FOG_ROOF_READ` 1), dispatched in place of fog_solve only where fog_roof ran; play's kernel holds neither. The reworked default path's
  cost against main's build stays unmeasured (a measuring run, the PC entirely free): in STATE's « Next action », ROADMAP and RESULT's « Uncertainty ».
- **M2** fog_solve does not read exactly what it would trace; fog_roof and the extra paths ship for a tool whose premise failed. Left: the flag
  stays a bounded test tool, off in play (its kernel and pipeline made only under the flag); `precise` at the gates or the pre-pass's removal
  decided after `roofcells`' cost (the next thread), with the picture A/B under the flag.
- **M3** `rt-fog-mist-step` had no startup field and no refusal row. Fixed (`d8bf98a8b`) on its successor: the native_rt_fog row's `mist_fade`,
  refusal rows (the mist off, a fixed level, no traced fog), the run checks compare `mist_fade` with the marks.
- **M4** The records overstated completion (ROADMAP's « Left », STATE's rows, the module question only in RESULT). Fixed: STATE's
  « Last finished » and « Next action », ROADMAP 12.1 item 3 and TOOLS' split row rewritten.
- **L1** The wrap guard (roof_differ above roof_checked) catches few wraps. Fixed (`d8bf98a8b`): the three counters must grow from row to row.
- **L2** roofab's Firelink conclusion stronger than its data. Fixed: the wording above (the evidence does not separate the effects' motion from a change).
- **L3** « most by float rounding » unsupported at the Road; « 0.1 to 0.2 % » against 0.09 to 0.23 %. Fixed in the text above, RESULT and STATE.
- **L4** Stale records (I-0149's size, the head without `f7e6de719`, RunChecks' size, suite 7's sentences, RESULT's Evidence and Artifacts,
  TOOLS' method). Fixed: those lines rewritten; RESULT's Evidence and Artifacts carry suite 8.
- **L5** RETEST's history row rewritten by this branch. Fixed: main's row back (no FIXED block touched).
- **L6** The mapstep part dead, a stale comment. Answered by H1's fix: `rt-fog-mist-fade.flag` known again, mapstep's preflight and its
  comment true again.
- **L7** roofab's -MainBuild any older build. Fixed (`d8bf98a8b`): build-s8a's dll pinned by SHA-256.
- **L8** FogCellHalfHeight, FogBankExtent and the distance computed in FogRoofOf and again in FogBankCell. Left: pure arithmetic of one cell
  inside one inlined kernel (no write between them; the compiler may reuse it), its gain unmeasured (D-0227: optimisation measured on request);
  noted for the roofcells thread.

### The final review fixes' step review (fresh Opus, high, `efbea1165..d8bf98a8b`)

No High. **M1** no build or run recorded for the commit, the shipped fog_solve (its uniform branches removed, another DXIL) not the kernel
roofab measured: answered by `build-s8e` (`d8bf98a8b`) EXIT 0, 186 PASS, then `build-s8f` and roofab again on it (`i144-ra2`, below). **L1** Close did not
reset fog_roof_ (older) nor fog_solve_roof_: fixed (`230d1092b`). **L2** the border sheet's docstring called the fade the default: fixed
(`230d1092b`). **L3** the fade's refusal said « the mist is off » where rt-fog-identity took it: fixed (`230d1092b`, `mist_off` as the level rows).

### Its fixes' step review (fresh Opus, high, `d8bf98a8b..230d1092b`)

No High, no Medium. **L1** with no-rt-fog the fade's refusal says « no traced fog » where the level rows give `mist_off`'s text: left, the
same words as the roof flags' rows in that branch; no runner reads the text. **L2** the commit message's build was the commit before's:
answered by `build-s8f` (`230d1092b`'s native), below.

### The shipped kernel against the build before (part `roofab` again, OBSERVED)

`build-s8f` (`230d1092b`'s native, the final tree's) EXIT 0, 186 PASS. `i144-ra2` (2026-12-07 05:05 to 05:28, 8 runs, every save restored by hash,
no fault, EXIT 0; `suite-8/runs-ra2.log`; `evidence/I-0144/artifacts/s8-roofab2/`): the default on `build-s8a` (pinned by its SHA-256) and on
`build-s8f`, alternated as `i144-ra1`:

| Place | Whole-frame luma, old 1, old 2, new 1, new 2 | Mean abs. difference, the same build's pairs | The four cross pairs |
|---|---|---|---|
| The Road | 49.40, 49.02, 49.15, 49.29 | 1.49, 1.41 | 0.95 to 1.37 |
| Firelink | 44.74, 44.64, 44.84, 44.79 | 1.05, 0.93 | 0.81 to 0.99 |

Every cross pair lies at or under the larger of the place's two same-build pairs; the difference pictures show the flames, embers, the floating
motes and the player's idle outline. So on the kernel that ships (fog_solve without the roof branches) no change of the default's picture shows on
these two views, within the noise of two launches a build (a small change under that noise is not excluded). Its GPU cost is not measured.

### The integrity review (fresh Opus, `main` `f7e6de719` ... `5ecdcfe3e`)

No High, no Medium: no test or check weakened, no scene's special case, no work cut during a measure. Its Lows, figures against their evidence,
all fixed in the text: **L1** border2's fade arm 87.2 (not 97.2) at 0.5 s, and the arms apart at 3 and 4 s; **L2** Irithyll's gap over the original
the front's, the back's added (and the upper half's -0.1 as 0.0); **L3** the roofcheck figures named build-s8d's in RESULT (fog_solve_roof's own build
not rerun under the flag); **L4** RESULT's roofab line keeps i144-ra1's Firelink; **L5** RESULT's Evidence names build-s8f.

The disk rotation after the merge (D-0260, 2026-12-07 06:00, from main): 6 build folders older than 48 h, 1,772 files, 1.7 GB deleted; no raw frames older than 7 days; 107.2 GB free on C:.
