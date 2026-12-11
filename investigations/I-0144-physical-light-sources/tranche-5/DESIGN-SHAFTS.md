<!-- The pilot's design (Opus 5.5, 2026-11-30), I-0144 tranche 5d: the traced shafts. Nothing built, nothing run when written.
     Statuses as DESIGN.md's: READ, OBSERVED, INFERRED, DECISION (the pilot's), THOMAS (his to settle on the sheets). -->

# I-0144 tranche 5d: the shafts the traced fog draws (design)

Thomas, 2026-11-30 11:29 (`cmsg_01WS3kM3ZoUH1zM6HanT1et68k8qb972X82XjBUAh17W7c`, « Oui on fait ça » on the recommendation « arrêter la
matière et passer aux faisceaux de lumière tracés (5d), qui donnent du volume là où la lumière traverse le brouillard »); the coordinator's
frame: physical shafts, no artifice. DESIGN §12's 5d (the screen shafts retired where the volume draws real ones) assumed the volume
draws them; it does not yet in the lit frame (5a's integrity review, M1: « the Road's shafts are seen in view 3, not in the lit frame »).
Everything below is behind bounded-run test flags; the default frame is unchanged until Thomas has judged the sheets.

## 0. Answers first

1. **Why the volume's shafts do not show** (READ for the law, INFERRED for the weights of each cause):
   - DS3's amount has a **medium-free region** round the camera (a vertical cylinder: DS3 measures `x` horizontally): `d = sat(a - a 2^(-(x - DistOffset) / Dist))` is 0 up to
     `DistOffset` (15 m at Firelink and the Road of Sacrifices, CENSUS §3.2). A shaft is read where lit and shadowed air alternate in
     front of a darker background, mostly within a few tens of metres: there the fog's weights (DESIGN §6) are zero or tiny.
   - Beyond it the medium is thin and smooth: its density right past `DistOffset` is `sigma0 = a ln 2 / Dist` a metre (Firelink
     0.0030, the Road 0.0081, the Cathedral 0.0057, Irithyll 0.0005; Elden Ring's `HeightFogDensity Scale` median 0.0023,
     ER-LIGHT-FOG-VALUES §4.1), falling with distance.
   - The phase `g = 0.2` (D-0320, ER's value) gives toward the sun 1.9 times the mean; the screen shafts the original draws are the
     look toward the sun. Elden Ring adds its typed `DirectColor` against `OppositeColor` on top (median alpha 1 against 0.5).
2. **The near medium** (DECISION, `rt-fog-near.flag`): the sphere is filled with the record's own starting density, so the medium is
   continuous at `DistOffset` and nothing new is typed: `T_near(s) = exp(-sigma0 min(s, DistOffset))`, `s` the distance along the
   ray, and the pixel's transmittance `(1 - d) T_near(s)`. Its albedo is the record's (DESIGN §5.3, bounded to 1, D-0320), its light the
   cells' (the traced sun with its shadows, the ambient, 5b's local lights when on). One rule, every record; the uniform law has no
   sphere and is left as it is.
3. **What it costs DS3's look**: the far amount rises by the sphere's share, `1 - exp(-a ln 2 DistOffset / Dist)`: Firelink +4.3 %
   of the view, the Road +11 %, the Cathedral about +8 % if its DistOffset is 15 m (not read), Irithyll under 0.1 % (its DistOffset 0.5 m). Inside the sphere the new fog is
   the shafts' medium. **Not every record is small** (the series' `native_fog_set` rows, the final review's M2): Snowfield
   (a 0.864, Dist 25.1, DistOffset 5.6) 12.6 % at x1, 41.6 % at x4; the High Wall's base record (0.35, 120, 20) 4.0 %; its records 300
   (0.572, 1033, **1500 m**) 43.8 % and 310 (0.769, 500, 220 m) 20.9 % at x1 (90 % and 61 % at x4), in air the authors kept clear; the
   pixels under those two were not measured. So the near medium is no default candidate as written: a bound on its radius (or
   on the records it fills) would be a new rule to design and measure first (D-0321).
