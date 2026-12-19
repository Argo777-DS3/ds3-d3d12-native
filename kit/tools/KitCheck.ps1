#Requires -Version 7
# The kit's check (I-0153; .project/studies/open-source-handoff/DESIGN.md §5, §8 item 5), dot-sourced by Build-Reconstruction.ps1
# and by New-KitReference.ps1. Reads only files the kit wrote; writes nothing.
#
# The kit's second run on the maintainers' PC (2026-12-15) gave 18 `.xrefs.txt` lists whose bytes differed from run 1's: 17 held
# the same rows in another order and one lacked 2 of its 2,957 rows (I-0153 RESULT). Ghidra's analysis order decides both (INFERRED,
# not tested), while
# the `.c` and `.asm.txt` files, which the documents mostly read (a few results cite a list of references), came out identical. So
# a list of references is compared by its rows whatever their order (a repeated row counted as many times as it appears): the
# same rows are no difference; a list lacking a few of the reference's rows (at most 2 or 1 % of them, the largest) and holding no
# other a warning naming both counts, while at most 1 % of the lists do; any other change of rows a difference. The reference
# ships each list's hash and count and each row's fingerprint (the first 8 hexadecimal digits of its SHA-256), so that a list
# lacking rows is told from one holding others; a row the reference lacks passes for one of its rows only when the two
# fingerprints collide (about one chance in 4 billion for each row of the list).
# Build-Reconstruction.ps1's exit codes (0 or 3 after a comparison, decided by Compare-KitRun's verdict; the others its own):
# Exit codes: 0 when the run is identical to the maintainers' view, differs from it only by lists of references with the same
# rows in another order or lacking a few of the reference's rows and holding no other (warnings), or the kit's TARGET.json names
# no reference (nothing compared), and after -CheckOnly; 3 when a file of the reference is missing, a `.c` or `.asm.txt` has other bytes, a
# file is there that the reference lacks, or a `.xrefs.txt` has other bytes while the kit carries no rows for it, holds a row the
# reference lacks, or lacks more than 2 of its rows and more than 1 % of them, or when more than 1 % of the lists lack rows; any
# other non-zero code: the run or its check stopped and nothing was compared.

function Get-KitXrefsSet([string]$Path) {
    # The list's rows whatever their order: lines split on CR, LF or CRLF, empty lines dropped, repeats kept, sorted by ordinal
    # comparison, joined with LF and ended by one LF; its SHA-256 (upper-case hexadecimal), its count of rows and each row's
    # fingerprint (the first 8 hexadecimal digits of the row's own SHA-256, UTF-8), sorted by ordinal comparison, repeats kept.
    $bytes = [IO.File]::ReadAllBytes($Path)
    try { $text = [Text.UTF8Encoding]::new($false, $true).GetString($bytes) } catch { throw "Not valid UTF-8: $Path" }
    $rows = [Collections.Generic.List[string]]::new()
    foreach ($row in [regex]::Split($text, '\r\n|\r|\n')) { if ($row -ne '') { $rows.Add($row) } }
    $rows.Sort([StringComparer]::Ordinal)
    $joined = if ($rows.Count) { ($rows -join "`n") + "`n" } else { '' }
    $utf8 = [Text.UTF8Encoding]::new($false)
    $hash = [Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($utf8.GetBytes($joined)))
    $prints = [Collections.Generic.List[string]]::new()
    foreach ($row in $rows) { $prints.Add([Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($utf8.GetBytes($row)), 0, 4)) }
    $prints.Sort([StringComparer]::Ordinal)
    [pscustomobject]@{ Hash = $hash; Rows = $rows.Count; Prints = [string[]]$prints }
}

function Format-KitXrefsSetLine($Set, [string]$Name) {
    # One row of XREFS-SETS.txt, as Read-KitXrefsSets reads it: « <SHA-256 of the sorted rows>  <rows>  <file> », then, when the
    # list has rows, two spaces and their fingerprints separated by one space.
    $line = '{0}  {1}  {2}' -f $Set.Hash, $Set.Rows, $Name
    if ($Set.Rows) { $line += '  ' + ($Set.Prints -join ' ') }
    $line
}

function Read-KitSums([string]$Path) {
    # « <SHA-256>  <file> » rows (SHA256SUMS.txt) into a table by file name; a row of another form or a file named twice stops the
    # check (empty rows skipped).
    $t = @{}
    foreach ($l in Get-Content -LiteralPath $Path) {
        if ($l -eq '') { continue }
        if ($l -cnotmatch '^([0-9A-F]{64})  (\S+)$' -or $t.ContainsKey($Matches[2])) { throw "Malformed or repeated row in ${Path}: $($l.Substring(0, [Math]::Min(120, $l.Length)))" }
        $t[$Matches[2]] = $Matches[1]
    }
    return $t
}

