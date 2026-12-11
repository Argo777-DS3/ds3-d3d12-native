# I-0144 tranche 5 (the traced volumetric fog, tranche-5/DESIGN.md §13, step 5a.8; 5b.0: the fog the default, D-0320): one process a run, the ASUS (the native borderless at -Screen's mode since D-0337, the original in a window of that size, its frame taken off (Pilot-Game -Action unframe)),
# offline, no measure but the `measure` part, each run restored by hash; the AI frozen, the character where its save left it, the usual
# 40 s hold with a shot every 10 s (the back view with -LookSweep where the part says so). The same chain as Run-I144Step10.ps1 (its
# stop rule, D-0116; -Only to resume). The traced fog is on by default with the rays: `no-rt-fog` is the way back to DS3's composite fog, and the other fog
# flags (rt-fog-identity, -uniform, -albedo-free, -g0, -view-N, fog-no-contrast, 5b.1's rt-fog-local and rt-fog-fail-once, 5b.2's rt-fog-local-unshadowed) are bounded-run test tools (the marks of a run).
#   check (5b.0 M1, TAA; the identity through the colour path): Firelink and the Road of Sacrifices: nocontrast (no-rt-fog with fog-no-contrast: DS3's
#     composite with Contrast zero); ident (rt-fog-identity with rt-fog-albedo-free: the reference light for the means, the bound free: must equal nocontrast
#     within the region means' noise); fog (the default).
#   rr (5b.0 M2, DLSS Quality with Ray Reconstruction): Firelink: nocontrast-dlss, ident-dlss, fog-dlss, the same three under dlss-quality; each run must show
#     DLSS active in quality mode, Ray Reconstruction on and its frames counted (rr_frames > 0), no native_rr_latched_off.
#   witness (5b.0, the default against main): Firelink and the Road of Sacrifices: main (the build folder -MainBuild, no mark: main's own default frame), nofog
#     (no-rt-fog), fog (the default), the shots' witness pair for Thomas's eye.
#   sheets (DESIGN §13): Firelink, the Road of Sacrifices, the Cathedral of the Deep, Irithyll of the Boreal Valley and Farron Keep:
#     the original (Reference), nat (no-rt-fog: DS3's fog), the default fog, the fog with rt-fog-uniform; the back view too at the Road and Irithyll;
#     the fog with rt-fog-view-3 at the Cathedral and Irithyll's back view.
#   d35 (12.1 step 3, the final review's M2): the sheets' seven views, the default (d36) and D-0320's reference (sky: no-rt-fog-place, no-rt-fog-local).
#   d35d (12.1, Farron's doorway): d35's default arms alone (d36), D-0320's left as they ran.
#   level (12.1, the level-only arm): d35's seven views, the default (d36) and rt-fog-place-level (lvl), the same build.
#   pan (12.1, the place in motion): Farron, the Cathedral and Firelink, two 5 s holds of L filmed (keys.mp4): the original, d36 and lvl. The key L turns nothing (i144-pn1): use pansteps.
#   pansteps (12.1, the place in motion): Farron and the Cathedral, 16 mouse steps of 250 units (about six a turn), two shots each: the original, d36 and lvl.
#   farron (12.1, the d35 departure): Farron's view alone, the default (d36) and M2 without the local lights (m2: no-rt-fog-local), the same build.
#   knobs: 5a's free bound against the open sky (rt-fog-albedo-free with no-rt-fog-place: D-0335's default already takes the bound 16, with the place's reference), then the default
#     (M2) with rt-fog-g0, at Irithyll and the Road of Sacrifices (DESIGN §14's 6 and 7).
#   measure: rt-gpu-measure at Firelink and the Road of Sacrifices, no-rt-fog against the default (the PC entirely free).
#   local (5b.1, the local lights in the fog; 5b.2: shadowed): Firelink, Farron Keep and the Cathedral of the Deep: fog (the default without the local lights: no-rt-fog-local since D-0336), fogl (rt-fog-local, with its shadow ratio), fogl-u (rt-fog-local with rt-fog-local-unshadowed: 5b.1's term), fogl-v4 (rt-fog-local with rt-fog-view-4), fog-v4 (the ambient's mean
#     alone, no-rt-fog-local, the pair of fogl-v4), fogl-v7 (rt-fog-local with rt-fog-view-7: 5b.2's shadow ratio of each pixel's cell); at Firelink also fogl-dlss (rt-fog-local under dlss-quality).
#   states (5b.2's launch states): Firelink, four rounds of fog-v1 (no-rt-fog-local), fogl-v1 (rt-fog-local with rt-fog-view-1) and fogl, each with rt-view.
#   density (Thomas, 2026-11-30): Firelink, the Road of Sacrifices and Irithyll (their back views): the default, rt-fog-density-110, -150 and -200.
#   densityfar: the same four at the Road of Sacrifices and Irithyll, the front view (the distance; the back views face rocks at two metres).
#   noflame (the final review's M2, the launch states' control): Firelink, eight launches with no-rt-flame-source (the lights at DS3's own points) and four of the default, alternating.
#   flames (5b.2's launch states): Firelink, six launches of the default with rt-flame-witness.
#   dump (5b.2's launch states): Firelink, six rounds of fogl with rt-fog-dump and rt-view (the light volume's textures on the control view's picture frames).
#   snowcheck (I-0144 tranche 5m, before the series): Snowfield (the Painted World of Ariandel's first bonfire; Eta's kept save eta-r11c-ariandel-20261110-135202, which loads there with -Continue: no travel): one default run, to check the view.
#   matter (I-0144 tranche 5m, DESIGN-MATTER §5: the fog's matter, Thomas's reference place): Snowfield, the AI frozen, the ASUS (the native borderless since D-0337, the original in its window), a hold of 30 s with a shot every 10 s (the drift between holds), two views (the arrival's, and the camera turned a quarter
#     of a turn first: -LookSweep 1,1000,3; half a turn is 1,2000,3 (by 5m's reading; about 1.4 turns by i144-br4's 1440, superseded); 12.1's pansteps found about 1500 units a turn, views repeating every six steps of 250: 1000 is nearer 240 degrees), six variants each: orig (the original, Reference), fog (the default), fog-noise (rt-fog-noise), fog-ground (rt-fog-ground), fog-matter (rt-fog-matter: noise, ground and self-shadow),
#     fog-noiseground (rt-fog-noise with rt-fog-ground: the matter without its self-shadow, the self-shadow's control; the first series' fog-matter-v8, rt-fog-view-8, dropped: view 8 shows the surface's own cell).
#   matterzones (5m, Thomas's choice 2026-11-30 08:58: the matter at three more zones before any default): Firelink, the Road of Sacrifices and Irithyll, the front views, a hold of 30 s,
#     six runs each: orig (Reference), main (-MainBuild: main's default, the pair that shows this build's default unchanged), fog (the default), fog-matter, fog-noiseground (its control)
#     and fog-ground-v8 (rt-fog-ground with rt-fog-view-8: the ground factor of the pixel's own cell, where the origin along the normal must read the layer, not 1).
#   groundview (5m, after i144-mz1's grey view 8 read near white through the exposure): Snowfield, Firelink, the Road of Sacrifices and Irithyll, the front views,
#     fog-ground-v8 (rt-fog-ground with rt-fog-view-8 in primaries: blue no layer, green 1.05 to 2, red 2 and above), a hold of 10 s.
#   film (5m, Thomas's choice 2026-11-30 08:58: the matter in motion): Snowfield, fog (the default) and fog-matter, the camera turned by the keyboard (L, 2.5 s)
#     then a walk forward (Z, 5 s: Pilot-Game's hold takes 5 s at most; fm1's Z6000 was refused and did not walk), then a hold of 10 s, filmed (keys.mp4, -VideoKeys).
#   strong (5m, the strong trial, recommended to Thomas 2026-11-30 11:20: the matter too faint as built): Snowfield, filmed with the film's keys: fog-d150 (rt-fog-density-150)
#     and fog-matter-strong (rt-fog-matter, rt-fog-noise-strong, rt-fog-density-150); then view 8 under rt-fog-ground at Snowfield and the Road (the ground ray's floor rule), a hold of 10 s.
#   fail (5b.0's step review L4, the fatal close run on purpose): Firelink: failonce (rt-fog-fail-once with rt-fail-magenta, so that the close shows no message box).
#   shafts (I-0144 tranche 5d, DESIGN-SHAFTS §3: the traced shafts, the near medium): Snowfield, the High Wall and Firelink, the front views, a hold of 40 s: orig (the original, Reference), fog (the default, the screen shafts on), noshafts (no-yebis-shafts),
#     near (rt-fog-near with no-yebis-shafts), near2 (rt-fog-near-2 with no-yebis-shafts), near4 (rt-fog-near-4 with no-yebis-shafts), near4g6 (rt-fog-near-4 with rt-fog-g6 and no-yebis-shafts), sunangle (no-rt-sun-shaft alone: the default with the lighting's authored sun direction); at Snowfield also near4-v1 (rt-fog-near-4, rt-fog-view-1, no-yebis-shafts: the in-scattering alone).
#   sunlight (the sun's place, Thomas's option 3 asked 2026-11-30 14:11, behind rt-sun-light.flag; the default unchanged): the High Wall (the eclipse in view), Snowfield and Irithyll (the moon), the front views,
#     a hold of 40 s: light (rt-sun-light: the sun at the lighting's direction, the drawn disc and the screen shafts turned onto it); at Irithyll also orig and fog (the High Wall's and Snowfield's are i144-sh1's).
#   woods (the default 2.2 to 2.9 times darker than the original in the openings' views, i144-op1/op2, 2026-11-30): the Road's and the Cathedral's
#     sun views, each with one part of the native frame turned off or back: no-rt-sun-shaft, no-rt-fog, no-auto-exposure, no-rt-sun-foliage, rt-baked-ambient.
#   woods2 (after woods): the same views with rt-fill-witness, rt-sky-diffuse-x4, rt-bounces-3, no-rt-probes, and rt-fill-witness with rt-baked-ambient.
#   woods3 (after woods2): the same views with rt-sky-witness (where the diffuse rays' misses find the sky).
#   woods4 (after woods3): the same views with rt-gi-skip-alpha (the GI's rays through the foliage), alone and with rt-sky-witness, beside a same-run default.
#   woods5 (after woods4): the sun and side views with rt-hit-witness (what stops the probes' rays), and rt-gi-skip-alpha with rt-sky-witness (the probes' rays through the foliage).
#   woods6 (after woods5): the sun and side views with rt-hit-witness again (build-5e16: its census of what covers the sky above the camera, native_rt_overhead), and the side views' sky witness alone.
#   sunpair: the High Wall's default, no-rt-sun-shaft, rt-sun-light and rt-fill-witness in one series (one build).
#   (D-0324, 2026-12-01: C the default. The parts written before it, shafts, woods, sunpair and eclipse, compare their default with no-rt-sun-shaft: on a
#   build from D-0324 on both are C: their no-rt-sun-shaft arms run without it or are left out as duplicates, and A is not run unless rt-sun-shaft is added by hand.)
#   sky (5f, 5e's final review M5): Irithyll, Archdragon Peak, the High Wall and the Road of Sacrifices, the arrival views: orig (Reference), skycasts (rt-sky-casts: the masks before 5f), fog (the default: the sky casts nothing).
#   eclipse (5f): the High Wall, no-rt-sun-shaft with no-rt-fog, no-rt-sun-shaft, no-rt-fog (the eclipse's disc lighter under the lighting's sun: fog or surface).
#   peaksun (5g, Thomas 2026-12-01 01:28: « tester plusieurs positions du Soleil » at the Peak, a building facing the bonfire): the arrival at C,
#     the sun turned by 45 to 315 degrees about the up (rt-sun-turn-<deg>), then raised to 60 and 80 degrees (rt-sun-high-<deg>); a build with 5g's tool.
#     Its C arm under no-rt-sun-zones (D-0325: the Peak turned 135 degrees by default from then on; the flag unread by an older build).
#   fills (5h, Thomas 2026-12-01 00:36: the flat look): Firelink, the Road, the Cathedral, the High Wall and the Peak: the default (no fills, D-0262), the fills
#     as the original draws them (rt-fill-witness: unshadowed) and as traced sources (rt-fill-traced: each with its ray); a build with 5h's tool.
#   fillopen (5h's diagnostic): Firelink and the Road under rt-fill-traced with rt-fill-traced-open, the fills drawn by the traced pass without their
#     rays; compared with fills' filltr runs on the same build (-Only), so the pass is told from the rays.
#   forward (5c.1, PLAN-5C: the bounded forward rows' fog colour from the traced fog): Firelink, the Road and the High Wall, the default (fog: no-rt-fog-place since D-0335, the forward tool refused with the place's reference) and
#     rt-fog-forward (fogfwd) on the same build; a build with 5c.1's tool (native_rt_fog_forward_state, checked before any launch); a marked run's journal holds the
#     startup row on and a last state row with patched and frames above 0 and no failure, else the chain stops; an unmarked run holds no such row.
#   effects (5c.2, PLAN-5C: the effects' cbFog from the traced fog's cell states): Firelink, the Road and the High Wall, rt-fog-forward alone (fogfwd)
#     and with rt-fog-effects (fogfx) on the same build; a build with 5c.2's tool after step review 29 (its unqueried count, checked before any launch); a fogfx run's
#     journal holds the startup row on and a last state row with some block queried (patched or without a state) and none off or refused, else the chain stops; a run without the mark holds no such row.
#   veil (5c.3, PLAN-5C: the forward pixel's fog moved after its draw): the High Wall and Irithyll (the sky toward and away from the light: the arrival view and
#     the back view) the original (orig), the default (fog) and rt-fog-veil-sky (fogvs); Farron, Firelink and Irithyll's arrival (the water drawn there:
#     native_water_draws in earlier runs; the Road's save draws none at its view) orig, fog and rt-fog-veil-water (fogvw), and Irithyll both tools (fogvb); a build with 5c.3's tool
#     (native_rt_fog_veil_state, checked before any launch); a marked run's journal holds the startup row with its mode on and a last state row with the mode's rows
#     patched and its pass drawn, no failure (refusal reason 5; the other refusals logged), else the chain stops; a run without the mark holds no such mode on.
#   mistcost (D-0339 F3): the default mist's cost, cost's launch: the default, no-rt-fog-mist and rt-fog-mist-3 at the Road, the High Wall and Firelink (the PC entirely free).
#   mistcostone: mistcost's Firelink default arm alone (a disturbed run's redo).
#   roadwalk (D-0339 F3 v3): the Road's bonfire, a filmed walk down its path (Z 5 s): the original, the default by place, rt-fog-mist, rt-fog-mist-4.
#   mistcostroad (D-0339 F3 v3): the Road's cost with the mist by place: the default (the banks), rt-fog-mist, no-rt-fog-mist (the PC entirely free).
#   roofcost (D-0339, the integrity review's M1: the merged roof test's cost): the Road and Firelink (the shrine: indoors, the test's dearest case), -Build a build with the roof test (the mist by place),
#     -MainBuild one before it (build-a9c): level 1 (rt-fog-mist on -Build, a9c's default) and no-rt-fog-mist on each, at the Road also the default by place (the banks) and a9c's rt-fog-mist-3; mistcost's launch (the PC entirely free).
#   farronopen (D-0339, the final review's M1: Farron Keep's open ground under the banks): from Farron Keep's save, the player placed at two of m33_00's invasion points on the swamp (12_200, 12_300; Y -278.9,
#     the swamp enemies' level, a Sonnet reader of the MSB), the camera turned in six steps: the original, the default (the banks by place), rt-fog-mist (level 1).
#   mapstep (D-0339, the final review's M2: the place level steps at a map change): the Road's bonfire, the player walked backward (three 5 s holds of S, a shot after each, key-1..3: about 2 s stopped between holds) toward the Undead Settlement while the
#     camera keeps facing down the Road, filmed, chr-positions; the native_rt_fog_mist_place rows say where the view's keys change; the default (the step) and rt-fog-mist-fade (the level's 3 s fade, a test flag until seen), a build with the fade (its place row's fade_frames).
#   irithyll (12.1 suite 8: Irithyll's distance hazier than D-0320's): the sheets' Irithyll views, front and back: the default (d36), without the local lights in the
#     medium (nolocal: no-rt-fog-local), without the place's reference (noplace: no-rt-fog-place) and D-0320's (sky: both), the same build; the originals i144-f5b-irithyll-orig.
#   border (12.1 suite 8: the place level's fade seen at a border, the mapstep walk having stopped at the rocks): the Road's bonfire (the banks, level 3),
#     the player teleported to m31_00's player start c0000_0006 (61.49, -156.52, -593.92, the Undead Settlement: level 1; the MSB frame the teleport frame) for 15 s,
#     then back to the Road's bonfire start c0000_0020 (-1.00, -213.71, -673.45) for 8 s, filmed (keys.mp4, a harmless L key first) through both teleports,
#     chr-positions on (the chain's checks); step (the default again since suite 8's final review H1) and fade (rt-fog-mist-fade, its test flag; builds s8a to s8d had it the default and rt-fog-mist-step the step). Each run's place rows: a level 1 view
#     (place_level 0) after a level 3 one, snap false and fade_frames above 0 for the fade, snap true and fade_frames 0 for the step.
#   border2 (12.1 suite 8, border's next: the fade at an open spot): one way, the Road's bonfire to m31_00's player start c0000_0001 (200.18, -194.89, -714.08, the
#     Settlement's graveyard front, open sky), held 20 s, no way back (border's return killed the player), filmed as border; fade and step. The checks: a level 1 view
#     after a level 3 one, every place row's snap as the arm, the largest fade_frames above 0 for the fade, 0 in every row for the step (border's too since border2).
#   roofcheck (12.1 suite 8, the roof step review's M3): rt-fog-roof-cells with rt-fog-roof-check (since suite 9 the pre-pass the default: rt-fog-roof-check alone), the Road's bonfire front and back (the banks by place) and Firelink (the
#     shrine: the roof test's dearest case): fog_solve traces its own FogRoofOf beside fog_roof's value and counts (native_rt_fog_reference: roof_checked, roof_differ,
#     roof_kind_differ, roof_max_dt); the startup row's roof_cells and roof_check true; the last reference row's roof_checked above 0, else the chain stops.
#   roofab (its M4: the default path's rework against the build before it): the Road's bonfire and Firelink, -MainBuild the build before the roof pre-pass (build-s8a,
#     e06abe072) and -Build this one (its per-ray path: no-rt-fog-roof-cells since the pre-pass became the default in suite 9, as splitab's; a build without that flag ignores it), alternated twice (old, new, old, new): the holds compared offline, the same build's two runs the noise floor.
#   roofcells (the pre-pass's cost, the PC entirely free): the Road and Firelink, the default against rt-fog-roof-cells (since suite 9 the per-ray test, no-rt-fog-roof-cells, against the default pre-pass), rt-gpu-measure, 70 s (roofcost's launch); 12.1 suite 9: two
#     launches an arm, alternated, and with -MainBuild build-s8a a third arm, the default path's cost before suite 8's rework (its dll's SHA-256 checked as roofab's).
#   splitab (12.1 suite 9, its step review's M2: step 1's rearrangement of FogEval's colour block and FogBankCell in the play programmes): roofab's arms, -MainBuild build-s8f
#     (main bf48f2604's native, its dll's SHA-256 checked) and -Build one with T7's fog side; read with suite-8/Make-I144RoofAB.py (the same build's pairs the noise floor).
#   cellsab (12.1 suite 9): the per-ray roof test (no-rt-fog-roof-cells) against the pre-pass (the default since suite 9) in pictures at the Road and Firelink, roofab's arms alternated (Make-I144RoofAB.py).
#   walkprobe (12.1 suite 9): the walked border's route from the Road's bonfire to m31's stairs behind it: three camera turns, four 3 s walks, chr-positions.
#   walkfade (12.1 suite 9): the fade filmed on that walked border (the look 1040, two 3 s walks), the step against rt-fog-mist-fade, two launches each, keys.mp4.
#   walksnap (12.1 suite 10): that walk, one launch an arm: the default, no-rt-fog, no-rt-fog-place (what darkens the frame at the border), keys.mp4.
#   walkorig (12.1 suite 10): that walk in the original renderer (Reference), two launches, keys.mp4.
#   walkterms (12.1 suite 10): that walk, one candidate term off an arm (rt-gi-no-ambient, rt-gi-no-sky, no-rt-cover-light, no-auto-exposure; no-sun in i144-wt1).
#   walkblend (12.1 suite 10): that walk, the default (the ColorGrading fade's two strips blended by its weight, since 2026-12-07) against no-grading-lut-blend, alternated, two each; keys.mp4.
#   roofroad (D-0339, the roof test's final review H1): the Road's bonfire at the default by place, mistcostroad's hold (70 s, a shot each 30 s, no measure) and roadwalk's walk.
#   cost (the cost measure, the PC entirely free: measure true, the debug layer off, checked in each run's baseline.json): Firelink, the Road and the High Wall
#     under rt-gpu-measure, the default without the local lights (gpu, no-rt-fog-local), no-rt-fog (nofog-gpu), rt-fog-local (local-gpu: the shadowed variant 5b.2) and the veil (veil-gpu, with no-rt-fog-local as gpu, not at the Road: the sky's, and the water's at Firelink alone); a hold of 70 s.
#   peak115 (5g, Thomas 2026-12-01 04:07: « On peut tester 115° par rapport à l'original », Y 100 aimed at): the Peak's sun turned 110, 115 and 120 degrees
#     (rt-sun-turn-<deg>; the 5-degree steps' build carries "turn_step" in its startup row, checked before any launch).
#   peakzone (5g, D-0325, Thomas 2026-12-01 03:44: « 135 »; D-0326, 05:58: « Oui 120° »): the Peak's arrival by default (its zone's row: turned 45 degrees since D-0329, 120 under D-0326, 135 before) and under no-rt-sun-zones (C as authored).
#   sunplace (5f): the eight places, A (D-0316's sun placement) and C (the lighting's direction), Thomas's sheets for C as the default; since D-0324 C is the
#     default and A rt-sun-shaft (a build before it: A the default, C no-rt-sun-shaft).
#   woods7 (after woods6): the census again on build-5e17 or later (the wind's models sampled at rest, step review 11's H1; build-5e18 the posed wind models apart, i144-wd8), the sun views.
#   openings (the traced shafts where light passes through openings, before deciding zone by zone on the screen shafts and the 10003 sprites, D-0323): the Road of Sacrifices
#     and the Cathedral of the Deep's forests, the camera turned by -LookSweep 1,dx,3 (0.2526 degrees a unit, step review 1's L8; the Road's « sun » view does not face the sun: az 53.4 against -54) and turned a quarter further (the side view): orig, fog (the default), noshafts, near (rt-fog-near, no-yebis-shafts), near4 (rt-fog-near-4, no-yebis-shafts).
# Before the first run: no planned run (after -Only) already has an evidence folder (a prefix that collides stops the chain before any launch).
# Checks after every run: the clean summary, the game closed by itself (exit 0, closed 0: not the controller's deadline close) and the save's restoration; every Native
# run (main's included): a native_rt_sun_probe row (the rays ran), no graph_barrier_mismatch row, and without dlss-quality the last native_dlss_option row on the TAA
# (taa true, active false); under dlss-quality the rr part's checks above; a run with fog-no-contrast: its native_fog_no_contrast row on; a Native run of this build (not main's) has
# the fog on unless it carries no-rt-fog: its native_rt_fog startup row on (albedo_bound 1, 16 with rt-fog-albedo-free; g 0.2, 0 with rt-fog-g0; the law, the identity,
# the view of its marks), served > 0, missed == 0, no native_rt_fog_failed; with no-rt-fog the row is `"on":false` and no state row serves (none is written then); the startup row's `"local"`, `"local_shadowed"` and `"fail_once"` are true exactly where the local lights are on (D-0336's default or rt-fog-local, neither under no-rt-fog-local nor no-rt-fog), those without rt-fog-local-unshadowed and
# rt-fog-fail-once. A run with rt-fog-fail-once (the fail part) is the exception to the exit and fog-state checks: the game must close (`"closed":0`, whatever the exit code, the exit row logged), the journal
# must hold a native_rt_fog_failed row carrying `injected by rt-fog-fail-once.flag` and a native_rt_fatal row carrying `volumetric fog:`, every arrival walk judging a frame after the failure and the arrival's row after it cause 16, at least one of them, no arrival released as ready (the final review's M1); the clean summary and the restoration stay.
# The startup row's "dump" is true exactly with rt-fog-dump (and such a run wrote at least one rt-view-*-fog-light.rgba16f), its "density" the highest rt-fog-density-N / 100 (both absent from earlier builds' rows); its "near" (5d, absent from earlier builds' rows) 4 with rt-fog-near-4, 2 with rt-fog-near-2, 1 with rt-fog-near, else 0, and its "g" 0.6 with rt-fog-g6 (g0 wins, 0).
# D-0343 split: the parts' plans are in I144Fog-PartsA.ps1 and I144Fog-PartsB.ps1 (their notes are above), the checks before the first launch in I144Fog-Preflight.ps1, each run's journal checks in I144Fog-RunChecks.ps1 and I144Fog-RunChecksB.ps1, all dot-sourced here (the same scope, unchanged).
param([Parameter(Mandatory)][string]$Build,[Parameter(Mandatory)][string]$Log,[ValidateSet('check','rr','witness','sheets','knobs','measure','local','fail','states','dump','flames','density','densityfar','noflame','snowcheck','matter','matterzones','groundview','film','strong','shafts','sunlight','openings','woods','woods2','woods3','woods4','woods5','woods6','woods7','sunpair','sky','eclipse','sunplace','peaksun','peakzone','fills','peak115','fillopen','forward','effects','canopy','roadsun','cover','veil','cost','mistcost','mistcostone','roadwalk','mistcostroad','roofcost','farronopen','mapstep','roofroad','roofcull','peakpt','d328','peakcover','bridge','bridgem2','coverpt','d35','d35d','farron','firelinkc','level','pan','pansteps','lava','lavaviews','lava81','lava82','lava83','lava83fix','lava84','lava85','loopab','lava86','lava87','lava88','lava89','lava90','lava91','crystal92','crystal93','lava97','lava97cost','haze98','haze99','haze99cost','haze100','haze101','haze102','haze103','haze104','haze104c','road105','peak106','road107','road108','roadpeak109','doorbridge110','control111','cards112','zones113','zones114','zones115','zones116','noeclipse','border','border2','roofcheck','roofab','roofcells','irithyll','splitab','cellsab','walkprobe','walkfade','walksnap','walkorig','walkterms','walkblend')][string]$Part='check',
    [Parameter(Mandatory)][string]$Prefix,[string[]]$Only=@(),[switch]$DryRun,[string]$Screen='1920x1080@60',[string]$MainBuild='')
