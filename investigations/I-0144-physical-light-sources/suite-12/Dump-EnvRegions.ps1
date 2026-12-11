# I-0144 suite 12: every region of one MSB3 whose type is env-map or otherwise light/env related, with every field, sorted by distance from P. Read-only.
param([Parameter(Mandatory)][string]$Msb,[Parameter(Mandatory)][string]$Out,[double[]]$P=@(112.000,-356.190,-856.000))
$ErrorActionPreference='Stop'
Add-Type -Path 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
[Threading.Thread]::CurrentThread.CurrentCulture=[Globalization.CultureInfo]::InvariantCulture
$m=[SoulsFormats.MSB3]::Read([IO.File]::ReadAllBytes($Msb))
$px=$P[0];$py=$P[1];$pz=$P[2]
function Rot([double]$rx,[double]$ry,[double]$rz){ # DSMapStudio order: X, then Z, then Y (row vectors), angles in degrees
  $q=[System.Numerics.Matrix4x4]::CreateRotationX($rx*[math]::PI/180)*[System.Numerics.Matrix4x4]::CreateRotationZ($rz*[math]::PI/180)*[System.Numerics.Matrix4x4]::CreateRotationY($ry*[math]::PI/180); $q }
$rows=@()
$sets=@{EnvironmentMapPoints=$m.Regions.EnvironmentMapPoints;EnvironmentMapEffectBoxes=$m.Regions.EnvironmentMapEffectBoxes;Unk00s=$m.Regions.Unk00s;Unk1=$m.Regions.Unk1}
foreach($k in $sets.Keys){ foreach($r in $sets[$k]){
  $pos=$r.Position; $rot=$r.Rotation; $sh=$r.Shape
  $dx=$px-$pos.X;$dy=$py-$pos.Y;$dz=$pz-$pos.Z; $dist=[math]::Sqrt($dx*$dx+$dy*$dy+$dz*$dz)
  $o=[ordered]@{set=$k;name=$r.Name;shape=$(if($sh){$sh.Type.ToString()}else{"none"});x=$pos.X;y=$pos.Y;z=$pos.Z;rx=$rot.X;ry=$rot.Y;rz=$rot.Z;dist=$dist;
    ID=$r.ID;EventEntityID=$r.EventEntityID;ActivationPartName=$r.ActivationPartName;DrawGroup=$r.DrawGroup;Unk2=$r.Unk2;Unk3=$r.Unk3;Unk4=$r.Unk4;HasTypeData=$r.HasTypeData}
  if($k -eq 'EnvironmentMapPoints'){ $o.UnkFlags=$r.UnkFlags }
  if($k -eq 'EnvironmentMapEffectBoxes'){ $o.UnkT00=$r.UnkT00;$o.UnkT04=$r.UnkT04;$o.UnkT08=$r.UnkT08;$o.UnkT0A=$r.UnkT0A }
  if($sh){foreach($pp in $sh.PSObject.Properties){ if($pp.Name -ne 'Type'){ $o['shape_'+$pp.Name]=$pp.Value } }}
  foreach($pp in $r.GetType().GetProperties()){ if($pp.Name -notin $o.Keys -and $pp.Name -notin 'Shape','Position','Rotation'){ $o['x_'+$pp.Name]=$pp.GetValue($r) } }
  # local coordinates of P in the region frame (inverse of rotation about the position)
  $R=Rot $rot.X $rot.Y $rot.Z; $inv=[System.Numerics.Matrix4x4]::Identity; [void][System.Numerics.Matrix4x4]::Invert($R,[ref]$inv)
  $lv=[System.Numerics.Vector3]::Transform([System.Numerics.Vector3]::new([float]$dx,[float]$dy,[float]$dz),$inv)
  $o.local_x=$lv.X;$o.local_y=$lv.Y;$o.local_z=$lv.Z
  if($sh -and $sh.Type.ToString() -eq 'Box'){
    $hw=$sh.Width/2;$hd=$sh.Depth/2;$h=$sh.Height
    $o.in_box_centered=([math]::Abs($lv.X) -le $hw -and [math]::Abs($lv.Y) -le $h/2 -and [math]::Abs($lv.Z) -le $hd)
    $o.in_box_base_up=([math]::Abs($lv.X) -le $hw -and $lv.Y -ge 0 -and $lv.Y -le $h -and [math]::Abs($lv.Z) -le $hd)
  }
  $rows+=[pscustomobject]$o } }
$rows=$rows|sort dist
$keys=[Collections.Generic.List[string]]::new(); foreach($r in $rows){ foreach($pp in $r.PSObject.Properties){ if(-not $keys.Contains($pp.Name)){$keys.Add($pp.Name)} } }
$l=[Collections.Generic.List[string]]::new(); $l.Add($keys -join "`t")
foreach($r in $rows){ $l.Add((($keys|%{ $v=$r.$_; if($v -is [double] -or $v -is [float]){$v.ToString('R')}else{[string]$v} }) -join "`t")) }
[IO.File]::WriteAllLines($Out,$l,[Text.UTF8Encoding]::new($false)); $l.Count



