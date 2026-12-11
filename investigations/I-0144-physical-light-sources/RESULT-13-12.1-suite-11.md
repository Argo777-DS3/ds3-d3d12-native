# I-0144 result, part: 12.1 suite 11 (the grains indoors, the lava, the crystals)

One part of [I-0144's RESULT](RESULT.md) (the index), lane A, branch `claude/a-i144-grains` from `main` `2a815e68b`.

The coordinator's brief (2026-12-07, ROADMAP 12.1's leftovers): the dust's grains indoors only (« ne doivent pas s'allumer
dehors », wooden interiors such as the Archives: Thomas 2026-12-06 06:36, D-0339's grains v6), the lava, the crystals.

## The grains only under a roof (2026-12-07)

### Step 1: the mist's roof rule at each grain (commits `79a955fd8`, `1c15b6fdf`, `1d467c1d7`)

- The code: under `rt-fog-covered` (a bounded run's test flag), a grain FogMotes would add is added only if its own world point
  passes the mist's and the banks' roof rule (`FogPointRoofed`, factored out of `FogCellCovered`: an opaque roof straight up within
  60 m, cut-outs no roof, and on each world axis a side point 1.5 m off it, or 0.1 m short of a surface stopping the side path,
  under a roof too). The single ray up with the cut-outs a cover (`FogCovered(p, true)`) had let run `i144-fg12`'s grains into the
  Archives' courtyard ([RESULT-09](RESULT-09-12.1-lava-fog-mist.md)). The dust keeps its single ray.
- DXIL (`Compile-I144Dxil.ps1`, `Compare-I144DxilOps.py`; `evidence/I-0144/artifacts/s11-dxil/dxil-compare.txt`): `fog_apply`
  alone differs (the eight side and up queries added), the other programmes byte-identical.
- The trails reader `Read-I144Trails.py` (new): per pixel the max over time minus the median over time of a run's hold film
  (15 fps, 3 to 7 s), the pixels above 8 counted at the film's size and at 960 x 540 (RESULT-09's counts). Characters, flames and
  embers count too: a grains-off control at the same point tells them apart.

**Step review 1** (fresh Opus, high, `8519af9d3..79a955fd8`; the reviewer's severities): M1 the trails counted only after a scale
to 960 x 540, where a 0.7 px grain is lost: fixed, both counts. L1 the cost's wording (rays per pixel, not per grain): fixed. L2
FogCovered's comment still named the single ray for the grains: fixed. L3 the reader's argument names: fixed. L4 the reader
overwrote earlier PNGs: fixed (refused).

**Step review 2** (fresh Opus, high, `79a955fd8..1c15b6fdf`): M1 the reader refused some inputs after reading films and wrote as it
went: fixed (every refusal before any work, the PNGs and `trails.tsv` written at the end). L1 to L3 part `lava81`'s comment
(heights, distances, floors not confirmed): fixed. L4 the earlier runs' counts stored nowhere: fixed
(`evidence/I-0144/artifacts/s11-trails-earlier/`, `fg12`, `fg13`, `fg14` read again: `fg13`/`fg14`'s 144 502 and 152 750 at the
library found again at 960 x 540; RESULT-09 points there). L5 the reader's window, type and probe: fixed (hidden, uint8, one
probe). L6 the run checks do not confirm `rt-emissive-x4` or `rt-no-light-free`: left to a manual read of the journals'
`native_test_flag` rows after the lava run.

### The runs `i144-gs1` and `i144-gs0` (the grains' series)

`Run-I139Tour.ps1` (`build-s11a`, teleports to five points of the Grand Archives, `grains-s11-rows.txt`, `-NoReference -NoKeep
-LookSweep 2,-300,2 -Film 15`), the PC lent by the coordinator, offline, borderless on the ASUS; `i144-gs1` 14:34 to 14:55 Paris
(`rt-fog-dust-2`, `rt-fog-motes-fine`, `rt-fog-covered`), `i144-gs0` 14:55 to 15:04 (the same without `rt-fog-motes-fine`, two
points, `grains-s11-off-rows.txt`); every save restored by hash, no fault, exit 0 (`runs-gs1.log`, `runs-gs0.log` beside the
trails).

OBSERVED, the trails (`evidence/I-0144/artifacts/s11-trails-gs1/`, `s11-trails-gs0/`; pixels above 8, film size / 960 x 540):