$ErrorActionPreference='Stop'
$Only=@($Only | ForEach-Object { $_ -split ',' } | Where-Object { $_ })   # D-0350's control: -Only a,b through pwsh -File arrives as one string
$runner=Join-Path $PSScriptRoot '../I-0066-independent-native-startup/Run-AlphaCast.ps1'
$backups='C:\Users\User\.ds3-i0039-backups'
$saves=@{   # the hashes as Run-I144Step10.ps1's table holds them
    firelink=@{path="$backups\shebang-zones-eta-m40-20261014-095203\DS30000.sl2";hash='1E905EF8842655C605E175F574BCA5D2B46D1011E8E473142E1577A09FE24EB4'}
    road=@{path="$backups\eta-i139-z16-road-of-sacrifices-20261112-204340\DS30000.sl2";hash='0FE2C1D29E1A459BE101A4883F795AEFB03DEA713DCAE4C3797A85B375411C0D'}
    cathedral=@{path="$backups\eta-i139-z24-cathedral-of-the-deep-20261112-213805\DS30000.sl2";hash='7E878DE29D0280167BE42A965EF3B652146F25FE679589E08139139C4195B992'}
    irithyll=@{path="$backups\eta-i139-z34-irithyll-of-the-boreal-v-20261112-223239\DS30000.sl2";hash='2004DA0BA28F46233545FB4E596CBFD8C3C4E807EEB6C45D84DE7BCB06C55152'}
    farron=@{path="$backups\eta-r11c-farron-20261110-083808\DS30000.sl2";hash='9AF97EA63860E873903168F4C8F462E86B8F14018545F83D2317E46FB4A46FF2'}
    highwall=@{path="$backups\shebang-zones-theta-m30-20261014-095541\DS30000.sl2";hash='397FDB20DC014B708586ECD7C427BB90C15E9F37CA8B09964A4DF0471F667578'}   # I-0144 5d: the High Wall's bonfire (m30), open air, Run-I144Step10.ps1's line as it holds it
    peak=@{path="$backups\shebang-zones-eta-m32-archdragon-20261027-172201\DS30000.sl2";hash='B202E7934D05649FD22CDE718B878384D0D4F755A7E2709510EF90447FC6519D'}   # I-0144 5f: Archdragon Peak, Run-I144Step10.ps1's line as it holds it
    smouldering=@{path="$backups\eta-r11c-smouldering-20261110-085415\DS30000.sl2";hash='6DE3B1EB2F7EEF1F0A9B7672B9D8355286B0D7E39956E7FEB662401458998CDC'}   # 12.1, the lava: the Old King's Antechamber (m38_00), Run-I144Step10.ps1's line as it holds it
    demonruins=@{path="$backups\eta-r11c-demonruins-20261110-090212\DS30000.sl2";hash='6A2E0D0FEF1B70B19874429302E7DD71D13576BD4B185E95E633176B405E8528'}   # 12.1's lava views: the Demon Ruins' bonfire (m38_00), its record.json's hash, checked 2026-12-05
    oldking=@{path="$backups\eta-i139-z33-old-demon-king-20261112-222450\DS30000.sl2";hash='E984987F71C21D59978135E6EA5F718FD3DB97B3E99D6419EC4BB077B77C91D7'}   # 12.1's lava views: the Old Demon King's bonfire (m38_00), the same
    ringed=@{path="$backups\eta-r11c-ringed-20261110-135615\DS30000.sl2";hash='29869DFB1CCB07E2B74FA47B4D5C62A57041D56C7B810457698DD46C8AF16C62'}   # 12.1 suite 12, the crystals: the Ringed City Streets' kept save (I-0139 zones-bonfires Z70), its record.json's hash, checked 2026-12-08
    snowfield=@{path="$backups\eta-r11c-ariandel-20261110-135202\DS30000.sl2";hash='B1FD622A0659886D5BC9ECAC4D20126264774F1E7879C9CFA6F7DFE02B0AE1BB'}
    chapel=@{path="$backups\eta-i139-z60-ariandel-chapel-20261113-014420\DS30000.sl2";hash='7E8884834D87F56AB9AC6AF28C7B01B84AF84317E04FB58F90315A41F52B4ECD'}
    anorlondo=@{path="$backups\eta-i139-z40-anor-londo-20261112-231931\DS30000.sl2";hash='6D97654112EF0E6A9E3D6F5AD950075259804272F4169BC876877A1C0EFEF6FC'} }   # D-0350's control (part zones116): Anor Londo's bonfire (I-0139 zones-bonfires Z40, m37_00 as Irithyll), its record.json's hash, checked 2026-12-09   # 12.1 step 4 (part zones113): the Ariandel Chapel's bonfire (I-0139 zones-bonfires Z60), its record.json's hash, checked 2026-12-08   # I-0144 5m: Eta's kept save that loads at Snowfield (the Painted World of Ariandel's first bonfire; evidence/I-0132's runs-r11c logs), the hash checked 2026-11-30
