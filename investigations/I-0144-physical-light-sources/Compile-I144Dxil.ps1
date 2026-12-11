param([Parameter(Mandatory)][string]$Root,[Parameter(Mandatory)][string]$OutDir,[string]$Shader='',[string]$BuildFolder='C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/build-s8f')
# I-0144 12.1 suite 9 (I-0149 T7's fog side): compiles every rt_reflect.hlsl entry the build script lists (its foreach list, parsed) to binary DXIL, the build's own flags, for a before/after comparison (Compare-I144DxilOps.py). dxc is the Windows SDK's 10.0.28000.0.
$ErrorActionPreference='Stop'
$dxc='C:/Program Files (x86)/Windows Kits/10/bin/10.0.28000.0/x64/dxc.exe'
$sharc='C:/Users/User/Tools/DS3-Decompilation/third-party/sharc-1.6.5.0/include'
$build=$BuildFolder   # a finished build's folder: its generated nrd/ and rtxdi/ headers
$script=Get-Content -Raw "$Root/native/frame/Build-GameBootstrap.ps1"
$m=[regex]::Match($script,"foreach\(\`$entry in @\((@\('vs_6_6','vs','rt_reflect_vs'.*?)\)\)\{",'Singleline')
if(-not $m.Success){throw 'entry list not found'}
$entries=[regex]::Matches($m.Groups[1].Value,"@\('([^']*)','([^']*)','([^']*)','([^']*)'\)") | ForEach-Object {,@($_.Groups[1].Value,$_.Groups[2].Value,$_.Groups[3].Value,$_.Groups[4].Value)}
$listed=[regex]::Matches($m.Groups[1].Value,[regex]::Escape('@(')).Count
if($entries.Count -ne $listed){throw "the entry list holds $listed entries, $($entries.Count) parsed (12.1 suite 11's review L3)"}
$nrd='C:/Users/User/Tools/DS3-Decompilation/third-party/nrd-4.17.3-download/NRD'
# 12.1 suite 11 (its step review L3): the headers checked before any work (build-s11a has neither: two programmes failed on NRDConfig.hlsli, the 36 others were written nowhere and no error said so); every programme checked after it
if(-not (Test-Path -LiteralPath "$build/rtxdi" -PathType Container) -or -not (Test-Path -LiteralPath "$build/nrd/NRDConfig.hlsli" -PathType Leaf)){throw "$build holds no rtxdi/ or nrd/NRDConfig.hlsli (take a build's cache folder)"}
$started=Get-Date
$rtxdi=(Get-ChildItem -LiteralPath "$build/rtxdi" -Directory -Recurse -Depth 3 | Where-Object Name -eq 'Include' | Select-Object -First 1).FullName
if(-not $rtxdi){throw "$build/rtxdi holds no Include folder"}
$src=if($Shader){$Shader}else{"$Root/native/renderer/shaders/rt_reflect.hlsl"}
New-Item -ItemType Directory -Force $OutDir | Out-Null
$fails=@($entries | ForEach-Object -ThrottleLimit 8 -Parallel {
    $e=$_;$defs=if($e[3]){$e[3] -split ' (?=-D)'}else{@()}
    $dxcArgs=@('-nologo','-T',$e[0],'-E',$e[1],'-O3','-enable-16bit-types')+($defs | ForEach-Object { $_ -split ' ',2 })+@('-I',$using:sharc,'-I',"$($using:nrd)/Shaders",'-I',"$($using:build)/nrd",'-I',$using:rtxdi,'-Qstrip_debug','-Qstrip_reflect','-Fo',"$($using:OutDir)/$($e[2]).dxil",$using:src)
    $o=& $using:dxc @dxcArgs 2>&1;if($LASTEXITCODE -ne 0){"FAIL $($e[2]): $($o -join ' ')"}})
$fails | ForEach-Object { $_ }   # the step review L7: a failed entry fails the script

$missing=@($entries | Where-Object { $f=Get-Item -LiteralPath "$OutDir/$($_[2]).dxil" -ErrorAction SilentlyContinue; -not $f -or $f.LastWriteTime -lt $started } | ForEach-Object { $_[2] })
if($missing.Count){"MISSING or not rewritten: $($missing -join ', ')"}
"$($entries.Count) entries -> $OutDir"
if($fails.Count -or $missing.Count){exit 1}
