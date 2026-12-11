# I-0144 result, part: 12.1, GB1.z on the built-in sets' sun

One part of [I-0144's RESULT](RESULT.md) (the index), lane A, branch `claude/a-i144-gb1z` from `main` `0f4af78d4`.

The brief (the coordinator, 2026-12-08 06:13, ROADMAP 12.1 A; RESULT-14 « Leads left », first item): Thomas refused a broad rule; a fix
limited to the lava, by its mechanism, the lava's ORIGINAL look. Under `rt-sun-builtin.flag` (RESULT-14) the lava is the original's but
the Handmaid's chair (o404854, I-0113 gap 2, VALIDATED) turns white (86.8 against 46.9): the next step gives a built-in set's pixels the
original's stencil-class-0 term on that light (GB1.z), the lava and the chair read together, then the census list and the sheets to
Thomas before any default.

## The chair's GB1.z, read from `i144-lv14` (no run)

OBSERVED (`evidence/I-0066/artifacts/i144-lv14-chair-b-native/world-3600-gb1.rgba8`, `-gb3.rgba8`, 1280 x 720, kept by the raw frames'
deletion; the run's `native_sun_builtin_sets` rows: entry 5, once 7, and once 5 and 6 just before frame 3600, all the key {140000000, -1}; set 6 has no pixel at 3600): at world frame 3600 the camera
faces the chair (`world-3600-gb2`: the Handmaid and her chair); GB3.w's set 5 covers exactly the chair (12,176 pixels, x 402 to 546,
y 319 to 568), and GB1.z is 0 on every one of them (mean, p10, p50, p90 all 0). Frames 3300, 3900 and 4200 hold no set 5 pixel. The
lava's GB1.z is 1 (RESULT-14, `i144-lv11`'s `world-6000-gb1`).

INFERRED: DS3's light pass multiplies a pixel's light 0 by t32.z = GB1.z x FC_Mult.z + FC_Add.z (class 0, K-0497) and by the mask's w;
with the class-0 pair's z (1, 0) the chair's built-in white light is 0 whatever its casters, the lava's whole. The native's composite
overrides that pair to (0, 1) on every frame whose traced sun drew (D-0316), so under `rt-sun-builtin.flag` the chair met the built-in
light unmasked: its white. The original's own GB1.z at the chair is not read (no G-buffer pictures on the original's side); both sides
run DS3's G-buffer programmes on instance rows found equal at the chair (`i113-chair2`, RESULT-14 « The run `i144-lv9` »).

## The code (commit `c3dbcfbe6`)

