# I-0144 tranche 5c: the forward rows' fog (plan)

The pilot's plan (Opus 5.5, 2026-12-01), from DESIGN §12 « 5c » and a reading of the code (READ below: read in this branch's tree).
5c splits in three steps; this plan settles the first and names the two others.

## What stands today (READ)

- The traced fog (D-0320) fogs the deferred pixels alone: `fog_apply` runs inside `EncodeNativeLighting`, after the composite and
  before every forward row (`scene_pass_frame.cpp`, the forward block after `EncodeNativeLighting`). The forward rows (hair, glass,
  props, the domes, the water) and the effects fog themselves in their own programmes from their own `cbFog` (PS b6), DS3's
  record: the authored law's amount (right, DESIGN §12) and the authored constant colour (`FogCol`, `HeightFogCol`, with Contrast).
- A forward model's `cbFog` entry is built at collect (`CollectNativeForwardLights`, one 96-byte entry a group key, shared by
  the models of that key), held in `NativeSelectedModel::forward_light`, and copied into the draw's PS b6 block at prepare
  (`13b_prepare_model_frame.inc`, slot 6). A kept draw is rebuilt when the model's `forward_light` pointer changes
  (`NativeKeptModelInputs::forward`).
- The traced probes (R9a, `rt_probes.h`) already ask, each collect, for one probe a forward model with a world box (the order
  key's) of at most 8 m a side (4 m with G-buffer rows), no water, keyed by `NativeRtProbeKey(group, model)`; traced each frame,
  read back when the frame slot completes, averaged by key (`RtProbeStates`), and written by the bootstrap at the next collect
  into the instance constants (`ApplyNativeRtProbe`).

## 5c.1, the bounded forward rows (this step; a test tool, `rt-fog-forward.flag`)

One colour an object is right for a bounded object (DESIGN §12). The probes' path carries it:

1. **GPU, `fog_probe`** (`rt_reflect.hlsl`, compute, 64 threads a group, one thread a probe request), right after
   `EncodeRtFog` on a frame whose fog was encoded and whose probes were encoded: the request's box centre projected with the fog's
   own camera (no jitter, as `fog_apply`'s unjittered ndc), its view depth `z`; `z <= kRtFogNear`: invalid (the object behind
   the camera; nothing delivered for it). Else the distance and height means sampled at the centre as `fog_apply` samples a
   pixel at that depth (`FogClamp`, slice `(c - 0.5) / D`; a centre off screen takes the nearest edge column), and the reference
   sky (`fog_sky`'s buffer). Written: 48 bytes a request (mean_d, mean_h, the sky with a valid flag in `.w`), copied into a
   readback of the probes' frame slot.
2. **CPU, the states**: `RtProbeStates::Deliver` takes the fog results beside the probes' (a frame bit `kRtProbeFog`); each key
   keeps its fog terms averaged with `kRtProbeBlend` and settled by a step (`kRtProbeStepFog`, 3 % of their largest magnitude),
   so a still light writes the same bytes and the kept draws stay kept; `Find` answers the fog terms only while the last delivery
   carried the bit (a frame without the traced fog: the authored colours at once).
3. **CPU, the colours** (`RtFogForwardEntry`, pure, unit-tested): DESIGN §5.3 and §5.4 on the draw's own record:
   `Col0` = the forward `cbLight` entry's set 0 row 4; `J_ref = Col0 / 4 + sky`; `J_d = Col0 S_d + A_d`, `J_h = Col0 S_h + A_h`;
   `rho = colour / max(J_ref, 1e-6)` per channel, its largest bounded by the session's albedo bound (D-0320: 1);
   rows 1.rgb and 4.rgb replaced by `rho J`, rows 1.w and 4.w (Contrast) zero, the other rows DS3's.
4. **The bootstrap** (`ApplyNativeRtFogForward`, main view, after `CollectNativeRtForwardBlocks` so the rays' forward blocks keep
   DS3's record): each model with a forward entry and a fog state gets its own `ForwardLight` (a copy of the source's light bytes, the fog patched),
   memoised by key with its source's bytes and the patched ones (the source entries are made anew each collect: compared by content;
   the kept draws compare the bytes, NativeKeptModelDifference). Its readers alone ask `Find` for a fog-only state (`fog`): the other
   readers keep their contract (step review 18's M2).
5. **Rows**: `native_rt_fog_forward` at startup when on (a refusal, no traced fog or no probes, is a `native_test_flag` row) and
   `native_rt_fog_forward_state` every 600th collect (models with a forward entry, patched, without a state, refused, bound met, the
   frames whose fog probes were encoded, the fog readbacks whose map failed), and once `native_rt_fog_forward_failed`
   when a failure turned the tool off (the rows go on). Refused with `rt-fog-identity` (its deferred fog takes J_ref).

Not covered by 5c.1, named: forward models without a box or wider than the probes' limit (large glass, the domes) keep DS3's
colour; the effects (5c.2); a character's parts that draw no forward row keep theirs (no change: they are deferred). The colour
lags the light by the readback (about three frames) and the blend (about twenty); the amount stays the programmes' (authored law).
Under `rt-fog-density-N` or the near medium the forward amounts stay DS3's (a mismatch, named, as before).

**Witnesses**: the runner's part `forward` (Firelink, the Road, the High Wall: the default and the flag on the same build), the
journal's rows (patched > 0, the delivered fog frames), a difference image (only forward objects may change) and the stills
beside the original's. The default changes only on Thomas's eye.

## 5c.2, the effects (stopped: no effect queries a probe at Firelink, RESULT « Tranche 5c.2 »)

The effects' lit programmes already take a probe a metre cell (R9b, `effect_probe::Take`, `RtProbeCellKey`); their `cbFog`
(224 bytes, PS b6) is the engine's builder's (14E900) per draw (`effect_stage.cpp`'s root CBVs). The same states and colours,
keyed by the cell, patched where the effects' cbFog is produced. To read first: where the native writes the effect draw's cbFog.

READ (GhidraMCP, 2026-12-01 13:00; a Sonnet reading checked by the pilot at 140265B65..BB4 and 141920300): in the classic effect draw
`264230` (`GXFfxDrawContext_Slot27_CommitDraw`, RSI the draw context): the probe query `1DB60` (`1402654B2`) at the instance position
`ctx+0xA10`, its SH in place at `ctx+0x560`; `BuildCbLightRecord 1496D0` (`140265B65`) into a stack record whose row 4 (Col0, the
forward layout's `light+64`: `(r²i, g²i, b²i, i²)`) is copied to `ctx+0x420` and `ctx+0x4D0` (PS b0's +0x10); then the fog lookup `38E70`
(`1402661F4`) and `BuildCbFogRecord 14E900` (`14026620E`) into `ctx+0x880` (words 0 to 20: row 1 FogCol at 16, row 4 HeightFogCol at
64, the forward entry's layout), uploaded at once by `UpdateSubresource 141920300` (`140266248`, the buffer `[ctx+0x120]`, the whole
0xE0) and bound PS b6 (`1402662BB`). Col0 and the position are written before the fog upload. The GPU particles' `263A60` builds and
uploads the same block of its context (`140263B09`, `140263B39`, `[RDI+0x120]`, `RDI+0x880`) with no probe query of its own.
`141920300` calls the context's vt+0x180 (not a tail jump): the native `Update` detour (`effect_draw.cpp`) sees the wrapper as its caller.

**The step** (`rt-fog-effects.flag`, a bounded run's test tool, refused without `rt-fog-forward` whose fog probes it reads, and with
`rt-fog-identity`):

1. **Where**: `effect_draw.cpp`'s `Update`, after it copied an upload: a block of 0xE0 bytes whose source `src` satisfies the draw
   context's shape, `[src - 0x880 + 0x120] == dst` (read through the engine's safe read), is offered to a patch hook the bootstrap
   sets (`effect_draw::Engine::fog_block`, null by default: nothing changes without the flag). The 38E70 detour (FIXED(I-0140 t8 effect fog)) is
   not touched.
2. **What** (bootstrap, `ApplyNativeRtFogEffect`): the position at `src + 0x190` (`ctx+0xA10`), its cell `RtProbeCellKey`, the state
   by `Find(..., fog)` with the face neighbours as `effect_probe::Query`; Col0 at `src - 0x3B0` (`ctx+0x4D0`) in a 80-byte light image
   at its byte 64; `RtFogForwardEntry` on the block's first 96 bytes, the session's albedo bound. Only when this thread's last probe
   query was made at `src + 0x190` since the last offered block (step review 29's M1: 264230's own draw; the particles' 263A60, which makes no
   query of its own: their SH's query 2A4EB0 passes its system's position, obj+0x3A10, READ in I-0129's R9-PLAN; that it is never a
   draw context's +0xA10, for it and its twins 2ADC80, 2AE5A0 and 2A45A0, INFERRED, and a draw that skipped the query are left as DS3 built them, counted `unqueried`). No state, a value not finite, an
   unreadable context: the block as DS3 built it.
3. **Rows**: `native_rt_fog_effects` at startup (on, or the refusal as a `native_test_flag` row) and `native_rt_fog_effects_state`
   every 600th offered block (offered, patched, without a state, refused, bound met, off, unqueried).
4. **Not covered**: a draw whose probe query did not run (`ctx+0x960 > 1`, scale 0, a manual SH) and the GPU particles' blocks (263A60,
   their Col0 source unread) keep DS3's colour; the colour lags as 5c.1's.

**Witnesses**: the runner's part `effects` (Firelink, the Road, the High Wall: `rt-fog-forward` alone and with the flag), the state row (some block queried: patched or without a state; the patched count reported), a
difference image against the same build's `rt-fog-forward` alone (only effects may change).

## 5c.3, the domes and the water (own design; the pilot, Opus 5.5, 2026-12-01, a fresh thread)

**Why.** A dome or a water surface spans the view: one colour an object (5c.1) is wrong there. Today the far terrain at the horizon
takes the lit fog (fog_apply's far-face means) and the dome DS3's constant colour, so a seam may show where they meet (DESIGN §7,
D-0320's known limit; never witnessed on a sheet so far), and the water keeps the authored colour where the terrain around it is
lit. 5c.3 gives the opaque sky and the water surface the same per-pixel fog as the deferred pixels: DS3's amount, the lit colour.

**What the reading gives (READ unless tagged).**

- The order. A sky model's opaque slices are class 0x80 (`native_rt_sky_uncast` rows: the skies' classes 0x82), drawn as engine
  pass 0x1F rows (`content/model_pass.cpp`: 0x1F takes class mask 0x80, « forward materials that are not transparent »); its blended
  slices (clouds, the discs' layers, blend 32 and additive) are 0x29 rows. OBSERVED at Firelink (`i113-chair2-native`'s
  `native_forward_map_draw` rows, light-observe.flag): `m40_00_00_00_009000` meshes 1 and 2 in pass 31 (0x1F, the two opaque
  slices of the census), mesh 0 in pass 41 (0x29, blend 32). The forward block draws every 0x1F row first, sorted, before any
  effect, the water and the 0x21, 0x22 and 0x29 rows (`SortNativeForwardRows`: the rank first; rows `[0, forward_1f)`;
  `scene_pass_frame.cpp`'s forward block, both the plain and the pass-0x21 order). So the opaque sky is complete once the 0x1F rows are
  drawn, and nothing but other 0x1F rows (alpha-tested hair and the like) is drawn before that point.
- The depth. A 0x1F row writes depth by Begin's rule (`13b_prepare_model_frame.inc`, `begin_written`: class 0x80 has no 0x10D bit, so
  unless its MTD disables depth writes); whether the sky's NoLight MTDs disable it is not known (no depth word in the scan's
  `mtd.tsv`). The design works either way.
- The water (WATER-TESS-WAVE1-READY 3.2, the forward block): the 0x1F rows, the readable depth copied (t56, `copy_depth`), WatDpt
  (0x24, no depth written, its alpha the refraction mask), the frame copy C1 the surface refracts, the surface (0x27, depth written,
  colour SRC_ALPHA/INV_SRC_ALPHA, alpha ONE/ZERO), the copy C2, the other rows. The bed under the surface was fogged by fog_apply, so the
  refraction already carries the fog up to the bed.

**The design: the forward pixel's fog moved after its draw (`rt-fog-veil-sky.flag`, `rt-fog-veil-water.flag`, a bounded run's test
tools; refused without the traced fog served that frame, and with `rt-fog-identity`).**

1. **Their own fog off.** The sky models (5f's rule, the collect's `kRtInstanceSky`, carried to the scene's model) draw their 0x1F
   rows with a copy of their forward fog entry whose amounts are zero (row 2.x, the cap `a`, and row 3.x, the height's scale `H.x`;
   then `d = h = 0` in DS3's programmes and their Contrast reads nothing): the opaque sky leaves its colour unfogged. Their 0x29 rows
   (the blended layers) keep DS3's entry. The water models' 0x27 rows the same (their 0x24 rows untouched). A per-row choice at
   prepare (slot 6), the kept draws comparing the entry actually bound.
2. **The veil pass** (`fog_veil`, a new pixel entry of `rt_reflect.hlsl` on fog_apply's root, constants and blend ONE, SRC_ALPHA,
   RGB): fog_apply's expression for one pixel (its amount `d`, `h` by DS3's law and the density, near medium and matter factors as
   fog_apply reads them; its colours `rho x J` from the means at the pixel's depth, the bound) with the **record given in the
   constants** (the sky's or the water's 96 fog bytes and its Col0, the forward entry's byte 64), not GB3.w's set:
   - sky mode, drawn right after the 0x1F rows: a pixel whose depth **before the forward block** was 1 (a copy of the depth taken
     at the block's start, only on these frames) and whose lit colour a 0x1F row changed (two copies of the lit HDR, at the block's
     start and right after its 0x1F rows, compared; step review 34's M1), the point at its depth now (the far plane where the row
     wrote none); else nothing (alpha 1, colour 0).
   - water mode, drawn right after the surface (before C2): a pixel whose depth now is nearer than the readable copy t56 (the
     surface wrote it), the point at that depth; else nothing.
3. **fog_apply** is unchanged: it fogs the background (depth 1) as today, so the scene copy C4 (t45) the forward rows and effects
   read holds it fogged as by default. The 0x1F rows drawn over it replace it with the unfogged sky, which the veil fogs once; a
   background pixel no row covered keeps fog_apply's fog (step review 34's M1: the first design took the background from fog_apply
   and left C4 unfogged). A frame whose forward rows are unsorted (`forward_keys` short) or whose 0x1F rows are none draws no veil
   (counted).
4. **Rows**: `native_rt_fog_veil` at startup (each mode on, or its refusal as a `native_test_flag` row) and
   `native_rt_fog_veil_state` every 600th collect (the sky and water models seen, their 0x1F and 0x27 rows patched, the distinct records
   among them (the one given is the first's), the frames each pass drew, the frames refused and why).

**Exact where, and what is not.** The opaque sky's pixel ends `S (1 - d)(1 - h) + C_d d (1 - h) + C_h h`, DS3's lerp with the lit
colour, its amount at the sky's depth (or the far plane's when it writes none, as DS3's composite fogs the background: there DS3's
dome took its own vertex's amount, which differs where `Dist` is long (Irithyll's 1,000 m), INFERRED small elsewhere). A blended
sky layer drawn later over it composites as DS3's: `alpha (S' T' + F f') + (1 - alpha)(fogged sky)`, its own veil authored. Named
departures: a 0x1F row that writes no depth over a sky pixel (a near alpha-tested card with depth writes off) takes the sky's veil on
top of its own (none expected: class 0x80 rows are opaque); the water's `(1 - alpha)` part (the frame behind the surface's own blend)
is fogged twice where the surface's alpha is below 1 (INFERRED near 1: the surface composites its refraction itself). The effects
and the 0x29 rows drawn later over the sky are not changed.

**Departures of the code (worker, departure; 2026-12-01).** (1) The frame input's records (`veil_sky`, `veil_water`) are made at collect (`ApplyNativeRtFogVeil`, 12_scene_collect.inc, the first such
model in the scene's models order: a model with a 0x1F row that the walk's sky rule took, or a 0x27 row), copied into the frame input by `PrepareNativeModelFrame`, not noted per row at prepare (the kept draws would
have needed a second path). (2) The sky property reaches the raster side as a set of draw groups (`NativeSelectedScene::rt_sky_groups`, filled from the walk's instances that carry `kRtInstanceSky` and have a forward
set, kept with the last scene while it is reused): it chooses the rows drawn with the zeroed entry; the veil itself does not read it (step review
35's M2: a sky the walk did not take keeps DS3's fog on its 0x1F rows and is veiled again over the background, fogged twice). (3) The rows' zeroed entry follows the tool's session state, not the frame's: a frame the veil refuses (unsorted rows, the fog not
served, a failed draw) still draws those rows unfogged, counted in the state row. (4) Withdrawn (step review 34's M1: fog_apply has no veil bit any more). (5) Plan-key bits 28 and 29; the sky's depth copy is its own resource (`rt_veil_depth_`), the water's reference is t56's copy.

**Departures named after step reviews 33 and 34 (the pilot).** (6) The sky's pixels are picked by the background and the colour a
0x1F row changed, not by the zeroed rows alone: a non-sky 0x1F row drawn over the background is fogged twice (its own entry, then the
sky's record), and so is a sky model `ApplyNativeRtFogVeil` leaves as DS3 draws it (no forward entry, a short one or an effect's:
skipped, not counted; a Col0 not finite: counted `refused_models`); a 0x1F row drawn blended over the background (none expected: the pass
0x1F is the « forward materials that are not transparent », class 0x80, INFERRED opaque) has the background's share fogged twice
(step review 35's M1); a refused
water model's 0x27 row too (the water veil takes the first model's record for every pixel the surfaces brought nearer); a 0x1F row whose
colour equals the background's (compared by value: -0 equals +0) is left unfogged. Not measured: no row counts them and the sheets' difference pictures, two runs apart,
cannot separate them (RESULT « Tranche 5c.3 », the final review's M2); a stencil mark written by the zeroed rows alone is the exact rule, left unless a sheet shows one of these cases.
(7) The sky's veil costs three full-frame copies (the depth and the lit HDR twice) on its frames, the first HDR copy the same
picture as C4 on a frame without water and the depth the same as t56 on a forward-depth frame (not shared); t45 is as by default (the step review 33's
re-copy withdrawn). (8) The sky's draw groups are matched by address: a group freed and reused within a reused scene's 2 s can name another
model (not guarded). (9) The constants grew to 832 bytes on every frame, the default's included (its uploads larger on every frame) (its picture INFERRED unchanged: fog_apply's
expression and inputs as before, factored into FogEval, the new rows read by fog_veil alone; the veil part's default runs are compared
with the same views' runs of a build before 5c.3, within the runs' own spread); the veil and its copies
have no GPU zone of their own (the cost part reads the frame's), and kind 14 is made at the first veil frame, not warmed (a hitch inside a
measured hold's first window, which the reading drops).

**Witnesses**: the runner's parts at the High Wall and Irithyll (the sky toward and away from the light) and Farron, Firelink and Irithyll
(the water: this runner's Road save draws none at its view, `i144-cv1-road-fog` holding no `native_water_draws` row), each the default and the flag on the same build: the state rows (patched > 0, the passes drawn), a difference image
(only sky or water pixels may change), the stills beside the original's. The default changes only on Thomas's eye.
