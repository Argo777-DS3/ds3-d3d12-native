# I-0144 result, part: 12.1, the lava and crystals, D-0339's fog (F2 to F7), the mist by place, suite 7

One part of [I-0144's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane A): the conclusion, the
evidence, the uncertainty and the artifacts stay in the index; the text below is moved unchanged.

## 12.1: the lava and the crystals from the game's files (2026-12-05, lane A, branch `claude/a-i144-lava` from `main` `cada3c055`)

### The census (OBSERVED, a Sonnet worker, read-only; `evidence/I-0144/artifacts/emissive-census/REPORT.md`, its TSVs; scripts `tranche-6/census/`)

- Method: I-0066's `Recover-GameDataByName.ps1` (the BHD5 indexes, the pinned dictionary) for every map piece container the dictionary
  names (twelve maps, 5743 of 5745 hashes) and candidates built from the MSBs' map-piece models for the DLC and other maps (1390 of 1571
  and 152 of 3058); SoulsFormats 1.0.1 (`FLVER`, `MSB3`, `MTD`) over 7291 FLVERs, about 35 400 materials, no read error; the extracted
  bytes outside the repository (`Tools/DS3-Decompilation/gamedata-i0144`). Map pieces only: object models, characters, FFX and the
  textures' pixels not scanned.
- The lava: two flat planes of m38_00 alone, `M[FlowVertexOffset]_em.mtd` (its description « Lava »; `GXFT_Emissive` true, `g_GlowScale`
  1, an `EmissiveMap_0` slot; textures `m38_00_magma_01_a/_e/_v/_n`): m001580 at 254.8 -353.6 -863.7 (31.4 m across and 22.4 m below the
  Demon Ruins' bonfire, 228.66 -331.16 -881.04) and m001581 at 100.7 -367.3 -848.3 (86 m from the Old King's Antechamber's). The player
  start c0000_0006 of `i144-lv0` lies 74 m from the nearest. Beside m001580 the MSB holds two invasion points (players' spawns),
  212.38 -346.22 -873.83 (7.4 m above the lava) and 239.71 -339.31 -838.21 (14.3 m above), its fire demons' spots at 6.7 m above and
  five lava walkers (c2132) at its level (`Find-NearLava.ps1`).
- The crystals: only m51_00 (the Ringed City), 26 pieces and 90 placed parts, materials 水晶B (`M[ARSN]_l.mtd`) and すいしょうブレンド
  (`M[ARSN]_l_m.mtd`), the nearest 38 m from the Ringed City Streets' bonfire (names matched by position, INFERRED). Their MTDs hold no
  emissive slot and no `GXFT_Emissive` (diffuse, specular, shininess, bump, the lightmap pair, a blend mask); their textures `_a`, `_r`,
  `_n`, `_m`. INFERRED: the map's crystals are lit, lightmapped surfaces, not sources in the original's materials; a glow seen on a
  crystal comes from elsewhere (an effect, an object, a character), not from these pieces.
- The emissive family (`M[ARSN]_em`, `_l_em`, `_m_em*`, `_l_m_em`, `_em_Glow`): an Emissive texture slot, `g_GlowScale` (1) on
  `_em_Glow` alone; the strength and the colour are the texture's. Emissive map parts: m30_01 37, m34_01 6, m37 594 (a texture name in
  `M[Interior]`, not an emissive MTD), m38 420, m39 64, m40 6, m41 6, m45 789, m47 2 pieces.
- Next: the lava natively and in the original from the Demon Ruins' save, placed at each invasion point (Run-I144Fog's part `lava`,
  rewritten), the camera turned; the free lights cut and the hits' emission x4 at the first point.

### The lava's runs (OBSERVED, `i144-lv2`, `build-a6a` = `main` `cada3c055`'s native, 16:55 to 17:15, offline, every save restored by hash, no fault; `tranche-6/runs-lava2.log`)

- From the Demon Ruins' save (the player at 227.99 -331.00 -880.02), one teleport applied at its point in each run: '7'
  (212.38 -346.22 -873.83) a root tunnel ending on an orange-lit arch; '14' (239.71 -339.31 -838.21) a root hall; 'room' (a fire
  demon's spot, 251.95 -346.91 -857.00, 7 m above m001580's centre) a brick corridor. No view holds lava, natively or (at '14') in
  the original. INFERRED: both lava planes are parts named `_9000` (the census), lying under the floors seen; shown in another state of
  the map (an event's), not in this save's. The lava as a source has no witness in this save.
- A gap at '14' (natively, every arm): the floor's hollows glow cyan (mean 88 160 214 over 184 000 pixels of `after-1-3.png`, one pixel
  130 248 250) where the original's are dark (56 43 39; 4 576 such pixels); the same pixel with `no-rt-reflect` and with
  `no-water-reflection`, so a raster material's colour, not a traced term. The hall's emissive pieces (the census): `M[ARSN]_m_em`
  (the roots, lit orange in both) and piece 004006's `M[ARSN]_m_em_Mask2` (ground_900 with `m38_00_ground_900_em` and the masks
  `Base_m`, `Base_02_m`) and `_m_em_Mask`. INFERRED: the `_Mask2` family drawn wrong natively (an emissive mask or slot bound
  differently). An écart, E's (Thomas 2026-11-25), not fixed here.

### The first seconds of play after a cutscene's end (the veils' final review M1; OBSERVED, one run an arm)

- `Run-I139Cutscenes -Video` on 32000010 natively, `build-a6a` (= `main` `cada3c055`'s native), shots at 2 to 90 s: `i144-a3v` (the
  default, 17:24 to 17:29) and `i144-a3w` (`rt-hit-sun-cutscene`, 17:29 to 17:34), offline, restored by hash, no fault; each films
  `cutscene.mp4` (gdigrab of the borderless client, 1920x1080, about 45 frames a second kept) from the cutscene's request to the 90 s shot.
  `tranche-6/Read-I144CutFilm.py` reads each frame's YAVG (mean luma, limited range) and YDIF (mean absolute difference from the
  previous frame) and places the cutscene's end, its last Play_Wait call, from the journal's `witness_cutscene_clock` rows (the last
  play row plus the calls to the stopped row at the last two play rows' rate, at most the stopped row less the module's 1 s hold; the
  stopped row itself comes about 1 s late, the second and third step reviews' H1 and M1): `veils/film-a3v/` (`film-curves.png`,
  `film-windows.tsv`, `film-stills.jpg`, a TSV a run).
- From the end, in both arms: the picture falls to black within 0.06 s, black to 0.33 s, a fade-in in steps to 0.84 s (the same slope
  in both), then play. The first frame at full level (0.84 s) is 114.1 by default, against 113.3 to 115.1 over the next 40 s (window
  means 1 to 2 s 113.9, 3 to 5 s 114.8, 10 to 20 s 113.3, 20 to 40 s 114.2); with the flag 118.5 (0.83 s), falling to 117.0 at 1.6 s, 111.4 over 3 to 5 s, 113.0 over 20 to
  40 s. YDIF from 1 s on 0.65 to 0.79 by default, 0.52 to 0.66 with the flag. INFERRED: by default no darker or noisier first second
  of play at this cutscene's end (D-0338's restarts: the cache, NRD, ReSTIR, RR, the fog, the probes' ambient fall inside the game's
  own black and fade-in); the flag's arm, which restarts nothing, settles by about 5 over its first five seconds. M1 answered for
  32000010 at the RT level with the TAA (M2's limit stands: RR's frames and the PT level not run).

### The runners' step review (fresh Opus, high, `541596aa4..c3ff3f452`: Run-AlphaCast -VideoCutscene, Run-I139Cutscenes -Video, Run-I144Fog's part `lava`, the census)

No High. **M1** the film stopped at the last shot, so the play after a scene longer than the shots went unfilmed: fixed, a tail
(`-VideoCutsceneTail`, 15 s by default) filmed after the last shot, the comment saying the scene must end before it; 32000010's films
(above) end about 40 s after the scene. **M2** the part's comments described the first try (c0000_0006, `smouldering`) and
Make-I144LavaSheet read only those runs: the comments rewritten, the sheet maker given the place and the arm. **L1** the recorder
kept after the cutscene's film (later casts' `video_ms` into a closed film): reset as `-VideoTravel` does. **L2** the film's bound
ignored the shots' own time: two seconds a shot added. **L3** the census' nits (an unread usage flag, the MTD description's line break
splitting its header, `summarize.py`'s docstring): fixed. **L4** horizontal and 3D distances mixed in the part's comments, the box
distance named an edge's: corrected; Find-NearLava's output kept in no evidence: left (no lava seen from any of its points). Also: the
closing click of `scripts/Invoke-ReplayRun.ps1` (1265,15), refused by Pilot-Game on a borderless window (lane B's note), replaced by
Pilot-Game's `close` (the close box's own message, framed or not).
**Second step review** (fresh Opus, high, `e59b10d00..3ed22c1cf` and the two readers): **H1** the film reader put the end at the first
stopped row, about 1 s after the last Play_Wait call (the schedule caller is held off 1 s): fixed, the end placed at the last Play_Wait
call from the play rows' rate; the film's figures above are the corrected ones. **M1** a film whose end lay outside it was not refused:
fixed (the segment inside the film, 5 s of play after it). **M2** the tick-to-QPC offset read at the reader's run: Start-Recorder now
writes `tick_ms` beside the QPC; an older film is refused when its ticks are not of this boot. **M3** Make-I144FarVeil checked the shot's
size only: client.json's client must be the whole screen. **L1** the offset's precision claim: dropped. **L2** a negative pts: read. **L3**
the cutscene request now withdrawn before the tail. **L4**, **L6** docstrings corrected. **L5** a missing view leaves no row in
`far-boxes.tsv`: left (`far-veil.tsv` names it).
**Third step review** (fresh Opus, high, `3ed22c1cf..6c5c07379`): no High. **M1** the end 2 ms before the first black frame on a3v,
pushed later by the segment's mean rate (the scene's start stall in it) and by a one-sample offset (438 to 454 ms from run to run):
fixed, the last two play rows' rate, the end at most the stopped row less 1000 ms, a gap outside 984 to 1100 ms refused, the offset from
20 tick edges; the end now 28 ms (a3v) and 59 ms (a3w) before the first black frame, the figures above rerun. **M2** an older film was
not refused when filmed in another boot: refused unless its boot instant (unix less QPC) is within 5 s of now's. **L1** the stopped row
must be a schedule row. **L2** the curves' grey band: a line at the end. **L3** the tail's comment moved. **L4** Make-I144FarVeil takes
the client from Get-RunClient (start against end, the shot's coordinates), once a run; its docstring says so; i144-fv1 to fv3's
boxes unchanged.
**Fourth step review** (fresh Opus, high, `6c5c07379..523684789`): no High. **M1** Get-RunClient's client is the part the picture
holds, so a larger client or another render passed: the whole client and the render required at 1920x1080 too. **L1** the rate from
two play rows a few calls apart (change rows between): from the last play row back to one at least 30 calls before it; the gap's upper
bound 1060 ms with its reason. **L2** a3v's gap 989 ms against 984: kept (the hold forces it; a refusal there is safe). **L3** the
schedule check now on the chosen segment only, the play rows the Play_Wait caller's. **L4** the two offset conventions: stated in the
docstring (0 to 16 ms, within the margins). **L5** the paths reach Get-RunClient through the environment. The readers rerun: the film's
ends and the far boxes unchanged. No fifth step review: the fixes are the readers' guards; the final review reads them.

### The far veil (Thomas 2026-12-05 17:29 and 17:30: the High Wall's castle « comme voilé », the Road's first view; OBSERVED, one run an arm)

- `Run-I139Tour -RowsFile veil-far-rows.txt -NoReference` natively, `build-a6a`, Eta's save, offline, every save restored by hash, no
  fault: `i144-fv1` (the default, 17:35 to 17:43), `i144-fv2` (`no-rt-fog`, to 17:51), `i144-fv3` (`no-rt-fog-place`, to 17:59); the
  original is `i144-s4e`'s (the same presses and sweep). A fourth arm, `rt-fog-albedo-clamp`, was refused at its parameter (a retired
  flag): nothing launched. `tranche-6/medium/Make-I144FarVeil.py`: `tranche-6/farveil/` (`far-veil.tsv`: the upper half's mean, 5th
  percentile and local contrast; `far-boxes.tsv`: mean RGB in boxes over the far ground Thomas pointed at; the two sheets).
- The Road's gap (the castle seen behind the tree, the arrival): luma 71.9 by default (R G B 70 72 72, a neutral grey), 55.2 without the
  traced fog, 77.1 with M1's reference (no-rt-fog-place), 58.0 in the original; `i144-fv1` repeats `i144-s4e` within 0.1. INFERRED:
  that veil is the traced fog's in-scattered light at distance, about 17 above the picture without it where the original's own fog adds
  about 3; M2 (D-0335) already takes 5 off it.
- The High Wall's castle: the boxes 54.2 by default, 51.1 without the traced fog, 51.9 in the original (beyond the turret), 97.4, 95.8,
  93.7 (beyond the arch); the upper half's black level (5th percentile) 29.4 / 28.4 / 24.2 and its local contrast 8.5 / 8.6 / 11.6
  (sweep 4). INFERRED: the traced fog adds 1.5 to 3 there; the flatness Thomas sees is in the lighting, with or without the fog: the
  far shadows lifted (the traced sky and GI filling them where the original's stay dark), not the medium. Both for D-0339's work.
- D-0339's step 1 (OBSERVED, the same rows natively on `build-a6a`, one run an arm, 20:19 to 20:44, offline, every save restored by
  hash, no fault): `i144-fd1` rt-fog-view-1 (the in-scattering alone), `i144-fd3` rt-fog-view-4 (the means' rgb, the cells' ambient
  light), `i144-fd4` rt-gi-no-sky. The Road's gap: the in-scattering alone 60 63 67 (R G B, bluish) where the cells' ambient mean is
  52 43 39 (warm); rt-gi-no-sky leaves the gap at 70.9 (71.9 by default). The High Wall: rt-gi-no-sky takes the upper half's black
  level from 29.4 to 27.1 (sweep 4; the original 24.2) and from 27.4 to 24.7 (sweep 3; the original 25.4), its boxes unchanged within 1.
  INFERRED: the Road's veil is the fog's in-scattered light at distance, not the GI, and its cold colour is not the ambient mean's (the
  sun's share x Col0 or the far cells' weighting; rt-fog-view-3 would split it, not run); the High Wall's lifted far shadows are in
  part the GI's sky light (about half of the lift at sweep 4, all of it at sweep 3). F2 (the far light bounded) for the Road, F4's H2
  (the sky's diffuse at distance) for the High Wall. rt-fog-view-3, rt-sky-diffuse-x2 and no-rt-probes not run.

### D-0339 F5 and F6: the dust and its grains, the code (2026-12-05; Thomas 18:30, 18:31, 18:33; plan `tranche-6/medium/PLAN-D0339.md`)

- F5, the dust of closed places (`rt-fog-dust.flag`, `-2`, `-4`: the extinction x 1, 2, 4; off by default; none in a cutscene's frame):
  a medium of its own, not a ratio of DS3's amount (the common base): fog_sky counts its 64 upward rays that reach the sky (the place's
  openness, smoothed 1/16 a frame, sky buffer byte 60), the dust's extinction is the level x 0.006 /m x the closed share (1 below 0.02
  open, 0 above 0.06; first written 0.05 and 0.3) x max(0, 1 + 0.9 n), n one octave of the fog's noise at 2.5 m drifting at 0.05 m/s; fog_solve integrates it along
  each column (its optical depth and the mean traced light over its weights, the dust volume), fog_apply composites it in front of DS3's
  medium (albedo 0.8). rt_fog.h's RtFogDust* and their tests (FogDust).
- F6, the grains (`rt-fog-motes.flag`, off by default; none in a cutscene's frame): fog_apply walks each pixel's ray through 25 cm cubes
  to 6 m (at most 48 cubes); a cube holds a mote with the probability 0.05 (PCG3D), at a hashed point, the field drifting at 0.02 m/s;
  each mote a Gaussian of about one pixel, lit by its fog cell's DIRECT light only (the sun's share x Col0 and the local lights with
  their shadow ratio, written by fog_solve into the mote volume), times the place's closedness: unseen in the ambient, seen in beams and
  near flames. rt_fog.h's RtFogMote* and their tests (FogMotes). The risk named in the plan, one-pixel grains smoothed by TAA, DLSS or
  RR, is checked on the first sheets.