4. **The levers for the sheets** (bounded-run test tools, the default unchanged): `rt-fog-near-2.flag` and `rt-fog-near-4.flag` (sigma0 x 2,
   x 4: Thomas asked for x2 too, 12:46; brackets that show what a denser air would give, with a density step at DistOffset by design); `rt-fog-g6.flag` (g = 0.6, a haze's forward lobe: toward the sun 10
   times the mean, away 0.15; it moves the whole fog's colour, not only the near medium's); the screen shafts off with the existing
   `no-yebis-shafts.flag` (the drawing only: the sun's place, D-0316, reads the LightShaft block's own Enable and angles, READ in
   `10_options_and_passes.inc`, not the pass's gate).
5. **Not in it**: the forward rows (hair, glass), the water, the effects and the sky domes keep DS3's own fog, which has no near
   medium: they show none of it (a named seam, 5c's). No new pass, no new texture, no cost beyond a few instructions.

## 1. The law

For a pixel at distance `s` along its ray and horizontal distance `x`, record row 2 `E = (a, DistOffset, 1 / Dist, f7)`:

```
sigma0  = n a ln2 E.z                      n = 1, 2, 4 (rt-fog-near, -near-2, -near-4; the higher wins), 0 otherwise; a = max(E.x, 0)
T_near  = exp(-sigma0 min(s, max(E.y, 0)))
1 - d   = (1 - d_DS3(x)) T_near             then the density factor k as today: 1 - d' = (1 - d)^k
```

- A sphere, not DS3's horizontal metric: a cylinder of radius DistOffset would hold an unbounded path looking up (the sky at the far
  plane would turn opaque). Looking up, the sphere ends at DistOffset and DS3's horizontal law starts later: a gap without medium on
  steep rays (INFERRED small: little air is seen there against a dark background).
- Continuity: along a horizontal ray the local extinction is `sigma0` just inside and `a ln 2 / Dist x P / (1 - a + a P)` with
  `P = 1` just outside: the same value at n = 1, `a` unclamped (the CPU test checks it, a = 1.5 too); x2 and x4 step by design.
- The column's weights (DESIGN §6): the differences of the full transmittance `(sat(a t + 1 - a) T_near)^k` between the cells'
  faces, `s_j = z_j |wdir|`; the means stay means. Without the flag `FogTransmittance` keeps its present expression, byte for byte.
- With a matter lever (`rt-fog-noise`, `-ground`, `-matter`) or `rt-fog-identity` the near medium is refused (one journal row).
- The height term is unchanged.

## 2. Code (one worker, one build)

- `rt_fog.h`: `RtFogNearTransmittance(e, s, n)` and the near factor in `RtFogSolve`'s mirror; `kRtFogNear1`, `kRtFogNear2`, `kRtFogNear4`,
  `kRtFogG6 = 0.6`.
- `rt_reflect.hlsl`: `fog_medium.w = n` (free today); `FogTransmittance` and `fog_apply`'s `d` take `T_near` when `n > 0` and the
  uniform law is off; the comments of the constants block name the row.
- `20_startup_phases.inc`: the three flags (bounded, the stale list of `WitnessToolsAllowed`), `n` the highest asked, refused with a
  row under `no-rt-fog`, the uniform law, `rt-fog-identity` or a matter lever; `rt-fog-g6` sets `fog_slices.w` 0.6, refused with `rt-fog-g0`; the startup
  row's `"near"` and `g`.
- `rt_scene_test.cpp`: `n = 0` gives the present solve and amount exactly; Firelink `E = (0.256, 15, 1/60)`: `sigma0 = 0.0029574`,
  `T_near(15) = 0.95661`, `d(30) = 1 - 0.956608 x 0.959269 = 0.082355`; continuity at DistOffset within 1e-4 relative; a constant
  light's means equal it within 1e-5 with the near medium; an upward ray past DistOffset holds `T_near(DistOffset)`.
- `Run-StartupTrace.ps1`: the pattern and the stale list. `Run-I144Fog.ps1`: the part `shafts` (below) and its startup-row check.

## 3. The witnesses (the part `shafts`)

Where DS3 draws its screen shafts (LightShaft Enable 1: m30_00, m32_00, m35_00, m37_00, m39_00, m40_00, m41_00, m45_00, m47_00,
m50_00, m51_00, m53_00, CENSUS-WORLD) and the sun can be in view: **Snowfield** (m45_00, the sun nearly in front of the warp's view),
**the High Wall** (m30_00), **Firelink** (m40_00). Each place, the front view, a 40 s hold: `orig`; `fog` (the default, the screen
shafts on); `noshafts` (`no-yebis-shafts`); `near`, `near2` and `near4` (with `no-yebis-shafts`); `near4g6` (and `rt-fog-g6`); `sunangle`
(`no-rt-sun-shaft` alone: the lighting's authored sun direction, for the sun's task after 5d); at Snowfield also `near4-v1` (view 1, the
in-scattering alone). Sheets: the original, the default, the screen shafts off, the near medium; a
full-resolution crop where the shafts are; the frame and region means by script before any claim (the project's rule).

## 4. What follows the sheets (THOMAS)

Settled by Thomas before the sheets (2026-11-30): the traced shafts on by default and the Graphics « Light shafts » row removed
(12:45, « Ok, on les active par défaut et on enlève l'option des menus »); the screen shafts (YEBIS) and the FXR 10003 sprite shafts
removed where the traced ones show (12:47, « soit on les trace soit on retire si doublon »), the rest of the effects redone in 13c.
Left to his eye on the sheets: the density (x1, x2, x4) and g.
