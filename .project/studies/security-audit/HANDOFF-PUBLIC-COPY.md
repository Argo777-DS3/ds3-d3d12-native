# The public copy: handoff to the open-source kit's thread (D-0366, 2026-12-14)

The cleanup thread (`claude/p-public-clean`) hands the export, the independent scan of the snapshot and Thomas's push commands
to the thread of the open-source handover (`claude/s-oss-handoff`), on Thomas's « Pas moyen de fusionner le kit et le nettoyage ?
Pour économiser » (2026-12-14 05:09 Paris, project chat). The rule is D-0366 (decisions/LOG.md); its account is the security
report's D-0366 section.

## What is on main

- No literal of the game's code in the module, its build or its tools: checks by SHA-256 of the bytes read (`CodeIs`,
  `ffx_display_sites.h`, the build's « W4 FW-2b », `model_palette_indices.cpp`'s two shader streams).
- No key in the tree: `tools/GameKeys.ps1` (PowerShell) and `tools/ds3_keys.py` (Python) find the regulation key in the player's
  executable by its SHA-256 and read the save key from `$env:DS3_SAVE_KEY_FILE`, else `<user folder>/Tools/DS3-Decompilation/keys/ds3-save.key`.
- The decompiler's text rewritten in our words; `FUN_`/`DAT_` addresses and `param_N` kept.
- Private, out of every public export: `decompiled/`, `timing/evidence/`, `*.tsv`, images (the title mockup carries the game's logo).

## The gate: `scripts/Find-GameBytes.py`

```
python -I scripts/Find-GameBytes.py --repo <tree> --exe "<Steam>/DARK SOULS III/Game/DarkSoulsIII.exe" ^
  --evidence C:/Users/User/Desktop/DS3_evidences --journal-cache C:/Users/User/Tools/DS3-Decompilation/game-bytes/find-gamebytes-journals.json ^
  [--rev <rev> | --all] [--skip <glob>]... [--out <report.tsv outside the tree>]
```

- Exit 0 clean, 1 a finding, 2 a refusal (« refused: … » on stderr: the executable, a key, the store, git, numpy missing without
  `--no-pieces`, no capture without `--no-captures`, an unreadable or malformed allow file or cache). The summary line keeps
  « ; failing N » and says « NOT searched » when the captures or the pieces were not searched.
- Failing kinds: KEY, DECOMPILER, CAPTURED, CAPTURED-piece, EXE-piece (6 bytes shared), EXE (a whole run of `--fail-from` bytes,
  default 6), BINARY (a binary blob not allowed by its Git id).
- `scripts/game-bytes-allowed.txt`: one line per harmless run: its SHA-256 (of a DECOMPILER line, stripped; `FILE:<SHA-256>` for a
  whole public file such as zlib's, checked against `native/third_party/zlib/SOURCE.json`), the file, the reason; a line without
  a reason is refused. A new row is read before it is allowed; the game's instructions are never allowed.
- The journal cache (outside the repository and the play folder, moved to `Tools/DS3-Decompilation/game-bytes/` on 2026-12-14
  by the open-source thread's security review; it holds the decrypted code's hex) makes a rescan read only the journals added or
  changed: the first scan reads the 74 GB of journals (15 minutes), later ones take minutes. Refused inside the repository.

## Verified on the branch's head (before the merge)

- Scan of every tracked file but the private ones (`decompiled/`, `timing/evidence/`, `.claude/`, `*.tsv`, images), with the
  whole store: failing 0 (`evidence/security-audit/d0366-scan/`; the security report's D-0366 section gives the counts).
- Build and unit tests: 188 PASS; the validated and fixed marks unchanged (`Test-Project -MergeGate`).
- Reviews: step reviews of every code change, three security reviews, the final review and the integrity review, each finding
  answered (the report).

## Left to the kit's thread

1. The `-Public` export from `main`, its own scan of the staged snapshot (it stops on exit 2 or « NOT searched »), and an
   independent run of `Find-GameBytes.py --all` on the snapshot repository.
2. Thomas's commands: delete the GitHub repository `Argo777-DS3/ds3-d3d12-native` (made private 2026-12-14 ~01:04), recreate it
   empty and private, push the orphan snapshot; a force-push would leave the old commits readable by their ids. GitHub's caches
   of the old public views can be cleared through GitHub support.
