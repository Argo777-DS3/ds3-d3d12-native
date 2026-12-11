# D-0343 split: Run-I144Fog.ps1's each run's journal checks (the fog's rows, the sun's, the shafts', the effects', the chain's), dot-sourced in its scope (2026-12-07): its parameters, variables and state are the runner's; never run alone.
        # The fog is on by default in a Native run of this build (D-0320) unless the run carries no-rt-fog; main's build has the old flag semantics: no check on its fog rows.
        if($r.args.BootstrapMode -eq 'Native' -and -not $isMain){
            if($marks -notcontains 'no-rt-fog'){
                $last=$null   # 5m (the step review's L8): the state row is this run's alone (the fail-once branch sets none; no previous run's is read)
                $startup=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog","on":true' | ForEach-Object { $_.Line })
                if(-not $startup.Count){ throw "$($r.run): no native_rt_fog row with on true (the fog is the default), the chain stops" }
                if($failOnce){   # 5b.1 (L4): the injected failure is the run's point: its row and the fatal row are required, the served and missed checks do not apply
                    $failedRow=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_failed"' | ForEach-Object { $_.Line })
                    if(-not ($failedRow | Where-Object { $_.Contains('injected by rt-fog-fail-once.flag') })){ throw "$($r.run): no native_rt_fog_failed row carrying injected by rt-fog-fail-once.flag, the chain stops" }
                    $fatalRow=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fatal"' | ForEach-Object { $_.Line })
                    if(-not ($fatalRow | Where-Object { $_.Contains('volumetric fog:') })){ throw "$($r.run): no native_rt_fatal row carrying volumetric fog:, the chain stops" }
                    # The final review's M1 (D-0262): after the failure no frame is judged served. Every arrival walk judging a frame after it (its `judged` count past the last walk's
                    # before the failure: a walk logged between the failure row and its frame's judgement reads the previous frame, its fixes' step review L2) carries cause 16, and the
                    # arrival's row after it, if any, is not released as ready and carries cause 16 (the walks are logged only while an arrival is held: L1, L3); at least one of them.
                    $all=@(Get-Content -LiteralPath $journal);$at=-1;for($i=0;$i -lt $all.Count;$i++){ if($all[$i].Contains('"event":"native_rt_fog_failed"')){ $at=$i;break } }
                    $judgedBefore=0;for($i=0;$i -lt $at;$i++){ if($all[$i].Contains('"event":"native_rt_arrival_walk"') -and $all[$i] -match '"judged":([0-9]+)'){ $judgedBefore=[int64]$Matches[1] } }
                    $rest=@(if($at -ge 0 -and $at+1 -lt $all.Count){ $all[($at+1)..($all.Count-1)] })
                    $after=@($rest | Where-Object { $_.Contains('"event":"native_rt_arrival_walk"') -and $_ -match '"judged":([0-9]+)' -and [int64]$Matches[1] -gt $judgedBefore })
                    $served=@($after | Where-Object { -not ($_ -match '"causes":([0-9]+)' -and ([int]$Matches[1] -band 16)) })
                    if($served.Count){ throw "$($r.run): $($served.Count) judged walk(s) after the fog's failure without cause 16 (a fallback, D-0262), the chain stops" }
                    $arrival=@($rest | Where-Object { $_.Contains('"event":"native_rt_arrival"') })
                    if(@($arrival | Where-Object { $_.Contains('"reason":"ready"') -or -not ($_ -match '"causes":([0-9]+)' -and ([int]$Matches[1] -band 16)) }).Count){ throw "$($r.run): the arrival after the fog's failure released as ready or without cause 16, the chain stops" }
                    if(-not ($after.Count + $arrival.Count)){ throw "$($r.run): no judged walk and no arrival row after the injected failure, the chain stops" }
                    & $say "CHECK $($r.run): the injected fog failure and the fatal close found; after it $($after.Count) judged walk(s) and $($arrival.Count) arrival row(s), each with cause 16" }
                else{
                if(Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fog_failed"'){ throw "$($r.run): the fog failed (native_rt_fog_failed), the chain stops" }
                $state=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_state"' | ForEach-Object { $_.Line })
                $last=if($state.Count){ $state[-1] | ConvertFrom-Json }else{ $null }
                & $say "CHECK $($r.run): last fog state $(if($state.Count){ $state[-1] }else{ 'none' })"
                if(-not $last -or [int64]$last.served -le 0){ throw "$($r.run): the fog served no frame, the chain stops" }
                if([int64]$last.missed -ne 0){ throw "$($r.run): $($last.missed) fog frames missed (the last native_rt_fog_state row), the chain stops" } }
                # The startup row carries what the run's flags asked (a flag silently not taken would pass the other checks): the view, the law, the identity, the albedo bound, g (%g prints 1, 16, 0.2, 0).
                $startupRow=$startup[0]
                foreach($mark in $marks){
                    if($mark -match '^rt-fog-view-([1-8])$' -and -not $startupRow.Contains("`"view`":$($Matches[1]),")){ throw "$($r.run): $mark.flag not taken (no `"view`":$($Matches[1]) in the native_rt_fog row), the chain stops" } }
                # 12.1 (RESULT-16): each of its test flags taken (its test-flag row on), and none without the mark
                foreach($flag in 'rt-fog-roof-soft','rt-fog-roof-off','rt-fog-no-wisps','rt-fog-wisps-soft','rt-fog-sun-cards-pass','rt-fog-sun-cards-opaque'){ $on=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern ('"flag":"'+$flag+'.flag","on":true')).Count
                    if(($marks -contains $flag) -ne ($on -gt 0)){ throw "$($r.run): $flag.flag's row does not match the run's marks (on rows: $on), the chain stops" } }
                if(($marks -contains 'rt-fog-roof-soft') -or ($marks -contains 'rt-fog-roof-off')){ $stateRow=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_state"' | ForEach-Object { $_.Line } | Select-Object -Last 1)   # the step review's L5: the pre-pass ran (its volume, the radius's lane)
                    if(-not $stateRow -or $stateRow[0] -notmatch '"roof_frames":([1-9][0-9]*)'){ throw "$($r.run): rt-fog-roof-soft or -off without the roof pre-pass's frames (roof_frames 0 or no state row), the chain stops" } }
                if($marks -contains 'rt-fog-uniform' -and -not $startupRow.Contains('"law":"uniform"')){ throw "$($r.run): rt-fog-uniform.flag not taken (no `"law`":`"uniform`" in the native_rt_fog row), the chain stops" }
                if($marks -contains 'rt-fog-identity' -and -not $startupRow.Contains('"identity":true')){ throw "$($r.run): rt-fog-identity.flag not taken (no `"identity`":true in the native_rt_fog row), the chain stops" }
                # 5b.1: the local lights' and the failure injection's bits (`"sampling":%s,"local":%s,` then `"local_cutscene":%s,` (D-0336), `"local_shadowed":%s,`, `"local_dose":%g,` (12.1 step 3), `"fail_once":%s,"dump":%s,"density":%g`...; the later fields absent from earlier builds' rows).
                # 12.1 step 3, D-0336: the local lights on by default in play (a build whose row has "local_cutscene"), off with no-rt-fog-local; rt-fog-local keeps them in cutscenes.
                $localDefault=$startupRow.Contains('"local_cutscene":')
                $localOn=$marks -notcontains 'no-rt-fog-local' -and $marks -notcontains 'no-rt-fog' -and (($marks -contains 'rt-fog-local') -or $localDefault)   # no-rt-fog-local wins (the sixth step review's M1)
                $local=if($localOn){ '"local":true,' }else{ '"local":false,' }
                if(-not $startupRow.Contains($local)){ throw "$($r.run): the native_rt_fog row lacks $local, the chain stops" }
                $localCut=if($marks -contains 'rt-fog-local' -and $localOn){ '"local_cutscene":true,' }else{ '"local_cutscene":false,' }
                if($localDefault -and -not $startupRow.Contains($localCut)){ throw "$($r.run): the native_rt_fog row lacks $localCut, the chain stops" }
                $shadowed=if($localOn -and $marks -notcontains 'rt-fog-local-unshadowed'){ '"local_shadowed":true,' }else{ '"local_shadowed":false,' }   # 5b.2
                if(-not $startupRow.Contains($shadowed)){ throw "$($r.run): the native_rt_fog row lacks $shadowed, the chain stops" }
                $failFlag=if($marks -contains 'rt-fog-fail-once'){ '"fail_once":true' }else{ '"fail_once":false' }   # then `}` (builds before the dump) or `,"dump":`
                if($startupRow -notmatch ([regex]::Escape($failFlag)+'[,}]')){ throw "$($r.run): the native_rt_fog row lacks $failFlag, the chain stops" }
                $dumpFlag=if($marks -contains 'rt-fog-dump'){ '"dump":true' }else{ '"dump":false' }   # then `}` (build-5b2dump) or `,"density":` (the density's builds)
                if(($marks -contains 'rt-fog-dump' -or $startupRow.Contains('"dump":')) -and $startupRow -notmatch ([regex]::Escape($dumpFlag)+'[,}]')){ throw "$($r.run): the native_rt_fog row lacks $dumpFlag, the chain stops" }
                $density=@($marks | Where-Object { $_ -match '^rt-fog-density-(\d+)$' } | ForEach-Object { [int]$Matches[1] } | Sort-Object -Descending)
                if($density.Count -eq 0 -and $startupRow.Contains('"density":') -and $startupRow -notmatch '"density":1[,}]'){ throw "$($r.run): a density in the native_rt_fog row without an rt-fog-density mark (a stale flag?), the chain stops" }   # the step review's L1
                if($density.Count -gt 0 -and $startupRow -notmatch ([regex]::Escape('"density":'+([double]$density[0]/100).ToString([cultureinfo]::InvariantCulture))+'[,}]')){ throw "$($r.run): rt-fog-density-$($density[0]).flag not taken (the native_rt_fog row's density), the chain stops" }
                # 5m: the matter's levers (rt-fog-matter is the three, rt-fog-noise-strong implies the noise): the startup row's flags, and the last state row's matter_mode bits (0x1000 noise, 0x2000 ground, 0x4000 self-shadow, 0x8000 strong) must be exactly the run's.
                $matterAsked=@($marks | Where-Object { $_ -in 'rt-fog-noise','rt-fog-noise-strong','rt-fog-ground','rt-fog-self-shadow','rt-fog-matter' }).Count -gt 0
                if($matterAsked -or $startupRow.Contains('"matter_mode":')){
                    $wantNoise=[bool]($marks | Where-Object { $_ -in 'rt-fog-noise','rt-fog-noise-strong','rt-fog-matter' });$wantStrong=$marks -contains 'rt-fog-noise-strong'
                    $wantGround=[bool]($marks | Where-Object { $_ -in 'rt-fog-ground','rt-fog-matter' });$wantSelf=[bool]($marks | Where-Object { $_ -in 'rt-fog-self-shadow','rt-fog-matter' })
                    $wantMode=$(if($wantNoise){ 0x1000 }else{ 0 }) + $(if($wantGround){ 0x2000 }else{ 0 }) + $(if($wantSelf){ 0x4000 }else{ 0 }) + $(if($wantStrong){ 0x8000 }else{ 0 })
                    foreach($pair in @(@('noise',$wantNoise),@('noise_strong',$wantStrong),@('ground',$wantGround),@('self_shadow',$wantSelf))){
                        $text="`"$($pair[0])`":$(if($pair[1]){ 'true' }else{ 'false' }),"
                        if(-not $startupRow.Contains($text)){ throw "$($r.run): the native_rt_fog row lacks $text (the matter's flag not taken or stale), the chain stops" } }
                    if(-not $startupRow.Contains("`"matter_mode`":$wantMode,")){ throw "$($r.run): the native_rt_fog row lacks `"matter_mode`":$wantMode, the chain stops" }
                    if(-not $failOnce -and [int]$last.matter_mode -ne $wantMode){ throw "$($r.run): the last native_rt_fog_state row's matter_mode is $($last.matter_mode), the run's flags make $wantMode, the chain stops" } }
                if($marks -contains 'rt-fog-dump' -and @(Get-ChildItem -LiteralPath (Split-Path $journal) -Filter 'rt-view-*-fog-light.rgba16f').Count -eq 0){ throw "$($r.run): rt-fog-dump.flag wrote no volume, the chain stops" }
                # 12.1 step 3, D-0335: the place's reference by default (bound 16), off with no-rt-fog-place or the identity; rt-fog-place the test flag of builds before it.
                # A D-0335 build: the place unless no-rt-fog-place or the identity (rt-fog-place.flag retired, refused); an older build: rt-fog-place (the final review's L6).
                $placeOn=if($startupRow.Contains('"default":"D-0335"')){ $marks -notcontains 'no-rt-fog-place' -and $marks -notcontains 'rt-fog-identity' }else{ $marks -contains 'rt-fog-place' -and $marks -notcontains 'rt-fog-identity' }   # older builds refused the place with the identity (the step review's L1)
                $bound=if($marks -contains 'rt-fog-albedo-free' -or $placeOn){ '"albedo_bound":16,' }else{ '"albedo_bound":1,' }
                if(-not $startupRow.Contains($bound)){ throw "$($r.run): the native_rt_fog row lacks $bound, the chain stops" }
                # 12.1 step 3: the place's reference (`"near":%g,"place":%s` then `}` from build-a1c on, or `,"place_level":` from build-a3b on; absent from earlier builds' rows).
                $place=if($placeOn){ '"place":true' }else{ '"place":false' }
                if(($placeOn -or $startupRow.Contains('"place":')) -and $startupRow -notmatch ([regex]::Escape($place)+'[,}]')){ throw "$($r.run): the native_rt_fog row lacks $place (no-rt-fog-place or the identity on a D-0335 build, rt-fog-place on an older one, or a stale flag), the chain stops" }
                # 12.1, the level-only arm (its step review's M1): `"place_level":true` exactly when the place is on and rt-fog-place-level is a mark, false otherwise (a stale flag stops the chain).
                if($marks -contains 'rt-fog-place-level' -and -not $placeOn){ throw "$($r.run): rt-fog-place-level with the place's reference off (native refuses it: the run would show D-0320's reference under the arm's tag), the chain stops" }   # the second step review's L3
                $level=if($placeOn -and $marks -contains 'rt-fog-place-level'){ '"place_level":true' }else{ '"place_level":false' }
                if(($marks -contains 'rt-fog-place-level' -or $startupRow.Contains('"place_level":')) -and $startupRow -notmatch ([regex]::Escape($level)+'[,}]')){ throw "$($r.run): the native_rt_fog row lacks $level (rt-fog-place-level not taken, or a stale flag), the chain stops" }
                # The fifth step review's M2: the place's reference in force, not only asked: the last state row's albedo reference ("none" before the first sampling); a "sky"
                # there (the place unwritten after a cut whose samples were all non-finite) stops the chain on purpose: rare, to be looked at (the tenth step review's L3).
                if($placeOn -and $last -and $last.PSObject.Properties['albedo_reference'] -and $last.albedo_reference -notin 'place','none'){ throw "$($r.run): the place's reference asked but the last fog state row's albedo_reference is $($last.albedo_reference) (the place not written at that sampling: D-0320's pair drawn, place_valid false in native_rt_fog_reference), the chain stops" }
                # The tenth step review's L4: the bound the CPU counted against, the shader's: 16 against the place, or the sky with rt-fog-albedo-free off the place; 1 otherwise.
                if($last -and $last.PSObject.Properties['albedo_bound_used'] -and $last.albedo_reference -ne 'none'){
                    $wantUsed=if($last.albedo_reference -eq 'place' -or (-not $placeOn -and $marks -contains 'rt-fog-albedo-free')){ 16 }else{ 1 }
                    if([double]$last.albedo_bound_used -ne $wantUsed){ throw "$($r.run): the last fog state row's albedo_bound_used is $($last.albedo_bound_used), not $wantUsed ($($last.albedo_reference)), the chain stops" } }
                # 5d: the near medium's factor (`"density":%g,"near":%g` then `}` or `,"place":`; absent from earlier builds' rows): 4 with rt-fog-near-4, 2 with rt-fog-near-2, 1 with rt-fog-near, else 0.
                $wantNear=if($marks -contains 'rt-fog-near-4'){ 4 }elseif($marks -contains 'rt-fog-near-2'){ 2 }elseif($marks -contains 'rt-fog-near'){ 1 }else{ 0 }
                if(($wantNear -gt 0 -or $startupRow.Contains('"near":')) -and $startupRow -notmatch ([regex]::Escape("`"near`":$wantNear")+'[,}]')){ throw "$($r.run): the native_rt_fog row lacks `"near`":$wantNear (rt-fog-near / -near-2 / -near-4 not taken, or a stale flag), the chain stops" }
                $g=if($marks -contains 'rt-fog-g0'){ '"g":0,' }elseif($marks -contains 'rt-fog-g6'){ '"g":0.6,' }else{ '"g":0.2,' }
                if(-not $startupRow.Contains($g)){ throw "$($r.run): the native_rt_fog row lacks $g, the chain stops" } }
            else{
                if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fog","on":false')){ throw "$($r.run): no native_rt_fog row with on false (no-rt-fog.flag not taken), the chain stops" }
                foreach($row in @(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_state"' | ForEach-Object { $_.Line })){
                    if([int64]($row | ConvertFrom-Json).served -gt 0){ throw "$($r.run): a fog state row served frames under no-rt-fog.flag, the chain stops" } } } }
        if($marks -contains 'fog-no-contrast' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_fog_no_contrast","on":true')){ throw "$($r.run): fog-no-contrast.flag not taken, the chain stops" }
        # 5d's step review L4: no-rt-sun-shaft proved by its startup row (test_off true), and absent where not asked; no-yebis-shafts by the native_yebis_shafts_state row (an older build has no native_yebis_shafts_state row, then that check is skipped); the setting and state checks in the parts shafts, openings and sunlight (5e's step review M5).
        if($r.args.BootstrapMode -eq 'Native'){
            $sunRow=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_shaft"' | ForEach-Object { $_.Line } | Where-Object { $_.Contains('"armed":') })   # the startup row (the placement's later rows carry no test_off)
            if($marks -contains 'no-rt-sun-shaft' -and -not ($sunRow.Count -and $sunRow[-1].Contains('"test_off":true'))){ throw "$($r.run): no-rt-sun-shaft.flag not taken (the native_rt_sun_shaft row), the chain stops" }
            if($marks -notcontains 'no-rt-sun-shaft' -and $sunRow.Count -and $sunRow[-1].Contains('"test_off":true')){ throw "$($r.run): no-rt-sun-shaft.flag taken without it in the run's marks (a stale flag?), the chain stops" }
            # The placement is expected under rt-sun-shaft, or on a build before D-0324 (no "test_on" in its row) without no-rt-sun-shaft and rt-sun-light; its row's "on" says it (step review 5's L2).
            if($marks -contains 'rt-sun-shaft' -and -not $sunRow.Count){ throw "$($r.run): rt-sun-shaft in the marks and no native_rt_sun_shaft startup row, the chain stops" }   # step review 6's L1
            if($sunRow.Count){ $old=-not $sunRow[-1].Contains('"test_on":')
                $expect=($marks -contains 'rt-sun-shaft') -or ($old -and $marks -notcontains 'no-rt-sun-shaft' -and $marks -notcontains 'rt-sun-light')
                if($expect -ne $sunRow[-1].Contains('"on":true')){ throw "$($r.run): the sun-shaft placement $(if($expect){'expected but off'}else{'on but not asked (a stale flag?)'}) (the native_rt_sun_shaft row), the chain stops" } }
            # rt-sun-light (option 3): its startup row's "light":true, and "light":false elsewhere (a build before it has no "light" field: not checked); with it, a native_rt_sun_light row turned on in play.
            if($marks -contains 'rt-sun-light' -and -not ($sunRow.Count -and $sunRow[-1].Contains('"light":true'))){ throw "$($r.run): rt-sun-light.flag not taken (the native_rt_sun_shaft row), the chain stops" }
            if($marks -notcontains 'rt-sun-light' -and $sunRow.Count -and $sunRow[-1].Contains('"light":true')){ throw "$($r.run): rt-sun-light on without it in the run's marks (a stale flag?), the chain stops" }
            if($marks -contains 'rt-sun-light' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_sun_light","on":true')){ throw "$($r.run): no native_rt_sun_light row on (the disc's turn never published), the chain stops" }
            # 5e's step review 9's L1: the woods' test tools proved taken by their startup rows (a build without them, or a refused witness, writes none).
            if($marks -contains 'rt-gi-skip-alpha' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_gi_skip_alpha","on":true')){ throw "$($r.run): rt-gi-skip-alpha.flag not taken, the chain stops" }
            # Step review 10's L6: absent where not asked (a stale flag).
            foreach($tool in @(@{mark='rt-gi-skip-alpha';row='"event":"native_rt_gi_skip_alpha","on":true'},@{mark='rt-hit-witness';row='"event":"native_rt_hit_witness","on":true'},@{mark='rt-sky-witness';row='"event":"native_rt_sky_witness","on":true'})){
                if($marks -notcontains $tool.mark -and (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern $tool.row)){ throw "$($r.run): $($tool.mark) on without it in the run's marks (a stale flag?), the chain stops" } }
            if($marks -contains 'rt-hit-witness' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_hit_witness","on":true')){ throw "$($r.run): rt-hit-witness.flag not taken, the chain stops" }
            if($marks -contains 'rt-sky-witness' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_sky_witness","on":true')){ throw "$($r.run): rt-sky-witness.flag not taken, the chain stops" }
            # The final review's M2: the woods' other tools proved taken by their own rows (a fill or ambient witness refused writes "on":false);
            # the probes' and the exposure's removal by their rows' absence; rt-bounces-* refused at the RT level (bounces apply at the PT level only).
            # 5j: the dose taken (its startup row on at its dose), its state row counting traced frames (and GB4's scale draws at 50), none without the flag.
            $cv=@($marks | Where-Object { $_ -match '^rt-cover-light-(\d+)$' } | ForEach-Object { [int]$Matches[1] })
            if($cv.Count){ $dose=$(if($cv[0] -eq 50){ '0.5' }else{ '1.0' })
                # D-0328's step review H1: since D-0328 the row reads "on":true,"default":true,"dose":... (5j's builds: "on":true,"dose":...).
                if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern @("""event"":""native_rt_cover_light"",""on"":true,""dose"":$dose","""event"":""native_rt_cover_light"",""on"":true,""default"":true,""dose"":$dose"))){ throw "$($r.run): rt-cover-light-$($cv[0]).flag not taken at $dose, the chain stops" }
                $cs=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_cover_light_state"' | ForEach-Object { $_.Line | ConvertFrom-Json })
                if(-not $cs.Count -or [int64]$cs[-1].frames -le 0 -or ($cv[0] -eq 50 -and [int64]$cs[-1].scaled -le 0) -or ($cv[0] -eq 100 -and [int64]$cs[-1].scaled -ne 0) -or $cs[-1].failure){ throw "$($r.run): the cover light's state row does not show its frames (or GB4's scale draws), the chain stops" }
                & $say "CHECK $($r.run): $($cs[-1] | ConvertTo-Json -Compress)" }
            # D-0328 (its step review's H1): the cover is the default; on without a mark is a stale flag only on 5j's builds (no "default" in the row), and on beside no-rt-cover-light is wrong.
            elseif(Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_cover_light","on":true,"dose"'){ throw "$($r.run): the cover light on without its flag (a stale flag?), the chain stops" }
            elseif(($marks -contains 'no-rt-cover-light') -and (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_cover_light","on":true')){ throw "$($r.run): the cover on despite no-rt-cover-light, the chain stops" }
            foreach($tool in @(@{mark='rt-fill-witness';row='"event":"native_rt_fill_witness","on":true'},@{mark='rt-baked-ambient';row='"event":"native_rt_baked_ambient","on":true'},@{mark='rt-sky-diffuse-x4';row='"event":"native_rt_sky_diffuse","scale":4'})){
                if($marks -contains $tool.mark -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern $tool.row)){ throw "$($r.run): $($tool.mark).flag not taken, the chain stops" } }
            # D-0325's step review L4: no-rt-sun-zones taken where the build has the zones (its row off with test_off), so a C arm is C.
            if($marks -contains 'no-rt-sun-zones'){ $zr=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_zones"' | ForEach-Object { $_.Line })
                if($zr.Count -and -not $zr[-1].Contains('"on":false,"default":true,"zones":1,"test_off":true')){ throw "$($r.run): no-rt-sun-zones.flag not taken, the chain stops" } }
            # 5h: rt-fill-traced taken (its startup row) and drawn (the last state row: frames, none refused, not off, at most 1 % missed, unshadowed 0,
            # or every frame under rt-fill-traced-open); none without the mark.
            if($marks -contains 'rt-fill-traced'){ if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fill_traced","on":true')){ throw "$($r.run): rt-fill-traced.flag not taken, the chain stops" }
                # Step review 14's M2: the run's last state row (the rows are totals), so a tool that turned itself off later fails the run.
                $fillState=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fill_traced_state"' | Select-Object -Last 1 | Where-Object { $j=$_.Line | ConvertFrom-Json
                    $j.frames -gt 0 -and $j.refused -eq 0 -and $j.off -ne $true -and $(if($marks -contains 'rt-fill-traced-open'){ $j.unshadowed -eq $j.frames }else{ $j.unshadowed -eq 0 }) -and $j.missed -le $j.frames/100 })
                if(($marks -contains 'rt-fill-traced-open') -ne [bool](Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fill_traced_open"')){ throw "$($r.run): the open variant's row does not match its mark, the chain stops" }
                if(-not $fillState.Count){ throw "$($r.run): the traced fills' last state row: no frame, refused, off, unshadowed or more than 1 % missed (native_rt_fill_traced_state), the chain stops" }; & $say "CHECK $($r.run): $($fillState[-1].Line)" }
            elseif(Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fill_traced","on":true'){ throw "$($r.run): rt-fill-traced on without its mark (a stale flag?), the chain stops" }
            # 5c.1: rt-fog-forward taken (its startup row) and working (the last state row: patched and frames above 0, an empty failure); none without the mark.
            if($marks -contains 'rt-fog-forward'){ if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fog_forward","on":true')){ throw "$($r.run): rt-fog-forward.flag not taken, the chain stops" }
                $forwardState=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_forward_state"' | Select-Object -Last 1 | Where-Object { $j=$_.Line | ConvertFrom-Json
                    $j.patched -gt 0 -and $j.frames -gt 0 -and -not $j.failure })
                if(Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fog_forward_failed"'){ throw "$($r.run): the forward rows' tool failed (native_rt_fog_forward_failed), the chain stops" }   # step review 18's M1
                $mapFailed=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_forward_state"' | ForEach-Object { $_.Line | ConvertFrom-Json } | Where-Object { $_.PSObject.Properties.Name -contains 'map_failed' -and [int64]$_.map_failed -gt 0 })
                if($mapFailed.Count){ throw "$($r.run): a fog readback's map failed (map_failed $($mapFailed[-1].map_failed)), the chain stops" }   # step review 19's M1 (rows from build-5c3 on)
                if(-not $forwardState.Count){ throw "$($r.run): the forward rows' last state row: nothing patched, no fog frame or a failure (native_rt_fog_forward_state), the chain stops" }; & $say "CHECK $($r.run): $($forwardState[-1].Line)" }
            elseif(Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fog_forward","on":true'){ throw "$($r.run): rt-fog-forward on without its mark (a stale flag?), the chain stops" }
            # 5c.2: rt-fog-effects taken (its startup row) and working (the last state row: some block queried, patched or without a state, none off or
            # refused; step review 30's M1); none without the mark.
            if($marks -contains 'rt-fog-effects'){ if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fog_effects","on":true')){ throw "$($r.run): rt-fog-effects.flag not taken, the chain stops" }
                $effectsState=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_effects_state"' | Select-Object -Last 1 | Where-Object { $j=$_.Line | ConvertFrom-Json
                    [int64]$j.patched+[int64]$j.without_state -gt 0 -and [int64]$j.off -eq 0 -and [int64]$j.refused -eq 0 })
                if(-not $effectsState.Count){ throw "$($r.run): the effects' last state row: no block queried (patched and without_state 0), some off or refused (native_rt_fog_effects_state), the chain stops" }; & $say "CHECK $($r.run): $($effectsState[-1].Line)" }
            elseif(Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fog_effects","on":true'){ throw "$($r.run): rt-fog-effects on without its mark (a stale flag?), the chain stops" }
            # 5c.3: each veil mode taken (its startup row) and working (the last state row: the mode on, its rows patched, its pass drawn, no failure: refusal reason 5);
            # none without its mark. The other refusals (unsorted rows, no 0x1F row, the fog not applied, no record, no water frame) are logged, not judged.
            if(Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_fog_veil_failed"'){ throw "$($r.run): the veil tool failed (native_rt_fog_veil_failed), the chain stops" }
            $veilLast=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_veil_state"' | Select-Object -Last 1 | ForEach-Object { $_.Line | ConvertFrom-Json })
            foreach($v in @(@{mark='rt-fog-veil-sky';mode='sky';at=0;rows='sky_rows';on='sky_on';refused='refused_sky'},@{mark='rt-fog-veil-water';mode='water';at=1;rows='water_rows';on='water_on';refused='refused_water'})){
                $taken=Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern """event"":""native_rt_fog_veil"",""mode"":""$($v.mode)"",""on"":true"
                if($marks -contains $v.mark){ if(-not $taken){ throw "$($r.run): $($v.mark).flag not taken, the chain stops" }
                    if(-not $veilLast.Count){ throw "$($r.run): no native_rt_fog_veil_state row, the chain stops" }; $s=$veilLast[-1]
                    if($s.($v.on) -ne $true -or [int64]$s.($v.rows) -le 0 -or [int64]@($s.frames)[$v.at] -le 0 -or [int64]@($s.($v.refused))[5] -ne 0 -or $s.failure){ throw "$($r.run): the $($v.mode) veil's last state row: off, no row patched, no pass drawn or a failure ($($veilLast[-1] | ConvertTo-Json -Compress)), the chain stops" }
                    & $say "CHECK $($r.run): $($s | ConvertTo-Json -Compress)" }
                elseif($taken){ throw "$($r.run): $($v.mark) on without its mark (a stale flag?), the chain stops" } }
            # canopy: its marks taken (the PT level's row and Ray Reconstruction's frames; the GI's skip row).
            if($marks -contains 'rt-pt'){ $lv=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_level"' | ForEach-Object { $_.Line | ConvertFrom-Json })
                if(-not $lv.Count -or $lv[-1].level -ne 'pt'){ throw "$($r.run): the PT level not taken (native_rt_level), the chain stops" }
                $df=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_dlss_frames"' | ForEach-Object { $_.Line | ConvertFrom-Json })
                if(-not $df.Count -or [int64]$df[-1].rr_frames -le 0 -or (Select-String -LiteralPath $journal -Quiet -Pattern '"event":"native_(rr|dlss)_latched_off"')){ throw "$($r.run): the PT level without Ray Reconstruction's frames, the chain stops" } }
            if(($marks -contains 'rt-gi-skip-alpha') -ne [bool](Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_gi_skip_alpha","on":true')){ throw "$($r.run): rt-gi-skip-alpha's row does not match its mark, the chain stops" }
            if($marks -contains 'no-rt-probes' -and (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_probes","on":true')){ throw "$($r.run): no-rt-probes.flag not taken, the chain stops" }
            if($marks -contains 'no-auto-exposure' -and (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_auto_exposure"')){ throw "$($r.run): no-auto-exposure.flag not taken, the chain stops" }
            if(@($marks | Where-Object { $_ -like 'rt-bounces-*' }).Count -and (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_level","level":"rt"')){ throw "$($r.run): rt-bounces at the RT level (bounces apply at the PT level only), the chain stops" }
            # Step review 14's L4: at the PT level the bounces asked must be the level row's.
            foreach($b in @($marks | Where-Object { $_ -match '^rt-bounces-(\d+)$' })){ $want=($b -replace '^rt-bounces-','')
                if(-not (Select-String -LiteralPath $journal -Quiet -Pattern ('"event":"native_rt_level".*"bounces":'+$want+'[,}]'))){ throw "$($r.run): $b.flag not taken (the level row's bounces), the chain stops" } }
            # Step review 11's H1: woods7's census row from build-5e17 or later (its wind-moved models counted); step review 12's M2: from
            # build-5e18 the posed models the wind moves apart (skinned_wind), required under every prefix but i144-wd7 (build-5e17's series).
            if($Part -eq 'woods7' -and -not (Select-String -LiteralPath $journal -Quiet -Pattern '"event":"native_rt_overhead",.*"wind_sampled":')){ throw "$($r.run): no census row with wind_sampled (an older build?), the chain stops" }
            if($Part -eq 'woods7' -and $Prefix -ne 'i144-wd7' -and -not (Select-String -LiteralPath $journal -Quiet -Pattern '"event":"native_rt_overhead",.*"skinned_wind":')){ throw "$($r.run): no census row with skinned_wind (build-5e18 or later), the chain stops" }
            # 5e's step review M3, M5: under rt-sun-light a disc row turned in play after a model's first update (`updates` counts the engine's
            # updates and the turn's refreshes: the final review's L11; at the High Wall the qualifying row is a refresh).
            # Required where a listed sky was loaded (Snowfield's sky is a map piece with no disc, i144-sl6; Irithyll's moon no listed model, i144-sl7: said,
            # not required); the High Wall's eclipse sky (o008960) must load (step review 9's L2: a sky no longer recognised fails there).
            $listedSky=[bool](Select-String -LiteralPath $journal -Pattern '"event":"native_rt_sun_disc_model".*"listed":true' -Quiet)
            if($marks -contains 'rt-sun-light' -and $r.place -eq 'highwall' -and -not $listedSky){ throw "$($r.run): no listed sky loaded at the High Wall (its eclipse sky not recognised), the chain stops" }
            if($marks -contains 'rt-sun-light' -and -not $listedSky){ & $say "CHECK $($r.run): no listed sky loaded (no disc to turn)" }
            if($marks -contains 'rt-sun-light' -and $listedSky){
                $disc=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_disc"' | ForEach-Object { $_.Line | ConvertFrom-Json } | Where-Object { [int]$_.turned -gt 0 -and [int64]$_.updates -gt 1 })
                if(-not $disc.Count){ throw "$($r.run): no native_rt_sun_disc row with a row turned after the first update (the drawn disc not moved, or its pose frozen), the chain stops" }
                # The final review's H1: the turned sky casts no shadow (5f: the sky's rule, every sky, its native_rt_sky_uncast row; build-5e20's flag-only native_rt_sun_disc_uncast is gone).
                if($r.place -eq 'highwall' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_sky_uncast"')){ throw "$($r.run): the sky's casters' bits not cleared (no native_rt_sky_uncast row; an older build?), the chain stops" } }
            # 5f (5e's final review M5): the sky's rule by default, its row where the High Wall's and the Road's sky (o008960) loads; none under rt-sky-casts.
            # 5g: the turn's startup row as asked (on, its turn and height), then its applied rows at the Peak's map area; none without the flags.
            if($Part -eq 'peakcover' -and $r.args.BootstrapMode -eq 'Native' -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_cover_light","on":true')){ throw "$($r.run): the cover (D-0328) not on, the chain stops" }
            if($Part -in @('peaksun','peak115','roadsun','peakcover')){ $area=$(if($r.place -eq 'road'){ 133000000 }else{ 132000000 })   # the Road's map area (m33), the Peak's (m32)
                $turnRow=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_turn"' | ForEach-Object { $_.Line })
                $t=@($marks | Where-Object { $_ -match '^rt-sun-turn-(\d+)$' } | ForEach-Object { [int]$Matches[1] });$hh=@($marks | Where-Object { $_ -match '^rt-sun-high-(\d+)$' } | ForEach-Object { [int]$Matches[1] })
                if($t.Count -or $hh.Count){ $want="""on"":true,""turn"":$(if($t.Count){ $t[0] }else{ 0 }),""high"":$(if($hh.Count){ $hh[0] }else{ 0 })"
                    if(-not $turnRow.Count -or -not ($turnRow[-1].Contains("$want}") -or $turnRow[-1].Contains("$want,""turn_step"""))){ throw "$($r.run): the native_rt_sun_turn row is not $want, the chain stops" }
                    # Its step review's M1: an applied row in the Peak's map area (132xxxxxx) with a direction; M2: the records and the shadow moved.
                    $applied=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_turn_applied"' | Where-Object { $j=$_.Line | ConvertFrom-Json
                        $j.reason -eq '' -and $j.count -gt 0 -and [int64]$j.areas[0] -ge $area -and [int64]$j.areas[0] -lt $area+1000000 -and ([math]::Abs($j.applied[0])+[math]::Abs($j.applied[1])+[math]::Abs($j.applied[2])) -gt 0.5 -and
                        # Step review 14's L5: a turn without a height checked on the vectors (atan2(z, x) turned by it within half a degree, the same elevation).
                        ($hh.Count -or -not $t.Count -or $(
                            $az=([math]::Atan2($j.applied[2],$j.applied[0])-[math]::Atan2($j.sun[2],$j.sun[0]))*180/[math]::PI;$az=(($az%360)+360)%360
                            # Step review 15's L3: the elevation as the native side takes it, the sun's y over its length.
                            $len=[math]::Sqrt($j.sun[0]*$j.sun[0]+$j.sun[1]*$j.sun[1]+$j.sun[2]*$j.sun[2])
                            [math]::Abs($az-$t[0]) -lt 0.5 -and $len -gt 0 -and [math]::Abs($j.applied[1]-$j.sun[1]/$len) -lt 0.002)) })
                    if(-not $applied.Count){ throw "$($r.run): no native_rt_sun_turn_applied row in the place's map area with a direction, the chain stops" }
                    # Step review 10's L3: a state row taken while the turn stood (count above zero), not the last one; H1: no two applied rows alike in a row.
                    # Step review 11's L1: that state row after the first applied row at the Peak (the totals restart at each take; the row names no area).
                    $state=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_turn_state"' | Where-Object { $j=$_.Line | ConvertFrom-Json
                        $_.LineNumber -gt $applied[0].LineNumber -and $j.count -gt 0 -and $j.records_moved_total -gt 0 -and $j.shadow_moved_total -gt 0 })
                    if(-not $state.Count){ throw "$($r.run): the turn moved no light record or no shadow (native_rt_sun_turn_state), the chain stops" }
                    $rows=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_turn_applied"' | ForEach-Object { $_.Line })
                    for($k=1;$k -lt $rows.Count;++$k){ if($rows[$k] -eq $rows[$k-1]){ throw "$($r.run): two applied rows alike in a row (the row's change test), the chain stops" } }
                    & $say "CHECK $($r.run): $($applied[-1].Line)"; & $say "CHECK $($r.run): $($state[-1].Line)" }
                elseif($turnRow.Count){ throw "$($r.run): a native_rt_sun_turn row without its flags (a stale flag?), the chain stops" } }
            # D-0325: the zones' row as asked; by default an applied row at the Peak's map area from its zone's row and the records and the shadow moved after it;
            # under no-rt-sun-zones none.
            if($Part -in @('d328','coverpt')){ $coverRow=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_cover_light"' | ForEach-Object { $_.Line })
                $want=$(if($marks -contains 'no-rt-cover-light'){ '"on":false,"default":true,"dose":0,' }else{ '"on":true,"default":true,"dose":1.0' })
                if(-not $coverRow.Count -or -not $coverRow[-1].Contains($want)){ throw "$($r.run): the native_rt_cover_light row is not $want, the chain stops" }
                # D-0328's step review M1: the cover drawn (its state row's frames; none under no-rt-cover-light), and at the Peak the disc's pitch journalled
                # (native_rt_sun_disc's pitch_deg: above 1 degree on a turned row by default, 0 on every row under rt-sun-disc-yaw-only).
                $cs=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_cover_light_state"' | ForEach-Object { $_.Line | ConvertFrom-Json })
                if($marks -contains 'no-rt-cover-light'){ if(@($cs | Where-Object { [int64]$_.frames -gt 0 }).Count){ throw "$($r.run): cover frames under no-rt-cover-light, the chain stops" } }
                elseif(-not $cs.Count -or [int64]$cs[-1].frames -le 0 -or [int64]$cs[-1].scaled -ne 0 -or $cs[-1].failure){ throw "$($r.run): the cover's state row does not show its frames at dose 1, the chain stops" }
                if($r.place -eq 'peak'){ $disc=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_disc"' | ForEach-Object { $_.Line | ConvertFrom-Json } | Where-Object { [int]$_.turned -gt 0 })
                    if(-not $disc.Count){ throw "$($r.run): no turned native_rt_sun_disc row at the Peak, the chain stops" }
                    if($marks -contains 'rt-sun-disc-yaw-only'){ if(@($disc | Where-Object { [double]$_.pitch_deg -ne 0 }).Count){ throw "$($r.run): a pitch under rt-sun-disc-yaw-only, the chain stops" } }
                    elseif(-not @($disc | Where-Object { [double]$_.pitch_deg -gt 1 }).Count){ throw "$($r.run): the disc not raised (no pitch_deg above 1), the chain stops" }
                    & $say "CHECK $($r.run): pitch_deg $(@($disc | ForEach-Object { ([double]$_.pitch_deg).ToString([cultureinfo]::InvariantCulture) } | Select-Object -Unique) -join ' ')" }   # the final review's L1: one locale, spaces between
                if(-not ($marks -contains 'rt-sun-disc-yaw-only') -and (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_sun_disc_yaw_only","on":true')){ throw "$($r.run): yaw-only on without its mark (a stale flag?), the chain stops" }
                if(($marks -contains 'rt-cover-shadowed') -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_cover_shadowed","on":true')){ throw "$($r.run): rt-cover-shadowed not taken, the chain stops" }
                if(($marks -contains 'rt-sun-disc-yaw-only') -and -not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern '"event":"native_rt_sun_disc_yaw_only","on":true')){ throw "$($r.run): rt-sun-disc-yaw-only not taken, the chain stops" } }
            if($Part -eq 'peakzone'){ $zoneRow=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_zones"' | ForEach-Object { $_.Line })
                $off=$marks -contains 'no-rt-sun-zones';$want=$(if($off){ '"on":false,"default":true,"zones":1,"test_off":true' }else{ '"on":true,"default":true,"zones":1,"test_off":false}' })
                if(-not $zoneRow.Count -or -not $zoneRow[-1].Contains($want)){ throw "$($r.run): the native_rt_sun_zones row is not $want, the chain stops" }
                $applied=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_turn_applied"' | Where-Object { $j=$_.Line | ConvertFrom-Json
                    # Its step review's L3: the vectors, not the row's echo: the azimuth turned 45 degrees (D-0329 from tranche 6's rest on; 120 from build-5c3, D-0326; 135 before, D-0325) (atan2(z, x), within half a degree) at the same elevation.
                    $az=([math]::Atan2($j.applied[2],$j.applied[0])-[math]::Atan2($j.sun[2],$j.sun[0]))*180/[math]::PI;$az=(($az%360)+360)%360
                    $j.reason -eq '' -and $j.count -gt 0 -and $j.zones -eq $true -and [math]::Abs($az-45) -lt 0.5 -and [math]::Abs($j.applied[1]-$j.sun[1]/[math]::Sqrt($j.sun[0]*$j.sun[0]+$j.sun[1]*$j.sun[1]+$j.sun[2]*$j.sun[2])) -lt 0.002 -and
                        [int64]$j.areas[0] -ge 132000000 -and [int64]$j.areas[0] -lt 133000000 })
                if($off){ if($applied.Count){ throw "$($r.run): an applied row under no-rt-sun-zones, the chain stops" } }
                else{ if(-not $applied.Count){ throw "$($r.run): no applied row at the Peak from its zone's row, the chain stops" }
                    $state=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sun_turn_state"' | Where-Object { $j=$_.Line | ConvertFrom-Json
                        $_.LineNumber -gt $applied[0].LineNumber -and $j.count -gt 0 -and $j.records_moved_total -gt 0 -and $j.shadow_moved_total -gt 0 })
                    if(-not $state.Count){ throw "$($r.run): the zone's turn moved no light record or no shadow, the chain stops" }
                    & $say "CHECK $($r.run): $($applied[-1].Line)"; & $say "CHECK $($r.run): $($state[-1].Line)" } }
            if($Part -in @('sky','sunplace')){ $skyRows=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_sky_uncast"' | ForEach-Object { $_.Line })
                if($marks -contains 'rt-sky-casts' -and $skyRows.Count){ throw "$($r.run): rt-sky-casts.flag not taken (a native_rt_sky_uncast row), the chain stops" }
                if($marks -notcontains 'rt-sky-casts' -and $r.place -in @('highwall','road') -and -not $skyRows.Count){ throw "$($r.run): no native_rt_sky_uncast row where o008960 loads (the sky's rule not met), the chain stops" }
                # Step review 1's M2: every row's mask without a caster's bit (sun 0x02, local 0x04, local added 0x40), and o008960's row where it loads;
                # L3: the native_rt_sky_casts startup row says the flag both ways (none: a build before 5f).
                foreach($row in $skyRows){ $j=$row | ConvertFrom-Json
                    if(([Convert]::ToInt32([string]$j.mask,16) -band 0x46) -ne 0){ throw "$($r.run): a sky kept a caster's bit ($($j.model) mask $($j.mask)), the chain stops" } }
                if($marks -notcontains 'rt-sky-casts' -and $r.place -in @('highwall','road') -and -not @($skyRows | Where-Object { $_.Contains('"model":"o008960"') }).Count){ throw "$($r.run): no native_rt_sky_uncast row for o008960 (the sky the rule was written for), the chain stops" }
                $want=$(if($marks -contains 'rt-sky-casts'){ '"event":"native_rt_sky_casts","on":true' }else{ '"event":"native_rt_sky_casts","on":false' })
                if(-not (Select-String -LiteralPath $journal -SimpleMatch -Quiet -Pattern $want)){ throw "$($r.run): no $want startup row (the flag not read as asked, or a build before 5f), the chain stops" }
                # The final review's M1 and M2 (a build with the walk row's "sky_surfaces"): every sky has a forward-only slice (class 0x80), and the
                # walk row says how many have a surface slice (fog_apply's ray only then; none under rt-sky-casts).
                $walkRows=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_local_all_casters"' | ForEach-Object { $_.Line } | Where-Object { $_.Contains('"sky_surfaces":') })
                if($walkRows.Count){ foreach($row in $skyRows){ $j=$row | ConvertFrom-Json
                        if(([Convert]::ToInt32([string]$j.classes,16) -band 0x80) -eq 0){ throw "$($r.run): a sky without a forward-only slice ($($j.model) classes $($j.classes)), the chain stops" } }
                    if($marks -contains 'rt-sky-casts' -and @($walkRows | Where-Object { -not $_.Contains('"sky_surfaces":0') }).Count){ throw "$($r.run): sky surfaces counted under rt-sky-casts, the chain stops" }
                    & $say "CHECK $($r.run): $($walkRows[-1])" }
                foreach($row in $skyRows){ & $say "CHECK $($r.run): $row" } }
            # The second step review's M1: the screen shafts draw only with the Graphics light-shafts setting too (the native_settings row's values);
            # step review 3's L4: checked before the state row, whose "on" holds the setting (a setting off would otherwise read as a stale flag).
            if($Part -in @('shafts','openings','sunlight','bridge','bridgem2','doorbridge110','control111') -and $marks -notcontains 'no-yebis-shafts'){
                $settingsRow=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_settings"' | ForEach-Object { $_.Line })
                if(-not $settingsRow.Count -or -not (($settingsRow[-1] | ConvertFrom-Json).values.shafts -eq $true)){ throw "$($r.run): the Graphics light-shafts setting is off (the native_settings row), the screen shafts were not drawn, the chain stops" } }
            $yebisRow=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_yebis_shafts_state"' | ForEach-Object { $_.Line })
            if($Part -in @('shafts','openings','sunlight','bridge','bridgem2','doorbridge110','control111') -and $yebisRow.Count){
                $wantOn=if($marks -contains 'no-yebis-shafts'){ '"on":false' }else{ '"on":true' }
                if(-not $yebisRow[-1].Contains($wantOn)){ throw "$($r.run): the native_yebis_shafts_state row lacks $wantOn (no-yebis-shafts.flag not taken, or a stale flag), the chain stops" }
                # Step review 3's L3: under no-yebis-shafts the row must name the flag itself ("on":false alone could come from the setting or a pass off).
                if($marks -contains 'no-yebis-shafts' -and -not $yebisRow[-1].Contains('"test_off":"no-yebis-shafts.flag"')){ throw "$($r.run): the native_yebis_shafts_state row lacks test_off (no-yebis-shafts.flag not taken), the chain stops" } } }