| Point | `i144-gs1` (grains, covered) | `i144-gs0` (no grains) |
|---|---|---|
| bonfire (the walled courtyard, outdoors, no beam) | 89 520 / 20 988 | |
| hall (the courtyard before the hall) | 921 373 / 235 575 | 67 293 / 15 530 |
| candles-low | 733 407 / 183 432 | 303 552 / 73 214 |
| candles-high | 261 231 / 64 836 | |
| glass-hall | 163 305 / 38 753 | |

At the hall point, `fg12` (the single ray, cut-outs a cover) gave 920 841: the roof rule removed nothing there. The trails picture
(`trails-i144-gs1-archives-hall-nat.png` against `trails-i144-gs0-archives-hall-nat.png`) shows the grains over the whole courtyard
in front of the gothic facade, the sky above in the frame. OBSERVED, the camera's openness (`native_rt_fog_reference`, a row every 600
calls, the last before the film): at the hall after the teleport 0.104 and 0.082 (`gs1`), 0.100 and 0.0227 (`gs0`); before it, at
the bonfire's walled courtyard, 0.104 and 0.107 (`gs1`); the interiors near 0 (`candles-low`
9.5e-7, `glass-hall` 0, `candles-high` 0.0156, one direction in 64). The rows are not the film's frames: the openness under the
camera's gate (0.02 to 0.06) during the film is not read.

INFERRED: the courtyard point is under a cornice (an opaque surface about 16 m straight up, the geometry tool's reading at the point),
its side points too, so the roof rule holds there although the sky is open beside it; the camera's openness in this courtyard
ranges over the gate's own bounds, so the camera's gate cannot tell it from a room with one window.

### Step 2: a cone of cover above each grain (commit `eab74bdc0`)

- The code (`FogMoteEnclosed`): four rays tilted 30 degrees off straight up (`RT_FOG_MOTE_CONE_SIN` 0.5, `kRtFogMoteConeSin`,
  compared by the build), at the azimuths 45, 135, 225 and 315 degrees, each meeting an opaque surface (cut-outs no roof) within
  the height 60 m (`FogCoveredAlong`, the ray of `FogCovered` along any direction), then the roof rule; one to thirteen rays a
  pixel for each grain that would be added there. `FogCovered` is now `FogCoveredAlong` straight up.
- DXIL (`evidence/I-0144/artifacts/s11b-dxil/dxil-compare.txt`, `cache-s9`'s headers): `fog_apply` alone differs (four queries
  added); `fog_solve_roof_medium` the same operations placed otherwise; the 36 others byte-identical. `Compile-I144Dxil.ps1` now
  refuses a build folder without the `nrd/` and `rtxdi/` headers (`build-s11a` has none: the script had written no programme there).

**Step review 3** (fresh Opus, high, `1d467c1d7..eab74bdc0`; the reviewer's severities; criteria 1 to 4 and 6 held, nothing High):
M1 the cone not measured where the grains must stay: four fixed rays may leave through a high window by which a beam comes (the
grains in the beam cut, the dark kept), and may still miss the sky at other azimuths: answered by the run `i144-gs2` (below), the
five points of `gs1` against `gs1` and `gs0`. L1 two comments still named the roof rule alone (`rt_reflect.hlsl`'s RT_FOG_COVERED
line, `scene_pass.h`'s `rt_fog_covered`): fixed. L2 the comment's « its first ray or the up ray ends the test » (the up ray comes
fifth): fixed. L3 `Compile-I144Dxil.ps1`'s new refusal came after the `rtxdi/` search and tested an `nrd/` folder only: fixed (the
`rtxdi/` folder and `nrd/NRDConfig.hlsli` tested by literal path before any work; after the compiles, every programme missing or
not rewritten since the start fails the script; tried on `build-s11a`, refused before its output folder, and on `cache-s9`, 38
programmes). L4 the cost (up to thirteen queries a pixel of an interior grain, against up to nine, fewer where a side stop is within the inset; `fog_apply`'s registers
unmeasured): left, a test flag's; to measure flag off and on at `candles-low` before the flag becomes a default. L5 a drifting grain
switches on or off at once as it crosses the cone's slanted bounds (the roof rule's already did): left and recorded; a fade by the
share of the cone's rays that meet a roof if the films show it. The comment fixes are comments only: `build-s11b` (`eab74bdc0`) is
the run's build.

**Step review 4** (fresh Opus, high, `eab74bdc0..0df2bf12e`, the fixes above; nothing High or Medium): L1 the reordered comment
still readable as « the up ray ends the test »: fixed. L2 the `rtxdi/` search through a wildcard path: fixed (`-LiteralPath`). L3
« every programme » meant every entry the regex parsed: fixed (the script refuses when it parses fewer entries than the list's
`@(`; 38 of 38 today, 38 programmes written from `cache-s9`).

### The run `i144-gs2` (the cone at 30 degrees)

`build-s11b` (`eab74bdc0`), the five points and flags of `i144-gs1`, 15:34 to 15:55 Paris, the PC lent by the coordinator, every
save restored by hash, no fault, exit 0 (`runs-gs2.log`). OBSERVED (`evidence/I-0144/artifacts/s11-trails-gs2/`, film size / 960 x
540; `gs1` and `gs0` above): bonfire 87 975 / 19 707; hall 107 960 / 26 864 (`gs1` 921 373, `gs0` 67 293); candles-low 508 601 /
127 459 (`gs1` 733 407, `gs0` 303 552); candles-high 277 707 / 68 955 (`gs1` 261 231); glass-hall 350 764 / 85 801 (`gs1` 163 305).
The pictures: at the hall the grains over the courtyard are gone; a band of grains is left over the frame's upper right, along the facade's top,
close to the wall under its arcades and cornice. At candles-low the grains' field in the top right is kept as in `gs1`; the counts
there are moved by other moving things (`gs1` a large shape in the centre, `gs2` one at the top left, `gs0` neither; the dust's
soft dots in all three). At glass-hall the count's rise is the whole frame's change of light (the background grey in the picture)
and the character's sparks, not grains; the grains by the window, top left, kept.

INFERRED: at this one courtyard view the cone removes about 95 % of the trail pixels' excess over the control (854 080 to 40 667;
the right third alone keeps about 12 % of its excess, 35 502 against `gs0`'s 1 528 and `gs1`'s 287 565 by the integrity review: far
grains are dots and weigh little in the trail count, so the band is more visible than the 95 % says);
the interiors' grains are kept in the pictures, which the counts alone cannot tell (other moving things indoors). The band left is
outdoors, under a deep overhang. Not tested: a second outdoor point with a beam (the bonfire point has none, so it tests nothing
about the cover), and the tilt at other courtyards' proportions (`gs3` below shows the verdict hangs on the buildings within the
reach).

