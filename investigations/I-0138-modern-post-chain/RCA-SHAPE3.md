# I-0138 RCA: glare shape 3 in play at Archdragon Peak (m32_00)

Date 2026-11-25 (Paris). Fable 5.2 high, read-only subagent of the R pilot (Thomas, 2026-11-25 11:40: workstream 11's last try on
this item). Nothing launched, nothing built, no Ghidra project saved, no headless run; every engine read through GhidraMCP on
`DarkSoulsIII.exe` 1.15.2 (sha256 `ef5e07c5...`, checked with `get_program_info`). Its scripts and outputs:
`evidence/I-0138/rca-shape3/`.

**The pilot's re-read** (2026-11-25): `i139-t2i-b18-namelessking-nat/startup.jsonl` line 57704 is bank 6 `m32_00_0110` (weight
bits 1077936128 = 3.0); `i138-m32-tp-nat/startup.jsonl` (53330 lines) holds no `m32_00_01` row; CeremonyParam 32000010 `+0x04` 10,
`+0x08` 10, `+0x14` 1, `+0x18` 0, 32000000 all zero; `m32-collision-layers.tsv`'s `h000600` and `h000820` `FFFFFC00` (layer 0
absent, layer 10 present, slots 1), `h000490` `FFFFFBFF` (the reverse, no slot). The decompiled reads were not repeated.

Tags: **OBSERVED** (read in a named file, journal or decompiled function), **INFERRED** (deduced, not read).

## 0. Answer in five points

1. The engine chooses the map's gparam files itself, every update, from three inputs (OBSERVED): the map's **ceremony** (the file
   number's last two digits, the « base »); the **collision part under the player**, or in a cutscene the part the cutscene holds,
   whose four bytes name the files of slots 1 to 4; the part's fade time.
2. At m32_00 the five collisions that name slot 1 exist **only on MapStudio layer 10, the ceremony-10 state (after the bell is
   rung)**; their layer-0 twins carry no slot. In ceremony 10 the base is 10, so slot 1 is **`m32_00_0110` (glare shape 1), not
   `m32_00_0100`**. OBSERVED in the data and in two native runs.
3. `m32_00_0100` (shape 3) is bound only when the ceremony is back to 0 while the gparam part is still a layer-10 collision: the
   Nameless King's death cutscene 32000020, and at most the 3 s fade after it. **No place in play holds shape 3.**
4. The native does not choose: the engine's selector runs and the native records its bindings. It has already followed a slot-1
   switch in play (bank 6 rows). Thomas's session shows no `m32_00_01xx` row because the engine selected none.
5. What Thomas sees in play before the bell is slot 0's. The first candidate is the **LightShaft record of `m32_00_0000` (Enable
   1)**: the native journal says it serves those shafts, but they were never compared with the original at m32, nor under the
   path tracer. One bounded pair of runs tells it apart (§5).

## 1. How the original chooses the gparam file

### 1.1 The chain (OBSERVED, GhidraMCP)

