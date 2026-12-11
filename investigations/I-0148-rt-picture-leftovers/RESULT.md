# I-0148 result: Workstream 12.2, the RT picture's leftovers

## Conclusion

Opened 2026-12-04 05:04 (Paris), lane B, from main `d3682ced2`; step 1's tranche the same morning (two slots, 31 runs), test tools
and evidence only, merged `f44be1f37`; « Next » in three more threads the same day (the third to eighth slots). No default picture
changed; one rule added, Thomas's (2026-11-27): the game's V-sync held off while frame generation runs (off by default).
**H3 closed**: inside one run, the probes' variant against the default (pictures 300 frames apart, a linear drift cancelled) shows no displayed effect detected above about 1 to 4.5 Y a block at one view (`m40chair`);
the variant stays a test tool, off as it was (the coordinator's delegated decision, 14:41). **H2 carried, its free lever not kept**:
NRD's denoised diffuse GI holds 0.77 of its one-ray input (a loss that shrinks with the samples; the recurrent blur and the
firefly suppressor refuted as its main share); the diffuse hit distance flat near, cycled inside one run, moves the whole picture by
at most 0.25 Y against a gap of 0.5 to 0.8 Y between RR's and NRD's frames; left: RELAX, and the share of the local lights' two
paths. **H1 not shown, carried**: at the candle-lit view every light traced is no quieter than `pt`'s one-light pick within the
repeats' spread, but the lever measures noisier, which it cannot be: the measure's sensitivity unproven (a positive control
first); the many-light view uninformative; ReSTIR DI neither justified nor ruled out. **CONTRACT step 3**: the V-sync held off
while frame generation presents, the player's choice kept (written, reviewed, seen engaging and releasing in a run), except the
menu's V-sync row, which still shows the saved choice (E's, not queued until now). **CONTRACT
step 2**: the interior PT cost measured before main's D-0335 and D-0336 (the fog's D-0320 default, its local lights off), 14.7 ms at
1280x720 in Anor Londo's hall (Firelink 15.3; the RT level 11.2 and 10.2); the merged tree's to measure again.
**H4** closed statically, live in workstream 14.

## Step 1, the static reading (2026-12-04)

- **The two frame kinds** (scene_pass_frame.cpp `RrFrame`, `RtNrdFrame`, `RtGiFrame`): a traced main-view frame is either RR's
  (a DLSS mode with Ray Reconstruction on) or NRD's (any other traced frame: the TAA, DLSS or DLAA with RR off). What differs
  between them on the current tree, read in the code:
  - the local lights (scene_pass_lighting.cpp `EncodeRtLights`): RR's frames draw `pt` (rt_lights.hlsl; every light of the tile a
    candidate, one picked with probability p̂ / Σp̂, one ray to a point of its sphere, the sphere a share of its range,
    `kRtLightRadiusShare`); NRD's draw `shade` with `kRtLightsCast` (the lights the original shadowed whole, the four strongest of
    the others one sharp ray each, the rest unshadowed);
  - the sun: a cone sample on RR's frames (`kRtSunAngularRadius`), a sharp ray on NRD's;
  - the GI and the specular ambient: raw one-ray signals into the lit HDR that RR denoises on RR's frames; on NRD's, `nrd_signal`
    (demodulated GI, the specular lobe's L, REBLUR's packing with `sanitize`), REBLUR_DIFFUSE_SPECULAR (rt_denoise.cpp, NRD 4.17.3,
    its default settings but the hit distance's A, B, C), then `gi_compose` and `spec_compose` (REBLUR's unpacking);
  - the resolve: RR (no exposure given, its guide §3.7) against the TAA, or DLSS / DLAA given DS3's exposure texture.
- **The local-light estimator** (`pt`): the estimate's luminance is Σp̂ × v whichever light is picked, so it has no firefly;
  its noise comes from the visibility of the picked light and its colour alone (H1).
- **The probes** (rt_reflect.hlsl `probe`, `ProbeExit`): every ray starts on the face of the object's box it leaves by, whatever
  stands between the box's inside and that face (H3).
- **A size off 16:9**: no aspect constant in the traced passes (a search for 16:9's numbers in `native/renderer` and the bootstrap
  finds only the grain's and the occlusion's height-relative scales); the lens scales are per axis (`RtEyeAt`); NRD and RR take
  the render extent. The game makes the window 16:9 (I-0132 `r12e-final-1610`).

## Step 1's diagnostics and runs

