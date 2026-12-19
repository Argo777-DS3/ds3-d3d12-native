# The reconstruction kit

For whoever takes this project up next, a person or an AI. The light copy of this repository carries no decompiled code of
Dark Souls III and no file of the game. What the documents rely on (the decompiled functions they link as `decompiled/DS3-1152-F-<RVA>.c`,
and the project's names for the game's functions) is rebuilt on your own PC, from your own copy of the game, by this kit. Its
design and its limits: [.project/studies/open-source-handoff/DESIGN.md](../.project/studies/open-source-handoff/DESIGN.md)
(decision D-0367). Status: v0, run twice on the maintainers' PC; `symbols/` generated; `check/` comes from the maintainers' first run.

## What you need

- Dark Souls III on Steam, **exactly** `DarkSoulsIII.exe` 1.15.2.0, Steam build 10167187, SHA-256
  `EF5E07C55222F14FFDDECF2C724A0C2A95CEF0D4DA0E075B0DE0BB108B69498C` ([TARGET.json](TARGET.json)). Every address in this
  repository is valid for that file only; the kit refuses any other.
- Ghidra 12.1.4 (from its official releases, github.com/NationalSecurityAgency/ghidra/releases), a JDK 21, PowerShell 7.
- Several hours of CPU for Ghidra's first analysis of the executable, and a few GB of disk.
- Play the modded game with Steam in its offline mode (nothing in the module stops online play: staying offline is your own responsibility; no anti-cheat or protection is ever bypassed; the kit itself never runs the game).

## The one command

```powershell
pwsh -NoProfile -File kit/Build-Reconstruction.ps1 -Ghidra <Ghidra 12.1.4 folder> -Java <JDK 21 folder>
```

It finds the game through Steam's own records (or takes `-Game <path to DarkSoulsIII.exe>`) and checks its size and SHA-256;
copies it into `%LOCALAPPDATA%\DS3-Rekindled-Kit` (or `-Out`, a new folder of your own) and checks the copy again; imports the
copy into a new Ghidra project there and lets Ghidra analyse it (hidden; `-Visible` shows the console); applies the project's
names and head comments (`symbols/ds3-1.15.2.names.tsv`: address, name, role, the document that states the role); and exports
every function the project cites into `<Out>/decompiled/`, under the names the documents link. `-CheckOnly` checks the executable
and stops; `-Reuse` reruns the names and exports on the project already analysed. Its exit codes: « Checking your result » below.

The game folder is only read; the executable is never patched; no running process is read. The kit writes only under `-Out`
(Ghidra keeps its own settings and logs in your user profile), and refuses an `-Out` inside a Git work tree, the game folder or a
network or synchronised folder (OneDrive, or below a placeholder), on a SUBST drive, a folder that holds other files or a link, or a path (of `-Out`, the kit, Ghidra or
the JDK) with characters other than ASCII letters, digits, space and `_ . : \ / ( ) + -`, which Ghidra's launchers could change. To make the documents' `decompiled/` links resolve, make a junction
`decompiled` at the repository's root pointing to `<Out>/decompiled/`
(`New-Item -ItemType Junction -Path decompiled -Target "$env:LOCALAPPDATA\DS3-Rekindled-Kit\decompiled"`); the repository's
ignore rules name `/decompiled` and `DS3-1152-F-*`, so neither the junction nor a copy can be committed by `git add`.

**Never share `<Out>/ghidra/` or `<Out>/input/`**: the project and the copy hold the whole executable. `<Out>/decompiled/` is
decompiler output of the game: keep it on your PC too. `<Out>/ghidra-console.txt` and its `.err`, any `hs_err_pid*.log`
or `replay_pid*.log` Java leaves in `<Out>` if it crashes, the kit's own printed lines and Ghidra's logs in your profile name your folders, your Windows user name among them: read them before sharing them
for help.

## What it does not rebuild

- **The functions encrypted on disk.** About 7 % of the game's functions (15,602) are stored encrypted by the game's protection
  and decrypted only while it runs. The kit is static and does not read a running game: those functions are marked `encrypted`
  in `symbols/ds3-1.15.2.cited.txt` and are not exported; the documents describe them in words. Functions the protection patches
  in part at run time are marked `changed` and exported as they are on disk.
- One-off analysis exports of the private repository (`.bounds`, `.listing`, `.pseudo.asm.txt`, jump tables, byte dumps,
  `.loaded*`): their links stay dead; the kit makes only `.c`, `.asm.txt` and `.xrefs.txt`.
- Excerpts that the light copy's pages no longer carry: a fenced excerpt of decompiled code, disassembly or shader disassembly,
  or a fence paraphrasing the game's code (code-shaped lines next to its addresses), was replaced by a pointer to the kit, and an
  instruction quoted inline by « [instruction removed …] »; the prose cites functions and data by their `FUN_`/`DAT_` addresses (and `param_N`), never
  Ghidra's locals, helpers or casts (D-0366).

## Checking your result

`<Out>/SHA256SUMS.txt` lists the hashes of what this run exported; when `TARGET.json` names the maintainers' own sums
(`check/SHA256SUMS.out.txt`; a file it names and the kit lacks stops the run before Ghidra, and so does a key that is there but
blank or not a string, or a `reference_xrefs_sets` key without `reference_sums`: only a `TARGET.json` with neither key compares
nothing), the command says whether your view is identical to theirs or lists what differs in
`<Out>/differences.txt`. A hash of a file says nothing of its content. Two PCs may differ (Ghidra's analysis is not proven to give
the same bytes everywhere): read a few differing files before concluding.

