# Defaults and test flags in force

One line per decision in force that sets a default of the picture or of the native backend, its test flags and its ways back,
grouped by subject; split out of [IN-FORCE](IN-FORCE.md) on 2026-12-12 so that the working rules stay short. Read by the thread
whose work touches a subject, not by every thread. The full text is in the [LOG](LOG.md), whose text wins; the same rules as
IN-FORCE's apply (a new decision adds its line in the commit that records it, a replaced one moves to the lapsed rows' archive).

## The native backend's mechanisms and flags

- **D-0158**: explicit native feature-off material values replace the old MatDyn arena's implicit contents where authored activation is proved disabled.
- **D-0162**: native velocity follows the original's YEBIS configuration; upscaler-ready motion vectors come from a native resolve at render resolution.
- **D-0168**: the render worker and the worker prepare are the default (`inline-render.flag`, `inline-prepare.flag` for A/B).
- **D-0171**: the frame graph drives the barriers by default (`hand-barriers.flag` for A/B).
- **D-0201** (Opus, 2026-10-21): every native fault leaves a minidump and a controller-written report; DRED on by default (`no-dred.flag`); the D3D12 debug layer only with `debug-layer.flag` or `gpu-validation.flag`, absence tolerated; a fatal exception at a quit is dumped natively (amended 2026-10-29).
- **D-0204** (Opus, 2026-10-22): a model layout leaves with its material, its engine prefix reused by the next build (the rest of D-0204 replaced by D-0227).
- **D-0222** (Thomas, 2026-10-27): option A: the native renderer keeps DS3's LOD-reference global at its launch pair (writer 6E770 skipped) by default; `no-lod-launch-scale.flag` gives DS3's own behaviour; universal rule, no case by case.
- **D-0241** (the pilot, 2026-10-30): no driver pipeline library: the precompile list (`native-pipelines.v3.psc`, format 3) is compiled at every start; the pipeline cache otherwise keeps ER's shape.

## Presentation, pacing, anti-aliasing and upscaling

- **D-0212**, **D-0210** *(D-0210 to confirm)* (Thomas, Opus, 2026-10-24): one pacing rule on every screen: the present pacer paces every frame by hand to its deadline, then presents with the DXGI interval where the screen's refreshes fit within 2 %, Present(1) on other rates, Present(0) on a slower screen; V-sync off as `vsync-off.flag` / `-NoVsync` until the options menu; the launcher's screen option (`display-screen.txt`) stays.
- **D-0219** (Thomas, 2026-10-26): the display-grid cadence is abandoned (its code only on tag `archive/i97-t6-display-grid`); `main`'s pacer stands (the cadence's place: D-0240, D-0242).
- **D-0187** (Thomas, Opus, 2026-10-18): two frames in flight by default in every case (no option for three); the module opens two frame slots and the waitable three-buffer chain unless `one-frame-slot.flag` or `no-waitable-present.flag`; Reflex Off, On, On + Boost.
- **D-0165** (Thomas): temporal upscaling through Streamline in manual mode, an optional module behind a neutral interface; « everything off by default » superseded by D-0253 and D-0265; « DLLs supplied by the user » stands for the distributed mod (D-0274).
- **D-0265** (Thomas, 2026-11-10): defaults: Agility SDK on (`no-agility.flag`); a TAA the default without DLSS (DLAA until it exists), DLSS the optimum; RR and frame generation offered only while a DLSS mode runs; PT needs a DLSS mode; ReSTIR GI on with the PT (off: D-0349; removed); Reflex off by default, mandatory with FG; 60 frames a second by default.
- **D-0278** (Thomas, 2026-11-14): DS3's own anti-aliasing filter (`GXAntiAliasingFilter`) is removed; a frame that neither DLSS nor the TAA resolves has no anti-aliasing, on SDR as on HDR10.

## Light, sun, shadows and occlusion