function Read-KitXrefsSets([string]$Path) {
    # XREFS-SETS.txt (Format-KitXrefsSetLine's rows) into a table by file name; a row of another form, a list named twice, or
    # fingerprints not as many as the rows or not sorted, stop the check.
    $t = @{}
    foreach ($l in Get-Content -LiteralPath $Path) {
        if ($l -eq '') { continue }
        if ($l -cnotmatch '^([0-9A-F]{64})  ([0-9]{1,9})  (\S+\.xrefs\.txt)(?:  ([0-9A-F]{8}(?: [0-9A-F]{8})*))?$') { throw "Malformed row in ${Path}: $($l.Substring(0, [Math]::Min(120, $l.Length)))" }
        $name = $Matches[3]; $rows = [int]$Matches[2]
        [string[]]$prints = @(); if ($Matches[4]) { $prints = $Matches[4].Split(' ') }   # (an if's empty array would read as null)
        $sorted = [string[]]$prints.Clone(); [Array]::Sort($sorted, [StringComparer]::Ordinal)
        if ($t.ContainsKey($name) -or $prints.Count -ne $rows -or [string]::Join(' ', $sorted) -cne [string]::Join(' ', $prints)) { throw "Malformed row in ${Path}: $name" }
        $t[$name] = [pscustomobject]@{ Hash = $Matches[1]; Rows = $rows; Prints = $prints }
    }
    return $t
}

function Test-KitPrintsWithin([string[]]$Small, [string[]]$Large) {
    # True when every fingerprint of $Small is in $Large, as many times at least (both sorted by ordinal comparison).
    $j = 0
    foreach ($p in $Small) {
        while ($j -lt $Large.Count -and [string]::CompareOrdinal($Large[$j], $p) -lt 0) { $j++ }
        if ($j -ge $Large.Count -or $Large[$j] -cne $p) { return $false }
        $j++
    }
    return $true
}

function Compare-KitRun {
    # This run's sums and sorted rows against the maintainers' reference. Returns the lists and the verdict: Differs is true in
    # the cases of exit code 3 (the exit codes in this file's header); a `.xrefs.txt` with other bytes but the same sorted rows (another order,
    # other line endings or blank lines) is listed as reordered, one lacking a few of the reference's rows and holding no other as
    # a warning (TooMany when more than 1 % of the lists do), one with any other change of rows as a difference.
    param(
        [hashtable]$Mine,          # this run: file -> SHA-256
        [hashtable]$Ours,          # the reference: file -> SHA-256
        [hashtable]$MineSets,      # this run: .xrefs.txt -> { Hash, Rows, Prints }
        [hashtable]$OursSets       # the reference's sets, or $null when the kit carries none
    )
    $differ = [Collections.Generic.List[string]]::new()
    $reordered = [Collections.Generic.List[string]]::new()
    $warned = [Collections.Generic.List[string]]::new()
    foreach ($name in $Ours.Keys | Sort-Object) {
        if (-not $Mine.ContainsKey($name)) { $differ.Add("$name  missing"); continue }
        if ($Mine[$name] -eq $Ours[$name]) { continue }
        if ($name.EndsWith('.xrefs.txt') -and $OursSets -and $OursSets.ContainsKey($name) -and $MineSets.ContainsKey($name)) {
            $a = $OursSets[$name]; $b = $MineSets[$name]
            if ($a.Hash -eq $b.Hash) { $reordered.Add($name); continue }
            $missing = $a.Rows - $b.Rows
            if ($missing -gt 0 -and $missing -le [Math]::Max(2, [Math]::Floor($a.Rows / 100)) -and (Test-KitPrintsWithin $b.Prints $a.Prints)) { $warned.Add("$name  reference $($a.Rows) rows, this run $($b.Rows)"); continue }
            $differ.Add("$name  other rows: reference $($a.Rows), this run $($b.Rows)"); continue
        }
        $differ.Add($name)
    }
    $extra = @($Mine.Keys | Where-Object { -not $Ours.ContainsKey($_) } | Sort-Object)
    $listsCompared = @($Ours.Keys | Where-Object { $_.EndsWith('.xrefs.txt') }).Count
    $tooMany = $warned.Count * 100 -gt $listsCompared   # more than 1 % of the lists lacking rows: no longer a few
    [pscustomobject]@{
        Compared  = $Ours.Count
        Differ    = @($differ)
        Extra     = $extra
        Reordered = @($reordered)
        Warned    = @($warned)
        TooMany   = $tooMany
        Differs   = [bool]($differ.Count -or $extra.Count -or $tooMany)
    }
}

function Format-KitDifferences($Result) {
    # The lines of differences.txt, every section named even when empty.
    @('# differ or missing') + $Result.Differ +
    @('# not in the reference') + $Result.Extra +
    @('# xrefs: the same rows, in another order or with other line endings (no difference)') + $Result.Reordered +
    @($(if ($Result.TooMany) { '# xrefs: lacking a few rows, but more than 1 % of the lists (a difference)' } else { '# xrefs: lacking a few rows (a warning: a reference found in one run and not the other)' })) + $Result.Warned
}
