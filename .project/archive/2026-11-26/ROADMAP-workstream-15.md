# ROADMAP workstream 15: Thomas's RT quality presets (moved 2026-11-26, D-0291)

The lines ROADMAP's workstream 15 held until 2026-11-26, moved here whole.

- Thomas, 2026-11-25 14:22 and 14:23 (« note le pour la fin »): three RT quality presets (Low, Medium, High), the PT the mode
  above them; the coordinator's reading of their levers: the rays a pixel, the bounces, the lights that cast, the effects' size.
- Thomas, 2026-11-26 01:58 to 02:00 (an orientation, not coded now; relayed, his words: « je veux tout tracer avec le PT »,
  « ces trois réglages seront des sous menus du réglage RT, comme Cyberpunk fait »): one RT setting with three sub-settings, the
  RT lighting (the traced GI and the traced occlusion together, D-0308), the shadows, the reflections; at the PT level
  everything traced.
- Thomas, 2026-11-26 02:03 (relayed, with the presets, at the project's end): the rays a pixel and the bounces adjustable in the
  advanced settings, at the RT and the PT levels; indicative values (02:04): RT Low 1 ray a pixel and 1 bounce, Medium 1/2 or
  2/1 (chosen by comparison), High 2/2; PT the player's choice, 2/2 by default; all confirmed by measure at the end.
- Added 2026-11-21 (D-0304): the native's extra work, eleven items in [OPTIMISATION-SURVEY](../../OPTIMISATION-SURVEY.md) (a Hi-Z
  occlusion cull; the rays' scene sorted, coarser models, fewer rays and a better denoiser). The methods are the pilot's; no cull
  takes out of the RT/PT scene what a ray can see. Workstreams 12 and 13 do not wait for it; if the frame rate falls too
  low to test them, D-0255's CPU lever comes forward.
