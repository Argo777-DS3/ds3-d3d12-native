# CEREMONY-ENGINE: how DS3 1.15.2 stores and applies a map's ceremony (static read, 2026-12-01)

Binary: DarkSoulsIII.exe 1.15.2, sha256 ef5e07c5... (GhidraMCP `get_program_info` checked). Tags: OBSERVED = read in the decompile/disassembly/bytes;
INFERRED = deduced, not read. Addresses are VAs (image base 0x140000000). Names are the pilot-less raw `FUN_` names unless stated.

## 0. Answer in ten lines

1. The store is the **ceremony key field `+0x64` (int) of each record of the world's map-block list**: list = `[DAT_14475abd0 + 0x10]`
   (count `+0x18`, array `+0x20`, stride 0x70; record `+0x08` = map id u32 with area at byte 3, block at byte 2; record `+0x20` = block index).
   `+0x64 = (area*100 + block)*10000 + ceremony` (built only by `FUN_14098B560(out, &mapId, ceremony)`). OBSERVED.
2. Writers of that field: EMEVD `2003[57]` and `2003[59]` (inline in the bank-2003 dispatcher `FUN_1407AD0C0`), the cutscene attachment `FUN_140CCC700`
   (2002[8]/[9]/[10] via `SetupCeremonyParam`), the record constructor `FUN_140616660` (initial value), the load-time restore `FUN_140628C10`
   (from the save array) and `FUN_1408EA490` (current map from the step's `+0x4C`). All but the constructor go through `FUN_14098B560`. OBSERVED.
3. The apply function is **`FUN_140616D20(record)`**: reads CeremonyParam row `record+0x64` (`FUN_140E27270`); if row `+0x18` bit 0 is set it only asks
   for a reload of the current map (`FUN_1406280B0`: `GameMan+8 = 1`), else it runs `FUN_140616AF0(record)` (layer, gparam base, ...) at once.
   The same `FUN_140616AF0` also runs at block creation (`Block_CreateDispGroups_14061DF10`). OBSERVED.
4. The condition `IF Map Ceremony State` (3[28]) compares `record+0x64 % 10000` with the given ceremony (`FUN_1405247D0`), and is TRUE when the map is
   not in the list. OBSERVED.
5. Save: the store is **serialized**: the 32 shorts at `GameMan+0xC6E` (`GameMan = [DAT_14475AC00]`, 0xD10 bytes) are rebuilt from the records at save
   time (`FUN_14062B6D0`) and read back verbatim at load (`FUN_1406296B0`); at map load they are copied into the records (`FUN_140628C10`). OBSERVED.
6. Applied at once in the current map (no reload) for every CeremonyParam row of the six maps (`+0x18` = 0 for all of them). OBSERVED (rows) + chain
   OBSERVED; the per-frame step that moves the layer mask into the part managers is INFERRED as per-frame (caller chain read, period not).
7. Narrowest hook: **detour `FUN_14098B560`** (33 bytes, leaf) and force `ceremony := 0` for the six maps (and for the ceremony values you choose). Covers
   every writer, hence the param row, the layer, the gparam base, the condition tests, the save and the load restore. See section 6 for what it does
   not cover and the side effects.

## 1. The EMEVD handlers (OBSERVED)

How the dispatchers were found: the Remo handlers `140473CF0..140474E90` have only `.pdata` references; a raw rel32 scan of the mirror (`CerRel.java`)
found their callers at `1407B34F7..1407B3C2E` = the bank-2002 dispatcher `FUN_1407B3410`. Bank dispatchers share the prologue
`mov rax,[r8+0xB0]; mov ecx,[rax+4]; dec ecx; cmp ecx,N; ja default; lea rdx,[image]; mov ecx,[rdx+rcx*4+TABLE]; add rcx,rdx; jmp rcx`
(`CerPat.java 498B80B00000008B4804` gives 7 hits: bank 2004 `1407AA710` N=0x3C, bank 2003 `1407AD0C0` N=0x50, condition bank 3 `1407AF920` (no DEC) N=0x27,
bank 1003 `1407B06xx` N=0xD4, `1407B1928` N=0xB (a 12-instruction bank), bank 2005 `1407B2080` N=0x12, bank 2002 `1407B3410` N=0xB).
`r8+0xB8` = pointer to the decoded argument block (when null, `FUN_140E0A110` builds it from `[r8+0xB0]+0x10`); `FUN_1404C2AB0` converts an entity id.
The emedf indices equal the table index + 1 (bank 2003: 80 entries at table RVA `0x7AF7BC`; 2003[2] Set Event Flag, [14] Warp calling `FUN_1404869A0`).

### 1.1 Bank 2003, instruction 59 `Set Map Ceremony(u32 area, u8 block, u32 ceremony)` at `1407AEF63` (function `1407AD0C0`)

```
rbx = args                                    ; [rbx]=area (u32), [rbx+4]=block (u8), [rbx+8]=ceremony (u32)
r8  = [DAT_14475abd0]; if null -> return      ; the world map manager
r8  = [r8+0x10]                               ; the map-block list
key = (( (area<<8) | block ) << 16)           ; mapId word: area byte 3, block byte 2, rest 0
rdi = FUN_140524780(list, &key)               ; = list lookup FUN_14061EC10 -> list[idx] (stride 0x70) or 0
if rdi == 0 -> return                         ; a map not in the list is ignored (silently)
FUN_14098B560(&tmp, rdi+8, ceremony)          ; tmp = (area*100+block)*10000 + ceremony
[rdi+0x64] = tmp
FUN_140616D20(rdi)                            ; apply, at once
```
Instruction 57 `Set Current Map Ceremony(u32)` at `1407AEE4B` is the same with the record `list[ [DAT_14475abd0+0x20] ]` (current index). 
Evidence: `list-bank2003b.txt` (linear listing of `1407AD14F..1407AF771`), cases at `1407AEE4B` and `1407AEF63`; the dispatch table read with `read_memory 1407AF7BC`.

### 1.2 Cutscene instructions (OBSERVED for the body, RCA-SHAPE3 §1.2 for the wiring)

`2002[8]/[10]` (`1404743B0`) and `2002[9]` (`140474640`) call `FUN_140CDB5A0(request, ceremony, flag, &mapId)` which builds a `SetupCeremonyParam`
attachment (`FUN_140CCC640`, vtable `14293E780`). Its body `FUN_140CCC700(att)`:
```
if [DAT_14475abd0] == 0 return
list = [[DAT_14475abd0]+0x10]
rec  = (att+0x18 == -1) ? list[ [DAT_14475abd0+0x20] ] (current) : list[ FUN_14061EC10(list, &att.mapId) ]
if rec: rec+0x64 = FUN_14098B560(rec+8, att+0x14 /*ceremony*/);  FUN_140616D20(rec)
```
Flag 1 at the end of the cutscene, flag 0 at its start (RCA: slots `140CCC6E0/F0` test `[rcx+0x10]`; INFERRED for the timing).

### 1.3 Bank 3, instruction 28 `IF Map Ceremony State(s8 group, u8 state, u8 area, u8 block, u16 ceremony)` at `1407B0286` (function `1407AF920`)
`key = ((area<<8)|block)<<16`; `FUN_1405246E0(&key, ceremony, state != 0)` allocates a 0x30-byte condition node (vtable `1427A2780`, key `+0x20`,
ceremony `+0x24`, wanted state `+0x28`). Its evaluator is vtable slot 1 = **`FUN_1405247D0`**:
```
r = true
if [DAT_14475abd0]: idx = FUN_14061EC10(list,&key); if 0<=idx<count: rec = list[idx];
    c = rec[+0x64]; c = (c < 0) ? -1 : c % 10000;  r = (node[+0x24] == c);  if node[+0x28]==0: r = !r
node[+0x10] bit0 = r
```
So the test reads the same `+0x64`; and it is TRUE for a map absent from the list whatever the wanted state. OBSERVED.

### 1.4 Bank 2005, instruction 17 `Show Object by Map Ceremony(s32 entity, u32 ceremony, s32 ?)` at `1407B2A8C`
Calls `FUN_14052D380(entity, ceremony, arg3)`: builds a record (vtable `1427A3EA8`, `+8` ceremony, `+0xC` arg3) and registers it under the entity in the
object-command manager `[DAT_1447568C8]` (`FUN_14052E380`). The record's first slot `14052C3F0` is `object->vtable[0x2A8]` called with (ceremony, arg3) (bytes read). 
The object-side method that compares with the map's ceremony was NOT read (INFERRED: it tests the object's own map record `+0x64`; unverified). m30_01's event dump
has 50 such lines (`2005[17] 3011600,10,2000`: ceremonies 10..130).

