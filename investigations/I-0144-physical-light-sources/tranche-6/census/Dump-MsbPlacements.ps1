# I-0144 emissive census: MapPiece parts, player starts and bonfire objects of one MSB3 (positions in the MSB frame). Read-only.
param([Parameter(Mandatory)][string]$Msb,[Parameter(Mandatory)][string]$Out)
Add-Type -Path 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
$ci=[Globalization.CultureInfo]::InvariantCulture
$m=[SoulsFormats.MSB3]::Read([IO.File]::ReadAllBytes($Msb))
$l=[Collections.Generic.List[string]]::new(); $l.Add("kind`tname`tmodel`tentity`tx`ty`tz`trx`try`trz`tsx`tsy`tsz")
function Row($k,$p){ $l.Add([string]::Format($ci,"{0}`t{1}`t{2}`t{3}`t{4:F3}`t{5:F3}`t{6:F3}`t{7:F2}`t{8:F2}`t{9:F2}`t{10:F3}`t{11:F3}`t{12:F3}",$k,$p.Name,$p.ModelName,$p.EventEntityID,$p.Position.X,$p.Position.Y,$p.Position.Z,$p.Rotation.X,$p.Rotation.Y,$p.Rotation.Z,$p.Scale.X,$p.Scale.Y,$p.Scale.Z)) }
foreach($p in $m.Parts.MapPieces){ Row 'MapPiece' $p }
foreach($p in $m.Parts.Players){ Row 'Player' $p }
foreach($p in $m.Parts.Objects){ if($p.ModelName -match '^o0001'){ Row 'Bonfire' $p } }
[IO.File]::WriteAllLines($Out,$l,[Text.UTF8Encoding]::new($false)); $l.Count
