#Requires -Version 7
# The handover kit's one command (D-0367, .project/studies/open-source-handoff/DESIGN.md): rebuilds, on this PC and from the
# user's own copy of Dark Souls III, the decompiled view and the names the project's documents rely on, without any of it ever
# being distributed. Offline. The game folder is only read: the executable is copied under -Out, the copy hashed again and
# imported by Ghidra; the executable and its protection are never patched; no running process is read; no anti-cheat is ever
# touched. The kit writes under -Out only (Ghidra itself keeps its own settings and logs in the user profile), and -Out must not
# lie inside a Git work tree, the game folder, a network drive or a OneDrive folder (other synchronisation tools are the user's to
# keep away from it), so that no decompiler output can be committed or leave the PC
# by mistake. The functions encrypted on disk (D-0272) are not rebuilt (the documents describe them in words).
# Exit codes: 0 when the run is identical to the maintainers' view, differs from it only by lists of references with the same
# rows in another order or lacking a few of the reference's rows and holding no other (warnings), or the kit's TARGET.json names
# no reference (nothing compared), and after -CheckOnly; 3 when a file of the reference is missing, a `.c` or `.asm.txt` has other bytes, a
# file is there that the reference lacks, or a `.xrefs.txt` has other bytes while the kit carries no rows for it, holds a row the
# reference lacks, or lacks more than 2 of its rows and more than 1 % of them, or when more than 1 % of the lists lack rows; any
# other non-zero code: the run or its check stopped and nothing was compared.
[CmdletBinding()]
param(
    [string]$Game = '',                          # DarkSoulsIII.exe; default: found through Steam's own records
    [string]$Ghidra = $env:GHIDRA_INSTALL_DIR,   # the Ghidra install folder (TARGET.json's version)
    [string]$Java = $env:JAVA_HOME,              # a JDK 21 folder
    [string]$Out = (Join-Path ([Environment]::GetFolderPath('LocalApplicationData')) 'DS3-Rekindled-Kit'),
    [switch]$CheckOnly,                          # the executable's identity only
    [switch]$Reuse,                              # the project already analysed under -Out: names and exports again, no import
    [switch]$Visible                             # show Ghidra's console window (hidden by default)
)
$ErrorActionPreference = 'Stop'
$kit = $PSScriptRoot
$target = Get-Content -LiteralPath (Join-Path $kit 'TARGET.json') -Raw | ConvertFrom-Json
$want = $target.executable

function Test-Executable([string]$path) {   # size, then SHA-256; throws naming the version the kit needs
    $item = Get-Item -LiteralPath $path
    if ($item.Length -ne $want.bytes) {
        throw "Wrong executable: $($item.Length) bytes; the kit needs $($want.file) $($want.file_version) ($($want.bytes) bytes, Steam build $($target.steam_build_id))."
    }
    $h = (Get-FileHash -LiteralPath $item.FullName -Algorithm SHA256).Hash
    if ($h -ne $want.sha256) { throw "Wrong executable: SHA-256 $h; the kit needs $($want.file) $($want.file_version), SHA-256 $($want.sha256)." }
}

# 1. The executable: found, then identified by size and SHA-256 before anything reads it further.
if (-not $Game) {
    $finder = Join-Path (Split-Path -Parent $kit) 'tools/Find-DS3Game.ps1'
    if (Test-Path -LiteralPath $finder) { $Game = & $finder }
    if (-not $Game) { throw 'Dark Souls III was not found through Steam; pass -Game <path to DarkSoulsIII.exe>.' }
}
$exe = Get-Item -LiteralPath $Game
if ($exe.PSIsContainer -or $exe.Name -ne $want.file) { throw "Not $($want.file): $Game" }
Test-Executable $exe.FullName
Write-Output "Executable: $($exe.FullName), $($want.file_version), SHA-256 matches."
if ($CheckOnly) { return }

