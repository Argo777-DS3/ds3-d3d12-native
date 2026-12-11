# T4c: the crystals (DESIGN §5.1 item 3, review answers M1 and M2)

Lane B, 2026-12-05 19:00 (Paris). Its plan before the code, from the programmes read for it (OBSERVED unless marked).

## What the programmes do

`RecursiveCrystal_Gbuf.ppo` (evidence/I-0119/artifacts/census/asm) and `RecursiveCrystal_Fwd.ppo` (evidence/I-0068/queries/variants)
build the same surface:

- Textures by register, each tiled by its own row of FC_TextureTilingScale (cb1[k]): t4 `Texture2D_2` the albedo (row 2), t5
  `Texture2D_1` the reflectance (row 1), t3 `Texture2D_3` the normal (row 3), t1 `Texture2D_5` the emission (row 5). The MTD's
  `Texture2D_4` (a shininess map) is bound by the FLVERs but sampled by neither programme. No `Texture2D_0` is bound (I-0063's
  textures.tsv): t45 is the scene's copy (the admission's `admit_scene(45, …)`, `names_slot45` false).
- cbMatDynParam's generated words: `color_0` (624, rgb), `color_1` (640, rgb), `float_0_0` (656), `float_2_0` (664), `float_3_0` (668).
- The albedo `t4.rgb × color_0`; F0 `t5.rgb × float_3_0` (GB3 holds its square root); the emission `t1.rgb × color_1`.
- The normal, in two steps: `b1 = normalize(X t3.x' + Y t3.y' + Z sqrt(1 − |t3'|²))`, t3' = t3.xy × 2 − 1, with X = normalize(cross(N, T) × T.w),
  Y = normalize(T), Z = ±normalize(N) (NORMAL v1, TANGENT v2; the face's side: rt_material's RtBumped frame); then the same frame again with b1's own world x and y as the texel:
  `n = normalize(X b1'.x + Y b1'.y + Z sqrt(1 − min(|b1'|², 1)))`, b1' = b1.xy × 2 − 1. The gloss is `b1.z` (b1's world z), not a
  texture's channel. Odd but what both programmes compute; kept as they do.
- The Fwd's refraction read: `t45(SV_Position.xy / FC_ScreenSize.xy + float_2_0 × n.xy)`, weight `t4.a × float_0_0`, the read × (1 − F),
  F the programme's gloss-dependent Schlick.

## The steps

1. **The record** (collect, `rt_material.hlsli`): the body `RecursiveCrystal` decoded as above, a new record flag (crystal: its
   two-step normal, its gloss from b1.z, F0 × float_3_0, the emission × color_1), the dielectric flag with it, float_2_0 kept for
   step 3. Without every part read: no material, as the other bodies.
2. **t44 for the crystals**: the glass's target and binding extended to RecursiveCrystal's draws (main view), path_glass's nearest
   dielectric then a crystal too.
3. **t45, the crystals' refraction**: a crystal target (the scene copy's format and extent), written after the copy the crystals
   read (C4 at the forward block's start, C2 on a water frame), on every main-view frame its rows draw: the copy everywhere, and at a
   crystal pixel q, the light refracted through the crystal for the eye's pixel p = q − float_2_0 × n(q).xy (in uv, M2: the shift
   inverted to first order) entering at 1.55 (Snell, total internal reflection the mirror), traced inside against the crystal's own
   records to its exit (up to four inside reflections), out, then read from the copy where that point is on screen and not hidden
   (H3's screen first), PathArrive otherwise. Bound in place of the copy only to RecursiveCrystal's main-view draws; the effects keep
   the copy.
   The target's lifetime is simpler than t44's: every live target a row reads is written whole on the frame it is read, before
   its rows (the traced pass writes every texel: the copy's where no crystal is; CopyResource from the copy on the frames not traced; a
   clear to zero for a target of another extent), so no target ever holds a stale picture and none needs « unclean » tracking; a live
   target neither current nor read is dropped. The plan key: all 64 bits are taken; the passes exist exactly when a target is
   declared in their role (`rt_path_crystal_traced`, `_copied`, `_cleared`), whose names the key holds. The salts: path index 3 as
   path_glass's, the pixel's coordinates moved by the frame's height (the RNG's key only) so that a crystal's t44 and t45 do not share
   their numbers.
4. **The witness**: m40's three crystal lizards (c3100_0000 to _0002, the MSB at (−12.3, −54.9, 467.3), (−11.4, −54.9, 466.2),
   (−14.3, −55.2, 446.2)), the m40 save, a teleport beside them, `base`, `ptnodiel`, `pt`; the step's cost in WG.

Each step its own step review; nothing changes by default (the integrator's frames only, rt-path-no-dielectric the way back).
