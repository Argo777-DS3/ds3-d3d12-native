# I-0139 (ROADMAP workstream 6): the tour's bonfire rows. A copy of I-0132's Run-R11cTour.ps1 travel loop (D-0217: its measure
# differs: the original travels to the same bonfire with the same look sweep, so each row has its native and original pictures from
# one arrival). For each row « label=tabX,rowY » (Eta's Travel page, pilot units; sheets/zones-bonfires.md gives them): the native
# travel (Run-AlphaCast -Continue -BonfirePages -TravelPress, the arrival's look sweep, the bonfire kept as a hash-recorded test save
# `eta-i139-<label>`), then the original's (-BootstrapMode Reference, same press and sweep, nothing kept), then the native journal's
# summary (I-0132's Get-R11cJournal.py) into the log. One process; -NotBefore HH:mm (same day); the ASUS by its key; a row is skipped
# when DarkSoulsIII already runs. D-0337 (Thomas, 2026-12-05): every run through Run-AlphaCast -Borderless (the native borderless at
# the screen's mode, the original in a window of that size with its frame taken off): the shots hold the client from their top-left
# corner (client.json), so the readers of the earlier rows (the client at 8, 31) refuse these runs (scripts/client_box.py).
# -RowsFile (12.1 step 4): the rows from a file, one « label=tabX,rowY » a line (a [string[]] with commas does not pass pwsh -File);
# -Rows or -RowsFile, not both. A row may end with « @x,y,z » (12.1 D-0339, a place no bonfire stands in: the Grand Archives' halls): after the
# travel the player is placed there (Run-AlphaCast -Teleport, the MSB's frame, held through teleported.png at 12 s and the whole sweep: 12 + n (s + 3)
# + 5 seconds, each turn's look and shot processes about 2.5 s over its s, measured on i149-t4cbr1 and t4gacr1; a row refused when the sweep, the film and the teleport pass what the run's 600 s leave after the start, the travel and the arrival) and the
# look sweep runs after it (-LookSweepAfter: teleported.png, after-<i>-<s>.png) instead of before, its three first fields only (Run-AlphaCast's
# -LookSweepAfter takes a fourth, a vertical look, which this runner does not pass); the original's run the same; no save kept on such a row (it would hold the teleported spot, not the bonfire).
# -Film s (12.1 D-0339, Thomas 2026-12-06 asks whether the grains move): after the sweep the camera stays where the sweep left it and
# Run-AlphaCast films s seconds of it (-HoldSeconds s -VideoHold: hold.mp4), each run of each row; a teleport row's hold covers it (+ s + 8).
param([Parameter(Mandatory)][ValidatePattern('^[a-z0-9-]+$')][string]$Prefix,[Parameter(Mandatory)][string]$BuildFolder,
    [string[]]$Rows=@(),[string]$RowsFile='',[string]$NotBefore='',[string]$Log='',[string]$Screen='1920x1080@60',
    [string]$NativeFlags='test-no-ai,world-pictures,rt-scene,rt-fail-magenta',[string]$ReferenceFlags='test-no-ai',[switch]$NoReference,[switch]$NoKeep,
    [ValidateRange(20,180)][int]$ArriveSeconds=45,[string]$LookSweep='4,-300,2',[ValidateRange(0,30)][int]$Film=0)