## 2. Readers of the store and of the CeremonyParam row

CeremonyParam row = `FUN_140E27270(&h, id)` -> `FUN_140E272A0` (binary search in the param repository resource index 0x39, row size 0x24). 
Callers of `FUN_140E27270` (10 here; a rel32 scan of the executable by step review 28 found 11 direct call sites, the eleventh `140845740` at `1408457F9`, unread): `140616AF0`, `140616D20`, `140486A20`, `140CE5F80`, `140CBA300`, `140C81A50`, `140846390`, `1405306D0`, `1408565B0`, `1408EFB90`
(the last is a debug menu). Row layout used by the engine (OBSERVED in `140616AF0`): `+0x00` -> `FUN_140A34250([DAT_14478CC98], &mapId, v)` (a map-id -> value
std::map); `+0x04` layer -> `FUN_140A35510([DAT_14478CCA0], blockIndex, layer)`; u16 `+0x08` -> `FUN_140CE71F0([DAT_1447914C8], blockIndex, base)`; u16 `+0x0A`,
`+0x0C`, `+0x14`, `+0x10` -> `140CE7220`, `140CE7250`, `140CE7190`, `140CE71C0` (all with `blockIndex = record+0x20`); `+0x18` bit 0 = reload request (`140616D20`).

* Layer: `FUN_140A35510(mgr, i, layer)` -> `FUN_140A35CA0(rec = mgr[+0x10] + i*0x10, layer)`: `rec[+0xC] = 0; rec[+0xC] |= 1<<layer` (layer < 32).
  `FUN_140A35D30(rec)` (called by `FUN_140A35780`, itself called by `FUN_140607570`) diffs `rec+0xC` against `rec+8`, updates `rec+8` and calls `FUN_140A35DD0`,
  which writes the mask into the per-block records of six managers (`[DAT_14475BAE8] +i*0x20118+0xB8`, `[DAT_14475C170] +i*0x40288+0xB8`, `[DAT_14477FDB8] +i*0x138+0x78`,
  `[DAT_14477DBC0] +i*0xA8+0x78`, `[DAT_14475C198] +i*0x90+0x58`, `[DAT_14475C1A8] +i*0x58+0x38`) and notifies `FUN_140537F90`. At block creation `FUN_140A355A0 -> FUN_140A35CF0`
  resets masks to 0 first (`FUN_140A34B70(-1)` = 0). OBSERVED. What each manager does with the mask (draw/hit/spawn filter per part `+0x48`) is not read here
  (RCA §1.3 says the per-part test was not read either).
