# Dark Souls III: Rekindled, a native D3D12 renderer for Dark Souls III

Dark Souls III (PC, version 1.15.2.0 on Steam) draws with Direct3D 11. This project replaces that renderer, inside the running
game, with a native Direct3D 12 one written from scratch: the game's own logic, data and assets stay; the drawing, the lighting
(ray tracing and path tracing), the post-processing and the presentation are new. The game plays natively, menus, movies and the world
included, with no Direct3D 11 device. It is a personal remaster, made for one player's own copy, offline.

**New here? Read [START-HERE.md](START-HERE.md) first**: what runs, what you need, how to build, play and rebuild the
decompiled view, how the documents are organised and where the work stopped.

## The frame

- Your own copy of the game, bought on Steam, the exact executable [kit/TARGET.json](kit/TARGET.json) pins; offline only, Steam in
  its offline mode (the module changes the game's code, and nothing in it stops online play: staying offline is the player's
  own responsibility); no anti-cheat or protection is ever bypassed, and nothing is patched on disk.
- Nothing of the game is in the public copy or distributed: no game file, no decompiled code, no key, no capture of its code
  (the maintainers' private repository holds such material, never shared). What the documents cite of the game is rebuilt on
  your PC, from your copy, by [the kit](kit/README.md). A public clone builds with your own copy and the third-party tools
  [START-HERE.md](START-HERE.md) §3 lists.
- NVIDIA's and Microsoft's libraries (Streamline and DLSS, the Agility SDK, NRD, SHaRC) are not shipped: you download them.
- Licence: the project's own code, shaders, scripts and documents are under the MIT licence ([LICENSE](LICENSE)). It covers nothing of Dark Souls III (its executable, files, names and art stay FromSoftware's and Bandai Namco's), nor the third-party code in `native/third_party/` and the libraries you download, which keep their own licences ([native/THIRD-PARTY-NOTICES.md](native/THIRD-PARTY-NOTICES.md)).

## Folders

| Folder | Content |
|---|---|
| [`native/`](native/README.md) | The D3D12 renderer and the game module (C++20, HLSL), with its build script and unit tests |
| [`tools/`](tools) | The play launchers (`Launch-DS3-DX12*.cmd`), the game finder, the maintainers' tools |
| [`scripts/`](scripts) | The project's checks and test runners |
| [`kit/`](kit/README.md) | The reconstruction kit: rebuilds the decompiled view of the game functions the documents cite, with Ghidra, from your copy |
| [`.project/`](.project/INDEX.md) | The plan, the state, the principles, the method |
| [`decisions/`](decisions/LOG.md) | The project's decisions (D-numbers): the full log, the rules in force, the defaults |
| [`knowledge/`](knowledge/LEDGER.md) | The technical claims and how sure each one is |

The maintainers' private repository also holds `investigations/` (each piece of work's contract and result, the I-numbers),
`decompiled/` (the decompiler's exports, the `DS3-1152-F-<RVA>` files), `timing/` (the earlier high-frame-rate project) and an
evidence store outside Git (captures, journals, comparison sheets). None of them is in the public copy: a link into them does
not resolve there; `decompiled/` is rebuilt by the kit.

## Where the work stands

The renderer is the project's current capability, not yet accepted as complete: the whole game and its DLC without Direct3D 11
is the goal, and parts are still open (effects not yet native, the menus in other languages, other GPUs and resolutions). The
current position is in [.project/STATE.md](.project/STATE.md), the plan of everything left, including what was deferred to the
next maintainer, in [.project/ROADMAP.md](.project/ROADMAP.md).
