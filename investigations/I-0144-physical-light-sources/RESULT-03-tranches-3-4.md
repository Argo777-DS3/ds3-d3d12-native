# I-0144 result, part: tranches 3 and 4, the placed lights, every light casting, the Lothric pilot

One part of [I-0144's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane A): the conclusion, the
evidence, the uncertainty and the artifacts stay in the index; the text below is moved unchanged.

## Tranche 3: the placed lights' families and the covered places (2026-11-28)

### Step 1: each placed light's family in the collect (STUDY §2.4)

**The game keeps no light's own name** (OBSERVED, GhidraMCP, `GXLightManager_LoadBtlLights_140018490`): the BTL loader copies its
own name parameter, the map's (« m40_00_00_00 »), to every bank light's `+0x30` string, and never reads the record's name
offset (`+0x10`); it copies the record's first 16 bytes (SoulsFormats' `Unk00` to `Unk0C`) to the light's `+0xBC..+0xC8`. The
first build (`c962ade6c`, `build-t3o`) classified that string: the first families run (`i144-t3h-firelink-nat-fam-def`) named
every bank light « m40_00_00_00 », so every one fell to « free » (`"free":[51,8,...]`, 102 effect lights, the rest 0). That
series (`runs-t3h-families.log`) is kept as a witness of the bank lights as a whole: its `nofree` runs remove every bank light,
its `nofill` runs equal the default.

**The redesign** (this step's second commit): the 16 bytes are an id, unique inside one bank file (the census: 2,431 lights, no
repeat inside a file; 1,945 distinct ids, the banks 0000 and 0001 of one map sharing most). `New-LightFamilyTable.py` classifies
the census's names offline with `light_families.h`'s words (parsed from the header, one rule) and writes
`native/world/light_family_table.h` (1,938 point and spot ids: 89 source, 137 window, 535 fill, 1,172 with no family word; 5 ids
ambiguous, each id named in two families in two banks: one in m30_00 and m30_01, one in m31 and m39, three in m39's banks
0000 and 0001; left unclassified) and the names' key
`tranche-3/families/bank-light-ids.tsv` (the names stay in the evidence store). At run time an empty `+0x30` string is an effect's
light; a bank light takes its id's family; a light with no family word is placed on each frame by that frame's effect lights
(within 1.5 m: « at_emitter », else « free »); an id the table does not hold, or a read that fails, is « none » and never cut.
The classification runs only on a frame that writes the families row or while a `rt-no-light-<family>.flag` is set.

**Step review** (`c962ade6c..fc9105732`, step-reviewer): no High. M1 the unplaced lights were placed only by the effect lights
that survived the fade and the spot type test, so a bank light near a torch changed family with the camera's distance (now the
walk's enabled effect lights, points and spots, before those tests); L1 a spot whose position read failed was placed free and
cut (now none); L2 the point branch read again words it held; L3 the spot rows' « radius » was the view's far depth and the two
kinds' strengths were not alike (now the reach, a spot's extent +0x1E4, and +0x7C unscaled for both); L4 the table's first and
last entries and a window's fill by id now checked, and `New-LightFamilyTable.py --check` tells a table left stale; L5 the
generator's dead branch for an empty name now an assertion; L7 this section's ambiguous ids corrected. Left: L6 the change rows
are keyed by the light's address, so a reload that reuses an address may log a false change (a diagnostic row, only under a
cut flag). The first review (`ea74ea53e..c962ade6c`) is answered by the redesign: its cache (M1), the name string's reading
(L1, L2) are gone, ブリン is a fill word (M2), the placement keeps no memory between frames (M3), rows are bounded and finite
(L3, L4), the checks are wider (L5), the spot's position is the engine's +0x180 (L6).

