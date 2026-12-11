# I-0144 emissive census: material scan of map piece containers (mapbnd.dcx). Read-only. Writes TSV: one row per material.
param([Parameter(Mandatory)][string]$MapDir,[Parameter(Mandatory)][string]$Out,[string]$Flag='lava|magma|yougan|yogan|crystal|kessho|suisho|emis|glow|溶岩|マグマ|結晶|水晶|クリスタル|発光|_em[._]|_em$')
$ErrorActionPreference='Stop'
Add-Type -Path 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
$ci=[Globalization.CultureInfo]::InvariantCulture
$sb=[Text.StringBuilder]::new(); [void]$sb.AppendLine("map`tbnd`tmodel`tmaterial`tmtd`ttextures`tflags`tbbmin`tbbmax")
$n=0;$fl=0;$errs=0
foreach($f in Get-ChildItem $MapDir -Filter *.mapbnd.dcx){
  $map=[regex]::Match($f.Name,'(m\d\d_\d\d_\d\d_\d\d)_m\d\d').Groups[1].Value
  $piece=[regex]::Match($f.Name,'_(\d+)\.mapbnd').Groups[1].Value
  try{ $b=[SoulsFormats.BND4]::Read([IO.File]::ReadAllBytes($f.FullName)) }catch{ $errs++; Write-Warning "$($f.Name): $_"; continue }
  foreach($e in $b.Files){ if($e.Name -notmatch '\.flver$'){continue}
    try{ $fv=[SoulsFormats.FLVER]::Read($e.Bytes) }catch{ $errs++; Write-Warning "$($f.Name) $($e.Name): $_"; continue }
    $fl++
    $bmin=$fv.Header.BoundingBoxMin; $bmax=$fv.Header.BoundingBoxMax
    foreach($m in $fv.Materials){ $n++
      $tex=($m.Params|ForEach-Object{ $k=$_.Param; $v=[string]$_.Value; $v=$v.Substring($v.LastIndexOfAny([char[]]'\/')+1); "$k=$v" }) -join ';'
      $all="$($m.Name) $($m.MTD) $tex"
      $hit=[regex]::Matches($all,$Flag,'IgnoreCase')|ForEach-Object{$_.Value.ToLowerInvariant()}|Sort-Object -Unique
      [void]$sb.AppendLine([string]::Format($ci,"{0}`t{1}`t{2}`t{3}`t{4}`t{5}`t{6}`t{7:F2},{8:F2},{9:F2}`t{10:F2},{11:F2},{12:F2}",$map,$piece,[IO.Path]::GetFileName($e.Name),$m.Name,$m.MTD,$tex,($hit -join ','),$bmin.X,$bmin.Y,$bmin.Z,$bmax.X,$bmax.Y,$bmax.Z))
    } } }
[IO.File]::WriteAllText($Out,$sb.ToString(),[Text.UTF8Encoding]::new($false))
"flvers=$fl materials=$n errors=$errs"