- The step review (fresh Opus, `1de4ecd47..516b656d8`): High H1, the openness never tested closedness (fog_sky's SkyRadiance traces the
  sky's forward instances alone, so it saw the sky through walls and ceilings); Medium M1 the motes' light read half a slice toward the
  eye, M2 work and values changed without the flags, M3 the dust integrated to 1024 m through a doorway; Low L1 the dust's Col0 the
  column's (left: the fog cells' own limit), L2 the openness not reset on a cut, L3 the wobble past the cube's margin and the drift's
  256 m wrap (left: one jump every 4.4 h of game time), L4 no parity check of the hash and the walk (left: they agree by reading). All
  but the three left fixed in `f2d6caeee` (the openness by a ray against the view's surfaces, the reach 40 m faded from 30 m).
  The fix review (`516b656d8..f2d6caeee`): no High; M1 the C++ twin of the dust loop without the reach (fixed), M2 the openness
  thresholds never measured (measured below, then set); L1 the openness's first write (stored as 1 + the share, 0 unwritten), L2 the
  journal's value without the flags (now 1, open), L3 stale comments, L4 the reach per cell (stated); all fixed.
- The runs (OBSERVED, `Run-I139Tour`, Eta's save, offline, every save restored by hash, no fault; 18:59 to 19:42): `i144-fd0` the Grand
  Archives' bonfire natively and the original (`build-a6a`; the bonfire is in the walled courtyard before the Archives' door, not
  inside); `i144-fs1` (`build-a7c`, rt-fog-dust-2 and rt-fog-motes) the courtyard: openness 1 at every sample (H1's defect);
  `i144-fs2` (`build-a7c`, the same flags) the Firelink, Cleansing Chapel and Irithyll Dungeon rows (`dust-interior-rows.txt`; the
  Firelink row stays in the travel menu, the save being at Firelink): openness 1, nothing drawn, the control; `i144-fs3` (`build-a7e`,
  H1 fixed, the same flags) the Chapel and the Dungeon (`dust-closed-rows.txt`): openness 0 at every play sample, the picture's luma
  +2 to +5 over `i144-fs2` (the Chapel 31.1 to 33.5 on arrival, the Dungeon 25.6 to 30.8 on sweep 2), a haze about the flames and the
  dark lifted; no grain seen on the stills; `i144-fs4` (`build-a7e`) the courtyard: openness 0.10 to 0.11 in play (0 under the
  bonfire's arch). From these the thresholds 0.02 and 0.06 (interiors 0, the walled courtyard 0.10: no dust there).
- `i144-fs5` (`build-a7g`, rt-fog-dust-2 and rt-fog-motes-16; 20:45 to 21:00, the same conditions) the Chapel and the Dungeon natively
  and the original: the grains at gain 16 seen, one or two pixels, sparse, warm near the Chapel's candles, kept through TAA/DLAA;
  at gain 1 (`i144-fs3`) none. The sheets (`Make-I144DustSheet.py`; `evidence/I-0144/artifacts/tranche-6/dust/`, `dust-luma.tsv`):
  the whole picture's luma, the original / no dust / dust 2 grains x1 / dust 2 grains x16: the Chapel arriving 33.7 / 30.7 / 33.0 /
  32.9, sweep 2 42.0 / 40.0 / 41.6 / 38.6; the Dungeon arriving 25.8 / 27.4 / 30.4 / 30.4, sweep 2 25.4 / 25.4 / 30.4 / 30.2 (the
  Chapel's sweep 2 at x16 lower by 3: the camera's pose differs by run, not measured). Sent to Thomas 2026-12-05 21:10 with the
  choice of the defaults (the dust's level, the grains' gain; proposed: dust 2, grains x16, none in cutscenes); a new default only
  on his word (D-0339).
- The bold arm (the coordinator's ask at 21:02 after the first sheets: the haze barely seen, the grains a few sparse orange points, far
  from Thomas's dense sharp grains in a beam; push harder behind a flag): `rt-fog-motes-bold.flag`, the motes' gain level 3, x64 and a mote
  in a quarter of the cubes (kRtFogMoteShareBold 0.25, five times the density), with rt-fog-dust-4 for the haze; `build-a7h`. The Grand
  Archives inside: Run-I139Tour's rows « tabX,rowY@x,y,z » (a teleport after the travel to m34_01's MSB regions 341000_0000 and _0100,
  `dust-archives-rows.txt`; the hold 12 + n (s + 3) + 5 s, from the sweep).

### D-0339 F2: the far light, the code (2026-12-05 21:15; step 1's arms above)

- `rt-fog-far-light.flag` (off by default; none in a cutscene's frame; refused without the traced fog or with its identity): FogEval holds
  each term's lit colour rho x J, past 40 m along the pixel's ray and whole from 120 m, to at most the luminance of rho x ref (DS3's own
  veil, its albedo bound applied), its hue kept; a far cell in shadow keeps its darker light, the near shafts untouched. Not the forward
  rows (rt-fog-forward, a test tool: no pixel distance there; a named limit). rt_fog.h's RtFogFarLight and its test.
- The step review (fresh Opus, `54aac9613..7ffebb321`, the bold arm, F2, the teleport rows): no High; M1 F2 held J's luminance to the
  reference's while rho multiplied after, so the far plane was not DS3's level (a sunlit far cell under a bluish reference +13 %, orange where
  DS3 is grey): fixed, the cap on rho x J against rho x ref; L1 the motes' refusal named the wrong file, L3/L4 the tests (two ramp points,
  the bold share), L5 the proposal bits' comments, L6 to L8 the teleport rows (the pitch dropped stated, no kept save, the hold), L9 the
  sheet script: fixed in `669cbd69a`; L2 the forward rows left, a named limit. The fix review (`7ffebb321..669cbd69a`): no High; M1 the
  fixed 30 s hold shorter than the default sweep (about 31 s measured on i149-t4cbr1 and t4gacr1): the hold from the sweep (`b2e382998`);
  L1/L2 stale comments (`e71a935aa`), L3 the sheet script's --crop checks (`b2e382998`). `build-a7k` = `e71a935aa`.
- The runs (OBSERVED, `build-a7k`, `Run-I139Tour`, Eta's save, offline, every save restored by hash, no fault; 22:36 to 23:17):
  `i144-fs6` the Grand Archives' two inside points (`dust-archives-rows.txt`; the teleport applied in both modes, `witness_teleport`)
  natively with rt-fog-dust-4 and rt-fog-motes-bold, and the original; `i144-fs7` the same points natively by default; `i144-fs6`
  (`runs-fs6b.log`) the Chapel and the Dungeon with the bold arm; `i144-ff1` the High Wall and the Road with rt-fog-far-light.
- The bold arm (`tranche-6/dust/`, `archives-luma.tsv`, `bold-luma.tsv`): at the Chapel a warm rain of sharp grains about the candles
  (the luma 43.3 against 42.0 in the original on sweep 2); in the Archives a cold white field of grains over the whole hall, not gathered
  in the windows' beams, and the dust 4 lifting the dark (stair sweep 3: 34.0 against 21.5 by default and 22.5 in the original; hall
  sweeps 2 and 3: 54 to 55 against 33.5 to 33.9 and 32.3 to 32.4). INFERRED: the direct light the grains take (the sun's share and the
  local lights) is everywhere in the hall at x64; a gate on the direct light against the cell's ambient would keep them to beams and
  flames. Sent to Thomas 23:20 with the choice (the dust's level; the grains x16, bold, or bold kept to beams).
- F2 (`tranche-6/farveil-f2/`): the Road's far box 69.5 against 71.9 by default (the original 58.0): F2 takes 2.4 of the 14; the High
  Wall's box beyond the arch 94.7 against 97.4 (the original 93.7), beyond the turret 54.2 unchanged (51.9), the far black level 29.9
  (24.2). INFERRED: the Road's veil is not a traced light above DS3's level; its amount (FogAmounts against DS3's composite) or the
  height term is the next suspect (view 2's transmittance against DS3's).
- The bold arm kept to beams and flames (the coordinator's choice by delegation at 23:17, Thomas away: the bold grains gated, the dust
  back to 2): a grain's light times smoothstep(1, 4, q), q its cell's direct light's luminance over the cell's ambient's (fog_solve writes
  the ambient's, taken before the local lights, in the motes' volume .w); levels 0 to 2 unchanged. Its step review (`b3d1428c5..5b303edd4`):
  no High; M1 levels 0 to 2's expression rewritten (fast-math reassociation: not shown bit-identical), L1 the ambient by a subtraction
  after the local add, L2 the twin and the shader apart on a non-finite ambient (now no grain in both), L3/L4 comments: all fixed in
  `71041e868`; `build-a7m`.
- The gated arm's runs (OBSERVED, `build-a7m`, `Run-I139Tour`, Eta's save, offline, every save restored by hash, no fault; 23:58 to 00:14):
  `i144-fs8` rt-fog-dust-2 and rt-fog-motes-bold (gated) natively at the Archives' two points and at the Chapel and the Dungeon. The sheets
  (`tranche-6/dust/`, `sheet-beam-archives-*`, `sheet-beamclosed-*`, their crops, `beam-luma.tsv`, `beamclosed-luma.tsv`): the original, the
  default, dust 4 bold ungated (`fs6`), dust 2 bold gated (`fs8`). The Chapel: the grains fewer, kept about the candles and the altar, luma
  sweep 2 38.9 (the original 42.0, ungated 43.3); the Dungeon: the grains about the fire, the far wall nearly clear, 30.4/30.5 (the
  original 25.8/25.4, ungated 33.8/34.7). The Archives: hall sweeps 2 and 3 45.8/46.0 (default 33.9/33.5, ungated 53.9/55.0), stair sweep 3
  28.5 and 4 31.4 (the original 31.1); the grains fewer and bluish but still spread over the hall, not gathered in a window's beam; the
  hall's first and last views show no grain in any arm. INFERRED: in the Archives the sun's share in the cells exceeds the ambient almost
  everywhere the hall is lit; thresholds raised (4 to 16) would thin them further, a choice for Thomas with the sheets.
- Thomas on the gated sheets (2026-12-06 00:24, `cmsg_01WS3kM3ZoUH1zM6HanT1et64ZHcVUvcJESytAwtoA11fF`: « on dirait de la neige »; 00:25 « la base est
  plutôt convaincante »): the grains too big, too even, too white (the coordinator's reading). The fine arm (`afdc435e6`, rt-fog-motes-fine in place of
  the bold arm): each mote its brightness floor + top u^12 (most barely seen, a few percent above 1), a twinkle (short glints, 1.5 to 4.5 rad/s), a
  sub-pixel size (0.35 against 0.6), a divergence-free swirl of 5 cm and half the drift, the beam gate 4..16. Run-I139Tour -Film s films the view the
  sweep leaves (Thomas asked whether the grains move).
- An open gap (Thomas 00:27, `cmsg_01WS3kM3ZoUH1zM6HanT1et6VoidDtHnKAgGLWNJ47CCgd`, on crop-dust-chapel: « Le tissu est plus en relief dans
  l'original »): the altar's cloth at the Chapel (sweep 2, screen box 250,520 to 800,820, grey levels): the original mean 51.2, local contrast
  (the 6-pixel high-pass's deviation) 8.04; natively without dust (`i144-fs2`) 58.7 and 6.88, with dust 2 (`i144-fs5`) 54.3 and 6.84. OBSERVED: the
  cloth lifted by about 7 and its small-scale relief 14 % flatter (one run each; the poses by the same sweep, not checked pixel for pixel). INFERRED:
  the folds' small-scale occlusion: the default's traced occlusion (D-0308) at its denoised scale fills the creases DS3's SSAO darkened; not
  F4's far sky light (the High Wall's distance). The test: the same view with rt-ao (the SSAO's transcription), and the GI's ambient alone.
- The fine arm's runs (OBSERVED, `build-a7p` = `932e5cf3e`, `Run-I139Tour`, Eta's save, offline, every save restored by hash, no fault;
  00:53 to 01:14): `i144-fg1` rt-fog-dust-2 and rt-fog-motes-fine (4..16), `i144-fg2` the same with rt-fog-motes-strict (12..48), both at the
  Archives' hall point and the Chapel with `-Film 15` (`hold.mp4`); `i144-fa1` the Chapel with rt-ao. The sheets (`tranche-6/dust/`,
  `sheet-fine-*`, `crop-fine-archives-archives-hall.png` (after-2-1), `crop-fine-chapel-chapel.png`, `fine-*-luma.tsv`): in the Archives the
  fine grains sparse, mostly faint, a few bright, warm (the bold gated arm's white field gone; after-2-1 44.9 against 45.8, the default 33.9,
  the original 32.4: the dust's lift, not the grains); strict leaves almost none outside a beam (the red streaks DS3's embers, in every arm);
  at the Chapel fine 40.3 and strict 41.6 (the original 42.0, no dust 40.0), the grains about the candles barely seen at full resolution.
  The films (`film-grains-fins-archives-hall.mp4`, `film-grains-fins-chapel.mp4`, 12 s of fg1's, x264 crf 20): frames 3 s apart show
  the grains moved and twinkling (by eye on 1:1 crops; not measured).
- The cloth with rt-ao (`i144-fa1`, `crop-cloth-chapel.png`, the same box, grey, Gaussian 6 high-pass): mean 64.4, local contrast 6.72 (the
  original 51.2 / 8.04, the default 58.7 / 6.88). OBSERVED: rt-ao does not give the relief back (brighter, as flat). The SSAO lead REFUTED for
  this view; next lead (INFERRED): the folds' shading by the direct light at a grazing angle (the candles, DS3's light set) against the
  traced ambient's diffuse fill; the test, the same view with the ambient's GI off or the baked ambient.
- The cloth with the baked ambient (`i144-fa2`, `build-a7q`, rt-baked-ambient, `native_rt_baked_ambient` on): 55.5 / 6.40. OBSERVED: no
  relief back either; the ambient's source REFUTED as the cause. On 1:1 crops (by eye) the native cloth is softer (the small horizontal
  folds less sharp) and its holes black where the original shows the stone behind. INFERRED: the fine detail (mips or normal maps under
  DLAA) or the cloth's alpha, a matter of the materials: an open gap moved to ROADMAP 13 (the coordinator, 2026-12-06 01:44).
- The Road's box seen (`i144-s4e`, `fv2`, `fv1`, `ff1` arrive, crops): the far castle behind the tree stands almost wholly grey under the
  traced fog (with F2 too), visible with its dark silhouette in the original and under DS3's composite (`no-rt-fog`). INFERRED, to test: the
  castle's pixels carry no surface in the depth (drawn as the sky is) or a far depth, so FogEval fogs them at the far plane where DS3's
  composite does not; fog_apply's view 2 shows it (a pixel without a surface keeps its colour under a view).

### D-0339 F7: DS3's Contrast in the traced fog (2026-12-06; the Road's veil)

- The Road's far box (OBSERVED, `tranche-6/contrast-f7/road-f5a-box.tsv` and its command `road-f5a-box.txt`: tranche 5's series `i144-f5a`
  on `build-f5c1`, one pose, the means of holds 1 to 3, the box 900,60 to 1260,450 of the window's shot): DS3's composite fog (the traced fog
  off, that build's default) 51.5, the composite without Contrast (`fog-no-contrast`) 64.0, the traced fog's identity 64.0, the traced
  default 74.1; the identity equals the composite without Contrast (as tranche 5's check found over the whole frame). `i144-fd5`
  (rt-fog-view-2, 00:17): the castle's spires keep their colour under the view (no surface there), but the view saturates the rest, so
  « no surface » is not settled by it. INFERRED: the Road's veil is mostly DS3's Contrast that fog_apply (blended onto the lit HDR) cannot
  apply: a dark far wall takes a dark fog in DS3's composite, a uniform grey one in the traced fog (on DS3's composite Contrast takes 12.5
  of the 22.6 to the traced default; on the traced fog's brighter colour and the native lit level its share will differ: the run says).
- `rt-fog-contrast.flag` (`9ff92c83d`, off by default; none in a cutscene's frame; refused without the traced fog): the lit HDR copied
  before fog_apply (the `rt_fog_lit_copy` pass, the plan key's bit 34), fog_apply reads it through `veil.z` and FogEval multiplies each
  term's colour by max(1 + Contrast (L - 1), 0) (DS3's formula; Contrast row 1.w for the distance term, row 4.w for the height term; L
  DS3's weights). Not built or run yet. Since: a default on Thomas's word (`no-rt-fog-contrast.flag` the way back, « D-0339 F7 » below), its copy keyed by its declaration `rt_fog_lit` since main's merge (bit 34 T4b's glass).
- Its step review (fresh Opus, `725f3ca62..9ff92c83d`): no High. M1 the departures from DS3's formula (the floor at 0, the luminance held
  at 0, no Contrast on a non-finite pixel) unmeasured, and L will be the native lit level, not DS3's: the floor answered by evidence
  (the 168 GPARAM dumps, `evidence/I-0066/queries/gparam-all/`: the 728 Fog rows hold Contrast 0 to 1, 309 of them 0, 6 of them 1, none
  above 1 or below 0, so the floor never acts for L >= 0); OPEN: the luminance's hold at 0 and the non-finite pixel's skip (whether the
  lit HDR holds negative or non-finite pixels before fog_apply), and the native lit level, to the F7 run against `no-rt-fog`; L1 the code cited this section before it existed (now written, its TSV cited); L2 stale or
  misplaced comments (the plan key's bit 34, the proposals' line, the dust bits' member, the leak line); L3 the C++ luminance twin
  without the shader's guards (now held at 0 and -1 on a non-finite pixel, tested): fixed in `4e6e7121c`. Its fix review
  (`9ff92c83d..4e6e7121c`): no High; M1 the luminance's hold and the non-finite skip still unmeasured (now marked OPEN above), M2 the
  12.6 share stated as observed (now inferred, beside the run's caveat), L1 a hold quoted for the mean (51.5), L2 `no-rt-fog` a flag the
  run did not carry (now the build's default named), L3 the factor's twin without FogEval's luma>=0 gate (now 1 for a luma below 0,
  tested), L4 the TSV's command (`road-f5a-box.txt` beside it): fixed in `aed4702f7`.
- The runs (OBSERVED, `build-a7q` = `aed4702f7`, `Run-I139Tour` at the Road, Eta's save, offline, every save restored by hash, no fault;
  01:23 to 01:39): `i144-fc1` rt-fog-contrast, `i144-fc2` rt-fog-identity + rt-fog-contrast, `i144-fc3` no-rt-fog, `i144-fc4` the
  default; the original `i144-s4e-road-orig`. `Make-I144FarVeil.py` (`tranche-6/contrast-f7/`, `far-boxes.tsv`, `far-veil.tsv`,
  `sheet-far-road.jpg`; Thomas's sheet `sheet-road-f7.jpg`): the far box original 58.0, default 72.0, F7 57.4, identity + F7 55.2,
  no-rt-fog 55.2; the identity with F7 equals DS3's composite on every view (upper half's mean within 0.5, the black level within 1.0),
  so the Contrast's transcription reproduces DS3's composite; F7 changes nothing away from the far plane (sweeps 2 to 4 equal to the
  default). The whole frame stays darker than the original (arrive 46.1 to 47.8 against 60.0): the native lit level, not the fog. The
  open M1 (the luminance's hold at 0 and the non-finite skip): no visible effect at this view, the identity's equality its bound
  (not a measure of the clamped pixels). A default only on Thomas's word (D-0339): proposed with the sheet, 2026-12-06 01:45.

### D-0339 F4: the High Wall's far shadows (2026-12-06, started)

- H1 (the far pieces absent from the traced scene), read in the code (CODE, a Sonnet reader's census checked against the lines it cites
  for the frustum and the LOD): the rays' walk takes the same layers and per-entity gates as the raster's (`CollectNativeRtInstances`,
  12_scene_collect.inc; `AdmitNativeSelectedObject`, 09_model_admission.inc) with the frustum forged to a ±1e6 box, no distance or size
  cut, the meshes of LOD 0 (the raster's LOD may differ); absent only what the gates refuse (at the High Wall's `i144-fv1` walk: 2 map
  pieces, 2 draw entities, 1 part) and what has no storage (9) or BLAS (0). The GI's rays are unbounded (TMax 1e5). INFERRED: H1 does
  not explain the lifted far shadows; H2 (the traced sky light, half the lift at sweep 4 by `i144-fd4`) and the traced fog's share (F7,
  DS3's Contrast darkening a dark pixel's fog) remain. The two runs that split them (`i144-fh1` rt-fog-contrast, `i144-fh2`
  rt-fog-contrast with rt-gi-no-sky, `build-a7q`) were refused by the auto mode at 01:50 and 01:52; Thomas's go at 02:21 (« Vas y »).
- The runs (OBSERVED, `build-a7q`, `Run-I139Tour` at the High Wall, Eta's save, offline, every save restored by hash, no fault; 02:22 to
  02:30): `i144-fh1` rt-fog-contrast, `i144-fh2` rt-fog-contrast with rt-gi-no-sky; beside `i144-fv1` (default), `i144-fv2` (no-rt-fog),
  `i144-fd4` (rt-gi-no-sky) on `build-a6a` and the original `i144-s4e`. `tranche-6/f4-highwall/` (`far-veil.tsv`, `far-boxes.tsv`, the
  sheet). Sweep 4's upper half, black level (5th percentile): original 24.2, default 29.4, F7 27.5, no sky GI 27.1, F7 with no sky GI
  24.9; sweep 3: 25.4, 27.4, 27.1, 24.7, 24.1. The box beyond the turret: 51.9, 54.2, F7 51.7, F7 with no sky GI 48.5. The local
  contrast (sweep 4): original 11.55, every native arm 8.3 to 8.6. INFERRED: the far shadows' lift is about two fifths the traced fog's
  (F7 takes it) and the rest the traced sky light; neither touches the flatness Thomas sees, the local contrast, about a quarter below
  the original's in every arm, as the altar cloth's (fine detail, not light: ROADMAP 13). No F4 code proposed: the sky light is the
  traced one (its removal not a physical lever); F7 for the fog's part.

### D-0339 F6, the grains v2 (Thomas 2026-12-06 02:23 and 02:24; code `8cd244b6f`, `build-a7r`)

- Thomas on the fine arm's films (`cmsg_01WS3kM3ZoUH1zM6HanT1et6Xsjp3yrA3GyGiVGajE7Qeq`): « À la chapelle on dirait plus des artefacts
  que de la poussière, faudrait les faire bouger plus vite de manière générale et plus les grouper »; then
  (`cmsg_01WS3kM3ZoUH1zM6HanT1et6CvA66CJfvzE66RAJ5FgGXH`) « je pensais plutôt à l'intérieur des bâtiments, pas dehors ».
- The code (CODE): the fine arm only (level 3; levels 0 to 2 unchanged). A mote's share is 0.6 in a cloud's core and 0 outside: the
  clouds are a value noise on a lattice of 6 cubes (1.5 m), its nodes the motes' hash (lane w) moved by (31337, 7331, 1013),
  smoothstep weights, the lattice rising 0.08 node a second, then smoothstep(0.55, 0.8); a mote fades in over 0.15 of the share, so a
  cloud's edge thins instead of cutting. The drift x 4 of the arm's (8 cm/s), the swirl's rates x 5. `rt-fog-covered.flag` (mode bit
  0x10000000, refused with a row without the dust or the motes): a grain or a dust cell within 40 m counts only if a ray straight up
  from it hits a surface that is not the sky within 60 m (the openness of F5 is the camera's place; this one is each point's).
  Unit tests: the swarm in [0, 1], empty and full regions, moving with time, a neighbouring cube's jump under 0.75, the fade's cases.
- The step review (fresh Opus, high, `1481b09ab..8cd244b6f`): no High; M1 the up-ray counted the skinned instances (a canopy moved by
  the wind, a character, cloth) as a roof, so grains and dust could show outdoors under trees: fixed, they are passed over as in
  FogGroundDistance (RAY_FLAG_FORCE_NON_OPAQUE). L1 the comments said the clouds rise; the field is sampled higher with time, so they
  sink (about 12 cm/s in the field's frame): the comments corrected, the motion kept (the films show it). L2 stale comments (a quarter
  of the cubes, half the drift, u uniform): corrected. L3 the swarm's eight hashes ran before the footprint's test: moved after it
  (cost only). L6 the flag was accepted with a bold arm alone, which never tests it: now refused without the dust or the fine arm.
  Left, with their reasons: L4 the dust's test adds up to about 1 M up-rays a frame at the grid's cap (bounded; to size with a GPU
  measure if the flag becomes a default); L5 the dust's binary test at an unjittered cell centre may step at a roof's edge (to judge on
  the films); L7 the 60 m reach (an interior higher than 60 m would read as open; none known in DS3); L8 the seam test bounds a jump on
  one line, not the lattice's continuity, which holds by construction (trilinear weights on shared nodes).
- The fixes' review (fresh Opus, high, `8cd244b6f..11ba7ebc6`): no High; M1 the drift comment's wrap (1024 m, four times the
  field's period, not twice) and L1 three comments still on the old share and the flag's motes: corrected. Left: L2 the up-ray now runs
  every candidate triangle through the shader (FORCE_NON_OPAQUE), its cost unmeasured (a GPU measure before any default); L3 a static
  canopy, arch or bridge within 60 m still counts as cover (the comment says so; for the films to judge).
- The films (OBSERVED, `i144-fg3`, `build-a7r` = `8cd244b6f` (before the review's fixes), `Run-I139Tour` on `dust-fine-rows.txt`,
  rt-fog-dust-2, rt-fog-motes-fine, rt-fog-covered, -Film 15, offline, every save restored by hash, no fault; 02:46 to 02:54; the row
  `"covered":true` in both journals): `tranche-6/dust/film-grains-v2-chapel.mp4`, `film-grains-v2-archives-hall.mp4` (12 s, crf 20)
  and `trails-grains-v1-v2.jpg` (each pixel's maximum less its median over 4 s at 15 fps, x 4; the command beside it). At the
  Archives' view (a gallery over a courtyard open to the sky): v1's short straight trails all over the picture; v2's longer curved
  trails, fainter and fewer, gathered in the gallery's upper part, none in the open courtyard. At the Chapel: the trails show no
  grain's track in either film; the soft round blobs seen in both are in a native still without the motes too (`i144-fa1` `stay`), so
  DS3's own particles (INFERRED: what Thomas called « artefacts » may be them, not the grains; the original's still at the same place
  shows none, one frame only, not established).

### D-0339 F6, the grains v3 (Thomas 2026-12-06 03:02 and 03:03; code `121a6b452`)

- Thomas on the v2 films (`cmsg_01WS3kM3ZoUH1zM6HanT1et6WbaagCQNJySiJdZ5cHEGVj`): « Ça fait quand comme des artefacts »; then
  (`cmsg_01WS3kM3ZoUH1zM6HanT1et6XurHnBZtfoR6poWkH2MjYz`) « Plus petits et plus regroupés aussi, plus nombreux », and the first film
  showed nothing with the character outside. The grains do not become a default.
- The code (CODE, the fine arm only): a soft Gaussian grain of 0.7 pixel (sigma) past 2 m, up to four times wider at the eye (out of
  focus), its peak x (0.6 / size)^2; drawn at three points of its path over 80 ms (motion blur: the swirl at those times, the drift's
  velocity); the twinkle ((1 + sin) / 2)^2 from 0.5 to 1.5 (no glint); the clouds smaller and denser (a node every 4 cubes, 1 m;
  smoothstep(0.6, 0.75); the share 0.9 in a core); the beam gate lowered to 2..8 times the ambient (the strict one unchanged). The
  swarm's seam test now bounds the value noise's step a cube by its weights' slope (the step review's L8). Rows
  `grains-v3-rows.txt`: the Chapel and the Irithyll Dungeon, dark closed interiors.
- The step review (fresh Opus, high, `ba9aedfd2..afb962273`): no High. M1 three blur taps 40 ms apart drew up to three dots for a
  near grain: fixed, the taps a sigma apart along the path (up to 8). M2 the grain grew (0.35 to 0.7 px) against « plus petits »:
  0.45 px now, its peak at most 1. M3 the absolute cut (0.004) rimmed the wide grains: the cut relative to the peak. L1 comments
  (sub-pixel, the gate's 4 and 16, the clouds' speed 8 cm/s now): corrected. L3 a cheap reject before the taps. Left: L2 the blurred
  weight has no C++ twin (GPU only, said in the comment); L4 the camera's own motion is not blurred (a scope note).

### D-0339 F3: the mist, the code (2026-12-06; code `92fa7b8dd`)

- Why 5m's matter stayed faint (from its code, INFERRED): its levers scale DS3's optical depth by a ratio R of the matter's to the
  authored one, so the amount stays DS3's wherever R averages to 1 (every far pixel, whose column crosses many noise periods), and
  near the eye DS3's records often leave the air empty (DistOffset), where no ratio can add anything.
- F3 as coded (CODE): `rt-fog-mist.flag` (mode bit 0x20000000) and `rt-fog-mist-2.flag` (0x40000000, x 2.5), a medium of its own in
  the dust's volume (fog_solve's loop and fog_apply's composite, F5's), its extinction added to the dust's: 0.015 a metre x
  exp(-above / 2.5 m) (above: one ray down from the cell's centre, FogGroundDistance; 12 m on a miss) x (0.25 + 0.75 smoothstep(-0.1,
  0.35, n)), n two octaves of the noise texture (8 m and 3 m, weights 1 and 0.5) drifting with the time (0.5, 0.05, 0.3 m/s; the
  second 1.6 times faster), an octave faded where its lattice is not twice the cell's extent (the far field a uniform layer); to 80 m,
  faded over the last 20; lit by the traced light like the dust; none in a cutscene's frame. Unit tests: the bits, the layer, the
  wisps' floor, the strength. Rows `mist-rows.txt` (Snowfield, the Road, the High Wall).
- `build-a7s` (the reviews' fixes, `eb567345c`) was still running its tests when I began editing `native/` for F3 (03:01, against
  the rule that forbids it): it is not used; the next build carries both.
- The step review (fresh Opus, high, `108aeec20..92fa7b8dd`): H1 the parity check could not read a negative constant
  (kRtFogMistLo): fixed (`afb962273`). M1 the second octave's wind swizzled (rising 0.48 m/s): fixed, the swizzle after the wind.
  M2 a ground ray for every slice, past the reach and hidden: now only within the reach and not in a hidden cell. M3 the ground ray
  from the raw cell centre (a floor's cell read 12 m, no mist where it should be densest): now fog_density's origin and its own-plane
  rule (FogCellOrigin, FogOnOwnPlane), so gb0 and depth are required with the mist. L2 the traced-mode guard: added. L3 the wind in
  kRtFogWindDirection's direction (0.6 m/s); the ground distance still traced twice with rt-fog-ground (a test flag's cost). L1 the
  openness barrier and read kept with the mist alone (harmless, the dust's loop reads it). Fixes in `b3954e490`.
- The fixes' review (fresh Opus, high, `afb962273..b3954e490`): no High. M1 a hidden cell (at its column's centre pixel) had no
  mist, so holes behind thin occluders: now traced from its centre. M2 the grains' cheap reject (3 sigma) cut inside the cut's reach
  (3.32 sigma): now 3.4 sigma plus 1.3 times the path. L1 past 8 taps the spacing exceeded a sigma: each Gaussian widened to the
  spacing. L2 the wind test now pins the speed (0.6 m/s) and the sense. L3 left (the ground ray twice with rt-fog-ground, test
  flags only). Fixes in `b04bc4e98`, `build-a7w` failed at its last test: `rt_scene_test.exe` printed its
  PASS line, then exited non-zero (a teardown fault, its code not kept, during lane B's run); the same exe rerun twice at 03:33
  returned 0 (INFERRED: a transient fault, not the code).

- The second fixes' review (fresh Opus, high, `b3954e490..b04bc4e98`): no High. M1 a hidden cell traced from its centre leaked mist
  behind walls and still left holes under a floor; M2 its ray cost: now no ray, the column's last visible cell's layer carried on (1
  before any). M3 the reject ignored the widened sigma: now 3.4 widened sigmas. M4 a widened tap was brighter (its energy x
  (wide / size)^2): each tap dimmed by size / wide. L1 the 1.3 x path margin's comment says it is an estimate; L2 the test's message
  names the wind. Fixes in `310048619`, build `build-a7x` (superseded).
- The third review (fresh Opus, high, `b04bc4e98..310048619`): H1 the dimming size / wide kept wide / size times the energy (a
  near grain about 3 times too bright): now (size / wide)^2. M1 a hidden cell copied the occluder's own height (a notch under a
  raised branch, a band over a drop beside a parapet): now its own height over the ground altitude the column's last visible cell
  found, no ray. L1 a column with no visible cell (the surface nearer than slice 0) took the full layer everywhere: now the
  camera's own ground ray, once. L2 rt_fog.h's comments. Fixes in `b1bd5d896`, build `build-a7y` (the grains' run fg4).
- The fourth review (fresh Opus, high, `310048619..b1bd5d896`): no High. M1 a hidden cell under the carried ground (the centre ray
  past a lip, or a parapet's top read as ground) took the full layer to the reach, a band over a drop: now the distance up or down
  to that altitude, so the band past an edge stays about H under it. M2 the comment claimed an occluder's height was never copied
  (its top is): corrected. L1 the cut relative to an unwidened peak rimmed a near, fast grain's streak: the cut scaled by the
  tap's dimming too. Fixes in `90654ec72`, build `build-a7z` (the mist's run).
- Runs (RUN from the coordinator 03:40; 03:46-04:32, borderless, 0 failed walks each): `i144-fg4` (the grains v3, `build-a7y`,
  `grains-v3-rows.txt`: the Chapel and the Irithyll Dungeon, the character inside, `-LookSweep 2,-300,2 -Film 15`); `i144-fm2`,
  `i144-fm1`, `i144-fm0` (`build-a7z`, `mist-rows.txt`: mist strong, mist, none; `-Film 12`; `"mist":2`, `1` in the journals).
- The grains v3 (OBSERVED): `tranche-6/dust/film-grains-v3-chapel.mp4`, `film-grains-v3-dungeon.mp4` (12 s, crf 20) and
  `trails-grains-v3.jpg` (the command beside it): curved tracks in both dark interiors, small and soft at full resolution; the red
  rising streaks by the fire are DS3's embers. Sent to Thomas 04:45 for his word (not a default).
- The mist v1 (OBSERVED, `tranche-6/mist/sheet-mist-*.jpg`, `mist-luma.tsv`, the films `film-mist-fm1-*.mp4`, `film-mist-fm2-*.mp4`):
  the whole picture's luma +1.5 (mist) and +3 to +4 (strong) at Snowfield and the Road, +4 and +10 at the High Wall (its middle
  band +18 strong); no wisp readable in the stills; the frames 5 s apart differ more with the strong mist at the High Wall (6.1
  against 1.5, the lower half's mean). At the High Wall's film, froxel-sized steps along the walls' edges in both mist arms, none
  without. Not the « clear effect » D-0339 asks. The steps' cause (INFERRED, from the code): the layer of the cell holding the
  visible surface was taken from the column's centre pixel's surface point, so each froxel column on a wall had its own height.
- The mist v2 (CODE, `ea1bd2a7d`): the layer from each cell's own centre raised half its extent (a floor crossing the cell reads 0),
  whatever the column sees; twice the amount (0.03 a metre); the wisps' floor 0.1 and 6 m. To build after lane B's measure.
- The mist v2's step review (fresh Opus, high, `340945dfd..ea1bd2a7d`): H1 the lift was the cell's largest extent (its depth along
  the view, up to 7 m), so a deck or a ceiling above the cell read as its ground: now the cell's vertical half-extent from its
  eight corners. M1 a floor in the cell's lower half did not read 0: the ray from the cell's top less twice that half-extent. M2,
  L1 comments. Left: L2 every cell within the reach traces its ray, hidden ones too (the field's smoothness; a test flag's cost);
  L3 two ground rays a cell with rt-fog-ground as well (test flags only). Fixes in `4978dd2cc`.
- The mist v2's runs (« PC libre » 05:28, lane B done; `build-a8a`, `4978dd2cc`; 05:36-06:04, borderless, 0 failed walks): `i144-fm4`
  (strong) and `i144-fm3` (mist), `mist-rows.txt`, `-Film 12`; `i144-fm0` the control. OBSERVED (`tranche-6/mist/sheet-mist-v2-*.jpg`,
  `mist-v2-luma.tsv`): the whole picture's luma at arrival 47.8, 51.4, 56.8 at the Road (none, mist, strong), 67.1, 74.5, 81.1 at the
  High Wall, 161.2, 163.2, 165.8 at Snowfield: a modest haze, not yet the « clear effect » D-0339 asks. Froxel steps remain along
  near edges (the High Wall's stone blocks, the Road's left tree in strong), with v2's layer taken per cell, so the column's surface
  was not their cause. The next cause (INFERRED, from the code, not shown): `fog_light` drops the light of cells behind the visible
  surface, and a background pixel at a near object's edge samples those cells; the test: `rt-fog-no-cull` (every cell traced).
- The grains v4 (CODE, `f310ec99e`; Thomas 05:39, cmsg_01WS3kM3ZoUH1zM6HanT1et6Ddtta59sN5RDnjnrkQobc3: « beaucoup moins flous, plus
  denses et compactés, et augmenter leur nombre »; the coordinator's relay of his « Yes, on est d'accord »: hundreds of tiny sharp
  points, lit only in a beam or by a flame): the fine arm's own 10 cm cubes (15.6 times as many as v3's 25 cm), walked to 4 m in at most
  128 steps, a fade over the last metre; no blur (one sharp tap), a defocus x2 only within 0.5 m; size 0.5 px; clouds of 5 cubes
  (0.5 m), 0.55..0.7; the beam gate 4..16 times the ambient; the brightness floor 0.25 + 1.5 u^12. Levels 0 to 2 unchanged.
- The grains v4's step review (fresh Opus, high, `edae8bb29..f310ec99e`): no High. M1 the fine arm's motion halved in metres (the
  clouds' sink counted in nodes, now 0.5 m; the eddies' amplitude halved, their rates unchanged), unannounced: the sink 0.16 node/s
  (8 cm/s kept), the swirl rates doubled (about 6 cm/s kept). L1 the blur's set-up still live at a blur of 0: one tap computed
  directly. L2 the walk's bound tested along one axis only: now `steps >= ceil(sqrt(3) reach / cube) + 3`, said in its message.
  L3 stale comments, corrected. Fixes in `fb46d5775`, build `build-a8c`.
- F7 a default (D-0339's amendment, Thomas 05:53, cmsg_01WS3kM3ZoUH1zM6HanT1et6DWx691H6HCEqUQfVgdgmua, « Oui par défaut »): DS3's
  Contrast wherever the traced fog is; `no-rt-fog-contrast.flag` the way back (a bounded run's test tool); `e39833d42` (the
  decision), `d39da7ba3` (the code), build `build-a8d`.
- Runs (the coordinator's « PC libre » 05:28 then its RUN for the grains v4 and the no-cull test; 06:04-06:31, borderless, 0 failed walks):
  `i144-fg5` (the grains v4, `build-a8c`, `grains-v4-rows.txt`: the Chapel, the Grand Archives' hall), `i144-fg6` (the Irithyll Dungeon
  facing the bonfire, `grains-v4-dungeon-rows.txt`, `-LookSweep 1,-300,2 -Film 15`), `i144-fm5` (`build-a8a`, `mist-rows.txt`,
  `rt-fog-mist-2,rt-fog-no-cull`, `-Film 12`). « PC libre » 06:31.
- The grains v4 (OBSERVED, `tranche-6/dust/film-grains-v4-*.mp4`, `trails-grains-v4.jpg`, `trails-grains-v4-dungeon.jpg`; the trails'
  command the v3's, `trails-grains-v3.txt`, for the runs named in the sheets): the Archives' hall, hundreds of sharp points in the
  sun's beam (490 347 pixels above 8 in the trails against 180 613 for v3 at the Chapel); the Chapel, few; the Dungeon, almost none
  (59 810, most the character's outline and DS3's embers). Sent to Thomas 06:19 for his word (not a default). The Dungeon's cause
  (INFERRED from the picture, the character's and the sword's heights against an assumed 43 degrees of view): the bonfire 4 to 5 m
  from the camera, past the fine reach of 4 m, the grains filling only the space between the camera and the character.
- The no-cull test (OBSERVED, `tranche-6/mist/crop-nocull-highwall.jpg`, frame 390, crop 960x540 at 0,400; `crop-nocull-road.jpg` at
  0,200): the dark froxel-shaped patches along the High Wall's ivy and bush are there with and without `rt-fog-no-cull`: the hidden
  cells were not their cause (the INFERRED cause above refuted). The strong mist is a clear haze there (the crop's luma 53.1 none,
  85.8 strong, 97.8 strong without the cull). The next cause (INFERRED from the picture): the patches lie on foliage drawn forward
  (wind-moved, after fog_apply), which takes DS3's own fog record, not the traced fog's mist; the test: `rt-fog-forward` with the
  strong mist (run `i144-fm6`).
- The grains v5 (CODE, `3a7139ab5` and its reviews' fixes to `8188decdd`): the fine arm walks two bands, its 10 cm cubes to 4.5 m and
  20 cm cubes from 4 to 10 m; each 20 cm cube keeps the mote of one of its eight 10 cm sub-cubes (`FogMoteKept`), the same mote the
  near band draws, so a kept mote crosses 4 m unchanged and the others fade out over 3.5..4.5 m; where a grain's footprint
  (`RT_FOG_MOTE_FOOTPRINT`, 3.4 sigmas) passes the 5 mm a swirled mote keeps from its cube's faces, a cube visited also takes the
  motes of its face, edge and corner neighbours on the sides the ray passes near, and a mote counts only from the cube whose stretch
  of the walk holds its nearest ray point. Levels 0 to 2 unchanged.
- The grains v5's step reviews (fresh Opus, high; ranges from `d39da7ba3`): first (`..3a7139ab5`) no High; M1 a hard seam at 4 m
  (two independent fields, the v4 fade gone), grains popping: the far field made a subset of the near one (`2c9219db9`); L1-L3
  comments. Second (`..2c9219db9`) no High; M1 past 4 m the footprint passes the 5 mm margin, the walk clipping a grain on one side;
  L1 hashes before the share's test; L2 a density claim; L3 a stale comment; L4 the pick untested (left: no CPU twin). The fix
  ended the tail at the margin (`e75f4b4af`). Third (`..e75f4b4af`) no High; M1 that clip made far grains blink between pixel
  centres (5 mm under half a pixel's diagonal at 10 m): replaced by the neighbours' test (`16e3a4ead`); L1 a width; L2 the dead
  blur branch (noted in its comment); L3 the pick untested (left). Fourth (`..16e3a4ead`) H1 one face an axis only, a grain lost
  when the ray passes near both: both faces; M1 the near band clipped below the seam but not above: the test in both bands
  (`6a591c3dd`); L1 the cut and focus assumptions, asserted; L2 the walk bound off by one, exact now; L3 a rounding at an edge.
  Fifth (`..6a591c3dd`) no High; M1 edge and corner neighbours missing: added (`0db64893e`); L1 the defocus assumption, asserted;
  L2 the cut and footprint literals, named with twins; L3 the test's message; L4 work before the ownership test, reordered.
  Sixth (`..0db64893e`) no High; M1 the owner found by a floor that could disagree with the walk at a face: the walk's own
  interval [t, leave) (`8188decdd`); L1 27 candidates with skips: per-axis loops. The seventh on `8188decdd` running.
- Run `i144-fg7` (the coordinator's « PC libre » 06:50; `build-a8e`, `0db64893e`, the sixth review's fixes not in it; 06:59-07:03,
  0 failed walks; `grains-v4-dungeon-rows.txt`): OBSERVED (`tranche-6/dust/film-grains-v5-dungeon.mp4`,
  `trails-grains-v5-dungeon.jpg`): grains now in the Dungeon past the character, a swarm along the far wall and clouds to the
  left (98 304 pixels above 8 against 59 810 for v4); round the bonfire still few.
- The seventh review (`..8188decdd`): no High, no Medium; L1 a comment, L2 the footprint under a cube's extent noted, L3 the
  levels' reach within the far one, L4 no motion blur: asserted (`a6f9a74e0`). The sixth and seventh reviews' fixes are not in
  `build-a8e`: the next build carries them.
- Run `i144-fm6` (the coordinator's RUN; `build-a8e`, `mist-forward-rows.txt`, `rt-fog-mist-2,rt-fog-forward`, `-Film 12`; 07:03-07:07,
  0 failed walks; `tranche-6/mist/crop-forward-highwall.jpg`, `film-mist-fm6-highwall-forward.mp4`). `rt-fog-forward` was REFUSED at
  startup (the journal's native_test_flag row: the place's reference, D-0335's default, refuses it). The run tested nothing about the
  foliage. Its patches looked less marked than fm5's, a difference not explained (another build, F7 a default, the moment filmed).
  I first told Thomas the tool had removed them, then corrected the message (06:08). Lesson: read the journal's flag rows before
  crediting a tool with an effect.
- Where the patches can come from (CODE, read after fm6): fog_apply, which carries the dust and the mist, is drawn in the deferred
  composite (scene_pass_lighting.cpp, EncodeRtFogApply); the forward rows are drawn after it with DS3's constant fog record, so
  they never take the mist (and `rt-fog-forward` would change only that record's colour, not add the mist). Two hypotheses remain,
  with two failed fixes behind them (the column surface, the hidden cells), so an RCA: A, the patches are forward-drawn pixels
  without the mist; B, cells whose ambient samples were all voided keep a count of 0 and add extinction without light. The test
  (no build, `build-a8e`, the High Wall, strong mist): `rt-fog-view-2` (fog_apply's view replaces each deferred pixel by its
  transmittance, so whatever keeps its normal colours is drawn after, forward) and `rt-fog-view-6` (the cells' counts; black blocks
  at the patches for B).
- The optimisation pass (12.1's close; a Sonnet reader over `main...HEAD -- native`, then my edits `95a554d81`): no per-pixel
  duplicate worth a change. Removed: the grains' motion-blur arm (unreachable, its constant 0 since v4) with its constants, C++
  twins, parity pairs and test lines; fog_solve's count read once a cell (three reads before); `RtFogDustVolumeOn` for an expression
  written twice. Kept, needed: the full-size HDR copy F7 reads each frame (fog_apply blends into that target), fog_sky's second ray a
  direction (SkyRadiance traces the forward instances only), levels 0 to 2 of the grains (their test flags, Thomas's to drop).
  Its step review (fresh Opus, high, `eafacd263..95a554d81`): no High, no Medium; L1 FogMotes' header comment still named a blurred
  weight, L2 the helper split RtFogDustMode from its comment: both fixed (`5d5bf74fd`).
- Runs `i144-fm7` (`rt-fog-view-2`) and `i144-fm8` (`rt-fog-view-6`) (the coordinator's RUN; `build-a8e`, `mist-views-rows.txt`,
  strong mist, 0 failed walks; `tranche-6/mist/crop-view2-highwall.jpg`, `crop-view6-highwall.jpg`): OBSERVED, under view 2 the
  foliage turns to its transmittance like every deferred pixel (A REFUTED: the patches are not forward rows); under view 6 the
  cells at the patches hold normal counts (B REFUTED). The patches are a lack of in-scattering in froxel-sized blocks shaped like
  the foliage, the transmittance normal, stable in time.
- Third fix (`bba9619a9`, CODE): fog_light's sample point, when the surface lies inside the cell, drawn anew uniformly in depth in
  the cell's visible part (it was pulled to the surface). Run `i144-fm9` (`build-a8g`, strong mist, the High Wall): OBSERVED, the
  patches unchanged against fm6 (frame 390, the same blocks and lumas). A third failed fix; kept as harmless without a measure
  on the default views, wrongly: it was on by default and changed the default fog's light (d3 below), removed `1ad9ffc49`. The RCA goes on from the light the cells hold: views 3 and 4
  (the means' sun and ambient parts at the pixel's depth) at the High Wall, no build; a column-sharp lack points at the column's
  set (FogColumnSet: Col0 and the record taken from the column's centre pixel), a cell-sharp one at the cells' light near the
  leaves.
- The grains v6 (Thomas 06:34 to 06:38: more motion, smoother, the wooden interiors like the Archives alone; code `bba9619a9`,
  `8057ebac4`, review fixes `cd1ba8825`, `6aa4928e5`): a place gate, the grains only where a ShadowParam key's area is in
  `kRtFogMotePlaces` (the Grand Archives, 3401); drift 20 cm/s, eddies x 1.5; the fine grain 0.7 px, a slower shallower twinkle,
  slower clouds, wider fades. Its step review (fresh Opus, high): M1 the size change raised the grains' energy x 1.44 (the size
  reference to 0.5 keeps v5's); Lows answered in comments, the salt in the registry, the new statics in the thread-affinity
  allow-list; L4 (a pop at the place's edge, the openness carried) left: the edge is a door, one frame's change.
- Run `i144-fg8` (`build-a8g`, the Archives' library teleported, the Chapel as the control): OBSERVED, no grain anywhere; the
  journal's place rows read false in the library, its key area 134010000. The keys hold 1AABBxxxx, not AABBxxxx: the gate now
  reads (area / 10000) mod 10000 and refuses cutscene areas (2xxxxxxxx) and the empty key (`6aa4928e5`, rt_scene_test's cases).
  Lesson: check a value's format in the journal before gating on it.
- Run `i144-fg9` (`build-a8h`, `6aa4928e5`; 08:13-08:21, 0 failed walks): OBSERVED, the place rows true in the library (key area
  134010000), false at the Chapel (135000000); film `tranche-6/dust/film-grains-v6-archives.mp4`, `trails-grains-v6-archives.jpg`
  (87 181 pixels above 8 in the Archives). Thomas (07:36): « On voit rien », then « Ben faut juste eclairer, la zone est dans le noir »:
  the shot was in the library's dark; the same code to be filmed in the lit hall (`grains-v6-lit-rows.txt`, its window's beam).
- Runs `i144-fm10` (`rt-fog-view-3`) and `i144-fm11` (`rt-fog-view-4`) (`build-a8h`, the High Wall, strong mist; 08:22-08:31, 0
  failed walks): OBSERVED, the means' sun part (view 3) bright and even at the foliage, the ambient part (view 4) with no block at
  the foliage (its steps along the far wall's edge are the column records' weights, DS3's own law). The cells' light is not the
  cause; the light the mist takes from it differs from the means' in one factor, its Col0, taken from the column's centre pixel's
  set (fog_solve), where fog_apply takes the pixel's own. INFERRED: a column whose centre pixel is a branch takes the branch's set's
  Col0 for all its cells (the blocks cover the wall between the branches).
- Trial `8e6840818` (the brightest Col0 of nine pixels over the column, views 9 and 10; `build-a8i`, not run). Its step review
  (fresh Opus, high): H1 the brightest of nine is not stable (one bright-set sample makes a bright block, nine chances a column);
  M1 the cause unmeasured, stated as fact in a comment; L1 view 8 twice in the stale list; L2 to L5 comments. Answered by
  `05447c126`: the medium's Col0 is one for the view, fog_sky's mean of the Col0 of the surfaces at fog_place's 32 x 18 grid,
  smoothed as the sky (1/16 a frame, whole on a cut), at the sky buffer's bytes 64 to 79, journaled in
  native_rt_fog_reference (`medium_col0`); the comment says INFERRED; the Lows fixed. M1's default change: the medium is drawn only
  under the dust's, the mist's or the grains' flags (none a default), so no default picture changes. The test: views 9 and 10 and
  the strong mist's picture at the High Wall (`mist-col0-rows.txt`).
- An overlap (08:39): the coordinator's « RUN » reached me before its « STOP » (lane B's start check, 08:39 to 08:42); fg10 started at
  08:39:41, two seconds after lane B's check. Its controller stopped by itself (code 6, 08:39:55) before launching anything: the
  game open at 08:39:53 was lane B's (its backups 08:39:52, mine 08:39:54). I stopped my runner (08:40:30) and restored nothing (the
  save had moved since my copy: lane B's restore by hash owns it); told the coordinator.
- The view-wide Col0's step review (fresh Opus, high, `6aa4928e5..05447c126`): no High. M1 the medium's light changes with no capture
  yet (the view-dependent pumping a window's surfaces could give, to measure on a camera sweep): the runs fm12 and fm13 are that
  capture; M2 Run-StartupTrace refused rt-fog-view-9 and -10 (its pattern and its stale list stopped at 8): fixed `64bb8aeb1`. L1 a
  non-finite mean could be stored, L2 a cut with the medium off kept the old value, L3 two journal comments swapped, L4 the sky
  buffer's layout in comments: fixed `d8593922d` (`build-a8k`).
- Runs (the coordinator's RUN 08:52; 08:59-09:12, 0 failed walks, every restore ok). fg11 refused at its start: my aborted fg10 had
  left its placement file in `build-a8h` (`display-screen.txt`, 08:39:41, no run using the folder); removed, then `i144-fg12`
  (`build-a8h`, `grains-v6-lit-rows.txt`, the hall's beam): OBSERVED, the place true for the whole film (false only after it); the
  grains fill the beam (`tranche-6/dust/film-grains-v6-archives-lit.mp4`, `trails-grains-v6-archives-lit.jpg`: 935 997 pixels
  above 8 against the library's 87 181); sent to Thomas, his verdict waited.
- `i144-fm12` (`build-a8k`, `rt-fog-view-9`, the High Wall, strong mist): OBSERVED, the Col0 of the column centre's set near black in
  every column whose centre pixel is foliage, in the patches' blocks exactly (the hedge, the bushes), the character's columns
  blue: the RCA's cause CONFIRMED (frame 390 against fm9's). `i144-fm13` (`build-a8k`, strong mist, the view's Col0): OBSERVED, the
  patches gone, the mist continuous over the foliage (`tranche-6/mist/sheet-mist-col0-highwall.jpg`,
  `film-mist-fm13-highwall.mp4`; the crop 480 x 300 at 900,400 frame 390: luma 105.9 fm9, 107.8 fm13, `crop-col0-highwall.jpg`);
  the journal's medium_col0 about (1.35, 0.85, 0.66) once written. Not measured: the view-dependent swing the step review's M1
  names (no camera sweep in fm13) and the grains' light under the view's Col0 (fg12 ran `build-a8h`). The mist's level (strong,
  normal or off by default) asked of Thomas.
- The final mist sheets (the coordinator's RUN; `build-a8k`, `mist-rows.txt`; 09:14-09:52, 9 runs, 0 failed walks, 0 faults,
  every restore ok): `i144-fm14-*` the current default, `i144-fm15-*` `rt-fog-mist`, `i144-fm16-*` `rt-fog-mist-2`, beside the
  original `i144-s4e-*-orig`; `tranche-6/mist/sheet-mist-final-{highwall,road,snowfield}.jpg`, the lumas (Rec.709 of the 8-bit
  frame, still `stay` / `sweep-2-2`, original, default, normal, strong) in `mist-final-luma.txt`: the High Wall 64.8 / 66.4 / 78.1 /
  93.1 and 70.9 / 75.1 / 79.3 / 81.6; the road 60.0 / 45.9 / 51.8 / 56.2 and 88.0 / 66.4 / 67.7 / 68.3; the snowfield 150.8 / 161.3 /
  163.6 / 166.6 and 128.7 / 145.9 / 147.8 / 150.5. OBSERVED: the mist lifts the picture where the eye stands in it (the High Wall
  +12 and +27 at `stay`), little in the distance shots. Sent to Thomas for the level.
- The level's two changes, ready, for Thomas's word only (not in this branch): `claude/a-i144-mist-normal` (`0935af159`) and
  `claude/a-i144-mist-strong` (`803e314fb`), on `3f3125ee5`: `kRtFogMistDefault` 1 or 2 wherever the traced fog is (none in a
  cutscene's frame, as RtFogDustMode already does), `rt-fog-mist.flag` and `rt-fog-mist-2.flag` pick a level, `no-rt-fog-mist.flag`
  the way back (the runner's pattern and stale list, the module's stale-flag rows). Not built: the chosen one is merged, built and
  start-checked at the close.
- Run `i144-d3` (the coordinator's RUN; `Run-I144Fog -Part d35d`, `build-a8k`, 09:52-10:12, 7 runs, 0 faults, every restore ok;
  `tranche-6/medium/d3/sheet-d35fix-*.jpg`, `d35fix-luma.json`; `Make-I144D35Sheets.py` now takes a borderless run whose client fills
  the shot from its corner, the old arms' title bar still in their frames, so the comparison is near, not exact). The whole frame's /
  upper half's luma, against `i144-d2`: the Road 46.2 / 39.0 (47.4 / 42.5), its back 57.7 / 63.0 (57.1 / 61.5), Irithyll 89.8 / 103.5
  (91.5 / 104.0; its lower half 76.1, D-0320's 75.3, the original's 70.9), its back 69.1 / 70.2, the Cathedral 29.7 / 27.1 (30.3 /
  28.9), Farron 34.2 / 31.7 (36.1 / 34.7: the doorway grey, no cyan). OBSERVED: Firelink 64.1 / 62.7 against 44.8 / 33.7, a bright
  cyan veil over the shrine, the place's reference cyan (`native_rt_fog_reference` place_d 0.050 / 0.437 / 0.770 against 0.019 /
  0.012 / 0.012 at d2, lv1 and s4f). CODE: the cells' means come from fog_light and fog_solve alone; fog_solve's default path is
  unchanged since `cada3c055`, fog_light's differed by `bba9619a9`'s redraw only, on by default: removed (`1ad9ffc49`, fog_light as
  before it); INFERRED the cause, a Firelink run on the new build to confirm, with F7 off as a control (`Run-I144Fog -Part firelinkc`).
- Run `i144-br5` (`-Part bridgem2 -Only i144-br5-peak-bridge-d36`, `build-a8k`, 10:12-10:16, 0 faults, restore ok): the frame's
  ffmpeg YAVG at steps 8 to 14 (the old runs under their 32-row title bar, br5 whole): 138.7 / 179.5 / 167.6 / 146.7 / 133.7 / 136.0 /
  136.9, `i144-brm4` 139.6 / 178.1 / 167.3 / 146.9 / 133.4 / 136.5 / 139.7, the original 110.7 / 170.5 / 167.7 / 149.2 / 126.5 / 119.8 /
  108.9. OBSERVED: the bridge's milky bottom unchanged (steps 13 and 14, +16 and +28 over the original), still open.
- main (`549937629`, 12.3 T4 and T5a) merged for the close (`be22d9a76`): the plan key's bit 34 went to T4b's glass, F7's lit copy
  keyed by its declaration `rt_fog_lit` alone (made exactly when the copy runs); rt_scene_test's constants rows (effects at 832, path at
  848); Run-StartupTrace's flags united. The merge left the path's water and glass layers calling FogEval without F7's luma: the
  build `build-a8l` failed at dxc (`be22d9a76` and `1ad9ffc49` do not build); fixed `b0b03f16d` (FogContrastLuma, the colour arrived at
  the virtual point), `build-a8m` 186 PASS. Its step review (fresh Opus, high, the merge's resolutions, `1ad9ffc49`, `b0b03f16d`): no High,
  no Medium; L1 the two commits that do not build (recorded here; HEAD builds); L2 three comments still naming bit 34; L3 the path's luma
  not held to the lit copy's half-float range: L2 and L3 fixed `f7ef6f5ce`. Left to lane B: path_water returns `max(arrived,0)` without
  path_crystal's 65504 clamp (an inf into its target past half-float range, the review's note; not measured).
- Run `i144-flc1` (the coordinator's RUN 10:52; `Run-I144Fog -Part firelinkc`, `build-a8n` = `f7ef6f5ce`, 10:53-10:58, both restores ok):
  the default (`-d36`) place_d 0.0174 / 0.0112 / 0.0118, the frame's / upper half's luma (Rec. 709, three holds) 44.7 / 32.6 (d3 64.1 /
  62.7, d2 44.8 / 33.7); without F7 (`-nc`) 0.0180 / 0.0115 / 0.0119, 45.0 / 33.3. OBSERVED: Firelink back to d2's; the redraw's
  removal the cause CONFIRMED (the place's means are F7-free: -nc the same). F7 itself moves this view by 0.3 to 0.7 in luma.
- The final review (fresh Opus, xhigh, `main...f7ef6f5ce`): H1 Firelink's default unmeasured on the new build: answered by `i144-flc1`
  above. M1 F7 withheld in cutscene frames (RtFogDustMode clears kRtFogContrast) while the traced fog serves them, and LOG D-0339's
  « none in a cutscene's frame » is not in Thomas's words: left, for Thomas (a cutscene in both arms first); the RESULT's « wherever
  the traced fog is » means play. M2 the grains' place one map id (`kRtFogMotePlaces` 3401, D-0161): left behind `rt-fog-motes`, to
  settle before the grains are offered as a default. M3 this merge does not meet D-0339's close: answered, recorded as a 12.1
  checkpoint merge (STATE), the grains off (the mist since a default on Thomas's word, below). L1 F7 in the path's layers not captured (rt-path.flag only): left. L2 the
  lit copy also runs on a frame the composite fog serves: accepted (one plan per frame state). L3 the dust and mote stores and
  FogMotes' sum not held to 65504: left behind their flags, a named limit. L4 no refusal row for no-rt-fog-contrast under no-rt-fog,
  the retired rt-fog-contrast and rt-fog-motes-bold without retired rows: left. L5 fog_sky's openness counts skinned instances as
  roofs (FogCovered skips them): left behind the dust and motes' flags. L6 `rt_fog_dust_now_` holds every proposal bit: left (a
  name). L7 the superseded mote levels 0 to 2: to retire once Thomas picks the grains. L8 stale records: the dust's openness
  bounds, F7's flag text, the film after a cutscene's end: fixed in the records (and rt_scene_test's comment, a comment only).
- Run `i144-fm17` (the coordinator's RUN; `Run-I139Tour -RowsFile mist-col0-rows.txt`, `build-a8n`, `rt-fog-mist-2`, the High Wall,
  10:59-11:03, 0 faults, 0 failed walks, restore ok): the crop 480 x 300 at 900,400 frame 390 luma 107.7 (fm13 107.8, fm9 105.9 with
  the patches); OBSERVED: no patch over the foliage with `bba9619a9`'s redraw removed (`tranche-6/sheet-fm17-highwall.jpg`, fm9 / fm13 /
  fm17).
- The mist's level (D-0339, LOG 2026-12-06): Thomas 11:04, « Oui normal mais elle reste fine et faible », « Dans son aspect », 11:05
  « Elle est trop fine justement, c'est encore la même que le jeu original. L'éclairage par contre me convient »: the normal level a default (`da8ff3f34`, `claude/a-i144-mist-normal`'s change taken whole with
  the decision cited; `claude/a-i144-mist-strong` to delete), `no-rt-fog-mist.flag` the way back; none under `rt-fog-identity`
  (its step review's M1, `89d8e4102`). `i144-fm14` to `fm16` ran on `build-a8k`, with `bba9619a9`'s redraw (on by default there, removed
  since): the default mist on the final code is filmed in `i144-fm18`: `build-a8q` (`de64794ac`), `mist-rows.txt`, no mist flag,
  11:33-11:45, 3 runs, 0 faults, 0 failed walks, every restore ok, `"mist":1` in each journal's `native_rt_fog` row. The lumas
  (`tranche-6/mist/sheet-mist-default-fm18.jpg`, `mist-default-fm18-luma.txt`, reader `tranche-6/mist/Make-I144MistSheet.py`; still `stay` /
  `sweep-2-2`, original, fm14, fm15, fm18): the High Wall 64.8 / 66.4 / 78.1 / 78.9 and 70.9 / 75.1 / 79.3 / 77.6, the Road 60.0 / 45.9 / 51.8 /
  50.6 and 88.0 / 66.4 / 67.7 / 67.2, the Snowfield 150.8 / 161.3 / 163.6 / 163.8 and 128.7 / 145.9 / 147.8 / 147.9. OBSERVED: the final
  default within 1.7 of fm15's at every still, no patch; the level Thomas chose is the one shipped. Its cost as a default (the dust's volume made every play session, FogMistSigma's ray a cell within 80 m, fog_sky's
  medium grid) is not measured: the « test flag's cost » of the mist v2 review's L2 and of F3 no longer holds. Next (12.1's first step
  in the next thread): a mist with a visible matter of its own, unlike the original's (contrasted wisps, a density varying in space, a
  denser layer on the ground), without the strong level's milky far veil; its light kept.
- The grains v6 (`dust/film-grains-v6-archives-lit.mp4`): Thomas 11:00 « C'est dehors », then 11:03 « Sinon oui c'est pas si mal
  autrement »: the look kept. Thomas then (11:07) « Peut être que le fil n'a pas les bonnes coordonnées pour se téléporter », and the
  library's point outdoors too by his eye: the view points (`grains-v6-rows.txt`, `grains-v6-lit-rows.txt`) may stand outside the Archives, and
  `rt-fog-covered` may also let an open view through; both open. Left for the next thread: true interior points of the Archives (a
  thread puts DSMapStudio to use for them, Thomas's yes for the unpacked copy), then the cover test checked there and tightened if it
  still lets the sky in (a shorter roof distance, several upward rays); the grains stay behind their flags.
  The first half settled 2026-12-06 (D-0340's thread): the old « hall » (341000_0000) is in the courtyard by geometry (sky 0.09);
  the « stair » (341000_0100) reads inside by geometry alone (sky 0, walls 24), not rechecked in game against Thomas's « outdoors »;
  three interior points checked in game instead, in LIVE-RUN-NOTES « Interiors by geometry ».
- The mist default's step review (fresh Opus, high, `d8ec01633..da8ff3f34`): M1 `rt-fog-identity` took the mist (its reference no
  longer DS3's amounts): fixed `89d8e4102` (none under the identity, a refusal row). M2 `rt_fog.h`'s comment read Thomas's words as a
  rule to keep the mist thin: fixed `89d8e4102` (the LOG corrected in `6c9342767`). L1 a level flag beaten by `no-rt-fog-mist`, and
  `no-rt-fog-mist` under `no-rt-fog`, without a row: fixed (one row each). L2 comments still naming the mist a flag's: fixed. L3 every
  play session pays for the dust's volume, unmeasured: recorded above (the cost not measured). L4 `rt-fog-mist.flag` now the default's
  level: said in the comments. The fixes' step review (fresh Opus, high, `6c9342767..89d8e4102`): no High, no Medium; L1 the lower
  level beaten by the higher without a row, L2 `no-rt-fog-mist` under the identity without a row, L3 « the identity keeps DS3's
  amounts » untrue beside the dust and motes it lets through (the reason now « a test arm without the mist »), L4 two comments
  without the identity's case: all fixed `de64794ac`, `build-a8q`.
- The integrity review (fresh Opus, `main...d8ec01633` with `da8ff3f34`): no High. M-1 runs measured on builds with `bba9619a9`'s redraw
  (`build-a8g` to `a8k`: `i144-fm9` to `fm16`, `fg8`, `fg9`, `fg12`, `br5`, `d3`) while the RESULT called fm14 « the current default » and
  sent its sheets for the level: answered, those runs carry the redraw (named here), the level's pictures were Thomas's choice on them,
  the default mist on the final code filmed in `i144-fm18`; `d3`'s views other than Firelink (`i144-flc1`) and `br5`'s bridge stand on
  `build-a8k` only (the redraw moved the cells' light everywhere it drew, not only at Firelink: the Road 47.4 / 42.5 to 46.2 / 39.0,
  partly the framing, L-1). M-2 the mist's cost as a default excused as a test flag's: answered above (not measured, a named limit,
  Thomas's quality first). L-1 the sheet reader takes borderless runs beside windowed ones: stated (« near, not exact »); d3's 1 to 3.5
  luma deltas against d2 are within that framing and not read as an effect. L-2 the grains' trail counts are full-resolution pixels of
  max minus median above 8 over 3 to 7 s at 15 fps (not the stored ×4 960×540 image's), across places and lights without a grains-off
  control, embers and characters included; fg4 to fg12 also ran `rt-fog-dust-2` and `rt-fog-covered`: recorded here, the counts not
  read as the grains' alone. L-3 figures without a stored reader (the lava's cyan floor counts, `build-a7w`'s rerun, the mist sheets'
  scratch reader, the altar cloth's contrast within 0.08): left, the qualitative claims reproduced by the review. L-4 `kRtFogMotePlaces`
  one map (D-0161): left behind the motes' flags (the final review's M2).
- Merged into `main` as 12.1's checkpoint (`2c26a2ae3`, 2026-12-06 11:52; not D-0339's close): the launcher rebuilt (188 PASS), the start
  check `start-2c26a2ae3` passed (11:58, restored, `"mist":1`, `"contrast":true`); the disk rotation 2.5 GB (6 build folders, 180 raw frames).

### D-0339 F3 v3: the mist's matter, the fog banks (2026-12-06 afternoon; code `71b858944`, branch `claude/a-i144-matter`)

- Thomas (11:05): the normal mist « trop fine, c'est encore la même que le jeu original. L'éclairage par contre me convient »; he
  wants a visible matter (contrasted wisps, a density varying in space, a layer on the ground), not the strong level's milky veil,
  « le plus important, c'est le relief et le contraste ». Carte blanche (D-0334).
- Why v1 and v2 read as a veil (INTERPRETED, from the code and an offline mock-up): FogMistSigma is an exponential height profile
  over a thin noise floor; along a view ray at 1080p the froxels average a 6 m noise over cells of metres, so every column carries
  about the same optical depth and the eye reads a uniform haze whose only knob is its strength.
- The design, a third law in place of FogMistSigma's (FogBankSigma, rt_reflect.hlsl; its twin RtFogBankSigmaOf, rt_fog.h):
  - a ground layer whose top wanders between 0.3 and 1.5 m (0.4 to 1.8 before the step review's M4) (a 16 m noise in the plane, drifting with the wind), with a 0.3 m soft
    edge, broken into gaps by a 12 m noise and a 4 m detail (smoothstep -0.1 to 0.25: clear patches between banks), to 80 m (30 m fade);
  - sparse wisps up to 8 m (an exponential envelope of 3 m, capped from 4 m), a domain-warped 12 m noise flattened 1.8 in height and
    thresholded hard (0.18 to 0.40), from 8 m to 45 m away (none nearer than 2 m: standing inside a wisp whitened the whole picture in
    the mock-up), so nothing far turns into a veil (the wisps fade with their octaves' level of detail, the layer keeps its mean);
  - each octave faded to 0 where its lattice is not twice the cell's extent (no aliasing at the froxels' size);
  - each bank cell lit by its own J: the sun's share through a self-shadow of three steps along the sun (0.6, 1.8, 4.2 m), a two-lobe
    phase (g 0.55 and -0.15, 3:1, mean 1, divided by the fog's own phase so the sun's light stays the fog's), the sky's share dimmed by
    the matter above (two steps up, half the sky kept), albedo 0.9 over the dust's 0.8; the cell's stored light is the extinctions'
    weighted mean of the dust's and the banks' light;
  - only where fog_sky's openness says the place is open (the dust's closed/open bounds), never under the identity or without traced
    materials, never in a cutscene's frame (RtFogDustMode's rule).
- The flags: `rt-fog-mist-3` the banks (both mist bits, `0x60000000`), `rt-fog-mist-4` the bold arm (plus `0x80000000`: the layer 1.4
  times higher, the wisps' threshold 0.05, ×1.8). The default stays level 1 (Thomas's choice of 11:05 stands until his eye on a sheet).
- The mock-up (OBSERVED, offline, not the game): `tranche-6/mist/mist-v3-sim.py` with the game's 64³ noise rebuilt
  (`mist-v3-noise.py`), a synthetic terrain, the current mist beside v3: `evidence/I-0144/artifacts/tranche-6/mist/sheet-mist-v3-mockup.png`
  (the current mist a uniform veil, v3 banks and wisps with clear ground between). Not evidence of the in-game look.
- Checks: clangd 0 errors (rt_scene_test.cpp, rt_fog.h, scene_pass.h); dxc fog_solve exit 0; the constants' parity by a script (51
  names, equal, all in the build's checks). Build, step review and runs below.
- `build-a9a` (`71b858944`, cache-a3, -Jobs 4 during lane B's captures): EXIT 0, its unit tests passed (not run in the game).
- The step review (fresh Opus, high, `f41e0543f..71b858944`): no High. M1 the default no longer bit-identical (the weighted mix and
  the regrouped products ran on every dusty frame): fixed `39a347fe1` (f41e0543f's expressions, the mix under the banks only). M2 the
  wisps' octaves faded on the unsqueezed lattice (the height x1.8, the warp): fixed (faded on lambda / (FLAT (1 + WARP / WARP_LAMBDA))).
  M3 the ground clamped to the cell's bottom when the floor lies inside the cell (the layer cut with the pitch): fixed (FogGroundRayT,
  the floor's own height; FogGroundDistance's values unchanged). M4 the layer had no near fade (a bank under the camera veils the
  whole picture): fixed (faded in from 1 to 5 m, and lowered to 0.3-1.5 m tops). L1 the bold arm changes the wisps' coverage, not only
  a scale: kept on purpose (a fuller arm), said in the comments. L2 the openness is fog_sky's one value at the eye: named in the
  comment. L3 the tests' cap at d = 0 and no bold-top test: fixed. L4 the fine octave's 1.5 a bare literal: `RT_FOG_BANK_FINE_DRIFT`.
  L5 the top's edge thinner than the cell at range: fixed (at least half the cell's extent).
- The fixes' step review (fresh Opus, high, `71b858944..39a347fe1`): no High. M1 the edge widened by the cell's extent along the ray
  (up to 3.5 m at 80 m) and past the top, so a thin bank gained matter at range (+27 % at 50 m, +66 % at 80 m for a 0.3 m top) and rose
  to 2.7 m: fixed `e1a86e201` (the edge at least the cell's vertical half-extent hv, at most the top: the column's mass the top). L1 the
  squeeze bound assumed a gradient of 1 a lattice cell (the texture's p99 1.83, max 2.99; the height's squeeze up to about 2.8):
  fixed (`RT_FOG_BANK_WARP_GRAD` 2, the squeeze 2.88). L2 the edge's 0.5 a bare literal, its test loose: fixed (no factor; exact tests
  of the edge and of its clamp). L3 `std::max` unparenthesised in rt_fog.h: fixed. `build-a9b` stopped in its tests (superseded);
  the second fixes' review and `build-a9c` below.
- `build-a9c` (`e1a86e201`, cache-a3, -Jobs 4): EXIT 0, its unit tests passed (rt scene's fog banks among them); the runs' build.
- The second fixes' review (fresh Opus, high, `39a347fe1..e1a86e201`): no High; the shader, the twin and the parity correct. M1 the
  edge's clamp to the top not pinned (a test at the edge's middle, 0.5 whatever the edge): fixed (an exact value at 1.5 top). L1 a
  test wrote Top0 + Edge for 2 Top0: fixed. L2 WARP_GRAD called a bound (it is the 99th-percentile per-axis gradient, 1.82; the
  warp's Jacobian measured: spectral norm max 2.59, the height row 2.36, under the squeeze 2.88): the comments corrected, the
  review's scripts kept (`tranche-6/mist/mist-v3-grad.py`, `mist-v3-jac.py`). Tests and comments only, after `build-a9c`: the
  shader `build-a9c` runs is the reviewed one.
- Runs (the coordinator's RUN 13:07; `build-a9c`; every restore ok, 0 faults): `i144-fm19` (`rt-fog-mist-3`, `mist-rows.txt`, -Film
  12, the original filmed too at the same press and sweep: `i144-fm19-*-orig`, 13:08-13:33), `i144-fm20` (`rt-fog-mist-4`,
  -NoReference, 13:33-13:46), `i144-f7c1` (34010010, the default: F7 on) and `i144-f7c2` (`no-rt-fog-contrast`), ten holds each.
- The banks (OBSERVED, `tranche-6/mist/sheet-mist-v3-{road,highwall,snowfield}.jpg`, lumas `mist-v3-luma.txt`; stills `stay`,
  `sweep-1-2`, `sweep-2-2`; original, default fm18, banks fm19, bold fm20): the journals' `"mist":3` and 4. The High Wall 64.8 / 78.9 /
  76.3 / 86.6, 51.7 / 65.3 / 77.9 / 92.3, 70.9 / 77.6 / 85.7 / 91.8; the Road 60.0 / 50.6 / 54.1 / 62.8, 56.9 / 47.9 / 55.3 / 65.6, 88.0 /
  67.2 / 67.7 / 67.9; the Snowfield 150.8 / 163.8 / 164.1 / 165.6 (and within 4 elsewhere). By eye: banks on the ground with clear
  gaps, wisps standing against the walls, the sun's shafts cut by the trees' shadows through them at the Road (`sweep-1-2`), the
  shadowed bank darker than the lit one; little seen at the Snowfield (white on white). The bold arm thickens the matter to a veil
  over the High Wall's facade at `sweep-1-2` (92.3). Not a measure: the journals' fps during these capture runs (the film
  recording) about equal across fm18, fm19 and fm20 (medians 48.6 to 49.6); the cost waits for `-Part mistcost`.
- F7 in the cutscene (OBSERVED, `tranche-6/f7/sheet-f7-cutscene-34010010.jpg`; the journals `"contrast":true` and `false`): F7
  darkens every hold, 2.3 to 11.7 luma (hold 5: 47.2 to 35.5, the blue speckled haze behind the Lord gone; hold 0 37.8 to 33.1).
- The films for Thomas's eye (12 s, 2 x 2: the original, the default, the banks, the bold banks; the same press and sweep):
  `tranche-6/mist/film-mist-v3-{road,highwall,snowfield}.mp4`.
- The grains v6 at true interior points of the Grand Archives (the DSMapStudio thread's, checked in game: the ground-floor library,
  the high candle room, the shelves under the hall's stained glass; `grains-v6-interior-rows.txt`): runs `i144-fg13`
  (`rt-fog-dust-2`, `rt-fog-motes-fine`, `rt-fog-covered`) and `i144-fg14` (the same without `rt-fog-covered`), `build-a9c`,
  13:54-14:20, every restore ok, 0 faults. OBSERVED: the teleports inside (`teleported.png`), the place rows true at all three
  (key area 134010000); grains seen in the candle rooms, few in the dark stacks. The trail counts (pixels of max minus median above
  8, 960 x 540, 3 to 7 s at 15 fps; characters and flames included, no grains-off control: not the grains' alone), covered /
  not: the library 144 502 / 152 750, the candle room 76 979 / 83 050, the glass hall 55 243 / 46 455. INFERRED: indoors the cover
  test keeps nearly all the grains (no sign it lets the sky in or removes the interior's); its tightening is not needed for these
  points, the open door of the candle room included. Film `tranche-6/dust/film-grains-v6-archives-interior.mp4` (3 x 2, covered
  on the left). These counts, read again by `Read-I144Trails.py`, are stored since 12.1 suite 11 in
  `evidence/I-0144/artifacts/s11-trails-earlier/` ([RESULT-13](RESULT-13-12.1-suite-11.md)).
- The mist's cost (`Run-I144Fog -Part mistcost`, runs `i144-mc1-*`, `build-a9c`, 14:37-15:06, the PC entire; each baseline
  `measure: true`, `debug_layer_disabled: true`; every restore ok, 0 faults; `rt-gpu-measure`, the medians of the last six rows
  (about 480 frames each), ms; reader `tranche-6/mist/mist-cost.py` run in the runs' folder, the zones' mean). OBSERVED, the `rt_fog` zone without the mist / the default (level 1) /
  the banks (level 3): Firelink 0.79 / 1.01 / 1.05, the High Wall 2.18 / 2.42 / 2.45, the Road 1.53 / 1.73 / 1.78; `rt_fog_apply`
  0.07 to 0.10 in all. The frame's medians (18.2 to 30.3 ms) move by up to 1.6 ms between arms at the High Wall, the banks'
  arm the lowest: the frame's run-to-run spread, larger than the mist's. The Firelink default arm was disturbed (a search of
  mine kept a core busy 14:58-15:00 in its hold): redone alone (`-Part mistcostone`, `i144-mc2`, 15:07-15:10): 1.02 against
  1.01. INFERRED: the mist costs about 0.2 ms (the fog's pass, 4070 Ti Super, 1920 x 1080), the banks 0.03 to 0.05 ms more;
  lane B's effect cards (D-0341) will move the frame's bases, not the fog's zone.
- The film of the Road (`film-mist-v3-road.mp4`) found frozen by Thomas (14:57 Paris): its four `hold.mp4` (fm18, fm19, fm20
  and the original) hold the camera where the four-step sweep left it, on a rock wall (OBSERVED: a frame every 4 s, YDIF about
  0.1); no encoding fault. The Road is filmed again facing its trees (`mist-place-film-rows.txt`, the sweep stopped at step 1).
  The sweep stopped at step 1 still held a still camera (`i144-mp1`, `i144-mp2`: a lit veil before a rock wall); the film shown is a
  walk down the Road's path instead (`Run-I144Fog -Part roadwalk`, `i144-rw1`, Z 5 s then 10 s, the save's own facing): `tranche-6/mist/
  film-mist-place-road-walk.mp4` (2 x 2, the last 20 s: the original, the default by place, level 1, level 4; YDIF mean 1.7 to 2.9).
  Thomas kept level 3 at the Road and level 1 at the High Wall on it (2026-12-06 16:41, « Ok, pareil »).
- The mist by place (Thomas 2026-12-06 14:55, decisions/LOG.md D-0339): `kRtFogMistPlaces` (the Road m33_00 level 3, the High Wall
  m30_00 level 1), by the view's keys (A, then B, `RtFogAreaAabb` shared with the grains' places) at the mist's default only
  (`rt_fog_mist_by_place`; a level flag holds everywhere), `RtFogMistFrameLevel`, the row `native_rt_fog_mist_place`; tests in
  rt_scene_test. Three step reviews, no High: the first M1 (Farron Keep's key claimed without a record: marked INFERRED, then
  read, below), L1 to L5 (stale comments, the statics' allow-list, the gate a free function tested, the row's fields, one
  decoder); the second M-1 (three counters named `rows` in CollectNativeShadowState, four statics unlisted, the function out of
  Test-ThreadAffinity's scope: named, listed, in scope), L-1, L-2 (comments); the third M1 (fog_local_view's entry), M2 (roadwalk
  refuses a build without the mist by place), M3 (the save's facing cited, the films' motion read), L1, L2 (texts), L3
  (Test-ThreadAffinity reports statics sharing a name: seven keys elsewhere, reported, not yet a failure). Builds a9d, a9e, a9f.
- Runs (the coordinator's RUN 15:28-16:42, `build-a9d`, every restore ok, 0 faults): `i144-mp1` (the Road, original and default),
  `i144-mp2` (`rt-fog-mist`), `i144-rw1` (the walk), `i144-mp4` (the default at the High Wall, Farron Keep, the Undead Settlement,
  Irithyll, Lothric Castle, Ariandel, the Cemetery of Ash; `mist-place-rows.txt`), `i144-mp5` (`rt-fog-mist-3` at the last five),
  `i144-mp6` (Farron Keep, `rt-fog-mist`). OBSERVED, the place rows: 133000000 at the Road and at Farron Keep's bonfire (level 3:
  one map, the keys do not tell them apart), 130000000 the High Wall (1), 130010000 Lothric Castle, 131000000 the Settlement,
  137000000 Irithyll, 145000000 Ariandel, 140000000 the Cemetery of Ash (Firelink's map); `"mist_by_place":false` under a level flag.
  Sheets `tranche-6/mist/sheet-mist-place-{settlement,irithyll,lothric,ariandel,cemetery,farron}.jpg` (the s4e originals, same
  press and sweep), lumas `mist-place-luma.txt`. By eye: the bonfires' views are near walls or indoors; at the Settlement,
  Irithyll, the Cemetery and Farron Keep (its bonfire in a closed ruin) level 3 and level 1 hardly differ; in Lothric Castle's
  hall and Ariandel's chapel the banks are drawn indoors, a flat beige layer with a hard top (Lothric 72.8 / 80.8 at `stay`).
  INFERRED: the banks' place test (the openness at the eye) reads a great hall open. Fixed after the runs: none in a cell
  under a roof (FogCovered from the cell's centre, `7798cdd79`), its film and cost to take.
- The roof runs (the coordinator's RUN from 17:21, every restore ok, 0 faults): `i144-rf1` (`build-a9g`: `7798cdd79` and main
  `542277163`; `rt-fog-mist-3`, `mist-roof-rows.txt`). OBSERVED (`tranche-6/mist/sheet-mist-roof.jpg`, lumas `mist-roof-luma.txt`, `stay`
  and `sweep-2-2`; the original / the banks before / the banks under a roof): Lothric Castle's hall 57.1 / 80.8 / 58.8 and 54.7 /
  75.3 / 55.2, Ariandel's chapel 49.1 / 53.7 / 44.0 and 71.5 / 66.9 / 55.2; by eye the beige layer gone from both halls.
- Runs (the same RUN, 17:40 to 18:10): `i144-rw2` (`build-a9h`) and `i144-rw3` (`build-a9i`), the Road's walk, every restore ok, 0 faults, the place row
  133000000 level 3: the banks still on the Road's ground by eye (`tranche-6/mist/sheet-mist-roof-road-walk.jpg`, the walk's last 14, 8
  and 2 s against `i144-rw1`; lumas 48.4 / 48.0 / 48.6, 46.0 / 48.7 / 49.0, 43.7 / 50.1 / 50.2, the walk's timing differing a little
  between runs). The witness on `build-a9j`, `i144-wc3-def`: 48.7, PASS; the walk's frames 28.1 / 41.3 / 33.9 against no mist 27.7 /
  41.3 / 34.0.
- The validated witness I-0113 gap 2 (the coordinator, 2026-12-06: the Firelink chair out of its band on this branch; `scripts/
  Invoke-ValidatedWitness.ps1`, band 30 to 50, mark 39.1). OBSERVED, `build-a9g`: the default 52.3 (FAIL), `no-rt-fog-mist` 47.5,
  `no-rt-fog-contrast` 53.4 (runs `i144-wc1-def`, `-nomist`, `-nocontrast`): the mist, drawn inside the shrine, was the cause,
  not F7's contrast. The normal and strong mist none under a roof too (FogMistSigma, the same FogCovered test as the banks,
  `2408ccc32`), `build-a9h`: 46.5, PASS (`i144-wc2-def`). The shrine's walk (`tranche-6/mist/sheet-mist-under-roof-firelink.jpg`,
  lumas `mist-under-roof-luma.txt`, the game's client cropped, before / after / without the mist): walk-1 29.8 / 28.1 / 27.7,
  walk-3 45.6 / 41.1 / 41.3, walk-5 36.3 / 34.1 / 34.0: indoors the default now reads as without the mist. This changes the
  look Thomas kept (the mist at level 1 everywhere, D-0339): his eye is asked on that sheet.
- Thomas kept it, 2026-12-06 18:06 (« On corrige oui », decisions/LOG.md D-0339).
- The roof test's step reviews (fresh Opus, high). The first (`7798cdd79`, `2408ccc32`): no High; M1 a cell whose centre lies under the
  terrain meets its underside and reads covered (the ground cell, the mist's densest, lost by where the slice's middle falls), M2 open
  ground changed with no capture, M3 the cost (a ray a cell, the banks tested where they have none), M4 the banks' sun self-shadow
  samples untested (named in the code), L1 two rays under rt-fog-covered (the test flag's, left), L2 comments, L3 the LOG putting the
  roof rule in Thomas's 17:19 words (kept apart). Fix `9f662d011` (a9i): the ray from just above the floor the cell's ground ray met,
  the banks tested only where their extinction is positive, sky candidates passed over and the first kept surface ending the search.
  The second (`9f662d011`): H1 a cell straddling a ceiling or a deck (its top above the slab) reads open, the ground ray meeting the
  roof's top; M1 the witness comment's build; L1 to L5. Fix `d0325317c` (a9j): the ray up from the centre to the floor first. The
  third (`d0325317c`): H1 any rock, step, slab or seam between the centre and the floor reads as a roof, H2 a lake bed under water
  (the masks differ), M3 comments, L4 the lift against TMin, L5 the loop copied. Fix `69994b870` (a9k): a floor above the centre
  crossed upward only when the camera is above its plane. The fourth (`69994b870`): H1 open ground whose triangle slopes away from
  the camera by more than the view's angle reads covered (a9h's failure back past every crest), M1 a deck seen past its edge from
  above reads open, M2 a vault's straddling cell with its centre above the roof reads open, M3 the named limits not the real ones,
  L1 the test. RCA (four origins from the cell's own geometry, each wrong in one case): what is covered is the part of the cell the
  camera sees. Fix `0e6c761a2` (a9l): FogCovered from FogCellOrigin's point (the dust's ground origin: the column's pixel's surface
  pushed toward the eye along its normal where it lies in the cell nearer than the centre, else the centre); FogGroundRayTN, FogCoverT
  and the lift dropped. Its limits in the code: one pixel a froxel column decides; a hidden cell takes the centre's ray.
- The roofs again (`mist-roof-rows.txt`, `rt-fog-mist-3`, full frames, `stay` and `sweep-2-2`): Lothric's hall the original 57.7 / 54.9,
  before the roof test (mp5) 81.7 / 75.8, a9g (rf1) 59.4 / 55.4, a9j (rf2) 59.5 / 55.4, a9k (rf3) 59.4 / 55.4; Ariandel's chapel 49.8 /
  72.7, 54.6 / 67.8, 44.5 / 55.8, 43.8 / 54.9, 45.2 / 55.0 (every restore ok, 0 faults). The witness on a9k (`i144-wc4-def`): 47.8,
  PASS, the walk's frames 27.7 / 41.2 / 34.0 (no mist 27.7 / 41.3 / 34.0).
- On `build-a9l` (the coordinator's RUN 18:53-19:27, every restore ok, 0 faults). The fifth review (`0e6c761a2`): H1 a cornice, sill or
  overhanging rock just above a seen surface covers its cell, M1 a hidden cell takes the centre's ray (under the terrain: covered),
  with the jittered depth a silhouette's column may flip, M2 RT_FOG_NO_CULL, M3 no a9l run, L1 a stale reference, L2 FogCellOrigin
  redone each cell (the column's work could be hoisted), L3 the mist's cover ray traced where its layer is near 0. Answered by the
  runs below and the limits stated in the code (`74a782927`); L2 and L3 left (cost below). The witness (`i144-wc5-def`): 49.3, PASS (the
  chair's crop read 46.5 to 49.3 on four builds, four roof rules, a9h to a9l, no repeat on one build; 0.7 under the band's top; the walk's frames 27.9 / 41.4 / 34.1 against no mist's 27.7 / 41.3 /
  34.0). The default at five places (`i144-rc1`, `mist-roof-check-rows.txt`, against `i144-mp4`, `build-a9d`, no roof test; full frames
  `stay` / `sweep-1-2` / `sweep-2-2`): the High Wall 80.5 / 64.5 / 78.9 and 80.1 / 66.0 / 79.2, Farron Keep's banks 35.2 / 40.4 / 32.0
  and 34.9 / 39.6 / 31.3, the Settlement 37.6 / 40.6 / 32.0 and 37.4 / 40.3 / 31.8, Lothric's hall 73.6 / 70.2 / 65.0 and 59.5 / 60.1
  / 55.4 (the original 57.7 / 59.7 / 54.9), Ariandel's chapel 61.3 / 46.9 / 76.5 and 44.3 / 38.3 / 54.8 (the original 49.8 / 59.2 /
  72.7). By eye (`tranche-6/mist/sheet-mist-roof-check.jpg`): outdoors the same picture, no hole or step seen at the facades, the ruins
  or the stairs; the halls clear. INFERRED: the review's H1 and M1 cases exist in the code but are not seen at these views; a film
  over a boulder field with the character in front would test them further.
- The cost (`Run-I144Fog -Part mistcostroad`, `i144-mcr1-*`, the PC entire 19:17-19:27, baselines `measure: true`,
  `debug_layer_disabled: true`; the reader `mist-cost.py` with the runs' pattern): the Road's `rt_fog` zone without the mist / the
  banks by place / level 1: 1.50 / 1.79 / 1.86 ms (a9c without the roof test: 1.53 / 1.78 / 1.73). INFERRED: the banks' cover costs
  nothing measurable (tested where they have matter); the mist's cover ray about 0.13 ms (every cell within the reach: the review's L3,
  an optimisation left for the cost pass).
- The Road's stripes (the final review's H1, below; OBSERVED, the hold frame `hold-2` of each run, the box 600,360-900,540,
  `tranche-6/mist/road-stripes.py`: the column means' residual after a 25-px moving average, its std, then the box's mean luma):
  `i144-mc1-road-bank-gpu` (`build-a9c`, no roof test) 1.10 / 58.5; `i144-mcr1-road-place-gpu` (`build-a9l`) 3.51 / 35.4;
  `i144-rr1-road-place-hold` (`build-a9p`, `21bfbfcdd`, the origin a metre off the seen face) 3.48 / 35.9; `i144-rr2-road-place-nocull`
  (`build-a9q`, `d30b91bb7`, `rt-fog-no-cull`: every cell its centre's ray) 3.90 / 36.7; `i144-rr3-road-place-hold` (`build-a9r`,
  `999b477b7`, cut-outs passed over) 2.06 / 58.4; `i144-rr4-road-place-hold` (`build-a9s`, `5ff62d92e`, its ray and two of four side
  points) 1.45 / 60.2; `i144-rr5-road-place-hold` (`build-a9w`, `9ab6b7866`, the final rule) 1.29 / 59.8 (the frame's mean 51.2 against 51.3 for mc1 and
  rr4; `hold-1` 1.01 / 32.6 against mc1's 1.03 / 33.4). Runs 20:21 to 21:05 under the coordinator's RUN, every restore ok, 0 faults (`tranche-6/runs-rr1.log` to
  `-rr4.log`). INFERRED: the stripes did not come from the test's origin (rr2, with no origin, keeps them) but from what lies above
  the banks, a static canopy's cut-out leaves, then its opaque limbs (rr3's narrow residual bands); the walk films (`i144-rw1`
  against `i144-rr1`) do not show them in motion.
- On `build-a9r`: the witness `i144-wc6-def` 48.1, PASS (`tranche-6/runs-wc6-def.log`); the halls (`i144-rf4`, `mist-roof-rows.txt`,
  full frames `stay` / `sweep-2-2`): Lothric's 58.8 / 55.2, Ariandel's chapel 45.0 / 53.4, against `i144-rf3` 58.7 / 55.2 and 44.6 / 54.4.
- The final series on `build-a9w` (`9ab6b7866`; `4f2139ffe` comments only), the coordinator's RUN 21:28 to 22:14, every restore ok, 0
  faults (`tranche-6/runs-rr5.log`, `-wc7-def.log`, `-rf5.log`, `-rc2.log`, `-fk2.log`). OBSERVED, full frames' mean luma (Rec. 709):
  the Road's walk (`i144-rr5-road-place`, the walk's last 14, 8 and 2 s; the frame / the cliff's foot, box 700,450-1500,850): 44.8 /
  63.8, 49.8 / 57.8, 50.1 / 60.1, against `i144-rr4` (`build-a9s`) 42.9 / 64.0, 49.0 / 58.0, 49.3 / 59.8 and `i144-rw1` (before the roof
  test) 48.3 / 63.3, 47.9 / 59.5, 48.5 / 61.2 (`tranche-6/mist/sheet-road-roof-final.jpg`: the hold against mc1 and a9l, the walk
  against rw1). The witness `i144-wc7-def`: 47.2, PASS. The halls (`i144-rf5`, `rt-fog-mist-3`, `stay` / `sweep-2-2`): Lothric's 58.7 /
  55.2, Ariandel's chapel 43.7 / 55.1 (rf4 58.8 / 55.2, 45.0 / 53.4). The five places at the default (`i144-rc2`, flags as rc1's plus
  `world-pictures` and `rt-scene`, which draw nothing; `stay` / `sweep-1-2` / `sweep-2-2`, against rc1 on `build-a9l` and mp4 on
  `build-a9d` before any roof test): the High Wall 78.5 / 65.1 / 78.0 (rc1 78.7 / 65.1 / 77.9, mp4 79.1 / 63.5 / 77.6), Farron Keep 34.3
  / 39.4 / 31.2 (34.2 / 39.4 / 31.2, 34.5 / 40.1 / 31.8), the Settlement 36.5 / 39.4 / 31.0 (36.5 / 39.4 / 31.0, 36.6 / 39.7 / 31.2),
  Lothric's hall 58.8 / 59.7 / 55.2 (58.8 / 59.8 / 55.2, 72.8 / 69.9 / 64.6), Ariandel's chapel 44.3 / 37.9 / 56.2 (43.8 / 37.9 / 54.3,
  60.4 / 46.3 / 75.3). Farron against the original (`i144-fk2`, `tranche-6/mist/sheet-farron-roof-final.jpg`): 34.2 / 39.4 / 31.2
  against 34.3 / 40.1 / 32.5. INFERRED: the final rule keeps the banks' mass at the Road (the walk's cliff foot within 0.3 of a9s,
  within 1.7 of the look before the roof test, the walks' timing differing a little), the halls and the five places as on a9l; the
  closest-hit step review's M1 and M2 (a stopped side holding its axis by its own surface, the both-stopped rule gone) change none of
  these views measurably; a cliff's foot and a nook are among them only at the Road and the halls.
- The roof test's step reviews after the final review (fresh Opus, high, each on its commit range): `52247503b` (the pull along the
  ray let a cover near the eye decide far cells: `8ea6cadf0`, `21bfbfcdd`, the move off the seen face along its normal), `21bfbfcdd`
  (H1 the point under the seen point, a move down off a face that is no ceiling: `d30b91bb7`), `d30b91bb7` (H1 the move off a flattened
  normal short of the clearance: `999b477b7`), `999b477b7` (M1 to M3, the limits: `5ff62d92e`), `5ff62d92e` (H1, H2 the side rays'
  dependence on the camera and the stopped sides, M1, M2, L1 to L3: `b604cbbda`, then `2627d0887` the world axes), `2627d0887` (H1
  the strip bounds wrong, H2 a porch along a wall read open: `fa5918dfc`), `fa5918dfc` (H1 the side path's first hit, not the nearest;
  M1 the cost note; M2 the stopping surface's own reliefs hold an axis; L1, L2: `9ab6b7866`, M2 a limit stated and measured by the runs
  above), `9ab6b7866` (M1 a sloped strip covers by its own underside, the stopping surface's reliefs, M2 a nook's limb only within the inset of
  its walls: named in the limits and measured above, L1 the ray counts, L2 rt_fog.h: `4f2139ffe`).

### Reviews at the merge (the mist by place and the roof test)

*The final review* (`main...9c91435e5`, main `542277163`, fresh Opus, xhigh): H1, M1 to M3, L1 to L11. Answers:
- H1 the Road's banks in froxel-column stripes on `build-a9l`: fixed. Not the test's origin (three origins, then `rt-fog-no-cull`, kept
  them) but what lies above: the roof test passes cut-outs over (`999b477b7`) and a roof must span the point on both world axes
  (`5ff62d92e` to `9ab6b7866`); the measures and runs above (std 3.51 on a9l, 1.10 without the test, 1.29 on `build-a9w`).
- M1 Farron Keep's open ground under the banks not shown: the bonfire's row stands under the ruin's vaults: its banks against the original read 34.2 / 39.4 / 31.2 against 34.3 / 40.1 / 32.5, the
  swamp through the arch keeping its banks by eye (`i144-fk2`); the open ground itself is not filmed: left (a teleport row on the swamp,
  ROADMAP 12.1's leftovers).
- M2 the place level steps at a map change (no fade, the volume keeps no history): left, unmeasured; in ROADMAP 12.1's leftovers.
- M3 Ariandel's chapel further from the original once the mist is out of it (mean deviation 9.2 to 14.8): the mist at level 1 hid
  the chapel's known gap (-12.7, ROADMAP 12.1's step 4).
- L1 the FIXED-TOUCHED line and the « Runs (the same RUN) » bullet misplaced: moved (the line below). L2 the chair crop's « same rule »:
  corrected (four builds, 0.7 under the band's top). L3 STATE's 0.35 ms: the banks 0.29. L4 the stale comments: rewritten
  (`52247503b`). L5 `mist-cost.py`'s glob an argument, L6 `mistcost` refused on a by-place build (`7c0a98688`, DryRun THROW on a9m).
  L7 the repeated work a cell and the mist's cover ray where its layer is about 0: left, the cost pass (ROADMAP). L8 a cell not counted
  under the banks falls back to the darkened mean when no counted cell precedes it in its column (fog_solve): left, unmeasured. L9 the
  place row's limits (64 changes, the place level not the one applied, `cutscene_view`): left, as its comment says. L10 F7 in the
  cutscenes: Thomas's 12:02 « Oui » (LOG D-0339) is to that question; kept. L11 no unit test of RtFogDustMode's composition (a member
  over the scene pass's atomics): left; the free functions are tested.
*The integrity review* (`main...f954d171f`, fresh Opus): no High; M1, L1 to L6. Answers:
- M1 the roof test's cost measured only on `build-a9l` (one ray a cell), not on the merged rule (one ray where the up ray misses, three
  to nine where it meets a cover): the merged rule's cost is unmeasured, likely dearer indoors; the a9l figures above (0.29 ms the banks,
  about 0.13 ms the mist's cover ray) are a one-ray test's. Left to the cost pass (ROADMAP 12.1's « the roof test's cost »); STATE says so.
- L1 two luma measures: the bullets « The roofs again » and the rc1 one are ffmpeg signalstats YAVG (BT.601), the rf1 bullet, the
  final series and the Road's walk Rec. 709 means (the reviewer reproduced both); the same run differs by up to 1.4 between them.
- L2 rc2 against rc1 with `world-pictures` and `rt-scene` added: the witness script notes the picture flags move its crop by about 1,
  so the rc2-rc1 differences (within 0.5, Ariandel's `sweep-2-2` 1.9) may come from them as much as from the rule.
- L3 the grains' trail counts have no committed reader: approximate (the reviewer's rebuild of the method gave the same direction, 1
  to 14 % off).
- L4 the runners' changes not named: Run-I144Fog's parts `roofroad` and `roofcull` ran rr1 to rr5; Run-StartupTrace's flag list gains
  `rt-fog-mist-3` and `-4`; Make-I144MistSheet's width follows its widest row; none weakens a check.
- L5 the shrine walk's crop not recorded (the windowed client, about 8,31-1288,751; the reviewer within 0.3).
- L6 Thomas's « On corrige oui » (18:06) was given on the a9g/a9h rule: the merged rule (cut-outs no roof, a roof spanning both axes,
  the seen air) was shown to him at 22:22 (`sheet-road-roof-final.jpg`), his eye on it pending.
*After the merge* (`c7b5c6ebf`, 2026-12-06 22:32): the launcher rebuilt (its unit tests passed), the start check `start-c7b5c6ebf` passed
(restored, no failure), `Clear-DiskCache -Apply`: 25 build folders older than 48 h, 8.6 GB, 134.4 GB free on C:.
FIXED-TOUCHED(I-0140 t7 cutscene sun): CollectNativeShadowState gains, after the motes' row, a journal row on each change of the view's areas while the mist is by place (native_rt_fog_mist_place, 64 at most, D-0339 mist by place), and three counters named rows renamed (motes_rows, local_rows, fixed_rows: a step review's M-1); the keys' read, the sun's call and the records unchanged; no witness rerun (journal rows and names only; the play witness I-0113 gap 2 passed on build-a9l, 49.3).

### 12.1 suite 7: ROADMAP 12.1's leftovers (2026-12-06 evening; branch `claude/a-i144-rest` from `main` `6cdc47d2c`)

Thomas asleep, his choices delegated (the coordinator's brief): every change of default with a way-back flag and a sheet for his wake.
Reading kept: a default may change, always with its flag back and its sheet; the fade below, never seen on screen, stays behind a test
flag (the final review's M1).

*The roof test's cost* (the integrity review's M1; part `roofcost`, `i144-rk1`, `build-s7a` = `main` `6cdc47d2c`'s native against
`build-a9c` = `e1a86e201`, no roof test; the RT level (DLSS off), rt-gpu-measure, 70 s hold, the median of the last six `native_rt_gpu` rows' rt_fog zone,
`tranche-6/mist/mist-cost.py`), 23:10 to 23:43, ten runs, each restored by hash, no fault (`tranche-6/runs-rk1.log`). The fog zone (ms),
without the roof test / with it: Firelink Shrine (indoors) level 1 1.00 / 1.66, the mist off 0.79 / 0.81; the Road level 1 1.75 / 2.22,
the banks (by place, the default) 1.78 / 2.10, the mist off 1.53 / 1.53. The mist's own cost (level minus off) without / with the test:
Firelink 0.21 / 0.85, the Road level 1 0.22 / 0.69, the Road's banks 0.25 / 0.57. OBSERVED: the merged rule costs about 0.64 ms indoors
at Firelink (3.4 % of its 18.8 ms frame), 0.47 ms at the Road's level 1 and 0.32 ms under the Road's banks (about 1 to 1.5 % of its
30 ms frame); the test's whole cost, one ray where the up ray misses and three to nine under a cover, lands indoors as the review
foresaw. Kept as it is: the test is what keeps the mist out of the rooms (Thomas 18:06 « On corrige oui »); the PT level's cost not
measured. A saving left to the cost pass (ROADMAP 12.1), INFERRED and unmeasured: fog_solve is one thread a froxel column looping
over its 64 slices, the roof rays of a column traced one after another; a pass one thread a cell (fog_density's shape) before it
would trace the same rays with 64 times the parallelism.

*The place level's fade* (the final review's M2; code `131540b8b`): RtFogMistFade (rt_fog.h) carries the banks' weight from frame to
frame between level 1 and level 3 over 3 s (kRtFogMistFadeSeconds), the frame taking the banks' bits while it lies between 0 and 1 and
fog_solve adding the normal mist's share (1 - weight, veil_col0.w, FogMistOther) beside the banks' with its light weighted; a frame at
another level (a cutscene's, 2, 4) resets it, a gap of 3 s or more (clamped as the place weight's) takes the new level whole, a shorter
one ends the fade after it. Since the final review (M1) the fade runs only with `rt-fog-mist-fade.flag` (a bounded run's test tool):
by default the step, as on `main`, until a run crosses a border and Thomas sees it. The place row gains `fade_frames` and `snap`
(true by default). Unit tests: rt_scene_test's « fog mist fade ».

*Step review* (fresh Opus, high, `6cdc47d2c..131540b8b`): H1, M1 to M3, L1 to L6. Answers (`c22cc7c6e`):
- H1 mapstep's walk a single 15 s hold, past Pilot-Game's 50 to 5000 ms: the player would have stood at the bonfire. Fixed: three 5 s holds.
- M1 mapstep's build check on `fade_frames`, which the TAA row already carries: fixed, the place row's `"fade_frames":%llu,"snap"`.
- M2 roofcost's build check (the mist by place's row) does not prove the merged roof rule nor refuse a missing dll: left then (rk1's
  -Build `build-s7a`, built from `main` `6cdc47d2c`, after the merged rule `9ab6b7866`), fixed at the final review (its M2, below).
- M3 the banks' self-shadow (tau_sun, tau_up) at full density during a fade while fog_solve draws them at 1 - other: fixed, FogBankCell
  scales both by 1 - FogMistOther() (0 outside a fade: unchanged there).
- L1 two ground rays and two roof tests a cell during a fade (FogBankCell and FogMistSigma): left, 3 s at a map change only.
- L2 a gap under 3 s (a short warp) fades instead of taking the level whole: the comment corrected; the behaviour kept (INFERRED: a
  warp's load screen hides most of it).
- L3 FogBankOn's comment on FogMistOther: moved back. L4 roofcost's header: corrected.
- L5 rt-fog-mist-snap not read with the mist off, `snap` only in the by-place row: left (a test flag; no fade without the mist); the
  flag became `rt-fog-mist-fade.flag` at the final review.
- L6 the shader's mix has no CPU twin: left, as RtFogMistSigmaOf before it.
*The fixes' step review* (fresh Opus, high, `131540b8b..c22cc7c6e`): no High, no Medium; L1 mapstep's header still a 15 s walk,
L2 the gap sentence true only while kRtFogPlaceGapMs >= the fade, L3 mapstep's check read -Build for every arm: all three fixed
(`d7ec78e9f`: the header, a static_assert, the check per arm). It notes the fade not yet seen on screen (the runs below).

*Runs on `build-s7c`* (= `d7ec78e9f`'s native less the static_assert, cache-a3; its unit tests passed), 2026-12-07 00:04 to 00:50,
offline, each run restored by hash, no fault (`tranche-6/runs-ms1.log`, `runs-fo1.log`, `runs-s7r.log`, `-s7p`, `-s7q`, `-s7t`):
- The level's step, part `mapstep` (`i144-ms1`): the player walked back from the Road's bonfire 15 s in three holds, with and without
  `rt-fog-mist-snap` (the flag then; now `rt-fog-mist-fade`). Both runs' place rows stay on 133000000 (level 3) to the quit: the player stopped against the rocks by the
  bonfire (key-3), the Settlement's border not reached; `fade_frames` 0. OBSERVED: the fade not exercised on screen. Left: a walk or a
  teleport that crosses the border (the Settlement's side of the Road's gate), a next thread's.
- Farron Keep's open ground (the final review's M1), part `farronopen` (`i144-fo1`), stills: the player at the swamp's invasion points
  12_200 and 12_300, the camera turned in six steps, three shots a turn (`tranche-6/farron-open/sheet-farron-open.jpg`, turns 1, 3 and
  5, the third shot, the original, the default by place, level 1; `tranche-6/mist/Make-I144MistSheet.py`). The place rows read
  133000000, level 3. Rec. 709 whole-frame means of the three shots (min to max; an inline Python over `after-<turn>-<shot>.png`),
  original / default / level 1, turns 1 to 6: sw200 51.4 (50.3-52.6) / 44.0 (43.0-44.8) / 45.5 (44.7-46.8); 54.9 / 47.2 (46.6-47.7) /
  47.6 (47.4-47.7); 51.9 / 47.2 (46.9-47.7) / 48.3 (48.1-48.4); 43.6 / 37.6 (37.3-38.0) / 37.3 (36.4-37.8); 50.1 / 39.5 (37.4-41.0) /
  37.9 (37.4-38.2); 42.4 / 39.0 (37.8-39.5) / 34.5 (33.7-35.9). sw300 42.8 / 35.1 (33.7-36.1) / 34.4 (33.1-36.2); 49.9 / 45.5
  (44.7-46.9) / 42.7 (41.9-44.0); 48.5 / 42.6 (40.7-44.5) / 42.1 (39.7-44.8); 47.4 / 37.6 (31.4-41.6) / 36.6 (35.2-38.9); 47.8 / 38.8
  (32.2-44.0) / 40.0 (34.8-43.5); 48.4 / 34.6 (30.2-39.5) / 31.0 (30.9-31.1). OBSERVED: the default and level 1 within their shots'
  spread at nine point-turns of twelve; apart, the default 4.5 brighter at sw200 turn 6 and 2.8 at sw300 turn 2 (a far haze by eye),
  1.1 darker at sw200 turn 3; the native means 3.4 to 17.4 under the original's, whose framing differs at the same turn. INFERRED:
  the banks show only as a faint far haze on the swamp, the eye's openness (fog_sky at the eye, low under Farron's canopy) holding
  their share down; Thomas's eye.
- The film after a cutscene under DLSS (ROADMAP 12.1's leftover: a3v was RT and the TAA only): 32000010 filmed with
  `Run-I139Cutscenes -Video`, `dlss-quality` (`i144-s7q`: DLSS Quality active, RR on) and `dlss-quality,rt-pt` (`i144-s7t`: the PT
  level, DLSS Quality). Two earlier tries (`i144-s7r` with `dlss`, `i144-s7p` with `dlss,rt-path`) ran the TAA and RT (`dlss.flag`
  chooses no mode, `rt-path` needs `rt-pt`): kept as the TAA's repeat. `Read-I144CutFilm.py` (`veils/film-s7/`, windows from the
  cutscene's end, YAVG / YDIF): RR 1 to 2 s 129.7 / 0.25, 2 to 3 s 128.5 / 0.19, 3 to 5 s 128.4 / 0.19, 5 to 10 s 126.4 / 0.19, 20 to
  40 s 127.5 / 0.19; PT 135.3 / 0.26, 133.4 / 0.19, 131.5 / 0.19, 133.3 / 0.18, 128.0 / 0.19; the TAA (s7r) 132.2 / 0.58, 130.5 / 0.54,
  129.8 / 0.63, 129.2 / 0.53, 123.7 / 0.54. From the end in all three: black within 0.5 s, the fade-in to 1 s, then play.
  OBSERVED: under RR and the PT the second after the fade-in (1 to 2 s) not darker than the next seconds (RR 1.3 above 2 to 5 s, 3.3
  above 5 to 10 s; PT 2 to 4 above), its YDIF 0.25 against 0.19 after (more change, about 30 %; INFERRED the history filling). The
  leftover closed on these numbers; one cutscene, one run a level.
- Lava and crystals (ROADMAP 12.1's leftovers): nothing new; their status stays as « The lava and the crystals as sources » and « The lava's
  runs » say.

*Reviews at the merge (suite 7).* The final review (`main...2ef006916`, main `284da76a5`, fresh Opus, xhigh): no High; M1 to M3, L1
to L9. Answers:
- M1 the fade a new default never run on the GPU (every s7c run's place rows `fade_frames` 0), no sheet, no way back in play: fixed,
  the fade behind `rt-fog-mist-fade.flag` (bounded), the step the default as on `main`; a border-crossing run (a teleport to the
  Settlement's side of the Road's gate, or a test flag alternating the level at the bonfire) before it becomes a default.
- M2 roofcost's build check passes builds without the roof test or without the mist, a missing dll skipped: fixed, -MainBuild pinned
  to build-a9c's dll SHA-256, -Build needs the place row's fade_frames and snap, a missing dll refused (DryRun on build-s7a: THROW).
- M3 the Farron claims from one shot of three, « filmed » for stills, framings unlike: rewritten (the three shots' means and spread,
  « stills », the reading INFERRED), STATE and ROADMAP corrected.
- L1 the fade's doubled ground and roof rays: left (the fade off by default; to share them if it becomes one). L2 the fade flag in
  the stale-flag list: added (`rt-fog-mist-fade.flag`). L3 STATE's « Last finished » at 190 words, ROADMAP over 24 KB: both cut
  (147 words, 24,563 bytes). L4 STATE's stamp: read from the clock at the merge. L5 the film's wording: rewritten. L6 the PT rule cited
  for an RT-level cost: removed, « the RT level (DLSS off) » said. L7 the saving and the steady cost unmeasured: the saving marked
  INFERRED; the steady cost left (the fade off by default: the steady fog_solve differs from s7a's by the fade's untaken branch).
  L8 two tests added (the banks steady toward level 1; level 4 resetting mid-fade). L9 the gap's wording: corrected.

The fixes' step review (`2ef006916..6f4c37efc`, fresh Opus, high): no High; M1 mapstep's check passes builds s7b to s7d, which fade
by default and never read `rt-fog-mist-fade.flag`: fixed, the check also needs that flag's UTF-16 name in the dll. L1 the fade flag
silent when refused (the mist off) or taken: left (a test flag; the place row's `snap` shows it while the mist is by place). L2
scene_pass.h's comment omits « with the mist on, in a bounded run »: corrected (a comment; build-s7e's binary unchanged by it). L3 the
fade's normal-mist share has no CPU twin: left, as the step review's L6.
The integrity review (`main...6f4c37efc`, fresh Opus): no High; M1 « within spread at every turn » false at three point-turns of
twelve, turns 2, 4 and 6 unreported; M2 « 4.7 to 11.6 » not reproducible: the Farron bullet rewritten from all six turns (nine within
spread, the default 4.5 and 2.8 brighter at two, 1.1 darker at one; the native 3.4 to 17.4 under the original), STATE's wording with
it. L1 the snap field's flag stale in the FIXED-TOUCHED line and RETEST: corrected. L2 no passing build of the final commit cited:
build-s7e (`6f4c37efc`), its unit tests (« PASS rt scene ») in `build-s7e.log`. L3 the cost measured on build-s7a's shader, which
the pinned check now refuses: stated in « Uncertainty » (the merged default path the same by reading, not remeasured).

*After the merge* (`cacf280a2`, 2026-12-07 01:50): the launcher rebuilt (its unit tests passed), the start check `start-cacf280a2` passed
(restored, no failure), `Clear-DiskCache -Apply`: 11 build folders older than 48 h and 615 raw frames, 7.9 GB, 114.2 GB free on C:.
FIXED-TOUCHED(I-0140 t7 cutscene sun): The place journal row (native_rt_fog_mist_place) gains two fields, fade_frames (the frames inside the place level's fade so far) and snap (true by default, false with rt-fog-mist-fade.flag in a bounded run with the mist on), its buffer 192 to 256 bytes; the keys' read, the sun's call and the records unchanged; no witness rerun (a journal row only).
