# I-0144 result, part: 12.1, the square of lit haze beside the Road's bonfire

One part of [I-0144's RESULT](RESULT.md) (the index), lane A, branch `claude/a-i144-haze` from `main` `5bc1fa1d9`.

The brief (the coordinator, 2026-12-08 10:13, ROADMAP 12.1 A; RESULT-15's census, run `i144-g2`): at the Road of Sacrifices' start, step 10
of the camera's ring, both native arms show a square of lit haze beside the bonfire that the original has not.

## The run `i144-h1` (part `haze98`, `build-g1f`, the default), 2026-12-08 10:24 to 10:35

Three launches at the Road's start, census96's ring (twelve steps of 120, two shots a step), EXIT 0, every restoration ok
(`evidence/I-0144/artifacts/s13-haze/runs-h1.log`): the default with light-observe (`98d`), without the local lights in the medium
(`98nl`, `no-rt-fog-local`), without the mist (`98nm`, `no-rt-fog-mist`: the Road's banks, D-0339's level 3 there).

OBSERVED (`evidence/I-0144/artifacts/s13-haze/h1-step9.jpg`, `h1-step10.jpg`; the original `i144-g2-road-96c-orig-turn`): the square is
back at steps 9 and 10 in `98d` (its place and width not `i144-g2`'s: the banks drift with the game's clock), as bright in `98nl`, gone
in `98nm`. The box 900,200 to 1700,700 of the 1920x1080 shot, mean luma (PIL's L): the original 44.3 and 44.6 (steps 9, 10), `98d` 54.0
and 68.7, `98nl` 55.2 and 68.1, `98nm` 30.6 and 35.0. So the square is a fog bank, lit by the sun and the sky, not by the bonfire;
without the banks the same box is darker than the original's (the Road -17 of ROADMAP 12.1 step 4's open rows).

INFERRED (the picture and the code, not a witness of the cells): its vertical sides and its flat top are the banks' roof rule. The rule
(D-0339, « none under a roof »; `FogCellCovered`) is binary, a cell in or out; under the Road's canopy a static tree's opaque limbs are
a roof, so the banks stand only in the cells whose air sees no cover above, and a canopy's edge, its footprint straight down, makes a
wall of fog with vertical sides (the square sits under an opening in the canopy at step 10; its right side along the big trunk's).
Inside it, vertical stripes: the trees' shadows in the banks' sun term, or the columns' verdicts (RESULT-09's H1 named the same
stripes), not told apart.

## The soft edge (test flag `rt-fog-roof-soft.flag`)

The rule kept (a cell under a roof holds no bank where every neighbour is covered too), its edge made soft: a bank cell's extinction
times its open share, the share of open verdicts among the cell's own and up to twelve neighbours' on a horizontal disc of radius
`kRtFogRoofSoftRadius` (1.5 m) about its centre in the world (four at R / 2, eight at R), each neighbour the volume's cell that holds
that point in this frame's projection (`FogRoofOpenShare`, read from the roof pre-pass's volume in `fog_solve_roof`). A neighbour
outside the volume, on the cell itself, hidden (its count 0) or without a verdict is left out. A covered cell near open ones keeps a
share of its bank, an open one near covered ones loses a share: a roof's footprint straight down is softened across about 3 m. So
that the neighbours' verdicts are known, the pre-pass tests the cover, under the flag, in every cell the banks can reach
(`FogBankReachable`: the layer's highest top and edge, or the wisps' cap, over the cell's lowest point, within the reaches), not only
where the noise gives a bank, and stores two more kinds of value (`RT_FOG_ROOF_SOFT_COVERED - (hit + 1)`, a covered cell with its
ground kept; `RT_FOG_ROOF_SOFT_UNTESTED - (hit + 1)`, a cell without a verdict; `FogRoofPlain` gives the other readers the value
before). A bounded run's test tool, with the pre-pass alone (refused and journaled under `no-rt-fog-roof-cells.flag` or without the
mist); the normal mist (level 1 elsewhere, and the fade's share beside the banks) keeps the binary rule. A covered cell the soft edge
keeps is a bank cell: its up factor marched (the third review's M1 rule, an up factor of 1 under a cover, holds for the cells of share 0).

### Its step review (fresh Opus, high, `5bc1fa1d9..3f9802213`)

0 High, 1 Medium, 7 Low. Answered (`build-h1c`):
- M1 the disc in the view plane (screen-up taps vertical in the world: under a low roof the taps above it open, a share up to 0.38 deep
  under the roof; a band above a roof thinned; the near-ground cells behind the visible ground stored covered): fixed, the taps on the
  world's horizontal plane, projected into the volume; a hidden neighbour (count 0) left out.
- L1 the radius in `fog_apply`'s constants without the lit copy, no argument check: fixed (`veil[2]` set or zeroed there;
  `EncodeFog` refuses `veil[2]` without `veil[0]`).
- L2 the verdict's « known » from a second computation of `FogBankReachable` in another programme, the covered cell's ground traced
  twice: fixed, the two stored kinds above (no recomputation; the ground kept).
- L3 clamped taps at the volume's side, R / 2 taps rounding onto the cell: fixed (left out).
- L4 the default programme no longer the same (`fog_solve_roof` holds the share's taps and a ground ray): the default's values
  unchanged by the code (the review's reading); its cost measured on both builds in part `haze99cost` (`-MainBuild`).
- L5 the runner checked the startup row alone: fixed (the last state row's `roof_frames` > 0 too).
- L6 comments moved off their lines: fixed.
- L7 a covered cell the soft edge keeps marches its up factor: kept, stated above.

### The run `i144-h2` (part `haze99`, `build-h1c`), 2026-12-08 11:15 to 11:29

Four launches at the Road's start, census96's ring, the default and the soft edge alternated twice (`99d1`, `99s1`, `99d2`, `99s2`), EXIT 0,
every restoration ok, the soft edge's row on (radius 1.5) and the pre-pass's frames in its runs (`evidence/I-0144/artifacts/s13-haze/runs-h2.log`).

OBSERVED: the box's mean luma (steps 9, 10, 11; two shots a step): the original 44.3/44.5, 44.6/44.6, 53.9/54.0; `99d1` 62.9/58.7, 64.0/67.0,
43.6/44.7; `99s1` 62.2/57.7, 64.7/67.5, 43.9/44.8; `99d2` 62.4/58.0, 64.5/67.4, 43.9/44.8; `99s2` 62.5/58.1, 64.5/67.3, 43.8/44.8. The
soft edge against the default (the two launches' mean each, the whole picture): mean 0.94 and 0.96 levels at steps 9 and 10, its 99th
percentile 5.5 and 7.5, a launch's own noise (`d1` against `d2`) mean 1.38 and 1.30, 99th percentile 10 and 9. The difference sits on the
square's sides (a few levels, the left side darker outside, the right side lighter inside); its flat top, its vertical stripes and its
brightness are unchanged.

So the soft edge is not the square's fix: it moves the sides by a few levels and leaves the square. RESULT-16's INFERRED cause (the box shape
the roof rule's) is not shown by it either: the taps are horizontal, so the top's edge, if it is the rule's, is not softened. Next: part
`haze100` (`rt-fog-roof-off.flag`, a bounded run's test tool: the banks without their roof rule, `FogRoofOpenShare` 1 under the pre-pass;
and the fog's light views 3 and 4, its sun's and ambient's means), to tell the rule's shape from the banks' light.

### The runs `i144-h3` (part `haze100`, `build-h1d`) and `i144-h4` (part `haze99cost`), 2026-12-08 12:25 to 12:50

`i144-h3`: four launches at the Road's start, census96's ring, EXIT 0, every restoration ok (`s13-haze/runs-h3.log`): the default (`100d`), the
banks without their roof rule (`100o`, `rt-fog-roof-off.flag`, its row on), the fog's light views 3 (`100v3`, the sun's mean x 4) and 4
(`100v4`, the ambient's mean).

OBSERVED: the box's mean luma, `100d` 62.3/57.7, 64.9/67.7, 44.0/44.9 (steps 9, 10, 11), `100o` 62.8/58.4, 64.5/67.4, 43.9/44.9: the
same; the square in `100o` has the same place, flat top, vertical sides and stripes as in `100d`. View 3 is white (its x 4 saturates from a
mean of 0.25) over most of the air in front of the rock wall and under the canopy, the trunks' shadows dark bands in it, slanted shafts at
the left; view 4 dark under the canopy, blue toward the open left.

So the square's shape is not the roof rule (RESULT-16's first INFERRED cause refuted): the banks are not cut there. The square is the
banks' own matter where their light is high. Not told apart yet: the wisps (their envelope to 8 m, flattened 1.8 times, sharp threshold
0.18 to 0.4), the layer (its top at most 2.1 m with the bold arm), the sun's share under the canopy (view 3 saturates: no number). Next:
part `haze101` (`rt-fog-no-wisps.flag`, veil.z -2: `FogBankSigma` without its wisps; fog_probe's kept).

`i144-h4` (a measure, the PC entirely free, the Road's start held 70 s, `baseline.json` measure and debug layer off in each): RtFog's
zone (fog_light, fog_sky, the roof pre-pass and fog_solve), 600 frames' mean, main's build (`build-g1f`) 1.784 ms, this branch's default
(`build-h1d`) 1.797 ms, with the soft edge 1.988 ms (+0.19 ms). The default's difference, 0.013 ms (0.7 %), within the launches' noise
(one launch an arm); the soft edge's cost for no visible gain: not proposed as a default.

### The run `i144-h5` (part `haze101`, `build-h1e`), 2026-12-08 13:06 to 13:13

Two launches at the Road's start, census96's ring, EXIT 0, both restorations ok (`s13-haze/runs-h5.log`): the default (`101d`) and the
banks' layer without its wisps (`101w`, `rt-fog-no-wisps.flag`, its row on).

OBSERVED (`evidence/I-0144/artifacts/s13-haze/h5-sheet.jpg`: the original, `101d`, `101w` at steps 9 and 10): the box's mean luma, `101d`
61.4/56.7, 65.5/68.0, 44.3/45.0; `101w` 35.9/34.5, 41.1/40.3, 41.6/41.6 (the original 44.3/44.5, 44.6/44.6, 53.9/54.0). Without the wisps
the square is gone, the layer a thin band on the ground (step 10), the box a few levels darker than the original's (the Road's own deficit,
ROADMAP 12.1 step 4's -17).

So the square is one of the banks' wisps (D-0339's level 3 at the Road): a flattened wisp some metres high in the air in front of the
rock wall, lit by the sun through the canopy (view 3's high sun share there). Its vertical sides and flat top are the wisp's own threshold
surfaces (INFERRED: smoothstep 0.18 to 0.4 over the warped noise, flattened 1.8 times; not split further), its stripes the trunks'
shadows in its sun term (view 3's dark bands).

### The soft wisps (`rt-fog-wisps-soft.flag`) and the run `i144-h6` (part `haze102`, `build-h1f`), 2026-12-08 13:31 to 13:42

The coordinator, by Thomas's delegation (2026-12-08 13:15), chose the soft wisps behind a test flag, Thomas's sheet before any default:
veil.z -3 in `FogBankSigma`, the wisps' top faded from `RT_FOG_BANK_WISP_SOFT_TOP0` (2 m, 4 m by default) and their threshold widened
by `RT_FOG_BANK_WISP_SOFT_WIDEN` (0.15) each side. Three launches, EXIT 0, every restoration ok (`s13-haze/runs-h6.log`): the default
(`102d`), the soft wisps (`102s`), none (`102w`).

OBSERVED (`s13-haze/h6-sheet.jpg`): the box's mean luma, `102d` 56.3/51.9, 68.6/67.6, 45.7/47.6; `102s` 62.4/58.3, 67.1/67.9,
46.8/48.3; `102w` 35.1/33.5, 40.7/39.9, 41.7/41.7. The soft wisps keep the square: its sides as vertical, its top a little lower and
softer. So the square's sides are not the wisps' threshold: INFERRED, the sun's share in the medium (the square stands where the sun
reaches the air under the canopy, view 3; its sides and stripes the shadows of opaque trunks and limbs, the leaves passing 0.8 of the
sun each, `FogSunShare`'s card rule). Next: part `haze103` (`rt-fog-sun-cards-opaque.flag`: the fog's sun stopped by the cards,
fog_medium.x 0; the surfaces' sun pass unchanged).

### The run `i144-h7` (part `haze103`, `build-h1g`), 2026-12-08 14:06 to 14:13

Two launches, EXIT 0, both restorations ok (`s13-haze/runs-h7.log`): the default (`103d`) and the fog's sun stopped by the alpha-tested
cards (`103c`, `rt-fog-sun-cards-opaque.flag`, its row on: `FogSunShare`'s card 0 in fog_light and the medium's march, fog_medium.x;
the surfaces' sun pass keeps its 0.8).

OBSERVED (`s13-haze/h7-sheet.jpg`: the original, `103d`, `103c`, `102w`): the box's mean luma, `103d` 62.2/57.7, 64.9/67.7, 44.1/44.9;
`103c` 45.1/42.7, 46.7/48.5, 38.0/38.1 (the original 44.3/44.5, 44.6/44.6, 53.9/54.0). In `103c` the square is gone: the wisps stay, lit
in slanted, broken shafts through the canopy (the leaves' gaps), the box's sides and flat top gone. The whole picture's mean luma, the
twelve steps (shot 1), the original / `103d` / `103c`: 65.3/49.3/48.6, 65.6/46.4/45.8, 65.9/46.2/45.8, 69.2/51.9/51.8, 80.3/60.2/59.6,
91.2/70.5/68.4, 88.7/74.3/70.0, 76.2/66.0/61.7, 60.6/58.9/52.2, 53.5/49.3/43.7, 56.5/54.3/47.2, 60.1/53.0/48.4: the cards' rule takes 0.1 to
7.1 more off a Road already darker than the original (the surfaces' deficit, ROADMAP 12.1 step 4's -17, not the fog's).

So the square is the sun's share in the medium under the canopy: the leaves passing 0.8 of it each (`FogSunShare`'s card rule, the
surfaces' sun pass's value), the canopy lets nearly the whole sun into the air and only the opaque trunks and limbs shape it, a box with
straight sides and stripes; the wisps hold it. With the cards stopping the fog's sun, the light in the air takes the canopy's gaps.

### The run `i144-h8` (parts `haze104` and `haze104c`, `build-h1g`), 2026-12-08 14:21 to 14:33

Farron Keep's start, census96's ring: the original (`104o`), the default (`104d`), the cards' rule (`104c`). Every restoration ok
(`s13-haze/runs-h8.log`, `runs-h8c.log`). `104c`'s first start was refused by Run-StartupTrace before any launch (its flag pattern edited
during the series, the pilot's error), run again alone as part `haze104c` in the same slot, EXIT 0.

OBSERVED: the whole picture's mean luma, the twelve steps (shot 1), the original / `104d` / `104c`: 30.9/30.2/30.1, 23.8/25.4/25.4,
29.4/30.9/31.0, 32.8/31.9/32.0, 33.8/32.8/32.9, 33.9/32.1/32.0, 33.0/31.0/30.8, 32.0/28.6/28.6, 36.4/35.7/35.8, 40.4/39.6/39.6,
35.9/37.4/37.3, 32.4/34.9/34.9: the cards' rule moves Farron by 0.2 at most (its sky overcast, little sun under its trees).

### The default, a separate commit (`fa866a6f3`, `build-h1h` EXIT 0), for Thomas's eye

`rt_fog_sun_cards_opaque` true by default; `rt-fog-sun-cards-pass.flag` (a bounded run's test tool) gives back the sun pass's card
share in the medium. Accepted (D-0348) and run on its build (`i144-r6`, RESULT-17). The paths' medium reference arm (lane B's T7) took
the sun pass's share here; since D-0348's final review M1 it takes the fog's own (`fog_path.w`, RESULT-17).

## Where it stands (2026-12-08 14:40)

The candidate, for Thomas's eye (`h7-sheet.jpg`; a default change, D-0334): the fog's sun stopped by the alpha-tested cards
(the default in `fa866a6f3`), the surfaces' sun pass unchanged; the Road's square gone, Farron unchanged (`i144-h8`). Its limits, not measured: the other zones' medium under
foliage (the Road and Farron run only), its cost (no ray change: the cards end the ray sooner), the medium's sun no longer the surfaces'
(INFERRED harmless: the medium was the only place where the 0.8 showed as a shape). Not proposed: the soft roof edge (+0.19 ms, a few
levels on the sides), the soft wisps (the box kept). The branch's flags (`rt-fog-roof-soft`, `rt-fog-roof-off`, `rt-fog-no-wisps`,
`rt-fog-wisps-soft`, `rt-fog-sun-cards-opaque`) were bounded runs' test tools; the default then unchanged. Before a merge: Thomas's eye, then
the census ring at the Road and Farron Keep with the candidate, a step review, the merge procedure; the diagnosis flags that serve no
default dropped then.

Settled (2026-12-08 16:30, D-0348, Thomas's « oui »): the candidate is the default; the diagnosis flags dropped and the control run in
[RESULT-17](RESULT-17-12.1-road-peak.md).
