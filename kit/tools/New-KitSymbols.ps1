#Requires -Version 7
# The handover kit (D-0367), maintainers' side: writes kit/symbols/ from the private repository. Run in the private
# repository only (it reads decompiled/, which never leaves it).
# - The names file: decompiled/GHIDRA-NAMES.tsv's addresses and names (D-0269); for a row whose address and name are already in
#   the kit's names file, the kit's role and source are kept (so that roles reread into our own sentences are never overwritten);
#   new rows take GHIDRA-NAMES.tsv's role and source.
# - The cited list: every function the project cites, by RVA: each DS3-1152-F file of decompiled/ and each DS3-1152-F id named in
#   a tracked file; « encrypted » where its body is encrypted on disk (inside one of I-0133's encrypted functions, or read from
#   the running game as a .loaded export; D-0272), « changed » inside one of I-0133's functions partly patched at run time,
#   « static » otherwise.
# Writes only kit/symbols/.
[CmdletBinding()]
param([switch]$Check)   # compare with the files in place instead of writing them; exit 2 when they differ (1 when the script stops on an error)
$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$decompiled = Join-Path $repo 'decompiled'
if (-not (Test-Path -LiteralPath (Join-Path $decompiled 'GHIDRA-NAMES.tsv'))) { throw "No decompiled/GHIDRA-NAMES.tsv under ${repo}: run this in the private repository." }
$symbols = Join-Path $repo 'kit/symbols'
$namesPath = Join-Path $symbols 'ds3-1.15.2.names.tsv'
$header = "address`tname`trole`tsource"

function Read-Names([string]$path, [string]$what) {
    $rows = @(Get-Content -LiteralPath $path -Encoding utf8)
    if ($rows[0] -cne $header) { throw "${what}: unexpected header" }
    $seen = @{}; $list = [Collections.Generic.List[object]]::new()
    foreach ($row in $rows | Select-Object -Skip 1) {
        if (-not $row) { continue }
        $f = $row.Split("`t")
        if ($f.Count -ne 4 -or $f[0] -cnotmatch '^[0-9a-f]{9}$' -or $f[1] -cnotmatch '^[A-Za-z_][A-Za-z0-9_]{0,200}$') { throw "${what}: malformed row: $row" }
        if ($seen.ContainsKey($f[0])) { throw "${what}: address named twice: $($f[0])" }
        $seen[$f[0]] = $true; $list.Add($f)
    }
    return , $list
}
$source = Read-Names (Join-Path $decompiled 'GHIDRA-NAMES.tsv') 'GHIDRA-NAMES.tsv'
$kept = @{}
if (Test-Path -LiteralPath $namesPath) { foreach ($f in (Read-Names $namesPath 'kit names')) { $kept["$($f[0])`t$($f[1])"] = $f } }
$names = @($header) + @($source | ForEach-Object {
    $k = "$($_[0])`t$($_[1])"
    if ($kept.ContainsKey($k)) { $kept[$k] -join "`t" } else { $_ -join "`t" }
})

$base = [uint64]0x140000000
# I-0133's map of the functions whose body is encrypted on disk or partly patched at run time (its .pdata scan against the
# decrypted-code capture; in the evidence store, never in Git).
$map = Join-Path $repo 'evidence/I-0133/artifacts/scan/pdata-functions.tsv'
if (-not (Test-Path -LiteralPath $map)) { throw "No I-0133 map at $map (connect the evidence store: scripts/Connect-EvidenceStore.ps1)." }
$mapRows = @(Get-Content -LiteralPath $map)
if ($mapRows[0] -cne "begin`tend`tsize`tdecrypted_bytes`thigh_entropy_bytes`tclass`tentry_jmp_target") { throw "I-0133 map: unexpected header: $($mapRows[0])" }
$ranges = [Collections.Generic.List[object]]::new()
foreach ($row in $mapRows | Select-Object -Skip 1) {
    if (-not $row) { continue }
    $f = $row -split "`t"
    if ($f.Count -ne 7 -or $f[0] -notmatch '^[0-9a-fA-F]{9}$' -or $f[1] -notmatch '^[0-9a-fA-F]{9}$') { throw "I-0133 map: malformed row: $row" }
    $kind = switch ($f[5]) { 'encrypted_body' { 'encrypted' } 'partly_changed' { 'changed' } default { throw "I-0133 map: unknown class $($f[5])" } }
    $ranges.Add(@(([uint64]::Parse($f[0], 'HexNumber') - $base), ([uint64]::Parse($f[1], 'HexNumber') - $base), $kind))
}
$encryptedCount = @($ranges | Where-Object { $_[2] -eq 'encrypted' }).Count
if ($encryptedCount -lt 15000 -or $encryptedCount -gt 16500) { throw "I-0133 map: $encryptedCount encrypted functions (15,602 expected)." }
$ranges.Sort([Comparison[object]] { param($a, $b) ([uint64]$a[0]).CompareTo([uint64]$b[0]) })
function Get-Kind([uint64]$rva) {   # binary search for the range that starts at or before rva
    $lo = 0; $hi = $ranges.Count - 1; $hit = -1
    while ($lo -le $hi) { $mid = [int][Math]::Floor(($lo + $hi) / 2); if ([uint64]$ranges[$mid][0] -le $rva) { $hit = $mid; $lo = $mid + 1 } else { $hi = $mid - 1 } }
    if ($hit -ge 0 -and $rva -lt [uint64]$ranges[$hit][1]) { return $ranges[$hit][2] }
    return 'static'
}