Under `rt-sun-builtin.flag` alone: a built-in set's pixel (`RtSunBuiltInSet`) takes, besides the engine's casters (`RtSunEngineOnly`),
the original's class-0 mask on that light, folded into the term: w x saturate(GB1.z x FC_Mult.z + FC_Add.z) (`rt_shadow.hlsl`'s
`RtSunClass0Mask`), with the composite's class-0 pair as it is before D-0316's override (`NativeShadowMaskInput::composite[0]`, bytes 8
and 24, `scene_pass_lighting.cpp`). GB1 is read on exactly the frames that read GB3 (the plan key's second word, bit 0). Every other
pixel, and every run without the flag, as before. `RtSunConstants` 192 to 208 bytes (`gb1`, `class0_mult`, `class0_add`). The unit test
`SunShadow` gains `builtin_f`: GB1.z 128 / 255, the pair (0.5, 0.25): the built-in set's lit pixels 128, the other set's as before.

The first build `build-g1a` (`c3dbcfbe6`, complete): every unit test passed, `SunShadow`'s new line `m011m011m0111111`.

### Its step reviews

1. Fresh Opus, high, `0f4af78d4..c3dbcfbe6`: one High, no Medium, four Low. H1 (the pair folded into w on every flagged frame, but D-0316's
   override of the composite's class-0 draw applies only where `mask_in.sun_unmasked`: in a cutscene's view, under `rt-sun-masked.flag`
   or in a sun-off view under `rt-sun-off-masked.flag` the composite writes the mask into t32.z too, so a built-in pixel carried it
   twice): fixed (`57ea168b7`), the pair given only where the override applies, (0, 1) elsewhere. L1 (the test's earlier built-in cases
   read GB1 uncleared and in the render-target state): GB1 cleared and made readable before the first built-in encode. L2 (GB1.z the same
   on every pixel): 128 / 255 on row 0, 64 / 255 elsewhere, the expectation `m011n011n0111111`. L3 (bytes 8 and 24 written twice, the
   production read untested): one pair of named offsets (`kCompositeMultZ`, `kCompositeAddZ`, now in `rt_scene.h`) for the override and the
   read (the read's choice then tested, review 2's L3). L4 (the chair's GB1.z cited 0.19 in one comment, 0 in another): rewritten in
   review 2's M1.
2. Fresh Opus, high, `c3dbcfbe6..57ea168b7`: no High, two Medium, four Low; criterion 1 (the mask once on the five frame states) held.
   M1 (the comment's « 0.19 and 0.70 before tranche 45's fix »: those were I-0140's means over a rectangle holding background, 0.174
   after that fix, and the same rectangle still 0.180 in lv14's world-3600; the chair's own pixels 0): the comments cite the chair's set-5
   pixels alone and say what the earlier values were. M2 (the original stores t32.z and the w as two UNORM8 values and multiplies them in
   float, `GXLightAcc_DDirLightShadowed1_ppo.asm` 177 to 186; the native rounded the product once, a step apart where w is fractional,
   the foliage share): the mask quantised to 8 bits before the product (`round(mask x 255) / 255`), the original's z exactly. L1 (three
   test-tool states, `rt-shadow-witness.flag`'s facing test, probe bit 2, and a GB1 slot missing while GB3's is not, leave a built-in
   pixel with no class-0 mask on a D-0316 frame): left, the first two are test tools that replace the term, the third drops the built-in
   rule whole for that frame (the pixels as D-0316, no engine-only casters either). L2 (the test caught only a vertical neighbour's read):
   GB1.z 200 / 255 on columns 1 to 3. L3 (the choice between the pair and (0, 1) untested): `RtSunClass0Pair` (rt_scene.h), the pair from a
   composite block and whether the override applies, used by the renderer and checked by `SunShadow` both ways, `fifth`'s pair from it.
   L4 (`rt_scene.h`'s comment without the condition, raw bytes): rewritten with the condition and the named offsets.
3. Fresh Opus, high, `57ea168b7..e22507ed9` (built as `build-g1c`, every unit test passed): no High, two Medium, five Low. M1 (the
   product of the quantised mask and w rounded once more into the mask's UNORM8 w, where the original multiplies its two UNORM8 values
   in float: at most half a step of light 0 apart on a built-in pixel whose w is fractional, the foliage share; exact where w is 0 or 1):
   left, an accepted departure of a test tool, said in the shader's comment; keeping the mask out of w would need a z write after the
   composite on the built-in pixels, a pass more for half a step. M2 (the comment's « 0.70 » was the chair itself near 1 in I-0140
   tranche 32's regression, not a background mean): rewritten. L1 (the test cannot see the quantisation: w is 0 or 1 there): left,
   the quantisation moves a byte by at most one step and the check allows one. L2 (`round` rounds halves to even, a UNORM store rounds
   them up): `floor(x x 255 + 0.5) / 255`. L3 (column 0's rows 1 to 3 held one value): 128, 64, 32 and 16 / 255, the expectation
   `m011n011o0111111`. L4 (the test wrote the block through the same named offsets the function reads): literal 8 and 24. L5 (no build
   recorded for the range): `build-g1c` (`e22507ed9`) passed.
4. Fresh Opus, high, `e22507ed9..a46e6c125` (built as `build-g1d`, every unit test passed, `m011n011o0111111`): no High, one Medium,
   four Low. M1 (the double rounding's bound is not half a step against the original's product of two UNORM8 values but up to 0.5 + q / 2
   steps, under one: 0.67 and 0.92 step in its examples with two and three foliage cards): the comment states it; the departure stays a
   test tool's, unmeasured, to be shown to Thomas with the rule if it is proposed as a default (the alternative, a z write after the
   composite, kept as a lead). L1 (a stale test comment) and L2 (« 0.70 the chair itself »: a mean over the same rectangle): fixed,
   comments only (`build-g1d`'s module unchanged by them). L3 (no fractional-w case tests the quantisation): left, as review 3's L1. L4:
   `build-g1d` recorded here.

## The run `i144-g1` (`build-g1d`, `a46e6c125`), 2026-12-08 07:18 to 07:25

Announced in the thread (07:13 for 07:18 to 07:40 Paris), the PC lent by the coordinator (« PC libre : ton RUN … est accordé »,
07:13). Three launches on the ASUS, every save restored by hash, no fault, exit 0: the chair under the flag (`Run-I113Chair.ps1 -Modes
native -MoreFlags light-observe,rt-sun-builtin`), the chair without it (the witness), the lava under it (part `lava95`, its one teleport
applied at its point). Not a measure.

OBSERVED, the chair (walk-5's crop 70 x 150 at (483, 420), ffmpeg signalstats YAVG as `Invoke-ValidatedWitness.ps1` reads it):

| Arm | Chair YAVG |
|---|---|
| `i144-lv14-chair-b-original` (the original) | 41.9 |
| `i144-g1-chair-d-native` (no flag) | 46.8 |
| `i144-lv14-chair-b-native` (the built-in sets' sun, engine casters alone) | 86.8 |
| `i144-g1-chair-b-native` (the same with the class-0 mask) | 46.6 |

The flagged run's rows: `native_sun_casters` `builtin` true, `native_sun_builtin_sets` entries 5 to 7 at {140000000, -1}, no
`graph_barrier_mismatch`; the built-in sets in force (6 and 7 at frame 2700, 6 at 3300 and 3600) have pixels only at 3600: set 6, the
chair alone (12,180 pixels), GB1.z 0 on every pixel (set 5 at 2700 and 3300 is `o391000`'s key {140000000, 40}, not built-in; the final review's M1). Sheet:
`evidence/I-0144/artifacts/s12-lava/g1-chair-orig-default-old-gb1z.png`.

VALIDATED-RERUN(I-0113 gap 2): `i144-g1-chair-d-native`, `build-g1d` (`a46e6c125`): chair YAVG 46.8, mark 39.1, band 30 to 50, PASS
(the runner `Run-I113Chair.ps1`, as lv14's rerun; its flags `chr-positions,world-pictures,gbuffer-pictures`).

OBSERVED, the lava (`Read-I144Lava.py`, sRGB 0 to 255, the three hold shots' range; `s12-lava/g1-regions.tsv`):

| Arm | Lava (r, g, b) | Stone (r, g, b) | Hair (r) | Orange share |
|---|---|---|---|---|
| `86a-orig` (the original, `i144-lv8`) | 226.6 to 228.7, 103.3 to 105.9, 64.5 to 65.5 | 31.6 to 31.9, 30.4, 30.0 to 30.1 | 68.1 to 74.3 | 0.366 to 0.371 |
| `94a-def` (no flag, `i144-lv14`) | 150.5 to 152.5, 41.8 to 44.0, 21.1 to 21.6 | 21.5 to 21.9, 20.7 to 20.9, 20.0 to 20.1 | 37.5 to 45.4 | 0.196 to 0.201 |
| `94a` (the built-in sun alone, `i144-lv14`) | 220.5 to 225.9, 97.6 to 101.3, 61.9 to 63.7 | 27.0 to 27.7, 22.3 to 22.6, 20.5 to 20.7 | 67.7 to 75.9 | 0.359 to 0.370 |
| `95a` (with the class-0 mask) | 222.6 to 228.7, 98.5 to 104.5, 62.3 to 65.0 | 27.0 to 27.5, 22.3 to 22.5, 20.5 to 20.7 | 65.5 to 77.6 | 0.360 to 0.371 |

The lava keeps the original's lit crust under the mask (its GB1.z 1): R 223 to 229 against 227 to 229, one shot (`after-1-3`) 2 to 5
units under the original's lowest on all three channels (unpaired spreads: no shared clock, D-0299); the stone stays redder and darker than the original's grey, as under
the built-in sun alone (INFERRED, RESULT-14: the lava's bounce in the traced GI). Sheet: `s12-lava/g1-lava-orig-default-gb1z.png`.

INFERRED: the built-in sets' rule with the class-0 mask gives both of its witnesses the original's look: the lava lit (GB1.z 1), the
chair dark (GB1.z 0), by one mechanism (the original's treatment of the engine's built-in light: its cascades' casters and its class-0
mask), no place named. The 16 other models seen with such a key (RESULT-14's list) are not seen under it yet.

## The census of the keys {area, -1}: where the rule can act

OBSERVED (a Sonnet worker, read-only, every run journal's `native_model_light_key` rows with a key {area, -1}; its notes not kept, the
list re-derivable from the journals named): of RESULT-14's 18 models, the Firelink five (`o401380`, `o001120`, `o401172`, `o000200`, the chair
`o404854`) are logged in play by `i144-g1-chair-b-native` (the chair's view); `o000200` at {132000000, -1} in play by `i140-e96-peak`
(Archdragon Peak's start, no picture flags) and in many cutscene runs; `o314011` at {131000000, -1} in play by `i140-e19-ros-nat`
(the Road of Sacrifices' start, with pictures) and by the cutscene 31000010; `m40_00_00_00_002050`, the bonfire `o000100` at
{139000000, -1} and {141000000, -1}, `c5260`, `o393000`, `c5030`, `c5010` and the Painted World's three only in cutscene runs
(39000020, 41000000, the ending, 32000010, 45000030, 40000040). No other model with such a key; every other -1 key is {-1, -1}.

INFERRED from the code: in a cutscene's view the rule changes nothing. D-0330 already gives such a view the original's sun casters
(the engine's, which the rule's built-in pixels meet) and keeps GB1.z on the sun in the composite (`mask_in.sun_unmasked` false, so
`RtSunClass0Pair` gives (0, 1)). The rule acts in play views alone: Firelink, the lava, Archdragon Peak's and the Road's starts.

OBSERVED, Firelink (`i144-g1-chair-b-native` against `-d-native`, the same walk): the only built-in pixels in the G-buffer frames are
frame 3600's 12,180, the chair alone, all GB1.z 0 (the other Firelink four, `o001120`, `o401172`, `o000200`, `o401380`, never sampled); the ten walk shots differ by a mean of 0.5 to 1.3 luma levels
(p99 6 to 19; `s12-lava/g2-diffs.tsv`, mean absolute luma difference, PIL's L), the character's pose and the embers apart (walk-2, 2.8,
p99 58: the camera stood elsewhere), the chair's crop the one change (86.8 under the
earlier rule, 46.6 now, 46.8 by default).

Run `i144-g2` (part `census96`, build `build-g1d`, 2026-12-08 07:45 to 08:07, six launches, EXIT 0, every restoration ok; the
runner `Run-I144Fog.ps1 -Part census96`): Archdragon Peak's start and the Road of Sacrifices' start, each as the original, the native
by default and the native under the flag, the camera turned round in twelve steps (two shots a step).

OBSERVED (`evidence/I-0066/artifacts/i144-g2-{peak,road}-96c{-orig,,-builtin}-turn`): the flag's runs log the built-in sets
(`native_sun_builtin_sets`: Peak entries 14 then 12, key {132000000, -1}, the model `o000200`; the Road entry 13, key {131000000, -1},
`o314011`); both models are admitted (`native_instance_rows`, `native_character_candidate`) but no pixel of their sets is in any of
the G-buffer frames (the Peak's 13, 3000 to 6600; the Road's 15, 3000 to 7200; GB3.w up to 13 at the Peak, 12 on the Road, never the
built-in entry in force at that frame). The shots under the flag differ from the default's
by a mean of 2.0 to 7.0 luma levels at the Peak and 1.0 to 2.2 on the Road (`s12-lava/g2-diffs.tsv`, PIL's L), near two shots of one
run at one step (Peak 1.8 to 5.8, Road 1.0 to 3.9; the snow's and the bonfire's motion; at the Peak's steps 1 and 12 a little above
both runs' own): no visible change from the rule in these views. Sheets:
`evidence/I-0144/artifacts/s12-lava/g2-peak-orig-default-gb1z.png`, `g2-road-orig-default-gb1z.png` (steps 1, 5, 12 and 1, 6, 10).
Outside the rule, seen in both native arms: the Peak whiter than the original, the Road darker, and on the Road's step 10 a square
of lit haze beside the bonfire the original has not (gaps for their lanes, not this one's).

INFERRED: of the 18 models with a key {area, -1}, the rule changes in play the lava (to the original's look) and the chair (to the
default's, 46.6 against 46.8; the chair the only built-in model sampled at Firelink); at the Peak's and the Road's starts nothing visible; in cutscenes nothing (above). The census's limit:
the 18 models are those of the areas the journals on record visited; an area never run natively (part of the DLC among them) may hold
another key {area, -1}, which the rule would change unmeasured.

## The rule as the default (commit `2ad080406`; D-0347, Thomas 2026-12-08 09:11: « Oui »)

Prepared while Thomas decided (asked 2026-12-08 08:10, the census and the sheets above), kept on his « Oui » (D-0347): 01's NativeSunBuiltIn
is on in play and in a bounded run, off beside `rt-path.flag` (the integrator's pixel sun meets every caster) and in a bounded run under
`no-rt-sun-builtin.flag` (the way back, a test tool: refused and journaled outside a bounded run); a stale `rt-sun-builtin.flag` is
retired (journaled, not read). The startup row's `builtin_refused` beside `rt-path.flag` alone. `Run-StartupTrace.ps1` takes
`no-rt-sun-builtin`; part `lava97` (`537ecee47`): the lava by default and under the way back; part `lava97cost`: the RtSun zone's cost, both ways. Build `build-g1e` (EXIT 0); after the step review's fixes `build-g1f` (`cb55988ed`, EXIT 0, the unit tests passed); `lava97` and `lava97cost` dry runs on it list their arms, the preflight refuses `build-g1d` (their logs in the session's scratchpad, not kept).

### Its step review (fresh Opus, high, `fbddbbf67..2ad080406`)

No High. M1: the rule was refused wherever `rt-path.flag` stood, in play too where the integrator is refused: now beside it in a
bounded run alone (a bounded run whose integrator 20 refuses for another reason keeps the rule off: left, a test's run, the comment
says so). M2: the built-in pixels' traversal cost unmeasured (RESULT-14's L8): part `lava97`'s arms `97m` and `97m-back`
(`rt-gpu-measure`, the RtSun zone by default and under the way back) before the merge. M3: the default changes play pictures beyond
the measured places: the census's limit written above; the commit stays off `main` until Thomas's word. L1: the runner refuses
`rt-sun-builtin` now, the parts that passed it marked as records. L2: `native_sun_builtin_sets` in play (64 rows at most), kept as the
rule's journal, its comment says so. L3: the comments that named the flag as the switch now name 01's NativeSunBuiltIn. L4: the
startup row's `builtin_test_off` under `no-rt-sun-builtin.flag`.

### The fixes' step review (fresh Opus, high, `537ecee47..cb55988ed`)

No High. M1: part `census96` would have launched two runs before the refused flag: `lava94`, `lava95` and `census96` out of
Run-I144Fog's -Part set (their blocks kept as records). M2: the cost arms were not measure launches: their own part `lava97cost`
(Measure, NoDebugLayer, a shot every 30 s, 70 s held, as the other cost parts). L1: the preflight requires, for `lava97` and
`lava97cost`, a dll naming `no-rt-sun-builtin.flag`. L2 (a bounded run whose integrator is refused under `rt-path.flag` keeps the rule
off): left, the comment says so, a test's run.

## The run `i144-g3` (`build-g1f`, `cb55988ed`, the rule by default), 2026-12-08 08:37 to 08:53

Five launches, offline, every save restored by hash, no fault (`evidence/I-0144/artifacts/i144-g3.log`, `i144-g3m.log`; the chair through
`Run-I113Chair.ps1 -Modes native`). The startup rows: `builtin` true by default, false with `"builtin_test_off":"no-rt-sun-builtin.flag"`
under the way back.

OBSERVED, the lava (`Read-I144Lava.py`, the regions as g1's, the three hold shots' range; `s12-lava/g3-regions.tsv`):

| Arm | Lava R, G, B | Stone R, G, B | Orange share |
|---|---|---|---|
| `97a` (the default) | 228.2 to 232.0, 103.4 to 104.7, 64.3 to 65.5 | 27.4 to 27.6, 22.4 to 22.6, 20.5 to 20.7 | 0.367 to 0.376 |
| `97a-back` (`no-rt-sun-builtin`) | 152.0 to 155.4, 44.3 to 45.7, 21.7 to 22.7 | 22.6 to 22.8, 21.0 to 21.1, 20.0 to 20.1 | 0.197 to 0.203 |

(The original, g1's table: R 226.6 to 228.7.)

VALIDATED-RERUN(I-0113 gap 2): `i144-g3-chair-native`, `build-g1f` (the rule by default): chair YAVG 46.7, mark 39.1, band 30 to 50,
PASS; no `graph_barrier_mismatch`.

OBSERVED, the cost (part `lava97cost`, a measure, the PC otherwise free; `baseline.json` measure true, debug layer off; `native_rt_gpu`,
600-frame windows, the held lava view's seven windows 6600 to 10200): the RtSun zone 338.3 to 338.5 us by default against 186.7 to
186.8 us under the way back (+0.15 ms, the built-in pixels' engine-only traversal and the GB1/GB3 reads); the frame 10.14 to 10.19 ms
against 10.00 to 10.05 ms (about +1.4 %). At the RT level (`pt_frames` 0), 1920 x 1080, one run an arm, the arms in a fixed order
(the default first).

## Reviews at the merge

### The final review (fresh Opus, xhigh, `main` `bf40782fa` ... `9315d1d63`, `build-g1g`)

No High, five Medium, nine Low; criteria 1 to 6 (the code) held, 7 (the records) not. M1 (Firelink's frames 2700 and 3300 counted as
the chair's set, and `i144-g2`'s frame counts and GB3.w maxima wrong): corrected above (the chair alone sampled at Firelink; the
Road's 15 frames, GB3.w up to 13 and 12; the conclusion unchanged). M2 (the double rounding not shown to Thomas before D-0347): said
in D-0347's « Open » and the Leads, told Thomas at the merge. M3 (the rule assumes stencil class 0): a lead and D-0347's « Open ».
M4 (RESULT-14's L4, L9 and L10 dropped at the promotion): carried in the Leads. M5 (the lava closed beside a measured departure):
the stone and the lava's top in the Leads and ROADMAP 12.1, STATE's « = » replaced by the numbers. L1 (no RETEST rows for the
FIXED-TOUCHED lines): the lines now say why none (the blocks unchanged). L2 (IN-FORCE over 40 KB): D-0347's line shortened. L3
(RESULT.md's evidence and index): completed. L4 (the offsets' file): corrected. L5 (the retired parts' dead blocks): removed. L6 (the
`native_sun_builtin_sets` row's mutex taken every collect in play after its 64 rows): left, one uncontended lock and an 8-word
compare a collect, inside the measured +0.15 ms's frame. L7 (the census's notes not kept): said, the list re-derivable from the
journals named. L8 (the branch behind `main`): `main` merged again before the merge. L9 (no run check of each arm's rule state): left,
the rows read and recorded above (`builtin` true by default, `builtin_test_off` under the way back).

### The integrity review (fresh Opus, `main...c009368ec`)

No High, no Medium, six Low, all on the records: L1 (the lava's one low shot), L2 (the difference figures' method and file: recomputed
in luma into `s12-lava/g2-diffs.tsv`, Firelink's corrected, « near » the run's own noise), L3 (the cost's conditions), L4 (the dry
runs' logs not kept), L5 (lv14's set rows), L6 (STATE's census wording): corrected above and in STATE.

### The merge

Merged into `main` 2026-12-08 09:57 (`cef050401`, `main` `60019a2fc` before it) on Thomas's « Oui » (D-0347); `Test-Project -MergeGate`
PASS on the branch (the 68 VALIDATED and 85 FIXED blocks unchanged); the launcher rebuilt (`build-launcher-gb1z.log`, EXIT 0, the
unit tests passed); the start check `Invoke-StartCheck.ps1 -Commit cef050401` passed (no refusal, restored). The disk rotation
(`Clear-DiskCache.ps1 -Apply`) is Thomas's to run (D-0345).

## Leads left

- The path integrator's own treatment of the built-in sets (the rule refused beside `rt-path.flag`: its pixel sun meets every caster).
- The areas never run natively (the census's limit).
- The stencil class of a built-in pixel (the final review's M3): the rule assumes class 0 (the chair's, dark in the original); a pixel the
  original marks 0x10 takes t32.z 1 there (the pair of 10D01E), which the rule would darken by GB1.z; the writer of 0x10 unknown
  (RESULT.md « Uncertainty »); a `reference-stencil` run at a built-in model's view would read it.
- RESULT-14's L4 (`BuiltInLight` against `Build`: a key whose record the banks lack takes the built-in record without the rule), L9 (no
  test of a set past 31) and L10 (reflections, GI and the paths still meet every caster and take no class-0 mask: the lava lit on
  screen, shadowed in its reflections and bounce).
- The stone beside the lava darker than the original's (`97a` 27.4, 22.4, 20.5 against `lv8`'s original 31.6, 30.4, 30.0) and the
  lava's R up to 232 against 228.7: INFERRED the bounce (L10), unmeasured.
- The double rounding where w is fractional (step review 4's M1): under one step of 255, on the foliage share's pixels only; not shown
  to Thomas before D-0347 (the final review's M2), told him at the merge; unmeasured; a z write after the composite would remove it.
- No fractional-w unit case of the quantisation (step reviews 3 and 4, L1 and L3).
