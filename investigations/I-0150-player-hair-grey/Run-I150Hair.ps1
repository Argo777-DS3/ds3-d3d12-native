# I-0150 (the player's hair grey natively at the Road of Sacrifices, Thomas 2026-12-09 04:25): one process a run, the ASUS (the native
# borderless since D-0337, the original in a window of that size, its frame taken off), offline, no measure, each run restored by hash;
# the AI frozen, the character where the Road's save leaves it (-Continue), a hold of 20 s with a shot every 10 s, then the camera turned
# half a turn (-LookSweep 1,2000,3: the face in view). Arms (H1, the forward hair's ambient from the traced probe):
#   orig   the original (Reference)
#   rt     the native default (the RT level), rt-probe-observe (a diagnostic: the hair's traced and DS3's rows, nothing drawn differently)
#   rtnp   the same with no-rt-probes (DS3's own rows for the forward rows: the traced probe's share)
#   pt     the PT level with the integrator (lane B's switch arm: the hair grey-white on its sheet), rt-probe-observe
#   ptnp   the same with no-rt-probes
#   (code arms, -Arms only: the build's test flags named in the RESULT)
# Checks after every run (D-0116): the clean summary row and the save's restoration; a fault stops the chain.
param([Parameter(Mandatory)][string]$Build,[Parameter(Mandatory)][ValidatePattern('^[a-z0-9]+$')][string]$Tag,[string]$Arms='orig,rt,rtnp,pt,ptnp',
    [string]$Extra='',[ValidatePattern('^([0-9]{2}:[0-9]{2})?$')][string]$StartAt='',[switch]$DryRun)
$ErrorActionPreference='Stop'
$runner=Join-Path $PSScriptRoot '../I-0066-independent-native-startup/Run-AlphaCast.ps1'
$log='C:/Users/User/Desktop/DS3_evidences/I-0150/runs.log'
$save='C:\Users\User\.ds3-i0039-backups\eta-i139-z16-road-of-sacrifices-20261112-204340\DS30000.sl2'
$hash='0FE2C1D29E1A459BE101A4883F795AEFB03DEA713DCAE4C3797A85B375411C0D'
$pt='dlss-dlaa,rt-pt,rt-fill-traced,rt-cover-shadowed,rt-path,rt-path-single,rt-path-ds3-specular'   # Run-I149T7.ps1's pt arm; dlss-dlaa as Run-R7aGi adds it (the PT level runs only under RR: run a1's pt arms lacked it and ran RT frames)
$armTable=@{orig=@('Reference','');rt=@('Native','rt-probe-observe');rtnp=@('Native','rt-probe-observe,no-rt-probes')
    pt=@('Native',"$pt,rt-probe-observe");ptnp=@('Native',"$pt,rt-probe-observe,no-rt-probes")}
# -Extra 'name=flags;name2=flags2': further native arms (a code arm's test flags), each with rt-probe-observe.
if($Extra){foreach($e in $Extra.Split(';')){$k,$v=$e.Split('=',2);if($k -notmatch '^[a-z0-9]+$' -or $v -notmatch '^[a-z0-9,-]+$'){throw "bad -Extra arm $e"};if($armTable.ContainsKey($k)){throw "-Extra cannot redefine the arm $k"};$armTable[$k]=@('Native',"$v,rt-probe-observe")}}
$say={param($t) "$t" | Add-Content $log}
$code=99
try{
    if(-not (Test-Path -LiteralPath "$Build/D3D12")){ throw "no build at $Build" }
    if((Get-FileHash -LiteralPath $save -Algorithm SHA256).Hash -ne $hash){ throw "the Road's save copy's hash differs" }
    $plan=@($Arms.Split(',') | ForEach-Object { if(-not $armTable.ContainsKey($_)){ throw "unknown arm $_" }; $_ })
    foreach($k in $plan){ $run="i150-$Tag-$k"
        if(Test-Path -LiteralPath "C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$run"){ throw "$run already has an evidence folder" } }
    if($DryRun){ foreach($k in $plan){ Write-Output "i150-$Tag-$k $($armTable[$k][0]) [test-freeze-ai,$($armTable[$k][1])]" }; $code=0; return }
    if($StartAt){ $at=[DateTime]::ParseExact($StartAt,'HH:mm',$null); while((Get-Date) -lt $at){ Start-Sleep -Seconds 5 } }   # the announced start (local time)
    $env:DS3_PILOT_SCREEN=(& (Join-Path $PSScriptRoot '../../scripts/Get-Screens.ps1') -Key '1920x1080@60').device
    foreach($k in $plan){ $run="i150-$Tag-$k"
        if(Get-Process DarkSoulsIII -ErrorAction SilentlyContinue){ throw "DarkSoulsIII already runs before $run" }
        $flags=(@('test-freeze-ai')+@($armTable[$k][1].Split(',') | Where-Object { $_ })) -join ','
        $a=@{RunName=$run;BootstrapMode=$armTable[$k][0];EffectFlags=$flags;SaveCopy=$save;SaveCopySha256=$hash;Continue=$true;Casts=0;Seconds=300
            HoldSeconds=20;HoldShotEvery=10;LookSweep='1,2000,3';Borderless=$true;BuildFolder=$Build}
        & $say "START $(Get-Date -Format HH:mm:ss) $run $($armTable[$k][0]) [$flags]"
        $lines=@(& $runner @a *>&1 | ForEach-Object { & $say "$_"; "$_" })
        & $say "DONE $(Get-Date -Format HH:mm:ss) $run"
        if(-not ($lines -match '"faults":0,"crash_kind":"none"')){ throw "${run}: no clean summary row, the chain stops" }
        if(-not ($lines -match '^restoration ok: True')){ throw "${run}: the save's restoration not confirmed, the chain stops" }
        if(-not ($lines -match '"exit":0,')){ throw "${run}: the summary's exit is not 0, the chain stops" }
        $journal="C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$run/startup.jsonl"
        if($armTable[$k][0] -eq 'Native' -and -not ($lines -match '"native":true')){ throw "${run}: not a native run, the chain stops" }
        if($armTable[$k][1] -match 'rt-path' -and -not (Select-String -LiteralPath $journal -Pattern '"native_rt_path_state".*"frames":[1-9]' -Quiet)){ throw "${run}: the integrator drew no frame, the chain stops" }
        if($lines -match '^input -Action look .* failed \(exit'){ throw "${run}: a look input failed, the chain stops" } }
    $code=0
}catch{ & $say "THROW $_"; Write-Output "THROW $_" }
finally{ & $say "END $(Get-Date -Format HH:mm:ss) EXIT $code"; Write-Output "EXIT $code" }
