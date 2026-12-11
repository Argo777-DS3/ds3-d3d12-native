# I-0144 result: physical light sources and the traced volumetric fog (workstream 12)

## Conclusion

Tranche 1 (the occlusions first; 2026-11-25): Thomas's question, « a missing occlusion (sun shadows, AO, specular), the
possible one cause of the strong sun and metal reflections, checked before any intensity »: **an occlusion is missing, that
is established (statically); that it is the one cause is not.** The original lays its SSAO, a fine relief term, on the sun
(by the light set's weight), on every local light and on the specular ambient; R7c removed it with the traced GI in its
place, which stands for it on the diffuse ambient only. What the captures show, and no more (the integrity review's H1 and
M1): with every lever built on, 34010010's balustrade is at 55.9 for the original's 55.0 (65.0 today) and the King's chest
in 32000010 at 63.3 for 59.1 (73.8 today), but (1) on the balustrade the native transcription of the original's term gives 1.7 of the 10.5 (step 7 measured the
original's own at 1.0) and the
**new traced term**, which is no part of the original, 6.2: the level is reached mostly by a lever the original never had;
(2) the levers dim the whole frame (34010010: 42.1 for the original's 45.8 and today's 47.8): against its own frame the
balustrade's excess closes by about 42 %, the chest's by about 59 %; (3) on the chest the two terms are not separated.
So the look of the lit hollows is partly this missing term, and the larger part of both gaps is not the occlusion. **Step 7
(2026-11-26) measured it by region**, the shares switched live in both modes and the original run without its SSAO (the
CONTRACT's expected evidence, in the form of shares): the original's own SSAO takes 1.0 of the balustrade's 10.2 and 5.9 of
the chest's 16.5; the fine term alone, laid on the specular ambient too (the original's whole behaviour), takes 2.0 and 6.6
natively: a fair transcription, and the faithful answer; the traced term reaches the original's level on the balustrade by
dimming light the original never dimmed. The rest: on the balustrade the traced diffuse ambient (7.8) over a direct light
that alone equals the original's direct light and baked lightmap ambient together (the two not separable with today's
tools); on the chest about 9 (8.7) that arrive with the cutscene's fill lights (INFERRED: the fills seen in the traced
reflections; step 9 measured a share of 5.5 for the fills in the hits, with the term on). The levers stayed behind test flags (`rt-ao.flag`,
`rt-ao-spec.flag`, `rt-local-cast.flag`, `rt-spec-horizon.flag`) until D-0308; no intensity touched.
**The tranche is built; its exit, Thomas's judgement of the sheets, is pending.** Not answered: the sun on stone in play,
the PT level and Ray Reconstruction's frames, the forward rows (nothing built for them), the local lights' shadows (their
rays meet only the original's local casters). Its default: the traced term (Thomas, 2026-11-26, below).
**Thomas's choice of the default (2026-11-26 01:56 Paris, the project chat, relayed by the coordinator; his words: « L'occlusion tracée. On avait bien dit qu'il n'y aurait plus de raster »): the traced term, not the fine one** (the fine term, a screen-space transcription of the original's SSAO, set aside). D-0308, built at step 9: the term traced alone on by default at the RT level, on the direct light and the specular ambient, none at the PT level (the balustrade's excess closed by two thirds, the King's chest's by a quarter; the sheet for his eye). Not done in this tranche though its CONTRACT named it: the ambient's witness (GB4 against the traced GI, STUDY §3.4): it
measures the ambient, tranche 2's object, and opens that tranche.

Thomas's split (the project chat, 2026-11-25 14:19, his words: « Donc RTAO pour notre rendu RT et pour le PT ce sera
l'objectif du chantier 12 »; the coordinator's reading, relayed: a traced occlusion at the RT level, each source's own traced
shadow at the PT level, no separate occlusion there): recorded with his choice of 2026-11-26 as D-0308. Against it: the fine term is no ray's at either level (said to him in the thread, 14:20), and
`rt-local-cast.flag` tries each source's shadow at the RT level too, a test tool beyond the split, for his eye.

Tranche 2 (the ambient; merged 2026-11-27): on the frames' means the traced ambient is about the baked one's level; what the original had and the native has not is the light sets' fills, which lit the characters and some objects most, and the map too (about a tenth at the Peak, more on Firelink's dark walls). Thomas chose that no light of the characters' own stands in their place, a character darker and truer out of the sun (D-0313); the sky, once read, gives back part of it. The rays took nothing of the sky where the dome is a skinned model (Archdragon Peak's): repaired at step 5 (step 5, one run each across other merged work: its frame from 22 % to 8 % under the original's level, the character's back 60 to 74 for the original's 96, in the sky's cold colour). With the sky read as drawn, the traced diffuse ambient is at the authors' baked level on the frames at three open places, and the factor that would match them is of the order of one (block medians 0.7 to 1.9, wide quartiles; at the High Wall and the Settlement the sky's scale moves the frame little): D-0307's authored strength is the drawn dome's, no scale built (step 7); no ray of nine more zones falls in step 5's failing class and eight of them have a usable sky instance (step 8; what their open places receive not measured). The player's own light is removed by default natively (D-0311, step 6). The Peak's far castle stays flat under the traced ambient: not the cache nor the denoiser (runs: NRD and Ray Reconstruction alike), nor the fog (a worker's code reading); its detail is INFERRED the bake's own (step 8). The sun's baked mask can go at the High Wall and not alone at the Peak, where the lighting's authored direction crosses the scenery; with the sun at the light shafts' direction (the drawn sun's place where checked: Irithyll and the Earthen Peak) and every caster traced, the picture holds together without the bake (step 8). Thomas chose on the sheets (D-0316, 2026-11-27 23:00): the sky at a factor of one, the mask removed everywhere and the sun at its drawn place (confirmed 2026-11-28 00:09), then the sources zone by zone. D-0308's default holds under DLSS, Ray Reconstruction and a forced HDR10 chain, idles at the PT level and costs 0.88 ms of GPU at 1920x1080.

Tranche 4 (the sources; 2026-11-28 and 29, D-0318): every local light casts at the RT level (no 1 m patch: Thomas, 15:31), the
surfaces the rule adds as casters met by the real sources' lights alone (Thomas, 2026-11-29: the free lights and fills keep the original's); each effect light stands at its drawn flame with its size, its shadow rays stopping before the flame (the lantern's
cage no longer shadows its gargoyle); the High Wall's dark grass is shaded by its own alpha-tested cards within about 30 cm, so an
alpha-tested sun caster lets 0.8 of the light through in the main view's sun mask, while seen toward the sun the blades stay dark
(their back faces, no translucency in the game's materials: a separate study). The free lights' pools that every
surface occluding hid (the Cathedral's stairs behind its trees, part of the Archives' alcove) are lit again by that split; Firelink a little darker
with or without it (its lights effect and free ones, no Source: the cause not established); without Ray Reconstruction a pixel traces its four strongest lights. No fill light is cut: the free lights carry most of the interiors' light
(Lothric −60 % without them), each zone's to be replaced by its real sources on a sheet, Lothric first.

Tranche 4's windows, 5c.3 and the fog's cost (2026-12-01): the windows need no emitter (the rays already cross the glass to the
sky); the opaque sky's and the water's fog moved after their draw are two test tools, the sky's no nearer the original at the High
Wall, the water's not witnessed; the traced fog's volume pass costs 0.6 to 2.0 ms of GPU at 1920x1080 (the frame +1.5 to +2.0 ms at
the Road and the High Wall, none at Firelink), measured before 12.1 step 3's defaults (fog_place and the shadowed local lights in play: not
measured; the earlier `local-gpu` arm added 0.13 to 0.21 ms).

12.1 (2026-12-04, lane A): step 1 found the storm view's veil the classic builders' and 34010010 darker by the traced fog's thin
scattering (D-0333: a modern medium, the art kept; D-0334: carte blanche). Step 3: the place's own reference light (M2) is the traced
fog's default (D-0335, albedo bound 16 against it), the local lights in the medium in play at dose 1, cutscenes M2 alone (D-0336).
34010010 within 0.4 to 3.7 luma of DS3's fog. Farron's doorway's cyan (M2's area-mean place) removed at its cause, the place weighted by
the fog seen (« 12.1: Farron's doorway »): the doorway 161 to 83 (the original 54), the Road's sky gap back to D-0320's; the Cathedral bluer.

12.1 suite 12 (2026-12-08, lane A, [RESULT-14](RESULT-14-12.1-suite-12.md)): Smouldering Lake's lava (Thomas: « Non c'est mieux
comme l'original »). The lava has a ray material (`RtRecordFlow`, its flow-mapped textures); a key {area, -1} no act overrides takes
the engine's built-in record's instance rows (the original's 0.25; refuted as the lava's cause, `i144-lv9`: the lava's instance rows
are 0 on both sides; its picture effect not seen). The dark lava's cause: D-0316's added sun casters (the cavern) shadow the lava
key's default white sun, which the original's casters leave lit (`i144-lv12`). Behind `rt-sun-off-masked.flag`, a view whose own
sun is off keeps the original's casters (`i144-lv13`: the lava's spread overlaps the original's, unpaired, the original keeping no
game clock; the stone redder); Thomas refused it as a default (« Alors non, vaut mieux trouver une autre voie », it moves every view
without a sun). The other way, behind `rt-sun-builtin.flag`: a pixel whose light set is the engine's built-in record (a key {area, -1},
18 models seen in the runs' journals, the lava among them) meets the engine's sun casters alone (`i144-lv14`: the lava within a few
units of the original's, unpaired; but the Handmaid's chair white again, YAVG 86.8 against 46.9 without the flag and 41.9 in the
original: not a default as it stands; next, GB1.z on those pixels' sun, INFERRED the original's term). The crystals: no source on either
side (`i144-cr2`).

