# I-0144 suite 12 follow-up 2+3: every BTL light of the given file(s) with all fields, sorted by 3-D distance from P, flagged within 40 m; vertical distance to the lava plane and footprint test. Read-only.
param([Parameter(Mandatory)][string[]]$Btl,[Parameter(Mandatory)][string]$Out,[double[]]$Pt=@(112.0,-356.19,-856.0),[double]$Radius=40,[double]$LavaY=-367.268920898438,[double[]]$LavaPos=@(100.6724,-848.3417),[double]$LavaRotY=75.4,[double[]]$LavaHalf=@(18.260279,12.370104))
Add-Type -Path 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
[Threading.Thread]::CurrentThread.CurrentCulture=[Globalization.CultureInfo]::InvariantCulture
function Fmt($v){ if($v -is [System.Numerics.Vector3]){return "$($v.X),$($v.Y),$($v.Z)"}; if($v -is [System.Drawing.Color]){return "A=$($v.A) R=$($v.R) G=$($v.G) B=$($v.B)"}; if($v -is [float] -or $v -is [double]){return $v.ToString('R')}; return [string]$v }
$rows=@()
foreach($f in ($Btl -split ',')){ $b=[SoulsFormats.BTL]::Read([byte[]][IO.File]::ReadAllBytes($f)); $i=0
  foreach($l in $b.Lights){ $dx=$l.Position.X-$Pt[0];$dy=$l.Position.Y-$Pt[1];$dz=$l.Position.Z-$Pt[2]
    $h=[math]::Sqrt($dx*$dx+$dz*$dz); $d3=[math]::Sqrt($dx*$dx+$dy*$dy+$dz*$dz)
    # lava-local footprint: rotate (light - lava origin) by -rotY about Y
    $a=-$LavaRotY*[math]::PI/180; $ox=$l.Position.X-$LavaPos[0]; $oz=$l.Position.Z-$LavaPos[1]
    $lx=$ox*[math]::Cos($a)+$oz*[math]::Sin($a); $lz=-$ox*[math]::Sin($a)+$oz*[math]::Cos($a)
    $over=([math]::Abs($lx) -le $LavaHalf[0] -and [math]::Abs($lz) -le $LavaHalf[1])
    $o=[ordered]@{file=(Split-Path $f -Leaf);index=$i;dist3d=$d3;dist_horiz=$h;within_40m=($d3 -le $Radius);over_lava_footprint=$over;lava_local_x=$lx;lava_local_z=$lz;height_above_lava_y=($l.Position.Y-$LavaY)}
    foreach($pp in $l.PSObject.Properties){ $o[$pp.Name]=Fmt $pp.Value }
    $rows+=[pscustomobject]$o; $i++ } }
$rows=$rows|sort {[double]$_.dist3d}
$keys=@($rows[0].PSObject.Properties.Name); $L=[Collections.Generic.List[string]]::new(); $L.Add($keys -join "`t")
foreach($r in $rows){ $L.Add((($keys|%{ $v=$r.$_; if($v -is [double]){$v.ToString('R')}else{[string]$v} }) -join "`t")) }
[IO.File]::WriteAllLines($Out,$L,[Text.UTF8Encoding]::new($false)); $L.Count
