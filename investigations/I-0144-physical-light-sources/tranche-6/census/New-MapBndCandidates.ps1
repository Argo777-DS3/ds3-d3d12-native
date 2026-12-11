# I-0144 emissive census: candidate archive paths /map/<map>/<map>_<piece>.mapbnd.dcx from the MapPiece models of MSBs (for maps the dictionary lacks, DLC). Names only.
param([Parameter(Mandatory)][string[]]$Msb,[Parameter(Mandatory)][string]$Out)
Add-Type -Path 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
$l=[Collections.Generic.SortedSet[string]]::new()
foreach($f in $Msb){ $map=[regex]::Match($f,'(m\d\d_\d\d_\d\d_\d\d)\.msb').Groups[1].Value
  $m=[SoulsFormats.MSB3]::Read([IO.File]::ReadAllBytes($f))
  foreach($mo in $m.Models.MapPieces){ if($mo.Name -match '^m(\d+)'){ [void]$l.Add("/map/$map/${map}_$($Matches[1]).mapbnd.dcx") } } }
[IO.File]::WriteAllLines($Out,$l); $l.Count
