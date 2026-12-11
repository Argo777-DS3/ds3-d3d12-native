# I-0140 tranche 44's witness (Thomas, 2026-11-25: the wheel dead on our Advanced page; back from the desktop, the click that gives
# the game its window back read as a game input). One process, Eta's m40 zone save (-Continue at Firelink) through Run-AlphaCast
# (offline, restored by hash), the ASUS by default:
#   <prefix>-wheel: the fix; Esc, System, the Graphics tab, Down five times, E (the Advanced page), the wheel over the list (1 down,
#     3 down, 20 down, 2 up, 20 up, a still after each), Esc three times (Run-I138HdrMenu -Runs wheel's steps); then Regain-Click's
#     -Cycles returns from the desktop once the options steps are over (rows native_input_latch_observer, native_rekindled_graphics
#     « wheel », native_input_regain; stills regain-<cycle>-<ms>.jpg: the stamina bar shows an attack or not).
#   <prefix>-regain: the fix; the returns from the desktop alone (no options steps).
#   <prefix>-control: no-input-focus-fix.flag (the focus fix off, the regain gate with it); the returns from the desktop alone.
# Regain-Click starts hidden when DarkSoulsIII's process appears and runs its cycles 3 s after Run-AlphaCast writes its last still
# (the wheel run's last options step, the control's ingame.png), inside -HoldSeconds (the game kept open; three cycles take about 50 s).
param([Parameter(Mandatory)][ValidatePattern('^[a-z0-9-]+$')][string]$Prefix,[Parameter(Mandatory)][string]$BuildFolder,[Parameter(Mandatory)][string]$Log,
    [string]$Screen='1920x1080@60',[string[]]$Runs=@('wheel','control'),[int]$Cycles=3,[int]$HoldSeconds=90,[string]$NotBefore='')   # -NotBefore HH:mm: the announced start (as Run-I138HdrMenu)
$ErrorActionPreference='Stop'
$Runs=@($Runs | ForEach-Object { $_ -split ',' } | Where-Object { $_ })
$repo=Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$cast="$repo/investigations/I-0066-independent-native-startup/Run-AlphaCast.ps1";$regain="$PSScriptRoot/Regain-Click.ps1"
$eta='C:\Users\User\.ds3-i0039-backups\shebang-zones-eta-m40-20261014-095203\DS30000.sl2';$etaHash='1E905EF8842655C605E175F574BCA5D2B46D1011E8E473142E1577A09FE24EB4'
$wheelSteps='k:27;c:518,390;c:683,192;k:40;k:40;k:40;k:40;k:40;k:69;w:700,420,-1;w:700,420,-3;w:700,420,-20;w:700,420,2;w:700,420,20;k:27;k:27;k:27'
$say={param($t) "$t" | Add-Content -LiteralPath $Log}
try{
    $device=(& "$repo/scripts/Get-Screens.ps1" -Key $Screen).device
    if(-not $device){throw "no $Screen screen"}
    $env:DS3_PILOT_SCREEN=$device;& $say "$(Get-Date -Format HH:mm:ss) screen $device"
    if($NotBefore){$at=[datetime]::ParseExact($NotBefore,'HH:mm',$null);while((Get-Date) -lt $at){Start-Sleep 5}}
    foreach($run in $Runs){
        if(Get-Process DarkSoulsIII -ErrorAction SilentlyContinue){& $say "$run skipped: DarkSoulsIII already runs";continue}
        $name="$Prefix-$run";& $say "$(Get-Date -Format HH:mm:ss) $name"
        $castArgs=@{RunName=$name;BootstrapMode='Native';SaveCopy=$eta;SaveCopySha256=$etaHash;Continue=$true;Casts=0;BuildFolder=$BuildFolder;HoldSeconds=$HoldSeconds}
        switch($run){
            'wheel'{$castArgs.EffectFlags='test-no-ai';$castArgs.OptionsSteps=$wheelSteps;$castArgs.Seconds=420;$after="options-step-$(@($wheelSteps -split ';').Count).png"}
            'regain'{$castArgs.EffectFlags='test-no-ai';$castArgs.Seconds=300;$after='ingame.png'}   # the returns alone, the fix on
            'control'{$castArgs.EffectFlags='test-no-ai,no-input-focus-fix';$castArgs.Seconds=300;$after='ingame.png'}
            default{throw "unknown run $run"} }
        $afterPath=Join-Path $repo "evidence/I-0066/artifacts/$name/$after"   # Run-AlphaCast's last still before its -HoldSeconds
        $shots=Join-Path (Split-Path -Parent $Log) "$name-regain";$rlog=Join-Path (Split-Path -Parent $Log) "$name-regain.log"
        # The companion: waits for the game's process (two minutes at most), then Regain-Click (hidden, D-0199; its own log).
        $wait="`$t=0;while(-not (Get-Process DarkSoulsIII -ErrorAction SilentlyContinue) -and `$t -lt 240){Start-Sleep -Milliseconds 500;`$t++};if(`$t -lt 240){try{& '$regain' -DelaySeconds 3 -Cycles $Cycles -Log '$rlog' -ShotDir '$shots' -AfterFile '$afterPath'}catch{Add-Content -LiteralPath '$rlog' -Value `"companion ERROR `$_`"}}else{Add-Content -LiteralPath '$rlog' -Value 'no game process'}"
        $companion=Start-Process pwsh -ArgumentList @('-NoProfile','-EncodedCommand',[Convert]::ToBase64String([Text.Encoding]::Unicode.GetBytes($wait))) -WindowStyle Hidden -PassThru   # encoded: its quotes and spaces kept
        try{& $cast @castArgs *>&1 | ForEach-Object { & $say "$_" }}
        finally{[void]$companion.WaitForExit(3000);if(-not $companion.HasExited){Stop-Process -Id $companion.Id -Force -ErrorAction SilentlyContinue;& $say "$name companion stopped"}} }
}catch{& $say "ERROR $_"}
finally{& $say "SERIES-END $(Get-Date -Format HH:mm:ss)"}
