# I-0149 result, part: T7, the medium on the paths

One part of [I-0149's RESULT](RESULT.md) (D-0343): T7's code as it is written, its step reviews and its slots. The design is
[DESIGN-T7](DESIGN-T7.md); its scope reading (« each leg ») is the coordinator's choice on Thomas's delegation for the night of
2026-12-07, not his word, behind the flags.

## T7a step 1, the CPU mirror (2026-12-07, lane B, branch `claude/b-i149-t7`, from `claude/b-i149-next5`)

`native/renderer/rt_path_medium.h`: the arithmetic the shader's `FogLeg` will do, pure and tested in `rt_scene_test.cpp`'s
`PathMedium()`: the gate value (`kRtFogPathMedium` = `fog_dims.w`'s value 1, checked free against every other value), the taps,
the sun's visibility with the fog's phase divided out and turned toward the leg (`RtPathMediumPhase`, the shader's `FogPhase`
with its base floor), DS3's weights along the leg, the means and the matter as a normalised convolution (a count-0 cell holds 0,
so a tap's trilinear light is already its validity times its valid cells' light: `sum w J / sum c w`), and the output in
`FogEval`'s order. Nothing in the game reads it yet: it changes no picture, default or flagged. Lane A writes the fog side's
textures and constants row (D-0332) before `FogLeg` is plumbed.

Builds (unit tests only, no game, `-Jobs 4` in the coordinator's slots, logs in `evidence/I-0149/artifacts/`): `build-t7a1`
(`f810592ee`) EXIT 0; `build-t7a2` (`bf96881ef`) one unit test failed: V not finite at g 1, c 1 (`RtFogPhase` gives 0 / 0 there
and `std::max` kept the NaN), fixed in `e1ec708f9`; `build-t7a3` (`e1ec708f9`) and `build-t7a4` (`30dfae9e9`) EXIT 0.

### T7a step 1's step review (a fresh Opus, 2026-12-07, `44efdf79c..f810592ee`, native/): 1 high, 2 medium, 6 low

- H1: the banks' up factor dimmed the local lights with the ambient: `A` and `Loc` kept apart, the textures' layout changed
  in DESIGN-T7 §6 and lane A asked (it agreed: three textures, the validity in the local light's alpha). Fixed in `bf96881ef`.
- M1, M2: `FogFinite`'s rule on every light and extinction; the means and the matter tested against hand-computed weights
  with distinct lights, a mixed tap and a NaN tap. Fixed in `bf96881ef`.
- Lows: the phase at least 1e-6, the direction normalised, the lists' shortest length, comments narrowed. Fixed in `bf96881ef`.

### The re-review (a fresh Opus, 2026-12-07, `f810592ee..bf96881ef`): 1 high, 1 medium, 5 low

- H1: V's phase guard against a phase not finite (`build-t7a2`'s failure), already fixed in `e1ec708f9`.
- M1: a fractional validity (the local light's alpha read trilinearly at a hidden cell's border) must weigh, not gate. Answered
  in `30dfae9e9` by weighing the means and the matter by it; the third review found that weighing doubled (below).
- Lows: the matter's extinction in double, a leg of no length without matter, every channel checked with colours not grey, the
  weights' comments (the leg from t 0, the authored law only), DESIGN-T7's superseded R8 lines marked. Fixed in `30dfae9e9`.

### The third review (a fresh Opus, 2026-12-07, `bf96881ef..30dfae9e9`): 0 high, 2 medium, 5 low

- M1: the validity weighed twice: the trilinear light is already `c` times the valid cells' light (count-0 cells hold 0), so
  `sum c w J / sum c w` darkens a hidden cell's border by `c`. Now a normalised convolution, `sum w J / sum c w`, in the means
  and the matter; DESIGN-T7 §3 steps 4 and 5 rewritten. Fixed in `d0787b8c9`.
- M2: `RtFogPhase` (rt_fog.h) has no base guard where the shader's `FogPhase` has one: `RtPathMediumPhase` mirrors the shader;
  the matter's forward light goes through `RtPathMediumLight`. Lane A told of `RtFogPhase`'s gap (its file). Fixed in `d0787b8c9`.
- Lows: tests for a lone half-valid tap (its light back), distinct d and h weights, a validity NaN or above 1, the matter's
  denominator `c w'`, `dt` negative, NaN or infinite, and the light at g 1, c 1. Fixed in `d0787b8c9`.

`build-t7a5` (`d0787b8c9`) EXIT 0, 186 PASS.

### The fourth review (a fresh Opus, 2026-12-07, `30dfae9e9..d0787b8c9`): 0 high, 1 medium, 4 low

- M1: the banks' sun term multiplied two trilinear reads (V and the matter's `e^(-tau_sun)`), not linear in the validity, so
  dividing by `c` did not give the valid cells' bank light back at a hidden cell's border. The matter texture now holds the banks'
  sun visibility `V e^(-tau_sun)` multiplied out, every texture written at count-0 cells each frame (light, local light and the
  banks' sun visibility 0, the extinctions kept, the up factor 1); `A up` at a border tap a named limit (DESIGN-T7 §6 point 1).
  Lane A agreed (05:41) and asked whether the light's alpha `V` stays: yes, the means and the dust's and mist's light read it.
- L1, L2: two test comments described the removed weights; DESIGN-T7 §3 step 4 now names the 1e-6 rule and the skipped taps.
- L3: every channel checked in the fractional case, channels 0 and 2 in the NaN and above-1 cases; a negative validity in the means and the matter; a positive
  sum below 1e-6; a lone half-valid bank tap gives its valid cell's light back.
- L4: count-0 cells written 0 each frame stated as lane A's requirement (§6 point 1).

### The fifth review (a fresh Opus, 2026-12-07, `d0787b8c9..af770731c`): 0 high, 1 medium, 5 low

- M1: in a counted cell where `FogBankCell` returns early (untraced, not outdoors, under a roof, no bank extinction, past
  `RT_FOG_BANK_REACH`) a literal split would write the banks' sun visibility and up factor 0, darkening every bank's edge by the
  bank's trilinear share. DESIGN-T7 §6 point 1 now requires both in every counted cell, whatever its own banks; lane A agreed (05:50).
- L1: `A up` is a product of two reads also inside the valid cells: the named limit widened, its border bound on the valid cells'
  mean `upbar`; the up factor at count-0 cells asked too, lane A declined (05:50: `A` is 0 there, it writes 1, the named limit). L2: lane A's agreement and what is still
  asked written apart. L3: §2 point 2 and §11's older sentences, and `w` in `e^(-w tau_sun)`, aligned. L4: RESULT's L3 line
  narrowed to what the tests check. L5: a matter tap with a positive `sum c w'` at most 1e-6 tested (all four outputs as no
  weight, its depth kept).

The CPU mirror's arithmetic held in both reviews; the fifth's fixes are DESIGN-T7 text and one test, recorded without a sixth
round (lane B's lesson: the last rounds find only text).

`build-t7a6` (`40a75453b`, `main` `310dff2c3` merged at `d7a9ff899`, the fifth review's test included) EXIT 0, 186 PASS.

## T7a step 2, FogLeg and its plumbing (2026-12-07, lane B, on lane A's `d3370859e`, then `5c79ed699`)

`rt_reflect.hlsl`'s `FogLeg` (inside `RT_PATH_ROWS` until T7d): the arithmetic of step 1's mirror on the integrator's specular legs
(`PathFollow`'s first reflected leg, the glass's), reading lane A's three volumes (`fog_solve_medium`) at this frame's cells, in place
of DS3's forward fog where the `fog_path` row and `kRtFogPathMedium` are set; `RtPathMediumRows` (`scene_pass_path.cpp`) sets them on a
frame `fog_solve_medium` wrote and not the composite's, under `rt-path-medium.flag`. Without the flag nothing changes in the picture: the
default programmes take `RtForwardFog` (a branch they hold and never take; its cost to them is block D's to measure, DESIGN-T7 §9).
`9b3f25c3f`, `da6579271`; `build-t7a7` (`9b3f25c3f`) dxc refused `out` (an HLSL keyword) as a name; `build-t7a8` (`da6579271`) EXIT 0,
186 PASS. Nothing run in the game yet.

### Its step review (a fresh Opus, 2026-12-07, `6b4ab0f82..9b3f25c3f`): 0 high, 1 medium, 6 low

- M1: `FogLeg` ran on every first reflected leg, a pixel whose specular weight `ws` is 0 included (the diffuse path under
  `rt-path-two`): now only where `any(ws > 0)`, and both call sites an `if` (a `?:` short-circuits only in HLSL 2021).
- L1: `RtPathFogApplyRows`' comment claimed the water's and crystal's copies had no medium bit while `fog_path` and the bit came from
  the integrator's constants: both now taken off at its top, on every frame.
- L2, L4: DESIGN-T7 §7: `FogLeg` inside `RT_PATH_ROWS` until T7d; the effect cards on a medium leg keep their DS3 fog (a named limit).
- L3: the default programmes hold `FogLeg`: DESIGN-T7 §9 and `Run-I149T7.ps1`'s block D (`-BaseBuild`, the build before `FogLeg`).
- L5: `native_rt_path_state`'s `medium_frames` and `medium_refused` (the row's buffer 1800 bytes, its worst case above 1400 with them).
- L6: `rt_path_medium.h`'s header (the flag exists).
Fixed in `62eedcb9f`; lane A's `5c79ed699` (a covered cell: its sun factor from its own ground ray, its up factor 1, DESIGN-T7 §6
point 1) merged at `dd0cf4b21`. The fixes' step review below.

### The fixes' step review (a fresh Opus, 2026-12-07, `da6579271..62eedcb9f`): 0 high, 0 medium, 6 low

- L1: block D told its builds apart by their paths (a trailing separator passed): now by the modules' hashes.
- L2: `medium_frames` counts the frames whose constants carried the rows, a frame `EncodePath` then misses included (`missed` too):
  the comments and DESIGN-T7 §7 say so (Run-I149T7 already requires `missed` unchanged).
- L3: both `if`s now `[branch]`, the branch the default programmes hold no longer left to the compiler.
- L4 to L6: DESIGN-T7 §7's cost « to be measured », its rows bullet rewritten from `RtPathMediumRows`, §9's line numbers replaced by
  the functions' names.
Fixed in the next commit (two attributes and text: no further review round; `build-t7a9` compiles it).

### Slot 1, block S (2026-12-07, 08:00 to 08:13 Paris, `build-t7a9` = `87f0e628d`): not run, a GPU hang without the medium

`build-t7a9` EXIT 0, 186 PASS. Block S stopped at its first arm: the integrator's plain arm (`pt`, no `rt-path-medium`) at `m30`
ended in a GPU hang (`DXGI_ERROR_DEVICE_HUNG`, DRED: a `DispatchRays`, op 34, unfinished in the frame's chunk, 31 of 640 ops done).
Isolated in the same slot, each one run at `m30`, 1920x1080 borderless, the same save (`AA199F1E985A…`) and GraphicsConfig as T6's
slot 2 (`evidence/I-0066/artifacts/`, `runs-t7.log`):

| run | build | flags | end |
|---|---|---|---|
| `i149-t7sr1-pt-m30-gi` | `build-t7a9` | pt | hang, 1888 frames |
| `i149-t7sbr1-pt-m30-gi` | `build-t7a9` | pt | hang, 3251 frames (372 integrator frames) |
| `i149-t7scr1-pt-m30-gi` | `build-t7a6` (no FogLeg, no fog side) | pt | hang, 1849 frames |
| `i149-t7sdr1-ptchain-m30-gi` | `build-t7a9` | pt without `rt-path` (the PT chain) | clean, 3290 frames |
| `i149-t7ser1-ptt6b7-m30-gi` | `build-t6b7` (T6's, clean at 01:02 the same night) | pt | hang, 2898 frames |
| `i149-t7sfr1-ptgbuf-m30-gi` | `build-t7a9` | pt + `gbuffer-pictures` (T6's flag set) | hang, 1910 frames |

Observation: the integrator hangs at `m30` on every build tried, T6's included, which ran clean there at 01:02; the chain without
it does not. Not FogLeg (`build-t7a6` and `build-t6b7` have none). Interpretation (not shown): a state of the PC or the driver since
01:28 (lane A's 40-minute measure in between; Windows booted 2026-12-04, no update since), or a hang T6's runs did not reach. Next:
one `pt` run of `build-t6b7` after a pause; if it hangs again, an RCA (the integrator's, lane B). `Run-I149T7.ps1` now fails an arm
whose run crashed (its rows had passed for `i149-t7sbr1`).

### The hang's RCA, read only (2026-12-07, from 09:09 Paris)

Control run after lane A's slot (no hang in its 39 launches, no `rt-path`): `i149-t7sgr1-ptt6b7-m30-gi` (`build-t6b7`, pt, 09:07)
hangs at 1857 frames, the sixth hang in six integrator runs today (`sr1`, `sbr1`, `scr1`, `ser1`, `sfr1`, `sgr1`). Observations:
- `build-t6b7`'s run at 01:04 (`i149-t6sbr1-pt-m30-gi`) had the integrator on for 2174 frames, no fault. Its baseline and the 09:07 run's
  are the same but for `gbuffer-pictures` (tried at 08:11, hang): the save, GraphicsConfig and the game folder's hashes identical.
- The Windows System log since 2026-12-06 12:00: `nvlddmkm` 153 (the TDRs) only during lane B's runs (08:05 to 09:09), nothing
  earlier; no driver or KB since 2026-12-04 (the boot); the GPU at rest normal (P0, 42 °C, no throttling but idle).
- Every hang: DRED's first unfinished operation a `DispatchRays` (op 34) early in a frame chunk; the PT chain without the integrator
  (`i149-t7sdr1-ptchain-m30-gi`) clean.
Interpretation (not shown): the same binary and inputs clean at 01:04 and hanging since 08:00 point at the PC's or the driver's state,
not the code; a pathological traversal (an animated BLAS with a NaN, cloth or skin) would also fit a hang the integrator's extra rays
reach first. Next: the restart Thomas is asked for (the coordinator's), then one `pt` run of `build-t6b7`: clean, the state; a hang,
the integrator's code with the flags that cut its parts (the code read before any run). The driver, its cache and Windows are Thomas's.

Found from the journals (09:15): at 01:04 `native_rt_path_state` had path_ser's state object made in 366 ms and 2165 SER dispatches;
today it is not made (`ser_make_ms` -1) after 372 integrator frames (`i149-t7sbr1`), the frames drawn by the pixel shader's paths (its
fallback) until the hang on a `DispatchRays`. Test: `i149-t7shr1-ptnoser-m30-gi` (`build-t7a9`, pt + `no-rt-ser`, 09:11) clean, 3588
frames, 1572 integrator frames. Observation: SER's path (`path_ser`) hangs the GPU today, the integrator without it does not.
Interpretation (not shown): the driver's state for path_ser (its compile or its cache), the same binary clean at 01:04; the restart or
the cache are Thomas's, then one SER control run. Meanwhile (the coordinator's agreement, 09:13): block S WITHOUT SER (`-NoSer`, every
arm `no-rt-ser`; the picture the same by design, not shown by a comparison; block S measures nothing); the cost blocks wait for SER back.

### Slot 2, block S WITHOUT SER (2026-12-07, 09:14 to 09:21 Paris, `build-t7a9`, `-NoSer -Tag n`)

Four runs clean (`i149-t7snr1-{pt,ptmed}-{m30,m40}-gi`), no D3D12 debug-layer error; `ptmed`: `medium_frames` = the integrator's frames
(1571 at `m30`, 1669 at `m40`), `fog_solve_medium` as many (`path_frames`), none refused; `pt`: both 0. The pictures (the display
readbacks, frames 1800 to 3000; scratch crops in `evidence/I-0149/artifacts/t7/`), against `i149-t7shr1-ptnoser-m30-gi` as a second
`pt` (the noise floor):
- whole frame, mean |Δ| (of 255): `pt`/`ptmed` 2.26 and 2.49 (m30, frames 2400, 3000), 0.85 and 0.74 (m40); `pt`/`pt` 2.29 and 3.40 (m30);
- regions (the puddle, the floor, the tower, the distant band; mean signed Δ over five frames): within the `pt`/`pt` spread, no sign;
- bright blots in `ptmed` alone at m30: on 20-pixel blocks, `ptmed` rises above both `pt` runs by 76.3, 21.7, 103.8, 41.8 and 34.6 at
  frames 1800 to 3000, four of five stills above `pt`'s ceiling (neither `pt` run ever more than 24 above the other two, ten stills;
  the integrity review's count). They sit in the sky and over a dome, where the witness shows no fogged leg, so `FogLeg` is an unlikely
  source; their cause is unknown (what `rt-path-medium.flag` turns on besides the legs, `fog_solve_medium` among it, is not excluded).
Observation: at these two views T7a changes nothing visible on the surfaces; the blots above are open. Interpretation: the reflected legs are short there, where the medium and
DS3's fog agree; nothing yet shows that `FogLeg` changes a picture (the counters show the rows and volumes set, not the output).
Next (lane B): a positive witness, `rt-path-medium-witness.flag` (a test tool: each fogged leg's |FogLeg - RtForwardFog| x 8 in false
colour), then witness views with long legs in thick fog (the Road of Sacrifices', Farron's banks, lane A's saves); still without SER
until the driver's state is Thomas's to clear.

### T7a's positive witness (2026-12-07, lane B, `18b329116`, its reviews' fixes to `814c5102b`): written, not yet run

`rt-path-medium-witness.flag` (a bounded run's test tool, only with `rt-path-medium.flag` accepted and `rt-gi-mean.flag` on, without
`rt-effects-witness.flag`; refused with a row otherwise):
`kRtPathMediumWitness` (4096) joins the integrator's flags at the start, after `native_rt_path`'s row (the state rows carry it). On a
frame `FogLeg` runs (`PathMediumWitnessOn`), `PathPixel` drops the pixel's direct light and `PathFollow` its diffuse share; each leg
`FogLeg` fogs adds `PathMediumWitness(FogLeg, RtForwardFog)` to the specular, not weighted by `ws` (the leg's own difference): red the
luma of FogLeg minus the forward leg x 8 where it rises, blue its drop x 8, green the forward leg's luma / 4 (a leg `FogLeg` ran on and
left unchanged: dim green; a leg it did not run on: black); a non-finite leg (1e6, 0, 1e6); the glass's reflected leg the same. Read in
the bias check's sums (before RR and the composite), so over a pixel's frames (red − blue) / (32 green) is the mean signed change
relative to DS3's leg (FogLeg's per-leg draw noise averaging down) and (red + blue) / (32 green) the mean absolute one (that noise in
it); on a frame the medium is refused the sums take nothing, a restart asked for that frame kept (PathStore, GiMeanSkip); on screen the
witness is clamped to 1024. `Read-I149T7Witness.py` prints both, the rising, falling and unchanged shares, the shares of |net| above
1, 5 and 25 %, the forward-lit pixels' net change together (the black forward legs' sums apart) and a map; it refuses a file whose size
is not the extent's. `Run-I149T7.ps1`:
the arm `ptwit`, the blocks W (`ptwit` at `m30`, `road`, `farron`) and T (`pt`, `ptmed` at `road`, `farron`), the Road's and Farron's
saves by Run-R7aGi's `-ExtraSaves` (Run-I144Fog's hashes); its dry run plans the seven runs.

#### Its step review (a fresh Opus, 2026-12-07, `41d400b3b..18b329116`): 1 high, 2 medium, 3 low

- H1: the witness is not alone on screen: `path_compose` adds the integrator's targets over DS3's deferred light, the sun pass's fill
  (unmarked pixels), the fills pass; then `fog_apply` fogs the eye's leg, the water's and crystal's layers keep their light, and the
  exposure rescales: in thick fog the colours cannot be read. Fixed: the reading is the integrator's own target before RR and the
  composite: `ptwit` runs with `rt-gi-mean`, whose sums (`world-<frame>-gi-mean.rgba32f`, PathStore's GiMean) then hold the witness
  alone; `Read-I149T7Witness.py` turns them into the fogged pixels' share, the relative change's percentiles (red plus blue over 32
  times green), the brighter share and a map; the runner fails the arm without the file; the comments name the screen's mix.
- M1: the glass's texel is weighted by DS3's glass programme (about F0) and composed over what is behind: a named limit (on screen
  alone, not in the sums).
- M2: RR averages the per-leg witness with pixels that draw nothing: the sums are taken before RR (H1's fix).
- L1: a non-finite leg drew black: now magenta (1, 0, 1), red and blue together, never both otherwise.
- L2: refused beside `rt-effects-witness.flag` (both draw over the specular legs); with `rt-gi-mean` it is the reading (H1).
- L3: PathFollow's comment: under one path a diffuse draw has ws > 0 and is fogged; only `rt-path-two`'s diffuse path has ws 0.
Fixed in `7ef353bb0`; its step review below.

#### The fixes' step review (a fresh Opus, 2026-12-07, `26c55606c..7ef353bb0`): 0 high, 3 medium, 6 low

- M1: a frame where the medium is refused (no `fog_path` volume that frame) would add the integrator's whole light into the witness's
  sums, with no restart. Fixed: `PathStore` skips `GiMean` on such a frame under the witness; the runner fails `ptwit` unless the last
  state row has `medium_refused` 0 and `medium_frames` equal to `frames`.
- M2: red plus blue summed each leg's |difference|, so FogLeg's own draw noise read as change. Fixed: the witness's red and blue are
  the signed luma difference's two halves, so red − blue sums to the mean signed change; the reader prints that net change beside the
  gross one, named as holding the noise.
- M3: magenta did not survive the sums (one non-finite frame among finite ones hidden; a black forward leg with both signs read as
  magenta). Fixed: a non-finite leg writes (1e6, 0, 1e6); the reader counts pixels with red and blue at 1e6 or above apart and leaves
  them out.
- L1: PathFollow's comment names a pixel off the stencil bit 0x08 and a transmission draw (ws 0) beside `rt-path-two`'s diffuse path.
  L2: the reader checks the file's size against w·h·16. L3: the map's legend names black as no fogged leg or too few frames, yellow a
  fogged pixel with a black forward leg. L4: the runner requires `native_rt_gi_mean_state`'s frames to grow between its last two rows.
  L5: refused without `rt-gi-mean.flag`. L6: scene_pass_path.cpp's comment names the baked ambient's witness apart from this one; the
  glass's texel « weighted by its `spec` », not « about F0 ».
Fixed in `814c5102b` (the reader tried on a made-up file: net +0.1 and −0.3, the sentinel, a black forward leg and a short pixel each
counted as written; a wrong size refused); its step review below.

#### The third step review (a fresh Opus, 2026-12-07, `7ef353bb0..814c5102b`): 0 high, 1 medium, 7 low

- M1: skipping GiMean on a refused frame also skipped the sums' restart the CPU had asked for that frame (a teleport landing on it):
  the next frames, the camera unchanged, would add onto the last view's sums with a normal-looking count. Fixed: `GiMeanSkip` empties
  the sums on such a frame when its restart bit is set (no frame counted).
- L1: the 1e6 sentinel reached the half-float specular target the composite adds: clamped to 65504 there under the witness, the sums
  taking it whole. L2: the runner now also requires no restart of any reason (made, camera, gap, estimator) between the last two
  `native_rt_gi_mean_state` rows. L3: the reader prints the rising, falling and unchanged shares. L4: its net figure is named the
  forward-lit pixels' together, the black forward legs' red and blue sums printed apart. L5: the map's ramp starts at 64 above 1 %,
  over the grey of a change under 1 %. L6: a leftover comment fragment removed. L7: a finite difference whose luma x 8 overflows gives
  the sentinel, not black.
Fixed in `40f894132` (built as `build-t7b2`); its step review below.

#### The fourth step review (a fresh Opus, 2026-12-07, `814c5102b..40f894132`): 0 high, 2 medium, 3 low

- M1: 65504 still overflowed the screen chain (path_compose adds `ts` into an R11G11B10 target, largest 65024 and 64512, then the
  composite and the exposure): the witness's screen value clamped to 1024 (the sums unclamped).
- M2: the restart check read the last two `native_rt_gi_mean_state` rows, which go on long after the last picture: it watched other
  frames than the file's, and could fail a good run on a late drift. Replaced: the runner reads the last sums file itself (by its
  frame number) and requires its frames' median over a sparse sample (about 4000 pixels) to be 300 or more, one picture step without
  a restart (tried on `i148-s1-m40-dlaamean`'s world-3600: 1797); its line in the runs' log.
- L1: the map's ramp starts at 128, the grey of a change under 1 % at 64. L2: the description above rewritten. L3 (missing fields
  passing the row check) gone with M2's change.
Fixed in the next commit (built as `build-t7b3`); the reviews stop here at the Lows, the runs reading what is left.

### The SER control after Windows' restart (2026-12-07, 09:43 to 09:44 Paris, `build-t7a9`, `i149-t7sserr1-pt-m30-gi`)

The restart (announced 09:30, done by 09:37, the coordinator's word) did not clear path_ser's hang: `pt` with SER at `m30` ended in `DXGI_ERROR_DEVICE_HUNG` after 1878 frames,
DRED's first unfinished operation again op 34, a `DispatchRays`, in the frame's chunk (31 of 644 ops done); the save restored. Unlike
the hangs before the restart, path_ser's state object was made this time (`ser_make_ms` 389.1, as at 01:04), and the integrator hung
after 349 of its frames. Observation: SER's integrator hangs on a fresh Windows session too; the state object's failure before the
restart was not the cause. Interpretation (not shown): the path_ser dispatch itself, on this driver, at this view (a traversal SER
reorders, or a shader the driver compiles differently since the night); the NVIDIA shader cache is Thomas's to clear. Next: an RCA of
path_ser (lane B: the code read first, then short runs without measure), every T7 run `-NoSer` meanwhile; G and D wait.

### path_ser's hang: what changed since the night, and a driver-cache test (2026-12-07, from 10:00 Paris, read only, then `fc957984c`)

Observation: between 01:28 (the last clean SER run) and 08:00 (the first hang) the System log holds only Store app updates (05:55: Xbox
TCUI, Xbox Identity Provider, a failed Codex update) and the hangs' `nvlddmkm` 153 rows; no Windows update (the last KB 2026-12-04),
no driver install (32.0.16.1714). The whole set of Windows logs (read again 12:45 at Thomas's request: Application, WER, WerKernel,
Kernel-PnP, AppX, Store, Defender, TaskScheduler) adds nothing on the GPU: no reboot since 2026-12-04, no new service, no GPU timeout
between 2026-12-04 05:35 and 08:01 (WER's `LiveKernelEvent 141` rows at 01:56, 05:46 and 05:55 re-send that 12-04 dump; the new dumps
start at 08:01, one a hung run); the rest the night's usual rows (Game Bar capture's DCOM time-outs at the same rate before 01:28, the
Gaming Services folder's failed clean-up, the GamingApp's trust checks, an audio endpoint's removals). The module's own folder (`AppData/Local/DS3-DX12`) unchanged since 2026-11-27; its pipeline list
(`native-pipelines.v3.psc`) holds descriptions, no compiled code. Left: the driver's own compiled-shader caches. The NVIDIA cache
(`%LOCALAPPDATA%/NVIDIA/DXCache`, 14 GB) is Thomas's to clear (asked in the thread at 09:59). Meanwhile a test without touching it:
`no-driver-shader-cache.flag` (a test tool) calls `ID3D12Device9::ShaderCacheControl(IMPLICIT_DRIVER_MANAGED | IMPLICIT_D3D_CACHE_FOR_DRIVER,
DISABLE)` right after the device is made, before any programme or pipeline (Windows' developer mode, on since 2026-11-01, no setting
changed; nothing cleared); its row `native_test_flag` gives `on` and the HRESULT. `Run-I149T7.ps1`'s block C: `ptnc` (SER on, the flag)
at `m30`, refused with `-NoSer`. Limits (its step review's L2): `on` says the runtime took the call, not that the driver bypassed its
cache (the driver-managed kind is a hint); a hang with `on` true does not clear the cache; a clean run with it compiles every pipeline
cold, so its start differs too.

#### Its step review (a fresh Opus, 2026-12-07, `9936a5c11..fc957984c`): 0 high, 2 medium, 2 low

- M1: the crash check came before the flag row's: a hang with the call refused would read as a hang with the cache off. Fixed: for
  `ptnc` the row is read first (a refused call fails the arm as « tells nothing »), and a crash's line carries the row.
- M2: nothing checked that SER ran: path_ser refused or late, the integrator draws the pixel shader's paths and a clean run would
  only be `-NoSer`'s. Fixed: `ptnc` requires `ser_refused` empty and `native_rt_path_state`'s `dispatches` (path_ser's) growing.
- L1: the flag is honoured outside a bounded run: a named limit (a test flag only the runners place, Run-StartupTrace removing it as
  stale). L2: the limits above.
Fixed in the runner (the next commit); the native code is `build-t7b4`'s.

#### Block C (2026-12-07, 10:41 to 10:42 Paris, `build-t7b4` = `fc957984c`, `i149-t7cr1-ptnc-m30-gi`): a hang with the driver cache off

The flag's row `on` true, HRESULT 0; the driver took it: path_ser's state object made in 19 768 ms (`ser_make_ms`; 389 ms with the
cache, 09:43), so it compiled cold. Still `gpu_hang` after 341 integrator frames (339 SER dispatches); the save restored. Observation:
the hang does not need the driver's cached code. The cache lead is refuted; Thomas told (10:43) that his cache need not be cleared.

#### The night's runs against the morning's (read from the run folders' baseline.json, startup and controller rows)

Every clean SER run of the night (28 runs, 18:39 to 01:28, T6's `6C3F8710` and `AA66DCC7` modules) ran with `gbuffer-pictures`
(T6's runners): 24 integrator runs, 1545 to 2877 integrator frames each, and 4 chain runs without the integrator (`i149-t6sr1-chain-*`,
`i149-t6sbr1-chain-*`, no path_ser). Every SER run since 08:00 (T7's runner) ran without it, but `t7sfr1-ptgbuf` (T7a's
`147371D8` with it, 08:12), and hung. T6's own module `AA66DCC7` hung twice this morning (08:10, 09:09) with the night's flags less
`gbuffer-pictures`: the only baseline field that differs from its clean night run `t6sbr1-pt-m30` (same module, save, graphics
levels, debug layer). Each hang comes after the integrator's state row at 340 to 375 frames and before the next (corrected below: not a fixed count). Interpretation (not shown): no machine change is
needed to explain the morning; either the frame's timing or content with `gbuffer-pictures` hides a race or a traversal fault that
appears near the same point of every run, and T7a's module hangs with it too. The decisive run: T6's module with the night's exact
flags, SER, `m30` (block H).

#### Block H (2026-12-07, 10:47 to 10:49 Paris, `-BaseBuild build-t6b7` = `AA66DCC7`, `i149-t7hr1-ptbaseg-m30-gi`): the night's run hangs today

T6's module with the clean night run's exact flags (`gbuffer-pictures` included), save and graphics levels: `gpu_hang` at world frame
1858 (« native completion timeout », the device not removed: S_OK), before its first integrator state row; the save restored.
Observation: the same module, flags, save, game files (the baseline's installed hashes equal) and driver (617.14) ran clean in the
night (T6's two modules, this one among them: 24 clean integrator runs and 4 chain runs without path_ser) and hang today. The interpretation above (the flags) is refuted: something outside the repository changed between 01:28
and 08:00 (INFERRED: the repository's side identical by the baselines; the PC's readings in this part, the System log, nvidia-smi,
`HwSchMode`, `nvdrsdb0.bin`'s time, the overlays, the NVIDIA App log, were taken live and not kept as evidence). Checked, unchanged or innocent: Windows (no update since 2026-12-04), the driver, the driver cache (block C), the GPU's
clocks and temperature (2655 MHz, 42 °C, no slowdown reason, read with nvidia-smi after the run), VRAM (1 GB used at rest), the NGX
models (last 2026-11-11), the module's folder. Changed in that window: the Store's Xbox components (05:55: TCUI, Identity Provider);
the driver's profile database `nvdrsdb0.bin` was last written at 09:35 (the restart; what it held before is unknown); Game Bar,
Edge Game Assist and two NVIDIA overlay processes run on the GPU now (the night's list unknown). The dump of the hang lists Steam's
overlay (`gameoverlayrenderer64.dll`) and NVIDIA's capture (`nvspcap64.dll`) in the game, as every run. Not shown which matters;
path_ser's RCA continues (lane B), every run `-NoSer` meanwhile. Thomas told (10:43) that his shader cache need not be cleared.

### path_ser's RCA, continued (2026-12-07, from 11:00 Paris, read only, then `be9390877`)

- A correction: « each hang comes 340 to 375 integrator frames after the integrator starts » (above) read `native_rt_path_state`'s
  last row, written every 600 calls; the hang falls after it, before the next (call 1200): between about 349 and 950 integrator
  frames, not at a fixed count. The night's clean runs reached 2174.
- DRED's op 34 is `D3D12_AUTO_BREADCRUMB_OP_DISPATCHRAYS` (the Agility 1.620 header). The module has two `DispatchRays`: SER's
  `trace_hit_ser` and `gi_temporal_ser` (`native_rt_ser`'s `dispatches`, 0 in every run of the night and the morning: unused under
  `rt-path`) and `path_ser`. In `i149-t7sbr1` path_ser was not yet made at the last row; the hang came after it, so path_ser was
  presumably made and dispatched in between (not shown).
- Outside the repository (observed, none shown to matter): the NVIDIA App's backend fetched its feature list and recommendations at
  01:30 to 01:35 (just after the last clean run, 01:28; Dark Souls III absent from the list), its log before the 09:34 restart is gone;
  the TDR delay is Windows' default (no `TdrDelay`), hardware scheduling on (`HwSchMode` 2); at rest the GPU sat at P0, 2655 MHz, 49 W.
- The test that splits the driver's reordering from the dispatch: `rt-ser-no-reorder.flag` (a test tool, `be9390877`): path_ser's
  state object made from a library built without `MaybeReorderThread` (`RT_SER_REORDER` 0, `rt_path_ser_noreorder`), dispatched as
  SER's; its row `native_test_flag`. `Run-I149T7.ps1`'s block R (`ptnr` at `m30`, SER on). A clean run: the reorder is needed for the
  hang (the driver's SER path); a hang: the dispatch or the path's code, whatever the order.

#### Its step review (a fresh Opus, 2026-12-07, `303ba0315..be9390877`): 0 high, 0 medium, 6 low

- L1: the flag is honoured outside a bounded run (not gated on `WitnessToolsAllowed()`): left as its neighbours `no-rt-ser.flag` and
  `no-driver-shader-cache.flag` are (Run-StartupTrace removes it as stale), a named limit.
- L2: the row said `on` whatever SER's state: it now carries `rt_ser`; that path_ser was made from the no-reorder bytes rests on the
  code's order (the flag set before `rt_path`), the runner requiring path_ser's dispatches.
- L3: a comment of `m37glass` moved by the edit: put back. L4: the teleport holds the body, not the camera: `roadtp` still drifted
  (below), the comment says so. L5: the library ships in every module: a test tool to remove at I-0149's close (rt_scene.h says so).
- L6: rt_scene.h's comment names the real order (before `rt_path`, so before MakePath); Run-I149T7's header names the teleported views.
Fixed in the next commit (two comments, a row's field and the runner's header; built at the merge's build).

#### Block R and its controls (2026-12-07, 11:16 to 11:22 Paris, `build-t7r1` = `be9390877`, `m30`, SER on, the D3D12 debug layer)

| run | path_ser | end | path_ser made (ms) | integrator frames | SER dispatches |
|---|---|---|---|---|---|
| `i149-t7rr1-ptnr-m30-gi` | without the reorder | clean | 13 454 (cold) | 945 | 944 |
| `i149-t7sxr1-pt-m30-gi` | with it (today's) | `DXGI_ERROR_DEVICE_HUNG`, DRED op 34 (`DispatchRays`), 2572 world frames | not made at the last row (375 frames) | 375+ | 0 at the last row |
| `i149-t7rxr1-ptnr-m30-gi` | without the reorder | clean | 15 466 (cold) | 1570 | 1009 |

Observation: on the same build, the same hour and the same view, path_ser hangs the GPU with `MaybeReorderThread` and runs clean
twice without it: rr1's 945 integrator frames (944 path_ser dispatches) inside the morning's hangs' window (349 to 950), rxr1's 1570
frames past it but only 1009 path_ser dispatches, about 60 past the window's end (its first ~560 frames drawn by the pixel shader's
paths while path_ser compiled). Both controls compiled path_ser cold (13.5 and 15.5 s) against the hanging runs' warm 389 ms: a
confound not separated. The default PT chain's SER (`trace_hit_ser`, `gi_temporal_ser`,
with the reorder, under `rt-path`'s absence) ran clean today (`i149-t7sdr1-ptchain-m30-gi`: 3148 SER dispatches). Interpretation (not
shown): a trigger that appeared without a repository change; a latent defect of path_ser's that the reorder exposes is not ruled out
(Thomas, 11:47: « peut être vérifier le code ? Une RCA Fable 5.2 est autorisée »: its RCA below found none, with five leads to test).
A lead seen in NVIDIA's developer forum (an OptiX 9.1 report of SER crashing with Windows' hardware-accelerated GPU scheduling on,
which is on here, `HwSchMode` 2): not shown to apply, and the setting is Thomas's. Only `rt-path` (a test flag) is touched; the game's
defaults are not. Thomas, asked whether he changed anything on the PC between 01:30 and 08:00 (the NVIDIA App, Game Bar, the screens,
HDR): « Non j'ai rien touché » (2026-12-07 11:45).

#### A Fable 5.2 RCA of our code (2026-12-07, from 11:50 Paris, read only, on Thomas's go at 11:47)

Its finding: no breach of SER's rules and no defect that would hang only with the reorder. The reorder is one line
(`rt_reflect.hlsl` `TraceSurface`, after the query's committed values are copied) for all three ray generation libraries; the state
objects have the same shape (shader config {4,8}, recursion 1, one raygen record, no hit or miss tables). Checked sound: raygen only;
the hint (`slot&0x7FFF` or `0x8000`, 16 bits); no wave, quad or derivative operation in path_ser's code; no UAV written before a reorder
and read after it by the same thread; the statics rewritten after it; every loop bounded; the barrier after `path_mask`. What differs:
path_ser reaches the line from seven inlined sites (up to 1 + 2 x `last` reorders a path), one of them `PathFarProbe`'s
`FORCE_NON_OPAQUE` query, reached only by threads on translucent surfaces inside the vertex loop, which the clean default chain lacks.
Its candidates, cheapest test first (all INFERRED, none shown): (1) DXC's -O3 moving a `RayQuery_Committed*` read below the reorder
(`dxc -dumpbin` of the library, no run); (2) where the hang falls (the dispatch count and DRED's page-fault output in the device-removed
handler: a fault means an out-of-bounds access, none a timeout); (3) the reorder at the probe site (a library skipping it when `only`
is set); (4) the number of reorder points and the state live across them (bisect: the first vertex only, then the later ones, then the
probes; a constant hint `MaybeReorderThread(0,1)`); (5) unguarded data shared by both builds (a skinned hit's position unchecked for
finite, `LightCell`'s `count` unclamped, `table[contribution+geometry]` without `geometry<row.count`): count them in the `-NoSer` build.
Its reading of the step change: T6's module ran clean in the night and hangs today, so a defect of ours could only be an accomplice of
something that changed outside the repository; and two clean runs without the reorder are thin (by chance a few percent of the time
if the hang were a constant-rate event): one or two more past 2000 dispatches first.

### Block W, the witness's views (2026-12-07, `build-t7b4`, `-NoSer`; `i149-t7wnr1-ptwit-*`, `i149-t7wn2r1-ptwit-farron`)

- `m30` (10:43 to 10:45): the runner's checks pass (the medium on all 1564 frames, none refused; the last sums `world-4200`, frames
  median 1402). `Read-I149T7Witness.py`: a fogged leg at 72.1 % of the pixels; |net| p50 5.3 %, p90 30 %, p99 90 %; rising at 87 %
  of them; |net| above 1 % at 85.8 %, above 5 % at 51.6 %, above 25 % at 12.9 %; the forward-lit pixels together +6.2 %; gross about
  equal to net (p50 5.5 %): a change, not draw noise. The map (`artifacts/t7w-m30-map.png`): the near ground, walls, tree and
  character red (FogLeg brighter than DS3's leg), the far castles blue (darker), the middle distance grey (under 1 %), the sky black
  (no leg). Observation: FogLeg changes the specular legs at m30, brighter on short legs, darker on the farthest.
- `road` (10:45 to 10:47): refused by the runner: the sums restarted on every frame (`native_rt_gi_mean_state` camera 1589 of 1589
  frames; the last file's median 1 frame): the save's camera turns by itself (its three shots drift right, no look asked). The slot
  stopped there (the runner throws at an arm's failure). A still view of the Road needs a teleport frame with a fixed camera, or another
  save; T's pictures there would not align either.
- `farron` (10:51 to 10:52): passes (1583 frames, none refused; median 1381 frames). A fogged leg at 99.5 %; |net| p50 0.0, p90
  0.6 %, p99 19.5 %; above 1 % at 7.9 %; together −0.2 %. The view is inside a ruin: indoors the medium leaves the legs as DS3's
  (grey), the thick fog seen through the arch on the left shows the changes (red on the ground, blue on the far arches). Observation:
  in this view FogLeg departs from DS3's leg only where the legs cross the outdoor fog.
- Block T (the screen pictures, `pt` against `ptmed`, at Road and Farron) not run: the Road's camera drifts, and Farron's view is mostly
  indoors. Its thick-fog views need still frames (a teleport with a fixed camera) first.

### Blocks W and T at teleported views (2026-12-07, 11:07 to 11:24 Paris, `build-t7b4`, `-NoSer -Tag tp`)

Run-R7aGi's views by teleport (the save's own map, the player held 200 s; the teleport holds the body, not the camera):
- `roadtp` (the Road's bonfire start c0000_0020) and `roadwoods` (Crucifixion Woods' bonfire start c0000_0021, from the Road's save):
  refused by the runner, the sums restarting (`native_rt_gi_mean_state`'s camera count growing; the last file's median 1 frame). The
  Road's cameras still move with the player held (INFERRED: the camera against the cliff and the trees).
- `farronsw` (Farron's swamp, invasion point 12_200): W and T pass (1583 integrator frames, the medium on all of them; the witness's
  last sums median 760 frames). The camera sits in a tree's roots and settled differently in `pt` and `ptmed` (their framings differ:
  their pictures do not compare). The witness (`t7w-farronsw-map.png`): a fogged leg at 97.9 % of the pixels; FogLeg darker than DS3's
  leg at 98.5 % of them, |net| p50 42.5 %, p90 48.6 %; the forward-lit pixels together −39.5 %; red only on the trees lit through the
  gap. Observation: on the near legs under Farron's canopy, the medium's leg is about 40 % darker than DS3's forward fog. Interpretation
  (not shown): under the canopy the medium's in-scattering is low (lane A's openness at the eye holding the banks' share down,
  I-0144's `farronopen`), where DS3's forward fog adds its authored colour whatever the cover.

### T7a's sheet (2026-12-07, `Make-I149T7Sheet.py`, `artifacts/t7/sheet-t7a.png`)

Three rows, the display pictures at frame 3000 of block S's and T's runs: `m30` (still camera; mean |Δ| 2.49 of 255, signed +0.08, the
witness map beside), `m40` (indoors, 0.74, −0.02), `farronsw` (9.76, +3.94, the framings differ: not the medium's; the witness map
beside). For Thomas's eye; the medium's change on screen at a still thick-fog view is not shown yet (no still camera at the Road).

### Where T7a stands (2026-12-08 07:30, lane B's fourth thread)

Partial, behind `rt-path-medium.flag` (itself under `rt-path`, a test flag): the estimator `FogLeg`, its plumbing, its witness,
DESIGN-T7 §2.3's reference arm (`rt-path-medium-ref.flag`), its cross arm (`rt-path-medium-ref-sun.flag`: 6 taps, the sun traced), the
eye arm (`rt-path-medium-eye.flag`) and the identity unit test written, their step reviews answered. The reference arm measures the
fog's, the dust's and the mist's forward family on counted taps and, since lane B's third thread, the banks' sun (its ray times the
banks' self-shadow m.z / a.a, 1 where the cells' V is near 0: lane A's reserve); a tap whose cell has no count traces no ray (T7a's
rule), so the uncounted taps are not measured (the final review's M2). Both arms read the light texture's `A` and `Loc` alike: the half
of J they carry is not measured either (DESIGN-T7 §3 step 3 and §10; the integrity review's M2 at the merge).
Measured at one game time (lane B's third thread, blocks K and U d7: `world-pictures-game.flag`, `Analyse-T7K.py --game`): in m30's
wet-floor box T7a is about 1 point of DS3's leg below the reference, the whole frame 0.4 (block F's red patch does not appear at one game
time: most likely a comparison at different times; the window sums changed at the same time, not separated); at the Road 2.6 points
below on the mean of the pixels' nets (observed, `t7k-d7/u-game-40-70.txt`, game 40 to 70 s; 2.3 on 50 to 70 s); INTERPRETATION: nearly all of it the taps' count (6 against
32), on a pair whose held views were 1.7 px apart for the far points and 4 px at 1 m of depth (APART: the means read, not the per-pixel
spreads or the taps' map; a game-time held slot to confirm), with a local excess of the cells' sun on the far castle. On the Road's
specular legs FogLeg adds about a third to DS3's forward fog; the final picture's means barely change (block T d4, whose per-pixel
figures are APART pairs). A still view in mist (block T d11 at `woods`, Crucifixion Woods' bonfire, the camera held on game time,
`artifacts/t7-fog-d11/woods-sheet-t7a.png`): `pt` and `ptmed` differ by about 1 of 255 on average (observed; one run each, no
run-to-run floor, the difference includes the player's outline and the bonfire's flames, so it is not attributed to the medium);
`farronsw`'s near root fades differently between runs and `roadwoods` from the Road's save is black after its teleport (block T d10,
below). At `woods` T7a is 3.6 points of DS3's leg below the reference (observed, `t7-fog-d11/k-game-60-100.txt`; one run each, APART:
the means only). Those two held readings (the Road's and the Woods') predate the hold's proof at each picture; since lane B's fourth thread every held
picture is proven (the view written back up to it, at least three after the capture: the final review's M1) and the held view can be
aimed and its eye pinned (`aims.json`: m30, the Road, m37glass): the arms' held rows alike by construction (the pinned eye), their own
cameras at the capture 0.0 to 0.7 mm apart (0.00 to 1.22 px at 1 m, printed, not a bar, at the log's 0.1 mm quantum; their positions at
the pictures not logged; under e1's bar, before the pin, the Road's and m37glass's pairs would be APART (0.52 and 1.22 px), their maps
withheld: the §8 sheet's maps there are drawn on the premise below, and its rows say so (« prémisse ouverte »); a pinned pair whose
registration is not measured has no APART check left; whether that changes what the render reads outside the held rows is a premise, not shown; the final review at
this merge, M1, and its answers' step review). DESIGN-T7 §8's sheet is drawn (block E e3, below: m30's wet floor,
the Road's floor under the banks, m37's glass; today, T7a, the reference, both differences x 8, m30's cost with SER): on its fogged specular pixels (« reflets »: every lit forward specular leg, 72 to 97 % of the frame, not a mirror alone) the mean T7a − today is -0.07, +0.01 and +0.86 of 255 at m30, the Road and m37glass (INTERPRETATION, no run-to-run floor: under the runs' own motion);
Thomas's eye on it is open (D-0181).
path_glass's FogLeg ran without fault (m37glass before the camera was held, m51glass where the teleport did not hold the body, m37glass held on game time with no glass in view, block L d11; then held and aimed at the glass, blocks E e1 and e3: the glass traced in every arm); its glass frames refuse the frame
graph's plan (`graph_barrier_mismatch` on the depth since T4: T4's follow-up). path_ser's hang not reproduced since the NVIDIA driver
update (621.47): seven clean SER runs of 300 s (block P, four before and three in lane B's third thread, about 7900 to 10000 dispatches at each
run's last state row; three more of the same length, not a longer soak); its cause not established. The cost (blocks G and D d11, below; observed): the medium adds 0.45 to 0.67 ms (0.53 to 0.67 at matched serials) to the integrator at m30 depending on the windows read, inside §9's estimate; this tree's default programmes 0.06 to 0.23 ms against T6's module, which differs by more than `FogLeg`. Open, in order: Thomas's eye on §8's sheet (D-0181; T7b comes after it, DESIGN-T7 §4); the own cameras' premise (two arms pinned
from captures a few cm apart: their near tiles and largest tile compared) and a same-arm repeat for the sheet's floor; the sheet's mask
cut to mirrors by roughness (§8's « mirror »); this merge's final review L1, L2 and L7 (native, behind test flags, below); the
ptmed near flakes (3 of 12 pictures against 0, block J: not yet a difference); the final review's L1 to L3 at the merge of
2026-12-07 (below: native, behind test flags); path_glass's `graph_barrier_mismatch` (T4's follow-up); the
removal of path_ser's test libraries (`rt_path_ser_noreorder`, `_sites`, `_probe`, in every module), at the latest at I-0149's close.

### Reviews at the merge (2026-12-07, the final tree `463418dcf` on `main`'s `a2d6275a3`)

The final review (a fresh Opus, xhigh, `main...463418dcf`): 0 high, 3 medium, 8 low.
- M1, « code-complete » not supported (DESIGN-T7 §2.3's reference arm, eye arm and identity test not written, none listed open; §9 cited
  for the pictures, which are §8's): records restated, « Where T7a stands » above, RESULT.md, STATE, ROADMAP; the arms and the test open.
- M2, `Run-I149T7.ps1` checked the refusals and the whole run's coverage for the witness's arm only, and no stillness: the check
  (`medium_refused` 0, `medium_frames` = `frames`) now holds for every medium arm (every T7 ptmed and ptwit run passes it, `runs-t7.log`);
  the stillness check left open with the still view (the header now says the camera is aimed at, not checked).
  Its step review (a fresh Opus, `463418dcf..4328ea0d9`): 0 high, 0 medium, 3 low. L1, a failure of the check not named (the throw now
  carries the last state row's frames, medium_frames, refused and missed); L2, the header silent on it (it now names the whole run's
  check, the counters being cumulative); L3, a garbled comment (rewritten). Each in `Run-I149T7.ps1`, no run needed.
- M3, path_glass's `FogLeg` and the glass witness never ran: named unrun and open above.
- L1 (`RtPathMediumPhase` copies `rt_fog.h`'s `RtFogPhase`, its comment stale), L2 (`no-driver-shader-cache.flag` and
  `rt-ser-no-reorder.flag` not gated by `WitnessToolsAllowed()`; the reorder row says on when rt-path is refused), L3 (the medium's flag
  rows inside the rays/fog block: no row when rays are unusable): left for the next thread, named open above; each a native change
  that needs a build and a step review, all behind test flags, the defaults untouched.
- L4, stale records (RESULT.md's Parts row and « Next » 6, the investigations index's row): rewritten at the merge. DESIGN-T7 §1's line
  references: left, the design's text as reviewed.
- L5, the hang read as an outside cause; « clean twice past the window » wrong for rr1: rewritten in block R's paragraph and STATE.
- L6, the second path_ser library in every module: its removal named open above.
- L7, the final code never ran live (the state row's `rt_ser` field): named unrun above; the merge's start check runs the module.
- L8, no end-to-end mirror of `FogLeg`: open with §2.3's identity test.

The integrity review (a fresh Opus, `a2d6275a3...9724d5f23` with this part): 0 high, 1 medium, 7 low; no check weakened, nothing keyed
to one scene, no default changed, the figures reproduced from the evidence but for these.
- M1, block S's bright blots under-counted (four of five `ptmed` stills at m30 against none of ten `pt`) and called random: block S's
  bullet rewritten with its counts, the cause unknown, « nothing visible » limited to the surfaces; open below.
- L1, « 28 clean SER runs, about 2170 integrator frames each »: 24 integrator runs (1545 to 2877) and 4 chain runs, rewritten.
- L2, rxr1 « past » the window: about 60 path_ser dispatches past it, and both controls compiled cold: block R's paragraph rewritten.
- L3, the PC's readings without filed evidence: named as taken live and not kept.
- L4, « the seventh hang in seven »: six of six, rewritten.
- L5, the witness's outliers unreported: `Read-I149T7Witness.py`'s maximum |net| 84.6 at m30 (frame 4200) and 7.36e7 at farronsw
  (frame 3000, not the 1e6 non-finite marker), possible fireflies: open below with the blots.
- L6, every picture and witness reading without SER: « the same by design » now says not shown.
- L7, `Run-StartupTrace.ps1`'s four added flags (`rt-path-medium`, `rt-path-medium-witness`, `no-driver-shader-cache`,
  `rt-ser-no-reorder`) and their stale-file cleanup, a runner change: named here; it adds flags and removes none.

### The merge (2026-12-07, 12:00 to 12:25 Paris)

Merged into `main` (`9a458248b`, `Test-Project -MergeGate` passed on the branch: the 68 VALIDATED and 85 FIXED blocks unchanged); the
launcher rebuilt in the main checkout (EXIT 0, its unit tests passed); the start check `start-9a458248b` passed (to the world in
2984 ms, no refusal, no failure, the save restored). The disk rotation (D-0260): 2021 files, 2.5 GB (7 build folders older than 48 h,
105 runs' raw frames older than 7 days), 99.2 GB free on C:.

## Lane B's next thread (2026-12-07, from 12:10 Paris, branch `claude/b-i149-t7r` from `main`'s `6022e3144`)

### path_ser's sites library and FogLeg's end-to-end mirror (`94072caf7`, `ba06a5d26`)

The RCA's lead 4 as a test tool: a third path_ser library (`rt_path_ser_sites`, `RT_SER_REORDER 2`) whose reorder is taken only at the
sites `rt-ser-sites-N.flag` names in path[0].w's bits 24 to 28 (1 the path's first leg, 2 its later legs, 4 `PathFarProbe`'s query, 8
every other `TraceSurface`, 16 a constant hint), and block B in `Run-I149T7.ps1` (arms ps0 to ps31). DESIGN-T7 §2.3 (c): `RtPathMediumLeg`,
FogLeg's CPU mirror end to end, and the identity test in `rt_scene_test.cpp` (1,000 legs against `RtForwardFog`, under the identity too;
the leg against its parts).

#### Its step review (a fresh Opus, 2026-12-07, `6022e3144..ba06a5d26`): 1 high, 2 medium, 6 low

- H1, block B took a clean or hung psN run as the bisection's answer without checking that path_ser ran: fixed (the runner's « SER
  really ran » check covers ps* and block P; a hang counts only after a state row with path_ser's dispatches, else a `TELLS-NOTHING`
  line). Block B's five runs below were checked by hand against their state rows (path_ser made, no refusal, dispatches growing).
- M1, `PathFarProbe`'s rewrite changed every rt_path build's source: it did change `path_crystal`'s DXIL (`d1e25e6cac43` to
  `0de3cad9e359`, the standalone dxc compile of the git-archived trees, which reproduces the build's bytes); fixed by keeping the
  original line under `#if` outside the sites (and now the probe) libraries, `path_crystal` back to `d1e25e6cac43`; `rt_path_ser` stays
  `57efae5bcb66`, `rt_path_ser_noreorder` `e24d932b794f`.
- M2, lines of `RtPathMediumLeg` no test could fail (the taps' positions, the far light, the albedo's bound, the references' fallback,
  J duplicated), L1 (the non-finite arm cannot fail), L2 (the tolerance called relative, absolute below 1), L6 (`RtForwardFog`
  transcribed twice): fixed in `rt_scene_test.cpp`: a leg whose read checks each tap's position against `RtPathMediumTap`, a uniform light against independent pieces (`RtFogLitColour`, `RtFogFarLight`, the Contrast factor, `RtFogDistance`, `RtFogHeight`), the far light on a 100 m leg and off under the identity, a bound of 1 that clips, the references' fallback with `ref_d`, `ref_h` and `j_ref` all different (validity 0, and every tap outside), (ii)'s J through `RtPathMediumLight`; an infinite hit compared exactly (the span's isfinite guard); the tolerance's message says absolute below 1; the older fog identity test calls `RtPathMediumForward` (one transcription). The rt scene test passes in `build-t7s7` (its module byte for byte `build-t7s4`'s, the probe's build).
- L3, block H's comment on block B's line: moved back.
- L4, `rt-ser-sites-N.flag` accepted outside a bounded run: refused there now (`WitnessToolsAllowed()`), as `rt-path-probe.flag`.
- L5, after a hang the next arm starts without a recovery check: left; each run's own checks are that check (the module's startup
  rows, `native_rt_path` on, the state rows growing), and every hang so far was a TDR Windows recovered from.

### Block R long and block B (2026-12-07, 12:45 to 13:04 Paris, `build-t7r1` then `build-t7s2` = `ba06a5d26`, `m30`, SER on)

| run | path_ser's library | end | path_ser made (ms) | integrator frames | path_ser dispatches |
|---|---|---|---|---|---|
| `i149-t7rlr1-ptnr-m30-gi` | without the reorder | clean | 519 (warm) | 1541 | 1530 |
| `i149-t7rlr2-ptnr-m30-gi` | without the reorder | clean | 421 (warm) | 1568 | 1557 |
| `i149-t7br1-ps1-m30-gi` | sites, the first leg alone | clean | 114 641 (cold) | 8148 | 4129 |
| `i149-t7br1-ps14-m30-gi` | sites, every site but the first leg | clean | 503 | 8764 | 8753 |
| `i149-t7br1-ps15-m30-gi` | sites, every site (the positive control) | clean | 479 | 9368 | 9356 |

Every run's save restored by hash. Block R's runs lasted about 2 minutes, not 300 s: `Run-R7aGi.ps1`'s `-Seconds` does not lengthen a
still run (its `-Stay` does; the runner now derives the stay from the block's seconds, as block B's 5-minute runs show).
Observation: without the reorder path_ser ran clean twice more, warm this time (the morning's controls compiled cold: that confound is
gone), each about 1550 dispatches, short of the 2000 asked; and with the reorder at every site, taken at run time in the sites library,
it ran clean past 9,000 dispatches, where the default library (the same reorder at the same sites, chosen at compile time) hung six times
of six this morning between 349 and 950 integrator frames. Interpretation (INFERRED, a hypothesis): the bisection isolates no site, and it is uninformative: no default-library run in this
slot (the last default hang, block S's `pt`, at 11:18 to 11:20), three of the 32 site sets run, and the hang varies with the time
(clean in the night, clean after the driver update). One clean ps15 run fits the default library's compiled form being what hangs
(the generated code differs, the sites' run-time branches; the work done is the same), and fits the hang fading by 12:59 as well; it
separates neither (the integrity review's M1 at the merge; block P below: the cause not established). Next (13:05, through the coordinator): Thomas updates the NVIDIA driver
(32.0.16.1714 today), then block P (below) runs the default library and its probe copy again.

### DESIGN-T7 §2.3 (a) and (b): the reference arm and the eye arm (`df5feb10e`, `721bb837e`, then this checkpoint): written, run in block F

`rt-path-medium-ref.flag` (with an accepted `rt-path-medium`, a bounded run's): `kRtPathMediumRef`, FogLeg with K = 32 taps and each counted tap's sun
traced for the forward family (a `FogSunShare` ray toward a cone sample of the sun, the card share; the banks keep the matter's
visibility, « Where T7a stands »); the build compares `RT_PATH_MEDIUM_REF_TAPS` with
`kRtPathMediumRefTaps`. `rt-path-medium-eye.flag` (with an accepted witness): `kRtPathMediumEye`, FogLeg along the eye's ray from the camera
to the pixel's surface against `FogEval` there (fog_apply's rows copied into the integrator's constants), drawn as the witness draws a
leg in place of the pixel's paths. Block F in `Run-I149T7.ps1` (ptwit, ptwitref, pteye, ptmed, ptref at m30) and
`Read-I149T7Witness.py --against` (per pixel the difference of two witnesses' nets, its percentiles and map; checked on a synthetic pair)
read them. Since `build-t7s9` the arms are compiled in their own builds alone, `rt_reflect_path_trace_arms` and (since `build-t7s10`, the
third step review's M1 below) `rt_reflect_path_glass_arms` (`RT_PATH_MEDIUM_ARMS` 1), which kinds 16 and 22 take when either flag is accepted; so block F's ref and eye arms run under `-NoSer` (the runner requires it, the module refuses both
flags with SER on). Block F ran them (below).

### The probe (Thomas 2026-12-07, « mettre une sonde et un journal pour repérer le moment où ça plante »)

`rt-path-probe.flag` (a bounded run's test tool, refused beside `rt-ser-no-reorder.flag` and `rt-ser-sites-N.flag`): path_ser's state
object made from a fourth library, `rt_path_ser_probe` (the default library, the reorder everywhere, with `RT_PATH_PROBE 1`), so that
it probes the form that hangs (the probe library `3a2ce599c18f` in `build-t7s8` and `build-t7s9`, the headers' SHA-256; `build-t7s4`'s
`8021063598e8` still held the arms: its step review's H1 below). In the probe library one pixel in each 16 x 16 block (x
and y 8 modulo 16; 8160 pixels at 1920 x 1080) writes a word at each stage it passes, `serial << 16 | stage << 8 | site`: 1 PathStore
entered, 2 `TraceSurface` entered, 3 its traversal done, 4 past the reorder, 5 its material read, 6 the pixel's paths done, 7 its targets
written, 8 `TraceSurface` returned without a material (a miss or an unread hit); `site` the caller (1 the first leg, 2 a later leg, 4 the far side's probe, 8 another). The words live in memory the module
allocated itself (`VirtualAlloc`, opened with `OpenExistingHeapFromAddress`, a placed buffer and its raw UAV in path[1].w with the
dispatch's serial), so that `ExitNative` reads them after a hang whatever the device's state: `native_rt_path_probe_loss` (per age 0 to 7
dispatches the words by stage, the unfinished words by stage and site, up to 48 of their pixels) and `native_rt_path_probe_frame` rows,
the ring of the last 64 probed frames' inputs (the extent, the flags, the lights, their tiles, the light grid's cells and its fullest
cell, the collect's instances). Alive, `native_rt_path_probe` beside each path state row (the words finished, unfinished, never written,
their ages) checks that the words land. Unknown until a hang: whether a shader's stores reach system memory before the GPU is reset
(they may wait in the GPU's L2); a loss row without the hung serial's words would say so, not that no thread stopped.
Block P in `Run-I149T7.ps1`: pt (the default library) then pp (its probe copy) at m30, 300 s each, a hang their answer (a `PROBE` line);
pt on `build-t7r1` (the build that hung at 11:20), pp on `build-t7s11`.

Block P ran on 2026-12-07 after Thomas's NVIDIA driver update (621.47, Windows' 32.0.16.2147 of 2026-11-28; before, 32.0.16.1714),
Thomas's yes, `runs-t7.log`:

| Run | Build | Library | Outcome | path_ser dispatches |
|---|---|---|---|---|
| `i149-t7pdr1-pt-m30-gi` (14:22) | `build-t7r1` | `rt_path_ser` `57efae5bcb66`, the form that hung six of six this morning | clean, saves restored | 7892 |
| `i149-t7pdr1-pp-m30-gi` (14:28) | `build-t7s11` | `rt_path_ser_probe` `3a2ce599c18f` | clean, saves restored | 8148 |
| `i149-t7per1-pt-m30-gi` (15:10) | `build-t7s14` | `rt_path_ser` `57efae5bcb66` | clean, saves restored | 8722 |
| `i149-t7per2-pt-m30-gi` | `build-t7s14` | the same (warm, made in 406 ms) | clean, saves restored | 9360 |
| `i149-t7per3-pt-m30-gi` | `build-t7s14` | the same (warm, 348 ms) | clean, saves restored | 9966 |

OBSERVED: the default library ran past 7800 dispatches on the new driver; the morning's hangs fell between 349 and 950. The probe's
last alive row: open, 8040 of 8160 pixels finished one dispatch before the last encoded (age 1), 0 unfinished, 0 loss rows; its 120 `never` are the bottom row of
blocks at 1080p, whose probed pixel (8, 8 in the block) falls at y = 1080, past the frame (a limit of the probe, named here).
INTERPRETATION (INFERRED): the default library, the form that hung six of six on 32.0.16.1714 (between 349 and 950 dispatches), ran
four times clean on 621.47, cold and warm, 7892 to 9966 dispatches each: the hang has not come back since the driver update. Its
cause is not established: T6's modules and the same driver ran 24 clean integrator runs in the night (block H), and the driver's install also
rewrote its profiles and caches. path_ser's hang is not reproduced, not closed; a longer SER soak (several 300 s runs, SER on) comes
before `rt_path_ser_noreorder`, `_sites` and `_probe`, its test libraries, are removed (« Where T7a stands »).

#### Its step review (a fresh Opus, 2026-12-07, `f1b444474..345d7301d`): 1 high, 2 medium, 10 low

- H1, the reference and eye arms (run-time branches in FogLeg and PathPixel) changed path_ser's four libraries, so block P's default
  form was no longer the one that hung (`rt_path_ser.dxil.h` `be5bf5decb28` in `build-t7s3` and `build-t7s4` against `57efae5bcb66` in
  `build-t7r1` and `build-t7s2`), and the probe copy derived from it: fixed, the arms compiled only where `RT_PATH_MEDIUM_ARMS` is 1 (the
  pixel shader's builds), path_ser's four libraries built with 0 and the original lines; `build-t7s8`: `rt_path_ser` `57efae5bcb66`,
  `rt_path_ser_noreorder` `e24d932b794f`, `rt_path_ser_sites` `e2bfcc6e93ee`, each `build-t7s2`'s. The arms' flags are refused with SER on,
  and block F requires `-NoSer`. The arms do change the pixel shader's default code (run-time branches, as the witness before them).
- M1, a pp run passed with a probe that never opened or whose words never landed: fixed (the last `native_rt_path_probe` row open with
  finished words, else `TELLS-NOTHING`, and a clean run fails).
- M2, the stay's derivation lengthened the cost blocks' time at the view (80 s for G and D): fixed, 20 s kept for the measure blocks.
- L1, a hung pixel's stores may never leave the GPU's caches: named in `RtPathProbeLoss`'s comment; left without a positive control (a
  build hanging on purpose is not run on the shared PC): the alive row shows the words land, a loss row without the hung serial's
  words says nothing about the threads.
- L2, stage 4 ambiguous (a miss or an unread hit returned before the material): stage 8 `RT_PROBE_RETURNED` before those returns.
- L3, a comment said the probe came with the sites flag: rewritten.
- L4, 16,384 pixels: at 3840 x 2160 the lower rows unprobed: left, named at the constant (the runs are 1920 x 1080, 8160 pixels).
- L5, slot 0 with a serial of 4096 n reads as off: slot 0 refused.
- L6, `static uint64_t noted` in EncodeRtPath: a member now; the probe's namespace-scope state is under its mutex or atomic.
- L7, `Close()` leaves the probe's slot and refusal: left (the heap ends with the device; the slot unused after).
- L8, the test's message named a NaN hit no longer tested: rewritten (length 0 or an infinite hit).
- L9, the probe accepted beside a sites flag refused as a second one: refused while any `rt-ser-sites-N.flag` is present.
- L10, the eye arm's Contrast is not fog_apply's (L from the direct light alone): named in PathMediumEye's comment.

#### The fixes' step review (a fresh Opus, 2026-12-07, `345d7301d..41072a582`): 1 high, 1 medium, 4 low

- H1, stage 8 folded into stage 7 (DONE) in the loss row's counts: fixed, nine stage columns (0 to 8) per age and in `unfinished`.
- M1, the arms changed the pixel shader's default code without a measure (D-0321): fixed, the arms in their own build alone
  (`rt_reflect_path_trace_arms`, kind 16's programme only while `rt-path-medium-ref` or `-eye` is accepted). `build-t7s9` against
  `build-t7s2` (the headers' SHA-256): `rt_path_ser` `57efae5bcb66`, `_noreorder` `e24d932b794f`, `_sites` `e2bfcc6e93ee`,
  `rt_reflect_path_trace` `36069f5eb954`, `_glass` `c8139503f259`, `_water` `54daf532be0f`, `_compose` `85d873a8852a`, `_distance`
  `61d38c2bfd35`, each the same; `rt_reflect_path_crystal` `d1e25e6cac43`, `main`'s again (`build-t7s2` held the first review's M1).
- L1, block F refused without `-NoSer` even for arms without the ref or eye flag: only when one of those is planned.
- L2, the member split a comment from its member: moved above it. L3, a doubled comment: removed.
- L4, the probe's limit misnamed: 16,384 blocks (3440 x 1440 already over), named at the constant, and the alive row's `truncated`.

#### The third step review (a fresh Opus, 2026-12-07, `41072a582..81da2f0c5`): 0 high, 1 medium, 3 low

- M1, the reference arm no longer covered the glass pane's reflected leg (path_glass calls `FogLeg`; DESIGN-T7 §0 counts that leg):
  fixed, `rt_reflect_path_glass_arms` (`RT_PATH_MEDIUM_ARMS` 1), kind 22's programme while `rt_path_medium_arms` is set, as kind 16's.
- L1, « every other build byte for byte » covered only the listed headers: `build-t7s9` against `build-t7s2`, every one of the 66
  headers they share is the same (`rt_reflect_path_mask` `787edaa854a1` and the non-path `rt_reflect` builds included) but
  `rt_reflect_path_crystal` (`main`'s, above); `build-t7s9` adds `rt_path_ser_probe` and `rt_reflect_path_trace_arms` alone.
- L2, `Run-I149T7.ps1`'s block F comment stale: it names the two arms builds.
- L3, a partial block F with SER mixes programmes in an `--against` pair: the block's comment says a witness pair runs in one call
  under `-NoSer`.

With it, the merge's final review L1 to L3 (« Reviews at the merge » above): L1, `RtPathMediumPhase` now `rt_fog.h`'s `RtFogPhase` (the
copy dropped, the same formula since suite 9's floor); L2, `no-driver-shader-cache.flag` and `rt-ser-no-reorder.flag` refused outside a
bounded run, the reorder row after rt-path's decision with `rt_path` beside (block R's check requires it on, with `rt_ser`, and
`rt_path` where the row has it); L3, the medium's four flags answered « no rays » when rays are unusable. `build-t7s10` was stopped at
99 of 102 for Thomas's restart after the NVIDIA driver update; `build-t7s11` (`b3de7050d`) built, its unit tests passed, its 68
headers `build-t7s9`'s but the new `rt_reflect_path_glass_arms` `d0d90f1ebfa0`.

#### Its step review (a fresh Opus, 2026-12-07, `81da2f0c5..b3de7050d`): 0 high, 0 medium, 6 low

- L1, `rt-ser-no-reorder`, `rt-ser-sites-N` and `rt-path-probe` silent without rays: answered in the same « no rays » rows.
- L2, those rows said « no rays » outside a bounded run: « not a bounded run » first, as the flags' own rows.
- L3, `no-driver-shader-cache.flag`'s comment named one row place: both named.
- L4, the witness pair's rule a comment alone: block F refuses `ptwit` without `-NoSer`.
- L5, an arms run stores kinds 16's and 22's arms pipelines in its build folder's `native-pipelines.v3.psc`, which every later run of that
  folder compiles at boot: left, the order kept instead (block P before block F in any folder, P's pp on `build-t7s11`, no arms run
  there before it; P's pt on `build-t7r1`, which never ran an arms build).
- L6, `RtPathMediumPhase` computes in double, the shader in float: the same formula, not the same bits (as the dropped copy); named.
These answers are native changes after `build-t7s11` (the rows only): built in `build-t7s12`, its unit tests passed, its 69 headers
`build-t7s11`'s.

#### Its step review (a fresh Opus, 2026-12-07, `b3de7050d..537f08f73`): 0 high, 0 medium, 3 low

- L1, a witness pair still splittable across blocks (block W's ptwit under SER against block F's ptwitref): `Read-I149T7Witness.py
  --against` reads each run's last `native_rt_path_state` row (path_ser's dispatches above 0, or none) and refuses a pair from two
  programmes, a programme unknown said; checked on `i149-t7pdr1-pp-m30-gi` (path_ser) and `i149-t7shr1-ptnoser-m30-gi` (the pixel
  shader).
- L2, other bounded-run tools refused « no rays » first outside a bounded run (`rt-path.flag` and its variants; the GI's five tools):
  « not a bounded run » first in those rows too.
- L3, the change committed unbuilt: `build-t7s12` compiled `537f08f73`; this answer's native change in `build-t7s13`.

#### Its step review (a fresh Opus, 2026-12-07, `537f08f73..861ac9484`): 0 high, 3 medium, 4 low

- M1, a SER run labelled path_ser although its witness also holds the pixel shader's frames (path_ser runs once its state object is
  made, the witness's sums run on across the switch): `--against` now compares only runs that drew on the pixel shader alone (no
  path_ser dispatch); a SER run is « mixed », refused. The native mean's restart is not keyed to the programme: left, no SER witness
  pair is planned (block F runs under `-NoSer`).
- M2, an unknown programme compared anyway: refused (exit 1).
- M3, the `rt-nrd-*` tools' rows « no rays » before « not a bounded run »: the run's refusal first.
- L1, the reader read every journal of the folder and its parent: `startup.jsonl` beside the file alone.
- L2, `rt-lights-exact` and `rt-lights-split` in the retired list (2026-12-04 08:53) though back as variants the same day (`1cf396dd3`)
  and still read: taken out of the list (their own rows stand).
- L3, `rt-path`'s no-rays row and its with-rays row order their reasons differently outside a bounded run (a variant without
  `rt-path.flag`): left, the with-rays row's order is its own step's.
- L4, a comment carrying review history: rewritten.
Built in `build-t7s14`.

#### Its step review (a fresh Opus, 2026-12-07, `861ac9484..a6a3736ef`): 0 high, 0 medium, 5 low

- L1, the retired list's comment lost the flat tools' owner and date: I-0148's, 2026-12-04, restored.
- L2, L3, the header and the « mixed » label claimed more than the code checked; L4, the state row is periodic, so path_ser coming in
  after its last row could pass as the pixel shader: the reader now asks SER off throughout (no `native_rt_ser` row on, the run's
  rows from its first calls) and no path_ser dispatch, and names a refused run « SER on »; checked on `i149-t7pdr1-pp-m30-gi` and
  `i149-t7rxr1-ptnr-m30-gi` (SER on) and `i149-t7shr1-ptnoser-m30-gi` (the pixel shader).
- L5, « not a bounded run » not first in `rt-cover-shadowed`'s row: first now. `rt-path`'s variants row (with rays): left, as above.
Built in `build-t7s15`.

### Block F, the reference and eye arms (2026-12-07, 15:24 to 15:33 Paris, `build-t7s14`, `-NoSer -Tag e`, `m30`)

Every flag accepted (`rt-path-medium`, `-witness`, `-ref`, `-eye` rows on), every run clean, saves restored. `Read-I149T7Witness.py` at
world frame 2400 (`artifacts/t7f/`: each witness's map and `ptwit-vs-ptwitref-2400.png`), all 2 073 600 pixels with at least 50 frames:

| Witness | Fogged legs | \|net\| p50 / p90 / p99 / max | Forward-lit pixels together |
|---|---|---|---|
| ptwit (T7a, K = 6) | 72.1 % | 0.047 / 0.276 / 1.06 / 311.6 | +0.0595 |
| ptwitref (the reference arm, K = 32, the sun traced a tap) | 72.1 % | 0.053 / 0.310 / 0.97 / 13.1 | +0.0645 |
| pteye (the eye arm against `FogEval`) | 72.9 % | 0.0034 / 0.0375 / 0.333 / 1.26 | -0.0085 |

- OBSERVED, T7a against the reference (`--against`, 1 495 695 pixels forward-lit in both): |net - net_ref| p50 0.008, p90 0.061,
  p99 0.194, max 310.6; above 1 % at 44.9 %, above 5 % at 12.6 %, above 25 % at 0.5 %; T7a lower at 66.4 % of them. The map: grey
  (under 1 %) on the far walls and towers, blue (T7a under the reference) on the near stones and grass, a red patch (T7a over) on the
  wet floor at the left. The edges are sharp in the difference's map: the two runs' cameras agree to the eye (no stillness check run).
- OBSERVED, the eye arm: the estimator along the eye's own ray within 0.34 % of `FogEval` at the median, 3.8 % at p90, -0.85 % over
  the forward-lit pixels together (frames 2400 and 3600 alike); a tail at p99 (33 %). Per leg (the reader's gross line at 2400) the
  change is p50 5.3 %, p90 63.6 %: the agreement is the mean over frames, not each leg's.
- INTERPRETATION: T7a's leg, its six taps and its sun's visibility (not the banks' sun, the uncounted taps, nor the `A` and `Loc` half of
  J with its eye-ward phase and held cells, which both arms share; m30 has no banks), stays near the reference on most pixels (median 0.8 %,
  together 0.5 points under it: +5.95 % against +6.45 %, about 8 % under the reference's effect; no repeated pair gives the run-to-run
  floor), with 44.9 % of the pixels apart by more than 1 point, T7a lower at 66.4 %, a tail and a local excess on the wet floor; the eye arm's agreement says the plumbing (the
  column, the weights, the light texture's reading) is right in the bulk on the mean; its tail may be the known parts DESIGN-T7 §2.3 (b)
  names (the column's set, Contrast's L, the six taps' mean of e^-tau), not shown (no breakdown). ptwit's maximum 311.6 against the reference's 13.1: not fireflies in the light (below).
- OBSERVED, the largest nets (`artifacts/t7f/largest-nets.py`; the pictures `ref-pictures.py`): in both arms on pixels whose forward leg is near black
  (green per frame under 1e-5, the relative change's denominator): (814, 592) at 1.2e25 and 1.5e25 at frame 1800 in ptwit and ptwitref,
  a cluster at x 1262 to 1278, y 1052 to 1059 (the frame's bottom edge) in both; ptwit's 311.6 at (715, 548) the same kind. So the
  maxima are the measure's, not T7a's fireflies; pixels with |net| above 5 at frame 2400: 84 in ptwit, 20 in ptwitref.
- OBSERVED, the pictures (luma of the world readback `world-<f>.rgba`, ptref against ptmed at frames 1800 to 2700): |d| p50 1.7 to 3.1 levels, p90
  9.6 to 19.6; one arm against itself 300 frames apart: p50 2.6, p90 13.1 (ptmed) and 23.5 (ptref, its mean +5.8: the exposure moving).
  One frame's picture does not separate the reference from T7a at m30: the difference is within the frame-to-frame change; the
  witness's sums (above) are the reading. Frame 1500 is the load's fade (+55 mean), left out.
- Read since (the third merge's final review M3): block F's figures above are at one serial (2400), not one game time (the reference
  runs slower, so it is later in the game there); at one game time (block K d7, 40 to 70 s) the whole frame's mean of the nets' difference is -0.004.
- Not yet: the identity test (§2.3 (c)) is the unit test `rt_scene_test.cpp` (« the medium on the paths' legs » in its PASS row, `build-t7s15`); the red patch on the wet floor not traced.

### Before the merge (2026-12-07)

`Run-StartupTrace.ps1` allows and cleans `rt-path-medium-ref`, `rt-path-medium-eye`, `rt-path-probe` and `rt-ser-sites-0` to `-31`
(added, none removed); `Build-GameBootstrap.ps1`'s check of the shader's flag bits against `rt_scene.h` covers `kRtPathMediumWitness`,
`kRtPathMediumRef` and `kRtPathMediumEye` (stronger; the integrity review's H1 at the merge).

The menu collect's probe line, which touched I-0140 t31's FIXED block, was dropped at the final review (its L2): that block is
unchanged against `main`, and its RETEST row went with it.

### The second merge's reviews (lane B's second thread, 2026-12-07, the final tree `c6903bb56` on `main`'s `2a815e68b`)

The step review of `a6a3736ef..cfda159d3` (the reader's programme test, the `rt-cover-shadowed` row) was folded into this final review.

#### The final review (a fresh Opus, xhigh, `main...c6903bb56`, `build-t7s16`): 0 high, 3 medium, 6 low

Criteria held: the default programme unchanged (all 265 shader headers shared with `main`'s launcher build byte-identical, the four
new ones test builds); the arms bytecode only with `rt_path_medium_arms`; the probe's stores in bounds and its read-back safe; the
reader's `--against` refusals; block F's and block P's figures reproduced from the evidence.
- M1, « path_ser's hang closed, the old driver's » a cause the evidence does not establish (block H: the same module and driver ran
  clean 28 times in the night): rewritten as OBSERVED (four runs clean on 621.47) and INFERRED, « not reproduced since the driver
  update », a SER soak before path_ser's test libraries go (block P's interpretation, « Where T7a stands », RESULT, STATE, ROADMAP,
  the investigations index).
- M2, the reference arm traces the sun for the forward family on counted taps only (the banks keep the matter's visibility, a tap
  without a count traces no ray): the records now say what it measures and what not; whether it traces the banks' sun is an open
  design question with lane A, before a sheet where banks stand (« Where T7a stands »). Block F (m30, no banks) unaffected.
- M3, stale and contradictory sentences: « Where T7a stands » rewritten, the arms' section's « not run » and « Unrun » fixed, block P's
  pp build (`build-t7s11`), the index row and RESULT's Parts row updated.
- L1, the probe's and the sites' rows accepted when they cannot act (SER off, rt-path refused) and without rt-path's state: both now
  decided after rt-path's decision, refused with SER off or without an accepted `rt-path.flag`, their rows with `rt_ser` and `rt_path`;
  the runner's blocks B and P ask both fields when present.
- L2, the menu collect's probe line unneeded and muddying the ring: dropped; I-0140 t31's FIXED block unchanged, its RETEST row gone.
- L3, path_ser's test libraries in every module (14.15 to 16.26 MB): left until the SER soak (M1).
- L4, the probe's fixed 16 384 blocks leave lower rows unprobed above 1080p: left, named (block P), the probe runs at 1080p.
- L5, the eye arm accepted beside the reference arm (FogLeg would run the reference's estimator): refused, a row.
- L6, wording: block P's « finished at the last serial » made « one dispatch before the last encoded (age 1) »; commit `fd9dd5314`'s
  message (« 8722 to 9966 », the four span 7892 to 9966; « T7a's fireflies open », retracted by `ea875e2c8`) left as history.
Fixed in `9e50ea7db`, built in `build-t7s17` (188 PASS, 0 FAIL).

#### Its step review (a fresh Opus, `c6903bb56..9e50ea7db`): 0 high, 0 medium, 3 low

- L1, the two tools still accepted with rt-path refused (decided before rt-path's decision): moved after it, refused without an
  accepted `rt-path.flag` (`2c244ef32`, built in `build-t7s18`).
- L2, the rows without rays carry no `rt_ser` or `rt_path` (as `rt-ser-no-reorder.flag`'s there): left, neither is decided without rays.
- L3, two sites flags give one refused row with rays, one row each without: left, older than this range; the runner sets one N.

#### The move's step review (a fresh Opus, `9e50ea7db..2c244ef32`): 0 high, 0 medium, 4 low

- L1, `rt_scene.h`'s comments said the sites, the probe and the arms' atomics are set before rt_path: « after rt-path's decision,
  before the first frame » (comments only; built with the final tree).
- L2, L3: the previous review's L3 and L2, left as said there.
- L4, the sites flags' files checked twice at startup (32 checks, once): left, older than this range.

#### The integrity review (a fresh Opus, `main...9e50ea7db`): 1 high, 2 medium, 4 low

No weakened check, no case keyed to one scene, no work cut during a measure; every sampled figure reproduced from the evidence (blocks
R, B, P and F, the largest nets, the pictures; the production shader headers identical across `build-t7r1` to `build-t7s15`).
- H1 (procedural), `Run-StartupTrace.ps1`'s allowed flags and `Build-GameBootstrap.ps1`'s flag-bit check changed with no line here:
  stated (« Before the merge »); flags added, none removed.
- M1, block R long and B's « what hangs is the default library's compiled form » from one clean ps15 run with no default control in
  its slot: rewritten as an inferred hypothesis the runs do not separate from the hang fading.
- M2, the reference arm read past what it measures: both arms read `A` and `Loc` alike, so that half of J (its eye-ward phase, its held
  cells) is not measured; said in « Where T7a stands », block F's interpretation and RESULT's T7 line, with the unit (points of the
  relative change), the 44.9 % above 1 point, T7a lower at 66.4 %, about 8 % under the reference's effect together, no run-to-run floor.
- L1, « ran clean 28 times »: 24 clean integrator runs over T6's two modules and 4 chain runs, restated (blocks H and P, « Where T7a stands »).
- L2, the eye arm's net alone: its per-leg change (p50 5.3 %, p90 63.6 %) given, its tail's attribution called unshown.
- L3, RESULT's Parts row naming a missing section: this section's name.
- L4, « luma of the display readback »: the world readback (`world-<f>.rgba`).
Records only, in the commit after `2c244ef32`.

### The second merge (2026-12-07, 18:21 to 19:02 Paris)

Auto mode refused the merge command (16:34); Thomas's « Oui fusionne » (18:21) in the thread. `claude/b-i149-t7r` (`7352331b3`) merged
into `main` (`e60767df4`); `Test-Project` passed; the launcher's module rebuilt (exit 0, 188 PASS, 0 FAIL); the start check
(`evidence/I-0066/artifacts/start-e60767df4`, 19:01 to 19:02): passed, the save restored. The disk rotation (D-0260): 21 build folders older than 48 h, 4.8 GB; 71.9 GB free on C:.

## Lane B's third thread (2026-12-07, from 19:10 Paris, branch `claude/b-i149-t7d` from `main`'s `81b624c3f`)

« Where T7a stands » in its order. Before any run, read again from block F's and block S's files:

- OBSERVED, the red patch (`Analyse-T7K.py` on block F, frame 2400, pixels whose forward legs' mean luma is at least 1e-3): in the patch's
  box (x 160 to 700, y 740 to 960, the wet floor left of the bonfire) T7a's net is above the reference's by +0.039 on the mean (p50 0.033,
  p90 0.16, 72.8 % above 1 point); in a control box (the stones right of the player) below it by -0.033; the frame -0.006. The patch lies
  where the wet floor's legs run toward the parapet and the dead tree, between the camera and the eclipse: the shadow of the parapet. The
  two arms differ in the taps (6 against 32) and in the sun's visibility (the cell's V against a ray a tap). INTERPRETATION (a hypothesis):
  the cells' V, coarse near a caster, lets the sun through where the taps' rays find the parapet. Block K's cross arm separates the two.
- OBSERVED, block S's bright blots (frames 1800 to 3000, 20-pixel blocks, each run against the largest of the other `pt`, `ptmed` and
  `ptref` runs at m30): the `ptmed` and `ptref` stills rise by up to 80, 99, 85 and 58 levels, the `pt` stills by at most 22. Seen at full
  size (scratch crops), each blot is a blurred pale flake: an ash particle near the camera, over the player, a dome or the sky. Their
  count by arm is not yet a measure (other builds and slots; a few stills): block J counts them in one slot.

### The tools (`204ef69d0`)

(Superseded in part, as the sections below say: the hold on game time since `build-t7d9`, the held views compared in pixels with DIFFER above 2 px far and APART above 0.25 px, block L at m37glass only, block T at `woods` and `farronsw`.)

- `rt-path-medium-ref-sun.flag` (a bounded run's test tool, with the reference arm accepted; rt_scene.h's `kRtPathMediumRefSun` 32768,
  rt_reflect.hlsl's `RT_PATH_MEDIUM_REF_SUN`, the build compares them): the reference's traced sun at T7a's K = 6, so that T7a against the
  reference splits into the sun visibility's share (`ptwit` - `ptwitrefsun`, the same K) and the taps' (`ptwitrefsun` - `ptwitref`, the
  same traced sun).
- `camera-hold.flag` (a bounded run's test tool, `camera_laws::Hold` in 04): the follow camera's view (+0x10 to +0x5F, the outputs the
  copies read) captured 10 s after the first call on an object or after the last witness teleport applied, then written back after every
  call; rows `camera_hold`, `camera_hold_capture` (its world frame, its cause and the held floats), `camera_hold_armed` at each arming and `camera_hold_state` (the largest gap between
  the free camera's output and the held view).
  Refused, a row, where `camera_laws` is not installed.
- `Run-I149T7.ps1`: block J (`pt`, `ptmed` at m30, two repeats: the blots counted, `Analyse-T7J.py`), K (`ptwit`, `ptwitref`,
  `ptwitrefsun` at m30, two repeats, `-NoSer`: the patch split, and each arm's run-to-run floor, `Analyse-T7K.py`), L (`ptmed`, `ptwit`
  at m37glass and m45, the camera held: path_glass's `FogLeg`, a GLASS line with `glass_frames`), T (`pt`, `ptmed`, `ptwit`, `ptwitref`
  at the Road and Farron, the camera held, `-NoSer`); HOLD lines: the last capture's serial and cause, at least three pictures after it
  (else the arm fails), the pictures still from the first of them, the held views compared between a block's arms (DIFFER above 0.01).
- The reference arm's banks' sun (`e4b5e268f`): its traced visibility times m.z / a.a (`fog_solve_medium` writes a.a = path_v and
  m.z = path_v e^(-w tau_sun) in the same cells, so the ratio of the same trilinear read is the cells' V-weighted mean of the banks'
  self-shadow), 1 where a.a is at most 1e-4 (no factor known: the bound without self-shadow, a named limit); its flag row says
  `"banks":"traced"`, the runner requires it. Lane A (2026-12-07 19:26, through the coordinator): no reason to store the factor alone;
  its reserve, the fallback where the traced V is positive and the cells' near 0 (thin geometry the cells miss): check block T's pictures
  for banks lit too much there.

#### Its step review (a fresh Opus, 2026-12-07, `81b624c3f..e4b5e268f`): 0 high, 3 medium, 5 low

- M1, `Analyse-T7J.py` filed every run under « m30 » (the label's fourth field): the arm is the third (`e178f2c6e`).
- M2, no stillness check, only a capture's presence; the capture row without a frame, its `after_teleport` any teleport ever: the
  capture row names its world frame (`world_picture_serial`, stored by 02 at each selected world frame, the pictures' numbering) and its
  cause (`armed` object or teleport); the runner fails a held arm with fewer than three world pictures after the last capture, logs the
  first still picture, the captures armed by an object and DIFFER where two arms' held views part by more than 0.01 (`e178f2c6e`).
  Left: the hold at an arrival view is armed 10 s after the follow camera's first call, not tied to the load's end (the HOLD line's
  serial and the pictures after it tell a capture during the load).
- M3, the reference arm's banks' sun changed what `rt-path-medium-ref.flag` measures with the records unchanged: « Where T7a stands »
  rewritten, the change and lane A's answer recorded above, the flag row's `"banks":"traced"`, required by the runner (`e178f2c6e`).
- L1, « the call's own state runs on beneath »: answered wrongly at first (the comment then said each held call starts from the held
  view), corrected after the second review's M1 below. L2, the start row's 10000 a copy: prints
  `kHoldAfterMs`. L3, `Analyse-T7K.py`'s exclusions: `Read-I149T7Witness.py`'s (both sentinels, a finite green). L4, `Analyse-T7J.py`'s
  frames and method: block J's stills (1800 to 3000) and each run against the largest of the other three (block S's method).
  L5, block T's description in the runner's header and here: with `ptwitref`, the camera held, `-NoSer` (`e178f2c6e`).

#### The fixes' step review (a fresh Opus, 2026-12-07, `e4b5e268f..e178f2c6e`): 0 high, 2 medium, 3 low

- M1, the new comment false: the follow camera rebuilds its view each call from state outside the held bytes (the previous position
  +0x100, the orientation's position +0xF0, the yaw +0x144, the focus +0xC0; I-0112's CAMERA-FOLLOW-SITES §9), so the free camera runs
  on beneath the hold, only the lens +0x50 restarting from the held value; `camera_hold_state`'s drift is the largest gap between the
  free camera's output and the held view since the last row. The comment and the first review's L1 record corrected (`f5028134c`).
- M2, a re-arm after the last capture (a teleport, a new camera object) freed the view without a row, and the runner counted its
  pictures as still: `camera_hold_armed` at each arming (the capture it waits for, its world frame, its cause), and the runner fails a
  held arm with an armed row after its last capture (`f5028134c`, `e3258dca4`).
- L1, the first capture always counted as armed by a camera object: only the later ones (`e3258dca4`). L2, block J's comparator holds
  the same arm's other repeat: each run is also printed against the other arm's runs alone (`e3258dca4`). L3, the tools' description
  above (the capture row's fields) and `Analyse-T7J.py`'s frames (3300 and 3600 exist in 120 s runs: given with `--frames`) rewritten.

#### The holds' third step review (a fresh Opus, 2026-12-07, `e178f2c6e..f5028134c`): 0 high, 1 medium, 4 low

- M1, a held arm passed without the armed rows or the capture's serial (a build older than the armed row: no re-arm seen, every
  picture after a serial 0): the runner refuses it, a HOLD line (`5926d9abb`).
- L1, the hold's comment claimed more than CAMERA-FOLLOW-SITES: only the position and forward rows are rebuilt from +0x100, +0xF0 and
  +0xC0 (§9, §10 step 11), the lens lerped from its own value (§3 D), the other rows not read. L2, `camera_hold_state`'s drift mixes
  metres, unitless rows and the lens's one lerp step: said in the comment (`61a4c945e`, comments only: `build-t7d4`'s code is
  `f5028134c`'s). L4, `Analyse-T7J.py` sums the other-arm-alone count too (`61a4c945e`).
- L3, the armed row can flood the log if two follow-camera objects alternate: left, the runner then fails the arm (no capture) and
  a 180 s run bounds the log; no alternation seen.

### Blocks J and K (2026-12-07 19:43 to 19:59, `build-t7d3` from `e3258dca4`, `-NoSer`, m30, tag d3)

Ten runs, every one clean (exit 0, no fault, saves restored by hash), no frame refused the medium, the witness's sums 774 to 1691
frames (runs-t7.log).

- OBSERVED, block J (`Analyse-T7J.py --tag t7jd3`, frames 1800 to 3300, 12 pictures an arm): `pt` 0 blots, `ptmed` 5 (6 against the
  other arm alone), in 3 of its 12 pictures; the two largest (+69 and +57 levels) are blurred pale flakes, one over a spire's tip
  (`evidence/I-0149/artifacts/t7j-blots/`). INTERPRETATION: the medium arm's near ash flakes are brighter or larger than `pt`'s, in
  a few pictures; 3 of 12 against 0 of 12 is not yet a difference (Fisher's exact p 0.11 one-sided, 0.22 two-sided). Not pursued further before the thick-fog view.
- OBSERVED, block K, the arms' speeds: `ptwitref` (K 32, each tap's sun traced) is slower, the controller's frames 2713 and 3062
  against 3682 and 3610 in `ptwit`, 300 serials of the still view in 11.3 s against 7.7 s (the sums files' times); `ptwitrefsun` runs
  at `ptwit`'s rate. (The runner's PATH line's frames, 974 and 1574 here, are the last state row's counter, a row each 600 calls, not a
  run's total: the fourth step review's M1.) At one picture serial the reference is later in wall time.
- OBSERVED, block K at one serial (`Analyse-T7K.py --frame`, the patch's box, mean of T7a's net minus the reference's): +0.0008 at
  1800, -0.139 at 2100, +0.033 at 2400 (block F's red patch, +0.039, was its 2400); the repeats at one serial agree within 0.014. The
  patch's net over the serials (both repeats alike): `ptwit` 0.29, 0.31, 0.43, 0.41, 0.35, 0.33 (1800 to 3300); `ptwitref` 0.29, 0.45,
  0.40, 0.34 (1800 to 2700): the same curve, the reference's about 300 frames ahead.
- WITHDRAWN (the fourth step review's H1): a reading « at one game time » (`--frame t+23`, each run's sums 23 to 26 s after its own
  1800 sums: the whole +0.0095 in the patch). Its anchor was a serial (the reference reached 1800 about 16 s later after the load) and
  its sums cumulative from windows of other spans; it matched nothing, and `--frame t+` is removed.
- INTERPRETATION (a hypothesis, not established): the red patch may be a timing artefact: the reference, slower, compared at a later
  time, with the patch's net following the game's time (the curves above, the reference's ahead). Nothing yet shows the game's time
  at each picture. The cells' V leaking past the parapet is not shown either: the sun's share (ptwit against ptwitrefsun, the same rate)
  is +0.008, -0.030 and -0.008 in the patch at the three serials, against floors up to 0.014.
- The tools for it (`78004adc7`, `7280ea170`): `world_picture_time` (each world picture's serial, NativeSimulationTime's now and the
  wall tick) and `world-pictures-game.flag` (the pictures at each 10 s of that game time, so every arm takes them at the same game times);
  `Analyse-T7K.py --game <t1>,<t2>` reads each run's sums between two game times (the difference of its cumulative sums, after the hold).
  Blocks K and U carry the flag; K is to run again.

### Blocks L and T (2026-12-07 19:59 to 20:33, `build-t7d4` from `f5028134c`, `-NoSer`, the camera held, tag d4)

Twelve runs, every one clean (exit 0, no fault, saves restored by hash), no frame refused the medium; every held arm captured its view
(one capture, two at m37glass: the arrival and the teleport) with 3 to 7 still pictures after it, none re-armed after its capture.
The held views agree between a block's arms within 0.004 (the largest float; at the Road `ptwitref` held an earlier state: 1.7 px apart for the far points, 4 px at 1 m of depth, the third merge's M1 and the
merge fixes' reviews) except m45 (`ptwit` against `ptmed`, 0.15: DIFFER, two
arrivals; m45 has no glass and tells nothing for L).

- OBSERVED, L at m37glass: path_glass ran (`glass_frames` 125 in `ptmed`, 291 in `ptwit`), all of them before the capture (the follow
  camera turns away from the glass in the 10 s before it): the held frames have no glass, and `ptwit`'s witness there (net -0.0009, p99
  0.006) is the integrator's legs, not the glass's. Its glass frames logged 91 and 179 `graph_barrier_mismatch` rows (`use_state`,
  `rt_path_glass`, the depth: the graph 224, the hand-written 128; no `hand_before` row, so the hand-written barriers held and only the
  graph's plan was refused on those frames). The same rows were in T4's glass runs (`i149-t4gacr1-pt-m37glass`: 1638): T4b's, not T7a's,
  left for T4's follow-up. A glass view held on the glass is still to run (m51glass, block L by `-Views`).
- OBSERVED, T, the Road (arrival view, held; light mist): `pt` against `ptmed` at the same serial differs by a mean of -0.3 to +0.2
  levels (|d| p50 0.7 to 0.9, p99 14 to 30), less than `pt` against itself 300 frames on (p50 0.9 to 2.3, p99 37 to 47: the scene moves
  under the held camera). `ptwit`'s witness (3600): the medium's legs above DS3's forward fog on 92 % of the fogged pixels, the forward-lit
  pixels together +0.31 (p50 0.20); a few pixels with near-black forward legs reach 4e27 (no relative figure). INTERPRETATION: on the
  Road's specular legs FogLeg adds about a third to DS3's forward fog, a change the final picture barely shows (the specular legs carry
  little of it).
- OBSERVED, T, Farron (the save's arrival: the bonfire's ruin, indoors, not the swamp's fog): pt and ptmed alike (|d| p99 2.4 to 4);
  the witness changes 7.6 % of the pixels by more than 1 % (through the arch), together -0.002. The thick fog's view there is `farronsw`.
- WITHDRAWN (not at one game time, below; block U replaces it), T, `ptwit` against `ptwitref` (Read-I149T7Witness `--against`: the Road 3000 against 2100, 35 and 34 s after
  their 1800; Farron 3300 against 2400 and 2700 against 2100): the Road's forward-lit pixels together +0.40 against +0.54 (T7a below the
  reference), |difference| p50 0.078, p90 0.76; coherent regions (the reference higher on the near cliff, the floor and the player, T7a
  higher on the left wall, the tree and the far castle: `evidence/I-0149/artifacts/t7t-maps/`). Farron: -0.002 against -0.001 and
  -0.0004 against +0.0008, p50 0. One repeat, no floor at the Road; `ptwitref` is much slower there (controller frames 2672 against
  5519). The « one game time » rests on each run's serial-1800 file, as K's withdrawn reading did (the fourth step review's H1): not
  matched in game time, the reference's window started about 24 s earlier. INTERPRETATION: open. Lane A's reserve (the banks' fallback of 1 where the traced V is positive and the cells' near 0) would make the
  reference brighter, as on the near cliff; so would the taps. Block U (block K's arms at the Road's held view, two repeats) separates them.

#### The readers' fourth step review (a fresh Opus, 2026-12-07, `5926d9abb..f66301c9a`): 1 high, 3 medium, 4 low

- H1, `--frame t+<s>` compared nothing at one game time (a serial anchor reached at other times, cumulative windows of other spans; K's
  and T's readings on it): the reading withdrawn above; each picture's game time logged (`world_picture_time`, `7280ea170`), the
  pictures taken at the same game times by `world-pictures-game.flag` (`78004adc7`), `Analyse-T7K.py --game` reads window sums between
  two game times after the hold, UNMATCHED beyond `--tolerance`.
- M1, « 974 against 1574 path frames » the state rows' counters at other calls: the records corrected with the controller's frames and
  the files' times; the runner's PATH line names its row's call. M2, file times taken for game time: dropped (NativeSimulationTime's now
  logged). M3, m30's boxes printed at another view: the boxes at m30 alone, `--view` in the header and usage.
- L1, UNMATCHED on every pair that uses the pick. L2, picks before the hold: only pictures after the last capture. L3, the runner's two
  stale comments. L4, the files' times: no longer used.

#### The game-time pictures' step review (the fifth, a fresh Opus, 2026-12-07, `f66301c9a..b75a3de14`): 0 high, 2 medium, 5 low

- M1, « the medium's and the effects' clocks »: the medium's wind, dust and motes phase and the shaders' FC_GlobalTime follow
  NativeSimulationTime (through the scene's copy); the effects step on the engine's dt and the GPU particles on theirs, not aligned by
  it (the bonfire's flames among them): said in 02's comment and the reader's.
- M2, a restart of the sums between the two picks went undetected: a pixel is kept only if its count at t2 exceeds the serials between
  the picks.
- L1, the logged time the global clock's, not the drawn scene's: `world_picture_time` gives both (`game_s`, `scene_s`). L2, no row for
  the flag: a `native_test_flag` row, the runner's GAMETIME line fails an arm without it or with fewer than two timed pictures.
  L3, the SUMS comment reworded. L4, the sun's share's signs in the record corrected (+0.008, -0.030, -0.008). L5, a game-time
  picture inside a burst: never inside one.

#### Its step review (the sixth, a fresh Opus, 2026-12-07, `b75a3de14..f9af7fe2e`): 0 high, 0 medium, 7 low

- L-a, the reader matched on `game_s`: it matches on `scene_s` (the drawn scene's) when present and prints each pick's gap. L-e, the
  runner counted every timed row: only those with their sums file, after the last capture when the camera is held (as the reader).
  L-f, the reader's header: one sentence on the clocks, the cap of 8 pictures named.
- Left until 02 and 22 are next touched (comments and rows only, the slot's build `build-t7d7` is `f9af7fe2e`'s): L-b « a tick or more
  older » is « the same or older »; L-c the flag's row says on without `world-pictures.flag` (the runner's count fails such an arm);
  L-d `step_s` a copy of `kPictureGameStep`; L-g a step crossed in a burst comes after it (logged with its time), a redundant test, and
  `%.4f` unbounded for an absurd finite clock (realistic values use about 110 of 192 bytes).
- The sun's share's signs: from `evidence/I-0149/artifacts/t7k-d3-frames.txt` (`--frame` 1800, 2100, 2400: +0.0081, -0.0297, -0.0081).

### Blocks K and U again, at one game time (2026-12-07 21:09 to 21:36, `build-t7d7` from `f9af7fe2e`, `-NoSer`, tag d7)

Twelve runs, every one clean (exit 0, no fault, saves restored by hash), no frame refused the medium; `world-pictures-game.flag` on in
each, 5 timed pictures with sums at m30 (game 30 to 70 s), 5 to 7 at the Road after the hold (every U arm held one capture, none
re-armed; the views within 0.0042 on the largest float, `ptwitref` 1.7 px off `ptwit` for the far points, 4 px at 1 m of depth: captured 10 s of wall time after arming,
an earlier game time in the slower arm, the third merge's M1). Each picture lands within 0.05 s of its 10 s step; `scene_s` equals `game_s` in every row.
Readings `Analyse-T7K.py --game` (`evidence/I-0149/artifacts/t7k-d7/`: the outputs and maps, `k-game-50-70.txt` and `k-game-30-70.txt`
added at the merge's reviews); each pair's picks within 0.05 s. The figures are the means of the pixels' nets (the reader's `stats`).

- OBSERVED, K at m30, the window 40 to 70 s (the window from 30 s holds no pixel: the still sums start after it): in the patch's box
  the whole (T7a minus the reference) -0.011, the sun's share -0.004, the taps' -0.007; the control box -0.003; the frame -0.004; the
  repeats' floors +0.001, +0.004 and -0.001 in the patch. The window 50 to 70 s: -0.011, -0.003, -0.008, the floors under 0.001.
- INTERPRETATION: compared at one game time, T7a is not above the reference on the wet floor: block F's red patch (+0.039 at serial
  2400) most likely came from comparing the slower reference at a later time (the window sums against sums from the still view's start
  changed at the same time, not separated; block K d3 at serial 2400 gave +0.033). In the patch T7a sits about 1 point of DS3's leg below
  the reference, most of it the taps' (6 against 32), above the repeats' floors, small; the cells' sun visibility's third is at
  `ptwitrefsun`'s own floor in the 40 to 70 s window (-0.0044 against +0.0036), above it in the 50 to 70 s window only.
- OBSERVED, U at the Road (held), the window 40 to 70 s, the frame (the boxes are m30's): the whole -0.026, the sun's share -0.005,
  the taps' -0.021; the floors -0.001, 0.000 and 0.000 (p50 0.020 to 0.024, written before the APART rule: `ptwitrefsun`'s repeats are
  0.68 px apart at 1 m, APART, so its spread is not read). The window 50 to 70 s: -0.023, -0.006, -0.017. On block
  T's statistic (`Read-I149T7Witness.py`, the forward-lit pixels together, the integrity review's recount on the 40 to 70 s window):
  `ptwit` +0.336, `ptwitrefsun` +0.335, `ptwitref` +0.351, the whole -0.016, the sun's share +0.001 (a hand reading, its output not
  stored). Maps: the sun's share red on the far
  castle (T7a's cells let more sun there than the traced rays) and in pockets by the player's feet. The per-pixel spreads and the taps'
  map are not read: `ptwitref`'s held view is 1.7 px off for the far points (4 px at 1 m of depth), and a 1 px shift of one run against
  itself gives spreads of their size (the final review's measure, not stored in `evidence/`). The means are unchanged by a whole-picture
  shift of 0 to 2 px (the same measure, not stored; the 2 px bar was placed after U d7's 1.65 px was known), which covers the far points' 1.7 px; the near ground's pixels move more (4 px at 1 m of depth), a part of the means not
  tested. The sun's share's pair is 0.05 px apart for the far points (0.28 at 1 m): its far castle's map is read.
- INTERPRETATION: at the Road T7a's in-scatter on the specular legs is below the reference's, 2.6 points of DS3's leg on the mean of
  the pixels' nets, 1.6 on the forward-lit pixels together (a hand count, not stored), nearly all of it the taps' count (6 taps a leg against 32), with a local
  excess of the cells' sun on the far castle. Block T's « +0.40 against +0.54 » was unmatched in time and overstated it. Lane A's reserve (the banks' fallback of 1 in the
  reference) is not what makes the reference brighter here: the sun's share is small and of T7a's sign elsewhere than the castle.
- L at m51glass did not run: the runner has no save for m51glass (`m51glass skipped: no save`, its ERROR row). A held glass view needs
  the m51 save (Run-R7aGi's `-ExtraSaves`) or another view whose settled camera faces glass.

### The SER soak and L at m51glass (2026-12-07 21:36 to 21:54, `build-t7d7`)

- OBSERVED, block P (`-Arms pt -Repeats 3`, SER on, 300 s at m30, tag d7): three clean runs (exit 0, no fault, no crash dump, saves
  restored), path_ser made in 343, 507 and 374 ms, 9966, 9354 and 9361 dispatches. With block P's four earlier runs, seven 300 s SER runs
  clean since the NVIDIA driver 621.47; the hang's cause is still not established (a driver fix is plausible, not shown).
- OBSERVED, L at m51glass (tag d8; the first try, d7, skipped: the runner had no m51 save, added in `5077918ad`): `ptmed` ran clean,
  `glass_frames` 697, but the follow camera changed object twice after the teleport (4 captures, the last at serial 3919) and no picture
  came after the last capture: the arm refused (the runner's ERROR row), `ptwit` not run. The teleport did not hold the body
  (`witness_teleport_released` at the arrival, -482.6, -114.4; the last capture's view there, capture 2's at the glass, -394.7, -49.8,
  the final review's L9): a hold armed once would freeze a glass view far from the player. A held glass view needs a teleport that
  holds or a save that arrives facing glass.

### Before the third merge (lane B's third thread, 2026-12-07 22:00)

- `main` (`fdf4048cb`, lane A's suite 11) merged into the branch without a conflict (`a07410b4b`).
- The optimisation pass, read over the branch's additions (`git diff main...HEAD`): every new path is a bounded run's test tool behind
  its flag (`world-pictures-game`, `camera-hold`, `rt-path-medium-ref-sun`) or the reference arm's banks' sun (one multiply and a
  divide a tap, the reference alone); no duplicate path or repeated work. In the default frame two traces remain: the selected
  frame's serial stored (`world_picture_serial`, one relaxed atomic store a frame) and the follow camera's update called through a
  wrapper (one call). Left: at a game-time picture the simulation clock is read twice under its lock (the cadence, then the row), one
  picture each 10 s in a test run.
- The documentation cleaned: STATE's rows, ROADMAP 12.3 and its lane row, the investigations index, RESULT.md's T7 line and index;
  `Test-Project`: no STATE warning; ROADMAP's size warning was on `main` before the branch (the branch shortens it),
  `Build-GameBootstrap.ps1`'s too.

### The third merge's reviews (the final tree `ca20ad6cf` on `main`'s `fdf4048cb`)

The final review (a fresh Opus, xhigh): 0 high, 3 medium, 12 low listed (its summary says 11). Criteria 1 to 5 and 8 held in the code;
6 and 7 not met.

- M1, the hold captured on the wall clock: the slower arm held an earlier state of a camera that turns by itself (`ptwitref` at the
  Road about 1.4 px off in pitch), unseen by the runner's raw-float check: the hold now captures 10 s of game time (NativeSimulationTime)
  after its arming, armed again when that clock restarts, its rows giving the game time; the runner compares the held views in pixels
  (APART above 0.25 px, DIFFER failing the arm above 2 px: the merge fixes' step review below); U's per-pixel spreads and the taps' map withdrawn above,
  the means kept (a shift of 0 to 2 px leaves them).
- M2, the GLASS line never failed and counted every frame: it counts `glass_frames` grown since the last capture and fails the arm at 0;
  block L's views m37glass alone (L10).
- M3, block F's figures stood as current: said to be at one serial, the game-time reading beside them; RESULT.md's line rewritten.
- L1, the optimisation pass's « default frame unchanged »: corrected (an atomic store a frame and a wrapper call; left). L2, the game-time
  flag said on without `world-pictures.flag`: refused without it (the sixth step review's L-c); `camera-hold`'s accepted row is its own
  `camera_hold` (left, the runner reads it). L3, block T's reading marked withdrawn. L4, the summaries' « was a comparison at different
  times » now « most likely », the index's figures the frame's and the Road's, T4 partial kept. L5, RESULT.md's tense. L6, the soak's
  dispatches (about 7900 to 10000) and length (three more 300 s runs, not a longer soak). L7, the outputs stored. L8, the sun's share
  at its floor in one window: said. L9, m51glass: the teleport did not hold the body, said; no hold armed once. L10, block L's views and
  the header's second T. L11, lane B's brief's `resume-thread` restored. L12, 02's comment on `scene_s`; `Analyse-T7K.py` leaves a run
  without pictures out and goes on; the clock's second read left (a test run's).

The integrity review (a fresh Opus): 0 high, 0 medium, 6 low. L1, the dispatches' range; L2, the K outputs stored
(`k-game-50-70.txt`, `k-game-30-70.txt`); L3, the Test-Project sentence corrected; L4, « most likely »; L5, the sun's share at its floor;
L6, the statistic named (the mean of the pixels' nets) and block T's luma-weighted figures added: all answered above. Trivial ones:
Fisher's p one-sided and two-sided; `ptwitref`'s 0.0042; block S's pre-run crops are scratch (block J's are stored): left.

#### The merge fixes' step review (a fresh Opus, 2026-12-07, `ca20ad6cf..cd911887f`): 2 high, 2 medium, 5 low

- H1, block T stopped at its first arm: the GAMETIME count wanted sums files, which `pt` and `ptmed` never write: a witness arm's
  timed pictures counted with their sums, another arm's with their display picture (the sheet's).
- H2, the GLASS count took the last state row before the capture as its base, so m37glass's flat count after its capture passed: it
  counts the growth between the first state row after the last capture and the last one (two rows at least).
- M1, the pixel measure under-counted (the largest component, the centre's rate): `Get-ViewApartPx`, each row's and the position's change
  as a vector length (the position seen at 1 m) at the side edge's rate f / cos²(hfov / 2), the field of view's and the aspect's change at
  the side edge (replaced at the second review below, its figures there). The bar: above 0.25 px APART (the arms' means compare, not their per-pixel spreads or maps: a shift
  of 0 to 2 px left U's means unchanged), above 2 px DIFFER fails the arm.
- M2, the sheet judged framings on the raw float: it uses the same measure (`view_apart_px`), 0.25 px by default.
- L1, the sheet's off-time note named pt and ptmed whatever `--arms`: the arms named. L3, two armings without a row: `camera_hold_armed`
  at every arming (`clock` for the clock's first value or restart), each with its game time. L4, the reference view: the first arm whose
  hold passed (an arm rerun alone has none: said in the runner). L2, the picture's size a constant (1080, 1920x1080): left, every
  capture so far is that size. L5, the game-time hold is not yet measured: the next held slot is its test (its APART and DIFFER lines).

#### The merge fixes' second step review (a fresh Opus, 2026-12-07, `cd911887f..c3e77c3f3`): 0 high, 1 medium, 4 low

- M1, the side edge's rate under-counted the corners (up to 1.2 times for a rotation, 1.15 for the field of view): the measure now
  projects a 5 x 5 grid of the picture's points (corners and edges) at 1 m and 100 m along view A's rays through both views and takes
  the largest distance (PowerShell and Python alike, identical views 0). On U d7 at the Road: `ptwitref` 3.97 px (r1) and 3.77 px (r2) off
  `ptwit`, `ptwitrefsun` 0.28 and 0.50 px, `ptwit`'s repeats 0.16 px, `ptwitrefsun`'s 0.68, `ptwitref`'s 0.29 (`Analyse-T7K.py` now prints
  each pair's). These figures are for points at 1 m of depth: the third step review below splits them by depth.
- L1, the GAMETIME comment. L2, the reference arm's guard: a later failure ends the slot (the throw), said. L3, both repeats given
  (above). L4, framings compared within a slot only: `Analyse-T7K.py` prints the held views' distance on every pair and marks APART
  above 0.25 px.

#### The merge fixes' third step review (a fresh Opus, 2026-12-07, `c3e77c3f3..7690ad4db`): 0 high, 2 medium, 3 low

- M1, every figure and bar rested on a fixed 1 m depth (no depth of the picture logged): two distances, each the larger of both
  directions, far (the points at 100 m of depth: rotation and lens) and near (at 1 m of depth: a near object's parallax). The runner
  fails an arm whose far distance passes 2 px (DIFFER) and marks APART above 0.25 px for either (`dca52a411`, before the slot d10);
  `Analyse-T7K.py` and the sheet print both. On U d7 at the Road: `ptwitref` 1.65 px far and 3.97 px near off `ptwit`, `ptwitrefsun`
  0.05 and 0.28, the repeats' floors 0.02 to 0.07 far and 0.16 to 0.68 near. The Road's means read again as measured for the far points
  (within the 2 px over which a shift left them unchanged), the near ground's part untested (above).
- M2, the 4 px without its depth and the stale 1.4 px: every figure now with its depth (above). L1, the grid's small under-count and its
  asymmetry: the readers take the larger of both directions (the runner's after the slot: its script is not edited while it runs).
  L2, « along their rays »: « of depth ». L3, the APART pairs' maps: named `-apart`; the sun share's map read for its far points.

### Block T on game time (2026-12-07 22:41 to 23:03 Paris, `build-t7d10` from `c3e77c3f3`, `-NoSer`, tags d10 and d10b)

The thick-fog views with the camera held 10 s of game time after its arming and the pictures every 10 s of game time; log `runs-t7.log`,
no fault, every save restored.
- `farronsw` (tag d10, 180 s): `pt`, `ptmed`, `ptwit` pass; the held views against `pt` 0.05 px far and 0.10 px at 1 m (`ptmed`), 0 and
  0.01 (`ptwit`); `ptwitref` 0.17 and 0.25 but one picture after its hold (its game clock at about a third of the wall's: refused, the
  path rows' arm check). Observed (`t7-fog-d10/farronsw-g60.png` to `-g100.png`, `pt` against `ptmed`; pairs at 0.00 to 0.05 s of game
  time apart): the camera sits in a tree's roots; the near root is opaque in `ptmed` and hides the player, dithered see-through in `pt`
  and `ptwit` (mean |Δ| 15.2 of 255 at 80 s, `ptmed` against `ptwit` 16.5). `ptwit`'s picture is not the medium's: the witness draws its
  map over the specular legs (L2 above; the blue over the frame is its colour, as `woods`'s red ground in block T d11 shows), so `pt`
  against `ptwit` (mean |Δ| 9.8 to 10.4) is no measure of the medium (a first reading of it as « a blue in-scattering » withdrawn).
  Interpretation (not shown): the root's fade is DS3's camera-to-player occluder fade, driven by the free camera beneath the hold,
  which the hold does not fix. The only medium pair here (`pt`, `ptmed`) differs by the fade: not a sheet for Thomas.
- `roadwoods` (tag d10b, 180 s; Crucifixion Woods' bonfire start teleported from the Road's save, 200 m off): every picture after the
  teleport is the same black frame (mean 3.73 of 255, the HUD only) in `pt` and `ptmed`, as in block W tp's `ptwit` without the hold
  (`i149-t7wtpr1-ptwit-roadwoods-gi`, 11:07). The hold captured the arrival view before the teleport and no `camera_hold_armed` row
  follows it (`farronsw` re-armed on the next line): Hold was no longer reached (INFERRED: the follow camera's update not called after
  this teleport; not read). `ptwit` failed SUMS (median 3: the sums restarted). The runner passed `pt` and `ptmed`, its HOLD check
  blind to a teleport after the capture: since `4bc9fe524` a witness teleport applied after the last capture fails the arm
  (TELEPORT-AFTER-HOLD). `roadwoods` stays for the record; the next slot takes `woods`, the same bonfire from its own save
  (Shebang's iota m33, Run-I149T4's `m33swamp`: an open view of the woods in mist, T4 slot d), block T's default views now
  `woods,farronsw`, `ptwitref` in its own run of 480 s.
- The runner's held-view distances are now the larger of both directions (the third step review's L1, `2de985158`).

#### The tools' step review (a fresh Opus, 2026-12-07, `7690ad4db..461df7386`): 0 high, 3 medium, 4 low

- M1, the readers took pictures the runner refuses: `Analyse-T7K.py` and `Make-I149T7FogSheet.py` now leave out (or stop on) a run with
  a re-arm after its last capture or a witness teleport applied after it (`hold_refusal`, the runner's two refusals); d10b's roadwoods
  is refused (TELEPORT-AFTER-HOLD).
- M2, the readers ignored DIFFER: a pair whose far distance passes 2 px prints « DIFFER: nothing compares » and no figures or map;
  the sheet stops on it.
- M3, block T's `ptwitref` at 180 s would end the slot at the first view: block T's `armSeconds` gives it 480 s (the ARM line names
  each run's seconds).
- L1 the header, L2 the distance's comment (depths along the forward axis, one at a time), L3 the readers' distances at the runner's
  1080 lines whatever `--size`, L4 the teleport line's wording and one read of the journal per held arm; the sheet's usage names `woods`.
  Checked on the evidence: the sheet refuses d10b's roadwoods and draws farronsw; `Analyse-T7K.py` on U d7 prints the same pairs as before.

#### Its step review (a fresh Opus, 2026-12-07, `461df7386..7ff7f05be`): 0 high, 1 medium, 5 low

- M1, a held run that never captured was read whole: both readers refuse it (HOLD NONE: the hold's start row, no capture), and
  `Analyse-T7K.py` skips a pair with one held view only.
- L1, APART printed the spreads and wrote the map: under APART only the means are printed and no map is written. L2 the runner's
  teleport comment (« no capture since »). L3 a hold row that does not parse refuses its run (JOURNAL) instead of stopping the reader.
  L4 a refused or DIFFER view loses its row, not the sheet. L5 (the journal read three or four times by the readers) left: a few
  seconds a run. Checked: d10b's roadwoods left out, farronsw drawn, U d7's APART pairs print their means only.

#### The reader fixes' step review (a fresh Opus, 2026-12-07, `7ff7f05be..d4dd42db4`): 0 high, 2 medium, 5 low

- M1, « the runner's HOLD refusals » claimed more than the readers copy: they now refuse a capture row without its serial too (NO
  SERIAL), and their docstrings name what they do not copy (fewer than three pictures after the capture, a held block's run without the
  start row, DIFFER against the slot's first arm: the runner's log holds those; the readers' DIFFER is the pair's own).
- M2, `Analyse-T7K.py --frame` read a held run at a serial before its hold: such a run is left out.
- L1 the sheet checks the refusals before the capture rows (HOLD NONE and JOURNAL reported as such); L2 the views left out are named on
  the sheet; L3 a missing journal refuses its run (NO JOURNAL) instead of stopping the reader; L4 the repeated reads left (above);
  L5 maps written by the earlier version stay in a reused `--maps` folder: a new folder per reading. Answered without a further round
  (reader-only and comment-level: the step reviews of a reader's wording do not run dry). Checked: U d7 `--frame 1500` leaves out every
  held run (captures at 1630 to 1729), a sheet asked for `farronsw,woods` draws farronsw and names woods as left out.

### Block T at `woods` (2026-12-08 01:19 to 01:36 Paris, `build-t7d10`, `-NoSer`, tag d11)

Crucifixion Woods' bonfire start from its own save (Shebang's iota m33, the teleport 0.3 m), the camera held 10 s of game time after
the teleport's arming, pictures every 10 s of game time; log `runs-t7.log`; four runs, no fault, every save restored; `pt`, `ptmed`,
`ptwit` 180 s, `ptwitref` 480 s (its own seconds, block T's `armSeconds`). Held views against `pt`: `ptmed` 0.07 px far and 0.13 px at
1 m, `ptwit` 0.15 and 0.29 (APART), `ptwitref` 0.02 and 0.12; every arm passed its checks (SUMS medians 1805 and 1222 frames).
- The sheet (`artifacts/t7-fog-d11/woods-sheet-t7a.png`, `Make-I149T7FogSheet.py`: `pt` against `ptmed` at game 60, 80 and 100 s, the
  pairs 0.00 to 0.02 s apart): an open view of the woods in mist with light shafts. Observed: mean |Δ| 0.93, 1.09 and 1.07 of 255,
  signed +0.06 to +0.23; in a box of mist and trees above the player (a hand-drawn box, not stored) 0.97 to 1.48, signed +0.02 to +0.06; the 99th
  percentile 7 to 8 (recomputed by the integrity review: 8, 7, 8; not stored); the difference map shows grain over the frame, the player's outline and the bonfire's flames. No run-to-run floor was measured
  (one run an arm; `ptwit`'s picture carries the witness's map, not a floor). Interpretation (not shown): at this view the medium on
  the specular legs changes the final picture at about the level of the integrator's noise; its look is Thomas's to judge (D-0181).
- T7a against the reference (`Analyse-T7K.py --game 60,100`, `artifacts/t7-fog-d11/k-game-60-100.txt`, picks 0.00 to 0.03 s off):
  the whole (`ptwit` − `ptwitref`) mean −0.0356 of the pixels' nets, T7a 3.6 points of DS3's leg below the reference; held views APART
  (0.17 px far, 0.37 px near): the means only; one run each, no floor, no sun or taps split (no `ptwitrefsun`).
- `ptwit`'s display at `woods` shows its map's red over the ground: the witness's pictures are never the medium's (block T d10's
  farronsw reading corrected above).

### Blocks G and D (2026-12-08 01:58 to 02:12 Paris, the whole PC, `build-t7d10`, D's base `build-t6b7`, tag d11)

The cost at m30 (still camera, 1920x1080, the PT level, `rt-gpu-measure.flag`, SER on as by default; two repeats an arm; every
`baseline.json` with `measure` and `debug_layer_disabled` true; Thomas's Ghidra window open and idle, 0.01 s of CPU in 5 s (read by hand, not stored); no
build, no agent). Every window in `artifacts/t7-cost-d11/windows.txt`; `cost.txt` is `Analyse-T4-Cost.py`'s reading (the first window
dropped), which keeps warm-up windows (`ptmedgpu` r2's 11.16 ms at serial 2400; `basegpu` r1's 12.36 and 10.73 at 3000 and 3600).
The rule read (the final review's M2): each run's last two windows, steady in every run (within 0.2 ms of each other on the
integrator), weighted by frames; times in ms, observed.
- G, the medium (`ptgpu` against `ptmedgpu`, the default `K` = 6): the integrator's zone (`rt_reflect`) 8.74 and 8.69 against 9.19
  and 9.30 (+0.45 to +0.61), the frame 19.65 and 19.58 against 20.10 and 20.22; every `ptmedgpu` window above every `ptgpu` one;
  this rule reads `ptgpu` at serials 3600 to 4200 and `ptmedgpu` at 3000 to 3600, not the same points of the runs. At matched serials
  (3000 and 3600 for all four runs) `ptgpu` reads 8.635 and 8.66: +0.53 to +0.67; under the first rule written (serial >= 3000, dropped
  because `basegpu` r1 still warmed up at 3000 and 3600) +0.52 to +0.65 (`windows.txt` holds all three). The figure: 0.45 to 0.67 ms
  across the readings, 0.53 to 0.67 at matched serials;
  `rt_fog` +0.02. Inside DESIGN-T7 §9's estimate (0.3 to 0.8 ms, INFERRED there).
- D, the default programmes (`basegpu`, T6's module, against `ptgpu`, this tree with the medium off): the integrator 8.62 and 8.60
  against 8.83 and 8.68 (+0.06 to +0.23), the frame 19.63 and 19.60 against 19.71 and 19.57; the repeats 0.02 and 0.15 apart.
  The two modules differ by everything merged since T6 (lane A's fog among it), not only `FogLeg`: the difference is not attributed
  (`rt_fog` 2.47 against 2.35 likewise). Eight more SER runs without a hang (short ones: about 4100 frames each).

### Block L at m37glass held on game time (2026-12-08 02:20 to 02:23 Paris, `build-t7d10`, `-NoSer`, tag d11)

`ptmed` ran clean (restored) and was refused by the runner: the hold re-armed by the teleport and captured at serial 2625, but
path_glass's `glass_frames` stayed at 275 over the seven state rows after the capture (GLASS TELLS-NOTHING): the held arrival view
of m37's player start has no glass in it (as at block L d4). `ptwit` not run (the refusal ends the slot). A held glass view needs a
teleport whose camera faces the glass (a point and a heading chosen on m37's or m51's MSB): the next thread's.

### The fourth merge's final review (a fresh Opus, xhigh, `main...28368b2e5` on `main`'s `fdf4048cb`): 0 high, 5 medium, 8 low

- M1, nothing shows the hold was still applied at the pictures used (`camera_hold_state` every 3600 held calls: none in the 17 held
  runs; Hold stopped silently at roadwoods): OPEN, the next thread's first step before any held reading is built on: a state row at
  each world picture with the held calls and the serial, the runner and readers requiring held calls to grow up to each picture used.
  The held readings above stand as the pictures show them (the `woods` pictures after the hold are one framing), not as proven.
- M2, the cost's derivation (« the windows both arms share » was false; the 11.2 ms window was the first, not the last; D's 0.54 a
  warm-up): one rule stated and applied to every run (the last two windows), every window stored (`t7-cost-d11/windows.txt`), the
  figures restated (G +0.45 to +0.61 ms, D +0.06 to +0.23 not attributed: the base differs by every merge since T6), DESIGN §9 too.
- M3, « the medium moves the picture by about 1 of 255 »: restated as « `pt` and `ptmed` differ by about 1 of 255 », no floor, the
  player's outline and the flames included, not attributed to the medium (here, RESULT.md, STATE).
- M4, the summaries' figures without their kind and the Road's « 1.6 » without a stored file: the kinds and the APART caveat written in
  « Where T7a stands », RESULT.md, STATE and the investigations index; « 1.6 » dropped from them (its hand count not stored).
- M5, the `woods` sheet presented as DESIGN-T7 §8's: §8's sheet listed open (its witness views, the reference's picture, x 8, the
  cost), the `woods` pictures named a still mist view.
- L1 (the clock restart seen only before a capture; « a load » wrong; hold-sky-time with camera-hold unguarded), L2 (the readers do not
  refuse fewer than three pictures; the sheet draws an APART pair's difference tile), L3 (a sums restart between the used pictures
  caught by the reader only), L4 (three copies of the refusals and the distance): OPEN with M1, the same tools. L5 `roadwoods` kept
  selectable with its comment (black from the Road's save), for the record. L6 the stale lines: « Where T7a stands » redated, STATE's
  rows (« Updated », the active workstream naming T7a), the index row, « The tools » pointing to what superseded it. L7 T d4's
  per-pixel figures: « Where T7a stands » now reads its means only. L8 22_setup's refusal reason without `original-unlock.flag`:
  left (a row's wording, no behaviour).

### The fourth merge's integrity review (a fresh Opus, `main...aa0120b14`): 0 high, 1 medium, 5 low

- M1, the cost's rule chosen after the data, its windows not at matched serials, the dropped rule not said: the three readings written
  in « Blocks G and D » (last two windows +0.45 to +0.61, serial >= 3000 +0.52 to +0.65, matched serials +0.53 to +0.67), stored in
  `t7-cost-d11/windows.txt`; the summaries give 0.45 to 0.67 ms, 0.53 to 0.67 at matched serials (here, RESULT.md, DESIGN §9, STATE,
  the index).
- L1, the Road's 2.6 cited to m30's file: now `u-game-40-70.txt` with its window (2.3 on 50 to 70 s).
- L2, the 2 px DIFFER bar placed after U d7's 1.65 px was known, its shift test not stored: both said where the bar is read (block U);
  the stored shift test goes with M1's tools in the next thread.
- L3, figures without a stored file (the U `Read-I149T7Witness.py` reading, the Road's 1.6, the `woods` box and p99, the Ghidra CPU):
  each marked a hand reading, not stored.
- L4, STATE and the index dropped the caveats: « one run, no floor (Woods); the hold unproven at the pictures » added to both and to
  RESULT.md's T7 line.
- L5, `ptwitrefsun`'s floor spread from an APART pair: marked, not read.

### The merge (2026-12-08, on Thomas's « Fusionne » in the thread)

Merged into `main` (`b69e316eb`, `--no-ff`), Test-Project PASS from the main checkout; the disk rotation (`Clear-DiskCache.ps1 -Apply`):
1.0 GB, 8 build folders older than 48 h, C: 11.6 GB free; the launcher's module rebuilt; the start check passed (to the world, no refusal, restored). T7a stays partial behind
`rt-path-medium.flag`: its rest in « Where T7a stands », for lane B's next thread.

Thomas's eye on the `woods` sheet (relayed by the coordinator, his words cited, 2026-12-08 03:08 Paris): « Oui j'ai vu dans le bois, c'est
pas mal, notamment celle du milieu »; asked which, he answered in the thread (2026-12-08 05:14 Paris): « Je parlais de la rangée du
milieu », the row at game 80 s, both arms (`pt` and `ptmed`). His eye likes that moment of the view; it names no preference between
today's picture and T7a's (the two differ by about 1 of 255 there), so it is not a judgment of the medium on the specular legs.

## Lane B's fourth thread (2026-12-08, from 03:30 Paris, branch `claude/b-i149-t7e` from `main`'s `262f1fae1`)

### The hold proven at each picture (`ccf53a049`, `build-t7e1`): the fourth merge's final review M1, L1 to L4; its integrity review L2

- M1: each `world_picture_time` row carries camera-hold's state as its frame is handed on (`hold_capture`, the capture held, 0 while none;
  `hold_calls`, the held calls since it; `hold_serial`, the world serial at the last one) and the GI mean's restarts so far
  (`mean_restarts`). `T7Hold.py` (one copy, L4) reads a run's pictures after its last capture only if at each one the capture held is that
  last one, the held calls grew since the picture before (since the capture for the first) and the last held call came at most
  `HOLD_GAP` = 3 world frames before (the frames in flight between the camera's update and the picture's hand-over: INFERRED, the gaps
  printed by the runner's HOLD line). The runner (HOLD, GAMETIME), `Analyse-T7K.py` and `Make-I149T7FogSheet.py` read through it. Runs of
  earlier builds are refused (NO HOLD STATE): every held reading above (blocks T, U, L d4 to d11) stays as it was written, unproven.
- L1: the clock going back after a capture now re-arms the hold (a `camera_hold_armed` row, the runner's RE-ARMED); « a load » dropped from
  the comment (the restart's cause is not established); camera-hold refused beside `hold-sky-time.flag` (a row naming it).
- L2: at least three pictures after the capture in the readers too; the fog sheet draws no difference map for an APART pair.
- L3: with the sums, no GI mean restart between the first and the last picture (the restarts as the frame is handed on; the frames still
  in flight are not counted, so the readers' per-pixel restart check stays).
- Integrity L2, the APART bar's shift test stored: `Analyse-T7K.py --shift 1,2` on block K d7 at m30 (game 40 to 70 s,
  `artifacts/t7-hold-e1/shift-test-kd7-m30.txt`): moving one run's map by 1 or 2 px (right, down, both) moves the frame means by +0.0001 to
  +0.0004 (observed), against the whole pair's -0.0037 and the floors' +0.0001 to +0.0004 (U d7's runs, older than the hold state, are now
  refused by the reader: the test was run on K d7's unheld runs).

#### Its step review (a fresh Opus, 2026-12-08, `262f1fae1..ccf53a049`): 0 high, 2 medium, 8 low

- M1, the clock seen going back only below the capture (or arming) time, and nothing checking the pictures' game time increasing: fixed
  (`0db9b66da`): the clock's last value kept, any step back re-arms (before and after the capture); T7Hold refuses a clock not strictly
  increasing over the pictures.
- M2, the sums' restarts checked over every picture after the capture (block K d7's cameras restart the sums 12 to 21 frames before their
  first picture: a slot could end on a clean window): fixed: in a held run over its pictures after the capture, in an unheld run only
  between the two pictures a reader uses (`restarts_between`); the runner's GAMETIME no longer checks an unheld run's restarts.
- L1 the hold-sky-time wording (the clock pinned at the frozen holds jumps, it does not stop the capture) and a stale comment: fixed.
  L2 old unheld rows passing the restart check with no data: refused (NO RESTART STATE) unless a reader asks for the legacy reading,
  then said on its line (older runs stay re-readable). L3 a run whose camera-hold.flag was refused read as unheld: refused. L4 the
  three atomics read without a consistent order: the capture published last (release), read first (acquire). L5 `HOLD_GAP` 3 not
  measured: left, the first slot on `build-t7e2` measures the gaps (printed in the HOLD lines) before the bar is relied on. L6 the bars
  in three places, `APART_PX` unused, the APART tile's mean |diff|: the bars in T7Hold alone (the runner reads its differ and apart),
  the sheets never above them, the tile's signed mean only. L7 a negative `--shift`: refused. L8 leftovers: removed (the readers' alias
  and imports); the journal read several times a check, harmless, left.

### The held view aimed and block E (`0db9b66da`, `build-t7e2`)

- `camera-hold-aim.txt` « x y z » (the MSB frame) beside the module, read once at Install: each captured held view turned toward that
  point (position, lens, handedness kept; right level; refused near the vertical); the capture row says `aimed` or `aim_refused`. The
  runner writes it beside the arm's module for a held block at a view of its `$aims` table and removes it after the run and at the slot's
  start. m37glass's point (710, -100, -1062): between m37's lower window row (`m010060_3001` to `_3003`, -106.2 m high, z -1060.2) and the
  `m010085` row, read from m37's MSB with SoulsFormats; the arrival view's capture faced +x, away from the hall (block L d11).
- Block E (DESIGN-T7 §8's sheet, `Make-I149T7Sheet8.py`): `pt`, `ptmed`, `ptwit`, `ptref` at m30 (the wet floor), the Road's arrival
  view (a floor under the banks) and m37glass (aimed), held, pictures at game times, `ptref` 480 s, -NoSer; the glass check at the glass
  view.

#### Its step review (a fresh Opus, 2026-12-08, `ccf53a049..0db9b66da`): 0 high, 3 medium, 9 low

- M1 the §8 sheet measured each held view against `pt` alone, not the pair each map draws (ptmed against ptref could be twice the bar):
  fixed: each map's own pair and the mask's run against both of its runs, the row dropped on any far above DIFFER, each map withheld
  on its own pairs above APART.
- M2 nothing checked that the held view was aimed (an unparseable file or a refused aim gives unaimed pictures titled « tournée vers le
  verre »), and the aimed pictures' completeness (culling, the effects' sorting) unproven: the first two fixed in T7Hold, the one copy
  (`aim`: a run naming an aim refused unless its reader expects one, then unless its capture says aimed; a reader expecting a point
  refuses a run that read none, AIM NOT READ, which covers the unparseable file without a native row); the runner passes its point,
  the sheet `any` with the four runs' aims alike and its title from the aim. The completeness: block E's first run at m37glass is
  looked at and measured before the sheet is built on it (below).
- M3 `-NoSer` not required for block E with `-Arms pt,ptmed`: fixed (refused whatever `-Arms`); the sheet refuses a run without
  `no-rt-ser` in its `baseline.json` flags.
- L1 the setup refusal outside `hold_refusal`: moved in. L2 the `--frame` path's legacy reading unsaid: said. L3 `--shift` refused
  late: checked after `parse_args`. L4 APART rows' spreads on the console: removed (both sheets). L5 the drift row meaningless under the
  aim: said in its comment (it carries the turn). L6 the clock comment: corrected (suppressed ticks stop it; hold-sky-time makes it
  jump). L7 block L now aimed: said in its comment. L8 a killed slot's aim file picked up by another runner: every reader here refuses
  an aim it did not expect (Run-StartupTrace removes stale files before its launch, so it cannot list this one, which the runner writes
  just before). L9 a short file aborted the sheet: read inside the row's guard.

#### The fixes' step review (a fresh Opus, 2026-12-08, `0db9b66da..6888cf734`): 0 high, 0 medium, 6 low

- L1, L2 the sheet trusted any aim alike over its four runs and titled any aimed row as facing the glass; the docstring said every
  reader refused a stale aim: fixed: `aims.json`, the one table of the aimed held views (point and title), read by the runner and
  T7Hold (`aim_for`); the sheet requires each run's aim to be its view's entry (none for a view without one) and takes the title's
  words from it; the docstring says which readers refuse what. L3 the `--frame` path silent on unheld runs without restart state:
  said. L4 « the runner fails it » printed for an aim refusal the runner passes: not for them. L5 FogSheet aborted on a short file:
  read inside the row's guard. L6 T7Hold's users listed, `--aim` held to three values.
- `Check-I149AimedView.py`: an aimed held run's completeness (an object culled against the game's unturned frustum leaves the clear
  colour's black): the share of void pixels at each proven held picture against a 1 % bar, and a quarter-size still for the eye.

#### The aims table's step review (a fresh Opus, 2026-12-08, `6888cf734..4f4298b89`): 0 high, 3 medium, 5 low

- M1, M2 `Check-I149AimedView.py` named a control it cannot read (block L d4 has no picture rows) and called a void share below 1 %
  « COMPLETE » on an unmeasured premise: fixed: the premise is written as a hypothesis, the verdict is « no gross hole; not a proof »,
  the control claim removed; the proof of the aimed pictures' completeness stays open (the aimed view against a free camera at that
  pose), and the still is looked at. M3 the `--frame` path said « the per-pixel restart check alone », which it does not have: it now
  says « no restart check on --frame ».
- L1 T7Hold's docstring on the `any` readers: corrected. L2 `aims.json` unvalidated: `T7Hold.aim_for` validates each entry (three
  finite values, a title), the sheet reads it inside the row's guard, the runner validates the table before `-DryRun` returns (tested
  with a broken entry: refused). L3 `--aim` non-numeric or NaN: refused through `ap.error`. L4 Analyse-T7K and the fog sheet refused
  a rightly aimed run: they pass their view's point from `aims.json`. L5 the check's fixed size: taken from the file (1920x1080 or
  1280x720, else said).

### Block E at m37glass (2026-12-08 04:11 to 04:28 Paris, `build-t7e2`, `-NoSer`, tag e1; restoration ok each run)

- Observed (`runs-t7.log`): every arm held, its last capture armed by the teleport, no later re-arm, 5 or 6 pictures after it, the held
  calls growing at each, the last held call 1 world frame before every picture (HOLD_GAP's first measure: 1 at all 22 pictures, under the
  bar of 3); each capture aimed at (710, -100, -1062); glass_frames grew by 2400 (10200 for ptref) after the capture in every arm (block L
  d11: flat at 275); medium_frames 3640 (10840 for ptref), none refused; ptwit's sums a median of 1620 frames, one restart count (370)
  over its pictures. The held views against pt: 0.00 to 0.04 px far, 0.35 to 0.64 px at 1 m (over all six pairs 0.27 to 1.04; the per-call lerps, §3 D): every pair
  APART at the near bar, so no difference map, the means only.
- The aimed pictures (Check-I149AimedView.py): void 0.009 to 0.011 % against the 1 % bar in pt, ptmed, ptref (no gross hole; not a proof
  of completeness). Looked at (a still): the arches and pillars of the hall, pitched up, two large translucent light-shaft sheets across
  the middle and a tracery window at the lower right; the sheets' shapes differ between the arms (they move with time), so the arms'
  means mix their motion with the medium's effect.
- DESIGN-T7 §8's row (`Make-I149T7Sheet8.py --tag t7ee1 --views m37glass --game 60`): pictures at 60.0 s of game time in all four runs;
  the witness's mask covers 97.2 % of the picture (the forward leg fogged nearly everywhere in this hall: the mask is not a mirror's here);
  on it T7a − today -1.48 / 255, the reference − T7a +2.35 / 255 (means, APART). Interpretation (INFERRED): the medium darkens the
  specular legs a little here and the reference sits above T7a, as at the Road (block U); the light sheets' motion is not separated.
- Not run: block E at m30 and the Road (disk: 3.6 GB free on C: after the slot; the coordinator holds them until Thomas decides what old
  build folders go).

### The eye pinned (code, not yet built: C: under the 10 GB a build needs)

- Block E e1's near APART (0.27 to 1.04 px at 1 m) comes from the arms' held positions, millimetres apart (the per-call lerps at each arm's
  capture). `camera-hold-aim.txt` « x y z ex ey ez » now pins the held position to the eye as well (AimHeldView, written only when the
  aim succeeds; the camera_hold row carries `eye`), so that every arm holds one view to the rows' rounding; T7Hold, the runner and the
  sheet read the point and the eye from `aims.json` (m37glass: E e1 pt's position; the Road: U d7 r1 ptwit's, the point 50 m along its
  forward; m30: no held capture exists, its entry waits for one). E e1's m37glass runs (no eye) no longer match their view's entry: the
  slot is to be rerun on the new build.

#### Its step review (a fresh Opus, 2026-12-08, `4f4298b89..46317565d`): 1 high, 2 medium, 4 low

- H1 Analyse-T7K's `--game` path (`window`) still asked no aim, so it refused every aimed run: fixed: the aim resolved once in `main`
  and handed to both paths.
- M1 the eye pinned at any distance (m37glass's first capture, at the arrival 207 m away, was moved to the eye; the Road's eye came from
  an older build's wall-clock capture): fixed: the module pins only within 5 cm of the captured position (`eye_from` in the capture row,
  `eye_refused` beyond, the position kept); T7Hold refuses a last capture whose eye was refused or carries no distance; the Road's entry
  removed until a capture on the current build gives its eye (m30's likewise).
- M2 the Road's entry made the recorded T d4 and U d7 slots unreadable (they are refused anyway as NO HOLD STATE, an older build): the
  entry removed; for an older slot re-read, `--recorded-aim` on Analyse-T7K and the fog sheet reads each run with the aim it recorded,
  said on the line (E e1's m37glass runs).
- L1 `aim_for` checked the joined count only: point and eye parsed apart. L2 the native reader took trailing content: anything after the
  values leaves no aim. L3 the pinned eye makes `held_apart` read the written rows only: said in the module's comment (the pictures are
  the check). L4 the runner's comment on which blocks are aimed: corrected.

#### Its step review (a fresh Opus, 2026-12-08, `46317565d..b3f48b641`): 0 high, 1 medium, 6 low; the eye withdrawn, the pictures registered

- M1 the pinned eye hides the arms' own camera gap from every bar (the rows logged are the eye's; up to 10 cm between two arms within the
  5 cm bar would read 0 px), and no code compares the pictures in its place. Answered by measuring the pictures instead of pinning:
  E e1's displays phase-correlated tile by tile (6 x 4 tiles; T7Hold.picture_apart, sub-pixel by an upsampled matrix DFT; its selftest
  reads Fourier shifts of 0.1, 0.25, 0.5 and 1.414 px exactly, a 1 px roll as 1.000) sit within 0.022 px (pt against ptmed), 0.036 px
  (ptmed against ptref) and 0.11 to 0.13 px (against ptwit, 15 tiles counted of 24) of each other; the same run 10 s later 0.022 px (the
  floor); a picture of another view (pt before its last capture) counts too few tiles (None). The rows' « near » (0.27 to 1.04 px) was the
  parallax of an object at 1 m for positions about 0.4 mm apart, a ceiling no picture showed. The eye pin is withdrawn (the module back
  to `build-t7e2`'s source, `aims.json` without eyes) and the readers' APART bar reads the rows' far and the pictures' registration when
  measured (both display pictures, half the tiles at least), else far and near as before (T7Hold.pair_apart; Make-I149T7Sheet8.py,
  Make-I149T7FogSheet.py, Analyse-T7K.py at the pictures it uses).
- L1 `--recorded-aim` accepted any aim without comparing a pair's: each run's recorded aim printed, a pair whose aims differ compares
  nothing (both readers). L2 the §8 sheet has no `--recorded-aim`: not needed now (E e1 matches `aims.json` again). L3, L4 (the native
  reader's partial tokens, the eye row's buffer) and L6 (the runner's double validation): gone with the eye. L5 the comments: those of the
  eye gone; T7Hold's header describes the registration.
- E e1's §8 row redrawn (`evidence/I-0149/artifacts/i149-t7-sheet8-e1-m37glass.png`): every pair registered within 0.13 px, both maps
  drawn. Observed: the maps are flat grey except on the two light-shaft sheets (their shapes differ between the runs at the same game
  time: the effect is not deterministic across runs) and on the tracery window at the lower right (the glass), where T7a against today
  and the reference against T7a both change the window's pixels. On the mask, T7a − today -1.48 (|6.70|), the reference − T7a +2.35
  (|8.17|) of 255, the sheets' motion included.

#### Its step review (a fresh Opus, 2026-12-08, `5ce435f85..1caee64c7`): 1 high, 2 medium, 6 low; the registration made an added check, the eye restored

- H1 the registration replaced the rows' near: a near object's parallax confined to part of a tile does not move its tile (a 120 px block
  moved 3 px read 0.08 px; half a tile moved 2 px read 0.15), so a pair the rows call APART could draw maps. Finer tiles were tried
  (16 x 12, 24 x 16): the light sheets' motion between runs reads 4 to 30 px there, so no grid tells an effect's motion from a camera's.
  Fixed: the registration is an added check, never a relief: the APART bar reads the largest of the rows' far, near and the registration
  (an unheld pair: the registration alone when measured). E e1's m37glass row is back to the means only (the stored sheet replaced).
  To make the arms' rows agree honestly, the eye pin is restored (`aims.json`'s m37glass eye; pinned within 5 cm of the captured
  position), the capture row now also carrying the captured position (`captured`), and the registration checks the pinned arms'
  pictures for what the rows cannot show. This needs a build (C: under 10 GB).
- M1 the tile filter read the integer grid's peak, which a sub-pixel shift lowers: it reads the fine grid's. M2 the header's numbers and
  method: rewritten (the upsampled DFT, the measured values, what it does not see).
- L1 the selftest could not fail: it rounds the moved pictures to 8 bits, asserts 0.02 px, adds a flat picture and noise (None), and
  exits 1 on a failure (all pass on pt 2917). L2 the readers' docstrings and comments: corrected. L3 the runner's APART label: it reads
  the rows, the readers' bar is at least as strict. L4 an unheld pair's registration thrown away: it is now its bar. L5 a refused run's
  recorded aim never printed, and the recorded mode reading `aims.json`: printed before the refusal, the table not read (the §8 sheet
  also has `--recorded-aim`, E e1's runs predating the eye). L6 the duplicated cross-power and the unused import: removed.

#### Its step review (a fresh Opus, 2026-12-08, `5ce435f85..996e9f1fa`): 0 high, 2 medium, 8 low; all answered in the code

- M1 the §8 sheet's `--recorded-aim` printed no run's aim before a refusal: the four recorded aims are printed first (E e1 m37glass:
  the four at 710, -100, -1062). M2 Analyse-T7K's unheld pair went means-only without a word: it prints « (unheld, registration X px
  APART: the means only) » and « no map (…: APART) » when `--maps` skips it (block K t7kd7 m30, 40 and 70 s: sun share 0.300 px APART,
  taps share 0.240 px).
- L1 a 720-line picture's registration read in its own pixels against a bar at 1080 lines: `pair_apart` scales it to 1080 lines.
  L2 the runner's APART reads the rows alone: its comment and log line say so (« APART by the rows »), the readers' bar being at least as
  strict. L3 the native reader took a trailing number prefix (« x y z - »): the whole file is read and parsed with `strtof`, each token
  ending at white space, nothing else after. L4 a finite value far outside the game's range could overflow the rows' buffers: values at
  or above 1e5 leave no aim (native) and fail `aim_for` (T7Hold.parse_point). L5 the selftest gains the half-pixel diagonal (0.714 for
  0.707, tolerance 0.03) and one tile moved 3 px on real content (read 3.0); all pass on pt 2917. L6 a refused aim's row looked pinned:
  the row carries `eye_pinned` only when the eye is within the bar and the aim succeeded. L7 the texts: T7Hold's header (the eye, its two
  refusals, the usage), `--aim`'s help, both sheets' usage with `--recorded-aim`, the runner's APART comment. L8 each entry validated
  twice: once, where the runner reads `aims.json`, and the runner throws on an entry that does not validate.
- The module differs from `build-t7e2`'s source again: the next build (C: under 10 GB) carries it.

#### Its step review (a fresh Opus, 2026-12-08, `996e9f1fa..e06f58a7d`): 0 high, 2 medium, 5 low; all answered in the code

- M1 an unheld pair without a registration (no display picture, too few tiles) compared in full: it is read on the means only, no map,
  « (unheld, registration not measured: the means only) ». M2 the one-tile selftest passed when the tile was never seen: it must read
  3 px (within 0.05); pt 2917 reads 3.0.
- L1 the selftest's tolerance back to 0.02 px (the measured errors 0.010 and 0.007), its docstring naming the one-tile case. L2 junk
  after an embedded NUL gave an aim, and L3 a 255-byte file was refused: the reader takes 256 bytes and requires fewer, none of them NUL.
  L4 the 1e5 bar tested on float32 on both sides (99999.997 refused by `aim_for` as by the module). L5 the capture row's per-float
  buffer could overflow on a finite float above about 1e15 (older than this step): 64 bytes, any finite float fits.

#### Its step review (a fresh Opus, 2026-12-08, `e06f58a7d..c0b99599b`): 0 high, 0 medium, 5 low; answered in the code

- L1 `parse_point`'s float32 bar can round twice on a text over 17 significant digits (stricter than the module, never looser): its
  comment now says the verdicts agree for the runner's repr texts. L2 a read error after a partial read took the short text as whole:
  `ferror` refuses it. L3 the map line said APART for an unheld pair whose registration was not measured: it gives that reason.
  L4 a vertical tab or a form feed was accepted in some places only: any control character other than tab, CR and LF refuses the file.
  L5 the buffer comment: 47 characters and the terminator. The series converged on lows; the final review covers these.

### The eyes of m30 and the Road (2026-12-08 05:53 to 05:56 Paris, `build-t7e3` from `82571a85e`, `-NoSer`, tag e2c, `pt` only)

- `build-t7e3` (Ninja, `-Cache cache-b`, `-Jobs 4`, EXIT 0) carries the eye pin and every step review's answers. Two unaimed runs of
  block E's `pt`, restoration ok each: at m30 (60 s: the capture at serial 1747, one picture after it, so the hold check refused the
  run, FEWER THAN 3 PICTURES; the runner's message for it names the state rows, its catch-all) and at the Road (120 s: the capture at
  serial 1744, four pictures after it, held calls growing 279 to 1386, gaps 1).
- `aims.json`'s entries from each last capture's view: the eye its position, the point 50 m along its forward (m30: eye -12.674 42.653
  -13.409, point -62.5 42.7 -9.4; the Road: eye 0.482 -212.264 -677.184, point -17.9 -212.3 -630.7). The aim turns the held view toward
  the direction it already had; the eye pins the position within 5 cm. Every held block at m30 and the Road is now aimed and pinned.

### Block E on the three views (2026-12-08 06:24 to 07:13 Paris, `build-t7e3`, `-NoSer`, tag e3; restoration ok each run)

- `main` merged first (`13e16737e`, D-0345: the runs on D:); `build-t7e3` is this branch's source before that merge (lane A's lava
  work, behind its flags, not in the module; nothing of it on these views by default).
- Twelve runs, every arm held, aimed and its eye pinned (AIM, HOLD, GAMETIME rows in `runs-t7.log`): 7 proven held pictures after the
  capture at m30 and the Road, 5 at m37glass (teleport-armed); every arm's held rows 0 px from `pt`'s, far and at 1 m, by construction (the eye pinned: e1's
  0.27 to 1.04 px no longer in the rows); their own cameras at the capture (the captured positions) 0.0 to 0.7 mm apart (the final review's M1); the glass traced at m37glass in every arm (glass_frames grown 1800 to 10200 after the capture); the witness's
  sums 1629 to 2380 frames.
- The pictures' registration is the tiles' common shift (their median), no longer the largest tile (its step review, below): between a
  run's consecutive proven held pictures (one camera) the largest tile read 0.02 to 0.11 px at m37glass, 0.09 to 1.26 px at the Road
  and 0.20 to 145 px at m30 (one sky tile locked on a wrong peak; the others mostly near 0.01, a few up to 0.6), the median 0.00 to
  0.02 px at all three (observed). Between the arms at one game time the median reads 0.000 to 0.022 px at every view (under the 0.25 px
  bar: the maps are drawn), e1's unpinned arms at m37glass 0.000 to 0.014 (their rows APART, the means only, as before). The median does
  not see an eye's translation (only the near tiles move): an unpinned held pair has the rows' near for it; a pinned pair's rows are alike
  by construction, so neither sees its own cameras (printed at the capture, not a bar, the merge's review M1); an unheld pair now gets no
  registration bar (the means only); block K t7kd7 (unheld) re-read: every pair the means only, its registrations 0.000 to 0.010 px printed.
- DESIGN-T7 §8's sheet (`evidence/I-0149/artifacts/t7-sheet8-e3/sheet8-e3-g60.png`, its printed line `sheet8-e3-g60.txt`; redrawn at
  the merge as `sheet8-e3-g60-r2.png` and `-r2.txt`, the same pictures and means with the own cameras, « reflets » and the cost's scope;
  game 60 s, today, T7a, the reference, T7a − today x 8 and the reference − T7a x 8 on the fogged specular pixels (every lit forward
  specular leg, not a mirror alone), m30's cost with SER from blocks G and D). Observed, on those pixels: m30 T7a − today -0.07 (|1.88|), the reference − T7a -0.15 (|2.17|) of 255 (72 % of the frame); the Road +0.01
  (|1.28|) and +0.05 (|1.06|) (84 %); m37glass +0.86 (|6.92|) and +0.58 (|5.82|) (97 %). The maps show, at m30 and the Road, the
  player's outline, the bonfire and distant smoke (motion between runs at one game time) over a flat grey; at m37glass the two light
  sheets (their shapes differ between runs: the effect is not deterministic) and the window's tracery. Interpretation (not shown): the
  medium on the specular legs changes these views' specular pixels by less than the runs' own motion; no run-to-run floor at the same
  arm was taken (one run an arm). The look is Thomas's (D-0181).

#### Its step review (a fresh Opus, 2026-12-08, `7fe585fe5..063231197`, the registration's floor): 0 high, 2 medium, 6 low; the floor withdrawn

- M1 the floor dropped a registration that could tell a camera apart: the floors and the cross-arm values came from one tile each (a sky
  tile at m30 locked on a wrong peak, 145 px; one tile of 24 at the Road, 1.41 px), the other tiles near 0.01 px. Answered by the
  measure itself: the registration is now the counted tiles' median shift (a camera's displacement moves every textured tile; one tile's
  motion or mislock does not), the largest tile only returned for print; the floor machinery removed. The selftest's one-tile case
  asserts both: the median unmoved (0.0), the largest reading 3 px (3.0).
- M2 an unheld pair with an unmeasured floor counted its registration: gone with the floor; an unheld pair's value is its median when
  measured, else None (« nothing shows one view », the means only).
- L1 the floor's numbers and causes: rewritten from the probes' values (0.09 to 1.26, 0.20 to 145, the mislock named). L2 to L4 the
  stale comments, the unheld floor's camera and the floor's aim: gone with the floor. L5 the sheet's footer: the largest of each measure
  and the unmeasured pairs said. L6 the repeated reads: gone with the floor.

#### Its step review (a fresh Opus, 2026-12-08, `063231197..e638a8eb5`, the median): 0 high, 3 medium, 3 low; answered in the code

- M1 an eye's translation moves only the near tiles, which the median does not see (the lowest tile row moved 3 px read 0.010 px), and an
  unheld pair had the median as its only bar: an unheld pair now has no registration bar (value None: the means only, no map, « nothing
  shows one view », its registration printed); the header names rotation or lens for the median, the rows' near for translation.
  M2 no check of an unheld run's camera between the window's two pictures: moot, an unheld pair compares the means only. M3 « the largest
  tile printed »: it is returned by picture_apart and read by the selftest only; the header says so.
- L1 the selftest gains 14 of 24 tiles moved 0.5 px (read 0.5: a minimum or a low quantile fails) and 13 flat tiles of 24 (None); all
  pass on e1's pt 2917 and e3's m30 pt 2858. L2 the header's numbers: the other tiles up to 0.6 px, e1 0.000 to 0.014. L3 the fog
  sheet's registration printed to three decimals and « recalage non mesuré » on the sheet.

#### Its step review (a fresh Opus, 2026-12-08, `e638a8eb5..bd9de9672`): 0 high, 2 medium, 2 low; answered (tests and texts)

- M1 the T7Hold header still said an unheld pair reads the registration alone: corrected (no bar at all). M2 the majority case moved
  tiles by index (sky and fog tiles among them) and the registration under-reads on weakly textured pictures: the case now moves three
  quarters of the textured tiles (skipped, said, when fewer than half are textured); the under-reading is the measure's limit, said in
  the header and the selftest's docstring (block T d4's farron 3600: a whole-picture 0.25 px read 0.225, 0.1 read 0.065, the uniform
  cases fail there), the rows remaining the bar that holds on such views.
- L1 the majority case asserts above APART_PX (the readers' strict bar). L2 the selftest checks pair_apart: None without rows, at least
  the registration with the picture's own held view. All pass on e1's pt 2917 and e3's pt at m30 and the Road. These answers change
  tests and texts only; the final review covers them.

### Reviews at the merge (2026-12-08, lane B's fourth thread, the final tree `03b8e3c8e` on `main`'s `7d0b81fca`)

The final tree built with its unit tests (`build-t7e4`, EXIT 0). The optimisation pass: the hold's reading in one module (T7Hold.py), the
fog sheet's own copy removed into it; nothing else repeated. The final review (a fresh Opus, xhigh, `main...03b8e3c8e`): 0 high, 3 medium,
9 low.
- M1, the pinned eye makes the rows' near 0 by construction and nothing read the arms' own cameras (the capture row's `captured`, logged,
  unread; the module's header claimed the registration covers it, which the median does not): T7Hold.own_view and own_near give the own
  cameras' parallax at 1 m (the captured positions with the aimed rows), printed by T7Hold's three readers, the runner's HOLD line and on the sheet (« caméras propres »),
  not a bar: e3's 0.00 to 0.24 px at m30, 0.16 to 0.52 at the Road, 0.20 to 1.22 at m37glass (`t7-sheet8-e3/sheet8-e3-g60-r2.txt`); the
  premise that a camera 0.0 to 0.7 mm apart changes nothing the render reads outside the held rows stays open (above), the records say
  « alike by construction », the module's header corrected (a comment).
- M2, the sheet's result misstated: the means are -0.07, +0.01, +0.86 (the Road's +0.013, not 0.07); « under the runs' own motion » an
  interpretation without a floor, so said; the mask every lit specular leg (72 to 97 %), named « reflets » on the sheet and in its
  header, the roughness cut open. The sheet redrawn (`sheet8-e3-g60-r2.png`: the labels, the own cameras, the cost's scope).
- M3, the index dropped « before the proof » for the Road's and the Woods' readings: restored.
- L1 the capture call does not write the held view back (its frame shows the free camera; the proof excludes it while one camera call
  comes per handed-on frame, gap 1 at every e3 picture) and L2 `hold_captured_at` written, never read: left (native, behind
  `camera-hold.flag`; the next native change there takes them, open above). L3 T7Hold's docstring: HOLD_GAP measured 1 (e1's 22, e3's
  76 pictures). L4 the runner's header names block U at the Road; its GLASS check finds the last capture's line itself (a line position
  T7Hold does not give, not the hold's proof): left. L5 the HOLD line's aim printed in the invariant culture. L6 the sheet's cost said
  m30's with SER (the pictures -NoSer, the Road's and m37's unmeasured), here too. L7 the `world_picture_time` row's 320 bytes need 346
  only with values near FLT_MAX: left (native, open above). L8 D-0346's record names Thomas's two messages by id. L9 D-0164's archive
  reason adds the operative one (D-0262: no ray-less fallback). Note, the m37 glass a tracery window in the corner, its pixels not
  isolated by the mask: said.

#### Its answers' step review (a fresh Opus, 2026-12-08, `03b8e3c8e..3ac6d9aa9`): 0 high, 4 medium, 5 low; answered

- M1 the numbers: the own cameras 0.00 to 0.24 px at m30 (0.00 to 1.22 overall), 0.0 to 0.7 mm (m30's pt and ptmed log one captured
  position): corrected above. M2 stale « the rows' near covers it » in T7Hold's header and block E e3: qualified (an unpinned pair's; a
  pinned pair's rows alike by construction, neither sees its own cameras). M3 the captured position is the own camera at the capture
  only (written once, 24 to 28 s before the pictures at m30 and the Road, 8.5 to 9.6 s at m37glass; the own camera keeps moving under the hold, its position at the pictures not
  logged): « at the capture » in own_view's docstring, every printed line, the sheet and the records; logging the own camera at the
  pictures is a native change, left (open with the premise). M4 « every reader »: the runner's HOLD line now prints it too (T7Hold
  `check`'s `own`), the claims narrowed to what prints it.
- L1 the log's 0.1 mm quantum (0.12 to 0.18 px at 1 m an axis): said in own_view's docstring and the records; %.6f left for the next native change.
  L2 the fog sheet's line and footer say it (not a bar). L3 « mirror » in the sheet's console line and docstring, and block E e3:
  « fogged specular pixels », the r2 sheet cited. L4 a row whose own cameras pass 0.25 px says « prémisse ouverte » in its title (still
  not a bar). L5 the journal parsed once more an arm: left (cheap, a few files).

The integrity review (a fresh Opus, `main...3ac6d9aa9`, with this RESULT's claims): 0 high, 1 medium, 4 low.
- M1, the pinned eye makes the rows' near unable to fail: the arms' own cameras at the capture (0.00 to 1.22 px at 1 m) are printed, not a
  bar, and the registration does not see a translation, so whether the pinned arms render one view rests on the premise that nothing the
  render reads outside the held rows follows an arm's own camera (unproven; its test open in « Where T7a stands »). Said there and on the
  sheet: under e1's bar the Road's and m37glass's pairs would be APART and their maps withheld; the r2 sheet's rows past 0.25 px say
  « prémisse ouverte »; a pinned pair with its registration unmeasured has no APART check left. The means, which an APART pair keeps,
  are unchanged. Not made a bar: the own position is a snapshot at the capture at a 0.1 mm quantum, not the camera at the pictures (the
  step review's M3); the premise's test (two arms pinned from captures a few cm apart) decides it.
- L1 the m30 range (0.00 to 0.24 px, 0.00 to 1.22 overall): corrected by the answers' step review. L2 block E e1's near against pt is 0.35
  to 0.64 px (0.27 to 1.04 over all six pairs): corrected. L3 « mirror pixels » in block E e3: renamed in the answers' step review. L4 the
  selftest's majority case passes by a stated skip on a weakly textured picture (picture_apart then returns None, never a bar): left.

#### The step review of those answers (a fresh Opus, 2026-12-08, `3ac6d9aa9..19ea0ff95`): 0 high, 2 medium, 4 low; answered (labels and texts)

- M1 the sheet's title mark said « caméras propres » without « à la capture »: it says it (r2 redrawn). M2 « about 50 s before the
  pictures » contradicted the logs: the capture rows' game_s give 24 to 28 s at m30 and the Road, 8.5 to 9.6 s at m37glass (after its
  teleport), now said.
- L1 one 0.1 mm step reads 0.12 to 0.18 px at 1 m an axis at e3's views, each printed value about one step uncertain: said (m30's 0.24
  may be above 0.25). L2 the title's bar formatted from APART_PX. L3 the mask function `fogged_mask`, the runner's comment and the sheet's
  « reflets embrumés ». L4 `check`'s usage names `own`; the runner's HOLD line named among the readers. These answers change labels,
  names and texts only (no value, bar or refusal): the merge goes on them, no further review.

### The merge (2026-12-08 09:11 Paris, on Thomas's « Fusionne »)

Merged into `main` as `bf40782fa` (the branch `2e1074618` on `main`'s `7d0b81fca`); `Test-Project` PASS from the main checkout; the
launcher's module rebuilt from `main` (EXIT 0, its unit tests, `evidence/I-0149/artifacts/launcher-rebuild-bf40782fa.log`); the start
check (`Invoke-StartCheck.ps1 -Commit bf40782fa`, 09:21 to 09:22, the ASUS) passed: to the world (ready 2844 ms), no refusal, restored.
The disk rotation left to `Clear-DiskCache.ps1 -Apply` (Thomas's, D-0345); this thread's build folders `build-t7e1` to `build-t7e4` are
disposable (D-0142), `cache-b` kept for lane B's next thread.

## Lane B's fifth thread (2026-12-08, from 09:25 Paris, branch `claude/b-i149-t7f` from `main`'s `60019a2fc`)

Its order (the coordinator's note): Thomas's eye on §8's sheet r2 stays open (he sleeps, it blocks nothing); the own cameras' premise and a
same-arm repeat for the sheet's floor (block Q); then T7b to T7d (DESIGN-T7 §4, §5, §0), each behind its own test flag.

### Block Q, the premise and the floor (`19b62f9df`, `f78bcb65d`, `2339c7e5c`)

`Run-I149T7.ps1`'s block Q: the arm `pt` alone, held and pinned (`camera-hold`, `world-pictures-game`), two repeats at m30, the Road and
m37glass (the floor: the same arm against itself), and `m37glassoff` (`Run-R7aGi.ps1`'s view: m37glass's teleport moved 3 cm along +x,
its eye pinned to m37glass's in `aims.json`: the premise, two arms' own cameras a few cm apart with the held rows alike). Its reader
`Analyse-T7Premise.py` (beside `T7Hold.py`): per pair, at game times 60 to 90 s (each pick within 1 s of the asked time), the held rows'
far and near distances, the own cameras' distance, the registration (`picture_apart`'s 6 x 4 tiles: median, largest, bottom row), the
mean and mean |d| of the difference over the frame and over block E's specular mask (m37glass's mask for m37glassoff; the frame alone
where no mask), the bottom row's |d|, the largest tile; a premise pair is refused unless its aims are alike and its own cameras at least
10 mm apart; tiles past 1.5 x the larger floor at the same tile listed.

#### Its step review (a fresh Opus, 2026-12-08, `60019a2fc..19b62f9df`): 0 high, 4 medium, 4 low; answered in the code
- M1, the picture picks without a tolerance and the default games outside the runs' held span: a 1 s tolerance on every pick, the
  mask's time printed, default games 60 to 90.
- M2, m37glassoff without a mask (block E has no such view): m37glass's mask taken for it (the same held view), the frame measured
  without a mask where none exists.
- M3, the bottom row read as « near » at m37glass, which looks up about 36°: the reader says the bottom row is not the near one there.
- M4, the body moved with the teleport (not the camera alone) and one view: both said in the reader's output and here (a confound:
  the player's body and its shadow are in the picture; one view, m37glass).
- L1 the premise pairs' aims and own cameras unchecked (now refused unless alike and 10 mm apart); L2 m37glassoff run before the floor's
  views (run in a second invocation after them); L3 the tiles' correlations computed twice and `no-rt-ser` unchecked (once; checked);
  L4 the existence check matched m37glass as a prefix of m37glassoff (`f78bcb65d`: the run folder's name with `-gi`).

### Block Q's runs (2026-12-08 09:32 to 09:55 Paris, `build-t7e4`, `-NoSer`, tag f1; restoration ok each run)

Eight runs of `pt`, held, aimed and pinned: m30, the Road and m37glass twice (09:32 to 09:49), then m37glassoff twice (09:50 to 09:55),
no fault; every picture proven held (`HOLD`), the glass traced at m37glass and m37glassoff (`GLASS`). `Analyse-T7Premise.py --tag t7qf1
--mask-tag t7ee3` (games 60 to 90 s; its output and two sheets at 60 and 80 s in `evidence/I-0149/artifacts/t7-premise-q/`). Observed,
on block E's specular mask (the mean, then the mean |d|, of 255):
- **The floor** (the same arm against itself, own cameras 0.0 to 0.5 mm apart, registration median 0.00 to 0.01 px): m30 -0.39 to
  +0.27, |1.50| to |2.19|; the Road -0.07 to +0.05, |0.48| to |0.75|; m37glass -0.13 to +2.76, |4.98| to |11.84|; m37glassoff -0.36 to
  +3.76, |4.41| to |7.40|. One m30 pair (80 s) has one tile registered 74.6 px apart (a moving part, not the view). The sheets show
  where: m30's smoke and flames by the bonfire, the player's outline, a few points; the Road a few sparks; at m37glass and m37glassoff
  the large hanging cloth in front of the glass and the weapon at the left edge (their motion: whole bands white and black), the rest
  of the frame grey.
- **The premise** (m37glass against m37glassoff, four pairs, own cameras 29.9 to 30.1 mm apart, the held rows alike, registration median
  0.00 px): means -1.19 to +4.68, |4.84| to |12.26| (whole frame; on the mask -1.08 to +4.50, |4.89| to |12.25|: the 90 s pair above the larger floor's |11.84|), about the two views' floors (|4.41| to |11.84|); tiles past 1.5 x the larger
  floor at that tile: 2 to 4 of 24 at 60 s (r0c2 and r0c5, the top row, |0.8| to |1.5| against floors of |0.43| to |0.46|; r1c5,
  r3c4, r3c5 in the cloth's band), 0 or 1 of 24 at 70 to 90 s (r0c2).
- INTERPRETATION: the arms' own cameras 3 cm apart (the body moved with them) change the pinned held picture by about as much as two
  runs of one arm, but for a few tiles at 60 s (the top row, small in absolute terms); the premise is not refuted at the floor's scale,
  on one view (m37glass, looking up). What the floor is made of matters more: at m37glass it is the cloth's and the weapon's motion,
  so §8's sheet's mean there (T7a - today +0.86) lies inside it, as m30's (-0.07) and the Road's (+0.01) lie inside theirs; the §8
  sheet's mean differences are not shown apart from the run-to-run floor on any of its three views. A mask of the pixels that move
  between repeats (the floor's |d| above a bound) is the next step for any T7 sheet (named open, not written).

### T7b, T7c and T7d's code (behind `rt-path-medium-out.flag`, `rt-path-medium-legs.flag`, `rt-path-medium-water.flag`)

- **T7b** (DESIGN-T7 §4): in `FogLeg`, compiled in the arms' builds alone (`RT_PATH_MEDIUM_ARMS`: the default programmes keep their
  lines), the taps outside `FogLegVolume` give their strata's DS3 weights to one outside light, J = Col0 V Phi(sun . l) / 4 + the
  reference's ambient (`FogLegOutAmbient`, lane B's, in the arms' block: `FogTermReferences`' references without their sun part, the open
  sky's mean, the place's own once `fog_place` wrote it, levelled with the place level; first written as two fields added to lane A's
  `FogTermRefs`, which changed the default `path_trace`'s DXIL, so moved out), V one `FogSunShare` ray toward a cone sample of the sun from one
  random point of the interval from the first outside tap to the hit; validity 1, no matter there. `path[0].w`'s bit 1 << 19
  (`kRtPathMediumOut`); refused without `rt-path-medium` or with SER on. The CPU mirror (`RtPathMediumLeg`'s `out`, `u_out`,
  `out_visibility`) and five unit tests (a leg wholly outside, the outside point, off = T7a's references, half outside equal to the
  same leg read inside with the outside light at its outside taps, the change against T7a).
- **T7c** (DESIGN-T7 §5): `FogLegMatter` (the matter part of `FogLeg`, K = 2, returns the mean light and the depth), in the arms'
  builds: `PathArrive`'s legs past the first (a hit: its scattered light on the throughput before it, the rest attenuated; a miss: the
  sky through the matter to the volume's far plane) and `PathFollow`'s first leg's diffuse share (to its hit or the far plane); never
  DS3's authored amounts. Bit 1 << 20 (`kRtPathMediumLegs`), `RT_PATH_MEDIUM_LEGS_TAPS` compared with `kRtPathMediumLegsTaps` by the
  build. The CPU mirror `RtPathMediumLegMatter` and three unit tests (a uniform matter: tau = sigma L and the light albedo_f J_f; half
  outside: half the depth, the same light; a leg of no length: nothing). Named limit: the water's and crystal's programmes keep today's
  legs.
- **T7d** (DESIGN-T7 §0, §7), the PT half: the water's mirror (R6c's `water`, kind 2) made from a variant of its own,
  `rt_reflect_water_medium` (`-D RT_WATER_MEDIUM=1`: T7a's block compiled there too, without the arms; `rt_reflect_water` keeps its
  lines), when `rt-path-medium-water.flag` is accepted (with `rt-path-medium` and `rt_water`; set before the warm-up makes kind 2): its
  `TraceRadiance` call takes `FogLeg` on the water's reflected leg (the water's point to the hit, the hit's fog set and Col0, T7a's K)
  where the constants carry the medium's rows, DS3's forward fog otherwise. `EncodeRtWater` calls `RtPathMediumWaterRows` (the integrator's
  rows on the same frames: `RtPathMediumFill`, now shared with `RtPathMediumRows`), counted in `native_rt_path_state`'s
  `medium_water_frames` and `medium_water_refused`. `EncodeRtFog` runs before the water's mirror, so its volumes are at rest in
  `kRtFogRead` when the mirror reads them. Its RT half (the default level, where no `fog_solve_medium` writes the volumes: the paths'
  medium runs only under `rt-path`) is Thomas's question (DESIGN-T7 §0).
- Built `build-t7f1` (`-Cache cache-b`, EXIT 0, its unit tests passed; one earlier attempt stopped at `crash_dump_test`, which passed run
  alone and in the next build: not this step's code). Its programmes against `build-t7e4`'s (`main`'s T7a): every `.dxil.h` byte for
  byte the same but `rt_reflect_path_trace_arms` and `rt_reflect_path_glass_arms` (T7b, T7c) and the new `rt_reflect_water_medium`;
  `path_ser`'s libraries the same. Not yet run in the game.

#### Its step review (a fresh Opus, 2026-12-08, `2339c7e5c..499e70725`): 1 high, 2 medium, 6 low
- H1, kind 2's description (the water's mirror, `rt_scene.cpp`): the tag `// I-0149 T7d` was written without its line's end, so the
  target's format and write mask fell into the comment: the default water pipeline drew R16G16B16A16 through an R11G11B10 description.
  Seen live before the review's report: block V's first slot (10:13 to 10:17 Paris, `build-t7f1`, tag f1) stopped at its second run,
  `ptmed` at m30water, on the debug layer's `native_failure` (« The render target format in slot 0 does not match », restored); `pt`
  before it drew no water (`native_rt_water` frames 0). Fixed (the line restored), and a unit test reads kind 2's description with the
  variant off and on (`RtReflections::DescribeForTest`: the water's format, four channels, no depth, the variant's programme only with
  the flag). The DXIL comparison above was true of the programmes only: the pipelines were not compared.
- M1, T7c's first diffuse share took the matter to the far plane on every leg without a first surface, also a hit without its records
  (D-0197) and T6's inside-a-solid break: `PathArrive` (arms' builds only) now records a first-leg miss (`path_first_missed`), and
  `PathFollow` takes the matter only on a surface or a miss.
- M2, block V at m30water, where no water shows (RESULT-04-T4): block V now at `m37` (Irithyll's arrival view, its lake in
  WATER-TESS's captures), and every arm of block V must draw the water (`native_rt_water`'s frames growing) or the run is bad.
- L1, T7b's point drawn from the first outside tap's sample: now from that stratum's start (the span its weights cover), shader and
  mirror, the test's point moved with it. L2, the eye arm beside `rt-path-medium-out`: refused. L3, `ptlegs` without the matter's
  volume: the runner requires `path_matter_frames` growing. L4, T7c's tests: a two-tap case with the banks, a validity of 0.5 and a
  changing sigma against the taps unrolled by hand, every channel; the half-outside case on every channel. L6, the water leg's salt
  near the light picks' (salt + 0x100 + the light's index): `RT_WATER_MEDIUM_SALT` 0x00800000.
- L5, `RtFogConstants` built up to three times a frame (the integrator's fill, the eye arm, the water's fill): left, test flags only;
  one build a frame passed in when T7 leaves its flags. L7, no frame-graph declaration of the paths' volumes (DESIGN-T7 §7): left, as
  at T7a (their state is right: `kRtFogRead` after `EncodeFog`); named open.
- The answers' build, `build-t7f3` (322642359, `-Jobs 4`, the cache `cache-b`): the unit tests passed (186 PASS, no FAIL), the
  programmes against `build-t7e4`'s: only the arms' two (`rt_reflect_path_trace_arms`, `rt_reflect_path_glass_arms`) differ and
  `rt_reflect_water_medium` is new; every default programme byte for byte the same.

#### The step review of those answers (a fresh Opus, 2026-12-08, `499e70725..322642359`): 1 high, 1 medium, 3 low
- H1, block V at m37: the runner's m37 is the Anor Londo save (LIVE-RUN-NOTES), not WATER-TESS's Central Irithyll; its runs (`i126-r7a*`,
  `i149-t7ee3r1-*-m37glass`, `i149-t7qf1r*`) log `native_rt_water` frames 0: every arm would have been bad. Block V now at `farronsw` (the
  farron save teleported to Farron's swamp): block T d10's `walk-4.png` shows the swamp's water on screen, its water frames growing (`d9bbc3c7d`).
- M1, the water frames prove a water model's plane published, not water on screen (`i144-g3-chair-native` logs 4070 at Firelink's chair):
  the runner's comment narrowed; the T7d sheet's reading checks the water in its pictures.
- L1, T7b's test pinned t0 only at 0: the half-outside case now requires the point at t0 + u_out (L - t0) with t0 the first outside
  stratum's start, computed apart. L2, kind 2's test only asked for two different programmes: each description now holds the default's
  bytes without the flag and the variant's with it (length and content). L3, block V's check read the start row (no `frames`):
  only the periodic rows, a missing field bad.
- Their build, `build-t7f4`: the unit tests passed (186 PASS, no FAIL), every programme byte for byte `build-t7f3`'s (the tests only).

#### Block V's slot (2026-12-08 10:36 to 10:49 Paris, `build-t7f3`, tag f3, -NoSer, captures only; no crash, every save restored)
- `pt` and `ptmed` at farronsw ran; `ptwater` was refused before its launch by Run-StartupTrace's flag pattern (the T7 test flags
  missing there: added, `ffcdc7a5b`; the save's three files checked against their backups' hashes) and ran again alone (`-Arms ptwater`).
  Every arm: the hold armed by the teleport, 5 or 6 held pictures, `native_rt_water` frames growing to the end (ptwater 978 to 3378 over the rows after
  the capture at serial 2334), ptwater's `medium_water_frames` 3378, refused 0. The held views 0.02 px apart far.
- The sheets (`artifacts/t7-d/`: `farronsw-water-g70.png`, `-g100.png`, ptmed against ptwater; `farronsw-med-g70.png`, pt against
  ptmed; `farronsw-water-crop-g70.png`, `farronsw-water-diff-g70.png`, the swamp's water on the left). Observation: the view is
  dominated by what changes from run to run, not by the arms: a hanging-vine model near the camera covers a different part of the
  picture in each run (pt the left, ptwater the right, ptmed none), and the far mist above the water is 10.4/255 brighter in ptwater
  than in ptmed (rows 500 to 600, x 0 to 600: sky and far mist above the water's line, not measured as run-to-run, no floor here). On the water itself, ptmed to ptwater: +0.8 signed,
  0.9 mean |d| (rows 700 to 820, x 0 to 90), +0.3 signed and 5.5 |d| near the horizon (rows 610 to 700, the vines and the mist's edge
  included). Reading: T7d's PT half changes the swamp's mirror by less than 1/255 where it can be read; no floor at this view (no
  same-arm repeat), so no effect is established either way. A view with open water reflecting bright mist, and a same-arm repeat, would
  be needed to see it.

#### The step review of the second answers (a fresh Opus, 2026-12-08, `322642359..fd824ea4a`): 0 high, 0 medium, 3 low
- L3, kind 2's test no longer asked the two programmes to differ: it now requires the default's and the variant's bytes apart
  (`build-t7f5`: 186 PASS, no FAIL, every programme `build-t7f3`'s). L1, the runner's header still put block V at m37, and L2, block
  V's water check not tied to the held view (the water rows already grow at the bonfire, before the teleport) and no WATER line in the
  journal: fixed after block M's series (the runner is not edited while a series calls it).
- The runner's answers (L1, L2): the header names farronsw; block V's check reads the water rows after the last capture, two at least, and
  writes a WATER line named by the failure's message. Read again on this slot's journals: pt, ptmed, ptwater grown 2400, 1800, 2400 over
  4 or 5 rows after the capture; block Q's `i149-t7qf1r1-pt-m37glass` (m37) 0 over 5 rows, refused.

#### Block M's slot (2026-12-08 10:49 to 11:05 Paris, `build-t7f3`, tag f3, -NoSer, captures only; no crash, every save restored)
- `ptmed` and `ptlegs` at m30, the Road and m37glass: every picture held (HOLD), aimed at the Road and m37glass, ptlegs' flag row on and
  `path_matter_frames` growing (the runner's check), the glass traced at m37glass (the journals read after the slot, the runner then without block M's GLASS check: glass_frames 770 to 2570, 788 to 2588 after the capture). Sheets `artifacts/t7-d/<view>-legs-g<60..90>.png`
  (`Make-I149T7FogSheet.py --arms ptmed,ptlegs`). Whole-frame mean |d| and signed mean of 255, T7c against T7a, at 60, 70, 80, 90 s:
  m30 |2.12| -0.02, |2.27| +0.37, |1.76| +0.20, |3.54| -1.48; the Road |1.07| +0.03, |1.11| +0.03, |0.87| +0.11, |1.11| +0.03;
  m37glass at 70 s |6.30| -0.77. The floor, the same metric on block Q's same-arm pairs (`pt`, `build-t7e4`) at the same times: m30
  |1.20| to |1.73|, signed -0.29 to +0.05; the Road |0.50| to |0.70|, -0.06 to +0.04; m37glass |5.11| to |11.88|, -0.19 to +2.41.
- Observation: the Road's |d| sits about 1.5 x its floor with a signed mean at the floor's; its difference map is a fine grain over the
  misty background (upper left) and the grass's edges (lower right), no area brighter or darker. m30 at 90 s (-1.48) is the bonfire's
  smoke and flames (the floor's moving parts). m37glass: |d| inside its floor, the signed means -1.07, -0.77, -1.66 at 60, 70, 90 s outside its floor's (-0.19 to +2.41), in the cloth's band.
- INTERPRETATION: T7c's matter on the legs changes the noise's draw (the grain) and no tone that these views show apart from the
  run-to-run floor. These runs had the estimator the final review's H1 found biased (two taps over the whole leg, a miss's to 1024 m:
  tau sigma x 512 or 0), fixed after them (`FogLegsSpan`): they do not tell T7c's effect. Two different arms against one arm's
  repeats on another build: the floor is an estimate.

#### The step review of the runner's answers (a fresh Opus, 2026-12-08, `fd824ea4a..c2d5c89d4` and `ffcdc7a5b`): 0 high, 1 medium, 3 low
- M1, block V's check proved water drawn at some time after the capture, not to the end (the pass turns itself off on a failure): it
  now also requires the frames grown between the last two rows and the last row on with no `why`; read again on this slot's journals:
  pt, ptmed, ptwater pass (600 between the last two, on), block Q's m37glass refused. L1, the failure's message named the WATER line for
  every block: for block V only. L3, the comments' lists of held blocks: brought up to E, Q, O, M, V. L2, the capture's scan written
  twice (blocks L and V) and the journal read several times an arm: left, a test runner's cost, the two scans read different rows.

#### Block O's slot (2026-12-08 11:30 to 12:19 Paris, `build-t7f3`, tag f3, -NoSer, captures only; no crash, every save restored)
- `ptmed`, `ptout`, `ptwitout`, `ptrefout` (480 s) at m30, the Road and m37glass: every picture held, aimed at the Road and
  m37glass, the glass traced at m37glass (GLASS), the medium's rows on every frame. Sheets `artifacts/t7-d/<view>-out-g<60..90>.png`
  (ptmed against ptout), `-outref-g70`, `-g90` (ptout against the reference with T7b, ptrefout), `-medref-g70` (ptmed against it).
- T7b against T7a (ptout - ptmed), whole-frame |d| and signed mean of 255 at 60, 70, 80, 90 s: m30 |2.19| -0.01, |1.91| -0.23,
  |1.98| -0.01, |2.45| -0.01; the Road |1.19| +0.07, |1.46| +0.22, |1.47| +0.12, |1.28| +0.17; m37glass |4.58| -0.16, |4.72| +1.91,
  |5.69| +0.10, |5.63| -0.69. Against block Q's floor (above), one criterion on every view: m30's |d| 1.3 to 2 x its floor at all four times, its signed means at the floor's; m37glass's |d| inside its floor, its signed means too but at 90 s (-0.69); the Road's |d| about twice its floor and its
  signed mean positive at all four times (+0.07 to +0.22 against the floor's -0.06 to +0.04): a brightening of about 0.15/255, its map
  the same fine grain over the misty background and the grass's edges as T7c's, no area that stands out.
- Against the reference (ptrefout, the reference arm with T7b): ptout's |d| 2.07 and 2.05 at m30 (signed +0.10, +0.23), 1.06 and 1.28
  at the Road (-0.11, -0.16), 7.23 and 11.28 at m37glass (-3.53, -2.65, the cloth's band); ptmed's (T7a without T7b) at 70 s 1.59
  (-0.13), 1.34 (+0.11), 7.40 (-1.62). At m30 and the Road T7a and T7b lie on either side of the reference by about 0.1/255, inside
  the floor; m37glass's signed means exceed its floor's (+2.41 at most) in ptout's pair only, in the cloth's band, one run each.
- INTERPRETATION: T7b brightens the Road by about 0.15/255 above its floor and changes nothing m30 and m37glass show apart from it;
  T7c's runs had the biased estimator (above); T7d is unreadable at farronsw (no floor, a vine model moving between runs). No visible
  effect is established for any of the three. The CPU mirrors are tested; the shaders follow them by reading.

#### The final tree (`main` `5bc1fa1d9` merged in, `c5685ae0e`)
- `build-t7f6`: the unit tests passed (186 PASS, no FAIL); its programmes against the launcher's build (`main`'s): only the arms' two
  differ and `rt_reflect_water_medium` is new. Test-ValidatedMarks: the 68 VALIDATED and 85 FIXED blocks of `5bc1fa1d9` unchanged.
  Test-Project: PASS.

### Reviews at the merge

#### The final review (a fresh Opus, xhigh, 2026-12-08, `main...61f126391`): 1 high, 3 medium, 8 low
- H1, T7c's taps over the whole leg (a miss's to 1024 m, two taps 512 m apart: tau sigma x 512 or 0, the sky replaced on about one
  miss in six): fixed, the taps stratify the leg's part within the matter's reach of the camera (`FogLegsSpan`, 80 m; its CPU mirror
  `RtPathMediumLegsSpan`), a test with a 1000 m leg whose matter lies within the reach only (tau sigma x 80 for any u, none past it);
  `build-t7f7`: 186 PASS, only the arms' programmes changed. Block M's reading names its runs as the biased estimator's.
- M1, T7b's outside point drawn uniformly over [t0, L] while its light is applied with DS3's weights, which gather near the origin:
  left, named open: the stratum to be drawn by its weight (w_d + w_h) before T7b leaves its flag, with a test of a visibility
  changing along the leg; the sheets read so far do not tell it (T7b +0.15/255 at the Road).
- M2, STATE and this part overstated the readings: STATE's row and the INTERPRETATION lines rewritten (T7b's Road, T7c's biased runs,
  T7d unreadable, the far mist's change not measured as run-to-run).
- M3, blocks O, M and V depart from DESIGN-T7 §8: their views are m30, the Road, m37glass and farronsw, not a sunlit window over a
  floor, a room in the banks, open water in bright mist; no cost; block O without today's arm (`pt`), block M without a reference
  arm; block V without a positive control of the legs fogged (`medium_water_frames` counts frames whose constants carried the rows);
  `ptwitout`'s sums not read. Named here and in RESULT « Next » 6: the conclusions rest on views not built to show these effects.
- L1, block M's glass not checked: `'M'` added to the GLASS check. L2, block V's water figures: corrected (978 to 3378). L3, the
  printed figures stored: `artifacts/t7-d/sheets-printed.txt`, `floor-q-whole-frame.txt`, `farronsw-regions.txt`. L4, stale
  comments (rt_scene.h's arms, rt_reflect.hlsl's FogLeg readers and arms, DESIGN-T7 §7's declarations and rows): corrected. L5,
  I-0149 RESULT and ROADMAP's lane B row: brought up to T7b to T7d. L6, FogLegOutAmbient's level arm takes the ambient's luma, not
  the whole reference's: left, T7b's test flag only, with M1. L7, the T7b and T7c checks weaker than the medium's (no
  `path_matter_frames == frames`, no proof a leg left the volume): left, named. L8, the matter loop written twice (FogLeg and
  FogLegMatter, and their mirrors) and `RtFogConstants` built up to three times: left, to unify when T7 leaves its flags.

#### The step review of H1's fix (a fresh Opus, 2026-12-08, `61f126391..2a9a82be8`): 0 high, 3 medium, 1 low
- M1, the tests never had a leg entering the sphere (t0 > 0) nor one shorter than the chord from outside: added (from 200 m before
  the camera through it, tau sigma x 160; from 100 m before, 50 m long, tau sigma x 30; three u each). M2, « sigma 0 past them » holds
  for the cells, the trilinear sample's ramp past the last one (under a slice) is cut: the comment says so, the loss not measured
  (the reviewer's estimate a few tenths of a percent). M3, FogLeg (T7a) stratifies its six taps over the whole leg, the same family on
  long hit legs: left, named open in FogLegMatter's comment and here (its DS3 weights need the whole leg; the matter part could take
  its own clipped strata). L1, the CPU reach from rt_fog.h's three reaches, as the shader's.
- Their build, `build-t7f9`: 186 PASS, no FAIL; every programme `build-t7f8`'s (the answers are tests, comments and the CPU
  constant); against the launcher's build only the arms' two differ, `rt_reflect_water_medium` new. Not reviewed again: tests and
  comments only.

#### The integrity review (a fresh Opus, 2026-12-08, `main...7538e4ec4`): no high; six low (numbers and readings)
- F1, block Q's 70 and 90 s figures not stored: `t7-premise-q/q-60-90.txt` (Analyse-T7Premise, games 60 to 90). F2, the premise's
  whole-frame figures given as the mask's, and its 90 s pair above the larger floor: both said in its line; the 70 s top-row tile r0c2
  (|4.15|, |3.15| against a floor of 1.89) is in that file. F3, the floors applied view by view: block M's m37glass signed means and
  block O's m30 |d| and m37glass at 90 s now said. F4, farronsw's fourth region (the water strip, rows 560 to 760, x 0 to 450: +5.63,
  |5.99|) holds the far mist's edge and the vines, as the horizon's: left out of the water's reading for that reason (in
  `farronsw-regions.txt`). F5, block M's GLASS: the journals cited. F6, blocks O, M and V ran on `build-t7f3`: the merged arms'
  programmes (`build-t7f7` to `t7f9`, FogLegsSpan) differ in T7c's matter only; T7b's and T7d's code is the same, but the merged arms
  were run in the game only by block M's second slot (below). Test-ValidatedMarks' outputs at `7538e4ec4`: `t7-d/marks-7538e4ec4.txt`.

#### Block M's second slot (2026-12-08 13:43 to 13:59 Paris, `build-t7f9`, the merged tree's arms, T7c's taps within the reach; tag f9)
- `ptmed` and `ptlegs` at m30, the Road and m37glass: no crash, every save restored, every picture held, the glass traced (GLASS),
  ptlegs' flag row and `path_matter_frames` (the runner's checks). Sheets `t7-d/<view>-legs9-g<60..90>.png`, figures
  `t7-d/sheets-m9-printed.txt`. T7c against T7a, |d| and signed at 60, 70, 80, 90 s: m30 |2.39| -0.12, |2.09| +0.23, |1.56| +0.18,
  |1.80| +0.19; the Road |0.98| +0.02, |1.05| +0.09, |0.98| +0.09, |0.88| +0.11; m37glass |6.55| -0.40, |6.58| +1.35, |6.87| +0.90,
  |8.94| -0.47. Against block Q's floor: m30's |d| 1.0 to 1.7 x its floor, signed means up to +0.23 (floor -0.29 to +0.05); the Road's
  |d| about 1.5 x, signed +0.02 to +0.11 (floor -0.06 to +0.04); m37glass inside its floor.
- INTERPRETATION: with the taps within the reach, T7c brightens m30 and the Road by about 0.1 to 0.2/255 at most, at the floor's
  edge; no visible effect is established. The views are not DESIGN-T7 §8's (a room in the banks or the mist): the effect there is
  not read.

## T7d's RT half: not now (2026-12-08 14:00 Paris)

The coordinator's choice on Thomas's delegation, not his word, as lane B recommended: the water's mirror keeps DS3's forward fog at
the RT level (no `fog_solve_medium` there); T7d stays the PT half behind `rt-path-medium-water.flag`. Thomas is told on his return.
The next step of 12.3 is studied in [DESIGN-T8](DESIGN-T8.md) (a window's light and the caustics, no code).

## Lane A's D-0348 and this runner (2026-12-08, lane A's note through the coordinator; done at the merge)

With D-0348 (`claude/a-i144-road`, its merge planned for the evening, not in `main` when written) the traced mist's cells stop the
sun at every alpha card by default; the reference arm `rt-path-medium-ref` traces its cell sun with the fog's own card share
(`fog_path.w`, set by `RtPathMediumFill` since `main` 846cba608 was merged into this branch: the water's mirror rows too), so T7's arms
need no extra flag. Its startup row carries `"cell_sun":"fog"` and `"cards":"stop"|"pass"`; `Run-I149T7.ps1`'s check of
`rt-path-medium-ref.flag` now requires `"cell_sun":"fog"` besides `.on` and `"banks":"traced"`, so a build before D-0348 is refused.

## The merge (Thomas's « Fusionne », 2026-12-08 18:46 Paris)

`main` 846cba608 (lane A's D-0348) merged into the branch (446757f87): three conflicts, `scene_pass_path.cpp` (main's card share in
`fog_path.w` and the branch's `RtPathMediumFill` split), the two flag lists of `Run-StartupTrace.ps1` (both sides' flags kept) and STATE.
Its step review (a fresh Opus, read-only): 0 high, 1 medium, 2 low. M1 the card share written in `RtPathMediumFill` reached T7d's
water mirror's rows too (unread there: `RT_PATH_MEDIUM_ARMS` is 0 in `rt_reflect_water_medium`): fixed, written by `RtPathMediumRows`
alone (e2c1ff502); L2 the comment's place: fixed; L1 `RtFogConstants` called twice under the eye arm (a bounded test arm, the same
result): left. The fix's step review: 0 high, 0 medium, 2 low (L1 the reference arm builds `RtFogConstants` a second time for its
share, L2 `rt_scene.h`'s comment could add the water's w 0): left, a bounded test arm and wording. `build-t7f10` (the merge) EXIT 0,
188 PASS lines; `build-t7f11` (the fix) EXIT 0, its unit tests passed. `Test-Project -MergeGate` PASS (68 VALIDATED, 85 FIXED marks unchanged).
Merged into `main` as c754c72c4 (after `main` 1bcea1952, STATE's conflict resolved); the launcher rebuilt (EXIT 0, 188 PASS lines,
`launcher-rebuild-c754c72c4.log`); the start check `start-c754c72c4` passed (19:17 to 19:18 Paris, restored; `startcheck-c754c72c4.txt`).
The disk rotation's dry run: 62.1 GB to free, `-Apply` Thomas's (D-0345).
