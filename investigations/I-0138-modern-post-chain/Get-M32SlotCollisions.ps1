# I-0138 (2026-11-25): m32_00's collisions whose gparam slots name slot 1, with their MSB position and model (SoulsFormats
# 1.0.1, Windows PowerShell 5.1 for its net462 build). The slots are read from the raw MSB bytes (the collision's +0x3C of its
# type data), as Get-MsbGparamSlots.ps1 reads them.
$ErrorActionPreference = 'Stop'
Add-Type -Path 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
$f = 'C:\Users\User\.codex\I0066-msb\map_MapStudio_m32_00_00_00.msb.dcx'
$d = [byte[]][SoulsFormats.DCX]::Decompress([IO.File]::ReadAllBytes($f))
$pattern = [Text.Encoding]::Unicode.GetBytes('PARTS_PARAM')
$name = -1; for ($p = 0; $p -le $d.Length - $pattern.Length; $p += 2) { $ok = $true; for ($j = 0; $j -lt $pattern.Length; $j++) { if ($d[$p + $j] -ne $pattern[$j]) { $ok = $false; break } }; if ($ok) { $name = $p; break } }
$hdr = -1; for ($p = 8; $p -lt $d.Length - 8; $p += 8) { if ([BitConverter]::ToInt64($d, $p) -eq $name) { $hdr = $p - 8; break } }
$count = [BitConverter]::ToInt32($d, $hdr + 4)
$msb = [SoulsFormats.MSB3]::Read($d)
$byName = @{}; foreach ($c in $msb.Parts.Collisions) { $byName[$c.Name] = $c }
for ($k = 0; $k -lt $count - 1; $k++) {
    $e = [BitConverter]::ToInt64($d, $hdr + 16 + 8 * $k); if ([BitConverter]::ToInt32($d, $e + 8) -ne 5) { continue }
    $g = $e + [BitConverter]::ToInt64($d, $e + 0xC8)
    $slots = @(0..3 | ForEach-Object { $v = [int]$d[$g + 0x3C + $_]; if ($v -gt 127) { $v - 256 } else { $v } })
    if (-not ($slots | Where-Object { $_ -eq 1 })) { continue }
    $no = $e + [BitConverter]::ToInt64($d, $e)
    $sb = [Text.StringBuilder]::new(); for ($q = $no; $q -lt $d.Length - 1; $q += 2) { $ch = [BitConverter]::ToUInt16($d, $q); if ($ch -eq 0) { break }; [void]$sb.Append([char]$ch) }
    $n = $sb.ToString(); $c = $byName[$n]
    $pos = if ($c) { '{0:F1} {1:F1} {2:F1}' -f $c.Position.X, $c.Position.Y, $c.Position.Z } else { '?' }
    "$n`tslots $($slots -join ',')`tposition $pos`tmodel $(if ($c) { $c.ModelName })"
}
