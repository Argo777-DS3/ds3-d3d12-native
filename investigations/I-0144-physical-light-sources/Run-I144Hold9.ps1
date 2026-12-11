# I-0144 tranche 6's rest (I-0141's carried point: 32000010's hold 9, cut 5 frame 140.2, 126.4 on main's builds against the original's 149.5,
# where I-0141 tranche 35's natives stood at 166.8): which of workstream 12's defaults moved it. run-cs.ps1's clear part (32000010's ten clear
# holds p5 to p95, the world frozen, the sky's clock at 600, the ASUS 1920x1080 window, offline, Eta's save restored by hash), natively, one run
# an arm, each arm one default taken back by its test flag: the base, the traced fog (no-rt-fog), the cover (no-rt-cover-light), every
# local light casting (no-rt-local-all); the second series (`i144-h9b`): the sky's diffuse x2 (rt-sky-diffuse-x2), the original's sun casters
# (rt-sun-masked). The sun at D-0316's place (rt-sun-shaft) and the zones' turn taken back (no-rt-sun-zones) are refused: neither acts while a
# cutscene runs (10_options_and_passes.inc's CutsceneArea: `native_rt_sun_turn_applied` writes one change row, `reason` `cutscene`, `count` 0, at
# the cutscene's start and none through the holds; `native_rt_sun_shaft_state`, every 600 calls, `taken` false, `records_moved_total` 0 in i144-h9b-sunshaft; its step review's H1). No share variants. Every arm's folder is checked before the first launch; after each run the clean summary row (D-0116),
# the game's own close, every witness file taken, the ten holds shot, the restoration, the three defaults' startup rows (on in every arm but the
# arm's own, that one off and its row naming the arm's flag), the sky's scale row (2 in skyx2, absent elsewhere), the sun's casters row (masked in
# sunmasked, not elsewhere) and the zones' row (on in every arm) are checked, else the chain stops. -Arms takes a comma-separated string too (a pwsh -File launch passes one string).
# The third series (the caster's identity, 01_state.inc's NativeSunAddedNames and NativeSunAddedSkip): `names`, the base with
# rt-sun-added-names (a native_sun_added_model row per model and cut D-0316's rule adds, its box and the camera; at least one such row
# asked); `skip`, the same with rt-sun-added-skip.flag and rt-sun-added-skip.txt written beside the module from -Skip (model-name prefixes,
# comma-separated, at least one) before the launch and removed after it, at least one native_sun_added_skipped row asked (a model row not:
# the prefixes may cover every model the rule adds); the file is refused present before any arm.
# Since D-0330 (a view keyed on a cutscene file's area takes the original's sun casters; 32000010's is, its keys 232000010 in i144-h9c's
# journal) the arms sunmasked, names and skip are refused before anything else: with no share variant the base already has sunmasked's
# state in this cutscene, and D-0316's rule adds no caster in its view for names or skip to name (rows would come from views not keyed on
# the cutscene's area: play, and any walk around the cut's edges, not measured). Their series (h9b, h9c) ran on builds before D-0330;
# I-0144's tranche-6/storm/run-storm.ps1 (evidence) gives the rule back to the cutscene with the share variant 32768. Their code below
# is unreachable on every build (writing the skip file, the -Skip format check, the names row check, the sunmasked and skip halves of
# the rows' checks; git keeps their history), left to the runner's next change; -Skip is always refused.
param([Parameter(Mandatory)][string]$Build,[Parameter(Mandatory)][string]$Log,[Parameter(Mandatory)][string]$Prefix,
    [string[]]$Arms=@('base','nofog','nocover','nolocal'),[string[]]$Skip=@())
