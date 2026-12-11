# I-0144 result, part: tranche 5, the traced volumetric fog (5, 5b, 5m)

One part of [I-0144's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane A): the conclusion, the
evidence, the uncertainty and the artifacts stay in the index; the text below is moved unchanged.

## Tranche 5: the traced volumetric fog (2026-11-29, a fresh thread, branch `claude/inspiring-ramanujan-2b96c0`)

The design is a Fable 5.2 subagent's (D-0315), [tranche-5/DESIGN.md](tranche-5/DESIGN.md), on a worker's code map
([tranche-5/CODE-MAP.md](tranche-5/CODE-MAP.md)); the pilot's settlement is its §16. Everything is behind test flags; without
`rt-fog.flag` (and `fog-no-contrast.flag`) the default frame is unchanged (the step reviews' and the final review's criterion 1, held in both, by code reading: no run compares the branch's default with `main`'s; the 32 KiB zero buffer is made on every run, bound only on a served fog frame).

**What the design reads in DS3's fog** (READ by the designer, F1 to F3; F4 by the pilot in `GXLightComposite_ppo.asm` 130-132):

- The height term is already anchored in the world: the record writes the camera's height into the row the composite subtracts,
  so the ramp depends on the pixel's height above `mapPos.y + HeightOffset` alone (STUDY §4.3's « a ramp that follows the camera »
  is wrong).
