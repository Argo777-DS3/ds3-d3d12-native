# D-0343 split: Run-AlphaCast.ps1's the pilot's second part (the walks, the keys, the teleports, the holds, the films, the close), dot-sourced in its scope (2026-12-07): its parameters, variables and state are the runner's; never run alone.
    # -MenuTour (menu audit, MENU-TESTS-PREP 3.4 families 1, 2, 4): the in-game menu's Inventory, Status and System pages (Esc, the icon,
    # then one Esc: it closes the page and the menu together; I-0140 tranche 30: the second Esc of the runs before it opened the menu
    # again, so the next page's Esc closed it and its click fell on the world), then the Firelink bonfire, its menu and Attune Spell, last
    # (no key tried took the attunement list back: Esc, Backspace, a right click opens the command list; Reference2079-2082); a screenshot
    # each (tour-<page>.png). Positions in pilot units, measured on Reference/Native2066-2067 and the language runs: the menu icons at
    # y 390 (LIVE-RUN-NOTES: Equipment 263, then 329, 394, 460, 525; the earlier 323, 388, 518 hit the same icons); the bonfire
    # rows 33 apart from Travel at 207.
    if($MenuTour){ function Shot([string]$n){ Start-Sleep 5; if(Alive){ P '-Action','shot','-Path',"$o/tour-$n.png" } }
        foreach($page in @(@('inventory',329),@('status',394),@('system',525))){ if(-not (Alive)){ break }; P '-Action','key','-Vk','27'; Start-Sleep 4
            if(Alive){ P '-Action','click','-X',"$($page[1])",'-Y','390' }; Shot $page[0]; if(Alive){ P '-Action','key','-Vk','27'; Start-Sleep 3 } }
        if(Alive){ Shot 'closed'; P '-Action','hold','-Vk','69','-Ms','200'; Shot 'bonfire' }
        if(Alive){ P '-Action','press','-X','328','-Y','240','-Ms',"$PressMs"; Shot 'attune' } }
    # -OptionsTour (menu audit, MENU-TESTS-PREP 3.4 family 2): Esc, System (Game Options, 02_040), then each tab icon of its row at
    # y 192 (pilot units are screen pixels; the eight icons 60 apart from the first at 323, Reference2085), a screenshot each (options-<k>.png).
    if($OptionsTour){ P '-Action','key','-Vk','27'; Start-Sleep 4; P '-Action','click','-X','518','-Y','390'; Start-Sleep 5; P '-Action','shot','-Path',"$o/options-0.png"
        for($k=1;$k -le 7;$k++){ if(-not (Alive)){ break }; P '-Action','press','-X',"$(323+60*$k)",'-Y','192','-Ms',"$PressMs"; Start-Sleep 5; P '-Action','shot','-Path',"$o/options-$k.png" } }
    if($OptionsSteps){ $i=0; foreach($step in $OptionsSteps -split ';'){ if(-not (Alive)){ break }; $i++; $v=$step.Substring(2)
        if($step[0] -eq 'c'){ $xy=$v -split ','; P '-Action','press','-X',$xy[0],'-Y',$xy[1],'-Ms',"$PressMs" }elseif($step[0] -eq 'w'){ $xy=$v -split ','; P '-Action','wheel','-X',$xy[0],'-Y',$xy[1],'-Notches',$xy[2] }else{ P '-Action','key','-Vk',$v }
        Start-Sleep 4; P '-Action','shot','-Path',"$o/options-step-$i.png" } }
    # -HitKeeper (DECALS-WAVE1, Thomas 2026-10-18: striking the Fire Keeper is allowed): the same walk without talking; the -Casts
    # that follow hit her (blood, burns).
    # -KeyPath "L700,Z3000,...": keys held in order (letter = the virtual key, then milliseconds; the keyboard camera keys turn at a
    # fixed rate whatever the frame rate, unlike a mouse move), a screenshot after each (key-<i>.png); it replaces -HitKeeper's mouse walk.
    # -Teleport "x y z seconds" (witness-teleport.txt, read on the game thread): the player placed there, then the camera and keys.
    if($Teleport){ $file=Join-Path $buildDir 'witness-teleport.txt'; Set-Content -LiteralPath $file -Value $Teleport -NoNewline -Encoding ascii; Start-Sleep $TeleportWait; P '-Action','shot','-Path',"$o/teleported.png"; if(Test-Path -LiteralPath $file){ Remove-Item -LiteralPath $file -Force; 'teleport file not taken' } }
    # I-0113 tranche 37 (gap 24): -LookSweepAfter "n,dx,seconds", the same camera sweep after -Teleport (after-<i>-<s>.png), to
    # look round a teleported player (-LookSweep runs before the teleport). An optional fourth field, as -LookSweep's: a vertical look on the first turn
    # (Pilot-Game -Y, positive down), kept by the turns after it (I-0144 12.1 suite 11, the lava below the teleported player).
    if($LookSweepAfter){ $v=$LookSweepAfter -split ','; for($i=1;$i -le [int]$v[0] -and (Alive);$i++){ P '-Action','look','-X',$v[1],'-Y',$(if($v.Count -gt 3 -and $i -eq 1){$v[3]}else{'0'})
        for($s=1;$s -le [int]$v[2];$s++){ Start-Sleep 1; P '-Action','shot','-Path',"$o/after-$i-$s.png" } } }
    if($ResetCamera){ P '-Action','mclick'; Start-Sleep 2; P '-Action','shot','-Path',"$o/reset.png" }   # the camera behind the character
    # I-0113 tranche 37 (gap 25): -VideoKeys films keys.mp4 from the first -KeyPath key to the end of -HoldSeconds (its step review's
    # M2: bounded by the keys' own times plus 2 s a step, the hold and 10 s; the casts' stop skipped while it films; refused above with -Video).
    if($VideoKeys -and $KeyPath -and (Alive)){ $keyMs=0; foreach($step in $KeyPath -split ','){ $keyMs+=[int]$step.Substring(1) }
        Start-Recorder 'keys.mp4' ([int][math]::Ceiling($keyMs/1000)+2*@($KeyPath -split ',').Count+$HoldSeconds+10); $script:keysFilm=$true }
    if($KeyPath){ $i=0; foreach($step in $KeyPath -split ','){ $i++; P '-Action','hold','-Vk',"$([int][char]$step[0])",'-Ms',"$([int]$step.Substring(1))"; Start-Sleep 1; P '-Action','shot','-Path',"$o/key-$i.png" } }
    if($SetFlagAfterTravel -and -not $TravelPress){ '-SetFlagAfterTravel ignored: no -TravelPress' }
    if($Cutscene -and $CutsceneHolds -and (Alive)){ $hfile=Join-Path $buildDir 'witness-cutscene-holds.txt'; Set-Content -LiteralPath $hfile -Value $CutsceneHolds -NoNewline -Encoding ascii
        $file=Join-Path $buildDir 'witness-cutscene.txt'; Set-Content -LiteralPath $file -Value $Cutscene -NoNewline -Encoding ascii; $t0=Get-Date
        $want=@($CutsceneHolds -split ' ').Count-1; $seen=@{}; $ended=0; $read=0L; $script:variantTick=[uint64]0; $script:variantsStopped=$false
        # The journal read as it grows (shared with its writer); a hold's row shot after -CutsceneHoldShotMs; done when every target is
        # released or missed, the game gone, or 15 minutes (the -Seconds bound ends the trace before that anyway).
        while((Alive) -and $ended -lt $want -and ((Get-Date)-$t0).TotalMinutes -lt 15){ Start-Sleep -Milliseconds 150
            $lines=@(); try{ $fs=[IO.File]::Open($trace,'Open','Read','ReadWrite'); try{ if($fs.Length -gt $read){ [void]$fs.Seek($read,'Begin'); $sr=[IO.StreamReader]::new($fs); $text=$sr.ReadToEnd()
                        $cut=$text.LastIndexOf("`n"); if($cut -ge 0){ $read+=[Text.Encoding]::UTF8.GetByteCount($text.Substring(0,$cut+1)); $lines=$text.Substring(0,$cut+1) -split "`n" } } }finally{ $fs.Dispose() } }catch{}
            foreach($l in $lines){ if($l -notmatch '"event":"witness_cutscene_hold"'){ continue }
                if($l -match '"phase":"(release|missed)"'){ $ended++; "hold row: $($l.Trim())"; continue }
                if($l -match '"phase":"hold","index":([0-9]+)' -and -not $seen.ContainsKey($Matches[1])){ $k=$Matches[1]; $seen[$k]=$true; "hold row: $($l.Trim())"
                    Start-Sleep -Milliseconds $CutsceneHoldShotMs; if(Alive){ $s0=[Environment]::TickCount64; P '-Action','shot','-Path',"$o/cutscene-hold-$k.png"; $s1=[Environment]::TickCount64
                        "$k`t$s0`t$s1" | Add-Content -LiteralPath "$o/cutscene-holds.tsv"
                        if($CutsceneHoldVariants -and -not $script:variantsStopped){ $vfile=Join-Path $buildDir 'witness-variant.txt'; $now=0; $j=0
                            # The module's row for bits b, read from the journal past the main loop's offset (that offset not moved:
                            # the hold rows are still read there) and newer than the last row taken (its module tick); 3 s at most, else
                            # the entry is skipped and named.
                            function Await-Variant([int]$b,[int]$s=3){ $from=$read; $until=(Get-Date).AddSeconds($s)
                                while((Get-Date) -lt $until -and (Alive)){ Start-Sleep -Milliseconds 100
                                    try{ $fs=[IO.File]::Open($trace,'Open','Read','ReadWrite'); try{ if($fs.Length -gt $from){ [void]$fs.Seek($from,'Begin'); $text=[IO.StreamReader]::new($fs).ReadToEnd()
                                        foreach($l in $text -split "`n"){ if($l -match '"event":"witness_share_variant","parsed":true[^}]*"bits":([0-9]+),"tick":([0-9]+)' -and [int]$Matches[1] -eq $b -and [uint64]$Matches[2] -gt $script:variantTick){ $script:variantTick=[uint64]$Matches[2]; return $l.Trim() } } } }finally{ $fs.Dispose() } }catch{} }
                                $null }
                            foreach($v in @($vlist)+@([pscustomobject]@{bits=0;ms=0;last=$true})){ if(-not (Alive)){ break }
                                if($v.bits -ne $now -or $v.last){ if($v.bits -eq $now -and $v.last){ break }
                                    Set-Content -LiteralPath $vfile -Value $v.bits -NoNewline -Encoding ascii; $row=Await-Variant $v.bits $(if($v.last){10}else{3})
                                    if(-not $row -and $v.last){ $script:variantsStopped=$true; "hold $k`: the module did not return to 0 in 10 s: variants stopped for the run, the file left for it"; break }
                                    if(-not $row){ "hold $k variant $($v.bits): no module row in 3 s"; $now=-1; continue }; $now=$v.bits }
                                if($v.last){ break }
                                Start-Sleep -Milliseconds $v.ms; $s2=[Environment]::TickCount64; P '-Action','shot','-Path',"$o/cutscene-hold-$k-v$($v.bits)-$j.png"; $s3=[Environment]::TickCount64
                                "$k`t$j`t$($v.bits)`t$($v.ms)`t$s2`t$s3" | Add-Content -LiteralPath "$o/cutscene-hold-variants.tsv"; "cutscene-hold-$k-v$($v.bits)-$j.png (ticks $s2 to $s3)"; $j++ }
                        }
                        Set-Content -LiteralPath (Join-Path $buildDir 'witness-cutscene-shot.txt') -Value $k -NoNewline -Encoding ascii
                        "cutscene-hold-$k.png at $(Get-Date -Format HH:mm:ss.fff) (ticks $s0 to $s1)" } } } }
        "holds: $($seen.Count) shot, $ended of $want ended"
        foreach($f in @($file,$hfile)){ if(Test-Path -LiteralPath $f){ Remove-Item -LiteralPath $f -Force; "$([IO.Path]::GetFileName($f)) not taken" } } }
    elseif($Cutscene -and (Alive)){ $file=Join-Path $buildDir 'witness-cutscene.txt'
        # The film's bound: the last shot, two seconds a shot (each a Pilot-Game process; the step review's L2), the tail and a margin.
        if($VideoCutscene){ $script:recorder=$null;$script:recorderReported=$false; Start-Recorder 'cutscene.mp4' ((($CutsceneShots | Measure-Object -Maximum).Maximum)+2*@($CutsceneShots).Count+$VideoCutsceneTail+12) }
        Set-Content -LiteralPath $file -Value $Cutscene -NoNewline -Encoding ascii; $t0=Get-Date
        foreach($sec in $CutsceneShots){ $wait=$sec-((Get-Date)-$t0).TotalSeconds; if($wait -gt 0){ Start-Sleep -Milliseconds ([int]($wait*1000)) }; if(-not (Alive)){ 'game gone'; break }; P '-Action','shot','-Path',"$o/cutscene-$sec.png" }
        # The request withdrawn before the tail, as without a film (the second step review's L3).
        if(Test-Path -LiteralPath $file){ Remove-Item -LiteralPath $file -Force; 'cutscene file not taken' }
        # The tail filmed (M1), then the recorder stopped and forgotten, so no later cast reports a video_ms into this film (L1, as -VideoTravel).
        if($VideoCutscene){ $tailEnd=(Get-Date).AddSeconds($VideoCutsceneTail); while((Get-Date) -lt $tailEnd -and (Alive)){ Start-Sleep -Milliseconds 500 }
            Stop-Recorder; $script:recorder=$null;$script:recorderReported=$false } }
    function Invoke-KeySteps { $i=0; foreach($step in $KeySteps -split ';'){ if(-not (Alive)){ 'game gone'; break }; $i++
        if($step -match '^T([1-9])?$'){ $k=$(if($Matches[1]){[int]$Matches[1]}else{1}); $point=@($Teleport2 -split '\|')[$k-1]
            if($Teleport2 -and $point){ $file=Join-Path $buildDir 'witness-teleport.txt'; Set-Content -LiteralPath $file -Value $point -NoNewline -Encoding ascii
            Start-Sleep ([int](($point -split ' ')[3])+2); P '-Action','shot','-Path',"$o/step-$i.png"; if(Test-Path -LiteralPath $file){ Remove-Item -LiteralPath $file -Force; 'teleport2 file not taken' } }else{ "$step without its -Teleport2 point: nothing done" }; continue }
        if($step -match '^m(-?[0-9]{1,4})$'){ P '-Action','look','-X',$Matches[1],'-Y','0'; Start-Sleep 2; P '-Action','shot','-Path',"$o/step-$i.png"; continue }   # I-0144 (the bridge's chain): m<dx> a mouse look, a shot 2 s after
        if($step[0] -eq 'w'){ $wait=[int]$step.Substring(1); for($t=5;$t -le $wait -and (Alive);$t+=5){ Start-Sleep 5; P '-Action','shot','-Path',"$o/step-$i-$t.png" }
            if($wait%5 -and (Alive)){ Start-Sleep ($wait%5); P '-Action','shot','-Path',"$o/step-$i-$wait.png" }; continue }
        $v=$step -split ','; if([int]$v[1] -eq 0){ P '-Action','key','-Vk',$v[0] }else{ P '-Action','hold','-Vk',$v[0],'-Ms',$v[1] }; Start-Sleep 1; P '-Action','shot','-Path',"$o/step-$i.png" } }
    if($KeySteps -and -not $KeyStepsAfterCasts){ Invoke-KeySteps }
    if($SwitchRight){ for($i=1;$i -le $SwitchRightTimes;$i++){ P '-Action','key','-Vk','39'; Start-Sleep 3 }; P '-Action','shot','-Path',"$o/switched.png" }   # the right hand's next slot (Right arrow): bare fists, so a click punches
    if($TalkKeeper -or ($HitKeeper -and -not $KeyPath)){ P '-Action','look','-X','250','-Y','0'; Start-Sleep 2; P '-Action','look','-X','-90','-Y','0'; Start-Sleep 1
        P '-Action','hold','-Vk','90','-Ms',"$WalkMs"; Start-Sleep 1; P '-Action','shot','-Path',"$o/keeper.png"
        # -AimAt "x y z" (DECALS-PAINT-READY rung 0, Native2138-2140: the walk's length varies between runs, so the aim missed): after
        # the walk the player is placed there for one second (witness-teleport.txt), then -KeeperLook and the step as usual. Native2133's
        # walk ended at "262.434 -55.177 602.014", from where the default look and step faced the Fire Keeper.
        if($HitKeeper -and $AimAt){ $file=Join-Path $buildDir 'witness-teleport.txt'; Set-Content -LiteralPath $file -Value "$AimAt 1" -NoNewline -Encoding ascii; Start-Sleep 4
            if(Test-Path -LiteralPath $file){ Remove-Item -LiteralPath $file -Force; 'aim teleport file not taken' } }
        # -LockOn (Native2140: the middle click reset the camera, the Fire Keeper was not taken): the lock-on, then the step.
        if($HitKeeper -and $LockOn){ P '-Action','mclick'; Start-Sleep 1; if($KeeperStepMs){ P '-Action','hold','-Vk','90','-Ms',"$KeeperStepMs" }; Start-Sleep 1; P '-Action','shot','-Path',"$o/aim.png" }
        elseif($HitKeeper){ P '-Action','look','-X',"$KeeperLook",'-Y','0'; Start-Sleep 1; if($KeeperStepMs){ P '-Action','hold','-Vk','90','-Ms',"$KeeperStepMs" }; Start-Sleep 1; P '-Action','shot','-Path',"$o/aim.png" }   # facing her: the camera, then a step
        if($TalkKeeper){ P '-Action','hold','-Vk','69','-Ms','200'; $prev=0; foreach($s in 3,6,9,12,20,30){ Start-Sleep ($s-$prev); $prev=$s; P '-Action','shot','-Path',"$o/talk-$s.png" } } }
    # I-0113 tranche 18 (gap 16, Fire Orb only): -SpellUpsFirst n presses Up arrow n times before the first cast (the attuned spell
    # n slots on), a shot after them (spell.png).
    if($SpellUpsFirst -and (Alive)){ for($i=1;$i -le $SpellUpsFirst;$i++){ P '-Action','key','-Vk','38'; Start-Sleep 2 }; P '-Action','shot','-Path',"$o/spell.png" }
    $stepSeconds=0; if($KeyStepsAfterCasts){ foreach($step in @($KeySteps -split ';' | Where-Object { $_ })){ $stepSeconds+=$(if($step[0] -eq 'w'){[int]$step.Substring(1)+1}elseif($step[0] -eq 'T'){30}else{[int][math]::Ceiling([int]($step -split ',')[1]/1000)+3}) } }
    if($Video -and (Alive)){ Start-Recorder 'casts.mp4' ($Casts*($CastEvery+12+[int][math]::Ceiling((($ShotsMs | Measure-Object -Maximum).Maximum)/1000))+$planSeconds+$stepSeconds+30) }   # tranche 17: a plan's F1 presses and stances lengthen the film
    for($k=1;$k -le $Casts;$k++){ if(-not (Alive)){ 'game gone'; break }
        # Its second step review's L2: the press is seen once per schedule call; when the journal has no test_attune row k after it,
        # F11 is held once more (a lost press would shift every later cast).
        if($AttuneEach){ P '-Action','hold','-Vk','122','-Ms','300'; Start-Sleep 2
            if(-not (Select-String -LiteralPath $trace -Pattern """event"":""test_attune"",""k"":$k," -Quiet -ErrorAction SilentlyContinue)){ "attune $k pressed again"; P '-Action','hold','-Vk','122','-Ms','500'; Start-Sleep 2 }
            # Its third step review's M1: the journal's last attune row named after each cast's press (k' and attuned), so a series
            # can check cast by cast that cast k casts spell k (two lost presses realigned by the next retry would hide in a count).
            $last=Select-String -LiteralPath $trace -Pattern '"event":"test_attune","k":([0-9]+),.*?"attuned":(true|false)|"event":"test_attune","k":([0-9]+),.*?"row":false' -ErrorAction SilentlyContinue | Select-Object -Last 1
            if($last){$m=$last.Matches[0];$rk=if($m.Groups[1].Success){$m.Groups[1].Value}else{$m.Groups[3].Value};$ok=if($m.Groups[2].Success){$m.Groups[2].Value}else{'refused'};"attune $k row=$rk attuned=$ok"}else{"attune $k row=none attuned=false"}
            P '-Action','shot','-Path',"$o/attune-$k.png" }
        if($SpellsPerCatalyst -and $k -gt 1){ $vk=if(($k-1)%$SpellsPerCatalyst -eq 0){39}else{38}; P '-Action','key','-Vk',"$vk"; Start-Sleep 2; P '-Action','shot','-Path',"$o/switch-$k.png" }
        $early=$CaptureAt -and $k -eq [int]($CaptureAt -split ',')[0] -and [int]($CaptureAt -split ',')[1] -lt 0
        if($early){ P '-Action','key','-Vk',$(if(($CaptureAt -split ',').Count -gt 2){($CaptureAt -split ',')[2]}else{'119'}) }
        # Tranche 15's step review M3: F1 (112, the module's effect tool) is pressed again once when the journal gained no
        # test_effect row (a lost tap would shift every later word), as F11 is; each F1 press's row named.
        if($planKeys.ContainsKey($k)){ $i=0; foreach($vk in $planKeys[$k]){ $i++
            $before=if($vk -eq 112){@(Select-String -LiteralPath $trace -Pattern '"event":"test_effect","k"' -ErrorAction SilentlyContinue).Count}else{0}
            if($vk -eq 4){ P '-Action','mclick' }else{ P '-Action','key','-Vk',"$vk" }; Start-Sleep 2   # I-0140 tranche 20: k4 (VK_MBUTTON) is Pilot-Game's middle click (lock-on, or the camera behind the player)
            if($vk -eq 112){ $rows=@(Select-String -LiteralPath $trace -Pattern '"event":"test_effect","k"' -ErrorAction SilentlyContinue)
                if($rows.Count -le $before){ "effect $k-$i pressed again"; P '-Action','hold','-Vk','112','-Ms','300'; Start-Sleep 2; $rows=@(Select-String -LiteralPath $trace -Pattern '"event":"test_effect","k"' -ErrorAction SilentlyContinue) }
                if($rows.Count -gt $before){ "effect $k-$i $($rows[-1].Line.Trim())" }else{ "effect $k-$i row=none" } }
            P '-Action','shot','-Path',"$o/plan-$k-$i.png" }; "plan $k keys $($planKeys[$k] -join ',')" }
        if($planLook.ContainsKey($k)){ foreach($dx in $planLook[$k]){ P '-Action','look','-X',"$dx",'-Y','0'; Start-Sleep 1 }; P '-Action','shot','-Path',"$o/look-$k.png"; "plan $k look $($planLook[$k] -join ',')" }   # tranche 21
        $holdMs=if($planHold.ContainsKey($k)){$planHold[$k]}else{$CastHoldMs}
        $btn=if($planButton.ContainsKey($k)){$planButton[$k]}else{$Button};$mod=if($planMod.ContainsKey($k)){[int]$planMod[$k]}else{0}
        $holdJob=$null;$stanceUntimed=$false;if($planUse.ContainsKey($k)){ P '-Action','key','-Vk',"$($planUse[$k])";$t0=Get-Date }   # tranche 17: the use key, the shots timed from its tap
        elseif($planStance.ContainsKey($k)){ $st=@('-Action','stance','-X','648','-Y','300','-Ms',"$($planStance[$k])");if($mod){$st+=@('-Vk2',"$mod")}
            # Tranche 17's step review L2: the cast timed from the stance's left click (its clicked= line), not from its end.
            $said="$(pwsh -NoProfile -File "$d/Pilot-Game.ps1" @st | Select-Object -Last 1)";$t0=Get-Date
            # Its third step review's L2: a stance without its click time is said, and its cast line marked.
            if($said -match 'clicked=(\S+)'){ $t0=[DateTime]::Parse($Matches[1],$null,[Globalization.DateTimeStyles]::RoundtripKind).ToLocalTime() }else{ "stance $k no click time (timed from its end)";$stanceUntimed=$true } }
        elseif($holdMs -and $btn -eq 'left'){ $holdJob=Start-Job -ScriptBlock { param($pilot,$ms,$vk2) pwsh -NoProfile -File $pilot -Action press -X 648 -Y 300 -Ms $ms -Vk2 $vk2 } -ArgumentList "$d/Pilot-Game.ps1",$holdMs,$mod;$t0=Get-Date }
        else{ $click=@('-Action',$(if($btn -eq 'right'){'rclick'}else{'click'}),'-X','648','-Y','300');if($mod){$click+=@('-Vk2',"$mod")}; P $click;$t0=Get-Date }   # right: the left hand (Alpha's bare left fist punches)
        if($CaptureAt -and $k -eq [int]($CaptureAt -split ',')[0] -and -not $early){ $wait=[int]($CaptureAt -split ',')[1]-((Get-Date)-$t0).TotalMilliseconds; if($wait -gt 0){ Start-Sleep -Milliseconds ([int]$wait) }; P '-Action','key','-Vk',$(if(($CaptureAt -split ',').Count -gt 2){($CaptureAt -split ',')[2]}else{'119'}) }
        # Its third step review's M1: a stance returns about a second after its click, so a shot whose time has passed by more
        # than 150 ms is skipped and said, never saved under a time it does not show (the film keeps that moment).
        foreach($ms in $ShotsMs){ $wait=$ms-((Get-Date)-$t0).TotalMilliseconds; if($wait -lt -150 -and $planStance.ContainsKey($k)){ "shot $k-$ms skipped: $([int]-$wait) ms late"; continue }; if($wait -gt 0){ Start-Sleep -Milliseconds ([int]$wait) }; P '-Action','shot','-Path',"$o/cast-$k-$ms.png" }
        if($holdJob){ Wait-Job $holdJob -Timeout 15 | Out-Null; Remove-Job $holdJob -Force }
        # I-0140 tranche 15: a<vk> taps that key after cast k's shots (Homeward's « Select destination » prompt confirmed with E, 69), a shot after each.
        if($planAfter.ContainsKey($k)){ $i=0; foreach($vk in $planAfter[$k]){ $i++; P '-Action','key','-Vk',"$vk"; Start-Sleep 2; P '-Action','shot','-Path',"$o/after-$k-$i.png" }; "plan $k after $($planAfter[$k] -join ',')" }
        "cast $k $($t0.ToUniversalTime().ToString('o'))$(if($recorder){" video_ms=$([int]($t0-$v0).TotalMilliseconds)"})$(if($stanceUntimed){' untimed'})"; Start-Sleep $CastEvery }
    if($KeySteps -and $KeyStepsAfterCasts){ "key steps after the casts$(if($recorder){" video_ms=$([int]((Get-Date)-$v0).TotalMilliseconds)"})"; Invoke-KeySteps }
    if(-not $script:keysFilm){ Stop-Recorder }   # the video ends after the last cast (not through -HoldSeconds); -VideoKeys' film goes on through the hold
    # I-0113 tranche 18 (gap 21, the warp in daylight as Thomas's clip at Archdragon Peak): -SecondTravel "x,y;x,y" rests again where
    # the first travel arrived (a 60 ms step forward, then E: after the warp the rest prompt stays down until an input, i113-t18-warp-native and -warp2-native), opens Travel and presses those points (back-<k>.png), the warp filmed into travel2.mp4.
    if($SecondTravel -and (Alive)){ $script:recorder=$null;$script:recorderReported=$false; Start-Sleep 15; P '-Action','shot','-Path',"$o/before-sit2.png"; P '-Action','hold','-Vk','90','-Ms','60'; Start-Sleep 2; P '-Action','shot','-Path',"$o/nudge2.png"; P '-Action','hold','-Vk','69','-Ms','200'; Start-Sleep 4; P '-Action','shot','-Path',"$o/sit2.png"
        P '-Action','press','-X','328','-Y','206','-Ms',"$PressMs"; Start-Sleep 6; P '-Action','shot','-Path',"$o/travel2-page.png"
        # -SecondTravelNamed "!name": that line in the build folder's hide-texture.txt from the second travel's presses to its arrival (the
        # named oracle in Reference, native_named_draw_sources natively: re-read every 2 s), so their rows fall on the warp, not the load.
        $named=if($SecondTravelNamed){Join-Path $buildDir 'hide-texture.txt'}else{''}
        # The final review's L1: a hide-texture.txt already there (another session's or Thomas's) is left alone and the witness skipped.
        if($named -and (Test-Path -LiteralPath $named)){ 'hide-texture.txt already in the build folder: -SecondTravelNamed skipped'; $named='' }
        # -SecondTravelNamedAfter s: the line written s seconds after the first press instead of before it (the original's named oracle
        # followed 2,000 draws of a name, 2.5 s of the hair: i113-t18-warp4-original ran out before the fade; since I-0113 tranche 21 it follows 24,000, sparser after the 2,000th).
        if($named -and $SecondTravelNamedAfter -lt 0){ $script:namedPath=$named; Set-Content -LiteralPath $named -Value $SecondTravelNamed -NoNewline -Encoding ascii }
        Start-Recorder 'travel2.mp4' ($ArriveSeconds+4*@($SecondTravel -split ';').Count+20+[math]::Max(0,$SecondTravelNamedAfter)); $k=0
        foreach($xy in $SecondTravel -split ';'){ $k++; $v=$xy -split ','; P '-Action','press','-X',$v[0],'-Y',$v[1],'-Ms',"$PressMs"
            if($named -and $SecondTravelNamedAfter -ge 0 -and $k -eq 1){ Start-Sleep $SecondTravelNamedAfter; $script:namedPath=$named; Set-Content -LiteralPath $named -Value $SecondTravelNamed -NoNewline -Encoding ascii }
            Start-Sleep 4; P '-Action','shot','-Path',"$o/back-$k.png" }
        Start-Sleep $ArriveSeconds; if($named){ Remove-Item -LiteralPath $named -Force -ErrorAction SilentlyContinue }; if(Alive){ P '-Action','shot','-Path',"$o/arrive2.png" }; Stop-Recorder }
    # -HoldSeconds: the game stays open that long for hand piloting (from another shell, or Thomas at the keyboard), then closes;
    # -HoldShotEvery s: a screenshot every s seconds meanwhile (hold-<k>.png; menu audit, pages Thomas opens by hand).
    # I-0113 tranche 39: -VideoHold films hold.mp4 through -HoldSeconds alone (a fixed view's frame-to-frame stability), stopped
    # before the close (its final review's M1).
    if($VideoHold -and (Alive)){ $script:recorder=$null;$script:recorderReported=$false; Start-Recorder 'hold.mp4' ($HoldSeconds+6) }   # its step review's L1: a dead film reported
    $until=(Get-Date).AddSeconds($HoldSeconds); $next=(Get-Date).AddSeconds($HoldShotEvery); $k=0
    while($HoldSeconds -and (Alive) -and (Get-Date) -lt $until){ Start-Sleep 2
        if($HoldShotEvery -and (Get-Date) -ge $next){ $k++; P '-Action','shot','-Path',"$o/hold-$k.png"; $next=(Get-Date).AddSeconds($HoldShotEvery) } }
    if($VideoHold){ Stop-Recorder }
    if($KeepSaveLabel -and (Alive)){ pwsh -NoProfile -File "$d/Pilot-QuitAndKeepSave.ps1" -Label $KeepSaveLabel -EvidenceDir $o; P '-Action','shot','-Path',"$o/kept.png" }
    if($QuitToLoadList -and (Alive)){ function Lists([string]$page='05_010_ProfileSelect'){ if(-not (Test-Path -LiteralPath $trace)){return 0}; @(Select-String -LiteralPath $trace -Pattern """name"":""$page""").Count }; $titles=Lists '05_000_Title'
        P '-Action','key','-Vk','27'; Start-Sleep -Milliseconds 1500; P '-Action','click','-X','525','-Y','390'; Start-Sleep -Milliseconds 1500
        P '-Action','click','-X','742','-Y','191'; Start-Sleep -Milliseconds 1500; P '-Action','click','-X','648','-Y','556'; Start-Sleep -Milliseconds 1500
        P '-Action','click','-X','501','-Y','428'
        # The second step review's M1: the base of the notices' count taken as at the start, 8 s after the title's new page row (the
        # logo movies before it each close a window: in tranche 27's four runs the row came 9 s after the confirm), 60 s at most.
        $deadline=(Get-Date).AddSeconds(60); while((Alive) -and (Lists '05_000_Title') -le $titles -and (Get-Date) -lt $deadline){ Start-Sleep 1 }
        "title rows after the quit: $((Lists '05_000_Title')-$titles) new$(if(-not (Alive)){' (game gone)'})"
        # The third step review's L1: no title row (a quit click missed, the player still in the zone): no press in the world.
        if((Lists '05_000_Title') -le $titles){ 'no title row after the quit: the notices and Load Game skipped' }else{
        Start-Sleep 8; if(Alive){ P '-Action','shot','-Path',"$o/title-after-quit.png" }
        # Tranche 27's first series: after the quit the title shows PRESS ANY BUTTON (title-after-quit.png), then the start's two offline
        # notices; each closed as at the start (a menu_window_close row each; PRESS ANY BUTTON's press adds none) before Load Game.
        $base=Closed; for($k=0;$k -lt 6 -and (Alive) -and (Closed) -lt $base+1;$k++){ P '-Action','press','-X','648','-Y','427','-Ms',"$PressMs"; Start-Sleep 4 }
        for($k=0;$k -lt 6 -and (Alive) -and (Closed) -lt $base+2;$k++){ P '-Action','press','-X','648','-Y',"$OfflineOkY",'-Ms',"$PressMs"; Start-Sleep 4 }
        "notices after the quit: first $(if((Closed) -ge $base+1){'closed'}else{'not closed'}), second $(if((Closed) -ge $base+2){'closed'}else{'not closed'}) ($((Closed)-$base) window closes)$(if(-not (Alive)){' (game gone)'})"; if(Alive){ P '-Action','shot','-Path',"$o/title-after-notices.png" }
        $lists=Lists; for($k=0;$k -lt 4 -and (Alive) -and (Lists) -le $lists;$k++){ P '-Action','press','-X','648','-Y','555','-Ms',"$PressMs"; Start-Sleep 6 }
        "load list after the quit: $(if((Lists) -gt $lists){'opened'}else{'not opened'})$(if(-not (Alive)){' (game gone)'})"
        Start-Sleep 3; if(Alive){ P '-Action','shot','-Path',"$o/loadlist-after-quit-1.png" }; Start-Sleep 4; if(Alive){ P '-Action','shot','-Path',"$o/loadlist-after-quit-2.png" }
        P '-Action','key','-Vk','27'; Start-Sleep 3 } }
    # D-0337: where the picture lies in the shots (client.json: the screen, the window and its client; scripts/Get-RunClient.ps1 crops
    # by it), read at the end, before the close, which moves no step (the step review's M5; with -Borderless the read at the start,
    # client-start.json, shifts the later steps by that one read); written only from a parsed line.
    if(Alive){ try{ $client=pwsh -NoProfile -File "$d/Pilot-Game.ps1" -Action client 2>&1 | Select-Object -Last 1
        if($LASTEXITCODE){ throw "Pilot-Game exit $LASTEXITCODE`: $client" }; $parsed="$client" | ConvertFrom-Json
        if($null -eq $parsed.client -or $null -eq $parsed.screen){ throw "no client or screen in: $client" }
        Set-Content -LiteralPath "$o/client.json" -Value "$client" -Encoding utf8NoBOM; "client $client"
        if($Borderless -and ($parsed.client.x -ne $parsed.screen.x -or $parsed.client.y -ne $parsed.screen.y -or $parsed.client.width -ne $parsed.screen.width -or $parsed.client.height -ne $parsed.screen.height)){ "WARNING: a -Borderless run's client at the end is not its screen (a frame put back?)" } }catch{ "client.json not written: $_" } }
    # D-0337: a window without a frame has no close box: its message posted (Pilot-Game -Action close); a framed window's box clicked as before.
    if(Alive){ if($Borderless){ P '-Action','close' }else{ P '-Action','click','-X','1265','-Y','15' } }
