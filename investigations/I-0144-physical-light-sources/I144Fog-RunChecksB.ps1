# D-0343 split, its second file (the final review's L6 at D-0348's merge: I144Fog-RunChecks.ps1 past 60 KB): Run-I144Fog.ps1's each run's journal checks after
# I144Fog-RunChecks.ps1's (the walks' rows, the mist's places and fades, the roof pre-pass's), read before the loop and dot-sourced in its scope after the first file's.
        # D-0350 (part zones116; its fix review's L2): the default arm (116d) took the three rows by place (native_rt_local_place on, the cover's startup row by_place true, a
        # native_place_rules row at the place's keys with the cover's factor 0.5 and, in m45, the effect family's bit 64, the mist's place row at level 255, none); the way back (116b)
        # none of them (the local rule test_off, the cover's test_full and by_place false, no place rows: the mist at level 1 everywhere).
        if($Part -eq 'zones116' -and $r.args.BootstrapMode -eq 'Native'){ $read={ param($e) @(Select-String -LiteralPath $journal -SimpleMatch -Pattern ('"event":"'+$e+'"') | ForEach-Object { $_.Line | ConvertFrom-Json }) }
            $local=& $read 'native_rt_local_place'; $cover=& $read 'native_rt_cover_light'; $rules=& $read 'native_place_rules'; $mist=& $read 'native_rt_fog_mist_place'
            $aabb=if($r.run -match '-(snowfield|chapel)-'){ 4500 }else{ 3700 }; $atPlace={ param($row) @([int64]$row.area_a,[int64]$row.area_b | Where-Object { $_ -lt 200000000 -and $_ -ge 1000000 -and ([math]::Floor($_/10000))%10000 -eq $aabb }).Count -gt 0 }
            if($marks -contains 'no-rt-local-place'){
                if(-not @($local | Where-Object { -not $_.on -and $_.test_off -eq 'no-rt-local-place.flag' }).Count){ throw "$($r.run): no native_rt_local_place row off by no-rt-local-place.flag, the chain stops" }
                if(-not @($cover | Where-Object { $_.on -and -not $_.by_place -and $_.test_full }).Count){ throw "$($r.run): no native_rt_cover_light row on, by_place false and test_full, the chain stops" }
                if($rules.Count -or $mist.Count){ throw "$($r.run): place rows under the ways back ($($rules.Count) rules, $($mist.Count) mist), the chain stops" }
                & $say "CHECK $($r.run): the ways back held (the local rule off, the cover 1 everywhere, no place rows)" }
            else{
                if(-not @($local | Where-Object { $_.on -and $_.default }).Count){ throw "$($r.run): no native_rt_local_place row on by default, the chain stops" }
                if(-not @($cover | Where-Object { $_.on -and $_.by_place }).Count){ throw "$($r.run): no native_rt_cover_light row on and by place, the chain stops" }
                $families=if($aabb -eq 4500){ 64 }else{ 0 }
                $hit=@($rules | Where-Object { (& $atPlace $_) -and [double]$_.cover_factor -eq 0.5 -and [int]$_.local_families -eq $families -and $_.cover_by_place -and $_.local_by_place })
                if(-not $hit.Count){ throw "$($r.run): no native_place_rules row at the place (map block $aabb) with the cover's factor 0.5 and families $families, the chain stops" }
                if(-not @($mist | Where-Object { (& $atPlace $_) -and [int]$_.place_level -eq 255 }).Count){ throw "$($r.run): no native_rt_fog_mist_place row at the place at level 255 (none), the chain stops" }
                # the third step review's M2: the places kept to the end (no scale pipeline's failure dropped them): the last cover state row by place, no failure, frames scaled
                $coverState=& $read 'native_rt_cover_light_state'
                if(-not $coverState.Count -or -not $coverState[-1].by_place -or $coverState[-1].failure -or [int64]$coverState[-1].scaled -le 0){ throw "$($r.run): the last native_rt_cover_light_state row not by place, failed or with no frame scaled, the chain stops" }
                & $say "CHECK $($r.run): the rules by place held (keys $($hit[0].area_a)/$($hit[0].area_b), the cover 0.5, families $families, the mist none)" } }
        # 12.1 suite 10 (part walkblend; the blend play's default since 2026-12-07): the default arm blended the fade's two distinct strips (a native_grading_blend row blended:true,
        # found [1,1], from and to differ) and made blended volumes (native_grading_blends or native_grading_frame rows with blends > 0);
        # the no-grading-lut-blend arm none of these (the step review's M3, L1).
        if($Part -eq 'walkblend'){ $blendRows=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_grading_blend"' | ForEach-Object { $_.Line | ConvertFrom-Json })
            $countRows=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_grading_blends"' | ForEach-Object { $_.Line | ConvertFrom-Json })
            $frameRows=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_grading_frame"' | ForEach-Object { $_.Line | ConvertFrom-Json } | Where-Object { $_.open })
            $blends=[int64](@(@($frameRows | ForEach-Object { [int64]$_.blends }) + @($countRows | ForEach-Object { [int64]$_.blends }) + @([int64]0)) | Measure-Object -Maximum).Maximum
            if($marks -notcontains 'no-grading-lut-blend'){
                $two=@($blendRows | Where-Object { $_.blended -and @($_.found).Count -eq 2 -and $_.found[0] -eq 1 -and $_.found[1] -eq 1 -and $_.from -and $_.to -and $_.from -ne $_.to })
                if(-not $two.Count){ throw "$($r.run): no native_grading_blend row blending two distinct strips found at both ends, the chain stops" }
                if($blends -le 0){ throw "$($r.run): no blended volume made (blends 0), the chain stops" }
                & $say "CHECK $($r.run): the fade blended ($blends volumes; rows: $((@($blendRows | ForEach-Object { "$($_.from)>$($_.to) $($_.blended) $($_.why)" }) -join ', ')))" }
            elseif($blendRows.Count -or $blends -gt 0){ throw "$($r.run): the no-grading-lut-blend arm blended (native_grading_blend rows or blends > 0): the flag not read, the chain stops" } }
        # 12.1 suite 10 (part walksnap): the walk reached m31 in every arm, read from the engine's own area keys (native_shadow_state), the fog's place rows being absent under no-rt-fog
        if($Part -in 'walksnap','walkterms','walkblend'){ if(-not @(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_shadow_state"' | Where-Object { $_.Line -match '"keys":\[131000000,0,131000000,0,' }).Count){ throw "$($r.run): no native_shadow_state row with the keys 131000000 both sides: the walk did not reach m31, the chain stops" }
            & $say "CHECK $($r.run): the walk reached m31 (the engine's area keys 131000000)" }
        # 12.1 suite 8 (part border): the place rows show a level 1 view (place_level 0) after a level 3 one, and the fade's snap and frames as the arm asks (the last row counts
        # the first teleport's fade: a change's fade is counted in the next row).
        if($Part -in 'border','border2','walkfade'){ $mistRows=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_mist_place"' | ForEach-Object { $_.Line | ConvertFrom-Json })
            $stepArm=-not ($marks -contains 'rt-fog-mist-fade'); $seen3=$false; $crossed=$false   # the final review H1: the step the default again
            foreach($m in $mistRows){ if([int]$m.place_level -eq 3){ $seen3=$true }elseif($seen3 -and [int]$m.place_level -eq 0 -and -not $m.cutscene_view){ $crossed=$true } }
            if(-not $crossed){ throw "$($r.run): no place row of a level 1 view (place_level 0) after a level 3 one: the border not crossed, the chain stops" }
            # walkfade: the crossing walked into m31's place (131000000 both sides), not the place rows' end of run (no place, 4294967295)
            if($Part -eq 'walkfade' -and -not @($mistRows | Where-Object { [int64]$_.area_a -eq 131000000 -and [int64]$_.area_b -eq 131000000 -and [int]$_.place_level -eq 0 }).Count){ throw "$($r.run): no place row of 131000000 at level 0: the walk did not reach the border, the chain stops" }
            if(@($mistRows | Where-Object { [bool]$_.snap -ne $stepArm }).Count){ throw "$($r.run): a place row's snap is not $stepArm, the chain stops" }
            $fadeFrames=[int64](($mistRows | ForEach-Object { [int64]$_.fade_frames } | Measure-Object -Maximum).Maximum)   # border2 (one teleport): the largest row's, not the last's
            if(($stepArm -and $fadeFrames -ne 0) -or (-not $stepArm -and $fadeFrames -le 0)){ throw "$($r.run): the place rows' largest fade_frames $fadeFrames ($(if($stepArm){ '0 wanted under the step' }else{ 'above 0 wanted under the fade' })), the chain stops" }
            & $say "CHECK $($r.run): the border crossed (place levels $(($mistRows | ForEach-Object { $_.place_level }) -join ',')), snap $stepArm, fade_frames $fadeFrames" }
        # 12.1 suite 8 (the roof step review's M2, M3): the startup row's roof_cells and roof_check as the run's marks (builds with the fields); roofcheck's last reference row compared cells.
        # 12.1 suite 9: in a build with no-rt-fog-roof-cells.flag the pre-pass is the default with the mist (the row's mist above 0) unless the run carries that flag; before, rt-fog-roof-cells
        $fogStart=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog",' | ForEach-Object { $_.Line })
        $runDll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
        $roofDefault=(Test-Path -LiteralPath $runDll) -and [Text.Encoding]::Unicode.GetString([IO.File]::ReadAllBytes($runDll)).Contains('no-rt-fog-roof-cells.flag')
        $wantRoof=if($roofDefault){ $fogStart.Count -and $fogStart[-1] -match '"mist":([1-9][0-9]*)[,}]' -and $marks -notcontains 'no-rt-fog-roof-cells' }else{ $marks -contains 'rt-fog-roof-cells' }
        if($fogStart.Count -and $fogStart[-1].Contains('"roof_cells":')){ foreach($f in @(@($wantRoof,'roof_cells'),@(($marks -contains 'rt-fog-roof-check'),'roof_check'))){ $want="""$($f[1])"":$(if($f[0]){ 'true' }else{ 'false' })"
                if($fogStart[-1] -notmatch ([regex]::Escape($want)+'[,}]')){ throw "$($r.run): the native_rt_fog row lacks $want, the chain stops" } } }
        elseif($wantRoof -or $marks -contains 'rt-fog-roof-check'){ throw "$($r.run): a roof flag but no roof_cells field in the native_rt_fog row, the chain stops" }
        # the final review M3: the startup row's mist_fade as the run's mark (builds with the field)
        if($fogStart.Count -and $fogStart[-1].Contains('"mist_fade":')){ $want='"mist_fade":'+$(if($marks -contains 'rt-fog-mist-fade'){ 'true' }else{ 'false' })
            if($fogStart[-1] -notmatch ([regex]::Escape($want)+'[,}]')){ throw "$($r.run): the native_rt_fog row lacks $want (rt-fog-mist-fade.flag not taken, or a stale flag), the chain stops" } }
        elseif($marks -contains 'rt-fog-mist-fade' -and $fogStart.Count -and $fogStart[-1].Contains('"roof_cells":')){ throw "$($r.run): rt-fog-mist-fade but no mist_fade field (a build of suite 8 before its final review, faded by default), the chain stops" }
        # the fixes' review H1: fog_roof dispatched exactly where the pre-pass is asked (the last state row's roof_frames, builds with the field)
        $stateRows=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_state"' | ForEach-Object { $_.Line })
        # D-0348: a place whose mist is none (place_level 255, kRtFogMistPlaceNone: Archdragon Peak) draws no mist, so fog_roof does not run there: a run whose every
        # keyed place row (area_a not 0xFFFFFFFF, the load's) is such a place asks no dispatch, and gets none (roof_frames 0: run i144-r6's Peak; the final review's L1).
        $placeRows=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_mist_place"' | ForEach-Object { $_.Line | ConvertFrom-Json } | Where-Object { [uint64]$_.area_a -ne 4294967295 })
        $mistNone=$placeRows.Count -gt 0 -and -not @($placeRows | Where-Object { [int]$_.place_level -ne 255 }).Count
        # D-0350's control (i144-z4-snowfield-116d-turn): the frames drawn while the view is not yet keyed (the load's 0xFFFFFFFF, no place row: the default's level 1) may
        # dispatch it (roof_frames 5 there, all before the fog's first state row at 80 frames, then constant): the count must not grow after the first state row, which
        # comes after the place's keys (a change of this check, RESULT-18 « D-0350's control »).
        if($wantRoof -and $mistNone){ $roofs=@($stateRows | Where-Object { $_ -match '"frames":[1-9]' } | ForEach-Object { if($_ -match '"roof_frames":(\d+)'){ [int64]$Matches[1] } })
            if($roofs.Count -and $roofs[-1] -gt $roofs[0]){ throw "$($r.run): roof_frames grew from $($roofs[0]) to $($roofs[-1]) where every keyed place has no mist (place_level 255), the chain stops" }
            & $say "CHECK $($r.run): every keyed place without mist (place_level 255): fog_roof not dispatched after the first state row (roof_frames $(if($roofs.Count){ $roofs[-1] }else{ 0 }), the load's)" }
        elseif($stateRows.Count -and $stateRows[-1] -match '"roof_frames":(\d+)'){ $roofFrames=[int64]$Matches[1]
            if([bool]$wantRoof -ne ($roofFrames -gt 0)){ throw "$($r.run): roof_frames $roofFrames in the last native_rt_fog_state row ($(if($wantRoof){ 'fog_roof never dispatched' }else{ 'fog_roof dispatched without the pre-pass asked' })), the chain stops" } }
        elseif($wantRoof){ throw "$($r.run): no roof_frames field in the last native_rt_fog_state row (a build before the fixes' review H1: fog_roof unproven), the chain stops" }
        if($marks -contains 'rt-fog-roof-check'){ $ref=@(Select-String -LiteralPath $journal -SimpleMatch -Pattern '"event":"native_rt_fog_reference"' | ForEach-Object { $_.Line | ConvertFrom-Json })
            if(-not $ref.Count -or [int64]$ref[-1].roof_checked -le 0){ throw "$($r.run): no cell compared (the last native_rt_fog_reference row's roof_checked), the chain stops" }
            if([int64]$ref[-1].roof_differ -gt [int64]$ref[-1].roof_checked){ throw "$($r.run): roof_differ above roof_checked (a 32-bit counter wrapped: a shorter hold), the chain stops" }   # the fixes' review L2
            # the final review L1: the counters only grow from row to row (a wrap of the 32-bit words, or a remade sky buffer, shows as a fall)
            for($k=1;$k -lt $ref.Count;++$k){ foreach($w in 'roof_checked','roof_differ','roof_kind_differ'){ if([int64]$ref[$k].$w -lt [int64]$ref[$k-1].$w){ throw "$($r.run): $w fell between native_rt_fog_reference rows $k and $($k+1) (a 32-bit counter wrapped or the sky buffer remade: a shorter hold), the chain stops" } } }
            & $say "CHECK $($r.run): roof cells compared $($ref[-1].roof_checked), differ $($ref[-1].roof_differ), kind differ $($ref[-1].roof_kind_differ), largest distance difference $($ref[-1].roof_max_dt)" }
