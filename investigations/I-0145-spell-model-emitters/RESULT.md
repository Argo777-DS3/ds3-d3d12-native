# I-0145 result: the spells' ffxbnd models that emit light

## Conclusion

Complete, offline, 2026-11-26. OBSERVED within the paths read (« Uncertainty »), nothing seen in play. `Magic` holds 127 player
rows (ids under 4000000; 110 named; the unnamed ones are variants, such as Lifehunt Scythe's 3730100 to 3730400, its `magicId0`
to `magicId3`; the rows 4000000 above them, unnamed, reach the same effects, their use not read). Through the param paths read
and the Proxy nodes of their FXRs, 27 spells draw FLVER models (action 605), 21 models in all; the other spells draw no 605 in
the FXRs reached. Sent to the coordinator for workstream 12 (I-0144) on 2026-11-26, corrected the same night after the final
review (« Reviews at the merge »).

« Glowing » below means the data's marks: a 605 `blendMode` Add (4), an `_add` or `_glow` MTD, or `blendMode` 0, which the
schema calls « seemingly identical to Add? » (unconfirmed). « Lit » means an effect light (action 609) in the reached FXR or in
an FXR its Proxy nodes draw; that light's strength and falloff were not read.

**A. Glowing and lit** (a light authored beside the model): Lightning Spear, Great Lightning Spear, Sunlight Spear and Lightning
Stake (through its proxies 525510 and 525512) (`s03000` `S[A]_add_Soft`, `s10002`); Lightning Arrow (`s08040`, `s10002`,
`s11603`); Heavy Soul Arrow and Great Heavy Soul Arrow (`s11603` in flight, 523022 and 523032, lit by their proxies 523002 and
523012); Lifehunt Scythe (`s08083`, `s08085`); Emit Force, Bursting Fireball, Chaos Bed Vestiges (`s11603`); Way of White
Corona (`s11603`, dlc1 `s11608`); Great Chaos Fire Orb (`s34500`); Seething Chaos (dlc2 `s08410` `S[ARSN]_glow_al`); Dark Edge
(`s08082`); Farron Flashsword and Soul Greatsword (`s08080`); Old Moonlight (`s11601`, dlc2 `s11610`, and dlc2 `s08390` by its
`blendMode` 0, unconfirmed).

**B. Glowing and unlit** (no 609 in the model's FXR nor its proxies; the spell's lights are in other FXRs): the candidates
where the model might be the only source, which only a look in play settles. Divine Pillars of Light (`s04015`, FXR 527202 on a
hit; lights in 527200 at the cast (through its proxy 527600) and 527204 in flight), Chaos Storm (`s34500`, 524515, the flight of Bullet 12451700; lights in
524510 at the cast (through its proxy 524500) and 524514, the flight of the sibling Bullet 12451100), Snap Freeze (dlc1 FXR 528104 drawing `s11603`, the
flight of Bullet 11741030; lights in 528100 at the cast (through its proxy 528000) and 528101, then 528102 and 528103 in the flights of the
sibling Bullet 11741020 and its emitted and hit Bullets 11741000 and 11741010). For Chaos Storm and Snap Freeze the bullets may fly together: whether their lights are alive beside the model is not
in the data. None of the three FXRs has a Proxy node.

**C. Not glowing by their data** (`blendMode` Normal or Source, `S[ARSN]`): the crystals `s04020` to `s04022` (Crystal Hail,
Crystal Magic Weapon, Crystal Soul Spear, Homing Crystal Soulmass, White Dragon Breath; all lit through 523050's proxy to 523000
or their own 609, but Crystal Hail's 523734 and 523735), Boulder Heave (`s11604` Source, `s11605`, `s11606`; their FXRs unlit, the spell lit in 523000 and 523001).

H1 (the glow is marked in the data) is not tested beyond the marks that define it. H2: for group A a 609 is present beside
the model (OBSERVED); whether it is the light's only carrier, and whether the models need anything more, is untested,
workstream 12's to judge.

## In play (Thomas's clips, 2026-11-26)

Thomas cast group B's three spells natively at the Untended Graves (NVIDIA clips `C:/Users/User/Videos/NVIDIA/Dark Souls III/`,
05:00: `Divine Pillars of Light natif.mp4`, `… 05.00.18.02.mp4` Snap Freeze, `… 05.00.36.03.mp4` Chaos Storm; stills by ffmpeg,
the screen's mean level YAVG at 4 frames a second). OBSERVED on the stills: Snap Freeze and Chaos Storm light the walls (blue,
orange, their relief visible) for the whole life of the effect, so their sibling bullets' lights live beside the model: out of
group B. Divine Pillars of Light: the hand lights the character at the cast (527200); the pillars (`s04015`) raise the screen's
mean level from 29 to about 110 by their own drawing, while the character beside them stays dark on their side: the one
candidate left for workstream 12. Thomas's own words: « les trois génèrent bien de la lumière » (the glow, as the stills show).

