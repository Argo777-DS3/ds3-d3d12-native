# I-0144 result, part: 12.1, the Road darker and the Peak whiter than the original

One part of [I-0144's RESULT](RESULT.md) (the index), lane A, branch `claude/a-i144-road` from `claude/a-i144-haze` (`edfbafcf8`, RESULT-16's
candidate `fa866a6f3` included, not merged).

The brief (the coordinator, 2026-12-08 14:34, ROADMAP 12.1 step 4's open rows; RESULT-15's census, run `i144-g2`): the Road of Sacrifices
darker than the original (step 4's -17, a surfaces' gap, not the fog's: RESULT-16's `i144-h7`), then Archdragon Peak whiter.

Figures: `Read-I144Arms.py` (this part), each run's twelve steps of census96's ring (shot 1), the whole picture's mean luma (PIL's L, of
255, RESULT-15's and -16's figure) and its mean Rec. 709 luminance on the decoded sRGB picture (linear, x 1000).

## The Road: the run `i144-r1` (part `road105`, `build-h1g`), 2026-12-08 14:46 to 15:04

Five launches at the Road's start, census96's ring, EXIT 0, every restoration ok (`evidence/I-0144/artifacts/s14-road/runs-r1.log`): the
original (`105o`), the default (`105d`), the original's sun casters and GB1.z on the traced sun in play (`105m`, `rt-sun-masked`: D-0316's
rule taken back), the sun through every alpha-tested card (`105a`, `rt-sun-skip-alpha`) and without the sun (`105s`, `no-sun`).

OBSERVED, the twelve steps' mean (luma / linear): the original 69.5 / 82.7 (`i144-g2`'s 69.4 / 82.5), the default 56.6 / 55.1 (-12.9),
`105m` 73.6 / 90.2 (+4.1), `105a` 56.7 / 55.4 (-12.7), `105s` 42.9 / 34.9 (-26.6). By step (luma), the original / default / `105m`:
65.4/49.4/60.2, 65.3/46.4/58.8, 65.7/46.0/59.2, 69.5/51.9/64.6, 80.9/60.3/76.3, 91.0/70.8/90.0, 88.4/73.7/92.0, 76.3/65.7/81.9,
60.6/58.6/74.3, 53.8/49.4/72.4, 56.7/54.1/78.1, 60.4/52.9/75.0. The sheet (steps 2, 6, 10; the original, the default, `105m`): the
default's columns carry the canopy's dappled shade and a blue cast, `105m`'s are lit evenly and warm as the original's; at steps 9 to 12
`105m` adds the RESULT-16 square of lit haze at full strength (the fog's sun under the same casters), which is why it overshoots there.

So the Road's deficit is D-0316's rule (every caster of the sun traced, no GB1.z in play): the models it adds to the engine's casters
(the canopy, which the original's cascades do not draw, and INFERRED the cliffs' map pieces) shade the Road where the original lets the
sun in. Not the cover nor the GI (the sun's share alone, `105d` - `105s`, is 13.7 of
luma; the original's sun-lit look comes back with `105m`).

`105a` is void, the pilot's error: in `rt_shadow.hlsl` the foliage pass (probe bit 8, D-0318's default) returns before
`rt-sun-skip-alpha`'s bit 2 is read, so the arm ran as the default (its figures the default's within 0.7). The leaves' share is run again
with `no-rt-sun-foliage` beside it (part `roadpeak109`).

## The Road: the run `i144-r2` (part `road107`, `build-h1g`), 2026-12-08 15:14 to 15:17