$ErrorActionPreference='Stop'
if([bool]$Rows.Count -eq [bool]$RowsFile){ throw 'Run-I139Tour: -Rows or -RowsFile, one of them' }
if($RowsFile){ $Rows=@(Get-Content -LiteralPath $RowsFile | ForEach-Object { $_.Trim() } | Where-Object { $_ -and -not $_.StartsWith('#') }) }
$Rows=@($Rows | ForEach-Object { $_ -split ' ' } | Where-Object { $_ })
$repo=Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$cast="$repo/investigations/I-0066-independent-native-startup/Run-AlphaCast.ps1";$seconds=600   # each run's -Seconds
$reader="$repo/investigations/I-0132-rt-optimisation-zones/Get-R11cJournal.py"
$eta='C:\Users\User\.ds3-i0039-backups\shebang-zones-eta-m40-20261014-095203\DS30000.sl2';$etaHash='1E905EF8842655C605E175F574BCA5D2B46D1011E8E473142E1577A09FE24EB4'
$say={param($t) if($Log){"$t" | Add-Content $Log}else{"$t"}}
try{
    $device=(& "$repo/scripts/Get-Screens.ps1" -Key $Screen).device
    if(-not $device){throw "no $Screen screen"}
    $env:DS3_PILOT_SCREEN=$device;& $say "$(Get-Date -Format HH:mm:ss) screen $device"
    if($NotBefore){$at=[datetime]::ParseExact($NotBefore,'HH:mm',$null);while((Get-Date) -lt $at){Start-Sleep 5}}
    foreach($row in $Rows){ $label,$press=$row -split '=',2
        $spot='';if($press -match '^([0-9]{3,4},[0-9]{3})@(-?[0-9]{1,4}(\.[0-9])?),(-?[0-9]{1,4}(\.[0-9])?),(-?[0-9]{1,4}(\.[0-9])?)$'){$press=$Matches[1];$spot="$($Matches[2]) $($Matches[4]) $($Matches[6])"}
        if($label -notmatch '^[a-z0-9-]+$' -or $press -notmatch '^[0-9]{3,4},[0-9]{3}$'){& $say "$row refused: label=tabX,rowY[@x,y,z]";continue}
        $p=@($press -split ',');$tp="$($p[0]),191;400,$($p[1])"
        $modes=@('Native');if(-not $NoReference){$modes+='Reference'}
        foreach($mode in $modes){
            if(Get-Process DarkSoulsIII -ErrorAction SilentlyContinue){& $say "$label $mode skipped: DarkSoulsIII already runs";continue}
            $run="$Prefix-$label-$(if($mode -eq 'Native'){'nat'}else{'orig'})";& $say "$(Get-Date -Format HH:mm:ss) $run"
            $castArgs=@{RunName=$run;BootstrapMode=$mode;SaveCopy=$eta;SaveCopySha256=$etaHash;Continue=$true;BonfirePages=$true;TravelPress=$tp
                ArriveSeconds=$ArriveSeconds;StaySeconds=10;LookSweep=$LookSweep;Casts=0;Seconds=$seconds;BuildFolder=$BuildFolder;Borderless=$true}
            if($Film){$castArgs.HoldSeconds=$Film;$castArgs.VideoHold=$true}
            # The run's budget (its fix review's M1): after the game's load (up to 180 s), the bonfire and the travel (about 20), -ArriveSeconds and the stay (10), 15 s of margin, what is left of
            # -Seconds holds the sweep (n (s + 3)), the film (+ 8) and a teleport's 17; a row asking more is refused before any launch.
            $v=@($LookSweep -split ',');$after=$(if($LookSweep){[int]$v[0]*([int]$v[2]+3)}else{0})+$(if($Film){$Film+8}else{0})+$(if($spot){17}else{0});$budget=$seconds-(180+20+$ArriveSeconds+10+15)
            if($after -gt $budget){& $say "$row refused: the sweep, the film and the teleport ask $after s, the run's $seconds s leave $budget";continue}
            if($spot){$hold=12+5+$(if($LookSweep){[int]$v[0]*([int]$v[2]+3)}else{0})+$(if($Film){$Film+8}else{0})
                $castArgs.LookSweep='';$castArgs.Teleport="$spot $hold";$castArgs.TeleportWait=12;if($LookSweep){$castArgs.LookSweepAfter=($v[0..2] -join ',')}}
            if($mode -ne 'Native' -and $ReferenceFlags){$castArgs.EffectFlags=$ReferenceFlags}; if($mode -eq 'Native'){$castArgs.EffectFlags=$NativeFlags;if(-not $NoKeep -and -not $spot){$castArgs.KeepSaveLabel="eta-i139-$label"}}
            & $cast @castArgs *>&1 | ForEach-Object { & $say "$_" }
            $folder="$repo/evidence/I-0066/artifacts/$run"
            if($mode -eq 'Native' -and (Test-Path -LiteralPath $folder)){
                $rec="$folder/kept-saves.jsonl"
                if(Test-Path -LiteralPath $rec){$r=Get-Content -LiteralPath $rec | Select-Object -Last 1 | ConvertFrom-Json;& $say "$label kept $(Split-Path -Leaf (Split-Path -Parent $r.copy)) $($r.sha256)"}
                & python -I $reader $folder 2>&1 | ForEach-Object { & $say "  $_" } } } }
}catch{& $say "ERROR $_"}
finally{& $say "END $(Get-Date -Format HH:mm:ss)"}
