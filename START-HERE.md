# Start here: taking the project up

For whoever takes this project up, a person or an AI, with no other context than this repository. Read this page, then the
pages it names when you need them. Every fact here comes from a file of the repository, named beside it; when a file and this
page disagree, the file wins (and this page needs fixing).

## 1. What the project is

- **The goal** ([mandate](.project/NATIVE-D3D12-RESET-MANDATE.md), [ROADMAP](.project/ROADMAP.md)): « Dark Souls III:
  Rekindled », Dark Souls III and its DLC drawn entirely by a native Direct3D 12 renderer, without the original Direct3D 11
  renderer, a bridge or a wrapper; then a remaster's picture: traced light, modern materials and post-processing.
- **How it works.** A module (`game_bootstrap.dll`) is loaded into the running game by a small controller
  (`game_bootstrap_ctl.exe`), started by a launcher after Steam starts the game. The module hooks the game's renderer at the
  addresses of the one executable the project pins, reads the scene the game prepares (models, materials, lights, effects,
  interface) and draws it with its own D3D12 device; the game's Direct3D 11 device is never created. The code is in
  [native/](native/README.md); the module's entry is `native/frame/game_bootstrap.cpp` and its `game_bootstrap/*.inc` parts.
- **Its architecture** follows Elden Ring's D3D12 engine (the same studio's later game), studied by static decompilation for its
  structure only, without its known defects (decision D-0195, [IN-FORCE](decisions/IN-FORCE.md)).
- **The picture.** By default the light is traced: the sun and the local lights with their shadows, reflections, water, global
  illumination, at two levels, « RT » (the default) and « PT » (a path tracer, the RT level's « Ultra », which runs only with a
  DLSS mode); TAA by default, NVIDIA's DLSS and Ray Reconstruction through Streamline when the player picks a DLSS mode; our own
  post-processing chain in place of the game's middleware. The defaults and the test switches in force, one line each:
  [decisions/DEFAULTS.md](decisions/DEFAULTS.md); the player's settings and their defaults:
  [native/renderer/rekindled_settings.h](native/renderer/rekindled_settings.h).
- **Who made it.** Thomas, the project's owner and only player, directed; Claude (Anthropic's model) wrote the code and the
  documents, in many parallel « threads » whose rules are in [CLAUDE.md](CLAUDE.md) and
  [.project/THREAD-RULES.md](.project/THREAD-RULES.md). What Thomas wants and how he judges a picture:
  [.project/PRINCIPLES.md](.project/PRINCIPLES.md) (in French, with his own words).

## 2. The frame (read before anything else)

- Your own copy of the game on Steam: exactly `DarkSoulsIII.exe` 1.15.2.0, Steam build 10167187, its SHA-256 in
  [kit/TARGET.json](kit/TARGET.json). The module, the launchers and the kit refuse any other file.
- **Offline only.** The module changes the game's code in memory; playing online with it may put the Steam account at risk.
  Put Steam in its offline mode (Steam menu, Go Offline) before playing: nothing in the module stops online play, staying
  offline is the player's own responsibility. No anti-cheat or protection of the game is ever bypassed, and nothing is ever
  written into the game folder.
- Nothing of the game is in the public copy: no game file, no decompiled code, no key of the game's archives, no capture of its
  code. The maintainers' private repository and its evidence store hold such material (`decompiled/`, `timing/`'s probes, the
  captures of the game's decrypted code); they are never shared (decisions D-0366, D-0367).
- Licence: the project's own code, shaders, scripts and documents are under the MIT licence ([LICENSE](LICENSE)). It covers nothing of Dark Souls III (its executable, files, names and art stay FromSoftware's and Bandai Namco's), nor the third-party code in `native/third_party/` and the libraries you download, which keep their own licences ([native/THIRD-PARTY-NOTICES.md](native/THIRD-PARTY-NOTICES.md)).

## 3. What you need

From the build script ([native/frame/Build-GameBootstrap.ps1](native/frame/Build-GameBootstrap.ps1)) and the launcher
([tools/Launch-DS3-DX12.ps1](tools/Launch-DS3-DX12.ps1)):