### The run `i144-gs3` (the cone at 45 degrees) and the 30 kept

`build-s11c` (`e6255ac65`, the tilt's sine 0.70710678), the same five points and flags, 18:22:35 to 18:43:49 Paris (`runs-gs3.log`)
on Thomas's « Go faire tes tests » (2026-12-07 18:22:06 Paris, this thread; his « Go gs3 + lava82 » at 18:23:15 named the two runs), every save restored by hash, no fault, exit 0 (`runs-gs3.log`). OBSERVED
(`evidence/I-0144/artifacts/s11-trails-gs3/`, film size / 960 x 540): bonfire 126 318 / 28 994; hall 849 465 / 217 626;
candles-low 578 118 / 143 167; candles-high 262 031 / 64 970; glass-hall 178 421 / 42 850. The hall's picture: the grains over the
whole courtyard again, as in `gs1`. INFERRED: a wider cone's rays meet the buildings round the courtyard within the reach (the
courtyard is closed at 45 degrees, open within 30), so widening does the opposite of what the band asked for. The 30 degrees kept
(the constant back to 0.5, `build-s11b`'s binary; the comment says why); the band under the facade's arcades stays: grains
outdoors, against the brief's « ne doivent pas s'allumer dehors », left to Thomas's eye on `gs2`'s hall trails picture.

## The lava: the views onto its plans from the game's files (2026-12-07)

The lava's three earlier tries ([RESULT-08](RESULT-08-12.1-veils.md), [RESULT-09](RESULT-09-12.1-lava-fog-mist.md)) saw no lava from the
bonfires and start points reached. A Sonnet worker wrote `tranche-6/census/Find-LavaViews.ps1` and `.cs` (the map pieces alone as
occluders, 84 147 834 triangles, none left out; each lava plan sampled every 2 m; ground candidates from the pieces' upward faces and
the MSB's parts and regions within 40 m) and `Dump-Parts.ps1`; outputs `evidence/I-0144/artifacts/s11-lava/` (`lava-views.log`,
`lava-views-top15.tsv`, `lava-views-all.tsv`, `parts-dump.txt`, `m38-fires.tsv`). OBSERVED, the geometry:

- m001580 (the Demon Ruins', x 232.6 to 277.1, z -876.8 to -850.5, y -353.4): cut by rock pieces all round (`m001006_*` in the
  plan's band at most samples, 45 of 170 samples with a piece within 3 m above); 46 of 1093 ground candidates see any of it, the best
  8 %, none half.
- m001581 (x 84.1 to 117.3, z -869.1 to -827.6, y -367.27, 91 m from the Old King's Antechamber's bonfire): 54 of 319 candidates see
  some, four over half, the best 53 %: `81a` 112.0 -356.19 -856.0 (11.1 m above the plan) and `81b` 108.0 -360.12 -840.0 (7.2 m above,
  52 %).

INFERRED, not tested: these are render meshes' tops with 2.2 m free above, not collision; a floor is not confirmed (a ledge's
underside or a mesh without collision drops the player into the lava, which the run's checks do not see: a person marks the runs
seen alive). The fourth try is part `lava81` of `Run-I144Fog.ps1` (`I144Fog-PartsA.ps1`): the Antechamber's save (place
`smouldering`), a teleport to `81a`, the turn of six steps of 250 with three shots a step, a hold of 200 s; arms at `81a` the
original, the native, the hits' emission x4 (`rt-emissive-x4`), the free lights cut (`rt-no-light-free`); at `81b` the original and
the native; `-Only <prefix>-smouldering-81a-orig` first (the original tells a block not loaded from a native gap).