- The cap `a` scales the whole distance curve, it is not a clamp. A uniform medium of extinction `ln 2 / Dist` clamped at `a`
  (STUDY §4.3's law, D-0307's wording) reaches Firelink's cap of 0.256 at 25.6 m where the original has 0.041 at 30 m: about six
  times the fog at mid range (COMPUTED, the CPU mirror's tests). Kept as a test flag (`rt-fog-uniform`) for Thomas's sheets.
- `ToUpper` and `heightFogDensity` have no role in play (`heightFogIntencity`'s sign and value alone); the set index is
  `int(GB3.w * 255)`, truncated.

**The design** (DECISION, the designer's, accepted by the pilot): the volume (160 x 96 x 64 cells at 1920x1080, logarithmic
slices 0.5 m to 1,024 m) carries light only: a cell's sun share (one traced ray toward the sun from a jittered point, the cards
passing 0.8 as the surfaces' sun, a Henyey-Greenstein phase g = 0.2) and its ambient (one traced ray, the hit lit as a GI hit or the
sky on a miss), a running mean over 16 frames reprojected by the camera, reset on the camera cut, the cells hidden behind a surface
skipped. The amounts stay DS3's own formula per pixel from the pixel's own fog set; only the colour changes: the authored colour x
the light the fog on that view path receives (the means along the column, weighted by DS3's distance and height profiles) / the
area's open-air reference light (the set's sun `Col0 / 4` plus the open sky's irradiance, 64 fixed sky rays). The composite's own
fog rows are zero for that pass alone on a served frame, and `fog_apply` adds the fog right after it, before Ray Reconstruction's
copy. The forward rows, the sky domes, the water and the effects keep DS3's constant fog until 5c.

**The code** (WORKER on the design, the diffs read by the pilot): `5317c8e25` (group A: the CPU mirror and its tests, the constants'
592-byte block, the flags, `fog_apply` under the identity), `178045449` (B1: `fog_light`, `fog_sky`, `fog_solve`), `05d9a5fc3` (B2:
the hidden cells, the height means, the remaining flags, views and rows; group A's review answered; the history read weighted by
the neighbours' counts, the pilot's), `8967cb170` (group B's review answered). Builds `build-f5a1`, `-f5b1`, `-f5c1`, `-f5d2` (cache
builds, 187 PASS, none FAIL each); the final tree's complete build `build-f5e1` (187 PASS, none FAIL). The judges touched (D-0268): `rt_scene_test.cpp`'s size assert 432 to 592 bytes (the earlier offsets still asserted, the new rows by `Fog()`); `Build-GameBootstrap.ps1`'s new parity check of the shader's `RT_FOG_*` against `rt_fog.h`; `Run-StartupTrace.ps1`'s pattern and stale list with the fog flags; `Run-I144Fog.ps1`'s stop rules (`8967cb170`: a missed fog frame stops the series, was a warning; the view, law and identity checked in the startup row; the check series ran before, `check.log` shows no missed frame); `scripts/thread-affinity-allow.json`'s entry for `rho_serial` (`5809ae0f4`: the `native_rt_fog_rho` rows' last sampling serial, written and read by the main view's collect alone, as `magenta_seen`). Flags: `rt-fog`, `rt-fog-identity`, `fog-no-contrast`, `rt-fog-uniform`, `rt-fog-albedo-clamp`,
`rt-fog-g0`, `rt-fog-history-8/-32`, `rt-fog-rate-2/-4`, `rt-fog-no-cull`, `rt-fog-view-1` to `-6`. Rows: `native_rt_fog`,
`native_rt_fog_state`, `native_rt_fog_reference`, `native_rt_fog_sets`, `native_rt_fog_rho`, `native_rt_fog_failed`.

**Step reviews** (step-reviewer, Opus high). Group A (`101121c68..5317c8e25`): no High; M1 the tests never exercise `fog_apply`
(the GPU test `FogPass` not built: its plumbing needs a top level, a bindless heap and synthetic targets; recorded in `Fog()`, the
in-game identity below the check that stands); L1 to L8 fixed in B2 (the count-0 and camera tests made able to fail, the comments,
the pipelines made before the composite's rows are zeroed, no fog over the magenta frame, `fog-no-contrast` read outside the rays'
block, the depth-1 pixels fogged as the composite fogs them, one persistent zero block). Group B (`5317c8e25..05d9a5fc3`): no High,
no Medium; L1 to L7 fixed in `8967cb170` (the sampling once per 600 served frames, comments to what the code reads, `gpu_zones.h`
back to CRLF, the albedo bound counted and a rho row, the runner's checks, `FogSunShare`'s limit named: it mirrors the sun pass's
card share, not its test bits 1 and 2).

**The check series** (`i144-f5a-*`, 2026-11-29 14:00 to 14:27, `build-f5c1`, the ASUS window 1920x1080, AI frozen, 10 runs, all
clean and restored; `evidence/I-0144/artifacts/tranche-5/check/`, a worker's measures): the fog served every frame (Firelink 4,077,
the Road 2,200), none missed, two resets a run (the arrival). The identity (the plumbing; under the flag `fog_apply` takes the record's colours as they are, so the rho, the bound, the reference sky and the means' sampling are not on this path: the final review's M1, the colour law checked by the CPU mirror alone, the shader's route to 5b): `rt-fog` + `rt-fog-identity` against
`fog-no-contrast` (both with Contrast zero) differ by 0.09 % (Firelink) and 0.08 % (the Road) in whole-frame luma, at most 2.54 % in
one of 16 regions (Firelink's candles, animated: above DESIGN §15's 2 % there, the region's own noise not measured) and 0.36 % at the Road (OBSERVED; the per-pixel difference x8 shows the flames,
embers and the character alone). Contrast's removal alone lifts the frame (Firelink 37.67 to 38.27, the Road 27.52 to 28.75). The lit
fog: Firelink's interior darker (35.65): the blue-grey veil over the far arches goes, the dark fog of a place the sun does not reach
(view 3: the sun's mean about 0 inside); the Road a little brighter (29.44): view 3 shows the sun reaching the air under the canopy
with the trunk's shadow drawn as a dark shaft in the volume (OBSERVED on the stills; the sun's strength there is the dusk's `Col0`).
The reference sky read at Firelink (0.121, 0.128, 0.129) and at the Road (0.045, 0.026, 0.019); 5 sets and 2 records at Firelink, 9
sets and 4 records at the Road.

**The sheets** (`i144-f5b-*`, 2026-11-29 14:47 to 16:17, `build-f5d2`, the ASUS window, AI frozen, 30 runs and the four of the
measure, all clean and restored; `evidence/I-0144/artifacts/tranche-5/sheets/`, the frame means by a worker, the pictures read by
the pilot). Each sheet: the original, the native default, `rt-fog`, `rt-fog` with `rt-fog-uniform`; whole-frame luma means
(OBSERVED):

| place | original | default | rt-fog | uniform | what the pilot sees (OBSERVED on the stills unless tagged) |
|---|---|---|---|---|---|
| Road of Sacrifices | 64.5 | 27.6 | 29.6 | 39.1 | the grey haze over the far trees replaced by a darker, sun-tinted air; the uniform law lifts the whole distance (+11.5 luma) |
| its back view | 81.9 | 32.6 | 32.6 | 35.6 | close rocks: no change under the authored law, a light veil under the uniform one |
| Irithyll | 87.5 | 77.6 | 84.9 | 89.5 | toward the moon the city turns milky and the far cathedral's silhouette fades (+25 luma in one region); the uniform law more |
| its back view | 68.0 | 63.4 | 65.1 | 66.5 | close rocks a little lifted; view 3 white: the moon's share fills the open air |
| Firelink | 51.2 | 37.7 | 35.5 | 36.9 | the blue-grey veil over the dark interior gone (as the check series) |
| Farron Keep | 38.6 | 28.5 | 28.6 | 29.6 | next to no change at the warp point |
| Cathedral | 40.5 | 17.2 | 16.5 | 16.1 | a little darker; view 3 black: no sun inside, as expected |

The native default is darker than the original everywhere (before any fog flag: the lighting's level, the subject of tranches 1 to 4, not measured here). **The
one risk the sheets show is Irithyll's distance toward the moon**: the phase's swing (g = 0.2, the moon in front of the camera)
and the albedo above 1. `native_rt_fog_rho` at Irithyll (OBSERVED, `i144-f5b-irithyll-fog`): the worst, record 2 (`Col0` 0, FogCol (0, 0.714, 0.744)),
ρ = (0, 16.85, 13.81) at the first sampling, (0, 16.24, 13.35) at the last: green above the bound of 16, the three channels scaled down together; record 3 (`Col0` 0) (3.34, 2.56, 2.40), record 5 (1.57, 1.76, 2.04); 2 of the 9 sets meet the bound of 16 (`albedo_bound_met`); at the Road
record 1 about 0.5 to 0.7, record 3 about 1.0 to 1.27, record 2 (`Col0` 0) up to 4.48. So where an area's authored fog is
brighter than its own sun and sky, the authored-colour-lit fog returns more light than it receives, and the moon's side shows it.

**The knobs** (`Run-I144Fog.ps1 -Part knobs`, `i144-f5b-<place>-fogclamp`, `-fogg0`, 2026-11-29 17:12 to 17:23, `build-f5d2`, 4 runs clean and restored; `sheets/knobs.tsv`, `planche-i144-f5-reglages-<place>.jpg`; against the same series' `nat` and `fog`): at Irithyll the albedo bounded to 1 (`rt-fog-albedo-clamp`, 7 of the 9 sets bounded) takes the frame back to the default's level (77.0 for 77.6; the moon's region 107.2 for the default's 108.3 and `rt-fog`'s 133.3) and the far cathedral's silhouette back, the air still lit; g = 0 (`rt-fog-g0`) goes half way (81.5; the region 119.9). At the Road the clamp changes next to nothing (29.5 for 29.6; its sets mostly below 1) and g = 0 dims the open sky's side (a region 59.6 to 53.1). OBSERVED on the stills and the means; the pilot's recommendation for Thomas: the authored law, the albedo bounded to 1, g = 0.2.

**The cost** (`measure`, `rt-gpu-measure`, the default against `rt-fog`, 7 windows at Firelink, 4 at the Road; INDICATIVE:
the measure's baseline row false and the debug layer not disabled in these runs, so neither is a clean measure under the
rules): `rt_fog` 0.61 ms at Firelink, 1.38 ms at the Road (its sun rays through the trees' cards); `rt_fog_apply` 0.03 ms;
the Road's frame +1.43 ms (median of window means). At Firelink the frame reads 0.22 ms lower, inside `rt_reflect`'s own
spread between runs (−0.86 ms): no fog cost is read from it. Optimisation is deferred (the coordinator, 2026-11-29).

**Not run in 5a** (the final review's M2, L3): every run at the RT level under TAA (`native_dlss_option` active false): DESIGN §15 row 3's « Ray Reconstruction on » is unmet, the fog under DLSS with Ray Reconstruction (its plan key with `rr_guides`, the veil's denoising) is 5b's first check; the views 1, 2, 4, 5 and 6, `rt-fog-no-cull`, `rt-fog-history-8/-32`, `rt-fog-rate-2/-4`, a resize and a camera cut in play were never run (rows 4 and 5's view 4 and view 6 checks included), one size (1920x1080). A failed `fog_apply` leaves its frame with no fog at all (the composite's rows already zero; counted missed), where DESIGN §7 says the original's fog: the code's order, recorded (L4), to change in 5b with the apply's constants built before the composite.

**What tranche 5 leaves for Thomas** (DESIGN §14, his eye on these sheets; no default changed): (5) the law, the authored
amounts lit (the flags' base) or the uniform medium (D-0307's wording, `rt-fog-uniform`, about six times the fog at mid range);
(6) the albedo above 1 unbounded or clamped (`rt-fog-albedo-clamp`); (7) g = 0.2 or 0 (`rt-fog-g0`); (8) the horizon seam and
the forward rows' constant fog (the sky domes, the water, the effects keep DS3's until 5c): acceptable for a flag, not for a
default. Then 5b (the local lights in the volume), 5c (the forward rows, the domes, the effects), 5d (the screen shafts retired
where the volume draws them), each its own step (DESIGN §12).
### Reviews at the merge (tranche 5a)

**The final review** (a fresh Opus at xhigh, `main...fd8e28d3c`, the diff, the CONTRACT, the design and seven criteria): no High; the criteria held (the default by code reading, the zero rows and the apply's place, the set index, the mirror, the flags and rows, the history's reset, the build 187 PASS), the validated and fixed marks untouched. Three Mediums: M1 the in-play identity bypasses the colour path (the rho, the bound, the reference sky, the means' sampling): the claims narrowed here and in the conclusion, the identity through that path to 5b ([PLAN-5B](tranche-5/PLAN-5B.md)); M2 DESIGN §15 row 3's « Ray Reconstruction on » never run (every run under TAA): recorded above, 5b's first check; M3 Irithyll's worst albedo is record 2's green above 16, not 3.3: corrected. Lows: L1 the 2.54 % region recorded against the 2 %; L2 the runner's knobs and barrier rows, L4 a failed apply leaves no fog (against DESIGN §7), L5 the no-contrast copy read from upload memory, L6 the zero buffer made on every run, L7 the RT_FOG defines nothing reads: to 5b (PLAN-5B); L3 the flags and views never run: listed above; L8 DESIGN §5.5's depth-1 sentence rewritten; L9 the « lighting's level » sentence reworded, PLAN-5B cites Thomas's message by id. Answered in `65047ad21` and this commit.

**After the merge** (`fa5f6a7d2`): the launcher's module rebuilt (187 PASS, none FAIL), the start check passed (2026-11-29 17:59, restored); the disk rotation stopped at once (another thread's compiler running), nothing deleted, 358.9 GB free.

**The integrity review** (`main...65047ad21`): no weakened test, no scene-specific case, no work cut during the measure; about 40 figures checked against the evidence, all matching. H1 (by the rule) the thread-affinity entry for `rho_serial` not stated in the RESULT: stated above (« The judges touched »); M1 the Road's shafts are seen in view 3, not in the lit frame: the conclusion reworded; L1 the bound met on green alone: corrected; L2 the 2.54 % region now in the conclusion too; L3 the default's claim stated as code reading; L4 the judge-adjacent changes (the size assert, the parity check, the runners' patterns and stop rules) named above.

## Tranche 5b.0: the traced fog made the default (D-0320; 2026-11-29, a fresh thread, branch `claude/inspiring-mclean-6f8bb9`)

Thomas's yes (17:55, D-0320) with the pilot's settings ([PLAN-5B](tranche-5/PLAN-5B.md) 5b.0). **The code** (WORKER on the pilot's
specification, the diffs read by the pilot): `d09af7052` (the fog on by default with the rays; `no-rt-fog.flag` a bounded run's way
back; every variant a bounded run's test tool, a stale file in play journaled; `rt-fog-albedo-free.flag` for 5a's bound 16, the bound
1 by default; `rt-fog.flag` and `rt-fog-albedo-clamp.flag` retired; 5a's final review M1 the identity through the colour path
(J = J_ref, the rho and the bound kept), L4 the application's inputs built before the composite's rows are zeroed, L5 the no-contrast
copy from the CPU block, L6 the zero rows made on the first fog frame, L7 the unread RT_FOG defines removed, L2 Run-I144Fog.ps1's
parts `check`, `rr`, `witness` and its checks: the bound, g, the barrier rows, DLSS with RR), `7ba1e4fec` (C4100), `7365557a5` (the
runner reads the last DLSS row), `8fe0f789d` and `3743ab540` (the step reviews answered). Build `build-5b0d` (`3743ab540`, 187 PASS
lines, no FAIL); complete builds (no cache) `build-5b0final` (`94459782d`) and `build-5b0final2` (`76529b2b4`, the final review's fixes): 187 PASS,
no FAIL each. The judges touched (D-0268): Run-StartupTrace.ps1's pattern (no-rt-fog, rt-fog-albedo-free in; rt-fog,
rt-fog-albedo-clamp out; the stale list keeps the old names), the build's RT_FOG parity list (three pairs out with their defines),
Fog()'s identity grid (now under the free bound, a case at the bound 1 added), Run-I144Fog.ps1's checks (rewritten for the default),
WarmTotal's static_asserts (18, 14, 16, 12 pipelines), `scripts/thread-affinity-allow.json`'s `rho_serial` reason (same key and
scope, the rows now a bounded run's albedo sampling's).

FIXED-TOUCHED(I-0113 gap 4 pipeline cache): only the warm thread's call inside the block changed (StartNativeWarm takes the fog's state and, the fog on, makes its three compute pipelines through the same store); the list file, its name, the library files' removal and `no-pipeline-library.flag` are unchanged; no witness rerun; the 5b.0 runs opened the list (`native_pipeline_list` `list_loaded` true but in the first run of each build folder, as for a new folder; `native_pipeline_warm` 20 of 20 made with the fog, 16 of 16 without).

**Step reviews** (step-reviewer). `d9897f341..d09af7052`: no High. M1 the albedo sampling (a readback every 600 served frames and
three journal rows) ran in every play session: now a bounded run's alone (`rt_fog_sampling`, the startup row's `sampling`). L1 stale
comments: reworded. L2 the identity test's claim and a tautological check: answered. L3 the fog's pipelines not warmed: warmed by the
warm thread through the store when the fog is on. L4 the runner did not check the TAA: it now checks the last DLSS row. L5 the zero
rows' size: one constant with cbFog's limit. The fixes' review (`7365557a5..8fe0f789d`): no High, no Medium; L1 the warm comments,
L2 the state row's albedo fields in a bounded run alone, L3 a one-channel bound case, L4 WarmTotal pinned: all fixed (`3743ab540`).

**The runs** (2026-11-29, the first START 19:37:24, the last DONE 20:21:22, on `build-5b0d`; the coordinator's note gave the PC « depuis
19h38 »: the first run started 36 s before that time; offline, saves restored by hash; Firelink and the Road of Sacrifices, 1920x1080
windowed, the AI frozen; `series-5b0.log` in `tranche-5/`). The runner's default prefix was 5a's (`i144-f5b`): the chain made
`i144-f5b-firelink-nocontrast` and `-ident` on `build-5b0d` (among 5a's `i144-f5b-*` runs of `build-f5d2`), then stopped on « Run
exists » at `i144-f5b-firelink-fog` (19:42:36, 5a's run untouched) and went on as `i144-f5c-*`; the prefix is now a required argument.
- `check` (TAA): every fog run served every frame (Firelink 4077, the Road 2203; ident 4075 and 2199), missed 0, no
  `native_rt_fog_failed`, no `graph_barrier_mismatch`; `albedo_bound` 1 by default, 16 under the free flag; g 0.2.
- `rr` (DLSS Quality with Ray Reconstruction, M2; Firelink: the no-contrast reference, the identity, the default): DLSS active in
  quality mode, `native_rr` on and ready, RR frames counted (3600, 14400, 3600), never latched off; the fog's volume 112x64x64 at
  the render size; served 14275 and 4677, missed 0; no barrier row. The identity run (`i144-f5c-firelink-ident-dlss`) was closed by the controller
  at its 300 s deadline (exit 0xD3126612, `closed` 1; no fault, no crash); why the runner's close did not close the game that time
  is not established (INFERRED: its close click missed). The runner accepted it; it now stops the chain on such a run.
- `witness` (`-MainBuild` `build-main-fa5f6a7d2`, main's runtime files at `fa5f6a7d2`; `-Prefix i144-f5w`; Firelink and the Road:
  main, `no-rt-fog`, the default): main and no-rt-fog wrote no served fog row, the default served every frame (4075, 2199), missed 0;
  no barrier row, no fault in the six.

**The pictures** (a measure-tools worker, Rec.709 luma of the 1920x1080 stills, three holds 10 s apart; ffmpeg's YAVG tracks it):
- The identity (DS3's composite fog without contrast against the traced chain with J = J_ref, M1, at the free bound 16:
  `rt-fog-albedo-free` with `rt-fog-identity`; at the default bound 1 the colour path departs from DS3's fog by design in the sets
  where the bound is met, Firelink 2 and 4 of 5 sets, the Road 4 and 4 of 9, against 0 under the identity runs; DESIGN §15 row 3 asks region
  means within 2 %, of the lit HDR: here the SDR stills, the HDR not read): Firelink −0.16 % of the frame, the Road +0.11 %; every
  region within 2 % but Firelink's upper-left ones (2.3 % to 2.8 %), where the amplified difference images show only the candles,
  the bonfire's flame and sparks and the HUD's bars (animated; the runs' own hold-to-hold noise 1.4 % and 4.3 %). The colour path
  reproduces DS3's fog when its light is the reference and the bound does not act.
- The default against DS3's composite fog without Contrast (the check part's `nocontrast` runs, `no-rt-fog` with
  `fog-no-contrast`): Firelink −6.8 % of the frame, the right half of the two upper rows −37 % to −49 % (the hall's depth: its haze
  much darker under the traced light), their centre-left −6 % and −10 %, the lower rows within 1 %; the Road +2.2 % (its far upper regions +15 %). Against the true way
  back (`no-rt-fog` alone), the witness below.
- The bound 1 against 5a's 16 (`i144-f5b-*-fog`, 5a's `build-f5d2` under `rt-fog.flag`; two builds, so 5b.0's other changes are in
  it too, no same-build `fogfree` pair run): Firelink +0.4 % (its upper regions up to
  +3.1 %, the noise 1.6 %), the Road −0.7 % (regions within 5.8 %, its noise 4.5 %): little at these places.
- Under DLSS with RR (M2): the identity +0.5 % of the frame (regions within 3.0 %, at the candles and the HUD's bars; the run's
  noise 1 %); the default against the no-contrast reference −6.6 % (the same far regions −35 % to −48 %); the default under DLSS against TAA +1.7 % (regions within
  5.6 %).
- The witness pair: main against no-rt-fog on this branch, −0.02 % at Firelink and −0.13 % at the Road (regions within 1.4 %,
  within each run's own noise): the way back gives main's frame. Main against the default: Firelink −5.0 % (the right half of the
  upper rows −30 % to −42 %, their centre-left −4 % and −8 %, the lower rows within 2.6 %), the Road +6.7 % (the far haze, the upper rows' three left columns +9 % to +35 %,
  the near lower rows −2 % to −4 %). Side by side (main left, the default right):
  `tranche-5/measure-5b0/witness-firelink.png`, `witness-road.png` (and their `-small` versions); the measures (`g1.txt` to
  `g4.txt`), the pairs and their difference images (`pair-*.png`, `diff-*.png`, x8) and the script in the same folder. Two identical
  default runs at Firelink (`i144-f5c-firelink-fog`, `i144-f5w-firelink-fog`; `R1` in `g5.txt`, every pair's runs in `pairs.txt`) differ by +0.03 % of the frame and 1.7 % to
  2.5 % in their largest region: the run-to-run noise the identity's regions sit in.

**Conclusion.** The traced fog is the default with D-0320's settings; the way back gives main's frame; the identity holds through the
colour path at the free bound under TAA and under DLSS with Ray Reconstruction (M2 run); at the bound 1 it departs where the bound
acts, by design. Left for 5b: the local lights in the medium (5b.1, 5b.2), the
seam (5c), the measure (`-Part measure`, the PC entirely free).

Evidence: `series-5b0.log`, `measure-5b0/`, the builds `build-5b0b` to `build-5b0d` and `build-5b0final` with their logs, and
`build-main-fa5f6a7d2` (main's runtime files) in `I-0144/artifacts/tranche-5/`; the runs `I-0066/artifacts/i144-f5c-*`,
`i144-f5w-*`, `i144-f5b-firelink-nocontrast`, `i144-f5b-firelink-ident`.

### Reviews at the merge (tranche 5b.0)

**The final review** (a fresh Opus at xhigh, `main...94459782d`, the diff, the CONTRACT, PLAN-5B and nine criteria): no High; the
nine criteria held in the code (criterion 1 by code reading, no play session run), the run numbers recomputed and matching, the 68
validated marks unchanged, the FIXED-TOUCHED line and row true. Two Mediums: M1 the « default against no-rt-fog » bullets compared
against the no-contrast runs: relabelled, the true way back's numbers are the witness's (above). M2 a fog failure in play left the
session on DS3's composite fog with one journal row, the fallback D-0262 forbids: the fog's latched failure is now one of
`RtFatalFailure`'s (the game closes with its message, as for the other traced passes the frames need); `no-rt-fog.flag` stays, a
bounded run's test tool (D-0318's pattern), not a play mode: DS3's composite keeps its fog rows' code in any case (the rays'
reflections fog with them, t6), so no raster path is kept for it. Lows: L1 the PASS count (187, corrected); L2 the runner's prefix
(required now, the runs and the abort named, the evidence line added); L3 the Road's region range (5.8 %); L4 the times (stated);
L5 the deadline-closed run (the runner now stops on it; its cause INFERRED); L6 the stale records (PLAN-5B's head and 5b.1,
ROADMAP's line, STATE's « What runs natively »; STATE's rows at the checkpoint); L7 the restated WarmTotal assert removed,
`kRtFogOn` left (set, read by nothing; 5b.1 adds a mode bit and settles it); L8 RETEST row 1 notes Firelink seen through the fog.
M2's close rests on code reading: no run made the fog fail. The fixes' step review (`94459782d..76529b2b4`): no High, no Medium; L1
the comments promised a close with no frame on DS3's fog: reworded (the poll closes the game after its message; until then the frames
show DS3's fog, as after the other passes' latches); L2 a prefix colliding with only some runs: the runner now checks every planned
run's folder before the first launch (tried: it refused `i144-f5c` at once); L3 the runner's header: updated; L4 the fatal path never
run: left, a failure-injection flag and its run go with 5b.1's runs (PLAN-5B); L5 a fog miss without a latch (an extent mismatch) is
not an unserved cause: left, named in PLAN-5B.

**The integrity review** (`main...76529b2b4`, the RESULT section): no weakened test, no scene-specific case, no work cut during the
measure; about 45 figures checked, all matching, group 1 rerun byte for byte. H1 (by the rule) `thread-affinity-allow.json` not
named among the judges: named above; M1 the identity measured at the free bound unsaid: said, with the bound-1 departure's counts;
M2 HEAD's build not named and M2's close resting on code reading: `build-5b0final2` named (187 PASS, no FAIL), the code reading said;
L1 the list opened but in each folder's first run: corrected here and in RETEST; L2 R1 and the pair map only in images: `g5.txt`,
`pairs.txt`; L3 the centre-left regions: added; L4 the bound pair crosses builds: said. The comments' and the runner's fixes after it
(`L1` to `L3` above) build with the launcher's rebuild at the merge.

**Their step review** (`76529b2b4..6bfdd6936`): no High; M1 the runner's header missed three checks (the sun probe row, the TAA's
last row, the no-contrast row): listed; L1 the pre-launch check's comment claimed one build a prefix: reworded (it checks collisions
only); L2 the frame whose application draw failed shows no fog: said in the comment; L3 an `-Only` name matching no run runs nothing
and exits 0 (before this branch): left, a later runner change; L4 the no-rt-fog state-row check cannot fail (no row is written):
the header says so. Comments and the header alone changed after it: no further review.

**After the merge** (`106b5b9b1`, 21:10): the launcher's module rebuilt (187 PASS, none FAIL), the start check passed (21:20, restored;
its journal: `native_rt_fog` on, `default` D-0320, `albedo_bound` 1); the disk rotation: 0.6 GB deleted (2 build folders), 357.7 GB free.

## The unplaced rule's walking run (Thomas's condition for its default; 2026-11-29, branch `claude/practical-snyder-7d3b7f`)

Thomas's choice on the pools' sheets (17:53 Paris, `cmsg_01WS3kM3ZoUH1zM6HanT1et6DpNdHxiqvg7UWh19T1tpzv`, « Je suis ta recommandation »,
the pilot's option 1 of 12:18, `cmsg_01WS3kM3ZoUH1zM6HanT1et6ETH4KQkiuD21Uh9UR68GqG`): the unplaced rule by default after a run walking
with the held Torch, if nothing flickers (the final review's M4). **A torch-lit wall pulses, under the rule and, just above, under the
default too: the rule stays behind its test flag
(`rt-local-noadded-unplaced.flag`, as `main`), D-0319 is not recorded, the choice is back with Thomas** (`cmsg_01WS3kM3ZoUH1zM6HanT1et6A1Kj2CYw7wAVMtpsbHFdVC`,
19:40, the pilot recommending the flag until the pulsing light is found). Thomas (20:07, `cmsg_01WS3kM3ZoUH1zM6HanT1et6NF6kbJ7LDdwZV8FSqZn7fw`):
« Oui option 1 »: the rule stays behind its flag, the hold dropped, the torch-lit pulse found first (« Next » 13), then the rule proposed again.

**The run** (part `walk` of `Run-I144Step10.ps1`; the Irithyll Dungeon's save, the Torch given and lit (`1:k112;1:u83`), then
`Run-AlphaCast.ps1`'s new `-KeyStepsAfterCasts` walks a fixed key plan, turns and stands 10 s; the film `casts.mp4`, 1920x1080, the ASUS;
every save restored by hash, every run exit 0 and no fault). The key walk ends at the same place only some of the time: of eight runs,
three ended at one view (`i144-w1` both, `i144-w3`'s rule run), `i144-w2`'s rule run several metres back (another surface in the region:
the final review's M1), the others elsewhere. The reader `Read-I144Walk.py` (new): each region's mean luma frame to frame over the standing span (the last
11 to 12 s; `walk/read-w1-still.tsv`, `read-w2-still.tsv`, `read-w3-still.tsv`, `read-w3orig-still.tsv`), and a map of each pixel's frame-to-frame change (`flicker-map.png` in the run
folder). OBSERVED, standing at the shared view (`walk/contact-w1.png`, the film `walk/pulse-w3-vs-w1.mp4`: the rule left, the default right):

| Run | Build | The wall the Torch lights: mean, range | std | Changes over 1 step |
|---|---|---|---|---|
| `i144-w1` the default (D-0318's split) | `build-w1` | 49.1, 49.0 to 49.3 | 0.03 | 0 of 719 |
| `i144-w1` the rule | `build-w1` | 57.1, 51.8 to 67.7 | 3.23 | 233 of 695 |
| `i144-w3` the rule held 60 collects | `build-w4` | 55.5, 51.2 to 67.0 | 2.99 | 212 of 659 |

The frame and the ground stay steady under the rule (std 0.37 and 0.31 in w1); the wall under the rule is brighter on every frame than
the default's brightest (51.8 against 49.3). **The default pulses too, just above** (the integrity review's Medium; its own flicker map,
the final review's L3; `walk/read-band-still.tsv`): on the band 310:135:170:50 the default's std 2.07 and 117 changes over one step in
659, the rule's 1.79 and 74 (w1), 2.09 and 88 (w3); on 330:140:120:30 the default's 2.74 and 146, the rule's 1.62 and 101. So the rule does
not make the pulse: it moves it onto the lower block. OBSERVED: torch-lit surfaces pulse frame to frame in the production default at this
place (« Next » 13). The reader's regions are x:y:w:h on the 480x270 frame (the wall 320:190:130:60); the standing spans: w1 rule 90.6 s and default 91.1 s, w3
89.1 s, the original 87.5 s, 11 s each (w1's first read: 90.5 s, 12 s). The bare rule's pulse was first read as the Torch's light switching between its drawn flame and the game's point
(INTERPRETED, then refuted below) and a hold was built: an effect light at its flame within 60 collects counted as placed (`df64a5efe`,
`build-w2`; the walk `i144-w2` ended elsewhere and barely exercised it: its rows overlapping the standing span show held 0, and 60 (one
light for its whole hold) for about 30 collects at its start, the final review's H1), then counted
(`5805e2409`, `build-w4`: each light's caster-set switches per 600 collects, the hold's way back `rt-unplaced-no-hold`, the entries keyed by
position against an address reused, the final review's M2). **The switches refute that reading**: in `i144-w3` an effect light switched
0 to 2 times per 600 collects with or without the hold (29 in the first 600, the arrival; `native_rt_unplaced_hold` rows,
`walk/read-w3-switches.txt`). The rows carry no time: mapped by frames (about 690 lit frames follow each film), the hold run's row with 0
switches covers about 590 of the 660 standing frames, through which the rule's wall pulsed as in w1 (the row before, 7 switches, overlaps
the first 70 or so); the no-hold run's row over its standing span shows 2 switches (the final review's M1). INFERRED: what pulses is not a light switching casters but a light's
own contribution jumping frame to frame on the torch-lit surfaces, under the default as under the rule (three effect lights were never
placed in w2 and w3, about 1800 light-collects per 600); which light, and why it jumps, is not read. The original (part `walkorig`, Reference, `i144-w3-walk-torch-orig`, ended at
another view): standing, its Torch-lit wall varies slowly (16.6 to 19.2, std 0.70) with no change over one step in 660 frames, against
212 under the rule. HYPOTHESIS, not established (the final review's M2): a native defect of the default, not the game's own flicker;
the alternative, the game's own animation of a never-placed effect light that the added casters hide, is not excluded (two different views
compared by their curves' shape only; the original's wall varies, std 0.70, where the native default's lower wall is flat, std 0.03).
Deciding: the original at w1's standing point (a `T` step of `-Teleport2`), read on the same regions (« Next » 13).
The walking spans were read by frame and cell oscillation (a scratch measure, the share of 10x10-pixel cells whose change flips sign): the runs alike under motion (flip rates 1.9 to
2.4 %), a measure that does not separate w1's rule from its default either, so the walk itself shows nothing either way; no thrown flame
was run. The flame source's rows: stale 0 in all 19 of each w2 run.

**What the branch keeps**: no native change (the hold's code stays in the branch's history, `df64a5efe` and `5805e2409`, not merged; its
tests with it; `build-w1`, the bare rule by default, was built from `df64a5efe`'s tree before the hold, never committed); the walk tooling (`-KeyStepsAfterCasts`, parts `walk` with the rule's test flag and `walkorig`, `Read-I144Walk.py`). The runs were made
while the rule was the branch's default, as `-nat` (the rule) and `-nat-placedonly` (the default); the committed `walk` part names them
`-nat` (the default) and `-nat-unplaced` (the rule) and has not been run as written.
The reviews of `df64a5efe` (step: no High, no Medium; L1 the pools' part, L5 the hold's row unchecked, L6 the reader's `--still`, both
fixed before the revert, L2 to L4 on the hold, L7 the chair) and of the branch (final: H1 above, M1 the views, M2 the reused address, M3 the
walk unread; integrity: the runner changes unnamed, the walk unread, the counts' wording; security: nothing) are answered by this section
and the revert. The second round on the reduced branch (final: H1 the default's pulse, M1 the rows' time, M2 the hypothesis, M3 the runs'
names; integrity: the default's pulse, Medium) is answered above; left: the reader's span held whole in memory (a 75 s span about 7 GB),
`-KeyStepsAfterCasts` counting a `T` step as 30 s of film (the final review's L2 and L3), the maps now named by their span. The rule's sheets (`planche-d0319-i144-p2-*`) stand as recorded in « Tranche 4's rest ».

**D-0321** (Thomas, 18:37 and 18:38, recorded on this branch): a review never classes a departure « no effect on the picture » without a
measured capture (WORKFLOW, the reviewers' briefs); the chair's witness (`I-0113 gap 2`) no longer rerun at each merge, a branch touching
it writing `VALIDATED-DROPPED(I-0113 gap 2)` (the marks stay: their rewrite was refused by the session's safety check).

**The merge** (2026-11-29): merged `37b0c5161` (`Test-Project` PASS); the launcher's module rebuilt from it (`build-launcher-37b0c5161.log`, 186 PASS, 0 FAIL, 20:30); the start check passed (20:32, `startcheck-37b0c5161.log`, restored); `Clear-DiskCache.ps1 -Apply` (20:34): 11.5 GB freed, 37 build folders older than 48 h, 358 GB free on C: (the fog thread's full build `build-5b0final`, running then, untouched: 186 PASS, 0 FAIL at 20:36).

## Tranches 5b.1 and 5b.2: the local lights in the traced fog (2026-11-29, a fresh thread, branch `claude/dazzling-lehmann-c8b8b2`)

[PLAN-5B](tranche-5/PLAN-5B.md) 5b.1 and 5b.2 (the pilot's specification), under the default fog (D-0320); both behind a bounded run's
test flag, their default Thomas's.

**The code.** 5b.1 (`35037a04b`; the step review answered in `b3fa94b14`, `b54130b69`): with `rt-fog-local.flag` (mode bit `RT_FOG_LOCAL` 32)
`fog_solve` adds to each counted cell's ambient part the local lights' light at the cell's centre, `FogLocal`: over the cell's lights in
the light grid (none outside it; the whole list without the grid), RtLocalLight's diffuse with the normal toward the light, gloss 0, its
distance floored by the light's stop (`RtLightStop`, HitLight's expression, now shared), x Phi(l, v) / 4 (the sun's convention); finite,
at most 6e4 (fp16 storage). 5a's unread `kRtFogOn` bit removed. `rt-fog-fail-once.flag`: the first frame past RtFogFrame's checks
latches a fog failure, so that the fatal close (D-0262; 5b.0's final review M2) runs on purpose. Cause 16 of the frame's judge: a
main-view lit frame asked for the fog (with a fog block) and not fogged is unserved (black, magenta under `rt-fail-magenta`).
5b.2 (`b7ac9f752`, `0548ba229`; three step reviews answered in `be69164aa`, `47230a016`, `77cd72f82`; view 7 `252d72fee`): without
`rt-fog-local-unshadowed.flag` (bit 64, the way back to 5b.1's term) `fog_light` picks one light by its term's luminance at the cell's
centre (the point, the lights and the eye vector FogLocal sums; RIS, its draws on pixel words no other draw of the pass takes), traces its
shadow ray from the sample point as HitLight does (`RtLightShadowMask`, now shared, and the stop) and keeps the visibility's running mean
(N 8) in an R16G16_FLOAT pair (the ratio, its count); `fog_solve` multiplies the cell's local sum by it (1 where its count is 0). The
pair and its four slots exist only under the flag (the local mode latched once a frame; EncodeFog refuses a mode without its pair).
The constants grow to 608 bytes (`fog_ratio`). View 7 (`rt-fog-view-7.flag`): the pixel's cell's ratio (red) and its count / N (green).
Builds (cache `cache-5b1`): `build-5b2a` (`0548ba229`), `build-5b2b` (`be69164aa`), `build-5b2c` (`47230a016`), `build-5b2d` (`252d72fee`):
187 PASS lines, no FAIL each; the complete builds (no cache) of `6943c0d13`, `build-5b2final`, and of the final tree `58f36d4f0`,
`build-5b2final2` (exit 0): 187 PASS, no FAIL each.

**The judges touched** (D-0268): the frame's judge itself (`scene_pass_lighting.cpp`: cause 16, which also feeds the fatal rule and the arrival's release; the fatal message's cause list in `12_scene_collect.inc`), `rt_scene_test.cpp` (kRtFogOn's asserts out; the new bits, the 608-byte size and `fog_ratio`'s
offset; the ratio's mirror `RtFogRatioHistoryOf` and `RtFogRatioStep`, ten `Require` and a static_assert on it, new: the C++ mirror against hand-worked values, not the shader), the build's RT_FOG parity list
(LOCAL and LOCAL_UNSHADOWED in), Run-StartupTrace.ps1's pattern and stale list (rt-fog-local, -local-unshadowed, -fail-once,
-view-7), Run-I144Fog.ps1 (parts `local` and `fail`; the startup row's `local`, `local_shadowed` and `fail_once` checks; the view check
to 7; the fail run's own checks in place of the served and missed ones: `closed` 0, the controller's kill codes and an unanswered close
refused, the injected failure's row and the fatal row required), the startup row (`local`, `local_shadowed`, `fail_once`).

**Step reviews** (step-reviewer). 5b.1 (`838f2bfaa..35037a04b`): M1 the fail run could pass on the controller's kill or an unanswered
close: refused now; M2 a 256 clamp on the local term: replaced by the 6e4 storage guard; L1 to L4 (comments, the injection's limit,
the grid's choice, PLAN-5B and DESIGN §12): answered. 5b.2 (`35037a04b..0548ba229`): no High, no Medium; L1 the pick at the jittered
sample point against a sum at the centre (a cell whose centre a light reaches could keep the ratio 1): the pick at the centre; L2 the
pick's salt could meet HitLight's at 1776 lights: new draws; L3 PLAN-5B; L4 comments; L5 the pair made and transitioned in play: under
the flag alone; L6 a dead rebind; L7 no CPU mirror: added with tests; L8 a shadowed name: renamed. Its fixes (`0548ba229..be69164aa`):
M1 the new draws (the light's index in the seed) could still equal another draw's input at some frame seeds (the reviewer's script
found two): on pixel words of their own; L1 the mode read twice a frame: latched; L2 the mirror's step written as the shader's lerp;
L3 PLAN-5B's lag. Their fixes (`be69164aa..47230a016`): no High, no Medium; L1 the salt registry missed 0x7010 and 0x7012, L2 the
comment's bijection wording: fixed (`77cd72f82`, comments). View 7 (`252d72fee`) was not step-reviewed apart: the final review reads it.

**The runs** (2026-11-29, 22:02 to 23:37, the PC mine, the coordinator told; offline, the AI frozen, Shebang's save restored by hash
after each run (36 of 36), 1920x1080 windowed on the ASUS, no measure; Firelink, Farron Keep, the Cathedral of the Deep;
`series-5b1.log`, `series-5b2.log` in `tranche-5/`). Three series: `i144-l5b-*` on `build-5b2a` (5b.2 before its step review: the pick
at the sample point), the parts `local` and `fail`; `i144-l5c-*` on `build-5b2c` (the reviewed code), the part `local`; `i144-l5d-*-fogl-v7`
on `build-5b2d` (view 7). Every run but the fail run served every frame (missed 0, resets 2), no `native_rt_fog_failed`, no barrier row; the startup row's
`local` and `local_shadowed` as the marks asked.
- The fail run (`i144-l5b-firelink-failonce`): `native_rt_fog_failed` « injected by rt-fog-fail-once.flag … », `native_rt_fatal`
  « volumetric fog: injected … » with `"box":false`, the game closed by itself (`closed` 0, exit 0, no fault), restored. OBSERVED: the
  fog's latched failure closes the game (5b.0's M2, until now code reading).

**The pictures** (a measure-tools worker, `measure-5b12/`: Rec.709 luma of the three holds, 4x4 regions; `l5b.txt`, `l5c.txt`, the grids,
the journals, `l5c-cross.txt`; the pair and difference images are l5c's, l5b's overwritten by the same names; sheets `sheet-l5c-<place>.png`
(fog | fogl-u | fogl), `-v4`, `sheet-l5d-v7.png`). The reviewed code (`i144-l5c`):
- The local lights, shadowed, against the default (fog → fogl): Farron +1.5 % of the frame, its left regions +16 % (r1c0) and +6 %
  (r2c0), the rest within 0.3 %; the Cathedral +0.3 %, its upper regions +9 % to +14 % (the lit stair's haze), its lower rows −1 % to
  −3 % (r2c3 −2.4 %, r3c2 −2.8 %, r3c3 −3.0 %, stable from hold to hold, the same under fogl-u and in l5b: the auto exposure's answer to
  the brighter stair, its log2 factor 0.828 under the default against 0.761 under fogl and 0.760 under fogl-u, −4.5 % of exposure); Firelink −0.2 %, its upper middle regions
  (r0c1, r0c2, r1c1, r1c2) −1.0 % to −2.4 %: below the default fog, which the code cannot give (fog_solve only adds `FogLocal` x a ratio
  in [0, 1], fog_apply's colour grows with it; Firelink's exposure fixed, log2 0 in every run). See « Firelink's shadowed launches » below.
- Shadowed against unshadowed (fogl-u → fogl): Farron +0.1 % (regions within 0.6 %), the Cathedral +0.1 % (within 1.5 %), Firelink
  −0.5 % (its upper middle regions −2.2 % to −3.0 %, the holds' spread 0.1 to 1.1).
- **Firelink's shadowed launches** (the integrity review's M1; `i144-l5f-*`, `i144-l5g-*` on `build-5b2final2`, 00:22 to 00:38 on
  2026-11-30, fog, fogl, fogl-u launched twice in turn, restored, missed 0; `measure-5b12/rep.py`, `rep.txt`; each run's three holds
  against the mean of the four fog launches, r0c1 / r0c2 / r1c1 / r1c2): the default, four launches, within 0.25 % (l5b, l5c, l5f, l5g);
  the unshadowed term, four launches, +1.1 to +1.3 / +0.4 to +0.7 / +0.2 to +0.9 / +0.4 to +0.5 %; the shadowed term, four launches, two
  near the unshadowed one (l5b +1.6 / +0.9 / +0.7 / +0.8 %, l5f +1.3 / +0.1 / +0.7 / +0.4 %) and two below the default (l5c −1.0 / −2.3 /
  −1.8 / −1.8 %, l5g −0.6 / −1.9 / −1.3 / −1.7 %), the holds' spread 0.05 to 0.45 in each. OBSERVED: the shadowed variant's picture
  depends on the launch, two states, one of them darker than the fog without local lights; the default and 5b.1's term do not move.
  Where (`diff-l5g-l5f-fogl.png`, x12, a dark launch less a bright one): the haze about the candle shelves and the stair above the
  character, as blocks, and the candles. The cause is not found (not the exposure, not the pick's point: l5f and l5g are the same build);
  a defect of the shadowed path, open (« Next » of this section).
- View 4 (the ambient's mean, fog-v4 → fogl-v4): +69 %, +54 %, +182 % of the frame: the local term is a large part of the medium's
  light; the final pictures move little because the fog's own colour (rho) and its density weigh it.
- View 7 (`sheet-l5d-v7.png`; `count-v7.py`, `count-v7.txt`, the three holds' mean, the red channel the ratio, the green its count / N):
  the ratio near 1 with a full count on 71 %, 87 % and 67 % of the frame (Firelink, Farron, the Cathedral), with fewer draws kept (orange)
  on 20 %, 6 % and 24 % (cells at the surfaces, often hidden), no pixel without a draw; green where the picked light is hidden: the
  character's silhouette at Firelink and Farron (the hand's flame behind the body) and Firelink's left wall. OBSERVED: the ratio is drawn,
  kept and read.
- DLSS Quality with RR (Firelink, fogl → fogl-dlss): +2.7 % of the frame, regions within 7.7 % (5b.0's default under DLSS against TAA:
  +1.7 %, within 5.6 %).
- Across builds (l5b → l5c, the pick moved to the centre): fog −0.2 % to 0.0 %, fogl −0.5 % to +0.2 % of the frame; at Firelink's
  upper middle regions fogl −2.4 % to −3.1 %, the launches' two states above (not the pick: the same build gives both).

**Conclusion.** The local lights light the medium (Farron's arch, the Cathedral's stair: +9 % to +16 % in those regions); the shadow
ratio is drawn, kept and read (view 7), but the shadowed variant has a launch-dependent defect (Firelink, two launches of four darker
than the default fog); the fatal close is seen. Both stay test flags: their default is Thomas's, after the defect is understood and the
cost (`-Part measure`) taken.

**Next** (this section's): the shadowed variant's two states at Firelink (above): find which state a launch takes (a run-level
witness in one launch: the ratio's and the in-scattering's views, 7 and 1, and the frame's lit HDR without the fog, on a dark and a
bright launch) before the shadow ratio's default is proposed.

### Reviews at the merge (tranches 5b.1 and 5b.2)

**The final review** (a fresh Opus at xhigh, `main...6943c0d13`, the CONTRACT, PLAN-5B and eight criteria): no High. M1 after a latched fog
failure the frames until the close were no longer asked for the fog, so they showed DS3's composite fog judged served (D-0262's fallback;
the fail run's journal: walks 127 to 152 causes 0, the arrival released ready, 17 lit frames presented): fixed (`73ed0adf7`: FailRtFog
latches `rt_fog_latched_`, never cleared; RtFogFrame then asks and misses every main-view lit frame, cause 16), the runner's fail run now
checks every walk judging a frame after the failure and the arrival's row (tried: the old journal fails it, 26 walks without cause 16).
Its step review (`6943c0d13..73ed0adf7`): no High; M1 the fix unmeasured: run (below); L1 to L3 the check (walks only while an arrival is
held, a walk logged before its frame's judgement, `ready` on any row): fixed (`72636b694`, tried on the old journal and a synthetic one);
L4 comments: fixed. The rerun: `i144-l5e-firelink-failonce` (`build-5b2e`, `73ed0adf7`; 00:09:26 to 00:11:16, restored): after
`native_rt_fog_failed` 46 judged walks, each cause 16, the arrival never released, `native_rt_fatal` « volumetric fog: … », the game closed
by itself (exit 0, `closed` 0). OBSERVED: no judged arrival frame after the failure is served on DS3's fog (every frame after the injection was a
held arrival frame: a played frame after a latched failure was not seen; the integrity review's L2). Lows: L1 the jitter's draws (seed 0) can equal a
seeded draw at a few frame serials: named in the salt registry, not changed (the default's jitter pattern would move); L2 cause 16's
comments (a dead fog-block test, the extent-mismatch example, the undocumented light-set limit): reworded, the limit named; L3 the judges
touched missed the frame's judge and the fatal message's list: added; L4 view 7's figure had no script and miscounted: `count-v7.py`, the
figures above; L5 stale ROADMAP, DESIGN §12 and comments, `build-5b2final` unrecorded, the fail run on the older build: fixed, the fail run
rerun; L6 two `RtLightStop` with different rules: rt_reflect's renamed `RtReflectLightStop`; L7 the cell's lights looped twice under the
shadow flag and the local code compiled into the default's programmes as branches, the default's cost unmeasured against main: left, a test
flag's cost; the default's programmes go into `-Part measure` with the next thread (5d); L8 the fail check's timing and the cause-16
picture on a shown frame: the check strengthened as above, the picture not captured (the run's frames after the failure are the arrival's,
held); L9 the 1/d² term point-sampled at the cell's centre near lights, untested in motion: a named limit (standing views only).

**The integrity review** (`main...58f36d4f0` with this section): no High; no judge weakened, no scene-specific case, nothing cut in
the measured runs. M1 « the shadow changes no region beyond the noise » and « the two picks give the same pictures » contradicted at
Firelink (r0c1 to r1c2 −2.2 % to −3.0 % shadowed against unshadowed, below the default, the 3.1 % « spread » a code change, not noise):
the claims withdrawn; six more launches (l5f, l5g) show a launch-dependent defect of the shadowed variant (« Firelink's shadowed
launches »), open, its default withheld. M2 the Cathedral's lower rows put down to drift: the auto exposure's answer, named. L1 the fail
run in « every run served »: excluded. L2 the l5e claim beyond the held arrival frames: narrowed. L3 `build-5b2final2` unrecorded: its
outcome recorded (187 PASS, no FAIL). L4 eleven asserts: ten `Require` and a static_assert. L5 l5e's times: 00:09:26 to 00:11:16.

**After the merge** (`759e4d262`, 2026-11-30 00:41): the launcher's module rebuilt (187 PASS, none FAIL, `launcher-5b12.log`), the start
check passed (00:49 to 00:51, restored); the disk rotation: 3.6 GB deleted (13 build folders), 355.9 GB free.

## The shadowed variant's launch states (2026-11-30, a fresh thread, branch `claude/intelligent-zhukovsky-891bfa`)

**Answer.** The two states are not the fog's (OBSERVED: the dark state shows without the traced fog and in the default fog, below).
That they are the flames' (tranche 4, D-0318) is INFERRED, with a control that agrees: each candle's light is moved to the nearest of its
effect's drawn flames, DS3 draws those flames in one of two layouts at each launch, and the light follows; without the flame source
(`i144-nf1`, below) eight launches hold one level. That one altar candle group's landing decides the halo is INFERRED (five lights change
only in the dark fl1 launch, but each bright launch also has one or two lights of its own). The shadowed variant does not make the state; it
was seen there first. Evidence in `tranche-5/launch-states/` (the scripts and their outputs).

**The series** (Firelink, `build-5b2final2` then `build-5b2dump`, offline, Shebang's save restored by hash every time, the ASUS 1920x1080
windowed, no measure, the coordinator told before and « PC libre » after):
- `i144-s1` (`-Part states`, 01:09 to 01:40): four rounds of fog-v1, fogl-v1 and fogl. One dark fogl of four (`fogl-r2`, −1.6 % to −2.5 % in
  the upper regions).
- `i144-d1` (`-Part dump`, 01:57 to 02:13): six fogl launches with `rt-fog-dump`, a new test tool that writes the volume's textures (light,
  count, shadow ratio, means) beside the control view's pictures. One dark launch of six (`fogl-d5`).
- `i144-fl1` (`-Part flames`, 02:23 to 02:39): six launches of the default fog, no local light in it, with `rt-flame-witness`. One dark
  launch (`fog-f5`).

**What the pictures and the volume show** (OBSERVED):
- The dark state is one signature, the same pixels in every dark launch (`grid-*.txt`, a 16 x 12 grid of the holds' luma, dark less
  bright): the halo of the altar's candles −5 to −6 levels (about 8 %), a band of −0.2 to −1.1 about it, and the shelves' compartments
  lighter or darker by blocks (`crop.png`). Outside it the launches agree within 0.1 to 0.5, but for the bonfire's blocks (rows 7 to 9,
  columns 7 and 8: up to −2.3 and +1.2, where the bright launches differ among themselves by a std of 2.0 to 4.6).
- The same signature, in the same place, before the traced fog: the tranche 4 runs with the flames moved (`t5b`, `t5e` dark against
  `t5d`, `t5f`, `t5g`), the default fog (`f5a`, `f5b` dark), and within one build and one series in the default fog (`fl1-f5`). Over
  the 48 Firelink launches with the flame source on tranche 5's builds (the views, DLSS, the uniform law, the GPU-timed runs `f5b-*-gpu` and the original left out, the three dn1 density
  runs at k ≠ 1 counted; with the two GPU runs, one dark, 12 of 50;
  `states-count.py`, `states-count.txt` over `sig-nf1.txt`), the altar box is 69.4 to 70.6 (11 launches) or 75.9 to 78.0 (37); the DLSS and
  uniform-law runs sit apart (73.7 to 81.9, other pictures).
- The volume (`vgrid-d1.txt`): the dark launch's means differ from the bright ones' only where the bright launches differ among
  themselves (the flames' cells), by up to about twice their spread (cell (0,2): −30.6 against a std of 15.5); the shadow ratio within
  its spread (`vgrid-d1.txt`). The count's comparison was read but its output not saved, so it is not evidence. Nothing in the saved
  readings of the fog's state sets the dark launch apart.
- The flames (`trees-fl1.txt`): the 76 effect lights within 25 m are at the same place in every launch, but the drawn flames of their
  effects are not. Over the six launches, for 61 of 76 lights the nearest drawn flame is about 0.08 m away in some launches and 0.13 m in others, the same at
  the collect's calls 600 and 1200 (set at the effect's birth, not flickering). Five lights change only in the dark launch, all in two
  candle groups (x 274 to 280; `trees-fl1-unique.txt`).

**The control** (the final review's M2; `Run-I144Fog.ps1 -Part noflame`, `i144-nf1`, 05:01 to 05:32, `build-dnfix`, log
`tranche-5/series-nf1.log`, 12 runs clean and restored by hash): eight launches with `no-rt-flame-source` (the lights at DS3's own points)
and four of the default, alternating. Without the flame source the altar box is 63.4 to 64.8 in all eight (one level, no split; lower than
either flame state, the lights being at their authored points); the four defaults 76.5 to 77.4 (bright). At the dark rate seen with the
flame source (11 of 48), eight launches would all fall in one state by chance 12.5 % of the time: the control agrees with the flames' cause
without proving it. Not discussed further: f5b's three traced-fog runs were dark and its three no-fog runs bright (the review's note).

**Earlier readings corrected.** The cloth lead was refuted by `fogl-r4` (cloth 6, bright) and `fogl-d5` (cloth 12, dark). The four default
and four unshadowed launches of 5b.1 and 5b.2 that read as stable were bright by chance: at the rate of 11 in 48, 0.77 ^ 8, about 12 %
(the « 0.6 ^ 8, near 3 % » first written was wrong twice: 0.6 ^ 8 is 1.7 %). The « 9 of 25 » first written is replaced by the count above. The view-1 and view-4 figures are metered (`native_auto_exposure`: fog-v1 log2 3.13,
fogl-v1 2.79, the finals 0), so they do not compare across variants (5b.1 and 5b.2's view-4 percentages included).

**What follows.**
- The shadowed variant's default is no longer withheld for a defect of its own (on the inference and the control above). It stays Thomas's
  choice, after the cost measure.
- Whether a candle's light should follow a flame that DS3 itself redraws at each launch (tranche 4's rule, D-0318), or take a fixed point
  per effect: Thomas kept the rule (« Option 1 », 2026-11-30 03:09, the thread's message `cmsg_01WS3kM3ZoUH1zM6HanT1et6E3Rjs3efjUJSh2nMv9uvWN`):
  the lighting varies a little from launch to launch, as the flames do. A comparison between launches at Firelink reads the altar's halo
  apart (either state is right).
  He then asked (03:16) about a fixed point « au plus près de la flamme, en millimètre », to settle after the answer: the flame boxes
  of the six fl1 launches (`launch-states/boxes.py`) show two layouts per candle group, one drawn a launch, the nearest flame 11 to
  12 cm apart between them (one layout's first flame about 7.7 cm under DS3's own point). A fixed point is on the flame in one layout
  only, and the middle of the two cannot be known within one launch. The GPU cost is the same either way (the walk is CPU, at most 24
  boxes a host update, not measured apart). He settled at 03:22: « Ok donc option 1, mon choix est fait » (the thread's message
  `cmsg_01WS3kM3ZoUH1zM6HanT1et6AUkUd4jaDCgsVCnikhe7W6`): the rule stays.
- Elden Ring 2.7.1 (a Sonnet reader, headless Ghidra on the mirror, `C:/Users/User/Tools/DS3-Decompilation/study-ws12/er-pl/`; the
  pilot re-read the write): `GXFfxDrawEntityHostFrpgPointLight`'s update `FUN_141d32700` writes the light's place (+0x190..+0x198)
  from the effect node's translation (+0x7c, +0x8c, +0x9c) plus a Perlin noise whose phase is drawn once at the host's construction
  (`FUN_141d317a0`, a QueryPerformanceCounter seed). No particle is read there (READ in that function; the vtable's other slots not
  read): Elden Ring keeps DS3's original placement.
- Why the flames move (GhidraMCP, 2026-11-30): the particles' per-thread generator (`FUN_141ACADB0`, I-0092) is seeded at its first use on a
  thread with `FUN_140015110`, which returns QueryPerformanceCounter: a new seed every launch, in the original too (READ). That the candle
  flames' places come from those draws is INFERRED (seen on the places, not followed draw by draw). A fixed seed would touch every particle
  and still not order the draws across the pool's threads (I-0092): not done.

**The test tools of this section.**
- `rt-fog-dump.flag`: needs `rt-view.flag`; without it, it is refused with a row.
- `rt-fog-density-110`, `-125`, `-150`, `-200.flag` (Thomas, 2026-11-30): the medium k times as dense: each amount a (d, h) becomes
  1 − (1 − a)^k, so each transmittance 1 − a becomes (1 − a)^k, in fog_apply, the rays' forward fog and fog_solve's weights (T^k under the
  uniform law; (a T + 1 − a)^k under the authored law, since the final review's M1, below). DS3's own forward, water and effect draws keep their
  amounts (a named limit). The default is unchanged (k 1).
- Their step review (9efa4386c..43f7bbb92): no High.
  - M1: the density's scope. The rays' forward fog added (completed by the next review's H1), the draws a named limit.
  - L1 (comments), L2 (dump without rt-view) and L3 (the runner refusing earlier builds): fixed.
  - L4: the dump's disk use: the volume's four textures 20.6 MB a frame, about 44 MB with the control view's pictures; the six i144-d1 folders hold 3.9 GB (616 to 660 MB each, 14 to 15 dumps),
    (the final review's L4); at the merge's checkpoint (2026-11-30 06:05, D-0142) the volume's dumps removed (1.7 GB), the control
    view's raw pictures left to the rotation; the disk rotation removed 7.5 GB (14 build folders, 447 raw frames).
  - L5: k ≠ 1 has no unit test, and the default's bit-identity is not measured. The k = 1 paths return the earlier expressions; the
    cost goes into `-Part measure`.
- The fixes' step review (43f7bbb92..26b9d9911):
  - H1: the density never reached the reflections' and the water's constants (fog_medium.z written by RtFogConstants alone). Fixed: FillRtReflectFrame
    writes it for every builder, RtFogConstants takes it from there.
  - M1: the fog volume's own sky inputs (fog_light's misses, fog_sky's reference sky) follow k. Kept on purpose: the reference light J_ref and the
    means take the same sky, so the identity (colour = FogCol where J_d = J_ref) still holds; the sheets show the whole.
  - L1: a run without a density mark now fails on a row whose density is not 1.
- Its own step review (26b9d9911..99db1c85a): no High, no Medium. L1, L2 (rt_scene.h's and rt_reflect.hlsl's comments on fog_medium's
  readers and defaults): fixed. L3 (no test that every builder carries .z): left, as the first review's L5; the density part's runs check the row.

**The density's sheets** (Thomas, 2026-11-30). OBSERVED, linear luma of the client area against the default, log2 (`tranche-5/density/`:
`measure.py`, `diff.py`, `sheets.sh`, `measure-dn*-hold-*.txt`, the sheets `planche-densite-i144-dn3-road.png` and `-irithyll.png`; the
pilot looked at the sheets). Every run clean, restored by hash, its row's density the flag's.
- Before the final review's M1 (the solve's weights T^k, `build-5b2density3`): `-Part density` (`i144-dn1`, 02:55 to 03:28,
  `series-density.log`, the back views) and `-Part densityfar` (`i144-dn2`, 03:35 to 03:56, `series-densityfar.log`, the front views),
  20 runs. The back views face rocks a few metres away and show little (Road +0.02, Irithyll +0.06 at x2; Firelink +0.05 for all three, its
  launch variation larger than the effect). The dn2 sheets were sent to Thomas, then withdrawn (« attends avant de choisir », 04:30).
- After the fix (`build-dnfix`, `6f779b848`): `-Part densityfar` (`i144-dn3`, 04:40 to 05:01, `series-dn3.log`), 8 runs. Hold-3:
  - The Road: the upper middle (the valley and the sky behind the trees) +0.07 / +0.37 / +0.67 for x1.1 / x1.5 / x2, the whole frame
    +0.02 / +0.13 / +0.26, the contrast (std/mean) 2.80 to 2.77 / 2.70 / 2.59. Metered: the exposure's log2 factor 0.074 / 0.050 /
    0.002 / 0.000, so the unmetered gain at x2 is about 0.07 more and the near ground's dip (bottom middle −0.08 to −0.09) partly the
    exposure's.
  - Irithyll: the middle row's three right cells (the city) +0.02 to +0.04 / +0.11 to +0.19 / +0.16 to +0.35, the whole frame +0.01 / +0.06 / +0.11
    (holds 1 to 3: +0.13, +0.15 at x2), the exposure 0 throughout; the top row moves between holds (the moon, the falling snow): its
    third cell +0.12 / +0.37 / −0.09 at x2 (a range of 0.45), its fourth by 0.08.
  - The near ground and the character: within ±0.09 in every bottom-row cell (hold-3).
  - Against dn2 the same order of effect. The Road at x2: the whole frame +0.26 against +0.24 and the upper middle +0.56 to +0.67
    against +0.52 to +0.65, dn3 stronger by about 0.03 in every hold (the holds' spread 0.003): the fix or a launch difference between
    the two series, not separated. Irithyll: the city +0.16 to +0.35 against +0.26 to +0.41, within the holds' spread.
- So x1.1 is barely there, x1.5 a visible veil on the distance, x2 a thick one. DS3's own forward, water and effect draws keep their fog
  (the named limit), which no sheet separates. Thomas settled (2026-11-30 05:40, the thread's message
  `cmsg_01WS3kM3ZoUH1zM6HanT1et6WZy3N3vFxuohhMEx2sLZkm`): x1 the default, the other factors kept as test flags.
- His view of the fog itself, the same message: « L'aspect plat, la "matière", on sent que c'est daté ». The medium is DS3's
  authored uniform one (STUDY §4.3); a medium with matter (a density varying in space, as ER's placed `FogVolume` presets with
  their scrolling Perlin noise, STUDY §4.2, which DS3 has no data for) was left out of the first version (STUDY §4.3, « Not in
  the first version »). It is the next thread's design question, beside 5c and 5d.
  Thomas's reference zone for it (2026-11-30 05:44, `cmsg_01WS3kM3ZoUH1zM6HanT1et6Bd6MVHjf71rAUJsghfBcCJ`): the Painted World of
  Ariandel's first bonfire (Snowfield).

**Reviews at the merge.**
- The final review (`main...9403c151f`, final-reviewer, xhigh): no High.
  - M1: under the authored law the solve weighted the means by T^k while fog_apply composites (a T + 1 − a)^k: fixed (`05e092629`,
    `6f779b848`: FogTransmittance and the CPU mirror RtFogSolve take k, a unit test under both laws), the sheets redone (dn3 above).
  - M2: the launch states' cause stated as fact on a correlation, the arithmetic wrong: the control run (nf1), the cause labelled
    INFERRED, the count saved (`states-count.py`), the arithmetic corrected (above).
  - L1: the density acted on the rays' forward fog under no-rt-fog: fixed (k 1 without the traced fog, a refusal row naming the file).
  - L2: the unused 5-argument RtForwardFog: removed. L3: stale records (the Uncertainty line, the Evidence list, DESIGN §6): fixed.
  - L4: the dump's disk use: corrected (above). L5: the density readings metered, one sentence contradicted: said and rewritten (dn3).
  - L6: two claims not in the saved outputs (the count's agreement, every Firelink run at 70 or 76 to 78): rewritten to what is saved.
- The fixes' step review (`9403c151f..6f779b848`): no High. M1: the record and the sheets on the replaced weighting: rewritten, rerun
  (dn3). L1 (the comment), L3 (the refusal row's file), L4 (the tests' gaps: an authored cap above 1, the height ramp at k = 2): fixed
  (`0df47504b`). L2: `05e092629` did not compile (`uniform` an HLSL keyword, fixed in `6f779b848`): `0df47504b` built with its unit tests
  (`build-dnfix2`, 187 PASS; the commits after it change comments and records only). L5 (the weights' 1e-6 threshold acts on more cells at k ≠ 1 under a small cap): named, under the test flag only.
- Its own step review (`6f779b848..0df47504b`): no High, no Medium. L1 (the new test's comment claimed to cover the floor 1 − 1/a, which
  acts at k = 1 alone): reworded (`2495d99cb`).
- The integrity review (`main...e196af32b`, integrity-reviewer, with this section): no High, no Medium; nothing weakened, no scene
  special case, nothing cut during a measure, the samples it recomputed matching. Four Low, all wording: L1 (dn2 against dn3 at the
  Road: a 0.03 gap in every hold, not within the spread), L2 (Irithyll's top row moves by 0.45, not 0.2), L3 (the count's GPU
  exclusion and the dn1 runs' inclusion unnamed), L4 (two OBSERVED sentences broader than the saved outputs: the bonfire's blocks,
  the volume's cell (0,2), the unsaved count): rewritten (above).

## Tranche 5m: the fog's matter (2026-11-30, a fresh thread, branch `claude/unruffled-antonelli-09a24b`)

Thomas's request (« L'aspect plat, la "matière" », 05:40) and his place (Snowfield, 05:44). **The design** is the pilot's
([tranche-5/DESIGN-MATTER](tranche-5/DESIGN-MATTER.md), Opus; Fable not used): three levers behind bounded-run test flags, the default
unchanged: (a) `rt-fog-noise` (`-strong`), a mean-one 3D noise on the medium (three octaves and the gain 0.5 as ER's `FogVolume`; the wavelengths, the lacunarity 2.7 and a drift of
0.8 m/s, a DECISION: DS3 has no wind for its fog); (b) `rt-fog-ground`, one ray down a cell, the medium up to 2.5 times near the ground (below eye
height, 1 m since the second series); (c) `rt-fog-self-shadow`, the sun's share dimmed by the medium toward the sun; `rt-fog-matter` the three; view 8 the density.
The amounts stay DS3's per pixel: the matter enters as a ratio of optical depths along each column (`fog_tau`), so m = 1 gives DS3's fog
(the CPU mirror's tests, within 5e-4; R stored as a half float).

**The code** (WORKER on the design, the reports read by the pilot): `c0ea0ed76`, `90ebf4a42` (the runner's parts `snowcheck`, `matter`
on Eta's kept Snowfield save `eta-r11c-ariandel-20261110-135202`), `48ddc4aed` and `ea1c50626` (the reviews' fixes). Builds `build-5m4`,
`build-5m5`, `build-5m6` (cache `cache-5m`): 187 PASS, none FAIL each. The judges touched (D-0268): `rt_scene_test.cpp`'s constants size
asserts 608 to 704 bytes (three rows), new offset and bit asserts, `FogMatter()` (the noise texture, the phases and their sign, g, the solve
with m: m = 1 the means within 5e-4 on a sharp light and an oblique column, both laws, k 1 and 1.5); the build's parity lists (the new
`RT_FOG_*` scalars, the rotations, the self-shadow's steps and widths); `Run-StartupTrace.ps1`'s pattern and stale list; `Run-I144Fog.ps1`'s
view check (1 to 8) and a matter check (the startup and state rows' bits equal the run's flags).

**Step reviews** (step-reviewer). `a39623aed..90ebf4a42`: no High; M1 the ground ray started under the surface in the surface's own cell,
M2 characters counted as ground, M3 the ground law never reached its ceiling (1.76) and halved the open air (the law changed by the pilot:
`clamp(exp(-(y - 1.7) / H), 1, 2.5)`, H = 1.7 / ln 2.5), M4 a vacuous rise test; nine Lows: all fixed in `48ddc4aed`. Its review
(`..48ddc4aed`): H1 opaque skinned instances still stopped the ray, M1 the pulled-back origin flipped g frame to frame at grazing views, M2
the drift moved against W; fixed in `ea1c50626`. Its review (`..ea1c50626`): **H1 the vertical lift puts ceilings, overhangs and walls at
g = 2.5** (no normal read), **M1 Kahan's expm1 relies on an accurate GPU `log`** (inf or NaN weights possible for x near 1e-7), **M2
static instances without records are now invisible to the ground ray**, L1 DESIGN-MATTER's drift sign and origin sentences stale, L2 the
FORCE_NON_OPAQUE cost unmeasured: open then, answered below but L2 (the cost measure). The ground ray's origin failed two local fixes: by WORKFLOW « Method rules » it is redesigned
from the surface's normal (an RCA in the next thread), not patched again. The noise and the solve are not concerned.

**The runs** (Snowfield, the ASUS window 1920x1080, AI frozen, offline, restored by hash, no measure): `i144-m1-snowfield-check` (06:44 to
06:47, `build-5m4`, the view checked); `i144-m1-*` (06:55 to 07:25, `build-5m4`, 12 runs, superseded: the ground lever's defects);
`i144-m2-*` (07:30 to 07:59, `build-5m6`, 12 runs: the original, the default, noise, ground, matter, matter with view 8, two views; logs
`tranche-5/series-5m-matter.log`, `series-5m6-matter.log`). Every run clean; the fog served every frame; the rows' bits matched.

**What the `i144-m2` sheets show** (a measure-tools worker: `tranche-5/matter/` with `matter_measure.py`, `matter-luma.tsv`,
`matter-log2.tsv`, `matter-summary.tsv`, the sheets `planche-matiere-arrival.jpg`, `-turn.jpg`, their zooms and `planche-derive-*.jpg`;
crop x 7..1920, y 31..1080; one pixel's luma checked by hand). Frame means of linear luma, holds averaged (OBSERVED): the original 0.339, the
default 0.305, noise 0.310, ground 0.322, matter 0.220; the turned view 0.264, 0.114, 0.117, 0.119, 0.100. The hold-1 to hold-3 mean pixel
difference (the drift, 8-bit): the default 2.2 and 3.1, noise 5.4 and 4.9, ground 2.0 and 2.6, matter 3.5 and 3.6. The pilot's look at the
arrival sheet: the noise alone thins the fog over the left cliff and leaves patches on the right (subtle on a still; it moves); the ground
layer whitens the low air; **the three together are wrong, not a look to judge**: the far fog turns a dark grey (the frame 28 % under the
default) where the levers alone each brighten it, and view 8 is white nearly everywhere (m ≥ 2 in most cells, near the ground or not; later found to be the grey read through the tone curve, not
m: « The zones and the film »).
INFERRED, not established: the self-shadow's sigma too large (the darkening appears only with it), and g at its ceiling in most cells (the
ground ray's origin, the third review's H1). **Not for Thomas yet**: the next thread establishes both (view 3, the sun's share, with and
without `rt-fog-self-shadow`; view 8 with `rt-fog-ground` alone; the down ray's y read back in a dump) before any sheet goes to him.

**The next thread (2026-11-30, branch `claude/clever-elgamal-45512a`, from `a58d75211`): the causes.** (1) The darkening: the
zoom of the arrival sheet shows the default's sunlit fog over the far cliff turned a flat grey under the matter while the noise and the
ground alone each keep it; the self-shadow is the one lever only the matter carries. Its factor is `exp(-sigma sum m ds)`, the authored
medium's own shadow included; the Snowfield record (`native_fog_set` entry 1 through GXLightComposite's builder `FUN_14014e900`, READ:
`a` 0.85, DistOffset 5.8 m, Dist 26.4 m) gives sigma 0.022 a metre near the camera, so the sun's part was taken times 0.59 at m = 1 and
less in dense wisps (computed; the design's « Ariandel a 0.5, Dist 60 m » was wrong). DS3's fog brightness is the authors' tuning of
that medium, its shadow already in it: the factor is now relative, `exp(-sigma sum (m_noise - 1) ds)`, capped at 2 (INFERRED as the
cause until the new series shows the matter without the darkening). (2) The ground ray (the third review's H1, a real RCA after two
failed local fixes): the surface cell's origin was lifted vertically whatever the surface, so a ceiling's or an overhang's point went
into it (g = 2.5); the origin is now pushed along the surface's geometric normal turned to the eye, its height subtracted, and a hit
on the pixel's own plane reads 0 (the step review's M2: slopes otherwise grew with the camera's distance). (3) The layer's top lowered
from 1.7 m to 1 m (DECISION: the third-person camera rides about 2 m up, so a band to eye height held nearly every low view ray's
path and whitened the low air). (4) FogExpm1 by its Taylor series below |x| 0.03, no log (the third review's M1); a static row's
triangles beyond its records count as ground (M2). The origin's fix rests on the code's reading and the step review (INFERRED: no shader
test, no view 8 or down-ray dump on the new build; the first series' « m ≥ 2 nearly everywhere » reinterpreted, not re-measured: the
integrity review's M2; view 8 with `rt-fog-ground` alone joins the zones' series). The judges touched: `FogMatter()`'s g(y) expectations
moved with the layer's top (1.7 to 1 m, the sample point 0.85 to 0.5 m, H 1.855273 to 1.091357; the integrity review's L1). View 8 shows the pixel's own cell, which holds its surface: it is near the ground
by construction, not a picture of the medium; the series drops it for the self-shadow's control (`fog-noiseground`). Commits
`e6b43080e`, `e5139d040`; builds `build-5m7`, `build-5m8` (cache `cache-5m`, no FAIL); the step review (`a58d75211..e6b43080e`): no
High, M1 (the relative factor unbounded above), M2 (the slopes), L1 to L3, fixed in `e5139d040` but L3 (no shader test of the origin
and the factor: the CPU has no mirror of either, named).

**The second series** `i144-m3-*` (Snowfield, 08:24 to 08:54, `build-5m8`, 12 runs: the original, the default, noise, ground,
matter, noise with ground; two views; the ASUS window, AI frozen, offline, every run clean and restored by hash; log
`tranche-5/series-5m8-matter.log`; tables and sheets `tranche-5/matter3/`, the first series' script with the new names). Frame means
of linear luma, holds averaged (OBSERVED): the original 0.340, the default 0.305, noise 0.310, ground 0.315, matter 0.319, noise with
ground 0.321; turned view 0.265, 0.115, 0.117, 0.117, 0.119, 0.119. The matter is 0.9 % under its control without the self-shadow
(it was 28 % under the default): the darkening gone on `build-5m8` (OBSERVED); the absolute self-shadow its cause (INFERRED, strongly by
the computed 0.59: not isolated, the ground's changes went into the same build; the integrity review's M1). The drift between
holds 1 and 3 (8-bit mean difference): the default 2.3, noise 5.1, ground 1.9, matter 3.4, noise with ground 4.8. The pilot's look at
the arrival zoom: the matter keeps the sunlit fog over the far cliff, softens its upper edge and adds an uneven veil near the ground in
the middle distance; on a still the change is subtle, its motion is the drift. The sheets go to Thomas (D-0268); the default unchanged.

**Thomas** (08:58, `cmsg_01WS3kM3ZoUH1zM6HanT1et6UwZYGV2mEYmJ7sNyAcFaGm`): « Je suis ta recommandation » (the matter tried at Firelink,
the Road of Sacrifices and Irithyll, then a film in motion, before any change of the default), and « faudra changer le soleil de place
au bout d'un moment (pas tout de suite, continue sur le brouillard), il est placé bizarrement de base »; 09:01: « Ouais le soleil est mal
placé je pense » (on the character backlit). **What the default shows at Snowfield** (the coordinator's three remarks, measured on
`i144-m3`, linear luma over the three holds, the original against the default; the matter changes none): the foreground snow 0.407
against 0.245 (−40 %, and bluer in the original), the bright mass on the right 0.398 against 0.451 (+13 %, a hard edge on the sky),
the character's back in silhouette (the characters' gap measured at Father Ariandel, tranche 2: the fills, D-0313). The sun the default
traces (D-0316, its drawn place; the shadow state row's `sun_source` « blend ») points to (−0.916, 0.156, −0.370), 9° above the horizon;
the light set's angle (`sun_source` « angle », early in the run) to (0.592, 0.682, 0.430), 43° up and the azimuth nearly opposite
(OBSERVED in the journal; corrected in « Tranche 5d »: that early row is not Snowfield's, whose own light set's sun is 45° up, 42° in azimuth from the drawn place). A 9° sun ahead of the camera would give all three (the back unlit, N·L about 0.16 on flat snow, the forward
scattering toward it): INFERRED, no control run. Thomas's « sun » item, for later: a Snowfield run with the sun at the light set's angle
(a test flag) is the control; D-0316 is his, nothing changed. The snow's −40 % stays an open gap until then (D-0321).

**Reviews at the merge.** The integrity review (`main...18564ec5c` and the evidence store): no High; M1 the darkening's cause written
OBSERVED (now INFERRED, above), M2 the ground ray's fix not observed (said above; view 8 under the ground alone joins the zones'
series), L1 the g(y) test's expectations not listed among the judges touched (listed above). The final review (a fresh Opus at xhigh,
`main...827c360bb`, read-only): no High. **M1** the ground ray read GB0 through `RtMainReflectConstants`' slot, the local lights'
camera's, which the fog's constants neither set nor checked (a stale or released descriptor if the local lights fail and the view is
resized): fixed, `RtFogConstants` takes `rt_main_views_[rt_gb0_view]`, the `rt_fog` graph pass declares GB0 read, `EncodeFog` refuses
the ground's bit without GB0 or the depth. **M2** the WORKFLOW edit trimmed rule text Thomas's words did not cover: WORKFLOW back to main's text (a second
trim, the dates beside decision numbers, was also beyond his words and broke two anchors the LOG and the mandate link to: the fixes'
step review's M1, M2); Thomas's sheet rule was written once he raised WORKFLOW's target to 40 KB (D-0322, 11:16). Lows: L2 the
self-shadow returns 1 without the noise and is skipped where the sun's share is 0 (fixed); L3 the surface cell's g over its visible
depth (named in DESIGN-MATTER §1); L5 the documents' wording (the octaves' origin, « exactly », « no flicker » for a still camera, R
for a constant m, « open »: fixed); not fixed, recorded: L1 `fog_density` made on first use and the noise texture built on the render
thread (a one-time hitch, test flags only), L4 no CPU mirror of the Taylor branch, `FogOnOwnPlane`, the octaves' sum or the
self-shadow's bound, L6 the duplicate `FogClearOf` beside `FogTransmittance`, L7 the default unchanged by reading only (the zones'
series takes a pair against main's build with `-MainBuild`) and the cost unmeasured (the cost measure), L8 the records' pre-merge
rows (the merge rewrites them).
The fixes' step review (`827c360bb..2663871cf`): the native part sound (GB0's slot current with the depth's and GB3's, the graph
state GB0 already holds in the lighting phase, the default path unchanged); M1, M2 WORKFLOW (above); L3 the comments, L4 DESIGN's two
figures on one convention: fixed; not fixed, recorded: L1 `RtFogFrame`'s gate does not test GB0 (latent: `MakeRtMainViews` makes the
six views together), L2 `RtReflectConstants::gb0` defaults to 0, not `none` (the one caller sets it). Builds `build-5m9` and `build-5m10`
complete, no FAIL.
Merged into `main` `773973a35` (2026-11-30 09:35); the launcher rebuilt (187 PASS); the start check passed (09:46, restored); the rotation
4.7 GB (9 build folders, 159 raw frames). Main's launcher build of `e0876816b` kept for the zones' pair: `tranche-5/main-e0876816b`.

### The zones and the film (2026-11-30, after the merge, branch `claude/clever-elgamal-45512a`)

Thomas's choice (08:58): the matter at three more zones and a film before any default. Runs (announced, offline, restored by hash,
the ASUS window 1920x1080, no measure): `i144-mz1-*` (09:55 to 10:40, `build-5m10`, 18 runs: Firelink, the Road of Sacrifices and
Irithyll, the front views, a 30 s hold; the original, main's default (`-MainBuild tranche-5/main-e0876816b`), this build's default,
`rt-fog-matter`, `rt-fog-noise` with `rt-fog-ground` (its control), `rt-fog-ground` with view 8), `i144-gv1-*` (10:42 to 10:50,
`build-5m11`, view 8 in primaries at Snowfield and the three zones), `i144-fm2-*` (11:02 to 11:07, the film: Snowfield, the default
then the matter, the keys `L2500,Z5000`, `keys.mp4`; `i144-fm1-*` did not walk: Pilot-Game's hold takes 5 s at most, Z6000 was
refused). Every run clean (the series' checks). Numbers: `tranche-5/mz1/mz-summary.tsv` (`mz_measure.py`, linear luminance, the three
holds' mean, log2 ratios over the frame and a 4x4 grid).
- OBSERVED, main's default against this build's (`build-5m10`, the merged matter; not the later primaries and floor rule, which
  touch only test-flag paths): frame -0.3 to -0.5 %, cells -4.1 % to +1.2 %, the size of the variants' run-to-run spread (no repeat
  of one build was run: the default unchanged is INFERRED from the size, not proven; the sign is the same, darker, at all three
  zones, unexplained, and that spread is the flags' effects, not a measured run noise). Percentages are 2^x - 1 of the file's log2.
- OBSERVED, the matter against the default: frame -0.6 % (Firelink), +0.4 % (the Road), -2.0 % (Irithyll); cells -5.9 % to +4.4 %;
  against its control without the self-shadow -1.8 %, +0.8 %, -2.2 %. Outside Snowfield the matter changes the picture by a few
  per cent at most: too faint to answer Thomas's « flat and dated » as built (an interpretation for him to judge on the sheets).
- OBSERVED, view 8 as a grey (`saturate(m / 2)`) goes through the exposure and the tone curve: Firelink's frame read 0.86 linear
  and its 8-bit grey a median of 247, three quarters of the frame 240 to 251, the darkest 5 % under 43 (`mz1/v8_grey_pct.py`,
  `v8-grey-pct.txt`): near white wherever the air is. The first series' « m >= 2 nearly everywhere » (the symptom that started H1's RCA)
  was read through the same curve: it is not evidence of the old origin's fault (H1's mechanism, the vertical lift into an
  overhang, stays a reading of the code, INFERRED). View 8 now writes primaries (blue under 1.05, green to 2, red from 2), whose
  dominant channel survives both (the chain mixes them: blue reads about (60, 60, 205), red (210, 70, 75); `8819bee69`).
- OBSERVED, view 8 in primaries (`tranche-5/mz1/planche-sol-v8.jpg`): floors red (y = 0, the own-plane rule) with blue streaks
  across them; the character's legs green and its torso blue; walls high up blue at Firelink; but rock and cliff faces (Snowfield,
  the Road) show diagonal bands of red, green and blue. INFERRED: the down ray from the air beside a rough face meets the same
  face's lower bulges within a metre, and the bands follow the depth slices (a surface in the cell's near half takes the pushed
  origin, in its far half the cell's centre). Shares of the frame by dominant channel (one channel 40 above both others; the rest
  mixed; `tranche-5/mz1/v8_shares.py`, `v8-shares.tsv`), Snowfield, Firelink, the Road: red 40, 50, 39 %; green 11, 12, 21 %; blue
  26, 29, 27 %; mixed 23, 10, 14 %.
- The film (`tranche-5/mz1/film-matiere-snowfield*.mp4`, the default left, the matter right, the paths matching): the matter
  shows a little more of the far trees through the haze; subtle.
- The coordinator's check (Irithyll's sky shafts strong in the default's crop, faint in the matter's): OBSERVED, the shafts above
  the cathedral are an animated sky effect that waxes and wanes in every run, the original's included (`tranche-5/mz1/irithyll-shafts-holds.jpg`,
  the three holds of five runs: strong at hold 2 in main, the default and the control; in the matter hold 2 is also its brightest but
  weaker, hold 1 has no strong shafts). The region's mean (8-bit) over the holds: the default 127, 144, 127; the control (noise and
  ground) 127, 145, 128; the matter 122, 135, 131 (`v8-shares.tsv`). INFERRED, not established: the matter's run at another phase
  of the effect (it drew 4649 frames against the default's 5019, `series-mz1.log`, and the holds are wall-clock shots, D-0299); the
  self-shadow, the one lever only the matter carries, is not excluded. Irithyll's -2 % frame carries the same doubt.
- The strong trial (recommended to Thomas at 11:20; at 11:29 he chose to stop the matter): `i144-st1-*` (11:17 to 11:26, `build-5m12`, clean): the
  film's walk at Snowfield with `rt-fog-density-150` alone, then with `rt-fog-matter`, `rt-fog-noise-strong` (A 1.0) and
  `rt-fog-density-150`; view 8 at Snowfield and the Road. `build-5m12` adds the floor rule (`20760f547`): a down ray's hit is
  ground only where its triangle's |n.y| reaches cos 45 degrees (a steeper face reads as a miss; the step review's M1 had a
  steep face passed over in `c1526f988`, never run, and reverted after the final review: below). OBSERVED: view 8's blue share
  Snowfield 26 to 37 %, the Road 27 to 48 % (`v8-shares.tsv`), the cliffs mostly blue, gentle rock slopes still striped; the character's legs stay
  green (kept: ground fog covers legs; the coordinator asked them out, said to it). The film (`tranche-5/mz1/film-matiere-forte-*`,
  `film-forte-check.jpg`): even strong, the matter shows a little more of the far trees and no visible heterogeneity or ground
  layer (my reading of the film, for Thomas to judge).
- Thomas's decision (2026-11-30 11:29, cmsg_01WS3kM3ZoUH1zM6HanT1et68k8qb972X82XjBUAh17W7c), on my recommendation to stop the matter
  and go on to 5d, the traced shafts, then 5c: « Oui on fait ça ». The matter stays behind its test flags; the default unchanged.
- The step review of `773973a35..197c12a3d`: no High; M1 the floor rule rejected the closest hit after the trace, hiding the floor
  under a steep bulge: answered by passing a steep candidate over in the loop (`c1526f988`), reverted after the final review (its M1); M2 the percentages were log2 x 100: converted (2^x - 1);
  M3 the shares had no script: `v8_shares.py` and `v8-shares.tsv` (dominant channel), the wording softened; M4 DESIGN and the
  shader's comments on slopes: rewritten; L1 the dry run shows the keys, L2 a film part checks `keys.mp4`; L3 the pair's build
  named; L4 STATE at the checkpoint; L5 the Irithyll means in the TSV.
Sheets (overviews and full-resolution crops of at most 1912 px, the coordinator's rule) in `tranche-5/mz1/`, sent to the
coordinator first.
- The final review of `main...claude/clever-elgamal-45512a` (11:50): no High. M1 the pass-over (`c1526f988`) never ran
  (`build-5m13` stopped at 497/500 without its DLL) and takes buried or downward-facing triangles for a floor: the shader back to
  `197c12a3d`'s rule, the one `i144-st1` ran (a steep closest hit a miss), its comments and DESIGN-MATTER with it. M2 the size
  target changed without a decision: D-0322 (Thomas's words, its IN-FORCE line, WORKFLOW citing it). M3 the Irithyll holds:
  corrected above, the phase INFERRED with its frame counts. M4 DESIGN-MATTER's bands' cause INFERRED, the rule that ran named,
  lines 52 and 60 rewritten. L1 the stale sentences (2892, 2951, the strong trial's) rewritten; L2 « Evidence » and « Uncertainty »
  entries; L3 the floors' blue streaks recorded open (« Uncertainty »); L4 `RT_FOG_GROUND_FLOOR` lives in the HLSL alone, with no
  CPU mirror and no journal field: recorded, not built (the matter stopped); L5 the steep test's order, its cost and the third copy
  of the position load: moot with the pass-over gone, the cost unmeasured; L6 the runner fails on a `Pilot-Game.ps1:` error line and
  checks `keys.mp4` after the clean summary; L7 and L8 a complete build and STATE at the checkpoint; L9 keeping the stopped matter's
  code behind its flags is my sentence, not Thomas's: his choice (keep or remove) is open.
- The integrity review (11:40): no High or Medium. 1 WORKFLOW's target credited (D-0322); 5a the default's same sign at all three
  zones and the yardstick that is not a run noise: said above; 5b the grey's pixel range: measured by a script, said above.
- After the reviews: `native/` differs from `197c12a3d` (the code the step review read and `i144-st1` ran on `build-5m12`) by
  comment lines alone (`git diff 197c12a3d 77de3f675 -- native/`), so no further step review; the merged tree's complete build
  `build-5m14` (12:00, EXIT 0, its unit tests passed).
Merged into `main` `3bd149fa7` (2026-11-30 12:10); the launcher rebuilt (187 PASS); the start check passed (12:25, restored); the rotation
3.7 GB (`Clear-DiskCache -Apply`, 4 build folders, 288 raw frames).
