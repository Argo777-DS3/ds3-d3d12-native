# I-0144 result, part: tranche 1, the occlusions first

One part of [I-0144's RESULT](RESULT.md), split by tranche under D-0343 (2026-12-07, lane A): the conclusion, the
evidence, the uncertainty and the artifacts stay in the index; the text below is moved unchanged.

## Tranche 1: the occlusions first

### Step 1: the original's occlusion terms against the traced frame's (static, 2026-11-25)

Tags: ASM (read by the pilot in the programme's disassembly), CODE (read in the native code), WORKER (a Sonnet reader's
report, the lines named, not re-read by the pilot), INFERRED.

The original's deferred chain has one screen-space occlusion (the SSAO target `t33`, 1280x720, bilateral and temporal) and two
baked masks (GB1.z: a lightmapped surface's `t26.a`, another surface's probe mask `ShLightMask.x`), composed with the sun's
shadow into the mask `t32` = (SSAO, 1, GB1.z, shadow) on a class-0 pixel (I-0141 tranche 31).

| # | The original's term | Its arithmetic | Natively on a traced frame | Status |
|---|---|---|---|---|
| 1 | The SSAO on the sun (light 0) | diffuse and specular × (1 + w0 × (t32.x − 1)), w0 = `FC_SsaoWeight.x` of the pixel's light set (ASM: `GXLightAcc_DDirLightShadowed1_ppo.asm` lines 177 to 186 and 221 to 222, `evidence/I-0125/artifacts/dxbc`); w0 by area 0 to 1, median 0.73: m30 0.70, m32 0.6, m40 0.75 (WORKER, the study's census) | the original's programme still runs with `t33` the neutral white (WORKER: `scene_pass_lighting.cpp:209`, `:419`, `:912`): the factor is 1 | **missing** |
| 2 | The SSAO on the sets' lights 1 to 3 | the same form with w1 to w3 (ASM, the same lines) | the lights themselves removed (D-0262) | void |
| 3 | The SSAO on every local light | diffuse and specular × t33.x, unweighted (ASM: `DPointLight1.asm` lines 157 to 158 and 180, `evidence/I-0122/artifacts/dxbc`; the spot and legacy programmes WORKER) | `rt_lights.hlsl` multiplies by nothing (CODE: its head comment, `shade` and `pt`) | **missing** |
| 4 | The SSAO on the diffuse ambient | GB4 × t32.x × t32.y (ASM: `GXLightDeferredAO_ppo.asm` lines 44 to 47) | GB4 black; the traced GI's own rays (CODE: `rt_reflect.hlsl` `gi`), origin 2 cm + 0.2 % of the distance toward the eye, TMin 1 cm (WORKER: `rt_scene.h:592`) | replaced by a traced answer (its small scale not measured) |
| 5 | The SSAO on the specular ambient | SpecularAcc × t32.x × t32.y (ASM: the same programme, lines 49 to 50) | the lobe's traced ray (CODE: `SpecularSample`); a sampled direction under the shading normal's plane takes the mirror direction, no test against the geometric surface: such a ray meets its own surface and brings its lit colour back (CODE: `rt_reflect.hlsl:472` to `:475`) | replaced; **no horizon term** |
| 6 | GB1.z on the sun | sun × t32.z (ASM: line 181) | kept on the G-buffer pixels; at the traced hits only under test bits (I-0141 tranches 29 and 30; Thomas's option 3, 2026-11-24) | kept (pixels), open (hits) |
| 7 | The sun's shadow | lerp(1 − `FC_ShadowColor`, 1, t32.w) (ASM: lines 178 to 180) | one traced ray, the original's cascade casters only (the entities' category 0x02; WORKER: `12_scene_collect.inc:2714`), no floor (D-0262) | replaced; the casters the original's |
| 8 | The local lights' shadows | the original shadows a few lights (at most 48 atlas items) | **the RT level, the default (WORKER: `rekindled_settings.h:50`): only those lights cast a ray**, the others pass through everything; at the hits every local light unshadowed (CODE: `rt_lights.hlsl` `shade`, `rt_reflect.hlsl` `HitLight`); the PT level: every light casts | as the original at the RT level: **no occlusion on most lights, and no SSAO left to dim them** |
| 9 | The forward rows' SSAO | their ambient and IBL specular × lerp(1, t33.x, `FC_SSAOParam.x`) (WORKER: I-0125 STUDY-R7-DS3-AMBIENT lines 123 to 136) | `t33` white | missing (weight and share not read) |

Reading: in the original the artists dimmed the direct light in the hollows through the SSAO, with a weight they set by
light set (0.6 to 0.75 of it on the sun in the zones Thomas named) and wholly on every torch, candle and placed light; R7c
(D-0251) removed the SSAO as a raster path whose traced equivalent is the GI, which is true of rows 4 and 5 only. Rows 1, 3
and 9 lost their occlusion with nothing in its place, and row 8 means that at the default level most local lights have no
occlusion of any kind. H1 of the CONTRACT is SUPPORTED statically; its weight in the picture (how dark the original's SSAO
is on sunlit stone and metal) is not measured: no before and after of the SSAO's removal exists (WORKER: I-0126 RESULT
« R7c »), and its parameters' values were never tabulated.

What the records already hold on the two symptoms (WORKER, I-0141 RESULT): 32000010 cut 2's excess (+8.1 of 255, the King's
metal) is the traced specular ambient (`evidence/I-0141/artifacts/tranche-35/t35-hold4-specular.png`, seen by the pilot: the
gold chest and the sword seen from below far brighter natively, the native without its specular ambient close to the
original); cuts 1 and 5's (+16) the sun at the traced hits, of which the lightmaps' `t26.a` takes 41 to 47 % (tranche 30).
Neither was read as an occlusion then; rows 5 and 6 are their candidates.

### Step 2: what the original's SSAO is (static, 2026-11-25)

Read by the pilot in `gxposteffect__ScreenSpaceAO2_WithNormal.ppo.asm` (`evidence/I-0068/queries/ssao/dxbc`, ASM) and in the
constants' producers the native had before R7c (`git show 3caed4296^:native/world/light_producers.cpp`: `AoKernelBase`,
`AoSsaoParam2`, CODE); the SSAO group's values by a Sonnet reader (WORKER: `evidence/I-0066/queries/gparam-all`).

- **It is a fine relief term, not an occlusion at the scale of a metre.** Eight kernel rows of 1.5 to 3 half-size texels
  (Ver2 Sample Offset 1.5 in `mapbase`, the record of the zones without a group of their own: m30, m33, m35, m40, m45;
  INFERRED from the key rule) times clamp(10 × height / 1080 / z, 0.2, 2): at 1920x1080, 6 to 12 pixels within 5 m, a constant
  world size of a few centimetres from 5 to 50 m (about 2 to 4 cm with the lens taken at tan 0.4, INFERRED: the lens not read),
  about a pixel beyond.
- **It reads the shading normal.** Each row takes the two samples p ± o, their surfaces' unit directions d from the pixel's,
  a = (sat(1 − d+·N) + sat(1 − d−·N)) / 2 with N the G-buffer's normal (the normal map's), and the row's term
  max(t+, t−)(1 − a²) + a², t the foreground's rejection (a sample a fifth nearer the eye). On a flat wall a tilted normal
  gives a = 1 − sin(tilt) |cos| / 2: **the term carves the normal maps' relief** as well as the real hollows. Then the
  distance fade (100 to 300 m in `mapbase`) and × AO Scale 1.2, saturated: a dead zone, then a darkening that reaches every
  light of rows 1, 3, 4, 5 and 9.
- Its mean on a frame: 0.92 at Firelink's spawn view in the native's own transcription of it (WORKER: I-0111 RESULT line 153);
  the original's own target was never saved.
