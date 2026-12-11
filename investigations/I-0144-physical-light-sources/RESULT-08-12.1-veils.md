# I-0144 result, part: 12.1 step 2, m32's veils, step 4's tour

One part of [I-0144's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane A): the conclusion, the
evidence, the uncertainty and the artifacts stay in the index; the text below is moved unchanged.

## 12.1 step 2: m32's veils, and the runners borderless (2026-12-05, lane A, branch `claude/a-i144-veils` from `main` `f003ff351`)

### The runners borderless (D-0337)

- `Run-AlphaCast -Borderless` (`6af3f8bfc`, `98588fc30`): natively `borderless.flag` with ScreenMode=FULLSCREEN at the screen's own mode,
  the window placed on that screen before the swap chain (`display-screen.txt`), closed by a posted close message; the original in a
  window of that size. `borderless` given in `-EffectFlags` and `-Borderless` with `-QuitPortrait` are refused. Run-I139Cutscenes,
  Run-I144Fog and Run-I140Spells pass it; Run-I139Cutscenes gains `-HoldVariants` and `-Seconds`.
- The client files: `client.json` (Pilot-Game `-Action client`, read before the close: the screen, the window, its client) and, with
  `-Borderless`, `client-start.json` read once the window is placed (and unframed). `scripts/Get-RunClient.ps1` gives the client inside a
  run's shots or films and refuses a run whose two files differ; a run without them is an earlier windowed run (its client at 8, 31, its
  size from `baseline.json`, 1280x720 by default), refused when its baseline or `alphacast-args.json` says borderless, unframed or full
  screen. `scripts/Test-NewLayout.ps1` and `scripts/client_box.py` are the same test for the readers: the 30 readers that crop the old
  window layout refuse a new-layout run instead of measuring it at the wrong place; Make-I138HoldPairs and Compare-I141HoldVariants crop
  each run's client exactly (`crop=...:exact=1`: without it ffmpeg rounds x and y to even on yuvj420p).
- D-0337 completed (`bad3dabaa`; Thomas, 2026-12-05 03:43, cited in the LOG): `Pilot-Game -Action unframe` takes the original's caption
  and frame off by window styles (no change to the game), its client then the screen; `Run-AlphaCast -Borderless` unframes the original
  once placed, closes it by message, and closes it at once when the unframe fails. A title-bar point on a captionless window is refused.
- OBSERVED (`i144-vl-*-orig`, `client.json`): a 1920x1080 original window on the 1920x1080 ASUS got a 1936x1100 frame and a 1920x1061
  client; whether the game then draws 1080 rows squeezed into 1061 or 1061 rows is not measured, so a client smaller than its render is
  refused in a pair (Make-I138HoldPairs). The unframed original removes the cut.
- Step reviews (fresh Opus, high; four rounds: the runners `f003ff351..6af3f8bfc`, their fixes `..98588fc30`, the unframing up to
  `bad3dabaa`, and its fixes `7b9ce46e7`). First: the legacy window's size taken from the baseline, the exact crop, `client.json`
  read before the close and checked, the captionless focus, the guards in 22 readers: fixed in `98588fc30`; its L4 (a hard-killed run
  leaves `display-screen.txt` in the build folder, the next start check refuses it) left, as recorded at the level arm's merge. Second:
  **H1**, **H2** two readers without the guard, **M1** a run that lost its client file still measured as windowed, **M3** pooled runs of
  different regions: fixed in `47ec905b4`; its L3 (the captionless focus untested) said in Pilot-Game. Third (the unframing): **H1**, **M1**
  `client-start.json` and a changed client, **M2**, **M3** a cut client paired by scaling (replaced by the refusal), **L1** to **L5**:
  fixed in `7b9ce46e7`; its fixes' lows **L1** to **L6** (LIVE-RUN-NOTES' line endings, wording, a case-blind ScreenMode) in `845bead3b`.

### m32's veils, the first series (OBSERVED, one run each)