**Beside the original** (added 2026-11-27 by workstream 12's pilot, on the coordinator's note). Thomas then cast the three in the
original too (the same folder, 05:15 and 05:16: `Divine Pillars of Light original.mp4`, `Snap Freeze Original.mp4`,
`chaos storm original.mp4`); the project chat's sheet of the six clips is kept as
`evidence/I-0145/in-play/native-original-sheet.png` (SHA-256 `cbc2ad46…a564a`; the tiles' modes read from the clips where the quick item differs: the native's character carries the Estus Flask, the
original's the Ashen Estus Flask; Divine Pillars' row is two native tiles then two of the original, Snap Freeze's native then
original; Chaos Storm's two tiles both show the Estus Flask, so their modes are not established by it). The two modes are not the
same character, armour, place in the room or camera, and no moment is paired (D-0299): what follows is a look, INFERRED, not
a comparison. On the two Divine Pillars clips at two frames a second (the pilot's eye): in the original the ground around the
pillars' feet and the character's side toward them are lit while the pillars stand; natively the character stays a dark
silhouette among them (the bright rings on the ground at their feet are drawn in both). So **the pillar (`s04015`) seems to
light its surroundings in the original and not natively**: workstream 12's one spell candidate, to settle on a paired run
(the spell's own start as the clock). Snap Freeze and Chaos Storm look better natively (the coordinator's reading of the
sheet; not looked at again here, and Chaos Storm's pairing not established). The two Divine Pillars sheets the pilot looked at
(two frames a second, 480-pixel tiles) were scratch files, not kept: the clips are the evidence.
Thomas, 05:19: Snap Freeze and Chaos Storm look better natively (« Snap Freeze dégueu en original »).

**The paired run** (2026-12-04 23:32, workstream 12.1, `i144-pl1`; I-0144 RESULT « Divine Pillars of Light paired »): the spell cast
three times at Firelink Shrine in both modes, filmed; the character and the ground at the pillars' feet lit in both, the native's frame
3 to 9 above the original's over the pillars' life (random places). INTERPRETED: the dark silhouette did not show at Firelink, whose own lights
light the character before the cast; the measure counts the pillars' veil too. Open: the Untended Graves paired, a measure without the
veil, Thomas's eye on `sheet-pillars.jpg`.

## Evidence

- `evidence/I-0145/in-play/native-original-sheet.png` (the project chat's sheet of Thomas's six clips, SHA-256 `cbc2ad46…a564a`).
- `evidence/I-0145/run-log.txt`: the last run of the readers and the join (their counts, errors, the inputs' and the three tables' hashes) and the hand check of FXR
  525500.
- `evidence/I-0145/scan/` (`Get-FxrModels.ps1`): 5187 FXRs of the 20 extracted banks read without error; `fxr-models.tsv` 1632
  action-605 draws, `fxr-lights.tsv` 1448 FXRs with a 609, `fxr-refs.tsv` 1566 action-132 references (SFXReference, the Proxy
  node 2001's, F1[0] the FXR drawn). The per-bank 605 counts are I-0063's scan's (`fxr.tsv`), halved for the map banks, which
  that scan counts in two binders each. Checked by hand: FXR 525500 through I-0068's `Read-Fxr.ps1` gives `model=i3000
  blendMode=i4=Add` and one 609; FXR 523022's action 132 is `F1 [i523002]`.
- `evidence/I-0145/params/*.tsv` (`Get-NamedParams.ps1`): Magic, BehaviorParam_PC, Bullet, SpEffectParam, SpEffectVfxParam and
  EquipParamGoods by field name; Data0.bdt SHA-256 `955016AB…2B87`, DSMapStudio 1.11.1's SoulsFormats `1FDDB512…D9BBA`; each
  definition's row size checked against the param's (the Paramdex definitions carry data version 0, the regulation 3).
- `evidence/I-0145/spell-models.tsv` (one row per spell, FXR reached, drawing FXR through the proxies, model, marks),
  `model-emitters.tsv` (per model and drawing FXR, whether that FXR has a 609 and whether a reached effect's closure does), `spell-fxrs.tsv` (per spell: the FXRs reached,
  those in no extracted bank, those lit in their closure) (`Join-SpellModels.py`).

## Uncertainty / unresolved questions

- The moment (cast, flight, hit) is the param field's name, not seen in play; group B is what an in-game look would settle
  (Thomas offered to cast them, 2026-11-26).
- Not walked: `BehaviorParam_PC` (dumped; Behavior 13731000 leads to Bullet 13730000 and FXR 527303, Lifehunt Scythe's, no
  model), `refCategory` 0 references, `Magic.sfxVariationId`, the cast animations' effect events; the 4000000-above rows' use.
- 25 FXR ids the params reach are in no extracted bank and not in I-0063's scan (Chaos Storm's 524511 and 524513, Emit Force's
  525321, Dorris Swarm's 527500 and 527501, ...): counted as drawing nothing.
- `blendMode` 0 and 7 as Add is the schema's guess; the 609 lights' strength and falloff not read (the final reviewer read
  `unk_ds3_p2_0` 0.01 by hand on several A lights, no file keeps it); whether the native traces the FFX 609 lights today is workstream 12's
  question; the models' textures not read (only their MTDs).
- `Magic`'s `refCategory` read as 1 Bullet, 2 SpEffect from the rows (Soul Arrow's refId1 is Bullet 11300000), not from code.

## Reviews at the merge

- Final review (fresh Opus, xhigh, on `main...561b164da`): **H1** the Proxy nodes ignored, two false group B entries (the Heavy
  Soul Arrows), Lightning Stake missing, the crystals' « no 609 anywhere » false: fixed (`fxr-refs.tsv`, the closure in the
  join, the groups rewritten, the coordinator's list corrected). **M1** `blendMode` 0 and 7 not counted: marked `additive?`,
  `s08390` to A with the caveat, C's wording corrected. **M2** the counts (106, 30, five models): corrected to 127 rows, 27
  spells, three B models. **M3** plausible stated as true and unread paths unnamed: restated as OBSERVED, the paths listed.
  **L1** marks unioned over FXRs: now per model and drawing FXR. **L2** fixed paths: the census and the output folder are
  arguments (the game and the tools stay fixed paths). **L3** the walk's silent cut: now an error. **L4** workstream 12's ROADMAP section cites I-0145. **L5** the lights'
  strength: said not read.
- Integrity review (fresh Opus, on `main...3b0f9fa0a`): no change to a judge; **Medium** group B's « another moment » not
  in the data for Chaos Storm and Snap Freeze (sibling flight bullets): restated. **Low** B's lights incomplete (the cast
  FXRs), the 0.01 figure without a file, the counts and hashes without a log (now `run-log.txt`), H2 overstated, L2's wording:
  fixed. Its checks reproduced every count of this RESULT.
- Step review of the fix (fresh Opus, high, `561b164da..3b0f9fa0a`): no High; **M1** `model-emitters.tsv` marked only the
  drawing FXR's own 609, the Heavy Soul Arrows read as unlit there: a `reached_closure_has_609` column added (its « no »
  rows are exactly B and the unlit C draws). **L1** the effects folder an optional argument, a usage check; **L2** B's cast
  lights through their proxies named; **L3** Boulder Heave's wording; **L4** H2 (fixed with the integrity review); **L5**
  status.json updated.
- Its re-review of the answers (`3b0f9fa0a..0f07385bc`): no High or Medium; **L1** Snap Freeze's moments (528101 a cast
  FXR; 11741000 and 11741010 are 11741020's emitted and hit bullets), **L2** a contradiction on the effects folder, **L3**
  `run-log.txt` lacked the join's line and the tables' hashes: fixed.

## Artifacts produced or modified

`Get-FxrModels.ps1`, `Get-NamedParams.ps1`, `Join-SpellModels.py`; the tables above under `evidence/I-0145/`.
