# D-0339: the traced fog finished whole, its matter and its amount (12.1, lane A): the plan

Lane A, 2026-12-05. Thomas (D-0339): finish the fog whole, « matière, quantité », carte blanche, bold proposals (D-0334); the amount may
leave DS3's records where the picture gains; every proposal a finished render behind a flag, on sheets beside the original and the
current default; a new default only on his word; cutscenes stay faithful. The starting points: I-0144 RESULT « The far veil » (the
Road's veil, the High Wall's flatness) and « Tranche 5m » (the matter, stopped on 2026-11-30 as too faint). This file is a plan:
nothing in it is observed unless it cites a run.

## What is known (from the RESULT, with its status)

- The Road's first view: the castle behind the tree +17 luma over the picture without the traced fog (71.9 against 55.2; the original
  58.0), neutral grey; M2 (D-0335) already takes 5 off it. OBSERVED (`i144-fv1` to `fv3`); its cause, the in-scattered light at
  distance, INFERRED.
- The High Wall's castle: the traced fog adds 1.5 to 3 only; the far shadows' black level 29.4 against the original's 24.2, the local
  contrast 8.5 against 11.6. OBSERVED; that the lighting (the traced sky and GI) fills the far shadows, INFERRED.
- The matter (5m): noise, ground layer, self-shadow; even strong it showed « a little more of the far trees » and no visible
  heterogeneity on film. OBSERVED (`i144-st1`); why so faint is not established: the levers act on the optical depth's ratio R, so
  the amount stays DS3's per pixel by construction and the medium's structure only redistributes light along each column.

## Step 1: diagnosis with existing flags, no code (one series, the two far rows of `veil-far-rows.txt`)

Every arm natively on the current default, `Run-I139Tour -RowsFile veil-far-rows.txt -NoReference -NativeFlags <flag>`:

1. `rt-fog-view-1` (the in-scattering alone), `rt-fog-view-3` (the sun's share x 4), `rt-fog-view-4` (the ambient part): what the
   far veil is made of, the sun's share or the sky's.
2. `rt-gi-no-sky`, `rt-sky-diffuse-x2` (the far shadows' fill moved both ways), `no-rt-probes`: what lifts the High Wall's far
   shadows. H1, to test: the far geometry the eye sees (DS3's distant pieces) is absent from the traced scene, so the sky's rays escape
   where the raster draws a wall; H2: the sky's diffuse strength itself. H1 is checked first without a run: the RT scene's census of
   instances against the pieces drawn at that view (the journal's collect rows).

Out: `tranche-6/farveil/` extended (`Make-I144FarVeil.py` per arm), each arm's share of the +17 and of the black level's lift.

## Step 2: proposals, each a flag, each a finished render (built after step 1 says where the veil comes from)

- **F1, the amount by height (the far veil)**: a modern exponential height medium in place of DS3's horizontal law at distance:
  sigma(y) = sigma0 exp(-(y - y0) / H), integrated in closed form along each column, sigma0 and y0 set so that near the eye the
  amount is DS3's record's (its starting slope), H per place from the record's height term. A view looking over a valley toward a
  castle crosses less medium than one along the ground: the far veil thins where the line of sight rises, the near haze stays.
- **F2, the far light (if step 1 gives the veil to the sun's or the sky's in-scattering)**: the in-scattered light's ratio to the
  place's reference bounded at distance (the bound that today holds the albedo, extended to the light ratio past a distance), so the
  far plane takes DS3's own veil level while the near shafts keep their light; or the phase's lobe narrowed (g) so that the sun's
  share leaves the side views.
  F2 as coded (2026-12-05 21:30, after step 1's arms: the Road's veil is the in-scattered light at distance, view 1 cold 60/63/67, not the GI;
  `rt-fog-far-light.flag`, mode bit 0x2000000): in FogEval each term's lit colour rho x J is held, past a distance, to at most the
  luminance of rho x ref (DS3's own veil, its albedo bound applied), its hue kept: (rho J) x lerp(1, min(1, Y(rho ref) / Y(rho J)), s),
  s = saturate((r - 40) / 80) (none before 40 m, whole from 120 m; the step review's M1: the coloured product's level, not J's). The far
  plane takes DS3's veil level where the traced light is brighter, a far cell in shadow keeps its darker light, the near shafts are
  untouched; not the forward rows (rt-fog-forward, a test tool).
- **F3, the matter, clear**: 5m again with an effect that reads on a still and on film: the noise acting on the amount too (no longer
  a ratio that leaves DS3's amount per pixel), its contrast larger (m from 0.2 to 3), the ground layer thicker (2 to 3 m) and set by
  the place's record, the drift visible; the self-shadow kept relative (5m's fix). Its sheets at Snowfield (Thomas's place for the
  matter), the Road and the High Wall, and a short film each.
- **F4, the far shadows (the High Wall)**: depends on step 1: H1 the missing far pieces put in the traced scene (or their sky's
  occlusion approximated where they are absent); H2 the sky's diffuse at distance, physically (its occlusion), never a darkening
  by distance alone.

- **F5, the dust of closed dark interiors** (Thomas 2026-12-05 18:30, `cmsg_01WS3kM3ZoUH1zM6HanT1et6DAhfE5YcCa5mSgNArZXpm4`: « ça
  pourrait être bien de rajouter de la poussière environnante dans les intérieurs fermés et sombres »): matter, not a light: a thin
  medium of its own added where the place is closed (the share of the fog cells' ambient rays that reach the open sky, low), with a
  forward lobe, fine noise and a slow drift, lit by the traced light like the rest: invisible in the dark, seen in the window's shafts
  and around the flames. DS3's interior records often leave the near air empty (DistOffset): the dust fills it. The grid's cells (about
  12 pixels) carry the dust as a haze, never single motes: glinting motes would be particles, a separate tranche if Thomas wants them.
  Its sheet in a dark interior (the Cathedral of the Deep or the Grand Archives) and 34010010's nave.
- **F6, the grains** (Thomas 18:33, `cmsg_01WS3kM3ZoUH1zM6HanT1et6Scaa2556mr8macVEisGkoH`: « Ouais je veux bien les grains »; his
  reference: fine white grains of one or two pixels, sparse, seen only in a torch's cone): drawn by fog_apply, no particle system, no
  asset: the world cut into 25 cm cubes, a mote in one cube of twenty at a hashed point, the field drifting slowly; each pixel's ray
  walks the cubes to 6 m and adds each mote it passes as a grain of about a pixel, lit by the DIRECT light of its fog cell (the sun's
  share, the flames' with their shadow ratio; not the ambient, so a grain shows only where a beam or a flame lights it). The place's
  closedness (F5's) gates it. The risk checked first on the sheets: one-pixel grains moving may be smoothed away by TAA, DLSS or RR;
  then they would have to be drawn after the upscale with their motion vectors (a tranche of its own).
- **The common base F1, F3 and F5 need**: today the amount is DS3's per pixel (the distance and height laws), the matter only a ratio of
  it, so where DS3 has no medium (inside DistOffset) nothing can show. A medium of their own needs fog_solve to integrate an added
  extinction along each column (its transmittance and its in-scattering weights, Frostbite's froxel integration) beside DS3's terms.
  Built once, behind the flags, before F1, F3 and F5.

## Step 3: the sheets for Thomas

The Road's arrival, the High Wall's two sweeps, Snowfield, and one interior (34010010's nave, M2's reference place): the original, the
current default, each proposal, then the best together; crops at full resolution; the luma means of `Make-I144FarVeil.py` beside them.
Thomas chooses; the chosen set becomes the default (D-0339), the others stay test flags or are removed with his word.
