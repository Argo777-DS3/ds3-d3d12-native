#Requires -Version 7
# Maintainers' side (I-0153): writes the kit's reference, check/SHA256SUMS.out.txt and check/XREFS-SETS.out.txt, from one finished
# run of Build-Reconstruction.ps1 on the maintainers' PC (its output folder, -Run). Each file the run's SHA256SUMS.txt lists is
# hashed again first, so that the reference describes the files as they are. -Check compares instead of writing (exit 2 when
# the kit's reference differs; 1 when the script stops on an error). Reads the run's folder only; writes only the two files under kit/check/.
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)][string]$Run,   # a kit output folder (SHA256SUMS.txt and decompiled/)
    [switch]$Check
)
$ErrorActionPreference = 'Stop'
$kit = Split-Path -Parent $PSScriptRoot
. (Join-Path $PSScriptRoot 'KitCheck.ps1')
$runFull = (Get-Item -LiteralPath $Run).FullName
$sumsFile = Join-Path $runFull 'SHA256SUMS.txt'
$exports = Join-Path $runFull 'decompiled'
foreach ($p in $sumsFile, $exports) { if (-not (Test-Path -LiteralPath $p)) { throw "Not a finished kit run: $p is missing." } }
$rows = @(Get-Content -LiteralPath $sumsFile)
$sums = Read-KitSums $sumsFile
if (-not $sums.Count) { throw "Empty: $sumsFile" }   # Read-KitSums refuses a malformed or repeated row
$files = @{}   # each exported function's three files, as Build-Reconstruction.ps1's step 3 checks the reference
foreach ($n in $sums.Keys) {
    if ($n -cnotmatch '^(DS3-1152-F-[0-9A-F]{8})\.(c|asm\.txt|xrefs\.txt)$') { throw "Not a kit export's name in ${sumsFile}: $n" }
    $files[$Matches[1]] = 1 + [int]$files[$Matches[1]]
    $f = Join-Path $exports $n
    if (-not (Test-Path -LiteralPath $f -PathType Leaf)) { throw "Listed but missing: $f" }
    if ((Get-FileHash -LiteralPath $f -Algorithm SHA256).Hash -ne $sums[$n]) { throw "Changed since the run: $f" }
}
foreach ($id in $files.Keys) { if ($files[$id] -ne 3) { throw "${sumsFile} lacks one of ${id}'s three files." } }
$sets = @(foreach ($n in $sums.Keys | Where-Object { $_.EndsWith('.xrefs.txt') } | Sort-Object) {
    Format-KitXrefsSetLine (Get-KitXrefsSet (Join-Path $exports $n)) $n
})
$target = Get-Content -LiteralPath (Join-Path $kit 'TARGET.json') -Raw | ConvertFrom-Json
foreach ($key in 'reference_sums', 'reference_xrefs_sets') {   # the rule of Build-Reconstruction.ps1's step 3: a string, not blank
    $p = $target.PSObject.Properties[$key]
    if (-not $p -or $p.Value -isnot [string] -or -not $p.Value.Trim()) { throw "TARGET.json's $key is absent, blank or not a string." }
}
$checkDir = [IO.Path]::GetFullPath((Join-Path $kit 'check')) + [IO.Path]::DirectorySeparatorChar
$outputs = @(
    @{ Path = [IO.Path]::GetFullPath((Join-Path $kit ([string]$target.reference_sums))); Lines = $rows },
    @{ Path = [IO.Path]::GetFullPath((Join-Path $kit ([string]$target.reference_xrefs_sets))); Lines = $sets }
)
foreach ($o in $outputs) {   # both checked before either is written: a plain file (or none yet) directly under kit/check/, no link on the way
    if (-not $o.Path.StartsWith($checkDir, [StringComparison]::OrdinalIgnoreCase) -or $o.Path.Length -le $checkDir.Length -or
        [IO.Path]::GetDirectoryName($o.Path) + [IO.Path]::DirectorySeparatorChar -ne $checkDir -or
        [IO.Path]::GetFileName($o.Path) -cnotmatch '^[A-Za-z0-9][A-Za-z0-9._-]*\z' -or
        [IO.Path]::GetFileName($o.Path) -match '^(CON|PRN|AUX|NUL|COM[0-9]|LPT[0-9])(\.|\z)') { throw "TARGET.json names a reference not directly in kit/check/ under a plain name: $($o.Path)" }
    foreach ($p in $kit, $checkDir.TrimEnd([IO.Path]::DirectorySeparatorChar), $o.Path) {
        if (Test-Path -LiteralPath $p) {
            $item = Get-Item -LiteralPath $p -Force
            if ($item.LinkType -or ($item.Attributes -band [IO.FileAttributes]::ReparsePoint)) { throw "A link or reparse point on the reference's path: $p" }
        }
    }
    if ((Test-Path -LiteralPath $o.Path) -and -not (Test-Path -LiteralPath $o.Path -PathType Leaf)) { throw "Not a file: $($o.Path)" }
}
if ($outputs[0].Path -eq $outputs[1].Path) { throw 'TARGET.json names one file for both references.' }
$differs = $false
foreach ($o in $outputs) {
    $text = ($o.Lines -join "`n") + "`n"
    if ($Check) {
        $old = if (Test-Path -LiteralPath $o.Path) { (Get-Content -LiteralPath $o.Path -Raw) -replace "`r`n", "`n" } else { $null }
        if ($old -ceq $text) { Write-Output "Same: $($o.Path) ($($o.Lines.Count) rows)" } else { Write-Output "Differs: $($o.Path)"; $differs = $true }
    } else {
        [IO.File]::WriteAllText($o.Path, $text, [Text.UTF8Encoding]::new($false))
        Write-Output "Written: $($o.Path) ($($o.Lines.Count) rows)"
    }
}
if ($differs) { exit 2 }
