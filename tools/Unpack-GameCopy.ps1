[CmdletBinding()]
param(
    [string]$OutDir = 'C:\Users\User\Tools\DS3-Decompilation\game-unpacked',
    [string[]]$Archives = @('Data1','Data2','Data3','Data4','Data5','DLC1','DLC2'),
    [switch]$DryRun   # index only: the entries, their names and the bytes a full unpack would write; nothing written
)
# An unpacked copy of Dark Souls III's archives OUTSIDE the game folder, for the tools that need loose files (DSMapStudio,
# esdtool, DarkScript3; Thomas, 2026-12-06: « Oui faites, ce sera plus simple à l'avenir »). The game folder is only read
# (FileAccess.Read), never written, unpacked in place or patched; its files' sizes, times and the small files' SHA-256 are
# checked before and after. Method and pinned tools of I-0066 Recover-GameDataByName.ps1 (BinderTool 0.5.2 by hash): the
# BHD5 indexes RSA-decrypted with the public keys, the dictionary's names matched by hash, each BDT range read exactly and
# AES-decrypted when keyed. The layout is UXM's (the archive root dropped: data5:/map/... -> <OutDir>/map/...); the files keep
# their DCX compression; the names are UXM's dictionary's, then BinderTool's. Data0.bdt (the encrypted regulation, not an archive) is copied as it is to the copy's root.
# DarkSoulsIII.exe is NOT copied: an empty placeholder of that name lets DSMapStudio recognise the game; it cannot run.
# Entries without a dictionary name go to <OutDir>/_unnamed/<archive>/<hash>.bin. An existing file is never overwritten: kept
# when its size is right, counted as « differs » otherwise (rerunnable; an edited copy survives). Each file is written to
# <name>.partial then renamed. Nothing is ever deleted. OutDir only under C:\Users\User\Tools\DS3-Decompilation\, no reparse
# point on its path or inside it. Licensed bytes stay outside the repository; the report holds names, counts and hashes.
# Security review (security-reviewer, 2026-12-06): no blocker; its five low findings (L-a to L-e) answered here.
$ErrorActionPreference = 'Stop'
$game = 'C:\Program Files (x86)\Steam\steamapps\common\DARK SOULS III\Game'
$tools = 'C:\Users\User\.codex\I0033-tools\BinderTool-v0.5.2'
$dictionaryPath = Join-Path $tools 'DictionaryDS3.csv'
# UXM Selective Unpack's DS3 dictionary (a text list of archive paths; it names the DLC entries BinderTool's 2018 dictionary
# lacks), pinned by SHA-256, downloaded 2026-12-06 from
# https://raw.githubusercontent.com/Nordgaren/UXM-Selective-Unpack/9501be87e272b6dae55e60a13c3f4753ca6fb3bb/UXM/res/DarkSouls3Dictionary.txt
# Its names win.
$uxmDictionaryPath = 'C:\Users\User\Tools\DS3-Decompilation\third-party\uxm-ds3-dictionary-9501be8\DarkSouls3Dictionary.txt'
$expected = @{
    BinderTool = '392FA5F736551F9346482EA2C9DFD62A711DA76C1F6EF4ABBF7ED7CE167BBDFA'
    Core = '727365E6E66CB093A8D05A8476E10FBB8AA7F3F798DC937088E709CE373E69C0'
    Bouncy = '1985B85BB44BE6C6EAF35E02EF11E23A890E809B8EC2E53210A4AD5A85B26C70'
    Dictionary = '8AF17A83D9711B760A73D5EF182992B7BCDF445883C85B92F61E7C3151E89884'
    UxmDictionary = 'DE071E6799615F4EAA7A614733391799813F1DD1EC4DCB9A2655B5B07FF867FB'
}
function Get-Sha256([string]$Path) { (Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash.ToUpperInvariant() }

# The output folder (L-b): an allowed root only, written plainly (no 8.3 name, no UNC or \\?\ form), and (L-a) no reparse point
# on its path or anywhere inside it, so that no write can be redirected into the game folder or the repository.
$allowedRoot = 'C:\Users\User\Tools\DS3-Decompilation\'
if (-not [IO.Path]::IsPathRooted($OutDir)) { throw "OutDir must be absolute: $OutDir" }
$OutDir = [IO.Path]::GetFullPath($OutDir).TrimEnd('\')
if ($OutDir.Contains('~') -or $OutDir.StartsWith('\\') -or -not ($OutDir + '\').StartsWith($allowedRoot, [StringComparison]::OrdinalIgnoreCase) -or
    ($OutDir + '\').Length -le $allowedRoot.Length) { throw "OutDir outside $allowedRoot : $OutDir" }
$outRoot = $OutDir + '\'
function Assert-NoReparse {
    $p = $OutDir
    while ($p) { if (Test-Path -LiteralPath $p) { if ((Get-Item -LiteralPath $p -Force).Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Reparse point on OutDir's path: $p" } }
        $p = Split-Path -Parent $p }
    if (Test-Path -LiteralPath $OutDir) { $rp = @(Get-ChildItem -LiteralPath $OutDir -Recurse -Force -Attributes ReparsePoint); if ($rp.Count) { throw "Reparse point inside OutDir: $($rp[0].FullName)" } } }
Assert-NoReparse

if ((Get-Sha256 (Join-Path $game 'DarkSoulsIII.exe')) -cne 'EF5E07C55222F14FFDDECF2C724A0C2A95CEF0D4DA0E075B0DE0BB108B69498C') { throw 'Game identity mismatch' }

# The game folder's state, before (L-a: the whole tree, movie and sound included): every file's size and write time, the
# SHA-256 of all but the BDTs (indexes, regulation, executable, DLLs, films, sounds); the BDTs (24 GB) by size and time.
function Get-GameState {
    $state = [ordered]@{}
    foreach ($f in Get-ChildItem -LiteralPath $game -File -Recurse -Force | Sort-Object FullName) {
        $row = [ordered]@{ bytes=$f.Length; write_utc=$f.LastWriteTimeUtc.ToString('o') }
        if ($f.Extension -ne '.bdt' -or $f.Length -lt 64MB) { $row.sha256 = Get-Sha256 $f.FullName }
        $state[$f.FullName.Substring($game.Length + 1)] = $row }
    $state }
$before = Get-GameState
if (-not $DryRun) {   # L-e: room for the copy (23.3 GB) and 20 GB more
    $free = (Get-PSDrive -Name C).Free; if ($free -lt 44GB) { throw ("C: has {0:N1} GB free, 44 GB needed" -f ($free / 1GB)) } }

# L-c: the pinned inputs hashed from handles held open (no write or rename) until they are loaded and read.
$held = [Collections.Generic.List[IO.FileStream]]::new()
foreach ($check in @(@{P=(Join-Path $tools 'BinderTool.exe');H=$expected.BinderTool},@{P=(Join-Path $tools 'BinderTool.Core.dll');H=$expected.Core},
                     @{P=(Join-Path $tools 'BouncyCastle.Crypto.dll');H=$expected.Bouncy},@{P=$dictionaryPath;H=$expected.Dictionary},
                     @{P=$uxmDictionaryPath;H=$expected.UxmDictionary})) {
    $fs = [IO.File]::Open($check.P, [IO.FileMode]::Open, [IO.FileAccess]::Read, [IO.FileShare]::Read); $held.Add($fs)
    $hash = ([Security.Cryptography.SHA256]::Create().ComputeHash($fs) | ForEach-Object { $_.ToString('X2') }) -join ''
    if ($hash -cne $check.H) { foreach ($x in $held) { $x.Dispose() }; throw "Pinned input mismatch: $($check.P)" } }
try {

Add-Type -Path (Join-Path $tools 'BouncyCastle.Crypto.dll'); Add-Type -Path (Join-Path $tools 'BinderTool.Core.dll')
$binder = [Reflection.Assembly]::Load([IO.File]::ReadAllBytes((Join-Path $tools 'BinderTool.exe')))
$keyType = $binder.GetType('BinderTool.DecryptionKeys', $true)
$dictionary = [BinderTool.FileNameDictionary]::OpenFromFile($dictionaryPath, [BinderTool.Core.GameVersion]::DarkSouls3)
$rootMap = $dictionary.GetType().GetField('_dictionary', [Reflection.BindingFlags]'Instance,NonPublic').GetValue($dictionary)
# hash -> relative names, from the archive roots only (data1..data5); the other roots name files inside binders.
$names = @{}
foreach ($root in $rootMap.Keys) { if ($root -notmatch '^data\d$') { continue }; $hashMap = $rootMap[$root]
    foreach ($hash in $hashMap.Keys) { foreach ($name in $hashMap[$hash]) {
        $h = [UInt64]$hash; if (-not $names.ContainsKey($h)) { $names[$h] = [Collections.Generic.List[string]]::new() }; $names[$h].Add([string]$name) } } }

# UXM's names, hashed as UXM's ArchiveDictionary.cs does for DS3: lower case, a leading '/', h = h * 37 + c in 32 bits.
$uxmNames = @{}
foreach ($line in [IO.File]::ReadAllLines($uxmDictionaryPath)) {
    $t = $line.Trim(); if (-not $t -or $t.StartsWith('#')) { continue }
    $p = $t.Replace('\', '/').ToLowerInvariant(); if (-not $p.StartsWith('/')) { $p = '/' + $p }
    [UInt64]$h = 0; foreach ($c in $p.ToCharArray()) { $h = ($h * [UInt64]37 + [UInt64][int]$c) -band [UInt64]4294967295 }
    $uxmNames[$h] = $p }
# No other assembly of BinderTool's folder loaded (ICSharpCode.SharpZipLib and System.ValueTuple are not pinned): checked here
# and again after the archives (BinderTool's methods compile on first use).
$pinnedDlls = @('BinderTool.Core.dll','BouncyCastle.Crypto.dll')
function Get-UnpinnedAssemblies { @([AppDomain]::CurrentDomain.GetAssemblies() | Where-Object { $_.Location -and $_.Location.StartsWith($tools + '\', [StringComparison]::OrdinalIgnoreCase) -and
        ($pinnedDlls -notcontains (Split-Path -Leaf $_.Location)) } | ForEach-Object Location) }
$unpinned = Get-UnpinnedAssemblies; if ($unpinned.Count) { throw "Unpinned assembly loaded: $($unpinned -join ', ')" }
} finally { foreach ($x in $held) { $x.Dispose() } }

function Resolve-OutPath([string]$Relative) {
    # A dictionary name as a path under OutDir: forward slashes, no rooted path, no '..', no drive or stream colon.
    $rel = $Relative.TrimStart('/') -replace '/', '\'
    if (-not $rel -or $rel.Contains(':') -or [IO.Path]::IsPathRooted($rel) -or ($rel -split '\\' | Where-Object { $_ -eq '..' -or $_ -eq '.' -or $_ -eq '' })) { return $null }
    $full = [IO.Path]::GetFullPath((Join-Path $OutDir $rel))
    if (-not $full.StartsWith($outRoot, [StringComparison]::OrdinalIgnoreCase)) { return $null }
    $full }

if (-not $DryRun) { New-Item -ItemType Directory -Force -Path $OutDir | Out-Null; Assert-NoReparse }
$summary = [ordered]@{}; $refused = @(); $written = 0; $kept = 0; $totalBytes = [UInt64]0
$differs = [Collections.Generic.List[string]]::new(); $duplicates = [Collections.Generic.List[string]]::new()
$seen = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
$started = Get-Date
# A path present in two archives (270: DLC1's newer m47 and sounds, Data5's sounds and effects over the earlier archives): the
# later archive wins, as UXM's overwrite in Data1..DLC2 order gives; read in reverse, the first seen kept, the others listed.
$order = @($Archives); [Array]::Reverse($order)
foreach ($archive in $order) {
    $bhd = Join-Path $game "$archive.bhd"; if (-not (Test-Path -LiteralPath $bhd)) { throw "Missing $bhd" }
    $keyField = $keyType.GetField(($archive -replace '^DLC','Dlc') + 'Key', [Reflection.BindingFlags]'NonPublic,Static'); if (-not $keyField) { throw "No key for $archive" }
    $stream = [BinderTool.Core.CryptographyUtility]::DecryptRsa($bhd, [string]$keyField.GetRawConstantValue())
    try { $index = [BinderTool.Core.Bhd5.Bhd5File]::Read($stream, [BinderTool.Core.GameVersion]::DarkSouls3) } finally { $stream.Dispose() }
    $row = [ordered]@{ entries=0; named=0; unnamed=0; bytes=[UInt64]0; written=0; kept=0 }
    $bdt = $null
    try {
        foreach ($bucket in $index.GetBuckets()) { foreach ($entry in $bucket.GetEntries()) {
            $row.entries++
            $h = [UInt64]$entry.FileNameHash
            $size = if ($entry.FileSize -gt 0) { [Int64]$entry.FileSize } else { [Int64]$entry.PaddedFileSize }
            $row.bytes += [UInt64]$size
            if ($uxmNames.ContainsKey($h) -or $names.ContainsKey($h)) {
                $row.named++
                if ($uxmNames.ContainsKey($h)) { $leaf = $uxmNames[$h] }
                else { $leaf = ($names[$h] | Where-Object { $_ -like '*.dcx' } | Select-Object -First 1); if (-not $leaf) { $leaf = $names[$h][0] } }
                $out = Resolve-OutPath $leaf
                if (-not $out) { $refused += "$archive $leaf"; continue }
            } else {
                $row.unnamed++
                $out = Join-Path $OutDir ('_unnamed\{0}\{1:X16}.bin' -f $archive.ToLowerInvariant(), $h)
            }
            if (-not $seen.Add($out)) { $duplicates.Add("$archive " + $out.Substring($outRoot.Length)); continue }   # L-d: superseded by a later archive
            if ($DryRun) { continue }
            if (Test-Path -LiteralPath $out) {   # L-d: never overwritten
                if ((Get-Item -LiteralPath $out -Force).Length -eq $size) { $row.kept++ } else { $differs.Add($out) }; continue }
            if (-not $bdt) { $bdt = [BinderTool.Core.Bdt5.Bdt5FileStream]::OpenFile((Join-Path $game "$archive.bdt"), [IO.FileMode]::Open, [IO.FileAccess]::Read) }
            $range = $bdt.Read([Int64]$entry.FileOffset, [Int64]$entry.PaddedFileSize); try { $bytes = [byte[]]$range.ToArray() } finally { $range.Dispose() }
            if ($entry.AesKey) { $ms = [IO.MemoryStream]::new($bytes, $true); try { [BinderTool.Core.CryptographyUtility]::DecryptAesEcb($ms, [byte[]]$entry.AesKey.Key, $entry.AesKey.Ranges); $bytes = [byte[]]$ms.ToArray() } finally { $ms.Dispose() } }
            $count = [int][Math]::Min([Int64]$bytes.Length, $size)
            New-Item -ItemType Directory -Force -Path (Split-Path -Parent $out) | Out-Null
            # L-a/L-d: a new, uniquely named directory entry (CreateNew: never an existing file or link), renamed once whole
            # (Move refuses an existing target); a leftover of an interrupted run is never reused.
            $tmp = $out + '.' + [Guid]::NewGuid().ToString('N') + '.partial'
            $fs = [IO.File]::Open($tmp, [IO.FileMode]::CreateNew, [IO.FileAccess]::Write, [IO.FileShare]::None)
            try { $fs.Write($bytes, 0, $count) } finally { $fs.Dispose() }
            [IO.File]::Move($tmp, $out)
            $row.written++
        } }
    } finally { if ($bdt) { $bdt.Dispose() } }
    $summary[$archive] = $row; $written += $row.written; $kept += $row.kept; $totalBytes += $row.bytes
    Write-Output ("{0,-6} entries {1,6}  named {2,6}  unnamed {3,4}  {4,7:N2} GB  written {5,6}  kept {6,6}" -f $archive, $row.entries, $row.named, $row.unnamed, ($row.bytes / 1GB), $row.written, $row.kept)
}

if (-not $DryRun) {
    $reg = Join-Path $OutDir 'Data0.bdt'
    if (-not (Test-Path -LiteralPath $reg)) { Copy-Item -LiteralPath (Join-Path $game 'Data0.bdt') -Destination $reg }
    elseif ((Get-Sha256 $reg) -cne $before['Data0.bdt'].sha256) { $differs.Add($reg) }
    $exe = Join-Path $OutDir 'DarkSoulsIII.exe'
    if (-not (Test-Path -LiteralPath $exe)) { [IO.File]::WriteAllBytes($exe, [byte[]]@()) }
}

$after = Get-GameState
$unpinned = Get-UnpinnedAssemblies
$changed = @(foreach ($k in ($before.Keys + $after.Keys | Sort-Object -Unique)) {
    if (-not $before.Contains($k) -or -not $after.Contains($k) -or (($before[$k] | ConvertTo-Json -Compress) -cne ($after[$k] | ConvertTo-Json -Compress))) { $k } })
$result = if ($changed.Count) { 'FAIL_GAME_FOLDER_CHANGED' } elseif ($unpinned.Count) { 'FAIL_UNPINNED_ASSEMBLY' } elseif ($refused.Count -or $differs.Count) { 'PASS_WITH_NOTES' } else { 'PASS' }
$report = [ordered]@{ schema=1; result=$result; dry_run=[bool]$DryRun; game=$game; out_dir=$OutDir; started=$started.ToString('o'); ended=(Get-Date).ToString('o')
    archives=$summary; total_gb=[Math]::Round($totalBytes / 1GB, 2); written=$written; kept=$kept; refused_names=$refused; differs=$differs; duplicates=$duplicates
    game_folder_changed=$changed; unpinned_assemblies=$unpinned; game_state=$after; tools=$expected; script_sha256=(Get-Sha256 $MyInvocation.MyCommand.Path) }
if (-not $DryRun) { $report | ConvertTo-Json -Depth 6 | Set-Content -LiteralPath (Join-Path $OutDir '_unpack-report.json') -Encoding utf8 }
Write-Output ("{0}: {1:N2} GB in {2} archives, written {3}, kept {4}, differs {5}, duplicates {6}, refused names {7}, game files checked {8}, changed: {9}" -f $result, ($totalBytes / 1GB), $Archives.Count, $written, $kept, $differs.Count, $duplicates.Count, $refused.Count, $after.Count, ($(if ($changed.Count) { $changed -join ', ' } else { 'none' })))
if ($DryRun -and $duplicates.Count) { $duplicates | ForEach-Object { "duplicate: $_" } }
if ($changed.Count -or $unpinned.Count) { exit 2 }
