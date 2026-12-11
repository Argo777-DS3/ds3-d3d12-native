# I-0144 suite 12 follow-up 1: FLVER bounds/vertex ranges of the lava map-piece models, every MSB part using them (all fields), and the lava surface y near P. Read-only.
param([string]$Msb='C:/Users/User/Tools/DS3-Decompilation/game-unpacked/map/mapstudio/m38_00_00_00.msb.dcx',[string]$MapDir='C:/Users/User/Tools/DS3-Decompilation/game-unpacked/map/m38_00_00_00',[Parameter(Mandatory)][string]$Out,[double[]]$Pt=@(112.0,-356.19,-856.0),[double]$R=15)
$ErrorActionPreference='Stop'
Add-Type -Path 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
[Threading.Thread]::CurrentThread.CurrentCulture=[Globalization.CultureInfo]::InvariantCulture
function Flat($v){ if($null -eq $v){return ''}
  if($v -is [System.Numerics.Vector3]){return "$($v.X),$($v.Y),$($v.Z)"}
  if($v -is [string] -or $v.GetType().IsPrimitive -or $v.GetType().IsEnum){return [string]$v}
  if($v -is [System.Collections.IEnumerable]){return (@($v|%{Flat $_}) -join ',')}
  return (($v.PSObject.Properties|%{$_.Name+'='+(Flat $_.Value)}) -join ';') }
$m=[SoulsFormats.MSB3]::Read([IO.File]::ReadAllBytes($Msb))
$ps=$m.Parts.GetEntries()|?{$_.ModelName -in 'm001580','m001581'}
$lines=[Collections.Generic.List[string]]::new()
$lines.Add("## PARTS using m001580 / m001581 (MSB3 fields as exposed)")
foreach($p in $ps){ $lines.Add("-- $($p.GetType().Name) $($p.Name)"); foreach($pp in $p.PSObject.Properties){ $lines.Add("   $($pp.Name)`t$(Flat $pp.Value)") } }
function Rot($rot){ [System.Numerics.Matrix4x4]::CreateRotationX($rot.X*[math]::PI/180)*[System.Numerics.Matrix4x4]::CreateRotationZ($rot.Z*[math]::PI/180)*[System.Numerics.Matrix4x4]::CreateRotationY($rot.Y*[math]::PI/180) }
$flv=@{}
foreach($mn in 'm001580','m001581'){
  $f="$MapDir/m38_00_00_00_00$($mn.Substring(3)).mapbnd.dcx"
  $b=[SoulsFormats.BND4]::Read([byte[]][IO.File]::ReadAllBytes($f))
  $e=$b.Files|?{$_.Name -like '*.flver'}|select -first 1
  $fl=[SoulsFormats.FLVER]::Read([byte[]]$e.Bytes); $flv[$mn]=$fl
  $h=$fl.Header; $n=0; $mn3=@(1e30,1e30,1e30); $mx3=@(-1e30,-1e30,-1e30)
  foreach($me in $fl.Meshes){ foreach($vg in $me.VertexGroups){ foreach($v in $vg.Vertices){ $n++; $q=@($v.Position.X,$v.Position.Y,$v.Position.Z); for($i=0;$i -lt 3;$i++){ if($q[$i] -lt $mn3[$i]){$mn3[$i]=$q[$i]}; if($q[$i] -gt $mx3[$i]){$mx3[$i]=$q[$i]} } } } }
  $lines.Add("## FLVER $mn ($($e.Name)): header BoundingBoxMin=$($h.BoundingBoxMin) BoundingBoxMax=$($h.BoundingBoxMax) meshes=$($fl.Meshes.Count) bones=$($fl.Bones.Count) vertices=$n")
  $lines.Add("   vertex min = $($mn3 -join ',')   vertex max = $($mx3 -join ',')")
  $bi=0; foreach($bo in $fl.Bones){ $lines.Add("   bone[$bi] $($bo.Name) T=$($bo.Translation) R=$($bo.Rotation) S=$($bo.Scale)"); $bi++ }
}
$lines.Add("## lava surface near P=($($Pt -join ',')) within $R m horizontally (rotation X,Z,Y order, row-vector; scale applied before rotation)")
foreach($p in $ps){ $fl=$flv[$p.ModelName]; $M=[System.Numerics.Matrix4x4]::CreateScale($p.Scale)*(Rot $p.Rotation)*[System.Numerics.Matrix4x4]::CreateTranslation($p.Position)
  $cnt=0;$ymin=1e30;$ymax=-1e30;$ys=[Collections.Generic.List[double]]::new()
  foreach($me in $fl.Meshes){ foreach($vg in $me.VertexGroups){ foreach($v in $vg.Vertices){ $w=[System.Numerics.Vector3]::Transform($v.Position,$M); $dx=$w.X-$Pt[0];$dz=$w.Z-$Pt[2]
    if([math]::Sqrt($dx*$dx+$dz*$dz) -le $R){ $cnt++; if($w.Y -lt $ymin){$ymin=$w.Y}; if($w.Y -gt $ymax){$ymax=$w.Y}; $ys.Add($w.Y) } } } }
  $med=if($ys.Count){($ys|sort)[[int]($ys.Count/2)]}else{'-'}
  $lines.Add("   part $($p.Name) model $($p.ModelName): vertices within $R m = $cnt ; world y min=$ymin max=$ymax median=$med")
  # also whole-part world y range
  $a=1e30;$z=-1e30;foreach($me in $fl.Meshes){ foreach($vg in $me.VertexGroups){ foreach($v in $vg.Vertices){ $w=[System.Numerics.Vector3]::Transform($v.Position,$M); if($w.Y -lt $a){$a=$w.Y}; if($w.Y -gt $z){$z=$w.Y} } } }
  $lines.Add("   part $($p.Name) whole-part world y min=$a max=$z")
}
[IO.File]::WriteAllLines($Out,$lines,[Text.UTF8Encoding]::new($false)); $lines.Count



