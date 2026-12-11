# Workstream 22's seed: a lantern as Elden Ring's

Thomas, 2026-11-26 and 27 (D-0311, his words in the LOG): the light that comes out of the player's character is removed once
the ambient is reworked; « si on veut éclairer une zone, il y a la torche ou notre lanterne (celle d'ER) »; « pour la lanterne,
faut regarder s'il y a pas du libre de droits sur internet »; « la lanterne aura son propre chantier » ([ROADMAP](../../ROADMAP.md)
workstream 22). Nothing is studied yet; this page holds what workstream 12 learnt on the way.

- Its model (Thomas, the project chat, 2026-11-27 06:57, `cmsg_01WS3kM3ZoUH1zM6HanT1et69Nw9enwKCL97QvoZbqAcXZ`: « tu feras la lanterne
  alors avec un modèle libre de droits comme base »; the coordinator's relay of the same exchange, not his quoted words: reworked
  in Blender, driven by script, so that it looks like Elden Ring's; none of Elden Ring's files, so that it can be distributed).
- What: a lantern the player carries without holding it, hung at the character's belt (Thomas, 2026-11-27 06:58,
  `cmsg_01WS3kM3ZoUH1zM6HanT1et64AtU5f4WfmGagj8pnFjrqd`: « Elle sera accrochée à la ceinture du perso, comme ER fait »), switched on
  and off, for the dark zones.
- What the engine already has ([I-0144 RESULT](../../../investigations/I-0144-physical-light-sources/RESULT.md), step 10): a
  `ChrLanternSlot` that hangs one effect light on the local player at a dummy point of the body (the light D-0311 removes) and
  two variants never chosen in 1.15.2 (FXR 301 and 310, in no extracted bank; INFERRED, a worker's reading), remade every frame for the local player alone; a hook on its
  predicate switches it. The game's own held lights are the torch and the Skull Lantern, in the left hand (connaissance
  générale, not read in the data here).
- What it needs: a model at the belt, from a royalty-free source (Thomas; its licence kept with it, workstream 18's review;
  Elden Ring's own is not ours to distribute, D-0274); how a model not in the game's archives is loaded and drawn (not studied;
  the installer adds no game file, D-0267); a real traced light with its shadows (I-0144 tranche 4's flames); a way to switch
  it (an item, a key, a menu row); whether it is found in the game or given from the start.
