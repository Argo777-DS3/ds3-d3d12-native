param([Parameter(Mandatory)][string]$Old,[Parameter(Mandatory)][string]$New,[Parameter(Mandatory)][string]$Out,[string]$Cast='',[string]$Build='',[string]$MainBuild='')
# D-0343 (2026-12-07, lane A): a runner split into pieces against its former file: every value of its -Part set in -DryRun, the
# printed plan and the log compared, timestamps masked. Run both copies from mirror folders outside the repository whose
# Run-AlphaCast.ps1 (where each copy looks for it, or -Cast where the runner takes one) is a stub that throws, so that no dry run
# can ever launch the game (LIVE-RUN-NOTES, runner tests).
# -Build and -MainBuild real build folders let the build checks pass; the dry runs read the modules, never load them.
$ErrorActionPreference='Continue'
New-Item -ItemType Directory -Force $Out | Out-Null
$t=$null;$e=$null
$ast=[System.Management.Automation.Language.Parser]::ParseFile($Old,[ref]$t,[ref]$e)
$partParam=$ast.ParamBlock.Parameters | Where-Object { $_.Name.VariablePath.UserPath -eq 'Part' }
$set=($partParam.Attributes | Where-Object { $_.TypeName.Name -eq 'ValidateSet' }).PositionalArguments | ForEach-Object { $_.Value }
$fake=if($Build){ $Build }else{ Join-Path $Out 'no-build' }
# Its step review (L2): a runner without a -Part set compares nothing; each copy's Run-AlphaCast.ps1 (-Cast, or the I-0066 sibling of
# its folder) must be the stub that throws; a part where either copy failed (CAUGHT, a throw, EXIT 99) is no comparison.
if(-not @($set).Count){ throw "$Old has no -Part ValidateSet: nothing to compare" }
foreach($f in $Old,$New){ $stub=if($Cast){ $Cast }else{ Join-Path (Split-Path -Parent $f) '../I-0066-independent-native-startup/Run-AlphaCast.ps1' }
    if((Test-Path -LiteralPath $stub) -and ((Get-Item -LiteralPath $stub).Length -gt 2048 -or -not (Select-String -LiteralPath $stub -SimpleMatch -Pattern 'throw' -Quiet))){ throw "$stub is not a throwing stub: run the copies from mirror folders (head comment)" } }
$failed=0
$diff=0
foreach($part in $set){
    $res=@{}
    foreach($which in 'old','new'){
        $file=if($which -eq 'old'){ $Old }else{ $New }
        $log=Join-Path $Out "$part-$which.log"; Remove-Item $log -ErrorAction SilentlyContinue
        $a=@{Build=$fake;Log=$log;Part=$part;DryRun=$true;Prefix='dry-x'}
        if($Cast){ $a.Cast=$Cast }; if($MainBuild){ $a.MainBuild=$MainBuild }
        $o=@(try{ & $file @a 2>&1 | ForEach-Object { "$_" } }catch{ "CAUGHT $_" })
        $l=if(Test-Path $log){ Get-Content $log }else{ @() }
        $res[$which]=(@($o)+@('--log--')+@($l) | ForEach-Object { $_ -replace '\d\d:\d\d:\d\d','HH:MM:SS' }) -join "`n"
    }
    if(($res.old+"`n"+$res.new) -match 'CAUGHT |EXIT 99|Exception'){ $failed++; "FAILED $part (either copy failed: not compared)"; $res.old | Set-Content (Join-Path $Out "$part-old.txt"); $res.new | Set-Content (Join-Path $Out "$part-new.txt"); continue }
    if($res.old -ne $res.new){ $diff++; "DIFF $part"; $res.old | Set-Content (Join-Path $Out "$part-old.txt"); $res.new | Set-Content (Join-Path $Out "$part-new.txt") }
    else{ "same $part ($(($res.new -split "`n").Count) lines)" }
}
"PARTS $($set.Count) DIFF $diff FAILED $failed"