- Consequence for the answer: **no ray gives this term** (the normal maps' relief is not in the rays' geometry; a cosine ray
  about a normal tilted by 30 degrees meets the flat wall 7 % of the time, (1 − cos) / 2, where the original's term gives
  0.71 before its scale and 0.86 after it, the pilot's arithmetic on the formula). The stone's and the armour's carved look under the sun and the fires was this term's; natively it is gone from the
  direct light, and the GI gives none in the shade either. H1 holds and names its term; H2's « the traced terms lose the
  small scale » holds for the same reason.

### The answers to build (the plan)

Each behind a test flag, with before and after stills beside the original at Thomas's witnesses (D-0268), none a default
before his eye:

1. **An occlusion term in the SSAO's place** (rows 1 and 3; row 9, the forward rows, not built: their `t33` stays white), two terms kept apart (`native/renderer/shaders/rt_ao.hlsl`):
   **the original's fine term itself**, transcribed, on the full-size depth, accumulated over frames (a screen-space term:
   said to Thomas as the one place where the original's picture cannot come from a ray), and **a traced term** at the scale
   the original never had (cosine rays over 0.6 m: the contacts, the large hollows), which is new depth, not fidelity.
   Written where the original's programmes and the native local lights read `t33`: the sun takes it by the area's authored
   weight, as in the original. Not physics (a direct light is dimmed only by its shadow): the original's authored modelling.
   The specular ambient with or without it (row 5), the fine term alone, the traced alone, both: variants of one held
   moment on the sheets.
   **Built** (step 3, below).
2. **Every local light casts at the RT level too** (row 8): at the pixels and at the hits.
3. **The specular rays' horizon** (row 5): a lobe direction under the geometric surface brings nothing.
4. The sun's casters (row 7) and GB1.z at the hits (row 6) stay I-0141's open question, taken after the three above.

### Step 3: the occlusion term's stage (a test tool, `rt-ao.flag`; commits `a17fd6b2f`, `1b575d8fa`)

The shader by the pilot, the C++ around it by an Opus worker on the pilot's specification, its diff read by the step reviews.

- `native/renderer/shaders/rt_ao.hlsl`: `trace` writes a history (R16G16B16A16_FLOAT: the fine term, the surface's distance, the
  frames accumulated, the traced term), reprojected by the camera's motion and kept by a distance test; `filter` writes the
  term (R8_UNORM): the fine term as accumulated, the traced one after a 5 × 5 cross-bilateral mean, by `mode`.
- The fine term: the original's loop on the full-size depth (the kernel rows two full-size pixels a half-size texel, a new
  rotation a pixel a frame in the place of the 64 × 64 tile, the accumulation in the place of its reprojection and bilateral
  upscale); Base scaled by the render height over 1080, the bounds by the render height over the output's; `mapbase`'s values
  by default (1.5, 1.2, 0, 10, 0.2, 2, 100, 200), **not yet the area's own record** (m32's variant file holds another: Sample
  Offset 4, Scale 1; WORKER).
- The traced term: 2 rays a pixel a frame, 0.6 m at most and a quarter of the pixel's distance, 24 frames.
- Consumers: the mask's x (the composite's `t33`), so the original's sun programme weighs it by the set's `FC_SsaoWeight`; the
  native local lights by their constant's slot (`rt_lights.hlsl` `shade` and `pt`: the diffuse with its translucency and the
  specular). `GXLightDeferredAO` reads the mask before the term enters it (the composite drawn a second time after pass 0),
  so the traced specular ambient takes none; under `rt-ao-spec.flag` it does (the original's whole behaviour, for the sheets).
- Test tooling: `rt-ao.txt` (15 numbers beside the module); four live variant bits of `witness-variant.txt`, accepted only
  with the flag: 131072 the term not consumed, 262144 the specular variant, 524288 the fine term out, 1048576 the traced term
  out; `Run-AlphaCast.ps1` and `Run-StartupTrace.ps1` opened to the flags and the bits (the runner's bit mask 128511 to
  2094591, its pattern's values to seven digits: tooling changes, stated here, D-0268).
- **The first run's fault** (`i144-t1a-s1-nat`, build `a17fd6b2f`, 14:47 to 14:50): the game closed at the first world frames
  on the debug layer (« Resource state PIXEL_SHADER_RESOURCE … invalid for use as a render target »; the dump and report in
  the run's `crashes/`). Cause (the worker's reading, the fix's step review pending): the two ping-pong histories were declared
  to the frame graph by index while the pass wrote the one its parity picked; a cached plan, keyed by declaration slot, made
  the other one a render target. Fixed (`1b575d8fa`): declared by role (write, read). The first step review had read that
  path and held it: a class of fault a reading did not catch and one run did.
- **Step review** of `a83d0d001..a17fd6b2f` (a fresh Opus, the diff, the goal and ten criteria): no High. M1: the fine term's
  bounds scaled by height / 1080 where the former stage scaled them by the render-to-output ratio: fixed (`fine_pixel`). L1 the
  pass's random salt shared with the probes' and the cache's: its own range (0x6000). L2 the velocity branch never taken (the
  rows are drawn before the lighting on NRD's frames only): the comment says so; **left: a moving body's pixels reuse the
  place the camera's motion gives, kept by the distance test alone (a contact's trail behind a walking character, up to 24
  frames), to settle before the term is anything but a test tool**. L3 two departures of the fine term stated in the file. L4
  three comments false with the flag on: rewritten. L5 the variant bits accepted without the flag: refused then. Left: L6 (the
  targets kept for the session after a failure of the stage: memory only, a test tool), L7 (the second composite decodes GB1
  again: an R-only write, when the term is a default).

- **Step review of the fix** (`a17fd6b2f..1b575d8fa`): no High, no Medium; the declarations by role hold for every state that
  shares a plan key. Six Lows (the idle reason overwritten after a failure; an unreachable branch; comments; the dead velocity
  path; the salt comment), answered in the next code step.

### Step 4: the first captures (2026-11-25, 15:21 to 15:52, build `1b575d8fa`, the ASUS, 1920x1080)

Seven runs without a fault (`evidence/I-0066/artifacts/i144-t1b-*`; their logs in `evidence/I-0144/artifacts/runs/`), the
module's defaults (the RT level, no DLSS: NRD's frames, the TAA), by a Sonnet runner on the pilot's plan; in each native run
the five variants switched live at one held moment (the cutscenes' holds frozen; the play views not frozen: their mist and
animation move between stills). Stills, sheets and levels: `evidence/I-0144/artifacts/tranche-1/` (`s1` to `s5`,
`planche-*.png` the sheets given to Thomas, `levels.tsv` the frames, `regions.tsv` the regions). Luma means of 255, ffmpeg
signalstats on the full-size stills (the regions: its crop filter). The regions' first numbers here were read on the tiles
of a crop sheet, about 1.1 times these and not by a constant: replaced after the final review (M4).

| Where | Region | Original | Native today | Fine term | Traced term | Both | Both, the specular too |
|---|---|---|---|---|---|---|---|
| 34010010 hold p95 | the balustrade (640 × 400 at 0, 660) | 55.0 | 65.5 | 63.8 | 59.4 | 58.1 | 57.2 |
| 34010010 hold p95 | the frame | 45.8 | 47.8 | 46.4 | 45.1 | 44.0 | 43.2 |
| 32000010 hold p45 | the King's chest (480 × 360 at 560, 500) | 59.1 | 75.2 | 74.4 | 73.7 | 73.0 | 68.2 |
| 32000010 hold p45 | the frame | 67.0 | 69.1 | 68.9 | 68.6 | 68.5 | 67.2 |
| Firelink's bonfire view | the frame | 51.5 | 47.7 | 46.4 | 45.6 | 44.7 | 44.2 |

The 32000010 original is I-0141's (`i141-t35sky-orig1`, the same flags and hold; its frame a little off the native's in
pose). Archdragon Peak's two views (`s3`, `s4`): the Reference run's stills show another place and pose than the native's
(both journals say the teleports applied): **not comparable**, no number taken from them; their natives alone show the
variants.

Reading (the pilot's eye on the full-size crops, then the numbers):

- **The balustrade (Thomas's witness of I-0138, « L'original a de meilleurs contrastes »): the missing occlusion is most of
  it.** The gaps between the balusters and the floor behind them are lit natively and dark in the original; the traced term
  takes 6.2 of the region's 10.5 excess, both terms 7.4. What stays: the floor behind the rail still lit (INFERRED: a local
  light that casts no shadow at the RT level, row 8; the next step tells).
- **The King's metal (I-0141's cut 2): the occlusion is not the cause's larger part** (this step's values, `mapbase`'s;
  withdrawn in step 6). On the direct light alone the terms take 2.2 of the chest's 16.1 excess; laid on the specular
  ambient too, 6.9 (43 %). The rest is the traced specular
  ambient's own level and sharpness against the original's cube (the chest still yellower and more mirror-like by eye). So
  Thomas's « one cause » holds for the contrast of the lit hollows, not for the metal's reflections.
- **Firelink: the terms darken a picture already darker than the original's** (47.7 against 51.5 before them): what is missing
  there is the ambient (the back walls blue-grey and the player's back pale and modelled in the original, near black
  natively): tranche 2's, as the study says. The occlusion cannot be judged alone in such a place.
- The fine term alone moves little in these views (0.8 on the chest, 1.7 on the balustrade); its relief is to be judged on stone under
  the sun at full size, and with the area's own record (step 5).

### Step 5: round 2 (commit `e7d7bddc2`; the same worker on the pilot's specification)

