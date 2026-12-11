# The late game's eclipse: the map ceremony (a static study, 2026-12-01)

Thomas, 2026-12-01 09:30: « Regarder si c'est pas possible de désactiver/activer le drapeau dans le jeu qui gère l'éclipse de fin de jeu
pour revenir à la première version de la map où il fait bien jour » (the High Wall, the Road, Farron, the Settlement); study first,
nothing by default. A Sonnet subagent's read-only study of the extracted EMEVD (`gamedata-i0138/bosses/event_*.emevd.dcx`, the same as
`gamedata-i0113/t37/`), decoded with `Read-Emevd.py` (its own DCX and EMEVD reader, the instructions named from DarkScript3's
`ds3-common.emedf.json`), and of the ceremony params (`evidence/I-0067/queries/gparam/ceremonyparam.tsv`, the fields per
`investigations/I-0138-modern-post-chain/RCA-SHAPE3.md` §1.2). Nothing launched, nothing viewed.

## The switch (OBSERVED in the scripts)

Common event 230 (event_common, started by common event 0) ends at once if flag 230 is on; else waits for flags **9314 and 9318** both
on, then `Set Map Ceremony(area, block, 10)` for m30_00 (High Wall), m30_01 (Lothric Castle), m34_01 (Grand Archives), m31_00 (Undead
Settlement), m33_00 (Farron Keep and the Road of Sacrifices, one map) and m35_00 (Cathedral of the Deep), and sets flag 230.
- 9314 is set by m37_00 event 13700800 on entity 3700800's defeat, 9318 by m39_00 event 13905811 on entity 3900800's. INFERRED from the
  entity ids and I-0139's rows: Aldrich, Devourer of Gods, and Yhorm the Giant. **The eclipse: Aldrich and Yhorm both defeated.**
- No other script of the 14 decoded (common, common_func, m30_00, m30_01, m31, m32, m33, m34_01, m35, m37, m38, m39, m40, m41) sets
  ceremony 10 on these maps, nor sets them back to 0.
- Ceremony 10's rows (AABB0010): MapStudio layer 10 and gparam base 10 for all six (`mNN_BB_xx10` in place of `xx00`; the fields'
  meaning INFERRED from the RCA). Whether the eclipse sky (`o008960_9500` at m30_00, `_9000` m30_01, `_0000` m31, `_2000` m33, `_6000`
  m35) is a layer-10 part: not read (the MSBs not parsed).
- m31_00 alone is set again at each load by common event 232: ceremony 0 while flag 230 is off, 10 once it is on; 20 or 30 while the
  player stands in m30_00, m30_01, m34_01 or m40_00 (INFERRED: the Settlement seen from afar), unless flag 8221 (meaning not found).
- Firelink (m40_00): common event 231 sets ceremony 10 with no flag when the world loads with the player outside m40_00 (INFERRED: « the
  Cemetery of Ash left », not the eclipse); nothing there reads 9314 or 9318. m32_00's ceremonies 10 and 0 are the Peak's bell and its
  boss, not an eclipse.

## Not determined

Whether the engine saves a map's ceremony (event 230 ends at its first line once flag 230 is on, so nothing re-sets the five maps on a
later load: either the ceremony is saved or the flag is not); whether a ceremony set in the map the player stands in applies at once or
at the next load (the setter's handler not read); the layer-10 parts; the `_xx10` gparams' content; flag 8221; who sets m40's ceremony 20.

## Consequences for a test (offline, a save copy)

- Eclipse from a daylight save (9314, 9318, 230 off; Thomas's Argo save before Vordt, RESULT 5i): `Run-AlphaCast -SetFlag "9314 1;9318 1"`
  once the world is up, then a warp or a reload into the map. Never 230 first (it ends event 230 before the ceremonies).
- Daylight on a late save: clearing the flags does not bring the five maps back (no script sets 0); only m31 follows flag 230 at its next
  load. A daylight late game needs the ceremony itself held at 0 for those maps (the engine's ceremony store or its setter), a code
  change and Thomas's choice.
- Built since (2026-12-01): `day-ceremony.flag`, [CEREMONY-ENGINE](CEREMONY-ENGINE.md)'s Option C (the row lookup remapped), a bounded
  run's test tool, nothing by default (RESULT « Tranche 5j »).
