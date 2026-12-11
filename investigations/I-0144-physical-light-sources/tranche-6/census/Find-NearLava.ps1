# I-0144 12.1 (the lava): the m38 MSB3 parts (enemies, collisions, objects, dummies) and regions within 45 m (horizontal) of the two lava planes the census found; read-only.
param([string]$Msb='C:/Users/User/Tools/DS3-Decompilation/gamedata-i0139/npcs-merchants/map_MapStudio_m38_00_00_00.msb.dcx')
Add-Type -Path 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
$inv=[Globalization.CultureInfo]::InvariantCulture
$m=[SoulsFormats.MSB3]::Read([IO.File]::ReadAllBytes($Msb))
$lava=@(@(254.8,-353.6,-863.7,'L1580'),@(100.7,-367.3,-848.3,'L1581'))
$rows=@()
foreach($kind in 'Enemies','Collisions','Objects','DummyEnemies'){
  foreach($p in $m.Parts.$kind){
    foreach($l in $lava){
      $dx=$p.Position.X-$l[0];$dz=$p.Position.Z-$l[2];$h=[math]::Sqrt($dx*$dx+$dz*$dz)
      if($h -lt 45){ $rows+=[string]::Format($inv,"{0}`t{1}`t{2}`t{3}`t{4:F1}`t{5:F2}`t{6:F2}`t{7:F2}`t{8:F1}",$l[3],$kind,$p.Name,$p.ModelName,$h,$p.Position.X,$p.Position.Y,$p.Position.Z,$p.Position.Y-$l[1]) } } } }
foreach($r in $m.Regions.GetEntries()){
  foreach($l in $lava){
    $dx=$r.Position.X-$l[0];$dz=$r.Position.Z-$l[2];$h=[math]::Sqrt($dx*$dx+$dz*$dz)
    if($h -lt 45){ $rows+=[string]::Format($inv,"{0}`tRegion:{1}`t{2}`t-`t{3:F1}`t{4:F2}`t{5:F2}`t{6:F2}`t{7:F1}",$l[3],$r.GetType().Name,$r.Name,$h,$r.Position.X,$r.Position.Y,$r.Position.Z,$r.Position.Y-$l[1]) } } }
$rows | Sort-Object