- Windows 11, PowerShell 7, Git.
- A GPU with DirectX Raytracing: a device without it gets a message and a clean close (decision D-0262). Developed and tested on
  one PC with an NVIDIA RTX GPU only; other GPUs are untried (ROADMAP workstream 14).
- Visual Studio 18 (the build calls its `vcvars64.bat` and its Ninja) with the C++ tools and a Windows SDK (its `dxc` and `fxc`
  compile the shaders).
- The third-party code, downloaded by you, outside the repository, each piece pinned by the build (a commit or a SHA-256; Streamline's
  headers as one hash; the Agility DLLs also by Microsoft's signature): a file that differs stops the build before it compiles:
  MinHook v1.3.4 (a Git clone), NVIDIA Streamline 2.14.16 (headers and its signed DLLs, copied beside the module), NVIDIA SHaRC
  1.6.5.0 (its shader headers), NVIDIA NRD 4.17.3 (a Git clone at its tag, with the two archives its CMake pins: MathLib v11 and
  ShaderMake 18f5a344), and Microsoft's Agility SDK 1.620.1 (its `D3D12Core.dll` and `d3d12SDKLayers.dll`).
- **Where they are.** The build takes them as parameters, the maintainers' places by default: `-VisualStudio` (the installation
  folder; by default the maintainers', and where that folder is absent the newest Visual Studio 18 with the C++ and CMake
  tools that `vswhere` finds; the build uses the CMake tools' Ninja), `-ThirdParty` (the
  folder holding `minhook-v1.3.4` (the clone), `streamline-2.14.16` (its `include/` and `bin/x64/`), `sharc-1.6.5.0/include`,
  `nrd-4.17.3-download` (the clone in `NRD/` and the two archives beside it) and `agility-1.620.1/pkg/build/native/bin/x64` (the
  NuGet package's content under `pkg/`)), `-Game` (`DarkSoulsIII.exe` 1.15.2; by default where Steam installed it,
  `tools/Find-DS3Game.ps1`). A missing Visual Studio, Ninja, game or top folder of these stops the build with its parameter's name; a
  missing file inside one fails where it is read.
- For the kit only: Ghidra 12.1.4 and a JDK 21 (section 6).
- **What a public clone builds without.** The module checks the first bytes of the game functions it hooks, so that it refuses a
  changed executable; most come from your own `DarkSoulsIII.exe`, but eleven are decrypted only while the game runs, so the
  module knows them by their SHA-256 (`native/frame/game_bootstrap/loaded_code_pins.h`), proven by the maintainers from their
  captures of the running game (not shared: they hold the game's code, D-0366). Some unit tests compare with the maintainers'
  captures of the original's frames and tables (under `evidence/` and `investigations/`, not shared either), or with the game's
  shader programmes extracted by the maintainers' tools (I-0063, `-ProgrammeCache`): without them each such run prints
  `SKIP <test>` (the model draw test runs without its check of the game's programme), and the build's last lines count and
  list them. `scripts/Test-Project.ps1` and the test
  runners need `investigations/` and are the maintainers' tools.

## 4. Build

```powershell
pwsh -NoProfile -File native/frame/Build-GameBootstrap.ps1
```

Add `-VisualStudio`, `-ThirdParty` or `-Game` where your folders differ (section 3). It compiles the shaders and the module, runs the unit
tests (a public clone skips those whose private inputs it lacks, section 3), and writes the module, its controller, the Streamline DLLs and the Agility runtime into
`evidence/I-0066/artifacts/game-bootstrap-build` (the launcher's folder; `evidence/` is ignored by Git: in the maintainers'
checkout a link to their store outside the tree, in a clone a plain folder the build creates). `-Out <folder>` builds elsewhere; `-Cache <folder>` keeps the objects for a fast rebuild, with its own
`-Out`. A full build takes several minutes; a test failing fails the build.

## 5. Play

Double-click `tools/Launch-DS3-DX12-Borderless.cmd` (a borderless window; the other `Launch-DS3-DX12-*.cmd` name their
options, the `-Test` ones are the maintainers' test tools; `Launch-DS3-DX12.ps1` lists every switch in its header). The launcher checks the game's hash, copies the latest built module to
`%LOCALAPPDATA%\DS3-DX12`, backs the saves up to `%USERPROFILE%\.ds3-play-backups` (the last ten), starts the game through
Steam and lets the controller load the module; a crash leaves a dump and a report in `%LOCALAPPDATA%\DS3-DX12\crashes`. The
player's settings are one file beside the module, `rekindled-settings.ini` (« key = value » lines; the launcher's `-FrameRate`
and `-Reflex` write it; its keys and defaults in `native/renderer/rekindled_settings.h`). Its messages are in French. When the
shaders must be compiled (a first start, a new build), a progress page shows it (decision D-0172). `-Original` plays the original renderer, for comparison.

## 6. Rebuild the decompiled view (the kit)

The documents cite the game's functions by address (`FUN_1407xxxxx`, `DAT_…`) and link their decompiled exports as
`decompiled/DS3-1152-F-<RVA>.c`. Those exports are not shared; [kit/README.md](kit/README.md) rebuilds them on your PC, from
your copy, with Ghidra (one command, several hours of analysis the first time), names the functions as the project does, and
says whether your result matches the maintainers'. About 7 % of the game's functions are encrypted on disk by its protection
and cannot be rebuilt statically: the documents describe them in words.

## 7. How the documents are organised

- **Start kit**, in this order: [PRINCIPLES](.project/PRINCIPLES.md) (the owner's taste and rules), [THREAD-RULES](.project/THREAD-RULES.md)
  (how work is done, one line each), [STATE](.project/STATE.md) (where the work stands, its « resume rows »),
  [ROADMAP](.project/ROADMAP.md) (everything left, by numbered workstream), [IN-FORCE](decisions/IN-FORCE.md) and
  [DEFAULTS](decisions/DEFAULTS.md) (the rules and defaults in force). The map of the rest: [.project/INDEX.md](.project/INDEX.md).
- **D-numbers** are decisions: the full text in [decisions/LOG.md](decisions/LOG.md), which wins over every summary.
  **K-numbers** are technical claims with their status (HYPOTHESIS, OBSERVED, SUPPORTED, CONFIRMED, REFUTED) in
  [knowledge/LEDGER.md](knowledge/LEDGER.md); reports also mark an untested reading INFERRED.
  **I-numbers** are investigations (a contract and a RESULT each), kept in the private repository only.
- **Flags.** Test switches are small files beside the module (`<name>.flag`, a few `<name>.txt`), the player's settings
  `rekindled-settings.ini`; a default changes only by a decision, and its « way back » flag stays (DEFAULTS).
- **The method** ([WORKFLOW](.project/WORKFLOW.md), [METHOD](.project/METHOD.md)): work on a branch per item, reviews of every
  step by a fresh reviewer, a merge into `main` when written and reviewed, live tests on the owner's PC only under a written
  protocol (a hash-checked restore of the saves). Much of it is about coordinating several AI threads on one PC; a single human
  maintainer can keep the reviews and the evidence rules and drop the rest.
- Words you will meet: « the cover » (the original game's fill lights, kept at dose 1 by decision D-0328), « faithful » and
  « free » modes (cutscenes as the original framed them, or with the remaster's liberties), « the start check » (a one-minute
  launch after every merge), « a sheet » (before-and-after pictures for the owner's eye), lanes A, B, E, R (earlier parallel
  threads, all stopped or paused).

## 8. What the public copy lacks

The public repository is a filtered export of the private one (`kit/tools/Export-LightCopy.ps1 -Public`): `investigations/`,
`timing/`, `decompiled/`, `.claude/`, the maintainers' own PC studies, the `*.tsv` tables (but the kit's symbols) and most images
are left out, the user name and Steam ids masked, every instruction of the game's code quoted in a page or a comment replaced
by a placeholder pointing to the kit ([kit/README.md](kit/README.md) « What it does not rebuild »), and every file searched for
the game's bytes and keys before the commit. Links into the missing folders stay dead; the decisions, the ledger and the
roadmap summarise what the investigations found, with their numbers.

## 9. Where to begin

- The owner's work with Claude ends on 2027-01-10 (ROADMAP's first section); the last plan and the list of what was deferred to the next
  maintainer are at the top of [ROADMAP](.project/ROADMAP.md), the last position in [STATE](.project/STATE.md).
- First tasks: build from your clone (sections 3 and 4); run the kit and compare (section 6); then a workstream of ROADMAP's
  deferred list.