One launch at the Road's start, census96's ring, the default with `rt-sun-added-names` (the pictures the default's), EXIT 0, the
restoration ok (`s14-road/runs-r2.log`). OBSERVED (`i144-r2-road-107n-turn/startup.jsonl`, 75 `native_sun_added_model` rows, 68
`suppressed` false, 7 objects true): the rule adds to the sun's casters 50 of the Road's own map pieces (`m33_00_00_00_*`: the ground and cliffs
`003xxx`, the trees `331003` and `331004`, the high pieces `900400` to `903440`, 100 m wide, their tops 68 to 117 m above the eye, and
`003200`, 138 m wide), 11 of the High Wall's side (`m31_00_00_00_*`), the far backdrops `o008800`, `o008801`, `o008805`, a dozen objects and
one character (`c2210`). So in the original almost no map piece of the Road casts the sun (their shade is what GB1.z bakes).

## Archdragon Peak: the run `i144-r2` (part `peak106`, `build-h1g`), 2026-12-08 15:17 to 15:32

Four launches at the Peak's start, census96's ring, EXIT 0, every restoration ok (`s14-road/runs-r2p.log`): the original (`106o`), the
default (`106d`), the sun as authored (`106z`, `no-rt-sun-zones`: D-0329's 45-degree turn taken back) and without the traced fog
(`106f`, `no-rt-fog`).

OBSERVED, the twelve steps' mean (luma / linear): the original 141.1 / 330.1 (`i144-g2`'s 140.2), the default 146.7 / 347.3 (+5.6),
`106z` 121.6 / 272.3 (-19.5), `106f` 142.3 / 333.0 (+1.2). By step (luma), the original / default / `106f`: 112.4/127.0/118.3,
124.6/127.0/124.1, 154.0/151.6/149.0, 162.2/163.9/164.1, 164.7/170.8/170.7, 158.8/160.9/159.1, 152.6/151.4/151.3, 145.4/142.8/140.6,
154.9/150.8/147.0, 145.5/154.3/146.4, 117.2/136.8/126.6, 101.0/123.6/110.4. The sheet (steps 1, 11, 12, facing the building): the
default's stairs and ground in the sun where the original's lie in the building's shade (D-0329's turn: they stay lit in `106f`), and a
milky veil over the building's foot (the traced fog: gone in `106f`).

So the Peak's surplus is the traced fog's veil for about four fifths of the mean (+5.6 to +1.2) and D-0329's turned sun for the rest,
concentrated where the camera faces the building (steps 1, 11 and 12: +15 to +23, of which the veil +9 to +13; step 10 +8.8, the veil 7.9). The authored sun (`106z`)
puts the whole view in the building's shade (-19.5): D-0329's 45 degrees stays the closest of the angles tried.

## The Road: the run `i144-r3` (part `road108`, `build-h1g` copies), 2026-12-08 15:39 to 15:53

Four launches at the Road's start, census96's ring, EXIT 0, every restoration ok (`s14-road/runs-r3.log`), each from a copy of `build-h1g`
(`build-h1g-skip<k>`, the same module) holding `rt-sun-added-skip.txt` with one model-name prefix, `rt-sun-added-names` beside it: the high
pieces (`m33_00_00_00_9`, 5 skipped rows), the trees (`m33_00_00_00_331`, 2), the ground and cliffs (`m33_00_00_00_003`, 35), the High
Wall's side (`m31_`, 11).