- `rt-local-cast.flag`: every local light casts at the RT level. The pixels: on RR's frames the PT level's `pt` programme; on
  the others `shade` under a « cast » mark (the lights the original shadowed whole, the four strongest others a sharp ray
  each, the rest unshadowed); the hits: `HitLight`'s PT branch under `RT_REFLECT_LOCAL_CAST` (one chosen light and its ray).
- `rt-spec-horizon.flag`: a lobe direction that does not leave the pixel's geometric surface (its normal from the depth)
  brings nothing (`RT_REFLECT_SPEC_HORIZON`).
- The fine term's eight values from the engine's own SSAO record of the main view (the read restored from the former stage,
  `Banks::SsaoAt` and the record's words; no pass of it), `rt-ao.txt`'s given values winning; the periodic row shows them.
- The second step review's Lows answered (the idle reason, the unreachable branch, the comments, the velocity path removed).
- Live variant bits: 2097152 the cast off, 4194304 the horizon off (the runner's mask to 8386047).

### Step 6: round 2's captures (2026-11-25, 16:25 to 16:43, build `e7d7bddc2`)

Four native runs without a fault (`i144-t1c-*`), the same holds and views, the three flags on, the variants live; stills
and levels in `evidence/I-0144/artifacts/tranche-1/round2/` (`planche2-*.png` the sheets given to Thomas). The originals are
step 4's. The same reader as step 4's table (`regions.tsv`, `round2/levels.tsv`). **The columns are cumulative**: each adds a
lever to the one before, the last has every lever on; the occlusion with the specular variant but without the cast and the
horizon was not taken.

| Where, region | Original | Native today | Occlusion | Cast | Occlusion + cast | + horizon | + the term on the specular |
|---|---|---|---|---|---|---|---|
| 34010010 p95, the balustrade | 55.0 | 65.0 | 57.6 | 64.6 | 57.2 | 56.8 | 55.9 |
| 32000010 p45, the King's chest | 59.1 | 73.8 | 70.8 | 74.0 | 70.9 | 69.6 | 63.3 |
| Firelink, the frame | 51.5 | 47.7 | 44.6 | 47.7 | 44.5 | 44.4 | |
| 34010010 p95, the frame | 45.8 | 47.8 | 44.1 | 46.4 | 43.1 | 42.8 | 42.1 |
| 32000010 p45, the frame | 67.0 | 68.8 | 68.0 | 68.8 | 68.0 | 67.5 | 65.8 |

- **The frames overshoot.** With every lever on, 34010010's frame is at 42.1 for the original's 45.8 (47.8 today) and
  32000010's at 65.8 for 67.0: the regions reach the original's level while the frame goes under it. The term darkens more
  than the original's does over the whole picture (the traced term is not the original's; the fine one is laid at full size
  where the original's is half-size and blurred): its strength is to be set on sheets, not taken as it is.

- **The area's own record matters.** 32000010 runs with Sample Offset 4, Scale 1, no near fade (the row's `fine` words:
  4, 1, 0, 10, 0.2, 2, 3800, 200) where step 4 took `mapbase`'s 1.5 and 1.2: the fine term is wider and has no dead zone there.
  The balustrade's cutscene, Firelink and Archdragon Peak in play run `mapbase`'s.
- **The King's metal: with the area's record and every lever on, the chest is at 63.3 for the original's 59.1 and today's
  73.8: 71 % of the excess** (the occlusion term 3.0, the horizon 1.3, the term on the specular ambient 6.4) (step 4's « 43 % » was `mapbase`'s values there: its
  reading, « the occlusion is not the larger part », is **withdrawn**). The pilot's eye on the sheet: the wrinkles' dark
  hollows are back, the gold still a little lighter and yellower. Which of the two terms does it on the specular is not
  separated (the fine one is the original's; the traced one lays the scene's geometry a second time on rays that already
  met it: to split before any default).
- **The balustrade: 55.9 for 55.0** with every lever on; the occlusion term alone takes 7.4 of the 10.0.
- **The horizon** takes 1.3 on the chest, 0.4 on the balustrade: small, in the right direction.
- **The local lights' cast changes almost nothing on the regions** (0.4 on the balustrade, nothing on the chest, nothing
  at Firelink's frame to two decimals) **but 1.4 on 34010010's frame** (47.8 to 46.4; 44.1 to 43.1 over the occlusion): it
  acts somewhere in that picture, not looked at. INFERRED cause of its small effect, to verify: the local lights' rays query the instances the original marked as local shadow
  casters (`RtMaskLocal`, the entities' category 0x04), not the walls and floors; a light then still passes through the
  map. If so, « every light casts » needs « every surface occludes », and with it each fixture's own housing (a lantern's
  cage around its light): tranche 3's and 4's families, not a mask flipped blind.
- Firelink: as step 4 (the terms darken a view already under the original's level; the ambient is tranche 2's).
- **Noise** (the integrity review's reading of the same files): within one run the same variant taken twice differs by at
  most 0.11 on a region and 0.03 on a frame; across runs today's native on the same frozen hold differs by 0.6 (the
  balustrade) to 1.3 (the chest), and the 32000010 original over three runs by 0.9. The levers' steps of 0.4 or more inside
  one run are real; « 55.9 for 55.0 » is within the noise across runs. « Native today » is the all-off variant of a flagged
  run, not a run without flags (it agrees with I-0141's native of the same hold: the chest 74.9).
- **The builds run are not the final tree.** Steps 4 and 6 ran `1b575d8fa` and `e7d7bddc2`; the later answers were built
  with their unit tests and, but for the last tree's one flagged run (« Reviews at the merge »), not run live.

**Tranche 1's answer to Thomas's question** (« a missing occlusion, the possible one cause of the strong sun and metal
reflections »): a missing occlusion, yes; the one cause, not shown (the Conclusion). The levers close the two regions' gaps
in level, the balustrade's mostly by the traced term, which is new, and with a darker frame than the original's. Not measured:
the sun on stone in play (Archdragon Peak's originals not comparable), the forward rows (row 9), the PT level, DLSS and Ray
Reconstruction frames. Proposed to Thomas (not decided): the term a default together with tranche 2's ambient, since alone
it darkens the places the missing ambient already leaves too dark.

- **Step review of round 2** (`1b575d8fa..e7d7bddc2`, the code): no High. M1: the record's path of the fine term had no
  bounds and its products were unchecked (a stale strength could put an infinite scale in the constants): refused and counted,
  with the file parser's bounds. L1 the cast made the hits ignore the « no local » share bit at the RT level: honoured. L2 the
  cast's and the horizon's variant bits read live in several passes of one frame: latched once a frame. L3 a refused `pt`
  pipeline lost the cast on RR's frames: the mark always set. L5 the water's target, which no denoiser serves, took the
  sampled local light: exempted. L6 and L4 comments (the lights past the fourth are not « small by construction »: their sum
  is unbounded and the cut can change from one pixel to the next; the salts' ranges). L7 the periodic row's first values.
  **Left**: L8 (the record looked up each frame, as the former stage did); the cache's bounce salts repeating for a list of
  770 lights or more, now reachable at the RT level under the cast flag (a test tool; to space before any default).
  Its answer to the pilot's factual question: `RtMaskLocal` is the entity's category bit 0x04 alone
  (`12_scene_collect.inc:2713` to `:2719`; `rt_scene.cpp:226` to `:238` only removes it): a wall or a floor stops a local
  light's ray only if the original drew that piece into the local lights' shadow faces (some stairs do, I-0106 RESULT line
  103); how many do is not counted: step 6's cause stays INFERRED.

- **Step review of those answers** (`e7d7bddc2..3cf491f83`): no High. M1 a header comment still told the former rule of the
  cast bit: reworded. L1 the record refused for the file's own inverted Min and Max, which the parser accepted: the parser
  refuses the pair, the record's pair is checked only where it is used. L2 the refusals' tests completed. L3 a lock taken in a
  `noexcept` start without a guard. L4 the water's exemption's reason made exact: **the reflections' pass also reaches the
  picture without a denoiser on a traced frame that neither Ray Reconstruction nor NRD serves, and keeps the cast's
  one-light pick there (noise): a limit of the test tool, left, stated in the code.** These last answers (the commit after
  `3cf491f83`) are read by the final review on the final tree, no step review of their own.

### Reviews at the merge (tranche 1)

**The final review** (a fresh Opus at xhigh, `main...1044c2721`, the diff, the CONTRACT and eight criteria): no High; the
plan keys, the declarations by role, the barriers, the lifetimes, « nothing changes without a flag », the fine term against
its disassembly, the consumers, the runners and round 2's numbers held. Four Mediums, eight Lows:

- M1 (code): a view whose SSAO the original does not draw (the options' quality byte clear, or a strength of 0 or less)
  took `mapbase`'s defaults natively. **Fixed**: the record's read has a third outcome, « off » (the former stage's own
  condition, `CollectNativeAoInputs` and `PlanAo` at `3caed4296^`): the fine term is then 1 unless `rt-ao.txt` gave its
  Sample Offset; counted apart in the periodic row.
- M2 (records): « tranche 1 done » was more than the evidence: the ambient's witness the CONTRACT named was not made, row 9
  not built, Thomas's judgement pending. **Answered**: the tranche is « built, his judgement pending » in STATE, ROADMAP and
  the index; the witness deferred to tranche 2 with its reason, row 9 said not built (the Conclusion); the decision in
  STATE's list for Thomas.
- M3 (records): « two witnesses at the original's level » overstated (the chest at 71 % of its excess; the numbers those of
  every lever on, not of the SSAO alone; the frames' means left out). **Answered**: the Conclusion, step 6's table (the
  frames' rows, « the frames overshoot »), the attribution by lever.
- M4 (records): step 4's region numbers came from the tiles of a crop sheet, not from the stills as written, and the note
  on the two chains was inverted. **Answered**: every region read again on the full-size stills by one chain
  (`regions.tsv`), step 4's table and sentences rewritten, the note removed; the message to Thomas that carried the first
  numbers corrected in the thread.
- L1 the artifacts' list, L2 `status.json`'s date: done. L3 two comments false under the specular variant, L4 the removed
  velocity path's padding still named and asserted, L6 a one-sided inverted Min or Max accepted from `rt-ao.txt`: fixed.
  L7 Thomas's split recorded in the Conclusion with what goes beyond it. L8 the index's row order: done.
- **Left**: L5, the twin shader helpers (`ReflectPlaneNormal` beside `RtPlaneNormal`, `AoEyeAt` a third eye
  reconstruction): each reads its own pass's constants block, as the earlier twins `RtEyeAt` and `PixelSurface` did before
  this branch; one shared include is a change of three shaders, for workstream 16's cleanup.

**The fix's step review** (`1044c2721..346a3d3cf`): no High. M1: on an « off » frame the fine term faded to 1 through the
history instead of being 1 at once: the lane is written 1 on such a frame and the history restarts when the outcome changes
(the commit after `346a3d3cf`, read by the pilot: a shader line and the restart). Five comment and message points: done.

**The integrity review** (`main...346a3d3cf`, the RESULT as claims against the evidence): the judge's changes all stated and
none weakening; no test weakened; no scene's special case; « no default changed » held; every table cell and every
arithmetic matched the files; the comparisons' moments held or were declared not comparable. Its findings:

- **H1: the headline credited the original's SSAO with gains the table gives mostly to the new traced term** (the balustrade:
  the fine term 1.7 of 10.5, the traced 6.2). **Answered**: the Conclusion and the tranche's answer rewritten; said to Thomas
  in the thread (2026-11-25 18:24, the message that corrects those of 16:05 and 16:50).
- M1: « at the original's level » came largely from dimming the whole frame; the region against its frame closes by 42 %
  (the balustrade) and 59 % (the chest); the intermediate targets the CONTRACT expected were not taken. **Answered**: the
  Conclusion states all three.
- L1 a stale figure, L2 the cast's 1.4 on 34010010's frame left out of the text, L3 no noise figure, L5 the final tree not
  run live, L6 the corrected message without a reference: answered in steps 4 and 6 and above.
- L4, stated here: `rt_scene_test.cpp`'s local lights test now leaves the constants' fifth word at « none » and reads it into a
  local (the same checks as before); the journal counter `rt_pt_frames_` counts the PT level's frames only (unchanged without
  `rt-local-cast.flag`); no test runs the local lights' shader with a term bound (nothing GPU in the unit tests).

**The final tree's control run** (`i144-t1g-s2-nat`, build `663973ef4`, 2026-11-25 18:35 to 18:40, the three flags on, the
six variants at 34010010's hold): no fault, the stage's frames counted, `off` 0 and `defaults` 0, the six variants parsed; the
balustrade 65.3, 57.9, 64.8, 57.5, 57.1, 56.2 in the variants' order (step 6's 65.0, 57.6, 64.6, 57.2, 56.8, 55.9: within the
noise across runs). Its `native_pass_refusals` row is `main`'s for that cutscene (I-0138's run of it holds the same gates).

**The merge** (2026-11-25): `main` `97a7c6282`; the launcher's module rebuilt from it (195 test lines PASS, none FAIL; its log
`evidence/I-0144/artifacts/build-launcher-97a7c6282.log`); the start check `start-97a7c6282` passed (to the world in 4.8 s, no
refusal, no failure, the save restored); the disk rotation after it (1,762 files, 0.9 GB; 446.5 GB free).

### Step 7: the shares by region, the original with and without its SSAO (2026-11-26, a fresh thread)

**The question** tranche 1 left (the integrity review's M1): is each witness's excess a missing occlusion, or a plain
difference of level in one term? **The method**, no new code: the shares switched live at the two frozen holds in both modes
(`witness-variant.txt`, I-0141 tranches 26 and 27: 3 the cutscene's fill lights and the glare, 32 the diffuse ambient, 64 the
specular ambient, 99 the four), the original run a second time with the game's own SSAO option off (`SSAO=DISABLE`, D-0166),
and the native's two terms switched one by one (`rt-ao.flag`). The chain `Run-I144Shares.ps1`, the reader
`Read-I144Shares.py` (tranche 1's chain: crop and signalstats on the full-size stills; the luma mean of 255).

**The runs** (OBSERVED; build `build-t1g`, commit `663973ef4`; the ASUS in a 1920x1080 window, offline, no measure, each
restored by hash; `hold-world-freeze` and `hold-sky-time`; logs `evidence/I-0144/artifacts/tranche-1/shares/runs-t1h.log`
and `runs-t1h-b.log`, tables `balustrade-t1h.tsv`, `king-t1h.tsv`, `king-kept-runs.tsv` and their summaries beside):
00:53 to 01:06 `i144-t1h-s2-orig`, `-orig-noao`, `-orig-noshadow` (34010010 hold p95), then 01:14 to 01:35 `i144-t1h-s2-nat`,
`-s2-nat-ao`, `i144-t1h-s1-orig`, `-s1-orig-noao`, `-s1-nat-ao` (32000010 hold p45). The King's native shares are I-0141's kept
run `i141-t27sc-nat` (the build of 2026-11-23, the same hold frozen; its base 74.84 for today's 74.82). Each base is the mean
of the hold's base shots (the originals' range 0.00, the natives' 0.11 at most on a region; the King's original repeats
tranche 27's to 0.5). **The first chain stopped itself** (the script's rule, D-0116) after `-orig-noshadow`: an access
violation inside `DarkSoulsIII.exe` (+0xF14C52, a game thread) at the close of that Reference run, after its last picture;
the `reference_heap_corruption` row is in every Reference run's journal at the close, this one faulted on top of it
(`crashes/startup-crash1.txt`); whether the shadows' option has a part is not known (one run). The option was dropped from
the resumed chain (the King's hold has no shadows-off run). The originals' SSAO level in the « on » runs is Thomas's own
option, not read.

| 34010010 hold p95 (cut 4, frame 276.55), the balustrade (640 × 400 at 0, 660) | Original | Original, SSAO off | Original, shadows off | Native (`main`) |
|---|---|---|---|---|
| base | 55.50 | 56.51 | 56.00 | 65.72 |
| without the fill lights and the glare (3) | 39.01 | 39.36 | 39.46 | 46.54 |
| without the diffuse ambient (32) | 55.50 | 56.51 | 56.00 | 57.94 |
| without the specular ambient (64) | 53.88 | 54.76 | 54.37 | 61.83 |
| without the four (99) | 37.56 | 37.76 | 38.01 | 38.01 |
| the frame, base | 45.81 | 47.56 | 46.05 | 48.06 |
| the frame, without the four | 35.99 | 36.88 | 36.20 | 31.17 |

| 32000010 hold p45, the King's chest (480 × 360 at 560, 500) | Original | Original, SSAO off | Native (`i141-t27sc-nat`) |
|---|---|---|---|
| base | 58.36 | 64.28 | 74.84 |
| without the fill lights and the glare (3) | 31.90 | 37.12 | 38.95 |
| without the diffuse ambient (32) | 58.10 | 63.97 | 73.11 |
| without the specular ambient (64) | 44.75 | 48.08 | 52.13 |
| without the four (99) | 4.91 | 5.96 | 6.97 |
| the frame, base | 66.98 | 68.32 | 68.95 |
| the frame, without the four | 41.52 | 41.56 | 36.25 |

| The native's terms (`rt-ao.flag`, live) | Not consumed | Fine alone | Fine alone, the specular too | Traced alone | Both | Both, the specular too |
|---|---|---|---|---|---|---|
| the balustrade | 65.05 | 63.32 | 63.08 | 58.90 | 57.67 | 56.73 |
| 34010010's frame | 47.65 | 46.26 | 45.93 | 45.00 | 43.91 | 43.11 |
| the King's chest (the area's own record: 4, 1, 0, 10, 0.2, 2, 3800, 200) | 74.82 | 72.81 | 68.24 | 73.30 | 71.85 | 65.00 |
| 32000010's frame | 68.91 | 68.40 | 67.34 | 68.45 | 68.06 | 66.21 |

Reading (the shares are differences of displayed luma: after the tone curve they do not add up, and a share grows with the
level under it):

- **The original's own SSAO is now measured by region** (OBSERVED): it takes 1.0 on the balustrade (56.51 to 55.50; 1.75 on
  that frame) and 5.9 on the King's chest (64.28 to 58.36; 1.3 on that frame). Of the native's excess, 10.2 and 16.5, that is
  a tenth and about a third. H1 holds (an occlusion is missing) and is **not the one cause** at either witness.
- **The fine term is a fair transcription, about twice the original's on the balustrade** (OBSERVED): alone and laid on the specular ambient too, which is the original's
  whole behaviour (rows 1, 3 and 5), it takes 2.0 on the balustrade and 6.6 on the chest for the original's 1.0 and 5.9, and
  1.7 and 1.6 on the frames for 1.75 and 1.3. Without the specular it takes 2.0 of the chest's 6.6 only: most of the
  original's SSAO on the King's metal fell on the specular ambient.
- **The traced term is not the original's and reaches the level by another light** (OBSERVED): 6.2 on the balustrade, where
  the original's SSAO takes 1.0. Tranche 1's « 55.9 for 55.0 » was that term (and « 63.3 for 59.1 » the fine term on the
  specular plus the traced one): new depth to judge by eye, not fidelity.
- **The balustrade's rest is the ambient, not the direct light** (OBSERVED, its reach INFERRED): with the four shares out
  the two modes are level, 38.0 and 37.6, and the native's traced diffuse ambient alone brings 7.8 where the original's
  switch shows 0.00. But the original's bit 32 clears the instances' SH only: a lightmapped map piece's baked ambient (its
  `t26` colour by `FC_DominantRgbScale`, I-0141 `t27-original-ambient-reading.md`, a route left OPEN there) stays in every
  variant, the last included. So the native's direct light alone equals the original's direct light **plus** its baked
  ambient there, and the traced ambient comes on top; how the 37.6 splits is not known. On the frame the same sum is the
  other way (31.2 natively for 36.0): against its frame the region is 22 % above natively and 4 % in the original, in the
  direct light already. The game's shadow option moves the region by 0.5: its dark gaps are not the cascades' (the baked
  `t26.a`, row 6, stays under that option; INFERRED).
- **The chest's rest arrives with the fill lights** (OBSERVED, its cause INFERRED): the SSAO out of the original and the fills
  and the glare out of both, the modes are at 37.1 and 39.0; with the fills in, at 64.3 and 74.8. The same lights with the
  same programme give 27.2 there and 35.9 here. Candidates, none measured at this hold: the fills seen by the traced
  reflections and the GI (the hits are lit by the sets' lights 1 to 3; share bit 128 takes them out of the hits alone), the
  glare (4.2 natively for 2.3 in I-0141's unfrozen runs, `king-kept-runs-summary.txt`).

**What this changes.** The fine term alone, on the direct light and the specular ambient, is the faithful one (the
original's behaviour, within 1 of it at both witnesses: 2.0 for 1.0 on the balustrade, twice it, 6.6 for 5.9 on the chest); Thomas chose the traced term as the default all the same
(no raster, 2026-11-26, the Conclusion). The two witnesses' larger parts go to tranche 2 (the ambient) and to the cutscenes' fills (tranche 6, D-0279):
not occlusions.

**Next** (the first two without code; (1) done at step 9's run): (1) one native run a hold with the hits' bits by region (128 the fills out of the
hits, 256 the sun, 16 the local lights, 4 and 8 the sky and the cache, 1 and 2 apart, frozen): whether the chest's 10 is
the fills in the reflections, and whose bounce the balustrade's 7.8 is; (2) the same shares at a play view under the sun
(no cutscene fills), once a pair is comparable (D-0299); (3) a Reference bit that clears the lightmapped pieces' baked
ambient (the writer of `FC_DominantRgbScale` or the buffer at the draw's hook), to split the original's 37.6.

### Step 8: the occlusion's keys in play (test tooling, commits `32415c67d`, `5aa8bd6e0`; built, reviewed, not run)

Thomas's yes (2026-11-25 23:37 UTC, the project chat) to a key that switches the occlusion while playing. An Opus worker on
the pilot's specification, its diff read by the pilot: `rt-ao-keys.flag` beside the module, taken only with `rt-ao.flag` and
outside a bounded run (`FollowRtAoKeys`, called from BeginFrame beside the variant file's reader; the renderer latches the
four bits once a frame, `RtAoFrame`): **Insert** the term consumed or not (it starts consumed), Shift+Insert the next term
(both, the fine alone, the traced alone), Ctrl+Insert the specular ambient too; a journal row (`native_rt_ao_keys`), a beep
(high on or the next term, low off, middle no visible effect: the term off, the specular already forced by `rt-ao-spec.flag`,
or the term failed) and a label at the top right (the term and the specular state, « Occlusion failed » once the renderer
dropped the term). The test launcher's `-OcclusionKeys` places the two flags (`tools/Launch-DS3-DX12-Test.ps1`,
[USAGE](../I-0089-test-tools/USAGE.md)). Builds `build-t1h` (`32415c67d`) and `build-t1i` (`5aa8bd6e0`), through the thread's
cache, unit tests passed.

**Step review** (a fresh Opus, the diff, the goal and the criteria): **H1** F10 is Windows' menu key: in the windowed mode
(`WS_SYSMENU`, I-0076) its release enters the menu loop, which DS3's window procedure answers with its modal-loop timer
(I-0068 DISPLAY-SWAPCHAIN-NATIVE §4.2): fixed, the key is Insert (no system meaning, no other test tool on it). Lows: L1 the
label said « on » after the term failed (fixed: « failed »); L2 no feedback for a selection changed while the term is off
(fixed: shown, the middle beep); L3 the longest label's width (shortened to 57 characters, about 3 % wider than the longest
tone-look label by an estimate, inside the box; a still to look at); L4 the term's state read across threads without
ordering (fixed: `renderer.rt_ao` by acquire); L5 the reader's `--hold 1` took holds 10 to 19, a run without a base shot
crashed, ffmpeg with a window (fixed). The fixes' review (the same reviewer): no High or Medium; L1 this paragraph (written);
L3 Shift with the numpad's 0 under NumLock reaches the module as a bare Insert and turns the term off (left: USAGE says the
main Insert key); L4 a term failed before the keys' first poll leaves them silent (left: needs `RtAoFrame` to fail before the
first BeginFrame that sees the term on; the row « the keys wait » shows it). Not checked: a binding Thomas gave Insert in the
game's own key settings.

**Not run** (said plainly): the keys work only in a play session (the test launcher), never in a runner's bounded run, so no
runner of the project can press them; they are left to Thomas's hands in play. The merge's start check runs the module
without these flags.

### Step 9: the traced occlusion by default at the RT level (D-0308; commits `6af6cbfe8`, `3b15f37a9`)

Thomas's choice (the Conclusion; D-0308). **Built**: with the rays and no flag, the term is on at startup as the **traced term
alone** (`filter` keeps it, `trace` computes no fine term: Sample Offset 0, the area's SSAO record neither collected nor read),
laid on the direct light (the sun's composite, every native local light) and on the specular ambient (the spec variant on by
default: the original's places for its SSAO); **never at the PT level** (`RtAoFrame` idle « PT level », each source's own
shadow there); `no-rt-ao.flag` the frame as before, for a runner's A/B (the play launcher places no flag; `rt-ao.flag` wins
over it, the startup row's `"test"` says so); `rt-ao.flag` keeps tranche 1's test tools as they were (both terms, the PT level
served, `rt-ao-spec.flag`, `rt-ao.txt`, the keys). Step 7's baseline run (`Run-I144Shares.ps1`'s `-nat`) now takes
`no-rt-ao` to keep the frame it measured. Builds `build-t1j` (`6af6cbfe8`) and `build-t1k` (`3b15f37a9`). Its GPU cost (two rays
a pixel, 24 frames of history) is not measured.

**Step review** (a fresh Opus): no High; **M1** under `rt-ao.flag` the « traced alone » bit (524288, Shift+Insert) stopped the
fine term's computation and restarted the history, not tranche 1's behaviour (fixed: the computation follows the flag, fixed at
startup, never the frame's mode); L1 the area's record still read every frame by default for values never used, the row's
values not the frame's (fixed); L2 stale comments (fixed); L3 `rt-ao.flag` over `no-rt-ao.flag` unsaid (said); L4 step 7's
baseline run would no longer reproduce (fixed).

The fixes' review (the same reviewer): no High; M1 `Run-I144Default.ps1`'s ten variants of 2.5 s did not fit a hold's 30 s
(Run-AlphaCast's budget: it would have thrown before launching; fixed before the run: seven of 2 s); L1 and L2 comments in
`rt_ao.hlsl` and the `native_rt_ao` row (fixed). Build `build-t1l` (`904a0fed2`), unit tests passed; the final tree's build
after the merge's reviews is `build-t1n` (`ed3549ee0`, 195 test lines PASS, none FAIL).

**The run** (OBSERVED; 2026-11-26 02:20 to 02:29, build `build-t1j` (`6af6cbfe8`: the default path as merged, the area's record
still read for nothing), the ASUS in a 1920x1080 window, offline, no measure, restored by hash, `hold-world-freeze` and
`hold-sky-time`; `Run-I144Default.ps1`, log `evidence/I-0144/artifacts/tranche-1/shares/runs-t1j.log`, tables
`balustrade-t1j.tsv`, `king-t1j.tsv` and their summaries; runs `evidence/I-0066/artifacts/i144-t1j-s2-nat`, `-s1-nat`; both
clean, the startup row `"test":false,"spec":true`, the term encoded on 9743 and 8613 frames, idle ""). The default against the
term not consumed (131072: the frame as before D-0308), with step 7's original beside it:

| Luma mean (of 255) | Original | Before (term off) | D-0308's default |
|---|---|---|---|
| 34010010 p95, the balustrade | 55.50 | 65.87 | 58.98 |
| 34010010 p95, the frame | 45.81 | 48.02 | 44.81 |
| 32000010 p45, the King's chest | 58.36 | 74.30 | 69.84 |
| 32000010 p45, the frame | 66.98 | 68.75 | 67.33 |

The sheet (the original, before, after; each row one hold, the same scene frame in both modes, D-0299):
`evidence/I-0144/artifacts/tranche-1/default-t1j/original-before-after.png`. The balustrade's excess closes by two thirds
(10.4 to 3.5) and its frame falls 1.0 under the original's; the chest's by a quarter (15.9 to 11.5). These are the shipped
default's numbers (the traced term with the specular ambient): 34010010's frame 48.02 to 44.81, more than D-0308's record of the
traced term without the specular (47.65 to 45.00).

**Step 7's « Next » (1), the hits' bits by region, the default on** (OBSERVED; the share = base minus the variant):

| Share | 128 the fills out of the hits | 256 the sun out of the hits | 16 the hits' local lights | 8 the cache's ambient | 4 the sky misses |
|---|---|---|---|---|---|
| the balustrade | 0.53 | 5.19 | 5.69 | 1.80 | 0.17 |
| the King's chest | 5.50 | 1.80 | 0.07 | 0.70 | -0.01 |

Reading: the bits 16, 128 and 256 take the local lights, the fills and the sun out of the hits of the GI rays, of the
NRD-denoised reflections (this run: TAA, no RR) and of the cache's update, not of the diffuse bounce alone (`01_state.inc`'s
bits): the shares are OBSERVED; their sum on the balustrade (10.9) exceeds step 7's 7.8 of diffuse ambient (measured with the
term off), so the reflections take part. That the balustrade's traced ambient is the sun's and the local lights' light
carried by the hits, not the sky's, and that the chest's 5.5 of fills in the hits is part of its excess over the original
(which carries its own fills) is INFERRED. Both go to tranche 2 (the ambient) and tranche 6
(the cutscenes' fills).

### Reviews at the merge (steps 7 to 9)

**The final review** (a fresh Opus at xhigh, `main...2e4f26f15`, the diff, D-0308 and the CONTRACT, the criteria): no High; four
Mediums, ten Lows; the startup's order, the default path (no fine term, no record), `rt-ao.flag`'s tranche-1 behaviour, the
lifetimes and the plan key, the keys' gates and compare-and-swap, the runners' budget and masks, every step-7 cell held.

- M1 (code): the stage idled « PT level » on frames that run at the RT level (PT chosen, Ray Reconstruction not running: DLSS
  off, RR latched off, `no-rr.flag`). **Fixed** (`c038adfed`): the frame's level `rt_pt_now_ && rr_now_`, every other pass's rule.
- M2 (records): the Conclusion, STATE and ROADMAP still said « no default changed » and the split « not recorded ». **Answered**
  (`500589332`, `2e4f26f15` and the commit after `c038adfed`): the Conclusion, STATE's rows (« What runs natively » names the
  term) and ROADMAP's workstream 12 rewritten.
- M3 (records and default): the specular ambient in the default without Thomas's yes and without a measure of the shipped
  combination; the darkening told to him (47.65 to 45.00) the traced term without the specular. **Answered, the placement
  kept**: D-0308 gives the placement to the pilot, « judged on sheets »; the original lays its SSAO on the specular ambient
  (step 1), so the default keeps the original's places; step 9's run measured the shipped combination (the startup row
  `"spec":true`; 48.02 to 44.81) and made the before/after sheet D-0268 asks for; Thomas told the real figure with the sheet,
  his eye judges (the figure told to him with the sheet at the merge, the thread, 2026-11-26 03:15; D-0308's LOG carries it), and
  `-OcclusionKeys`' Ctrl+Insert shows the specular's part in play. The double count on traced reflections
  (rt_ao.hlsl's own comment) stays one of the things that sheet and the keys show him.
- M4 (code): the keys started on both terms, the specular off: not the default. **Fixed** (`c038adfed`): they start at
  D-0308's default (the traced term alone, the specular on), USAGE says so.
- L1 the startup row's fine values by default, L2 the comments still calling the term a test tool (Run-AlphaCast's too), L3
  the bits 262144, 524288 and 1048576 accepted by default for nothing, L8 the numpad's 0 an Insert with NumLock off: fixed
  (`c038adfed` and the commit after it). L6 the RESULT's artifacts and step 9's builds, L7 STATE's pilot label, L9 D-0251's
  exception in IN-FORCE's D-0308 line: done.
- **Left**, each in « Uncertainty » with its place: L4 the occlusion's targets not released while the stage idles (about
  141 MB at a 3840x2160 render; a release like ReSTIR's idle frames, workstream 16's or tranche 2's), L5 no GPU zone for the
  pass (its cost unmeasurable with `rt-gpu-measure`; D-0227: no measure before a merge; the zone with the first cost
  question), L10 the default never run with DLSS's scaled extents, Ray Reconstruction's frames, a resize or HDR10 (one DLSS
  Quality + RR run with a resize after the merge, tranche 2's first run).

**The integrity review** (`main...ed3549ee0`, the RESULT as claims against the evidence): no High; every table cell and
derived figure recomputed and matched; no check or test weakened, no scene's special case, the measured path the shipped one
(`"test":false,"spec":true`; `build-t1j`'s pixels at the RT level the final tree's). M1 D-0308's LOG figure was the traced
term without the specular and « told to Thomas » had no evidence: the LOG gives the shipped figure, the RESULT « to be told ».
M2 step 9's reading said more than the bits measure (they act on the reflections and the cache too): rewritten, the
attribution INFERRED. L1 the fine term twice the original's on the balustrade, L2 « about 10 » 8.7, L3 the 1.7 the
transcription's, L4 the final tree's build named (`build-t1n`), the launcher's Ctrl+Insert line: done.

**The merge** (2026-11-26): `main` `90c454fd4`; the launcher's module rebuilt from it (195 test lines PASS, none FAIL; its log
`evidence/I-0144/artifacts/build-launcher-90c454fd4.log`); the start check `start-90c454fd4` passed (to the world in 3.25 s, no
refusal, no failure, the save restored); the disk rotation after it (13,871 files, 8.5 GB; 451.0 GB free).

**The fix's step review** (a fresh Opus, `2e4f26f15..c038adfed`): no High, no Medium; the four criteria met (the level's rule,
the fine values 0 from the first frame, the keys' start, the parser's bits). L1 the keys' comment and USAGE still describing
Ctrl+Insert as adding the specular, L2 `01_state.inc`'s bit list, L3 one stale tag: fixed (comments). L4 the keys start at
the default except at the PT level (`rt-ao.flag` serves the term there): said in the comment and USAGE. L5 the per-frame
`fine_sample` guard redundant with the startup's: kept as a guard.

### Step 10: the character's own light named, the lightmaps' ambient switch, the occlusion's GPU zone (2026-11-27, a fresh thread, Fable 5.2 high)

**The light that emanates from the character** (Thomas's request 2, below). Tags as step 1's; READ = the pilot's own reading in
GhidraMCP (DarkSoulsIII.exe 1.15.2, SHA-256 `ef5e07c5…498c`) or in an FXR's dump.

- **It is an effect light the engine keeps on the local player, in the original as natively** (OBSERVED, INFERRED for « every
  zone »): the journals' `native_light_near` rows (the eight lights nearest the camera at frames 240 and 1200) hold the light, one point light of radius 2.5, colour (0.882, 1, 0.961), strength 0.3, among the eight nearest lights in each of forty recent native runs (Firelink, m30, m32, m37, m38, m50, the cutscenes' runs from Firelink), at rank 0 in the runs looked at before this step, and at rank 3 at the Irithyll Dungeon bonfire (`i144-t2a-dungeon-nat`, call 1200), where rank 0 is another light (radius 5, colour (0.671, 0.906, 1), strength 0.5, 0.40 m from the camera, present with and without the cut): **not named, OPEN** (a bank light at the bonfire or a light that follows the camera; a run whose camera moves before the row, or its emitter read, would tell). I-0068's EFFECT-LIGHTS §3 had listed it in the original's own list (Reference1152:
  « cold light next to the previous one », specular 0.1) without naming it.
- **Its effect** (READ, `Read-Fxr.ps1` on the common bank's `f000000300.fxr`): FXR 300, one action 609 (PointLight): diffuse
  colour (0.8823529, 1, 0.9607843) and specular the same, radius 2.5, a jitter of 0.2 m and a flicker (0.1 to 1 s, brightness
  0.5), fade-out 30 frames; I-0145's scan finds that colour in no other of the 1,448 FXRs that hold a light.
- **Its owner** (READ): `ChrLanternSlot` 8755D0 creates FXR 300 at the character's dummy point 203 (FXR 301 at 201 and FXR 310
  at 211 by the slot's state bits 0x10 and 8; neither file is in the extracted banks) while 5B3CE0(chr) answers 1 (the
  character's flag +0x1A09 bit 0x20, its record's kind 4, a session test, a positive float from its virtual +0x3A0: a living
  local player, INFERRED) and its +0x1A08 bit 8 is set; otherwise it stops the three handles. No Elden-Ring-like lantern
  item: the slot's name is the engine's.
- **Nothing in the game's data switches it** (WORKER: a `ghidra-research` reading of 2026-11-27, 29 functions,
  `evidence/I-0144/artifacts/tranche-2/chr-lantern-drivers.md`; not re-read by the pilot): the slot (type 0xC of the slot
  manager at chr+0x1AE0, its vtable 14284CAB0) is found or made every frame for the local player alone (9E0A20 → 86D590 →
  8755A0, which sets « update asked » and clears the two effect-choice bits; its two arguments, computed by the caller, are
  never read: a dead switch in 1.15.2, so FXR 301 and 310 are never chosen, INFERRED); +0x1A08 bit 8 is « the character's
  display groups are visible » (written in WorldChrMan's update step) and +0x1A09 bit 0x20 « enabled » (set at the player's
  spawn); no writer reads a param, a SpEffect, an item or an event flag. So the light is on for the living local player in
  every zone, by code, with no authored exception; the unnamed conditions (the virtual +0x3A0 float, chr+0x70 not 3, 4, 10
  or 11) are OPEN.
- **What it is not**: a GPARAM row (none of the files' groups holds a character light), a bank light, or a light set's fill.
- **The test tool** (commit `9cc016e88` and the next; a flag in both modes then, `no-chr-lantern.flag` (since D-0311's build redundant natively), Run-StartupTrace's
  `no-chr-lantern`): a hook on 5B3CE0 answers 0 to ChrLanternSlot's call alone (the return address 875681), so the engine
  takes its own off path and never creates the effect; the seven other callers keep the function's answer; refused in the
  original-probe mode. Its first replaced answer writes a `chr_lantern` row.
- Not known before its runs: how much it adds on the character in each mode (the original lays its SSAO on it and has no
  bounce of it; natively the traced hits see it too), and whether the chest plate's excess (an R pilot's hypothesis, not an observation of Thomas's: his correction of 2026-11-27, below) is its doing.

**The writer of `FC_DominantRgbScale`** (step 7's « Next » (3); READ): the per-frame function 23790 blends the view's two
Dominant Light records (134A20 on `[root+0x4680]`, the view context's pair +0x4110 and +0x4118) by 1368D0 at 2410C and copies
the first seven floats into the block it uploads to `[[GXRS+0x4DD0]+0x2B0]`: +0xC0 to +0xC8 the sharpness trio, +0xCC
`FC_DominantColorScale`, +0xD0 `FC_DominantRgbScale`, +0xDC 1.0. The native's `ProducePerFrame` already said so
(`native/world/producers.h:153`); I-0141's `t27-original-ambient-reading.md` (« 23790 builds another block », the route left
OPEN) was wrong on that point. **The switch** (the same commit): share bit 8388608, a Reference run's alone
(`reference-share-variant.flag`): a hook on 1368D0 stores 0 in the colour scale, so every lightmapped piece's GB4 should be 0 (INFERRED from the programmes' formula; not run yet: the `holds` part; the other callers' blends are left whole, so a view fed by one of them would keep its ambient) (its
programmes' L = t26² × the texture's scale × the two rows); the instances' SH scale (the blend's eighth to eleventh floats,
204C30's) untouched. Tooling changes of this step and of tranche 2's steps 1 and 2, stated (D-0268), none weakening a check: `Run-AlphaCast.ps1`'s Reference mask 2659 to 8391267 and its native mask 8386047 to 25163263 with their messages (the new bits 8388608 and 16777216), its `-CutsceneHoldVariants` values to eight digits; `Run-StartupTrace.ps1`'s flag pattern and stale-flag list (`no-chr-lantern`, `rt-baked-ambient`, `rt-fill-witness`); the journal's `paths` array twelve counts (the eleventh the blends changed, the twelfth the other callers'); `native_rt_gpu`'s thirteenth zone `rt_ao` (`investigations/I-0128-rt-path-tracing/Get-R8Gpu.ps1`'s zone list takes it); the chain `Run-I144Step10.ps1` adds checks of its own (a run flagged `rt-baked-ambient` or `rt-fill-witness` must hold that witness's `on` row, else the chain stops).

**The occlusion's GPU zone** (the final review's L5): `rt_ao` in `native_rt_gpu`'s zones (`rt-gpu-measure.flag`), around the
two passes, timed only on a frame that drew them.

The chain for the runs: `Run-I144Step10.ps1` (`-Part lantern`, `front`, `ambient`, `fills`, `holds`, `sizes`; `-DryRun` prints the plan); the
readers `Read-I144Stills.py` (a play run's stills by region) and `Make-I144Sheet.py` (a captioned grid).

**Step review** (a fresh Opus, `d62a3ebf1..e525190af`, the code files, the goal and nine criteria; step 10 and tranche 2's
step 1 together): no High. **M1** the 1368D0 hook stored 0 for every caller, three of whose blocks were not read: fixed, 23790's
call alone (the return address 24111, the call's five bytes READ), the others counted apart (the `paths` array's twelfth
count). L1 every `reference-share-variant.flag` run now carries one detour more, the bit set or not: left, stated (the hook
passes through). L2 the witness's flag ignored without a row outside a bounded run, its bit taken without the rays: fixed (a
refusal row; the bit only with the rays usable). L3 `no-chr-lantern.flag` not bound to a bounded run: **left**, on purpose (the
test launcher's play sessions are where Thomas would see it; the play launcher places no flag), said in the code. L4 the cut's
scope and count not observable: fixed (the function always called, an answer 1 replaced counted and logged with its
character, at each change, 16 rows at most). L5 « the witness's baked ambient gets no occlusion under the default »: the
default is the spec variant (`rt_ao_spec` true without `rt-ao.flag`, `20_startup_phases.inc`), whose pass 0 carries the term,
so it does fall on GB4 there; the comment now says where it does not. L6 two text slips: fixed. The fixes are read by the final review (no step review of their own).

**Second step review** (a fresh Opus, `e525190af..f0e4f2c96`: the first review's fixes and tranche 2's step 2): no High. **M1** `rt-fill-witness.flag` left no journal row, taken or refused: fixed (`200871de7`: latched at startup with its `native_rt_fill_witness` row; the chain requires the witnesses' rows). L1 the chain's header promised Borderless captures the code never made: reworded, the flag dropped. L2 the sheet tool's captions and mixed heights: `%` escaped, the rule stated. L3 two stale comments: fixed. L4 the RESULT's list of the chain's parts: fixed.

**The runs: the character with and without its own light** (OBSERVED; 2026-11-27 05:57 to 06:43, build `build-t2a`, commit
`2e09dd51e`, 195 test lines PASS, none FAIL; the ASUS in a 1920x1080 window, offline, no measure, each of the 18 runs clean and
restored by hash; `Run-I144Step10.ps1 -Part lantern`, then `front`; logs `evidence/I-0144/artifacts/tranche-2/runs-t2a-lantern.log`,
`runs-t2a-front.log`; runs `evidence/I-0066/artifacts/i144-t2a-*`; tables and sheets `evidence/I-0144/artifacts/tranche-2/lantern/`).
Eta where its saves left it (the Irithyll Dungeon bonfire, the Archdragon Peak bonfire, Firelink's natively), the AI frozen,
three stills a run; a play view, not one frozen moment (the stills' range is given). `borderless` asked on the lantern part's six native runs and the ambient part's three changed nothing (the windows kept their caption, `native_borderless_option` mode 0 under `ScreenMode=WINDOW`): every
still is the screen's 1920x1080 with the caption, the client area from (8, 31) in both modes; D-0309's Borderless captures are not made here. (« the frame » is the whole 1920x1080 still, the caption's band and the border included, the same in both modes)

- **The cut works in both modes**: one `chr_lantern` row (`"cut":1`, one character) a flagged run; natively the light of
  radius 2.5 leaves `native_light_near`.
- **Seen from behind (the default camera) the light changes little or nothing**, in either mode: the body's region (260 x 520) at the
  dungeon 45.15 and 44.65 without it in the original, 41.99 and 42.08 natively; at Firelink natively 55.61 and 55.54. The light sits on the character's front side (INFERRED from the stills: the front lit by it, the back not; dummy point 203's place on the body was not read, and no journal row gives the camera's distance to the player). At Archdragon Peak the body's region loses 3.3 in the original (106.89 to 103.64, the stills' ranges 7.2 and 1.3) and 4.0 natively (78.48 to 74.48, ranges 3.0 and 3.3): of the order of the stills' range (`back-view-summary.txt`).
- **Seen from the front (the camera turned half a turn) it is a large share of the chest's light in a dark place, the same in
  both renderers**:

| Luma mean (of 255), three stills (their range) | Original | Original, the light cut | Difference | Native | Native, the light cut | Difference |
|---|---|---|---|---|---|---|
| Irithyll Dungeon, the chest (100 x 100) | 87.99 (8.3) | 62.98 (9.1) | 25.0 | 86.16 (1.1) | 61.77 (0.7) | 24.4 |
| Irithyll Dungeon, the body (200 x 520) | 49.92 (4.1) | 42.34 (4.2) | 7.6 | 46.02 (0.2) | 38.40 (0.2) | 7.6 |
| Archdragon Peak, the chest (100 x 100) | 185.29 (3.6) | 177.65 (2.3) | 7.6 | 168.87 (0.9) | 160.36 (2.4) | 8.5 |
| Archdragon Peak, the body (200 x 520) | 182.78 (1.8) | 180.52 (1.0) | 2.3 | 161.39 (1.7) | 158.61 (1.8) | 2.8 |

The regions (ffmpeg's crop w:h:x:y on the 1920x1080 stills): the back view's body 260:520:838:361; the front view's chest
100:100:925:570 at the dungeon and 100:100:925:510 at the Peak, its body 200:520:875:470 and 200:520:875:400. The
differences are of displayed luma, not shares that add up (as shares of the chest's level: 28.4 % and 28.3 % at the dungeon,
4.1 % and 5.0 % at the Peak). The original's four front runs also carried `shadow-observe` and `cascade-observe` (their rows
below), the native's did not: each mode's own difference is like for like, the levels across modes are not strictly so.

Reading: **Thomas's suspicion holds for what the light does, not for a native excess.** The light whitens the front of the
character (at the dungeon's bonfire the chest loses 28 % of its level without it and turns the fire's orange, in both
renderers); its share natively equals the original's within the stills' range at both places (24.4 for 25.0, 8.5 for 7.6): the
native neither adds to it nor loses it. The chest is not brighter natively than in the original at either place (86.2 for
88.0; 168.9 for 185.3 under the sun, where the native character is the darker one: tranche 2's). Not looked at: a metal chest
plate (Eta is bare-chested: the light's specular and its picture in the traced reflections are not in these numbers), other
zones, the PT level. The sheet for Thomas: `tranche-2/lantern/planche-lumiere-perso.png` (the two places, each mode with and
without the light). The pilot's advice to him was to keep the light until the ambient is reworked (without it the character is
darker and takes the fire's colour); **his decision** (D-0311): removed, as unrealistic (a light out of the character for no
reason; the torch or a lantern as Elden Ring's lights a zone), after the ambient's rework.

**The traced sun's direction against the original's, in play** (request 1's first check; OBSERVED in the same runs): the
original's own shadow sun (`reference_shadow_sun`, F90F0's vector, `shadow-observe` and `cascade-observe` on the front runs)
is (0.5647, 0.5, 0.6566) at the Irithyll Dungeon bonfire and (0.7051, 0.6428, 0.2993) at Archdragon Peak's, its view's keys
(139000000, 0) and (132000000, 0); the native's `native_shadow_state` gives the same keys and the same vectors there
(`"sun_source":"blend"` of A with itself: light 0 of the area's light set 0). A run's first and last rows (keys -1, the
default record's Angle, (0.5917, 0.682, 0.4299)) are the title's and the unloaded world's, not the zone's: the pilot first read
them as the zone's, a misreading corrected before any conclusion. Two zones agree; the others are not checked.

### Reviews at the merge (step 10, tranche 2's steps 1 and 2)

**The final review** (a fresh Opus at xhigh, `main...200871de7`, the diff, the CONTRACT, the decisions and six criteria): no
High; the native code held for every item (no default changed, the witness frames' barriers and descriptors, the two hooks,
the parser and the masks, the chain's stops, the taken-back default left nothing). Eight Mediums, all on the records, and
twelve Lows. **Answered** (`b2289d5fa`, `4867b15bc`): M1 the back view's Peak rows given (« little or nothing »); M2 the
light is not rank 0 everywhere, and the dungeon's nearer light of radius 5 recorded as not named; M3 D-0311's and the seed's
wording carry their tags; M4 the tooling changes listed whole (D-0268); M5 tranche 2's step 2 and the second step review
recorded; M6 STATE rewritten; M7 the lightmap switch's effect INFERRED, not run; M8 step 1's reading softened to what the
witness shows. L1, L2, L4, L5, L8 to L10, L12: done (stale sentences, the tools' headers, `Get-R8Gpu.ps1`'s zone, the
indexes). **Left**, stated in step 2's section: L3 (the cut's total not logged), L6 (the witness flags unread in a Reference
run; `no-cutscene-fill-lights.flag` beside the fill witness), L7 (`rt_rays_on` redundant). After it, comment and record
changes only (one comment in `01_state.inc`): no code to review again.

**The integrity review** (`main...4867b15bc`, the RESULT as claims against the evidence): no High; no test, gate or
threshold touched, every tooling change stated, no scene's special case (the two hooks select a call site), the 21 runs'
flags and module those the RESULT says, every table cell and difference recomputed and exact, the sun's vectors and the
GPARAM words exact. **M1** the builds' « 207 test lines PASS » was a wider count (`PASS` or `passed`): the suite's own
count is 195, as tranche 1's, and no test covers the new flags: corrected here (the same wrong figure went to the
coordinator and the thread's checklist: corrected there). L1 the regions' crops and Firelink's original run recorded;
L2 the original's front runs' two observer flags said at the table; L3 « Share » renamed; L4 (I-0145) the sheet's tiles: fixed
there.

**The merge** (2026-11-27 07:58): `main` `9a05c3483`; the launcher's module rebuilt from it (195 test lines PASS, none FAIL;
its log `evidence/I-0144/artifacts/build-launcher-9a05c3483.log`); the start check `start-9a05c3483` passed (to the world in
3.0 s, no refusal, no failure, the save restored). The disk rotation stopped itself (a game or a compiler started), nothing
deleted (455.5 GB free): to run again at the next checkpoint.