* gparam: `FUN_140CE71F0(mgr, i, base)`: if `entry(i)+0x18 != base` then `entry+0x2C = base; entry+0x11 = 1` (dirty). The file choice from the base is RCA §1.1/§1.2 (`140CE6040` chain).
* The save array and restore: section 3.
* `FUN_140486A20(_, mapCode, ceremony)` (called from the warp/respawn side) builds a row id with `14098B560`, reads the row and, when row `+0x08 != 0`, stores the id in
  `GameMan+0x10` (`FUN_140628890`); also writes `GameMan+0xC` (current map), `+0x14`, `+0xAD0`. OBSERVED, role INFERRED (respawn gparam).

## 3. Save / load (OBSERVED)

* `GameMan` = `[DAT_14475AC00]`, allocated 0xD10 bytes by `FUN_140627760`, constructed by `FUN_140622B20`; the constructor fills `+0xC6E`.. with 0xFFFF for 0x20 shorts (`for lVar13 = 0x20`).
* Writer `FUN_14062B6D0(GameMan, stream)` (called by the save writer `FUN_14062AF10`): for each of the first `count` records of the list it stores
  `(short)( rec[+0x64] < 0 ? -1 : rec[+0x64] % 10000 )` into `GameMan+0xC6E + 2*i`, then calls the stream's `+0x18` with `(GameMan+0xC6E, 0x40)`. Then, when the current map is the
  title/-1 case, writes `0` for the entry of map `0x28000000`.