OBSERVED, the twelve steps' mean (luma / linear), against the original 69.5 / 82.7 and the default 56.6 / 55.1 (`i144-r1`): the high pieces
skipped 56.7 / 55.3, the trees skipped 72.5 / 88.2 (+3.0), the ground and cliffs skipped 58.4 / 57.9, the High Wall's side skipped 56.6 / 55.1.
By step (luma), the trees skipped: 59.8, 58.2, 58.9, 64.6, 76.2, 89.2, 90.8, 79.8, 71.6, 70.1, 76.5, 74.1 (the original 65.4 to 91.0, and
above it at steps 9 to 12, RESULT-16's square lit at full strength there as in `105m`).

So two models make the whole deficit: the map-piece trees `m33_00_00_00_331003` and `331004` (each a leaf crown, MTD `M[A]_e`, a leaf
atlas with alpha 0 on 81 % of its texels, and a bark mesh: tranche 5's `woods-trees/REPORT.md`), about 20 and 30 m from the bonfire,
their crowns over the path and the columns. The original's cascades do not draw them; D-0316's rule traces them. Whether their crowns
(0.8 a card, D-0318) or their trunks and limbs make the shade: part `roadpeak109`.

## The runs `i144-r4` (part `roadpeak109`, `build-h1g`), 2026-12-08 16:01 to 16:08

Two launches, census96's ring, EXIT 0, both restorations ok (`s14-road/runs-r4.log`): the Road with the sun through every alpha-tested
card and the foliage pass off (`109l`, `rt-sun-skip-alpha` and `no-rt-sun-foliage`), the Peak without the mist (`109m`, `no-rt-fog-mist`).

OBSERVED, the twelve steps' mean (luma / linear): `109l` 58.9 / 61.0 (the default 56.6 / 55.1, the trees skipped 72.5 / 88.2), by step
52.9, 51.8, 53.8, 60.8, 69.9, 77.0, 75.4, 65.5, 54.1, 45.3, 48.9, 51.1; `109m` 141.9 / 332.0 (the original 141.1, the default 146.7,
without the traced fog 142.3), steps 1, 11, 12 114.0, 127.8, 111.6 (the original 112.4, 117.2, 101.0).

So at the Road the two trees' crowns make at most about a sixth of their shade (+2.3 of +15.9, an upper bound: `109l` turns the foliage pass off for every card; the steps facing the path, 4 to 7, up to +10), their
trunks and limbs the rest; at the Peak the veil is the mist (level 1, D-0339's default), its share +4.8 of the +5.6, D-0329's turned sun
the rest (steps 1, 11, 12 still +2 to +11 without the mist).

## Farron's doorway and the Peak bridge: the run `i144-r5` (part `doorbridge110`, `build-h1g`), 2026-12-08 16:19 to 16:47

ROADMAP 12.1's two leftovers (RESULT-07 « Farron's doorway », RESULT-09's `i144-br5`, RESULT-10 « Irithyll's distance »). Eight launches,
EXIT 0, every restoration ok (`s14-road/runs-r5.log`): Farron's d35 view (three holds) and the Peak bridge's chain (fourteen steps), each the
original, the default before D-0348, without the mist (`no-rt-fog-mist`) and without the place's reference (`no-rt-fog-place`, D-0335).
Figures `Read-I144DoorBridge.py` (PIL luma; the doorway's box x 14 to 236, y 200 to 640, borderless frames: compare inside this run).

OBSERVED. Farron, whole / doorway / the doorway's green over red: the original 34.5 / 54.9 / 1.08, the default 34.9 / 55.4 / 1.09, without
the mist 34.9 / 56.0 / 1.08, without the place's reference 34.1 / 41.9 / 1.13. The bridge, steps 13 and 14 (the bridge's base), whole: the
original 121.1, 113.0, the default 141.1, 145.1, without the mist 131.5, 137.5, without the place's reference 133.6, 138.1; the hops' steps 2
and 3: the original 77.5, 80.4, the default 139.4, 132.5, without the mist 125.6, 115.0.

So Farron's doorway meets the original now (RESULT-07's grey haze, 83 against 54 under `build-a2b`, is gone under today's default: the
mist's and the roof rules' later work); closed. The bridge's base stays +20 and +32: the mist about 9 of it (gone with D-0348), the place's
reference (D-0335) about 7, the rest D-0329's turned sun (INFERRED, as RESULT-06 and -10 read it). Both D-0335 and D-0329 are Thomas's.

## D-0348 (Thomas, 2026-12-08 16:30) and its code

Thomas's « 1 B oui » (decisions/LOG.md D-0348): RESULT-16's candidate kept (the fog's sun stopped by the cards, `fa866a6f3`), the Road's
trees kept in the sun's casters (D-0316), no mist at Archdragon Peak. Code (`115e7be58`): a place row `{3200, kRtFogMistPlaceNone}` in
`kRtFogMistPlaces`, read as none by `RtFogMistFrameLevel` (`rt_fog.h`; unit tests in `rt_scene_test.cpp`; the place row prints 255 there);
RESULT-16's diagnosis flags (`rt-fog-roof-soft`, `-roof-off`, `-no-wisps`, `-wisps-soft`) dropped, `rt_reflect.hlsl` and `rt_scene.cpp`
back to main's; their runner parts (`haze99` to `haze104c`) still run on RESULT-16's builds only (the preflight). `build-h1i`, 188 PASS.

**Step review** (fresh Opus, high, `main...115e7be58 -- native/`; no High): **M1** I-0149's medium reference arm (`rt-path-medium-ref`) traces
its cell sun at the integrator's card share (0.8) while the fog's cells now stop it at 0: first refused without `rt-fog-sun-cards-pass`
(`86801ca9d`), then (the second review's M1: that broke lane B's T7 runner's arms at launch, and a cross-run comparison needs the flag on
every arm) accepted as on main, the limit stated in the code and told to the coordinator for lane B (`af442a1c4`). **M2** the preflight's
`$dll` assignment sat inside a comment: on its own line. **L1, L2** stale comments (the card share, « 0 none »): fixed. **L3** the cards
flag refused without the traced fog: a row. **L4** `rt-fog-sun-cards-opaque.flag` added to Run-StartupTrace's stale list; its pattern keeps
the dropped flags for RESULT-16's builds. **L5** the view level's B area tested. **L6** doorbridge110's comment.

**Second step review** (`115e7be58..86801ca9d`; no High): **M1** above. **M2** doorbridge110 not pinned to its build: the preflight refuses
a D-0348 build for it (the UTF-16 literal `rt-fog-sun-cards-pass.flag`) and control111 one without D-0348's code (its refusal row).
**L1** the refusal's « 0.8 »: gone with the refusal. **L2** FogSunShare's comment: rewritten. **L3** `Read-I144DoorBridge.py` not in the
commit message: noted here.

**Third step review** (`86801ca9d..af442a1c4`; no High, no Medium): **L1** FogSunShare's comment names fog_solve for fog_light, **L2**
RtPathMediumRows' header (`.x` FillRtReflectFrame's): fixed. **L3** the reference arm's row does not say the fog's card share, and under
the cards the reference's banks lose their self-shadow factor (`a.a` 0): stated in the code's comment, the row lane B's (I-0149). **L4** the
preflight reads the dll twice: left (time only).

## The control: the run `i144-r6` (part `control111`, `build-h1k`, D-0348's default), 2026-12-08 17:09 to 17:33

Four launches, EXIT 0 each, every restoration ok (`s14-road/runs-r6.log`, `-r6b`, `-r6c`): the Road's, the Peak's and Farron Keep's
starts on census96's ring, the Peak bridge's chain. The first series stopped after the Peak (17:16): the runner's roof check asked
fog_roof's dispatch, which the Peak no longer has (no mist); the check now asks none where every keyed place has no mist (`3cc2aa8f1`),
the last two launches run after it on the same build. The Peak's run folder keeps that stop's `chain-refused.txt` (the old check's
words; its pictures and journal whole). `rt-fog-sun-cards-pass.flag`, the way back, was not run here (part `cards112` below).

OBSERVED (`Read-I144Arms.py`, luma / linear, against the original and the default before D-0348): the Road 53.7 / 50.4 (69.5, 56.6;
steps 9 to 12 52.4, 43.6, 47.3, 48.6 against 58.6, 49.4, 54.1, 52.9: RESULT-16's square gone, the cards stopping the fog's sun), the Peak
142.0 / 331.6 (141.1, 146.7; `109m` 141.9), Farron Keep 32.5 / 22.8 (its original 32.9, the default 32.5: unchanged). The Peak
bridge (whole frame, steps 13 and 14): 135.0, 138.4 (the original 121.1, 113.0; the default before 141.1, 145.1; `110m`, the mist off on `build-h1g`, 131.5, 137.5: the 3.5 and 0.9 between them read as launch
spread, not measured). Journals: the Peak's keyed
place rows `place_level` 255 (the row prints `kRtFogMistPlaceNone`, 0xFF; `RtFogMistFrameLevel` reads it as no mist), the Road's 3.

## The cards rule elsewhere: the run `i144-r7` (part `cards112`, `build-h1n`), 2026-12-08 18:09 to 18:34

The final review's M2. Nine launches, EXIT 0, every restoration ok (`s14-road/runs-r7.log`; every run's checks passed, the split
`I144Fog-RunChecksB.ps1` included; the pass arms' row `"on":true`): Farron Keep's (d35's view), the Cathedral's and Irithyll's starts,
three holds, each the original, D-0348's default and `rt-fog-sun-cards-pass`. Figures `Read-I144Cards.py` (PIL luma, the holds' mean).

OBSERVED, whole / upper / lower (Farron also the doorway and its green over red): Farron the original 34.9 / 31.2 / 38.6 / 54.9 / 1.08,
the default 34.8 / 32.1 / 37.5 / 54.7 / 1.09, the pass 34.8 / 32.2 / 37.5 / 55.2 / 1.09; the Cathedral 35.0 / 31.4 / 38.6, 31.4 / 28.9 /
33.8, 31.4 / 29.0 / 33.9; Irithyll 82.7 / 94.5 / 70.9, 95.1 / 106.1 / 84.1, 95.2 / 106.3 / 84.1. Default against pass, each hold's mean
absolute difference / pixels past 8 levels: Farron 0.67 to 0.74 / 0.2 to 0.5 %, the Cathedral 1.48 to 1.53 / 1.9 %, Irithyll 1.78 to 2.00 /
2.4 to 3.3 % (two launches: not separated from the launches' spread, no same-arm pair run).

So the cards rule moves these three views by 0.2 luma at most on the whole frame and its halves, 0.5 on Farron's doorway box: harmless there (OBSERVED for these views; the cutscenes
not measured). Farron's doorway meets the original on D-0348's build too (54.7 against 54.9). The Cathedral's -3.6 and Irithyll's +12.4
against the original are there with and without the rule (not this branch's: RESULT-15's census).

## Where it stands (2026-12-08 18:40)

D-0348 applied and checked (`i144-r6`, `i144-r7`); the reviews at the merge answered (below); the branch goes to the merge. Left for 12.1, Thomas's: the Peak bridge's base
(+14 and +25 over the original: D-0335's place reference and D-0329's turn), the Road 16 luma under the original (D-0316's real shade,
kept), the Ariandel chapel, Snowfield and the lit cumulus (ROADMAP 12.1 step 4). The Peak's row is a choice for that zone (D-0348),
not a fix to the mist's law: the level-1 mist's share in the other surpluses still open (Irithyll +12.4 in `i144-r7`, Snowfield) is not
measured. `build-h1g-skip*` deleted (2026-12-08 18:05, D-0142):
part `road108` needs them rebuilt (its preflight refuses a folder without `rt-sun-added-skip.txt`).

## Reviews at the merge

**Final review** (fresh Opus, xhigh, `main...089f2a665`; no High). **M1** the medium reference arm (`rt-path-medium-ref`, lane B's
I-0149 T7) traced its cell sun at the integrator's card share (0.8) where the fog's cells stop it at 0 by default: cells and reference
disagreed under a canopy unless every arm carried `rt-fog-sun-cards-pass`. Fixed (`198064614`): `RtPathMediumRows` copies the fog's own
share (`RtFogConstants`' `fog_medium.x`) into `fog_path.w` under the arm, FogLeg's reference reads it; the pixel's sun keeps the
integrator's. Its step review (`089f2a665..198064614`, no High, no Medium): **L1** RtPathMediumRows' header ambiguous, **L2** the arm's
row did not say which share: both fixed (`7c6bfd8f5`, the row's `"cell_sun":"fog","cards":"stop"` or `"pass"`); no run of the arm on
this branch (lane B's). Their step review (`4b0f9720c..7c6bfd8f5`, no High, no Medium): **L1** the fields written on a refused row
too, **L2** « pass » not a value (the probe's share, 0 with `no-rt-sun-foliage`): comments (`7f1ba578d`); **L3** lane B's runner
(`Run-I149T7.ps1`) reads neither field: told to the coordinator for lane B. **M2** the cards rule measured at three starts only, cutscenes not: part `cards112` (run `i144-r7` above: 0.2 luma at most); the
cutscenes stay unmeasured (the rule applies there too: the fog's sun in a cutscene stops at the cards). **L1** the roof check under
`$mistNone` asked nothing: it now requires `roof_frames` 0 (`68333134a`). **L2** RESULT-17's first parts not pinned: road105 to
roadpeak109 and peak106 refused on a D-0348 build, road108's copies checked for `rt-sun-added-skip.txt` (`ee230f9dd`; road105's `105a`
void, as `i144-r4` says). **L3** `build-h1g-skip*` claimed deleted: deleted 18:05. **L4** STATE's « Updated » and stale rows: rewritten
at the checkpoint. **L5** figures: the LOG's « about 13 » now 12.9 before « oui » and 15.8 with it; RESULT.md's « the rest D-0329 »
INFERRED; RESULT-16's stale lines; the bridge's 135.0/138.4 against `110m`'s 131.5/137.5 read as launch spread; the crowns' +2.3 an upper
bound. **L6** sizes: `I144Fog-RunChecks.ps1` split (`I144Fog-RunChecksB.ps1`), ROADMAP and IN-FORCE under their targets. **L7** the
place row's 255 explained above. **L8** the way-back flag first run in `i144-r7`; the Peak's `chain-refused.txt` noted. **L9** RESULT-16's
haze parts kept: they run on RESULT-16's builds (the preflight), their flags gone from D-0348's. **L10** `build-h1m` finished, 188 PASS.

**Integrity review** (`main...3dfd52f5a`, the final tree, read-only; no High, no Medium; the figures re-computed from the run folders): six Lows,
all in the records, fixed: **L-a** the cards rule's 0.2 holds for the whole frame and its halves, Farron's doorway box moves 0.5;
**L-b** RESULT-16's « 0 to 6.6 » is 0.1 to 7.1 (step 11); **L-c** `i144-r2`'s census 68 unsuppressed and 7 suppressed objects, 11 High
Wall rows; **L-d** `105a` within 0.7 of the default; **L-e** the Peak's concentrated steps 1, 11 and 12 (step 10 +8.8); **L-f** the Peak's
row a choice for that zone, the mist's share elsewhere unmeasured (« Where it stands »).

**The merge** (2026-12-08 18:45): `main` `846cba608` (`Test-Project -MergeGate` passed on the branch: the 68 VALIDATED and 85 FIXED
blocks unchanged; `Test-Project` from the main checkout after). The launcher rebuilt from `main` (188 PASS,
`s14-road/build-main-846cba608.log`); the start check `start-846cba608` passed (19:00, restored).