$say={param($t) "$t" | Add-Content $Log}
$code=99; $current=$null   # the eighth step review's L1: no caller's $current read by the catch
$formerScreen=$env:DS3_PILOT_SCREEN
try{
    if(-not $DryRun){ $env:DS3_PILOT_SCREEN=(& (Join-Path $PSScriptRoot '../../scripts/Get-Screens.ps1') -Key $Screen).device; & $say "SCREEN $Screen $($env:DS3_PILOT_SCREEN)" }
    $plan=@()
    # $build: another build folder for this run (the witness part's main), '' for -Build.
    $add={param($place,$tag,$mode,$marks,$back,$build='',$hold=40,$look='',$keys='',$tele='',$after='',$tele2='',$steps='')
        $a=@{BootstrapMode=$mode;EffectFlags=((@('test-freeze-ai')+$marks) -join ',');SaveCopy=$saves[$place].path;SaveCopySha256=$saves[$place].hash
            Continue=$true;Casts=0;Seconds=300;HoldSeconds=$hold;HoldShotEvery=10;Borderless=$true}   # D-0337: the native borderless at -Screen's mode, the original in a window of that size, its frame taken off (Pilot-Game -Action unframe) (Run-AlphaCast -Borderless)
        if($back){ $a.LookSweep='1,2000,3' }
        elseif($look){ $a.LookSweep=$look }   # 5m: the view turned by 1000 units (1,1000,3; a quarter of a turn by 5m's reading, about 250 degrees by i144-br4's 1440-unit turn (12.1's pansteps had said about 240))
        if($tele){ $a.Teleport=$tele; if($after){ $a.LookSweepAfter=$after } }   # a placement by -Teleport, then -LookSweepAfter round the player (no caller since the bridge's chain)
        if($tele2){ $a.Teleport2=$tele2 }; if($steps){ $a.KeySteps=$steps }   # tranche 6's rest (the bridge's chain): short hops T1..T9, then the camera ring (m<dx> steps)
        if($keys){ $a.KeyPath=$keys; $a.VideoKeys=$true }   # 5m's film: keys held in order (Run-AlphaCast's -KeyPath), filmed from the first key to the hold's end (keys.mp4)
        $script:plan+=@{run="$Prefix-$place-$tag$(if($back){'-back'}elseif($look){'-turn'})";place=$place;args=$a;build=$build} }
    . (Join-Path $PSScriptRoot 'I144Fog-PartsA.ps1')   # D-0343 split: the first parts' plans
    . (Join-Path $PSScriptRoot 'I144Fog-PartsB.ps1')   # D-0343 split: the other parts' plans
    . (Join-Path $PSScriptRoot 'I144Fog-Preflight.ps1')   # D-0343 split: the checks of the builds and the run folders before the first launch
    # D-0343's step review (M1): each run's checks read once and parsed here, before the first launch (dot-sourced from the file in the
    # loop, they were parsed only after the first run and read again at each run, so an edit during a series would have changed them).
    $runChecks=[ScriptBlock]::Create([IO.File]::ReadAllText((Join-Path $PSScriptRoot 'I144Fog-RunChecks.ps1')))
    $runChecksB=[ScriptBlock]::Create([IO.File]::ReadAllText((Join-Path $PSScriptRoot 'I144Fog-RunChecksB.ps1')))   # D-0348's final review L6: the checks' second file (RunChecks past 60 KB)
    foreach($r in $plan){ $current=$null   # a refusal before this run's launch marks no earlier run
        if($Only.Count -and $r.run -notin $Only){ continue }
        if($DryRun){ Write-Output "$($r.run) $($r.args.BootstrapMode) [$($r.args.EffectFlags)] $($r.args.LookSweep)$(if($r.args.KeyPath){ " keys=$($r.args.KeyPath) film" })$(if($r.args.Teleport2){ " hops=$($r.args.Teleport2)" })$(if($r.args.Teleport){ " teleport=$($r.args.Teleport) after=$($r.args.LookSweepAfter)" })$(if($r.args.KeySteps){ " steps=$($r.args.KeySteps)" })$(if($r.build){ " build=$($r.build)" })"; continue }
        if(Get-Process DarkSoulsIII -ErrorAction SilentlyContinue){ throw "DarkSoulsIII already runs before $($r.run)" }
        & $say "START $(Get-Date -Format HH:mm:ss) $($r.run) $($r.args.BootstrapMode) [$($r.args.EffectFlags)]$(if($r.build){ " build=$($r.build)" })"
        $a=$r.args.Clone();$a.RunName=$r.run;$a.BuildFolder=$(if($r.build){ $r.build }else{ $Build })
        $current=$r.run   # the seventh step review's L4: a run the chain refused carries chain-refused.txt, which the sheets refuse
        $lines=@(& $runner @a *>&1 | ForEach-Object { & $say "$_"; "$_" })
        & $say "DONE $(Get-Date -Format HH:mm:ss) $($r.run)"
        # D-0116: a fault is diagnosed before another run.
        if(-not ($lines -match '"faults":0,"crash_kind":"none"')){ throw "$($r.run): no clean summary row, the chain stops" }
        # 5m's step review L2 and final review L6: a filmed run wrote its film, and no step of the pilot was refused (fm1's Z6000: « Pilot-Game.ps1: ... » and the walk never ran)
        if($r.args.VideoKeys -and -not (Test-Path -LiteralPath "C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$($r.run)/keys.mp4")){ throw "$($r.run): no keys.mp4 (the film was not written), the chain stops" }
        # The fifth step review's H1: Run-AlphaCast's P writes « input -Action look -X 120 -Y 0 failed (exit 1): ... » (its arguments joined).
        if(($r.args.LookSweep -or $r.args.LookSweepAfter) -and ($lines -match '^input -Action look .* failed \(exit')){ throw "$($r.run): a look input failed (the game not in front?): its sweep's views are not the turns asked, the chain stops" }
        # The fifth step review's M1: a run loaded by the title (Load Game's row or -TitleSteps) must have loaded its save (Run-AlphaCast's
        # « loaded=True », the title_step_state 4 row; grassargo's t4r and t4s stalled on the copy's notice with loaded=False), and no title press refused.
        if(($r.args.LookSweep -or $r.args.LookSweepAfter -or $r.args.TitleSteps) -and -not ($lines -match '^loaded=True')){ throw "$($r.run): its save was not loaded (no loaded=True): its shots are not the place's, the chain stops" }
        # The sixth step review's M2 and L3: only the title steps and the Load Game wheel (Run-AlphaCast's « title step <i> failed », « load wheel
        # failed »); the retried presses (the notices, Load Game, the confirm) are judged by their own outcome (loaded=True).
        if($lines -match '^(title step [0-9]+|load wheel) failed'){ throw "$($r.run): a title step or the Load Game wheel failed: the save loaded may not be the one asked, the chain stops" }
        # 12.1 suite 9's step review M1: a KeySteps look, hold or key refused at run time (the game not in front) is P's one line « input -Action <a> ... failed (exit » too
        if($r.args.KeySteps -and ($lines -match '^input -Action (look|hold|key) .* failed \(exit')){ throw "$($r.run): a key step's input failed (the game not in front?): its turns and walks are not the ones asked, the chain stops" }
        if(($r.args.KeySteps -match '(^|;)m-?[0-9]') -and -not ($lines -match '^loaded=True')){ throw "$($r.run): its save was not loaded (no loaded=True): its turns are not from the place's start, the chain stops" }
        if(($r.args.KeyPath -or $r.args.KeySteps) -and ($lines -match 'Pilot-Game\.ps1:')){ throw "$($r.run): a pilot step was refused (a Pilot-Game.ps1 error), the chain stops" }
        # The bridge's step reviews (M1, then the second's M1): every point applied and released, and the player's journaled positions always at the last
        # point released (within 3 m), the last at the last point: the release rows alone are written at the pinned point whatever follows.
        if($r.args.Teleport2){ $points=@($r.args.Teleport2 -split '\|' | ForEach-Object { ,@([double[]]@(($_ -split ' ')[0..2])) })
            if($lines -match 'teleport2 file not taken'){ throw "$($r.run): a teleport file was not taken, the chain stops" }
            $tj="C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$($r.run)/startup.jsonl"
            $applied=@(Select-String -LiteralPath $tj -SimpleMatch -Pattern '"event":"witness_teleport",' | ForEach-Object { $_.Line | ConvertFrom-Json })
            $released=@(Select-String -LiteralPath $tj -SimpleMatch -Pattern '"event":"witness_teleport_released"' | ForEach-Object { $_.Line | ConvertFrom-Json })
            $dist={param($p,$q) [math]::Sqrt(($p[0]-$q[0])*($p[0]-$q[0])+($p[1]-$q[1])*($p[1]-$q[1])+($p[2]-$q[2])*($p[2]-$q[2])) }
            $fmt={param($p) ($p | ForEach-Object { ([double]$_).ToString('0.000',[cultureinfo]::InvariantCulture) }) -join ' ' }
            if($applied.Count -ne $points.Count -or @($applied | Where-Object { -not $_.applied }).Count){ throw "$($r.run): $($applied.Count) teleport rows (applied: $(@($applied | Where-Object { $_.applied }).Count)) for $($points.Count) points, the chain stops" }
            if($released.Count -ne $points.Count){ throw "$($r.run): $($released.Count) release rows for $($points.Count) points, the chain stops" }
            for($k=1;$k -lt $points.Count;$k++){ if((& $dist $applied[$k].from $released[$k-1].at) -gt 3.0){ throw "$($r.run): hop $($k+1) taken from $(& $fmt $applied[$k].from), not the point released before it (a fall or a respawn between hops), the chain stops" } }   # the final review's L1: the gaps the position rows miss
            for($k=0;$k -lt $points.Count;$k++){ if((& $dist $released[$k].at $points[$k]) -gt 1.0){ throw "$($r.run): hop $($k+1) released at $(& $fmt $released[$k].at), not its point, the chain stops" } }
            $now=$null;$seen=0
            foreach($row in @(Select-String -LiteralPath $tj -Pattern '"event":"(witness_teleport_released|witness_player_position)"' | ForEach-Object { $_.Line | ConvertFrom-Json })){
                if($row.event -eq 'witness_teleport_released'){ $now=$row.at; continue }
                if($null -ne $now){ $seen++; if((& $dist $row.at $now) -gt 3.0){ throw "$($r.run): the player at $(& $fmt $row.at), not at the last point released $(& $fmt $now) (a fall or a respawn), the chain stops" } } }
            if(-not $seen){ throw "$($r.run): no chr-positions row after the first release, the chain stops" }
            $lastAt=@(Select-String -LiteralPath $tj -SimpleMatch -Pattern '"event":"witness_player_position"' | ForEach-Object { ,(($_.Line | ConvertFrom-Json).at) })
            if(-not $lastAt.Count -or (& $dist $lastAt[-1] $points[-1]) -gt 1.0){ throw "$($r.run): the player is not at the last point at the end ($(if($lastAt.Count){ & $fmt $lastAt[-1] }else{ 'no chr-positions row' })), the chain stops" }
            & $say "CHECK $($r.run): the chain stood, $($points.Count) hops released at their points, $seen positions after the first release each at the last point released, the player at $(& $fmt $lastAt[-1]) at the end" }
        # 12.1's lava (its step review's H1): a run placed by -Teleport alone is checked as the chain is: one teleport row, applied, to its point
        # (within 1 m; the module deletes the file even when it could not place the player, writing applied false). The module journals no
        # chr-positions row while it holds the player (ApplyWitnessTeleport returns before its every-300th-call row; i144-lv0: none from the
        # teleport to the run's end), so a row inside the hold, if one ever comes, must lie within 3 m. A death inside the hold (lava, i144-lv0)
        # is not in the journal: the respawned player is pinned back to the point; the sheet's reader looks at teleported.png and the shots.
        if($r.args.Teleport -and -not $r.args.Teleport2){ $point=[double[]]@(($r.args.Teleport -split ' ')[0..2])
            if($lines -match 'teleport file not taken'){ throw "$($r.run): the teleport file was not taken, the chain stops" }
            $tj="C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$($r.run)/startup.jsonl"
            $d3={param($p,$q) [math]::Sqrt(($p[0]-$q[0])*($p[0]-$q[0])+($p[1]-$q[1])*($p[1]-$q[1])+($p[2]-$q[2])*($p[2]-$q[2])) }
            $rows=@(Select-String -LiteralPath $tj -Pattern '"event":"(witness_teleport|witness_teleport_released|witness_player_position)"' | ForEach-Object { $_.Line | ConvertFrom-Json })
            $tp=@($rows | Where-Object { $_.event -eq 'witness_teleport' })
            if($tp.Count -ne 1 -or -not $tp[0].applied -or (& $d3 $tp[0].to $point) -gt 1.0){ throw "$($r.run): $($tp.Count) teleport rows, not one applied at its point, the chain stops" }
            $in=$false
            foreach($row in $rows){ if($row.event -eq 'witness_teleport'){ $in=$true; continue }; if($row.event -eq 'witness_teleport_released'){ break }
                if($in -and (& $d3 $row.at $point) -gt 3.0){ throw "$($r.run): the player at $($row.at -join ' ') during the hold, not at the teleport's point, the chain stops" } }
            & $say "CHECK $($r.run): one teleport applied at its point" }
        # 5b.0's final review L5: a game the controller closed at its deadline (`closed` 1, a non-zero exit) is diagnosed before another run too.
        # 5b.1: the fail-once run closes through the fatal path (its exit code is not known beforehand): `closed` 0 (not the controller's deadline close), the exit row logged.
        $failOnce=@(($r.args.EffectFlags -split '[;,]') | Where-Object { $_ }) -contains 'rt-fog-fail-once'
        if($failOnce){
            if(-not ($lines -match '^\{"exit":.*"closed":0,')){ throw "$($r.run): the game did not close by itself (the controller's deadline close), the chain stops" }
            # The step review's M1: `closed` 0 also follows the controller's kill of a hung game (TerminateProcess 0xD3126612 or 0xD3126611, game_bootstrap_ctl.cpp): those codes refused, and no unanswered close in the journal.
            if($lines -match '^\{"exit":(3541198354|3541198353),'){ throw "$($r.run): the controller terminated the game (0xD3126612 or 0xD3126611): the fatal close did not end it, the chain stops" }
            if(Select-String -LiteralPath "C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$($r.run)/startup.jsonl" -SimpleMatch -Quiet -Pattern '"event":"native_rt_fatal_close_unanswered"'){ throw "$($r.run): native_rt_fatal_close_unanswered (the fatal close was not answered for 30 s), the chain stops" }
            & $say "CHECK $($r.run): exit row $(@($lines | Where-Object { $_ -match '^\{"exit":' } | Select-Object -First 1))" }
        elseif(-not ($lines -match '^\{"exit":0,.*"closed":0,')){ throw "$($r.run): the game did not close by itself (a non-zero exit or the controller's deadline close), the chain stops" }
        if(-not ($lines -match '^restoration ok: True')){ throw "$($r.run): the save's restoration not confirmed, the chain stops" }
        $journal="C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$($r.run)/startup.jsonl"
        $marks=@(($r.args.EffectFlags -split '[;,]') | Where-Object { $_ })
        # cost (LIVE-RUN-NOTES: a measure is read only from a run whose baseline.json says measure true and the debug layer disabled).
        if($r.args.Measure){ $base=Get-Content -Raw -LiteralPath (Join-Path (Split-Path $journal) 'baseline.json') | ConvertFrom-Json
            if($base.measure -ne $true -or $base.debug_layer_disabled -ne $true){ throw "$($r.run): baseline.json measure $($base.measure), debug_layer_disabled $($base.debug_layer_disabled): not a clean measure, the chain stops" }
            if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_gpu"')){ throw "$($r.run): no native_rt_gpu row (rt-gpu-measure not taken), the chain stops" } }
        $isMain=[bool]$r.build
        if($r.args.BootstrapMode -eq 'Native' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_sun_probe"')){ throw "$($r.run): no native_rt_sun_probe row (no rays), the chain stops" }
        # L2: no barrier mismatch in any run's journal (main's included).
        $mismatch=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"graph_barrier_mismatch"').Count
        if($mismatch -gt 0){ throw "$($r.run): $mismatch graph_barrier_mismatch rows, the chain stops" }
        . $runChecks   # D-0343 split (I144Fog-RunChecks.ps1, read before the loop): each run's journal checks (the fog's rows, the sun's, the shafts', the effects', the chain's)
        . $runChecksB   # its second file (I144Fog-RunChecksB.ps1, read before the loop): the walks' rows, the mist's places and fades, the roof pre-pass's
        # M2: under dlss-quality, DLSS active in quality mode (the native_dlss_option row), Ray Reconstruction on (the native_rr startup row) and its frames counted (the native_dlss_frames rows' rr_frames), never latched off.
        # 5b.0's step review L4: without dlss-quality a Native run of this build must end under the TAA (the last native_dlss_option row taa true, active false).
        # canopy: under dlss-dlaa, DLSS active in its DLAA mode instead (the PT pair's own antialiasing).
        if($r.args.BootstrapMode -eq 'Native' -and $marks -contains 'dlss-dlaa'){
            $option=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_dlss_option"' | ForEach-Object { $_.Line })
            if(-not $option.Count -or -not ($option[-1].Contains('"active":true') -and $option[-1].Contains('"mode":"dlaa"'))){ throw "$($r.run): the last native_dlss_option row is not active true with mode dlaa, the chain stops" } }
        if($r.args.BootstrapMode -eq 'Native' -and $marks -notcontains 'dlss-quality' -and $marks -notcontains 'dlss-dlaa'){
            $option=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_dlss_option"' | ForEach-Object { $_.Line })
            if(-not $option.Count -or -not ($option[-1].Contains('"taa":true') -and $option[-1].Contains('"active":false'))){ throw "$($r.run): the last native_dlss_option row is not the TAA (taa true, active false), the chain stops" } }
        if($marks -contains 'dlss-quality'){
            $option=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_dlss_option"' | ForEach-Object { $_.Line })
            if(-not $option.Count -or -not ($option[-1].Contains('"active":true') -and $option[-1].Contains('"mode":"quality"'))){ throw "$($r.run): the last native_dlss_option row is not active true with mode quality (DLSS Quality not active at the run's end), the chain stops" }
            if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rr","on":true')){ throw "$($r.run): no native_rr row with on true (Ray Reconstruction not requested), the chain stops" }
            $rrFrames=[int64]0
            foreach($row in @(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_dlss_frames"' | ForEach-Object { $_.Line })){ $f=[int64]($row | ConvertFrom-Json).rr_frames;if($f -gt $rrFrames){ $rrFrames=$f } }
            if($rrFrames -le 0){ throw "$($r.run): no Ray Reconstruction frame (no native_dlss_frames row with rr_frames > 0), the chain stops" }
            if(Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rr_latched_off"'){ throw "$($r.run): Ray Reconstruction latched off (native_rr_latched_off), the chain stops" }
            & $say "CHECK $($r.run): DLSS quality active, Ray Reconstruction on, rr_frames $rrFrames" } }
    $current=$null; $code=0
}catch{ & $say "THROW $_"
    if($current -and (Test-Path -LiteralPath "C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$current" -PathType Container)){
        try{ Set-Content -LiteralPath "C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$current/chain-refused.txt" -Value "$_" -Encoding utf8 -ErrorAction Stop }
        catch{ & $say "MARK FAILED $current/chain-refused.txt: $_" } } }   # the eighth step review's L2: the mark never changes the exit
finally{ if($null -eq $formerScreen){ Remove-Item Env:DS3_PILOT_SCREEN -ErrorAction SilentlyContinue }else{ $env:DS3_PILOT_SCREEN=$formerScreen }
    & $say "END $(Get-Date -Format HH:mm:ss) EXIT $code"; Write-Output "EXIT $code" }
