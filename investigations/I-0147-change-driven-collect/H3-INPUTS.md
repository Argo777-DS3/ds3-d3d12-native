# I-0147 H3: what a static instance of the rays reads (inventory, 2026-11-27)

A code inventory of `CollectNativeRtInstances`'s `place` job (`native/frame/game_bootstrap/12_scene_collect.inc`, SC below;
`05_selected_scene.inc` SS, `08_model_programmes.inc` MP), made by a Sonnet worker (read-only), its two ambient lines checked by the
pilot (SC:2514-2527, SC:4047). Line numbers at `f733d0b1e`. The design input of H3 (keeping a static instance by candidate); not a
design. `NativeRtSliceMaterial`'s body (SC:1646-2440) was not read line by line: it runs only when a material set is made.

## Per walk, for one static candidate

| Part | Reads | Changes |
|---|---|---|
| Static or skinned | `c.pose+0x70` (rows > 1: skinned) | engine memory |
| Placement | `c.placement` (finite, copied) | moves |
| Storage | `c.model+0xE8` (receiver); `model_storage[receiver]` under `model_storage_lock`: the BLAS state and structure, `generation` | events (load, rebuild) |
| Materials (`NativeRtMaterialsOf`) | its shard cache (key `{model, channel}`, `{entity, channel+2}` when glow or rim words differ; channel from `c.group+0x98` bit 1); the cache revalidates the forward colours (`NativeRtForwardColour`, may animate) and the glow words (`native_admitted_meshes[c.entity]`) every walk, remakes at 600 walks (30 pending, 1 deferred), on a withdrawn texture, a storage generation or a scene reset | mostly events; forward colours and glow per walk |
| Scroll | `c.group` 64 bytes | animates |
| Skin colour (skin sets) | `c.draw_colour`, else `c.group+0x40` | can change |
| Ambient (`NativeRtInstanceAmbient`, SC:2514) | the light key (`c.group+0xF8` 16 B, `+0x110` 16 B, `+0x108`, `+0x120`) → `NativeLightSetFound` (registry generation); with a lightmapped set `NativeRtLightmapsOf(c.animation)` (16 shards, revalidated at 600 walks); `NativeInstanceAnimationRows(c.animation)` (`+0xE0`, `+0xE1`, `+0xB8`, `+0xD0` or `image+0x4929B20`); with an SH set `NativeInstanceLighting(c.group, c.animation, scene.pass_row_scale)` (the gparam banks' rows, their publication and fade generations; `animation+0x130`, `+0x16C`, `+0x170`) | the key with the gparam blends; `pass_row_scale` each collect (SC:4047); animation rows engine memory |
| Mask (`mask_of`) | `c.geometry_suppressed`; `c.fade_owner+0xA5D` (kind ≠ 0), `+0x20`; `view_low`; the set's surface classes; `NativeSunAllCasters()` | the suppress byte (the probe pick) and category per walk |
| Wind sets | `c.animation+0x620`, `+0x210`, `c.group+0x60`; `native_rt_skinned[{model, pose}]` | each frame while it blows |

The candidate's own identity: `model`, `group`, `animation`, `entity`, `fade_owner`, `pose` (MP:629-665). Existing keys: the
skinned and wind entries `{model, pose}` (SC:1039), the materials as above, the lightmaps by `c.animation`.

## Reading for H3 (the pilot's)

The expensive parts already sit behind caches (materials, lightmaps, light rows); what a kept instance would save is the lookups'
locks and the ambient's assembly (`ProduceInstanceRecord`), while the per-walk reads (scroll, mask bytes, light key, forward
colours, glow words, `pass_row_scale`, animation rows) must stay to keep it exact. A kept ambient is keyed on its inputs' bytes and
generations, not on the candidate alone.
