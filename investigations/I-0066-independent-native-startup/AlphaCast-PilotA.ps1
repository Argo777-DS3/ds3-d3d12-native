# D-0343 split: Run-AlphaCast.ps1's the pilot's first part (the title, the load, the menus, the casts, the views), dot-sourced in its scope (2026-12-07): its parameters, variables and state are the runner's; never run alone.
    $deadline=(Get-Date).AddSeconds(120); while(-not (Test-Path -LiteralPath $trace) -and (Get-Date) -lt $deadline -and $job.State -eq 'Running'){ Start-Sleep 2 }
    # I-0113 tranche 10 (2026-11-01: a run opened on the OLED, the primary screen, while Thomas used it): with DS3_PILOT_SCREEN the
    # window is first placed on that screen (Pilot-Game -Action place), whose clicks and shots Pilot-Game then takes relative to it.
    if($env:DS3_PILOT_SCREEN){ pwsh -NoProfile -File "$d/Pilot-Game.ps1" -Action place 2>&1 | Select-Object -Last 1;if($LASTEXITCODE){ throw 'the game window could not be placed on its screen' } }
    # D-0337 (Thomas, 2026-12-05 03:43): the original's caption and frame taken off once placed, its client the screen as the native's
    # (a failure closes the game: its step review's L2). Then, in both modes, the client read at the start (client-start.json, the
    # same line as client.json at the end): the readers refuse a run whose two differ (a frame put back by the game in between, its
    # step review's M1) and take a run with either one as the new layout (its H1: an unframed run that lost client.json).
    if($Borderless -and -not $borderlessNative){ pwsh -NoProfile -File "$d/Pilot-Game.ps1" -Action unframe 2>&1 | Select-Object -Last 1
        if($LASTEXITCODE){ pwsh -NoProfile -File "$d/Pilot-Game.ps1" -Action close 2>&1 | Select-Object -Last 1; $closed=if($LASTEXITCODE){"the close failed (exit $LASTEXITCODE)"}else{'the close posted'}; throw "the original's frame could not be taken off ($closed)" } }
    if($Borderless){ try{ $client=pwsh -NoProfile -File "$d/Pilot-Game.ps1" -Action client 2>&1 | Select-Object -Last 1
        if($LASTEXITCODE){ throw "Pilot-Game exit $LASTEXITCODE`: $client" }; $parsed="$client" | ConvertFrom-Json
        if($null -eq $parsed.client -or $null -eq $parsed.screen){ throw "no client or screen in: $client" }
        Set-Content -LiteralPath "$o/client-start.json" -Value "$client" -Encoding utf8NoBOM; "client at the start $client" }catch{ "client-start.json not written: $_" } }
    # The same notices at the same places in both modes (Reference2032, Native2033); presses of -PressMs (native frames are slower).
    # I-0132 R12e: -VideoTitle from FromSoftware's logo (3.5 s before the title: r12e-film2 started 2 s into the title, past the fade-in)
    if($VideoTitle){ $deadline=(Get-Date).AddSeconds(240); while(-not (Seen '"name":"05_900_Logo_FromSoft"') -and (Get-Date) -lt $deadline){ Start-Sleep -Milliseconds 250 }
        Start-Recorder 'title.mp4' (120+$TitleHoldSeconds+8*@($TitleSteps -split ';' | Where-Object { $_ }).Count) }
    $deadline=(Get-Date).AddSeconds(240); while(-not (Seen '"name":"05_000_Title"') -and (Get-Date) -lt $deadline){ Start-Sleep 1 }
    # Each notice closes with a menu_window_close row: press its OK until it closed (the first press can come before it is up).
    function Closed{ if(-not (Test-Path -LiteralPath $trace)){return 0}; @(Select-String -LiteralPath $trace -Pattern '"event":"menu_window_close"').Count }
    Start-Sleep 8; $base=Closed; if(-not $Borderless){ P '-Action','click','-X','600','-Y','15' }; Start-Sleep 1; P '-Action','shot','-Path',"$o/notice-1.png"
    for($k=0;$k -lt 6 -and (Closed) -lt $base+1;$k++){ P '-Action','press','-X','648','-Y','427','-Ms',"$PressMs"; Start-Sleep 4 }; P '-Action','shot','-Path',"$o/notice-2.png"   # "Unable to connect" OK
    for($k=0;$k -lt 6 -and (Closed) -lt $base+2;$k++){ P '-Action','press','-X','648','-Y',"$OfflineOkY",'-Ms',"$PressMs"; Start-Sleep 4 }; P '-Action','shot','-Path',"$o/title.png"   # "Starting in offline mode" OK
    if($TitleHoldSeconds -gt 0){ Start-Sleep $TitleHoldSeconds; P '-Action','shot','-Path',"$o/title-held.png" }
    if($TitleSteps){ $i=0; foreach($step in $TitleSteps -split ';'){ if(-not (Alive)){ break }; $i++; $v=$step.Substring(2)
        if($step[0] -eq 'c'){ $xy=$v -split ','; P '-Action','press','-X',$xy[0],'-Y',$xy[1],'-Ms',"$PressMs" }else{ P '-Action','key','-Vk',$v }
        if($LASTEXITCODE){ "title step $i failed" }   # I-0144 12.1's sixth step review (M2): a runner can refuse the run on it
        Start-Sleep 4; P '-Action','shot','-Path',"$o/title-step-$i.png" } }
    $loaded='"title_step_state".*"state":4,'
    # -Continue (D-0193): the save's last played character (Continue, 648 525) instead of Load Game's first row (Alpha in the zone saves).
    if($VideoTitle -and $Continue){ Stop-Recorder; $script:recorder=$null;$script:recorderReported=$false }   # the second step review's L3
    if($Continue){ for($k=1;$k -le 4 -and -not (Seen $loaded);$k++){ P '-Action','press','-X','648','-Y','525','-Ms',"$PressMs"
        $until=(Get-Date).AddSeconds(25); while(-not (Seen $loaded) -and (Get-Date) -lt $until){ Start-Sleep 1 } } }
    else{ for($k=0;$k -lt 4 -and -not (Seen '"name":"05_010_ProfileSelect"');$k++){ P '-Action','press','-X','648','-Y','555','-Ms',"$PressMs"; Start-Sleep 6 }; Start-Sleep 9 }   # Load Game
    if(-not $Continue){ P '-Action','shot','-Path',"$o/list.png"
    if($VideoTitle){ Stop-Recorder; $script:recorder=$null;$script:recorderReported=$false }
    P '-Action','wheel','-X','648','-Y','300','-Notches','3'; if($LASTEXITCODE){ "load wheel failed" }; Start-Sleep 2 }
    for($k=1;$k -le 4 -and -not $Continue -and -not (Seen $loaded);$k++){
        P '-Action','press','-X','648','-Y','182','-Ms',"$PressMs"; Start-Sleep 4; P '-Action','shot','-Path',"$o/confirm-$k.png"
        P '-Action','press','-X','500','-Y','427','-Ms',"$PressMs"; $until=(Get-Date).AddSeconds(20); while(-not (Seen $loaded) -and (Get-Date) -lt $until){ Start-Sleep 1 } }
    "loaded=$(Seen $loaded)"
    Start-Sleep 45; P '-Action','shot','-Path',"$o/ingame.png"
    # I-0140 tranche 28 (Thomas, 2026-11-21: a measure of the portrait, not the eye): the Quit Game pane's mean luma, chroma and
    # saturation (ffmpeg signalstats YAVG, UAVG, VAVG, SATAVG) over its fixed rectangle 510x250 at (987, 437) of a 1920x1080 shot of
    # the ASUS window (title bar included: the pane of i140-t27b-thomas-orig/quit-load-1.png), one line per shot in both modes; a shot
    # of another size (another window or DPI) is not measured, nor one ffmpeg could not read (its step review's M3, L7).
    function PortraitStats([string]$png){ $ff=(Get-Command ffmpeg -ErrorAction SilentlyContinue).Source
        if(-not $ff -or -not (Test-Path -LiteralPath $png)){ "portrait $([IO.Path]::GetFileName($png)): not measured (no ffmpeg or no shot)"; return }
        $probe=Join-Path (Split-Path $ff) 'ffprobe.exe'   # the shot's size (the pilot's shots are JPEG data under a .png name)
        if(-not (Test-Path -LiteralPath $probe)){ "portrait $([IO.Path]::GetFileName($png)): not measured (no ffprobe beside ffmpeg)"; return }
        $size="$(& $probe -v error -select_streams v:0 -show_entries stream=width,height -of csv=p=0 $png 2>$null)"
        $parts=@($size.Trim() -split ',')+@('',''); $w=$parts[0]; $hh=$parts[1]
        if($w -ne 1920 -or $hh -ne 1080){ "portrait $([IO.Path]::GetFileName($png)): not measured (a ${w}x$hh shot, the rectangle is the 1920x1080 window's)"; return }
        $m=@{}; foreach($l in (& $ff -hide_banner -loglevel error -i $png -vf 'crop=510:250:987:437,signalstats,metadata=print:file=-' -f null - 2>$null)){
            if($l -match 'lavfi\.signalstats\.(YAVG|UAVG|VAVG|SATAVG)=([0-9.]+)'){ $m[$Matches[1]]=$Matches[2] } }
        if($m.Count -lt 4){ "portrait $([IO.Path]::GetFileName($png)): not measured (ffmpeg gave no statistics)"; return }
        "portrait $([IO.Path]::GetFileName($png)): yavg $($m.YAVG) uavg $($m.UAVG) vavg $($m.VAVG) satavg $($m.SATAVG)" }
    function QuitPortrait([string]$when,[switch]$Named){ if(-not (Alive)){return}; P '-Action','key','-Vk','27'; Start-Sleep 4; P '-Action','click','-X','518','-Y','390'; if($Named){ Start-Sleep 2; ArmNamed; Start-Sleep 3 }else{ Start-Sleep 5 }
        P '-Action','click','-X','743','-Y','192'; Start-Sleep 4; P '-Action','shot','-Path',"$o/quit-$when-1.png"; Start-Sleep 4; P '-Action','shot','-Path',"$o/quit-$when-2.png"; PortraitStats "$o/quit-$when-1.png"; PortraitStats "$o/quit-$when-2.png"
        # I-0113 tranche 27: three Esc, not two: after two the in-game menu stayed open, so every second opening of -QuitPortraitTimes
        # closed it instead (its shots show the world: i113-t26-quit-delta-native, i113-t27-quit-delta-native openings 2, 4, 6, and the original's open2).
        P '-Action','key','-Vk','27'; Start-Sleep 3; P '-Action','key','-Vk','27'; Start-Sleep 3; P '-Action','key','-Vk','27'; Start-Sleep 3 }
    # Tranche 33: -QuitPortraitNamed arms the named oracle for the last opening only, between the System click and the tab's (the
    # module re-reads the file every 2 s; the final review's M1: armed 3 s before the Esc, the face's 24,000 draws were spent on the
    # world before the tab opened; 2 s after the System click, 3 s before the tab's: step review L2). New-Item refuses an existing file (another session's is never overwritten, L5).
    function ArmNamed(){ $named=Join-Path $buildDir 'hide-texture.txt'
        try{ New-Item -ItemType File -Path $named -Value $QuitPortraitNamed -ErrorAction Stop | Out-Null; $script:namedPath=$named }
        catch{ 'hide-texture.txt already in the build folder: -QuitPortraitNamed skipped' } }
    function NamedOpening([string]$when){ if(-not $QuitPortraitNamed){ QuitPortrait $when; return }
        try{ QuitPortrait $when -Named } finally { if($script:namedPath){ Remove-Item -LiteralPath $script:namedPath -Force -ErrorAction SilentlyContinue
            if(-not (Test-Path -LiteralPath $script:namedPath)){ $script:namedPath='' } } } }   # a failed delete left to the outer finally (step review L1)
    if($QuitPortrait){ if($QuitPortraitTimes -eq 1){ NamedOpening 'load' }else{ QuitPortrait 'load' }
        for($q=2;$q -le $QuitPortraitTimes -and (Alive);$q++){ if($q -eq $QuitPortraitTimes){ NamedOpening "open$q" }else{ QuitPortrait "open$q" } } }
    # -StatusView: Esc (the menu opened: -QuitPortrait's three Esc leave it closed), the Status icon (394, 390, LIVE-RUN-NOTES), the
    # page's 02_070_Status first-advance row awaited (15 s at most). The row's own tick (GetTickCount64, the module's clock) is the page's
    # moment in both modes (D-0299): the shots are scheduled 4, 8 and 12 s after it (status-1.png, status-2.png, status-switch.png,
    # -StatusSwitchVk pressed before the last), each taken at its target tick (ShotAt, below), and each line names the shot's capture
    # tick (Pilot-Game's, read right after the screen copy, the same clock) minus the row's, with the copy's start, the target and
    # late (the process ready only after the target); compare pairs by the copy's start. No row at the first opening: no shot (the page's moment unknown; a reopening's: below). The switch key pressed again after its
    # shot (the prompt toggles, INFERRED), then one Esc (it closes the whole in-game menu; a second one opens it again:
    # i140-t30-thomas-nat/status-closed.png) and a shot of the world (status-closed.png). A new 02_000_IngameTop first-advance row
    # within 3 s of that Esc means it opened the menu again (each opening of the t30 journals added one): said, and one more Esc.
    # Not detected: a menu left open with no new row (a sub-view that took the Esc; -StatusSwitchVk 0 presses no key), and a reopening
    # whose row is not written (the module writes one per new movie address, up to 256: a reused address or a full set writes
    # none) or comes after 3 s. The same limits can hide the Status row (then « the page's moment unknown »; a reopening's: below).
    function FirstAdvanceTicks([string]$page){ if(-not (Test-Path -LiteralPath $trace)){ return @() }
        @(Select-String -LiteralPath $trace -Pattern """event"":""ui_movie_first_advance"".*""name"":""$page""" -Raw | ForEach-Object { if($_ -match '"tick":(\d+)'){ [int64]$Matches[1] } }) }
    # I-0140 tranche 38 (tranche 37's shots 0.6 to 1.2 s after their target: Pilot-Game's own start came between the schedule and the
    # copy): ShotAt starts Pilot-Game 2.5 s before the target tick and the shot waits inside it for that tick (-AtTick), so the copy
    # starts at the target or within a few ms of it; a process ready only after the target says so (late, ms). The line names the
    # capture tick (after the copy), the copy's start and the target, each from the timing tick. A target not reached in 25 s is
    # said and not shot (its step review's M2), as a game gone before the copy (« gone », no picture).
    function ShotAt([string]$path,[int64]$at,[int64]$from,[string]$fromName){ $cap=(Get-Date).AddSeconds(25)
        while([Environment]::TickCount64 -lt $at-2500 -and (Get-Date) -lt $cap -and (Alive)){ Start-Sleep -Milliseconds 50 }
        if(-not (Alive)){ return 'game gone' }
        if([Environment]::TickCount64 -lt $at-2500){ return "no shot: the target $fromName +$($at-$from) ms not near in 25 s" }
        $line="$(pwsh -NoProfile -File "$d/Pilot-Game.ps1" -Action shot -Path $path -AtTick $at 2>&1)"
        if($line -match '^gone '){ return 'game gone' }
        if($line -match 'tick=(\d+) t0=(\d+) at=\d+ ready=(\d+) late=(\d+)'){ $tick=[int64]$Matches[1]; $t0=[int64]$Matches[2]; "capture tick $tick, $fromName +$($tick-$from) ms (copy from +$($t0-$from) ms, target +$($at-$from) ms, ready +$([int64]$Matches[3]-$from) ms, late $($Matches[4]) ms)" }else{ "no capture tick (Pilot-Game: $($line -replace '\x1b\[[0-9;]*m',''))" } }
    # A reopening (-StatusViewTimes) whose page writes no new row (a reused movie address, above) is shot on the same schedule from the
    # wait's end (15 s after its click), the page not confirmed open: never for a comparison (D-0299 wants the page's own moment). A pass
    # without a row ends the reopenings (the menu's state after it is not known: its Esc could close the menu instead of opening it).
    # -StatusBlurToggle: menu-shadow-hard.now present (hard) or absent (blurred), said with the runner's tick (TickCount64, the module's clock).
    $script:hardPath=[IO.Path]::Combine($buildDir,'menu-shadow-hard.now')
    # The step review's L2: the state said is the file's after the action, and a state not reached stops the run (its finally cleans up).
    function SetHard([bool]$hard,[string]$what){ if($hard){ Set-Content -LiteralPath $script:hardPath -Value 'I-0140 t37' -Encoding ascii }else{ Remove-Item -LiteralPath $script:hardPath -Force -ErrorAction SilentlyContinue }
        $now=Test-Path -LiteralPath $script:hardPath; "$($what): $(if($BootstrapMode -ne 'Native'){'no effect in Reference,'}else{"self-shadow $(if($now){'hard'}else{'blurred'})"}) (file $(if($now){'present'}else{'absent'}), tick $([Environment]::TickCount64))"
        if($now -ne $hard){ throw "menu-shadow-hard.now not $(if($hard){'written'}else{'removed'})" } }
    for($pass=1;$StatusView -and $pass -le $StatusViewTimes -and (Alive);$pass++){ $stem=$(if($pass -eq 1){'status'}else{"status$pass"})
        if($StatusBlurToggle){ SetHard ($pass % 2 -eq 0) "$stem opening" }
        $before=@(FirstAdvanceTicks '02_070_Status').Count; P '-Action','key','-Vk','27'; Start-Sleep 4; $click=[Environment]::TickCount64; if(Alive){ P '-Action','click','-X','394','-Y','390' }
        $until=(Get-Date).AddSeconds(15); while((Get-Date) -lt $until -and (Alive) -and @(FirstAdvanceTicks '02_070_Status').Count -le $before){ Start-Sleep -Milliseconds 400 }
        $rowTicks=@(FirstAdvanceTicks '02_070_Status'); $switched=$false; $row=$null; $timedFrom='row'
        if(-not (Alive)){ "$($stem) page: game gone" }
        elseif($rowTicks.Count -gt $before){ $row=$rowTicks[-1]; "$($stem) page row tick $row" }
        elseif($pass -gt 1){ $row=[Environment]::TickCount64; $timedFrom='wait end'; "$($stem) page row not seen in 15 s: shots timed from the wait's end (click +$($row-$click) ms), the page not confirmed open, not for a comparison" }
        else{ $timedFrom='none'; "status page row not seen in 15 s: no shot (the page's moment unknown)" }
        if($null -ne $row){
            foreach($s in @(@("$stem-1",4000),@("$stem-2",8000),@("$stem-switch",12000))){ if(-not (Alive)){ 'game gone'; break }
                if($s[0] -eq "$stem-switch"){ if(-not $StatusSwitchVk){ break }; $k0=[Environment]::TickCount64; P '-Action','key','-Vk',"$StatusSwitchVk"; $switched=$true
                    "status switch key $($stem): Pilot-Game started at $timedFrom +$($k0-$row) ms, returned at +$([Environment]::TickCount64-$row) ms (the menu views open with it; I-0140 tranche 38's final review M3)" }
                $said=ShotAt "$o/$($s[0]).png" ($row+$s[1]) $row $timedFrom
                if($said -eq 'game gone'){ 'game gone'; break }; "status shot $($s[0]): $said" } }
        # The final review's M1: the switchflip shot on the page's row clock too (16 s after the row, at least 1 s after the flip).
        if($switched -and $StatusBlurToggle -and (Alive)){ SetHard ($pass % 2 -ne 0) "$stem flip"; $flipped=[Environment]::TickCount64
            $said=ShotAt "$o/$stem-switchflip.png" ([Math]::Max($row+16000,$flipped+1000)) $row $timedFrom; "status shot $stem-switchflip: $said" }
        if($switched -and (Alive)){ P '-Action','key','-Vk',"$StatusSwitchVk"; Start-Sleep 2 }
        if(Alive){ $tops=@(FirstAdvanceTicks '02_000_IngameTop').Count; P '-Action','key','-Vk','27'; Start-Sleep 3
            if(@(FirstAdvanceTicks '02_000_IngameTop').Count -gt $tops -and (Alive)){ 'status close: the Esc opened the menu again (a new 02_000_IngameTop row): one more Esc'; P '-Action','key','-Vk','27'; Start-Sleep 3 }
            if(Alive){ P '-Action','shot','-Path',"$o/$stem-closed.png" } }
        if($timedFrom -ne 'row' -and $pass -lt $StatusViewTimes -and (Alive)){ 'status reopenings stopped: a pass without its row'; break } }
    if($StatusBlurToggle){ SetHard $false 'status openings done' }   # the step review's L1: the later steps (portraits) blurred as in play
    if($LeaveBonfire -and (Alive)){ $tops=@(FirstAdvanceTicks '02_000_IngameTop').Count; P '-Action','key','-Vk','27'; Start-Sleep 4
        if(@(FirstAdvanceTicks '02_000_IngameTop').Count -gt $tops -and (Alive)){ 'leave bonfire: the Esc opened the in-game menu (a new 02_000_IngameTop row): one more Esc'; P '-Action','key','-Vk','27'; Start-Sleep 3 }
        else{ 'leave bonfire: Esc pressed, no in-game menu row' }
        if(Alive){ P '-Action','hold','-Vk','90','-Ms','1500'; Start-Sleep 2 }
        P '-Action','shot','-Path',"$o/left.png" }
    if($GiveItems -and (Alive)){ P '-Action','hold','-Vk','118','-Ms','500'; Start-Sleep 5; for($k=0;$k -lt $GiveConfirms -and (Alive);$k++){ P '-Action','hold','-Vk','69','-Ms','200'; Start-Sleep 2 }; Start-Sleep $GiveSeconds; P '-Action','shot','-Path',"$o/given.png" }
    # I-0100 tranche 2 (a zone save's character at its bonfire, the far lighting native against original): -LookSweep without
    # -TravelPress (or with -SweepBefore, before the travel too: pre-<i>-<s>.png) turns the camera where the character loaded.
    if($LookSweep -and (-not $TravelPress -or $SweepBefore)){ $v=$LookSweep -split ','; $stem=$(if($TravelPress){'pre'}else{'sweep'}); for($i=1;$i -le [int]$v[0] -and (Alive);$i++){ P '-Action','look','-X',$v[1],'-Y',$(if($v.Count -gt 3 -and $i -eq 1){$v[3]}else{'0'})
        for($s=1;$s -le [int]$v[2];$s++){ Start-Sleep 1; P '-Action','shot','-Path',"$o/$stem-$i-$s.png" } } }
    # -TalkKeeper (menu tests CL5): from Alpha's spot at the Firelink bonfire, the camera turned to the Fire Keeper (look 250 then -90), three
    # seconds forward (AZERTY Z), talk (E), screenshots of her first lines (talk-<s>.png).
    # -SetFlag "id value" (menu tests R5): the module sets that event flag on the game thread (witness-flag.txt); flag 20 runs the ending
    # chain and the credits; screenshots -FlagShots seconds after (flag-<s>.png).
    # I-0139 (the tour's cutscenes): several flags « id value;id value », each written once the module has taken the one before (up to 20 s).
    if($SetFlag){ $file=Join-Path $buildDir 'witness-flag.txt'; $flagList=@($SetFlag -split ';' | Where-Object { $_.Trim() })
        foreach($one in $flagList[0..($flagList.Count-2)]){ if($flagList.Count -lt 2){ break }; Set-Content -LiteralPath $file -Value $one.Trim() -NoNewline -Encoding ascii
            $w=0; while((Test-Path -LiteralPath $file) -and $w -lt 40 -and (Alive)){ Start-Sleep -Milliseconds 500; $w++ }; if(Test-Path -LiteralPath $file){ "flag $one not taken" } }
        Set-Content -LiteralPath $file -Value $flagList[-1].Trim() -NoNewline -Encoding ascii; $t0=Get-Date
        foreach($s in $FlagShots){ $wait=$s-((Get-Date)-$t0).TotalSeconds; if($wait -gt 0){ Start-Sleep -Seconds ([int]$wait) }; if(-not (Alive)){ 'game gone'; break }; P '-Action','shot','-Path',"$o/flag-$s.png" }
        if(Test-Path -LiteralPath $file){ Remove-Item -LiteralPath $file -Force; 'flag file not taken' } }
    # -BonfirePages (menu audit): rest at the bonfire (E) with eight screenshots in a row while sitting down (sit-<k>.png, about one
    # every 0.7 s: the brown haze of Native2092 hold-33), the bonfire menu, then Travel (its map images).
    # -ApproachMs (I-0100 tranche 2: Gamma loads a step behind the Anor Londo bonfire): forward (AZERTY Z) for that time first.
    if($BonfirePages){ if($ApproachMs){ P '-Action','hold','-Vk','90','-Ms',"$ApproachMs"; Start-Sleep 1 }
        if($ApproachKeys){ foreach($step in $ApproachKeys -split ';'){ $v=$step -split ','; P '-Action','hold','-Vk',$v[0],'-Ms',$v[1]; Start-Sleep 1 }; P '-Action','shot','-Path',"$o/approach.png" }; P '-Action','hold','-Vk','69','-Ms','200'; foreach($s in 1..8){ P '-Action','shot','-Path',"$o/sit-$s.png" }; Start-Sleep 2; P '-Action','shot','-Path',"$o/bonfire.png"
        P '-Action','press','-X','328','-Y','206','-Ms',"$PressMs"; Start-Sleep 6; P '-Action','shot','-Path',"$o/travel.png"; Start-Sleep 4; P '-Action','shot','-Path',"$o/travel-2.png" }
    # Optimisation review (Thomas, 2026-10-19: Cathedral of the Deep, never witnessed): -TravelPress "x,y;x,y" presses in the travel
    # list (pilot units) 4 s apart with a shot after each (go-<k>.png), then -ArriveSeconds for the load and arrive.png, then
    # -StaySeconds before closing.
    if($TravelPress){ $k=0; if($VideoTravel){ Start-Recorder 'travel.mp4' ($ArriveSeconds+4*@($TravelPress -split ';').Count+20) }
        foreach($xy in $TravelPress -split ';'){ $k++; $v=$xy -split ','; P '-Action','press','-X',$v[0],'-Y',$v[1],'-Ms',"$PressMs"; Start-Sleep 4; P '-Action','shot','-Path',"$o/go-$k.png" }
        Start-Sleep $ArriveSeconds; if(Alive){ P '-Action','shot','-Path',"$o/arrive.png" }
        if($VideoTravel){ Stop-Recorder; $script:recorder=$null;$script:recorderReported=$false }
        for($t=0;$t -lt $StaySeconds -and (Alive);$t+=5){ Start-Sleep 5 }; if(Alive){ P '-Action','shot','-Path',"$o/stay.png" }
        # I-0141 tranche 2 (Thomas, 2026-11-14: the Great Belfry's bell): -SetFlagAfterTravel "id value;id value" sets event flags once
        # arrived (witness-flag.txt, each written once the module has taken the one before), so that an event of the loaded zone that
        # waits for a flag runs as in play; the shots after it are -LookSweep's. Needs -TravelPress (said below when it is missing). The
        # module does not take the file while a cutscene plays (i141-t2b: « not taken » under Archdragon Peak's ceremony scene, which
        # the game had started itself: its bell event sets the flag again at the load).
        if($SetFlagAfterTravel -and (Alive)){ $file=Join-Path $buildDir 'witness-flag.txt'
            foreach($one in @($SetFlagAfterTravel -split ';' | Where-Object { $_.Trim() })){ Set-Content -LiteralPath $file -Value $one.Trim() -NoNewline -Encoding ascii
                $w=0; while((Test-Path -LiteralPath $file) -and $w -lt 40 -and (Alive)){ Start-Sleep -Milliseconds 500; $w++ }
                if(Test-Path -LiteralPath $file){ Remove-Item -LiteralPath $file -Force; "flag $one not taken" } } }
        # -LookSweep "n,dx,seconds[,dy]" (D-0193, distant enemies; I-0144 tranche 6: dy, the camera's pitch with the first turn alone, negative up; 2000 units « about half a turn » by tranche 6's reading, superseded by i144-br4's ring below (about 1.4 turns); i144-br4's ring: 1440 units a turn, OBSERVED once (six looks of 240 brought step 14 back to step 8's view); Pilot-Game moves whole 20-unit chunks): n camera turns of dx mouse units, each held `seconds` with a shot every
        # second (sweep-<i>-<s>.png), after the arrival.
        if($LookSweep){ $v=$LookSweep -split ','; for($i=1;$i -le [int]$v[0] -and (Alive);$i++){ P '-Action','look','-X',$v[1],'-Y',$(if($v.Count -gt 3 -and $i -eq 1){$v[3]}else{'0'})
            for($s=1;$s -le [int]$v[2];$s++){ Start-Sleep 1; P '-Action','shot','-Path',"$o/sweep-$i-$s.png"
                if($SweepKeyAt -and $i -eq 1 -and $s -eq [int]($SweepKeyAt -split ',')[0]){ P '-Action','key','-Vk',($SweepKeyAt -split ',')[1] } } } }
        if($QuitPortrait){ QuitPortrait 'arrive' } }