`Run-I144Veils` (`i144-vl`, `build-a4a`, 03:16 to 03:39, the ASUS, offline, every save restored by hash; `veils/runs-vl.log`): Eta's
save at Firelink's m32 travel row, the two cutscenes held at ct1's ten points, the AI and the world frozen, the sky's clock held; the
native borderless with its parts switched in each held frame (2 the glare, 33554432 DS3's composite fog in the traced fog's place,
33554434 both, 28 the traced GI's parts), the original windowed (before the unframe) with its glare switched. Luma of the whole client
(`Compare-I141HoldVariants.py`, `veils/variants-*.tsv`); the holds lack the closing base shot (the tool refuses the drift check, the
values stand; `Run-I144Veils` closes each hold with one since `473d1a03d`); the original's luma is its 1912x1049 visible part, so the
comparison is rough.

| 32000010 hold (cut) | native | glare off | composite fog | GI parts off | original | its glare off |
|---|---|---|---|---|---|---|
| 3 (1) | 139.1 | 125.9 | 139.1 | 136.1 | 122.2 | 107.4 |
| 5 (3) | 168.2 | 158.4 | 168.2 | 167.6 | 153.0 | 140.6 |
| 6 (4) | 175.2 | 170.2 | 174.8 | 171.9 | 164.4 | 158.8 |
| 7 (4) | 190.0 | 184.6 | 190.0 | 188.7 | 169.9 | 163.5 |
| 9 (5) | 168.7 | 161.1 | 168.7 | 166.4 | 150.2 | 139.9 |

| 32000020 hold (cut) | native | glare off | composite fog | GI parts off | original |
|---|---|---|---|---|---|
| 0 (0) | 90.5 | 90.4 | 83.6 | 90.1 | 86.3 |
| 2 (0) | 100.8 | 100.5 | 86.4 | 100.4 | 102.5 |
| 4 (1) | 103.8 | 102.8 | 92.1 | 103.6 | 136.4 |
| 7 (3) | 115.3 | 115.2 | 115.5 | 111.1 | 80.1 |
| 8 (4) | 90.5 | 85.6 | 90.4 | 86.6 | 78.0 |
| 9 (4) | 93.8 | 88.0 | 93.6 | 90.0 | 83.6 |

- 32000010: the glare takes 3 to 13 from the native and 3 to 15 from the original, about the same share; the composite fog in the
  traced fog's place changes nothing (0 to 0.4); the GI's parts 1 to 4. In the pictures (hold 6, cut 4) the native lights the
  character's skin and the buildings white, where the original leaves the character darker, bluish, in shade.
- 32000020: the traced fog adds 7 to 14 in holds 0 to 4 (the composite fog in its place takes them), nothing from cut 2 on. Hold 4
  (cut 1): the original's sky light grey with a low cloud bank around the character, the native's dark with grey rain, no bank. Hold 7
  (cut 3, the King's death): the original wraps the character in a thick dark smoke with embers that hides the background; the native
  shows the stone wall crisp and lit. The native's effect counters (`native_effect_stage`) show no draw skipped and no texture missing.
- INFERRED: 32000010's white veil is neither the glare, nor the traced fog, nor the traced GI; the auto exposure and the light on the
  character are left (the second series without the auto exposure). 32000020 cut 3's smoke is an effect the native does not draw: an
  effect gap, E's (« Gaps and menus are E's », 2026-11-25), recorded here and not followed in 12.1. Cut 1's cloud bank may be one too
  (not yet looked at). Refuted for 32000020 by `i144-vlf` below: its gaps are the sky, the distance and a light, not effects.

### m32's veils, the second series (OBSERVED, one run each)

`Run-I144Veils -Series2` (`build-a4a`, 04:29 to 04:54, the ASUS, offline, every save restored by hash; `veils/runs-vl2.log`): `i144-vlx`
natively without the auto exposure (`no-auto-exposure`, the same five variants), `i144-vlu` the original unframed (D-0337's completion,
its first use: style 0x14CA0000, client 1920x1080 at 0,0) with its glare switched. Every hold closed by its base shot (`veils/variants-vlx-*`,
`variants-vlu-*`: all « ok », drift within 0.3). Pairs of the same client, uncut (`Make-I138HoldPairs`, `veils/pairs-32000010/`,
`pairs-32000020/`).

| Hold (cut) | 32000010 native (vlx) | original (vlu) | | Hold (cut) | 32000020 native (vlx) | original (vlu) |
|---|---|---|---|---|---|---|
| 3 (1) | 139.2 | 121.7 | | 1 (0) | 95.5 | 101.5 |
| 5 (3) | 167.0 | 152.9 | | 3 (0) | 149.4 | 135.4 |
| 6 (4) | 183.8 | 132.6 | | 4 (1) | 127.1 | 150.6 |
| 7 (4) | 191.8 | 183.0 | | 5 (2) | 91.8 | 132.2 |
| 8 (5) | 172.0 | 144.0 | | 7 (3) | 115.9 | 30.1 |
| 9 (5) | 167.9 | 149.6 | | 9 (4) | 92.6 | 81.5 |

- The auto exposure: in `i144-vl-c32000010-nat` its factor is 0.0000 in all 120 rows (the scene's mean up to 0.776 against a target of
  0.12); the game's lower bound (log2 factor at least 0, I-0138 5e) never darkens. Without it (`vlx`) the native is within the runs'
  spread of `vl`. So the auto exposure is not 32000010's white veil.
- The runs' spread: the same hold differs between runs by the cutscene's effects (clouds, smoke): 32000010 hold 8 native 148.1 (`vl`)
  and 172.0 (`vlx`); hold 6 original 164.4 (`vl`, windowed) and 132.6 (`vlu`); 32000020 hold 7 original 80.1 and 30.1. One run's level
  at a hold is weak evidence; the variants' deltas inside one run stand (each hold's shots within 0.3 of each other).
