# I-0144 result, part: 12.1 suite 9 (I-0149 T7's fog side, then ROADMAP 12.1's leftovers)

One part of [I-0144's RESULT](RESULT.md) (the index), lane A, branch `claude/a-i144-t7fog` from `main` `bf48f2604`.

## 12.1 suite 9: T7's fog side (2026-12-07, lane A)

The medium on the paths (I-0149 T7, lane B's tranche) reads the traced fog's volume along a reflected leg. Its design
(`investigations/I-0149-pt-traces-everything/DESIGN-T7.md` §6, on lane B's branch `claude/b-i149-t7` at `5ef8648ac`) gives the fog's
side to lane A under D-0332: three volumes written by `fog_solve` under `rt-path-medium.flag`, `FogBankCell` split into its
factors, `FogTermColours`, the constants row. Lane B keeps `FogLeg`, `rt_path_medium.h`, the plumbing in `scene_pass_path.cpp`
and its tests. Nothing here changes a default; nothing is seen on screen until lane B's `FogLeg` reads the volumes.

- **Step 1, the rearrangement** (`899827d86`): FogEval's colour block as `FogTermReferences(col0)` (the open sky's reference
  `j_ref`, the place's `ref_d`, `ref_h`, the albedo's bound) and `FogTermColours(refs, fog, r, luma, j_d, j_h)` (rho bounded, the
  far light, Contrast); a caller without its own light for a term passes `J = ref`. `FogBankCell` as `FogBankCellParts` (the
  extinction a metre, the sun factor `exp(-w tau_sun)` and the up factor where it marches, 1 elsewhere) and `FogBankCompose`.
  Check (OBSERVED, `evidence/I-0144/artifacts/s9-dxil/`): the 36 rt_reflect programmes `Compile-I144Dxil.ps1` lists, of `main` and of the step, compiled with
  the build's flags and compared (the SER libraries `rt_reflect_ser` and `rt_path_ser` are not in its list: not compared, here and in
  every « 36 of 36 » below, the final review's L5) (`Compare-I144DxilOps.py`): 30 byte-identical; fog_apply, fog_solve,
  fog_solve_roof, fog_veil, path_water and path_crystal differ in bytes with the same multiset of computing instructions (phi,
  branch and label lines left out, the values' names erased): consistent with the same operations placed in other blocks, not a
  proof of it (a swapped operand or a rewired input would compare the same; the integrity review's M1). fog_solve and fog_apply are
  covered by splitab's pictures within noise (below); fog_solve_roof by cellsab's; path_water and path_crystal by the source read alone.
- **Step 2, the volumes** (`d3370859e`): `fog_solve_medium` and `fog_solve_roof_medium`, `fog_solve`'s own dxc builds with
  `RT_FOG_PATH_MEDIUM_WRITE` (picked by `EncodeFog` only with the volumes, as suite 8's `fog_solve_roof`), write every cell of
  every column each frame: the light (rgb the ambient A before the local lights, a V = S / (Phi(sun . v) / 4)), the local light
  (rgb Loc as `fog_solve` adds it, a the validity 1), and with the medium (the dust or the mist in the frame's bits) the matter
  (sigma_f, the dust's and the normal mist's extinction a metre; sigma_b, the banks'; V exp(-w tau_sun) in every counted cell, V
  where `FogBankCellParts` does not march; the up factor, 1 where it does not). A cell of count 0: the light, the local light and
  the banks' sun visibility 0, the extinctions kept, the up factor 1 (DESIGN-T7 §6 point 1). `kRtFogPathMedium` (fog_dims.w's value
  1, rt_fog.h, compared with the shader's `RT_FOG_PATH_MEDIUM` by the build); `RtReflectConstants::fog_path` at byte 848 (the
  struct 896, `path` at 864): the UAVs in `fog_solve`'s frame, zero in fog_apply's and the probes' copies;
  `SceneRenderer::RtFogPathMediumRead()` gives the readers the SRV row of a frame that wrote them (all 0 otherwise). The volumes
  (RGBA16F, slots 27 to 32) are made and remade with the fog's volume; the matter's with the dust's volume. `rt-path-medium.flag`:
  a bounded run's test tool, with an accepted `rt-path.flag` and the traced fog, refused with a row otherwise; `native_rt_fog_state`
  counts `path_frames` and `path_matter_frames`. `RtFogPhase` (CPU) floors its denominator at 1e-6 like the shader's `FogPhase`.
  Check (OBSERVED): the play programmes compiled without the new row are byte-identical to step 1's (36 of 36): the writes live
  in the medium builds alone. Unit tests: `RtFogPathMediumCellOf`, the CPU mirror of one cell's three values (counted, count 0,
  non-finite and negative inputs, g 0).

- **The builds.** `build-s9a` (`d3370859e`) stopped in `rt_scene_test.exe`: its PASS line printed whole, then a non-zero exit (OBSERVED once,
  the folder cleaned by the build). `build-s9b` (the same code, a new folder, the same cache) EXIT 0 (its PASS count and the four reruns of the test exe by hand, exit 0 each, read from the console at the time, not logged;
  the folder's own test outputs hold 218 lines starting with PASS): a failure at the exit not reproduced, its cause unknown.

### The step review (fresh Opus, high, `bf48f2604..d3370859e`)

No High. Its findings and their answers:

- **M1** A counted cell without banks (under a roof, no bank extinction) did not march: the matter's z there was V, not V e^(-w tau_sun),
  against DESIGN-T7 §6 point 1; a trilinear tap beside a bank read its shadow side about 4x too bright. Fixed (`35735da2a`): under
  `RT_FOG_PATH_MEDIUM_WRITE` alone, `FogBankCellParts` marches in every counted, traced, outdoors cell the banks reach (along the view
  ray below `RT_FOG_BANK_REACH`; past it the banks' profile is 0, so the factors 1), a covered or bank-free cell's own extinction 0 and
  nothing drawn (`lit` false); the play builds' text unchanged.
- **M2** Step 1's rearrangement changed six shipped programmes' bytes, shown equal only by a multiset of operations (operands renamed, no
  branches). Answer: the source read as an exact rearrangement by the reviewer; the picture A/B it asks for is part `splitab` (`35735da2a`:
  roofab's alternated arms, `-MainBuild` `build-s8f`, main `bf48f2604`'s native, by its dll's SHA-256), to run in the next slot with the PC
  entirely free.
- **L1** Step 2's play programmes as committed were not compared. Done (OBSERVED, `evidence/I-0144/artifacts/s9-dxil/step2fix-*`): the
  committed tree (with the fixes) against step 1, 38 programmes: `fog_solve_medium` and `fog_solve_roof_medium` new, 1 byte-identical, 28
  differing only by the constant buffer's size (848 to 864) in their metadata, the 7 path programmes by that size (880 to 896) and their
  `path` rows read one constant-buffer row further (53 to 54, 54 to 55): with that shift applied, the same multiset of operations, 36 of 36.
- **L2** `sigma_f` by subtraction (the step less the banks) lost ulp(banks) / length where the banks dominate. Fixed: from its parts, the
  dust's step and the normal mist's (the fade's share with the banks on, the whole mist without them).
- **L3** `kRtFogPathMedium` stayed in fog_dims.w where `fog_path` is zero. Fixed for fog_apply's copy (fog_veil's and the integrator's
  `RtPathFogApplyRows` copy it) and the probes'; lane B's integrator copy sets the row and the bit together (told to lane B).
- **L4** Slot 0 taken as « none » (`BindlessIndices::Allocate` can return 0, the session's first slot). Left: the convention of `veil[0]`;
  the fog's volumes are allocated long after the session's first resources; named.
- **L5** The CPU mirror checks the last selects, not how sigma_f, sigma_b and the factors are derived (where M1 sat). Left: a GPU check
  of fog_solve_medium is lane B's FogLeg tests' business (DESIGN-T7 §7) or a later control; named.
- **L6** Lane B's `rt_path_medium.h` defines `kRtFogPathMedium` too: a redefinition at the merge. Told to lane B (its copy to go).
- **L7** Compile-I144Dxil assigned `$args` and exited 0 on a failed entry. Fixed (`$dxcArgs`, exit 1).
- Its observation beyond the diff: the light texture's A is fog_light's ambient, already weighted by FogPhase toward the eye; lane B turns
  only the sun's phase. A design limit for DESIGN-T7, told to lane B.

### The fixes' step review (fresh Opus, high, `d3370859e..35735da2a`)

- **H1** Under a roof the march had a false ground: `FogBankBase` read the `RT_FOG_ROOF_COVERED` sentinel as a miss (the ground 12 m
  below the cell), every sample above the banks' top, so the factors stayed 1 in covered cells: M1 met in name only. Fixed: in the medium
  build a covered cell traces its own ground ray (`FogRoofOf`'s, `FogGroundRayT` from the cell's top) for the march; the play builds keep
  their text.
- **M1** `forward_mist` declared and set outside the `#if`, the play fog_solve's source changed and not measured. Answered by a measure
  (OBSERVED, `evidence/I-0144/artifacts/s9-dxil/fix2-step2-vs-h1fix.txt`): `d3370859e`'s 38 programmes against the fixed tree's: the 36
  play programmes byte-identical, the two medium builds differ.
- **L1** Cells past `RT_FOG_BANK_REACH` do not march (DESIGN-T7 lists them); the banks' profile is 0 past the reach at the cell's centre,
  a thin sliver where the slice's mean and the centre differ excepted. Left, a named limit.
- **L2** `RtPathFogApplyRows` copies fog_apply's fog_dims (the bit now cleared) into the water and crystal frames: lane B sets the row and
  the bit together in its copies (told to lane B with L3 above).
- **L3** The header comment of `FogBankCellParts` said the factors are 1 wherever FogBankCell does not march. Fixed.

### The third step review (fresh Opus, high, `35735da2a..da3c3c202`)

No High. Its findings and their answers:

- **M1** A covered cell now marched from its real ground counted bank matter under its own roof (no roof test in `FogBankSigma`; the roof
  test runs where the field is positive at the cell, so the field is likely positive in the samples above it): its up factor made of
  undrawn banks. Fixed: a covered cell's up factor 1 (its up samples, 0.8 and 2.4 m, under an opaque cover within `RT_FOG_COVER_REACH`);
  its sun samples keep the play path's named limit (M4 of suite 8: the sun's self-shadow samples take no roof test). Not measured on a
  picture (lane B's FogLeg reads it).
- **L1** The ground ray traced before the shade gate, and `FogBankCellSigma` computed for a covered cell then dropped. Fixed: neither
  computed for a covered cell, the ray after the gate. (A second trace of FogRoofOf's ray in `fog_solve_medium` stays: the test build only.)
- **L2** The header's parenthesis did not say the covered cell's ground ray, and `lit` needs `shade` too. Fixed.
- Its side observation: a cell under a roof whose own bank extinction is 0 is not roof-tested (FogRoofOf tests where the banks have
  matter): marched from its ground with its up samples possibly under a roof. Left, named (the roof test's gate, suite 8).
- Check (OBSERVED, `evidence/I-0144/artifacts/s9-dxil/fix3-step2-vs-coveredup.txt`): `d3370859e`'s 38 programmes against this tree's,
  the 36 play programmes byte-identical.

### The fourth step review (fresh Opus, high, `da3c3c202..f5b5c5a9a`)

No High; the code as its goal asks. Its findings and their answers:

- **M1** A covered cell's up factor 1 departs from DESIGN-T7 §6 point 1 as written (« its up factor, 1 where none runs », the march
  running there), the design not amended, not measured on a picture. Answer: lane A's change, sent to lane B to amend its design (its
  file) before FogLeg relies on the matter's w under a roof; the measure is lane B's FogLeg on a covered scene.
- **L1** The up march still computed in a covered cell, then zeroed. Fixed: not marched there.
- **L2** The reason given (the up samples under the cover) is not what the roof test guarantees (a cover within 60 m, the samples to
  3.2 m). Fixed: the comments say the cell's sky is behind its cover, no bank overhead dims its ambient.
- **L3** The ground ray traced twice for cells the banks' roof test found covered. Left, the test build only (named above).
- Check (OBSERVED, `evidence/I-0144/artifacts/s9-dxil/fix4-step2-vs-upguard.txt`): the 36 play programmes byte-identical to `d3370859e`'s.

## 12.1 suite 9: step 1 in pictures, the default's cost and the pre-pass's (2026-12-07, lane A)

Under the coordinator's slot, the PC entirely free (lane B idle), 06:49 to 07:51 Paris, `build-s9c` (`35735da2a`'s native: its play
programmes byte-identical to `d3370859e`'s and to this branch's head's, above), offline, borderless on the ASUS, 20 runs, every save
restored by hash, no fault, EXIT 0 (`evidence/I-0144/artifacts/s9-logs/runs-sx1.log`, `evidence/I-0144/artifacts/s9-logs/runs-rx1.log`). A `javaw` process (Thomas's Ghidra) was resident, idle.

*Step 1 against main in pictures* (part `splitab`, the step review's M2; `i144-sx1`: `build-s8f`, main `bf48f2604`'s native by its SHA-256,
against `build-s9c`, alternated old, new, old, new, the default; `suite-8/Make-I144RoofAB.py`, the three holds' mean luma;
`evidence/I-0144/artifacts/s9-splitab/`: `roofab.json`, `roofab-road.jpg`, `roofab-firelink.jpg`, `road-new1-veil-hold2.jpg`):

| Place | Whole-frame luma, old 1, old 2, new 1, new 2 | Mean abs. difference, the same build's pairs | The four cross pairs |
|---|---|---|---|
| The Road | 49.14, 49.10, 52.95, 49.22 | 0.78, 5.46 | 0.87, 0.97 (new 2); 5.45, 5.46 (new 1) |
| Firelink | 44.70, 44.77, 44.80, 44.83 | 1.11, 1.06 | 0.79 to 1.20 |

OBSERVED: at Firelink the cross pairs (0.79 to 1.20) straddle the same-build pairs (1.11, 1.06), one above both, one below; at the Road, new 2 differs from both old launches by
0.87 and 0.97 (the old pair 0.78); new 1 differs from all three others by about 5.5 (3.0 on the frame's right two thirds): in its
holds 1 and 2 a dense, sunlit bank stands left of the player, striped by the trees' shadows (`road-new1-veil-hold2.jpg`, new 1 against
new 2), gone at hold 3 (the left region's mean 52.8, 65.8, 45.7 against new 2's 29.2, 27.7, 49.5). INFERRED: a bank at another phase of
its wind, not the rearrangement: the banks drift with `frame.time`, FC_GlobalTime (`12_scene_collect.inc`), which reaches the holds at a
launch's own time; the code read as the same function of its inputs (the source, and the DXIL's instruction multisets above, which do not prove it), so a
difference in one launch of two follows its inputs. Not shown: FC_GlobalTime is not in the journal, and no old launch caught a bank near the eye (16 Road launches in
suites 8 and 9).
The rerun (`i144-sx2`: `build-s9d`, this step's play programmes byte-identical, with the journal's `time`, against `build-s8f`, alternated,
`evidence/I-0144/artifacts/s9-splitab2/`; `evidence/I-0144/artifacts/s9-logs/runs-sx2.log`, 8 runs, every save restored by hash, no fault, EXIT 0): the Road's whole-frame
luma 49.21, 49.08, 49.15, 49.11, the same-build pairs 1.02 and 0.84, the cross pairs 0.78 to 0.96; Firelink's 44.59, 44.82, 44.68, 44.84,
1.04 and 0.92, 0.74 to 0.92; the left third's mean luma, hold by hold, the same in all four Road launches (47.8 to 47.9, 46.4 to 46.6,
58.8 to 59.8). OBSERVED: no difference between the builds past the launches' noise at either place, and no bank near the eye in the
new launches; `time` at the first fog row 43.23 and 42.99 (the Road), 43.02 and 42.74 (Firelink), 115.13 and 114.93 at the Road's call
2400: two launches' clocks about 0.3 s apart. Not shown: why sx1's new 1 caught its bank; a 0.3 s spread moves a bank little, so the
wind phase explains it only if that launch's clock ran further from the others' (its build did not log it). Step 1 is read as without a
picture change (four launches of step 1's code at the Road, one with the bank).

*The default's cost and the pre-pass's* (part `roofcells`, `i144-rx1`: two launches an arm, alternated, rt-gpu-measure, 70 s, the RT
level; `old` = `build-s8a` (the build before suite 8's rework, by its SHA-256), `off` = this build's default, `on` = with
`rt-fog-roof-cells` (the pre-pass then behind that flag: the shipped default, warmed at start since `b4faa76c3`, not remeasured; the
same kernels); the median of the last six `native_rt_gpu` rows; the `rt_fog` zone spans EncodeRtFog, fog_roof included;
`tranche-6/mist/mist-cost.py`; `evidence/I-0144/artifacts/s9-roofcells/roofcells-cost.txt`; every baseline measure true, debug layer off):

| Place | rt_fog old (ms) | rt_fog default | rt_fog with the pre-pass | frame old / default / pre-pass |
|---|---|---|---|---|
| Firelink | 1.66, 1.66 | 1.66, 1.67 | 1.44, 1.45 | 19.30, 19.12 / 19.29, 19.15 / 18.91, 19.05 |
| The Road | 2.07, 2.06 | 2.02, 2.02 | 1.83, 1.84 | 31.08, 31.09 / 31.01, 30.98 / 30.80, 30.82 |

OBSERVED: two launches of an arm agree within 0.01 ms; the reworked default costs what the build before it did (the Road 0.04 ms less);
the pre-pass one thread a cell saves 0.22 ms at Firelink (13 % of the fog) and 0.19 ms at the Road (9 %). The pre-pass as play's default
asks a picture A/B under its flag (Thomas's delegation: a default changes only behind its flag with a sheet; suite 8's `roofcheck`, on
build-s8d, found fog_roof's values differing from fog_solve's own in 0.09 to 0.23 % of the cells, RESULT-10) and stays a test flag here.

*The time in the journal, parts cellsab and walkprobe* (`10e1160f7`): `native_rt_fog_state` carries `time`, FC_GlobalTime (-1 unknown);
part `cellsab` the pre-pass against the default in pictures (roofab's arm names, `Make-I144RoofAB.py`; its sheet's caption is
roofab's: the « new » arm is the flag `rt-fog-roof-cells`, both arms this build); part `walkprobe` the walked border's route (the Road's
bonfire, one mouse look of 880, 1040 or 1200 units a run, four 3 s walks forward, chr-positions).
Its step review (fresh Opus, high, `5c79ed699..10e1160f7`): no High. **M1** a KeySteps look or walk refused at run time (the game not in
front) passed the run's checks: fixed, the chain stops on P's « input -Action (look|hold|key) ... failed (exit », and a run with a look
step must have loaded its save. **L1** `time` is the live clock when the row is written, not the collect's snapshot the frame drew with:
left (a few frames apart; enough to tell launches apart), named. **L2** the cellsab sheet's caption: named above. **L3** the comments
(Preflight's roof check, PartsB's walkprobe): fixed; cellsab ignores `-MainBuild`: as stated.
*The pre-pass in pictures, the walked border's route* (`build-s9d`, `10e1160f7`'s; 08:15 to 09:07 Paris with splitab's rerun above, the PC
entirely free, offline, borderless on the ASUS, every save restored by hash, no fault, EXIT 0; `evidence/I-0144/artifacts/s9-logs/runs-cx1.log`, `evidence/I-0144/artifacts/s9-logs/runs-wp1.log`).

Part `cellsab` (`i144-cx1`: the default against `rt-fog-roof-cells`, alternated, two launches each; `roof_frames` 0 in every default run,
every frame in every flagged one; `Make-I144RoofAB.py`; `evidence/I-0144/artifacts/s9-cellsab/`):

| Place | Whole-frame luma, default 1, 2, pre-pass 1, 2 | The same arm's pairs | The four cross pairs |
|---|---|---|---|
| The Road | 49.18, 49.18, 49.19, 49.09 | 1.00, 0.95 | 0.81 to 1.07 |
| Firelink | 44.68, 44.84, 44.90, 44.66 | 1.01, 0.85 | 0.79 to 0.99 |

OBSERVED: the cross pairs lie within the same arm's pairs at Firelink; at the Road two of the four (1.07, 1.03) lie past the widest
same-arm pair (1.00), the other two inside; the Road's left third hold by hold as in splitab's rerun (47.7 to 47.8,
46.3 to 46.7, 58.8 to 60.0). INFERRED (a whole-frame mean over two launches cannot see a change confined to a fraction of a percent of the cells): the pre-pass
changes no picture past two launches' noise at Firelink, and at the Road at most by a few hundredths of a step; with roofcells' 0.19 to
0.22 ms (above) it qualifies for play's default under the brief's rule (a gain, a picture A/B under its flag). Not done here: the
default's change (its own step: the flag inverted, the runners' roof checks, a build, a step review).

Part `walkprobe` (`i144-wp1`: the Road's bonfire, one mouse look, four 3 s walks forward, `chr-positions`;
`evidence/I-0144/artifacts/s9-walkprobe/walkprobe-steps.jpg`, a row a run: the end hold, then the five steps' shots): from
(-0.88, -213.68, -673.74), the look 880 stopped at the church's closed door at (-4.54, -212.92, -682.04); 1040 at the church's steps,
(-13.29, -212.92, -681.79); 1200 against a rock wall at (-15.13, -213.01, -670.58). OBSERVED: 880 and 1040 crossed the place: a row
133000000 to 131000000 at level 3, then 131000000 at level 0 (`snap` true, `fade_frames` 0, the default step), the m31 grading and
the area's gparam fade (3 s) in the same rows; 1200 never left 133000000. The walked border's route: the look 1040, two walks
(part `walkfade`, the step against `rt-fog-mist-fade`, filmed in keys.mp4 from a 50 ms Z tap, the runs' check: a place row of
131000000 at level 0; `Read-I144Walk.py --film keys.mp4` reads its curves).
## 12.1 suite 9: the roof pre-pass play's default (2026-12-07, lane A)

*The change* (`b4faa76c3`, coded 09:14 Paris, `build-s9e`; its control runs on `build-s9g` 09:55 to 10:18; then the coordinator's choice
on Thomas's delegation, 2026-12-07 10:19 Paris: « the picture does
not change, only the cost is gained », with its flag back and the `s9-cellsab` sheets on Thomas's list): with the mist on, fog_roof's pre-pass runs and fog_solve_roof (or, under
`rt-path-medium`, fog_solve_roof_medium) reads it; the per-ray roof test behind `no-rt-fog-roof-cells.flag`, a bounded run's test tool
(the old `rt-fog-roof-cells.flag` read only for its « retired » row, below); fog_roof and fog_solve_roof warmed through the store with the fog's other
pipelines (`kWarmFogComputes` 6). The runners: cellsab's ab-old arm carries `no-rt-fog-roof-cells`, its ab-new arm the default;
roofcells' off arm `no-rt-fog-roof-cells`, its on arm the default; roofcheck `rt-fog-roof-check` alone; the Preflight refuses these parts
on a build without the new default; RunChecks expects `roof_cells` and `roof_frames` from the run's build (a build knowing
`no-rt-fog-roof-cells.flag`: on where the startup row's mist is above 0 and the run lacks that flag; before it, the old flag's mark).
Thomas's delegation as the coordinator holds it: a default changes behind its flag with a sheet (cellsab's above, `s9-cellsab/`).
Its step review (fresh Opus, high, `091b5875d..b4faa76c3`): **H1** Run-StartupTrace's flag pattern refused `no-rt-fog-roof-cells`,
so cellsab's and roofcells' per-ray arms could not start, and its stale-flag list lacked the new file: fixed (both). **M1** roofab's and
splitab's new arm took the pre-pass on a suite-9 build, a second change mixed in: fixed, that arm carries `no-rt-fog-roof-cells` (an
older build ignores it). **L1** stale comments (the « test tool » clause, the warm lists): fixed. **L2** the old `rt-fog-roof-cells.flag`
ignored without a row: fixed, a « retired » row as `rt-fog-place.flag`'s. **L3** fog_roof's pipelines made inside EncodeFog, not
before the frame commits: fixed, PrepareFog makes them with the roof volume. `f09613389`, `build-s9f`.
Its second step review (`b4faa76c3..f09613389`): no High, no Medium. **L3** RESULT's « read nowhere »: fixed. **L4** Run-I144Fog's
header on an older build: fixed. **L1** EncodeFog's own creation of fog_roof and fog_solve_roof now
unreachable (PrepareFog makes them first): deleted (its logic_errors stay); **L2** two header comments in rt_scene.h: fixed (`04a11d1c7`).

*The control runs* (`build-s9g`, `04a11d1c7`, whose native/ is the merge's; 09:55 to 10:28 Paris, the PC lent by the coordinator,
offline, borderless on the ASUS, every save restored by hash, no fault, EXIT 0; logs in `evidence/I-0144/artifacts/s9-logs/`):

- `cellsab` again (`i144-cx2`, ab-old `no-rt-fog-roof-cells`, ab-new the default; `s9-cellsab2/`): the startup rows' `roof_cells` false
  and true as the arms ask, `roof_frames` 0 and every served frame; `native_pipeline_warm` 23 of 23 made. Whole-frame luma, the Road 49.59,
  49.29 (per-ray), 49.49, 49.16 (pre-pass), the same arm's pairs 1.32 and 1.86, the cross pairs 1.09 to 1.90; Firelink 44.56, 44.78,
  44.74, 44.60, 1.16 and 1.05, 0.80 to 1.21. OBSERVED: the Road's pre-pass launch 1 differs most from everything (its left third at
  hold 2, 51.6 against 46.3 to 47.3), and its clock ran 5 to 6 s ahead of the other three launches (`time` 49.32 at the first fog row
  against 43.07 to 44.76); in cx1 too a launch's clock lay 10 s off (Firelink's new 1, 129.0 against 118.5 to 119.2). INFERRED: the
  Road's spread between launches follows the banks' wind phase (the clock at the holds), larger than any difference between the arms.
- `roofcheck` on the shipped kernel (`i144-rc9`, `rt-fog-roof-check`: fog_solve_roof's own FogRoofOf against fog_roof's value, every
  cell of every frame): the Road front 923,740,104 cells compared, 3,199,140 differ (0.35 %), 9,822 of another kind (1 in 94,000),
  the largest ground distance difference 0.00009 m; the Road back 1,231,482,504, 2,846,313 (0.23 %), 9,337 (1 in 132,000), 0.84 m;
  Firelink 1,539,224,904, 1,365,222 (0.09 %), 1, 0.00007 m. OBSERVED: the same order as suite 8's build-s8d (0.09 to 0.23 %, 1 in
  130,000, 2.66 m), the Road front's fraction higher. INFERRED (as suite 8's, not shown): rounding between two evaluations of the
  same ray at the gates; a cell of another kind is about one in 100,000 at the Road, none in practice at Firelink.

## 12.1 suite 9: the walked border filmed, the reviews at the merge (2026-12-07, lane A)

*The walked border* (part `walkfade`, `i144-wf9`: `build-s9g`, 10:28 to 10:39 Paris, the PC lent by the coordinator, offline, borderless
on the ASUS, four launches alternated step, fade, step, fade, every save restored by hash, no fault, EXIT 0,
`evidence/I-0144/artifacts/s9-logs/runs-wf9.log`; the look 1040, two 3 s walks into m31, keys.mp4 from a 50 ms Z tap;
`evidence/I-0144/artifacts/s9-walkfade/`, written by `Read-I144WalkJump.py` (its header gives the sheet's ffmpeg line): `walkfade.json`,
`walkfade-curves.npz` and `.png` (each launch's whole-frame, top, middle and bottom thirds' mean luma and its frame-to-frame change),
`walkfade-snap.jpg` (each launch's frames 0.1 s before and 0.1 s after its jump)):

- OBSERVED: every launch's place rows 133000000 at level 3, then 133000000 to 131000000, then 131000000 at level 0; `snap` true and
  `fade_frames` 0 in the step's arm, `snap` false and `fade_frames` 105 and 104 in the fade's (the runs' check passed in all four).
- OBSERVED: in all four films the same thing, a little after the first walk stops, the camera still: the whole frame drops from about
  43 to about 34 (0 to 255) between two frames, by 9.42 and 9.22 in the step's launches and 9.46 and 9.38 in the fade's, the top,
  middle and bottom thirds alike (47.6 to 38.0, 44 to 34, 38.2 to 29.1), then drifts down to about 31.8 over the next second and stays.
  No ramp over the fade's 104 or 105 frames in either fade launch: the two arms' curves are the same shape.
- INFERRED: the jump at this border is not the mist's level (the fade ran and shows nothing apart from the step); a term that snaps with
  the place, uniform over the frame, darkens it. A lead, not shown: the journal's light sets turn from 133000000's to 131000000's in the
  same runs. Recorded, the default (the step) unchanged; what snaps is 12.1's next lead.

### The final review (fresh Opus, xhigh, `main...claude/a-i144-t7fog`, 09:58 Paris)

No High. Criteria 1 to 3 held (the medium build, the constants row, the roof default, the runners); criterion 4 (records) not met.
Its findings and their answers:

- **M1** The records misstated the evidence for the pre-pass default: suite 8's `roofcheck` read as « equal values » (RESULT-10 found
  0.09 to 0.23 % of the cells differing, on build-s8d, not on the shipped fog_solve_roof); two of the Road's four cross pairs (1.07,
  1.03), not one, past the widest same-arm pair; RESULT.md's « no picture change » without the INFERRED label; a whole-frame mean blind to
  a change in 0.2 % of the cells; the `s9-cellsab` sheets not on Thomas's list. Answered: `roofcheck` rerun on `build-s9g`, the shipped
  kernel (`i144-rc9`, above: 0.09 to 0.35 %, about one cell in 100,000 of another kind at the Road); the three sentences corrected
  (suite 8's figures, the two Road pairs, INFERRED with the whole-frame caveat, RESULT.md's line with rc9's figures); `cellsab` rerun with
  two launches an arm more (`i144-cx2`, above: the Road's spread between launches larger than between arms); the sheets on Thomas's list
  in STATE. A per-region difference of the holds was not made: the launches' wind phase moves the banks more than the arms differ.
- **L1** RESULT.md's index row and evidence line incomplete: completed (every heading, every `s9-*` folder, the builds, the run prefixes).
- **L2** `suite-9/runs-*.log` ignored by Git: copied to `evidence/I-0144/artifacts/s9-logs/` and cited there.
- **L3** two stale comments in rt_scene.cpp (« made before anything is recorded (above) », « four compute pipelines »): fixed (comments
  only, after `build-s9g`).
- **L4** ROADMAP 12.1's item 3 and STATE's « Last finished » still on suite 8's flag: rewritten.
- **L5** the « 36 of 36 » checks leave out the SER libraries (`rt_reflect_ser`, `rt_path_ser`): the claim narrowed (step 1's check
  above), not compiled.
- **L6** fog_solve_medium and fog_solve_roof_medium made inside EncodeFog, a failure latching the whole fog off: left. They exist only
  under `rt-path-medium.flag`, a bounded run's test tool (refused otherwise, with a row); a failure there ends that test run's fog with
  FailRtFog's row, never play's. To move into RtFogFrame with the tool's own off when T7 makes the medium play's (lane B's T7 rest).
- **L7** fog_solve_roof recomputes the banks' extinction fog_roof already computed: left, recorded here. The pre-pass still saves 0.19 to
  0.22 ms (`roofcells`); storing it beside the roof value (RG32F) is a cost step for later, measured then.
- **L8** DESIGN-T7 as merged in main (an R8 validity, light A+Loc, matter e^(-tau_sun)) lags the code, which follows lane B's revision
  (`5ef8648ac`, on `claude/b-i149-t7`): left, lane B's file; it reaches main with lane B's T7a merge (the coordinator told).
- **L9** the records lagged (build-s9g, cx2, the order of STATE's « Next action », walkfade never run): brought up to date (above, STATE).
- **L10** Run-StartupTrace's flag pattern neither accepts nor cleans `rt-path-medium`, which lane B adds on its branch on the same line:
  left to lane B's merge (the coordinator told), the conflict textual.
- **L11** build-s9a's non-zero exit after a full PASS line: noted; not seen again in build-s9b to build-s9g.

### The integrity review (fresh Opus, `main...claude/a-i144-t7fog` at `cc36c5376`)

No High. The judge held (no script, gate or start check changed; Run-StartupTrace only gains the new flag; the unit tests' moved sizes
and warm totals forced by the new row and pipelines, none loosened; the runners' checks stricter; no scene special case in native code;
every arm of every part differing only by its stated flags); every figure it rechecked matched its evidence. Its findings and answers:

- **M1** `Compare-I144DxilOps.py` erases the values' names, so « SAME-OPS » shows the same instructions, not the same operations:
  step 1's check and splitab's INFERRED reworded (consistent with a rearrangement, not a proof; what each programme's picture covers,
  path_water and path_crystal by the source read alone).
- **L1** sx1's Firelink sentence misread its table: corrected.
- **L2** walkfade's figures came from an uncommitted reader: `Read-I144WalkJump.py` committed and rerun (its outputs, and the thirds'
  figures, in `s9-walkfade/`). The hold-by-hold left-third and left-region lumas (sx1, cx1, cx2) are inline readings of the hold PNGs
  (Rec. 709 luma, a region of the frame), not kept as a script: not reproducible from the repository (cx2's 51.6 against 46.3 to 47.3
  recomputed by the review).
- **L3** build-s9b's PASS count and the hand reruns: marked unlogged (above).
- **L4** the INFERRED label dropped in STATE, ROADMAP and the module's comment (20_startup_phases.inc): restored in all three (the
  comment now names the Road's cross pairs past the same arm's; comment only, after `build-s9g`).
- **L5** the order of the default's change, its control runs and the coordinator's choice: given (above).
- **L6** the index named this section before it existed: it exists now.
- **L7** the pre-pass's cost measured behind its flag on `build-s9c`, the shipped default not remeasured: said (above).

*The merge* (2026-12-07): `07407935c` into `main` on the coordinator's slot (10:53); the launcher's module rebuilt from `main`, EXIT 0, 186 PASS lines; the start check (`start-07407935c`, 11:05 Paris, the ASUS, offline, restored) passed. The disk rotation (D-0260) stopped at once, another session's build running: nothing deleted, 102.5 GB free on C:, to rerun at the next checkpoint.
