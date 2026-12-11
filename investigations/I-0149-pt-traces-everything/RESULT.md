# Investigation result

## Conclusion

In progress: T1 merged (`cb7a3e083`), T2 merged (`d5db5a30f`: the integrator's one path and DS3's local direct light, behind
`rt-path.flag`), T3 the RT level's three sub-settings in the backend (its part; no menu row, workstream 15's). The design ([DESIGN](DESIGN.md)) was written and reviewed by a fresh Opus before any code (5 high, 11 medium, 5 low
findings, answered in DESIGN §4.5). Thomas's three decisions (§9) were taken by the coordinator on his delegation, with a fourth from
the review (ReSTIR GI stays the PT level's default, no switch before T6), and settled as written under D-0334 (2026-12-04 23:09):
Thomas is asked only for a change of default, on a sheet. T1, the path integrator behind `rt-path.flag`, is written, step-reviewed, final- and integrity-reviewed (departures behind the
flag open for T2, « Reviews at the merge ») and ran in four slots (its part): every asked frame served; one start-up fault before any
frame, I-0100's intermittent one, T1's code not reached. DS3's own source terms through it give a picture close to today's at three
views after the step review's M3 (the second slot; whole pictures at different frames, not yet H5's measure within the noise).

T2 (branch `claude/b-i149-t2`), the measures DESIGN §7 asks, at the PT level behind the flag: **H2 partly shown** (the integrator's
mean against an eight-vertex reference 1.0001 at the High Wall; 0.996 at Anor Londo's hall, a deficit beyond the noise, its cause
not measured; the chair not compared), **H5 holds outdoors on the whole picture** (DS3's own terms through the integrator within 1 %
of today's light; 20 of 48 blocks beyond the repeats' spread), the stencil bit 0x08 mirrored (path_mask) implemented, its effect not
tested at a view with unmarked pixels, **H3**: the integrator costs less than the chain it replaces (the GPU frame at 1920x1080 29 ms today,
24 with two paths, 15.5 with one; build-t2g, before the chair's fixes: option b's cost unmeasured). **H1**
is not refuted and not shown: one path's added input noise is not seen after RR, nor is the positive control's. The chair's grazing
sheen (T1's open point) is fixed: Schlick's climb weighted by the gloss² as DS3's region weighs it, and the local lights' direct light
as DS3's (option b); with one path a pixel these are the integrator's own since the CHAIR sheet (the coordinator's choice, behind the
flag). The switch of the PT level's default to the integrator stays Thomas's (D-0334), judged on a sheet, made not before T6 (the
translucency, DESIGN §4.3).

T4 (branch `claude/b-i149-t4`), the dielectrics, behind the PT level as T1 to T3 (nothing changes by default), **merged partial**:
the water's refraction (t55), the glass's and crystals' reflection (t44) and the crystals' record and refraction (t45) coded and
reviewed; the cost at the views measured 74 µs (water, its fixed cost) and 361 µs (glass), under 1 ms there; **H6** a small added
noise on the water after RR (under 1/255 at one of two regions, the positive control weakly seen), no streak in motion. Open: T4c
has never run live (no save holds a crystal), the glass at m37 darker with the dielectrics for a cause not found (the programme's
read says it can only add), the cost with water, outdoor cards or crystals on screen (« T4 », its part's final review).

T5a (branch `claude/b-i149-t5`), the effect cards behind `rt-effects.flag` (a test tool; nothing changes by default), at both levels:
each eligible classic effect draw drawn again into an atlas through a generated geometry programme, its triangles under a top level of
their own, composed by the specular rays of the frame after (the reflections, the water's mirror, the integrator's specular share).
Design reviewed before code, two step reviews and the final review answered, the slots clean after one fix (the structures' scratch
buffers' initial state). Shown in a picture at the PT level alone: the cards add the bonfire's flame streak to its puddle (a
mean-of-frames difference and a witness flag; subtle by eye); the RT level and the water's mirror ran clean, the cards given to their
rays, with no picture figure (their framings differ between runs); they cost 2.1 to 2.5 ms a frame at 1920x1080 (the rays' walk 1.8 to 2.1 ms), the flag off costing what main costs. T5b (« T5b », its part)
adds E07's GPU particles and the spells cast: the particles carded every frame, the puddle's figures as T5a's, a C++ mirror of
the rays' composition; the cards then cost 4.0 ms at RT and 2.6 to 2.8 ms at PT (`build-t5b16`, before the merge). On by default at both levels on Thomas's word
(D-0341: at RT a part of Reflections), `no-rt-effects.flag` the way back.

T6 (branch `claude/b-i149-t6`), translucency, behind `rt-path.flag` (nothing changes by default), **code-complete and run, not yet shown**:
DS3's back-light (GB1.y, the candles' wax and the banners' cloth; skin's t about 0) a transmission lobe of the integrator's BSDF on
the far side of the pixel's plane, its far side probed in its own solid, its paths a third lobe (T6a), and the same at the paths'
hits from the material records (T6b, the predicate checked against every G-buffer programme's reflection). Design-, step- (five T6a,
four T6b) and final-reviewed. Slot 2 on the final tree (`build-t6b7`): at Firelink's bonfire view the integrator with T6 gives DS3's chain (64.9 inside the GB1.y
mask, 40.7 whole, both), 3 % brighter inside than without T6, the gain mostly option b's wrapped diffuse (DS3's local light with t;
under option a T6 changes under 1 %); the control within 0.2 % of the chain; the High Wall too moving to read; the cost about 1 ms
of GPU frame at 1920x1080 at the High Wall's yard (0.73 % translucent pixels; the candles' view not measured). Open before the default switch (« Next » 1): the far side made lazy, a still back-lit view, the
departures (« T6's state »), the back-lit view's sheet (a first sheet from the kept pictures: « T6's sheet »). T6c (skin's traced subsurface) deferred after the switch, on Thomas's
delegation for the night (DESIGN « T6c, what it would change »).

T7, the medium (lane A's traced fog) on the paths: designed with lane A; T7b, T7c and T7d's PT half written behind their own flags on `claude/b-i149-t7f` (the same part, « Lane B's fifth thread »); T7a merged 2026-12-07 ([its part](RESULT-08-T7.md)): `FogLeg` behind `rt-path-medium.flag`, its witness and sheet; partial; DESIGN-T7 §2.3's reference and eye arms written and run (block F, merged with `claude/b-i149-t7r`, read at one serial, not one game time:
the slower reference later in the game); the reference arm traces the banks' sun since lane B's third thread, not the `A` and `Loc` half of J;
path_ser's hang not reproduced since NVIDIA 621.47 (seven 300 s runs clean; its cause not established); compared at one game time (lane B's third thread, `world-pictures-game.flag`; observed, one or two runs an arm, the Road's and the Woods' pairs APART: the means only) T7a below the reference: about 1 point of DS3's leg in m30's wet-floor box, 0.4 on the frame (block F's red patch does not appear: INTERPRETATION, most likely a comparison at different times), 2.6 at the Road, 3.6 at Crucifixion Woods (one run an arm, no floor; the hold unproven at the pictures); a still mist view at `woods` where `pt` and `ptmed` differ by about 1 of 255 (no floor, not attributed); the medium's cost 0.45 to 0.67 ms (0.53 to 0.67 at matched serials) on the integrator at m30 (blocks G and D, observed); since lane B's fourth thread every held picture proven, the held view aimed and its eye pinned (`aims.json`: m30, the Road, m37glass; the arms' held rows alike by construction, their own cameras up to 0.7 mm apart at the capture), the glass traced held at m37, DESIGN-T7 §8's sheet drawn (on its fogged specular pixels (« reflets »: every lit forward specular leg, 72 to 97 % of the frame, not a mirror alone) the mean T7a − today is -0.07, +0.01 and +0.86 of 255 at m30, the Road and m37glass (INTERPRETATION, no run-to-run floor: under the runs' own motion)) and with Thomas (his eye open); T7's rest in [DESIGN-T7](DESIGN-T7.md), « Next » 6.

## Parts

The RESULT is split by tranche (D-0343, 2026-12-07): this index keeps the conclusion, the evidence, the uncertainty, the
artifacts and « Next »; each tranche's text is in its part, moved unchanged (a part's own header aside; here two pointers to
the parts, in « Evidence » and « Next » 2, and the conclusion's « below » made « its part »; after the split RESULT-07 gained
« T6's sheet »). A section named « … » elsewhere in the repository
is found by its heading below (every `##` and `###` of each part, the latter as « within: »). A new tranche writes a new part
and a row here.

| Part | Sections |
|---|---|
| [RESULT-01-T1.md](RESULT-01-T1.md) (T1, the integrator) | « T1, the integrator (2026-12-04) »; « within: T1's step review (a fresh Opus, 2026-12-04, `6a92a967c..bbea16ed1`, native/): 2 high, 4 medium, 5 low »; « within: The re-review (a fresh Opus, 2026-12-04, `bdd1949d3..0aa08510e`, native/): 0 high, 4 medium, 6 low »; « within: The third review (a fresh Opus, 2026-12-04, `0aa08510e..fb4a7281c`, native/): 0 high, 4 medium, 2 low »; « within: The fourth review (a fresh Opus, 2026-12-04, `fb4a7281c..66195bf14`, native/): 0 high, 4 medium, 4 low »; « within: The fifth review (a fresh Opus, 2026-12-04, `66195bf14..8bfc1635e`, native/): 0 high, 2 medium, 3 low »; « within: The sixth review (a fresh Opus, 2026-12-04, `8bfc1635e..557b94fee`, native/): 0 high, 0 medium, 2 low »; « within: T1's first slot (2026-12-04, 19:40 to 20:02 Paris, build-t1d, `Run-I149T1.ps1`) »; « within: T1's second slot (2026-12-04, 20:25 to 20:41 Paris, build-t1e: the step review's fixes, `Run-I149T1b.ps1`, `Run-I149T1c.ps1`) »; « within: T1's third slot (2026-12-04, 21:35 to 21:39 Paris, build-t1i, `Run-I149T1d.ps1`) »; « within: T1's merge (2026-12-04) »; « within: Reviews at the merge » |
| [RESULT-02-T2.md](RESULT-02-T2.md) (T2, the measures) | « T2, the measures (2026-12-05) »; « within: Step A, the code the measures need (`68c21d317`, branch `claude/b-i149-t2`) »; « within: Step A's step review (a fresh Opus, 2026-12-05, `5c6976cb9..68c21d317`, native/): 0 high, 1 medium, 4 low »; « within: The re-review (a fresh Opus, 2026-12-05, `68c21d317..50708a20b`, native/): 0 high, 1 medium, 2 low »; « within: The third review (a fresh Opus, 2026-12-05, `50708a20b..ecca9bb1d`, native/): 0 high, 2 medium, 3 low »; « within: H1's slot (2026-12-05, 00:06 to 00:39 Paris, build-t2b, `Run-I149T2.ps1 -Blocks H1`) »; « within: H2S's slot (2026-12-05, 01:26 to 01:48 Paris, build-t2e, `-Blocks H2S`) and H5's (01:54 to 02:16) »; « within: H2I's slot (2026-12-05, 02:54 to 03:15 Paris, build-t2g: main `64f8b808c` merged at `9088a9bc5`, `-Blocks H2I`) »; « within: H3's slot, the cost (2026-12-05, 03:40 to 04:07 Paris, build-t2g, `-Blocks H3`, the whole PC) »; « within: H2J's slot, H2 at the hall (2026-12-05, 04:07 to 04:28 Paris, build-t2g, `-Blocks H2J`) »; « within: The chair's grazing sheen (2026-12-05, WALL 05:13 to 05:23 Paris, WALL2 05:25 to 05:28, build-t2g) »; « within: Reviews at T2's merge » |
| [RESULT-03-T3.md](RESULT-03-T3.md) (T3, the RT level's three sub-settings) | « T3, the RT level's three sub-settings in the backend (2026-12-05, branch `claude/b-i149-t3`) »; « within: T3's step review (a fresh Opus, 2026-12-05, `74e48af41..8b442bb6f`): 0 high, 2 medium, 5 low »; « within: T3's second step review (a fresh Opus, 2026-12-05, `8b442bb6f..3a0552fb2`): 0 high, 1 medium, 6 low »; « within: T3's third step review (a fresh Opus, 2026-12-05, `3a0552fb2..e2d6d6f7e`): 0 high, 1 medium, 4 low »; « within: T3's fourth step review (a fresh Opus, 2026-12-05, `e2d6d6f7e..ce4f73728`): 0 high, 0 medium, 3 low »; « within: T3's fifth step review (a fresh Opus, 2026-12-05, `ce4f73728..f0f97009d`): 0 high, 0 medium, 1 low »; « within: T3's witness run (2026-12-05 14:37 to 14:57 Paris, build-t3e, `Run-I149T3.ps1`, log `evidence/I-0149/artifacts/runs-t3.log`) »; « within: T3's reviews at the merge » |
| [RESULT-04-T4.md](RESULT-04-T4.md) (T4, the dielectrics) | « T4, the dielectrics (2026-12-05, branch `claude/b-i149-t4`) »; « within: T4a's step review (a fresh Opus, 2026-12-05, `cada3c055..995f7399b`, native/ and the runners): 0 high, 2 medium, 7 low »; « within: T4a's second step review (a fresh Opus, 2026-12-05, `995f7399b..54344bb4d`): 0 high, 3 medium, 3 low »; « within: T4a's third step review (a fresh Opus, 2026-12-05, `54344bb4d..803529627`): 1 high, 0 medium, 3 low »; « within: T4a's fourth step review (a fresh Opus, 2026-12-05, `803529627..5658fd3ab`): 0 high, 2 medium, 1 low »; « within: T4a's fifth step review (a fresh Opus, 2026-12-05, `5658fd3ab..6d407edff`): 0 high, 3 medium, 1 low »; « within: T4b's step review (a fresh Opus, 2026-12-05, `6d407edff..e5e0725c9`): 1 high, 2 medium, 5 low »; « within: The sixth step review, T4a's and T4b's fixes (a fresh Opus, 2026-12-05, `e5e0725c9..28b9a6b60`): 0 high, 2 medium, 5 low »; « within: The seventh step review, T4b's lifetime and graph (a fresh Opus, 2026-12-05, `28b9a6b60..b8fa98176`): 0 high, 1 medium, 4 low »; « within: The eighth step review, T4b's graph by role (a fresh Opus, 2026-12-05, `b8fa98176..e254deb79`): 1 high, 0 medium, 4 low »; « within: T4c step 1's step review (a fresh Opus, 2026-12-05, `fe4edc60c..4af24e7f7`, native/): 1 high, 5 medium, 3 low »; « within: T4c step 3's step review (a fresh Opus, 2026-12-05, `4af24e7f7..508447d9d`, native/ and the runner): 0 high, 1 medium, 6 low »; « within: The optimisation pass's and the water views' step review (a fresh Opus, 2026-12-05, `1367ba1e1..5477af10b`): 0 high, 3 medium, 2 low »; « within: T4's reviews at the merge »; « within: The validated and fixed marks » |
| [RESULT-05-T5.md](RESULT-05-T5.md) (T5, the effects in the rays) | « T5, the effects in the rays (2026-12-06, branch `claude/b-i149-t5`, from `main` `7638bc757`) »; « within: T5a's reviews at the merge » |
| [RESULT-06-T5b.md](RESULT-06-T5b.md) (T5b, E07's GPU particles in the rays) | « T5b, E07's GPU particles in the rays (2026-12-06, branch `claude/b-i149-t5b`, from `main` `549937629`) »; « within: T5b's reviews at the merge » |
| [RESULT-07-T6.md](RESULT-07-T6.md) (T6, translucency) | « T6, translucency (2026-12-06, lane B, branch `claude/b-i149-t6`, from `main` `542277163`) »; « within: T6a's step review (a fresh Opus, 2026-12-06, `d0a334332..59d132ab9`, native/ and the runner): 0 high, 4 medium, 7 low »; « within: T6a's second step review (a fresh Opus, 2026-12-06, `ec79c7f15..3caab69a8`): 0 high, 2 medium, 3 low »; « within: T6a's third step review (a fresh Opus, 2026-12-06, `3caab69a8..5d49ede5d`): 1 high, 0 medium, 2 low »; « within: T6a's fourth step review (a fresh Opus, 2026-12-06, `5d49ede5d..fa67a3805`): 0 high, 1 medium, 3 low »; « within: T6a's fifth step review (a fresh Opus, 2026-12-06, `fa67a3805..650cb9150`): 0 high, 0 medium, 4 low »; « within: Block S (2026-12-06, 18:37 to 18:52 Paris, `build-t6a5`, `Run-I149T6.ps1 -Blocks S`, log `runs-t6.log`) »; « within: T6b, the hits (`c9732bb9a`, DESIGN « T6b, the hits ») »; « within: T6b's first step review (a fresh Opus, 2026-12-06, `0e6eff8f5..c9732bb9a`): 0 high, 1 medium, 7 low »; « within: T6b's second step review (a fresh Opus, 2026-12-06, `c9732bb9a..609885a5e`): 0 high, 2 medium, 3 low »; « within: T6b's third step review (a fresh Opus, 2026-12-06, `609885a5e..936b485a3`): 0 high, 1 medium, 4 low »; « within: T6b's fourth step review (a fresh Opus, 2026-12-06, `936b485a3..b7f303376`): 0 high, 1 medium, 4 low »; « within: Slot 2 and the cost G (2026-12-07, 00:50 to 01:20 and 01:21 to 01:28 Paris, `build-t6b7`, the final tree `d978ea5b7`) »; « within: T6's state (2026-12-07): code-complete, run; its sheet and departures open »; « within: T6's sheet (2026-12-07, lane B, branch `claude/b-i149-split`, from the slots' kept pictures, no new run) »; « within: Reviews at the split's merge (2026-12-07, `main...claude/b-i149-split`, doc and gate scripts, no native code) »; « within: « Next » 5: the quoted old trace (2026-12-07, `claude/b-i149-next5`, gate scripts, no native code) »; « within: T6's reviews at the merge » |
| [RESULT-08-T7.md](RESULT-08-T7.md) (T7, the medium on the paths) | « T7a step 1, the CPU mirror (2026-12-07, lane B, branch `claude/b-i149-t7`, from `claude/b-i149-next5`) »; « within: T7a step 1's step review (a fresh Opus, 2026-12-07, `44efdf79c..f810592ee`, native/): 1 high, 2 medium, 6 low »; « within: The re-review (a fresh Opus, 2026-12-07, `f810592ee..bf96881ef`): 1 high, 1 medium, 5 low »; « within: The third review (a fresh Opus, 2026-12-07, `bf96881ef..30dfae9e9`): 0 high, 2 medium, 5 low »; « within: The fourth review (a fresh Opus, 2026-12-07, `30dfae9e9..d0787b8c9`): 0 high, 1 medium, 4 low »; « within: The fifth review (a fresh Opus, 2026-12-07, `d0787b8c9..af770731c`): 0 high, 1 medium, 5 low »; « T7a step 2, FogLeg and its plumbing »; « within: Slot 1, block S »; « within: The hang's RCA, read only »; « within: Slot 2, block S WITHOUT SER »; « within: T7a's positive witness »; « within: The SER control after Windows' restart »; « within: path_ser's hang: what changed since the night, and a driver-cache test »; « within: path_ser's RCA, continued »; « within: Block W, the witness's views »; « within: Blocks W and T at teleported views »; « within: T7a's sheet »; « within: Where T7a stands »; « within: Reviews at the merge »; « within: The merge »; « Lane B's next thread »; « within: path_ser's sites library and FogLeg's end-to-end mirror »; « within: Block R long and block B »; « within: DESIGN-T7 §2.3 (a) and (b): the reference arm and the eye arm »; « within: The probe »; « within: Block F, the reference and eye arms »; « within: Before the merge »; « within: The second merge's reviews »; « within: The second merge »; « Lane B's third thread »; « within: The tools »; « within: Blocks J and K »; « within: Blocks L and T »; « within: Blocks K and U again, at one game time »; « within: The SER soak and L at m51glass »; « within: Before the third merge »; « within: The third merge's reviews »; « within: The merge fixes' step review »; « within: The merge fixes' second step review »; « within: The merge fixes' third step review »; « within: Block T on game time »; « within: The tools' step review »; « within: The reader fixes' step review »; « within: Block T at `woods` »; « within: Blocks G and D » |

## Evidence

- T1's three slots ([RESULT-01-T1.md](RESULT-01-T1.md)): the runs in `evidence/I-0066/artifacts/i149-t1-*`, `i149-t1e-*`, `i149-t1i-*`, log
  `evidence/I-0149/artifacts/runs-t1.log`, the sheets in `evidence/I-0149/artifacts/t1/` (`sheet-*`, `sheet2-*`, `sheet3-*`).
- The flag-off bytes: `evidence/I-0149/artifacts/sercmp/` (SER's library compiled from main and the branch, `hashes.txt`; every
  shader header of `build-t1j` and `build-t1k` against the launcher's).
- The furnace: `evidence/I-0149/artifacts/furnace/` (`lut.py`, the table; `furnace3.py`, `furnace3.txt`, the shipped BSDF).
- T5: the runs in `evidence/I-0066/artifacts/i149-t5*` (blocks E, EW, EV, EWV, EG, EGB; tags `b`, `d`, `e`), log
  `evidence/I-0149/artifacts/runs-t5.log`; the modules `build-t5h`, `build-t5j`, `build-t5l`, `build-t5m` to `build-t5p` and their logs
  there; the census and sheets in `evidence/I-0149/artifacts/t5/`; the pictures' readings by `t5/Analyse-T5-Pictures.py`, its
  output `evidence/I-0149/artifacts/t5/pictures.txt`.
- T5b: the runs in `evidence/I-0066/artifacts/i149-t5*` with the tags `p1` to `p6` and `i149-t5b-witness-chair*` (blocks E, EV, EC, ECV, EG), log
  `evidence/I-0149/artifacts/runs-t5.log`; the modules `build-t5b1` to `build-t5b22` and their logs in `evidence/I-0149/artifacts/`;
  the sheets in `evidence/I-0149/t5/`: `sheet-t5b-spells.png`, `sheet-t5b-bonfire.png` and `sheet-t5b-puddle.png` (the one shown
  to Thomas before D-0341: the bonfire's puddle, x 380..859, y 700..1079, mean of the display pictures 1800 to 3600 of p4's
  `i149-t5ep4r1-pt-m30-gi`, `-pteff-m30-gi` and `i149-t5evp4r1-ptwit-m30-gi`, and the difference with and without the cards x 8;
  made by a one-off script, not kept). PT only: the RT half of D-0341 rests on Thomas's word and the RT cost, no RT sheet.

## Uncertainty / unresolved questions

- H1 is not shown in DESIGN §7's strict sense: after RR the burst measure does not see the positive control (T2, H1's slot).
- H2 at the hall 0.4 to 0.5 % below the reference (the tail's likely share, not measured apart); the chair's camera does not hold still.
- H5 within 1 % at the still outdoor view; the interiors' repeats are not still enough to read it within the noise.
- Behind the flag: translucency (T6) code-complete and run, not shown (« T6's state »: one repeat a view, the High Wall unread, the
  departures from DS3's back-light uncaptured, the cost's parts unsplit); the GI's diagnostic bits on the
  specular left to later tranches. Done in T2: the stencil bit
  0x08 mirrored (path_mask; its effect at unmarked pixels untested), the integrator only where the traced sun serves and GB1.z is not
  read (the frame refused, counted),
  the furnace within 1 % (the 24x24 albedo table, run at w 1; with the gloss² weight E = F0 (S − w W) + w W lies between F0 S and
  the w 1 value, so the bound holds without a rerun).
- H3's cost (`t2/h3/cost.txt`) and H1, H2, H5 ran on build-t2b to t2g, before the gloss² weight and option b; option b adds an
  RtLocalLight per candidate light per vertex: its cost unmeasured (`ptgpu`, Next 1).
- One path a pixel gives RR a specular hit distance only where the path drew the specular lobe (DESIGN §4.2 step 3): unmeasured in
  motion (H1's bursts are still).
- The chair's display mean under one path 30.8 to 32.4 against 32.4 to 32.5 under two (`t2/h1/h1-t2-m40chair.txt`), the camera not
  still there: open.
- The stencil bit 0x08: no view with unmarked pixels compared, the marked share at the views run not measured.
- The sun's direct specular keeps the gloss² weight (DS3's DirSpecular takes Schlick's whole climb on its bounded lobe): the sun's
  Fresnel rim at a grazing, back-lit view weaker than DS3's, a departure not captured; a back-lit capture before the switch.
- H5 on the whole picture: 20 of 48 blocks beyond the repeats' spread at m30 (`t2/h5/mean-m30.txt`); base r1 7 pictures, the others 8.
- The chair's camera moves until late in its runs (H2I): H1's chair burst (1 of 48 blocks) read with that.
- H5 ran after D-0337 (01:52) without borderless (01:54 to 02:16), the runner's blocks borderless from H2I on.
- The GI's bias check (`rt-gi-mean.flag`, a test tool) restarts on more estimator changes than at main, with or without
  `rt-path.flag` (its key and a state row, step A): a test tool's correctness, accepted, no picture changes (the final review's M1).

## Artifacts produced or modified

- Builds in `evidence/I-0149/artifacts/`: `build-t1d` to `build-t1p` (each review's fixes; `build-t1p` the merged tree's), the
  object cache `cache-b`. Runners `Run-I149T1.ps1` and `Run-I149T1b.ps1` to `Run-I149T1f.ps1`; `furnace/`, `sercmp/`, `t1/`.
- `native/frame/rt_scene_test.cpp`: the Reflect block's size asserts 832 → 864, `path`'s offset, size and default asserted; T5: 864
  → 880, `path` at 848, `effects` at 832 with its zero default asserted (the cards' slots).
- T2: builds `build-t2a` to `build-t2g` (`build-t2g` main `64f8b808c` merged), runner `Run-I149T2.ps1` (blocks H1, H2S, H5, H3, H2I,
  H2J), analyses `Analyse-T2-H1.py`, `Analyse-T2-HdrNoise.py`, `Analyse-T2-Mean.py`, `Analyse-T2-H2I.py`, `Analyse-T2-H3.py`, sheets
  `Sheet-T2.py`, `Sheet-T2-Proposal.py`; their outputs in `t2/` (`h1/`, `h2/`, `h3/`, `h5/`, `sheets/`, `sheets-r2/`); log `runs-t2.log`.
- T2, the chair's sheen: builds `build-t2h` to `build-t2r` (`build-t2i` and `build-t2o` temporary diagnostics, never committed),
  blocks WALL to WALL5, DIAG, DIAG2, SHEET, CHAIR, VERIFY; analyses `Analyse-T2-Wall4.py`, `Analyse-T2-Chair.py`, `Analyse-T2-Verify.py`, sheets
  `Sheet-T2-Final.py`, `Sheet-T2-Thomas.py`; outputs `t2/wall/`, `t2/wall4/`, `t2/wall5/`, `t2/chair/`, `t2/verify/`, `t2/sheets-final/`, `t2/sheet-thomas/`.
- T4: builds `build-t4a` to `build-t4q`, runner `Run-I149T4.ps1` (blocks G, GA, W, W6, WA, WF, C, CF, CR, CG, WG, WS, WH, WM), log `runs-t4.log`,
  the runs `evidence/I-0066/artifacts/i149-t4*`; sheets `Make-I149T4Sheet.ps1` (`t4/sheets/`), the cost `Analyse-T4-Cost.py`
  (`t4/cost-wg.txt`, `t4/cost-wg-weighted.txt`), H6 `Analyse-T4-H6.py` (`t4/h6/`), the arms' pixel differences `Analyse-T4-Diffs.py` (`t4/diffs.txt`, `t4/diffs/`).
- T5: builds `build-t5a` to `build-t5p`, runner `Run-I149T5.ps1` (blocks E, EW, EV, EWV, EG, EGB), log `runs-t5.log`, the runs
  `evidence/I-0066/artifacts/i149-t5*`; the generator `t5/Make-EffectCardShaders.py` (`effect_card_gs.hlsl`, `effect_card_table.h`)
  from the census `evidence/I-0149/artifacts/t5/census/`; the sheets `t5/sheets/`; the pictures' readings `t5/Analyse-T5-Pictures.py`
  (`t5/pictures.txt`). The cost table read from the runs' `native_rt_gpu` rows by a reader not kept (the integrity review recomputed
  it within 20 µs).
- T6: builds `build-t6a1` to `build-t6a5` and `build-t6b1` to `build-t6b8` (`build-t6b4` interrupted, not used; `build-t6b6` the
  merged tree's, `b186cc452`, main `c7b5c6ebf` in it; `build-t6b7` the final tree's, `d978ea5b7`, EXIT 0, 186 PASS lines, none failed; `build-t6b8` the tree with main `cacf280a2` (lane A's 12.1 suite 7) merged in, `8bf834d35`, EXIT 0, 188 PASS lines, none failed), runner `Run-I149T6.ps1` (blocks S, S2, G), the sheets' reader `Analyse-T6.py`, the furnace `t6/furnace_t6.py`
  (`t6/furnace_t6.txt`); the files' census `t6/census/` (`Census.cs`, `Run-Census.ps1`, `Summarize.py`, which reads a `rows.pkl` made from it by a one-off
  step not kept; `t6/census/materials.tsv`, `gbuf_o1y.tsv`, from the programmes' census by a reader not kept, `SUMMARY.md`);
  the predicate's tools `t6/t6b/` (`MakeVertexList.py`, `DumpVertex.ps1`, `VertexColour1.py`, `PnColour1.py`; their listings and
  outputs in `t6/t6b/`: `vertex/`, `tess/`, `vertex-colour1.txt`, `tess-colour1.txt`); T6c's listings `t6/t6c/`; T6a's lobe `t6/lobe.py`, `t6/lobe.txt`; the runs
  `evidence/I-0066/artifacts/i149-t6s*` and `i149-t6g*`, log `runs-t6.log`, the readings `t6/s/` (slot 1) and `t6/s2b/` (slot 2); T6's sheet `Make-I149T6Sheet.py` (`t6/sheet/`).

## Next

1. The PT level's default switched to the integrator (one path, option b), on Thomas's word on a sheet, not before T6 is shown
   (DESIGN §4.3, §4.4; « T6's state »: the far side's probes made lazy and measured against T6's 1 ms, a still back-lit view of the
   banners, the departures and option b's wrap on the sheet; T6's own sheet from the kept pictures made, « T6's sheet »): before it, the integrator's cost as it now stands (H3 with `ptgpu`, the whole PC), RR's specular hit distance under
   one path in motion (a moving camera on a glossy floor); then the chain it replaces at that level (the sun's pass, `pt`, the GI,
   trace_hit) off, without adapters, in its own tranche.
2. T4's open points (« T4 », [RESULT-04-T4.md](RESULT-04-T4.md)): a crystal witness (a save with a crystal lizard or Friede), the m37 glass's darkening explained (two repeats first), the cost with water, outdoor glass or cloud cards and crystals on screen; then T7 to T9 in DESIGN §8's order (T7: « Next » 6). T3's sub-settings: their Medium and Low values and
   their cost measured, the menu rows and the presets, at workstream 15 (`rt-<sub>-low.flag`, `rt-<sub>-medium.flag` for its runs):
   `rt_reflections`' Medium and Low the same levers today (a second lever, or one lower step), `rt_shadows` a lever on RR's frames
   (today greyed and run High there), a live change's blend in the histories.
3. The effect cards, on by default (D-0341, Thomas 2026-12-06 on T5b's sheet and cost): their place in Reflections' Medium and Low with
   those levels (« Next » 2, workstream 15). T5's named limits left: the walk re-reading the kept cards' texels, the
   8-texel class coarse; the spells' share in the water unmeasured (camera-look shots do not align: a still view with a cast would).
4. Behind the flag, later tranches: T6c, skin's traced subsurface, after the PT default switch and only if a sheet of skin shows
   the screen blur's errors (DESIGN « T6c, what it would change », D-0342), the GI's diagnostic bits on the specular; H1 in DESIGN §7's strict sense if a
   measure that sees the positive control after RR exists.
5. Closed: the merge gate's quoted old trace (RESULT-07 « « Next » 5: the quoted old trace »).
6. T7, the medium on the paths ([DESIGN-T7](DESIGN-T7.md), two design reviews answered, lane A's agreement on 2026-12-07): code after
   lane A's `claude/a-i144-split` merges, behind `rt-path-medium.flag`. Lane A's side first, in its lane (D-0332): `FogTermColours`,
   `FogBankCell`'s split (the default path's `float4` unchanged, an A/B check), the three textures in `fog_solve`, the constants
   row; then lane B's `FogLeg` and its plumbing (T7a, merged partial: RESULT-08-T7 « Where T7a stands » lists what is open); T7b, T7c, T7d's PT half written behind their flags (lane B's fifth thread, RESULT-08-T7), their sheets at m30, the Road, m37glass and farronsw, not yet at DESIGN-T7 §8's views (a sunlit window over a floor, a room in the banks, open water in bright mist), with a same-arm floor, the cost and the reference arm; T7b's outside point weighted by the strata (the final review's M1), T7d's RT half not now (the coordinator's choice on Thomas's delegation, 2026-12-08, not his word); T8 studied in [DESIGN-T8](DESIGN-T8.md), its §7 choices Thomas's. DESIGN-T7's reading of DESIGN §6's « each
   leg » is the coordinator's choice on Thomas's delegation for the night (2026-12-07 04:32 Paris), not his word, behind the flags; he is told on his return; a solid's inside as a medium, left out of T7a to T7d, has no tranche until his word.
