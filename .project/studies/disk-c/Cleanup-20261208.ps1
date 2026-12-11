# One-off cleanup approved by Thomas on 2026-12-08 05:22 Paris (« J'approuve tout sauf pour ER qui reste dans C/, j'approuve aussi
# les suppressions effectuées par toi »), items 4, 5, 7 and 13 of .project/studies/disk-c/REPORT.md. Without -Apply it only counts.
#  4: in build folders (ds3-build.marker) whose newest file is older than 7 days, only the binaries (.dll .exe .pdb .obj .lib .ilk
#     .exp .dxil .cso and the generated *.dxil.h); reports, journals, JSON, text and pictures stay. Never the launcher's build, a
#     folder with keep.txt (itself or above), listed in _maintenance/rotation-keep.txt, or named i66-*, i100-tr7-night, original,
#     reference.
#  5: I-0140\t48\build-a and I-0140\t47\pix, PIX captures only (.wpix); their other files stay.
#  7: the NVIDIA driver's shader cache, %LOCALAPPDATA%\NVIDIA\DXCache (rebuilt by the driver).
# 13: %TEMP%\eryhkzxj (a Windows SDK installer's extraction, 2026-11-20).
# Item 4 also skips I-0140\t48* (item 5's). Store deletions are written to _maintenance/cleanup-20261208.jsonl. Stops if Dark Souls
# III or a compiler runs. This is the second version: the first, not kept, lacked the « removed meanwhile » skip and stopped after
# 5,342 files of item 4 when the concurrent rotation removed a folder it was reading (EVIDENCE-RETENTION disk_cleanup_20261208).
param([switch]$Apply)
$ErrorActionPreference='Stop'
[Diagnostics.Process]::GetCurrentProcess().PriorityClass='Idle'
$ev='C:\Users\User\Desktop\DS3_evidences'
function Busy{ [bool](Get-Process DarkSoulsIII,cl,link -ErrorAction SilentlyContinue) }
if(Busy){throw 'Dark Souls III or a compiler is running: nothing done'}
$log=Join-Path $ev '_maintenance\cleanup-20261208.jsonl'
$opt=[IO.EnumerationOptions]::new();$opt.RecurseSubdirectories=$true;$opt.IgnoreInaccessible=$true;$opt.AttributesToSkip=[IO.FileAttributes]::ReparsePoint
$keepLines=@(Get-Content -LiteralPath (Join-Path $ev '_maintenance\rotation-keep.txt') -ErrorAction SilentlyContinue | Where-Object { $_ -notmatch '^\s*(#|$)' } | ForEach-Object { ($_.Trim().Trim('"').Replace('/','\') -replace '^.*?(^|\\)(evidence|DS3_evidences)\\','').TrimEnd('\') })
$bin='.dll','.exe','.pdb','.obj','.lib','.ilk','.exp','.dxil','.cso'
$limit=(Get-Date).AddDays(-7)
$sum=@{}; $cnt=@{}; $failed=0
function Drop([IO.FileInfo]$f,[string]$item,[bool]$store){
    if($Apply){ try{ [IO.File]::Delete($f.FullName) }catch{ $script:failed++; return }
        if($store){ Add-Content -LiteralPath $log -Encoding utf8 -Value (@{date=(Get-Date).ToString('o');item=$item;path=$f.FullName.Substring($ev.Length+1);bytes=$f.Length;last_write=$f.LastWriteTime.ToString('o')} | ConvertTo-Json -Compress) } }
    $script:sum[$item]+=$f.Length; $script:cnt[$item]++ }
# 4
$launcher=Join-Path $ev 'I-0066\artifacts\game-bootstrap-build'
$builds=@([IO.DirectoryInfo]::new($ev).EnumerateFiles('ds3-build.marker',$opt) | ForEach-Object { $_.Directory })
foreach($b in $builds){
    $rel=$b.FullName.Substring($ev.Length+1)
    if($b.FullName -ieq $launcher -or $rel -like 'I-0140\t48*' -or $rel -match '(^|\\)(i66-[^\\]*|i100-tr7-night)(\\|$)|original|reference'){continue}
    if(@($keepLines | Where-Object { $rel -ieq $_ -or $rel.StartsWith($_+'\',[StringComparison]::OrdinalIgnoreCase) -or $_.StartsWith($rel+'\',[StringComparison]::OrdinalIgnoreCase) }).Count){continue}
    $p=$b; $kept=$false; while($p -and $p.FullName.Length -gt $ev.Length){ if(Test-Path -LiteralPath (Join-Path $p.FullName 'keep.txt')){$kept=$true;break}; $p=$p.Parent }
    if($kept -or @(Get-ChildItem -LiteralPath $b.FullName -Recurse -Filter keep.txt -File -ErrorAction SilentlyContinue).Count){continue}
    if(-not $b.Exists -or -not (Test-Path -LiteralPath $b.FullName)){continue}   # removed meanwhile (the rotation)
    try{ $files=@($b.EnumerateFiles('*',$opt)) }catch{ continue }
    if(($files | Measure-Object LastWriteTime -Maximum).Maximum -ge $limit){continue}
    if(Busy){throw 'Dark Souls III or a compiler started: stopped'}
    foreach($f in $files){ if($bin -contains $f.Extension.ToLowerInvariant() -or $f.Name -like '*.dxil.h'){ Drop $f '4-old-build-binaries' $true } } }
# 5
foreach($d in 'I-0140\t48\build-a','I-0140\t47\pix'){ $p=Join-Path $ev $d; if(-not (Test-Path -LiteralPath $p)){continue}
    foreach($f in [IO.DirectoryInfo]::new($p).EnumerateFiles('*.wpix',$opt)){ Drop $f '5-i140-pix-captures' $true } }
# 7, 13
foreach($pair in @(@("$env:LOCALAPPDATA\NVIDIA\DXCache",'7-nvidia-dxcache'),@("$env:TEMP\eryhkzxj",'13-sdk-installer-temp'))){
    if(-not (Test-Path -LiteralPath $pair[0])){continue}
    foreach($f in [IO.DirectoryInfo]::new($pair[0]).EnumerateFiles('*',$opt)){ Drop $f $pair[1] $false }
    if($Apply -and $pair[1] -like '13-*'){ Get-ChildItem -LiteralPath $pair[0] -Directory -Recurse -Force | Sort-Object {$_.FullName.Length} -Descending | Where-Object {-not (Get-ChildItem -LiteralPath $_.FullName -Force)} | Remove-Item -Force -ErrorAction SilentlyContinue
        if(-not (Get-ChildItem -LiteralPath $pair[0] -Force)){Remove-Item -LiteralPath $pair[0] -Force -ErrorAction SilentlyContinue} } }
foreach($k in ($sum.Keys | Sort-Object)){ Write-Output ("{0} {1}: {2} files, {3:N1} GB" -f $(if($Apply){'Deleted'}else{'Would delete'}),$k,$cnt[$k],($sum[$k]/1GB)) }
if($failed){ Write-Output "$failed files could not be deleted (in use or locked), left" }
Write-Output ("C: free {0:N1} GB" -f ([IO.DriveInfo]::new('C:\').AvailableFreeSpace/1GB))