### The run `i144-lv3` (part `lava81`, the fourth try)

`Run-I144Fog -Part lava81 -Prefix i144-lv3`, `build-s11b`, 15:55 to 16:13 Paris, the PC lent by the coordinator, six launches, each
teleport applied at its point, every save restored by hash, no fault, exit 0 (`evidence/I-0144/artifacts/s11-lava/runs-lv3.log`).
The flags taken (step review 2's L6, read in the journals): `81a-emis4`'s `native_rt_level` row `emissive_bits` 262144 (0 in the
other arms), `81a-free`'s `native_light_family_cut` `["free"]`. OBSERVED, the shots (the teleport, the turn's 18, the hold's): at
`81a` the character stands in a stone corridor between walls, in the original as natively; at `81b` on a rubble floor among
glowing roots, a bonfire and a lit archway in view; no lava in any shot of either point, the original included (the share of
lava-orange pixels by `Read-I144Lava.py`, at most 0.24 % at `81a`, 0.67 % at `81b` with its bonfire and roots, the HUD's icons
included; no lava in the pictures). The character standing, alive, in the eight shots of each original arm looked at (the turn's middle shots, the teleport, the hold).

INFERRED: the census's views are a down-looking eye's over the plan 7 to 11 m below; the run's camera turns level, and at `81a`
the corridor's walls, not map pieces of the census's set or not modelled as occluders there, close the view. The lava stays without
a witness in the game: a fifth try needs the camera pitched down at a point whose floor is confirmed (or the sight checked against
the collision), which no runner has today. The arms `81a-emis4` and `81a-free` have no lava to tell about.

Part `lava82`, the same points and turn with the camera looked 200 units down
on the first turn and kept (`-LookSweepAfter`'s new fourth field, as `-LookSweep`'s: `Run-AlphaCast.ps1`'s pattern widened,
`AlphaCast-PilotB.ps1` already passed it to `Pilot-Game -Action look -Y`, positive down); the original and the native at `81b` first,
then `81a` (the dry run lists the four).

### The run `i144-lv4` (part `lava82`, the fifth try): the lava seen

`build-s11b`, 18:44 to 18:55 Paris (`runs-lv4.log`) on Thomas's go above, four launches, each teleport applied, every save
restored by hash, no fault, exit 0 (`s11-lava/runs-lv4.log`). OBSERVED: at `82a` (lava81's `81a` point, the camera looked down) the
lava fills the lower view over the corridor's edge in both modes, turns 1 and 2 (the shares below), less at turns 3 and 6 (the
lava-orange share 0.05 and 0.07 in the original, 0.024 and 0.016 natively), none at 4 and 5 (0.001); at `82b` no lava in the
pictures (the share 0.001 to 0.014: the bonfire, the HUD's icons and the flask; the share counts the whole frame, HUD included, and
does not tell lava from fire below about 2 %). The first witness of the lava in the game: `s11-lava/lava82a-orig-vs-native.jpg` (turn 1's
first shot, the original left).

The shots are taken at fixed delays after each look key, not on the game's clock (the original's arm keeps none in this runner):
the two modes' shots of one name are not the same moment of the lava's animation (an ember on the wall in one, the bubbles' count
and phase differ), so they are not pairs under D-0299. Read instead, the spread of each mode's three shots of turn 1, by
`Read-I144Lava.py` (regions in the shots' pixels, `lava=500:300:1300:100`, `stone=200:400:20:200`, `hair=240:160:880:300`; the
lava-orange share R >= 140, R - G >= 50, G >= B; `s11-lava/lava82a-regions.tsv`, every shot of both runs), sRGB 0 to 255, original
against native:

| Turn 1 | original (3 shots) | native (3 shots) |
|---|---|---|
| lava region | 226 to 228, 104 to 105, 64 to 65 | 156 to 161, 46 to 48, 23 to 24 |
| stone region | 31 to 32, 30, 30 | 21 to 22, 21, 20 |
| hair region | 67 to 73, 38 to 40, 29 to 30 | 41 to 47, 27 to 29, 25 |
| whole frame | 124 to 125, 72, 54 to 55 | 88 to 90, 42 to 43, 32 to 33 |
| lava-orange share | 0.360 to 0.371 | 0.201 to 0.207 |

Turn 2 the same way (the camera moved: the named regions swap; the native frame 79 to 81, darker than at turn 1): the share 0.351 to 0.362 against
0.170 to 0.176. The native's auto exposure valid (`log2_factor` 0.37, its goal 0.36).

OBSERVED, the pictures (`lava82a-orig-vs-native.jpg`, `after-1-3.png` of both runs): the native lava has large black patches between
bright streaks and many sharp ring bubbles with dark centres; the original is a more even orange field with fewer bubbles, glowing
and filled.

INFERRED: the gaps between each mode's spread are many times the spread itself, so without clock pairs the native lava is darker
and redder (the lava region's green over red 0.30 against 0.46) and the character less warmly lit; the whole frame is darker too,
so part is the exposure and part the lava's own colour (its emissive's scale or the tone curve at its level), not told apart
here. The black patches and the ring bubbles are a second departure, of texture: the lava's material (its layers, an emissive mask
or a blend read otherwise natively), not its level. The next step (a fresh thread): the lava's native material and emissive against
this witness, on a clock both modes share (a film window of the hold, D-0299), with the emission x4 and the free-lights arms at
`82a` (a new part: `lava82` has only the original and the native; `lava81`'s arms stood at `81a`, where no lava was in view).

## The crystals (2026-12-07)

Nothing new to build on lane A's side: the map's crystals (m51_00 alone) are lit, lightmapped surfaces whose MTDs hold no emissive
slot (RESULT-09, observed in the MTDs), so they are no source (RESULT-09's INFERRED: a glow seen on one comes from elsewhere) in the original's materials and none is added; how the traced picture carries light through
them (their translucency and caustics) is lane B's ([I-0149](../I-0149-pt-traces-everything/RESULT.md) T4, `path_crystal`).

## Reviews at the merge

### The final review (fresh Opus, xhigh, `main...6aa126632`, 2026-12-07 19:04 Paris)

Its severities; nothing High; criteria 1 (the cone's rays), 2 (the roof rule moved text for text, the dust's ray unchanged, no
default changed), 3 (the runners' changes) and 5 (the merged tree, the validated and fixed marks unchanged: 68 and 85) held;
criterion 4 (the records) not met. Main moved to `81b624c3f` after it (documentation only, merged as `c877fda23`).

- M1 the lava's means compared shots not paired on the game's clock (D-0299), the black patches and ring bubbles of the native
  lava not recorded, the regions and reader not stored: fixed (« The run `i144-lv4` » rewritten: no pairs claimed, each mode's
  spread over turn 1's three shots by the new `Read-I144Lava.py`, its regions and `s11-lava/lava82a-regions.tsv`; the texture
  departure recorded here, in STATE and ROADMAP; the next step on a shared clock).
- M2 RESULT.md's index and evidence rows stale: fixed (the four run headings, this section, `s11-trails-gs2/`, `-gs3/`, the runs
  `gs2`, `gs3`, `lv3`, `lv4`, builds `s11c`, `s11d`).
- M3 the grains' goal promoted beyond the evidence (95 % at one courtyard view; the band outdoors under the arcades against the
  brief's « ne doivent pas s'allumer dehors », kept without Thomas; no second outdoor control; the interiors' grains kept read from
  the pictures): fixed in the records (« The run `i144-gs2` »'s INFERRED, « The run `i144-gs3` », STATE, ROADMAP, the index, the
  RESULT's eye item); the band is Thomas's call on `gs2`'s hall picture, the flag stays a test flag (no default), its cost (step
  review 3's L4) and pop (L5) listed as left.
- L1 stale lines (STATE's « lava and crystals » left, RESULT's « the lava without a witness », ROADMAP's dropped « (Thomas's eye) »
  on D-0335's haze reference): fixed.
- L2 `lava82` has no x4 or free-lights arms: fixed (the next step names a new part at `82a`).
- L3 STATE said « merged » before the merge: fixed (the « Updated » line says « for the merge »; the checkpoint after the start
  check rewrites it).
- L4 stale comments (`20_startup_phases.inc`'s `rt-fog-covered` line, `Run-I139Tour.ps1`'s « takes no pitch »): fixed (comments
  only: the module's binary unchanged).
- L5 the bonfire point called the library's: fixed (the walled courtyard, outdoors, no beam).
- L6 the runs' times and their go: fixed (`gs3` 18:22:35 to 18:43:49, launched after Thomas's « Go faire tes tests » of 18:22:06;
  `lv3` from 15:55, `lv4` from 18:44, the logs' starts).
- L7 two steps run live without a step review (`e6255ac65`, the 45 degrees, `8747dfcae`, `Run-AlphaCast`'s fourth field and part
  `lava82`): recorded; the 45 degrees reverted (`fb7fa0886`, the binary back to `build-s11b`'s), the runner changes read by this
  review's criterion 3 (held).
- L8 `Dump-Parts.ps1` unguarded: fixed (its header, SoulsFormats' SHA-256 pin as `Find-LavaViews.ps1`'s, `-Out` mandatory and
  refused when it exists; run again, its output identical to `s11-lava/parts-dump.txt`).
- L9 the records' precision: `s11-dxil/` keeps the comparison's text only (left: that step's DXIL was not kept;
  `s11b-dxil/` holds the shipped kernel's, before and after); « compiled nothing and said nothing » and « nine to thirteen » fixed; the crystals' « no source » marked
  INFERRED as in RESULT-09.

### The fixes' step review (fresh Opus, high, `c877fda23..474789177`)

Its severities; nothing High. M1 « at `82b` no lava (at most 0.4 %) » false by the new reader (0.1 to 1.4 %: the bonfire, the HUD's
icons, the flask): fixed (« The run `i144-lv4` »: the reader's ranges, « no lava » from the pictures, the share's limit said). L1
the table's whole-frame G natively 42 to 43: fixed. L2 the index named « The integrity review » before it was written: written
below. L3 `Read-I144Lava.py`'s refusals (an empty region, a built-in or repeated name, a glob character in a folder's path, two
folders of one name; the shots' order by number): fixed, its output on `lava82a-regions.tsv`'s arguments the same bytes. L4
`Dump-Parts.ps1`'s « nearest 4 » comment and the check-then-write gap: fixed (the output opened as a new file; run again, the
same bytes as `parts-dump.txt`; an existing path refused).

### The integrity review (fresh Opus, `main...474789177`)

Its severities; nothing High or Medium; the judge touched only to make checks stricter (the cone's bound in the unit test, the
build's constant pair, `Compile-I144Dxil.ps1`'s refusals), no scene keyed in the shaders, the same flags in every arm but the
control's one, the counts, the census, the lava table and the times found again. L1 lava-orange shares no stored file backed
(82b's « 0.4 % », lv3's « 0.24 % »): fixed (the reader's ranges, « no lava » from the pictures). L2 the camera's openness mixed the
bonfire's courtyard and the hall: fixed (by point, before or after the teleport). L3 « faint » band: fixed (the frame's upper right;
the right third keeps about 12 % of its excess, dots weighing little in the trail count). L4 STATE said « merged » in two rows: fixed
(« for the merge »); `build-s11a`'s log not stored: stored (the thread's copy, `evidence/I-0066/artifacts/build-s11a.log`, exit 0,
no FAIL line); `build-s11d` undescribed: it is the merged tree, built at 19:06 during the merge of `main` `81b624c3f` (documentation
only: its native code is `c877fda23`'s and `6aa126632`'s; since then one comment), exit 0, no FAIL line. The turn 2 wording on the
frame: fixed.

### The merge

`main` `73b31c378` (2026-12-07 19:30 Paris), the launcher rebuilt (exit 0, no FAIL line), the start check passed (`Invoke-StartCheck.ps1 -Commit 73b31c378`: restored, no failure); the disk rotation from the main checkout: 1029 files, 0.7 GB, 71.2 GB free on C:.
