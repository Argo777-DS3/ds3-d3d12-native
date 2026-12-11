# I-0144 emissive census: list params and texture slots of MTDs (by file-name regex) from AllMaterialBnd.mtdbnd.dcx. Read-only.
param([Parameter(Mandatory)][string]$MtdBnd,[Parameter(Mandatory)][string]$NameRegex,[Parameter(Mandatory)][string]$Out)
Add-Type -Path 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
$b=[SoulsFormats.BND4]::Read([IO.File]::ReadAllBytes($MtdBnd))
$l=[Collections.Generic.List[string]]::new()
foreach($f in $b.Files){ $leaf=[IO.Path]::GetFileName($f.Name); if($leaf -notmatch $NameRegex){continue}
  $m=[SoulsFormats.MTD]::Read($f.Bytes)
  $l.Add("== $leaf  shader=$($m.ShaderPath)  desc=$($m.Description -replace '\r?\n',' / ')")
  foreach($p in $m.Params){ $v=$p.Value; if($v -is [Array] -or ($v -is [Collections.IEnumerable] -and $v -isnot [string])){ $v=($v|%{$_}) -join ',' }; $l.Add("  param`t$($p.Name)`t$($p.Type)`t$v") }
  foreach($t in $m.Textures){ $l.Add("  texture`t$($t.Name)`tshaderDataIndex=$($t.ShaderDataIndex)") }
}
[IO.File]::WriteAllLines($Out,$l,[Text.UTF8Encoding]::new($false)); $l.Count
