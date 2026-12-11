# D-0343 split: Run-I144Fog.ps1's the other parts' plans, dot-sourced in its scope (2026-12-07): its parameters, variables and state are the runner's; never run alone.
    if($Part -eq 'shafts'){   # 5d (DESIGN-SHAFTS §3): where DS3 draws its screen shafts and the sun can be in view; the near medium with the screen shafts off, against the original, the default and the screen shafts off alone
        foreach($place in @('snowfield','highwall','firelink')){
            & $add $place 'orig' 'Reference' @() $false
            & $add $place 'fog' 'Native' @() $false
            & $add $place 'noshafts' 'Native' @('no-yebis-shafts') $false
            & $add $place 'near' 'Native' @('rt-fog-near','no-yebis-shafts') $false
            & $add $place 'near2' 'Native' @('rt-fog-near-2','no-yebis-shafts') $false
            & $add $place 'near4' 'Native' @('rt-fog-near-4','no-yebis-shafts') $false
            & $add $place 'near4g6' 'Native' @('rt-fog-near-4','rt-fog-g6','no-yebis-shafts') $false
            & $add $place 'sunangle' 'Native' @('no-rt-sun-shaft') $false   # the lighting's authored sun direction (the default since D-0324: the same picture as 'fog' on a later build)
            if($place -eq 'snowfield'){ & $add $place 'near4-v1' 'Native' @('rt-fog-near-4','rt-fog-view-1','no-yebis-shafts') $false } } }
    if($Part -eq 'sunlight'){   # option 3 behind its test flag (rt-sun-light), against the original and the default
        foreach($place in @('highwall','snowfield','irithyll')){
            if($place -eq 'irithyll'){ & $add $place 'orig' 'Reference' @() $false; & $add $place 'fog' 'Native' @() $false }
            & $add $place 'light' 'Native' @('rt-sun-light') $false } }
    if($Part -eq 'openings'){   # the Road (the camera's azimuth at the start -21.6, the sun's -54: neither view below faces it, no shafts read there) and the Cathedral (camera az -163, the drawn sun az -90 and the lighting's -93)
        # The turn rate read on i144-op1's camera rows (5e's step review L8): az' = az + 0.2526 dx (degrees, mod 360; the older « - 0.11 dx » was
        # this one seen through a full turn). The Road's views as i144-op1 ran them (dx 295: az 53.4, 107 degrees from the sun's -54, a cliff in front;
        # dx 1113: az -101.6); the Cathedral corrected for i144-op2: dx 285 to -91 (the drawn sun -90, the lighting -93), dx 641 to -1.
        $turns=@{road=@{sun='1,295,3';side='1,1113,3'};cathedral=@{sun='1,285,3';side='1,641,3'}}
        foreach($place in @('road','cathedral')){ foreach($view in @('sun','side')){
            foreach($v in @(@{tag='orig';mode='Reference';marks=@()},@{tag='fog';mode='Native';marks=@()},@{tag='noshafts';mode='Native';marks=@('no-yebis-shafts')},
                @{tag='near';mode='Native';marks=@('rt-fog-near','no-yebis-shafts')},@{tag='near4';mode='Native';marks=@('rt-fog-near-4','no-yebis-shafts')})){
                & $add $place "$($v.tag)-$view" $v.mode $v.marks $false '' 40 $turns[$place][$view] } } } }
    if($Part -eq 'woods'){   # where the woods' light is lost: the openings' sun views (the turns as i144-op1 and op2 ran them), one switch a run
        $turns=@{road='1,295,3';cathedral='1,285,3'}
        foreach($place in @('road','cathedral')){ foreach($v in @(@{tag='sunangle';marks=@('no-rt-sun-shaft')},@{tag='nofog';marks=@('no-rt-fog')},@{tag='noexpo';marks=@('no-auto-exposure')},
                @{tag='nofoliage';marks=@('no-rt-sun-foliage')},@{tag='baked';marks=@('rt-baked-ambient')})){
            & $add $place "$($v.tag)-sun" 'Native' $v.marks $false '' 40 $turns[$place] } } }
    if($Part -eq 'woods2'){   # woods' second series (i144-wd1: neither the sun's direction, the fog, the exposure nor the foliage's term explains it; the baked ambient lifts the Road, not the Cathedral): the light sets' fills, the sky on the diffuse paths, the bounces, DS3's own probes
        $turns=@{road='1,295,3';cathedral='1,285,3'}
        foreach($place in @('road','cathedral')){ foreach($v in @(@{tag='fills';marks=@('rt-fill-witness')},@{tag='sky4';marks=@('rt-sky-diffuse-x4')},@{tag='bounce3';marks=@('rt-bounces-3')},
                @{tag='probes';marks=@('no-rt-probes')},@{tag='fillsbaked';marks=@('rt-fill-witness','rt-baked-ambient')})){
            & $add $place "$($v.tag)-sun" 'Native' $v.marks $false '' 40 $turns[$place] } } }
    if($Part -eq 'woods3'){   # woods' third series (i144-wd2: four times the sky moves nothing under the canopy): the sky's witness (R the sky composed, G no forward sky met, B a triangle met but no usable layer), the GI's sites at half
        $turns=@{road='1,295,3';cathedral='1,285,3'}
        foreach($place in @('road','cathedral')){ & $add $place 'skywit-sun' 'Native' @('rt-sky-witness') $false '' 40 $turns[$place] } }
    if($Part -eq 'woods4'){   # woods' fourth series (i144-wd3: 1 to 6 % of the probes' rays reach the sky under the canopy): the GI's, specular's, cache's and probes' rays through every alpha-tested slice (rt-gi-skip-alpha, a test tool; the fog's ambient reads the cache so built, the shadow rays keep the foliage), alone and with the sky's witness (its probe rows), beside a same-run default
        $turns=@{road='1,295,3';cathedral='1,285,3'}
        foreach($place in @('road','cathedral')){ foreach($v in @(@{tag='default';marks=@()},@{tag='skipalpha';marks=@('rt-gi-skip-alpha')},@{tag='skipalphawit';marks=@('rt-gi-skip-alpha','rt-sky-witness')})){
            & $add $place "$($v.tag)-sun" 'Native' $v.marks $false '' 40 $turns[$place] } } }
    if($Part -eq 'woods5'){   # woods' fifth series (i144-wd4: the GI's rays through the alpha-tested foliage lift the frames by 0.6 and 1.2 only): what stops the probes' rays (rt-hit-witness: R an alpha-tested slice, G an opaque slice, B a back face),
        # and the probes' sky share with their rays through the foliage (build-5e14: the skip reaches the probes); the sun views and the side views (the Road's forest at az -101.6)
        $turns=@{road=@{sun='1,295,3';side='1,1113,3'};cathedral=@{sun='1,285,3';side='1,641,3'}}
        foreach($place in @('road','cathedral')){ foreach($view in @('sun','side')){ foreach($v in @(@{tag='hitwit';marks=@('rt-sky-witness','rt-hit-witness')},@{tag='skipalphawit';marks=@('rt-gi-skip-alpha','rt-sky-witness')})){
            & $add $place "$($v.tag)-$view" 'Native' $v.marks $false '' 40 $turns[$place][$view] } } } }
    if($Part -eq 'woods6'){   # woods' sixth series (i144-wd5: 74 % of the probes' rays stop on opaque slices, up as much as down): what covers the sky above the camera
        # (rt-hit-witness's census, native_rt_overhead rows, build-5e16), with the hit witness's back faces of alpha-tested slices apart; the sun and side views
        $turns=@{road=@{sun='1,295,3';side='1,1113,3'};cathedral=@{sun='1,285,3';side='1,641,3'}}
        foreach($place in @('road','cathedral')){ foreach($view in @('sun','side')){ & $add $place "hitwit-$view" 'Native' @('rt-sky-witness','rt-hit-witness') $false '' 40 $turns[$place][$view] }
            & $add $place 'skywit-side' 'Native' @('rt-sky-witness') $false '' 40 $turns[$place]['side'] } }   # step review 10's L4: the side views' sky witness without the skip (i144-wd3 ran the sun views only)
    if($Part -eq 'woods7'){   # woods' seventh series (step review 11's H1: build-5e16's census left the skinned instances out, 176 at the Road): the census again
        # on build-5e17 or later, the wind's models (the trees and grass) sampled at rest; the sun views, one run a place
        $turns=@{road='1,295,3';cathedral='1,285,3'}
        foreach($place in @('road','cathedral')){ & $add $place 'census-sun' 'Native' @('rt-sky-witness','rt-hit-witness') $false '' 40 $turns[$place] } }
    if($Part -eq 'sunpair'){   # one series on one build (i144-sl7's option 3 frame read darker than i144-sh1's sun at the lighting's angle, another build): the High Wall's
        # default, the sun at the lighting's direction (no-rt-sun-shaft), option 3 (rt-sun-light) and the light sets' fills kept (rt-fill-witness: is the missing fill general, the coordinator's remark)
        foreach($v in @(@{tag='fog';marks=@()},@{tag='sunangle';marks=@('no-rt-sun-shaft')},@{tag='light';marks=@('rt-sun-light')},@{tag='fills';marks=@('rt-fill-witness')})){ & $add 'highwall' $v.tag 'Native' $v.marks $false } }
    if($Part -eq 'sky'){   # 5f (5e's final review M5): the sky out of the shadow masks by default, against rt-sky-casts (the masks before 5f) and the original; the arrival views,
        # where D-0316's sun stands on a drawn disc (Irithyll, the Peak: tranche 2's census) and where o008960, the sky the rule was written for, loads (the High Wall, the Road)
        foreach($place in @('irithyll','peak','highwall','road')){
            & $add $place 'orig' 'Reference' @() $false
            & $add $place 'skycasts' 'Native' @('rt-sky-casts') $false
            & $add $place 'fog' 'Native' @(if($place -eq 'peak'){ 'no-rt-sun-zones' }) $false } }   # D-0325's step review L1: C at the Peak
    if($Part -eq 'sunplace'){   # 5f, Thomas's choice of C for the sun's place (2026-11-30, made the default by D-0324): the eight places, A (D-0316's placement,
        # rt-sun-shaft) and C (the default: the lighting's direction); build-5f4's runs had A as the default and C under no-rt-sun-shaft
        foreach($place in @('firelink','road','cathedral','farron','irithyll','highwall','peak','snowfield')){ & $add $place 'sunshaft' 'Native' @('rt-sun-shaft') $false; & $add $place 'fog' 'Native' @(if($place -eq 'peak'){ 'no-rt-sun-zones' }) $false } }   # D-0324: A under rt-sun-shaft, C the default (the Peak's under no-rt-sun-zones since D-0325)
    # roadsun (Thomas 2026-12-01 09:08, through the coordinator: « Peut être que le degré de position du soleil peut régler ça », the Road under its trees):
    # the Road's arrival by default, the sun raised to 60 and 80 degrees (between the crowns) and turned by 90, 180 and 270 degrees (5g's tool).
    # cover (5j; Thomas 2026-12-01 09:05, « D'accord » to the authored light under cover behind a flag at three doses): the Road, the Cathedral and the High Wall
    # (covered views) and Firelink (an open control), by default and under rt-cover-light-50 and rt-cover-light-100 (the fills and GB4's baked ambient added
    # on the traced frames at that dose, the GI kept); the originals are the earlier series' (f5b, sk1), the same saves and holds.
    # d328 (D-0328's witness): the Peak's default (the disc raised to its light) and the disc at its own elevation (rt-sun-disc-yaw-only); the Road's default
    # (the cover at dose 1) and its way back (no-rt-cover-light); the originals are the cover and peak series' (the same saves and holds).
    if($Part -eq 'd328'){ & $add 'peak' 'raised' 'Native' @() $false; & $add 'peak' 'yawonly' 'Native' @('rt-sun-disc-yaw-only') $false
        # The final review's H1 and H2: the view turned (LookSweep 1,2000,3) to see the disc and the lower dome, and the Peak without the cover.
        & $add 'peak' 'raised' 'Native' @() $true; & $add 'peak' 'yawonly' 'Native' @('rt-sun-disc-yaw-only') $true; & $add 'peak' 'nocover' 'Native' @('no-rt-cover-light') $false; & $add 'peak' 'orig' 'Reference' @() $true   # the original's same view direction (its own sun not turned: not its sun's side; no earlier series has it)
        # The last final review's H2: the raised disc pictured: the half turn with the camera raised about 45 degrees (dy -180, negative up), by default,
        # under rt-sun-disc-yaw-only and in the original; and the bonfire's view lowered (dy 120) toward the anti-sun horizon, the lower dome's rim.
        foreach($v in @(@('raised','Native',@()),@('yawonly','Native',@('rt-sun-disc-yaw-only')),@('orig','Reference',@()))){ & $add 'peak' "$($v[0])-up" $v[1] $v[2] $false '' 40 '1,2000,3,-180' }
        # i144-d328d's raised view missed the disc (-180 is about 16 degrees): eight eighth turns, the camera raised about 38 degrees with the first (sweep-<i>-<s>.png).
        foreach($v in @(@('raised','Native',@()),@('yawonly','Native',@('rt-sun-disc-yaw-only')),@('orig','Reference',@()))){ & $add 'peak' "$($v[0])-ring" $v[1] $v[2] $false '' 20 '8,500,2,-420' }
        foreach($v in @(@('raised','Native',@()),@('yawonly','Native',@('rt-sun-disc-yaw-only')))){ & $add 'peak' "$($v[0])-down" $v[1] $v[2] $false '' 40 '1,0,3,120' }
        # The shadowed variant (Thomas 18:50, « lumière magique »): GB4's baked ambient at dose 1, the fills traced with their rays (rt-fill-traced + rt-cover-shadowed).
        foreach($place in @('road','cathedral')){ & $add $place 'cover' 'Native' @() $false; & $add $place 'nocover' 'Native' @('no-rt-cover-light') $false
            & $add $place 'shadowed' 'Native' @('rt-fill-traced','rt-cover-shadowed') $false } }
    # coverpt (tranche 6, D-0328's step review M3: the cover held back at the PT level until a PT pair): the PT level (rt-pt, its default bounces, dlss-dlaa for
    # Ray Reconstruction) with the cover (the default) and without it (no-rt-cover-light), at cover's four places; the originals are the cover series' (f5b, sk1).
    if($Part -eq 'coverpt'){ foreach($place in @('road','cathedral','highwall','firelink')){ & $add $place 'pt' 'Native' @('rt-pt','dlss-dlaa') $false
        & $add $place 'ptnocover' 'Native' @('rt-pt','dlss-dlaa','no-rt-cover-light') $false
        & $add $place 'rt' 'Native' @('dlss-dlaa') $false } }   # the final review's M1: the RT level's cover on the same build and anti-aliasing (its occlusion term on), beside the PT arm's
    if($Part -eq 'cover'){ foreach($place in @('road','cathedral','highwall','firelink')){ & $add $place 'fog' 'Native' @('no-rt-cover-light') $false   # D-0328: the default is the cover; its baseline without it (the final review's L8)
        foreach($d in 50,100){ & $add $place "cover$d" 'Native' @("rt-cover-light-$d") $false } } }
    if($Part -eq 'roadsun'){ & $add 'road' 'fog' 'Native' @() $false
        foreach($d in 60,80){ & $add 'road' "high$d" 'Native' @("rt-sun-high-$d") $false }
        foreach($d in 90,180,270){ & $add 'road' "turn$d" 'Native' @("rt-sun-turn-$d") $false } }
    if($Part -eq 'peaksun'){   # 5g: the Peak's arrival under C, the sun's turns and elevations (01's rt_sun_turn_on), Thomas's sheets
        & $add 'peak' 'fog' 'Native' @('no-rt-sun-zones') $false
        foreach($d in 45,90,135,180,225,270,315){ & $add 'peak' "turn$d" 'Native' @("rt-sun-turn-$d") $false }
        foreach($d in 60,80){ & $add 'peak' "high$d" 'Native' @("rt-sun-high-$d") $false } }
    if($Part -eq 'fills'){ foreach($place in @('firelink','road','cathedral','highwall','peak')){ foreach($v in @(@{tag='fog';marks=@('no-rt-cover-light')},@{tag='fillwit';marks=@('rt-fill-witness')},@{tag='filltr';marks=@('rt-fill-traced')})){
            & $add $place $v.tag 'Native' $v.marks $false } } }   # 5h: the fills, none, unshadowed, traced
    # fillopen (5h's diagnostic): rt-fill-traced with rt-fill-traced-open, the fills drawn by the traced pass without their rays, at Firelink and the Road.
    if($Part -eq 'fillopen'){ foreach($place in @('firelink','road')){ & $add $place 'fillopen' 'Native' @('rt-fill-traced','rt-fill-traced-open') $false } }
    # forward (5c.1): the bounded forward rows' fog colour, the default and rt-fog-forward, at Firelink, the Road and the High Wall.
    # Since D-0335 the forward tool is refused with the place's reference: both arms take no-rt-fog-place (the fifth step review's M3).
    if($Part -eq 'forward'){ foreach($place in @('firelink','road','highwall')){ foreach($v in @(@{tag='fog';marks=@('no-rt-fog-place')},@{tag='fogfwd';marks=@('rt-fog-forward','no-rt-fog-place')})){
            & $add $place $v.tag 'Native' $v.marks $false } } }
    # effects (5c.2): rt-fog-forward alone and with rt-fog-effects, at Firelink, the Road and the High Wall.
    if($Part -eq 'effects'){ foreach($place in @('firelink','road','highwall')){ foreach($v in @(@{tag='fogfwd';marks=@('rt-fog-forward','no-rt-fog-place')},@{tag='fogfx';marks=@('rt-fog-forward','rt-fog-effects','no-rt-fog-place')})){
            & $add $place $v.tag 'Native' $v.marks $false } } }
    # veil (5c.3): the opaque sky's and the water's fog after their draw, the default and the tools beside the original.
    if($Part -eq 'veil'){ foreach($place in @('highwall','irithyll')){ foreach($back in $false,$true){ & $add $place 'orig' 'Reference' @() $back
                & $add $place 'fog' 'Native' @() $back; & $add $place 'fogvs' 'Native' @('rt-fog-veil-sky') $back } }
        foreach($place in @('farron','firelink')){ & $add $place 'orig' 'Reference' @() $false; & $add $place 'fog' 'Native' @() $false }
        foreach($place in @('farron','firelink','irithyll')){ & $add $place 'fogvw' 'Native' @('rt-fog-veil-water') $false }
        & $add 'irithyll' 'fogvb' 'Native' @('rt-fog-veil-sky','rt-fog-veil-water') $false }
    # cost: rt-gpu-measure with the measure's own launch (measure true, the debug layer off; Run-I144Step10's), a hold of 70 s.
    if($Part -eq 'cost'){ foreach($place in @('firelink','road','highwall')){
            # Step review 34's H1: the water's veil only where this runner's save draws water (Firelink); the Road's and the High Wall's views draw none (no native_water_draws in cv1's journals), the sky's alone there.
            foreach($v in @(@{tag='gpu';marks=@('no-rt-fog-local')},@{tag='nofog-gpu';marks=@('no-rt-fog')},@{tag='local-gpu';marks=@('rt-fog-local')},@{tag='veil-gpu';marks=@(@('rt-fog-veil-sky','no-rt-fog-local')+@(if($place -eq 'firelink'){ 'rt-fog-veil-water' }))})){
                if($v.tag -eq 'veil-gpu' -and $place -eq 'road'){ continue }   # step review 35's L3: a sky taken by the walk is not witnessed at the Road's view (Firelink's dome m40_00_00_00_009000 draws in 0x1F, the High Wall's sky in 5f)
                & $add $place $v.tag 'Native' (@('rt-gpu-measure')+$v.marks) $false '' 70 } }
        foreach($r in $plan){ $r.args.Measure=$true; $r.args.NoDebugLayer=$true; $r.args.HoldShotEvery=30 } }
    # mistcost (D-0339 F3, the default mist's cost: the mist v2 review's L2, the integrity review's M-2; the banks' too): rt-gpu-measure with the measure's own launch (cost's), a hold of
    # 70 s, the PC entirely free: the default (the normal mist, level 1), no-rt-fog-mist (the traced fog without the mist) and rt-fog-mist-3 (the banks), at the Road, the High Wall and Firelink.
    # From build-a9d (the mist by place) the default is the banks at the Road (level 3 there): its mist-gpu arm then measures the banks; i144-mc1 ran on build-a9c.
    if($Part -eq 'mistcost'){ foreach($place in @('road','highwall','firelink')){
            foreach($v in @(@{tag='mist-gpu';marks=@()},@{tag='nomist-gpu';marks=@('no-rt-fog-mist')},@{tag='bank-gpu';marks=@('rt-fog-mist-3')})){
                & $add $place $v.tag 'Native' (@('rt-gpu-measure')+$v.marks) $false '' 70 } }
        foreach($r in $plan){ $r.args.Measure=$true; $r.args.NoDebugLayer=$true; $r.args.HoldShotEvery=30 } }
    # mistcostroad (D-0339 F3 v3, the banks none under a roof: a ray a cell): the Road's cost on a build with the mist by place: the default (the banks there), rt-fog-mist (level 1),
    # no-rt-fog-mist; mistcost's launch (rt-gpu-measure, a 70 s hold, the PC entirely free).
    # roofroad (D-0339, the roof test's final review H1: the Road's banks in froxel-column stripes on i144-mcr1-road-place-gpu's hold-2): the same hold without the measure, then
    # roadwalk's place arm; the stripes read on hold-2 against i144-mc1-road-bank-gpu's (build-a9c, no roof test).
    if($Part -eq 'roofroad'){ & $add 'road' 'place-hold' 'Native' @() $false '' 70
        foreach($r in $plan){ $r.args.HoldShotEvery=30 }
        & $add 'road' 'place' 'Native' @() $false '' 10 '' 'Z5000' }
    # roofcull (the stripes kept on i144-rr1, build-a9p): roofroad's hold with rt-fog-no-cull (every cell counted, the roof test from the centres): stripes kept or gone tells the canopy from the hidden cells.
    if($Part -eq 'roofcull'){ & $add 'road' 'place-nocull' 'Native' @('rt-fog-no-cull') $false '' 70
        foreach($r in $plan){ $r.args.HoldShotEvery=30 } }
    if($Part -eq 'mistcostroad'){ foreach($v in @(@{tag='place-gpu';marks=@()},@{tag='mist1-gpu';marks=@('rt-fog-mist')},@{tag='nomist-gpu';marks=@('no-rt-fog-mist')})){
            & $add 'road' $v.tag 'Native' (@('rt-gpu-measure')+$v.marks) $false '' 70 }
        foreach($r in $plan){ $r.args.Measure=$true; $r.args.NoDebugLayer=$true; $r.args.HoldShotEvery=30 } }
    # mistcostone: mistcost's Firelink default arm again (run i144-mc1's was disturbed by a search of the pilot's own, 14:58 to 15:00, a core busy during its hold).
    # roofcost: the two builds alternated a place at a time (the frame's drift between runs spread over both); a9c's default is level 1 (no mist by place), the roof test's build forced to level 1 by rt-fog-mist.
    if($Part -eq 'roofcost'){
        if(-not $MainBuild){ throw "-MainBuild (a build before the roof test, build-a9c) is needed for the roofcost part" }
        if(-not $DryRun -and -not (Test-Path -LiteralPath (Join-Path $MainBuild 'game_bootstrap.dll'))){ throw "-MainBuild $MainBuild holds no game_bootstrap.dll" }
        foreach($place in 'firelink','road'){
            & $add $place 'l1-noroof-gpu' 'Native' @('rt-gpu-measure') $false $MainBuild 70; & $add $place 'l1-roof-gpu' 'Native' @('rt-gpu-measure','rt-fog-mist') $false '' 70
            & $add $place 'nomist-noroof-gpu' 'Native' @('rt-gpu-measure','no-rt-fog-mist') $false $MainBuild 70; & $add $place 'nomist-roof-gpu' 'Native' @('rt-gpu-measure','no-rt-fog-mist') $false '' 70
            if($place -eq 'road'){ & $add $place 'banks-noroof-gpu' 'Native' @('rt-gpu-measure','rt-fog-mist-3') $false $MainBuild 70; & $add $place 'place-roof-gpu' 'Native' @('rt-gpu-measure') $false '' 70 } }
        foreach($r in $plan){ $r.args.Measure=$true; $r.args.NoDebugLayer=$true; $r.args.HoldShotEvery=30 } }
    if($Part -eq 'farronopen'){ $turn='6,250,3'
        foreach($pt in @(@{tag='sw200';at='75.900 -278.900 -360.300 200'},@{tag='sw300';at='121.900 -278.900 -425.700 200'})){
            & $add 'farron' "$($pt.tag)-orig" 'Reference' @('chr-positions') $false '' 10 '' '' $pt.at $turn
            & $add 'farron' "$($pt.tag)-place" 'Native' @('chr-positions') $false '' 10 '' '' $pt.at $turn
            & $add 'farron' "$($pt.tag)-mist1" 'Native' @('chr-positions','rt-fog-mist') $false '' 10 '' '' $pt.at $turn } }
    if($Part -eq 'irithyll'){   # 12.1 suite 8, Irithyll's distance hazier than D-0320's (+4.5, « 12.1: Farron's doorway »): the default's two terms apart, front and back views (the originals i144-f5b-irithyll-orig)
        foreach($back in $false,$true){ & $add 'irithyll' 'd36' 'Native' @() $back; & $add 'irithyll' 'nolocal' 'Native' @('no-rt-fog-local') $back
            & $add 'irithyll' 'noplace' 'Native' @('no-rt-fog-place') $back; & $add 'irithyll' 'sky' 'Native' @('no-rt-fog-place','no-rt-fog-local') $back } }
    if($Part -eq 'border'){ $tele='61.49 -156.52 -593.92 15|-1.00 -213.71 -673.45 8'; $steps='w3;T1;T2;w4'   # 12.1 suite 8: the Settlement then back (its note in PartsA)
        & $add 'road' 'border-step' 'Native' @('chr-positions') $false '' 30 '' 'L300' '' '' $tele $steps   # the final review H1: the step the default again, the fade its test flag
        & $add 'road' 'border-fade' 'Native' @('chr-positions','rt-fog-mist-fade') $false '' 30 '' 'L300' '' '' $tele $steps }
    if($Part -eq 'cellsab'){   # 12.1 suite 9: the per-ray roof test against the pre-pass in pictures, roofab's arm names (ab-old no-rt-fog-roof-cells, ab-new the default pre-pass since suite 9; i144-cx1 ran build-s9d, the pre-pass then its flag rt-fog-roof-cells), alternated; suite-8/Make-I144RoofAB.py reads them
        foreach($place in 'road','firelink'){ foreach($k in 1,2){ & $add $place "ab-old-$k" 'Native' @('no-rt-fog-roof-cells') $false; & $add $place "ab-new-$k" 'Native' @() $false } } }
    if($Part -eq 'walkprobe'){   # 12.1 suite 9 (the walked border's route): from the Road's bonfire toward m31's stairs behind it (pieces m009312/m009313 from 8 m south-east), three runs, each one mouse look (880, 1040, 1200), then four 3 s walks forward (Z, AZERTY), a shot after each, positions and place rows logged
        foreach($turn in 880,1040,1200){ & $add 'road' "probe-$turn" 'Native' @('chr-positions') $false '' 20 '' '' '' '' '' "m$turn;90,3000;90,3000;90,3000;90,3000" } }
    if($Part -eq 'walkfade'){   # 12.1 suite 9: the fade filmed on a walked border, walkprobe's route (i144-wp1: the mouse look 1040 crossed the Road's place 133000000 into 131000000 in two 3 s walks),
        # the step (the default) against rt-fog-mist-fade, alternated, two each; keys.mp4 from a 50 ms Z tap (VideoKeys needs a -KeyPath) through the look, the walks and the hold
        foreach($k in 1,2){ & $add 'road' "walk-step-$k" 'Native' @('chr-positions') $false '' 20 '' 'Z50' '' '' '' 'm1040;90,3000;90,3000'
            & $add 'road' "walk-fade-$k" 'Native' @('chr-positions','rt-fog-mist-fade') $false '' 20 '' 'Z50' '' '' '' 'm1040;90,3000;90,3000' } }
    if($Part -eq 'walksnap'){   # 12.1 suite 10: what darkens the frame at walkfade's border (RESULT-11: step and fade alike), walkfade's route and film, one launch an arm:
        # the default, the traced fog off (no-rt-fog), the fog's place reference off (no-rt-fog-place)
        foreach($arm in @(@{tag='default';marks=@('chr-positions')},@{tag='nofog';marks=@('chr-positions','no-rt-fog')},@{tag='noplace';marks=@('chr-positions','no-rt-fog-place')})){
            & $add 'road' "snap-$($arm.tag)" 'Native' $arm.marks $false '' 20 '' 'Z50' '' '' '' 'm1040;90,3000;90,3000' } }
    if($Part -eq 'walkorig'){   # 12.1 suite 10: walksnap's walk in the original renderer (Reference), two launches: does the game's own picture darken at that border?
        foreach($k in 1,2){ & $add 'road' "orig-$k" 'Reference' @() $false '' 20 '' 'Z50' '' '' '' 'm1040;90,3000;90,3000' } }
    if($Part -eq 'walkblend'){   # 12.1 suite 10: walksnap's walk, the default (since Thomas's word 2026-12-07: the two strips blended by the fade's weight, as the original's LutBlend2DTo3DCs) against no-grading-lut-blend (word 1's strip, A's until the fade's end), alternated, two each (i144-wb1 ran before the default changed: its arms blend-default without and blend-lut with grading-lut-blend)
        foreach($k in 1,2){ & $add 'road' "blend-default-$k" 'Native' @('chr-positions') $false '' 20 '' 'Z50' '' '' '' 'm1040;90,3000;90,3000'
            & $add 'road' "blend-off-$k" 'Native' @('chr-positions','no-grading-lut-blend') $false '' 20 '' 'Z50' '' '' '' 'm1040;90,3000;90,3000' } }
    if($Part -eq 'walkterms'){   # 12.1 suite 10: walksnap's walk, one candidate term off an arm (RESULT-12: a term of the view's area applied at once): which removes the jump?
        foreach($t in 'rt-gi-no-ambient','rt-gi-no-sky','no-rt-cover-light','no-auto-exposure'){ & $add 'road' "terms-$t" 'Native' @('chr-positions',$t) $false '' 20 '' 'Z50' '' '' '' 'm1040;90,3000;90,3000' } }
    if($Part -eq 'border2'){ $tele='200.18 -194.89 -714.08 20'; $steps='w3;T1;w4'   # 12.1 suite 8: one way to the Settlement's graveyard front (its note in Run-I144Fog's head)
        & $add 'road' 'border2-step' 'Native' @('chr-positions') $false '' 30 '' 'L300' '' '' $tele $steps
        & $add 'road' 'border2-fade' 'Native' @('chr-positions','rt-fog-mist-fade') $false '' 30 '' 'L300' '' '' $tele $steps }
    if($Part -eq 'roofcheck'){ foreach($back in $false,$true){ & $add 'road' 'roofcheck' 'Native' @('rt-fog-roof-check') $back }; & $add 'firelink' 'roofcheck' 'Native' @('rt-fog-roof-check') $false }   # the pre-pass the default since 12.1 suite 9
    if($Part -in 'roofab','splitab'){   # 12.1 suite 9 splitab (its step review's M2): the same alternated arms, -MainBuild build-s8f (main bf48f2604's native) against step 1's rearrangement
        if(-not $MainBuild){ throw "-MainBuild (roofab: the build before the roof pre-pass, build-s8a; splitab: main's, build-s8f) is needed for the $Part part" }
        if(-not $DryRun -and -not (Test-Path -LiteralPath (Join-Path $MainBuild 'game_bootstrap.dll'))){ throw "-MainBuild $MainBuild holds no game_bootstrap.dll" }
        foreach($place in 'road','firelink'){ foreach($k in 1,2){ & $add $place "ab-old-$k" 'Native' @() $false $MainBuild; & $add $place "ab-new-$k" 'Native' @('no-rt-fog-roof-cells') $false } } }   # the step review's M1 (the pre-pass default): this build's per-ray path, as the arm measured before (a build without the flag ignores it)
    if($Part -eq 'roofcells'){
        # 12.1 suite 9: two launches an arm (launch noise), alternated; with -MainBuild (build-s8a, the build before suite 8's reworked default path) a third arm, its default's cost
        foreach($place in 'firelink','road'){ foreach($k in 1,2){ if($MainBuild){ & $add $place "cells-old-gpu-$k" 'Native' @('rt-gpu-measure') $false $MainBuild 70 }
            & $add $place "cells-off-gpu-$k" 'Native' @('rt-gpu-measure','no-rt-fog-roof-cells') $false '' 70; & $add $place "cells-on-gpu-$k" 'Native' @('rt-gpu-measure') $false '' 70 } }   # the pre-pass the default since 12.1 suite 9 (i144-rx1 ran build-s9d: off the default, on rt-fog-roof-cells)
        foreach($r in $plan){ $r.args.Measure=$true; $r.args.NoDebugLayer=$true; $r.args.HoldShotEvery=30 } }
    if($Part -eq 'mapstep'){ & $add 'road' 'stepback' 'Native' @('chr-positions') $false '' 10 '' 'S5000,S5000,S5000'; & $add 'road' 'stepback-fade' 'Native' @('chr-positions','rt-fog-mist-fade') $false '' 10 '' 'S5000,S5000,S5000' }   # the step review's H1: Pilot-Game's hold takes 50 to 5000 ms, three holds of 5 s
    if($Part -eq 'mistcostone'){ & $add 'firelink' 'mist-gpu' 'Native' @('rt-gpu-measure') $false '' 70
        foreach($r in $plan){ $r.args.Measure=$true; $r.args.NoDebugLayer=$true; $r.args.HoldShotEvery=30 } }
    # canopy (Thomas 2026-12-01 06:00, through the coordinator: the Road under its trees, 29 against the original's 60; three physical causes): the Road of Sacrifices,
    # dlaa (dlss-dlaa: the PT pair's own default), pt4 (rt-pt, rt-bounces-4, dlss-dlaa: the path-traced level's four vertices against the RT level's one bounce),
    # giskip (rt-gi-skip-alpha: the GI's rays through the alpha-tested leaves), allskip (that with rt-sun-skip-alpha and no-rt-sun-foliage: the sun's too):
    # the leaves' translucency's upper bound (ROADMAP 13b's), measured, not advanced.
    # peakpt (the CONTRACT's tranche 5 item « m32's slot-0 shafts under PT », I-0138 RCA-SHAPE3 §5): Archdragon Peak's bonfire (the bell not rung, slot 0),
    # the original, the RT level (dlaa: dlss-dlaa, the PT pair's own default), the PT level (pt4) and the PT level without the traced fog (pt4nofog: its shafts off).
    if($Part -eq 'peakpt'){ & $add 'peak' 'orig' 'Reference' @() $false; & $add 'peak' 'dlaa' 'Native' @('dlss-dlaa','no-rt-sun-zones','no-rt-cover-light') $false
        & $add 'peak' 'pt4' 'Native' @('rt-pt','rt-bounces-4','dlss-dlaa','no-rt-sun-zones','no-rt-cover-light') $false; & $add 'peak' 'pt4nofog' 'Native' @('rt-pt','rt-bounces-4','dlss-dlaa','no-rt-fog','no-rt-sun-zones','no-rt-cover-light') $false }   # the final review's H1: the authored sun, as the original's (i144-pp1 ran the 120-degree turn)
    if($Part -eq 'canopy'){ & $add 'road' 'dlaa' 'Native' @('dlss-dlaa','no-rt-cover-light') $false;   # the RT arm without the cover, as the PT arm (D-0328; the final review's L8; the PT arm without it too since the cover runs at PT, tranche 6's coverpt step review M2)
        & $add 'road' 'pt4' 'Native' @('rt-pt','rt-bounces-4','dlss-dlaa','no-rt-cover-light') $false
        & $add 'road' 'giskip' 'Native' @('rt-gi-skip-alpha','no-rt-cover-light') $false; & $add 'road' 'allskip' 'Native' @('rt-gi-skip-alpha','rt-sun-skip-alpha','no-rt-sun-foliage','no-rt-cover-light') $false }   # without the cover as their i144-cn1 baseline (the coverpt final review's M3)
    if($Part -eq 'peak115'){ foreach($d in 110,115,120){ & $add 'peak' "turn$d" 'Native' @("rt-sun-turn-$d") $false } }
    # Tranche 6 (the coordinator, 2026-12-01 21:46, for Thomas's choice on the Peak's cover): Thomas's « Y 100 by the angle » (5g's peak115) redone with D-0328's cover on (the default):
    # the turn tool's angles under the cover, the default (its zone: 120 degrees until D-0329, 45 since) and the original, the same save and hold.
    # Tranche 6's rest (I-0138 RCA-SHAPE3 §5's test, adapted: no raster lighting since D-0262, yebis-draws-capture no longer a runner flag): the bridge mark
    # (-94.96, 55.92, 221.38), Thomas's own journaled standing position (I-0138 m32_marks.txt, 09:36), where he saw rays toward the low sun; the original
    # and the native under the authored sun (no-rt-sun-zones), shaft-observe on every arm (reference_shaft_keeper, native_shaft_slot), the screen shafts
    # on and off, the PT level, then the default (the sun turned) as played. i144-br1 (one hop of 108 m, +35.5 m, a 60 s pin) and i144-br2 (90 m,
    # +40.5 m, 90 s) killed the player; I-0139 t2h's hops of 67 to 75 m at +8 m with 6 and 3 s pins stood (the RESULT « a second placement »).
    # So a chain that stands: eight hops along Thomas's own path of that session (test-20261125-092308-rows.jsonl, calls 22500 to 42600, each
    # a journaled position of his), 21 to 51 m and +1 to +8 m each, 5 s pins, chr-positions journaling the player, then six mouse looks of 238
    # round him (Pilot-Game sends them in steps of 20: 240 units; the camera turns 0.2526 degree a unit, 5e's op1/op2: about 61 degrees each;
    # i144-br3's 667, sent as 660, about 167 degrees, gave two clusters),
    # a shot after each, and the 40 s hold. Each run's chain is checked: eight teleports applied, each released within 1 m of its point (a release row
    # is written at the pinned point whatever follows), every chr-positions row after the first release within 3 m of the last point released
    # (no fall, death or respawn between hops), the player still at the mark at the hold's end, no pilot step refused and no teleport file left untaken.
    if($Part -eq 'cards112'){   # 12.1 (RESULT-17), D-0348's final review M2: the cards rule (the fog's sun stopped by every alpha-tested card, the default) where foliage
        # stands and it was not measured, on its build (-Build): Farron Keep's start (d35's view, its doorway), the Cathedral's and Irithyll's starts; the original, the default and
        # the way back (rt-fog-sun-cards-pass: the sun pass's card share), held, no turn
        foreach($place in 'farron','cathedral','irithyll'){ & $add $place '112o' 'Reference' @() $false; & $add $place '112d' 'Native' @() $false
            & $add $place '112p' 'Native' @('rt-fog-sun-cards-pass') $false } }
    if($Part -eq 'zones113'){   # 12.1 step 4's open rows (RESULT-18): Irithyll, Snowfield and the Ariandel chapel on census96's ring, on a D-0348 build (-Build): the original, the default,
        # without the mist (no-rt-fog-mist: its level 1, D-0339's default outside the listed places) and without the traced fog (no-rt-fog); the chapel also with the local lights'
        # casters as before D-0318 (no-rt-local-all: its fire-lit walls in the shade, step 4's sheet)
        foreach($place in 'irithyll','snowfield','chapel'){ & $add $place '113o' 'Reference' @() $false '' 40 '12,120,2'; & $add $place '113d' 'Native' @() $false '' 40 '12,120,2'
            & $add $place '113m' 'Native' @('no-rt-fog-mist') $false '' 40 '12,120,2'; & $add $place '113f' 'Native' @('no-rt-fog') $false '' 40 '12,120,2'
            if($place -eq 'chapel'){ & $add $place '113l' 'Native' @('no-rt-local-all') $false '' 40 '12,120,2' } } }
    if($Part -eq 'zones114'){   # 12.1 step 4 (RESULT-18), after zones113 (the fog not the term outside the mist's share): Snowfield's and Irithyll's surplus by term, the default without
        # the cover (no-rt-cover-light), without the GI's sky (rt-gi-no-sky), without the sun (no-sun) and without the auto exposure (no-auto-exposure); the chapel's shade by the
        # added casters' families (D-0318's split: rt-local-noadded-effect, the effect lights with the original's casters; the three families together)
        foreach($place in 'snowfield','irithyll'){ foreach($v in @(@{t='114c';f='no-rt-cover-light'},@{t='114k';f='rt-gi-no-sky'},@{t='114s';f='no-sun'},@{t='114x';f='no-auto-exposure'})){ & $add $place $v.t 'Native' @($v.f) $false '' 40 '12,120,2' } }
        & $add 'chapel' '114e' 'Native' @('rt-local-noadded-effect') $false '' 40 '12,120,2'
        & $add 'chapel' '114n' 'Native' @('rt-local-noadded-effect','rt-local-noadded-source','rt-local-noadded-atemitter') $false '' 40 '12,120,2' }
    if($Part -eq 'zones115'){   # 12.1 step 4 (RESULT-18), the candidates for Thomas's sheet after zones114: Irithyll and Snowfield without the mist and with the cover at half dose
        # (no-rt-fog-mist, rt-cover-light-50: the two levers zones113 and zones114 found)
        foreach($place in 'irithyll','snowfield'){ & $add $place '115p' 'Native' @('no-rt-fog-mist','rt-cover-light-50') $false '' 40 '12,120,2' } }
    if($Part -eq 'zones116'){   # 12.1 (RESULT-18), D-0350's control on its build (-Build): Irithyll, Snowfield and the Ariandel chapel on census96's ring, the default (the three rows by place:
        # no mist, the cover at half, m45's effect lights on the original's casters) and the three ways back together (rt-fog-mist: level 1 everywhere, rt-cover-light-100: the dose 1
        # everywhere, no-rt-local-place: D-0318's split everywhere), which should give zones113's 113d again; the originals are zones113's 113o (the same saves and ring)
        # Anor Londo (m37_00 as Irithyll, the rows hold there unmeasured: the coordinator's ask 2026-12-09) its original too (116o)
        foreach($place in 'irithyll','snowfield','chapel','anorlondo'){ if($place -eq 'anorlondo'){ & $add $place '116o' 'Reference' @() $false '' 40 '12,120,2' }
            & $add $place '116d' 'Native' @() $false '' 40 '12,120,2'; & $add $place '116b' 'Native' @('rt-fog-mist','rt-cover-light-100','no-rt-local-place') $false '' 40 '12,120,2' } }
    if($Part -in @('bridge','bridgem2','doorbridge110','control111')){ $chain=@('-79.740 26.352 169.306','-61.912 29.213 200.726','-37.882 35.889 241.122','-68.465 38.455 279.451','-105.386 39.700 263.294',
            '-126.151 47.812 260.351','-118.490 54.011 241.043','-94.963 55.922 221.378' | ForEach-Object { "$_ 5" }) -join '|'
        $steps='T1;T2;T3;T4;T5;T6;T7;T8;m238;m238;m238;m238;m238;m238'
        if($Part -eq 'control111'){   # 12.1 (RESULT-17), D-0348's control on its build (-Build): the default at the Road's, the Peak's and Farron Keep's starts, census96's ring, and the Peak bridge's chain
            foreach($place in 'road','peak','farron'){ & $add $place '111d' 'Native' @() $false '' 40 '12,120,2' }
            & $add 'peak' 'bridge-111d' 'Native' @('shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps }
        elseif($Part -eq 'doorbridge110'){   # 12.1 (RESULT-17): Farron's doorway and the Peak bridge's milky base under the default before D-0348 (build-h1g: D-0339's mist level 1 at the Peak too): the original, the default,
            # without the mist (no-rt-fog-mist) and without the place's reference (no-rt-fog-place, D-0335), one build
            & $add 'farron' '110o' 'Reference' @() $false; & $add 'farron' '110d' 'Native' @() $false
            & $add 'farron' '110m' 'Native' @('no-rt-fog-mist') $false; & $add 'farron' '110p' 'Native' @('no-rt-fog-place') $false
            & $add 'peak' 'bridge-110o' 'Reference' @('shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps
            & $add 'peak' 'bridge-110d' 'Native' @('shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps
            & $add 'peak' 'bridge-110m' 'Native' @('no-rt-fog-mist','shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps
            & $add 'peak' 'bridge-110p' 'Native' @('no-rt-fog-place','shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps }
        elseif($Part -eq 'bridgem2'){   # 12.1 step 3, rewritten for D-0335's builds (its first form, rt-fog-place's arms, ran on build-a1g: i144-brm2, the RESULT): the bridge's statues with
            # the default (M2 and, from D-0336, the local lights at the play's dose), M2 alone (no-rt-fog-local) and D-0320's reference (no-rt-fog-place, no-rt-fog-local); the original is i144-br4's
            & $add 'peak' 'bridge-d36' 'Native' @('shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps
            & $add 'peak' 'bridge-m2only' 'Native' @('no-rt-fog-local','shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps
            & $add 'peak' 'bridge-sky' 'Native' @('no-rt-fog-place','no-rt-fog-local','shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps }
        else{
        & $add 'peak' 'bridge-default' 'Native' @('shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps   # first: the chain's trial (-Only)
        & $add 'peak' 'bridge-orig' 'Reference' @('shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps
        & $add 'peak' 'bridge-rt' 'Native' @('no-rt-sun-zones','shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps
        & $add 'peak' 'bridge-rtnoshaft' 'Native' @('no-rt-sun-zones','shaft-observe','no-yebis-shafts','chr-positions') $false '' 40 '' '' '' '' $chain $steps
        & $add 'peak' 'bridge-pt' 'Native' @('rt-pt','rt-bounces-4','dlss-dlaa','no-rt-sun-zones','shaft-observe','chr-positions') $false '' 40 '' '' '' '' $chain $steps } }
    if($Part -eq 'peakcover'){ & $add 'peak' 'orig' 'Reference' @() $false; & $add 'peak' 'zone' 'Native' @() $false
        foreach($d in 30,45,60,75,90){ & $add 'peak' "cover$d" 'Native' @("rt-sun-turn-$d") $false } }
    if($Part -eq 'peakzone'){ & $add 'peak' 'zone' 'Native' @() $false; & $add 'peak' 'zoneoff' 'Native' @('no-rt-sun-zones') $false   # D-0325: its default and its way back
        & $add 'peak' 'zoneback' 'Native' @() $true; & $add 'peak' 'zoneoffback' 'Native' @('no-rt-sun-zones') $true }   # its step review's M2: the view turned back too
    if($Part -eq 'eclipse'){   # 5f, Thomas's remark on the eclipse (its disc lighter with the sun at the lighting's direction, no-rt-sun-shaft): the traced fog's
        # forward scattering or the disc's own surface lit; the High Wall's arrival view, the fog off with and without the lighting's sun, the lighting's sun with the fog
        foreach($v in @(@{tag='sunangle-nofog';marks=@('no-rt-sun-shaft','no-rt-fog')},@{tag='sunangle';marks=@('no-rt-sun-shaft')},@{tag='nofog';marks=@('no-rt-fog')})){ & $add 'highwall' $v.tag 'Native' $v.marks $false } }
    if($Part -eq 'fail'){   # 5b.0's step review L4: the fatal close run on purpose (rt-fail-magenta: no message box, the game closes by itself)
        & $add 'firelink' 'failonce' 'Native' @('rt-fog-fail-once','rt-fail-magenta') $false }
