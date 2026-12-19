# Handing the project to a future open-source maintainer without publishing decompiled code: the design

A study for workstream 18 (publication), D-0367. Status: **the plan, its four questions answered by Thomas on 2026-12-13
(section 1); kit v0 written (`kit/`, section 5), not yet run; nothing public, nothing pushed.** Written 2026-12-13 by the
study thread `claude/s-oss-handoff`, from the repository alone (no Ghidra run, no game launched), corrected after a step review
and a final review the same day. Observation, interpretation and proposal are marked as such; a legal point here is a question
for workstream 18's review, never an answer.

## 1. What Thomas asked

In the project chat and in this thread, 2026-12-13 (Paris times; the chat's messages relayed to this thread by id):

- 13:04 (`cmsg_01WS3kM3ZoUH1zM6HanT1et67YM5KvG98WFN4y4HS8vR1E`): « Sinon est ce que tu penses que c'est possible de guider la
  future IA qui prendra en charge le projet open source sans forcément upload le code decompilé? En lui donnant des repères peut
  être ».
- The coordinator's answer (13:04, `cmsg_01WS3kM3ZoUH1zM6HanT1et68haQAJutXQQoGuapHV2pbA`, its words, not his): three parts, our own
  code, landmarks in our own words, a reconstruction kit each user runs on their own Steam copy; addresses and signatures a grey
  area for the licence and security review.
- 13:05 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6HZA13xsQpF1ysftGPziVYN`): « Oui on peut dans un nouveau fil ».
- 13:05 (`cmsg_01WS3kM3ZoUH1zM6HanT1et6KnbPQLRw6eLFEdGpihBL66`): « Par contre faut bien spécifier la version du lanceur sur
  laquelle on a travaillé ». Read two ways at first: the game executable, or our own launcher and module (in this repository
  « lanceur » usually means `tools/Launch-DS3-DX12*`, D-0182); his answer 1 below settles it: the executable.
- This thread's four questions (13:24, `cmsg_01WS3kM3ZoUH1zM6HanT1et6W62pMw8aANekEtSvMkHpcr`, its words, in French as posted):
  « 1. Par « lanceur », tu voulais dire l'exe du jeu, ou notre lanceur et notre module ? […] 2. Est-ce que tu acceptes une règle
  d'écriture dès maintenant ? Dans les nouvelles docs, on décrirait une fonction du jeu avec des mots plutôt que de coller du
  code décompilé. 3. Est-ce que tu autorises le kit à poser nos noms par script dans un projet Ghidra neuf ? D-0269 ne le permet
  aujourd'hui que dans ta copie MCP. 4. Es-tu d'accord pour laisser les fonctions chiffrées hors du kit ? »
- 13:37 (`cmsg_01WS3kM3ZoUH1zM6HanT1et61sUUDiWGChAohAsg2ZCw3K`), his answers: « 1. Oui l'exe pardon 2. Oui 3. Oui 4. Oui ça sera
  moins lourd ».
- 13:39 and 13:40, on the cold-start test (section 8, step 5): « On fera un test si une IA extérieure au projet arrive à s'en
  sortir » (`cmsg_01WS3kM3ZoUH1zM6HanT1et6WAGR8Lv8sjvZpoaNZXVKJs`); to the coordinator's proposal (a fresh Claude first, then
  ChatGPT as a counter-check), « Un autre Claude ou Chatgpt ? » and « D'accord, par contre j'ai que ChatGPT gratuit, pas d'accès aux
  meilleurs modèles » (`cmsg_01WS3kM3ZoUH1zM6HanT1et6Pe1rCVdoQ4MwfEDz3yB3o5`, `cmsg_01WS3kM3ZoUH1zM6HanT1et6RYVvZpxxvsqXbjh39jBEC7`).
- 13:46 to 13:49, on the light copy: « J'autorise le push sur github actualisé avec le kit dedans », « Oui je voulais dire mettre à
  jour la copie légère et y mettre le kit dedans une fois prêt », « Tout ça en une fois » (this thread), and « On testera le kit
  plus tard, via github justement, je vais me reposer » (the chat, `cmsg_01WS3kM3ZoUH1zM6HanT1et6S2JkQrNvULUxxuaM8FackN`).

What is Thomas's here: the question, his yes to a study, the version, his four answers, the cold-start test with a Claude and the
free ChatGPT, the kit in the light copy in one delivery. The rest of this page (the three parts, the kit's layout, the classes,
the test's protocol and timing) is the coordinator's and this thread's proposal.

The frame does not move (CLAUDE.md, D-0274): Thomas's own Steam copy, offline, personal use, Easy Anti-Cheat never bypassed,
nothing redistributed; no decompiled code or game file on line; « no public repository planned » stands until Thomas decides
otherwise; the push of the light copy is his own (the settings refuse `git push` to threads). The coordinator's brief
named « chantier 16 » for the review; in the ROADMAP the licence and security review before going public is workstream **18**.

## 2. The pinned versions

Every address, name, offset, byte check and decompiled file in the repository is valid for one executable only; the kit
refuses any other.

| Item | Value | Source |
|---|---|---|
| Game | Dark Souls III, Steam AppID 374320, base depot 374321 and both DLC depots | K-0002 |
| Executable | `DarkSoulsIII.exe`, file version 1.15.2.0, 88,960,032 bytes | K-0001 |
| SHA-256 | `EF5E07C55222F14FFDDECF2C724A0C2A95CEF0D4DA0E075B0DE0BB108B69498C` | the ledger shows it truncated and its I-0001 evidence is absent from the store; the full value is asserted by `native/frame/Build-GameBootstrap.ps1:150`, `investigations/I-0066-independent-native-startup/Read-LoadedCode.ps1:9` and some forty other scripts |
| Steam build | BuildID and TargetBuildID 10167187 | K-0002; the canonical Ghidra project's name `DS3_1_15_2_10167187_I0002_FINAL` |
| Image base and names | `0x140000000`; files `DS3-1152-F-<RVA>`, names `<Role>_<address>` | `decompiled/README.md`, D-0269 |
| Analysis tools | the canonical project was analysed under Ghidra 12.1.3 (`timing/evidence/I-0005/TOOLCHAIN.md:6`); the DS3 mirrors are in 12.1.4's format since D-0269; the kit pins 12.1.4 and JDK 21 | WORKFLOW « Tools », D-0269, `kit/TARGET.json` |
| Our side, for the record | the launcher and module built and start-checked from `f6f0e5ce3` (`start-f6f0e5ce3`), `main` at `6a17e856f` (documentation only since) | STATE |
| Architecture reference (read only, never published) | Elden Ring 2.7.1.0, Steam BuildID 25080141, `eldenring.exe` SHA-256 `1A3547101327F65D0C76DA2F9190AC0AA66871EA42BAE2AECC61E11A8B597891` | the ER Decompilation folder's I-0001 and I-0002 provenance (D-0195) |

Observed limits: K-0001 is « this local file identity, not all copies of DS3 1.15.2 »; K-0002 read Steam's local manifest, no
remote depot comparison. Whether every Steam copy of 1.15.2 has this hash is UNVERIFIED (the kit's first users would tell).
If FromSoftware ships another patch, the kit and the module stop on the hash together; moving our names to a new executable
(Ghidra's Version Tracking or a function-matching pass, run by the user) would be the kit's next version, not designed here.

Rule (D-0367): `kit/TARGET.json` holds the table; every kit script checks the executable's size and SHA-256 before it reads it
further and stops with a message naming the version it needs. Proposal, not applied: every public page that cites an address
says once, at its head, « addresses: DarkSoulsIII.exe 1.15.2.0, SHA-256 EF5E07C5…B69498C » (`kit/README.md` says it for all).

## 3. What exists today

Observed on `main` at `6a17e856f` (10,897 tracked files), before D-0366: since then the keys are read from the player's copy
(`tools/GameKeys.ps1`, `tools/ds3_keys.py`), the game's code literals replaced by SHA-256 checks (`ffx_display_sites.h`,
`model_palette_indices.cpp`, `CodeIs`), the decompiler's text rewritten, and the light copy made private (2026-12-14, about
01:04); the items below that say otherwise are this state's, kept as the study's starting point, by a Sonnet worker's read-only sweep, this thread's spot checks and the
reviewers' recounts. Counts come from greps, not from reading every file.

**The analysis apparatus, outside Git.** `game/DarkSoulsIII.exe` and `game/ghidra/` (the canonical project) are ignored. Under
`C:/Users/User/Tools/DS3-Decompilation`: Thomas's GhidraMCP copy (`ghidra-mcp-ds3`), Ghidra 12.1.3 and 12.1.4, the JDK, the
unpacked game copies (`game-unpacked`, `gamedata-i0110` to `-i0149`), Elden Ring material (`er-bne`, `er-post`, `er-mirror-*`)
and the NVIDIA and Microsoft SDKs (`third-party/`); the DS3 mirrors (`ghidra-mirror-i0066`, `-i0068`, `-menus`) are named there by
`.claude/agents/ghidra-research.md:23` but were not found there by `ls` on 2026-12-13 (their place to check). Elden Ring's
analysis also lives in `Desktop/ER Decompilation` and `Tools/ER-Decompilation`. The evidence store (`Desktop/DS3_evidences`)
holds the runs' captures, among them the decrypted-code captures below.

**The protection and the decrypted-code overlay (D-0272, I-0133).** 15,602 of the executable's 222,418 functions (3.06 MB, 7.8 %
of its code) are encrypted at rest; 495 more carry small runtime patches and 1,216 start with a jump into the protection (I-0133
RESULT). A capture of 2026-10-09 caught 98.3 % of the encrypted bytes decrypted in the running game; the overlay (`overlay.bin`,
in the evidence store) is laid over the static image by `I0066Overlay936.java` before an encrypted function is read. Other
GhidraScripts also write captured bytes into Ghidra's memory (`I0066LoadedCode.java:43`, `I0114LoadedDecompile.java:39`,
`I0067Map.java:326`); 24 files of `decompiled/` (12 functions) are `.loaded*` exports from such bytes. So the decompiled view of
the encrypted functions cannot be rebuilt from the file on disk alone. Eleven scripts read a running process, among them
`Read-LoadedCode.ps1`, which dumps decrypted code from the running game.

**Names.** `decompiled/GHIDRA-NAMES.tsv`: 2,274 rows `address, name, role, source`, written into the GhidraMCP copy by hand through
the MCP server, one session at a time (D-0269). No tracked script renamed or labelled before the kit (no `setName` or
`createLabel` in the 73 tracked `.java`).

**Decompiled and disassembled game code in Git.**

| Where | What | Count |
|---|---|---|
| `decompiled/` | Ghidra output from mixed sources (12.1.3, the 12.1.4 mirrors, the overlay, names applied): `.c`, `.asm.txt`, `.xrefs.txt`, `.calls.tsv` (and 5 `.xrefs.tsv`), and one-off `.bounds`, `.listing`, jump-table and byte dumps | 7,427 files, 26.6 MB (3,295 `.c`) |
| `timing/evidence/` (the historical timing project, D-0196) | copies of decompiled functions and xref tables beside our probes and reports | 865 `DS3-1152-F-*` files of 1,443 |
| docs (`investigations/`, `knowledge/`, `.project/`), Ghidra | Ghidra-style tokens (`undefinedN`, `param_N`, `local_…`) in 71 of 639 `.md` files, most of them short citations, a few with pasted listings (I-0112 `UNLOCK-SITES.md`, I-0138 `ER-TONEMAP-HDR.md`, I-0137 `ORIGINALS.md`, I-0067 `MENUS-MAP.md` the most); about 7,900 `FUN_14…` mentions over some 180 files; 169 Markdown links into `decompiled/` | |
| docs, the game's shader programmes | fragments of the game's shader disassembly (`fxc /dumpbin`: `dcl_`, `cbN[]`, `rN.xyzw`) | 41 `.md` files |
| docs, Elden Ring | studies of ER's techniques read by decompilation (`ER-VOLUMETRIC-FOG.md`, `ER-TONEMAP-HDR.md`, `ER-TAA-STUDY.md`, …) | 161 `.md` mention Elden Ring |

**Scripts.** Four headless Ghidra drivers (I-0066 `Invoke-Ghidra.ps1`, I-0067 and I-0068 `Invoke-Map.ps1` on the DS3 project;
I-0104 `Invoke-ErGhidra.ps1` on the Elden Ring mirrors), the 73 GhidraScripts, about 40 readers of game data (MSB, FMG, PARAM,
GPARAM, MTD, FLVER, EMEVD), `tools/Find-DS3Game.ps1` (the game found through Steam's records). Some forty `.ps1`, `.py` and
`.java` files assert the full SHA-256; many GhidraScripts check nothing. Some still use a fixed Steam path
(`Build-GameBootstrap.ps1:149`, `Read-LoadedCode.ps1:7`).

**The game's keys in scripts.** The regulation file's AES key (`Data0.bdt`) is a literal in
`investigations/I-0066-independent-native-startup/Map-ArmourItems.ps1:55` and
`investigations/I-0067-static-menus-subsystems-map/Get-ParamRows.ps1:16` (and `I-0145 Get-NamedParams.ps1`); the save files' AES key in
`I-0066 Test-SaveSteamId.ps1:15`, `Map-ArmourItems.ps1:128`, `investigations/I-0140-effect-families/Read-SaveSlot.py:12` and
`New-StatsCopy.py:12` (which also re-encrypts an edited save, line 59). `investigations/I-0135-bne-logo-dark/tools/ErArchive.cs`
reads Elden Ring's keys from that executable at run time instead.

**The archive unpacker.** `tools/Unpack-GameCopy.ps1` decrypts the game's archives (the BHD5 indexes RSA-decrypted with the
public keys, the BDT ranges AES-decrypted) with BinderTool 0.5.2 (pinned by hash) and UXM's name dictionary, both third-party and
kept outside the repository; its output must stay under `Tools/DS3-Decompilation` (lines 3 to 17); it copies `Data0.bdt` still
encrypted (line 13).

**The module (`native/`, 424 files).** It finds the game by fixed addresses, never by byte patterns (no pattern scanner found):
mostly RVAs (252 in `frame/ffx_display_sites.h` alone), 78 absolute `0x14xxxxxxx` literals, a few named RVA constants
(`frame/scene_ingress.cpp:11`, `content/acquire.h:9`, `world/yebis_shafts.h:128`), and some 840 distinct game addresses in
comments over about 100 files. **It carries the game's own instruction bytes**: `frame/ffx_display_sites.h` lists 252 sites,
each an RVA and its 7 original bytes, checked in the file and in memory « before the rewrite »; about twenty files carry such
byte arrays or original-bytes checks (`effect_system.h:76`); the module hooks game functions and rewrites game code in memory
(the executable on disk is never patched, D-0272). The executable's identity is pinned three ways: the build script refuses any
other SHA-256 (`frame/Build-GameBootstrap.ps1:150`), the module checks size, timestamp, image size and checksum
(`frame/original_image.h:15`), some readers check a vtable first (`acquire.h:9`). About 70 files cite a decompiled function in
comments (some 450 lines, the `game_bootstrap/*.inc` the most) and some re-implement its logic or copy its constants
(`content/decal_constants.cpp:7`: « Transcription of FUN_140198910 … constants only »). **Shaders transcribed from the game's
and YEBIS's programmes**: `renderer/shaders/post_tone.hlsl:6` (« transcribes the original's pixel programmes operation for
operation »), `post_glare.hlsl:1-6` (YEBIS, Silicon Studio's middleware: « our transcription of the library's CPU formulas »),
`rt_lights.hlsli:2` (« transcribed from the light programmes' DXBC »), `rt_ao.hlsl:10`, `rt_shadow.hlsl:190`,
`cloth_velocity.hlsl:4`; 73 files of `native/` cite DXBC or `fxc /dumpbin` readings, 76 name YEBIS. No game file, texture or
shader bytecode is tracked; two game DXBC blobs are pinned by hash only (`display_blobs.h`). The engine's architecture follows
Elden Ring's, read by decompilation (D-0195; 42 files of `native/` name it). Third-party code tracked: zlib, the AgX tone mapper
adapted from Filament (Apache-2.0) and the ACES fit (MJP and Stephen Hill, MIT), in `native/THIRD-PARTY-NOTICES.md`; Streamline,
NRD, SHaRC, the Agility SDK and MinHook are linked from outside.

**Game data in Git.** No extracted game file. Small derived tables (I-0067 `menu-gfx-features.tsv`, `quality-table.tsv`; I-0066
`shadow-sl5-oracle.tsv`), param and map values quoted in prose, and our 18 replay paths (`scripts/replay/*.path.json`, our own
recordings in the game's map coordinates). One image tracked, our own title mockup.

**Personal data and secrets.** No token, API key or SteamID literal found; the game's keys above. Thomas's Windows user folder
appears in absolute paths: about 1,400 lines in some 377 files, including `.mcp.json` and `CLAUDE.md`.

**The light copy today.** `C:/Users/User/Desktop/ds3-d3d12-native` (remote `Argo777-DS3/ds3-d3d12-native`): **public** when read
without credentials on 2026-12-13 (the page and GitHub's API; the security audit had found it private on 2026-11-23); one orphan
commit « Copie de main 65b52135c » (2026-12-11), 2,361 files, made by the earlier Codex method (git history:
`1000feacd^:.claude/skills/codex-github-copy/SKILL.md`): `decompiled/`, `*.tsv`, `timing/evidence`'s static folders and
`model_palette_indices.cpp` left out, « User » replaced by « User ». It still holds 87 files with Ghidra-style tokens, the six scripts with the
game's keys and the 18 `native/` files with the game's instruction bytes, online; whether it goes back to private is Thomas's.

## 4. Ours, derived, grey

Interpretation of section 3, to be confirmed by workstream 18's review. Three classes: **ours** (could be published after the
review), **grey** (our work, but it states or carries facts of the executable or of another's work: the review decides),
**never** (derived from the game, from YEBIS or from Elden Ring; stays private, rebuilt locally where it is needed).

| Material | Class | Why | In a handover |
|---|---|---|---|
| The D3D12 engine, upscalers, RT and PT code (`native/renderer`, most of `native/frame`) | ours, with one question | written by the project; its architecture follows Elden Ring's read by decompilation (D-0195) | published after the review checks how close the derivation is; `FUN_` comments reworded |
| Shaders and formulas transcribed from the game's and YEBIS's programmes (`post_tone.hlsl`, `post_glare.hlsl`, `rt_lights.hlsli`, … ; 73 files cite DXBC readings, 76 name YEBIS) | grey | our HLSL, but « operation for operation » transcriptions of FromSoftware's and Silicon Studio's programmes | the review decides; a rewrite from a description may be asked |
| The hooks and readers (`native/frame/game_bootstrap`, `native/world`, `native/content`) | grey | our code, with the executable's addresses and some logic or constants transcribed from decompiled functions | the review decides; a clean-room rewrite of the transcribed parts may be asked |
| The game's original instruction bytes in `native/` (252 sites in `ffx_display_sites.h`, about twenty files) | never in a public tree as they are | bytes of the game's code | proposal: checked by hash, or read from the user's own executable at build time |
| The identity pins (hash, size, timestamp, vtable RVAs) | grey | facts that let the module refuse a wrong executable | the review decides; they protect the player |
| Our method, decisions, plan, ledger, investigations' prose | ours | our words | through the export filter (section 6); the investigations and `timing/` kept private by `-Public` since 2026-12-14 |
| Pasted decompiled listings and shader disassembly in the docs (a few of the 71 Ghidra-token files; 41 shader files) | never | the game's or Elden Ring's code | replaced by a pointer to the kit's local file (section 6) |
| `decompiled/`, the 865 copies in `timing/evidence/` | never | decompiler output of the game | rebuilt by the kit on the user's PC, the static functions only |
| The decrypted-code captures (`overlay.bin`, the `.loaded*` sources) and the scripts that read a running process | never | the game's own code, captured out of the running process | out of the kit (section 5) |
| `GHIDRA-NAMES.tsv` (our names on its addresses) and the kit's `cited.txt` (whose « encrypted » marks also map the protection) | grey | our names and roles, keyed by the executable's addresses | in the kit, if the review accepts addresses |
| Static Ghidra scripts on the DS3 executable, game-data readers without a key, `Find-DS3Game.ps1` | ours | they read the user's own copy and carry no game byte | the kit's core, each with a hash check and a security review |
| The scripts that write captured bytes into Ghidra (`I0066Overlay936.java` and the others above) | ours, but useless without the captures | they need the decrypted bytes | out of the kit |
| The scripts carrying the game's keys (section 3) | never in a public tree as they are | a key of the game | proposal: read from the user's own executable at run time, as `ErArchive.cs` does for Elden Ring (whether DS3's executable holds them is to check) |
| `Unpack-GameCopy.ps1` (decrypts the archives) and its tools BinderTool and UXM's dictionary | grey | our script, third-party tools, and it decrypts the game's archives | the review decides |
| Derived tables and quoted param or map values | grey | small facts read from the game's data | rebuilt by a later data step of the kit, else the review decides |
| Our replay paths (map coordinates) | grey | our recordings in the game's coordinates | the review decides |
| Elden Ring's decompiled material, its studies and `Invoke-ErGhidra.ps1` | never | another game's code, read for architecture only (D-0195) | the studies' conclusions in our words only, no ER listing, no ER address |
| NVIDIA and Microsoft SDKs, DLLs | not ours to ship | already outside the repository (D-0252, D-0274) | the user installs them; their licences gathered by workstream 18 |
| Thomas's paths, name and quotes | personal | his | removed or kept on his word |

## 5. The reconstruction kit (v0, written, not yet run)

The kit is our own code and our own words; it carries no byte of the game and no decompiler output. It rebuilds, on the user's PC
and from their own copy, the static part of what the private repository holds as derived material.

```
kit/
  TARGET.json                  the pinned versions (section 2), the Ghidra version, the project's name
  README.md                    for the next maintainer (human or AI): what to install, the one command, what it cannot rebuild
  Build-Reconstruction.ps1     the one command: finds the game (tools/Find-DS3Game.ps1 or -Game), checks size and SHA-256,
                               refuses an output folder inside a Git work tree, the game folder, a network or OneDrive
                               folder, or a folder not its
                               own, checks Ghidra's and the JDK's versions, copies the executable under -Out and hashes the
                               copy, one hidden headless session (import and auto-analysis, or -Reuse), the names, the
                               exports, the hashes
  ghidra/KitApplyNames.java    the program's SHA-256 checked; names.tsv's names and plate comments into the fresh project
  ghidra/KitExportCited.java   the program's SHA-256 checked; each cited function not encrypted as DS3-1152-F-<RVA>.c /
                               .asm.txt / .xrefs.txt, plus status.tsv (never a neighbouring function under a cited name)
  symbols/ds3-1.15.2.names.tsv address, our name, role, the doc that states it (from decompiled/GHIDRA-NAMES.tsv; roles
                               already reread in the kit kept)
  symbols/ds3-1.15.2.cited.txt every function of decompiled/ and every DS3-1152-F id of a tracked file, by RVA: « encrypted »
                               inside one of I-0133's encrypted functions or read as a .loaded export, « changed » inside one
                               of its functions patched at run time, « static » otherwise
  check/SHA256SUMS.out.txt     the hashes of the maintainers' own run (after kit v0's first run)
  tools/New-KitSymbols.ps1     maintainers' side: writes symbols/ from the private repository (-Check compares)
  tools/Export-LightCopy.ps1   maintainers' side: stages the light copy's content from a commit (section 6)
```

Later, not in v0: `types.h` (our structure declarations), a data step rebuilding the quoted tables (it needs the regulation's
key, section 4), `names.tsv`'s roles reread into our own sentences.

Choices and why:

- **One command, offline, read only on the game.** The game found through Steam's records or named; the executable and its
  protection never patched; no running process read; Easy Anti-Cheat never touched (WORKFLOW « Tools », D-0272). Every script of
  the kit that reads a game file goes through `security-reviewer` before it exists in `main` (skill `review-security`).
- **The output outside any Git tree, and the Ghidra project kept apart.** By default `%LOCALAPPDATA%\DS3-Rekindled-Kit`; the kit
  refuses an output folder inside a Git work tree, so decompiler output cannot be committed by a user or a fork. A Ghidra import
  stores the program's bytes: `<Out>/ghidra/` holds the whole executable's code and is never shared (the README says so);
  `<Out>/input/` its copy of the executable, `<Out>/decompiled/` the exports. The light copy's ignore rules add `/decompiled`,
  `DS3-1152-F-*`, `/input/`, `*.exe`, `*.gpr` and `*.rep/`, so a junction a user makes from the tree to the exports, or a copy,
  cannot be committed by `git add`.
- **The static functions only** (Thomas: « Oui ça sera moins lourd »). The encrypted functions cannot be rebuilt from the file on
  disk; reading them needs the running, protected process. `cited.txt` marks them and the docs describe them in words; their
  links do not resolve after the kit's run. The functions patched at run time (I-0133's `partly_changed`) are exported as
  Ghidra sees them on disk and flagged; `status.tsv` flags undecodable bytes (`baddata`).
- **Same file names, not every suffix.** The kit recreates `DS3-1152-F-<RVA>.c`, `.asm.txt` and `.xrefs.txt` in one of the
  formats found in `decompiled/` (the `.c` with its header comment; `.asm.txt` and `.xrefs.txt` headerless, address first); the docs' links resolve once the user points `decompiled/` at `<Out>/decompiled/` (a junction they make; v0 does
  not make it); a link to a one-off export (`.bounds`, `.listing`, a jump table, a byte dump, `.loaded*`) stays dead.
- **Reproducible against itself, compared by sample with today.** Today's `decompiled/` comes from mixed sources, so the kit cannot
  reproduce it byte for byte. The acceptance is that two kit runs on one PC give the same hashes, and a sample of its exports
  reads as today's (the same calls, constants and structure), checked by a second reader. Whether another PC gives identical
  bytes (thread count, analysis order) is UNVERIFIED: the comparison then lists differences rather than failing.
  The first run (2026-12-14, 01:49 to 15:18 Paris, with Thomas's Ghidra paused and resumed for other threads' measures;
  Ghidra 12.1.4 headless, JDK 21): « Analysis succeeded », its console also holding 8,264 ERROR lines of the analysis
  (7,222 « Failed to disassemble », the rest exception-handler tables), 2,274 of 2,274 names applied (none created, none
  missing), 14,214 files exported; its sums are `check/SHA256SUMS.out.txt`. Against `decompiled/` by instruction streams
  (`kit/tools/Compare-AsmExports.py`: 3,236 `.asm.txt` in both; address, mnemonic and operands, the formats' columns
  aside): 2,617 identical, 607 differing only by the function's bounds (one holding the other's rows), 12 otherwise, each
  with the kit's rows far more (10 to 1,192 rows only in the kit) and `decompiled/`'s a few (1 to 15: older excerpts,
  partial bodies). The `.c` differ as expected (the names applied, return types recovered). Two runs on this PC (§8 item 5,
  « The kit's second run »): every `.c` and `.asm.txt` identical; of the lists of references, 17 in another order and one lacking
  2 of its 2,957 rows (I-0153), which the kit's check reads as sets since (a reordered list no difference, a few rows missing a warning, other rows a difference).
- **Names by script only into a fresh project of the user's own executable** (D-0367 amends D-0269); never into the GhidraMCP
  copy, a mirror or `game/ghidra`; the rule « a name only where the repository states the role » carries over.

## 6. The landmarks: the docs in our own words, and the light copy

What a future maintainer needs most is already ours: the decisions, the method, the plan, the investigations' accounts, the
ledger's claims. (The public copy carries all of them but the investigations' accounts since 2026-12-14, below.)

- **The private repository stays the source.** The light copy (and a public tree, if Thomas ever wants one) is produced by
  `kit/tools/Export-LightCopy.ps1` from one commit, never by publishing this repository: its history holds `decompiled/` and every
  past state of it. It stages into a new folder, and with `-Target` commits it on a new orphan branch of the light copy's
  repository (`snapshot-<commit>`, in a worktree of its own); it never pushes. Thomas pushes.
- **What the export leaves out or rewrites**: the earlier method's exclusions (`decompiled/`, `*.tsv`, `timing/evidence`
  (whole since D-0366), `.claude/`; `model_palette_indices.cpp` kept since D-0366 replaced its shader streams by SHA-256 checks,
  the module building from it), plus every `DS3-1152-F-*` file wherever it lies; the kit's symbols (`kit/symbols/*.tsv`, against
  D-0366's `*.tsv` rule: Thomas's « avec le kit dedans », D-0367's line) kept; files carrying the game's keys; any file type not on its allowlist (the text types the repository tracks, and PNG images, rebuilt from their image
  chunks: text, Exif, ICC and provenance chunks dropped and named in the report);
  fenced Markdown blocks of decompiled code, disassembly or shader disassembly replaced by a pointer to the kit, and so are the
  fences paraphrasing the game's code: the game's addresses in the fence or in the two lines above it, three lines or more
  and half its lines or more shaped as code with or without « ; » (an assignment, a call with arguments, a return, a control
  line, a delete). A call-flow outline whose calls hold prose (« Update (frame update) ») is not counted by this rule (one naming two `FUN_…(`
  or more falls under the excerpt rule, as before); a description
  shaped as assignments goes too (the safe side). Since the snapshot sweep of 2026-12-14, an instruction quoted inline is
  replaced by a placeholder too. Where it looks:
  - a page's code spans, a span wrapped over the lines of one paragraph included (a paragraph ends at a table row, a list
    item, a heading or a change of quote depth; one with an odd number of backticks is judged line by line), and the
    page's prose and kept fences;
  - the `//` comments of C, C++, HLSL, C#, Java and JavaScript files (found outside strings), the whole-line `#` comments
    of PowerShell (outside here-strings) and Python, every line of a text file but the data under `kit/` and `scripts/`
    (still judged by the checks below). Code is never
    rewritten.

  A listing line found outside a replaced fence is replaced too, its prefix or table cells kept (three such lines still
  fail the export, as a signal). Decompiled code paraphrased inline is replaced: a code span holding two statements or more
  (split at « ; », « { », « } ») with the game's references (an address name, an executable address, an offset « +0x.. »).

  In a code span, each « ; »-separated piece is judged (a leading « ... » or address label aside):
  - a line of a listing (the disassembly pattern);
  - a mnemonic with a register or memory operand and a second operand, or with a lone memory operand (a size word with or
    without « ptr »; a register, a 0x number, an executable address or an « h » number inside the brackets, or a bare
    number alone, « [0] »);
  - « and », « or », « in », « xor » on a register or memory operand, a « set… » on one alone, « ret » with a count;
  - a jump, a call, a « lea », « mov » or « push » to an executable address or a `FUN_`/`LAB_` name;
  - AT&T forms (an operand written `%reg`, `disp(%reg)` or `%gs:…`, a call or jump through `*disp(%reg)`);
  - a shader declaration (`dcl_…`), or a shader opcode with its suffixes before a register (r, o, v, x, u, g, t, indexed, or a
    named one such as `oDepth`) and a comma or nothing.

  In prose and comments (a paragraph, or a comment and the whole-line comments after it, read as one text so a wrapped
  instruction is seen; the lines stay as many), the stretch of an instruction written out is replaced: a real x86 mnemonic
  (a list), a register that reads as no word (rax, eax, r9d, xmm1; an 8- or 16-bit one before a register, a memory operand
  or a number) or a memory operand holding one, a comma and up to three more operands (a number starts with a digit), with
  an address label before it; « and » and « or » in small letters only on memory or a 0x number (« saves rcx and rdx, r8 »
  stays); a lone sized memory operand holding a register or a number (with or without « ptr ») after « inc », « push »,
  « set… », « fst… » and their kind, and a call or jump through a slot (« [instruction removed from the light copy (D-0367)] »; to an address alone it stays); or a shader opcode, a register (named ones
  such as `vThreadID` too), a comma and every operand after it (constants, literals, swizzles). Calls and jumps to an address stay there (the call graph is a
  landmark). Self-tests in the script hold each form, the whole instruction gone, a comment run kept as many lines, and our
  own phrasings that must stay (« copies rax, rdx and r8 », « float dx, dy »); the self-tests' addresses, immediates, offsets,
  frame sizes and bytes are invented, none copied from a page or a listing (a short generic instruction may still coincide
  with one of the game's, without an address to place it). A page's disassembly lines
  outside replaced fences (behind quotes, list markers, check boxes or comment marks, and in every table cell too) are counted before any
  replacement: three fail the export. A constant's name (« cb0[1].y ») stays.

  Then every kept text file but the script itself (its self-tests, named in the report) is read again line by line with
  the same detectors: what is still there (in code, in a form the replacement misses) is listed as `instructions_left`, and
  `-Public` fails on it. That re-reading cannot see what the detectors miss, and two final reviews still found
  transcriptions in the investigations' notes (span pseudo-code without an address in the span, shader programmes in fences,
  the forms left below). So, since 2026-12-14 (the coordinator's choice under Thomas's delegation, his to reverse),
  **`-Public` leaves `investigations/` and `timing/` out** (and this PC's and account's own studies, `disk-c/` and
  `usage-limit/`, after the snapshot's security sweep): the public copy holds our code, the kit (whose symbols carry the
  landmarks in words), the scripts, the rules, the decisions and the ledger. And **a broad suspect check** fails `-Public`
  on any line holding two registers, a register with a bracket offset or an executable address or an address name, an
  upper-case mnemonic before a register or a number, two shader operands, or two statements with the game's references,
  in every kept text file (C-like code's comments only: the code is ours), unless the line, trimmed, is on
  `scripts/export-suspects-allowed.txt` (its SHA-256, the file, the reason; the hash alone is checked, so a line read
  approves the same text in any file), the lines read once by hand. On 2026-12-14:
  189 lines read, 9 comments that quoted the game's instructions or their sequence by mnemonic rewritten in words (a tenth,
  in a FIXED block, gets the placeholder in the copy: an upper-case mnemonic « by », « from », « into » a bracket), the rest listed (the export's own
  self-tests and rules, the ledger's claims told in words, our comments' calling conventions and our stubs' code, false
  positives). A line changed or new is suspect again until read; `-Suspects <tsv>` lists them. The public check's mark
  names the list's hash (`export-v5` since I-0151 kept the precompile page's picture, pinned by its blob), so each change of the list marks the earlier copies as not checked by this version
  (the delete-and-recreate step printed again): the list is read from the exported commit, not from a working tree.
  `-Target` leaves the two folders out too (it always applies `-Public`). Recorded as the coordinator's delegated choice
  (2026-12-14, Thomas asleep); a decision of the log once Thomas has said so (D-0309). What the public copy loses: the
  investigations' accounts, and the scripts that read their files (`Test-Project.ps1` wants `investigations/README.md`;
  the replay, witness, start-check and test launchers their flags and tables) do not run from it as cloned (the build already
  needed `evidence/`, in no copy). The suspect rule's gaps: upper-case bare R8 to R15 are not counted (the plan's steps
  share the names; « R8D » is), nor 8-bit registers, nor CALL, JMP, Jcc, SETcc or RET with a register; a `/* */` comment is
  not judged, and a `//` comment after one holding an apostrophe is hidden from the conversion. Some listed lines are
  register notation rather than words (ledger K-0232, K-0258, K-0497's composite written as its outputs, `rt_reflect.hlsl`'s
  « o1.z = t26.a »), read and kept as landmarks; our stub's comment in `ffx_observe.cpp` keeps operand residue around its
  placeholders.

  Measured on the branch at 9a6e92a30 (a private stage, the investigations included; report in the scratch stage, not
  kept): 311 instructions and inline paraphrases in 91 files (72 pages) and 44 fences in 21 pages, read by hand when they
  were first measured; two left in code (a script's string, a test's comment naming a shader declaration), rewritten in the
  private tree on the branch; about twenty-five of the replacements are ours (the comments of the module's own stub code, a script's output, shader
  declaration names, a generic notation), the safe side. A script's own match pattern that spelt the game's instructions
  (I-0068's `Get-YebisGlobals.ps1`) was rewritten to test the register apart. The paraphrase rule also takes our own
  code next to an offset (`GAMMA-COLOUR-PATH-READY.md`'s proposed interface), a known loss on the safe side. Left (neither
  replaced nor listed): a lone register operand (« push rbx »); a mnemonic with an immediate alone
  (« AND 0xFFFF0000 », a mask cited as a fact); our generic notation (« OR r32, [r+0x18] »); a bare bracket paraphrase without
  a mnemonic (« [RSP+0x18]=RSI »), and register prose (« R9D = R12D », « sets AL=0 »); a wrapped line inside a kept fence;
  a code span wrapped over two `//` lines (its x86 two-operand forms are caught by the prose rule); a Python or text line
  wrapped; a fence citing the game only by short offsets (« 51AA0 »); a single statement of decompiled code in a span. Other text files
  mostly made of decompiler output dropped; the user name and the Steam ids (the PC's own, read at run time, in their three forms, and any individual id written apart from
  other digits) masked;
  `/decompiled`, `DS3-1152-F-*`, `/input/`, `*.exe`, `*.gpr` and `*.rep/` added to the ignore rules. Checks on each text as it
  is read (a file neither text, strictly decoded, nor a PNG, a fence left open, disassembly lines outside replaced fences) and again on the
  written files decoded as text (no excluded file, no personal value, no key pattern, no executable image, no PNG chunk outside the list, no file mostly made of decompiler output
  other than a page or a native source, the ignore rules present; the commit's identity a GitHub noreply address). Its report lists what was replaced, and the files where
  Ghidra's names remain (201 at 9a6e92a30, pages and sources, the kit's symbols exempt; kept). `-Public` judges by
  the decompiler's own names alone (types, parameters, locals, temporaries, casts; an address named `FUN_`, `DAT_`, `LAB_` is a
  landmark): it fails pasted code, four statement lines or more in a row of which two lines use such names outside a `//`
  comment (a wrapped statement's lines, labels and comments carry the row on; a block of `//` lines holding two lines of C or more
  (assignments, calls and their wrapped heads, declarations, returns, braces, `if (`-like lines) is read as code, a lone
  commented statement staying a comment; in a page, inline code spans, `<code>` and table cells, the statement-shaped ones alone
  when a line has some, and statements joined after « ; », « { », « } » or at « ... » are read as lines of their own), and the
  files dense with them. Measured on 2026-12-14 (`Get-Random -SetSeed 7 -Count 1000` over `decompiled/*.c`, each function's
  lines between its first `{` line and its last, non-blank, cut in consecutive blocks; seven layouts: plain, as `//` comments,
  inline code with a note, table rows with or without a note, `<code>`, joined): 85 to 86 % of 4-line blocks fail, 96.6 to 96.8 %
  of 6-line, 98.7 to 98.8 % of 8-line, 99.7 to 99.8 % of 20-line; seed 1 gives 94.4 to 94.5, 96.2 to 96.3 and 97.2 % at 6, 8
  and 20 lines (each version of the functions measured in a module of its own; against the rule before, the table layouts
  lose 0.1 to 0.3 % of their blocks, mostly cells whose « || » was counted as two statements; the scripts, both versions of the
  functions and the outputs in `evidence/_studies/open-source-handoff/measurements/pasted-rule/`), one long switch of case labels holding most of the 20-line misses (not counted). Known gap: decompiled code with few of the
  decompiler's own names (switches of labels, initialisers of constants) is caught by neither rule; the scanner covers its
  bytes, and its DECOMPILER kind (D-0366's thread) fails lines holding Ghidra's locals, helpers and casts. Left as Low by the reviews of 2026-12-14: a
  page's raw line opening with « - », « + », « * » or « > » and a space loses that operator as a list marker (a wrapped
  continuation written outside code spans); statements quoted without their « ; »; one `/* … */` statement per line; prose
  starting with « if », « for » or « do » in a table cell read as a statement. On
  the same day it failed, before D-0366's rewrites were merged, three files dense (two pages and `native/content/decal_constants.cpp`) and
  five pasted (that source and four pages), and no file of the public-copy thread's branch, where they are rewritten. `-Public` also leaves the images out (the
  title screen's mockup showed the game's logo and notice), but for the precompile page's picture, Thomas's own (I-0151), which
  the copy's build needs: kept at its pinned blob, any other blob there failing the export. These files are kept in
  the private tree so that the copy builds; the public-copy thread renamed their locals and rewrote their comments, which clears
  the gate, but `decal_constants.cpp` still says it transcribes `FUN_140198910` (risk 5 below); prose citing
  address names stays, and so do our sources' comments naming a parameter.
  `timing/evidence/` is left out whole (D-0366: the archived timing workstream's raw evidence, its probes holding the game's
  prologue bytes). Elden Ring's studies, all under `investigations/`, stay out of the public copy with it; a private stage
  keeps their prose and replaces their fenced listings.