* Reader `FUN_1406296B0(GameMan, buf, size)`: the stream's `+0x18` with `(GameMan+0xC6E, 0x40)` after the sections `FUN_140598440`; before `FUN_1405982B0`.
* Restore into the records `FUN_140628C10(list)` (called from `FUN_1408EA490` right after the list is rebuilt, and from `FUN_1406281A0`): for every index with `short >= 0`:
  `rec[+0x64] = FUN_14098B560(rec+8, short)`. `FUN_140628120` (from `FUN_1408E9EE0`) resets every record to `14098B560(rec+8, 0xFFFFFFFF)` = key*10000 - 1 (ceremony "9999", row absent).
* `FUN_1406281A0` rewrites the saved short of a record whose key is one of 31001000, 37001000, 37001100, 37001200, 37001201 (ending-related ids) from event flag `0xE6`.
* The records are initially made by `FUN_14061F710` -> `FUN_140616660(rec, &mapId, ..., ceremony = node[+0x14] % 10000 or -1)` -> `rec+0x64 = 14098B560(.., ceremony)` (the constructor's
  tail `FUN_140616870` is encrypted at rest; not decoded). The current map gets `step+0x4C` as its ceremony in `FUN_1408EA490` (`step+0x4C` is set by `FUN_1408E90D0(step, &mapId, ceremony)`).
  Consequence (INFERRED from the three paths): a save keeps the ceremony of all 32 list records; a new session re-runs EMEVD (common event 230, below) which sets them again.

## 4. When it applies (OBSERVED unless marked)