$rvas = @{}; $loaded = @{}; $outside = 0
function Add-Id([string]$hex, [string]$suffix) {
    $hex = $hex.ToUpper()
    $value = [uint64]::Parse($hex, 'HexNumber')
    if ($hex.Length -eq 9 -and $value -lt $base) { $script:outside++; return }   # below the image: no subtraction underflow
    $rva = if ($hex.Length -eq 9) { $value - $base } else { $value }
    if ($rva -ge 0x10000000) { $script:outside++; return }   # not an address of this image
    $key = '{0:X8}' -f $rva
    $script:rvas[$key] = $true
    if ($suffix -like '.loaded*') { $script:loaded[$key] = $true }
}
foreach ($file in Get-ChildItem -LiteralPath $decompiled -File -Filter 'DS3-1152-F-*') {
    if ($file.Name -notmatch '^DS3-1152-F-([0-9A-Fa-f]{8,9})([.-].*)?$') { throw "decompiled/: a DS3-1152-F name not understood: $($file.Name)" }
    Add-Id $Matches[1] $Matches[2]
}
# The ids the tracked files name (a document may cite a function whose file was never exported).
$idPattern = [regex]'DS3-1152-F-([0-9A-Fa-f]{8,9})(?![0-9A-Fa-f])'
$listing = & git -C $repo -c core.quotepath=false ls-files
if ($LASTEXITCODE) { throw 'git ls-files failed' }
$tracked = $listing | Where-Object { $_ -and $_ -notlike 'decompiled/*' -and $_ -notlike 'kit/symbols/*' }
$fromDocs = 0
foreach ($t in $tracked) {
    $path = Join-Path $repo $t
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) { continue }
    $leafId = $idPattern.Match((Split-Path -Leaf $t))
    if ($leafId.Success) { Add-Id $leafId.Groups[1].Value '' }   # a copied export: its own id, and the ids its content names
    if ($t -notmatch '\.(md|txt|ps1|py|java|c|cpp|h|hpp|inc|hlsl|hlsli|json|mjs|csv|cs|tsv|cmd|diff)$') { continue }
    foreach ($m in $idPattern.Matches([IO.File]::ReadAllText($path))) {
        $before = $rvas.Count; Add-Id $m.Groups[1].Value ''; if ($rvas.Count -gt $before) { $fromDocs++ }
    }
}
$kinds = @{ static = 0; changed = 0; encrypted = 0 }
$cited = @('# The functions the project cites, by RVA in DarkSoulsIII.exe 1.15.2.0 (kit/TARGET.json): static, changed (patched at run time, exported as on disk) or encrypted (not exported); generated by kit/tools/New-KitSymbols.ps1.') +
    @($rvas.Keys | Sort-Object | ForEach-Object {
        $k = if ($loaded[$_]) { 'encrypted' } else { Get-Kind ([uint64]::Parse($_, 'HexNumber')) }
        $kinds[$k]++; "$_`t$k"
    })
Write-Output ("cited: {0} functions ({1} named only in tracked files), {2} static, {3} changed, {4} encrypted; {5} ids outside the image skipped" -f `
    $rvas.Count, $fromDocs, $kinds.static, $kinds.changed, $kinds.encrypted, $outside)

$out = [ordered]@{ 'ds3-1.15.2.names.tsv' = $names; 'ds3-1.15.2.cited.txt' = $cited }
$differs = $false
foreach ($k in $out.Keys) {
    $path = Join-Path $symbols $k
    $text = ($out[$k] -join "`n") + "`n"
    if ($Check) {
        $now = if (Test-Path -LiteralPath $path) { [IO.File]::ReadAllText($path) -replace "`r`n", "`n" } else { '' }
        if ($now -cne $text) { Write-Output "differs: kit/symbols/$k"; $differs = $true }
    } else {
        New-Item -ItemType Directory -Force -Path $symbols | Out-Null
        [IO.File]::WriteAllText($path, $text, [Text.UTF8Encoding]::new($false))
        Write-Output "kit/symbols/${k}: $($out[$k].Count - 1) rows"
    }
}
if ($Check -and $differs) { exit 2 }