12.1 GB1.z (2026-12-08, lane A, branch `claude/a-i144-gb1z`, [RESULT-15](RESULT-15-12.1-gb1z.md)): under `rt-sun-builtin.flag` a
built-in set's pixels also take the original's stencil-class-0 mask on light 0 (GB1.z x FC_Mult.z + FC_Add.z, folded into the traced
term only where D-0316's composite override drops it). `i144-g1`: the lava within a few units of the original's (R 223 to 229 against
227 to 229), the chair dark (46.6; 46.8 without the flag, 41.9 in the original; its GB1.z 0). The census (`i144-g2`): the other play
views (Archdragon Peak's and the Road of Sacrifices' starts) unchanged, cutscenes unchanged (INFERRED from the code). The default since
D-0347 (Thomas, 2026-12-08: « Oui »; `i144-g3`: the lava 228 to 232 by default, the chair's witness PASS 46.7, the RtSun zone
+0.15 ms at the lava; `no-rt-sun-builtin.flag` the way back).

12.1 suite 15 (2026-12-08, lane A, branch `claude/a-i144-road`, [RESULT-16](RESULT-16-12.1-haze.md) and [RESULT-17](RESULT-17-12.1-road-peak.md)): the Road's
square of lit haze was the fog's sun through the leaves (0.8 a card) in the banks' wisps; the cards stop the fog's sun by default (D-0348,
`rt-fog-sun-cards-pass.flag` the way back). The Road 12.9 luma under the original on census96's ring before D-0348 (`i144-r1`): the two map-piece trees D-0316 adds to
the sun's casters (their trunks and limbs), kept (D-0348). The Peak's +5.6: the level-1 mist (+4.8), none there now (D-0348); the rest
D-0329's turned sun (INFERRED: not separated). Farron's doorway meets the original (54.7 against 54.9 on D-0348's build, `i144-r7`; the cards rule 0.2 luma at most there and at the Cathedral and Irithyll, 0.5 on the doorway); the Peak bridge's base +14 and +25 after D-0348 (D-0335's reference and
D-0329's turn, Thomas's); the Road 15.8 under the original by the default (`i144-r6`).

12.1 step 4's open rows (2026-12-08, lane A, branch `claude/a-i144-zones`, [RESULT-18](RESULT-18-12.1-zones.md); no default changed): on census96's ring the level-1 mist makes 3.8 of Irithyll's +9.0 and 2.7 of Snowfield's +17.2; the rest the cover's dose 1 (5.8, 8.4) and, at Snowfield, the GI's sky (6.3); the auto exposure does not act there. The Ariandel chapel's -12.3 is D-0318's added casters under its floor fires' effect lights (with those lights on the original's casters +5.4). D-0350 (Thomas, 2026-12-09; lane A's `claude/a-i144-place`; ways back RESULT-18): in m37_00 (Irithyll, Anor Londo) and m45_00 (the Painted World) no mist and the cover at half dose, m45_00's effect lights on the original's casters, by default; the control `i144-z4` meets the sheets: Irithyll +2.2, Snowfield +10.1, the chapel +5.1 (before -12.3), Anor Londo +3.5 (before +8.9).

Tranche 5a (the fog; 2026-11-29, behind test flags, no default changed): the volume lights DS3's own fog. The amounts stay the
original's per pixel; the colour becomes the authored colour times the sun and sky light the fog receives along the view path,
over the area's open-air light (a Fable 5.2 design, D-0315). Under the identity flag the frame equals the original composite's fog without Contrast (0.09 % at Firelink, 0.08 % at the Road
of Sacrifices on the whole frame; the regions within 2 % but one animated region at 2.54 %): the amounts, the set index, the zero rows, the blend and the far plane; the colour law itself is checked by the CPU mirror alone. Lit, Firelink's veil goes; the Road's trunks draw shadow shafts in the volume (seen in the sun's view, not in the lit frame). At Irithyll the city toward the moon turns
milky, where the authored fog is brighter than the area's own light (one record's green above 16, its channels scaled down together); the albedo bounded to 1 takes it back (a test flag; D-0320's default, until D-0335's M2 with bound 16 against the place's light). The law, the albedo's clamp, the phase
and the horizon seam are Thomas's, on the sheets (the pilot recommends the authored law, the bound, g = 0.2).

## Parts

The RESULT is split by tranche (D-0343, 2026-12-07): this index keeps the conclusion, Thomas's requests, the evidence, the
uncertainty and the artifacts; each tranche's text is in its part, moved unchanged. A section named « … » elsewhere in the
repository is found by its heading below (every `##` and `###` of each part, the latter as « within: »). A new tranche writes a new part and a row here.

| Part | Sections |
|---|---|
| [RESULT-01-tranche-1.md](RESULT-01-tranche-1.md) (tranche 1, the occlusions first) | « Tranche 1: the occlusions first »; « within: Step 1: the original's occlusion terms against the traced frame's (static, 2026-11-25) »; « within: Step 2: what the original's SSAO is (static, 2026-11-25) »; « within: The answers to build (the plan) »; « within: Step 3: the occlusion term's stage (a test tool, `rt-ao.flag`; commits `a17fd6b2f`, `1b575d8fa`) »; « within: Step 4: the first captures (2026-11-25, 15:21 to 15:52, build `1b575d8fa`, the ASUS, 1920x1080) »; « within: Step 5: round 2 (commit `e7d7bddc2`; the same worker on the pilot's specification) »; « within: Step 6: round 2's captures (2026-11-25, 16:25 to 16:43, build `e7d7bddc2`) »; « within: Reviews at the merge (tranche 1) »; « within: Step 7: the shares by region, the original with and without its SSAO (2026-11-26, a fresh thread) »; « within: Step 8: the occlusion's keys in play (test tooling, commits `32415c67d`, `5aa8bd6e0`; built, reviewed, not run) »; « within: Step 9: the traced occlusion by default at the RT level (D-0308; commits `6af6cbfe8`, `3b15f37a9`) »; « within: Reviews at the merge (steps 7 to 9) »; « within: Step 10: the character's own light named, the lightmaps' ambient switch, the occlusion's GPU zone (2026-11-27, a fresh thread, Fable 5.2 high) »; « within: Reviews at the merge (step 10, tranche 2's steps 1 and 2) » |
| [RESULT-02-tranche-2.md](RESULT-02-tranche-2.md) (tranche 2, the ambient, and D-0316 made the default) | « Tranche 2: the ambient »; « within: Step 1: the ambient's witness as a picture (2026-11-27) »; « within: Step 2: the fill lights' witness (2026-11-27; built; its runs below) »; « within: Step 2's runs: what the fill lights lit (2026-11-27, 08:30 to 08:47, a fresh thread) »; « within: The chain's other parts (2026-11-27, 08:47 to 09:26; `build-t2c`; 11 runs, clean, restored) »; « within: Step 3: the levers for the sheet, the sun's census redone (2026-11-27; built `build-t2d`, 195 test lines PASS, none FAIL; run: « Step 3's runs ») »; « within: Step 3's runs: the sky's scale, the armoured character (2026-11-27, 10:30 to 11:00; `build-t2d`) »; « within: The held light sources (request 3; 2026-11-27, 11:00 to 11:32; `build-t2d`) »; « within: Reviews at the merge (tranche 2's steps 2 and 3) »; « within: Step 4: what the missed rays take as the sky (2026-11-27, the same thread after the merge; « Next » item 1) »; « within: Step 5: the skinned and wind-moved forward instances' block; Archdragon Peak's sky (2026-11-27) »; « within: Reviews at the merge (tranche 2's steps 4 and 5) »; « within: Step 6: the statics ahead of the slot (2026-11-27, a fresh thread; « Next » items 1, 3, 6, 7) »; « within: Step 7: the sky's strength against the authored ambient, at three open places (2026-11-27, 17:28 to 18:16; `build-t2m`) »; « within: Step 8: the second series read: the sky by zone, the sun's mask and place, the Peak's veil (2026-11-27, 19:29 to 20:46, `build-t2p`; read by a fresh thread from 22:07) »; « within: Reviews at the merge (tranche 2's steps 6 to 8) »; « D-0316 made the default (2026-11-28, a fresh thread, branch `claude/strange-rhodes-90dc5a`) »; « within: The Peak's veil: the bake's witness (2026-11-28) » |
| [RESULT-03-tranches-3-4.md](RESULT-03-tranches-3-4.md) (tranches 3 and 4, the placed lights, every light casting, the Lothric pilot) | « Tranche 3: the placed lights' families and the covered places (2026-11-28) »; « within: Step 1: each placed light's family in the collect (STUDY §2.4) »; « within: Reviews at the merge (D-0316's default and tranche 3) »; « « Next » 4b: every local light casts, every surface occludes (2026-11-28, a fresh thread) »; « within: The runs (2026-11-28, 09:05 to 10:03, the PC entirely free; `build-t4b` for the captures, `build-t4c` for the measure) »; « within: The facing rule and the diagnostics (2026-11-28, the same thread; test tools on the 4b sheets' light pools) »; « within: « Next » 7 read: the High Wall's grass and the Peak's cairns darkened by D-0316 (2026-11-28, from the runs already taken) »; « within: The fill lights cut (Thomas, 2026-11-28 15:22 to 15:31) »; « within: The flames' place and size (Thomas, 2026-11-28 15:31: « si tu corriges les sources lumineuses, pas besoin … de cette rustine ») »; « within: D-0318 made the default (Thomas, 2026-11-28 22:32: « Je suis tes recommandations ») »; « within: Reviews at the merge (tranche 4's « Next » 4b and 7) »; « within: Next (for the thread that follows) »; « The Lothric pilot (« Next » 9, then 8; 2026-11-29, a fresh thread, branch `claude/relaxed-cohen-598747`) »; « within: « Next » 9: the rejected test tools removed (`d6e2d087d`, `7817d4d21`) »; « within: « Next » 8, first series: what the existing levers give back at Lothric (`i144-l1a`, 08:03 to 08:26, `build-l1b`, the ASUS) »; « within: « Next » 8, second series: the windows, the physical reach, the bounces (`i144-l2a`, 08:38 to 08:56, `build-l1b`, the ASUS) »; « within: The method for the other zones (drawn from Lothric; the pilot's) »; « within: Reviews at the merge (the Lothric pilot) »; « Tranche 4's rest (2026-11-29, a fresh thread, branch `claude/hungry-noether-d6108a`) »; « within: The grass's translucency (« Next » 7): to workstream 13b, not built here »; « within: The pools the casters hide (« Next » 8's first half): the unplaced rule, recommended, its default Thomas's »; « within: The emissive triangles as sources (« Next » 8's second half): not built »; « within: Reviews at the merge (tranche 4's rest) » |
| [RESULT-04-tranche-5-fog.md](RESULT-04-tranche-5-fog.md) (tranche 5, the traced volumetric fog (5, 5b, 5m)) | « Tranche 5: the traced volumetric fog (2026-11-29, a fresh thread, branch `claude/inspiring-ramanujan-2b96c0`) »; « within: Reviews at the merge (tranche 5a) »; « Tranche 5b.0: the traced fog made the default (D-0320; 2026-11-29, a fresh thread, branch `claude/inspiring-mclean-6f8bb9`) »; « within: Reviews at the merge (tranche 5b.0) »; « The unplaced rule's walking run (Thomas's condition for its default; 2026-11-29, branch `claude/practical-snyder-7d3b7f`) »; « Tranches 5b.1 and 5b.2: the local lights in the traced fog (2026-11-29, a fresh thread, branch `claude/dazzling-lehmann-c8b8b2`) »; « within: Reviews at the merge (tranches 5b.1 and 5b.2) »; « The shadowed variant's launch states (2026-11-30, a fresh thread, branch `claude/intelligent-zhukovsky-891bfa`) »; « Tranche 5m: the fog's matter (2026-11-30, a fresh thread, branch `claude/unruffled-antonelli-09a24b`) »; « within: The zones and the film (2026-11-30, after the merge, branch `claude/clever-elgamal-45512a`) » |
| [RESULT-05-tranche-5-shafts-sun.md](RESULT-05-tranche-5-shafts-sun.md) (tranche 5, the shafts, the sun and the sky (5c to 5j), the fog's cost) | « Tranche 5d: the traced shafts, the near medium (2026-11-30, a fresh thread, branch `claude/pensive-diffie-7e7562`) »; « Tranche 5e: the sun's place behind a flag, the shafts at openings, 5d's Lows (2026-11-30, a fresh thread, branch `claude/peaceful-ellis-9463c6`) »; « within: Reviews at the merge (tranche 5e) »; « Tranche 5f: the sky casts nothing, the sky's property (2026-11-30 to 12-01, fresh threads, branches `claude/recursing-bell-d0bd20` then `claude/nice-colden-4e8079`) »; « within: Reviews at the merge (tranche 5f) »; « Tranche 5g: the Peak's sun at several positions (2026-12-01, branch `claude/nice-colden-4e8079`) »; « Tranche 5h: the light sets' fills as traced sources, a test tool (2026-12-01, branch `claude/nice-colden-4e8079`) »; « Tranche 5c.1: the bounded forward rows' fog colour, a test tool (2026-12-01, branch `claude/nice-colden-4e8079`) »; « The Road under its trees: three physical causes (2026-12-01, branch `claude/nice-colden-4e8079`) »; « Tranche 5i: each zone's sun against the original (2026-12-01, branch `claude/nice-colden-4e8079`) »; « Tranche 5j: the authored light under cover at a dose, a test tool; the disc follows the sun; the day under the eclipse (2026-12-01, branch `claude/nice-colden-4e8079`) »; « Tranche 5c.2: the effects' fog colour, a test tool that finds nothing to patch (2026-12-01, branch `claude/nice-colden-4e8079`) »; « within: Reviews at the merge (5g to 5c.2) »; « Tranche 4's windows: closed on the evidence and the code (2026-12-01, branch `claude/zealous-kapitsa-51353d`) »; « Tranche 5c.3: the opaque sky's and the water's fog after their draw, two test tools (2026-12-01, branch `claude/zealous-kapitsa-51353d`) »; « The traced fog's cost, a clean measure (« Next » 12; 2026-12-01, branch `claude/zealous-kapitsa-51353d`) »; « within: Reviews at the merge (tranche 4's windows, 5c.3, the cost) » |
| [RESULT-06-tranche-6.md](RESULT-06-tranche-6.md) (tranche 6, its rest, the cutscenes' fills, the bridge, 32000010's hold 9) | « Tranche 6 and tranche 5's rests (2026-12-01, branch `claude/zealous-kapitsa-51353d` restarted from `main` `ab3107b0d`, then `claude/nostalgic-chaplygin-d2e683`) »; « Tranche 6's rest (2026-12-01 21:45 to 12-02, a fresh thread, branch `claude/fervent-robinson-785fce` from `main` `efdbef1fa`) »; « The cover at the PT level (2026-12-02, a fresh thread, branch `claude/agitated-tu-f590f9` from `main` `4772ac75b`) »; « The cutscenes' fills (tranche 6's first item; 2026-12-02, a fresh thread, branch `claude/beautiful-liskov-189d9d` from `main` `1a911b1c6`) »; « The bridge's views, a second placement (2026-12-02, branch `claude/ws12-t6-bridge` from `main` `3b8bc9a24`) »; « The bridge by a chain of short hops; 32000010's hold 9 (2026-12-02, a fresh thread, branch `claude/competent-sutherland-341bdd` from `main` `d03c868d9`) »; « 32000010's hold 9, the second series: the sun's casters (2026-12-02, a fresh thread, branch `claude/gallant-edison-88a89d` from `main` `66088ddf1`) »; « 32000010's hold 9, the third series: the caster's identity (2026-12-02, a fresh thread, branch `claude/festive-pare-d361f4` from `main` `bc6f791ac`) »; « Tranche 6's rest: `FogPass`, fog_apply's GPU test (2026-12-02, branch `claude/ws12-fogpass-test` from `main` `ba0fd68e4`) »; « Tranche 6's rest: t26.a again, the storm state, D-0330 and D-0331 (2026-12-02, branch `claude/ws12-t26a` from `main` `ea65ca80f`) »; « Tranche 6's rest: hold 4's veil in the storm state (2026-12-02, branch `claude/interesting-mayer-3e178e` from `main` `8231a246a`) » |
| [RESULT-07-12.1-steps-1-3.md](RESULT-07-12.1-steps-1-3.md) (12.1 steps 1 and 3, Farron's doorway, the level-only arm) | « 12.1 step 1: the traced fog's share on the storm's effects, at one held moment (2026-12-04, lane A, branch `claude/peaceful-fermi-dc9184` from `main` `d3682ced2`) »; « 12.1, « 34010010 lighter » (2026-12-04, lane A) »; « within: The Peak's turned sun and the cutscenes (Thomas, 2026-12-04 07:08: in play a sun out of frame does not matter, a cutscene losing it would) »; « 12.1 step 3: the traced fog as a modern medium (2026-12-04, lane A; D-0333, D-0334) »; « within: M2, the place's own reference light (`58fd8e122`, test flag `rt-fog-place.flag`) »; « within: M2 on 34010010, the four held moments (OBSERVED, one run each) »; « within: M2 on the Peak bridge, in play (OBSERVED, one run an arm) »; « within: The local lights' dose on 34010010 (OBSERVED, one run a dose) »; « within: M2 the default (`5bc2ec7a7`, `build-a1i`; OBSERVED, one run) »; « within: D-0336: the local lights in play at their physical dose, cutscenes M2 alone »; « within: Reviews at the merge (12.1 steps 1 and 3) »; « 12.1: Farron's doorway, the place weighted by the fog seen (2026-12-04, lane A, branch `claude/competent-northcutt-1deacb` from `main` `93ba70424`) »; « within: Reviews at the merge (12.1 Farron's doorway) »; « 12.1: the level-only arm and the place in motion (2026-12-04, lane A, branch `claude/a-i144-level` from `main` `6a92a967c`) » |
| [RESULT-08-12.1-veils.md](RESULT-08-12.1-veils.md) (12.1 step 2, m32's veils, step 4's tour) | « 12.1 step 2: m32's veils, and the runners borderless (2026-12-05, lane A, branch `claude/a-i144-veils` from `main` `f003ff351`) »; « within: The runners borderless (D-0337) »; « within: m32's veils, the first series (OBSERVED, one run each) »; « within: m32's veils, the second series (OBSERVED, one run each) »; « within: Divine Pillars of Light at the Untended Graves (OBSERVED; the Firelink pairing's M2) »; « within: Step review of the sheets and the lava part (fresh Opus, high, `845bead3b..b5ad94efe`) »; « within: 32000020 in the original without its effects (OBSERVED, one run) »; « within: m32's veils split by their terms (OBSERVED, one run each) »; « within: m32's veils: the sun at the traced hits (OBSERVED, one run a scene) »; « within: D-0338: in cutscenes the traced hits without the sun »; « within: The lava and the crystals as sources: no witness yet »; « within: Step 4's plan (the zones' tour, D-0181; 2026-12-05 05:20) »; « within: Step 4, the eclipse tour (OBSERVED, one run a mode and row) »; « within: Step 4, the day state natively (OBSERVED, one run a row) »; « within: The merge of the veils and step 4 (2026-12-05, branch `claude/a-i144-close`) »; « within: Reviews at the merge (the veils, D-0338 and step 4) » |
| [RESULT-09-12.1-lava-fog-mist.md](RESULT-09-12.1-lava-fog-mist.md) (12.1, the lava and crystals, D-0339's fog (F2 to F7), the mist by place, suite 7) | « 12.1: the lava and the crystals from the game's files (2026-12-05, lane A, branch `claude/a-i144-lava` from `main` `cada3c055`) »; « within: The census (OBSERVED, a Sonnet worker, read-only; `evidence/I-0144/artifacts/emissive-census/REPORT.md`, its TSVs; scripts `tranche-6/census/`) »; « within: The lava's runs (OBSERVED, `i144-lv2`, `build-a6a` = `main` `cada3c055`'s native, 16:55 to 17:15, offline, every save restored by hash, no fault; `tranche-6/runs-lava2.log`) »; « within: The first seconds of play after a cutscene's end (the veils' final review M1; OBSERVED, one run an arm) »; « within: The runners' step review (fresh Opus, high, `541596aa4..c3ff3f452`: Run-AlphaCast -VideoCutscene, Run-I139Cutscenes -Video, Run-I144Fog's part `lava`, the census) »; « within: The far veil (Thomas 2026-12-05 17:29 and 17:30: the High Wall's castle « comme voilé », the Road's first view; OBSERVED, one run an arm) »; « within: D-0339 F5 and F6: the dust and its grains, the code (2026-12-05; Thomas 18:30, 18:31, 18:33; plan `tranche-6/medium/PLAN-D0339.md`) »; « within: D-0339 F2: the far light, the code (2026-12-05 21:15; step 1's arms above) »; « within: D-0339 F7: DS3's Contrast in the traced fog (2026-12-06; the Road's veil) »; « within: D-0339 F4: the High Wall's far shadows (2026-12-06, started) »; « within: D-0339 F6, the grains v2 (Thomas 2026-12-06 02:23 and 02:24; code `8cd244b6f`, `build-a7r`) »; « within: D-0339 F6, the grains v3 (Thomas 2026-12-06 03:02 and 03:03; code `121a6b452`) »; « within: D-0339 F3: the mist, the code (2026-12-06; code `92fa7b8dd`) »; « within: D-0339 F3 v3: the mist's matter, the fog banks (2026-12-06 afternoon; code `71b858944`, branch `claude/a-i144-matter`) »; « within: Reviews at the merge (the mist by place and the roof test) »; « within: 12.1 suite 7: ROADMAP 12.1's leftovers (2026-12-06 evening; branch `claude/a-i144-rest` from `main` `6cdc47d2c`) » |
| [RESULT-10-12.1-suite-8.md](RESULT-10-12.1-suite-8.md) (12.1 suite 8, D-0343's split and ROADMAP 12.1's leftovers) | « 12.1 suite 8: D-0343's split (2026-12-07, lane A) »; « within: The split's step review (fresh Opus, high, `c0b33182c..adbfca1a3`) »; « 12.1 suite 8: the place level's fade at a border (2026-12-07, lane A) »; « 12.1 suite 8: Irithyll's distance, the default's two terms apart (2026-12-07, lane A) »; « 12.1 suite 8: the roof test one thread a cell (2026-12-07, lane A) »; « within: The roof step review (fresh Opus, high, `41a91c482..ffefc65f7`) »; « within: The fixes' step review (fresh Opus, high, `ffefc65f7..a1ce98a93`) »; « within: The check's runs (part `roofcheck`, OBSERVED) »; « within: The default against the build before (part `roofab`, OBSERVED) »; « Reviews at the merge »; « within: The final review (fresh Opus, xhigh, `main` `f7e6de719` ... `efbea1165`) »; « within: The final review fixes' step review (fresh Opus, high, `efbea1165..d8bf98a8b`) »; « within: Its fixes' step review (fresh Opus, high, `d8bf98a8b..230d1092b`) »; « within: The shipped kernel against the build before (part `roofab` again, OBSERVED) »; « within: The integrity review (fresh Opus, `main` `f7e6de719` ... `5ecdcfe3e`) » |
| [RESULT-11-12.1-suite-9.md](RESULT-11-12.1-suite-9.md) (12.1 suite 9, I-0149 T7's fog side, then ROADMAP 12.1's leftovers) | « 12.1 suite 9: T7's fog side (2026-12-07, lane A) »; « within: The step review (fresh Opus, high, `bf48f2604..d3370859e`) »; « within: The fixes' step review (fresh Opus, high, `d3370859e..35735da2a`) »; « within: The third step review (fresh Opus, high, `35735da2a..da3c3c202`) »; « within: The fourth step review (fresh Opus, high, `da3c3c202..f5b5c5a9a`) »; « 12.1 suite 9: step 1 in pictures, the default's cost and the pre-pass's (2026-12-07, lane A) »; « 12.1 suite 9: the roof pre-pass play's default (2026-12-07, lane A) »; « 12.1 suite 9: the walked border filmed, the reviews at the merge (2026-12-07, lane A) »; « within: The final review (fresh Opus, xhigh, `main...claude/a-i144-t7fog`, 09:58 Paris) »; « within: The integrity review (fresh Opus, `main...claude/a-i144-t7fog` at `cc36c5376`) » |
| [RESULT-12-12.1-suite-10.md](RESULT-12-12.1-suite-10.md) (12.1 suite 10, the walked border's darkening) | « 12.1 suite 10: what darkens the frame at the Road's border into m31 (2026-12-07, lane A) »; « The term found: the colour grading's LUT at the fade's end »; within: « Its step review and the blend run », « The default (D-0344), its control run and the reviews at the merge » |
| [RESULT-13-12.1-suite-11.md](RESULT-13-12.1-suite-11.md) (12.1 suite 11, the grains indoors, the lava, the crystals) | « The grains only under a roof (2026-12-07) »; within: « Step 1: the mist's roof rule at each grain », « The runs `i144-gs1` and `i144-gs0` », « Step 2: a cone of cover above each grain », « The run `i144-gs2` », « The run `i144-gs3` and the 30 kept »; « The lava: the views onto its plans from the game's files »; within: « The run `i144-lv3` », « The run `i144-lv4`: the lava seen »; « The crystals »; « Reviews at the merge »; within: « The final review », « The integrity review » |
| [RESULT-14-12.1-suite-12.md](RESULT-14-12.1-suite-12.md) (12.1 suite 12, the lava's look, the crystals' witness) | « The lava's ray material »; within: « A defect found on the way: the unrolled texel loop failed `FlowTraced`'s emission check »; « The run `i144-lv5` » to « The run `i144-lv11` »; « The lava's light: its key's default sun under the sun's casters »; within: « The rule behind a test flag … and its step reviews »; « The crystals' witness »; « Leads left » |
| [RESULT-15-12.1-gb1z.md](RESULT-15-12.1-gb1z.md) (12.1 GB1.z, the built-in sets' class-0 mask, the census) | « The chair's GB1.z, read from `i144-lv14` (no run) »; « The code (commit `c3dbcfbe6`) »; within: its four step reviews; « The run `i144-g1` »; « The census of the keys {area, -1}: where the rule can act »; « The rule as the default »; within: its two step reviews; « The run `i144-g3` »; « Reviews at the merge »; « Leads left » |
| [RESULT-16-12.1-haze.md](RESULT-16-12.1-haze.md) (12.1, the square of lit haze at the Road's start; branch `claude/a-i144-haze`, merged with `claude/a-i144-road`) | « The run `i144-h1` »; « The soft edge »; the runs `i144-h2` to `i144-h7`; « Where it stands »: the fog's sun through the leaves in the banks' wisps, the cards' rule the default by D-0348 |
| [RESULT-17-12.1-road-peak.md](RESULT-17-12.1-road-peak.md) (12.1, the Road darker and the Peak whiter than the original, Farron's doorway, the Peak bridge; branch `claude/a-i144-road`) | the runs `i144-r1` to `i144-r7` (« The Road », « Archdragon Peak », « Farron's doorway and the Peak bridge », « The control », « The cards rule elsewhere »); « D-0348 and its code », its three step reviews; « Where it stands »; « Reviews at the merge » |
| [RESULT-18-12.1-zones.md](RESULT-18-12.1-zones.md) (12.1 step 4's open rows: Irithyll, Snowfield, the Ariandel chapel by term; D-0350's code) | the runs `i144-z1` to `i144-z3` (« The run `i144-z1` », « The run `i144-z2` », « The run `i144-z3` »); « For Thomas »; « D-0350's code and its control » (run `i144-z4`) |

## Thomas's requests of 2026-11-26

Relayed by the coordinator at this thread's opening (2026-11-27 05:03 Paris; his own words not copied here). Each has its
place in the tranches; none is a decision on a default.

1. **The sun's direction, zone by zone**: checked, and adjusted where it is wrong; each zone keeps one fixed hour; no day and
   night cycle. Its place: tranche 2 (the sky as a source: the traced sun's direction against the drawn sky's own sun and
   the area's authored angle). Its ground, read on 2026-11-27 (CODE; a first offline census WORKER, a Sonnet reader's tables in
   `evidence/I-0144/artifacts/tranche-2/sun-census/`, superseded: its directions lack the map's transform and are redone in `sun-zones/`; its formula's constants and its file pairing were not verified, and the counts of ids and the angles below are its): the traced
   sun's one direction a frame is the view's shadow record's (`ShadowSunDirection`: the light set its Shadow Light Id names,
   else its own Angle; in play the view's keys are the area's with id 0, so light 0 of the area's light set 0, as the original's:
   step 10's runs, two zones), while each
   pixel is lit along light 0 of its own light set (15 ids at Firelink, 43 at the High Wall); an area's files hold many
   light-0 directions (34 distinct at the High Wall, up to 160 degrees apart: states and interiors, which ones are drawn
   together not known). So a surface can be lit from one direction and shadowed from another: the zones' table (each zone's
   shadow direction against the light sets its pixels use, from the tour's journals, and against the drawn sky's sun) is
   tranche 2's first reading of this request. The `s` files' ShadowParam rows are the cutscenes'.
2. **The light that emanates from the character**: he wants it removed, and a lantern as Elden Ring's in its place for the
   dark zones. First, what that light is in the code: step 10 (FXR 300, `ChrLanternSlot`). His suspicion: it overexposes the character; his test: cut it
   and compare; a possible link with the chest plate's excess (the relay's wording: Thomas said nothing of a chest plate, his correction of 2026-11-27 19:13; the plate he thought of is the Nameless King's armour in his cutscene). Its place: a step ahead of tranche 2 (the light named, a cut
   behind a test flag, a sheet with and without it); the removal as a default and the lantern (a game addition: an item, its
   model, its light) are his to settle on that sheet. **Settled 2026-11-27 (D-0311, on step 10's sheet): removed natively
   once the ambient is reworked** (tranche 2's last step: built at step 6: the hook on by default in a native run, `chr-lantern.flag` keeps the light,
   `no-chr-lantern.flag` cuts it in the original); the lantern is a workstream of its own (ROADMAP 22, its seed
   [SEED](../../.project/studies/lantern/SEED.md): a royalty-free model to find).
3. **The pyromancy flame (in either hand), the torch and the flaming or glowing weapons**: checked that they really light
   the traced scene, with shadows. Its place: tranche 4 (the flames' shapes); a first check made at the Irithyll Dungeon's bonfire in tranche 2 (« The held light sources »: they light the traced scene as the original's; no shadow from them by default at the RT level, as in the original, by a worker's look at one still a run; the PT level's open).
4. Clouds that pass and a fine skybox: an idea only, [the wish](../../.project/wishes/SKY-CLOUDS.md).

With them, I-0145's addition of the same day: Divine Pillars of Light's pillar (`s04015`) seems to light its surroundings in
the original and not natively ([I-0145 RESULT](../I-0145-spell-model-emitters/RESULT.md) « In play », INFERRED): tranche 4's
emissive models; paired at Firelink 2026-12-04 (« Divine Pillars of Light paired at Firelink »), the Untended Graves open.

## Evidence

- The disassemblies named in the table (`evidence/I-0125/artifacts/dxbc`, `evidence/I-0122/artifacts/dxbc`).
- Step 10 and tranche 2: `evidence/I-0144/artifacts/tranche-2/` (`runs-t2a-*.log`, `lantern/`, `ambient/`, `sun-census/` (two workers' tables; superseded: its directions lack the map's transform, see `sun-zones/`), `chr-lantern-drivers.md`); the runs `evidence/I-0066/artifacts/i144-t2a-*`; the builds `build-t2a` (`2e09dd51e`), `build-t2b` (`f0e4f2c96`'s tree), `build-t2c` (`200871de7`), `build-t2d` (`64bc0759c`'s native tree).
- Tranche 2 steps 2 and 3: `evidence/I-0144/artifacts/tranche-2/` (`runs-t2c-*.log`, `ratio-maps/`, `slot2/`, `sun-zones/`); the runs `evidence/I-0066/artifacts/i144-t2c-*`.
- Tranche 2 step 3's runs: `evidence/I-0144/artifacts/tranche-2/` (`runs-t2d-*.log`, `sky/`, `armour/`, `held/`, `ratio-maps/sky-*`); the runs `evidence/I-0066/artifacts/i144-t2d-*`.
- Tranche 2 steps 4 and 5: `evidence/I-0144/artifacts/tranche-2/` (`runs-t2f-skywitness.log` to `runs-t2j-skywitness.log`, `runs-t2h-default.log`, `ratio-maps/fix-*`, `sky/` (`planche-ciel-repare-peak.png`, `sky-rays-firelink.md`), `readers/`); the runs `evidence/I-0066/artifacts/i144-t2f-*` to `i144-t2j-*`; the builds `build-t2e` (`8bcabc487`) to `build-t2j` (`3dcc5317c`) with their logs. The code: `native/frame/game_bootstrap/12_scene_collect.inc`, `05_selected_scene.inc`, `20_startup_phases.inc`, `native/renderer/scene_pass.h`, `scene_pass_frame.cpp`, `rt_scene.h`, `shaders/rt_reflect.hlsl`, `scripts/thread-affinity-allow.json`, the chain and `Run-StartupTrace.ps1`.
- Tranche 2 steps 6 to 8: `evidence/I-0144/artifacts/tranche-2/` (`runs-t2l-<part>.log`, `runs-t2q-default.log`, `runs-t2q-veil.log`, `runs-t2q-ariandel.log`, `sky-domes/`, `readers-t2l/`, `sky2/`, `sunshaft/`, `veil/`, `veil-dlss/`, `ariandel-t2q/`, `skyzones/`; `ariandel/` the first series' witness set aside); the runs `evidence/I-0066/artifacts/i144-t2l-*`, `i144-t2q-*`, `i144-t2r-*` (`chair-witness-t2r.log`, `runs-t2r-ariandel.log`); the builds `build-t2m` (`70f225fb9`) to `build-t2q` (`4e8ae0492`) and `build-t2r` (`eedb557fb`, the merge's tree, 195 PASS).
- Tranche 5 (the fog): [DESIGN](tranche-5/DESIGN.md), [CODE-MAP](tranche-5/CODE-MAP.md); `evidence/I-0144/artifacts/tranche-5/` (`check.log`, `sheets.log`, `knobs.log`, `measure.log`, `check/`, `sheets/` with `make-sheets.py`, `make-knobs.py`, the TSVs and the sheets, `cost.tsv`); the runs `evidence/I-0066/artifacts/i144-f5a-*`, `i144-f5b-*`; the builds `build-f5a1` to `build-f5e1` with their logs.
- Tranches 5b.1 and 5b.2: `evidence/I-0144/artifacts/tranche-5/` (`series-5b1.log`, `series-5b2.log`, `measure-5b12/`, the builds `build-5b1a`, `build-5b2a` to `build-5b2e`, `build-5b2final` and `build-5b2final2` with their logs); the runs `evidence/I-0066/artifacts/i144-l5b-*`, `i144-l5c-*`, `i144-l5d-*`, `i144-l5e-*`, `i144-l5f-*`, `i144-l5g-*`.
- The launch states and the density (2026-11-30): `evidence/I-0144/artifacts/tranche-5/` (`launch-states/` (the scripts, `sig-nf1.txt`,
  `states-count.txt`, `boxes.py`, `crop.png`), `density/` (the readings and the sheets), `series-states.log`, `series-dump.log`,
  `series-flames.log`, `series-density.log`, `series-densityfar.log`, `series-dn3.log`, `series-nf1.log`; the builds `build-5b2dump`,
  `build-5b2density` to `-3`, `build-dnfinal`, `build-dnfix`, `build-dnfix2` with their logs); the runs `evidence/I-0066/artifacts/i144-s1-*`,
  `i144-d1-*`, `i144-fl1-*`, `i144-dn1-*`, `i144-dn2-*`, `i144-dn3-*`, `i144-nf1-*`; Elden Ring's read: `C:/Users/User/Tools/DS3-Decompilation/study-ws12/er-pl/`.
- Tranche 5m, the matter (2026-11-30): [DESIGN-MATTER](tranche-5/DESIGN-MATTER.md); `evidence/I-0144/artifacts/tranche-5/`
  (`matter/`, `matter3/`, `mz1/` (`mz_measure.py`, `mz-summary.tsv`, `mz-luma.tsv`, `v8_shares.py`, `v8-shares.tsv`,
  `v8_grey_pct.py`, the sheets, the films), `series-5m-check.log`, `series-5m-matter.log`, `series-5m6-matter.log`,
  `series-5m8-matter.log`, `series-mz1.log`, `series-gv1.log`, `series-fm1.log`, `series-fm2.log`, `series-st1.log`; the builds
  `build-5m1` to `build-5m13` (`build-5m13` incomplete) and `main-e0876816b` with their logs); the runs
  `evidence/I-0066/artifacts/i144-m1-*`, `i144-m2-*`, `i144-m3-*`, `i144-mz1-*`, `i144-gv1-*`, `i144-fm1-*`, `i144-fm2-*`, `i144-st1-*`.
- Tranches 5g to 5c.2 (2026-12-01): `evidence/I-0144/artifacts/tranche-5/` (`runs-*.log`, `forward/`, `sunzones/`, `sun-disc-meshes/`,
  `sheets-1201/`), the builds `build-5c*`, `build-5j*`, `build-5k*`; the runs `evidence/I-0066/artifacts/i144-ps1-*`, `i144-p115-*`,
  `i144-fw1-*`, `i144-sz1-*`, `i144-sz2-*`, `i144-rs1-*`, `i144-cg1*`, `i144-zs1-*`, `i144-pk2*`, `i144-cv1*`, `i144-dy1-*`, `i144-fx1-*` to `i144-fx3-*`.
- Workstream 12.1, step 1 and 34010010 (2026-12-04, lane A): `evidence/I-0144/artifacts/tranche-6/storm/` (`run-storm-fc.ps1`,
  `run-storm-split.ps1`, `run-storm-fxr.ps1`, `runs-storm.log`, `storm-fc-variants.tsv`, `storm-fcx-variants.tsv`, `sheet-storm-fc.png`,
  `sheet-storm-split.png`, `sheet-blade-crops.png`, `sheet-blade-all-runs.png`), `tranche-6/c34/` (`run-c34.ps1`, `runs-c34.log`,
  `c34-variants.tsv`, `sheet-c34-a.png`); the builds `evidence/I-0066/artifacts/build-a1a`, `build-a1b` (cache `cache-a121`) with their
  logs; the runs `evidence/I-0066/artifacts/i144-storm-fc`, `-fcx`, `-s-models` (the GPU hang, its dump), `-s-models2`, `-s-trails`,
  `-s-gpu`, `-fxr-nat`, `-fxr-orig`, `i144-c34-a`.
- 12.1 suite 8 (2026-12-07, lane A, [RESULT-10](RESULT-10-12.1-suite-8.md)): `evidence/I-0144/artifacts/s8-border/`, `s8-border2/`, `s8-irithyll/`
  (the split sheets, `irithyll-luma.json`), `s8-roofab/` and `s8-roofab2/` (`roofab.json`, the two sheets each), `s8-dryruns/` (the split's dry runs, old against new); the logs `suite-8/runs-*.log` (in this folder); the builds
  `evidence/I-0066/artifacts/build-s8a` to `build-s8f` with their logs; the runs `evidence/I-0066/artifacts/i144-bd1-*` to `i144-bd3-*`, `i144-ir1-*`,
  `i144-rc1-*`, `i144-rc2-*`, `i144-ra1-*`, `i144-ra2-*`.
- 12.1 suite 9 (2026-12-07, lane A, [RESULT-11](RESULT-11-12.1-suite-9.md)): `evidence/I-0144/artifacts/s9-dxil/` (the programmes
  compared), `s9-splitab/` and `s9-splitab2/` (step 1 against main), `s9-roofcells/` (the cost), `s9-cellsab/` and `s9-cellsab2/` (the
  pre-pass's A/B, Thomas's sheets), `s9-walkprobe/`, `s9-walkfade/` (the walked border), `s9-logs/` (the runs' logs); the builds
  `evidence/I-0066/artifacts/build-s9a` to `build-s9g` with their logs; the runs `evidence/I-0066/artifacts/i144-sx1-*`, `i144-sx2-*`,
  `i144-rx1-*`, `i144-cx1-*`, `i144-cx2-*`, `i144-wp1-*`, `i144-rc9-*`, `i144-wf9-*`.
- 12.1 suite 10 (2026-12-07, lane A, [RESULT-12](RESULT-12-12.1-suite-10.md)): `evidence/I-0144/artifacts/s10-walksnap/`, `s10-walkorig/`, `s10-walkterms/`, `s10-walkblend/`, `s10-walkblend2/`, `s10-walkblend3/` (films' readings,
  curves, logs, the blend's sheets `s10-blend-sheet*.jpg`); the runs `evidence/I-0066/artifacts/i144-ws1-*`, `i144-wo1-*`, `i144-wt1-*`, `i144-wt2-*`, `i144-wb1-*`, `i144-wb2-*`, `i144-wb3-*`; builds `build-s10a` to `build-s10d`.
- 12.1 suite 11 (2026-12-07, lane A, [RESULT-13](RESULT-13-12.1-suite-11.md)): `evidence/I-0144/artifacts/s11-dxil/`, `s11b-dxil/`, `s11-lava/` (the census, `runs-lv3.log`, `runs-lv4.log`, the witness and `lava82a-regions.tsv`), `s11-trails-earlier/`, `s11-trails-gs1/`, `s11-trails-gs0/`, `s11-trails-gs2/`, `s11-trails-gs3/`
  (trails pictures, tables, the series' logs); the runs `evidence/I-0066/artifacts/i144-gs0-*` to `i144-gs3-*`, `i144-lv3-*`, `i144-lv4-*`; builds `build-s11a` to `build-s11d` with their logs (`build-s11d` the merged tree, below).
- 12.1 suite 12 (2026-12-08, lane A, [RESULT-14](RESULT-14-12.1-suite-12.md)): `evidence/I-0144/artifacts/s12-lava/` (the programmes read, `vpo/`, the
  G-buffer tables, `lv5-orig-vs-fix.jpg`, `lv10-orig-vs-native-noffx.jpg`, `lv12-orig-default-masked.jpg`, `lv13-orig-default-rule.jpg`,
  `lv14-lava-orig-default-builtin.jpg`, `lv14-chair-default-builtin-orig.jpg`, `cr2-crystals-orig-native.jpg`, the runs' logs); the runs
  `evidence/I-0066/artifacts/i144-lv5-*` to `i144-lv14-*`, `i144-cr1-*`, `i144-cr2-*`; builds `build-s12*` with their logs.
- 12.1 GB1.z (2026-12-08, lane A, [RESULT-15](RESULT-15-12.1-gb1z.md)): `evidence/I-0144/artifacts/s12-lava/` (`g1-lava-orig-default-gb1z.png`,
  `g1-chair-orig-default-old-gb1z.png`, `g1-regions.tsv`, `g2-peak-orig-default-gb1z.png`, `g2-road-orig-default-gb1z.png`, `g3-regions.tsv`); the logs
  `evidence/I-0144/artifacts/i144-g1.log`, `i144-g2.log`, `i144-g3.log`, `i144-g3m.log`; the runs `evidence/I-0066/artifacts/i144-g1-*`, `i144-g2-*`,
  `i144-g3-*`; builds `build-g1a` to `build-g1g`.
- The study ahead: [STUDY](study/STUDY.md); Thomas's witnesses: [THOMAS-WITNESSES](study/THOMAS-WITNESSES.md).

FIXED-TOUCHED(I-0140 t35 shadow blur): 12.1 GB1.z (RESULT-15): rt_shadow.hlsl's `trace` multiplies a built-in set's pixel's term by RtSunClass0Mask, by default since the branch's `2ad080406` (01's NativeSunBuiltIn); the blur passes, their taps and weights untouched; the creation views' sun pass reads no built-in set (13b copies the sets for the main view alone); no witness rerun (the block itself unchanged: the FIXED gate finds it intact, so no RETEST row).

FIXED-TOUCHED(I-0140 t31 menu self shadow): 12.1 GB1.z (RESULT-15): EncodeNativeShadowMask declares GB1 beside GB3 and fills the class-0 pair on the frames `rt_sun_builtin_now_` names alone (the main view's built-in sets, by default since `2ad080406`); the menu views read no built-in set, so the menu's shadow is unchanged; no witness rerun (the block itself unchanged: the FIXED gate finds it intact, so no RETEST row).

FIXED-TOUCHED(I-0140 t40 menu taa): 12.1 GB1.z (RESULT-15): 01_state.inc's NativeSunBuiltIn turns the built-in sets' rule on by default (`2ad080406`, `cb55988ed`) and gains its comments; the menu TAA untouched; no witness rerun (the block itself unchanged: the FIXED gate finds it intact, so no RETEST row).

FIXED-TOUCHED(I-0140 t31 menu self shadow): 12.1 suite 12 (RESULT-14, the built-in sets' sun): the menu walk's instance id gains bit 21 (kRtInstanceSunEngine) where its mask holds RtMaskSun, the index still in the low bits; no reader uses the id as an index without masking it (rt_view.hlsl's RT_INSTANCE_ID_BITS), and the menu views' sun pass reads no built-in set (13b copies the sets for the main view alone), so the menu's shadow is unchanged with or without `rt-sun-builtin.flag`; no witness rerun (RETEST « Touched since the fix »).

FIXED-TOUCHED(I-0140 t7 cutscene sun): 12.1 suite 12 (RESULT-14, the sun-off rule): CollectNativeShadowState asks ShadowSunDirection its `sets_dark` and reads the record's keys and weight once, before the rule's block; `scene.view_sun_off` and the `native_sun_off_casters` row under `rt-sun-off-masked.flag` alone; the keys, their weight, the direction and the cutscene sun unchanged without the flag; no witness rerun (RETEST « Touched since the fix »).

FIXED-TOUCHED(I-0140 t7 cutscene sun): 12.1, D-0339 F6 (the grains v6, `bba9619a9`, `6aa4928e5`): CollectNativeShadowState copies the view's ShadowParam key areas A and B into `scene.view_areas` (the grains' place) and, with the grains asked, journals their change (`native_rt_fog_motes_place`); the keys, their weight and the cutscene sun untouched; no witness rerun (RETEST « Touched since the fix »).

FIXED-TOUCHED(I-0140 t7 cutscene sun): 12.1 step 3 (D-0336) adds to CollectNativeShadowState, with the fog's local lights on only, the Remo byte's read and the `native_rt_fog_local` row, after `cutscene_view`'s line; the cutscene sun's keys and weight untouched; no witness rerun (RETEST « Touched since the fix »).

FIXED-TOUCHED(I-0140 t7 cutscene sun): 12.1, D-0350 (RESULT-18 « D-0350's code and its control »): CollectNativeShadowState gains, after the mist's place row, the `native_place_rules` journal row on each change of the view's areas while a rule by place is on (64 at most); it only reads `scene.view_areas` and two flags; the keys, their weight and the cutscene sun untouched; no witness rerun (RETEST « Touched since the fix »).

## Uncertainty / unresolved questions

- 12.1 suite 12 and GB1.z (RESULT-14, RESULT-15): the sun-off rule refused as a default by Thomas (2026-12-08); the built-in sets'
  rule with GB1.z keeps the lava lit and the chair dark, the default (D-0347); its census limited to the areas run; refused beside `rt-path.flag`;
  the sun-off rule ran at the RT level only (refused beside `rt-path.flag`, unmeasured at the PT
  level without it); the lava's surface pattern still the native's; the Ringed City Streets' outdoor view about 19 % brighter natively
  (`i144-cr2`, a lead).
- Thomas's eye, waited on (2026-12-06): the grains under `rt-fog-covered`'s cone, the band left under the Archives' arcades (RESULT-13, `s11-trails-gs2`'s hall picture); D-0338's LOG figure; `crop-level-*.jpg`, `sheet-pillars.jpg`, `sheet-farron-door.jpg`,
  `sheet-d35fix-*.jpg`, `sheet-bridge-fix.png`, `storm/sheet-storm-fog.png` and `crop-bridge-br4.png`; whether D-0330 stands
  (`storm/sheet-storm-a.png`); the PT cover (`sheet-coverpt-cp2.png`; the chair unverified); D-0329's tie (45, 75, 90); reflections
  under the cover at D-0262's level; the Lothric sheets (l1a, l2a).
- 12.1 suite 10: one border (the Road → m31) and one LUT pair; which of the frame block's +0x358 and +0x360 gets which name is
  INFERRED (the copy into them not traced); the LutBlend2DTo3DCs disassembly read, not kept; the film-to-journal offset 0.1 to 0.6 s;
  the original still brighter on both sides of that border (about 47 against 31), not this term.
- 12.1 step 2: one run a mode and a cutscene; the same hold differs between runs by its effects (up to 55 in luma), so only a run's
  own variants compare; the pictures read by eye on the pairs; 32000010's white veil read as the sun at the traced hits (D-0338; « m32's veils:
  the sun at the traced hits »); 32000020 cut 3's native light and cuts 0 to 2's sky not yet split; the pillars' light in the
  original not read; the crystals' witness: RESULT-14, `i144-cr2` (no source on either side).
- 12.1 step 2 (D-0338's limits, the final review's M1 and M2): the first frames of play after a cutscene's end measured for 32000010 at the RT level with the TAA (`i144-a3v`, `a3w`, « The first seconds of play after a cutscene's end »), not at RR, the PT level or other cutscenes (the
  histories restarted, the cache cleared, the probes' ambient dropped); D-0338 measured at the RT level with the TAA alone (on RR's
  frames the specular rays keep the sun; the PT level and the path integrator not run).
- 12.1 step 3 (the final review's M2): D-0335's M2 and D-0336's local lights measured at 34010010, the Peak bridge and 5a's seven views
  (`i144-d35`), then under the fog-weighted place (`i144-d2`, « 12.1: Farron's doorway »): Farron's doorway grey (its cyan gone) but
  lighter than the original (83 against 54), the Road's sky gap back to D-0320's; the Cathedral bluer (the upper half's blue over red
  1.344, the original's 1.185) and the albedo bound binding in 4 of Firelink's 5 sets: M2's per-channel reference (the level-only arm, « 12.1: the level-only arm », moves the hue, kept a test tool); Irithyll's distance still hazier (+4.5 over D-0320's) and the bridge's lower frame milkier (+4 to +10 over D-0320's, +9 to +31 over
  the original with D-0329's turn). All held stills: the weighted place in motion (a bright foggy opening entering or leaving the grid, the
  whole view's reference swinging over the 1 s smoothing): a pan by steps since (no settling between 1 s and 2 s at Farron and the Cathedral), the first second after a turn, walking and cuts not seen. Thomas's eye on `sheet-farron-door.jpg`, `sheet-d35fix-*.jpg`
  (the Cathedral's) and `sheet-bridge-fix.png` not recorded. The cost of the new defaults is not measured. D-0336's LOG text defines a cutscene by D-0330's test; the code adds a Remo cutscene playing (34010010): the LOG's words
  wait for Thomas (D-0309).

- 12.1 step 3 (the eighth step review's M1): D-0330's cutscene test (the view keyed on a cutscene file's area) misses 34010010, whose
  view is map-keyed: that cutscene takes play's sun casters, not the original's (every 34010010 series since D-0330). Option: D-0330's
  test with `remo_playing` too, once the Remo byte's edges are read (`remo_flags` in `native_rt_fog_local`). Thomas's or 12.1 step 2's.

- 12.1 step 1 (2026-12-04): each result one run; the blade's lightning drawn natively from shots alone (how often and how bright it
  flashes against the original not measured, no film; the fight's lightning not run); the veil at p86 in six native storm runs of
  seven and in neither original storm run, the classic builders' by elimination (no flag takes them off alone); the GPU hang under
  `no-ffx-models` once, not reproduced; « 34010010 darker » on one native run against one original run, its cause not looked at.
- D-0330 (tranche 6's rest): the frames at a switch between the two casters' rules (a reused scene up to 2 s, the GI cache, probes and
  denoisers' history) not captured; a cutscene act's map-keyed window (the ceremony's cuts 20 to 35) keeps D-0316's rule; whether D-0330
  stands, the storm state showing no gain, is Thomas's (`storm/sheet-storm-a.png`).
- Tranche 5m (stopped): the default unchanged only INFERRED (main against this build -0.3 to -0.5 %, darker at all three zones, no
  repeat run); Irithyll's sky shafts weaker in the matter's run, a phase INFERRED, its self-shadow not excluded; view 8's blue
  streaks across floors (a floor's own cell should read red; `FogCellOrigin` tests the cell's centre pixel, INFERRED); the floor rule
  ran in `i144-st1` alone, at two places, and `RT_FOG_GROUND_FLOOR` has no CPU mirror or journal field; whether the stopped
  matter's code stays behind its flags or goes is Thomas's, open.
- Tranches 5b.1 and 5b.2: one run a variant and a place, standing views (the local term point-sampled at the cell's centre: aliasing near a flame in motion not looked at); the shadowed variant's two launch states at Firelink: the flames' two layouts (D-0318), INFERRED with a control that agrees (the section « The shadowed variant's launch states »); a torch in a corridor, a light behind a pillar not run; the cost not measured; a cell of count 0 loses its local light (a named limit); outside the light grid no local light.

- The two witnesses are cutscene holds at the RT level without DLSS; DLSS with Ray Reconstruction, a forced HDR10 chain, the PT level and two other render sizes
  were run at the hold since (the `holds` and `sizes` parts). Still open: the sun on stone in play, Archdragon Peak against its original
  at the hold (step 4's Reference stills not comparable), the PT level's picture (run for the term's idling, its frames not compared).
- The specular ambient's gain on the chest is mostly the fine term's (step 7: 4.6 of it alone, 6.9 with the traced one: the
  traced term carries about 2.3 of it); the
  forward rows' share (row 9, `FC_SSAOParam.x` = the material's `g_SSAOFactor`, WORKER) is not measured.
- Step 7's limits: one run a mode and a variant; shares of displayed luma; the original's baked lightmap ambient inside its
  « without the four »; the fills' part on the chest and the bounce's owner on the balustrade INFERRED; the SSAO level of
  the originals' « on » runs not read; the keys of step 8 not pressed by any run (a play session's only).
- The history follows the camera's motion alone: a contact's trail behind a moving body (step 3's L2) is not looked at in
  play.
- Which map pieces carry the local casters' category (step 6): a census of `RtMaskLocal` by area.
- `FC_SSAOParam.x` and the forward rows' share; the writer of the stencil bit 0x10; `giOcclusionRate`'s and `AOFields`'
  readers (WORKER: none found in the records).
- The default (D-0308) has run with TAA at 1920x1080 and, since, under DLSS Quality with Ray Reconstruction, a forced HDR10 chain on an SDR screen, the PT level,
  1280x720 and 1600x900 (the final review's L10; « The chain's other parts »); still not run: a resize in play, a real HDR screen. Its GPU cost is 0.88 ms at 1920x1080 with TAA
  (the `measure` part); its targets stay allocated while the stage idles (L4).
- The denoisers' part in the flat shade (the normal detail under NRD or Ray Reconstruction) is not looked at yet.
- Step 10: the light of radius 5 near the camera at the Irithyll Dungeon bonfire is not named; the player's own light is checked on one bare-chested character at two places (no metal chest plate, no PT level); dummy point 203's place not read; the lantern slot's drivers are a worker's reading (`chr-lantern-drivers.md`).
- Tranche 2 step 1: one run a variant and a place, play views (not frozen); no sky-facing shaded region measured alone; the sets 100, 110, 111 as the characters' INFERRED; the Peak's veil with the traced ambient not explained.
- Tranche 2 steps 2 and 3: one run a variant and a place; the ratio maps are of JPEG screen shots brought back to linear light, play views whose poses, flames and mist differ between runs; the fill witness's bounce is in its frames; the sets 100, 110, 111 as the characters' and the objects' still INFERRED (the maps agree); the levers of step 3 (`build-t2d`) run once a scale and a place (« Step 3's runs »); the light shafts' sun as the drawn sun's place not checked on a picture.
- Tranche 2 steps 4 and 5: the probes' rays are those of the forward objects' boxes near the camera, at one place a map; the mechanism of Firelink's downward misses (a start under the floor) INFERRED; which other zones' domes are skinned is not known; the before/after at the Peak is one run each across other merged work; the census reads a placed instance's storage once (its meshes and BLAS copied under the shared lock, a storage with pending geometry taken as none).

- Tranche 2 steps 6 to 8: one run a variant and a place; the sun's sheets at two zones; the veil's pattern in the bake INFERRED (GB2 and GB4 not dumped); Ariandel read on hold-2 alone with regions picked by eye, the fills' share not cut in an original run; the drawn sun's place checked at Irithyll and the Earthen Peak only.
- Tranche 5e: one run a variant and a place; the census's camera the arrival's, the turn not checked; the posed models in calm air not
  sampled; the woods' reading (no ray defect found; the fills a share of the gap, the rest unexplained) rests on four views at two places
  and the High Wall's one; the sky witness's rows vary within a run (0 to 1.5 % at the Cathedral).
- 12.1 suite 7: the place level's fade (behind its test flag, again since suite 8's final review) proved by its unit tests (build-s7e, the final tree's) and the reviews' algebra, not seen on screen (the walk missed the border);
  the roof test's cost one run an arm at two places, on build-s7a's shader (suite 8 reworked that path: its cost not remeasured); Farron's open swamp two points, one run an arm, its banks' share under the canopy
  INFERRED from the eye's openness; the post-cutscene film one cutscene (32000010), one run a level.
- 12.1 suite 8, for Thomas: D-0343 asked « a shared module and short runners »; the scripts were split into dot-sourced pieces a
  runner instead (no module; the save tables, `$add` and the run checks still duplicated between Run-I144Fog and Run-I144Step10),
  the step review's M3 ([RESULT-10](RESULT-10-12.1-suite-8.md)): the pieces kept, the coordinator's choice on Thomas's delegation (2026-12-07 06:01 Paris), not his word; a module if he asks.
- 12.1 suite 8: the fade still a test flag (`rt-fog-mist-fade`; the final review's H1 took back its default), its look not seen (a teleport's arrival hides it behind the map's load; a walk across a border not filmed);
  the reworked default path's cost the build before's within 0.05 ms (suite 9's `roofcells`, [RESULT-11](RESULT-11-12.1-suite-9.md)), its picture
  the same at the Road and Firelink within two launches a build on the shipped kernel (`roofab`, `i144-ra2`; a change under that noise not excluded; on build-s8d,
  `i144-ra1`, three of Firelink's four cross pairs lay above its same-build pairs);
  Irithyll's distance and the bridge's base read as D-0335's place reference, for Thomas's eye on `s8-irithyll/sheet-irithyll-split-*.jpg` (one run an arm, the
  run-to-run spread not measured); the roof pre-pass, play's default since 12.1 suite 9 (RESULT-11: on the shipped kernel 0.09 to 0.35 % of the cells differ from the per-ray test, about one in 100,000 of another kind at the Road, none in practice at Firelink; the whole frame within two launches' noise at Firelink, at the Road at most a few hundredths of a step, INFERRED; 0.19 to 0.22 ms saved; the per-ray test behind `no-rt-fog-roof-cells`, the sheets `s9-cellsab` Thomas's):
  fog_roof's and fog_solve's values differ in 0.09 to 0.23 % of the cells (build-s8d, before fog_solve_roof's own build: not rerun on it), 1 in 130,000 of another kind at the Road (cause INFERRED: rounding at the gates).

## Artifacts produced or modified

- 12.1 step 2 (`claude/a-i144-veils`): `Run-I144Veils.ps1` (series 1 and 2, -OrigFlags, -Scenes, -Variants, -OrigVariants), `Make-I144VeilsTriple.py`;
  `Run-I144Fog.ps1` part `lava` and its teleport check; `tranche-6/medium/Make-I144PillarsSheet.py` (pillars-graves, the client crop),
  `Make-I144LavaSheet.py`; `I-0140-effect-families/Run-I140Spells.ps1` family `pillars-graves` and `attune-pillars-graves.txt`;
  `I-0139-game-tour/Run-I139Tour.ps1` borderless and `Make-I139Pairs.ps1` cropped by each run's client.
- 12.1 the level-only arm, the pillars, step 2: the code of « 12.1: the level-only arm » (its files there); `Run-I144Fog.ps1` parts `level`, `pan` (turns nothing), `pansteps`; `Run-StartupTrace.ps1`'s flag lists; `tranche-6/medium/Make-I144LevelSheets.py`, `Make-I144PanSheets.py`, `Make-I144PillarsSheet.py`. Evidence: `evidence/I-0144/artifacts/tranche-6/level/`, `pillars/`, `cutscenes/`, `runs-level.log`, `runs-pan.log`, `runs-pansteps.log`, `runs-pillars.log`; the runs `i144-lv1-*`, `i144-pn1-*`, `i144-ps1-farron-*`, `i144-ps1-cathedral-*`, `i144-pl1-*`, `i144-ct1-*`; builds `build-a3b` to `build-a3e`.
- 12.1 suite 8: D-0343's split (`Run-I144Fog.ps1` with `I144Fog-PartsA.ps1`, `I144Fog-PartsB.ps1`, `I144Fog-Preflight.ps1`, `I144Fog-RunChecks.ps1`;
  `Run-I144Step10.ps1` with `I144Step10-Parts.ps1`, `I144Step10-Runs.ps1`; `Run-AlphaCast.ps1` with `AlphaCast-PilotA.ps1`, `AlphaCast-PilotB.ps1`;
  `tools/Test-DotSourcedPieces.ps1`, `tools/Compare-RunnerDryRuns.ps1`); the parts `border`, `border2`, `irithyll`, `roofcheck`, `roofab`, `roofcells`;
  `suite-8/Make-I144BorderSheet.py`, `Make-I144IrithyllSplit.py`, `Make-I144RoofAB.py`; the code: `native/renderer/shaders/rt_reflect.hlsl` (FogRoofOf,
  fog_roof, fog_solve and its build fog_solve_roof, FogRoofCheck), `rt_fog.h`, `rt_scene.*`, `scene_pass.h`, `scene_pass_lighting.cpp`,
  `native/frame/game_bootstrap/` (`12_scene_collect`, `20_startup_phases`), `native/frame/rt_scene_test.cpp`, `native/frame/Build-GameBootstrap.ps1`;
  `Run-StartupTrace.ps1` (the roof flags, `rt-fog-mist-fade`).
- 12.1 steps 1 and 3: `native/renderer/rt_fog.h`, `rt_scene.*`, `scene_pass.h`, `scene_pass_frame.cpp`, `scene_pass_lighting.cpp`,
  `model_frame.h`, `shaders/rt_reflect.hlsl` (fog_place, FogEval's place reference, the dose); `native/frame/game_bootstrap/` (`01_state`,
  `04_updates_and_test_tools` ReadRemoFlags, `05_selected_scene`, `10_options_and_passes`, `12_scene_collect`, `13b_prepare_model_frame`,
  `20_startup_phases`), `native/frame/rt_scene_test.cpp` (the place, the dose; WarmTotal's expected values +1 with `kWarmFogComputes` 4),
  `native/frame/Build-GameBootstrap.ps1` (the place's and the bound's constants compared), `scripts/thread-affinity-allow.json`
  (`fog_local_view`); Run-I144Fog.ps1 (bridgem2, d35, the place, local and bound checks; the near check `[,}]` as `place` follows it),
  Run-StartupTrace.ps1 and Run-AlphaCast.ps1 (the new flags, the share bit); `tranche-6/` sheets scripts and `medium/STUDY-MEDIUM.md`.
- Tranches 5g to 5c.2: `native/frame/game_bootstrap/` (`01_state`, `03_engine_cpu_owners`, `04_updates_and_test_tools`, `05_selected_scene`,
  `06_pass_programmes`, `10_options_and_passes`, `12_scene_collect`, `20_startup_phases`, `21_effects`, `22_setup`), `native/frame/effect_draw.*`,
  `native/renderer/cover_light.h`, `shaders/cover_scale.hlsl`, `scene_pass*`, `rt_lights.hlsl`, `rt_reflect.hlsl`, `native/frame/rt_probes_test.cpp`;
  the judges: `scripts/thread-affinity-allow.json` (`ApplyNativeRtFogForward`'s four rows, `ApplyNativeRtFogEffect|offered`, and
  `PublishNativeSunDisc|rows`' reason rewritten to the sun's turn and the zones, still under `native_sun_disc_lock`), `scripts/Test-ThreadAffinity.ps1`
  (its scope widened), `Run-StartupTrace.ps1` (the new flags), `Run-I144Fog.ps1` (the parts `forward`, `cover`, `effects`), `Run-I139Tour.ps1`.
- Code (test tools off by default; since step 9, D-0308, the traced term on by default at the RT level): `native/renderer/shaders/rt_ao.hlsl` (new), `rt_lights.hlsl`, `rt_reflect.hlsl`,
  `native/renderer/rt_scene.*`, `scene_pass*.{h,cpp}`, `native/world/light_producers.*`, `native/frame/game_bootstrap/`
  (`01_state`, `04_updates_and_test_tools`, `10_options_and_passes`, `12_scene_collect`, `20_startup_phases`),
  `native/frame/rt_scene_test.cpp`, `native/frame/Build-GameBootstrap.ps1`.
- Runners: `investigations/I-0066-independent-native-startup/Run-AlphaCast.ps1`, `Run-StartupTrace.ps1` (the flags' names, the
  variant bits' mask and digits).
- Step 7: `Run-I144Shares.ps1` (the chain), `Read-I144Shares.py` (the reader); `evidence/I-0144/artifacts/tranche-1/shares/`
  (the logs, the tables, the summaries); the runs `evidence/I-0066/artifacts/i144-t1h-*`. Step 8:
  `native/frame/game_bootstrap/04_updates_and_test_tools.inc`, `15_cpu_service_and_input.inc`, `16b_rekindled_overlay.inc`,
  `tools/Launch-DS3-DX12-Test.ps1`, `investigations/I-0089-test-tools/USAGE.md`. Step 9 (D-0308, the default): the same
  `game_bootstrap` files and `scene_pass*`, `rt_ao.hlsl`, `rt_lights.hlsl`, `Run-StartupTrace.ps1` (`no-rt-ao`),
  `Run-I144Default.ps1` (new), `Run-I144Shares.ps1` (`no-rt-ao` on its `-nat` run); its run's tables in
  `evidence/I-0144/artifacts/tranche-1/shares/` (`*-t1j*`), its sheet `tranche-1/default-t1j/original-before-after.png`, the
  runs `evidence/I-0066/artifacts/i144-t1j-*`; the builds `build-t1g` to `build-t1n` (`build-t1n`, `ed3549ee0`, the final tree; `build-t1m` `c038adfed`, 195 test lines PASS).
- Evidence: `evidence/I-0144/artifacts/tranche-1/` (stills, sheets, `levels.tsv`, `regions.tsv`, `round2/`), `runs/` (the
  runs' logs), the builds `build-t1a` to `build-t1f`; the runs `evidence/I-0066/artifacts/i144-t1a-s1-nat` (the fault),
  `i144-t1b-*`, `i144-t1c-*`.
- Step 10 and tranche 2: the code files `native/frame/game_bootstrap/` (`01_state`, `04_updates_and_test_tools`,
  `04c_scene_witnesses`, `07_scene_lighting`, `20_startup_phases`, `22_setup`), `native/renderer/gpu_zones.h`, `scene_pass.h`,
  `scene_pass_frame.cpp`, `scene_pass_lighting.cpp`, `Run-AlphaCast.ps1`, `Run-StartupTrace.ps1`; `Run-I144Step10.ps1` (the chain),
  `Read-I144Stills.py`, `Make-I144Sheet.py`, `investigations/I-0128-rt-path-tracing/Get-R8Gpu.ps1` (its zone list).
- Tranche 2 steps 4 and 5: the code files `native/frame/game_bootstrap/12_scene_collect.inc`, `05_selected_scene.inc`, `20_startup_phases.inc`, `native/renderer/scene_pass.h`, `scene_pass_frame.cpp`, `rt_scene.h`, `shaders/rt_reflect.hlsl`, `scripts/thread-affinity-allow.json`, `Run-I144Step10.ps1` (the chain's `skywitness` part), `Run-StartupTrace.ps1`; since step 5 the skinned and wind-moved forward instances' block is a new default (no flag); the witness (`rt-sky-witness.flag`) and the census stay test tools, off by default. Evidence: see « Evidence » above.
