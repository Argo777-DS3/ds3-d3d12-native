# I-0144 12.1 suite 11: the two m38 lava plans' MSB parts and their six nearest map pieces, every scalar property (read-only, unpacked copy).
# Windows PowerShell 5.1: powershell.exe -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File Dump-Parts.ps1 -Out <new file>
param([Parameter(Mandatory)][string]$Out, [string]$Root = 'C:\Users\User\Tools\DS3-Decompilation\game-unpacked')
$ErrorActionPreference = 'Stop'
if (Test-Path -LiteralPath $Out) { throw "$Out exists" }
$souls = 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
$held = [IO.File]::Open($souls, 'Open', 'Read', 'Read')
try {
    $sha = [Security.Cryptography.SHA256]::Create()
    if ((-join ($sha.ComputeHash($held) | ForEach-Object { $_.ToString('X2') })) -cne '19706BA6528982B83C6B6DD0DBE0ABDDF0E73CD51404F44A9D92CD27DEAF6735') { throw 'SoulsFormats mismatch' }
    Add-Type -Path $souls
} finally { $held.Dispose() }
$msb=[SoulsFormats.MSB3]::Read([SoulsFormats.DCX]::Decompress([IO.File]::ReadAllBytes("$Root\map\mapstudio\m38_00_00_00.msb.dcx")))
function Dump($p){
  $o=@("== $($p.Name) [$($p.GetType().Name)]")
  $mem=@($p.GetType().GetProperties())+@($p.GetType().GetFields()); foreach($pr in $mem){ try{ if($pr -is [Reflection.FieldInfo]){$v=$pr.GetValue($p)}else{$v=$pr.GetValue($p,$null)} }catch{continue}
    if($v -is [System.Array]){ $v='['+($v -join ',')+']' }
    if($v -is [System.Collections.IEnumerable] -and $v -isnot [string]){ continue }
    $o+="  $($pr.Name) = $v" }
  $o }
$o=@()
foreach($n in 'm001580_9000','m001581_9000'){ $o+=Dump ($msb.Parts.MapPieces|?{$_.Name -eq $n}) }
$o+="MapPieces total: $($msb.Parts.MapPieces.Count)"
# neighbours: the nearest 6 other map pieces to each lava part
foreach($n in 'm001580_9000','m001581_9000'){ $l=$msb.Parts.MapPieces|?{$_.Name -eq $n}
  $near=$msb.Parts.MapPieces|?{$_.Name -ne $n}|sort{ ($_.Position-$l.Position).Length() }|select -First 6
  foreach($q in $near){ $o+=Dump $q } }
$w = New-Object IO.StreamWriter([IO.File]::Open($Out, [IO.FileMode]::CreateNew), (New-Object Text.UTF8Encoding $true))   # never over a file made meanwhile
try { foreach ($line in $o) { $w.WriteLine($line) } } finally { $w.Dispose() }
