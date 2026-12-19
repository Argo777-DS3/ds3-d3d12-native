# ROADMAP text archived on 2026-12-01 (D-0291: the file over its 24 KB target)

The sections below as they stood in ROADMAP at `34d45f322`, before they were shortened; ROADMAP keeps their current items.

### 4. Robustness: « skip the object and go on » everywhere

- **Closed 2026-11-13** with [I-0137](../../../investigations/I-0137-robustness/RESULT.md) (RESULT « Closing »); its left items
  (step 1's selectors without programmes, the refused packet, the filter pass without programmes, the instanced layouts, the
  text layer kinds, the HAL's methods; none met since 2026-10-20) carried to workstream 16.
- Done with it (I-0137 tranches 1 to 4): I-0120's A1 (the controller accepted only the default Steam path), its priority 4
  and priority 5 (D-0273), each fixed or left with its reason. Never checked on a real launch: A1 with the game in a second
  Steam library (I-0137 RESULT « Not checked »), before the installer.

### 5. The effect and draw families not yet native (pilot E, [I-0140](../../../investigations/I-0140-effect-families/RESULT.md))

- Only what shows with the rays (D-0250). Steps, by family, from
  [STUDY-NOT-YET-NATIVE](../../../investigations/I-0113-open-gaps/STUDY-NOT-YET-NATIVE.md):
  1. Done but for Thomas's eye on the shafts 10003's brightness: pass 0x21 drawn, 0x20 never met (I-0140 t2, t24); 10003 (t10);
     the GPU particles' SH ones; the spot effect lights 11000 by the map's spot path (t27; identity INFERRED, m33 unseen).
  2. Decals: the decal pass (wave 1's D1) and the GX00 class native (I-0140 tranche 6; a view of an overlay itself for Thomas's
     eye); the characters' blood and damage paint (D2) drawn natively since I-0105, seen in both modes on a struck player kept alive
     by F4 (tranche 35); closed by Thomas (tranche 47): remade after ER (workstream 20).
  3. Single-model NPC phantoms; the burn MTD parameters.
  4. Gap 16 at 2560x1440 (blocked: the OLED unplugged); gap 3 (not reproduced, t30); menu views (D-0301, D-0305, D-0306;
     t28 to t41, [archive](../../archive/2026-11-26/ROADMAP-workstream-5-step-4.md)). Sheets: gap 16, portrait (26), mist (25).
  5. Cast natively beside the original (I-0140 tranches 13 to 24): every spell, resin, status, art, goods, infusion and the maggots
     alike by the pilot's eye (56 by a sheets triage) or closed by Thomas's; Chameleon and Firestorm not compared, two shield or Stance arts not used. Left: Thomas's eye on tranches
     13 to 21's strips (D-0181); the blood spurt denser natively at 100 ms (tranche 24). R's: the Moonlight glare streak, Yhorm's
     machete darker, the hits' flashes brighter.
- Not here: YEBIS's refusals (cutscenes, exposure, glare, depth of field) go to workstream 11.
- Pilot: E, Opus 5.5 high; `ghidra-research` for targeted decompilation. Size L.

### 7. RT/PT leftovers after R12 (pilot R)

- Steps, in this order:
  1. The DLC arrivals: closed 2026-11-27 ([I-0146](../../../investigations/I-0146-dlc-arrivals/RESULT.md)).
  2. FINISH-LINE 8 ter (D-0255), the change-driven collect: closed 2026-11-28 ([I-0147](../../../investigations/I-0147-change-driven-collect/RESULT.md); H3 and 4b to 15).
  3. Closed: [I-0143](../../../investigations/I-0143-rt-material-families/RESULT.md), [I-0145](../../../investigations/I-0145-spell-model-emitters/RESULT.md).
  4. Never looked at in the zones' tour: Ray Reconstruction's local-light noise (the ReSTIR DI condition), the lit cumulus,
     a size off 16:9, NRD 0.8 darker; the probes' origin under the floor (I-0147 « Next »).
  5. Frame generation: screen-mode changes with it on (I-0131), its value on the OLED. Thomas 2026-11-27, not urgent: with
     it on, the game's V-sync forced off, the choice restored after, shown in the menu (today independent; Streamline 2.14.16
     allows both, DLSS_G guide §22, high latency without independent flip). Advised: `Effective` sets `vsync=false` with it,
     the saved value kept (as Reflex Off), the V-sync row Off and locked (E's).
  6. R11b's leftovers (I-0132 R12h step 2): the interior PT cost, SER's unit test and second GPU, the pipelines made at first use,
     a cold driver cache with SER, NIS's first sharpened frame.
  7. The cutscenes' lighting, [I-0141](../../../investigations/I-0141-cutscene-lighting/RESULT.md) (tranches 1 to 35; D-0279, D-0282,
     D-0293, D-0294, D-0297). Left: 32000010 brighter (INFERRED: the sun at the traced hits, cut 2's traced specular
     ambient; to workstream 12; the storm's excess Insufficient information); 32000020 darker; the valley's set 300; the Road of
     Sacrifices darker and 41000000's body brighter (workstream 12's, INFERRED); m32's 8 models; 34010010 lighter, 41000060 cut 0
     darker (I-0138 t10). Earlier: [archive](../../archive/2026-11-25/ROADMAP-workstream-7.md).
- Emissive surfaces as light sources (lava, crystals) belong to workstream 12.
- Pilot: R, Opus 5.5 high. Size L.

### 13. T1, the textures

- Thomas's own copy de-lit and upscaled; he publishes them himself, outside the installer.
- Steps: the replacement folder read by the renderer; the tool chain (chaiNNer, Real-ESRGAN, texconv) and a per-zone
  procedure; one pilot zone judged by Thomas; the rest of the game in batches; the real texture-quality row and the
  anisotropy apart ([wish](../../wishes/TEXTURE-QUALITY.md)); DirectStorage only if the loads ask for it.
- The characters first (Thomas, 2026-11-16 05:58 and 05:59: « on peut même reprendre les textures de peau, cheveux, visages etc
  d'ER », « on peut commencer par là »): the skin, hair and faces after Elden Ring, its shaders and material settings read in its
  Ghidra project (read-only) and remade as ours; its texture files only as local trials, nothing distributed (D-0279). Beside
  workstream 12's dark characters (STUDY-ALL-GAPS rows 2 and 4), which are the lighting's.
- The de-lighting is judged after workstream 12; the tooling may be prepared before. The upscale holds the GPU: never during
  a measure. Pilot: Opus 5.5 high for the chain, Sonnet 5.5 for the batches. Size L.
- A dome's painted sun that 12 moves (D-0316) is retouched here.
- After the pilot zone, judged on the same zone (Thomas, 2026-12-01 00:42, `cmsg_01WS3kM3ZoUH1zM6HanT1et69PPneLhfYcZdb8cMNgBk68`): the
  normal maps redone or strengthened (the fine relief, what reads flat), and DS3's specular and gloss maps taken up again for the
  traced, physical lighting (roughness, shine).
- An idea for after this workstream (Thomas, 2026-12-01 00:44, `cmsg_01WS3kM3ZoUH1zM6HanT1et6NhrHXJ8gnsyTcqbQ2sjjaK`, « prendre la
  base et l'améliorer »): the geometry improved without being redrawn, the angular silhouettes smoothed by subdivision and real
  relief from the textures (displacement), tuned by family of objects so that sharp edges stay sharp, judged on sheets; its cost
  weighed with the end-of-project optimisation.