The lists of references (`.xrefs.txt`) are also compared by their rows whatever their order (`<Out>/XREFS-SETS.txt`: each list's
rows sorted, a repeated row kept, hashed, with each row's fingerprint; against `check/XREFS-SETS.out.txt`; `tools/KitCheck.ps1`): Ghidra's analysis order (an inference, not tested)
changes their order from one run to the next and can find a reference or not (the maintainers' two runs on one PC: 17 lists in
another order, one lacking 2 of its 2,957 rows, every `.c` and `.asm.txt` identical). A list holding the same rows in another
order, or with other line endings, is no difference; a list lacking a few of the reference's rows (at most 2, or 1 % of them,
the largest) and holding no other is a warning, with both counts, in `differences.txt`, while at most 1 % of the lists do; any
other change of rows is a difference. A row's fingerprint is the first 8 hexadecimal digits of its SHA-256: a row the reference
lacks passes for one of its rows only when the two fingerprints collide (about one chance in 4 billion for each row of the
list). A row is an address and a kind of reference, so its fingerprint can likely be traced back by trying every address and
kind (an inference, not tried; a fingerprint may fit a few rows): the reference publishes, in effect, the address of every
reference to each cited function's entry (up to 4,096 a function, below), with Ghidra's kind for it: calls and jumps from
instructions, DATA (the address taken by an instruction, such as a LEA, or held in a table) and one PARAM. `check/` was written
from the maintainers' first run: its 59,124 rows (the sum of `XREFS-SETS.out.txt`'s second column) split, in that run's files,
which the kit does not ship, into 45,024 calls, 13,976 DATA, 123 jumps and one PARAM. These are addresses, which D-0366 lets
the project publish, and no byte of the game. Three lists stop at exactly 4,096 rows, likely the script API's limit on references (an inference, not
checked in Ghidra's source): which 4,096 are kept is not proven to be the same from run to run, so one of them can differ.

Exit codes: 0 when the run is identical to the maintainers' view, differs from it only by lists of references with the same
rows in another order or lacking a few of the reference's rows and holding no other (warnings), or the kit's TARGET.json names
no reference (nothing compared), and after -CheckOnly; 3 when a file of the reference is missing, a `.c` or `.asm.txt` has other bytes, a
file is there that the reference lacks, or a `.xrefs.txt` has other bytes while the kit carries no rows for it, holds a row the
reference lacks, or lacks more than 2 of its rows and more than 1 % of them, or when more than 1 % of the lists lack rows; any
other non-zero code: the run or its check stopped and nothing was compared.

`<Out>/decompiled/status.tsv` gives each cited function
a result: `ok`, `ok, patched at run time`, `baddata` (bytes Ghidra could not decode), `failed`, `no function` (nothing exported
under that name), `not exported` (encrypted) or `no function (inside <address>)` (the address lies inside another function);
`, created inside <entry>`, `, split by <address>` or `, body changed by a creation` is added where the kit created a function inside another one or changed a function's body by a creation (those rows
are left out of `SHA256SUMS.txt`, their bodies depending on the creation). The marks live in the Ghidra project, so `-Reuse`
keeps them; it refuses a folder with no project, one whose marker is not this kit's format, one whose first analysis did not
finish (Ghidra's success line missing), and one whose project is open elsewhere (its lock is there).

## Where to start reading

[START-HERE.md](../START-HERE.md), then [CLAUDE.md](../CLAUDE.md) and the start kit it names: [PRINCIPLES](../.project/PRINCIPLES.md),
[THREAD-RULES](../.project/THREAD-RULES.md), [STATE](../.project/STATE.md), [ROADMAP](../.project/ROADMAP.md),
[IN-FORCE](../decisions/IN-FORCE.md). The native renderer is under [native/](../native/README.md).

## For the maintainers

- `tools/New-KitSymbols.ps1` writes `symbols/` from the private repository (`-Check` compares instead, exit 2 when they differ); run it after a pass of
  names (D-0269). It keeps the roles already in the kit's names file for unchanged rows.
- `tools/New-KitReference.ps1 -Run <a finished kit output folder>` writes `check/` (the run's sums, and its lists of references
  as sets) after hashing every listed file again; `-Check` compares instead, exit 2 when they differ. `check/` holds the first run's (2026-12-14).
- `tools/Export-LightCopy.ps1` stages the light copy's content from a commit and, with `-Target`, commits it on a new
  orphan branch of the light copy's repository; the push is Thomas's own. It takes out the decompiled material, `.claude/`, the
  files carrying a key of the game and the file types not on its allowlist, and masks the user name and the Steam ids (those of
  the PC's save folders, `-NoSteamId` where there is none, and any individual Steam id written apart from other digits); it keeps
  only a PNG's image chunks. With `-Target` it always applies `-Public` (a GitHub repository can be made public later): the
  images left out (but the precompile page's picture, Thomas's own, kept at its pinned blob while his word on D-0366's exception is pending; I-0151), `investigations/`, `timing/` and this PC's own studies left out (the investigations' notes stay private; the symbols carry their
  landmarks), a page or source dense with the decompiler's own names or holding pasted decompiled code fails, an instruction
  still found or a suspect line not on `scripts/export-suspects-allowed.txt` (read once by hand) fails, and before
  the commit `scripts/Find-GameBytes.py` (D-0366) searches the staged tree for the game's keys, its code bytes (in the
  executable and in the captured decrypted code) and the decompiler's text, a finding or a refusal stopping it. Byte literals
  that are not the game's are kept and listed.