- **D-0253** (Thomas, 2026-11-07): the rays' scene and all on with it run by default, play sessions included; `no-rt-scene.flag` is a test tool; its « device without DXR runs without rays » clause is superseded by D-0262 (message and clean close).
- **D-0238** (Thomas, 2026-10-30): RTX Mega Geometry is not planned by default; R2 in standard DXR 1.2 (one BLAS a mesh, refits, one TLAS a frame); Mega Geometry returns only on a measure of build cost, memory or LOD hitches; geometry is not changed.
- **D-0247** (Thomas, 2026-11-03): the local shadow atlas is not made on frames whose local shadows are traced; Ray Reconstruction is a player option, on by default in ray tracing (`rr-mode.txt`, `no-rr.flag`); its fill-light clause is superseded by D-0262.
- **D-0293** (Thomas, 2026-11-16): the traced local lights at DS3's own strength for good (the A/B, I-0141 tranche 10); `rt-local-x2.flag` and `rt-local-x4.flag` test tools; replaces D-0264's x2 clause.
- **D-0307** (Thomas, 2026-11-22): workstream 12: the sky at authored strength (dome unchanged); sourceless lights named, judged for removal by family after the sky, none before; windows become emitters; the fog a lit medium (opacity cap a clamp, colour against the area's daylight), screen-space shafts retired where it draws real ones; all on sheets.
- **D-0308** (Thomas, 2026-11-25/26): the occlusion's default is the traced term at the RT level (the SSAO's transcription behind `rt-ao.flag`, D-0251's exception until workstream 16), its place on the specular ambient approved (D-0309); at the PT level each source's traced shadow.
- **D-0316** (Thomas, 2026-11-27): sky x1; the sun's baked mask goes everywhere (in part D-0330: not in cutscenes), then the sources by zone (its « sun at its drawn place » replaced by D-0324).
- **D-0318** (Thomas, 11-28, 11-29; 0.8 pilot's): every light casts, added casters real sources' only; flames drawn; sun 0.8 a card.
- **D-0324** (Thomas, 12-01): the traced sun at the authored lighting's direction (C); `rt-sun-shaft.flag` D-0316's place, a test tool.
- **D-0325 to D-0327**, **D-0329** (Thomas, 12-01, 12-02): Peak sun at 45° (a `kNativeSunZones` row); the drawn sun or moon follows the turned light, the eclipse never.
- **D-0328** (Thomas, 12-01 18:42): the cover (fills, GB4) at dose 1 by default, RT and PT; its disc on its light.
- **D-0330** (Thomas, 12-02): cutscenes take the original's sun casters (and GB1.z), the scene's whole cutscene test (a Remo scene keyed on the map's area too, I-0144 RESULT-36); play keeps D-0316's.
- **D-0331** (Thomas, 12-02 19:13): the cutscenes' fills follow the common rule (D-0279's fill clause, D-0282 consumed).
- **D-0338** (Thomas, 12-05): cutscene frames trace their hits without the sun; `trace_hit` (RR's frames, any RT-level frame without NRD) too since **D-0370** (Thomas, 12-15, RESULT-38; `rt-hit-sun-cutscene-rr` retired; kept after his eye on RESULT-42's r42cd sheet, 12-15 05:18: « Je vois pas de différence »); way back `rt-hit-sun-cutscene`. Test tools, no decision: `rt-sky-cutscene-off` (a cutscene's diffuse misses without the sky, I-0144 RESULT-36), `rt-local-x0` (a bounded run's every local light at colour 0 on the rays' list, their records and the forward grid kept, RESULT-39).
- **D-0356** (Thomas, 12-12): the local lights' spheres at x0.15 on RR's frames (the TAA's sharp); way back `rt-light-sphere-full`.
- **D-0357** (the coordinator, delegated by Thomas, 12-12; Thomas to confirm): the PT level's integrator's spheres at D-0356's x0.15, its stops unscaled; way back `rt-light-sphere-full`.

## Fog, mist and shafts

- **D-0320**, **D-0333** to **D-0336** (Thomas, 11-29, 12-04): traced fog default, g 0.2, a modern medium, art not numbers (D-0334 carte blanche: bold options, cutscenes faithful, play freer); M2 default; local lights in play at dose 1, cutscenes M2 alone; ways back `no-rt-fog`, `no-rt-fog-place`, `no-rt-fog-local`.
- **D-0339** (12-05): 12.1 closes with the traced fog finished whole (matter clear, amount free where it gains; D-0334). Defaults (12-06): F7, DS3's Contrast in the fog, cutscenes too; mist level 1 (none: D-0348, D-0350, D-0352), banks (3) at the Road and Farron; none under a roof.
- **D-0348**, **D-0350**, **D-0352**, **D-0355** (12-08, 12-09, 12-12): cards stop the fog's sun (off `rt-fog-sun-cards-pass`); Road trees shaded; Peak no mist; m37, m45 no mist, cover 0.5; m45 effect lights on original casters; m30_00, m30_01 no mist (way back `rt-fog-mist`); the cover's place factor faded at a border, 1.5 s for the half (the coordinator, delegated by Thomas; way back `no-rt-cover-fade`).
- **D-0323** (Thomas, 11-30): traced shafts default, menu row out, screen and 10003 shafts out where traced; own effects, ER the look.
- **D-0358** (Thomas, 12-13): the world's far pixels take the view's BG Color unfogged (the original's OutputColor), play and cutscenes, its own pass after the composite; way back `no-background-fill`.
- **D-0362** (Thomas, 12-14): a cutscene keeps DS3's own ambient (the probes ask no ambient rays there, every reader keeps DS3's rows); way back `rt-probe-cutscene-traced`.
- **D-0364** (Thomas, 12-14): cutscenes lit faithful to the original by default, as far as the rays allow (no raster path back), departures corrected toward it; play's freedom in cutscenes a player's option: `cutscene_lighting=free` in the settings (RESULT-35; its page row E's), `cutscene-free.flag` a bounded run's test tool. The option never tuned toward the original: correct and beautiful is its only aim (Thomas, 12-14 09:08).
- **D-0368** (Thomas, 12-15): in the faithful mode a cutscene's every miss goes without the sky, both denoisers and the integrator (RESULT-36's fourth column, RESULT-37's rule); way back `rt-sky-cutscene-keep`; `rt-sky-cutscene-all-off` retired. Measured at the RT level (RESULT-37); the integrator's half unpictured (no faithful cutscene frame reached it, RESULT-42). The free mode keeps the traced sky; item (b), its double sky light, is open: at 31000010's holds 3, 5 and 6 (RT level, TAA and NRD) the traced sky is the green and the bulk, the cover's double a warm white of 13 to 36 % (I-0144 RESULT-43); Thomas's choice pending.

## Exposure, grading and post-processing

- **D-0263**, **D-0264**, **D-0280**, **D-0294** (the coordinator on Thomas's universal rule, then Thomas, 2026-11-09 to 11-16): the automatic exposure is on by default at half strength, with one target for the whole game (0.12, the original's darkest tenth, since D-0294; 0.20, its mean displayed level, before) and one adaptation law (Unreal's), never one target by area, and a lower bound of 1: it brightens only views darker than the target and leaves brighter ones at the zone's own exposure; test tools `no-auto-exposure.flag`, `rt-auto-exposure-full.flag`; D-0264's local lights' x2 replaced by D-0293, its physical terms test tools (`rt-local-physical-10/-50/-200.flag`).
- **D-0276** (Thomas, 2026-11-12/13): workstream 11's answers: HDR on his OLED; no chromatic-aberration row for the original colorimetry (a row for the Rekindled one, ER's slight aberration kept); light shafts rewritten once inside the new bloom, no bridge; half-strength auto exposure kept; AgX and ACES may be tone-map candidates; ER's data read locally only.
- **D-0285** (Thomas, 2026-11-15): the Rekindled look is the one after Elden Ring alone, beside the original, with ER's LUTs' midtone and shadow lift as a curve of ours (no AgX, no ACES offered); the original stays the default, the Rekindled look an option; the row is I-0138 tranche 7's.
- **D-0296** (Thomas, 2026-11-16): the Rekindled look is the vivid variant (D-0285's curve and lift, then a contrast to ER's grey median, a gentle vibrance sparing skin, a cool black); the original stays the default.
- **D-0297** (Thomas, 2026-11-17): the Rekindled look takes DS3's own vignette by area (the area's Vignette Power, the On/Off row kept); Elden Ring's vignette removed.
- **D-0344**, **D-0347** (12-07, 12-08): LUTs blended over the fade (off `no-grading-lut-blend`); built-in sets' sun as the original's (engine casters, GB1.z; off `no-rt-sun-builtin`); the same at the rays' hits by default (**D-0361**, 12-14; off `no-rt-hit-builtin`).

## The PT level

- **D-0342**, **D-0349** (Thomas, 12-07, 12-09): PT's default is I-0149's integrator, its cover traced and shadowed at the cover's dose; a PT frame it does not draw is the RT level's; the RT level unchanged; the replaced chain off, no adapters, its code removed apart; « pour l'instant », the dose the remedy. T6 is translucency; skin's traced SSS (T6c) only if a PT skin sheet shows the blur's errors.
- **D-0359** (Thomas, 12-13): the clear water (DS3's tint none, pure water's absorption x1) by default on the integrator's frames, way back `no-rt-path-water-clear`; the caustics on by default, from the local lights and spells as well as the sun (« de la magie peut éclairer l'eau »); way back `no-rt-path-caustics`; both reach main with I-0149 « Next » 7's caustics tranche (the pilot's sequencing), after its sheet with a light above the water (D-0359's own condition; I-0149 RESULT-14). The water's surface at the PT (T8s: one rippled normal scaled by 0.5, the water's Fresnel, the traced reflection, the lights' glints; DS3's surface stand-ins patched off) on by default since D-0363.
- **D-0363** (Thomas, 12-14): the water's surface traced at the PT level by default with the clear water (path_water's rippled normal, the water's Fresnel, the traced reflection and glints; DS3's surface stand-ins off); way back `no-rt-path-water-surface`.
- **D-0369** (Thomas, 12-15): the new water at the RT level by default (path_water on the RT level's frames: the clear water and its surface as at the PT level, t54 skipped; cutscenes keep DS3's water but under D-0364's free option); way back `no-rt-water-surface`.
- **D-0256** (Thomas, 2026-11-07): the PT level traces two path vertices by default, set in `rt-bounces.txt` beside the module (one digit, 1 to 4), like `rt-level.txt`, `rr-mode.txt`, `dlss-mode.txt`.

## Effects

- **D-0173**: the effect GX module reads a native effect display through 252 redirected sites; its GPU objects are native records.
- **D-0341** (Thomas, 12-06): effect cards default on at PT and RT (Reflections); off `no-rt-effects.flag`.
- **D-0185** *(to confirm)* (Opus, 2026-10-17): the classic FFX draws run the original's draw side captured at the GX context wrappers into draw records the D3D12 stage encodes; on by default (`no-ffx-draw.flag`); to be replaced family by family by D-0190.
- **D-0186** *(to confirm)* (Opus, 2026-10-17): the GXVfx GPU particles (E07) run their own simulation and draw against native GX contexts, on by default (`no-ffx-gpu.flag`); same replacement by D-0190.

## Menu views

- **D-0301** (Thomas, 2026-11-21): the menu views (portraits, equipment, creation) keep their raster lighting and take the original's environment region pass (their own region, GILM0010); nothing changes for a traced view.
- **D-0303** (Thomas, 2026-11-21): the Player menu views (creation, Face Detail, Status body) get their self-shadow from a traced ray in the direction of the original's ShadowParam Angle for the view's id; no shadow map brought back; Face and Prof views without shadow; the rest of their lighting raster (D-0301).
- **D-0305** (Thomas, 2026-11-22): the menu views take the native's own anti-aliasing, the TAA by default, DLSS or DLAA when the option selects them, none with the option off, as the main view; DS3's filter stays removed for them too (D-0278).
- **D-0306** (the E pilot under Thomas's delegation, 2026-11-22): the menu views' TAA reconstructs with exp(-8 d^2) (the main view's 2.29 unchanged) and restarts a history its collect resets from an unjittered frame taken as its own samples; no menu-own sharpening, his slider applies.

## The full control's replayed path gate (D-0230)

Its method in the LOG's texts; replaced before a merge by D-0227, still the full control's every three days. The next thread that runs the full control confirms each line from the LOG and the records.

- **D-0206** *(to confirm)* (Thomas, Opus, 2026-10-23): the gate's memory leg judges eight visits, the slope the median of the pairwise slopes (Theil-Sen) of visits 2 to 8, threshold 40 MB a visit; replaced by D-0227 in the LOG's text; the full control (D-0230) runs the gate with its memory leg again, so this method may still be the one used: to confirm.
- **D-0209** *(to confirm)* (Thomas, 2026-10-24): the gate is independent of the screen: one base per desktop mode, never mixed, limits relative to the frame period P (1.5 P, 2.04 P), display count from Intel's PresentMon; base required is the ASUS 1920x1080@60 alone (D-0218 replaced by D-0227); inconclusive below 3/4 of its windows or off 60 Hz (D-0208).
- **D-0213** *(to confirm)* (Thomas, 2026-10-25): replayed paths beyond Firelink are Ariandel (Epsilon), Archdragon Peak (Eta, own save copy), the Undead Settlement (Beta) and Lothric Castle (Beta, own copy), study bases outside the blocking gate; D-0211's preparation may add up to 1 s to a zone load.
- **D-0216** *(to confirm)* (the pilot's raise under D-0215, 2026-10-25): the gate's thresholds after the real mouse turn: ASUS display_late 22; OLED frames over 2.04 P 7, over 1.5 P 30, display_late 16; a threshold rises only when coherent (changed path or measure, never a regression), numbers in its own entry, named by `-AllowRaise`, reported to Thomas.
