# D-0343 split: Run-I144Fog.ps1's the checks of the builds and the run folders before the first launch, dot-sourced in its scope (2026-12-07): its parameters, variables and state are the runner's; never run alone.
    # 5f's final review (L3, L4): each run's build read before any launch, its era by its module's sun row ("default":false,"test_on": from D-0324 on, C the
    # default). On such a build an older part's no-rt-sun-shaft arm runs without that flag (C is the default; step review 7's M1: eclipse's and woods'
    # arms have no other run at C), left out only where its place already plans a run with the same flags and view; sunplace needs such a build (on an
    # older one its 'sunshaft' and 'fog' runs are both A). A dry run without the module skips this (step review 7's L6).
    $d0324=@{};foreach($r in $plan){ $folder=$(if($r.build){ $r.build }else{ $Build })
        if(-not $d0324.ContainsKey($folder)){ $dll=Join-Path $folder 'game_bootstrap.dll'
            if($DryRun -and -not (Test-Path -LiteralPath $dll)){ & $say "NOTE $folder`: no module, the build's era unknown (a dry run: its plan printed unchanged)" }   # step review 8's L3
            $d0324[$folder]=$(if(Test-Path -LiteralPath $dll){ [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('"default":false,"test_on":') }elseif($DryRun){ $null }else{ throw "no game_bootstrap.dll in $folder" }) } }
    $eraOf={param($r) $d0324[$(if($r.build){ $r.build }else{ $Build })]}
    if($Part -eq 'fillopen'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if((Test-Path -LiteralPath $dll) -and -not [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('native_rt_fill_traced_open')){ throw "fillopen needs a build with the open variant (no native_rt_fill_traced_open row in $dll)" } } }
    if($Part -eq 'forward'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if((Test-Path -LiteralPath $dll) -and -not [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('native_rt_fog_forward_state')){ throw "forward needs a build with 5c.1's tool (no native_rt_fog_forward_state row in $dll)" } } }
    if($Part -eq 'effects'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if((Test-Path -LiteralPath $dll) -and -not [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('"unqueried":')){ throw "effects needs a build with 5c.2's tool as step review 29 left it (no unqueried count in $dll; step review 31's M1)" } } }
    if($Part -in 'veil','cost'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if((Test-Path -LiteralPath $dll) -and -not [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('native_rt_fog_veil_state')){ throw "$Part needs a build with 5c.3's tool (no native_rt_fog_veil_state row in $dll)" } } }
    if($Part -eq 'cover'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if((Test-Path -LiteralPath $dll) -and -not [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('native_rt_cover_light')){ throw "cover needs a build with 5j's tool (no native_rt_cover_light row in $dll)" } } }
    if($Part -eq 'fills'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if((Test-Path -LiteralPath $dll) -and -not [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('native_rt_fill_traced')){ throw "fills needs a build with 5h's tool (no native_rt_fill_traced row in $dll)" } } }
    # The tenth step review's M1: d35 and bridgem2 compare D-0335 and D-0336's default with D-0320's reference: a build with both (the local lights' cutscene row) and,
    # for d35, the final review's place count (place_missed), checked before any launch.
    if($Part -in 'd35','d35d','bridgem2','farron','firelinkc','irithyll','doorbridge110','control111','cards112','zones113','zones114','zones115','zones116'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            $text=if(Test-Path -LiteralPath $dll){ [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)) }else{ '' }
            foreach($need in @('native_rt_fog_local','"default":"D-0335"')+$(if($Part -in 'd35','d35d','firelinkc'){ ,'place_missed' }else{ @() })){
                if(-not $text.Contains($need)){ throw "$Part needs a D-0335 and D-0336 build$(if($Part -in 'd35','d35d'){ ' from fa605ba43 on' }) (no $need in $dll)" } } } }
    # D-0348's second step review M2: doorbridge110 measures the default before D-0348 (a build without rt-fog-sun-cards-pass.flag, a UTF-16 literal only D-0348's builds hold:
    # build-h1g); control111 measures D-0348's (its cards flag's refusal row, an ASCII literal from 86801ca9d on).
    # D-0348's final review L2: RESULT-17's first parts (road105 to roadpeak109, peak106) measured the default before D-0348 too (build-h1g and its copies), and road108's
    # copies each hold rt-sun-added-skip.txt (deleted 2026-12-08: rebuilt before a rerun).
    if($Part -eq 'road108'){ foreach($r in $plan){ if($r.build -and -not (Test-Path -LiteralPath (Join-Path $r.build 'rt-sun-added-skip.txt'))){ throw "road108: no rt-sun-added-skip.txt in $($r.build)" } } }
    if($Part -in 'doorbridge110','control111','cards112','zones113','zones114','zones115','zones116','road105','road107','road108','roadpeak109','peak106'){ foreach($r in $plan){ if($r.args.BootstrapMode -ne 'Native'){ continue }; $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            $bytes=if(Test-Path -LiteralPath $dll){ [IO.File]::ReadAllBytes($dll) }else{ [byte[]]@() }
            $d0348=[Text.Encoding]::Unicode.GetString($bytes).Contains('rt-fog-sun-cards-pass.flag'); $fixed=[Text.Encoding]::ASCII.GetString($bytes).Contains('no traced fog (no-rt-fog.flag)')
            if($Part -notin 'control111','cards112','zones113','zones114','zones115','zones116' -and $d0348){ throw "$Part measures the default before D-0348: $dll names rt-fog-sun-cards-pass.flag (run it on build-h1g)" }
            if($Part -in 'control111','cards112','zones113','zones114','zones115','zones116' -and -not ($d0348 -and $fixed)){ throw "$Part needs a D-0348 build from 86801ca9d on (no rt-fog-sun-cards-pass.flag or its refusal row in $dll)" } } }
    # D-0350 (part zones116): every native arm on a build with the rules by place (its dll names no-rt-local-place.flag, a UTF-16 literal, and the native_place_rules row).
    if($Part -eq 'zones116'){ foreach($r in $plan){ if($r.args.BootstrapMode -ne 'Native'){ continue }; $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            $bytes=if(Test-Path -LiteralPath $dll){ [IO.File]::ReadAllBytes($dll) }else{ [byte[]]@() }
            if(-not ([Text.Encoding]::Unicode.GetString($bytes).Contains('no-rt-local-place.flag') -and [Text.Encoding]::ASCII.GetString($bytes).Contains('native_place_rules'))){ throw "zones116 needs a D-0350 build (no no-rt-local-place.flag or native_place_rules in $dll)" } }
        # Its step review's H2: every arm's marks (and borderless, which Run-AlphaCast adds) against Run-StartupTrace's -EffectFlags pattern, before the first launch, as Run-AlphaCast reads it.
        $stT=$null;$stE=$null;$stAst=[System.Management.Automation.Language.Parser]::ParseFile((Join-Path $PSScriptRoot '../I-0066-independent-native-startup/Run-StartupTrace.ps1'),[ref]$stT,[ref]$stE)
        $stPattern=(($stAst.ParamBlock.Parameters | Where-Object { $_.Name.VariablePath.UserPath -eq 'EffectFlags' }).Attributes | Where-Object { $_.TypeName.Name -eq 'ValidatePattern' }).PositionalArguments | Select-Object -First 1 | ForEach-Object { $_.Value }
        if(-not $stPattern){ throw 'zones116: no -EffectFlags pattern in Run-StartupTrace.ps1' }
        foreach($r in $plan){ $flags=(@(@($r.args.EffectFlags -split '[;,]' | Where-Object { $_ })+'borderless') | Select-Object -Unique) -join ','; if($flags -notmatch $stPattern){ throw "zones116: Run-StartupTrace.ps1 refuses $($r.run)'s marks $flags" } } }
    # D-0339 F3 v3, the mist by place (its third step review's M2): roadwalk's native arms need a build with it (its native_rt_fog_mist_place row).
    if($Part -in 'roadwalk','mistcostroad','roofroad','roofcull','farronopen','mapstep','walkprobe','walkfade','walksnap','walkterms','walkblend','border','border2'){ foreach($r in $plan){ if($r.args.BootstrapMode -ne 'Native'){ continue }; $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if(-not ((Test-Path -LiteralPath $dll) -and [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('native_rt_fog_mist_place'))){ throw "$Part needs a build with the mist by place (no native_rt_fog_mist_place row in $dll)" } } }
    if($Part -in 'border','border2','walkfade'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'; if(-not ((Test-Path -LiteralPath $dll) -and [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('"fade_frames":%llu,"snap"') -and [Text.Encoding]::Unicode.GetString([IO.File]::ReadAllBytes($dll)).Contains('rt-fog-mist-fade.flag') -and [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('"mist_fade":%s'))){ throw "$Part needs a build with the step the default and rt-fog-mist-fade.flag its test flag, with the startup row's mist_fade (12.1 suite 8's final review H1, M3; builds s8a to s8d faded by default: no place row's fade_frames and snap, no rt-fog-mist-fade.flag or no mist_fade field in $dll)" } } }   # a missing dll refused
    # 12.1 suite 10 (part walkblend): every arm on a build that knows the blend (its dll names no-grading-lut-blend.flag, a UTF-16 literal no older build holds: the blend its default).
    # 12.1 GB1.z (parts lava97, lava97cost): every native arm on a build with the rule's way back (its dll names no-rt-sun-builtin.flag, a UTF-16 literal no build before 2ad080406 holds).
    if($Part -in 'lava97','lava97cost'){ foreach($r in $plan){ if($r.args.BootstrapMode -ne 'Native'){ continue }; $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if(-not ((Test-Path -LiteralPath $dll) -and [Text.Encoding]::Unicode.GetString([IO.File]::ReadAllBytes($dll)).Contains('no-rt-sun-builtin.flag'))){ throw "$($Part) needs a build with the rule by default (no no-rt-sun-builtin.flag in $dll)" } } }
    # 12.1 (RESULT-16, parts haze99, haze99cost): every native arm on a build that knows the soft roof edge (its dll names rt-fog-roof-soft.flag, a UTF-16 literal no build before it holds).
    if($Part -in 'haze99','haze99cost','haze100','haze101','haze102','haze103','haze104','haze104c'){ foreach($r in $plan){ if($r.args.BootstrapMode -ne 'Native' -or ($MainBuild -and $r.build -eq $MainBuild)){ continue }   # main's arm (haze99cost) predates the flag; D-0348 dropped these flags: only RESULT-16's builds (build-h1*) hold them
            $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'   # D-0348's step review M2: its own line (it sat in the comment)
            if(-not ((Test-Path -LiteralPath $dll) -and [Text.Encoding]::Unicode.GetString([IO.File]::ReadAllBytes($dll)).Contains($(switch($Part){ 'haze100'{ 'rt-fog-roof-off.flag' } 'haze101'{ 'rt-fog-no-wisps.flag' } 'haze102'{ 'rt-fog-wisps-soft.flag' } { $_ -in 'haze103','haze104','haze104c' }{ 'rt-fog-sun-cards-opaque.flag' } default{ 'rt-fog-roof-soft.flag' } })))){ throw "$($Part) needs a build with $(switch($Part){ 'haze100'{ 'rt-fog-roof-off.flag' } 'haze101'{ 'rt-fog-no-wisps.flag' } 'haze102'{ 'rt-fog-wisps-soft.flag' } { $_ -in 'haze103','haze104','haze104c' }{ 'rt-fog-sun-cards-opaque.flag' } default{ 'rt-fog-roof-soft.flag' } }) (none in $dll)" } } }
    if($Part -eq 'walkblend'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if(-not ((Test-Path -LiteralPath $dll) -and [Text.Encoding]::Unicode.GetString([IO.File]::ReadAllBytes($dll)).Contains('no-grading-lut-blend.flag'))){ throw "walkblend needs a build with the grading blend (no no-grading-lut-blend.flag in $dll)" } } }
    # 12.1 suite 9 splitab (its step review's M2): -MainBuild main's native (build-s8f, its dll's SHA-256), -Build one with T7's fog side (its dll knows rt-path-medium.flag).
    if($Part -eq 'splitab'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'; if(-not (Test-Path -LiteralPath $dll)){ throw "splitab: no $dll" }
            if($r.build -and (Get-FileHash -LiteralPath $dll -Algorithm SHA256).Hash -ne '958C5F395846616DFD38C7011258998BED674C0F28845C9375188E55F29E600B'){ throw "splitab: -MainBuild must be build-s8f ($dll differs)" }
            if(-not $r.build -and -not [Text.Encoding]::Unicode.GetString([IO.File]::ReadAllBytes($dll)).Contains('rt-path-medium.flag')){ throw "splitab needs a build with T7's fog side (no rt-path-medium.flag in $dll)" } } }
    # 12.1 suite 8: roofcheck, roofab's new arms, roofcells' on arms and (suite 9) every cellsab arm need the pre-pass with its check (the startup row's roof_check); roofab's -MainBuild none (the build before it).
    if($Part -in 'roofcheck','roofab','roofcells','cellsab'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'; $old=[bool]$r.build
            $has=(Test-Path -LiteralPath $dll) -and [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('"roof_check":%s')
            if($old -and ($has -or ((Test-Path -LiteralPath $dll) -and [Text.Encoding]::Unicode.GetString([IO.File]::ReadAllBytes($dll)).Contains('rt-fog-roof-cells.flag')))){ throw "roofab's -MainBuild must be the build before the roof pre-pass (its dll knows rt-fog-roof-cells.flag; the fixes' review M1: build-s8b already has the reworked path)" }
            if($old -and $Part -in 'roofab','roofcells' -and (Get-FileHash -LiteralPath $dll -Algorithm SHA256).Hash -ne '15FB736E8442486EB00ADBC37CE6238DEE65352A9F5CD53AE16498011F6800E0'){ throw "roofab: -MainBuild must be build-s8a ($dll differs; the final review L7)" }
            if(-not $old -and -not $has){ throw "$Part needs a build with the roof check (no roof_check field in $dll)" }
            # 12.1 suite 9: the pre-pass play's default, its arms written for it (no-rt-fog-roof-cells the per-ray test); a build before (rt-fog-roof-cells the pre-pass) refused
            if(-not $old -and $Part -ne 'roofab' -and -not [Text.Encoding]::Unicode.GetString([IO.File]::ReadAllBytes($dll)).Contains('no-rt-fog-roof-cells.flag')){ throw "$Part needs a build with the pre-pass as the default (no no-rt-fog-roof-cells.flag in $dll)" } } }
    if($Part -eq 'mapstep'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'; if(-not ((Test-Path -LiteralPath $dll) -and [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('"fade_frames":%llu,"snap"') -and [Text.Encoding]::Unicode.GetString([IO.File]::ReadAllBytes($dll)).Contains('rt-fog-mist-fade.flag'))){ throw "mapstep needs a build with the place level's fade behind rt-fog-mist-fade.flag (no place row's fade_frames and snap, or no rt-fog-mist-fade.flag, in $dll)" } } }   # the fix review's M1: builds s7b to s7d faded by default (rt-fog-mist-snap.flag the way back)   # the step review's M1: the TAA row has its own fade_frames
    # roofcost: -Build has the mist by place and the roof test, -MainBuild neither (its default level 1 everywhere).
    # the final review's M2: -MainBuild is build-a9c itself (its dll's SHA-256), -Build carries the place row's fade_frames and snap (this branch on, after the merged roof rule;
    # i144-rk1 ran on build-s7a, main 6cdc47d2c, before this check); a missing dll refused.
    if($Part -eq 'roofcost'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'; if(-not (Test-Path -LiteralPath $dll)){ throw "roofcost: no $dll" }
            if($r.build){ if((Get-FileHash -LiteralPath $dll -Algorithm SHA256).Hash -ne '970117BA808BFB913BB5D64428A3F16CBFB2A2E09895F4EBFBA1F6CCA3B160AB'){ throw "roofcost: -MainBuild must be build-a9c ($dll differs)" } }
            elseif(-not [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('"fade_frames":%llu,"snap"')){ throw "roofcost: -Build $dll predates the merged roof rule's branch (no place row's fade_frames and snap)" } } }
    # D-0339 mist by place (the final review's L6): mistcost's « mist-gpu » arm reads the default as level 1; on a by-place build the Road's default is the banks: refused (mistcostroad there).
    if($Part -eq 'mistcost'){ foreach($r in $plan){ if($r.args.BootstrapMode -ne 'Native'){ continue }; $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if((Test-Path -LiteralPath $dll) -and [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('native_rt_fog_mist_place')){ throw "$Part reads the default as level 1: $dll has the mist by place (use mistcostroad)" } } }
    # 12.1, the level-only arm (its second step review's M1): level, pan and pansteps need a D-0335 build with the arm (its startup row's place_level), checked before any launch.
    if($Part -in 'level','pan','pansteps'){ foreach($r in $plan){ if($r.args.BootstrapMode -ne 'Native'){ continue }; $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            $text=if(Test-Path -LiteralPath $dll){ [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)) }else{ '' }
            foreach($need in '"default":"D-0335"','"place_level":'){ if(-not $text.Contains($need)){ throw "$Part needs a build with the level-only arm (no $need in $dll)" } } } }
    if($Part -eq 'd328'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if((Test-Path -LiteralPath $dll) -and -not [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('native_rt_sun_disc_yaw_only')){ throw "d328 needs a build from D-0328 on (no native_rt_sun_disc_yaw_only row in $dll)" } } }
    if($Part -eq 'peakzone'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if((Test-Path -LiteralPath $dll) -and -not [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('native_rt_sun_zones')){ throw "peakzone needs a build from D-0325 on (no native_rt_sun_zones row in $dll)" } } }
    # Step review 14's L4: peak115's turns need the 5-degree tool (its startup row's turn_step), checked before any launch.
    if($Part -eq 'peak115'){ foreach($r in $plan){ $dll=Join-Path $(if($r.build){ $r.build }else{ $Build }) 'game_bootstrap.dll'
            if((Test-Path -LiteralPath $dll) -and -not [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($dll)).Contains('"turn_step":5')){ throw "peak115 needs the 5-degree turn tool (no turn_step in $dll)" } } }
    if($Part -eq 'sunplace' -and @($plan | Where-Object { (& $eraOf $_) -eq $false }).Count){ throw "sunplace needs a build from D-0324 on (its module has no D-0324 sun row)" }
    if($Part -in @('shafts','woods','sunpair','eclipse')){
        $viewOf={param($r) "$($r.place)|$($r.build)|$($r.args.BootstrapMode)|$($r.args.HoldSeconds)|$($r.args.LookSweep)|$($r.args.KeyPath)|$((@(($r.args.EffectFlags -split '[;,]') | Where-Object { $_ }) | Sort-Object) -join ',')"}   # step review 8's L1: the mode, the hold, the flags in any order
        $kept=@();foreach($r in $plan){ $flags=@(($r.args.EffectFlags -split '[;,]') | Where-Object { $_ })
            if((& $eraOf $r) -eq $true -and $flags -contains 'no-rt-sun-shaft'){ $r.args.EffectFlags=(@($flags | Where-Object { $_ -ne 'no-rt-sun-shaft' }) -join ',')
                $same=& $viewOf $r
                if(@($plan | Where-Object { -not [object]::ReferenceEquals($_,$r) -and (& $viewOf $_) -eq $same }).Count){ & $say "SKIP $($r.run): without no-rt-sun-shaft (a build from D-0324 on) it is another planned run"; continue }
                & $say "NOTE $($r.run): no-rt-sun-shaft dropped (a build from D-0324 on: C the default)" }
            $kept+=$r }
        if($Only.Count -and -not @($kept | Where-Object { $_.run -in $Only }).Count -and @($plan | Where-Object { $_.run -in $Only }).Count){ throw "every run -Only names is another planned run on this build (step review 8's L2): name that run" }
        $plan=$kept }
    # 5b.0's fixes' step review (L2): every planned run's folder checked before the first launch, so no planned run collides with an existing folder (it does not compare builds: two parts under one prefix may use two builds).
    if(-not $DryRun){ $taken=@($plan | Where-Object { -not $Only.Count -or $_.run -in $Only } | Where-Object { Test-Path -LiteralPath "C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/$($_.run)" } | ForEach-Object { $_.run })
        if($taken.Count){ throw "runs exist already (choose another -Prefix): $($taken -join ', ')" } }