$ErrorActionPreference='Stop'
$cast=Join-Path $PSScriptRoot '../I-0066-independent-native-startup/Run-AlphaCast.ps1'
$eta='C:\Users\User\.ds3-i0039-backups\shebang-zones-eta-m40-20261014-095203\DS30000.sl2';$etaHash='1E905EF8842655C605E175F574BCA5D2B46D1011E8E473142E1577A09FE24EB4'
$flags=@{base='';nofog='no-rt-fog';nocover='no-rt-cover-light';nolocal='no-rt-local-all';skyx2='rt-sky-diffuse-x2';sunmasked='rt-sun-masked';names='rt-sun-added-names';skip='rt-sun-added-names,rt-sun-added-skip'}
$skipFile=Join-Path $Build 'rt-sun-added-skip.txt'
$rows=@{nofog='native_rt_fog';nocover='native_rt_cover_light';nolocal='native_rt_local_all'}   # each default's startup row, its first "on" the default's state
$inert=@{sunshaft='the sun at D-0316''s place (rt-sun-shaft) is not applied while a cutscene runs';nozones='the zones'' turn taken back (no-rt-sun-zones) is not applied while a cutscene runs'   # refused
    sunmasked='the original''s casters are 32000010''s default since D-0330';names='D-0316''s rule adds no caster in 32000010''s view since D-0330';skip='D-0316''s rule adds no caster in 32000010''s view since D-0330'}
