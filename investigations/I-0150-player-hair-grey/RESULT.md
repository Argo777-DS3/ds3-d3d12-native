# Investigation result

## Conclusion

**Partial, at the RT level under the native TAA only (MEASURED on run 1 and run 2's stills); the PT level, DLAA and DLSS with Ray
Reconstruction (Thomas's own mode) not tested.** Two contributions, each measured inside the hair (box x 938-968, y 455-472, the
mean of hold-1, hold-2 and sweep-1-1; the captures are JPEG at about q90 saved as .png):
- **The colour: the traced probe.** The default's hair is darker and bluer than the original's (Y 44.4 and 44.5, blue minus red
  +8.6 and +7.7, against the original's 49.4 and 49.8, +4.2 and +4.9); with `no-rt-probes` it is the original's (Y 49.8, +5.7),
  the rocks around unchanged (the final review's control regions). The hair's record at the Road: DS3's band 0 (0.083, 0.092,
  0.117), the traced (0.021, 0.009, 0.006), four to twenty times weaker, and the sun's mask 0.998 cut to 0.051. H1 holds.
- **The strands: the TAA.** Inside the hair the horizontal luma step (the strands' detail) is 4.3 to 4.8 in the original, 2.9 to
  3.5 with `no-taa`, 1.2 to 1.5 under the TAA and 1.1 to 1.6 without its jitter (the final review's measure; this file's first box,
  which held the hair's outline, overstated `no-taa`). The TAA explains about half of the loss; the rest is open (H3, the hair
  specular and rim, untested). The TAA also softens static rocks by 35 to 40 % (control regions), so its share on the hair is not
  shown to be the hair's own.
- The mechanism inside the TAA (its 3x3 Gaussian, the reactive weighting) is INFERRED, not isolated (`no-taa-reactive` not run;
  the hair's alpha-tested 0x1F rows are drawn before the reactive base, STUDY-REACTIVE-MASK, so the weighting may not reach them).

No code changed (Thomas, 2026-12-09 05:17: finish, merge, stop for the week).

## Evidence

- **What « grey » is (OBSERVED; lane A's means without their boxes, not reproducible, kept as a first look).** At the Road with the same save (Eta's `eta-i139-z16-road-of-sacrifices`), the
  hair's mean colour is about the same natively and in the original: lane A's sweeps `i144-r1-road-105o-turn` (original) and
  `i144-r6-road-111d-turn` (native default), boxes on the hair, sRGB means 38 / 46 / 41 (original) against 38 / 39 / 37 (native)
  at shots 1, 9 and 11. The difference is the structure (`hair-detail.png`, 4x crops of shots 1 and 12): the original's hair
  shows dark strands with lighter lines between them and hard, aliased strand ends; the native's is a smooth slate-blue mass
  without strands, its ends blurred. With the skin much darker natively (no fill lights, D-0313), the hair reads light grey against
  it. Lane B's switch sheet (`evidence/I-0149/artifacts/switch/sheet-switch-road-pt.png`, the PT level with the integrator under DLAA, not the TAA) is the
  same picture as its run's dumps (`i149-t7zsw1r1-pt-road-gi/world-3010*.rgba`, equal means): the hair there (box x 930-990, y 440-500, 29, 30, 34 sRGB; the box holds some background) is not brighter than in the
  RT arm; the skin is darker still.
- **Run 1 (MEASURED; its first reading « probe not the cause » was wrong, corrected by the final review's H-1).** `i150-a1-*` (04:47 to 04:59, the ASUS, offline, restored by hash
  each run; build `evidence/I-0149/artifacts/build-sw-c754c72c4`, main's native): original, RT, RT with `no-rt-probes`, PT
  (Run-I149T7's pt arm), PT with `no-rt-probes`. The « PT » arms did not run the integrator (`native_rt_path_state` frames 0,
  `left_no_rr` 2193: the PT level needs `dlss-dlaa`, which Run-R7aGi adds and this runner did not; fixed since): they are RT
  frames. The numbers are in the Conclusion.
- **t33 (READ, I-0113 RESULT 377, tranche 31, another save).** The original's world draws of the hair bind a 1x1 white texture at
  t33 (`g_SSAOTexture`) in the 662 of 824 rows read (162 not read), as the native: H2 refuted as far as that run reads.
- **The TAA is the cause (MEASURED, run 2).** `i150-a2-*` (05:26 to 05:36, the same protocol and build): original, RT, RT with
  `no-taa`, RT with `taa-no-jitter` (`evidence/I-0150/a2-hair.png`, 2x crops of hold-1 (top row) and sweep-1-1 (bottom row),
  columns original, default, `no-taa`, `taa-no-jitter`). The numbers inside the hair are in the Conclusion.

## Uncertainty / unresolved questions

- Andre's hair (white natively grey, I-0140): not rerun here; the same softening would grey a white strand texture too
  (INFERRED, not seen).
- The original's anti-aliasing in these runs: Antialiasing ON in the run's GraphicsConfig backup, DS3's own spatial filter (the
  final review's L-2).
- Not tested: DLSS with RR (Thomas's mode) and DLAA (lane B's switch sheets ran DLAA, `native_dlss_option` active), where the TAA
  does not run: whether they lose the strands too is the first question; the PT integrator; H3 (specular, rim, IBL); H4 (the
  colour, refuted only in the portraits by I-0066).

## Suggested next step

E's (workstream 5): run 3 with the fixed runner: the original, the default under DLSS Performance with RR and under DLAA, the PT
level (`dlss-dlaa`, its integrator's frames checked), each with and without `no-rt-probes`, and `no-taa-reactive`. Then the two
fixes behind test flags, their sheet for Thomas's eye before any default: the probe's share on the hair (its ambient and its sun
mask against DS3's: why the traced rows are so weak at the head) and the strands' share under the AA Thomas plays with.

## Reviews

Final review (fresh Opus, xhigh) on `main...5a28e6e7b`: H-1 (« H1 refuted » contradicted by run 1 inside the hair), H-2 (the PT arms
without the integrator), H-3 (the cause given cannot make lane B's DLAA picture, nor Thomas's DLSS+RR one), H-4 (no-taa overclaimed)
and M-1 to M-4: answered by this rewrite (the conclusion partial, the numbers inside the hair, the untested modes listed) and the
runner's fix (`dlss-dlaa` in the PT arms; native, path and exit checks; `-Extra` cannot redefine an arm); L-1 (the sheet script's
mask) fixed in its header; L-6 the README row added. Integrity review: no high finding; L1 to L4 answered the same way.

## Artifacts produced or modified

- [Run-I150Hair.ps1](Run-I150Hair.ps1) (the runner), [Hair-Sheet.py](Hair-Sheet.py) (the crops' sheet).
- Runs (JPEG captures named .png) `evidence/I-0066/artifacts/i150-a1-*`, `i150-a2-*`; the log `evidence/I-0150/runs.log`; sheets in `evidence/I-0150/`.