- **Byte literals are kept and listed** (62 files at 9a6e92a30; 33 in the public copy): `-Public` does not judge them by their
  shape; with `-Target`, before the commit, it runs `scripts/Find-GameBytes.py` (D-0366) on the staged tree, which looks for the
  game's keys in the spellings it lists and for byte runs found in the pinned executable or in the captured decrypted code
  (the evidence store's captures, read with `--evidence`; `-Corpus` adds files), the runs read and found to be chance allowed
  by their hash; it runs with the export's own git, first on the empty tree before anything is written (its own checks of
  the executable, the keys and the captures); a finding, a refusal of the scanner or a summary saying a part was not searched
  stops the export before the commit, each reported apart. `-Public` stages only with `-Target` (a dry run apart), and
  `-Target` always applies `-Public` (a repository's visibility can change after the copy is staged; the light copy was
  found public on 2026-12-13): the dense files, the pasted runs and any finding of the game-bytes search stop the commit.
  Before the push command, the export reads the target's history as its clone knows it and, when a commit there was not
  checked as public (an earlier copy), prints the delete-and-recreate step first. The computer's name is masked with the
  user's. The scanner's journal cache (the decrypted code's hex) defaults to `Tools/DS3-Decompilation/game-bytes/`, outside
  every repository and the play folder (moved there on 2026-12-14, the security review).
- **A writing rule from now on** (D-0367, Thomas's « 2. Oui »; WORKFLOW « Method rules », THREAD-RULES): a doc says in words what
  the game's code does and links its file, no pasted decompiled code past a few lines; read here as covering the game's shader
  programmes too (their disassembly is « code décompilé » in the question's sense). Old pasted excerpts are rewritten only when a
  public tree is prepared.
- **The entry pages for the next maintainer**: the root `README.md` and `START-HERE.md` (I-0153: what the project is, its frame,
  what to install, build, play, the kit, the documents' order, what the public copy lacks); `kit/README.md` for the kit itself.

## 7. Risks for workstream 18's review

Each is a question for that review, with the observation behind it; none is answered here.

1. **Reverse engineering and the game's terms.** The project decompiles the executable to make our renderer interoperate with it.
   Whether that is allowed, and what of its results may be shown, depends on the law where the publisher and Thomas are (the EU's
   software directive 2009/24/EC has an interoperability exception, article 6; not read here) and on the game's licence terms.
   The review reads the texts, a lawyer if Thomas wants one.
2. **Decompiling decrypted protected code.** 98.3 % of the encrypted bytes were captured from the running process and a few
   functions read through them (D-0272, I-0133); the process readers (`Read-LoadedCode.ps1` and the others) and anything derived
   from those reads in `native/` or the docs are their own question, with the security audit's H1.
3. **The game's instruction bytes in the module** (252 sites and about twenty files) and the in-memory rewrites of game code.
4. **Addresses, offsets and our names on them** (the module's RVAs, `names.tsv`, `cited.txt` and its map of the protection).
   Common in mods (INFERRED, not a legal answer). The kit ships with its symbols in the light copy, as this thread reads
   Thomas's « avec le kit dedans » (2026-12-13): the kit cannot run without them. That answer came before D-0366's `*.tsv` rule,
   so keeping them against that rule is this thread's reading, not Thomas's word on D-0366. It is put to him with the delivery,
   and the review may still move them to the kit's output only.
5. **Logic transcribed from decompiled functions** (in `native/` on 2026-12-14, 39 files cite a decompiled file or a `FUN_`
   name, 148 cite an address): a clean-room rewrite or not.
6. **Shaders and formulas transcribed from the game's and from YEBIS's programmes** (Silicon Studio's middleware, a rights holder
   beside FromSoftware): a rewrite from a description or not.
7. **Elden Ring.** Its decompiled material never leaves the private repository; the engine's architecture derived from it
   (D-0195) needs a look; the studies' conclusions go out in our words or not at all; the ER logo already has its public fallback
   (D-0275).
8. **The game's keys and the archives' decryption** (the regulation and save keys in seven scripts; `Unpack-GameCopy.ps1` with
   BinderTool and UXM's dictionary; a save re-encryptor): whether a public tree may carry any of it; a save editor also touches
   risk 11.
9. **The Git history.** It holds `decompiled/` and every earlier state: a public tree needs a fresh history from the export,
   never this repository or a fork of it.
10. **The kit's own safety.** It reads the player's game folder and runs Ghidra on it: paths, parsers and anything it writes go
    through `security-reviewer`; its Ghidra project holds the executable's code and must not be shared.
11. **A modified game online.** The security audit's H1 (nothing keeps a player offline) stays open; a public mod without that
    guard risks the players' accounts (INFERRED). The review needs H1 closed first.
12. **Personal data.** About 1,400 lines name Thomas's Windows user folder; his name and his quoted words are everywhere in the
    decisions. What stays is his decision.
13. **Third-party licences.** zlib, Filament's AgX and the ACES fit tracked with their notices; NVIDIA's SDKs compiled in (NRD,
    SHaRC, Streamline), MinHook, the Agility SDK, BinderTool, UXM and Paramdex need their terms read (D-0274, workstream 18).
14. **The version.** A user whose Steam copy differs from the pinned hash cannot use the kit; if a new patch comes, the kit and
    the module stop together (by design) until a remap is done.

## 8. Next steps

1. Done 2026-12-13: Thomas's four answers (section 1).
2. Kit v0 (written): `New-KitSymbols.ps1` run, then the kit on a fresh project of the executable (PC slot through the
   coordinator; Ghidra's first analysis takes hours), output outside any tree; two runs compared, a sample read against today's
   `decompiled/`; step review and `security-reviewer` on the kit before its first run (2026-12-13: no High; the Medium and Low
   findings answered in the scripts, left open: the Ghidra release's own hash, not known here, the official page named instead;
   the content of compressed files, two images of our own, not scanned); twenty rounds by 2026-12-13, the last with no Medium, each answered; the
   disassembly pattern measured on `decompiled/`'s `.asm.txt`, `.asm-bytes.txt`, `.xrefs.txt`, `.listing.txt`,
   `.static-disasm.txt` and `-dumpbin.txt` files: of their 400,840 rows (non-blank lines, less the comment lines opening
   with `#`, `;` or `/*` and six rows Ghidra could not decode, « ?? »), it misses 19: 15 header and footer lines (Capstone's
   nine, dumpbin's six), two notes of a hand-made excerpt, and two of dumpbin's continuation rows, bytes alone on a line, a form no pattern can tell from a number
   (dumpbin's exports are left out by their name); the rows of the first 600 files matching `*.asm.txt` in name
   order whose address is followed by a word in capitals (84,733, two of them « C3  RET » rows with a byte column), rewritten
   in small letters with Ghidra's operands kept and its dotted prefixes put first as the tools print them (« STOSB.REP » as
   « rep stosb »), as « 0x<address>:\t<mnemonic>\t<operands> » and as objdump's no-bytes Intel row: none missed;
   the eighteenth review's real printed output (the 77,918 byte columns of `decompiled/`'s exports disassembled by dumpbin and
   llvm-objdump, then written as Capstone and GNU objdump print; every non-blank line a row, continuation rows included): for
   Capstone's and GNU objdump's forms, 35 to 38 rows missed in 77,665 to 80,265 each, all but « enter », « out » and an absolute « movabs » prefixes llvm printed alone on
   their line; for dumpbin's with bytes, 15,255 of 91,816 missed in the first object, its 13,900 byte-only
   continuation rows, 1,351 calls and jumps to seventeen-digit targets it could not relocate, and the same « enter » and
   « out »; in the first object's instruction rows less those 1,389 jumps and calls, continuation rows left out, 4 of 76,527
   with bytes and 4 without, the same « enter » and « out » (« wait » and « xlat » taken since); for llvm-objdump's own form
   (the twentieth review's, its addresses rebased and its columns kept), 15 to 18 missed in 77,927 per form, Intel and AT&T,
   with bytes and without, only a lone « lock », « enter », « out » and an absolute « movabs »; and the forms it found missed (dumpbin's « mmword ptr », its no-bytes string instructions and
   « 29h » operands, AT&T's « b » suffix, « lret », negative pushes, x87 « xword », « tbyte », « fword ») taken since, as
   self-tests; left, as Low: rare forms (« enter 0x10, 0 », « out 0x58, eax », AT&T « movabs
   0x140123456,%eax » without bytes), objdump's one-pair continuation row once its trailing space is trimmed, and a
   few prose shapes taken after an address and a colon (a list of four registers,
   « $5, 0x10 », « wait » after a tab or after dumpbin's address, letter-only pairs, a tab and a jump to a number), the
   safer error; on every tracked
   text line outside `decompiled/`, against 5eb06a0b6's pattern, its only new matches are three real rows of exports the
   export leaves out anyway. What the
   export's patterns cannot promise: they recognise forms (Steam ids written apart from other digits, without the Steam2 form;
   byte runs and key literals as the repository writes them; Ghidra's names and listing lines), never every form, so a public tree
   is read whole by `security-reviewer` before the push; every commit on the target is checked as public whatever its visibility;
   OneDrive is the only synchronised folder `-Out` refuses by name, the others when a folder above `-Out` is a placeholder
   (a reparse point); a SUBST drive is refused, not a drive letter defined to a raw device or a disk image whose file lies in
   a synchronised folder; a force-push leaves an earlier public commit readable on GitHub by its id, so a light copy that ever
   held what must not be public is deleted and recreated before it is refreshed, which clears that repository only, not its forks or the clones already
   made (the security reviews of 2026-12-13). Its account in a RESULT, naming the kit version each run used (kit-run-1, started 2026-12-14 01:49, ran the kit of 2026-12-14 before cab3a8dbc); a mismatch reported as it is.
3. The light copy in one delivery (Thomas, « Tout ça en une fois »; D-0366's handoff): `Export-LightCopy.ps1 -Public -Target`
   on `main` once this branch is merged, then `Find-GameBytes.py --all` on the snapshot repository, its report and the staged
   folder read by `security-reviewer` in sweep mode, then Thomas's commands: delete the GitHub repository, recreate it empty and
   private, push.
4. Later: `names.tsv`'s roles reread into our own sentences (Sonnet, checked by a second reader as D-0269's first pass); the data
   step; `types.h`.
5. **The cold-start test** (Thomas: « On fera un test si une IA extérieure au projet arrive à s'en sortir »; « On testera le kit
   plus tard, via github justement »). Planned, not run; the timing (after the light copy, before workstream 18's review) is this
   thread's proposal.
   - **Who** (the coordinator's proposal, Thomas's « D'accord »): the main test, a fresh Claude session with no context of the
     project; the counter-check, ChatGPT's free tier, by Thomas's hand, on the docs alone (are they understandable, do they say
     where to start; no kit run, no code).
   - **Isolation** (proposal): a separate Windows user account (or a virtual machine) holding only a clone of the light copy from
     GitHub, the Steam game read only, Ghidra and a JDK; none of the private repository, the evidence store, `Tools/DS3-Decompilation`
     or GhidraMCP; Claude's account memory off for that session; the kit's output in that user's own local application data
     (outside the clone, inside its writable area); network open to the model's service and to GitHub for the clone only. What
     the Claude session reads (the docs, the kit's output) goes to Anthropic's service, as the project's sessions do today; what
     ChatGPT reads goes to OpenAI: only the light copy's content, after `security-reviewer` has read it, and Thomas sends it
     himself.
   - **Its tasks**, each with a key written beforehand by this thread and kept out of its reach: (a) run the kit and say whether
     its reconstruction matches ours; (b) answer ten landmark questions that need the docs and the kit's output together (where
     the module draws the sun, which game function feeds the exposure, why a cutscene keeps its fills, where the encrypted
     functions are and why they are absent); (c) find, from the docs alone, the reason of three past decisions; (d) propose,
     without building, a small change in a named system, judged by a reviewer against what the project would do. A build or a
     live run only in a later round, through the coordinator's slot and the live-game rule.
   - **Judged by.** The answers scored against the keys by a fresh reviewer (Opus), each wrong or stuck answer traced to its cause
     (a missing doc, a dead link, an encrypted function, a kit failure) and fixed in the material, then a second round. The
     account in a RESULT with the scores as they are (D-0268: no key edited after the run).
   - **Changed by Thomas, 2026-12-15** (« l'IA extérieure sera ChatGPT gratuit »; « concrètement j'ai juste à lui donner le
     dépôt public, rien d'autre »): the test is ChatGPT's free tier given only the public repository's link, no briefing; the
     repository must be public first. It runs nothing: Thomas runs the kit on his word and pastes what it asks. The Claude
     session, the separate Windows account and task (d)'s reviewer above give way. Written (I-0153, 2026-12-18): 13 questions (b and c
     rewritten for the public copy, which has no `investigations/` or `timing/`) and their keys, outside the repository and the
     public copy (`Tools/DS3-Decompilation/cold-start-test/`); the README and `START-HERE.md` written for that reader.
   - **The kit's second run** (Thomas's « vas y », 2026-12-15 05:33 to 13:11 Paris, 7 h 40 against run 1's 13 h 30; output
     `Tools/DS3-Decompilation/kit-run-2`): named 2,274 of 2,274; 14,196 of 14,214 files identical to run 1, every `.c` and
     `.asm.txt` among them; 18 `*.xrefs.txt` differ (Ghidra's analysis order, INFERRED),
     so the kit ends with exit 3. Read row by row (I-0153): 17 of the 18 hold the same rows in another order, one lacks 2 of
     its 2,957 rows. Done (I-0153): the check compares the lists by their sorted rows, repeats kept (`kit/tools/KitCheck.ps1`, the reference
     `kit/check/XREFS-SETS.out.txt` from run 1 by `New-KitReference.ps1`), a reordered list no difference, a list lacking a few rows (at most 2, or 1 %) and holding none other (each row's fingerprint shipped) a warning while at most 1 % of the lists do, other rows a difference;
     on run 2's folder it ends with exit 0; `kit/README.md` says so; `kit/check/SHA256SUMS.out.txt` keeps run 1.
6. Workstream 18's review decides the grey rows of section 4 before anything goes public, and Thomas decides where, when and in
   what form (D-0274).

## 9. Reviews at the merge

On `main...c29ac939c` (main `73b6d79fa` merged in at `ae828b58a`), 2026-12-14.

- **security-reviewer** (diff mode): no High. Medium M-A: an export to a private target committed without the public checks,
  and the repository could be made public later. Fixed: `-Target` always applies `-Public`. Medium M-B: the printed push aimed
  at a repository whose history had held the keys. Fixed: the target's history is read, and a commit not checked as public
  prints the delete-and-recreate step first. Lows fixed: `core.fsmonitor` refused and the index read quietly; the journal
  cache moved out of the play folder, which also holds the crash dumps that get shared; the computer's name masked. Low left:
  Ghidra and the JDK are pinned by version text, since the release's own hash is not known here (as in section 8). The earlier
  report's open points are unchanged; the diff touches no `native/`, `tools/` or `scripts/` file.
- **final-reviewer** (xhigh): two High, nine Medium, nine Low.
  - H1: c29ac939c forced `-Public` after the images had been chosen. Fixed: forced before that step. The visibility query is
    removed, since it no longer decides anything.
  - H2: `model_palette_indices.cpp` was still left out, though D-0366 had made it clean, so the copy would not build. Fixed:
    the file is kept and the scanner guards it.
  - Fixed among the Mediums:
    - The writing rule now cites D-0366's limit (addresses and `param_N` only) in THREAD-RULES, WORKFLOW and IN-FORCE.
    - D-0367's IN-FORCE line says every commit to the light copy is checked as public, and that the kit's `*.tsv` is kept
      against D-0366's rule.
    - Section 3 is marked as the state before D-0366.
    - kit/README's maintainers' paragraph is rewritten.
    - Section 2's per-page address line is called a proposal.
    - The recreate step says private.
    - The journal cache's write is named, and the cache is refused inside a Git work tree.
  - M9, the kit's own files never searched by D-0366's gate: `Find-GameBytes.py --rev HEAD` runs in the merge slot, before the
    merge. The export would stop on any finding in any case.
  - Lows fixed:
    - The dead visibility branches are removed.
    - The history warning names the case where the repository was already recreated, and `log.showSignature` is off.
    - The kit marks the project analysed as soon as Ghidra exits 0, so a script's error no longer forbids `-Reuse`.
    - An earlier run's exports are removed before a run.
    - The stale counts are updated.
  - Lows left:
    - The scanner and the allow-list come from the working tree. They are recorded by hash, and the export runs from main's
      checkout.
    - KitApplyNames creates functions on named entries that are encrypted on disk: 17 by the reviewer's count over I-0133's
      map, 11 by `cited.txt`'s encrypted rows. This is left until kit-run-1 ends: changing the script now would change the run
      being compared.
    - 54 name sources point a few lines off (the reviewer's count, not rechecked).
    - `$localToken` counts `param_N`, which is stricter than D-0366.
    - The evidence store is read twice.
- **integrity-reviewer** (on `main...cab3a8dbc`): no High.
  - M1: the measurements lived only in a scratch folder. Fixed: the pasted rule's scripts and outputs are now in
    `evidence/_studies/open-source-handoff/measurements/pasted-rule/`. The disassembly pattern's scripts went to
    `.../disassembly-pattern/`, but they are partial and cannot be rerun, because a helper is lost. Their figures in section 8
    are the reviews' measurements, with no complete evidence kept. The pattern has not changed since 9cfdb36ef.
  - M2: the kit's `*.tsv` against D-0366 is this thread's reading of Thomas's words. Risk 4 now says so, IN-FORCE's line says
    so, and it is put to Thomas with the delivery.
  - M3: the rule lines claimed the gate fails statements. Fixed: the gate fails locals, helpers and casts; statements are the
    writer's and the reviewer's to catch.
  - L1: `decal_constants.cpp` is now said to be renamed, not rewritten.
  - L2: the counts are now attributed to who made them.
  - L4: the dry-run comment now names the journal cache.
  - L5: kit-run-1 ran the kit from before cab3a8dbc, and its account names that version.
  - L3: the history check trusted the « Public checks: yes » text. Fixed by the step review's round below (a versioned marker).
  - The counts it reproduced: the dry-run counts, the 2,274 names, the 4,801 cited functions, and the failures at 98593a226.
- **step-reviewer** on the fixes (`ae828b58a..587e436f6 -- kit/`): no High.
  - M1: the history check failed open. Fixed: a git error or a shallow clone (worktrees included, `--is-shallow-repository`)
    now stops the export. Before the count, the output says to fetch and stage again if another clone pushed, and that a commit
    a force-push replaced is in no clone (Thomas's record decides). The unchecked ids are listed. Replace refs are ignored.
  - M2: any « Public checks: yes » counted as checked. Fixed: the marker is now versioned, `export-v3` plus the scanner's hash.
    Only this scanner's mark is trusted, compared case-sensitively, so a scanner update prints the recreate step again.
  - M3: the analysed mark was written even when the import had failed. Fixed: the import and analysis errors are checked
    first, and the mark is written only on Ghidra's « REPORT: Analysis succeeded » line. That line is to be confirmed on
    kit-run-1's log; without it, `-Reuse` stays refused.
  - M4 was not observed: the old cache had already been moved.
  - L7 fixed: the stale exports are removed only when their names match exactly (case-sensitive).
  - Lows left:
    - Some git reads of the stage and the target run without `@quiet`. None of them reads the index, runs a hook or applies
      attributes.
    - The refusal message still names only the filter drivers when `core.fsmonitor` is what triggers it.
    - The computer's name is the NetBIOS one.
    - The cache check does not resolve links.
    - A commit that fails the checks made after it is committed keeps its marker on the local snapshot branch. No push
      command is printed for it.
- **step-reviewer**, two more rounds on the history check and the analysed mark (`587e436f6..54cb1649b`): no High.
  - Fixed:
    - The marker now holds the allow-list's hash too, and it is matched as a whole line.
    - A target holding `info/grafts` is refused.
    - The history is read NUL-separated, so a message containing the separator cannot break it.
    - Every unchecked id is listed.
    - The success line is looked for in both of Ghidra's streams. Its wording is taken from Ghidra 12.1.3's log in
      `timing/evidence/I-0007`. When the line is missing, a warning says `-Reuse` will be refused.
  - The last round (`54cb1649b..e80d04788`), Medium M1: a record the check could not parse was dropped. Fixed: the record count
    is compared with `rev-list --all --count`, and an id of 40 or 64 hex digits is required, or the export stops. Tested on a
    3-commit scratch repository and on the light copy's clone (1 unchecked, the old « Copie de main »). The advice now says
    « not checked by this export's version, scanner and allow-list ». The allow-list is hashed once. The warning names both of
    Ghidra's files.
  - Left:
    - A commit amended or cherry-picked with the export's message keeps the marker. No message-based mark can prove that its
      tree was checked.
    - A lone CR in a hand-made message can make the marker read as a line of its own.
    - The hashes are taken after the scan, so a file edited during the scan goes unseen.
    - That a fresh import prints the success line is still to be confirmed on kit-run-1's log; I-0007's log shows it for a
      `-process` run.
