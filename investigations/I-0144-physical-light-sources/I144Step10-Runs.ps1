# D-0343 split: Run-I144Step10.ps1's the runs and each run's checks, dot-sourced in its scope (2026-12-07): its parameters, variables and state are the runner's; never run alone.
    foreach($r in $plan){
        if($Only.Count -and $r.run -notin $Only){ continue }
        if($DryRun){ Write-Output "$($r.run) $($r.args.BootstrapMode) [$($r.args.EffectFlags)] [$($r.args.GraphicsLevels)] $($r.args.CutsceneHoldVariants)$(if($r.tools){" tools: give [$($r.tools.give -join ' ')] effects [$($r.tools.effects -join ' ')]$(if($r.tools.ContainsKey('revive')){" revive [$($r.tools.revive -join ' ')]"}) CastPlan [$($r.args.CastPlan)] Casts $($r.args.Casts) GiveConfirms $($r.args.GiveConfirms)"})$(if($r.args.LookSweep){" LookSweep [$($r.args.LookSweep)]"})$(if($r.args.Teleport){" Teleport [$($r.args.Teleport)] Travel [$($r.args.TravelPress)] SetFlag [$($r.args.SetFlag)] Hold $($r.args.HoldSeconds)"})"; continue }
        if(Get-Process DarkSoulsIII -ErrorAction SilentlyContinue){throw "DarkSoulsIII already runs before $($r.run)"}
        foreach($f in 'test-tools.flag','test-give.txt','test-effect.txt','test-attune.txt','test-revive.txt'){ $tf=Join-Path $Build $f; if(Test-Path -LiteralPath $tf){ throw "$($r.run): a test file is already beside the module: $tf" } }   # every run, before any write: a test-tools.flag left by a killed chain arms the module's F-key tools (and test-revive.txt then acts with no key) in a run that carries none; the data files are refused too (the names: 04_updates_and_test_tools.inc's)
        & $say "START $(Get-Date -Format HH:mm:ss) $($r.run) $($r.args.BootstrapMode) [$($r.args.EffectFlags)] [$($r.args.GraphicsLevels)]"
        $a=$r.args.Clone();$a.RunName=$r.run;$a.BuildFolder=$Build
        $left=$null;$made=@()   # the held part's test files, removed in the finally whatever happens
        try{
            if($r.tools){ $flag=Join-Path $Build 'test-tools.flag';$giveFile=Join-Path $Build 'test-give.txt';$fxFile=Join-Path $Build 'test-effect.txt'
                $reviveFile=Join-Path $Build 'test-revive.txt'
                $made=@($flag);if($r.tools.ContainsKey('give')){$made+=@($giveFile,$fxFile)};if($r.tools.ContainsKey('revive')){$made+=$reviveFile}   # listed before the writes: a half-written set is removed too
                New-Item -ItemType File -Path $flag -Value 'test' | Out-Null
                if($r.tools.ContainsKey('give')){
                    Set-Content -LiteralPath $giveFile -Value ($r.tools.give -join "`n") -NoNewline -Encoding ascii
                    Set-Content -LiteralPath $fxFile -Value ($r.tools.effects -join "`n") -NoNewline -Encoding ascii }
                if($r.tools.ContainsKey('revive')){ Set-Content -LiteralPath $reviveFile -Value ($r.tools.revive -join ' ') -NoNewline -Encoding ascii } }   # test-revive.txt: boss-defeated event flag ids, space separated
            $lines=@(& $runner @a *>&1 | ForEach-Object { & $say "$_"; "$_" })
        }finally{ foreach($f in $made){ Remove-Item -LiteralPath $f -Force -ErrorAction SilentlyContinue }
            foreach($f in $made){ if(Test-Path -LiteralPath $f){ & $say "LEFT $f"; $left=$f } } }   # a file still there is thrown on after the run's own checks
        & $say "DONE $(Get-Date -Format HH:mm:ss) $($r.run)"
        # D-0116: a fault is diagnosed before another run: the chain stops on a run without its clean summary row.
        if(-not ($lines -match '"faults":0,"crash_kind":"none"')){ throw "$($r.run): no clean summary row, the chain stops" }
        if(-not ($lines -match '^restoration ok: True')){ throw "$($r.run): the save's restoration not confirmed, the chain stops" }
        # The witnesses' flags leave a journal row when taken: a run without it did not measure what it claims.
        $journal="C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$($r.run)/startup.jsonl"
        # a Native run's rays first (the sun probe's row, 20_startup_phases.inc), before any check of a row written with them
        if($r.args.BootstrapMode -eq 'Native' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_sun_probe"')){ throw "$($r.run): no native_rt_sun_probe row (no rays, or the startup did not reach the sun probe), the chain stops" }
        # The held part: every F1 word applied or equipped (the journal's test_effect rows), else the run did not hold what it claims.
        if($r.tools -and $r.tools.ContainsKey('revive') -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"test_revive","cleared":1')){ throw "$($r.run): no test_revive row with cleared 1 (the boss was not revived: the room shows the place after the fight), the chain stops" }
        if($r.tools -and $r.tools.ContainsKey('give')){ $fxRows=@(Select-String -LiteralPath $journal -Pattern '"event":"test_effect","k"' | ForEach-Object { $_.Line })
            $okRows=@($fxRows | Where-Object { $_ -match '"(applied|equipped)":true' })
            if($fxRows.Count -ne $r.tools.effects.Count -or $okRows.Count -ne $r.tools.effects.Count){ throw "$($r.run): F1 words not all applied ($($okRows.Count) of $($r.tools.effects.Count), $($fxRows.Count) rows), the chain stops" } }
        if($r.args.EffectFlags -match 'rt-fill-witness' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fill_witness","on":true')){ throw "$($r.run): rt-fill-witness.flag not taken, the chain stops" }
        if($r.args.EffectFlags -match 'rt-baked-ambient' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_baked_ambient","on":true')){ throw "$($r.run): rt-baked-ambient.flag not taken, the chain stops" }
        if($r.args.EffectFlags -match 'rt-sky-diffuse-x(\d)'){ $skyN=$Matches[1]; if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern "`"event`":`"native_rt_sky_diffuse`",`"scale`":$skyN")){ throw "$($r.run): rt-sky-diffuse-x$skyN.flag not taken, the chain stops" } }
        # lothric1 and lothric2 (2026-11-29): each source lever's startup row (native_rt_level's level, local_scale, local_physical, emissive_bits), for every native
        # run of those parts (their controls: no lever) and of any part whose marks hold a lever (the final review's L7); rt-auto-exposure-full has no row of its own
        # (native_auto_exposure's goal_log2 is the strength times the solved log2: full against half read from it by hand, the step review's L5).
        if($r.args.BootstrapMode -eq 'Native' -and ($Part -in 'lothric1','lothric2' -or $r.args.EffectFlags -match '(^|[;,])(rt-pt|rt-local-x[24]|rt-local-physical-(10|50|200)|rt-emissive-x(4|16))($|[;,])')){ $lv=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_level"' | ForEach-Object { $_.Line | ConvertFrom-Json })
            if(-not $lv.Count){ throw "$($r.run): no native_rt_level row, the chain stops" }
            $tk=@($r.args.EffectFlags -split '[;,]');$lv=$lv[-1]
            foreach($k in 'level','local_scale','local_physical','emissive_bits'){ if($k -notin $lv.PSObject.Properties.Name){ throw "$($r.run): native_rt_level row without $k, the chain stops" } }   # the step review's L-a: a missing field is not a 0
            if(($tk -contains 'rt-pt') -ne ($lv.level -eq 'pt')){ throw "$($r.run): level $($lv.level) against the marks, the chain stops" }
            # The PT level runs only on Ray Reconstruction's frames (the step review's M2; the final review's M1: native_rr's « on » is true whenever rt-pt.flag
            # stands, so the frames themselves are read): the last native_dlss_frames row with rr_frames above 0, and no native_rr_latched_off or native_dlss_latched_off row.
            if($tk -contains 'rt-pt'){ $df=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_dlss_frames"' | ForEach-Object { $_.Line | ConvertFrom-Json })
                if(-not $df.Count -or [int64]$df[-1].rr_frames -le 0){ throw "$($r.run): the PT level asked but no Ray Reconstruction frame (native_dlss_frames), the chain stops" }
                if(Select-String -LiteralPath $journal -Quiet -Pattern '"event":"native_(rr|dlss)_latched_off"'){ throw "$($r.run): the PT level asked but Ray Reconstruction or DLSS latched off, the chain stops" } }   # the step review's L-b: DLSS's latch stops RR too
            $sc=if($tk -contains 'rt-local-x4'){4}elseif($tk -contains 'rt-local-x2'){2}else{1}
            if([double]$lv.local_scale -ne $sc){ throw "$($r.run): local_scale $($lv.local_scale) against the marks ($sc), the chain stops" }
            $ph=if($tk -contains 'rt-local-physical-10'){0.1}elseif($tk -contains 'rt-local-physical-50'){0.02}elseif($tk -contains 'rt-local-physical-200'){0.005}else{0}
            if([math]::Abs([double]$lv.local_physical-$ph) -gt 1e-6){ throw "$($r.run): local_physical $($lv.local_physical) against the marks ($ph), the chain stops" }
            $eb=if($tk -contains 'rt-emissive-x16'){524288}elseif($tk -contains 'rt-emissive-x4'){262144}else{0}
            if([int64]$lv.emissive_bits -ne $eb){ throw "$($r.run): emissive_bits $($lv.emissive_bits) against the marks, the chain stops" }
            & $say "CHECK $($r.run): level $($lv.level) bounces $($lv.bounces) local_scale $($lv.local_scale) local_physical $($lv.local_physical) emissive_bits $($lv.emissive_bits)" }
        if($r.args.EffectFlags -match 'rt-sky-witness' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_sky_witness","on":true')){ throw "$($r.run): rt-sky-witness.flag not taken, the chain stops" }
        if($r.args.EffectFlags -match 'rt-sky-witness' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_sky_witness_probes"')){ throw "$($r.run): no native_rt_sky_witness_probes row, the chain stops" }
        if($r.args.EffectFlags -match 'rt-sky-witness' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_sky_census"')){ throw "$($r.run): no native_rt_sky_census row, the chain stops" }
        # « Next » 4b, D-0318: the local lights' rule on by default natively (its startup row) unless no-rt-local-all (whole tokens), and its walk's row on with instances given the local lights' bit.
        $tok=@($r.args.EffectFlags -split '[;,]');$localAll=$r.args.BootstrapMode -eq 'Native' -and $tok -notcontains 'no-rt-local-all'
        if($localAll){ if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_local_all","on":true')){ throw "$($r.run): the local lights' rule not on by default, the chain stops" }
            $allRows=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_local_all_casters","on":true' | ForEach-Object { $_.Line | ConvertFrom-Json } | Where-Object { [int64]$_.local_added -gt 0 })
            if(-not $allRows.Count){ throw "$($r.run): no native_local_all_casters row on with local_added above 0, the chain stops" }
            & $say "CHECK $($r.run): last local_all row instances $($allRows[-1].instances) local_added $($allRows[-1].local_added) luminaires $($allRows[-1].luminaires)" }
        # D-0318 completed (Thomas 2026-11-29, option 1): the split on by default with the rule, unless no-rt-local-split; no-rt-local-split taken as a way back.
        $splitOn=$localAll -and $tok -notcontains 'no-rt-local-split'
        if($splitOn -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_local_split","on":true')){ throw "$($r.run): the split not on by default, the chain stops" }
        if($localAll -and $tok -contains 'no-rt-local-split' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_local_split","on":false,"test_off"')){ throw "$($r.run): no-rt-local-split.flag not taken, the chain stops" }
        if($r.args.BootstrapMode -eq 'Native' -and $tok -contains 'no-rt-local-all' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_local_all","on":false,"test_off"')){ throw "$($r.run): no-rt-local-all.flag not taken, the chain stops" }
        if($r.args.EffectFlags -match 'rt-local-cast' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_local_cast","on":true')){ throw "$($r.run): rt-local-cast.flag not taken, the chain stops" }
        if($r.args.EffectFlags -match 'no-rt-cache' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_gi","on":true,"cache":false')){ throw "$($r.run): no-rt-cache.flag not taken (no native_rt_gi row with cache false), the chain stops" }
        if($r.args.EffectFlags -match 'rt-gi-mean'){ $gm=@(Get-ChildItem -LiteralPath "C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$($r.run)" -Recurse -Filter '*-gi-mean.rgba32f' -ErrorAction SilentlyContinue)
            & $say "CHECK $($r.run): rt-gi-mean has no journal row; $($gm.Count) -gi-mean.rgba32f file(s) found under the run's folder (0: the reader looks where the world pictures went)" }
        # The split's step review L2 (every run the split is on in): the visible emitters' families placed (a Source, AtEmitter or Effect light on some row), or every light
        # would carry kRtLightNoAdded and the picture would read as « the added surfaces never met ».
        if($splitOn){ $emit=0
            foreach($line in @(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_light_families"' | ForEach-Object { $_.Line })){ $o=$line | ConvertFrom-Json
                $emit=[Math]::Max($emit,((@($o.source)[0]+@($o.source)[1]),(@($o.at_emitter)[0]+@($o.at_emitter)[1]),(@($o.effect)[0]+@($o.effect)[1]) | Measure-Object -Maximum).Maximum) }
            & $say "CHECK $($r.run): the emitters' families' largest light count $emit"
            if(-not ($emit -gt 0)){ throw "$($r.run): no light of a visible emitter's family placed (the split would meet no added surface), the chain stops" } }
        # tranche 4's rest (the pools' diagnostic): each rt-local-noadded-<name> mark taken (its native_rt_local_noadded row with that family true).
        $na=@($tok | Where-Object { $_ -match '^rt-local-noadded-(effect|source|atemitter)$' } | ForEach-Object { $_ -replace '^rt-local-noadded-','' })
        if($na.Count){ $nr=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_local_noadded"' | ForEach-Object { $_.Line | ConvertFrom-Json })
            if(-not $nr.Count){ throw "$($r.run): no native_rt_local_noadded row, the chain stops" }
            foreach($k in 'effect','source','atemitter'){ if(($na -contains $k) -ne [bool]$nr[-1].$k){ throw "$($r.run): native_rt_local_noadded $k $($nr[-1].$k) against the marks, the chain stops" } }
            & $say "CHECK $($r.run): noadded $($na -join ',')" }
        elseif(Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_local_noadded"'){ throw "$($r.run): a native_rt_local_noadded row without its mark (a stale flag file beside the module?), the chain stops" }
        # The unplaced rule (a test tool under the split): its startup row present exactly when rt-local-noadded-unplaced is asked.
        $up=Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_local_unplaced","on":true'
        if(($splitOn -and ($tok -contains 'rt-local-noadded-unplaced')) -ne [bool]$up){ throw "$($r.run): the native_rt_local_unplaced row ($([bool]$up)) against the mark, the chain stops" }
        # The final review's H1: the flame source and the foliage pass, default or way back, taken as asked (Native runs).
        if($r.args.BootstrapMode -eq 'Native'){
            if($tok -contains 'no-rt-flame-source'){ $want='"event":"native_flame_source_on","on":false,"test_off"'; $what='no-rt-flame-source.flag not taken' }
            else{ $want='"event":"native_flame_source_on","on":true,"hooked":true'; $what='the flame source not on and hooked by default' }
            if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern $want)){ throw "$($r.run): $what, the chain stops" }
            # the sun probe row's foliage fields from the same flags as its bits (20_startup_phases.inc: the caster witness turns the pass off,
            # the split writes « right half », the half flag 0.5); the row's presence checked above
            $fOn=$tok -notcontains 'no-rt-sun-foliage' -and $tok -notcontains 'rt-sun-caster-witness'
            $fVal=if(-not $fOn){'false'}elseif($tok -contains 'rt-sun-foliage-split'){'"right half"'}else{'true'}
            $fPass=if(-not $fOn){'null'}elseif($tok -contains 'rt-sun-foliage-half'){'0.5'}else{'0.8'}
            $want='"foliage":'+$fVal+',"foliage_pass":'+$fPass+'}'
            if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern $want)){ throw "$($r.run): the sun probe's foliage not $fVal at $fPass as its flags ask, the chain stops" } }
        $marksList=@(($r.args.EffectFlags -split '[;,]') | Where-Object { $_ })
        if($Part -in 'families','familiesmore','familieswindows','familieslothric','familiesdefault' -and $r.args.BootstrapMode -eq 'Native' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_light_families"')){ throw "$($r.run): no native_light_families row, the chain stops" }
        if($Part -in 'families','familiesmore','familieswindows','familieslothric','familiesdefault' -and $r.args.BootstrapMode -eq 'Native'){   # the record id's table found the bank lights (no row, or every row « none »: the length or id read, or the table, would be wrong)
            $bank=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_bank_light"' | ForEach-Object { $_.Line })
            $listed=@($bank | Where-Object { $_ -notmatch '"family":"none"' })
            & $say "CHECK $($r.run): $($bank.Count) bank light rows, $($listed.Count) found in the table"
            if(-not $listed.Count){ throw "$($r.run): no bank light found in the table, the chain stops" } }
        foreach($g in @(@('rt-no-light-free','free'),@('rt-no-light-fill','fill'),@('rt-no-light-window','window'),@('rt-no-light-source','source'),@('rt-no-light-at-emitter','at_emitter'))){ if($marksList -contains $g[0]){   # the cut row lists every family its flag cut (07_scene_lighting.inc)
            $cutRow=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_light_family_cut"' | ForEach-Object { $_.Line })
            if(-not $cutRow.Count -or -not ((($cutRow[-1] | ConvertFrom-Json).cut) -contains $g[1])){ throw "$($r.run): $($g[0]).flag not taken, the chain stops" } } }
        if($Part -eq 'familiesdefault' -and $r.args.BootstrapMode -eq 'Native'){   # the default: no family cut without a flag (the final review's H1)
            $cutRow=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_light_family_cut"' | ForEach-Object { $_.Line })
            if(-not $cutRow.Count){ throw "$($r.run): no native_light_family_cut row, the chain stops" }
            $cut=@(($cutRow[-1] | ConvertFrom-Json).cut); & $say "CHECK $($r.run): the default cut row [$($cut -join ',')]"
            if($cut.Count){ throw "$($r.run): the default cuts a family without a flag, the chain stops" } }
        if($Part -in 'families','familiesmore','familieswindows','familieslothric','familiesdefault' -and $r.args.BootstrapMode -eq 'Native'){   # the third step review's M1: a cut that held no light here cut nothing (said, not stopped: the at-emitter half is known at run time only)
            $famRow=(@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_light_families"' | ForEach-Object { $_.Line })[-1]) | ConvertFrom-Json
            foreach($g in @(@('rt-no-light-free','free'),@('rt-no-light-fill','fill'),@('rt-no-light-window','window'),@('rt-no-light-source','source'),@('rt-no-light-at-emitter','at_emitter'))){
                if($marksList -contains $g[0]){ $held=$famRow.($g[1]); $n=if($held){ [int]$held[0]+[int]$held[1] }else{ 0 }
                    & $say ("CHECK $($r.run): $($g[0]) held $n lights" + $(if($n -le 0){ ', NOTHING CUT' }else{ '' })) } } }
        if($marksList -contains 'rt-sun-all-casters' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_sun_all_casters","on":true')){ throw "$($r.run): rt-sun-all-casters.flag not taken, the chain stops" }
        if($marksList -contains 'rt-sun-shaft' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_sun_shaft","on":true,"taken":true')){ throw "$($r.run): rt-sun-shaft.flag not taken, the chain stops" }
        # Tranche 3 (D-0316's default): a Native run without the test flags has the sun at the shafts armed by default and every caster in the rays; with
        # rt-sun-masked and no-rt-sun-shaft, neither (tranche 2's default). The default's last state row: taken at the Peak and the High Wall (their shafts are enabled), said elsewhere.
        if($r.args.BootstrapMode -eq 'Native' -and $Part -in 'd0316','d0316measure','veilgb','families','familiesmore','familieswindows','familieslothric','familiesdefault','veilview','allcastsplit'){
            if(@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_shaft","on":' | Where-Object { $_.Line.Contains('"test_on":') }).Count){ throw "$($r.run): a build from D-0324 on (C the default): these parts check D-0316's default; give rt-sun-shaft and rework the check (step review 5's L4), the chain stops" }   # the sun row alone (step review 6's L3); the first run is spent (L4)
            $tranche2=$marksList -contains 'no-rt-sun-shaft'
            $armed=if($tranche2){'"event":"native_rt_sun_shaft","on":false,"armed":false,"default":true,"test_off":true'}else{'"event":"native_rt_sun_shaft","on":true,"armed":true,"default":true,"test_off":false'}
            if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern $armed)){ throw "$($r.run): the play sun's startup row is not $armed, the chain stops" }
            $casters=if($marksList -contains 'rt-sun-masked'){'"event":"native_sun_casters","all":false,"masked":true'}else{'"event":"native_sun_casters","all":true,"masked":false'}
            if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern $casters)){ throw "$($r.run): no $casters row, the chain stops" }
            if(-not $tranche2){ $state=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_shaft_state"' | ForEach-Object { $_.Line })
                & $say "CHECK $($r.run): last state row $(if($state.Count){ $state[-1] }else{ 'none' })"
                $last=if($state.Count){ $state[-1] | ConvertFrom-Json }else{ $null }
                if($r.run -match '-(peak|highwall)-' -and (-not $last -or $last.taken -ne $true -or [int64]$last.records_moved_total -le 0 -or [int64]$last.shadow_moved_total -le 0)){ throw "$($r.run): the sun was not moved at the hold, the chain stops" } } }
        # The final review's L1 (2026-11-27): the player's own light as the run claims it (D-0311): a Native run without chr-lantern.flag has the default hook's row,
        # with it the kept row; a run with no-chr-lantern.flag its hook row. A run that did not take its lantern flag is not « with » or « without » the light.
        $marksList=@(($r.args.EffectFlags -split '[;,]') | Where-Object { $_ })
        if($r.args.BootstrapMode -eq 'Native' -and $marksList -notcontains 'chr-lantern' -and $marksList -notcontains 'no-chr-lantern' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"chr_lantern","hooked":true,"by":"default"')){ throw "$($r.run): no default chr_lantern hook row (the player's own light not cut by default), the chain stops" }
        if($marksList -contains 'chr-lantern' -and $r.args.BootstrapMode -eq 'Native' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"chr_lantern","hooked":false,"kept":"chr-lantern.flag"')){ throw "$($r.run): chr-lantern.flag not taken, the chain stops" }
        if($marksList -contains 'no-chr-lantern' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"chr_lantern","hooked":true,"by":"no-chr-lantern.flag"')){ throw "$($r.run): no-chr-lantern.flag not taken, the chain stops" }
        # The step review's M4: the taken row alone does not prove the sun was moved at the hold: the last state row must be taken, with records and shadow answers moved since the take began (the totals: a steady window may build no record, so the per-window counts are not required).
        if($marksList -contains 'rt-sun-shaft'){
            $state=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_shaft_state"' | ForEach-Object { $_.Line })
            $last=if($state.Count){ $state[-1] | ConvertFrom-Json }else{ $null }
            if(-not $last -or $last.taken -ne $true -or [int64]$last.records_moved_total -le 0 -or [int64]$last.shadow_moved_total -le 0){ throw "$($r.run): the sun was not moved at the hold (the last native_rt_sun_shaft_state row: $(if($last){ $state[-1] }else{ 'none' })), the chain stops" } }
        if($left){ throw "$($r.run): a test file is still beside the module: $left" } }