Test tools (off by default, bounded runs only, `a653a0c14`): `rt-lights-exact.flag` (H1: on RR's frames `pt` traces every light
of the tile with its own ray, unweighted: the estimator's expectation without its pick); `rt-gi-mean-out.flag` (H2: with
`rt-gi-mean` on NRD's frames the bias check reads `gi_compose`'s denoised output in place of `nrd_signal`'s input);
`rt-probe-inside.flag` (H3: a probe ray whose start, seen from the box's centre, lies behind a surface's back is not counted).
Runner modes (Run-R7aGi.ps1): `dlaaexact`, `ptexact`, `nrddlaa`, `dlaamean`, `nrddlaamean`, `taamean`, `nrddlaaout`, `taaout`,
`probeskyw(in)`, `probehitw(in)`, `probein`. (H1's four and H3's `*in` modes removed since: « Step 1's fixes and reviews »)

Step review (fresh, high, `009201327..a653a0c14`): no High. **M1** `rt-gi-mean-out` not journalled (a refused flag would have
passed an input mean for an output one): journalled with its refusals. **M2** H3's back segment could meet the probed object
itself (a character's cape, hair cards) and drop rays as « beyond a back »: only a static, opaque surface's back counts now (no
skinned instance, no alpha-tested slice); a static prop's own open mesh met from behind is not told apart (a limit, named in the
shader). Lows: L1 env_regions' stale mean use dropped; L2 `RT_LIGHTS_EXACT` in the build's twice-written check; L3 the enum's
comments; L4 the H1 and H3 rows journal their refusals, H1's names RR's frames; L5 gi_compose's default order restored, and the
tools' code in the default `pt` and `probe` (register pressure, unmeasured) is removed or compiled apart before any merge.
Fixes in `dd562ff75`. Its review (fresh, high, `a653a0c14..dd562ff75`): no High. **M1** the GI's two tools wrote no row when the
rays were unusable: journalled. **M2** gi_compose's default reads not in their original order (the comment said they were): the
original order back, the tool's read apart. L2 H3's comments say « the first surface met » (as the code tests). L3 the tool's
read once. L1 not applied: its premise, `pt` only at the PT level, does not hold (scene_pass_lighting.cpp `EncodeRtLights`:
`pt=(rt_pt_now_ || cast) && rr_now_`, `cast` D-0318's default, so every RR frame); the probes' tool row names where it acts.
H1's lever added as a test tool (`rt-lights-split.flag`, modes `dlaasplit`, `ptsplit`): the four strongest lights of the pixel
each a ray, one RIS pick among the rest. Fixes and lever in `6e289d6df`, which did not build (`out` an HLSL keyword, a shadowed
`row`: fixed in `13f78de08`, `ae4542a58`). Its review (fresh, high, `dd562ff75..6e289d6df`): **H1** that tip did not build (fixed
after, built: `build-s1c`). **M1** the default `pt` carries both tools' branches (register pressure unmeasured): as L5 above, removed
or compiled apart before any merge. Lows: L1 the lever's bit in the build's check; L2 the lever refused beside `rt-lights-exact`
(which wins); L3 its own rays' salts 0x10000 + k, apart from the picks'; L5 its bit named `kRtLightsTop4` (not D-0318's
`RtLightsSplit`); L6 comments. L4 (the targets computed three times on the lever's frames) left: the tool's cost alone, not timed.
Answers in `4808b4035`; its review (fresh, high, `6e289d6df..4808b4035`): no High or Medium. Lows, carried to the tools' removal
or compiling apart (the build `build-s1d` runs the code as reviewed): L1 the lever's salts 0x10000 + k meet the picks' past 65,280
lights in a tile (unreachable; the bound to state or 0x20000 + k), L2 rt_ao.hlsl's salt registry without the two tools' salts,
L3 the build check's C++ pattern not anchored (`\b`).
REBLUR's settings as test tools (`7c16a07f1`, H2's second slot: `rt-nrd-no-firefly`, `rt-nrd-no-fast-clamp`, `rt-nrd-no-prepass`,
modes `taaoutff`, `taaoutfc`, `taaoutpp`, `taaoutall`); its review (fresh, high, `0dcd2240c..7c16a07f1`): no High. **M1** the NRD
tools journalled only inside the rays' block (no row when the rays were unusable): their rows moved before it, each naming
`"frames":"nrd"` or its refusal. **M2** the energy may go elsewhere than the three settings: two more, `rt-nrd-no-stabilize`
(`maxStabilizedFrameNum` 0) and `rt-nrd-firefly-3` (the temporal accumulation's suppressor eased, `fireflySuppressorMinRelativeScale`
3; it cannot be removed whole), modes `taaoutst`, `taaoutf3`, all five in `taaoutall`. L1 the comment names the specular too; L2
the rows' frame kind. Answers in `416008e3e` (built `build-s1f`).

The first slot (`Run-I148S1.ps1`, `build-s1d` = `4808b4035`; ASUS, Firelink's save, `-Still`, 1280x720, labels `i148-s1-`): H2 at `m40` (`dlaamean`, `nrddlaamean`, `nrddlaaout`, `taamean`,
`taaout`: the means each denoiser is given and NRD's output, then the presented frames' YAVG); H1 at `m40chair` with world-burst
(`dlaa`, `dlaaexact`, `dlaasplit`; `ptsrc`, `ptexact`, `ptsplit`: the temporal noise by Get-Stability.py, the means equal); H3 at `m40`
(`probeskyw` against `probeskywin`, `probehitw` against `probehitwin`: the misses' share and mean direction; `probeobs` against
`probein`: the characters' ambient rows and pictures).

## Evidence

- **The first slot** (2026-12-04 06:17-06:49 Paris, 17 runs, no fault (`nrddlaamean` ended by the controlled stop after 8,204 frames, its mean over 1,917 frames against 1,797; the TAA pair confirms its ratio), the save restored by hash at each; `runs-s1.log`; the
  reads `compare-s1.txt`, `stability-s1.txt`, `probes-s1.txt`, `probe-records-s1.txt` by `Analyse-S1.sh`, all in
  `evidence/I-0148/artifacts`):
  - **H2, OBSERVED.** The displayed mean Y (every third pixel, frames 1800, 2700, 3600): RR 45.13, 45.25, 45.12; NRD with DLAA
    44.33, 44.51, 44.62; NRD with the TAA 44.39, 44.46, 44.50: NRD's frames 0.5 to 0.8 steps darker, as R8d. The GI estimate
    each denoiser is given is the same (NRD's input against RR's 0.9969 with DLAA, 0.9946 with the TAA, Compare-GiMean at
    3600); NRD's denoised output against its input **0.7733** (DLAA) and **0.7756** (the TAA), blocks' median 0.85, p5 0.60:
    REBLUR loses about 23 % of the one-ray diffuse GI's energy on a still view. Which of its settings does it: the second slot.
  - **H1, not read.** The burst at serial 2400 met `m40chair`'s teleport (about 2420-2480: the mean Y jumps inside the burst on
    every run but `dlaa`), so its temporal figures mix two views; the burst moved to 1800 frames after the first world frame for
    the second slot.
  - **H3, partly shown.** Without the tool 17.9 to 18.7 % of the probes' counted rays miss (composed and `no_candidate`; mean
    direction y −0.71 to −0.72, as I-0147); with `rt-probe-inside` 11 to 13 % of the rays are not counted (sky witness: 1,440 to 1,458 → 1,266 to 1,278; hit witness: 15 to 16 %)
    and the misses fall to 12.0 to 12.1 % (direction still y −0.72 to −0.76); the hit witness's back faces 5.4-6.2 % → 2.5-3.3 %.
    The characters' traced band 0 (`probe-keys-s1.txt`, `Read-ProbeKeys-S1.py`: each character by its model and baked band 0, the
    mean over its rows with a traced value): the six bonfire models 0.012-0.017 → 0.005-0.010 (0.45 to 0.59 of themselves); a
    character of baked band 0 0.19 (two models) 0.0020-0.0023 → 0.0007-0.0008 (0.34 to 0.36); four models of baked band 0 near 0
    unchanged (0.95 to 1.03); one-row passers-by 0.68 to 1.06. The rays started beyond an opaque back brought 41 to 66 % of those
    characters' traced ambient (what remains: 0.34 to 0.59). The player's back on the displayed frames (`reads-h3h2.txt`, a 120x160 crop): 96.88 / 95.89,
    93.06 / 97.54, 95.86 / 94.07 (off / on, frames 1800, 2700, 3600): the idle animation moves more than the tool, no reading. The
    remaining downward misses are not explained (the floor met from its front, a hole, a floor outside the view mask: not read).
- **The second slot** (2026-12-04 07:10-07:36 Paris, `build-s1f` = `416008e3e`, 14 runs, no fault, the save restored by hash at
  each; `runs-s2.log`; the reads `compare-s2.txt`, `stability-s2.txt`, `stability-roi-s2.txt` by `Analyse-S2.sh`, the map
  `h2-ratio-map-s2.png`):
  - **H2, the five settings do not explain the loss.** NRD's output against its input (the TAA, `m40`, Compare-GiMean at 3600):
    0.7704 as they stand; anti-firefly off 0.7838, the fast history's clamp off 0.7690, the diffuse prepass off 0.7271 (worse),
    the stabilization off 0.7839, the accumulation's suppressor eased (3) 0.7768, all five 0.7744. Against the default output each
    moves it by -5.6 % to +1.8 %. The loss is spread over every brightness (`reads-h3h2.txt`: 16-pixel blocks, every second pixel,
    each pixel's accumulation over its frames, by deciles of the input: 0.87 in the darkest, 0.81 to 0.87 in the middle, **0.70 in
    the brightest**, which carries 48 % of the input's energy). Read statically since:
    REBLUR's spatial passes weight each tap by how close its hit distance is to the centre's (REBLUR_Common_SpatialFilter.hlsli,
    `ComputeExponentialWeight` over the hit distance with `1 / nonLinearAccumSpeed` as its sharpness, so about 31 at a converged
    history), and the history is the blurred output: a radiance that correlates with its ray's length is weighted away. Not yet
    measured (the next lead: `minHitDistanceWeight` at its maximum 0.2, a flat hit distance, a flat signal).
  - **H1, inconclusive.** At `m40chair` (the candle-lit corridor; the burst from each run's `world_burst_window`), the per-pixel
    standard deviation over 32 frames: DLAA 0.843, `dlaaexact` 0.738, `dlaasplit` 0.622; the PT level 0.543, `ptexact` 0.702,
    `ptsplit` 0.676 (`stability-s2.txt`; by region, `stability-roi-s2.txt`: Get-Stability.py `--roi wall=200:300:320:200
    arch=400:120:360:140 rwall=820:260:180:200 floor=760:560:240:140 hud=1080:650:180:40`). The region under the soul counter, a
    control, moves as much between runs (0.33 to 0.47) and the PT level's order is the reverse of DLAA's: one run a mode decides
    nothing. The lever dropped, H1 carried.

## Step 1's fixes and reviews

- **H3**: written as the default in `bec59a284`; its step review (fresh, high, `4e205c015..bec59a284`) **M1**: a default that cuts
  characters' traced ambient with no before/after picture nor Thomas's eye, the leak under the floor not shown closed, « static » in
  the code meaning « not written by rt_skin » (L1 to L6: the rows, the stale flags, a cost mode, comments, the mode names). Put back
  as a test tool (`826af9bf3`); that tip's step review (`5738b83da..826af9bf3`): no High or Medium, Lows on « static » in two
  comments, the runner's cleanup list, a bit set while its row says off. The final review (fresh, xhigh, `main...826af9bf3`) **M1**:
  the tool's second trace still in the default `probe`, its cost unmeasured, against two earlier answers (« removed or compiled
  apart before any merge »): **the tool removed** (`probe`, the enum, the bootstrap, the runner's modes; its flag in the retired list
  and the runner's cleanup), to come back as a variant (« Next » 2). Its **M2** (the records matched by model name, pairing
  different characters): read again by model and baked value, `probe-keys-s1.txt`, the evidence above corrected.
- **H1**: `rt-lights-exact` and `rt-lights-split` removed from `pt`, the bootstrap, the build's check and the runner (`bec59a284`; the
  modes `dlaaexact`, `ptexact`, `dlaasplit`, `ptsplit` named above no longer exist); the final review's **M4**: the CONTRACT
  refutes H1 only on a candle-lit and a many-light view both showing no difference, so H1 is carried (« Next » 3), not refuted.
- **H2**: the tools kept (the REBLUR settings, C++ alone; `gi_compose`'s check, one uniform test a pixel, not timed); the check now
  accumulates the output clamped as the compose adds it (the final review's L4); its on-row names `"frames":"nrd"` (L3).
- **H4**: closed statically; a live window off 16:9 carried to workstream 14 (the final review's L8).
- The final review's M3 and the integrity review (fresh, `main...826af9bf3`; M1 the two models the per-name read showed collapsing,
  L1 figures without a saved read, L2 a conclusion stronger than its evidence, L3 ranges, L4 an irregular end, L5 « merged » written
  before the merge): the reads saved (`Read-H3H2-S2.py` → `reads-h3h2.txt`, `Read-ProbeKeys-S1.py` → `probe-keys-s1.txt`, the
  regions in `Analyse-S2.sh`'s `--roi` read), the figures above corrected. The final review's L5, L6, L7 answered in the
  same commit. Its step review (fresh, high, `826af9bf3..d1af831cf`): no High; **M1** the share H3's rays
  brought written as « a third to a half » where `probe-keys-s1.txt` gives 41 to 66 %: corrected; L1 the rays not counted (11 to
  13 %, the hit witness 15 to 16 %), L2 the regions' read added to `Analyse-S2.sh`, L3 STATE's time: corrected.

## « Next », the second thread (2026-12-04, branch `claude/b-i148-s2`)

- **H2, read statically** in NRD 4.17.3: REBLUR_Common_SpatialFilter.hlsli weights each tap by
  `minHitDistWeight + ComputeExponentialWeight(hs, a, -h·a)` with `a = 1 / nonLinearAccumSpeed` and `h` the centre's accumulated
  normalized hit distance (Common.hlsli `GetHitDistanceWeightParams`); `minHitDistWeight = minHitDistanceWeight × fractionScale × smc`,
  multiplied again by `nonLinearAccumSpeed` outside the pre-pass, so near 0 on a converged history. The centre's `h` is an average,
  the taps far from it (the long, bright rays, the sky's) weigh almost nothing: a loss where the radiance grows with the hit distance
  (INFERRED, to be measured).
- **Test tools** (off by default, bounded runs only, journalled with `"frames":"nrd"` or their refusal; `2cec40566`, `71be73110`):
  `rt-nrd-hitdist-weight-max` (`minHitDistanceWeight` 0.2, its maximum), `rt-nrd-flat-hitdist` (the diffuse hit distance given flat at
  1) and `rt-nrd-flat-hitdist-near` (flat at 0.05: the same weight removed with a small footprint, the step review's M1, since the
  value also sets the spatial passes' radii and the history fix's stride), `rt-nrd-flat-signal` (the diffuse radiance 1 on every traced
  pixel, its input check reading it too). Modes `taaouthw`, `taaouthd`, `taaouthn`, `taameanfs`, `taaoutfs`.
- **H3's variant** (`654e9b5b1`): `rt-probe-inside` back as a pipeline compiled apart (`rt_reflect_probe_inside`, `RT_PROBE_INSIDE` 1),
  taken by EncodeProbes under `kRtReflectProbeInside`; the default `probe` shader unchanged; refused without the cache (the probes'
  rays need it). Modes `probein`, `probeskywin`, `probehitwin`, `probegpuin`.
- **Step review** (fresh, high, `7808a0835..654e9b5b1`): no High. M1 answered (the near value above); L1, L2 comments; L3 the
  refusal without the cache. **L4** (accepted): the flat tools' test sits in the default `nrd_signal` (one constant read and two
  uniform selects a pixel on NRD's frames, not timed); removed with the tools once H2's fix is chosen. **L5** (recorded): the variant's
  pipeline, once made, joins the precompile list beside the module (`native-pipelines.v3.psc`) until it ages out, as every test
  pipeline does.
- **The start check of `7808a0835`** (Thomas's « vas-y », 2026-12-04 10:30, `cmsg_01WS3kM3ZoUH1zM6HanT1et6FzD1BbsU6GvichnbwkvqoB`):
  passed, restored (11:11, `evidence/I-0148/artifacts/startcheck-7808a0835.log`).
- **The third slot** (2026-12-04 11:11-11:34 Paris, `build-s3c` = `71be73110`, the ASUS, Firelink's save, `-Still`, 1280x720, 13 runs,
  no fault, the save restored by hash at each; `runs-s3.log`; the reads `compare-s3.txt` by `Analyse-S3.sh`, `probe-keys-s3.txt` by
  `Read-ProbeKeys-S3.py`, the sheet `h3-sheet-s3.png`):
  - **H2.** NRD's output against its input (Compare-GiMean at 3600, the TAA): as it stands **0.7774** (slots 1 and 2: 0.7756, 0.7704);
    `minHitDistanceWeight` 0.2 0.7737 (no change); the diffuse hit distance flat at 1 **0.8078**, flat at 0.05 **0.8507**; the flat
    signal **0.9966** (blocks 0.9965 to 0.9969). OBSERVED: the loss needs a varying signal (no structural loss: the packing, the
    compose, the check's accounting are cleared); the hit distance's weight explains 3 to 7 points of the 22, and a smaller footprint
    keeps more (0.05's small radius above 1's widest). INFERRED, not measured: the rest is in REBLUR's variance-driven steps, the
    temporal accumulation's firefly suppressor first (REBLUR_TemporalAccumulation.cs.hlsl 931-942: the result's luminance capped at
    the history's × (`fireflySuppressorMinRelativeScale` + 38 / (N + 1)), about 3.2 at N = 30, so a one-ray sample far above the
    history, the sky's or a lit wall's seen from a dark interior, is cut; slot 2's eased scale 3 and the pre-pass off, worse at
    0.7271, fit it); no ReblurSettings field removes it. Refuted by the fourth slot: `maxBlurRadius` 0 turns the suppressor off
(TemporalAccumulation 935) and moves the loss by under a point (the final review's L1). The displayed frames: NRD's mean Y 44.33 to 44.62 against RR's 45.12 to 45.25 (slot 1, `compare-s1.txt`, the whole picture):
    about 1.5 % of the picture, not all of it the GI's (RR's frames also differ in their local lights and the sun's penumbra:
    INFERRED, the final review's L5).
  - **H3.** The variant reproduces slot 1 (`probe-keys-s3.txt`: the bonfire models 0.45 to 0.58 of themselves, the baked-0.19
    character 0.36 and 0.72); the probes' pass 77.6 µs → 110.0 µs a frame (+32 µs, +41 %; the frame 9,078 → 9,105 µs, `probegpu`,
    `probegpuin`, serials 2400 to 4200, 1280x720 at the RT level); the displayed mean Y at this view 44.27 → 44.46 (noise: the player
    alone is in view, the affected characters are not). The sheet for Thomas needs a view where they stand (« Next » 2).

## « Next », the third thread (2026-12-04, branch `claude/b-i148-s2`): H2 carried, H3's sheet

- **Tools** (`b6ca3f9a8`; both step reviews answered in `85be1a037` and `6fc5fd746`): `rt-gi-paths-N` acting on NRD's frames
  (`nrd_signal` averaged N GI paths and their normalized hit distances; a bounded run alone, journalled `native_rt_gi_paths_nrd`);
  `rt-nrd-no-blur` (`maxBlurRadius` and `minBlurRadius` 0) and `rt-nrd-blur-8` (`maxBlurRadius` 8), refused together. The first step
  review (fresh, high, `bd4fa3795..b6ca3f9a8`): no High; **M1** the blur tools also move the temporal accumulation's firefly
  suppressor, the history fix's sigma and the pre-pass floor (named in `rt_denoise.h`; the confound is read below); **M2**
  `rt-gi-paths` acted on NRD's frames ungated (gated by `WitnessToolsAllowed`, journalled); **L1** blur-8 beside no-blur (refused);
  **L2** the hit distance's start (as before). The second (`b6ca3f9a8..85be1a037`): no High; **M1** one path's hit distance was
  normalized with GiSample's view Z, 0 on an untraced pixel with a surface (equal to the old value only through the saturate below
  99 970 m): normalized at the pack with SpecularSample's, as before; **L1** two comments (the bounded run); **L2** no-blur also lifts
  the hit distance's clamp to its history (which sets the history fix's stride) and touches the specular (named); **L3** the
  refusal's order; **L4** the default `nrd_signal` compiled the paths' loop, its cost unmeasured: read below, then the loop removed.
- **The fourth slot** (2026-12-04 12:01-12:42 Paris, the ASUS, Firelink's save, 1280x720, the TAA (NRD's frames), offline, the save
  restored by hash at each run; 19 runs, no fault; `build-s4b` H2 and H3 (its `nrd_signal` gave an untraced pixel with a surface the hit distance 0, not main's: the second step review's M1, fixed in `85be1a037` after these runs; its one-ray output 0.009294 reads 0.7713 against the rerun's input, against 0.7724 for `build-s4c`'s own pair: negligible, the integrity review's L1), `build-s4c` the check, `build-s4d` H3 still and COST;
  `runs-s4.log`; the reads `compare-s4.txt` and `compare-s4r.txt` (Compare-GiMean at 3600), `noise-s4.txt` (`Read-Noise-S4.py`),
  `probe-keys-s4.txt` and `probe-keys-s4s.txt`, the sheets `h3-s4/` and `h3-s4s/`):
  - **H2, NRD's output against its one-ray input** (the reference the check's rerun `i148-s4r-m40-taamean`, 0.01205; slots 1 to 3:
    0.0120 to 0.0121): one ray **0.7724** (its paired run); two rays **0.8201**; four **0.8561**; four with the flat near hit distance
    **0.9034**; no blur **0.7791**; blur 8 **0.7716** (each run's output against the rerun's input, not against its own run's: the
    four rays' paired ratio, against their own input, is **0.8647**). The four-ray input reads 0.9900 of the one-ray one (INFERRED
    unbiased with the paths: one ratio, and two one-ray inputs of this slot differed by 11 %). The slot's first `taamean` read 1.1089 of the rerun (0.01336) and its displayed middle Y 40.12 against 39.79: one run
    out of line, unexplained, set aside (the output runs agree with slots 1 to 3 at 0.0093).
  - OBSERVED: the loss shrinks with the samples a pixel (22.8, 18.0, 14.4 points at 1, 2, 4), and the blur's radius moves it by under
    a point either way. With M1's and L2's confound (no-blur also lifts the suppressor and the hit distance's clamp), all of those
    together move it by under a point too. **The recurrent blur refuted** as its main share; the loss is the variance's, in REBLUR's
    temporal and spatial steps; which step stays unknown (none of the five settings of step 1 moved it), INFERRED.
  - **COST** (`rt-gpu-measure`, the `native_rt_gpu` rows of the `i148-s4-m40-rtgpu`, `-rtgpup2` and `-rtgpup4` runs' `startup.jsonl`; `compare-s4.txt`'s COST block is empty, read before these runs: the integrity review's L4; serials 3600 and 4200, 600 frames each but the four rays' 4200, 497, the TAA at the RT level): the frame 9,231 µs at one ray,
    13,567 µs at two, 18,883 µs at four; `rt_reflect` 5,968, 10,278, 15,600 µs: **the second GI ray costs 4.3 ms** at 1280x720, the third and fourth about 2.7 ms each (one to four rays +9.65 ms, 3.2 ms a ray).
  - **The displayed picture**: the middle's mean Y at the still view (y 40-560, x 320-1240) 39.79 and 39.88 for two runs of the
    default, 39.95 at four rays, 39.75 at four with the near hit distance, 39.68 and 39.74 with the blur tools; but the default
    picture's runs in `noise-s4.txt` range from 39.41 (slot 3's `taaout`) to 40.12 (this slot's first `taamean`), 0.7 Y, wider than
    the NRD-to-RR gap itself (0.5 to 0.9 Y on the whole picture at slot 1's view; no RR run read in this middle region, so the two are different measures: the integrity review's L2): one run a mode cannot resolve a lever on the displayed picture (the final review's M1).
    Slot 3's paired flat-near run read 39.84 against its default's 39.41 (+0.42, one run each). The fine noise (|Y − its 5×5 mean|)
    2.73 to 2.77 in every run (texture detail dominates).
  - **H2 carried, no default changed.** The loss is real (22 % of the one-ray diffuse GI on NRD's frames; the displayed gap against
    RR's about 1.5 % at slot 1's view, part of it INFERRED the GI's), its cause not isolated (the final review's M1). More rays are
    not worth their cost (4.3 ms for the second, 9.65 ms for four). The free lever, the diffuse hit distance flat near (0.85 at one
    ray, no cost; it sets REBLUR's footprint everywhere), is unresolved on the displayed picture: it needs repeats or an in-run
    toggle (« Next » 2). RELAX for the diffuse (its history taken before its A-trous) is untried, a larger change. NRD's frames are the fallback without RR (the TAA, DLAA or DLSS without RR). **L4**: the default `rt_reflect` read 5,968
    µs here against 5,810 µs in slot 3 (`probegpu`, build-s3c, before the loop): +158 µs, the paths' loop's register pressure likely
    (INFERRED, one run each); the loop and the flat tools are retired (`nrd_signal` back to main's, by its diff; their code at
    `6fc5fd746`; the retired flags journalled `"refused":"retired"`). REBLUR's settings tools stay (CPU side, no cost).
  - **H3 with the characters.** The camera's looks (no `-Still`) do not align between two runs (the differences are the camera's
    shift: `h3-s4/`), so a still pair at the Shrine Handmaid's chair view (`m40chair -Still`, frames 2700 to 3600 held;
    `h3-s4s/h3-s4s-pairs.txt`). The pair measures the variant brighter: the whole picture's mean Y 28.56 against 29.85 at 3600
    (the held frames, read by the integrity review from the world files, not in `h3-s4s-pairs.txt`: 2700 −0.18 (27.51 → 27.33), 3000 +1.16, 3300 +1.24, 3600 +1.29; 2700's sign unexplained), the largest-difference 320-pixel crop 73.85 against 80.42; the final review read the
    lower centre (y 540-720, x 320-800) about +11 % and the floor right of the player about +15 %, his back within ±1.3, the far wall
    within +0.13. **The pair is unequal**: the player's stance differs between the two runs, his leg hiding the candle at his feet in
    the off run and not in the on run, so the flame and its glare differ (D-0299: not compared). The probes' records: the male
    sets of keys 0.015 and 0.0 (FC_M_0000, FG_A_2012, FG_A_7002, HR_A_0101) 0.74 to 1.04 of themselves; the male baked-0.19 set
    FG_A_7002 0.39, FC_M_0000 0.73; three female sets (FC_F_0000, FG_A_2011, FG_A_7003, HR_A_0105, apart by their baked band)
    0.45, 0.07 and 2.3 to 3.1 (`probe-keys-s4s.txt`); the characters that move most are not identifiable in the still. OBSERVED: the
    variant changes some characters' traced ambient both ways by large factors; its displayed effect is not measured (an unequal
    pair). The sheet `h3-s4s/` was shown to Thomas as « no visible difference » before the final review found the pair unequal;
    his « D'accord » to keep it off (2026-12-04 13:15 Paris) rested on that sheet and is not taken as his decision: the default stays
    off as it always was (no change), his decision asked again on a valid pair; the record corrected to him in the thread. The
    variant stays a test tool, off by default (+32 µs).

- **The retirement's step review** (fresh, high, `6fc5fd746..e6280f7d6`): no High; **M1** the cost a ray was misstated (4.3 to 4.8
  ms a ray: the second costs 4.3 ms, the third and fourth about 2.7 ms each), corrected above and in the conclusion; **L1** the
  retired flags back in the runner's cleanup list (a killed run's file removed); **L2** `rt_denoise.h`'s comment on the retired bits;
  **L3** the four-ray run's last row (497 frames) and +158 µs. Comments and records only, the code unchanged.

## « Next », the fourth thread (2026-12-04, branch `claude/b-i148-s3`): H3 inside one run

- **Tools.** `692d963ee`: `rt-probe-inside-cycle.flag`, the probes' variant on every other world picture's frames inside one bounded
  run (the k-th picture the default for k odd, the variant for k even, 300 frames after its switch; the states' ambient dropped at
  each switch; the runner's `probecyc`). `ae51ffbd6`: `rt-nrd-flat-near-cycle.flag` for H2 (« Next » 2, below), and the first step
  review's answers. That review (fresh, high, `92f633a18..692d963ee`): no High; **M1** a share variant (witness-variant.txt) latched
  the cycle's bit and could store the other side's on a frame the render worker encodes: the cycles' bits are kept out of its latch
  and carried in its store (no witness-variant.txt in the runs below: they are not affected); **L1** no world pictures, no switch:
  refused then; **L2** the cycle modes need `-Still` (the runner refuses them without); **L3** comments (the epoch is what drops an
  answer of the other side).
  The second step review (fresh, high, `692d963ee..ae51ffbd6`): no High; **M1** NRD has no epoch, and the picture's own frame,
  drawn on the render worker, could take the next side's bit: the NRD cycle now switches at the third BeginFrame after a picture's
  mark (frame S+1's post waits for job S), so the picture's frame and the next keep the old side (`dc043dcfb`); **L1** NRD's history
  is not reset at a switch: REBLUR's 30 accumulated and 63 stabilized frames leave at most about 1 % of the old side at the next
  picture (a pure decay's bound; it narrows the difference, never widens it); **L2** the frames NRD drew with the variant now in the
  cycle's rows (`variant_frames`: 0 where RR or the PT level runs); **L3** the runner's -Still check inside its try (its END written);
  **L4** kWarmKinds' comment.
  The third (fresh, high, `ae51ffbd6..dc043dcfb`): no High; **M1** steps the draw gate leaves undrawn post no job, so counting
  BeginFrames did not guarantee the picture's job was done: the switch now waits until the render worker's completed jobs pass their
  count when the mark is seen (at most the picture's job is outstanding then; inline at once); **M2** NRD's history claim corrected
  (30 accumulated frames, the stabilization's weight min(the accumulation's, 63/64): under 0.1 % of the old side at the next
  picture); **L1** the rows' `variant_frames` a snapshot (said); **L2** the frames between a picture and its switch on either side (said).
  The fourth (fresh, high, `dc043dcfb..491e3ef8a`): no High, no Medium; **L1** world-burst.flag's pictures (every frame from a
  marked one) could straddle a switch: both cycles refused beside it, one refusal row each (`3a9581b88`; the H2 runs below have no
  burst). It names one assumption it did not check, older than this tool: no BeginFrame inside Post's pumped wait.
  The fifth (fresh, high, `491e3ef8a..3a9581b88`): no High, no Medium; **L1** the refusal's comment true of the 2400 burst alone
  (reworded: the burst's 32 pictures can follow a marked picture within the switch's frames); **L2** the runner now refuses a cycle
  mode beside a world-burst flag before the slot; **L3** the cycles' header comments name the refusal.
- **The fifth slot** (2026-12-04 14:19-14:26 Paris, `build-s5a` = `692d963ee`, the ASUS, Firelink's save, the Shrine Handmaid's chair
  view held still (`m40chair -Still`), 1280x720, the RT level, offline, the save restored by hash at each run; 4 runs, no fault;
  `runs-s5.log`): two cycle runs (`i148-s5a-`, `i148-s5b-m40chair-probecyc`) and two plain runs (`probeobs`). The cycle's rows: the
  variant on after pictures 1, 3, 5 and 7, so 3000 and 3600 show the variant and 3300 the default. The picture at 2700 is left out
  (the camera not yet still there: a wall in the right third of the fourth slot's 2700).
- **The read** (`h3-s5/Analyse-H3Cycle-S5.py`, `h3-s5/h3-s5-cycle.txt`): E = (Y3000 + Y3600) / 2 − Y3300, which cancels a linear
  drift; the plain runs' E is the control (the four plain runs at this view: the fifth slot's two and the fourth slot's two, each
  one side all along). The whole picture: E −0.335 and −0.366 in the cycle runs, −0.83 to −0.23 in the plain runs. 48 blocks of
  160x120: none moves beyond three times the plain runs' largest |E| with one sign in both cycle runs; the largest cycle E, −2.26 and
  −1.89 (y 600-720, x 480-640, the candle at the player's feet), against 4.52 in the plain runs. Andre's region (y 370-450, x
  660-760, `h3-s5/andre-region.txt`, `crop-andre.png`): E +0.41 and −2.26 against −2.77 to +0.17 (his hammer's motion).
- **The probes' answers, both sides of one run** (`h3-s5/Read-ProbeKeys-S5.py`, `probe-keys-s5.txt`; rows of each side, few: 2 to 31):
  the variant acts on them. In both runs the baked-0.19 male sets (FC_M_0000, FG_A_7002) 0.11 to 0.43 of the default, the female
  baked-0.025 sets (FC_F_0000, FG_A_2011, FG_A_7003, HR_A_0105) 0.42 to 0.51, FC_M_0112 and HR_A_0011 baked 0.025 0.57 to 0.59;
  the baked-0.003 sets brighter, 1.2 to 2.7 (2 to 4 rows a side); the baked-0.0091 female sets both ways (1.6 to 2.9 in one run, 0.68
  to 0.91 in the other); the rest 0.64 to 1.17.
- OBSERVED: at this view the variant changes the probes' traced ambient of several characters by large factors, and moves the
  displayed picture by no more than the run's own motion (the player's sway, Andre's hammer, the flames). INFERRED: those characters'
  probe ambient is a small share of their light here (the forge and the candles light them). H3's displayed effect at this view: not
  shown, within a block's resolution (about 2 Y against the plain runs' 4.5 at the player, 1 Y elsewhere).
- **H3 closed, no default changed** (the coordinator's decision, Thomas having handed it his decisions for the afternoon, 2026-12-04
  13:51: the coordinator's relay `cmsg_01WS3kM3ZoUH1zM6HanT1et61mu8dCYzUKdxRYcY3LLn45` with his own message
  `cmsg_01WS3kM3ZoUH1zM6HanT1et6LgpvhkzWyXR518FoSd6AUa`; its words, 14:41: « H3 reste désactivé, défaut inchangé, clos avec la mention « effet non montré à l'image (une vue, PNJ
  éclairés surtout par forge et bougies) » »): the variant stays a test tool, off; no second view now; reopened if a character looks
  too lit in the zones' tour. This replaces Thomas's 13:15 « D'accord », which rested on the unequal pair.
- **H2's free lever, inside one run: the sixth slot** (2026-12-04 15:17-15:27 Paris, `build-s5e` = `491e3ef8a`, the ASUS, Firelink's
  m40 view held still (`-Still`), 1280x720, the RT level, offline, the save restored by hash at each run; 6 runs, no fault;
  `runs-s6.log`, `Run-I148S6.ps1`): two cycle runs (`i148-s6a-`, `i148-s6b-m40-nrdnearcyc`: the TAA, NRD's frames, the variant
  after pictures 1, 3, 5 and 7, so 3000 and 3600 show it and 3300 the default; its rows 1,199 and 1,200 variant frames of 2,400
  past 1500), two plain runs (`gi`, the TAA) and two DLAA runs with RR (`dlaa`, the gap's reference).
- **The read** (`h2-s6/Analyse-H2Cycle-S6.py`, `h2-s6/h2-s6-cycle.txt`, `sheet-h2-cycle.png`; E as H3's): the whole picture E
  +0.004 and −0.246 in the cycle runs, +0.053 and −0.103 in the plain runs; 3 of 48 blocks moved beyond three times the plain runs'
  largest |E| with one sign in both, all at the top left (the candle shelves, y 0-240, x 160-480: +0.16 to +0.59 Y). The gap, the
  RR runs' mean Y less the plain runs' at the same frames: +0.76, +0.74, +0.52 (3000, 3300, 3600).
- OBSERVED: the diffuse hit distance flat near brightens the candle shelves by under 0.6 Y and moves the whole picture by at most
  0.25 Y (one cycle run −0.246, about 2.4 times the plain runs' largest |E|, 0.103; the other +0.004), against a gap to RR's frames
  of 0.5 to 0.8 Y; the centre blocks darken with one sign in both cycle runs ((4,4) −0.97 and −5.09 against a control of 3.19,
  (4,3) −0.44 and −3.85 against 1.41, (3,4) −1.52 and −0.92 against 0.88; (3,3), (5,3), (5,4) beyond the controls' largest |E|,
  under three times it). **H2's free lever does not close the gap: not
  kept** (the variant stays a test tool, off). Left for H2: RELAX for the diffuse (« Next »); the gap also holds the local lights'
  difference between the two frame kinds (the CONTRACT's H2: RR's `pt`, NRD's `shade`), not only REBLUR's GI loss.
- **H1's tools back as variants** (`1cf396dd3`): `pt`'s reference (every light of the tile its own ray, `rt_lights_pt_exact`) and
  lever (the four strongest their rays, one pick among the rest, `rt_lights_pt_split`), the step 1 shader code compiled apart with
  `RT_LIGHTS_PT_VARIANT` 1 or 2 (the default `pt`'s DXIL unchanged: `fafad5714b1a` in `build-s5e` and `build-s7a`), chosen by
  `rt-lights-exact.flag` or `rt-lights-split.flag` (bounded runs, one at a time; their rows; `native_rt_lights_variant`'s frames and,
  since `05b18c078`, whether its pipeline was refused); the runner's `dlaaexact`, `dlaasplit`. Its step review (the sixth, fresh,
  high, `3a9581b88..1cf396dd3`): no High, no Medium; **L1** a counter's comment moved, **L2** a refused variant not journalled,
  **L4** the first-use stall unstated: answered in `05b18c078`; **L3** the runner's burst check split on commas alone: on `[;,]`
  (after the slot, the runner being in use).
- **The seventh slot** (2026-12-04 15:39-16:13 Paris, `build-s7a`, the ASUS, 1280x720, DLAA with RR at the RT level, held still,
  the 32-frame burst 1800 frames after the first world frame, offline, restored by hash; 18 runs, no fault; `runs-s7.log`,
  `Run-I148S7.ps1`): three repeats of `dlaa`, `dlaaexact`, `dlaasplit` interleaved, at `m40chair` (candle-lit, about 170 lights
  in the zone's list) and `m37hall` (Anor Londo, about 530); every variant run drew its variant on every frame (its rows).
- **The read** (`h1-s7/Analyse-H1-S7.py`, `h1-s7/h1-s7-m40chair.txt`, `h1-s7-m37hall.txt`, `sheet-h1-*.png`): each pixel's
  standard deviation of Y over the burst, by region and by block of 160x120; a block counts when every repeat of a mode lies beyond
  every repeat of `dlaa` by more than the control's spread (the HUD region under the soul counter). `m40chair`: the whole picture
  0.48 to 0.74 (`dlaa`), 0.54 to 0.75 (every light traced), 0.67 to 0.83 (the lever); the four regions overlap the same way; 0 of
  48 blocks for either mode (the control 0.26 to 0.55). `m37hall`: 5.7 to 6.0, 5.4 to 5.9, 5.3 to 5.7; 0 of 48 blocks (the
  control 2.6 to 3.3: the view's own motion, the player's idle and the camera, dominates there).
- OBSERVED: at the candle-lit view the reference, every light traced, is no quieter than `pt`'s one-light pick within the repeats'
  spread; the lever measures noisier than `pt` in every region and in the control (the whole picture 0.67, 0.83, 0.77 against 0.48,
  0.71, 0.74; the control 0.39, 0.55, 0.42 against 0.26, 0.35, 0.41), which by construction it cannot be in its light-selection
  noise: the run-to-run variation is as large as the effect sought, or RR's output spread does not follow its input's noise, and no
  positive control shows the measure can see the pick's noise. The many-light view decides nothing (its control 2.6 to 3.3 against
  a threshold of 0.71: the view's motion). Three runs at `m40chair` are 1.4 to 1.7 Y darker on the whole picture, all of it at the
  bonfire under the player (blocks y 480-720, x 480-800, −11 to −13 Y), and all three are variant runs (every light traced r1 and
  r3, the lever r1; no `dlaa` run): unexplained (the flame's state between runs or the variants, not told apart).
  **H1 not shown at this sensitivity, carried** (the final review's M2; « refuted » in the commit messages of `eca5dac89` and `081dc6de6`
  stands wrong in the history, corrected here): no difference detected at the candle-lit view, the many-light view
  uninformative; ReSTIR DI neither justified nor ruled out (R8-PLAN §2's condition unmet); the tools stay test tools, off. Before
  H1 is decided: a positive control (a known noisier estimator, a uniform pick among the tile's lights) to show the measure's
  sensitivity, then the darker runs explained.
- **CONTRACT step 3, frame generation's V-sync** (Thomas, 2026-11-27): the game's V-sync held off while frame generation runs, the
  player's choice kept in the settings and applied again when it stops (`87f7744d7`); `native_settings_live` gains
  `vsync_held_by_frame_generation`. The seventh step review (fresh, high, `1cf396dd3..87f7744d7`): **M1** « runs » read as the
  chain loaded and wanted, so a latched-off DLSS-G, a latched-off DLSS, menus and loads kept the V-sync off: now the last Present
  asking DLSS-G's mode (`FrameGenerationPresenting`), held at once, released after 30 engine frames without it (`1e6c8debd`); L1
  the row at each change of the hold; L2 to L4 comments. The eighth (`87f7744d7..1e6c8debd`): no High, no Medium; L1 « presenting »
  is our request, not DLSS-G's confirmation (said); L2 comments (`278550064`). The V-sync row's display while held is the menu's
  (E's).
- **The eighth slot** (2026-12-04 16:26-16:35 Paris, `build-s7b` = `278550064`, the ASUS, 1280x720, offline, restored by hash; 5
  runs, no fault; `Run-I148S8.ps1`, `runs-s8.log`). **Step 3's control** (`i148-s8fg-m40-dlaa`: Firelink, DLAA, Reflex on, frame
  generation x2, the settings' V-sync on): `native_settings_live` says `vsync` true at the start; at DLSS-G's first generating
  Present (`native_frame_generation` presents 1382, `on_presents` 1) the next row says `vsync` false,
  `vsync_held_by_frame_generation` true; held while 2219 presents generate (to presents 3600); released, `vsync` true again, once
  the world was withdrawn at the run's exit (the 30 quiet frames). OBSERVED: the hold engages, holds and releases as written (the
  `native_frame_generation` row's own `vsync` is DLSS-G's « V-sync support available », not the applied interval). Not seen: the
  player turning frame generation off mid-play (the release at once), a screen-mode change with it on.
- **Step 2's interior PT cost** (`i148-s8-{m37hall,m40chair}-{rtgpu,ptgpu}`, -Measure, no debug layer, held still; each level at
  its default: the RT level with TAA, the PT level two vertices, ReSTIR GI, RR): the `native_rt_gpu` windows ending at frames
  3600, 4200 and 4800 (the still view; the earlier ones hold the placement), GPU mean in ms, OBSERVED:

  | View | RT frame | PT frame | PT − RT | PT's GI | PT's RR | RT's `rt_reflect` |
  |---|---|---|---|---|---|---|
  | `m37hall` (Anor Londo, interior) | 11.0 to 11.3 | 14.7 | +3.5 | 8.0 to 8.1 | 1.6 | 7.6 to 7.8 |
  | `m40chair` (Firelink) | 10.2 | 15.3 | +5.1 | 7.4 | 1.6 | 5.8 |

  The interior's PT cost is measured (R12h step 2's gap: its runs wrote no window): 14.7 ms at 1280x720, below Firelink's 15.3; the
  PT level's surcharge is its GI (two vertices) and RR (1.6 ms against TAA's 0.06); the windows' maxima 15.1 to 16.7 ms. Not
  measured: other sizes, a moving camera. These runs are of `build-s7b`, before main's D-0335 and D-0336 were merged in (their
  journal: `native_rt_fog` `"default":"D-0320"`, `"local":false`; `rt_fog` 0.51 to 0.54 ms): the merged tree's fog, M2 with the
  local lights in the medium, may cost otherwise (the integrity review's M1); its cost to measure again (« Next » 4).

## Reviews at the merge

- **Final review** (fresh, xhigh, `main...4db568e8f`; a first run stopped by Thomas's Windows restart, 13:12): no defect in the
  code; criteria 1 to 4 and 6 met (the default DXIL of `probe`, `nrd_signal`, `gi`, `gi_compose`, `gi_path`, `trace_hit` hashes
  identical to a main build's; the variant's pipeline, refusals and lifetime; REBLUR's settings tools; the runners' flags; the
  census marked unverified); criterion 5 not met. **High H1**: H3's « no visible change » unsupported, the pair unequal and its
  measured difference left out: the record rewritten above, the effect unmeasured, a same-moment pair in « Next » 1, Thomas told
  in the thread (his message edited). **M1**: H2 « closed » without its cause, the display spread understated (±0.2 against a 0.7
  range), the free lever's paired display left out: H2 carried, « Next » 2. **L1** the suppressor's inference refuted (the second
  thread's bullet, `rt_denoise.h`'s comment); **L2** STATE's contradictions, the README row, `status.json`: rewritten; **L3** the
  probe keys' figures corrected; **L4** the ratios' references and INFERRED labels; **L5** the 1.5 % labelled INFERRED; **L6**
  the commit messages of `e6280f7d6` (« each GI ray more 4.3 ms », « no visible change ») stand wrong in the history, corrected
  here; **L7** the census listed below; the archive file's sentence on links corrected; left as they are (harmless, recorded): the
  default `probe_` pipeline still made under the variant (`rt_scene.cpp` EncodeProbes), and `kRtReflectProbeInside` reaching the
  GI, NRD and cache passes' constants through `rt_gi_diagnostic`, unread there.
- **Integrity review** (fresh, `main...a65bfb91f`): no High, no Medium; no judge weakened, no scene special case, no work
  cut on one side of a pair, the figures found in the evidence. **L1** the fourth slot's H2 outputs ran on `build-s4b`, whose
  untraced hit distance was not main's (negligible, now stated above); **L2** the display gap and the spread were different
  measures, slot 1's range misquoted (both corrected above); **L3** the H3 pair's 2700 frame left out (added above); **L4** the
  COST figures' journals not named (named above).
- **Merged** `f44be1f37` (2026-12-04 13:46); the launcher rebuilt from it (unit tests pass); the start check passed, restored
  (14:00-14:01, `evidence/I-0148/artifacts/startcheck-f44be1f37.log`); `Clear-DiskCache -Apply` 22.0 GB (60 build folders older
  than 48 h, 818 raw frames older than 7 days; 354.6 GB free).

## Reviews at the fourth thread's merge

- **Final review** (fresh, xhigh, `main...54b857a2c`, main `93ba70424` merged in, built `build-s8a`): no High. **M1** the NRD and
  probe variants' pipelines failed fatally when refused (the GI or the probes' failure closing the game): now refused, the default
  drawn in their place, latched, the cycle rows say it (`bf80acc41`). **M2** « H1 refuted » beyond the evidence (one usable view,
  the lever measured noisier than `pt`, the darker runs all variant runs): H1 carried, not shown at this sensitivity, a positive
  control first (above, « Next » 3). **M3** step 3's menu row (Thomas's « shown in the menu ») not queued: carried in « Next » 4
  for E and in STATE, the Conclusion says it. **L1** the V-sync given back one frame late when the player turns frame generation
  off: now inside the same idle window (`bf80acc41`). **L2** `rt_scene.cpp`'s mixed line endings: LF (`bf80acc41`). **L3** H2's
  « no more than the plain runs' motion » and « y 0-360 »: corrected (−0.246 against 0.103; y 0-240). **L4** the Conclusion's slots
  and « no default changed », « at the same moment », the artifacts: corrected; the V-sync rule added to STATE's « What runs
  natively »; no decision line, the rule being Thomas's own (ROADMAP 12.2 step 3, his note of 2026-11-27). **L5** the budget at its
  limit (8 of 8): this checkpoint, `iterations_max` 12 for the carried « Next ». **L6** the delegation's message ids cited (above).
  **L7** the scope: lane B's brief says « only 12.2's files »; the branch also touched lane A's `scene_pass_lighting.cpp` (two
  counter lines in `EncodeRtNrd` and `EncodeRtLights`) and `12_scene_collect.inc` (the H1 row), and `scene_pass.cpp`, the
  bootstrap's 04, 15 and 20 (the test flags, the V-sync follower): small hunks in the test tools' own blocks, merged with main
  without conflict there; recorded here as the exception. **L8** the picture-cycle logic three times in 04 (the tone look's, the
  probes', NRD's): left, test tools each with its own side rule (NRD's waits on the render worker), a shared helper for a later
  thread that adds a fourth.
- **Step review of the fixes** (the ninth, fresh, high, `54b857a2c..bf80acc41`): no High. **M1** a refusal under the whole-run
  `rt-probe-inside.flag` never journalled (its startup row says the variant on): a row once per variant when its refusal is latched,
  with the HRESULT (`FollowRtVariantRefusals`, `f98276dda`). **L1** the cycle rows' « refused » written before the worker tries the
  pipeline: documented as the period just ended, the once-row giving the moment. **L2** a root failure latched as the variant's: the
  root made first, the variant's creation alone latched. **L3** the probes' variant creation not guarded against the store's
  exceptions: caught. **L4** the V-sync not given back when turning frame generation off is refused (`FrameGeneration()` already
  false): given back whether the change succeeded or not (all in `f98276dda`). The tenth (`9d27c7f97..f98276dda`): no High, no
  Medium; **L1** the latch and its HRESULT both relaxed (the row could print a zero): the latch stored with release, read with
  acquire; **L2** `Make`'s kind 15 unreachable but a bypass of the latch: `Make` refuses kind 15; **L3** « refused » not stated at
  the NRD cycle, the probes' cycle's comment separated from its function: stated at each, the refusal follower after both; **L4**
  H1's variant creation not guarded against the store's exceptions: caught (all in `c58a39e75`). The eleventh
  (`f98276dda..c58a39e75`): no High, no Medium; **L1** « before the render worker tries the new side » not enforced (the bit set
  before the latch is read): the comment says « by the time of the row »; **L2** `rt_scene.h`'s comment on Make's kinds stale:
  corrected (both comments, `build-s8e`); **L3** H1's refusal HRESULT not kept: left, its row says « refused » (the store's
  exception and a driver's refusal not told apart for H1, a test tool off by default).
- **Integrity review** (fresh, `main...9fa0c4b08`): no High; no judge touched, no scene special case, no work cut on one side, the
  variants drawn, every figure found in the evidence. **M1** step 2's cost measured on `build-s7b`, before main's D-0335 and
  D-0336 (the fog's D-0320 default, its local lights off): labelled so in the Conclusion, the section and the README row, its
  measure on the merged tree carried in « Next » 4. **L1** H3's « no displayed effect » stronger than its read: « not detected
  above about 1 to 4.5 Y a block at one view ». **L2** H2's centre blocks darkening in both cycle runs left out: added. **L3** the
  runner `Run-StartupTrace.ps1` not named: in the Artifacts. **L4** `build-s5a` and the last builds missing, the tip unbuilt at
  the review: the Artifacts complete; the tip built (`build-s8e`, its unit tests), not run.

- **Merged** `5e4a8ba41` (2026-12-04 17:42); the launcher rebuilt from it (unit tests pass); the start check passed, restored
  (17:51-17:52, `evidence/I-0148/artifacts/startcheck-5e4a8ba41.log`); `Clear-DiskCache -Apply` 1.0 GB (3 build folders older than
  48 h; 339.7 GB free).

## Next (the next lane B thread's brief)

1. **H3**: closed by the fourth thread (above: no displayed effect shown at m40chair; off, a test tool). If the variant's direction is
   wanted later, the better rule first (an idea, not built): a front hit on the segment from the box's centre used as the ray's hit,
   which needs the probed instance's id in the requests (rt_probes.h) so a prop does not meet itself.
2. **H2**: the free lever (the diffuse hit distance flat near) measured inside one run by the fourth thread and not kept (above:
   at most 0.25 Y on the whole picture against a gap of 0.5 to 0.8 Y). Left: RELAX for the diffuse, and the gap's share that comes
   from the local lights' two paths (RR's `pt`, NRD's `shade`) rather than REBLUR.
3. **H1**: not shown by the fourth thread's repeats (above: the lever measured noisier than `pt`, the many-light view moving).
   Next: a positive control first (a uniform pick among the tile's lights, `RT_LIGHTS_PT_VARIANT` 3, an idea) to show the burst's
   standard deviation sees a pick's noise under RR, more repeats at a view without motion, the darker variant runs explained; then
   the reference and the lever again.
4. Steps 2 and 3, their rest: step 3's V-sync hold and step 2's interior PT cost done by the fourth thread (above). Left: SER's
   unit test and a second GPU, the native passes' pipelines on an empty store (a seed list shipped with the mod, an idea), the cold
   driver cache with SER (Thomas's NVIDIA cache), NIS's first sharpened frame; the screen-mode changes with frame generation on,
   its value on the OLED (Thomas there); the player turning frame generation off mid-play, seen in a run; the interior PT cost
   again on the merged tree (D-0335's fog and D-0336's local lights in it). **The Graphics tab's
   V-sync row while frame generation holds it** (Thomas's note of 2026-11-27, « shown in the menu »; the advice: the row Off and
   locked): a menu change, E's, queued for E's return on Thomas's word. Then 12.3's design (ROADMAP 12).

## Uncertainty / unresolved questions

- Which of REBLUR's steps loses the one-ray GI's energy (H2: it shrinks with the samples, none of the settings tried moves it;
  RELAX for the diffuse untried), and how much of the RR-NRD gap is the local lights' two paths; the probes' remaining downward
  misses (H3: the floor met from its front, kept, then nothing below the slab: a darkening, not a leak); whether RR's local-light
  pick is the noise one sees (H1: the measure's sensitivity unproven, the lever's higher spread and three darker variant runs
  unexplained); a window off 16:9 live (H4, workstream 14).

## Artifacts produced or modified

- [CONTRACT.md](CONTRACT.md), this RESULT, `status.json`; [STEP2-PIPELINES-CENSUS.md](STEP2-PIPELINES-CENSUS.md) (step 2's starting
  map, a Sonnet census, unverified).
- Evidence of the fourth slot (`evidence/I-0148/artifacts/`): `Run-I148S4.ps1`, `Run-I148S4R.ps1`, `Run-I148S4S.ps1`, `runs-s4.log`,
  `Analyse-S4.sh`, `compare-s4.txt`, `compare-s4r.txt`, `Read-Noise-S4.py`, `noise-s4.txt`, `Read-ProbeKeys-S4.py`, `Read-ProbeKeys-S4S.py`,
  `probe-keys-s4.txt`, `probe-keys-s4s.txt`, `h3-s4/` and `h3-s4s/` (their sheets and `Make-H3Sheet-S4*.py`, a Sonnet subagent's script);
  the runs under `evidence/I-0066/artifacts/i148-s4*`.
- Evidence of the fourth thread (`evidence/I-0148/artifacts/`): `Run-I148S5.ps1` to `Run-I148S8.ps1`, `runs-s5.log` to `runs-s8.log`,
  `h3-s5/` (`Read-ProbeKeys-S5.py`, `probe-keys-s5.txt`, the sheets), `h2-s6/` (`Analyse-H2Cycle-S6.py`, `h2-s6-cycle.txt`,
  `sheet-h2-cycle.png`), `h1-s7/` (`Analyse-H1-S7.py`, `h1-s7-m40chair.txt`, `h1-s7-m37hall.txt`, `sheet-h1-*.png`); the builds
  `build-s5a`, `build-s5e`, `build-s7a`, `build-s7b`, `build-s8a` to `build-s8e` (the merge's fixes, built, not run); the runner
  `Run-StartupTrace.ps1` (I-0066), its pattern and cleanup list with the four new flags; the runs under `evidence/I-0066/artifacts/i148-s5*` to
  `i148-s8*`.
