# I-0146 (ROADMAP workstream 7 step 1): the DLC arrivals filmed in both modes. I-0139's Run-I139Tour.ps1 travel loop (Eta's
# Travel page, Run-AlphaCast -Continue -BonfirePages -TravelPress), with -VideoTravel (the warp, the load and the arrival filmed into
# travel.mp4), no look sweep unless -LookSweep and no save kept. For each row « label=tabX,rowY »: the native travel, then
# the original's (-BootstrapMode Reference). Both modes log player_hit_change and game_step_resumed (the native with
# update-observe.flag), the native native_rt_arrival with its tick_ms. One process; the ASUS by its key; a row is skipped when
# DarkSoulsIII already runs.
param([Parameter(Mandatory)][ValidatePattern('^[a-z0-9-]+$')][string]$Prefix,[Parameter(Mandatory)][string]$BuildFolder,
    [Parameter(Mandatory)][string[]]$Rows,[string]$Log='',[string]$Screen='1920x1080@60',
    [string]$NativeFlags='test-no-ai,rt-scene,rt-fail-magenta,update-observe',[string]$ReferenceFlags='test-no-ai',[switch]$NoReference,
    [ValidateRange(15,120)][int]$ArriveSeconds=30,[ValidateRange(10,60)][int]$VideoFps=30,[ValidatePattern('^([0-9]{1,2},-?[0-9]{1,4},[0-9]{1,2})?$')][string]$LookSweep='')
$ErrorActionPreference='Stop'
$Rows=@($Rows | ForEach-Object { $_ -split ' ' } | Where-Object { $_ })
$repo=Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$cast="$repo/investigations/I-0066-independent-native-startup/Run-AlphaCast.ps1"
$eta='C:\Users\User\.ds3-i0039-backups\shebang-zones-eta-m40-20261014-095203\DS30000.sl2';$etaHash='1E905EF8842655C605E175F574BCA5D2B46D1011E8E473142E1577A09FE24EB4'
$say={param($t) if($Log){"$t" | Add-Content $Log}else{"$t"}}
try{
    $device=(& "$repo/scripts/Get-Screens.ps1" -Key $Screen).device
    if(-not $device){throw "no $Screen screen"}
    $env:DS3_PILOT_SCREEN=$device;& $say "$(Get-Date -Format HH:mm:ss) screen $device"
    foreach($row in $Rows){ $label,$press=$row -split '=',2
        if($label -notmatch '^[a-z0-9-]+$' -or $press -notmatch '^[0-9]{3,4},[0-9]{3}$'){& $say "$row refused: label=tabX,rowY";continue}
        $p=@($press -split ',');$tp="$($p[0]),191;400,$($p[1])"
        $modes=@('Native');if(-not $NoReference){$modes+='Reference'}
        foreach($mode in $modes){
            if(Get-Process DarkSoulsIII -ErrorAction SilentlyContinue){& $say "$label $mode skipped: DarkSoulsIII already runs";continue}
            $run="$Prefix-$label-$(if($mode -eq 'Native'){'nat'}else{'orig'})";& $say "$(Get-Date -Format HH:mm:ss) $run"
            $castArgs=@{RunName=$run;BootstrapMode=$mode;SaveCopy=$eta;SaveCopySha256=$etaHash;Continue=$true;BonfirePages=$true;TravelPress=$tp
                ArriveSeconds=$ArriveSeconds;StaySeconds=5;Casts=0;Seconds=400;BuildFolder=$BuildFolder;VideoTravel=$true;VideoFps=$VideoFps}
            if($LookSweep){$castArgs.LookSweep=$LookSweep}   # the camera's turns after the arrival (Run-AlphaCast's sweep-<i>-<s>.png)
            $castArgs.EffectFlags=if($mode -eq 'Native'){$NativeFlags}else{$ReferenceFlags}
            & $cast @castArgs *>&1 | ForEach-Object { & $say "$_" }
            $folder="$repo/evidence/I-0066/artifacts/$run"
            if(Test-Path -LiteralPath "$folder/startup.jsonl"){
                Select-String -LiteralPath "$folder/startup.jsonl" -Pattern '"event":"(player_hit_change|game_step_resumed|native_rt_arrival)"' |
                    ForEach-Object { & $say "  $($_.Line)" } } } }
}catch{& $say "ERROR $_"}
finally{& $say "END $(Get-Date -Format HH:mm:ss)"}