**Second step review** (`fc9105732..a18400ddf`): H1 the runner's families part left out cuts the table names (sources at m39,
m30_01 and m37; fills and windows at m30_00); M1 its stop rule passed a run with no bank light row; M2 the unplaced lights'
at-emitter half never cut nor its flag checked. Answered in the runner after the series `i144-t3i` (which was already running
on the incomplete plan): every family each place's banks hold and both halves of the unplaced cut, part `familiesmore` for the
cuts that series left out, the stop on no listed row, the at-emitter flag checked. L5 the generator's leftover block and assert
(fixed, `d15bc793d`); L1, L2, L4 comments (the reach's scale by kind, a failed spot read, a non-finite position matters to an
unplaced light only). Left: L3 the words a spot's hook reads twice and the rows' reads repeated while a cut flag is set (a test
flag's cost, no change of result); L6 as above. **The table works live**: `i144-t3i-firelink-nat-fam-def`, 59 bank light rows,
59 found in the table.

By bank (the table, distinct ids, after the place rule below): Firelink m40 has no family word at all (85 lights to place); the
Cathedral m35 8 sources; the dungeon m39 10 sources and 117 fills; the High Wall m30_00 3 windows and 17 fills; Lothric m30_01 2
sources, 29 windows, 27 fills; the Grand Archives m34_01 29 windows (« dōteki sutendo », the stained glass); Irithyll m37 55
sources, 19 windows, 237 fills; the Ringed City m51 53 windows and 18 fills.

**The families series** (OBSERVED, `Run-I144Step10.ps1 -Part families` then `-Part familiesmore`, prefix `i144-t3i`, 04:05 to
05:29, `build-t3q` = `a18400ddf` with the runner of `a4cc8a41b`, every run clean and restored, each cut flag's row present; read
by `tranche-3/families/read_families.py i144-t3i`: `families-i144-t3i.tsv`, `luma-i144-t3i.tsv`, `names-i144-t3i-<place>.tsv`,
`planche-familles-i144-t3i-<place>.png`). The back view at each bonfire, the hold's three stills; the displayed luma, linear,
log2 of the cut over the default, the whole picture and its worst cell of a 4 x 4 grid (hold 2; holds 1 and 3 agree within
0.03, but for the Cathedral without at-emitter, −0.048, −0.032, +0.032, and Irithyll without source, −0.008, +0.043, −0.013, whose
hold 2 is the outlier: the integrity review's L1, `luma-i144-t3i.tsv`):

| Place | Without free | Without at-emitter | Without fill | Without window | Without source |
|---|---|---|---|---|---|
| Firelink | −0.32 (cell −2.39) | −0.01 | | | |
| Cathedral | −0.22 (−1.95) | −0.03 | | | +0.01 |
| Dungeon | +0.02 | +0.01 | −0.00 | | +0.01 |
| Lothric | −0.02 (−0.50) | −0.00 | 0.00 | −0.00 | **−1.44 (−5.55)** |
| High Wall | +0.01 (−0.45) | −0.00 (−0.54) | −0.00 (−0.54) | −0.00 (−0.56) | |
| Irithyll | +0.03 | +0.02 | −0.14 (−2.00) | −0.00 | +0.04 |

The High Wall's cells near −0.5 come with every cut alike, whatever it removes: run-to-run change in one cell (not located); the
dungeon's and Irithyll's small positive means are of that order. The at-emitter half is near empty everywhere (0 to 1 light a
place): the bank lights without a family word stand farther than 1.5 m from the effects' lights.

**Lothric's « sources » were the bonfire room's lights** (OBSERVED on the sheet and the names): of m30_01's 12 source ids, 10 are
« Omni_王城2繋ぎ篝火部屋… », « the bonfire room » of the castle's link: « …全体を照らす » (lighting the whole room, radius 16 m),
« …大 » (large, 10 m, strength 3), « …出口_暗い青 » (its exit, dark blue); only « 蜀台大光源 » (the large candelabra's light) names
a thing. Without them the room goes nearly black. The word 篝火 named the place, not the fire: **the place rule** (`952b4794b`):
a source word followed at once by 部屋 (room), エリア (area) or 先 (past) names a place, in `light_families.h` (`AnySource`) and
the generator alike; the table's sources fall from 89 to 77 (Lothric's 10, the Ringed City's « 篝火エリア » and « 篝火先 »); those
lights are now placed at run time (at-emitter or free). Lothric's cuts are to be run again on `build-t3r`.

**The windows' places** (OBSERVED, `Run-I144Step10.ps1 -Part familieswindows`, prefix `i144-t3i`, 05:40 to 06:07, `build-t3q`
(the table before the place rule: the Ringed City's two place-named lights still sources there), the runner of `952b4794b`,
clean and restored; the Grand Archives' save `eta-r11c-archives`, its bonfire, indoors; the Ringed City's Mausoleum Lookout).
The collect holds at the Grand Archives 20 window points and 23 window spots, at the Ringed City 53 window points; log2 against
the default, hold 2:

| Place | Without window | Without free | Without at-emitter | Without fill | Without source |
|---|---|---|---|---|---|
| Grand Archives | −0.00 (cell −0.08) | **−0.47 (−4.06)** | −0.01 | | |
| Ringed City | +0.01 | −0.00 | +0.00 | −0.00 | −0.00 |

The lights named windows change nothing seen from either bonfire, nor at Lothric and Irithyll (above); at the Grand Archives the
free lights carry the hall (without them the character and the floor go dark, the sheet). So the bank's window lights are not
what makes a window look lit at these views; the visible windows as emitters (the Ringed City's stained glass, left of its
view) are surfaces, tranche 4's emissive triangles as sources rather than a family of bank lights.
**Lothric under the place rule** (OBSERVED, `-Part familieslothric`, prefix `i144-t3r`, 06:25 to 06:41, `build-t3s` = `3538ef47c`,
clean and restored; each cut's held count logged): the collect's families at default free 237, window 43, fill 22, source 2,
at-emitter 0 (« NOTHING CUT » for that run). Log2 against the default, hold 2: without free **−1.53** (cell −4.35), without
source −0.04 (cell −0.29: the two candelabras), without fill, window or at-emitter 0.00 to +0.01. The bonfire room's light now
falls with the free lights, where it belongs: the room stays lit only by its fills without a source (`planche-familles-i144-t3r-lothric.png`).
**Nothing is cut by default** (the final review's H1, `70078886d`; the CONTRACT's Safety, D-0307: removal by family is Thomas's
judgement): every family stays lit until he chooses (« Next » 8); a family is cut only by its `rt-no-light-<family>.flag`, and only in
a bounded run (`WitnessToolsAllowed`, the final review's L8: a flag left by a killed run changes no play session); the
classification runs only on a frame that writes the families row or while a cut flag stands, as at step 1. History: from
`4fc6c6569` to `5db461aa4` the pilot's option 1 was the default while Thomas's answer was pending (the lights named fills and
windows cut on every frame, `rt-keep-light-fill.flag` and `rt-keep-light-window.flag` keeping them, the classification on every
frame); the coordinator first asked to merge it, then withdrew (« le contrat passe avant »). Option 1 as it shipped then
(OBSERVED, `-Part familiesdefault`, prefix `i144-t3t`, 07:05 to 07:10, `build-t3t` = `cd1977932` with main merged, clean and
restored; no flag): the cut row named `window` and `fill` at Irithyll and Lothric; log2 of the hold-2 still against the earlier runs
with every family kept (`families/shipped-i144-t3t.tsv`, `cmp_shipped.py`): Irithyll −0.173 (a cell −2.00), against its no-fill run
−0.035 (cells −0.22 to +0.05, run to run and the build between them, not located); Lothric +0.002 (cells within 0.02). The default
without a cut (OBSERVED, `-Part familiesdefault`, prefix `i144-t3y`, 08:15 to 08:20, `build-t3z` = `bb16995f2`, clean and
restored, no flag): the cut row empty at Irithyll and Lothric; against the runs with every family kept (`families/default-i144-t3y.tsv`)
Irithyll −0.008 (cells −0.03 to +0.01), Lothric +0.002 (cells within 0.04); the last state row taken and settled, `held_areas` 0,
`angles_match` 1977 of 1977 and 3906 of 3906.
**Fourth step review** (`9320c6bd0..4fc6c6569`): no High. M1 the families parts' « default » runs now cut fills and windows, so their no-fill and no-window arms equalled it by construction: the parts carried `rt-keep-light-fill,rt-keep-light-window` on every run (`26dc710d5`; gone with the keep flags in `70078886d`). M2 the local shadow walk does not know the families, so a cut light that wins a shadow slot spends the 48 slots' capacity: left, with what was read (in the five cut runs of fills and windows, `native_local_shadow_lights` shows `shadowed` equal to `applied`, 1 to 3 lights, none refused: no cut light held a slot); to read again at every default views' series. L1 comments, L2 a spot's row reads skipped once the 160 rows are written and the emitters reserved, L3 a keep flag checked taken: fixed in `26dc710d5`. L4 the default while Thomas's answer is pending: answered by the final review's H1 (nothing cut by default, above).
**Optimisation pass** (read, D-0227: not measured): the collect read each light's name length and position twice (for the emitters, then for the family): once now (a spot's centre also serves its fade, `NativeSpotFadeAt`), a point's from the 0x1A0 copy it already reads; a point whose copy fails is no longer an emitter (`cd1977932`, `1a51cbac6`, `60221b871`). Its step reviews: the first, M1 (a spot's centre still read twice, by the fade) and L1 to L4 (the point's edge case named, the length once, the comments, 2136B0 checked: its decompile writes only its item, the stack and the item's hull through its callees, never the light), answered in `1a51cbac6`; the second, L1 (a dead NaN branch), L2 (a spot's centre read under no-spot-lights.flag for an effect's spot alone), L3 (the comments), answered in `60221b871`; the third, two comments made precise, and its L3 left: a spot's extent +0x1E4 is read again for its bank row, at most 160 rows a session. Kept: ApplyNativeSunShaft's two default-sun record builds a frame under a bypass and its DriverSlot per key end: two record builds and two small transforms a frame, against the reviewed code's risk (a cache keyed on the records' generation would hold only while the sun is settled; not measured, D-0227).
FIXED-TOUCHED(I-0140 t7 cutscene sun): CollectNativeShadowState's block holds the play sun's call, whose arguments changed (D-0316: ApplyNativeSunShaft reads each LightShaft end itself, no longer the context and the blend epsilon); in a cutscene it clears its override before the shadow's direction is chosen, and it never writes the view's ShadowParam keys or weight the fix reads, in any mode. What changes in a cutscene (the final review's L4): D-0316's mask removal, now the default, makes every caster cast the cut's traced sun shadow, with no GB1.z: Thomas's retest of row 25 sees that. Witness not rerun; RETEST row 25 « Touched since the fix ».
**Third step review** (`e5ecdf3a4..952b4794b`): no High. M1 the Ringed City's `source` cut planned though the place rule leaves
it none (the run made on `build-t3q`'s table still cut its two place-named lights; the part's later runs plan no source cut
there) and no stop told a cut that held no light: each cut run now logs how many lights its family held, « NOTHING CUT » at
none (said, not stopped: the at-emitter half is known at run time only). L1 « 16 m wide » was the radius; L2 the runner's header
now lists `familiesmore` and `familieswindows`; L3 `MatchAt`'s bounds tested directly (`3538ef47c`, build `t3s`, 177 checks).

### Reviews at the merge (D-0316's default and tranche 3)

**The final review** (final-reviewer, xhigh, `main...5db461aa4`, main merged in, `build-t3t`; « do not merge yet »): 1 High, 2
Medium, 12 Low. Answered in `70078886d` (code) and the records' commit after it:

- **H1** fills and windows cut by default without Thomas's decision (the CONTRACT's Safety, D-0268, D-0307, the branch's own « his
  answer before the merge »): fixed, nothing cut by default (above); option 1 waits for his choice (« Next » 8).
- **M1** a jump of 15 to 56 degrees when a blend's end leaves the view's keys, or when an area enters them, and the neighbouring maps
  never key ends keeping their authored sun: fixed for the held areas (every held area with a direction stays in the override,
  `SetPlaySunAreas`, unit tests in `glow_bank_test`); the neighbours' case recorded under D-0316's « Not handled ».
- **M2** no run witnesses two areas, a slew or a follow (every tranche-3 row `"areas":[X,0]`), no unit test of
  `ApplyNativeSunShaft`, and the snap after a warp within one area assumed: **left**, with what holds: the list's own rules (skips,
  order, a held area kept, the clear) are unit-tested; the per-area decision reads the game's own state in a static block of the
  `.inc` and has no unit test; a crossing (a region inside an area, as the High Wall's `_0000` to `_0010`, a map boundary, a warp
  inside one area) needs a path the runners do not drive yet (no teleport target known inside the High Wall's second region). The
  rows (`"end":1`, `how` slew, follow, held) are to be read on « Next » 4b's first series across zones; Thomas's retest in play sees
  it too. Not a witness of the crossing: the default checked again on `build-t3z` in one area each (`i144-t3y`, `held_areas` 0).
- **L1** records out of step: fixed (the investigations index, STATE's rows, D-0316's « The code », its snap sentence, review 1's L4
  answer, step 1's classification sentence true again with nothing cut; the shipped figures now in `families/shipped-i144-t3t.tsv`).
- **L2** a same-area blend from a disabled region took the disabled end's angles through the blended block: fixed (the blended block
  only when both ends are enabled, else the enabled end's own angles).
- **L3** the keys are the ShadowParam keys (+0x3FA8, +0x3FB0), not the light-set keys: the comments and D-0316's section say so; that
  they follow the pixels' light-set blend is not read.
- **L4** the FIXED-TOUCHED trace omitted that the mask removal changes every cutscene's traced sun shadow, and RETEST said « returns
  before touching »: both rewritten (the trace above, RETEST's row).
- **L5** the d0316 « before » runs no longer reproduced tranche 2's default under option 1: moot, nothing is cut by default.
- **L6** `LightFamilyOfName` (C++) used by the tests alone while the table comes from the Python rule, no census test comparing them:
  left; identical by the reviewer's reading (BMP text, ASCII case folding, the same place rule) and `New-LightFamilyTable.py --check`
  guards the table against its rule; a census comparison is workstream 16's review.
- **L7** `rt-gi-pull-tenth`/`-hundredth`, a refuted test tool, still in the code: removed (shader, scene pass, startup flags, runner;
  the `veilpull` part with them).
- **L8** the family flags honoured in play sessions: fixed (`WitnessToolsAllowed`).
- **L9** the effect-light store: with the override standing through play, every effect record lives in the per-thread step store,
  freed two generations later, and a slew moves the generation each frame (the fog caches, the instance rows cleared): left; safe
  while no caller of 32770 keeps an answer beyond its draw (31A20's use unread since I-0141), no fault in this branch's runs; to read
  at tranche 4, which moves the sources.
- **L10** the bank-light diagnostics on every frame by default: resolved with H1 (the classification only on the families-row frames
  or under a cut flag).
- **L11** a point light whose 0x1A0 copy fails is no longer an emitter, the optimisation's one change of behaviour: left, as said in
  the code and the optimisation pass.
- **L12** the CONTRACT's « visible windows as emitters » not done in tranche 3: the CONTRACT now places them in tranche 4 (the
  emissive triangles), with the bank's window lights' reading.

What it found held: each change of the play sun's value moves both banks' generation, the stores bounded; the table matches its
rule; the emitters, spot items, families, positions and counts equal apart from L11; the 11 new flags in both groups of the runner's
pattern and its cleanup list (7 at the merge: the keep and pull flags removed since); every default run's last state row taken and settled, `angles_match` equal to `angles_checked`; I-0113
gap 2's VALIDATED blocks unaltered; no D3D11 path, per-asset rule or stand-in.

**The answers' step review** (step-reviewer, `5db461aa4..70078886d`): H1 the new test did not compile under /W4 /WX (C4456, its
`zero` hid `main`'s; `build-t3w` stopped there): fixed (renamed; the answers in `e37831c69`, built `build-t3y`). L1 the list's tests lacked a pure reorder, a non-finite and a null
direction, and a shadow answer for a held area past the first two entries: added. L2 comments naming the old API and the runner's
comments on the old default: reworded. L3 the commit message's « both ends need their map ids » is the code's Enable word (word 0;
the map ids were already required): the code and its comment are right, the message is not. L4 the rows' `taken` became true when
only held areas stood: `taken` again means a key end acts, the state row counts the held areas (`held_areas`). L5 the trace runner
no longer removes old `rt-keep-light-*` and `rt-gi-pull-*` flag files: left, only builds `4fc6c6569` to `5db461aa4` read them and
no control run uses those builds. Its fixes' step review (`70078886d..e37831c69`, `build-t3y` 194 test lines PASS, `glow_bank_test`
187 checks): no High, no Medium; L1 the deep list test gave both ends one direction, so an entry read off by one passed (each end
now its own, the lerp expected); L2 the rows' `taken` and `held_areas` documented beside the rows: both in `bb16995f2` (a test and
a comment), built `build-t3z`.

**The integrity review** (integrity-reviewer, `main...e092f2451`, main `199cb9a34` merged in; the 68 VALIDATED blocks unchanged, the one
FIXED block touched with its trace true): « nothing that inflates a result ». Its findings and their answers:

- **H1** (High by D-0268's rule: an unstated change to a stop rule): the runner's sun checks moved from `EffectFlags -match` to the
  flag list's `-contains` in `a14954aa5`, unstated. **The branch's tooling, stated here (D-0268)**: in `Run-I144Step10.ps1`, (1)
  the tranche-2 « taken » stop and the casters check test the run's flag list by name (`-contains`), not by a pattern: under
  `-match`, `no-rt-sun-shaft` matched `rt-sun-shaft` and the « before » runs would have met a stop written for the others (a
  narrowing back to the runs the rule was written for; no run passes that it stopped before); (2) new stops: D-0316's armed and
  casters rows (`native_sun_casters`), the state row's « sun moved at the hold » for the `-(peak|highwall)-` runs only, every
  families run's bank-light rows found in the table, each cut flag's row, and `familiesdefault`'s empty cut row; (3) « NOTHING CUT »
  reports a cut that held no light and does not stop (the at-emitter half is known at run time only). In `Run-StartupTrace.ps1`
  seven flags added to both groups of the pattern and its cleanup list (`rt-sun-masked`, `no-rt-sun-shaft`, five
  `rt-no-light-<family>`), none removed but the branch's own four keep and pull flags. The tranche-2 review's L4 asked the same.
- **M1** the default's check « on `build-t3y` » was written before its run, and no run of the final sun code covers the Peak or the
  High Wall: run since on `build-t3z` (`i144-t3y`, 08:15 to 08:20: the cut row empty, the sun taken and settled, the pictures equal to the every-family runs within 0.01, the default's paragraph in tranche 3); the Peak and the High Wall wait for « Next » 4b's series (M2 above).
- **M2** D-0316's default goes into main before Thomas has read the sheets of the code as built: it rests on D-0316, decided on step
  8's sheets (Thomas, 2026-11-27 23:00 and 2026-11-28 00:09); his reading of the 02:08 sheets (made on `build-t3d`/`t3g`, the earlier
  blended direction; the per-area code that ships has its control rows `i144-t3d`, no sheet) and of the +4.2 ms is open (« Next » 1).
- **L1** « holds 1 and 3 agree within 0.03 » had two exceptions: named in the families series' sentence.
- **L2** the cost compared two builds: said, with the same-build figure and why it was not taken.
- **L3** the zones sheet has no « before » for the Settlement and Firelink: left; no gain is claimed there, and a sheet with its
  « before » goes to Thomas with « Next » 1's reading if he asks.
- **L4** « the 11 new flags » stale: 7 at the merge, said.
- **L5** the veil readers printed their figures only: their outputs saved beside them (`veil_gb_pairs.out.txt`,
  `veil_pull_pairs.out.txt`, `veilview/veil_view_band.out.txt`).

## « Next » 4b: every local light casts, every surface occludes (2026-11-28, a fresh thread)

**The goal** (Thomas, 2026-11-28 06:00, `cmsg_01WS3kM3ZoUH1zM6HanT1et64r7XhHf2H8ZvtmRY1FbHmx`, his words: « D'accord, ce serait là
que la différence se verrait avec l'original, je suppose », agreeing to the pilot's proposal): at the RT level every local light
gets its shadow ray, its rays meet every surface, a fixture's own housing left out by family; sheets and the cost, then his
choice of the default. Nothing changes by default before it (the CONTRACT's Safety).

**What is built** (commit `8a263b297`, a test tool, a bounded run alone): `rt-local-all.flag` (01's `NativeLocalAllCasters`)
latches `rt-local-cast.flag`'s rule (tranche 1 round 2: the lights the original shadowed keep their ray and its near plane,
the four strongest others a pixel take a sharp ray stopped 0.1 m short of the light, or by its sphere on Ray Reconstruction's
frames; the reflections' hits by HitLight's PT branch; the PT level casts every light already) and, in the rays' walk (12's
`mask_of`), gives the local lights' bit to every classed instance with a surface slice and a slice that casts that the view's
or the sun's rays meet, as D-0316 did for the sun: the local lights' rays then meet the walls and floors, no longer the
original's local casters alone (the engine's category 0x04). **The housing by family**: a luminaire, a placed object (a map
piece or an object, never a character) with an emissive slice (DS3's material class 0x100) whose region box has no side longer
than 4 m (`kNativeLuminaireExtent`, the pilot's bound, to check on the named rows), keeps the engine's bits, so a lantern's
cage or a candelabra does not shadow its own light; a box that cannot be read occludes. The live bit 2097152 (`kShareLocalCastOff`)
takes both halves off (the pixels on their frame, the masks on the next walk). Rows: `native_rt_local_all` (taken or refused),
`native_local_all_casters` (each walk state change and every 600th walk: instances, the bit given, the luminaires),
`native_rt_luminaire` (the first 48 luminaire models named with their box). The runner's parts `allcast` (six indoor places by
default and with the flag, the Torch in hand at the dungeon by default, with the flag and the original) and `allcastmeasure`
(the GPU cost at Lothric Castle and Firelink), stops added (D-0268): a flagged run without its startup row or without a walk row
that gave the bit, a default run with any `native_rt_local_all` row; the d0316 sun checks extended to the two parts. Reader:
`tranche-4/allcast/read_allcast.py`.

**Limits known before the runs**: the four strongest unshadowed lights a pixel (the test tool's rule, its third step review's L6)
leave the weaker ones unshadowed at the RT level outside Ray Reconstruction's frames; a luminaire shadows none of the other
lights either; a fixture without an emissive slice (a torch's bracket, a brazier's bowl) occludes as any surface, its stop the
0.1 m or the sphere.

**Step review** (`d583b8881..8a263b297`, step-reviewer): no High. M1 the four new statics were not in `thread-affinity-allow.json`
(`Test-ThreadAffinity` failed): reviewed entries added; M2 the luminaire's box was tested on its longest side only (an unwritten,
all-zero box or a NaN on Y or Z passed as a luminaire): each axis now finite, not inverted, and the box not empty; M3 a fixture drawn
as a draw entity (kind 2) could not be a luminaire: admitted by its model's name (below), the row names the kind. L1 the pixels' cast
and the masks may disagree for a frame or two when the live bit flips (said in the code; the holds are taken after a settle); L2 the
walk row every 600th walk unbounded: capped at eight; L3 comments (the 4 m bound « to check », bit 2097152's two effects); L4 a
skinned duplicate joins its mask by its own test, as the sun's rule: left (no effect: the same instance and box). Answered in
`81f98a281` (`build-t4b`, the captures' build). **Second step review** (`529473290..81f98a281`): no High. M1 a kind-0 item can be a
character (a Remo cutscene draws its characters as disp items), so a character's emissive part could be taken for a luminaire:
a luminaire is now told by its model's name, a kind-0 item named m or o and a digit, a kind-2 draw entity named o and a digit, never a
c model; L1 the name's read was a third copy: one helper, `NativeModelNamePrefix` (08), used by 09's character witness too; L2 « a
skinned map object » said more than the code: « a draw entity »; L3 the cap written from its period. Answered in `83f93a37d`
(`build-t4c`, the measure's build). The captures on `build-t4b` hold for it: their places are play views, no cutscene draws there,
and DS3's map pieces and objects are named m and o. **Third step review** (`81f98a281..83f93a37d`): no High, no Medium. L1 09's
character witness still read the whole name by a copy of the rule: `NativeModelDataName` now (the same output); its DECALS test of one
lowercase « c » left as a separate reader; L2 a dead emissive test dropped; L3 the cutscene's kind-0 characters cited (09's 2951FF8
comment, i140-e1). The 4 m bound noted as a classifier's threshold for a test tool (D-0151 if it reaches a default). Answered in the next commit (no change of behaviour).

### The runs (2026-11-28, 09:05 to 10:03, the PC entirely free; `build-t4b` for the captures, `build-t4c` for the measure)

**OBSERVED.** `allcast` (`i144-t4b-*`, 09:05 to 09:45, 15 runs) and `allcastmeasure` (`i144-t4c-gpu-*`, 09:50 to 10:03, 4 runs):
every run exited 0 without a fault, every save restored by its hash, every stop held (a flagged run had its startup row and walk rows
that gave the bit, no default run had a `native_rt_local_all` row). Picture means (`luma-i144-t4b.tsv`, the flag against the default,
log2 of the mean luma, hold 2; the darkest of the 16 cells in brackets; holds 1 to 3 agree within 0.05 but at the Cathedral, 0.084
to 0.157): Lothric Castle −0.108 (−0.34), the Grand Archives −0.198 (−0.79), Firelink Shrine −0.206 (−0.36), the Cathedral of the
Deep −0.119 (−0.82), Irithyll −0.013 (−0.07), the dungeon +0.004 (−0.16), the Torch in hand at the dungeon −0.088 (−0.26). The walk
(`walk-i144-t4b.tsv`, last row): the bit given 1963 times over 1539 instances at Lothric, 2236/2051 at the Archives, 259/239 at
Firelink, 580/514 at the Cathedral, 2258/2173 at Irithyll, 1107/1141 at the dungeon; luminaires 22, 11, 3, 2, 5, 9. The luminaires
named (`luminaires-i144-t4b.tsv`): six object models, `o000100` 2.29 m, `o008000` 2.32 m, `o304863` 1.18 m, `o399100` 0.85 m,
`o400100` 2.16 m, `o969007` 0.85 m: no box near the 4 m bound. The GPU (medians of `native_rt_gpu`, 1920x1080, TAA, ms): Lothric
Castle, the frame 16.68 by default, 19.47 with the flag (rt_lights 0.54 to 1.12, rt_reflect 10.82 to 12.88, rt_cache 1.01 to 1.12);
Firelink, 16.42 to 16.60 (rt_lights 0.14 to 0.63, rt_reflect 11.84 to 11.57). The default frame at 16.7 ms on a 60 Hz screen
suggests the GPU's clock lowered under the cap (INFERRED): the differences are likely lower bounds.

**Read on the sheets** (`planche-allcast-i144-t4b-<place>.png`, the pilot's eye, to be Thomas's): the expected shadows are there, the
character's shadow cast by the bonfire on the dungeon's floor, by the Torch in hand on the floor behind him (absent by default and
in the original), the floor under Lothric's furniture and the carpet darker. But some light pools go out: the Cathedral's stairs,
lit warm by default, black with the flag (the −0.82 cell); the wall of Firelink's candle shelves much darker; the Archives' right
alcove darker (−0.79). INFERRED: lights the authors placed inside or behind geometry, or in a fixture with no emissive slice (a
candle shelf, a bracket), which the original's unshadowed lights went through. Not yet split: what comes from the unshadowed lights'
rays alone (tranche 1 round 2, `rt-local-cast.flag`) and what from the new casters (the masks).

**Not settled** (the pilot's view, Thomas's choice; since settled: D-0318 made the rule the default, below): as it stands the flag is not a default. Next for it: a third variant
(`rt-local-cast` alone) at the Cathedral and Firelink to split the two halves; then a light's own enclosure measured (a few short
rays from each light: a light whose rays meet geometry close around it keeps the original's unshadowed rule, its housing being
whatever surrounds it, of any family), new sheets, the cost again.

**The split** (`allcastsplit`, `i144-t4d-*-nat-cast`, 10:17 to 10:25, `build-t4b`, three runs, exit 0, restored by hash; read by
`tranche-4/allcast/read_split.py`, hold 2 against allcast's default): `rt-local-cast` alone (the unshadowed lights' rays, the
original's casters) −0.050 at the Cathedral (its darkest cell −0.42), −0.013 at Firelink (−0.04), −0.008 at the Archives (−0.05),
against −0.119 (−0.82), −0.206 (−0.36), −0.198 (−0.79) with `rt-local-all` (OBSERVED). The Cathedral's stairs keep their light with the
rays alone (`planche-allcast-i144-t4d-cathedral-cast.png`): the pools go out with the new casters, surfaces the original never let
occlude a local light. (The runner's script, `Run-StartupTrace.ps1`, was given the facing flags' names while this series ran: an
addition to its lists, no flag of these runs touched.)

### The facing rule and the diagnostics (2026-11-28, the same thread; test tools on the 4b sheets' light pools)

**First form** (`bd6d08fd3`, `build-t4e`): `rt-local-facing.flag` (a bounded run with `rt-local-cast` or `rt-local-all`; row
`native_rt_local_facing`) sets `traced`'s bit `kRtLightsCastFacing`: the unshadowed lights' rays (`shade`'s four strongest a pixel,
`pt`'s chosen light when unshadowed) meet only the faces turned toward the light, so a light set inside or behind a surface,
which the original's unshadowed lights went through, is not hidden by it, while a closed body still casts by its side away from
the receiver; `rt-local-facing-flip.flag` the other side (the convention's check). In this form a ray flag
(RAY_FLAG_CULL_BACK_FACING_TRIANGLES: the native draws with FrontCounterClockwise, DXR's front is clockwise, INFERRED).
**Its runs** (`facing`, `i144-t4e-*`, 10:31 to 10:58, ten runs, exit 0, restored by hash; `read_split.py`, hold 2 against
allcast's default, the darkest cell in brackets): with the rule, the Cathedral −0.103 (−0.79), Firelink −0.176 (−0.33), the
Archives −0.170 (−0.79), Lothric −0.089 (−0.25), the Torch −0.084 (−0.20); with the flip −0.117 (−0.83), −0.187 (−0.35), −0.189
(−0.70), −0.105 (−0.33), −0.131 (−0.33); `rt-local-all` −0.119 (−0.82), −0.206 (−0.36), −0.198 (−0.79), −0.108 (−0.34), −0.088
(−0.26) (OBSERVED). The Cathedral's stairs stay dark under both sides (`planche-allcast-i144-t4e-cathedral-face.png`): what hides
them is met from both sides, or is not an unshadowed light's ray.

**Step reviews.** First (`815ffb271..bd6d08fd3`): M1 a ray flag culls the two-sided face sets (grass, cards, banners: the raster
draws them without culling, class 0) by their winding: the rule now reads each face set's culling class (`RtOccludedFacing`: every triangle a
candidate, its side by `CandidateTriangleFrontFace`, class 0 occluding from both sides, class 1 the other way; the records'
`RtRecordCullNone`, `RtRecordCullFront`, from `MeshSlice::cull_class`); L1 the convention marked INFERRED; L2 the flip file alone
logged; L3 the bits checked by the build (`Build-GameBootstrap.ps1`); L4 a same-build control run: the part `diag` has one.
Answered in `9fdedbc73`. Second (`bd6d08fd3..9fdedbc73`): M1a a record without a view of its triangles had no class (now on
every slice's record); M1b an instance without a material set is judged as class 2 (a limit, written); L1 `SameSlice` compares the
class; L2, L3 limits written (the row's count includes the layer records; `RtAnswers` read on an instance `RtOccluded` takes as
opaque); L4 comments: `998b4ed17`. Third (`9fdedbc73..998b4ed17`): no High, no Medium; L1 the layer records keep class 2 (no
geometry reads them), L2 a skinned instance whose positions view was refused is judged as class 2 too, L3 a model particle's draw
arguments, which the raster lets override the class, are not read: written as limits (`e2ee18192`, comments only).

**The diagnostics** (`fe7f1a7a2`; `build-t4h` failed on the scene test, built `build-t4j` from `ee848a1d1`): with `rt-local-all`, `rt-local-all-unshadowed.flag` gives the added surfaces a bit of
their own (`RtMaskLocalAdded`, 0x40) that only the unshadowed lights' rays meet (the lights the original shadowed keep the engine's
casters); `rt-local-all-maps.flag` and `-objects.flag` add the m or the o models alone. The part `diag`: the Cathedral, Firelink and
the Archives with `rt-local-all` alone (the same build's control), and each of the three, and the facing rule by class.

*Step review* (fe7f1a7a2, 1 High, 1 Medium, 2 Low): **H1** the scene test's two older ray-bit expectations (R6c's water caster, R5c's
transparent caster) not updated: the build failed (`c2a57f40d`). **M1** the local-light ray at the secondary hits (rt_reflect
`HitLight`, the GI, the reflections and the PT) met mask 4 alone, so under `-unshadowed` the added surfaces vanished there for every
light: fixed, the same rule as `RtLightSeen` (`ee848a1d1`). **L1** no test of `RtInstanceMask` on the new bit: added. **L2** the walk's
`uncast` and `translucent` tallies read the two old bits: fixed. *The fixes' step review* (fe7f1a7a2..ee848a1d1, 5 Low, no
High or Medium): **L1** the facing rule does not reach the secondary hits (`HitLight` keeps `RtOccluded`, both sides): a limit kept,
so the `face` runs' GI, reflections and PT still meet every side and a darkening from the bounces is not the rule's; **L2** `uncast`'s
new operand changes nothing (the engine's bits never hold 0x40; kept for symmetry); **L3** one assertion twice in the scene test;
**L4** no GPU test of the shader's 4 / 0x44 rule, nor a build cross-check of the shader mask defines (true of every mask bit
before); **L5** the journal's keep column prints other values with no flag (1E to 5E, C9 to 89), ray results unchanged, no script
reads it. L3 to L5 left as written: the flags are diagnostics, not a default.

**The diagnostics' runs** (2026-11-28, 11:20 to 11:59, `build-t4j`, 15 runs, restored; `tranche-4/runs-t4j-diag.log`; read with
`read_split.py` and `cells.py`, hold 2, log2 of the luma over `i144-t4b`'s default, the mean and the darkest of 16 cells, OBSERVED):

| place | all | unshadowed only | maps only | objects only | facing |
|---|---|---|---|---|---|
| Cathedral | -0.138 (-0.82) | -0.093 (-0.82) | -0.067 (-0.40) | -0.116 (-0.84) | -0.119 (-0.82) |
| Firelink | -0.179 (-0.34) | -0.071 (-0.31) | -0.178 (-0.33) | -0.011 (-0.04) | -0.161 (-0.33) |
| Archives | -0.203 (-0.80) | -0.146 (-0.79) | -0.141 (-0.79) | -0.059 (-0.27) | -0.200 (-0.79) |

The Cathedral's stairs go out with the objects, Firelink's floor round the bonfire with the map pieces, the Archives' left half
with the objects and its right column with a map piece; the facing rule changes nothing; the stairs' lights are unshadowed ones.

**The near rule** (`e484a4871` to `a338b2e6c`, three step reviews: the first 0 High, 4 Medium (M1 the thread-affinity allow-list,
M2 the water at the PT level, M3 the box rows' key, M4 a row overflow), 6 Low; the second and third 0 High, 0 Medium, 4 Low each;
all fixed but the second's L4 (the metres written in four places, the reflect bits not cross-checked by the build: left, a test
tool) and the third's L4 (a rejected box read again each walk: left, cheap): `rt-local-added-near.flag` (1 m),
`-near-far.flag` (2.5 m) put the added surfaces on `RtMaskLocalAdded` and every light's ray meets them only that far short of the
light. Its runs (12:12 to 12:39, `build-t4m`, 10 runs, restored; `runs-t4m-near.log`): Firelink -0.050 (-0.13) at 1 m, -0.040
(-0.08) at 2.5 m; the Archives' left half back at 1 m (-0.177, its right column still -0.79); Lothric -0.077 (-0.24) and -0.062
(-0.19); the Cathedral unchanged (-0.179 (-0.82), -0.084 (-0.80)). The objects' boxes (`native_rt_local_added_box`, the
Cathedral, `pair_boxes.py`): 226 instances of `o359015` (the trees, 35 m boxes), backdrops of 0.5 to 27 km (`o0088xx`, `o008960`);
the stairs' warm spots (reach 40 to 62 m, strength 8, colour (1, 0.78, 0.63)) sit inside 5 to 16 trees' boxes each: the designers'
spots through the canopy, which the trees now stop (INFERRED from the positions). A rule breach: `Run-StartupTrace.ps1` was edited
at 12:38:34 while the series' last run (the Torch) closed; the run had been launched with the script already parsed, restored.

**The emitters' rule** (`143e19340`, its step review 0 High, 0 Medium, 4 Low, all fixed in `116f2bc9a`: the refusal rows, two
comments, the family change rows under the flag): `rt-local-added-emitters.flag`, with a near flag, gives a light whose placed family
is not a visible emitter's (Source, AtEmitter, Effect; None counts as not one) `kRtLightNoAdded`: its rays meet the engine's casters
alone (rt-local-cast's rule), never the added surfaces. Its runs (12:50 to 13:04, `build-t4n`, 5 runs, restored;
`runs-t4n-emit.log`), the 1 m rule with it: the Cathedral -0.136 (-0.42; the stairs back, the darkest cell the bonfire's shadow of
the character, as under `rt-local-cast` alone: -0.42), Firelink -0.043 (-0.11), the Archives -0.062 (-0.21), Lothric -0.029 (-0.08),
the held Torch -0.089 (-0.22, the body's shadow kept). At the Cathedral the families row counts 8 source, 119 free and 4 effect
lights. On the sheets (`planche-allcast-i144-t4n-<place>-emit.png`, the default, `rt-local-all`, the rule): the pools back; Lothric's
furniture casts less than under `rt-local-all` (its lights are free ones).

**The cost** (13:12 to 13:30, `build-t4n`, the PC entirely free, `runs-t4p-measure.log`, `read_gpu.py`, medians of `native_rt_gpu`,
1920x1080, TAA, ms; `baseline.json` measure true, debug layer off): Lothric the frame 16.60 by default, 19.56 with `rt-local-all`,
18.50 with the rule (rt_lights 0.56, 1.13, 0.80; rt_reflect 10.64, 12.94, 12.20); Firelink 16.60 all three (the 60 Hz cap), rt_lights
0.25, 0.64, 0.40. Put to Thomas 2026-11-28 13:33 (`cmsg_01WS3kM3ZoUH1zM6HanT1et68KGNPvwCQXCnsKBpUhZqAo`): 1 (recommended) the rule
as the default (every local light casts, the added surfaces stop the visible emitters' lights alone, never within 1 m), 2
`rt-local-all` as it is, 3 nothing changed. Nothing is the default before his answer.

### « Next » 7 read: the High Wall's grass and the Peak's cairns darkened by D-0316 (2026-11-28, from the runs already taken)

**OBSERVED** (the presented `hold-2.png`, linear means by `I-0140/t49/boxmean.py`, the grass box 1400-1800 x 820-960 and the flagstones
1100-1300 x 800-880; the cairns by the same script on the original's box 1612-1892 x 636-866). The High Wall's grass, red channel:
tranche 2's default `i144-t2l-highwall-nat` 0.0297, its sun's mask off with every caster (`-allcast`) 0.0413, the sun at the drawn
sun's place alone (`-sunshaft`) 0.0149, both (`-sunshaft-allcast`, D-0316's rule) 0.0083; every run on D-0316's default since
(`i144-t3a`, `-t3d`, `-t3e`, `-t3h`, `-t3i`, `i144-t4b-highwall-nat-gb`) 0.0082 to 0.0088, the « before » runs (`rt-sun-masked`,
`no-rt-sun-shaft`) 0.0304; the original 0.0580; the flagstones 0.050 to 0.054 throughout. The cairns' box: 0.038 to 0.044 before
D-0316 (`i144-t2q-peak-nat`, `i144-t3a-peak-nat-before`, `i144-t3c-gpu-peak-before`), 0.012 to 0.022 with it (`i144-t3a` to
`-t3h`, `i144-t4b-peak-nat-gb`). E's tranche 49 (`i140-e90` to `-e97`) ran on a module from before D-0316 (its grass 0.030): its
reading (the fills removed by D-0262 lit them) holds for that half; D-0316 took a further factor 3.6 on the grass, about 2.5 on
the cairns. In `i144-t4b-highwall-nat-gb` (frame 3000): GB1 (gloss, translucency, ShLightMask) on the grass (66, 0, 224), the
translucency 0; the traced diffuse ambient's mean (`rt-gi-mean`, 386 frames) 0.033 on the grass against 0.050 on the flagstones;
the lit HDR's red 0.0070 against 0.038.

**INFERRED**: the High Wall's view faces the eclipse, the drawn sun, so with D-0316 the sun lights the grass's blades from behind:
their normals face the camera (E's GB0), the side seen gets no direct sun (the translucency 0 in GB1), and the clumps now shadow
each other; what is left is the sky's ambient. The traced ambient itself is not short (two thirds of the flagstones'). So the
grass and the cairns are not a missing light source but the sun's new place and casters against a material that has no
transmission: a backlit blade of grass glows in reality. Next for it (a choice of Thomas's before code): a transmission term for
the unlightmapped foliage under the traced sun, or the look accepted as D-0316 gives it, with the sources by zone.

**Without the eclipse** (Thomas, 2026-11-28 12:04: his other save, Argo at the High Wall before Vordt; runner part `grassargo`, build-t4n,
the save copied to `thomas-argo-testanim-20261128-1400` from `original-08-20261008-001628`, SHA-256 81C7AD50…; Argo placed by
`-Teleport` at the theta save's spot by the bonfire, the camera turned round in twelve steps; OBSERVED, linear means of the stills, the
grass clump right of the tower and the flagstones, `tranche-4/allcast/planche-herbe-argo-highwall.png`): the original
(`i144-t4v-argo-highwall-orig/after-5-3.png`, Argo back at that bonfire after dying on the held teleport) grass 0.122 (red), the
native default (`i144-t4u-argo-highwall-nat/after-1-3.png`) 0.017 with its flagstones 0.338, the native with `rt-fill-witness`
(`-nat-fills`, the light sets' lights 1 to 3 kept) 0.127. The grass stays black natively in every direction of the sweep, the sun
behind the camera too (`after-4-3.png`). So the eclipse's backlight above is **not** the cause (that INFERRED reading withdrawn): the
grass gets about the original's light only from the bank's fills D-0262 removed, and nothing traced replaces them on it. Whether
D-0316's sun (every caster in its rays, the grass clumps' cards among them) shadows the grass: part `grasssun` (`rt-sun-masked`,
then with `no-rt-sun-shaft`), next. The runs that failed first: `i144-t4q` loaded a copy of the installed save (Shebang, Alpha at
Firelink); `i144-t4r`, `-t4s` stopped on the copy's « Quit Game might not have been selected » notice (closed by E since);
`i144-t4t` showed Argo in Vordt's courtyard, no grass in view.

**D-0316's sun is not the grass's cause either** (part `grasssun`, `i144-t4w-argo-highwall-nat-masked`, `-nat-masked-authored`;
OBSERVED, `tranche-4/allcast/check-grasssun.png`, the same sweep step): with the sun's mask and the original's casters back, then
with the sun at its authored direction too, the grass stays dark beside the original's (the masked run's view moved, its box not
comparable; the authored one 0.076 with its flagstones in shade at 0.117). What lights it in the original is the bank's fills; what
should light it natively is open (« Next » 7).

**What the grass lacks: the traced sun** (OBSERVED, `i144-t4u-argo-highwall-nat`'s frame 12000 world pictures, the grass clump 630-790 x 820-915 against the flagstones 640-800 x 980-1060 at full size, means of every second pixel): its albedo (GB2) is the flagstones' (0.32 against 0.36), its normal faces up and toward the camera (GB0), its raster ambient (GB4) a third of theirs, and the sun's traced term, the shadow mask's w (`rt_shadow.hlsl`'s `trace`: 1 lit, 0 in shadow), is 0.28 on the grass against 1.00 on the flagstones beside it (0.33 on the second clump, 1400-1800 x 820-960); the lit HDR 0.026 against 0.115 (red). So the sun's ray from a blade is stopped on about three pixels in four while the ground beside it is lit. INFERRED: the clump's own alpha-tested cards stop it (the ray leaves each card toward the sun through the cards in front); a run that tells the clump's own cards from another caster is next, then Thomas's choice (a blade lets part of the light through: foliage that attenuates the sun's ray instead of stopping it, or the look as it is).

**The probes, not read yet** (part `grassprobe`, `i144-t4z-argo-highwall-nat-ctl`, `-near` (`rt-sun-skip-near`), `-alpha`
(`rt-sun-skip-alpha`), `build-t4z`, clean, restored; `tranche-4/grass/t4z-probes-12000.png`): the world pictures are taken by frame
number and the look sweep by time, so the three runs' frame-12000 views differ (the best pairs over frames 11100 to 13500 still differ
by 9 to 12 of 255 a pixel on 96x54 reductions), and the grass is not told by its GB1 (its gloss varies by texel; a signature read on
one frame matched under a thousand pixels).

**One view held does not align the runs either** (part `grassfixed`, `i144-t5g-argo-highwall-nat-fix-ctl`, `-near`, `-alpha`, the
sweep's first step alone, `LookSweepAfter` `1,300,40`; `build-t5g`, 21:11 to 21:32, clean, restored; OBSERVED,
`tranche-4/grass/sweep_match.py`): the 40 held stills `after-1-<s>` differ between runs by 5 to 47 of 255 a pixel on 96x54
reductions, the world pictures too; the camera follows the animated Argo. A selection of the grass by GB1's light mask byte picked
the castle's edges and the flagstones' gaps, not the grass (its picture checked): no number of these runs is read. So the occluder is
told in one run: `rt-sun-caster-witness.flag` (commit `ff6cb20df`; rt_shadow.hlsl's `RtSunCasterCode`) writes in the mask's w, in place
of the sun's term, the nearest caster of the pixel's sun ray: 255 lit, 0 to 126 an opaque slice and 127 to 253 an alpha-tested one,
its distance in steps of 2/126 m (part `grasscaster`).
Its step review (`123f94300..ff6cb20df`, as the reviewer gave it): no High, no Medium; L1 `fill`'s pixels and the sky's wrote 255,
« no ray » read as « no caster »; L2 a frame without a material table wrote the old 0 and 255 under the flag; L3 the facing witness's
0.5 (code 128) read as an alpha-tested caster; L4 the alpha class by an exact distance comparison. All four fixed in `8fabc9077`
(254 where no ray is cast under the witness, the committed triangle by its instance, geometry and primitive, the facing witness off
under it).
The fixes' step review (`ff6cb20df..8fabc9077`): no High, no Medium; L1 a frame the pass does not trace is still cleared white
(255) under the flag, the comment claiming 254 there; L2 the comment assumed an opaque hit at the same distance replaces the loop's
(DXR leaves it open; the code classes the committed triangle itself either way); L3 the row logged the alpha probe as on under the
witness, which skips it; L4 a loose comment. Answered in `bb7b23a11` (the comments narrowed, the row's alpha the probe applied); L1
left in the code: the reading checks each frame for the sky's 254 before reading it.

**The grass's sun is stopped by its own cards, a few centimetres away** (part `grasscaster`, `i144-t5i-argo-highwall-nat-caster`,
`build-t5i` (`8fabc9077`), 21:49 to 21:54, clean, restored; the row `native_rt_sun_probe` caster true; OBSERVED,
`tranche-4/grass/caster_code.py`, `planche-caster-t5i-12600.png` (the albedo beside the code: white lit, blue an opaque caster, green an
alpha-tested one, darker nearer, red no ray), `zoom-caster-t5i-12600.png`). Frame 12600 (sky in view, coded 254: a traced frame), boxes
at full size, distances from the ray's origin (quartiles): the right clump (1660-1920 x 860-1060) lit 0.37, an alpha-tested caster
0.47 at 0.05/0.13/0.29 m, an opaque one 0.16 (its median 2 m or farther: the castle); the left clump (60-450 x 640-760) lit 0.41,
alpha-tested 0.24 at 0.06/0.17/0.37 m, opaque 0.36 at 0.14/0.73/1.56 m (the wall's shade over part of it); the middle one
(600-780 x 670-740) lit 0.48, alpha-tested 0.23 at 0.06/0.13/0.27 m. On the zoom the clumps' blades are green but for white tips,
and the ground under them green too (their shade on it). So the grass is in the shade of its own alpha-tested cards within about 30 cm
(the clump's), not of a far caster. INFERRED: the original's cascades (it casts the grass too: `rt-sun-masked`'s run above stayed dark)
lose a shade that near at their resolution and bias, and its bank's fills light the grass; the traced ray keeps it exactly. Also seen:
the flagstones carry small dark-blue patches (an opaque caster under 0.3 m: the stones' own relief at the rays' LOD 0), not read.

**Foliage that lets part of the sun through** (Thomas's option 1 as put at 21:56, the test before his answer): `rt-sun-foliage-pass.flag`
(commit `c97014d3f`, rt_shadow.hlsl's `RtSunFoliage`, a test tool off by default) makes the traced sun's term a share let through:
every alpha-tested caster crossed lets half through (`kFoliagePass` 0.5), any other caster stops it; `rt-sun-foliage-split.flag` on the
screen's right half only (the left as without it), for one frame's comparison. Its limits: every alpha-tested slice passes light, not
only the foliage's (a fence's or a banner's cards too); the geometries are built without NO_DUPLICATE_ANYHIT_INVOCATION, so a card
reported twice counts twice. Its step review (`bf14ddaa4..c97014d3f`): no High, no Medium; L1 the startup row gained a `foliage`
key with the other probes alone (left: no reader); L2 « the left half the default » untrue with bits 1 and 2; L3 the row's comment
(« what was asked »); L4 the casters named too narrowly; L5 the runner's comment citing a time not filled; L6 the facing witness's 0.5
ambiguous under the pass. L2 to L4 and L6 answered in `7c45782ec`; L5 in `7043db1ca`.

**Its runs** (parts `grassfoliage`, `i144-t5j-argo-highwall-nat-foliage-split` and `-nat-foliage`, `build-t5j`, 22:05 to 22:15;
`grassstrong`, `i144-t5k-argo-highwall-nat-strong-split` with `rt-sun-foliage-strong.flag` (0.8 a card, commit `7043db1ca`), `build-t5k`,
22:25 to 22:30; all clean, restored; OBSERVED). At half a card the clumps' inside stays dark on the held stills (a ray in a clump crosses
several cards). At 0.8, frame 11700 (the view toward the sun; `tranche-4/grass/strong_boxes.py`, `zoom-strong-t5k-11700.png`: the
display above the term, the red line the split): the left clump (default) sun term 0.26 and displayed luma 44.8, the right one (0.8)
0.68 and 55.4 (two clumps, not one: an indication). The term turns from black to grey and the clump hardly lightens: in that view the
camera sees the blades' sides away from the sun (their normals toward the eye), which the deferred lighting gives no sun whatever the
shadow (INFERRED from the term against the look; no light through a lit-from-behind blade in the lighting model). Step review of
`c97014d3f..7043db1ca`: no High, no Medium; L1 the facing witness off on the split's left half too, the comment saying « as without
bit 8 »; L2 the row's `foliage_pass` 0 when not applied; L3 the row's comment. Answered in `c9b8ff88e` (the comments, `null`).
The grass's translucency channel (GB1.y, rt_lights.hlsli's RtLitSurface) is 0 on both clumps and on the stones at that frame
(OBSERVED, every second pixel): the game's grass carries none; on `planche-herbe-highwall-d0316.png` the original's grass toward the
sun is lit (its fills, above). **Put to Thomas at 22:33** (the thread): 1 (recommended) the 0.8 share by default, then the grass's
translucency as a separate study with its trial; 2 the 0.8 share alone; 3 nothing changed. The default unchanged until his answer.

### The fill lights cut (Thomas, 2026-11-28 15:22 to 15:31)

Thomas asked whether the fill projectors could be cut (« Les projecteurs d'appoint, tu peux les couper ? »), then the windows too
if they duplicate the traced light (« si ça fait doublon, tu as raison … les retirer si c'est de la triche raster »), and no 1 m
patch: the sources fixed instead (« si tu corriges les sources lumineuses, pas besoin de perdre du temps avec cette rustine »).
Part `cutfills` (build-t4n, `i144-t4w-<place>-nat-cut`: `rt-no-light-fill`, `-window`, `-free` and `rt-local-all`; OBSERVED by
`read_split.py`, log2 of the mean against the default, the darkest cell in brackets; sheets
`tranche-4/allcast/planche-allcast-i144-t4w-<place>-cut.png`): Lothric Castle −1.368 (−5.115), the Grand Archives −0.569
(−3.990), Firelink −0.304 (−2.201, its blue light gone), the Cathedral −0.248 (−1.942), the held Torch −0.137 (−0.336).
**The cut families carry most of the interiors' light**: the traced bounce does not replace them, so they do not duplicate it
(the reading given to Thomas at 15:25, that they partly duplicate, withdrawn). Put to Thomas 16:20: 1 (recommended) nothing cut
now, each zone's fills replaced when its real sources (windows, the sky through the openings, the flames at their size) bring that
light on a sheet; 2 cut anyway; 3 the free lights alone, a sheet first. The 1 m rule stays a test flag (no default).
**Thomas's answer** (2026-11-28 20:07 and 20:08, relayed by the coordinator: « 1 quand même », then « 1 et 3 en fait »): the free
lights alone cut, once a sheet of that case alone is shown to him; the named fills and the windows kept, each zone's replaced when its
real sources bring their light, on a sheet; no default changed without his eye on the sheet. The 16:20 reading that the sky and the
moon « do not yet come in enough through the openings » was INFERRED, not measured, and is withdrawn (told to Thomas through the
coordinator, 20:12): tranche 2 measured the traced ambient above the original's baked one at Firelink and about half of it on the
Peak's distant open shade; what the cut takes away is the fills' own light, which the original added over its baked ambient.
**The free lights alone** (part `cutfree`, `build-t5g`, `i144-t5g-<place>-nat`, `-nat-free`, `-nat-free-full`, 20:26 to 20:57,
twelve runs clean, restored; OBSERVED by `tranche-4/allcast/cutfree_sheets.py`, the sheets `planche-cutfree-i144-t5g-<place>.png`,
the hold stills' mean displayed luma at the default rt level): cut, Lothric −59.5 to −59.6 %, the Grand Archives −36.7 to −37.0 %,
Firelink −24.3 to −24.4 % (its cold blue light gone), the Cathedral −14.1 to −15.8 % (its lit slope dark); with the exposure at full
strength too (`rt-auto-exposure-full`), −45.6 to −45.7 %, −17.8 to −18.1 %, −7.2 to −8.0 % and +3.1 to +5.8 %: the level partly back,
the places they lit still dark. The free lights carry nearly all of what the three families' cut took (Lothric −61 % then). Put to
Thomas 20:58 (`cmsg_01WS3kM3ZoUH1zM6HanT1et68KHnhZqn3ookhkUEV5Ggsf`): 1 (recommended) nothing cut now, each zone replaced by its
real sources on a sheet; 2 the free lights cut; 3 cut, with the exposure at full strength.

### The flames' place and size (Thomas, 2026-11-28 15:31: « si tu corriges les sources lumineuses, pas besoin … de cette rustine »)

**READ** (GhidraMCP, `decompiled/DS3-1152-F-002B2E30.c`): the effect point light host's update 1402B2E30 writes its light's
(host+0x28) position +0x150 at the world translation of its effect object's matrix ([host+8]+0x60, through 25F9D0), plus a time
noise when host+0x7C > 0, never an offset of its own; so an effect light stands at its effect object's origin. Witness
`rt-flame-witness.flag` (commits `2129f0883` to `acc4eb918`, two step reviews answered), first form, series `i144-t4x` (16:33 to
16:45, `build-t4q`, five places, clean, restored; OBSERVED by `tranche-4/flame/read_flame.py`): at Firelink (156 rows), the
Archives (6), Irithyll (8), the Cathedral (2) and Lothric (10) every remembered host still held its light, the object's
translation equals the light's position to 0.000 m, the noise amplitudes are 0, and the light's own object has an empty particle
box with a count of 1. So the drawn flame is another object of the same effect tree; the second form (`7a7109222`, `build-t4v`)
walks the effect instance's objects (1AC9BD0's order) and keeps each object's particle box, for the flame's offset and size.

**The second series** (`i144-t4y-<place>-nat-flame`, 17:07 to 17:19, `build-t4v` at `7a7109222`, clean, restored; OBSERVED by
`tranche-4/flame/sum_tree.py` and `read_tree.py`, each light's first row, the light's own object left out). Every remembered host
held its light, no walk was cut (`truncated`, `link_failed` false), the light's own object was found in each walk (from the
instance's root), and its box was always empty. The other objects' boxes (INFERRED: the particles' extent, the sprites' size
included) by kind of light:
- the candles (reach 2, diffuse 0.22/0.10/0.04 at Firelink, 72 lights; 3.0/1.5/0.76 at Irithyll, 2): two or three boxes of 0.20
  to 0.29 m, one a candle of the cluster, the nearest's centre 0.08 to 0.14 m from the light (Irithyll 0.26), each box's top at the
  light (y −0.17 to +0.02): the light stands at one candle's flame, the cluster's other flames up to 0.55 m from it;
- the torches (reach 4, 3.0/1.41/0.37, the Archives 2, Lothric 4): one box of 0.80 x 0.82 x 0.80 m whose centre is **0.39 to
  0.41 m** from the light, sideways (+0.13 m up at Lothric): the light stands 0.4 m off its drawn flame; at Firelink five lights with a
  0.86 m box 0.01 to 0.02 m from it, and Irithyll's reach-5 light (1.0/0.39/0.12) 0.02 m;
- the bonfire (reach 6, 0.60/0.16/0.09, one at each place but Firelink's view): boxes of about 1 m (counts 6), others of 1.6 to
  1.95 m and one of 3.64 m, the fire's centre 0.19 to 0.20 m from the light;
- Firelink's five reach-3 lights (3.5/1.56/1.06): no object with a box (4 objects walked).

So the effect lights already stand on or near their flames, except the torches of the Archives and Lothric (0.4 m off: INFERRED, at
the bracket, the shadow rays then starting in the support). The point: the centre of the light's box nearest it (the boxes of 2 m
and more, INFERRED a glow or embers' volume, left out; the nearest and not the boxes' union, the sixth step review's H1: a cluster's
union would put a candle's light between its candles, and a bonfire's 1.6 to 1.95 m boxes would widen its fire); the size: a share
of that box (0.12 of its largest side gives a candle 2.4 to 3.5 cm, a torch 10 cm, a bonfire's fire 12 to 14 cm against STUDY §2.5's
2 cm, 10 cm and some tens of cm). Next: the code (the host's update read in play, not only as a witness), its step review, runs and
sheets.

**Step reviews of the second form and the grass probes** (as the reviewers gave them). Third (`4ecc70005..acc4eb918`): M1 an entry
from the first window printed as current at call 1200, M2 the ancestors' climb unbounded, L1 to L3 (no walk index, comments past the
reads, 0 for unread): fixed in `45ad0a913`, which also walks from the instance's root ([[object+0x10]+0x70]) as 24D000 does
(`decompiled/DS3-1152-F-01AC9BD0.c` exported) and adds the grass probes. Fourth (`1e2264811..45ad0a913`): M1 `rt-sun-skip-alpha`'s
ray flag culled whole instances forced non-opaque (their opaque slices too), L1 to L7: fixed in `7a7109222` (RtOccludedNoAlpha passes
the RT_RECORD_ALPHA slices alone). Fifth (`45ad0a913..7a7109222`): no High, no Medium; L1 a null parent in the climb is printed
`link_failed` though the engine's walk ends there normally (read `link_failed` with that in mind), L2 the alpha probe passes only the
slices whose alpha test was built and every one of them in the scene (the grass's set counts read from the journal before its result,
and read beside `rt-sun-skip-near`), L3 RtKeeps in RtOccludedNoAlpha always true there. L3 answered with RtKeeps removed; L1 in
`07_scene_lighting.inc` (a null parent ends the climb, an unreadable one is `link_failed`), after the t5g series.
Sixth (`b1fa863f3..bb4cc9877`, the source's code): H1 the candle lights moved off the flame they already stand on (the union of a
cluster's boxes; Firelink's 67 candle lights: the union's centre 0.19 to 0.35 m from the light, its own candle's 0.08 to 0.13 m),
M1 the bonfire's 1.6 to 1.95 m box passes the 2 m cut, M2 the screen tiles still binned around the light's old position, L1 the
source path skips the walk's own check, L2 the radius maximum can never apply, L3 a test comment and test gaps, L4 comments on the
wrong lines, L5 comments untrue for flame lights, L6 a duplicated constant, L7 the hook's early return leaves the entry, L8 part
`flamesrc` may not exercise the stop (no cast at the rt level), L9 `e911ce68c` did not compile (fixed in `bb4cc9877`): the series
stopped before any run; fixed in the next commit (the nearest box, its own size; the tiles' sphere widened by the move; the own
check; no upper clamp; the tests; `rt-local-all` on both sides of `flamesrc`). Seventh (`bb4cc9877..5131766b6`, the rule run over
the i144-t4y trees): H1 criterion 2 fails on the measured data (Firelink's fire light: at call 600 its 1.88 m box nearer than the
fire boxes, the radius 0.225 m for about 0.154 m; at call 1200 a 0.58 m box absent at 600 nearer still, 0.070 m: the point and the
size jump between updates; the Cathedral's 1.83 m box at 0.23 m against the fire's 0.19 m) and no test covers it; L1 a comment moved
onto the wrong statement; L2 nothing proves `rt-flame-source` was taken; L3 a shadowed flame light's stops disagree (its near plane
in `shade` and `pt`, the radius in `rt_reflect`). Fixed in the next commit: boxes of 1.5 m and more left out (OBSERVED on the ten
bonfire trees: the fire boxes 1.03 to 1.41 m, Firelink's call 1200 one of 1.48 m; the glow's 1.63 to 1.95 m and 3.64 m), the box
taken at the light's last update kept while usable (its object), Firelink's two trees as tests; the comment back; a
`native_flame_source_on` row; a light DS3 shadows not moved. The runner's check of that row is left until the running series ends.
Eighth (`5131766b6..e89d8c6a4`, the rule run again over the trees): no High; M1 the persistence can lock a bonfire light onto its
embers' box (an object of 0.30 to 0.79 m, non-empty at both calls at four bonfires of five, at Firelink's call 1200 0.20 m from the
light against the fire's 0.29) when no box was kept before (the first update, an erase, the map's clear at 4096), and no test starts
from an empty keep; L1 the comments sort single measurements, not objects (one object 1.41 m at call 600, 1.63 m at 1200); L2 the
row counts as moved the lights DS3 shadows; L3 a shadowed light whose words are refused is neither shadowed nor moved; L4 the
`native_flame_source_on` row written without its hook's outcome. Fixed in the next commit: no memory; a usable box whose centre lies
inside a usable box 1.5 times larger is left out (OBSERVED by `nest_rule.py` over the ten bonfire trees: a fire box each time, 1.03 to
1.28 m at 0.18 to 0.30 m, Firelink's the same object at both calls; on the 162 candle and torch rows the same box as the nearest);
the comments by measurement; the row's `found`; the move decided after RtShadowedOf; `hooked` in the row. Ninth
(`e89d8c6a4..bb9e381be`, the rule reproduced over the trees): no High; M1 the ratio 1.5 sits on the embers' ratios (1.38 to 1.50 at
Lothric, the Cathedral and Irithyll: two of nine ember boxes kept, the picks right only because those embers stood farther than the
fire), its comment contradicting it; L1 point boxes at one place all left out; L2 measured numbers still wrong in the comments (the
fire boxes 1.03 to 1.33 m, the glow from 1.63 m at 0.24 m); L3 the tests simplified, no equal, chain, point or edge case; L4 the
row's comment; L5 one fire box or the other from one update to the next (1 to 10 cm, recorded); L6 two Irithyll candle lights outside
every candle box. Fixed in the next commit: the ratio 1.25 (one fire box within the other at most 1.07, the embers at least 1.38;
`nest_rule.py 1.25` gives the same picks), a larger box required, the comments, the tests (the 1.25 edge exact in float, Lothric's
embers, equal, point and chained boxes), the row's comment; L5 and L6 written in flame_source.h. Tenth (`bb9e381be..dc241a76c`): no
High, no Medium; L1 the embers test told 1.25 from 1.5 only by float rounding (1.11 / 0.74 = 1.5) and its two fire boxes tied; L2
the ratio's comment leaves out the tightest pair that must not nest: Firelink's fire boxes inside its 1.34 to 1.48 m boxes, up to
1.17 times (call 1200: 1.479 over 1.267), so two fire boxes of 1.18 m or less beside a 1.48 m box would be left out; L3 three
measured numbers (candles from 0.19 m, the fire's radius 12 to 16 cm, counts 6 and 12 at Firelink only); L4 `found` includes the
lights a family cut removes. All four answered in comments and tests (no code change; the runs of `build-t5b` at `dc241a76c` stand).

**The first sheets of the source, and the fixture** (`i144-t5b-<place>-nat` and `-nat-src`, 18:40 to 19:06, `build-t5b` at
`dc241a76c`, both sides `rt-local-all`, clean, restored; OBSERVED by `tranche-4/flame/luma_pairs.py` and the sheets
`planche-flamesrc-i144-t5b-<place>.png`): the frame's mean displayed luma moves by −3.1 to +2.5 %, the pixels changed by more than 8
(of 255) are 3.7 to 4.2 % at Lothric and the Archives, 1.8 % at Firelink, 0.4 to 0.7 % at the Cathedral, against 1.0, 1.4, 0.5 and
0.4 % between two default runs (Irithyll 15.6 to 16.0 % against 15.7 %: its noise). The candles and bonfires change little (their
lights stood 0.1 to 0.2 m from their flames). At the Archives the gargoyle's lantern (`zoom-t5b-archives-lantern.png`): the light
moved into the lantern, its cage throws large shadows on the wall and the statue's body goes dark (INFERRED: the cage's panes stop
the rays as metal). Put to Thomas 19:08 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6KqGavthH8YKhwWMM3hbxXY`): 1 (recommended) the rays cross the
fixture inside the flame's box, 2 as it is, 3 the torches not moved. Option 1 coded in `4dfb8cb04` (the stop half the flame box's
largest side, the radius kept as the sphere) for a sheet. Its step review (eleventh, `3a0c3e9b7..4dfb8cb04`): no High; M1 the stop is
a sphere of half the largest side in every direction, hiding every caster inside it (a bonfire's 0.52 to 0.67 m: a player at the fire
casting no shadow of it; light through a thin wall within 0.4 m of a flame), no measure of the cage's distance from its flame; L1 two
comments saying the record carries the radius only; L2 test gaps (the bonfire's stop, out untouched for the stop, an elongated box);
L3 the stop's floor binds only at the radius's minimum (the Lows answered in `b5ade00d1`). OBSERVED on `i144-t5d` (`build-t5d`,
19:16 to 19:43, clean, restored) and `i144-t5e` (`build-t5e` at `e499d7c7f`, the stop a quarter of the side, part `flamestop`, 19:52
to 20:05, clean, restored), `zoom-archives-lantern-4way.png` (default, the radius alone, a quarter, half): with half (0.41 m) the
gargoyle is lit by its lantern and its shadow falls whole on the wall; with a quarter (0.2 m) the cage's shadows stay on the wall above
and the wall under the statue is dark. Twelfth step review (`4dfb8cb04..e499d7c7f`): no High; M1 the quarter does not reach a torch's
fixture (the light stood 0.4 m from the flame's point, on its sconce), no fixture's distance measured, the suggestion: the stop at
least the distance back to the game's point plus a housing; L1 two « out untouched » paths untested; L2 some cases without the stop;
L3 a stale « not the radius ». Answered in the next commit: the stop is the distance back to the game's point plus 0.1 m (RtLightStop's
housing for the other lights), the tests, the comment (`d2b1daf9f`). OBSERVED on `i144-t5f` (`build-t5f` at `d2b1daf9f`, part
`flamestop`, 20:13 to 20:26, five runs clean, restored; `zoom-archives-lantern-t5f-4way.png`: default, the radius alone, half the
side, this rule): the gargoyle lit by its lantern and its shadow whole on the wall as with half the side (1.0 % of the lantern's zone
changed by more than 8 against `i144-t5d`'s half, 17.9 % against the quarter, 33.2 % against the radius alone; `luma_cross.py` against
`i144-t5d`'s default: the frames −1.3 to +2.6 %, 0.4 to 5.6 % of the pixels changed, Irithyll's within its noise). Thirteenth step
review (`e499d7c7f..d2b1daf9f`): no High; M1 the stop had no upper bound (the flame taken up to 1.5 m off, a stop up to 1.6 m: an
unmeasured family hiding a body or lighting through a wall within that); M2 a torch's stop, 0.5 m, is a ball larger than the half
side the eleventh review refused, its cost unwritten; L1 the measured stops misquoted (a candle to 0.24 m and 0.36 m at Irithyll's
two lights outside their boxes, a bonfire to 0.40 m); L2 the radius floor untested, a test's message wrong; L3 the stop measured from
a sphere sample on the PT and Ray Reconstruction frames, so the ball's far side could leave the game's point outside it, and the
fixture claim too general. Answered in `0098d3027`: a flame box taken at most 0.5 m from the light (the farthest measured 0.415 m,
none between 0.5 and 1.5 m; farther, the game's point kept), the ray ending where it enters the ball about the flame's point
(RtLightSeen), the ball's cost written (a capsule from the flame to the game's point would not hold the lantern's cage), the numbers,
two tests. Fourteenth (`d2b1daf9f..0098d3027`): no High, no Medium; three Lows on comments (pt's comment, the reach-5 lights' stops of
0.11 to 0.12 m, the stop's floor and the fixture claim as the intent observed at one lantern), answered in `810ed948e`. OBSERVED on `i144-t5g` (`build-t5g` at `0098d3027`'s code, part `flamestop`, 20:57 to 21:12, five runs clean, restored): `zoom-archives-lantern-t5g-3way.png` (default, the radius alone, this rule) as `i144-t5f`; `luma_cross.py i144-t5d i144-t5g`: the frames −1.3 to +2.7 %, 0.3 to 5.4 % of the pixels changed (Irithyll's within its noise); the sheets `planche-flamesrc-i144-t5g-<place>.png` (`sheets_cross.py i144-t5d i144-t5g`). Put to Thomas 21:17 (`cmsg_01WS3kM3ZoUH1zM6HanT1et61GGm6fTuA4znyKJXsGZxzJ`, in place of 19:08's three options; both sides with `rt-local-all`, 4b's way Thomas set at 15:31): 1 (recommended) the flames at their place and size by default with this rule; 2 the game's point kept.

### D-0318 made the default (Thomas, 2026-11-28 22:32: « Je suis tes recommandations »)

Commit `f7febf632` (the decision in `decisions/LOG.md`): with the rays, play sessions included, (a) rt-local-cast's rule with every
classed surface occluding the local lights, luminaires apart (`rt-local-all.flag`'s code, the flag no longer read;
`no-rt-local-all.flag` a bounded run's way back, the diagnostics still bounded-run test tools); (b) the effect lights at their drawn
flames with their size (07's FlameSourceOn; `no-rt-flame-source.flag`); (c) the traced sun's foliage pass at 0.8 a card
(`RtSunConstants::probe` 40; `no-rt-sun-foliage.flag`, `rt-sun-foliage-half.flag`), the facing witness taken first again. The grass's
choice came a minute after Thomas's answer: its option 1 is the pilot's reading, said to him (22:34). No fill cut (the free lights'
option 1). Build `build-t5l` complete (194 PASS).

Its step review (`d9e9ad1e2..f7febf632`): no High; M1 the facing witness's 0.5 the half pass's one card (byte 128): refused at
startup with the half pass (`d944434c0`; the 0.8 pass's shares 204, 163, 131, 104 never 128); M2 the ways back and the diagnostics
dropped silently in a play session: a `native_test_flag` row for each file present; L1 stale comments rewritten; L2 the retired flag
names refused by Run-StartupTrace.ps1 (Run-I144Step10.ps1's older parts stop at their first run, said in its header); L3 the way
back's row `test_off`, not `refused`; L4 the luminaire rows' lock skipped once 48 are named; the flame source's lock per light
left (uncontended, a few hundred a collect; a copy of the 4096-entry map a collect would cost more); L5 left: without rays the game
closes (NativeRtFatal), so the flame source's row there claims nothing visible. Build `build-t5m` complete (exit 0).

The fixes' step review (`6be385a6e..d944434c0`): no High; M1 `luminaire_full` missing from the thread-affinity list: added; L1
comments still naming the cast a flag's: rewritten; L2 Run-I144Step10.ps1's checks threw on a default run: they read the default,
whole tokens; L3 (older) `rt-shadow-witness.flag` honoured in a play session: a bounded run's alone now, rowed otherwise
(`a3145dbbc`, `build-t5n` exit 0). Their review (`d944434c0..a3145dbbc`): no High; M1 the series' `allcastsplit` and the Torch's
`nat-cast` ran the default: they carry `no-rt-local-all` now; L1 one stale allow-list text, L2 three rt_scene.h comments, L3 the
tokens split on `;` too, L4 the way back's check native only: fixed; L5 the other checks' substring matches left (right today: the
longer names handled first); L6 (older, outside D-0318) `rt-spec-horizon.flag`, `rt-view.flag`, `rt-ao.flag` and `no-rt-ao.flag`
act in a play session, each with its own row: left for E or a later tranche, not this step's rule. Build `build-t5o` (`52791fd6a`, exit 0, 194 PASS).

### Reviews at the merge (tranche 4's « Next » 4b and 7)

**The final review** (`main...52791fd6a`, Opus xhigh): H1 the default (a) puts out light pools the original lit (the Cathedral's
stairs, Firelink's candle shelves, the Archives' alcove: free lights behind the new casters; the flames' correction moves the
effect lights only, 4 at the Cathedral against 119 free ones), and no summary said so: said in the summary, LOG, STATE and « Next »
8; the composed default was never run nor shown: series `i144-t5o` (below) and its sheet to Thomas before the merge. M1 the 0.8 and
its game-wide reach the pilot's reading, the main view's mask alone (the reflections' and the GI's hits binary): said in IN-FORCE,
STATE, LOG, « Next » 9. M2 the 0.8 pass's cost unmeasured, duplicate any-hit reports: `d0318measure` measures it; the duplicates in
the LOG; no GPU test of probe 40 (left: the runs' masks are its witness). M3 the moving and held flames unrun: the Torch in
`i144-t5o`. M4 tranche 4 not finished: STATE and ROADMAP say 4b and 7, the windows and the emissive triangles back in « Next » 8.
M5 the rejected test tools kept on the default path (per-ray branches on constants, a 1.2 KB host copy): left, measured with the
default by `d0318measure`; « Next » 9. M6 the four-light limit without RR: in the LOG and the comments (`ce7e0850a` and its follow-up).
Lows: L1 the flame witness and L2 the way back rowed, L3 stale flame entries dropped first at the bound, L5 the light bits
cross-checked by the build (`ce7e0850a`, `build-t5p` exit 0, 194 PASS); L6, L7 in the LOG; L8 the stale sentences rewritten, D-0307's
clauses back; L9 `i144-t5o`; L10 the integrity review below; L11 in `d0318measure`; L12 left. Its step review (`e22669fd7..ce7e0850a`):
no High, no Medium; L1 the four-light comment's frames, L3 the bound's comment, L4 the other light bits cross-checked, L5 `"on":true`
on the flame source's rows: fixed; L2 `rt-spec-horizon.flag` and `rt-local-cast.flag` honoured in play (older): left, E's.

**The integrity review** (`main...41328cfe2`): no High; M1 the composed default unrun when the RESULT described it, and the Torch
sentence ahead of its run: corrected above, `i144-t5o` read below before any claim; M2 the runner checks only the local lights' half
in the d0318 parts: the flame source's and the foliage's rows read from the journals by hand for `i144-t5o` (below; the runner not
edited during its series), the runner's checks for the next series; M3 `i144-t5o` runs on `build-t5o`, without `ce7e0850a` (journal
rows, the flame map's bound, a build check: no change to a frame below the bound); L1 the +3.0 ms a lower bound at the 60 Hz cap, (a)
alone: in the LOG; L2 the Torch's cell −0.26: corrected; L3 D-0307's « for removal, none before »: back; L4 the flame rule's
thresholds fitted at five places: in the LOG.

**The composed default's series** (`i144-t5o`, 23:40 to 00:24, `build-t5o` at `52791fd6a`, the ASUS, 16 runs clean, restored;
`runs-t5o-d0318.log`, `runs-t5o-d0318measure.log`). The default runs' startup rows: `native_flame_source_on` hooked, `native_rt_local_all`
on, `native_rt_sun_probe` foliage 0.8 (the Cathedral 2 flames placed of 131 points, Firelink 97 of 153, 0 stale); the earlier
default's (the three ways back): `test_off`, foliage false, no hook (OBSERVED, read by hand: integrity M2). The hold stills' mean
displayed luma (`tranche-4/d0318/d0318_sheets.py`, the earlier default then D-0318's): the Cathedral 17.2 to 16.0 (−5.4 to −7.5 %:
the lit stairs top left go black), Firelink −4.3 to −4.7 % (the candle shelves), the Archives −11.0 to −11.3 % (the right alcove;
the gargoyle lit by its lantern), Lothric −7.2 %, the Road of Sacrifices +1.9 to +2.6 % (the rocks under the canopy: the foliage
pass), the held Torch −3.9 to −4.9 % (`planche-d0318-i144-t5o-<place>.png`, `planche-d0318-i144-t5o-resume.png`). The cost
(`d0318/gpu-i144-t5o.tsv`, medians of `native_rt_gpu`, 1920x1080, TAA, ms; `baseline.json` measure true, debug layer off): Lothric
the frame 16.60 to 18.85 (the earlier at the 60 Hz cap: a lower bound), rt_sun 0.33 to 0.42, rt_lights 0.56 to 1.16, rt_reflect
10.65 to 12.07; the Road 24.09 to 28.82 (6 and 4 rows only), rt_sun 0.70 to 1.55 (the foliage pass), rt_reflect 18.78 to 22.38.
Put to Thomas 2026-11-29 00:26 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6KtdbciRLj5QogkoKC3t8ft`): 1 (recommended) the real sources cast
through every surface, the free lights keep the original's casters until their zone's sources replace them (a small code, a sheet);
2 merge as it is; 3 merge without (a). The merge waits for his answer.

**Option 1 behind a test tool** (`116599a99`, `ed6833cce`; `build-t5q`, `build-t5r`): `rt-local-added-emitters.flag` without a near
flag gives the split (`kRtLightsAddedSplit`, `kRtReflectAddedSplit`): the surfaces the local lights' rule adds carry RtMaskLocalAdded,
met over the whole segment by the visible emitters' lights (Source, AtEmitter, Effect), never by a `kRtLightNoAdded` one (Free, Fill,
Window, None, Unplaced: the engine's casters alone), in RtLightSeen (`shade`, `pt`) and HitLight; a bounded run alone, refused with
-unshadowed, rt-local-facing or a refused near flag; the runner's parts `split` and `splitmeasure`. Its step review
(`fe370ecd0..116599a99`): no High; M1 the emitters' rays traced twice over one segment: one query with both masks (`ed6833cce`); L1
comments that named the near flags alone: fixed; L2 the runner could not tell a split whose families failed (every light NoAdded):
the split parts require a Source, AtEmitter or Effect light on a `native_light_families` row (`8cfc90c5b`); L3 on the frame
`kShareLocalCastOff` flips, the instances keep RtMaskLocalAdded until the next walk (one walk's lag, inherited from the near flags): left,
a live A/B of that share bit alone shows it. The captures `i144-t5q` run on `build-t5q` (two queries, the same any-hit answer), the
cost on `build-t5r`.

**The split's series** (`i144-t5q`, 00:45 to 01:08, the ASUS, 8 runs clean, restored; `runs-t5q-split.log`,
`runs-t5q-splitmeasure.log`): every split run's startup row `"split":true`, the emitters' families placed (the CHECK's « largest count » took the rows' arrays whole, a strength among them: the Cathedral's 32 is one; the check's test above 0 holds).
Mean displayed luma (YAVG, hold stills 1 to 3, against `i144-t5o`'s earlier default; D-0318's default, then the split): the Cathedral
−5.4 to −7.5 %, then −1.2 to −1.8 % (the lit stairs back: free lights behind the trees, the engine's casters alone); the Archives −11.0
to −11.3 %, then −4.3 to −4.7 % (the right alcove partly back, the gargoyle's lantern kept); Lothric −7.2 to −7.3 %, then −3.7 %; Firelink
−4.3 to −4.7 % both (Firelink's lights: effect 102, free 59, no Source: the shelves' darkening not the free lights' pools, its cause not established); the Road +1.9 to +2.6 % both (the foliage pass); the
held Torch −3.9 to −4.9 %, then −4.7 to −5.5 % (cross-run spread; the torch casts in both) (`d0318/planche-split-i144-t5q-<place>.png`,
`planche-split-i144-t5q-resume.png`). The cost (`d0318/gpu-i144-t5q.tsv`, `build-t5r`, medians, ms, measure true, debug layer off):
Lothric frame 18.25 (earlier 16.60 at the 60 Hz cap, D-0318 18.85), rt_lights 0.79 (0.56, 1.16), rt_reflect 11.84 (10.65, 12.07); the
Road 28.52 (24.09, 28.82; 7 rows), rt_sun 1.55, rt_reflect 22.11. Put to Thomas with the sheet (01:13); his answer (2026-11-29 06:06,
`cmsg_01WS3kM3ZoUH1zM6HanT1et6DSE3e2u7LEY438XYyRdT47`): « Option 1, m'attend pas ». The split made D-0318's default (`920e4f79a`):
on with the rule, play sessions included, `no-rt-local-split.flag` a bounded run's way back, the near flags, -unshadowed and
rt-local-facing replacing it; `rt-local-added-emitters.flag` a diagnostic with a near flag only (D-0318 completed in LOG and IN-FORCE).
Its step review (`19f2edd3d..920e4f79a`): no High, no Medium; L1 the emitters' refusal row gave one reason for every case: its
near flag refused, or no near flag (`c4849044b`); L2 no row for no-rt-local-split without the rule: rowed; L3 comments that still
called the rule the emitters' flag's, and a clause of kRtLightNoAdded's (« the original shadowed none of these lights ») the code does
not support (a shadowed free light takes it too): rewritten; L4 the runner's split parts were the default twice: an A/B with
no-rt-local-split, the near checks on whole tokens; L5 the families classified on every collect in play took the bank-light lock a light
a frame until 160 ids: the bank rows on the families rows' frames (and under a cut) alone. `build-t5t` on `c4849044b`; the fixes
reviewed within the final review.

The merged code's runs (`i144-t5t-cathedral-nat-split` and `-nat-nosplit`, `build-t5t` at `c4849044b`, the Cathedral, clean,
restored; OBSERVED in their journals): `native_rt_local_split` on:true by default and `test_off` with the flag, the flame source on
and hooked, the foliage 0.8, no debug error; the stills' mean luma within 0.5 % of `i144-t5q`'s split and, without the split,
D-0318's level (16.0 to 16.3).

**The final review of the split's merge** (`main...c485a9247`, Opus xhigh): H1 the runner checked neither the flame source nor the
foliage pass, default or way back: checked on every Native run (`b459fd0e2`). M1 no rerun of the I-0113 gap 2 witness although
D-0318 changes the chair's scene: `Invoke-ValidatedWitness.ps1 -Key 'I-0113 gap 2'` on `build-t5u` (`b459fd0e2`'s code; 06:55
to 06:57, the ASUS, clean, restored; `i144-t5u-gap2`, the split on, the flame source hooked, the foliage 0.8): chair_yavg 40.9 (the
mark 39.1, band 30 to 50): PASS.
  VALIDATED-RERUN(I-0113 gap 2): `i144-t5u-gap2`, `build-t5u` (`b459fd0e2`), chair_yavg 40.9 against the mark's 39.1 (band 30 to 50), 2026-11-29 06:57 (`witness-t5u-gap2.log`).
M2 the records gave Firelink's darkening a cause (the candle
shelves' Source lights) the families rows contradict (effect 102, free 59, no Source): rewritten, its cause not established. M3 the
frame rate unrecorded: the displayed frames (the `game_frame_times` rows of the `i144-t5o-gpu-*` and `i144-t5q-gpu-*` journals:
Lothric 16.67 to 19.17 ms on the mean, 18.92 with the split, 30/60 judder under V-sync; the Road's median 16.88 to 33.24 ms, 33.22
with the split, its mean 24.2 to 28.9, 28.6; 1920x1080, no DLSS super-resolution, Ray Reconstruction on, V-sync) in the LOG and « Next » 9,
told to Thomas, who sends it to the rays' optimisation later (2026-11-29). M4 the rejected test tools on the default path, with no
owner: the next workstream 12 thread's first step (« Next » 9). Lows: L1 the flame source row uncapped in play: capped to eight
periodic rows; L2 the change rows' cost in play: on the families rows' schedule; L3 the families check's « largest count » took a
strength: the counts alone; L11 comments that named 0x40 as the diagnostic's: name the split (`b459fd0e2`); L4 `gpu_split.py`'s
comment: aligned (evidence, ≤0.01 ms); L6 the 0.8 and its reach the pilot's reading: said in LOG and « Next » 9; L7 the merged code's
runs unrecorded: above; L5 the play-path flags outside the test-flag rule (rt-local-cast, rt-spec-horizon, the facing refusal
rows: older, E's), L8 the build's cross-check without the reflection mode bits, the mask defines and the probe bits (they agree by
hand), L9 the four-light limit absent from IN-FORCE's line (40958 of 40960 bytes; in the LOG and the RESULT), L10 the dead runner
parts (their header says they stop before launch): left, for the next thread's removal of the rejected tools.
Its step review (`c485a9247..b459fd0e2`): no High; M1 the foliage check refused a valid run with the caster witness or the
foliage split (their rows write false/null or « right half »): the expected row built from the same flags as the native bits; L1 the
header's list of the parts making the ways back: corrected (no part makes rt-sun-foliage-half); L2 the change rows in play on the
families' schedule, an address reused between two calls a false change row (diagnostic): said in the comment; L3 stale comments
(the change rows' gate, 0x40 with the near flags): rewritten; L4 no sun probe row read as « no rays » first (`8f3f374fa`, comments and the runner only; `build-t5v` exit 0, 195 PASS).
Its step review (`b459fd0e2..8f3f374fa`): no High; M1 the header missed held's torch nat-cast run and allcastsplit, which carry
no-rt-local-all as rt-local-cast's base: named; L1 the no-rays stop came after the local rule's check, which a no-rays run fails
first: the sun probe's row checked first on every Native run; L2 its message: « no rays, or the startup did not reach the sun
probe »; L3 the 0x40 comment's near flags (met up to their distance short of the light, a kRtLightNoAdded light's with the
emitters' flag never) and L4 the change rows' gate (`rt_local_added_emitters`, the split or the emitters' flag with a near flag):
rewritten (comments and the runner only; `build-t5w` exit 0, 195 PASS). Its step review (`1025a9c03..0f55f6652`): no High, no
Medium; L1 the rays' check after the fill, ambient and sky witnesses' checks (rows written with the rays): moved before every row
check; L2 the classification's comment named the split alone: `rt_local_added_emitters`; L3 `build-t5w` named before its end: its
outcome given (the last two comments and the runner only; `build-t5x` on `9a360aed0`, exit 0, 195 PASS). Its step review
(`8d29272ae..9a360aed0`): no High, no Medium; L1 `build-t5x` named before its end: its outcome given here.

**The merge**: `24eff0795` (2026-11-29 07:18, `main` at `60b545100` before); the launcher rebuilt in the main checkout (exit 0,
195 PASS); the start check `start-24eff0795` passed (07:35, restored); `Clear-DiskCache.ps1 -Apply`: 8.2 GB freed, 367 GB free on C:.

**The integrity review** (`main...8f3f374fa`): no High; M1 the I-0113 gap 2 rerun claimed without its result: recorded above
(`1025a9c03`); L1 `build-t5v` named before it ended: its exit and count given; L2 the LOG's +3.0 ms where its source gives 16.68
to 19.47 (+2.8): corrected; L3 the LOG's 18.25 against 18.85 read as an A/B: said across builds and series, the merged default's
cost unmeasured; L4 the displayed frames without their source nor the Road's means: given above (its recomputation: Lothric's
composed default 19.17, not 19.0); L5 the thread-affinity exemption `07_scene_lighting.inc|FlameWitnessRows|rows`
(`scripts/thread-affinity-allow.json`, `acc4eb918`, the same commit widening the checker to FlameHostUpdateObserved and
FlameWitnessRows): recorded here (its rows' budget an atomic taken by fetch_sub; the hook writes the flame hosts under their lock).

### Next (for the thread that follows)

1. **D-0316's sources** (Thomas, 2026-11-27 23:00 and 2026-11-28 00:09): the default made (above); Thomas's reading of the sheets of 02:08; then the light sources zone by zone, where the sun may move from its drawn place, the drawn disc and the shafts following it (« après la position du soleil peut changer »); the default's +4.2 ms at the Peak (the reflections' sun shadow rays) to the rays' pilot's optimisation.
2. **The Peak's veil**: closed, Thomas kept the traced ambient (2026-11-28 04:52, above); nothing left to do.
3. The cutscenes' fills at tranche 6: the shadow floor of Archdragon Peak's cutscenes (0.137, `native_rt_shadow_colour`) is to be read there, and the witness of `64bc0759c` brought back.
4. **Request 3's shadows**: why the torch casts no visible shadow of the body at the PT level is read (step 6: the light ray ends up to 1 m before the light, a source size for tranche 4); a held source casts at the RT level since D-0318 (every local light); the Torch held on the composed default: series `i144-t5o` (« Reviews at the merge » below); a run in motion still to take.
4b. **Every local light casts**: made the default by D-0318 (above, « D-0318 made the default »), with the flames placed and sized; the 1 m rule, the emitters' rule and the diagnostics stay test tools.
5. Carried: the light of radius 5 near the camera at the dungeon's bonfire, not named; `rt_reflect`'s 11.3 ms of GPU at 1920x1080 without DLSS (1.6 ms under DLSS Quality), for workstream 15's survey.
6. **The probes' origin**: a probe whose box reaches under the floor loses the floor's bounce on its downward rays (15 to 17 % of the rays at Firelink's bonfire, 17 to 22 % at Smouldering Lake; INFERRED mechanism): the rays' pilot's (ROADMAP workstream 7 step 4, from I-0147 « Next »), told 2026-11-27.
7. **The objects without a lightmap**: the High Wall's grass read (« Next » 7 above: its own cards; D-0318's 0.8 a card); seen toward the sun it stays dark, its blades' back faces getting no sun (GB1.y translucency 0 in the game's grass): the grass's translucency to ROADMAP 13b (« Tranche 4's rest » below); the Peak's cairns not read yet.
8. **The fills by zone**: Lothric read (« The Lothric pilot » below, 2026-11-29): no lever that exists gives back its free lights, the windows bring nothing there, the method for the other zones drawn; the free lights stay the default (Thomas's standing instruction of 2026-11-29 08:27, his sheets l1a and l2a to judge). The pools: the unplaced rule gives back the bonfires' rings, behind its test flag until Thomas's choice on the sheets and a walking run (« Tranche 4's rest » below); the walking run (« The unplaced rule's walking run » below): a torch-lit wall pulses under it and, just above, under the default (« Next » 13); Thomas: the flag until it is found; the emissive triangles: not built, their emission already in the GI's hits; the I-0145 pillar a source to give it. Left: the Archives' upper alcove (placed flames, 0.11 to 0.17 of a stop, hidden by the added casters); the visible windows where a zone's witness shows sky behind them (tranche 4's, CONTRACT); the volumetric fog, tranche 5, with a Fable 5.2 subagent (D-0315).
9. **D-0318's limits** (the final reviews): the reflections' and the GI's sun hits keep the binary test through the alpha-tested cards (the 0.8 in the main view's mask alone, its reach to every alpha-tested slice, fences, grilles and hair included, the pilot's reading); four lights traced a pixel without Ray Reconstruction; the displayed frames (the merge's final review M3: Lothric 16.7 to 19.2 ms a frame on the mean, 18.9 with the split, the Road's median 16.9 to 33.2 ms under V-sync, its mean 24.2 to 28.9; « Reviews at the merge ») to the rays' optimisation (workstream 15); the rejected test tools removed by the Lothric pilot (« Next » 9, below).
10. **The glare gate's open gap** (the Lothric pilot, 2026-11-29): shape 3 without shafts (the t8e composite, its 2x draw, the afterimage at frames 240 and 900) is no longer compared with the original, its captures removed by the rotation; a re-capture is Thomas's (« pas grave », 08:11). Closed 2026-11-29 on his condition « si le code est intact »: `build-t5x` (`c9107a3be`, 195 lines with PASS) was the last build to run the eight t8e checks (four modes, frames 240 and 900), and from it to `main` (`527536357`) no line of the glare stage changed (`git diff c9107a3be 527536357` on `glare_stage.*`, `post_glare*`, `shaders/post_glare.hlsl`, `glare_capture.h`, `13b_prepare_model_frame.inc`, `scene_pass_frame.cpp`: nothing; two comments in `glare_stage_test.cpp` and `post_draws_test.cpp`). A later change to the stage is no longer checked on shape 3 without shafts: the gate's comment says so.
11. **The flame entries all stale at once** (tranche 4's rest, the step review): `i144-p1-archives-nat`'s flame source row at call 3000 read 171 stale of 171 (its hosts not walked for two calls); for those collects every effect light goes back to the game's point (and, under the unplaced rule, to the original's casters). Seen once among the flame source rows of `i144-p1`, `i144-p2` and the chair's witness (24 native runs); why the walk stopped is not read (the effects' update during the stills' hold is a lead, not checked). For the next thread of workstream 12 if a flicker of the flames shows in play.
12. **The fog** (tranche 5, « Tranche 5 » below): Thomas's four choices on the sheets (the law, the albedo's clamp, g, the horizon seam; the pilot's recommendation applied inside the flag first, [PLAN-5B](tranche-5/PLAN-5B.md) 5b.0, the default his), then 5b ([PLAN-5B](tranche-5/PLAN-5B.md)) (the local lights in the volume), 5c (the forward rows, the domes, the water, the effects), 5d (the screen shafts retired where the volume draws them); the GPU test of `fog_apply` (`FogPass`: built, « Tranche 6's rest: `FogPass` »); the clean cost measure taken (« The traced fog's cost » below); 5c.3 built as two test tools, not made the default (« Tranche 5c.3 » below); the optimisation, deferred.
13. **The torch-lit pulse** (« The unplaced rule's walking run » below): at the Irithyll Dungeon, standing with the held Torch, a wall pulses frame to frame under the default (std 2.1 to 2.7, over a hundred changes of one step in 11 s), the original smooth at another view; under the unplaced rule the pulse moves onto the lower block. Which light and why, then the rule's default proposed again (Thomas, 2026-11-29 20:07: « Oui option 1 »).

## The Lothric pilot (« Next » 9, then 8; 2026-11-29, a fresh thread, branch `claude/relaxed-cohen-598747`)

### « Next » 9: the rejected test tools removed (`d6e2d087d`, `7817d4d21`)

Removed from the code and the default path: the 1 m rule (`rt-local-added-near`, `-near-far`), the facing rule (`rt-local-facing`, `-flip`,
the record cull bits, the slice's `cull` and SameSlice's compare), `rt-local-all-unshadowed`, the letters (`rt-local-all-maps`, `-objects`),
the `native_rt_local_added_box` rows, and `rt-local-added-emitters` as a flag (the split keeps `rt_local_added_emitters` and `kRtLightNoAdded`).
`RtLightSeen` and `HitLight` keep two cases: the split (one query, the added surfaces for a visible emitter's light alone) and without it
(`no-rt-local-split`: no instance carries RtMaskLocalAdded). A retired file beside the module is journalled (`native_test_flag`, `"refused":"retired"`),
never acted on; Run-StartupTrace refuses the eight names; the runner's dead parts (allcast, allcastmeasure, facing, diag, near, emit,
emitmeasure, flamesrc, flamestop, cutfills, grassfoliage, grassstrong) removed. The editing was a Sonnet worker's, read by the pilot.
**The glare gate** (D-0268, stated in Build-GameBootstrap.ps1): Clear-DiskCache's rotation of 2026-11-29 07:39 (at D-0318's merge) removed
the 548 raw files (516 `reference-draw-*.raw`) of `i138-t8e-oracle-240` and `-900` (the 7-day raw rule, no keep.txt), so every build stopped at « no state or
draws »; the two captures and their replays leave the gate (`build-l1b`: 186 PASS, t5x's 194 less exactly those eight replays; the glare
words at 8 zones, not 10; T14, the glare stage, 10 zones and 272 surfaces, not 12 and 350). Shape 3 with its shafts stays compared (`i138-t8i-oracle-shafts-1250`), shape 3 **without** shafts no longer
(its composite, its 2x draw, the afterimage at frames 240 and 900: an open gap, the step review's M1). keep.txt files now hold the gate's
four folders (the t8i ones' raw draws, of 2026-11-22, kept by them: 310 each). Thomas, 2026-11-29 08:11: « Bon c'est pas grave
honnêtement si le code est intact » (`cmsg_01WS3kM3ZoUH1zM6HanT1et6TsZxyEq7QRmwLoD13VKkP5`): no re-capture.
Step review (`f5e3c2bba..d6e2d087d`): no High; M1 above (the comment and this record; the dead loops and the empty list removed, L3); M2 the
lothric1 PT runs' check took the `level` row alone: RR read by hand on both PT runs below (`native_rr` on, ready; two `native_dlss_frames`
rows each), the runner's check added in `9a4f5306e` (then the frames themselves, the final review's M1, below); L1 RtMaskLocalAdded's comments without the split corrected; L2 (`RtOccludedCull`'s `cull` always 0,
the non-split mask's added bit inert) left: harmless, equivalent; L4, L5, L6 (the runner and Run-StartupTrace's cleanup list) answered
in `9a4f5306e`, after the series.

### « Next » 8, first series: what the existing levers give back at Lothric (`i144-l1a`, 08:03 to 08:26, `build-l1b`, the ASUS)

`Run-I144Step10.ps1 -Part lothric1`, 9 runs clean and restored by hash (`runs-l1a-lothric1.log`): Lothric Castle's bonfire hall, the back view,
the hold stills; each lever's row present (`native_rt_level`: level, local_scale, emissive_bits, checked by the runner; `native_rt_sky_diffuse` scale 4 and
`native_light_family_cut` « free » read by hand; the exposure's strength not journalled).
Mean displayed luma (YAVG, `lothric/l1_sheets.py`, sheets `lothric/planche-lothric1-i144-l1a-hold-<n>.png`; holds 1 to 3 within 0.5 %, the original's within 1.3 %),
against the default, and the automatic exposure's last `log2_factor` (OBSERVED):

| Run | Displayed luma | log2 factor |
|---|---|---|
| default | 0 | 0 (the frame above the target) |
| free lights cut | −61.5 % | 1.40 (half strength) |
| cut, exposure full | −38.8 % | 2.80 |
| cut, full, sky ×4 | −38.4 % | 2.80 |
| cut, full, emission ×16 | −38.6 % | 2.80 |
| cut, full, local lights ×2 | −36.4 % | 1.86 |
| cut, full, PT level (DLSS Quality, RR on) | −39.8 % | 2.40 |
| PT level by default | +6.7 % | 0 |
| the original | +6.5 % | (none) |

Reading (the pilot's): with the exposure at full strength every cut frame ends at the target (0.12): the means hide the levers, the factor
shows them. **The sky (×4) and the emission (×16) bring nothing to this hall** (the factor unchanged to 0.01 stop): no sky reaches it
through the rays, and its glowing surfaces are too small; the PT's bounces bring 0.4 stop; doubling what is left of its local lights (four
torches and the bonfire at DS3's short ranges, two candelabra sources, the windows' and fills' banks) 0.9 stop. The hall's light in the original is its
free lights (237: names of places, « the bonfire room large », « the whole room », the cool « exit dark blue » ones; its table candelabras
carry no light of their own and are drawn unlit). On the sheet the original's cool light over the far walls and the character comes from
those free lights (the hall has no opening on the sky: below). So no lever that exists
replaces them; the windows and the sources' reach are the second series' (below). Lothric has no moon in its sky (a sunset): « the moon if it applies » does not apply here (INFERRED from the drawn sky).

### « Next » 8, second series: the windows, the physical reach, the bounces (`i144-l2a`, 08:38 to 08:56, `build-l1b`, the ASUS)

**The windows bring nothing to this hall** (OBSERVED earlier, read again): tranche 2's `skyzones` witness at the same save and view
(`i144-t2l-lothric-nat-skyw`) has 0 of its probes' rays composing the sky (every class « surface met ») and no witness colour on the GI
in the picture; the 43 lights named windows change nothing when cut (tranche 3, `i144-t3r`). The hall's tall arches are closed bays; its
only openings are the far doorway and the sunlit gallery at the right, which the rays already meet. So the visible windows as emitters
and glass the sky's rays cross have nothing to give here: not built.
**The real sources' reach and strength** (`Run-I144Step10.ps1 -Part lothric2`, commit `5098eec3d`; 7 runs clean and restored by hash,
`runs-l2a-lothric2.log`; each lever's `native_rt_level` row checked by the runner: local_scale, local_physical, level; at the PT level its
Ray Reconstruction frames read by hand, 3600 `rr_frames`, the runner's check of them added after, the final review's M1). All but the default and the original with the free lights cut and the exposure at full strength. Last `log2_factor` (the stops of
exposure the frame takes to reach the target 0.12) and the displayed luma (YAVG, and YLOW/YHIGH, the 10th and 90th percentiles, 0-255) of
hold 2 against the default (OBSERVED; `lothric/l2_exposure.py`, `l2_sheets.py`, sheets `planche-lothric2-i144-l2a-hold-<n>.png` with the
l1a's ×2 beside them; holds 1 to 3 within 1 % but physical 1/50, −43 to −45 %):

| Run | log2 factor | Displayed luma | YLOW / YHIGH |
|---|---|---|---|
| default | 0 (mean 0.238, above the target) | 0 | 15 / 107 |
| cut, full | 2.80 | −38.7 % | 7 / 78 |
| cut, full, physical 1/10 (`rt-local-physical-10`) | 3.00 | −51.2 % | 7 / 42 |
| cut, full, physical 1/50 | 5.25 | −43.3 % | 7 / 53 |
| cut, full, the local lights ×4 | 0.91 | −33.5 % | 9 / 79 |
| cut, full, physical 1/10, PT level | 1.56 | −55.8 % | 6 / 37 |
| (l1a) cut, full, ×2 | 1.86 | −36.4 % | 8 / 77 |
| the original | (none) | +6.6 % | 16 / 114 |

Reading (the pilot's): the meter reads the displayed grey (after the tone curve), so the factors compare runs that both reach the target,
not a run against the default, which stands above the target with no lift (its exposure never darkens there): a lever's gain is the
difference of two factors, and a cut frame's factor is only a lower bound of the light it lacks against the default. The gains on the cut
frame: the local lights left (sources, windows, fills) ×2 0.94 stop, ×4 1.89, the PT level 0.40 at DS3's ranges and 1.44 on the physical
reach (3.00 to 1.56; the PT runs at DLSS Quality with RR, the RT ones without DLSS: each gain holds the upscaler's share too); the sky and
the emission under 0.01. Nothing the hall holds gives the free lights back: with its sources four times stronger the frame still lacks at
least 0.9 stop; at a physical reach (the inverse square windowed at a reach from the brightness, rt_scene.h's examples a torch-like light
8 m and a bonfire-like one 18 m; the intensity 1/10 or 1/50 of DS3's against the sun) it lacks at least 3.0 and 5.3 stops, the light in
pools about the bonfire and the torches, at 1/50 the bonfire a white halo, the character a silhouette, as R11h's sheets showed (D-0263,
Thomas: « moches »); the PT on that reach still leaves 1.6 stops and the far walls dark. The far doorway is white in every cut frame, the
control included. The original's cool light over the far bays and the character comes from free lights named after the room (« the
bonfire room large », « exit dark blue »): the designers' ambient for a closed hall at dusk with no opening on the sky, not a source's light.
**The other bonfires already run** (`cutfree`, `i144-t5g`, before D-0318's split): the cut frame at full strength takes 1.24 stops at the
Cathedral (whose default takes about 0.3 at full, INFERRED from its 0.15 at half), 1.27 at the Archives and at Firelink, 1.64 at Lothric
(2.80 since D-0318: every local light casts, the torches' light shadowed, INFERRED: no run isolates it), where their defaults take none: lower bounds of the free lights' share, every one
near a stop or more.
**The recommendation, applied under Thomas's standing instruction** (2026-11-29 08:27, relayed by the coordinator: « Suivez votre recommandation
pour pas bloquer le chantier comme cette nuit »): **Lothric's free lights stay; no default changes** (D-0318's « no fill cut » holds). They are
the zone's authored ambient where no real source stands, and no lever that exists replaces them without blowing the flames or doubling every
zone's lights (D-0293 keeps DS3's ×1). The way back is nothing to undo; the cut stays a test tool (`rt-no-light-free`, bounded runs). Thomas
judges on the sheets (l1a and l2a, hold 2).

### The method for the other zones (drawn from Lothric; the pilot's)

For each zone's places (its bonfires first, then the views the tour names), from runs that already exist where they do:

1. **What carries the place.** The families' census at the place and each family's cut against the default (`rt-no-light-<family>`); the
   free lights' share is what the rest must give back: at full strength, the cut frame's `log2_factor` less the default's (a lower bound
   where the default stands above the target: the meter reads the displayed grey, its factor clamped at 0).
2. **What could replace it, read before any run**: the sky (the sky witness's share of the probes' rays composing the sky there, `skyzones`;
   0 rules out the sky and the windows), the emissive surfaces (the slices naming an emissive texture in view), the real sources (the
   place's Source, AtEmitter and Effect lights and their DS3 ranges).
3. **The series** (a runner part a zone, as `lothric1` and `lothric2`): the default; the free lights cut; cut with the exposure at full
   strength; on that, each lever step 2 left (the sky ×4, the emission ×16, the local lights ×2 or ×4, the physical reach, the PT level
   with RR on); the original; each lever's startup row checked by the runner.
4. **The reading.** At full strength the exposure brings every cut frame to its target, so the means hide the levers: a lever's gain is the
   difference of the factors of two runs at the target; then the picture (YLOW and YHIGH, the sheet). The levers give the free lights back
   when the cut frame with them takes no more exposure than the default at the same strength, without a blown source on the sheet.
5. **The default.** A cut by zone would be a scene-specific rule (WORKFLOW « Guarding the judge »): the free family goes everywhere at once,
   by one rule, or stays; so the zones are read first and the rule chosen on their sheets with Thomas (D-0307: removal by family is his
   judgement). After Lothric and the four bonfires above, no zone is near: the free lights stay the default.

### Reviews at the merge (the Lothric pilot)

Integrity review (`integrity-reviewer`, `main...649d57f47`): no High, no Medium; its Lows answered in the text (T14's zones and surfaces,
the sky and cut rows read by hand, the PT gains' upscaler share, the local lights ×2/×4 including windows and fills, one PASS count,
two INFERRED marks), the glare gate's open gap carried into « Next » 9 above.
Final review (`final-reviewer`, `main...4e3babf2a`; the build `build-l2c`, complete, of the same code: exit 0, 186 PASS lines as `build-l1b`, 0 FAIL): no High.
M1 the runner's RR check could not fail (`native_rr`'s « on » is true whenever `rt-pt.flag` stands): fixed, the PT runs now need the last
`native_dlss_frames` row's `rr_frames` above 0 and no `native_rr_latched_off` (the l1a and l2a journals read: 3600 on the three PT runs, no row
on the RT runs), and the two records corrected. M2 the « light before the exposure » (the displayed grey over 2 to the factor) is not the scene's
light: fixed, the readings restated as gains between runs at the target and lower bounds against the default, the method's steps 1 and 4
rewritten (the conclusion stands). Lows: STATE's « 1.4 to 1.9 stops short » (1), the number slips (2: sky ×4 2.80, the holds' spread, 516
of the 548 raw files, the t8i draws kept), the Archives' strength mixed (3), the stale « to follow » (4), the torches' borrowed reach (8) and
the halo and doorway claims (9): fixed in the text. L7 the lever check keyed on the part's name: now on the marks too (any part whose marks
hold a lever, rt-emissive-x4 and rt-local-physical-200 added). Left: L5 STATE written for the merge before it (the procedure's order: the
cleanup precedes the merge, the hash added at the checkpoint); L6 the dead `cull` argument, the inert added bit without the split (step
review L2), the « 0 m » comment and `rt_local_added_emitters` now meaning « the split is on »: code comments and names, no behaviour,
for workstream 12's next code step; L10 the history comment naming a retired flag: history.
The runner's fix, step review (`4e3babf2a..649d57f47`, replayed offline on the l1a, l2a and earlier PT journals and on made-up ones): no
High, no Medium; L-a a missing field of the row read as 0, L-b DLSS's own latch (which stops RR) not read: both fixed (the row's four fields
required; `native_dlss_latched_off` stops the chain too).
The merge: `2f6dc3675` (2026-11-29 09:25); the launcher rebuilt (exit 0, 186 PASS lines, 0 FAIL); the start check passed (09:37 to 09:38,
`start-2f6dc3675`, restored); the disk rotation (D-0260): 12 build folders older than 48 h, 3.5 GB, no raw frame.

## Tranche 4's rest (2026-11-29, a fresh thread, branch `claude/hungry-noether-d6108a`)

« Next » 10 closed (above, in « Next »). The final review's L6 answered in the names: `rt_local_added_emitters` is
`rt_local_split_on`, the stale « emitters' flag with a near flag » and « 0 m » comments rewritten; the dead `cull` argument of
`RtOccludedCull` left (shader code, no behaviour).

### The grass's translucency (« Next » 7): to workstream 13b, not built here

Static reading (OBSERVED in the code; the grass's channel OBSERVED at tranche 4, above): the traced lighting already holds DS3's own
translucent model, `rt_lights.hlsli`'s `RtWrapped` (the wrap) and `RtTranslucency` (the light seen through the surface toward the eye),
driven by the G-buffer's GB1.y as the original's deferred lighting was; the game's grass programmes write 0 there, so neither term runs on
it, in the original or natively. Lighting the blades from behind therefore means giving the grass family a translucency the game's material
does not carry: a change to the G-buffer the plan keeps faithful (WORKFLOW « Method rules »), which is the modern-picture vegetation work
ROADMAP 13b names (« light through the leaves »), not a light source of this workstream. Recorded there, with the hook: the grass family's
GB1.y set by a rule on its programmes, judged on before and after sheets at the High Wall (the clump right of the tower, toward the sun).

### The pools the casters hide (« Next » 8's first half): the unplaced rule, recommended, its default Thomas's

The diagnostic (`build-p2`, series `i144-p1`, part `pools`, 1920x1080, the frozen AI, the default otherwise): a bounded run gives one
family's lights `kRtLightNoAdded` (the original's casters) and is read against the place's default on the hold stills (signalstats YAVG,
the client area; the 4x4 cells' log2 of linear luma on hold 2; sheets default | variant | difference x8 in
`evidence/I-0144/artifacts/pools/`, `planche-pools-i144-p1-firelink.png`, `-archives.png`, the numbers in `read-p1-pools.txt`). OBSERVED:

| Place | Effect lights all back | Effect lights left at the game's point back (`unplaced`) | Source | AtEmitter |
|---|---|---|---|---|
| Firelink (the bonfire, the shelves) | +6.4 % | +5.0 % | | |
| The Archives (the bonfire, the alcove) | +3.2 % | +1.8 % | -0.2 % | -0.1 % |

At Firelink the floor around the bonfire (the third row's cells, 0.20 to 0.31 of a stop) comes back whole with the unplaced effect lights
alone; what the placed flames add on top (the top rows, 0.06 to 0.26: the shelves' candles, the gargoyle's lantern) stays hidden under the
rule. At the Archives the unplaced lights give back the lower cells (0.02 to 0.10); the upper alcoves' share (0.11 to 0.17 of a stop, the
effect variant alone) comes from placed flames and **stays hidden** under the rule (the final review's M1). The source and at-emitter
lights hide nothing (within the run-to-run noise). INTERPRETED: the ring is cut by the fixture an unplaced light sits in, the bonfire's own
mound and sword, which the added casters hold and which cannot be told from an occluder by the geometry. Whether the placed flames' shade
(Firelink's shelves, the Archives' alcoves) is their furniture's real shadow is a reading made at Firelink's sheet only (INTERPRETED, not
measured): the Archives' alcove stays in « Next » 8's « Left ».

**The rule** (`rt-local-noadded-unplaced.flag`, a test tool, a bounded run under the split, one row `native_rt_local_unplaced`): an effect
light the flame source did not move to a drawn flame keeps the original's casters, as the free lights do. Unplaced is read on each
collect's record: no flame found within `kFlameOffsetMax`, a shadowed record (which keeps its place), a spot, a flame entry stale (its host
not walked these two calls), failed or cleared, a light moved more than 5 cm since that walk, the host-update hook not installed, or
`no-rt-flame-source.flag`. It was the default for one build (`d0730232b`, `build-p3`, numbered D-0319 under Thomas's standing instruction
of 08:27); the final review's M3 named the CONTRACT's « Safety » (no default changes without his eye on the sheets), which that general
instruction does not lift by itself, so it is back behind its flag and D-0319 is not recorded: making it the default is Thomas's choice on
the sheets below. Before a default, the final review's M4: under the rule a stale or moved entry also switches the light's casters on that
collect, and no run in motion has been read (a held Torch walking, a thrown flame): one walking run, the rule against the default, the
flame source rows and the stills, before any default.

The series (`build-p3`, series `i144-p2`, part `d0319`, 10:50 to 11:16, the ASUS, every save restored by hash; there the rule was the
default and its way back `no-rt-local-unplaced`, runs `-nat` and `-placedonly`; the runner's part now runs the default against the rule,
`-unplaced`; the sheets' panels relabelled since: « the unplaced rule » and « today's default (D-0318) »): each run's `native_rt_local_unplaced` row as asked (`read-p2-d0319.txt`, `planche-d0319-i144-p2-<place>.png`). OBSERVED, the
rule over D-0318's split on hold 2: Firelink +4.7 % (the ring's cells 0.22 to 0.29 of a stop, the p1 diagnostic's figure again: 39.78
against p1's `unplaced` 39.75), the Archives +1.9 %, the Cathedral and Lothric within the noise (+0.2 to +0.8 % on hold 2, -0.5 to +0.8
across the holds; cells within 0.07), Smouldering Lake +1.3 % with cells of both signs (-0.12 to +0.20: the GI's noise on the embers, a
structured patch on the left wall).

**Step reviews** (`527536357..d0730232b`, then `18bf02945..92e85a6aa`, step-reviewer, Opus high): no High, no Medium at the second.
The unplaced state per collect: the comments say so (`01_state.inc`); seen all at once once: `i144-p1-archives-nat`'s row at call 3000
read 171 stale of 171 (« Next » 11). The folded flag on the retired list then the runner's cleanup list; the run names, the pools'
comment and the noadded check (a row without its mark stops the chain) corrected.

The chair's witness with the rule on (`build-p3`, then the default): `Invoke-ValidatedWitness.ps1 -Key 'I-0113 gap 2'` (11:16 to 11:18,
the ASUS, restored): PASS. INFERRED, not run: the merged default (`build-p6`, the rule off) leaves the chair's scene as `main`'s (with no flag the light list's test is `main`'s, the rest a rename).
  VALIDATED-RERUN(I-0113 gap 2): `i144-p3-gap2`, `build-p3` (`d0730232b`), chair_yavg 42 against the mark's 39.1 (band 30 to 50), 2026-11-29 11:18 (`pools/witness-p3-gap2.log`).

### The emissive triangles as sources (« Next » 8's second half): not built

The question was whether the emissive surfaces (the embers, the lava, the glowing glyphs) should be sampled as lights (next event
estimation) where free lights stand in for them. Static reading (OBSERVED in the code): the traced emission is already in the GI's hits
(the RT level's one bounce, the PT level's two), so sampling the emissive triangles directly changes the variance of that light, not its
expected value. The measure (part `embers`, the Old King's Antechamber, m38's embers and its free lights, `read-p1-embers.txt`,
`planche-embers-i144-p1-smouldering.png`): the auto exposure's factor at its target, full strength (`rt-auto-exposure-full`), so that a
lever's gain is the difference of the factors (the Lothric method):

| Run | log2 factor | Against the free lights cut |
|---|---|---|
| default (half strength) | 0.505 | (1.010 at full strength, computed) |
| free lights cut, full | 1.030 | |
| free lights cut, emission x16 | 0.379 | 0.65 stop |
| free lights cut, the PT level | 0.910 | 0.12 stop |
| the default at the PT level | 0.444 | |

COMPUTED: m38's free lights carry about 0.02 of a stop there (1.030 measured against twice the default's 0.505, no full-strength default run; the spread within one run 0.006, no repeated run); the traced emission at x1 is already counted (x16 brings 0.65 stop, a far larger
emission than the game's); the PT level's bounces 0.12 (that run under DLSS Quality too, as the PT level asks). OBSERVED: the original (`ORIG`) is 25 % brighter on the mean, its lower half a stop (INTERPRETED, by
where it lies: the cold character fill D-0313 removed, not the embers). INTERPRETED: there is no hidden light for NEE of the emissive triangles to bring back, so it
is not built here (a variance lever for the rays' optimisation if the GI's noise on the embers calls for it). The pillar of
Divine Pillars of Light (I-0145) has no authored light at all: it stays on ROADMAP 12's line for the spells' models, a source to give it, not
an emissive surface to sample.

### Reviews at the merge (tranche 4's rest)

The optimisation pass, read: the branch adds startup code run once and one test in the collect's light loop; the four refusal loops of
`20_startup_phases.inc` repeat one pattern (the final review's L9): left, cold code, a helper for the next change there.

**The final review** (`main...c80726492`, final-reviewer, Opus xhigh): no High; four Mediums, ten Lows. M1 the Archives' upper alcove
(placed flames) stays hidden and the records closed « the pools »: said in the section above and kept in « Next » 8's « Left », the
furniture reading marked INTERPRETED for Firelink. M2 tranche 4 declared complete with its windows open: STATE and ROADMAP say « 4 but
the windows ». M3 the rule made a play default before Thomas's eye on the sheets, against the CONTRACT's « Safety »: the rule is back
behind its test flag (`59050fb83`, `build-p6`, 186 PASS), D-0319 not recorded, the choice put to Thomas. M4 no run in motion under the
rule: a condition before any default (the section above). L1 the Cathedral, Lothric and Smouldering ranges corrected; L2 « Next » 11's
count; L3 the rule's full list of unplaced cases in the section (the LOG entry gone with M3); L4 IN-FORCE's D-0318 line back as at `main`;
L5 the index line and the glare gate's comment (`de4f7de23`); L6 STATE no longer says merged before the merge; L7 the builds: `build-p4`
(`92e85a6aa`), `build-p5` (`c80726492`, a comment more), `build-p6` (`59050fb83`, the flag), `build-p7` (its comments, the final native tree), each 186 PASS, 0 FAIL; L8 the
embers' 0.02 marked COMPUTED; L9 left (above); L10 no unit test of the rule: left while it is a test tool, a pure function tested with
it if Thomas makes it a default.

**The step review of the flag** (`c80726492..59050fb83`, Opus high): no High, no Medium; L1 the unplaced comment conditional on the test tool, L2 Thomas's
condition paraphrased (`build-p7`, the final native tree). **The integrity review** (`main...de4f7de23`, Opus): no High, no Medium; L1 the chair's
witness ran with the rule on: the merged default's claim marked INFERRED; L2 the d0319 sheets relabelled (their « default » was the rule); L3 the
embers' noise and the PT run's DLSS named; L4 the runner change: Run-StartupTrace.ps1 accepts `rt-local-noadded-effect`, `-source`,
`-atemitter`, `-unplaced` and cleans them with `no-rt-local-unplaced.flag` (added only, nothing loosened); L5 « Next » 10's eight t8e are
checks (four modes, two frames), its 195 lines contain PASS where the p builds' 186 start with it.

Merged `d737b4b25` (2026-11-29); the launcher rebuilt from `main` (186 PASS, 0 FAIL); the start check passed (12:15 to 12:16, restored;
`startcheck-d737b4b25.log`); the disk rotation: 10 build folders older than 48 h and 607 raw frames removed, 3.1 GB, 364.9 GB free.