| Address | Name in the GUI (D-0269) | What was read |
|---|---|---|
| `1408F9AD0` | `InGameStep_Update` | calls `1408FA7F0` at `1408F9C02` each update |
| `1408FA7F0` | `SelectGparamTargetsFromPlayerPart` | part = `FUN_140CE26E0([144791248])` when not null (flag 1), else the local player's `+0x1AC8` (flag 0); for each map-info entry (0x110 bytes, count `[1447914C8]+0x10`) calls `140CE6040(entry, part, flag)`; on true sets the world key `{area, 0}` with the part's fade (`140D52AE0`) |
| `140CE6040` | `ReadPartGparamSlotsAndFade` | `entry+0xC0` = fade, `+0xC4` = flag; for slot 0..4 target `entry+0xAC[slot]` = `140E17640(part+0x10, slot)`, a difference with `entry+0x98[slot]` sets `entry+0x12`; the override targets `entry+0xE4[slot]` replace a target when positive |
| `140E17640` | `GetPartGparamSlotByte` | slot 0 gives 0; slots 1..4 give `(signed char)[[part+0x20]+0xC8][0x3C + slot - 1]`, 0 read as -1 |
| `140E17690` | `GetPartGparamFadeTime` | float `[[part+0x20]+0xC8]+0x40`; negative gives `[143D7EEB8]` = **3.0** |
| `140CE6350` | `AreaGparamController_Apply` | file of layer index i = `(i - base/100)*100 + base`, base `entry+0x18`; when `entry+0x11` is set and `+0x18` differs from `+0x2C`, takes the new base and refetches the ten caps; unbinds the caps the slots leave (`140D26DD0`, with the fade), binds the new ones (`140D26A70(cap, slot, fade)`, bank 5 + slot) |
| `14088F870` | `SetChrCurrentHit` | the only setter of `chr+0x1AC8`; accepts a hit only with `hit+0xE8` bit 0 set |
| `14089B170` | (caller) | gives `SetChrCurrentHit` the part returned by the character's ground module (`FUN_1409D9620([[chr+0x1F90]+0x68]+0x1F0)`) |
| `140CE26E0` | (the cutscene's part) | `[[[[imp+8]+0xB8]]+0x10]+0xC0]+0x8E8`: the running cutscene's `SprjRemoEnv+0x8E8` |

The part under the player is the only positional trigger: no region, event flag or clock is read on this path. An event acts
only through the ceremony or by enabling a collision.

### 1.2 The ceremony gives the base and the MapStudio layer (OBSERVED)

- `FUN_140616AF0(block)`, called by `FUN_140616D20`, reads the Ceremony row of `block+0x64` (`FUN_140E27270`): row `+0x04` to
  `FUN_140A35510([14478CCA0], block index, layer)`; `+0x00` to `FUN_140A34250([14478CC98], ...)`; u16 `+0x08` to `FUN_140CE71F0`
  (the gparam base's target `entry+0x2C`, `entry+0x11 = 1`); u16 `+0x0A`, `+0x0C`, `+0x14`, `+0x10` to `140CE7220`, `140CE7250`,
  `140CE7190`, `140CE71C0`.
- The layer mask: `FUN_140A35510` → `FUN_140A35CA0` (disassembly) → `FUN_140A34AD0`: the block's mask cleared, then
  `mask |= 1 << layer` below 32; `FUN_140A35CF0` and `FUN_140A35DD0` copy it into the part managers' per-block records (the
  managers that hold the DispGroups).
- Who writes the ceremony: `block+0x64` = `(AA*100+BB)*10000 + ceremony` (`FUN_14098B560`). One writer read: the cutscene
  attachment `SetupCeremonyParam` (vtable `14293E780`, built by `FUN_140CCC640(flag, ceremony, mapId)` from `FUN_140CDB5A0`, which
  the EMEVD cutscene handlers `1404743B0` (2002[8], [10]) and `140474640` (2002[9]) call); its slots `140CCC6E0` and `140CCC6F0`
  test `[rcx+0x10]` 1 and 0 and run one body `140CCC700`: `block+0x64 = row id`, then `FUN_140616D20(block)`.
- The regulation's rows (`evidence/I-0067/queries/gparam/ceremonyparam.tsv`): `32000000` all zero; `32000010` `+0x04` 10 (layer),
  `+0x08` 10 (gparam base), `+0x14` 1, `+0x18` 0.
- The events (`evidence/I-0139/artifacts/static/bosses/event_m32_00_00_00.emevd.txt`): the bell, 13205441: `2002[10]
  32000000,8,10,1,10000`, then `2003[59] 32,0,10` (ceremony 10); the death, 13200862: `2002[9] 32000020,8,0,0,3202859,32,10000`
  (ceremony 0, flag 0). `2003[59]`'s name is the tour's label; its handler not located.
- When: flag 1 (the bell) at the cutscene's end (OBSERVED once, `i141-t14h-c32000010-nat`: `native_remo_override_end` line 60364,
  `m32_00_0010` bound line 60388); flag 0 (the death) at its start (INFERRED from the two slots' tests; consistent with tranche
  8e's capture of the original, shape 3 inside 32000020).

### 1.3 m32_00's collisions (OBSERVED, `m32-collision-layers.tsv`, `m32-part-entries.txt`)

| Collisions | `+0x48` | Layer 0 (ceremony 0) | Layer 10 (ceremony 10) | Slots |
|---|---|---|---|---|
| `h000600`, `h000610`, `h000810`, `h000820`, `h000830` | `FFFFFC00` | no | yes | 1, -1, -1, -1 |
| `h005002`, `h900500` | `FFFFFC00` | no | yes | none |
| `h000490`, `h000500`, `h000510` (twins of 820, 830, 810) | `FFFFFBFF` | yes | **no** | none |
| `h000010` | `000007FF` | yes | yes | none |
| the 48 others | `FFFFFFFF` | yes | yes | none |

The twins differ only by this word, their groups, the slot byte and the fade (`h000820` 0.1 s; the others -1, so 3 s).
`h000600` (entity 3203800) is the flat sheet at y 79.4 to 80.5 where the King of the Storm (18.8, 80.8, 250.0) and the Nameless
King (-0.5, 80.5, 220.0) stand: the arena's cloud floor. The per-part test of the mask against `+0x48` was not read (INFERRED);
two runs close it: ceremony 10 (`i139-t2i-b18-namelessking-nat`: line 46639 `m32_00_0010` bank 5; line 57701 teleport to (17.50,
80.10, 247.50); line 57704 bank 6 `m32_00_0110`, weight 3.0; line 58294 released at y 80.06, the floor there); ceremony 0
(`i138-m32-tp-nat`: teleport to (34.00, 80.30, 258.60), the player falls; `m32_00_0000` only).

### 1.4 Where each of m32_00's four files is bound

| File | When | Glare shape | LightShaft Enable |
|---|---|---|---|
| `m32_00_0000` | ceremony 0, everywhere (before the bell; after the King's death) | 1 | **1** (length 1.5, glare ratio 0.85, colour 0.52, 0.72, 1.0, scale 0.90) |
| `m32_00_0010` | ceremony 10, slot 0 | no Bloom group (mapbase's record) | 0 |
| `m32_00_0110` | ceremony 10, slot 1: the arena's floor (`h000600`, `h000610`) and the Great Belfry's twins (`h000810` to `830`) | 1 | 0 |
| `m32_00_0100` | ceremony 0 with a slot-1 part still held: cutscene 32000020, and at most the 3 s fade after its warp to (67.7, 68.9, 325.5) | **3** | 1 |

Values from `evidence/I-0066/queries/gparam-all/param_drawparam_m32_00_*.tsv`; `i138-t8g2-c32000020-nat` shows the fourth row
natively (`m32_00_0000`, `s32_00_0020`, then bank 6 `m32_00_0100`, weight 3.0).

## 2. Does the native follow that choice

- The engine's `1408FA7F0`, `140CE6040` and `140CE6350` run unchanged (`native/frame/game_bootstrap/22_setup.inc`); the native
  replaces the binding's tail `140D275F0` (`BindNativeGparamFile`, `18_resource_admission.inc`), wraps the controller step
  (`NativeAreaControllerStep`) and records `native_gparam_scene_binding_source`. It has followed slot switches in play (the bank 6
  rows above).
- Thomas's session (`test-20261125-092308.jsonl`): only bank 5 `m32_00_0000`, the engine's choice in ceremony 0. Not a miss.
- Where a switch could be lost (none met): `BindNativeGparamFileFrom` returns silently when the cap is not admitted yet or still
  marked bound (`cap+0x78`), after `140CE6350` wrote the slot's current index, so nothing retries until the target changes; rows
  are written on change or binding only; a cutscene's part (`Env+0x8E8`) is the engine's, its writer not read.

## 3. Are Thomas's rays shape 3

No, not in play before the bell (§1.3). Candidates, ranked:

1. **The LightShaft record of `m32_00_0000`** (Enable 1): the screen-space shafts, drawn with the bloom at shape 1 too. Natively in
   his session: `native_yebis_shafts {"refused":"","alpha":1,"shafts":1,"draws":39}`, settings `level=pt`, `shafts=on`. Not
   established: that their picture equals the original's there (the shafts compared at m37, m31, m50, m45, m40 and m30, never at
   m32, and never with a path-traced scene as input). INFERRED: their mask reads the scene's depth and bright pixels, so a sky
   value or a depth that differs under PT could leave them served and invisible.
2. **The effects placed in the map** (`m32-sfx-regions-summary.txt`, 247 SFX regions): clouds (234 regions, three at 8 to 14 m
   from his marks), indoor dust, two « dome light rays » (`832020`) 90 m and more from his marks. The FXR light-shaft family 10003
   is absent from m32 (I-0103 CENSUS).
3. **The sky's sun and the LightScattering record**: a glow around the sun, no streak.
4. **Shape 3 itself**, if what he remembers is the Nameless King's death scene or the seconds after it (§1.4).

To settle with Thomas first: `m32_marks.txt` records « rays » at 09:32 to 09:36 during the native session; it does not say whether
he saw rays natively there or remembers the original's at those places.

## 4. Causes, ranked

| # | Cause | Status |
|---|---|---|
| 1 | Shape 3 is not reachable in play: the slot-1 collisions are ceremony-10 parts, and ceremony 10 selects `m32_00_0110` | OBSERVED (the per-part layer test INFERRED, closed by two runs) |
| 2 | The missing rays are slot 0's light shafts, served natively but different on screen (m32 never compared; PT input) | hypothesis |
| 3 | The missing rays are a placed effect or the sky | hypothesis, weaker |
| 4 | The native missed a slot switch | refuted for this session |

## 5. The cheapest test, and the fix's shape

- Free, first: Thomas's screenshot of the original with the rays, whether the bell was rung on that save, and what the 09:32 to
  09:36 marks mean.
- One bounded offline pair (the Eta m32 save, bell not rung), at the bridge mark (-94.96, 55.92, 221.38) toward the low sun: the
  original with `yebis-draws-capture.flag` and `shaft-observe.flag` (a still, `reference_shaft_keeper` and `reference_shaft_depth`,
  the mask's and radial blurs' surfaces); the native in raster then PT, shafts on and off (four stills, `native_shaft_slot` and
  `native_shaft_depth`), the on-minus-off difference measured per region. The original's mask has content, raster shows the
  streaks and PT does not: the PT frame's feed to the shafts (the sky's value, the depth where rays miss). Raster lacks them too:
  the slot and depth rows against the reference's. The original's mask empty where he sees rays: not the library's (the effects).
- For the item itself: none in code. Optional guards: a row when `BindNativeGparamFileFrom` returns early for a kind-7 cap, and a
  row of the controller's targets on change.

## 6. Not reached

The site that tests a part's `+0x48` against the block's mask, and the writer of `hit+0xE8` bit 0; the writer of
`SprjRemoEnv+0x8E8`; EMEVD `2003[59]`'s handler; the test `[[part+0x18]+0x80] != 0` in `140E17640`; the override targets'
writer; what Thomas's rays are (no capture of the original at m32 in play in the evidence).

## 7. Scripts and outputs (`evidence/I-0138/rca-shape3/`, Windows PowerShell 5.1, the m32 MSB)

`Get-M32CollisionLayers.ps1` → `m32-collision-layers.tsv` (§1.3); `Dump-M32PartEntries.ps1` → `m32-part-entries.txt`;
`Get-M32SfxRegions.ps1` → `m32-sfx-regions.tsv`, `m32-sfx-regions-summary.txt` (§3). GhidraMCP reads: the selection chain
(`1408F9AD0`, `1408FA7F0`, `140CE6040`, `140E17640`, `140E17690`, `140CE6350`, `140CE26E0`, `14088F870`, `14088E480`, `14089B170`,
`1408FC0A0`, `140608A00`), the map step (`14061B590`, `140CE7100`, `140CE7070`, `140CE71F0`, `140CE5F70`), the cutscene
attachment (`1404743B0`, `140474640`, `140CDB5A0`, `140CCC640`, `140CCC5F0`, `140CCBFD0`), the ceremony (`14098B560`,
`140616D20`, `140616AF0`, `1406280B0`), the layer mask (`140A35510`, `140A34250`, `140A35CA0`, `140A34AD0`, `140A35490`,
`140A35540`, `140A355A0`, `140A35CF0`, `140A35D30`, `140A35DD0`, `140A34B00`, `14061E3D0`, `1403AEF50`); `read_memory` of
`14293E780`, `140CCC6E0`, `143D7EEB8`.