# 2. The output folder: local, outside the game folder and outside any Git work tree; no link on its path; a folder of the kit's
#    own (empty, or marked by an earlier run), so that no other file of the user's is overwritten.
$outFull = [IO.Path]::GetFullPath($ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Out))   # full, ~ expanded, normalised
if ($outFull.StartsWith('\\')) { throw "-Out is a network path: $outFull (the decompiled view must stay on this PC)." }
if ([IO.DriveInfo]::new([IO.Path]::GetPathRoot($outFull)).DriveType -eq 'Network') { throw "-Out is on a network drive: $outFull" }
# A SUBST drive hides the folder it stands for from the tests below: refused.
$drive = [IO.Path]::GetPathRoot($outFull).TrimEnd('\')
if (@(& "$env:SystemRoot\System32\subst.exe") -match ('^' + [regex]::Escape($drive) + '\\: =>')) { throw "-Out is on a SUBST drive ($drive): give the folder it stands for." }
foreach ($synced in $env:OneDrive, $env:OneDriveConsumer, $env:OneDriveCommercial) {
    if ($synced -and ($outFull + '\').StartsWith($synced.TrimEnd('\') + '\', [StringComparison]::OrdinalIgnoreCase)) { throw "-Out lies in a synchronised folder ($synced): the decompiled view must stay on this PC." }
}
# The game folder: DARK SOULS III above Game\, else the executable's own folder.
$gameDir = if ($exe.Directory.Name -eq 'Game' -and $exe.Directory.Parent) { $exe.Directory.Parent.FullName } else { $exe.Directory.FullName }
if (($outFull + '\').StartsWith($gameDir.TrimEnd('\') + '\', [StringComparison]::OrdinalIgnoreCase)) { throw "-Out lies inside the game folder: $outFull" }
$probe = $outFull
while ($probe) {
    if (Test-Path -LiteralPath (Join-Path $probe '.git')) { throw "-Out lies inside a Git work tree ($probe): decompiler output must never be committed." }
    if ((Test-Path -LiteralPath $probe) -and ($(Get-Item -LiteralPath $probe -Force) | Where-Object { $_.LinkType -or ($_.Attributes -band [IO.FileAttributes]::ReparsePoint) })) { throw "-Out's path holds a link or a reparse point (a synchronised placeholder): $probe" }
    $probe = Split-Path -Parent $probe
}
# Ghidra's batch launchers expand % and, with delayed expansion, ! and ^ in their arguments: a path holding one would reach Ghidra
# changed, outside the folder checked above. The paths passed are -Out's and the kit's own.
# Plain ASCII only (letters, digits, space and _ . : \ / ( ) + -): no ; that Ghidra's -scriptPath would split, no character the
# Java launcher's code page could map to a quote.
$plainPath = '^[A-Za-z0-9 _.:\\/()+-]+$'
foreach ($pp in $outFull, $kit) { if ($pp -notmatch $plainPath) { throw ('A path with characters other than letters, digits, space and _ . : \ / ( ) + - cannot be passed to Ghidra''s launcher: ' + $pp + ' (choose another folder).') } }
$marker = Join-Path $outFull '.ds3-rekindled-kit'
$format = 'format=3'   # the project's marks (bookmarks DS3.Kit.*, after analyzeChanges) as this version writes them: raise it
                       # whenever the scripts' marking or analysis changes; -Reuse needs the same, and a finished first run
if ((Test-Path -LiteralPath $outFull) -and -not (Test-Path -LiteralPath $marker) -and (Get-ChildItem -LiteralPath $outFull -Force | Select-Object -First 1)) {
    throw "-Out is a folder that is not empty and not the kit's: $outFull (name a new folder)."
}

# 3. The kit's own files, Ghidra and Java: present, and the pinned versions, so that the comparison of hashes means something.
$kitCheck = Join-Path $kit 'tools/KitCheck.ps1'   # the check's functions, loaded before hours of analysis: a missing or unparsable file stops here
if (-not (Test-Path -LiteralPath $kitCheck)) { throw "The kit is incomplete: $kitCheck is missing." }
. $kitCheck
foreach ($fn in 'Get-KitXrefsSet', 'Format-KitXrefsSetLine', 'Read-KitSums', 'Read-KitXrefsSets', 'Test-KitPrintsWithin', 'Compare-KitRun', 'Format-KitDifferences') {
    if (-not (Get-Command -Name $fn -CommandType Function -ErrorAction SilentlyContinue)) { throw "The kit is incomplete: $kitCheck lacks $fn." }
}
# The maintainers' reference, read now too: an empty or malformed one, one that TARGET.json names and the kit lacks, or two that
# do not name the same lists of references, stops here. No reference_sums key in TARGET.json: nothing will be compared; a key
# that is there but blank stops.
$referencePath = {
    param([string]$key)
    $p = $target.PSObject.Properties[$key]
    if (-not $p) { return '' }
    if ($p.Value -isnot [string] -or -not $p.Value.Trim()) { throw "TARGET.json's $key is blank or not a string." }
    Join-Path $kit $p.Value
}
$reference = & $referencePath 'reference_sums'
$referenceSets = & $referencePath 'reference_xrefs_sets'
$ours = $null; $oursSets = $null
if ($reference) {
    if (-not (Test-Path -LiteralPath $reference -PathType Leaf)) { throw "The kit is incomplete: $reference is missing." }
    $ours = Read-KitSums $reference
    if (-not $ours.Count) { throw "The kit's reference sums hold no row: $reference" }
    $files = @{}   # each exported function's three files, under the export's names (New-KitReference.ps1 writes no other)
    foreach ($n in $ours.Keys) {
        if ($n -cnotmatch '^(DS3-1152-F-[0-9A-F]{8})\.(c|asm\.txt|xrefs\.txt)$') { throw "Not a kit export's name in ${reference}: $n" }
        $files[$Matches[1]] = 1 + [int]$files[$Matches[1]]
    }
    foreach ($id in $files.Keys) { if ($files[$id] -ne 3) { throw "The kit's reference sums lack one of ${id}'s three files: $reference" } }
    if ($referenceSets) {
        if (-not (Test-Path -LiteralPath $referenceSets -PathType Leaf)) { throw "The kit is incomplete: $referenceSets is missing." }
        $oursSets = Read-KitXrefsSets $referenceSets
        if (-not $oursSets.Count) { throw "The kit's reference of the lists of references holds no row: $referenceSets" }
        $listed = @($ours.Keys | Where-Object { $_.EndsWith('.xrefs.txt') })
        if ($listed.Count -ne $oursSets.Count -or @($listed | Where-Object { -not $oursSets.ContainsKey($_) }).Count) { throw "The kit's two references do not name the same lists of references: $reference, $referenceSets" }
    } else { Write-Warning 'TARGET.json names no reference of the lists of references by their rows: a list in another order will count as a difference.' }
} elseif ($referenceSets) { throw 'TARGET.json names a reference of the lists of references but no reference sums.' }
$names = Join-Path $kit $target.names
$cited = Join-Path $kit $target.cited
foreach ($f in $names, $cited) { if (-not (Test-Path -LiteralPath $f)) { throw "The kit is incomplete: $f is missing." } }
# The symbol files read as the Ghidra scripts will read them, before hours of analysis.
function Read-StrictLines([string]$f) {   # UTF-8 without a BOM, decoded strictly, split as Java's readAllLines splits
    $b = [IO.File]::ReadAllBytes($f)
    if ($b.Length -ge 2 -and (($b[0] -eq 0xEF -and $b[1] -eq 0xBB) -or ($b[0] -eq 0xFF -and $b[1] -eq 0xFE) -or ($b[0] -eq 0xFE -and $b[1] -eq 0xFF))) { throw "A byte-order mark at the start of $f" }
    try { $t = [Text.UTF8Encoding]::new($false, $true).GetString($b) } catch { throw "Not valid UTF-8: $f" }
    if ($t -eq '') { return @() }
    $l = [regex]::Split($t, '\r\n|\r|\n')
    if ($l.Count -and $l[-1] -eq '') { $l = $l[0..($l.Count - 2)] }
    return $l
}
$nameRows = @(Read-StrictLines $names)
if ($nameRows[0] -cne "address`tname`trole`tsource") { throw "Not a names file: $names" }
$seen = @{}
foreach ($row in $nameRows | Select-Object -Skip 1) {
    if ($row -match '^[ \t\f\x0B\x1C-\x1F]*$') { continue }   # blank as Java's isBlank reads it
    $f = $row.Split("`t")
    if ($f.Count -ne 4 -or $f[0] -cnotmatch '^[0-9a-f]{9}$' -or $f[1] -cnotmatch '^[A-Za-z_][A-Za-z0-9_]{0,200}$' -or $seen.ContainsKey($f[0])) { throw "Malformed or repeated row in ${names}: $row" }
    $seen[$f[0]] = $true
}
if (-not $seen.Count) { throw "The names file has no row: $names" }
$citedRows = @(Read-StrictLines $cited | Where-Object { $_ -notmatch '^[ \t\f\x0B\x1C-\x1F]*$' -and -not $_.StartsWith('#') })
if (-not $citedRows.Count) { throw "The cited list is empty: $cited" }
foreach ($row in $citedRows) { if ($row -cnotmatch '^[0-9A-F]{8}	(static|changed|encrypted)$') { throw "Malformed row in ${cited}: $row" } }
if (-not $Ghidra) { throw 'Pass -Ghidra <Ghidra install folder> or set GHIDRA_INSTALL_DIR.' }
$Ghidra = [IO.Path]::GetFullPath($ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Ghidra))   # full paths from here on: Ghidra runs in -Out
$launcher = Join-Path $Ghidra 'support/analyzeHeadless.bat'
if (-not (Test-Path -LiteralPath $launcher)) { throw "No analyzeHeadless.bat under $Ghidra" }
$props = Join-Path $Ghidra 'Ghidra/application.properties'
$version = if (Test-Path -LiteralPath $props) { (Select-String -LiteralPath $props -Pattern '^application\.version=(.+)$').Matches.Groups[1].Value } else { '' }
if ($version -ne $target.ghidra.version) { throw "Ghidra $version found; the kit needs Ghidra $($target.ghidra.version) (its output changes with the version)." }
if (-not $Java) { throw 'Pass -Java <JDK 21 folder> or set JAVA_HOME (Ghidra would otherwise ask for one and wait).' }
$Java = [IO.Path]::GetFullPath($ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Java))
$release = Join-Path $Java 'release'
if (-not (Test-Path -LiteralPath (Join-Path $Java 'bin/java.exe')) -or -not (Test-Path -LiteralPath $release) -or
    -not (Select-String -LiteralPath $release -Pattern '^JAVA_VERSION="21[".]' -Quiet)) { throw "Not a JDK 21 folder: $Java" }
foreach ($pp in $Ghidra, $Java) { if ($pp -notmatch $plainPath) { throw ('Ghidra''s launchers need a folder of plain characters (letters, digits, space and _ . : \ / ( ) + -): ' + $pp) } }
$env:JAVA_HOME = $Java
$env:PATH = (Join-Path $Java 'bin') + ';' + $env:PATH          # the checked JDK first for Ghidra's launcher
$env:NoDefaultCurrentDirectoryInExePath = '1'                   # cmd never runs a java.exe of the current folder

# 4. The copy that Ghidra reads, hashed again (the game's file is not read past this point).
New-Item -ItemType Directory -Force -Path $outFull | Out-Null
$projectDir = Join-Path $outFull 'ghidra'
$exports = Join-Path $outFull 'decompiled'
$inputDir = Join-Path $outFull 'input'
New-Item -ItemType Directory -Force -Path $projectDir, $exports, $inputDir | Out-Null
$links = @(Get-ChildItem -LiteralPath $outFull -Recurse -Force -ErrorAction Stop | Where-Object { $_.LinkType -or ($_.Attributes -band [IO.FileAttributes]::ReparsePoint) })   # links are not followed
if ($links.Count) { throw "A link, junction or hard link inside -Out: $($links[0].FullName)" }
$name = $target.ghidra.project_name
$haveProject = Test-Path -LiteralPath (Join-Path $projectDir "$name.gpr")
if ($Reuse -and -not $haveProject) { throw "-Reuse: no project $name under $projectDir" }
if (-not $Reuse -and $haveProject) { throw "A project $name already exists under $projectDir; pass -Reuse or remove it yourself." }
if (Test-Path -LiteralPath (Join-Path $projectDir "$name.lock")) { throw 'The project is open elsewhere (its lock is there).' }
# The marker is written only for a fresh import (no project there, checked above); -Reuse needs a project this version made.
if ($Reuse -and -not ((Test-Path -LiteralPath $marker) -and ((Get-Content -LiteralPath $marker -Raw) -match "(?<!\S)$format analysed(?!\S)"))) {
    throw "-Reuse: this folder was made by an earlier version of the kit, or its first run did not finish; run without -Reuse in a new folder."
}
if (-not $Reuse) { Set-Content -LiteralPath $marker -Value "The DS3 Rekindled handover kit's output folder (kit/Build-Reconstruction.ps1). $format" -Encoding utf8NoBOM }
$copy = Join-Path $inputDir $want.file
if (-not $Reuse) { Copy-Item -LiteralPath $exe.FullName -Destination $copy -Force; Test-Executable $copy }

# 5. One headless session: import and auto-analysis (or the existing project), the names, the exports.
$scripts = Join-Path $kit 'ghidra'
$source = if ($Reuse) { @('-process', $want.file, '-noanalysis') } else { @('-import', $copy) }
$namesReport = Join-Path $outFull 'names-report.txt'
$arguments = @($projectDir, $name) + $source + @('-scriptPath', $scripts,
    '-postScript', 'KitApplyNames.java', $names, $namesReport, $want.sha256,
    '-postScript', 'KitExportCited.java', $cited, $exports, $want.sha256, [string]$target.ghidra.decompile_timeout_seconds)
$log = Join-Path $outFull 'ghidra-console.txt'
$empty = Join-Path $outFull 'stdin-empty.txt'; Set-Content -LiteralPath $empty -Value '' -NoNewline
# The kit's own reports, rewritten by this run: none of an earlier run's is left to be read as this one's if this run stops early.
foreach ($f in $namesReport, (Join-Path $exports 'status.tsv'), (Join-Path $outFull 'SHA256SUMS.txt'), (Join-Path $outFull 'XREFS-SETS.txt'), (Join-Path $outFull 'differences.txt')) { if (Test-Path -LiteralPath $f) { Remove-Item -LiteralPath $f } }
# An earlier run's exports go too, so that a row this run does not export leaves no stale file for the docs' links.
if (Test-Path -LiteralPath $exports) { Get-ChildItem -LiteralPath $exports -File -Filter 'DS3-1152-F-*' | Where-Object { $_.Name -cmatch '^DS3-1152-F-[0-9A-F]{8}\.(c|asm\.txt|xrefs\.txt)$' -and -not ($_.Attributes -band [IO.FileAttributes]::ReparsePoint) } | Remove-Item }
Write-Output "Ghidra: $(if ($Reuse) { 'reusing the analysed project' } else { 'importing and analysing (this takes a long while)' }); log $log"
if ($arguments | Where-Object { $_ -match '[%"!^]' }) { throw 'A path with % " ! or ^ cannot be passed to Ghidra''s batch launcher; choose another folder.' }
$quoted = ($arguments | ForEach-Object { '"' + $_ + '"' }) -join ' '
$p = Start-Process -FilePath $launcher -ArgumentList $quoted -WorkingDirectory $outFull -RedirectStandardInput $empty -RedirectStandardOutput $log -RedirectStandardError "$log.err" `
    -WindowStyle $(if ($Visible) { 'Normal' } else { 'Hidden' }) -Wait -PassThru
if ($p.ExitCode) { throw "Ghidra failed ($($p.ExitCode)), see $log" }
# The import and the analysis first: the project is marked analysed only when neither failed, before the scripts' errors are
# looked for, so that -Reuse can run them again without hours of analysis.
if (Select-String -LiteralPath $log, "$log.err" -Pattern 'Failed to open|LanguageNotFoundException|Abort due to Headless analyzer error|Import failed' -Quiet) {
    throw "Ghidra could not import or analyse the executable, see $log"
}
# Marked analysed only on Ghidra's own success line (« REPORT: Analysis succeeded for file: … », as Ghidra 12.1.3 printed it in
# timing/evidence/I-0007/static/crash-boundary/export-headless.txt); without it the run goes on but -Reuse stays refused.
if (-not $Reuse) {
    if (Select-String -LiteralPath $log, "$log.err" -Pattern 'REPORT: Analysis succeeded' -SimpleMatch -Quiet) {
        Set-Content -LiteralPath $marker -Value "The DS3 Rekindled handover kit's output folder (kit/Build-Reconstruction.ps1). $format analysed" -Encoding utf8NoBOM
    } else { Write-Warning "Ghidra's analysis-success line is in neither $log nor its .err file: this folder is not marked analysed, so -Reuse will be refused for it." }
}
if (Select-String -LiteralPath $log, "$log.err" -Pattern 'ERROR REPORT SCRIPT ERROR|Script execution failed|IllegalStateException|IllegalArgumentException' -Quiet) {
    throw "Ghidra reported an error, see $log"
}
foreach ($f in $namesReport, (Join-Path $exports 'status.tsv')) { if (-not (Test-Path -LiteralPath $f)) { throw "Ghidra ended without writing $f; see $log" } }

# 6. The hashes of what this run exported (the rows of status.tsv), compared with the maintainers' own run when TARGET.json names it.
$made = Import-Csv -LiteralPath (Join-Path $exports 'status.tsv') -Delimiter "`t" | Where-Object { $_.result -notlike 'no function*' -and $_.result -ne 'not exported' -and $_.result -notlike '*created inside*' -and $_.result -notlike '*split by*' -and $_.result -notlike '*body changed*' }
$sums = foreach ($row in $made) {
    foreach ($suffix in '.c', '.asm.txt', '.xrefs.txt') {
        $file = Join-Path $exports "$($row.id)$suffix"
        if (Test-Path -LiteralPath $file) { '{0}  {1}' -f (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash, "$($row.id)$suffix" }
    }
}
$sums = @($sums | Sort-Object { $_.Substring(66) })
$sumsFile = Join-Path $outFull 'SHA256SUMS.txt'
Set-Content -LiteralPath $sumsFile -Value $sums -Encoding utf8NoBOM
# The lists of references also by their sorted rows (I-0153, tools/KitCheck.ps1, loaded in step 3): from one run to the next their
# order changes, and a reference can be found or not (Ghidra's analysis order, INFERRED: not tested).
$mine = @{}; foreach ($l in $sums) { $mine[$l.Substring(66)] = $l.Substring(0, 64) }   # the rows formatted just above
$mineSets = @{}
$sets = foreach ($n in $mine.Keys | Where-Object { $_.EndsWith('.xrefs.txt') } | Sort-Object) {
    $s = Get-KitXrefsSet (Join-Path $exports $n); $mineSets[$n] = $s
    Format-KitXrefsSetLine $s $n
}
Set-Content -LiteralPath (Join-Path $outFull 'XREFS-SETS.txt') -Value @($sets) -Encoding utf8NoBOM
$differencesFile = Join-Path $outFull 'differences.txt'
$code = 0
if ($ours) {   # the reference read in step 3
    $r = Compare-KitRun -Mine $mine -Ours $ours -MineSets $mineSets -OursSets $oursSets
    if ($r.Differ.Count -or $r.Extra.Count -or $r.Reordered.Count -or $r.Warned.Count) { Set-Content -LiteralPath $differencesFile -Value (Format-KitDifferences $r) -Encoding utf8NoBOM }
    if ($r.Differs) {
        if ($r.TooMany) { Write-Output "Differs from the maintainers' view: $($r.Warned.Count) lists of references lack rows, more than 1 % of them; besides, $($r.Differ.Count) files differ or are missing, $($r.Extra.Count) extra, $($r.Reordered.Count) lists of references hold the same rows in another order; see differences.txt." }
        else { Write-Output "Differs from the maintainers' view: $($r.Differ.Count) files differ or are missing, $($r.Extra.Count) extra; besides, $($r.Reordered.Count) lists of references hold the same rows in another order, $($r.Warned.Count) lack a few rows; see differences.txt." }
        $code = 3
    } elseif ($r.Reordered.Count -or $r.Warned.Count) {
        Write-Output "Matches the maintainers' view: $($r.Compared) files compared; $($r.Reordered.Count) lists of references hold the same rows in another order, $($r.Warned.Count) lack a few rows; see differences.txt."
        if ($r.Warned.Count) { Write-Warning "$($r.Warned.Count) lists of references lack a few of the maintainers' rows (a reference found in one run and not the other): a warning, not a difference." }
    } else { Write-Output "Identical to the maintainers' view: $($r.Compared) files." }
} else { Write-Output 'TARGET.json names no reference: nothing to compare with.' }
Write-Output "Done: $exports ($($sums.Count) files); names: $(Get-Content -LiteralPath $namesReport -TotalCount 1)"
exit $code
