# I-0145 - The spells' ffxbnd models that emit light

Capability: C3. Workstream 7 (R), a source list for workstream 12 ([I-0144](../I-0144-physical-light-sources/RESULT.md)).
Thomas's yes 2026-11-25 07:44 (« Oui bonne idée »).

## Question

Which FLVER models drawn by the effects (FXR action 605, `GXFfxFlverModelRenderer`) belong to the player's spells (sorceries,
miracles, pyromancies, DLC included), and which of them are authored to emit light: an emissive material (`_e`, `_em`,
`_glow`, `_add` MTDs, an emissive texture), an additive draw, or an effect light (action 609) in the same FXR?

## Scope

Included: every effect bank's FXRs (commoneffects, dlc1, dlc2, the map banks), their 605 and 609 actions, the `ffxbnd`
resource FLVERs' materials (I-0113's census), the joins to the spells through the params (Magic, Bullet, Behavior, SpEffect).

Excluded: any native code change (the sources themselves are workstream 12's); the gaps and the menus (E's); live runs unless
a join cannot be settled offline (then Thomas casts the spells, he offered).

## Inputs

- The extracted FXRs, `C:/Users/User/.codex/I0033-assets/effects/<bank>/f<id>.fxr`, read by I-0068's `FxrDump.cs`; field
  names from the `@cccode/fxr` 32.1.0 schema (`C:/Users/User/.codex/I0033-tools/fxr-32.1.0`).
- `evidence/I-0113/zero-constants/gx-census.tsv`: every FLVER material of the game (binder, FLVER, material, MTD, GX constants).
- The params through I-0067's `Get-ParamRows.ps1` and the Paramdex DS3 definitions.

## Hypotheses

- H1: the spells' glowing models are marked in their data (emissive MTDs or additive 605 draws), so a list follows offline.
- H2: some spells' light is carried only by a 609 effect light (already a source) and their models need nothing.

## Exit conditions

- Success: a table, spell by spell, of its FXRs, models, materials and emitter marks, sent to the coordinator for I-0144.
- Insufficient information: a join the data cannot settle, named, with the in-game check that would settle it.

## Safety and human interaction

Offline only. A live check, if one is needed, is Thomas casting the named spells or an announced run through the coordinator.
