# Finds true interior points of a map (D-0340, 2026-12-06): every Enemy and Player part and every InvasionPoint, SpawnPoint and
# EnvironmentMapPoint region of an MSB, and the floor under each light of its light banks (every BTL of the area), probed against
# the map pieces' geometry (tools/Find-IndoorPoints.cs): floor_y (NaN: none within 20 m), ceiling (the distance up from 0.5 m
# above the floor, 80 = none), walls24 (of 24 horizontal rays at eye height, those hitting within 25 m), min_wall (25 = none) and
# sky (the share of 160 upper rays escaping 80 m); a light with no surface within 60 m below it gives no row (counted).
# An interior point: a floor, sky 0, walls >= 22. Reads the unpacked copy of the game (tools/Unpack-GameCopy.ps1), never the game
# folder; the MSB frame is the teleport frame (LIVE-RUN-NOTES « Teleport targets »). Map pieces only: a point under a light may
# stand on furniture, and an invasion point may be outside (the Grand Archives' 341000_0000 is in the courtyard): check a point
# in game, past its teleport's hold, before building on it. A triangle whose horizontal bounding box spans over 4000 cells of
# 2 m (sky and sea planes) is left out, counted and logged. A light repeated in two banks (same name and place) is probed once.
# -Out must be a new file in an existing folder; -Root must hold the unpacked copy's report.
# Windows PowerShell 5.1 (SoulsFormats is net462; pwsh 7 cannot compile against it):
#   powershell.exe -NoProfile -ExecutionPolicy Bypass -File tools/Find-IndoorPoints.ps1 -Area m34_01_00_00 -Out <file.tsv>
# About 2 minutes for the Grand Archives (26 M triangles; evidence/I-0066/artifacts/dsms-archives-points-35cba891b.log).
param([ValidatePattern('^m[0-9]{2}_[0-9]{2}_00_00$')][string]$Area = 'm34_01_00_00', [Parameter(Mandatory)][string]$Out,
    [string]$Root = 'C:\Users\User\Tools\DS3-Decompilation\game-unpacked')
$ErrorActionPreference = 'Stop'
# decimal points whatever the PC's locale (the C# formatting runs on this thread too)
[Threading.Thread]::CurrentThread.CurrentCulture = [Globalization.CultureInfo]::InvariantCulture
if (Test-Path -LiteralPath $Out) { throw "$Out exists: give a new file" }
if (-not (Test-Path -LiteralPath (Split-Path -Parent ([IO.Path]::GetFullPath($Out))))) { throw "no folder for $Out" }
if (-not (Test-Path -LiteralPath (Join-Path $Root '_unpack-report.json'))) { throw "$Root is not an unpacked copy (no _unpack-report.json)" }
$souls = 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
# hashed from a handle held until the load, so the file loaded is the file hashed
$held = [IO.File]::Open($souls, 'Open', 'Read', 'Read')
try {
    $sha = [Security.Cryptography.SHA256]::Create()
    if ((-join ($sha.ComputeHash($held) | ForEach-Object { $_.ToString('X2') })) -cne '19706BA6528982B83C6B6DD0DBE0ABDDF0E73CD51404F44A9D92CD27DEAF6735') { throw 'SoulsFormats mismatch' }
    Add-Type -Path $souls
    Add-Type -TypeDefinition (Get-Content -Raw -LiteralPath (Join-Path $PSScriptRoot 'Find-IndoorPoints.cs')) `
        -ReferencedAssemblies $souls, 'System.Numerics.Vectors', 'System.Core', 'System.Numerics'
} finally { $held.Dispose() }
$msb = Join-Path $Root "map\mapstudio\$Area.msb.dcx"
if (-not (Test-Path -LiteralPath $msb)) { throw "no $msb (the unpacked copy: tools/Unpack-GameCopy.ps1)" }
$n = [Indoor]::Build($msb, (Join-Path $Root "map\$Area"), $Area)
[Indoor]::BuildGrid(); "triangles $n, $([Indoor]::Skipped) too large left out"; if ([Indoor]::Log) { [Indoor]::Log }
$m = [SoulsFormats.MSB3]::Read([SoulsFormats.DCX]::Decompress([IO.File]::ReadAllBytes($msb)))
$rows = [Collections.Generic.List[string]]::new(); $rows.Add("kind`tname`tmodel`tx`ty`tz`tfloor_y`tceiling`twalls24`tmin_wall`tsky")
$pts = @()
foreach ($p in $m.Parts.GetEntries()) { if ($p.GetType().Name -in 'Enemy', 'Player') { $pts += , @($p.GetType().Name, $p.Name, $p.ModelName, $p.Position) } }
foreach ($r in $m.Regions.GetEntries()) { if ($r.GetType().Name -in 'InvasionPoint', 'SpawnPoint', 'EnvironmentMapPoint') { $pts += , @($r.GetType().Name, $r.Name, '-', $r.Position) } }
foreach ($q in $pts) { $v = $q[3]
    $rows.Add(("{0}`t{1}`t{2}`t{3:F2}`t{4:F2}`t{5:F2}`t{6}" -f $q[0], $q[1], $q[2], $v.X, $v.Y, $v.Z, [Indoor]::Probe($v.X, $v.Y, $v.Z))) }
# every light bank of the area (m34_01: _0000 and _0001; m30_01 also one with no suffix); the bank's file in the model column
$banks = @(Get-ChildItem -LiteralPath (Join-Path $Root "map\$Area") -Filter "$Area*.btl.dcx"); "banks: $($banks.Name -join ', ')"
$seen = @{}; $noFloor = 0
foreach ($bank in $banks) {
    $btl = [SoulsFormats.BTL]::Read([SoulsFormats.DCX]::Decompress([IO.File]::ReadAllBytes($bank.FullName)))
    foreach ($l in $btl.Lights) { $v = $l.Position; $key = '{0}|{1:F2}|{2:F2}|{3:F2}' -f $l.Name, $v.X, $v.Y, $v.Z
        if ($seen.ContainsKey($key)) { continue }; $seen[$key] = 1; $dn = [Indoor]::Down($v.X, $v.Y, $v.Z)
        if ($dn -ge 60) { $noFloor++ } else { $fy = $v.Y - $dn
            $rows.Add(("Under`t{0}`t{1}`t{2:F2}`t{3:F2}`t{4:F2}`t{5}" -f $l.Name, $bank.Name, $v.X, $fy, $v.Z, [Indoor]::Probe($v.X, $fy, $v.Z))) } } }
$rows | Set-Content -LiteralPath $Out -Encoding UTF8
"points $($pts.Count), lights $($seen.Count) ($noFloor with no floor within 60 m), rows $($rows.Count - 1) -> $Out"