$say={param($t) "$t" | Add-Content $Log}
$gl='ScreenMode=WINDOW;Resolution-WindowScreenWidth=1920;Resolution-WindowScreenHeight=1080'
$code=99
try{
    $Arms=@($Arms | ForEach-Object { $_ -split ',' } | ForEach-Object { $_.Trim() } | Where-Object { $_ })
    $Skip=@($Skip | ForEach-Object { $_ -split ',' } | ForEach-Object { $_.Trim() } | Where-Object { $_ })
    foreach($arm in $Arms){ if($inert.ContainsKey($arm)){ throw "arm $arm refused: $($inert[$arm]) (CutsceneArea, the header)" } }   # first (D-0330's second step review, L4)
    if($Skip.Count){ throw "-Skip goes with the skip arm, refused since D-0330 (the header)" }
    if(@($Skip | Where-Object { $_ -notmatch '^[!#-\[\]-~]{1,60}$' }).Count -or $Skip.Count -gt 16){ throw "a -Skip prefix is not 1 to 60 printable characters, or more than 16" }
    foreach($arm in $Arms){
        if(-not $flags.ContainsKey($arm)){ throw "unknown arm $arm" }
        if(Test-Path -LiteralPath "C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$Prefix-$arm"){ throw "$Prefix-$arm already has an evidence folder" } }
    foreach($arm in $Arms){ $run="$Prefix-$arm"
        if(Get-Process DarkSoulsIII -ErrorAction SilentlyContinue){throw "DarkSoulsIII already runs before $run"}
        foreach($t in @((Join-Path $Build 'test-tools.flag'),(Join-Path $Build 'test-revive.txt'),$skipFile)){ if(Test-Path -LiteralPath $t){ throw "$t present in the build" } }
        $a=@{SaveCopy=$eta;SaveCopySha256=$etaHash;Continue=$true;BonfirePages=$true;TravelPress='803,191;400,280';ArriveSeconds=45;StaySeconds=5
            Casts=0;Seconds=840;BuildFolder=$Build;GraphicsLevels=$gl;Cutscene='32000010';CutsceneHolds='30000 p5 p15 p25 p35 p45 p55 p65 p75 p85 p95';CutsceneHoldShotMs=2500}
        $a.RunName=$run;$a.BootstrapMode='Native';$a.EffectFlags=((@('test-no-ai','shaft-observe','hold-world-freeze','hold-sky-time')+@($flags[$arm] | Where-Object { $_ })) -join ',')
        & $say "START $(Get-Date -Format HH:mm:ss) $run Native [$($a.EffectFlags)] build $Build"
        try{ if($arm -eq 'skip'){ Set-Content -LiteralPath $skipFile -Value $Skip -Encoding ascii; & $say "SKIP FILE $($Skip -join ', ')" }
            $lines=@(& $cast @a *>&1 | ForEach-Object { & $say "$_"; "$_" }) }finally{ if(Test-Path -LiteralPath $skipFile){ Remove-Item -LiteralPath $skipFile } }
        & $say "DONE $(Get-Date -Format HH:mm:ss) $run"
        if(-not ($lines -match '"faults":0,"crash_kind":"none"')){ throw "$run`: no clean summary row, the chain stops" }
        if(-not ($lines -match '^\{"exit":0,.*"closed":0,')){ throw "$run`: the game did not close by itself (a non-zero exit or the controller's deadline close), the chain stops" }
        if($lines -match 'not taken'){ throw "$run`: a witness file was not taken ($(@($lines -match 'not taken') -join '; ')), the chain stops" }
        $tsv="C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$run/cutscene-holds.tsv"
        if(-not (Test-Path -LiteralPath $tsv) -or @(Get-Content -LiteralPath $tsv).Count -ne 10){ throw "$run`: cutscene-holds.tsv lacks its ten holds, the chain stops" }
        if(-not ($lines -match '^restoration ok: True')){ throw "$run`: the save's restoration not confirmed, the chain stops" }
        $journal="C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$run/startup.jsonl"
        foreach($k in $rows.Keys){ $row=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern "`"event`":`"$($rows[$k])`"" | Select-Object -First 1 | ForEach-Object { $_.Line | ConvertFrom-Json })
            $want=($k -ne $arm)
            if(-not $row.Count -or $row[0].on -ne $want){ throw "$run`: $($rows[$k]) on $(if($row.Count){ $row[0].on }else{ 'absent' }), $want wanted, the chain stops" }
            if(-not $want){ $raw=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern "`"event`":`"$($rows[$k])`"" | Select-Object -First 1 | ForEach-Object { $_.Line })
                if(-not $raw[0].Contains($flags[$k])){ throw "$run`: $($rows[$k]) off but its row does not name $($flags[$k]), the chain stops" } } }
        $first={param($ev) ,@(Select-String -LiteralPath $journal -SimpleMatch -Pattern "`"event`":`"$ev`"" | Select-Object -First 1 | ForEach-Object { $_.Line | ConvertFrom-Json })}
        $sky=& $first 'native_rt_sky_diffuse'
        if(($arm -eq 'skyx2') -ne [bool]($sky.Count -and $sky[0].scale -eq 2)){ throw "$run`: native_rt_sky_diffuse $(if($sky.Count){ "scale $($sky[0].scale)" }else{ 'absent' }), the arm $arm wants $(if($arm -eq 'skyx2'){ 'scale 2' }else{ 'none' }), the chain stops" }
        if($arm -ne 'skyx2' -and $sky.Count){ throw "$run`: native_rt_sky_diffuse present (scale $($sky[0].scale)) outside skyx2, the chain stops" }
        $cast_row=& $first 'native_sun_casters'
        if(-not $cast_row.Count -or $cast_row[0].masked -isnot [bool] -or $cast_row[0].masked -ne ($arm -eq 'sunmasked')){ throw "$run`: native_sun_casters masked $(if($cast_row.Count){ $cast_row[0].masked }else{ 'absent' }), $($arm -eq 'sunmasked') wanted, the chain stops" }
        $zones=& $first 'native_rt_sun_zones'
        if(-not $zones.Count -or $zones[0].on -ne $true){ throw "$run`: native_rt_sun_zones on $(if($zones.Count){ $zones[0].on }else{ 'absent' }), true wanted, the chain stops" }
        if($arm -eq 'names' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_sun_added_model"' -Quiet)){ throw "$run`: no native_sun_added_model row, the chain stops" }
        if(($arm -eq 'skip') -ne [bool](Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_sun_added_skipped"' -Quiet)){ throw "$run`: native_sun_added_skipped rows $(if($arm -eq 'skip'){ 'absent' }else{ 'present' }), the chain stops" }
        & $say "CHECK $run`: clean, restored, the defaults' rows as the arm wants" }
    $code=0
}catch{ & $say "THROW $_" }
finally{ & $say "END $(Get-Date -Format HH:mm:ss) EXIT $code"; Write-Output "EXIT $code" }
