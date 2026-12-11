# I-0144 result, part: 12.1 steps 1 and 3, Farron's doorway, the level-only arm

One part of [I-0144's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane A): the conclusion, the
evidence, the uncertainty and the artifacts stay in the index; the text below is moved unchanged.

## 12.1 step 1: the traced fog's share on the storm's effects, at one held moment (2026-12-04, lane A, branch `claude/peaceful-fermi-dc9184` from `main` `d3682ced2`)

**The tool** (`377c749d2`, `b4f4563e9`): share bit 33554432, a bounded run's, live: on a frame the traced fog serves, the composite keeps
DS3's own cbFog rows (or fog-no-contrast's copy) and fog_apply is neither prepared nor drawn, so the deferred pixels and the background are
fogged as `no-rt-fog.flag`'s composite fogs them, at the same frozen moment as the base's shots; the volume still solved, the frame not
judged by cause 16, counted as `composite` in `native_rt_fog_state`. Refused without the traced fog and with `rt-fog-forward` or a veil
tool (their rows patched for the traced fog would leave a mixed or unfogged frame). The YEBIS screen shafts and effect 10003's follow their
own settings and flags in both states; the traced fog's own in-scattering goes with fog_apply. `Run-AlphaCast` takes the bit.
*Step review* (`346cbf656..377c749d2`; no High, two Mediums, three Lows): M1 the comments claimed DS3's shafts come back with
`no-rt-fog.flag` (they follow their own flags; rewritten), M2 the bit under `rt-fog-forward` or a veil tool (refused), L1 the parse
comment, L2 fog_apply's inputs prepared and thrown away on a variant frame (skipped; cause 16 quiet by the variant), L3 the sheet maker's
fixed tile size (from the capture; a missing shot named): all answered in `b4f4563e9` (`build-a1b`, 187 PASS, 0 FAIL).
*Second step review* (`377c749d2..b4f4563e9`; no High, no Medium, four Lows): L1 three comments said a served frame takes zero rows and is
fogged by fog_apply (the bit's exception added), L2 the `composite` field's comment sat on the resets (moved; frames = served + missed +
composite), L3 a magenta frame with the bit is counted missed (stated in the comment: as any magenta frame, never inside a hold), L4 the
sheet maker's first shot and empty luma (named). Comments and the sheet maker only, no rebuild.

**The runs** (OBSERVED, one run each; `build-a1a` = `377c749d2`, 187 PASS, 0 FAIL; 05:15 to 05:32 Paris, the ASUS 1920x1080 window,
offline, no measure, exit 0, no fault, Eta's save restored; `tranche-6/storm/run-storm-fc.ps1`, `runs-storm.log`, `storm-fc-variants.tsv`,
`storm-fcx-variants.tsv`): `i144-storm-fc` (`i144-storm-a`'s protocol, the storm state, the eight holds, the world frozen) and
`i144-storm-fcx` (the same with `no-ffx-draw`), each hold shot as base, 33554432, base, 33554432, base (every base range 0.0, both
33554432 shots equal; `served` 13793 and 14124, `missed` 0, `composite` 1410 and 1682; 32 variant files parsed, none refused). Luma
(YAVG below the bar):

| Hold (cut, frame) | Original | Effects, traced fog | Effects, DS3's fog | No effects, traced fog | No effects, DS3's fog |
|---|---|---|---|---|---|
| 0 (0, 209.4) | 82.3 | 84.4 | 85.1 | 84.8 | 85.0 |
| 1 (1, 128.6) | 86.3 | 85.2 | 84.1 | 83.1 | 81.5 |
| 2 (3, 51.8) | 96.0 | 101.3 | 101.3 | 102.8 | 102.2 |
| 3 (4, 221.0) | 123.7 | 117.5 | 117.1 | 100.1 | 99.1 |
| 4 (5, 14.56) | 98.7 | 109.3 | 109.3 | 103.5 | 102.7 |
| 5 (5, 70.4) | 104.9 | 98.0 | 97.9 | 90.9 | 90.1 |
| 6 (5, 140.2) | 98.9 | 102.0 | 101.7 | 88.6 | 87.5 |
| 7 (5, 196.04) | 20.0 | 23.0 | 22.9 | 21.0 | 20.8 |

Sheet `storm/sheet-storm-fc.png` (`tranche-6/Make-I144StormFcSheet.py`, holds 2, 3, 4, 6).
- OBSERVED: at one frozen moment the traced fog against DS3's composite fog moves the frame by 1.1 at most with the effects drawn and by
  1.6 at most without them (pixels: at hold 0, 11 % change by more than 5 of 255; at holds 2 and 4, under 0.5 %); its share on the storm's
  effects (the difference of the two) is under 1 at every hold. INFERRED from it: the +17.6 to +38.7 of « Hold 4's veil » between
  `i144-storm-a` and `i144-storm-nf` were the effects' phase between runs, not the fog.
- OBSERVED: hold 4 is 109.3 in this run, 151.0 in `i144-storm-a`, 133.4 in `i144-storm-nf` (the original 98.7, one run): the veil in front
  of the King is there in all three native runs with the effects drawn, of a strength that changes from run to run; it is the effects'.
- OBSERVED: the King's blade carries no lightning in any native run with the effects drawn (holds 4 and 6 of `i144-storm-a`, `-nf`, `-fc`),
  the original's carries it at both (one run). Its glow at hold 6 is there in `i144-storm-nx` and absent in `i144-storm-fcx`, both without
  the effects' draws: the glow changes from run to run, not with the draws.
- INTERPRETATION (the pilot's): the traced fog takes no part in hold 4's veil; no fog default changes. The veil is the effects'
  (the family split below); the blade's lightning is not missing (« The blade across the runs » below).

**The family split** (OBSERVED, one run each; 05:32 to 06:03 Paris, `build-a1b`, the same protocol and screen, holds p86 (cut 5, 14.56)
and p95 (cut 5, 140.2) only, the world frozen, no variant; `tranche-6/storm/run-storm-split.ps1`, `runs-storm.log`, sheet
`storm/sheet-storm-split.png` by `tranche-6/Make-I144StormSplitSheet.py`): one family off a run, `i144-storm-s-models2` (`no-ffx-models`,
E03), `-s-trails` (`no-ffx-trails`, 606 and 10012), `-s-gpu` (`no-ffx-gpu`, E07). Luma at p86 / p95: the original 98.7 / 98.9, all drawn
(`i144-storm-fc`) 109.3 / 102.0, models off 143.6 / 102.1, trails off 157.0 / 96.7, GPU off 128.3 / 94.2, none drawn (`i144-storm-fcx`)
103.5 / 88.6. `native_ffx_skipped` lists no class in `i144-storm-fc` and only 606's (3D7E380) with trails off: every effect class runs.
- OBSERVED: the veil in front of the King at p86 stays with each of the three families off, and goes with every draw off. INFERRED (by
  elimination): it is the classic builders' (E01/E02, billboards and strips), the family no flag here takes away alone.
- OBSERVED: the first models-off run (`i144-storm-s-models`, 05:32) stopped on a GPU hang (`native completion timeout`, the device not
  removed, a dump in its `crashes`) during the look sweep, before the cutscene; its rerun (`-s-models2`, 05:57) ran clean. It is the first
  `native completion timeout` among the 1743 `i14*` runs' journals and the first run with `no-ffx-models` there; once, under a test flag,
  not reproduced (Uncertainty).

**The FXRs created** (OBSERVED, one run each, 06:03 to 06:16, the world not frozen; `run-storm-fxr.ps1`): `i144-storm-fxr-nat`
(`ffx-record.flag`) and `i144-storm-fxr-orig` (Reference, `ffx-draw-observe.flag`), their `ffx_create` rows read beside the holds' ticks
(466 and 504 rows). The cutscene's own FXRs (7320xx, 7321xx, 532401400) are created in both, the same ids, the same counts and the same
times to 0.2 s (732114 and 732115 15.7 s before p86, 732117, 732118 and 732121 12.1 s before, 732119 0.1 s before); the rows that differ
are the player's and the map's (201001 40 against 73, 300, 4, 840080).

**The blade across the runs** (OBSERVED, sheet `storm/sheet-blade-crops.png`, the blade's crops at p86 and p95 in every run that holds
both, and `storm/sheet-blade-all-runs.png` for all 32000010 runs): the original shows the lightning in four shots of eight
(`i141-t23a-orig` both, `i141-t24c-orig` p86, `i144-storm-fxr-orig` p95) and none at either moment in `i141-t24b-orig`; the native
shows it in four shots of ten without the world frozen (`i141-t23a-nat` p86, `i141-t24b-nat` p86, `i141-t24c-nat` p95,
`i144-storm-fxr-nat` p95, with its glow). The blade's glow and lightning come and go in both renderers.
- INTERPRETATION (the pilot's): the lightning on the King's blade is drawn natively; its absence at holds 4 and 6 of `i144-storm-a`,
  `-nf` and `-fc` was the moment the shot fell on, against one original run. The earlier « an écart (E) » (« The game's state » above)
  is withdrawn. What these shots cannot tell: whether it flashes as often and as bright as in the original (a film of cut 5, both
  renderers, would; not asked here), and the fight's own lightning (other FXRs, not run).
- OBSERVED: the veil at p86 is in six native storm runs (`i144-storm-a`, `-nf`, `-fc`, `-s-models2`, `-s-trails`, `-s-gpu`) and not in
  `i144-storm-fxr-nat`; in neither original storm run (`i141-t23a-orig`, `i144-storm-fxr-orig`).

## 12.1, « 34010010 lighter » (2026-12-04, lane A)

**The run** (OBSERVED, one run; 05:51 to 05:57, `build-a1b`, the ASUS, no graphics levels set as `i138-t10-c34010010-orig`, offline,
exit 0, Eta's save restored; `tranche-6/c34/run-c34.ps1`, `runs-c34.log`, `c34/c34-variants.tsv`, sheet `c34/sheet-c34-a.png`):
`i144-c34-a`, 34010010 from Eta's save, I-0138 tranche 10's ten holds (p5 to p95) held 15 s, the world frozen, each shot as base, 2
(the glare family served empty) and base (every base range 0.0). The window is 1280x720 on a 1920x1080 capture in both runs, so the
luma below is the game's own rectangle (5 to 1275, 40 to 740), not the whole capture's:

| Hold | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|---|
| Original | 40.8 | 45.5 | 49.1 | 48.6 | 45.7 | 39.3 | 66.8 | 38.2 | 53.5 | 39.7 |
| Native | 25.9 | 29.1 | 41.3 | 40.6 | 36.8 | 30.7 | 50.1 | 26.4 | 40.3 | 31.5 |
| Native, glare off | 23.5 | 27.8 | 35.7 | 35.4 | 35.4 | 28.7 | 38.8 | 26.3 | 36.1 | 25.4 |

- OBSERVED: the native is now darker than the original at every hold (by 8 to 17), not lighter as in I-0138 tranche 10; the glare
  family's share is 0.1 to 11.3 (hold 6, the King's armour).
- INTERPRETATION (the pilot's): « 34010010 lighter » no longer holds on today's tree; the cutscene is too dark (its cause below), not the bloom's. The bloom's strength stays where it is.

**The levers at the same held moments** (OBSERVED, one run each; 06:50 to 07:01, `build-a1b`, as `i144-c34-a`; `tranche-6/c34/run-c34-split.ps1`,
`runs-c34.log`, sheet `c34/sheet-c34-fog.png`): four of the ten moments (p5, p35, p65, p95: `i144-c34-a`'s holds 0, 3, 6, 9), the world
frozen, each shot base, 33554432 (DS3's composite fog in the traced fog's place), 131072 (the occlusion off), 1 (every set's fills off on
the pixels: the cover's dose 0), 2097152 (the local casters off), base (every base range 0.0). `i144-c34-s1` the default,
`i144-c34-s2` with `rt-fill-witness.flag` (every set's fills kept, `native_rt_fill_witness` on). The game's rectangle's luma, base then
each lever minus it:

| Moment | Original | `-s1` base | DS3's fog | Occlusion off | Fills off | Local casters off | `-s2` base | DS3's fog | Fills off |
|---|---|---|---|---|---|---|---|---|---|
| p5 | 40.8 | 25.8 | +13.3 | +1.7 | -1.1 | +0.0 | 26.1 | +13.3 | -1.6 |
| p35 | 48.6 | 40.7 | +14.2 | +2.4 | -8.0 | +0.1 | 41.1 | +13.9 | -8.5 |
| p65 | 66.8 | 50.1 | +5.8 | +6.6 | -8.8 | +1.2 | 51.9 | +5.2 | -10.5 |
| p95 | 39.7 | 31.2 | +7.3 | +2.5 | -1.7 | +1.3 | 31.5 | +7.3 | -2.0 |

- OBSERVED: DS3's composite fog in the traced fog's place brings the frame to 39.1, 54.9, 55.9 and 38.5 against the original's 40.8,
  48.6, 66.8 and 39.7 (p65 the King's armour, the glare's moment), and on the sheet the original's bluish veil over the nave comes back
  with it; the traced fog's own shows almost none. Keeping every set's fills (`-s2`) moves the base by 0.3 to 1.8.
- INTERPRETATION (the pilot's): 34010010's darkening since I-0138 tranche 10 is the traced fog's (D-0320, after it): in this dark
  nave the traced light at the cells is small and the albedo bound (1) keeps the medium from carrying DS3's authored colour, so the
  veil the original lays over the nave is missing. INFERRED, not measured: the same thin medium makes the bridge's distant statues
  stand out (Thomas, 2026-12-04 06:55). Under D-0333 the answer is not DS3's fog back but the traced medium worked toward the
  original's intent, judged on sheets.

### The Peak's turned sun and the cutscenes (Thomas, 2026-12-04 07:08: in play a sun out of frame does not matter, a cutscene losing it would)

- READ (`10_options_and_passes.inc`, `ApplyNativeSunShaft`): the zones' turn (D-0325, D-0329) and the drawn disc's (D-0327) are cleared while
  the view's key area is a cutscene area (2xxxxxxxx, reason `cutscene`) or an act's record override stands (`cutscene act`): a cutscene
  keeps DS3's own sun and disc.
- OBSERVED: `i144-storm-fc`'s journal, `native_rt_sun_turn_applied`: the turn (45 degrees) in play, cleared (`cutscene`) from 32000010's
  start to its last hold, back after it; 32000000's view keys are 232000000 (`i141-t24a-c32000000-nat`, the game's own keys), the same
  cutscene area. 32000020 has no native run since D-0325 (INFERRED: the same rule, its keys not read).

## 12.1 step 3: the traced fog as a modern medium (2026-12-04, lane A; D-0333, D-0334)

The study and its references: [`tranche-6/medium/STUDY-MEDIUM.md`](tranche-6/medium/STUDY-MEDIUM.md). Thomas's frame (D-0334, 07:06 and
07:10): cutscenes faithful to the original's picture, play freer; a strong departure as an option.

### M2, the place's own reference light (`58fd8e122`, test flag `rt-fog-place.flag`)

- What the code does: `fog_place` (`rt_reflect.hlsl`), one group after `fog_solve` with the means back in their read state, averages the
  distance and height means (rgb A, a S) at a 32 x 18 grid of view pixels, each sampled as `FogEval` samples a pixel, and smooths them by 1/8
  a frame into the sky buffer after its 16 bytes (64 bytes viewed, read back with the sky). Under the bit, `FogEval`'s reference per term is
  Col0 x S_place + A_place in place of Col0 / 4 + the sky, the albedo bound the free one (16): a pixel at the place's mean light gets the
  record's authored colour, a brighter one more, a darker one less. Refused under `no-rt-fog`, with `rt-fog-identity`; it refuses
  `rt-fog-forward` (those rows take J_ref). `native_rt_fog_reference` carries `place_d`, `place_h`; `native_rt_fog` its `place`.
- Why: the record's colour was authored against the place's own light, not the open sky's (STUDY-MEDIUM « Why »); in a cutscene (34010010)
  this keeps the original's veil on average (D-0334's fidelity) while the traced light shapes it.
- The code since (the final review's L2): the smoothing 1 - exp(-dt / 1 s); `rt-fog-place.flag` retired (refused, a row), M2 the default
  (D-0335), `no-rt-fog-place.flag` the way back; a non-finite sample left out alone, a frame with none counted (`place_missed`) and
  D-0320's pair (the sky's reference, bound 1) until the place is written (the final review's M1).
- Step review (`a572d6c3e..58fd8e122`): no High. M1, the smoothing (1/8 a frame, about 0.13 s at 60 fps and frame-rate bound, where
  M2 says seconds): fixed in `59fdfaeaf` (1 - exp(-dt / 1 s) from the CPU's frame time in `fog_misc.w`; a frame that resets the volume's
  history, a cut, takes the new value whole). M2, the sampled rho and bound counts against the open sky's J_ref under the flag: fixed (each
  term's place reference once written). L1, the pipeline made mid-encode: fixed (`PrepareFogPlace` in `RtFogFrame`, its failure the
  tool's). L2, the fixed 32 x 18 grid at other aspects: left, documented (an area mean of the view, its spacing unequal). L3, a sky
  instance's surface (the eclipse's disc) counted by `fog_place`, left out by `fog_apply`: left, a named limit in the shader. L4, comments
  naming a 16-byte buffer: fixed. L5: `static_assert(kRtFogSkyBytes <= 256)` and the build's `RT_FOG_SKY_BYTES` comparison added; the
  offsets 16, 32, 48 stay literals in the shader and in the CPU's indices.
- Second step review (`2c0488317..59fdfaeaf`): H1, `GetTickCount64`'s 10 to 16 ms steps gave two frames of one tick dt 0 and weight 1
  (the raw mean, unsmoothed at 120 fps): fixed in `21d4f7fb8` (a steady clock; dt 0 keeps the value; dt clamped to 4 s, no step at 1 s).
  M1, a pipeline failure left the free bound on with the open sky's reference, silently: fixed (the user's own bound back, the reason in a
  `native_test_flag` row). M2, the layout not tied: fixed (`RT_FOG_PLACE_*_BYTE` / `kRtFogPlace*Byte` named, compared, used by the shader
  and the CPU, a `static_assert` on them). M3, the rho rows not saying their reference: fixed (`"reference": "sky"` or `"place"`). L1, the
  comments' layout: fixed. L2, a cut's rejected mean kept the value from before the cut: fixed (the flag cleared).

- Third step review (`c3610a322..21d4f7fb8`): no High. M1, a mutable static in `CollectNativeRtScene` (the failure row's latch) failed
  Test-ThreadAffinity, so Test-Project: fixed in `e2d010bbd` (`TakeRtFogPlaceFailure`, handed over once under the renderer's lock). M2, the
  reference row's literal indices and CPU arrays of 16 floats not tied to `kRtFogSkyBytes`: fixed (`kRtFogSkyBufferBytes`,
  `kRtFogSkyFloats`, the named offsets in the row). L1, the user's bound stored after the flag as a plain bool: fixed (stored first, an
  atomic, the flag released and acquired). L2, the failure row not saying the bound in force: fixed (`albedo_bound`). L3, the unit test
  passing the old step at 1 s: fixed (continuity checked). L4, the 4 s clamp unnamed: fixed (`kRtFogPlaceGapMs`). L5, the albedo state row
  not saying its reference: fixed (`albedo_reference`).
- Fourth step review (`83a5b5069..e2d010bbd`): no High. M1, the failure row could read the bound before the render thread restored it, and
  never correct it: fixed (the bound restored first, then recorded with the failure under the lock; `TakeRtFogPlaceFailure` hands both).
  L1, `albedo_reference` « sky » before the first sampling: fixed (« none »). L2, the failure row's buffer 2 bytes from full: fixed (512).
  L3, the clamp's test with literals: fixed (from `kRtFogPlaceGapMs`). Build `build-a1g`; Test-ThreadAffinity passes.

### M2 on 34010010, the four held moments (OBSERVED, one run each)

07:39 to 08:00, the ASUS, offline, Eta's save restored by hash each run (`restoration ok: True`), `tranche-6/c34/run-c34-split.ps1
-Variants '33554432:1500 0:1500'`, `runs-c34.log`. `i144-c34-f1` `rt-fog-place`, `-f2` with `rt-fog-local`, `-f3` with `rt-fog-g6` (all three
`build-a1d`), `-f4` `rt-fog-place` on `build-a1f` (`e2d010bbd`, the three reviews' code). The game's rectangle's luma, base / DS3's fog
(share bit 33554432):

| Moment | Original | Today (`-s1`) | M2 (`-f1`) | M2 (`-f4`) | M2 + local lights (`-f2`) | M2, g 0.6 (`-f3`) |
|---|---|---|---|---|---|---|
| p5 | 40.8 | 25.8 / 39.1 | 36.7 / 39.2 | 36.4 / 39.2 | 50.1 / 39.2 | 35.6 / 39.1 |
| p35 | 48.6 | 40.7 / 54.9 | 52.7 / 54.1 | 52.8 / 54.1 | 65.3 / 54.3 | 54.4 / 54.6 |
| p65 | 66.8 | 50.1 / 55.9 | 56.4 / 55.9 | 56.3 / 55.9 | 66.7 / 55.9 | 57.5 / 55.9 |
| p95 | 39.7 | 31.2 / 38.5 | 35.1 / 38.7 | 35.0 / 38.7 | 43.7 / 38.7 | 35.7 / 38.8 |

- OBSERVED: M2 brings each moment within 0.4 to 3.7 of DS3's fog (p95 the farthest: 3.6 `-f1`, 3.7 `-f4`; `-f4`'s p5 is the first of its two
  base shots, 36.4, the second 36.6) and the original's bluish veil back over the nave (sheets
  `c34/sheet-medium-m2.png`, `c34/sheet-medium-f123.png`); `-f4` reproduces `-f1` within 0.3. Journal (`-f4`): `place_valid` true from the
  first reference rows, `place_d` about (0.015 to 0.070, 0.011 to 0.020, 0.009 to 0.013) against the sky's (0.065, 0.021, 0.008), its
  `a` (S, the sun's share) about 0 in the nave; 20 albedo rows `"albedo_reference": "place"`, 3 `"sky"` (before the first write); no
  `native_test_flag` failure row.
- OBSERVED: the local lights in the medium (`-f2`) draw the left window's shaft at p5 (the original has a bright left window) and lift every
  moment by 8.6 to 13.4 over M2 (+9.3, +16.7, -0.1, +4.0 against the original); g 0.6 (`-f3`) moves M2 by -0.8 to +1.7.
- INTERPRETATION (the pilot's): M2 is the cutscenes' medium (D-0334, 07:10: faithful); the local lights' shafts are the play's option,
  their scattering too strong as it stands (a dose to find, on the bridge too). Proposal sheet for Thomas:
  `c34/sheet-medium-proposal.png` (original, today, M2, M2 + the local lights). No default changes before he has seen it.
- Thomas, 2026-12-04 10:35 (the project chat, on that sheet): « Oui M2 est bien ». The pilot's proposal (10:35): M2 the default in play and
  in cutscenes once the bridge confirms it in play, the local lights in the medium a play option over it at a dose to find.
  Thomas, 10:36: « Oui d'accord » (D-0335); 10:38: « En vrai c'est mieux avec lumières locales, la fenêtre là c'est bien »: the local
  lights' shaft kept, their dose to find so that the rest is not washed out, then a sheet again (the play's default to settle on it).

### M2 on the Peak bridge, in play (OBSERVED, one run an arm)

`Run-I144Fog.ps1 -Part bridgem2` (`8cf3ff341`, `build-a1g`, the ASUS, offline, the save restored by hash each run, `tranche-6/runs-brm.log`):
i144-br4's chain of eight hops to Thomas's bridge mark and its ring of six looks, three arms: the default (`i144-brm2-peak-bridge-default`), M2
(`-place`, `rt-fog-place`), M2 with the local lights (`-placel`); the original is i144-br4's. `i144-brm` (10:30) stopped at its first arm: a
Windows file picker took the foreground at 10:33 (Thomas editing his settings), Pilot-Game refused the steps; no frame of it is used. The
rerun (10:37 to 10:49): the chain stood in the three arms, no fault. The frame's luma under the title bar, steps 8 to 14:

| Arm | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|---|---|---|---|---|---|---|---|
| Original (`i144-br4`) | 110.7 | 170.5 | 167.7 | 149.2 | 126.5 | 119.8 | 108.9 |
| Default | 132.3 | 177.2 | 169.8 | 146.9 | 131.0 | 129.4 | 131.4 |
| M2 | 141.3 | 177.3 | 168.5 | 148.2 | 135.3 | 139.1 | 139.5 |
| M2 + local lights | 144.8 | 177.1 | 168.1 | 146.9 | 134.4 | 137.3 | 141.0 |

- OBSERVED (`medium/sheet-bridge-m2.png`, `medium/crop-bridge-m2.png`, step 13 at full size): under M2 the far statues and the castle
  behind the bridge take the haze the original lays on them; in the default they stand out dark and sharp (Thomas, 06:55). The local
  lights change the open view by 1.8 at most at steps 9 to 14 (3.5 at step 8). The sun's place differs from the original's in the three native arms (D-0329's turn), so
  the frames' levels are not the original's.
- INTERPRETATION (the pilot's): M2 holds in play; D-0335's condition is met. Thomas's eye on this sheet not recorded; the final review's
  M2 and the d35 run's departures (« Reviews at the merge ») qualify it.

### The local lights' dose on 34010010 (OBSERVED, one run a dose)

`4c6416cfc` (`build-a1h`): the local lights' term in fog_solve times a dose 2^-k, k in two mode bits (17 and 18), asked by
`rt-fog-local-50`, `-25`, `-12.flag` with `rt-fog-local` (bounded runs' test tools); the journal's `native_rt_fog` row says `local_dose`.
10:50 to 11:04, the ASUS, offline, Eta's save restored by hash each run, `run-c34-split.ps1 -Variants '0:1500'` with `rt-fog-place
rt-fog-local` and the dose's flag (`runs-c34.log`): `i144-c34-d50`, `-d25`, `-d12`. The game's rectangle's luma (the original's and
M2's from the table above, `-f4`; the dose 1 is `-f2`):

| Moment | Original | M2 | Dose 1 | 1/2 | 1/4 | 1/8 |
|---|---|---|---|---|---|---|
| p5 | 40.8 | 36.4 | 50.1 | 43.9 | 40.9 | 38.7 |
| p35 | 48.6 | 52.8 | 65.3 | 60.7 | 58.8 | 57.2 |
| p65 | 66.8 | 56.3 | 66.7 | 61.4 | 58.8 | 57.6 |
| p95 | 39.7 | 35.0 | 43.7 | 43.6 | 39.4 | 37.4 |

- OBSERVED (`c34/sheet-medium-dose.png`, the four moments; `c34/sheet-medium-dose-p5.png`, p5 at full size): the dose 1 draws the
  left window's shaft strongly and lifts the whole nave; 1/2 keeps a visible shaft, the rest +3.1 to +12.1 over the original at p5, p35
  and p95; 1/4 lays the original's level at p5 and p95 (+0.1, -0.3), its shaft a faint veil; 1/8 almost none.
- INTERPRETATION (the pilot's): under M2 alone the place's albedo meets its bound (16) in that dark nave; the local term raises the
  place's reference, the bound no longer holds and the whole medium brightens with the dose, not only the shaft. The dose is the
  play's (D-0335: cutscenes keep M2 alone). Sheet to Thomas, 2026-12-04 11:11 (the pilot's recommendation 1/2, the window he liked;
  1/4 the original's level).

### M2 the default (`5bc2ec7a7`, `build-a1i`; OBSERVED, one run)

D-0335: the place's reference on by default wherever the traced fog runs and the identity does not (`no-rt-fog-place.flag`, a bounded
run's test tool, gives back D-0320's reference and bound 1); `fog_place` warmed before the first frame (the warm list's fourth fog
compute); its failure the fog's since the step review below. `i144-c34-m2def` (11:04 to 11:09, no flag): 36.6 / 53.2 / 56.3 / 35.0,
`-f4`'s M2 within 0.4; the startup row `"default":"D-0335"`, `"albedo_bound":16`, `"place":true`; 19 albedo rows `"place"`; the warm
21 of 21; `restoration ok`.

**Fifth step review** (`d2c2bdcda..5bc2ec7a7`, the dose and M2 the default; fresh Opus, high; no High): **M1** fog_place's failure
gave D-0320's picture back in play, a fallback since D-0335 (D-0262): now the fog's failure (FailRtFog, its message and the clean
close), the failure note's plumbing removed. **M2** Run-I144Fog's check judged the place from the startup row alone: a failed place now
fails the fog (`native_rt_fog_failed`, checked), and the last state row's `albedo_reference` must be `place` (or `none`). **M3** the
`forward` and `effects` arms refused on a D-0335 build: both take `no-rt-fog-place`; `bridgem2` rewritten for the new builds (the
default, `no-rt-fog-local`, D-0320's reference). **L1** stale comments (the warm list's four computes, the failure row, the error's
text, the row layout), **L2** a comment moved onto the dose's line, **L3** `rt-fog-place` accepted and cleaned again by
Run-StartupTrace for older build folders: fixed. No runner part uses the dose flags (their check left to the part that will).

### D-0336: the local lights in play at their physical dose, cutscenes M2 alone

The code's names now (the final review's L2): the frame's `rt_cutscene` (was `rt_cutscene_view`), 04's `ReadRemoFlags` (was `ReadRemoChain`).

Thomas, 11:34 « Oui » to the coordinator's 1/2, then 11:35 « Non 1/1 plutôt » (D-0336): the local lights in the medium on by default in
play at the dose 1 (`kRtFogLocalPlayDose` 0); a cutscene's view (05's `cutscene_view`, D-0330's test, carried by the frame as `rt_cutscene_view`, its
change a `native_rt_fog_local` row) turns them off for the frame, unless `rt-fog-local.flag` (now the test tool
that keeps them in cutscenes; `no-rt-fog-local.flag` the way back, `rt-fog-local-100.flag` the physical dose). The shadow ratio's volumes
follow the lights asked, not the frame's, so a cut in or out of a cutscene makes nothing again; a change of the frame's bits restarts the
fog's history. Run-I144Fog's check reads the default from the row's `local_cutscene`.

**Sixth step review** (`5bc2ec7a7..bad3fbfe0`; fresh Opus, high; no High): **M1** `rt-fog-local` and `rt-fog-local-unshadowed` dropped
silently where the local lights are off, the runner expecting them on with `no-rt-fog-local`: refusal rows, `no-rt-fog-local` wins in
the runner. **M2** the cutscene state handed through a global atomic, which the render worker may read a frame early (the next
collect's) and so restart the history away from the cut: the frame now carries it (`rt_cutscene_view`, 13b from the collect's
`cutscene_view`), the atomic removed, the journal row on the game side alone. **M3** Run-I144Fog's no-local arms
(`local`'s `fog` and `fog-v4`, `states`' `fog-v1`, `cost`'s `gpu`) took the local lights by default: `no-rt-fog-local` added. **M4**
stale comments (RtFogFrame's contract, the flags' names): rewritten. **L1** this section's title, **L2** `local_dose` printed 0 when
the local lights are off, **L3** the dump's ratio only on a frame that wrote it: fixed. **L4** no runner check of `local_dose` (no part
uses the dose flags), **L5** a cutscene act keyed on the map's area counts as play (D-0330's test, its open point): left.

`i144-c34-d36` (`build-a1k`, 11:50 to 12:01): a Windows file picker (PickerHost) took the foreground, Pilot-Game refused the steps, no
hold shot; the save restored by hash. Not used.

**Seventh step review** (`bad3fbfe0..341cd09c7`, the sixth's answers; fresh Opus, high; no High): **M1** the cost part's `veil-gpu`
took the local lights while `gpu` did not: `no-rt-fog-local` added. **L1** comments (RtFogFrame's reset causes, the ratio's pair, the
dump, `rt_cutscene_view`'s exception, the runner's header), **L2** the journal row's static in the thread-affinity allow-list, **L3**
this section's stale name and its pending runs: fixed. Its criteria otherwise held (the frame's own cutscene state, the reset, the
refusals, the runner's marks against Run-StartupTrace's pattern, the dump).

**Control runs (OBSERVED, one run each).** `i144-c34-d36b` (`build-a1l`, 12:43 to 12:47): 50.0 / 65.7 / 66.7 / 43.6, the dose 1's
values (`-f2`): the local lights stayed on through 34010010, its `native_rt_fog_local` row `cutscene_view` false: that cutscene's view
is keyed on the map's area (D-0330's test misses it, as the ceremony's act window). Fix (`build-a1m`): the cutscene test is also a Remo
cutscene playing (04's `ReadRemoChain`, Man+0x154 bit 0, the hold tools' reading, read by the same collect: 05's `remo_playing`), the
frame's `rt_cutscene_view` = `cutscene_view` or `remo_playing`. `i144-c34-d36c` (12:59 to 13:05): 36.5 / 53.6 / 56.3 / 35.2, M2's
(`-m2def` 36.6 / 53.2 / 56.3 / 35.0); its rows: play, then `remo_playing` true with `in_medium` false, then play again.
`Run-I144Fog -Part bridgem2 -Prefix i144-brm3` (`build-a1l`, 12:47 to 13:00, the bridge in play; `runs-brm.log`), steps 8 to 14:

| Arm | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|---|---|---|---|---|---|---|---|
| The default (D-0336, `-d36`) | 141.8 | 179.2 | 168.3 | 147.0 | 134.9 | 135.0 | 138.8 |
| M2 alone (`-m2only`) | 140.0 | 178.6 | 167.1 | 147.8 | 133.7 | 137.4 | 140.1 |
| D-0320's reference (`-sky`) | 133.9 | 179.2 | 169.3 | 146.7 | 132.1 | 129.1 | 131.8 |

Each within 4.1 of its 10:37 twin (`-placel`, `-place`, `-default`); the startup row `"local":true,"local_cutscene":false`,
`"local_dose":1`; one `native_rt_fog_local` row, play. D-0336 holds in play (`build-a1l`, before the Remo test: it changes a play
frame only if the Remo byte's bit 0 is set in play, which `-d36c`'s play rows do not show) and in 34010010 (`build-a1m`).

**Eighth step review** (`d49db6945..5fa3c0675`, the Remo test; fresh Opus, high; no High): **M1** D-0330's sun-caster test misses
34010010 too (its view map-keyed): play's casters through that whole cutscene since D-0330, not only the ceremony's act window: an
open point (« Uncertainty »), D-0330's code unchanged here. **L1** comments and the field's name (`rt_cutscene` now), **L2** the raw byte
in the row (`remo_flags`; bit 5, the original's world-stop gate's other half, and the edges' timing unread), **L3** `ReadRemoFlags`,
three reads, **L4** the builds named above: fixed.

### Reviews at the merge (12.1 steps 1 and 3)

**Final review** (`main...338906cf0`, main `f44be1f37`; fresh Opus, xhigh; no High, three Medium, ten Low):
- **M1** under the place's bit, a frame whose 576 samples were not all finite left the place unwritten (on a cut) and `FogEval` then took
  the open sky's reference with the place's bound 16, 5a's unvalidated picture, unjournaled: fixed in `fa605ba43` (each non-finite sample
  left out alone, the mean over the finite ones; a frame with none counted, `native_rt_fog_reference`'s `place_samples` and
  `place_missed`; until the place is written D-0320's pair, the sky's reference with bound 1, in the shader and the CPU's count).
- **M2** D-0335 and D-0336 flip game-wide defaults on two measured places (34010010 and the Peak bridge, whose lower frame M2 makes
  milkier: +4 to +10 luma over D-0320's default at steps 8, 12 to 14; +9 to +31 over the original, part of it the sun's turn, D-0329), with no recorded word of Thomas on `medium/sheet-bridge-m2.png`;
  5a's sheet places (Irithyll's back view, the Road, Firelink's chair) not rerun: the places named in « Uncertainty », the sheet added
  to STATE's list for Thomas; a control run of the 5a places under the defaults asked of the coordinator (below).
- **M3** the knobs part's `fogfree` arm drew the default since D-0335: `no-rt-fog-place` added (`fa605ba43`).
- **L1** « within 0.5 to 3.5 »: 0.4 to 3.7, the base shots named. **L2** stale code descriptions: a line under each section.
  **L3** IN-FORCE's fog line restored (g 0.2, the ways back, cutscenes M2 alone), D-0304's and D-0332's clauses restored, five lapsed
  rows archived (`.project/archive/2026-12-04/IN-FORCE-lapsed-rows.md`) for the 40 KB target; the other rewordings keep their meaning
  and stay. The Remo extension of « a cutscene » is not in D-0336's LOG text (« its key A a cutscene file's area, D-0330's test »): the
  code applies D-0336's « cutscenes M2 alone » to 34010010, whose view is map-keyed; the LOG's parenthesis waits for Thomas's words
  (D-0309), « Uncertainty ». **L4** the fog's traced density where a zone asks kept in ROADMAP 12.1 step 3. **L5**, **L6** refusal rows
  (no-rt-fog-place under no-rt-fog or the identity, a beaten dose flag, albedo-free under the place, `rt-fog-place.flag` retired) and
  the runner's place expectation by build: `fa605ba43`. **L7** no run of the final code: the control run below. **L8** the Remo read
  with the local lights only: fixed; `fog_place` warmed under `no-rt-fog-place` (a bounded run's tool): left (the warm count fixed at
  four). **L9** the dose mask in the static_assert: fixed. **L10** RETEST's row: one scene field, rewritten.

**Ninth and tenth step reviews** (`338906cf0..fa605ba43`, `fa605ba43..22455b821`; fresh Opus, high; no High): the ninth's **M1** the
place's missed frames read back with the albedo sampling alone (a bounded run's): in play nothing journals them, a limit recorded here
(the frames are served and drawn with D-0320's pair after a cut whose 576 samples are all non-finite, or the previous place off a cut);
**L1** the runner's older-build place expectation, **L2** RT_FOG_ALBEDO_BOUND compared by the build, **L3**, **L5** comments and the
beaten dose flag's reason, **L4** `albedo_bound_used` in the fog state row: fixed (`22455b821`). The tenth's **M1** d35 and bridgem2
check a D-0335/D-0336 build before any launch, **M2**, **M3** FogEval's comment (what byte 52 counts; no unrecorded acceptance),
**L1** `albedo_bound_used` after the first sampling only, **L2** the comment's « first frame », **L3** the runner's stop on « sky » kept
on purpose and said, **L4** the runner checks the bound used: fixed (`0d08aacd9`).

**Control runs after the final review (OBSERVED, one run each; the ASUS, 1920x1080, offline, saves restored by hash).**
`i144-c34-fin` (`build-a1p`, 14:30 to 14:34; `c34/runs-c34.log`): 36.4 / 53.3 / 56.4 / 35.2, M2's; its `native_rt_fog_local` rows play,
then `remo_playing` true with `remo_flags` 1 and `in_medium` false, then play; `place_samples` 576 and `place_missed` 0 in every
reference row after the first. `Run-I144Fog -Part d35 -Prefix i144-d35` (`build-a1q`, 14:35 to 15:13; `runs-d35.log`): 5a's seven
views, D-0335 + D-0336's default (`d36`) and D-0320's reference (`sky`, `no-rt-fog-place` and `no-rt-fog-local`), each run's last
state row `albedo_reference` place with `albedo_bound_used` 16 (d36) or sky with 1 (sky), `place_missed` 0, no refusal row; the
originals 5a's `i144-f5b-*-orig` (another build and day: their luma a guide, not a pair). Sheets `tranche-6/medium/sheet-d35-*.jpg`
(`Make-I144D35Sheets.py`), the whole frame's luma, three holds' mean:

| View | Original (5a) | D-0320 (`sky`) | Default (`d36`) |
|---|---|---|---|
| The Road | 64.5 | 48.0 | 52.8 |
| The Road, back | 81.9 | 57.1 | 57.1 |
| Irithyll | 87.5 | 87.0 | 92.0 |
| Irithyll, back | 68.0 | 67.7 | 69.4 |
| Firelink | 51.2 | 43.7 | 44.0 |
| The Cathedral | 40.5 | 27.9 | 29.3 |
| Farron | 38.6 | 33.9 | 41.6 |

- OBSERVED: Firelink (the chair's view) and the Road's back view unchanged by the default (0.3, 0.0); the Road and the Cathedral a little
  closer to the original; Irithyll's distance hazier (+5.0, its lower half +3.7 over D-0320's, the original darker there).
- OBSERVED, a departure: at Farron the left doorway, seen from the dark interior, glows bright cyan under the default where the original
  and D-0320's are dark (`sheet-d35-farron.jpg`); the Road's sky gap is lighter too. INFERRED (not split by a run): M2's reference is the
  view's mean light, low inside, so the fog seen outside rises toward the bound 16; whether the local lights add to it is unmeasured
  (an M2-only arm). For Thomas's eye with the bridge's sheet; the coordinator's decision (Thomas's delegation, 2026-12-04 13:51).
  Decision (the coordinator, under that delegation, 15:14): merge as it stands; Farron's doorway the next thread's first point.

**Integrity review** (`main...395cbb8e3`; no High, two Medium, five Low; no check weakened, no scene-keyed code, no work cut in a compared
arm; the c34, bridge and d35 tables and journals recomputed and found as recorded): **M1** the bridge's « +4 to +10 over the original »
was over D-0320's default (+9 to +31 over the original, part of it the sun's turn): rewritten. **M2** the Uncertainty line and STATE
not naming the d35 departure: rewritten. **L1** « 1.8 at most » at steps 9 to 14 (3.5 at step 8), **L2** D-0335's condition a pilot's
reading, now pointed to the reviews, **L3** this RESULT's « Artifacts » line for 12.1 (WarmTotal's +1, the near check's `[,}]`), **L4** the
Conclusion's 12.1 paragraph and its cost not measured under the new defaults, **L5** two step-1 lines marked INFERRED: fixed.

**The merge** (2026-12-04): `Test-Project -MergeGate` passed on `9527d0131` (the VALIDATED gate's fixture cases 63 of 63, FIXED-TOUCHED answered);
merged into `main` as `0fbf1a1c2`; the launcher rebuilt there (186 PASS); the start check `start-0fbf1a1c2` passed (15:36 to 15:37, the world
in 2.8 s, no refusal, restored). The disk rotation stopped at once, the game started by another lane: 0 deleted (one build folder older than
48 h left; 351.7 GB free).

## 12.1: Farron's doorway, the place weighted by the fog seen (2026-12-04, lane A, branch `claude/competent-northcutt-1deacb` from `main` `93ba70424`)

The d35 departure (« Reviews at the merge » above): under D-0335 + D-0336 Farron's left doorway, seen from the dark interior, glows bright cyan where
the original and D-0320 are dark.

- READ (`i144-d35-farron-d36`'s journal): one fog record for the nine sets, inside and out (record 1, FogCol (0.116, 0.132, 0.138)); the place's
  reference, the view's area mean, is the interior's dim reddish light (A (0.041, 0.027, 0.036), S 0.008), so rho = (2.6, 4.3, 3.5): the fog seen
  outside, lit by a light several times the interior's, comes out several times the record's colour, its green the strongest (the reference's red
  cast divided out: the cyan).
- The cause: M2's estimator. The area mean weighs a near wall, where the fog hardly shows, as much as the doorway's far plane, where all of it is
  seen. Fix (`7376aea37`, `21ae4548f`, `5a4bcc5ef`): `fog_place` weighs each of its 576 samples by its fog's share of the picture as `FogEval`
  composes it, d (1 - h) for the distance mean and h for the height mean (`FogAmounts`, FogEval's own expression with the pixel's record, factored
  out), plus a floor `RT_FOG_PLACE_FLOOR` 1e-4 (`kRtFogPlaceFloor`, compared by the build): a view without fog gives the area mean of before. A sample
  whose traced fog the player does not see weighs the floor alone: no surface (the opaque sky's forward rows drawn over it) and a sky instance's
  surface (`FogSkySurface`, fog_apply's test factored out). For one record, at steady state, the view's fog then sums to the record's colour. No new
  bound, nothing keyed on a scene. Unit test (rt_fog.h's CPU copy of the weights; the shader's expression is not compared, the floor
  is by the build): Farron's record with illustrative lights (the area mean doubles and greens the doorway's fog, the
  weighted place keeps its level and hue).
- Step review (`2dd7e8d0f..7376aea37`; fresh Opus, high; no High): **M1** the depth-1 samples and a sky instance's surface carried the heaviest
  weights though their traced fog is not seen: fixed (`21ae4548f`, the floor alone). **L1** comments claiming more than the code (the sum's
  conditions, « four times »), **L2** the test's numbers illustrative, not d35's: fixed.
- Second step review (`7376aea37..21ae4548f`; no High): **M1** « the sky's rows are drawn over every depth-1 pixel » not shown: a depth-1 pixel no
  0x1F row covers (no sky model, one not yet streamed) is still fogged but not weighed, a named limit in the shader (`5a4bcc5ef`), unmeasured.
  **L1** to **L4** wording (the factor, the mirror of the weights, the floor in the sum's exceptions, a wrap): fixed. Criteria held: FogSkySurface is
  fog_apply's former test token for token, its output unchanged for every view; fog_place's resources bound and readable at its dispatch.

**The split and the fix at the same view (OBSERVED, one run an arm).** `Run-I144Fog -Part farron` (the d35 Farron view, the ASUS, 1920x1080,
offline, the save restored by hash each run; `tranche-6/runs-farron.log`), 16:14 to 16:26: `i144-fd1` on `build-a1q` (main's code), `i144-fd2` on
`build-a2b` (the fix), each the default (`d36`) and M2 alone (`m2`, `no-rt-fog-local`). Every run's last fog state row `albedo_reference` place,
bound 16; `place_missed` 0 in the reference rows. The whole frame's luma and the doorway's (the box x 14 to 236, y 200 to 640) of the three holds' mean, the doorway's
green over red (`Make-I144FarronSheet.py`; sheets `tranche-6/medium/sheet-farron-door.jpg`, `crop-farron-door.png`):

| Arm | Frame | Doorway | Green / red | The place (`native_rt_fog_reference`, A; S) | rho |
|---|---|---|---|---|---|
| Original (5a's `i144-f5b-farron-orig`) | 38.6 | 54.0 | 1.08 | | |
| D-0320 (`i144-d35-farron-sky`) | 33.9 | 46.6 | 1.10 | | |
| Before, the default (`fd1-d36`) | 41.6 | 161.4 | 1.39 | (0.041, 0.027, 0.036); 0.008 | (2.63, 4.34, 3.46) |
| Before, M2 alone (`fd1-m2`) | 44.3 | 195.0 | 1.26 | (0.017, 0.011, 0.012); 0.008 | (5.66, 9.13, 8.61) |
| After, the default (`fd2-d36`) | 36.1 | 83.1 | 1.07 | (0.032, 0.044, 0.073); 0.130 | (1.43, 1.30, 1.00) |
| After, M2 alone (`fd2-m2`) | 36.1 | 83.7 | 1.07 | (0.016, 0.018, 0.019); 0.130 | (1.77, 1.73, 1.63) |

- OBSERVED: the local lights do not make the cyan (M2 alone is brighter still, 195); the weighted place takes the doorway's light (the sun's share
  S 0.130 against 0.008) and brings the doorway from 161 to 83 and its hue to the original's (1.07 against 1.08); the frame 36.1 (the original 38.6).
  The doorway stays lighter than the original (83 against 54), a grey haze over the far post where the original keeps it dark.
- INTERPRETATION (the pilot's): the cause is corrected, not bounded; the doorway's remaining haze is one reference for the whole view (the
  interior's samples still weigh a little, so the doorway's fog carries a little more than the record's colour), a lit medium's departure in play
  (D-0334) for Thomas's eye on the sheet.

**The other places under the fix (OBSERVED, one run each; `build-a2b`, the ASUS, 1920x1080, offline, every save restored by hash).**
`Run-I144Fog -Part d35d -Prefix i144-d2` (16:37 to 16:56, `runs-d35.log`): the seven d35 views, the default only (each last state row
`albedo_reference` place, bound 16, `place_missed` 0); its fourth arm on the d35 sheets (`Make-I144D35Sheets.py`, the later prefix;
`tranche-6/medium/sheet-d35fix-*.jpg`, `d35fix-luma.json`). The whole frame's / upper half's luma, three holds' mean:

| View | Original (5a) | D-0320 (`sky`) | Default before (`i144-d35`) | Default after (`i144-d2`) |
|---|---|---|---|---|
| The Road | 64.5 / 58.5 | 48.0 / 43.6 | 52.8 / 53.0 | 47.4 / 42.5 |
| The Road, back | 81.9 / 90.0 | 57.1 / 61.5 | 57.1 / 61.5 | 57.1 / 61.5 |
| Irithyll | 87.5 / 104.1 | 87.0 / 98.8 | 92.0 / 105.0 | 91.5 / 104.0 |
| Irithyll, back | 68.0 / 72.8 | 67.7 / 68.2 | 69.4 / 70.9 | 69.4 / 70.6 |
| Firelink | 51.2 / 44.7 | 43.7 / 31.5 | 44.0 / 32.2 | 44.8 / 33.7 |
| The Cathedral | 40.5 / 43.2 | 27.9 / 24.5 | 29.3 / 27.0 | 30.3 / 28.9 |
| Farron | 38.6 / 41.3 | 33.9 / 31.1 | 41.6 / 43.5 | 36.1 / 34.7 |

The same holds' blue over red (whole / upper half), and each run's last fog state row's sets at the albedo bound (`albedo_bound_met`,
of `albedo_sets`; `runs-d35.log`'s CHECK rows), before / after:

| View | Original | D-0320 | Before | After | Bound met, before / after |
|---|---|---|---|---|---|
| The Road | 0.889 / 0.990 | 0.890 / 0.983 | 0.918 / 1.027 | 0.890 / 0.986 | 0 / 0 of 9 |
| The Road, back | 0.824 / 0.861 | 0.851 / 0.901 | 0.851 / 0.901 | 0.851 / 0.901 | 1 / 1 of 15 |
| Irithyll | 1.248 / 1.324 | 1.234 / 1.348 | 1.266 / 1.375 | 1.260 / 1.368 | 0 / 0 of 9 |
| Irithyll, back | 1.069 / 1.151 | 1.050 / 1.164 | 1.078 / 1.199 | 1.069 / 1.189 | 0 / 1 of 9 |
| Firelink | 1.140 / 1.054 | 1.162 / 0.999 | 1.166 / 1.007 | 1.164 / 1.014 | 0 / 4 of 5 |
| The Cathedral | 1.124 / 1.185 | 1.195 / 1.290 | 1.186 / 1.264 | 1.228 / 1.344 | 0 / 1 of 12 |
| Farron | 1.005 / 1.088 | 0.911 / 1.011 | 0.997 / 1.127 | 0.914 / 1.007 | 0 / 0 of 9 |

The Road's back view is the same in the three native arms (57.1, its place identical): it does not exercise the fog.

`i144-c34-fx` (`run-c34-split.ps1 -Variants '0:1500'`, 16:57 to 17:02, `c34/runs-c34.log`, Eta's save restored): 34010010's four held moments
against `i144-c34-fin` (`build-a1p`, main's render: its two later commits change a literal and a row), the game's rectangle (5 to 1275, 40 to 740), Rec. 709 luma of each hold's first shot (not the
ffmpeg YAVG of the tables above, so `-fin` reads 37.4 / 54.2 / 57.6 / 34.9 here): 37.3 / 53.8 / 58.4 / 35.0. `Run-I144Fog -Part bridgem2
-Prefix i144-brm4` (17:02 to 17:14, `runs-bridgem2.log`; the chain stood in the three arms), against `i144-brm3` (`build-a1l`, before
step 3's review fixes and 12.2's merge: not main's build; D-0320's arm, which fog_place does not touch, moved by up to 3.1 between the
two series, 133.9 / 179.2 / 169.3 / 146.7 to 130.8 / 176.8 / 167.5 / 148.4 at steps 8 to 11): the frame's luma under the title bar,
steps 8 to 14 (`Make-I144BridgeMediumSheet.py`; `medium/sheet-bridge-fix.png`, `medium/crop-bridge-fix.png`):

| Arm | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|---|---|---|---|---|---|---|---|
| Original (`i144-br4`) | 110.7 | 170.5 | 167.7 | 149.2 | 126.5 | 119.8 | 108.9 |
| Default before (`i144-brm3-…-d36`) | 141.8 | 179.2 | 168.3 | 147.0 | 134.9 | 135.0 | 138.8 |
| Default after (`-d36`) | 139.6 | 178.1 | 167.3 | 146.9 | 133.4 | 136.5 | 139.7 |
| M2 alone after (`-m2only`) | 139.0 | 178.4 | 167.7 | 146.5 | 133.6 | 138.1 | 140.6 |
| D-0320 (`-sky`) | 130.8 | 176.8 | 167.5 | 148.4 | 132.2 | 129.5 | 131.9 |

- OBSERVED: Farron (the frame 41.6 to 36.1, the upper half 43.5 to 34.7, its blue over red D-0320's) and the Road's sky gap (the upper half
  53.0 to 42.5, D-0320's 43.6; its hue D-0320's) move to D-0320's. Irithyll's distance hardly moves (92.0 to 91.5, its lower half 79.0 to
  78.9, D-0320's 75.3, the original's 70.9); 34010010 within 0.8 of main's; the bridge within 2.2 (its milky bottom, steps 13 and 14,
  unchanged, not resolved below about 3: the series' builds differ). The Cathedral turns bluer (its upper half's blue over red 1.264 to 1.344, D-0320's 1.290, the original's 1.185) and the
  albedo bound now binds in 4 of Firelink's 5 sets (0 before), one of the Cathedral's and of Irithyll's back view.
- READ (the `native_rt_fog_reference` rows, the final review's reading): the place changes everywhere, not only at Farron: Irithyll's A
  (0.072, 0.077, 0.087) to (0.041, 0.060, 0.071), S 0.325 to 0.357; the bridge's (0.091, 0.092, 0.121) to (0.079, 0.079, 0.105), S 0.193 to
  0.211 (`brm3` on `build-a1l`: the fix and the build mixed); 34010010's nave (0.071, 0.020, 0.011) to (0.020, 0.010, 0.007), S about 0. Where the sun's part Col0 S dominates J_ref (Irithyll,
  the bridge) the sunlit records' rho moves by about 7 % at most (Irithyll's records without Col0 from (1.06, 1.47, 1.55) to (1.88, 1.87,
  1.90) and from (0, 9.33, 8.61) to (0, 11.87, 10.52)); 34010010's picture holds because the bound 16 clamps rho in 4 to 5 of its 9 sets in both builds (rho up to 32 before the clamp).
  At Firelink rho before the clamp goes from (2.5, 4.7, 4.9) to (7.7 to 9.8, 15.3 to 18.5, 21.5 to 23.1), the Cathedral's record 2 from
  (6.7, 10.0, 13.6) to (12.1, 26.2, 51.4): their weighted place is warm (the Cathedral's A (0.026, 0.018, 0.014)).
- INTERPRETATION (the pilot's): the weighted place removes the estimator's error that the area mean made where an interior or a dark
  foreground filled the view (Farron, the Road). What is left is M2's per-channel division: rho = FogCol / J_ref per channel, so when the
  light where the fog is seen has a hue (a warm place), the albedo takes the opposite one and the fog lit by another light turns that way
  (the Cathedral's blue, Farron's cyan of before reversed). Irithyll's haze and the bridge's milky bottom are not the estimator's: their
  place moves and their picture hardly does. Farron's doorway, grey now, stays lighter than the original (83 against 54): the interior's
  samples still weigh a little (not measured). The next question, for Thomas's eye: whether the reference sets the level only (rho the
  record's hue over the place's luminance), the fog then tinted by the light it receives; a test arm before any change (D-0335's look).

### Reviews at the merge (12.1 Farron's doorway)

The head's build `build-a2c` (`fd4625b02`, 186 test lines PASS, none FAIL) is byte for byte `build-a2b`'s module, the runs' build; after the final review's comment fixes `build-a2d` (`6351ed556`, 186 PASS) is again the same module. `main` (12.2's fourth thread, `5e4a8ba41`) merged in (`87c86847c`, STATE alone in conflict; no fog line of 12.2's): `build-a2e`, 186 PASS, none FAIL.
**Final review** (`main...fd4625b02`; fresh Opus, xhigh; no High; criteria 1 to 4 met, 5 not): **M1** « fixed » claimed beyond the
evidence (the hue fixed, the doorway's level not): reworded (ROADMAP, STATE, this RESULT). **M2** the interpretation's premise « the
weighted place equals the area mean » false by the journals' place rows: rewritten from them (« READ » above). **M3** unreported picture
and bound changes (the Cathedral bluer, the bound binding at Firelink 4 of 5): the blue over red and the bound counts recorded for the
seven views, the cause named (the per-channel reference), the Cathedral on Thomas's sheet, a level-only test arm next. **M4** the
weighted place in motion unmeasured: an open point (« Uncertainty »), a pan film with the level-only arm. **L1** stale shader comments
(« averages », the « Read by » list without fog_place): fixed, comments only. **L2** fog_place re-derives FogEval's cell, **L3** it
loads every sample's record: left (the same expressions token for token; 576 samples a frame). **L4** the unit test's sum is an identity
of any weighted mean: so worded in the test since `5a4bcc5ef`, left. **L5** the chair's validated witness (`I-0113 gap 2`) not rerun:
its block untouched, the gate passes; Firelink's frame within 0.8 and its lower half 55.8 to 55.9, the chair's own view not run (left,
for the next slot). **L6** the Road's back view does not exercise the fog: said above. **L7** the Farron table's `fd1-m2` place: filled.
**L8** record slips: the d35d error message and the sheet script's header fixed; « Farron's numbers » in `7376aea37`'s message stays (the
test's lights are illustrative, its comment says so).
**Integrity review** (`main...6351ed556`; no High; the figures recomputed from the journals, pictures and logs reproduce): **M1** the
bridge's before and after cross builds (`brm3` on `build-a1l`), D-0320's arm itself moved by up to 3.1: said in the table's text and the
READ bullet, the bridge's change not resolved below about 3. **L1** the unit test checks the CPU copy of the weights: said. **L2** the
Irithyll rho changes understated: completed. **L3** `i144-c34-fin`'s build named. **L4** Run-I140Spells' `pillars` family (Divine Pillars
of Light, g3720000 three times from the talisman, natively then in the original, `attune-pillars.txt`; `bd79902d5`) for the emissive
sources' paired run (I-0145), not run yet. **L5** `place_missed` is the reference row's: worded.

## 12.1: the level-only arm and the place in motion (2026-12-04, lane A, branch `claude/a-i144-level` from `main` `6a92a967c`)

The question Farron's doorway left (« Reviews at the merge » above, M3 and M4): the Cathedral bluer and the bound 16 binding at Firelink
were put on M2's per-channel division (rho = FogCol / J_ref per channel: a warm place gives the fog the opposite hue under another light),
and the weighted place had not been seen in motion.

- The arm (`cccf2fe6f`, `d36265586`, `e5f006d70`; a bounded run's test tool; without the bit its branch is dead, but fog_apply and fog_veil carry it: those two programmes are not main's bytes): `rt-fog-place-level.flag`
  sets `kRtFogPlaceLevel` 0x80000 (`RT_FOG_PLACE_LEVEL`, compared by the build) with the place's reference alone; FogEval (fog_apply's and the
  veil tools') then takes each term's reference as the Rec. 709 luminance of the per-channel one, in every channel: rho keeps the record's hue,
  the fog takes the hue of the light it receives. The albedo sampling (`rho_of`) follows it; the startup row carries `place_level`; refused
  with a row without the place. Unit test (rt_fog.h's mirror `RtFogPlaceReferenceLevel`): the Cathedral's weighted place, an illustrative
  record, channel by channel. `Run-I144Fog -Part level` (d35's seven views, `d36` and `lvl` on one build), `-Part pansteps`.
- Step review (`6a92a967c..cccf2fe6f`; fresh Opus, high): **H1** the runner's place check looked for `"place":true}` and the row now goes on
  with `,"place_level":`: every native run would have stopped the chain: fixed (`"place":x` then `[,}]`). **M1** nothing proved the arm
  taken per run: `place_level` checked per arm. **M2** Run-StartupTrace did not remove a stale flag: added to its list. **L1** to **L3** (a
  floor test that cannot fail, a define splitting a comment, the veil tools unnamed): fixed. The first build (`build-a3a`) failed on a
  hidden local in the test (C4456), fixed in `d36265586` (`cccf2fe6f` alone does not build). Second step review (`d36265586`): no High; **M1** the parts did not check
  the build has the arm before launching: added; **L1** the build named; **L2** the dose's and the level's defines moved after the
  place's block; **L3** the arm with the place off now stops the chain; **L4** the test's colours compared channel by channel: fixed
  (`f366b2798`, `e5f006d70`).

**The seven views (OBSERVED, one run an arm, `build-a3b`, the ASUS, 1920x1080, offline, every save restored by hash).**
`Run-I144Fog -Part level -Prefix i144-lv1` (18:30 to 19:08, `tranche-6/runs-level.log`; every run's last state row `albedo_reference`
place): luma whole / upper half and blue over red whole / upper half, the three holds' mean (`Make-I144LevelSheets.py`;
`tranche-6/level/sheet-level-*.jpg`, `level-luma.json`, `crop-level-cathedral.jpg`):

| View | Original | D-0320 (`i144-d35`) | Default (`d36`) | Level-only (`lvl`) | Bound met d36 / lvl |
|---|---|---|---|---|---|
| The Road | 59.5 / 47.7; 0.875 / 0.981 | 48.4 / 44.0; 0.887 / 0.977 | 47.9 / 42.8; 0.886 / 0.980 | 47.7 / 42.7; 0.841 / 0.870 | 0 / 0 of 9 |
| The Road, back | 77.5 / 81.3; 0.808 / 0.834 | 57.9 / 63.1; 0.847 / 0.895 | 57.9 / 63.1; 0.847 / 0.895 | 57.9 / 63.1; 0.847 / 0.895 | 1 / 0 |
| Irithyll | 83.3 / 95.6; 1.271 / 1.381 | 88.8 / 102.3; 1.237 / 1.355 | 93.4 / 108.1; 1.262 / 1.377 | 93.8 / 109.1; 1.309 / 1.429 | 0 / 1 |
| Irithyll, back | 63.2 / 62.8; 1.075 / 1.183 | 68.8 / 70.2; 1.050 / 1.165 | (another view, not compared) | 70.5 / 72.9; 1.090 / 1.221 | (another view) / 1 |
| Firelink | 45.8 / 33.1; 1.160 / 1.078 | 44.0 / 31.3; 1.165 / 1.004 | 44.9 / 33.4; 1.174 / 1.025 | 45.0 / 33.5; 1.163 / 1.008 | 4 / 4 of 5 |
| The Cathedral | 34.7 / 31.3; 1.147 / 1.267 | 27.7 / 23.7; 1.201 / 1.315 | 30.2 / 28.4; 1.233 / 1.370 | 30.1 / 28.3; 1.181 / 1.255 | 1 / 1 of 12 |
| Farron | 32.7 / 29.5; 1.002 / 1.116 | 33.9 / 30.9; 0.906 / 1.000 | 36.1 / 34.7; 0.909 / 0.997 | 36.4 / 35.2; 0.960 / 1.092 | 0 / 0 |

- Measured on the game's client (the window's 31-row title bar, white in the original and dark natively, and its 8-column frame left out:
  the integrity review's H1; the first table, on the whole capture, had the original 4 to 12 too bright and its blue over red too low). The
  default arm on this build repeats `i144-d2` (`build-a2b`) within run noise at the six views where the camera matched (not a programme
  comparison). Irithyll's back view `i144-lv1-irithyll-d36-back` turned elsewhere: not compared.
- OBSERVED: the arm changes the hue, not the level (luma within 1.0 where both ran the same view). The Cathedral's upper half 1.370 to
  1.255 (the original 1.267): its haze at the top of the stairs turns warm like the original's (`crop-level-cathedral.jpg`). Farron's upper
  half 0.997 to 1.092 (the original 1.116), but in the pan its doorway turns blue where the original and the default are grey (below, seen,
  not measured). The Road warmer (0.980 to 0.870, the original 0.981), Irithyll bluer (1.377 to 1.429, the original 1.381): there the arm
  moves away from the original. Levels: the native over the original at Farron (+3.4) and Irithyll (+10), level at Firelink, under at the
  Cathedral (-4.5) and the Road (-12). Firelink's bound binds in 4 of 5 sets under both arms.
- INTERPRETATION (the pilot's): the per-channel division is the Cathedral's blue, as named; the level-only reference brings the Cathedral's
  and Farron's upper halves to the original's hue and puts the place's own light hue in every fog (warmer at the Road, bluer at Irithyll
  and through Farron's doorway). Neither arm is closer to the original everywhere: a look for Thomas's eye (D-0334), not a defect fixed.
  Firelink's bound is not the division's (it binds under both): its records are bright against a dim place, left as it was. The earlier
  sections' original figures from whole captures (« 12.1: Farron's doorway », its 1.185) carry the same bias, not recomputed here.

**The place in motion (OBSERVED, Farron's final review's M4).** `-Part pan -Prefix i144-pn1` filmed two 5 s holds of the camera key L:
the camera did not turn (`key-1.png` and `key-2.png` alike, mean difference 0.7 to 1.2 grey levels in the first two runs); the chain was
stopped between runs after two (19:13). `-Part pansteps -Prefix i144-ps1` (19:15 to 19:34, `runs-pansteps.log`): a pan by the mouse in
16 steps of 250 units, two shots 1 s and 2 s after each step (fog_place's smoothing is 1 s), the original, `d36` and `lvl` at Farron and
the Cathedral (`Make-I144PanSheets.py`; `level/sheet-pan-*.jpg`, `pan-luma.json`, `crop-level-farron-door.jpg`). Mean (largest) |luma(2 s) - luma(1 s)| over the 16 steps, on the game's client (the
window's 31-row title bar, white in the original and dark natively, and its 8-column frame left out; the second step review's H1): Farron
original 1.27 (2.17; its flames), `d36` 0.38 (1.39), `lvl` 0.45 (1.36); the Cathedral original 0.26 (0.87), `d36` 0.31 (0.69), `lvl` 0.31
(0.65). A turn is about six steps (1500 units), the views repeat. The step-to-step levels follow the original's shape in both arms:
Farron's brightest views (steps 5 and 11) 1.5 to 3.8 above it, the Cathedral's 2 to 9 under it. The run label `i144-ps1` was already the Peak sun series' of 2026-12-01 (« Evidence »):
these runs are `i144-ps1-farron-*` and `i144-ps1-cathedral-*`. `crop-level-cathedral.jpg` and `crop-level-farron-door.jpg` were cut by hand
from `hold-2.png` and `sweep-6-2.png` (no script); the doorway's blue is seen, not measured.
- OBSERVED: no settling between 1 s and 2 s after a turn larger than the original's own motion: the weighted place does not pump at
  these two places. Not seen: the first second after a turn (a fade there would not show in these shots), walking, cuts.

**Divine Pillars of Light paired at Firelink (OBSERVED; Thomas's « Lance le run » 2026-12-04 23:00 and his allow rule 23:01).** `Run-I140Spells -Prefix
i144-pl1 -BuildFolder build-a3c -Families pillars` (23:32 to 23:38, `tranche-6/runs-pillars.log`; the ASUS, the game's 1280x720 window,
offline, both saves restored by hash, no fault; every cast its own spell): the spell three times from the talisman at Firelink Shrine,
natively then in the original, both filmed. `Make-I144PillarsSheet.py` reads the films 2.5 to 6.5 s after each press, 10 frames a second
(the pillars stand there, past the runner's last shot): `tranche-6/pillars/sheet-pillars.jpg`, `pillars-luma.json`.

| Cast | Frame mean native / original | Pixels over 200 | 90 to 200 | The character's back, median (max) |
|---|---|---|---|---|
| 1 | 90.6 / 81.6 | 9.0 / 7.7 % | 28.7 / 23.8 % | 77 (136) / 70 (238) |
| 2 | 91.7 / 86.7 | 9.7 / 8.5 % | 28.0 / 27.1 % | 65 (249) / 76 (119) |
| 3 | 87.2 / 84.4 | 8.5 / 7.4 % | 25.8 / 27.5 % | 95 (220) / 79 (236) |

- OBSERVED: the pillars fall at random places in both modes, so no moment pairs by the pillars; across the casts the native's frame is 3 to 9
  above the original's, and the character's back brightens in both as the pillars stand (its median within the casts' spread). On the sheet
  the ground at the pillars' feet and the character's side toward them are lit in both; the native's veil around a near pillar is wider
  (cast 2 at 3.2 s, a pillar by the camera).
- INTERPRETATION (the pilot's): at Firelink (its bonfire and candles light the character before the cast) the « dark silhouette » of
  Thomas's unpaired clips does not show. The back's box counts the pillars' drawn veil over the character too, so it cannot tell light
  received from veil; the spell has no authored light (above), so what lights the character in the original is not read. Open (the final
  review's M2): the Untended Graves paired, a measure without the veil (the ground away from the pillars, the character's far side), and
  Thomas's eye on `sheet-pillars.jpg`. Open too (its M3): the native's frame 3 to 9 over and its wider veil (cast 2 at 3.2 s near white),
  unowned; the bloom's wider spread (I-0138 tranche 10) is itself INTERPRETED there, no capture splits it.

**Step 2's plan (2026-12-04 20:20; its first measure below).** Step 2 (ROADMAP 12.1, the cutscenes' lighting I-0141 left) starts from a measure on today's
default, since D-0328, D-0335 and D-0336 changed the light the earlier pairs saw: `Run-I139Cutscenes -Holds` (D-0299's paired scene
frames), natively and in the original, on 32000020 (darker by 14 to 38 at five of seven holds, `i138-t8g2`), 32000010 in the clear
state, 34010010 and 41000060 (I-0138 tranche 10's holds `6000 p5 ... p95`), then the Road of Sacrifices' bonfire stay (`i141-t16a-z16`)
and 41000000; m32's 8 models need I-0141 « Next » 4's longer stay. Each gap still beyond the runs' spread is then split by the
hits' bits (Run-I144Default's variants) before any change; cutscenes stay faithful to the original's picture (D-0334).

**Step 2's first measure, today's default against the original (OBSERVED; Thomas's « Lance le run » 2026-12-05 00:19 and his rule for every
investigation runner, 00:20).** `Run-I139Cutscenes -Prefix i144-ct1 -BuildFolder build-a3d -Holds "6000 p5 ... p95"` (D-0299's paired scene
frames; `build-a3d` = `1bc40a120`'s module, main `5c6976cb9` merged in, 186 PASS), one row a call, 00:40 to 01:20
(`tranche-6/cutscenes/runs-ct1.log`): Eta's save, the ASUS in a 1920x1080 window, `test-no-ai,hold-world-freeze,hold-sky-time`, offline,
every save restored by hash, 10 holds of 10 in each of the 8 runs, drift 0, no fault. `Make-I138HoldPairs.ps1`: 40 pairs of 40
(`tranche-6/cutscenes/c<id>.tsv`, `c<id>-hold-<k>.png`, the native above). Mean luma native / original (one run a mode):

| Scene | Holds 0 to 9 (cut in brackets) |
|---|---|
| 32000020 | 88.3/106.7 (0), 95.5/101.5 (0), 99.5/102.2 (0), 154.4/143.8 (0), 106.1/140.4 (1), 103.7/111.6 (2), 254.1/254.1 (3), 112.6/90.5 (3), 93.5/78.1 (4), 95.0/81.3 (4) |
| 32000010 | 106.1/107.2 (0), 98.8/94.8 (0), 98.7/97.6 (0), 138.6/121.9 (1), 67.6/62.0 (2), 160.4/156.0 (3), 168.9/154.8 (4), 200.3/155.2 (4), 124.1/129.0 (5), 169.4/148.5 (5) |
| 34010010 | 36.8/41.6, 42.0/46.2, 54.8/53.6, 53.9/52.5, 42.6/46.6, 45.7/39.6, 58.3/67.3, 32.4/38.4, 46.5/54.5, 35.6/40.3 (cuts 0 to 4) |
| 41000060 | 67.6/71.2 (0), 52.5/50.9 (0), 79.0/76.9 (0), 136.3/137.4 (1), 79.9/81.4 (1), 29.5/29.0 (1), 125.2/122.2 (2), 225.3/207.8 (2), 221.5/206.6 (2), 187.9/179.4 (2) |

- OBSERVED: 34010010 is no longer lighter (I-0138 tranche 10: +3.5 to +17 on the 1280x720 client): within -9 to +6, mostly under the
  original (7 of 10 holds 4 to 9 under). 41000060's cut 0 is no longer darker (-3.6 to +2.1); its cut 2's late holds +8.5 to +17.5 (the bloom's ramp there, I-0138).
  32000020: holds 1 and 2 nearly level (they were 14 and 17 under, `i138-t8g2`), hold 0 18 under and cut 1 34 under (the original's
  bright grey storm haze, the native's bluer and darker), holds 7 to 9 (cuts 3 and 4) 13.7 to 22.1 over, hold 6 clipped at 254 in both: on hold 7 the original lays a grey haze over the
  sunlit stones that the native lacks. 32000010: cut 0 level, cut 1 +16.7, cut 5's frame 140.2 +20.9, its frame 0.6 -4.9 (as I-0141 tranche 35: +15.5 and
  +16.6), cut 4 +14.1 and +45.2: on hold 7 the native is washed pale, the character and the temple bright under a white veil where the
  original is crisp.
- Not known: whether both modes ran in the same weather state (I-0141: storm against clear changes cut 5 by 18; the state is neither read
  nor set), one run a mode (I-0141's spread at 32000010: about 2 to 8). INTERPRETATION (the pilot's): the scenes' gaps are now m32's,
  the veil the native adds at 32000010's cut 4 and lacks at 32000020's cuts 1 to 4; the next step splits them at those holds (the
  traced fog off, the sun at the hits off, the exposure) before any change.

**Reviews at the merge of the level-only arm, the pillars and step 2's measure** (2026-12-05, `main...96257cc57`, main `5c6976cb9`).
Final review (fresh Opus, xhigh): no High. **M1** a stale `rt-fog-place-level.flag` in a play folder left no row (the bounded fog flags'
refusal list in `20_startup_phases.inc`): added; `build-a3e` compiled but two collect-profile timing checks failed under the other lane's game run (no module published), a passing build follows. **M2** the pillars closed at Firelink on a measure that counts their
veil: reopened (the Untended Graves, a measure without the veil, Thomas's sheet). **M3** the pillars' native excess put on the bloom by
inference: recorded open. **L1** fog_apply and fog_veil not main's bytes: said. **L2** the C4456 fix's commit: corrected. **L3** the runner's
`pan` (turns nothing) and `pansteps` header and comments: corrected. **L4** the pan sheet's 32-row crop: its premise was wrong (the shots are the window, its title bar
white in the original): the crop is now the client (31 rows, 8 columns; the fix's step review H1, which caught a first fix that measured the bar), the numbers barely moved; the hand-cut crops named. **L5** `i144-ps1` reused: named. **L6** step 2's
wording (34010010 mostly under; holds 7 to 9; STATE « m32's veils first »): corrected. **L7** the GPU fog test runs neither the place nor
the bit (the shader branch checked by reading only): left, recorded here. **L8** the stale « Uncertainty » and « a paired run first », the
Artifacts list, the sheets on STATE's list for Thomas: corrected.
Integrity review (fresh Opus): **H1** the seven-view table's original column measured with the window's white title bar: recomputed on the
client (the Cathedral's original upper blue over red 1.267, not 1.185; the level arm now matches it and Farron's), the conclusions
corrected. **M1** `build-a3e` failed: said. **M2** the pan figures of the first fix: superseded by the client crop. **L1** to **L6**
(the key frames' figure unstored, the Irithyll back bound, wording): Irithyll's back marked another view, cut 5's other hold below, the rest left.
`build-a3f` (head `5a3f405a7`'s native, cache-a3, no game running): EXIT 0, its unit tests passed. D-0337 (Thomas, 2026-12-05, every
native run borderless) applied to the start check (`scripts/Invoke-StartCheck.ps1`: `borderless.flag`, the full-screen mode at the
resolved screen's mode, the window placed on that screen before the swap chain by `display-screen.txt`); its step review: **M1** the
window could take another screen's size before the pilot moved it: placed at launch; **M2** given levels dropped the borderless keys:
merged, `ScreenMode=WINDOW` refused; **M3** a device name as `-Screen` threw: the resolved screen's mode; **L1** the checks moved before
the closer starts; **L2** the first borderless start check is D-0337's check of the keys, captures and close in that mode; **L3**
`borderless.flag` in Run-StartupTrace's stale-flag list. The fixes' review: **M1** LIVE-RUN-NOTES' older OLED line still windowed:
rewritten; **L1** the levels split on spaces too, as Run-StartupTrace does, any other `ScreenMode` refused; **L2** the placement file written
inside the `try`; **L3** a hard-killed check leaves `display-screen.txt` in the launcher's build folder: the next check refuses it, other
runners would be placed by it (left, recorded here). `Test-Project -MergeGate` passed. Merged `64f8b808c`; the launcher rebuilt (EXIT 0, its tests passed); the start check `start-64f8b808c` passed in
a borderless window (the window placed on the ASUS before the swap chain, the output 1920x1080, closed by its close box, restored); the
disk rotation 12.0 GB.