- The pictures (pairs, same client). 32000010 hold 6 (cut 4): the native washed white, low in contrast; the original's contrast higher,
  a grey haze, the character lit cyan-green (INFERRED: a light 1 to 3 of the cut's own set, the fills tranche 6 removed, D-0331). 32000020 hold 5
  (cut 2): the original behind a thick grey haze wall that hides the background; the native shows a dark storm sky, rain and the
  background. Hold 7 (cut 3): the original near black under its smoke; the native a warm-lit wall. The composite fog in the traced fog's
  place does not bring the haze back from cut 2 on.

### Divine Pillars of Light at the Untended Graves (OBSERVED; the Firelink pairing's M2)

`Run-I140Spells -Families pillars-graves -Prefix i144-pg1` (`build-a4a`, 04:54 to 05:00, `tranche-6/runs-pillars-graves.log`; the ASUS,
both modes borderless (the original unframed), offline, both saves restored by hash, no fault): a copy of Eta's Untended Graves save with
faith and attunement 99 (`eta-untended-faith99-20261205-0420`, made by New-StatsCopy from `eta-i139-z04-untended-graves`, which is
untouched), the Sunlight Talisman given, the spell attuned three times and cast three times, natively then in the original, filmed.
`Make-I144PillarsSheet.py ... pillars-graves` crops each film by its client: `tranche-6/pillars-graves/sheet-pillars-graves.jpg`,
`pillars-graves-luma.json`.

| Cast | Frame mean native / original | Pixels over 200 | 90 to 200 | The character's back, median (max) |
|---|---|---|---|---|
| 1 | 55.4 / 69.7 | 5.7 / 9.3 % | 11.7 / 15.5 % | 80 (170) / 102 (221) |
| 2 | 65.0 / 65.3 | 7.5 / 7.4 % | 16.1 / 14.7 % | 63 (184) / 65 (170) |
| 3 | 55.4 / 62.7 | 4.7 / 6.6 % | 13.3 / 13.5 % | 63 (204) / 86 (123) |

- OBSERVED: here the native is the darker one (the frame 0.3 to 14 under the original, Firelink's 3 to 9 over). On the sheet the
  original's pillars light the character's front and the ground around more, the character brighter; the native leaves the character
  dark or in silhouette in casts 1 and 3. The pillars fall at random places in both modes, so the casts do not pair by their pillars.
- INTERPRETATION (the pilot's): Thomas's « dark silhouette » shows at the Untended Graves (a dark place, no bonfire near), not at
  Firelink (its bonfire and candles light the character first). The spell's model emits no authored light (I-0145 group B; its lights at
  the cast in 527200 and in flight in 527204), so what lights the character in the original is not read, nor whether the native lights
  anything from the pillars' model (its light rows not yet split by effect). Open: which light the original gives (a decompile of the pillar's FXR 527202's emitter, or a capture), then a
  light for the model natively (D-0336's local lights) if the original has one.

The Firelink figures re-read with the exact crop (`crop=...:exact=1`, the step review's M1: the old crop rounded y 31 to 30): native
90.7 / 91.8 / 87.3, original 81.3 / 86.5 / 84.2, over 200 native 9.0 / 9.7 / 8.5 %, original 7.6 / 8.4 / 7.2 %, within 0.3 of the table
above (`tranche-6/pillars/exact/`); its readings stand.

### Step review of the sheets and the lava part (fresh Opus, high, `845bead3b..b5ad94efe`)

**H1** the lava part's teleport unchecked (a run left at the bonfire would have been read as the lake): Run-I144Fog checks a run placed
by `-Teleport` alone (one teleport row, applied, within 1 m of its point) and Make-I144LavaSheet refuses a run without it (`40a8ee17e`;
its first form also asked for three chr-positions rows inside the hold, which the module never journals while it holds the player:
`008747667` keeps the teleport row, i144-lv0). **M1** the exact crop moves Firelink's pillars figures: re-read, within 0.3 (above).
**M2** the pillars sheet's log parser took another family's casts: it takes only its own family's start lines. **L1** the readers'
subprocesses hidden (D-0199), **L2** the lava sheet reads a subset of arms, **L3** the back's box scaled per axis, **L4** `-Series2`
refuses the parameters it names itself (`6af0723a5`), **L5** the save copy's `record.json` back to New-StatsCopy's form, **L6** the dry
run prints the teleport: fixed (`40a8ee17e`). Left: whether the module takes the flags the dry run prints is not checked by it.
The second round (fresh Opus, high, `b5ad94efe..454494a61`): **H1** a death in the hold leaves the teleport check passing (the module
journals no position while it holds the player; both i144-lv0 runs died there): Make-I144LavaSheet reads only runs named in its output
folder's `seen-alive.txt`, written by the person who looked at the shots, and the comments say what the journal cannot show; a
position row in the hold (a module change) left for when a lava witness is found. **M1** the triple labelled `i144-vlx` « native »:
each tile now names its run's flags; the auto exposure's factor is 0 in all 125 rows of the default `i144-vl-c32000020-nat` too, and
that run's hold 7 is 115.3 (series 1), so the readings stand. **M2** the triple's holds paired by index: only holds released by their
shot, drift 0, at the same cut and frame. **L1** to **L6** (the client read with both files and the screen and picture sizes, both
variant lists checked before any launch, a half's parameters refused when it does not run, the header, the lava point read from the
run, the pillars tiles at the client's aspect): fixed in `6f0d05437`; L2 found that i144-vls's planned native list needs 21500 ms in a
19500 ms hold: `-HoldMs` added.
The third round (fresh Opus, high, `454494a61..6f0d05437`, no High): **M1** the lava arms no longer had to share a point (each read its
own): every arm's point and turn must agree with the default arm's; **M2** Run-I144Veils checked the half that does not run: only the
running halves now, and bit 2048 needs `reference-stencil` before any launch (L4); **M3** Make-I139Pairs stopped the whole batch on a
missing or refused row: it lists the row and goes on, and compares the render sizes too (L5), naming a borderless run without client
files (L8); L6 the triple's labels per mode, L7 `seen-alive.txt` read with its byte-order mark: fixed in `e4cc54fb0`. Left: the triple
compares no render size (its three runs at 1920x1080 full screen by their baselines, read by hand). While testing these checks the
runner was once called with arguments that pass (05:27:54): it entered Run-I139Cutscenes' loop and skipped both rows because another
thread's game was running; nothing was launched, no run folder made; told to the coordinator at once.
The fourth round (fresh Opus, high, `6f0d05437..e4cc54fb0`, no High): **M2** a sweep whose look inputs failed (the game not in front)
passed Run-I144Fog's checks: the run is refused when its output names a failed `input look` (`8125636d9`); **M1** a reader's own
refusal (Test-NewLayout, Get-RunClient) stopped Make-I139Pairs' batch: it lists the row and goes on; **L1** the sweep's steps are 120
units (Pilot-Game turns in 20-unit chunks, 1440 a turn; 125 moved 120); **L2** the lava start « outside the loaded block » marked
INFERRED; **L3** Run-I144Veils refuses a native variant's stray bits (mask 58717695) and `reference-stencil` beside
`cascade-observe` or `ffx-draw-observe` before any launch (both checked with refused arguments only); **L4** the lava sheet compares the
arms' saves and titles the turn and step count; **L5** an ffmpeg failure is listed; **L6** the triple refuses a run without
`alphacast-args.json`: fixed in `008797cb7`.
The fifth round (fresh Opus, high, `e4cc54fb0..008797cb7`, step 4's tools included): **H1** the look check could never fire (its
pattern missed Run-AlphaCast's « input -Action look ... failed (exit n) »): the pattern now matches it, tested on that string;
**M1** nothing checked that a title-loaded run loaded its save: a run with a sweep or title steps must print `loaded=True` (the
`title_step_state` 4 row; grassargo's stalls printed False) and no title press may fail; **M2** the sweep sheet paired runs turned
differently: their `LookSweep` must agree, printed in the title; **L1** Make-I139Pairs read the rows file's comments as rows: read as
Run-I139Tour reads it (tested on `step4-eclipse-rows.txt` over `i144-sz1`: sixteen « ok », Firelink and Ariandel missing, as they were
not in that series); **L2** ffmpeg checked before the loop, a failed row's older sheet removed; **L3** the 1440-unit turn marked
INFERRED (Run-AlphaCast's comment too); **L4** to **L6** the lava sheet's title says the asked turn, its arguments read once, the readers
name Get-RunClient's refusal and a missing `alphacast-args.json`, a short sweep's tile marked « manquant »: fixed in `47622fbea`.
The sixth round (fresh Opus, high, `008797cb7..47622fbea`, no High): **M1** a missing or refused row kept an older batch's sheet:
the row's sheet is removed before any check; **M2** the title check refused a run whose retried notice press had failed once:
Run-AlphaCast now names a failed title step (« title step <i> failed ») and a failed Load Game wheel (« load wheel failed », L3), and
Run-I144Fog refuses on those alone, the retried presses judged by `loaded=True`; **M3** the comments called the 1440-unit turn
inferred and cited pansteps: they cite `i144-br4`'s ring (six looks of 240 brought step 14 back to step 8's view, OBSERVED once,
above); **L1** `loaded=True` checked for `LookSweepAfter` runs too; **L2** the sweep sheet's steps from the sweep asked, a step without its
settled shot marked; **L4** a run without `alphacast-args.json` named before the layout check; **L5** a refused rerun leaves no older
sheet, the titles shortened: fixed in `0fe966192`.
The seventh round (fresh Opus, high, `47622fbea..0fe966192`, no High): **M1** the lava sheet still took its steps from the default arm's
files and left a missing tile dark (read as a black render): its steps and settled shot come from `LookSweepAfter`, every gap is
named on its tile; **L1** its title gives the units Pilot-Game moves (whole 20-unit chunks); **L2** the sweep sheet removed its older
sheet after one refusal and drew an empty sweep: removed first, an empty sweep refused; **L3** two older turn scales (tranche 6's
« half a turn » for 2000 units, pansteps' 240 degrees for 1000) marked superseded by `i144-br4`; **L4** the sheets took runs the chain
had refused: Run-I144Fog writes `chain-refused.txt` (the refusal) into the run it was judging, and both sheets refuse such a run:
fixed in `86d12e944`.
The eighth round (fresh Opus, high, `0fe966192..86d12e944`, no High): **M1** the lava title's units truncated where Pilot-Game
rounds (half to even, at least one chunk) and lost the sign: computed as Pilot-Game moves; **L1** `$current` cleared before the `try`;
**L2** a failed mark could change the exit: caught and logged; **L3** a sweep without a shot second or without any settled shot
refused; **L4** the older scales (5m's « half a turn » for 2000 units, Run-AlphaCast's « about 4,000 a turn ») marked superseded, the lava
sheet's header from `LookSweepAfter`: fixed in `5f9006ac3`. Left: the `-back` run suffix (5m's name for a 2000-unit turn, about 1.4
turns by `i144-br4`), kept as the earlier runs' label. These last fixes are small; the final review reads the whole branch.

### 32000020 in the original without its effects (OBSERVED, one run)

`Run-I144Veils -Prefix i144-vlf -Part original -Scenes 32000020 -OrigFlags reference-no-ffx-draw` (`build-a4a`, 05:04 to 05:10,
`veils/runs-vlf.log`; unframed, offline, restored by hash, no fault): the same ten holds with the original's effects not drawn. Sheet
`veils/sheet-vlf-32000020.jpg` (`Make-I144VeilsTriple.py 0 1 3 4 5 7 8 9`; the native `vlx`, the original `vlu`, the original without its effects, the whole client's luma):

| Hold (cut) | 0 (0) | 1 (0) | 3 (0) | 4 (1) | 5 (2) | 7 (3) | 8 (4) | 9 (4) |
|---|---|---|---|---|---|---|---|---|
| native | 77.4 | 95.8 | 149.6 | 127.3 | 91.6 | 115.1 | 90.0 | 92.4 |
| original | 88.3 | 101.7 | 135.5 | 150.7 | 132.1 | 30.0 | 78.4 | 81.6 |
| original, no effects | 122.5 | 98.6 | 100.8 | 151.5 | 122.5 | 25.1 | 70.7 | 73.6 |

- OBSERVED: without its effects the original loses the rain, the cloud banks and the haze; behind them its sky and distance are a
  flat light grey in cuts 0 to 2. The native draws the rain and the cloud banks of cut 0 as the original does; its sky behind them is
  blue-grey (cut 0) and a dark storm sky (cuts 1 and 2), where the original's is that flat light grey. Cut 2's haze wall is mostly an
  effect (the original without it shows the background), and the native's clouds there are dark. Cut 3: the original stays near black
  without its effects (25.1, the smoke only 5 of it): its darkness is the scene's light, not the smoke; the native lights the same
  floor and wall warm and bright (115.1).
- INFERRED (corrects the first series' reading): 32000020's gaps are not effects the native leaves out, so not E's: cuts 0 to 2 are
  the sky and the distance (the original's flat grey, the native's sky dome seen through less fog), cut 3 a light the native gives a
  scene the original leaves dark. Both are 12.1's (light and fog in cutscenes, D-0334 « cutscenes faithful »). Next: cut 3's light
  sets and sun (D-0330's casters, D-0279's sun clause) and the cuts 0 to 2 distance (the composite fog took 7 to 14 from holds 0 to 4
  without bringing the grey back).

### m32's veils split by their terms (OBSERVED, one run each)

`Run-I144Veils -Prefix i144-vls -HoldMs 23000` (`build-a4a`, 09:37 to 10:05, `veils/runs-vls.log`; native borderless, the original
unframed, offline, every save restored by hash, no fault): each hold shot again with one term left out (the share variant: 1 the cover
(D-0328) natively, the cut's fills in the original; 32 the diffuse ambient; 64 the specular ambient; 96 both; 16 natively the hits'
local lights). Sheets `veils/sheet-vls-32000010.jpg`, `sheet-vls-32000020.jpg` (`Make-I144VariantSheet.py`). What each term adds, in
whole-client luma (v0 minus the variant, the same run):

| Scene, hold (cut) | native: cover / diffuse amb. / specular amb. / both amb. | original: fills / diffuse amb. / specular amb. / both amb. |
|---|---|---|
| 32000010, 3 (1) | 17.6 / 9.3 / 7.6 / 18.0 | 19.3 / 1.1 / 3.8 / 4.9 |
| 32000010, 6 (4) | 3.4 / 9.6 / 1.6 / 12.7 | 7.5 / 0.0 / 0.6 / 0.6 |
| 32000010, 7 (4) | 1.7 / 10.5 / 2.3 / 13.2 | 1.8 / 0.2 / 0.3 / 0.5 |
| 32000010, 9 (5) | 6.4 / 10.3 / 7.3 / 18.8 | 8.6 / 0.9 / 2.0 / 2.9 |
| 32000020, 5 (2) | 5.6 / 2.4 / 0.7 / 3.2 | 5.8 / 6.9 / 2.2 / 9.7 |
| 32000020, 7 (3) | 39.0 / 16.7 / 3.4 / 20.8 | 6.4 / 0.6 / 1.4 / 2.1 |
| 32000020, 9 (4) | 12.7 / 9.9 / 1.8 / 12.0 | 14.4 / 0.3 / 2.4 / 2.7 |

The hits' local lights (16) add nothing natively (0.0 to 0.1 everywhere). Hold 6 of 32000020 is a white flash in both modes (255).

- OBSERVED (the pictures): 32000010 hold 9 without its ambients (96) is close to the original (the Nameless King's armour darker
  and greener, the native's default washes it); hold 6 (cut 4) the native lights the character's back warm and flat where the
  original leaves it in shade, tinted cyan-green, and neither ambient nor cover changes that much. 32000020 hold 7 (cut 3): the cover
  takes the floor from lit to dim; the character stays lit.
- (The table holds seven of the twenty holds, chosen as the cuts the plan names and the sunlit holds; the others in the run's TSVs and
  sheets: 32000010's hold 8 (cut 5) gives 2.3 natively, hold 4 (cut 2) 1.8.)
- INFERRED: the native's ambient is 10 to 19 brighter (both ambients; the diffuse alone 9.3 to 10.5) in 32000010's open-air cuts (1, 4, 5) and in 32000020's cut 3, where
  the original's own ambient adds 0 to 3: the white veil's measured share is mostly that ambient, the rest a direct light on the
  character the original does not give (the cut's sun or a set light: not split by these bits). In 32000020's cut 3 the cover
  (D-0328, standing in for the fills) adds 39 where the original's fills add 6. Next: what the original's ambient is in those cuts
  (its light set's ambient scale, which the native's traced ambient may not follow), the character's direct light in 32000010 cut 4
  (the sun clause, D-0279/D-0330), and the cover's dose in cutscenes: each a code change for the default, so a sheet for Thomas first
  (D-0334).

### m32's veils: the sun at the traced hits (OBSERVED, one run a scene)

`Run-I144Veils -Part native -Prefix i144-vsh` (`build-a4a`, 11:39 to 11:48; `veils/runs-vsh.log`) with the variants 256 (the sun out
of the traced hits' light, I-0141 tranche 28), 257 (that and the cover) and 1: its 32000010 run was refused at its start (« the game
window could not be placed on its screen », the module's refusal code 0xD3126606, one crash dump, no fault, the save restored), run
again as `i144-vsi` (11:49 to 11:55, clean). Sheets `veils/sheet-vsh-32000010.jpg`, `sheet-vsh-32000020.jpg` (native, native without
the sun at the hits, `i144-vls`'s original; 32000020 also without the cover).

| Scene, hold (cut) | native | without the sun at the hits | and without the cover | the original (`vls`) |
|---|---|---|---|---|
| 32000010, 3 (1) | 139.0 | 123.9 | 102.7 | 122.0 |
| 32000010, 6 (4) | 176.1 | 165.1 | 158.5 | 162.0 |
| 32000010, 9 (5) | 167.7 | 151.6 | 142.4 | 149.9 |
| 32000020, 5 (2) | 104.5 | 100.1 | 92.0 | 103.6 |
| 32000020, 7 (3) | 116.7 | 96.0 | 47.9 | 85.5 |
| 32000020, 9 (4) | 92.3 | 83.0 | 68.6 | 81.8 |

- OBSERVED: without the sun at the traced hits the native meets the original's level at 32000010's cuts 1 and 5 and 32000020's cuts 2
  and 4 (within 2.5, but 3.5 at 32000020's cut 2 (100.1 against 103.6) and 3.1 at 32000010's cut 4 (165.1 against 162.0), the final
  review's M3; the original from another run, its spread up to tranche 35's), the King's armour dark and blue as the original's;
  at 32000010's cut 4 the character's back stays lit warm where the original's is in shade; at 32000020's cut 3 the cover lights the
  floor and wall (48 of the luma) where the original's floor is dark (its smoke lifts its mean).
- INFERRED: m32's veils are mostly the sun bounced by the traced GI onto the characters and the foreground (I-0141 tranche 28's
  reading, now at 32000020 too), a true light the original's cutscenes do not have. Put to Thomas (12:00, the two sheets): A, in
  cutscenes the traced hits without the sun (faithful, D-0334; a departure from D-0262's letter), recommended; B, the true light kept.
  The cover on cut 3's floor is read apart (which set's fills the native gives those map pieces against the original's).
- The cover on cut 3's floor, first reading (READ in `i144-vsh-c32000020-nat`'s journal and `12_scene_collect.inc`): the cover is
  the sets' fills plus GB4's baked ambient at dose 1; through the whole cutscene the native's dominant rows (the lightmaps' scale,
  `native_dominant_rows`) keep the map's keys {132000000, 0} with the colour scale 0.1 (0.9 before the cutscene), so the floor's
  baked ambient is already low and the cover's 48 is mostly the fills (INFERRED). Natively the fills are those of the set the pixel's
  key names (cut 3: the keys 0, 320 and 350 overridden to {232000020, 20}); the original's fills take 6 there. Open: which set the
  floor's pixels take in each mode (GB3.w's index) and whether the original's overrides reach the map pieces.

### D-0338: in cutscenes the traced hits without the sun

- Thomas, 13:00 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6FDCt9xwLzZJaUYKWWNGiES`): « Oui A » (decisions/LOG.md D-0338).
- Written: the frame's latch (`scene_pass_frame.cpp`, with `rt_local_cast_now_`) sets `rt_cutscene_hits_now_` on the main view's lit
  frame whose `rt_cutscene` holds (D-0336's: a cutscene's view or a Remo cutscene playing) unless `rt_hit_sun_cutscene`; the passes
  bit 256 reaches (the specular's rays on NRD's frames, the GI's, the cache's update, the path integrator's) OR in
  `RtCutsceneHitBits()` (`kRtReflectHitNoSun`); the probes' pass and the specular's rays off NRD's frames are left as the measure had
  them. On a main lit frame whose hits' light as traced changed, ReSTIR's, NRD's and RR's histories restart; the radiance cache clears
  itself on an update whose bit differs from its last; the frame's prepare drops the probes' ambient on a change of the cutscene test; the
  traced fog's history restarts too (its ambient rays read the cache; their own hits keep the sun). The way back: `rt-hit-sun-cutscene.flag`, a bounded run's test tool
  (`20_startup_phases.inc`, a `native_test_flag` row); Run-StartupTrace's allowed flags take it once the running tour has ended (no
  script it calls edited during a series).
- The check (OBSERVED, one run a scene and arm; `build-a5a` from `cc0dabd20`, its tests passed): `Run-I144Veils -Part native`,
  `i144-a38` (the default, variants 1 and 0) 14:59 to 15:11 and `i144-a3s` (`-Flags rt-hit-sun-cutscene`, variant 0) 15:11 to 15:21,
  offline, every save restored by hash, no fault; the flag's `native_test_flag` row on. Whole-picture luma (8-bit), the original
  `i144-vls`'s (sheets `veils/sheet-a38-32000010.jpg`, `sheet-a38-32000020.jpg`):

  | scene, hold | the sun at the hits (flag) | D-0338 | D-0338 without the cover | original |
  |---|---|---|---|---|
  | 32000010 h3 | 139.2 | 122.6 | 101.6 | 122.0 |
  | 32000010 h6 | 168.9 | 172.2 | 166.3 | 162.0 |
  | 32000010 h9 | 167.2 | 151.5 | 142.4 | 149.9 |
  | 32000020 h5 | 92.1 | 105.9 | 99.0 | 103.6 |
  | 32000020 h7 | 106.9 | 124.1 | 89.7 | 85.5 |
  | 32000020 h9 | 97.0 | 85.1 | 71.2 | 81.8 |

- OBSERVED: at 32000010's h3 and h9, the holds that repeat run to run (the earlier runs' v0 139.0 to 139.2 and 167.2 to 168.7), the
  default meets the original within 1.6 and the flag gives the old look back. The other holds do not repeat: the original's own runs
  differ by 29 at 32000010 h6 (162.0, `i144-vlu` 132.7) and by 55 at 32000020 h7 (85.5, 30.0), the native's old default by 32 at
  32000020 h5 (`i144-vls` 123.9, `i144-vlx` 91.5); at 32000020 h7 this run's default shows a pale veil over the whole picture where
  the original has its smoke. INFERRED: one run cannot place D-0338 at those holds; 32000010's h3 and h9 carry the check.
- The edges (OBSERVED, one run an arm; the third step review's M3): `Run-I139Cutscenes` on 32000010 natively, shots at 2 to 90 s
  (its defaults), `i144-a3e` (the default, 15:22 to 15:27) and `i144-a3f` (`rt-hit-sun-cutscene`, 15:27 to 15:32), offline, restored
  by hash (`veils/sheet-a3e-edges.jpg`). The Remo flag rises with the cutscene's start and falls at its end, in the journal. Default
  minus flag: 2 s black in both (the fade); 5 s -0.4, 10 s -2.2, 15 s -3.8; 20 s -17.0 and 40 s -12.3 (the sunlit holds); 60 s, 75 s
  and 90 s, back in play, -0.5, -4.2, -1.9 (the shots left out above: 25 s -1.2, 30 s -4.2, 50 s -6.3; the Remo flag up about
  50.2 s, so 50 s is the last cutscene shot and the first play shot comes about 10 s after the end; all three play shots darker by
  default, the play's spread unmeasured). INFERRED: the cut in falls inside the fade, so its restarts show nothing; the shots'
  cadence shows no dimming after the cut out either (one run, the play's own spread unmeasured); finer stills (under a second) would
  need a runner taking them.
- Step review (fresh Opus, high, `f86800814..742a60993`): no High. M1, the cutscene test lost `remo_playing` without the fog's local
  lights (`no-rt-fog`, `no-rt-fog-local`), so a cutscene keyed on the map's area kept the hits' sun there: fixed, the Remo flags read
  whenever a reader of `rt_cutscene` stands (10_options). M2, a flip of the bit restarted ReSTIR alone: fixed, NRD, RR and the radiance
  cache restart on it too; the probes' own ambient is not cleared (their rays keep the sun, as the measure had them; they read the
  cleared cells from then on). L1, a refused flag silent: fixed, in D-0318's list of refused ways back. L2, IN-FORCE overclaimed the
  specular: fixed. L3, comments naming the bit and `rt_cutscene` as the share variant's and the fog's alone: fixed.
- Second step review (`742a60993..f25a68d7e`): no High. M1, the cache's restart lost when the edge's frame runs no update: fixed, the
  cache keyed on its own last update's bit. M2, the probes' ambient blended across the edge: fixed, ClearAmbient on a change of the
  cutscene test (13b). M3, DLSS-SR reset too: fixed, RR's alone. L1, the Remo flags read
  without rays: fixed, gated on `rt_asked`. L2, a bounded run without rays logs nothing for the flag: left (no hits, nothing for it to
  keep). L3, comments: fixed. L4, edges restarting histories under bit 256: fixed, the flip on the hits' light as traced.
- Third step review (`f25a68d7e..b7b21ddb7`): no High. M1, the fog does read the hits' light (fog_light's ambient rays, `HitRadiance`,
  the cache's cells): fixed, its history restarts on the flip, the comment corrected. M2, the probes' drop runs on the frame's prepare
  (the render worker by default), not the engine thread: comments corrected (one thread a session, `ClearAmbient` under the states'
  lock, the epoch drops answers in flight). M3, the edge's transient (the cache emptied, the probes taking a near-empty cache's answer
  whole, then climbing back at 0.05 an answer): open, to measure with stills across a cutscene's start before the merge. L1, the
  probes' drop keyed on the cutscene test, not bit 256: left, commented (a test tool's case). L2, `rt_gi_diagnostic` loaded twice in a
  frame (bit 256 changed between the loads blends one frame): left, a test tool's, the pattern older.

### The lava and the crystals as sources: no witness yet

- The lava (OBSERVED, `Run-I144Fog -Part lava -Prefix i144-lv0`, 05:00 to 05:03 natively, 05:10 to 05:13 in the original, both
  `-Only` one arm, offline, restored by hash, no fault; `tranche-6/runs-lava.log`): from the Smouldering Lake save (at 162.76 -339.54
  -791.82) the player teleported to m38_00's player start c0000_0006 (171.431 -366.758 -827.012), the teleport applied in both modes.
  There, in both modes, nothing of the map is drawn (`teleported.png`): black around the character in a falling pose, the native with
  embers and its fog's glow, the original with a few smoke clouds; in both modes the player died in the hold (YOU DIED, then respawned at
  the bonfire and pinned back; the after-<i>-3.png shots). INFERRED: the point lies outside the map block loaded from that bonfire, so it is no lava witness, and the
  native's black there is no gap. Next: a lava view reached from a bonfire by a short hop inside its block (the Old King's Antechamber,
  the Demon Ruins), or walked.
- The lava's views from the bonfires (OBSERVED, `Run-I144Fog -Part lavaviews -Prefix i144-lv1`, `build-a4a`, 09:28 to 09:37, natively,
  offline, every save restored by hash, `loaded=True` and no failed look in each run; `tranche-6/runs-lavaviews.log`): at the Old King's
  Antechamber, the Demon Ruins and the Old Demon King's bonfires the camera turned once round in twelve steps of 120
  (`tranche-6/lavaviews/sheet-lavaviews.jpg`, `Make-I144SweepSheet.py`; whole-client luma 27.6 to 49.2). Step 12 is back at step 1's
  view in all three, which agrees with `i144-br4`'s 1440-unit turn. No view holds lava: roots with glowing veins and embers
  (the Antechamber), brick halls with torches (the Demon Ruins), the arena's rubble and the fog door (the Old Demon King). INFERRED:
  no m38 bonfire looks onto lava, so a lava witness needs a walk from a bonfire (a `-KeyPath`), not a turn.
- The crystals (OBSERVED, a census of the run journals by a Sonnet worker, read-only): « Crystal » is named in 126 native journals and
  no original one (the original journals no material). Every row naming a model is a character's: c6020's `C[Crystal]` (Sister
  Friede's weapon, 72 white-texture fallbacks, Ariandel and Friede's tour runs) and c1320's `Crystalball` (the Crystal Sage, under
  `c5110[FlowDisplacement]`); the `RecursiveCrystal` family's rows (draw outcomes, casters, an unavailable texture) name no model. No
  journal names a `mtd/map/*Crystal*` path; but a map piece's material is named only when one of its textures falls back to white, so
  the census cannot say that no map piece draws a crystal. INFERRED: crystals as light sources have no map witness in the records; the
  crystal lizard's look (R-30) and c6020's fallback are E's look gaps. Next, if the step keeps them: the map pieces' materials read from
  the game's files (the MSB parts and their FLVER materials) rather than from journals.

### Step 4's plan (the zones' tour, D-0181; 2026-12-05 05:20)

- The eclipse state (Eta's save, late game): `Run-I139Tour -NoKeep` (borderless since `b5ad94efe`, the original unframed) over
  tranche 5i's sixteen zones (`i144-sz1`: Cemetery of Ash, the High Wall, the Undead Settlement, the Road of Sacrifices, Farron Keep,
  the Cathedral, Irithyll, Anor Londo, the Profaned Capital, Lothric Castle, the Archdragon Peak, the Kiln, Snowfield, the Dreg Heap,
  the Ringed City's lookout and streets) and the DLC's Ariandel chapel, each row's press from `I-0139/tranche1-half*.txt`, today's
  default, natively then in the original from the same arrival; about two hours (tranche 5i: 32 runs in two hours).
- The state before the eclipse (Thomas's Argo save, row 0, before Vordt, 2026-11-28): the High Wall only (Argo cannot travel past
  it; its other maps are not reached), placed at the theta spot by the High Wall's bonfire and turned round in twelve steps
  (Run-I144Step10's `grassargo`), natively and in the original; the original dies on a long hold (25 s there).
- The sheets: `Make-I139Pairs.ps1` crops each run by its own client since D-0337 (both runs of a row the same layout and size, 16:9,
  uncut), the native's arrival and four sweeps above the original's; the whole client's luma per picture as tranche 5i's table.
- Ready (not run): `step4-eclipse-rows.txt` (the eighteen rows above, Firelink included) for `Run-I139Tour -RowsFile`; Run-I144Fog's
  part `noeclipse` (the Argo save, natively and in the original, the camera turned in twelve steps); `tranche-6/medium/Make-I144SweepSheet.py`
  (a sweep's runs side by side, each step's last shot cropped to its client). The 05:37 launch of i144-lv1 (part `lavaviews`) was refused
  by the auto mode like i144-vls's at 05:23: both wait for Thomas's go.
- The day state natively (Thomas, 13:01, `cmsg_01WS3kM3ZoUH1zM6HanT1et6LMngQKGXCa73FhSM7E4zCj`: « Idem d'ailleurs pour les maps de jour sans éclipse (donc plus besoin de prendre ma save Argo) »):
  `day-ceremony.flag` (a bounded native run's test tool, refused in the original: 22_setup.inc) reads the eclipse maps' ceremony rows as
  their first visit's. A native-only tour with it, `-NoReference -NativeFlags test-no-ai,rt-fail-magenta,day-ceremony`, over the
  eclipse rows on those maps (`step4-day-rows.txt`: the High Wall, the Undead Settlement, the Road of Sacrifices, Farron Keep, the
  Cathedral, Lothric Castle), beside the native's and the original's eclipse runs of the same rows. The original by day stays Argo's
  save alone (the High Wall).

### Step 4, the eclipse tour (OBSERVED, one run a mode and row)

- `Run-I139Tour -Prefix i144-s4e -NoKeep -NativeFlags test-no-ai,rt-fail-magenta`, `build-a4a`, 12:05 to 14:25 (PC clock), Eta's save,
  the native borderless and the original unframed (D-0337), offline, 36 runs each restored by hash, no fault (`step4/runs-s4e.log`).
  Sheets `step4/pairs/<row>.png` (`Make-I139Pairs.ps1`, each run cropped by its own client: the native's arrival and four sweeps above
  the original's). Whole-tile Rec. 709 luma (8-bit), the five tiles' mean, native minus original (the difference of the unrounded means):

  | row | native | original | diff | | row | native | original | diff |
  |---|---|---|---|---|---|---|---|---|
  | Cemetery of Ash | 119.3 | 113.3 | +6.0 | | Lothric Castle | 57.3 | 55.9 | +1.4 |
  | High Wall | 65.0 | 61.4 | +3.6 | | Archdragon Peak | 142.5 | 140.7 | +1.9 |
  | Undead Settlement | 36.1 | 39.4 | -3.4 | | Kiln | 23.0 | 19.5 | +3.5 |
  | Road of Sacrifices | 52.6 | 69.7 | -17.0 | | Snowfield | 147.3 | 132.9 | +14.3 |
  | Farron Keep | 33.9 | 32.9 | +0.9 | | Ariandel chapel | 49.1 | 61.8 | -12.7 |
  | Cathedral | 34.1 | 39.9 | -5.8 | | Dreg Heap | 42.3 | 40.9 | +1.5 |
  | Irithyll | 85.2 | 77.6 | +7.5 | | Ringed City lookout | 105.2 | 97.6 | +7.5 |
  | Anor Londo | 111.1 | 102.4 | +8.7 | | Ringed City streets | 37.1 | 38.4 | -1.3 |
  | Profaned Capital | 32.5 | 34.6 | -2.1 | | Firelink | (no travel) | | |

- OBSERVED (the sheets looked at for the four widest rows): the Firelink row never leaves the Travel menu in either mode, so it shows
  nothing (INFERRED: its press names the shrine's own bonfire). The Road of Sacrifices: the native's stone walls and ground darker and more
  contrasted than the original's at every view. The Ariandel chapel: the walls lit warm by the fires in the original fall into shade
  in the native at the second and third views. Snowfield: the native's snow and fog whiter. The fourteen other rows within 9 of the original.
- The Firelink row again (OBSERVED, `i144-s4f`, `build-a5a`, 15:32 to 15:40, both modes, restored by hash): pressing the shrine's
  own row at the bottom of the tab the menu opens on (`step4-firelink-row.txt`, 503,581) leaves the menu as it was, Rosaria's Bed
  Chamber still highlighted, in both modes; so does the Cemetery tab's first row (i139-t1, i144-s4e). INFERRED: the Travel menu's
  Firelink Shrine entry takes no click from the pilot where the others do; Firelink Shrine stays out of the tour (its map, m40_00,
  is the Cemetery of Ash row's).
- Open: the Road's walls, the chapel's fire-lit walls and Snowfield's white, not yet split by term (Run-I144Veils' share variants
  hold a cutscene; a play view has no split tool yet).

### Step 4, the day state natively (OBSERVED, one run a row)

- `Run-I139Tour -Prefix i144-s4d -NoReference -NoKeep -NativeFlags test-no-ai,rt-fail-magenta,day-ceremony`, `build-a5a`, 15:41 to
  16:04, Eta's save, six runs each restored by hash, no fault; `native_day_ceremony` on in each journal, the eclipse rows read as
  their first visit's (31000010 as 31000000). Sheets `step4/day/<row>.png` (`Make-I139Pairs -DayPrefix i144-s4d`): the native by day
  above the native and the original under the eclipse (i144-s4e). The five tiles' mean luma, day / eclipse native / eclipse original:
  the High Wall 110.9 / 65.0 / 61.4, the Undead Settlement 45.9 / 36.1 / 39.4, the Road of Sacrifices 55.7 / 52.6 / 69.7, Farron Keep
  31.6 / 33.9 / 32.9, the Cathedral's row 32.1 / 34.1 / 39.9, Lothric Castle 61.2 / 57.3 / 55.9.
- OBSERVED: the High Wall by day under its golden overcast sky, the eclipse and its red gone; the woods' rows (the Road, Farron, the
  Cathedral's) change little, their light the canopy's. The original by day has no pair here (the tool is native only): Argo's save
  (the High Wall) remains the only original before the eclipse.

### The merge of the veils and step 4 (2026-12-05, branch `claude/a-i144-close`)

- The branch: `claude/a-i144-veils`'s checkpoint `1b635c3c1` taken by a fresh thread, `main` (`6c7c4746f`, 12.3 T2 and T3 merged)
  merged in (`cf190cb40`). The conflicts: `scene_pass_path.cpp`'s diagnostic bits (T2's re-review M1 latches them on the bias check's
  frames, `rt_gi_mean_diagnostic_`): the cutscene hits' bit ORed after the choice; and the bias check's key
  (`RtGiMeanFrame`, `scene_pass_frame.cpp`) now holds `RtCutsceneHitBits()` too, so a cutscene's edge restarts its sum as the share
  variant's bit 256 does (the latch comes at the frame's start, before `RtGiMeanFrame`); Run-StartupTrace's two flag lists take both
  sides' names; STATE took `main`'s rows, then rewritten.
- The optimisation pass (read, D-0227): the branch's native additions are one latch a frame, one OR on four passes' constants, one
  member compared on the cache's update and one comparison in the prepare; no duplicate path or repeated work to remove. Left as the
  third step review left it: `rt_gi_diagnostic` loaded twice in a frame (a test tool's, the pattern older).
- FIXED-TOUCHED(I-0140 t7 cutscene sun): CollectNativeShadowState's Remo read moved out of the fog's local-light branch: the byte is
  now read whenever a reader of `rt_cutscene` stands (the fog's local lights, or the rays asked without `rt-hit-sun-cutscene.flag`,
  D-0338's step review M1), and `remo_playing` set from it; the fog's journal row stays under the local lights alone. Nothing of the
  shadow's direction, the cutscene sun's keys or its weight changes (the block's sun lines are as before); no witness rerun (the
  edges' runs `i144-a3e`, `i144-a3f` play a cutscene's sun natively, no fault).


### Reviews at the merge (the veils, D-0338 and step 4)

`build-a6a` (from `cf190cb40`, the first merge of `main`; `native/` the same at the head), 186 test lines PASS, none FAIL.
**Final review** (`main...1fd7c5b5b`; fresh Opus, xhigh; criteria 1, 2, 4, 5, 6 met, 3 but L1, 7 not): **H1** ROADMAP recorded m32's
veils done while D-0338's check holds at 32000010's cuts 1 and 5 alone: rewritten, step 2 open (32000010 cut 4's lit back, 32000020
cuts 1 and 3, cut 2 unplaced). **M1** the edge at a cutscene's end unmeasured (the cache cleared, NRD, ReSTIR, RR and the fog
restarted, the probes' ambient dropped and taken whole from a near-empty cache: a darker, noisier first second of play is possible; the
shots of `i144-a3e`/`a3f` are seconds apart): open, recorded under « Uncertainty »; D-0338's « play is unchanged » (the LOG, Thomas's
decision) means the play frames trace their hits as before, not that the frames after a cutscene's end are measured. Next: a film across
the Remo flag's fall, default against `rt-hit-sun-cutscene`, before 12.1 closes; a dip seen is fixed on a branch of its own. **M2** D-0338
measured only at the RT level with the TAA (NRD's frames): on RR's frames the specular rays (`EncodeRtReflections`) keep the sun, the
GI's lose it; the PT level and the path integrator not run: recorded here as its limit (« Uncertainty »). **M3** « within 2.5 » wider
than the vsh table (3.5 at 32000020 cut 2, 3.1 at 32000010 cut 4, 10.5 at cut 3): the RESULT's line corrected; the LOG's sentence of
D-0338 (« within 2.5 of luma at the holds measured ») holds at 32000010's cuts 1 and 5 and 32000020's cut 4, the rest as this RESULT's
numbers. The integrity review's M1: that LOG bullet is the pilot's wording, not Thomas's (his is « Oui A »), wrong at 3 of the 6
  holds (10.5, 3.5, 3.1), and the figure put to him at 11:56 already overstated cut 2 (3.5); corrected in the LOG on his words
  (« Tu peux corriger le log », 2026-12-05 17:21, D-0309). **M4** step 4 recorded done: now « its runs done, it closes on Thomas's eye »; the original by
day is Argo's High Wall alone by Thomas's words of 13:01 (« plus besoin de prendre ma save Argo », above), recorded as his waiver of
D-0181's original pair for the day state elsewhere; the lit cumulus not looked at, carried (ROADMAP). **L1** the probes' ambient not
dropped on the share variant's bit 256 flipped alone (keyed on the cutscene test), and a bit-256 flip now clears the radiance cache:
left, a bounded run's tool; its holds from now on follow a cleared cache, unlike the earlier share-variant runs (not measured). **L2**
no journal row for the flag in a bounded run without rays: left (the second step review's L2). **L3** STATE's lane B rows: `main`'s
taken (`8886617e6`). **L4** the stale « white veil unexplained » line: corrected. **L5** 31 runners still launch the native windowed:
left for the runners' owners (LIVE-RUN-NOTES says so); every run of this branch was borderless. **L6** `client_box.py`'s docstring:
corrected (a windowed run is refused too). **L7** the step 4 figures' rounding: the differences named as the unrounded means', the
Road's original 69.7 in both places. **Integrity review** (`main...ad424cba6`; no High; every table recomputed from the evidence matches within
rounding; no test, gate or check weakened, no scene special case, no flag hidden in a measure): **M1** the LOG's « within 2.5 »: above
(M3). **L2** the vls table's selection and the « 10 to 19 » column: said. **L3** the auto exposure's mean 0.776: corrected. **L4** « up
to 55 », 168.7: corrected. **L5** the edges' shots left out: added, with the play shots all darker by default (M1 stays open).