* `2003[57]/[59]`, cutscene attachments: **at once**: `rec+0x64` is written and `FUN_140616D20` runs inside the EMEVD instruction / cutscene callback: layer record
  rewritten, gparam base marked dirty, row `+0x00` stored. The layer mask reaches the part managers in the next layer-manager update (`FUN_140607570`->`FUN_140A35780`->`FUN_140A35D30`;
  per-frame is INFERRED), the gparam switch on the next gparam selection update (RCA §1: every update, with the part's fade time).
* Rows with `+0x18` bit 0 (only `91080800` and `99090010` in the regulation; `40000000` has 256 = bit 8, not bit 0): `FUN_1406280B0` sets `GameMan+8 = 1` and `GameMan+0xC` to the current
  map; `WorldStep_Update_1408F5D20` reads `GameMan+8` (`FUN_140627720`), fades, then `FUN_140628C00(0)` clears it and advances the step (a map reload). Reload path INFERRED.
* Parts already instantiated are not created/destroyed by this path (the code writes masks only); whether MSB parts of the other layer exist is decided at load (not read).
* Block creation (map load): `FUN_140616AF0(rec)` runs in `Block_CreateDispGroups_14061DF10` at the call after `FUN_140A355A0`, so a map loaded with `rec+0x64` = ceremony 10 shows layer 10 from its first frame.
* A map that is not in the list is silently ignored by `2003[59]`; the list holds up to 32 records (the 32 saved shorts), so all game maps are normally there. INFERRED from the 32-short array.

## 5. The six maps in the data

`ceremonyparam.tsv` (`C:/Users/User/Desktop/DS3_evidences/I-0067/queries/gparam/`, 54 rows; my reformat):

| row id | +00 | +04 layer | +08 u16 gparam base | +0A | +0C | +10 | +14 | +18 flags |
|---|---|---|---|---|---|---|---|---|
| 30000000 (m30_00) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 30000010 | 0 | 10 | 10 | 0 | 1 | 1 | 1 | 0 |
| 30010000 (m30_01) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 30010010 | 0 | 10 | 10 | 0 | 0 | 0 | 1 | 0 |
| 31000000 (m31_00) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 31000010 | 0 | 10 | 10 | 0 | 0 | 0 | 0 | 0 |
| 31000020 | 0 | 0 | 20 | 0 | 0 | 0 | 0 | 0 |
| 31000030 | 0 | 10 | 30 | 0 | 0 | 0 | 0 | 0 |
| 33000000 / 33000010 (m33_00) | 0 / 0 | 0 / 10 | 0 / 10 | 0 | 0 | 0 | 0 / 1 | 0 |
| 34010000 / 34010010 (m34_01) | 0 / 0 | 0 / 10 | 0 / 10 | 0 | 0 | 0 | 0 / 1 | 0 |
| 35000000 / 35000010 (m35_00) | 0 / 0 | 0 / 10 | 0 / 10 | 0 | 0 | 0 | 0 / 1 | 0 |

(Read from `ceremonyparam.tsv` by `py -I`, offsets 0x00..0x20; the +0x0A..+0x14 meanings are the RCA's: `140CE7220`, `140CE7250`, `140CE7190`, `140CE71C0`.)
Special m30_00 rows `30001010/1011/1012/1015/1020` and m31_00 `31001000` (+00=2, layer 12), m37_00 `37001000..37001201` exist for the ending flows. **No row of the six
maps has `+0x18` bit 0, so ceremony 10 -> 0 never triggers a reload.**

EMEVD (dump `evidence/I-0139/artifacts/static/bosses/event_common.emevd.txt`):
* `EVENT 230` (rest=1): after flag conditions on 9314 and 9318 (the two game-progress flags) it runs `2003[59] 30,0,10; 30,1,10; 34,1,10; 31,0,10; 33,0,10; 35,0,10` (exactly the six maps) then sets flag 230.
  `EVENT 231`: `2003[59] 40,0,10` (Firelink). `EVENT 232` (m31_00 loop): `2003[59] 31,0,0`, then `31,0,10`, then (on later states) `31,0,20` and `31,0,30`.
* `m30_00` event 990: `2002[9] 31000010,0,0,1,3102515,31,10000` (cutscene with ceremony 0, flag 1 on m31).
* `IF Map Ceremony State` lines in common events are packed args: `3[28] 2621697,10` = group 1, state 1, area 40, ceremony 10 (m40_00 only); none targets the six maps by literal.
  One parametrised `3[28] 257,0` (event 248; area/block come from the caller). The six maps' own EMEVD files have no `3[28]`.
* m30_01 has 50 `2005[17]` lines (objects shown for ceremonies 10..130).

## 6. Hook options (design input; INFERRED for behaviour, OBSERVED for addresses)

Option A, narrowest (recommended here; Option C built instead as `day-ceremony.flag`, RESULT « Tranche 5j »): detour **`FUN_14098B560`** `(int* out /*rcx*/, const u8* mapId /*rdx*/, int ceremony /*r8d*/)`, 33 bytes, leaf, bytes
`0F B6 42 02 | 44 0F B6 4A 03 | 45 6B C9 64 | 44 03 C8 | 48 8B C1 | 45 69 C9 10 27 00 00 | 45 03 C8 | 44 89 09 | C3`: `*out = (mapId[3]*100 + mapId[2])*10000 + ceremony`.
Hook: if `(mapId[3], mapId[2])` in {(30,0),(30,1),(31,0),(33,0),(34,1),(35,0)} and `ceremony` in the set you want zeroed (10, and 20/30 for m31), use 0; pass through -1/0xFFFFFFFF and
1000+ (ending ceremonies such as 31001000). It is on the path of every writer in section 0 (2003[57]/[59], SetupCeremonyParam, constructor, save-restore, step current map, reset `FUN_140628120`),
so one change gives: `rec+0x64` = ceremony 0 -> param row `AABB0000` (layer 0, gparam base 0, row +00 = 0), the condition `3[28]` sees 0, the save writes 0, an old save with 10 is read as 0.
What it does not cover: (a) similar `id*10000+x` computations inlined elsewhere (`140485A8C`, `1400609E1`, `1409CC5F0`, `1409F97A1`... other tables; not checked for ceremony use), (b) `GameMan+0xC6E` raw
array after load (only read by `FUN_140628C10` and `FUN_1406281A0`, both pass through 14098B560), (c) `2005[17]` object commands: they carry the ceremony literally and call the object (`vtable+0x2A8`); their test
(literal vs record) was not read, so objects with literal 10 may still be hidden/shown by their own rule.
Option B: wrap **`FUN_140616D20`** and **`FUN_140616AF0`** (apply points; `rec` in rcx, `rec+0x64` readable) and rewrite `rec+0x64` to `key*10000+0` for the six maps before calling the original;
leaves the store at 10 only until the next apply (2003[59] rewrites it again), no effect on code that reads `rec+0x64` without applying.
Option C: detour `FUN_140E27270` to remap the row id `AABB00CC -> AABB0000`: covers the param rows only (layer, gparam base), not the condition tests/saves; also reaches `140486A20` and the debug menu.

Side effects of A to weigh: events that wait for ceremony 10/20/30 (`IF Map Ceremony State`) on the six maps would not fire (none found by literal; one parametrised); EVENT 232 on m31 would keep re-writing
0/10/20/30 -> 0 (the loop's flag logic is unchanged, only its visible result); the m31 gparam bases 20/30 and layer 10 (rows 31000020, 31000030) vanish with it; objects with `2005[17]` ceremony lists on m30_01 would be
shown according to their own rule. EVENT 230 also sets flag 230 as usual (unchanged). Ceremony 1000-range rows are untouched if you only zero {10,20,30}.

## 7. Scripts and outputs (all in `C:\Users\User\AppData\Local\Temp\claude\5ce8824e6e7348c6\11a279c1-eefe-4b36-92c4-bfe22551c089\scratchpad\`)

Mirror (copy of the GUI project, locks removed, never saved): `mirror-ceremony\` (1.68 GB; delete when done). Launcher `ghidra_12.1.4_PUBLIC\support\analyzeHeadless.bat`,
`-readOnly -noanalysis`, JDK 21. Scripts (`scripts\`): `CerBytes.java` (abs/RVA search), `CerRel.java` (rel32 callers, raw), `CerFunc.java` (pdata function + in-memory create/decompile),
`CerPdata.java`, `CerPat.java` (masked byte search), `I0111LinearListing.java` (copy), `cases.py`/`cases2.py`, `ovl_scan.py` (overlay scan: no reference to the Remo handlers in the 7169 overlay runs).
Outputs: `out-rel.txt`, `pat1.txt`, `list-bank2003b.txt`, `c2003.txt`, `list-cond28.txt`, `list-obj17.txt`, `disp2003b\`, `pat3.txt`.
GhidraMCP reads (GUI, read-only): decompiles of `14098B560`, `140616D20`, `140616AF0`, `140CCC700`, `1405247D0`, `14062B6D0`, `1406296B0`, `140628C10`, `140628120`, `1406281A0`, `140622B20`, `1408EA490`, `1408E90D0`,
`14061F710`, `14061F9C0`, `140A35510`, `140A35CA0`, `140A35D30`, `140A35DD0`, `140CE71F0`, `WorldStep_Update_1408F5D20`, `FUN_1404869A0`, `FUN_140486A20`; `read_memory` of the jump tables
`1407AC4DC` (bank 2004), `1407AF7BC` (bank 2003), `1407B0600` (bank 3), `1407B2B6C` (bank 2005), vtables `1427A2780`, `1427A3EA8`, `14098B560`.

Not reached: the bank-2002 handlers' own text beyond the RCA (not needed), the gparam-file choice (RCA §1.1), the per-part layer test, the object-side `vtable+0x2A8` of `2005[17]`, the encrypted constructor tail `FUN_140616870`
(overlay `I0066Overlay936` not run for it; it only writes object state), which of the 32 records is which map.
