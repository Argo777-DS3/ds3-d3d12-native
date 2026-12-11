# D-0343 split: Run-I144Step10.ps1's the parts' plans, dot-sourced in its scope (2026-12-07): its parameters, variables and state are the runner's; never run alone.
    if($Part -eq 'lantern'){
        foreach($place in 'dungeon','peak','firelink'){
            foreach($mode in 'Native','Reference'){
                if($place -eq 'firelink' -and $mode -eq 'Reference'){ continue }
                foreach($cut in $false,$true){
                    $marks=@('test-freeze-ai');if($cut){ $marks+='no-chr-lantern' }elseif($mode -eq 'Native'){ $marks+='chr-lantern' }                    $tag=if($mode -eq 'Native'){'nat'}else{'orig'}
                    $plan+=@{run="$Prefix-$place-$tag$(if($cut){'-cut'})";args=@{BootstrapMode=$mode;EffectFlags=($marks -join ',');SaveCopy=$saves[$place].path;SaveCopySha256=$saves[$place].hash
                        Continue=$true;Casts=0;Seconds=300;HoldSeconds=40;HoldShotEvery=10;GraphicsLevels=(& $window 1920 1080)}} } } } }
    if($Part -eq 'front'){
        foreach($place in 'dungeon','peak'){
            foreach($mode in 'Native','Reference'){
                foreach($cut in $false,$true){
                    $marks=@('test-freeze-ai');if($cut){ $marks+='no-chr-lantern' }elseif($mode -eq 'Native'){ $marks+='chr-lantern' }
                    if($mode -eq 'Reference'){ $marks+='shadow-observe','cascade-observe' }   # the original's own shadow source and sun in play (reference_shadow_source, reference_shadow_sun)
                    $tag=if($mode -eq 'Native'){'nat'}else{'orig'}
                    $plan+=@{run="$Prefix-$place-$tag-front$(if($cut){'-cut'})";args=@{BootstrapMode=$mode;EffectFlags=($marks -join ',');SaveCopy=$saves[$place].path;SaveCopySha256=$saves[$place].hash
                        Continue=$true;Casts=0;Seconds=300;LookSweep='1,2000,3';HoldSeconds=20;HoldShotEvery=10;GraphicsLevels=(& $window 1920 1080)}} } } } }
    if($Part -eq 'ambient'){
        foreach($place in 'dungeon','peak','firelink'){
            $plan+=@{run="$Prefix-$place-nat-baked";args=@{BootstrapMode='Native';EffectFlags='test-freeze-ai,rt-baked-ambient';SaveCopy=$saves[$place].path;SaveCopySha256=$saves[$place].hash
                Continue=$true;Casts=0;Seconds=300;HoldSeconds=40;HoldShotEvery=10;GraphicsLevels=(& $window 1920 1080)}} } }
    if($Part -eq 'fills'){
        foreach($place in 'dungeon','peak','firelink'){
            foreach($both in $false,$true){
                $plan+=@{run="$Prefix-$place-nat-fills$(if($both){'-baked'})";args=@{BootstrapMode='Native';EffectFlags="test-freeze-ai,rt-fill-witness$(if($both){',rt-baked-ambient'})";SaveCopy=$saves[$place].path;SaveCopySha256=$saves[$place].hash
                    Continue=$true;Casts=0;Seconds=300;HoldSeconds=40;HoldShotEvery=10;GraphicsLevels=(& $window 1920 1080)}} } } }
    if($Part -eq 'holds'){
        $hold=@{SaveCopy=$saves.firelink.path;SaveCopySha256=$saves.firelink.hash;Continue=$true;BonfirePages=$true;ArriveSeconds=45;StaySeconds=5;Casts=0;Seconds=600
            CutsceneHoldShotMs=2500;TravelPress='743,191;400,379';Cutscene='34010010';CutsceneHolds='30000 p95';GraphicsLevels=(& $window 1920 1080)}
        $base='test-no-ai,hold-world-freeze,hold-sky-time';$term='131072:2500 0:2500 131072:2500 0:2500'
        $list=@(
            @{run="$Prefix-s2-orig-lm";mode='Reference';marks="$base,reference-share-variant";variants='8388608:1500 0:1500 8388707:1500 0:1500 99:1500 0:1500'},
            @{run="$Prefix-s2-nat-dlss";mode='Native';marks="$base,dlss-quality";variants=$term},
            @{run="$Prefix-s2-nat-dlss-hdr";mode='Native';marks="$base,dlss-quality,hdr-output-force";variants=$term},
            @{run="$Prefix-s2-nat-pt";mode='Native';marks="$base,dlss-quality,rt-pt";variants=$term},
            @{run="$Prefix-s2-nat-baked";mode='Native';marks=$base;variants='16777216:2500 0:2500 16908288:2500 0:2500'})
        foreach($r in $list){ $a=$hold.Clone();$a.BootstrapMode=$r.mode;$a.EffectFlags=$r.marks;$a.CutsceneHoldVariants=$r.variants;$plan+=@{run=$r.run;args=$a} } }
    if($Part -eq 'sizes'){
        foreach($r in @(@{tag='720';w=1280;h=720;marks='test-freeze-ai'},@{tag='720-dlss';w=1280;h=720;marks='test-freeze-ai,dlss-quality'},@{tag='900-dlss';w=1600;h=900;marks='test-freeze-ai,dlss-quality'})){
            $plan+=@{run="$Prefix-s5-nat-$($r.tag)";args=@{BootstrapMode='Native';EffectFlags=$r.marks;SaveCopy=$saves.firelink.path;SaveCopySha256=$saves.firelink.hash
                Continue=$true;Casts=0;Seconds=300;HoldSeconds=30;HoldShotEvery=10;GraphicsLevels=(& $window $r.w $r.h)}} } }
    if($Part -eq 'measure'){   # the occlusion's GPU cost (rt-gpu-measure's native_rt_gpu rows, the zone rt_ao): measuring runs, the PC entirely free
        foreach($r in @(@{tag='default';marks='test-freeze-ai,rt-gpu-measure'},@{tag='noao';marks='test-freeze-ai,rt-gpu-measure,no-rt-ao'},@{tag='dlss';marks='test-freeze-ai,rt-gpu-measure,dlss-quality'})){
            $plan+=@{run="$Prefix-gpu-$($r.tag)";args=@{BootstrapMode='Native';EffectFlags=$r.marks;SaveCopy=$saves.firelink.path;SaveCopySha256=$saves.firelink.hash
                Continue=$true;Casts=0;Seconds=300;HoldSeconds=70;HoldShotEvery=30;Measure=$true;NoDebugLayer=$true;GraphicsLevels=(& $window 1920 1080)}} } }
    $play={param($run,$mode,$marks,$place,$look) $x=@{BootstrapMode=$mode;EffectFlags=$marks;SaveCopy=$saves[$place].path;SaveCopySha256=$saves[$place].hash
            Continue=$true;Casts=0;Seconds=300;HoldSeconds=40;HoldShotEvery=10;GraphicsLevels=(& $window 1920 1080)}
        if($look){ $x.LookSweep=$look;$x.HoldSeconds=20 }
        @{run=$run;args=$x}}
    if($Part -eq 'sky'){
        foreach($place in 'peak','firelink'){ foreach($k in 2,4,8){ $plan+=(& $play "$Prefix-$place-nat-sky$k" 'Native' "test-freeze-ai,rt-sky-diffuse-x$k" $place '') } }
        $plan+=(& $play "$Prefix-dungeon-nat-sky8" 'Native' 'test-freeze-ai,rt-sky-diffuse-x8' 'dungeon' '')
        $plan+=(& $play "$Prefix-firelink-orig" 'Reference' 'test-freeze-ai' 'firelink' '') }
    if($Part -eq 'skywitness'){
        foreach($place in 'firelink','peak','dungeon'){ $plan+=(& $play "$Prefix-$place-nat-skyw" 'Native' 'test-freeze-ai,rt-sky-witness' $place '') } }
    if($Part -eq 'held'){
        $items=@(@{n='torch';give='w23000000';fx='L23000000'},@{n='flame';give='w13400000';fx='L13400000'},@{n='moon';give='w6320000';fx='R6320000'},@{n='resin';give='w1000000';fx='R1000000,s2100'})   # Torch 23000000, Pyromancy Flame 13400000, Moonlight Greatsword 6320000, Dagger 1000000 + SpEffect 2100 (Charcoal Pine Resin, fire; Run-I140Spells)
        foreach($it in $items){
            $variants=@(@{tag='nat';mode='Native';marks='test-freeze-ai'})
            if($it.n -eq 'torch'){ $variants+=@{tag='nat-cast';mode='Native';marks='test-freeze-ai,no-rt-local-all,rt-local-cast'};$variants+=@{tag='nat-pt';mode='Native';marks='test-freeze-ai,dlss-quality,rt-pt'} }
            $variants+=@{tag='orig';mode='Reference';marks='test-freeze-ai'}
            foreach($v in $variants){ $e=@($it.fx -split ',')
                $x=@{BootstrapMode=$v.mode;EffectFlags=$v.marks;SaveCopy=$saves.dungeon.path;SaveCopySha256=$saves.dungeon.hash;Continue=$true;Casts=1;Seconds=420;HoldSeconds=40;HoldShotEvery=10;GraphicsLevels=(& $window 1920 1080)
                    GiveItems=$true;GiveSeconds=10;GiveConfirms=1;CastPlan=(@(1..$e.Count | ForEach-Object { '1:k112' }) + @('1:u83')) -join ';'}
                $plan+=@{run="$Prefix-held-$($it.n)-$($v.tag)";args=$x;tools=@{give=@($it.give);effects=$e}} } } }
    if($Part -eq 'armour'){
        foreach($mode in 'Native','Reference'){ foreach($cut in $false,$true){
            $tag=if($mode -eq 'Native'){'nat'}else{'orig'}
            $plan+=(& $play "$Prefix-armour-$tag-front$(if($cut){'-cut'})" $mode "test-freeze-ai$(if($cut){',no-chr-lantern'}elseif($mode -eq 'Native'){',chr-lantern'})" 'armour' '1,2000,3') } } }
    if($Part -eq 'sky2'){
        foreach($place in 'peak','highwall','settlement'){
            foreach($v in @(@('nat','Native','test-freeze-ai'),@('nat-baked','Native','test-freeze-ai,rt-baked-ambient'),@('nat-sky2','Native','test-freeze-ai,rt-sky-diffuse-x2'),
                    @('nat-sky4','Native','test-freeze-ai,rt-sky-diffuse-x4'),@('nat-skyw','Native','test-freeze-ai,rt-sky-witness'),@('orig','Reference','test-freeze-ai'))){
                $plan+=(& $play "$Prefix-$place-$($v[0])" $v[1] $v[2] $place '') } } }
    if($Part -eq 'sunshaft'){
        foreach($place in 'peak','highwall'){
            $plan+=(& $play "$Prefix-$place-nat-allcast" 'Native' 'test-freeze-ai,rt-sun-all-casters' $place '')
            $plan+=(& $play "$Prefix-$place-nat-sunshaft" 'Native' 'test-freeze-ai,rt-sun-shaft' $place '')
            $plan+=(& $play "$Prefix-$place-nat-sunshaft-allcast" 'Native' 'test-freeze-ai,rt-sun-shaft,rt-sun-all-casters' $place '')
            $plan+=(& $play "$Prefix-$place-nat-front" 'Native' 'test-freeze-ai' $place '1,2000,3')
            $plan+=(& $play "$Prefix-$place-nat-sunshaft-allcast-front" 'Native' 'test-freeze-ai,rt-sun-shaft,rt-sun-all-casters' $place '1,2000,3') }
        $plan+=(& $play "$Prefix-highwall-orig-front" 'Reference' 'test-freeze-ai' 'highwall' '1,2000,3') }
    $before='test-freeze-ai,rt-sun-masked,no-rt-sun-shaft'   # tranche 2's default (the bake's mask, the original's casters, the authored direction)
    if($Part -eq 'd0316'){
        foreach($place in 'peak','highwall','settlement','firelink','irithyll'){ $plan+=(& $play "$Prefix-$place-nat" 'Native' 'test-freeze-ai' $place '') }
        foreach($place in 'peak','highwall'){
            $plan+=(& $play "$Prefix-$place-nat-front" 'Native' 'test-freeze-ai' $place '1,2000,3')
            $plan+=(& $play "$Prefix-$place-nat-before" 'Native' $before $place '') }
        $plan+=(& $play "$Prefix-irithyll-orig" 'Reference' 'test-freeze-ai' 'irithyll' '') }
    if($Part -eq 'd0316measure'){   # measuring runs: the PC entirely free
        foreach($r in @(@{tag='default';marks='test-freeze-ai,rt-gpu-measure'},@{tag='before';marks="$before,rt-gpu-measure"})){
            $plan+=@{run="$Prefix-gpu-peak-$($r.tag)";args=@{BootstrapMode='Native';EffectFlags=$r.marks;SaveCopy=$saves.peak.path;SaveCopySha256=$saves.peak.hash
                Continue=$true;Casts=0;Seconds=300;HoldSeconds=70;HoldShotEvery=30;Measure=$true;NoDebugLayer=$true;GraphicsLevels=(& $window 1920 1080)}} } }
    if($Part -eq 'allcastsplit'){ foreach($place in 'cathedral','firelink','archives'){ $plan+=(& $play "$Prefix-$place-nat-cast" 'Native' 'test-freeze-ai,no-rt-local-all,rt-local-cast' $place '') } }
    if($Part -eq 'grass'){ foreach($place in 'highwall','peak'){ $plan+=(& $play "$Prefix-$place-nat-gb" 'Native' 'test-freeze-ai,world-pictures,gbuffer-pictures,rt-gi-mean' $place '') } }
    # grassargo (« Next » 7, Thomas 2026-11-28 12:04: his other save, Argo at the High Wall before Vordt, no eclipse yet): Load Game's first row (Argo, the save's row 0;
    #   list.png shows it; the copy's « Quit Game might not have been selected » notice, after the offline ones, closed by -TitleSteps c:648,455;k:69 (E; the click alone left it: i144-t4r, -t4s stopped on it); Argo then placed at the theta save's spot by the High Wall's bonfire (-12.674 42.653 -13.409, the first native_light_visibility row's pose of i144-t4b-highwall-nat-gb, held 600 s natively; the original's 25 s: held 600 s it died there, i144-t4u-argo-highwall-orig; held 25 s it died too and came back at that bonfire, the sweep's later steps there, i144-t4v-argo-highwall-orig) and the camera turned round in twelve steps of 300 (-LookSweepAfter; i144-t4t loaded Argo in Vordt's courtyard, no grass in view)), the default, the original and rt-fill-witness (the fills kept), the save copied to thomas-argo-testanim-20261128-1400 from original-08-20261008-001628 (record.json; i144-t4q ran on a copy of the installed Shebang save by mistake: Alpha at Firelink).
    $argo={param($tag,$mode,$marks) @{run="$Prefix-argo-highwall-$tag";args=@{BootstrapMode=$mode;EffectFlags=$marks;SaveCopy="$backups\thomas-argo-testanim-20261128-1400\DS30000.sl2"
        SaveCopySha256='81C7AD500F7191E1BEBAAD0B9E6372C77C4F2CE38131DA3DDB4BCD6FB23B4FB9';TitleSteps='c:648,455;k:69';Teleport="-12.674 42.653 -13.409 $(if($mode -eq 'Reference'){25}else{600})";LookSweepAfter='12,300,3';Casts=0;Seconds=300;HoldSeconds=40;HoldShotEvery=10;GraphicsLevels=(& $window 1920 1080)}}}
    if($Part -eq 'grassargo'){ $plan+=(& $argo 'nat' 'Native' 'test-freeze-ai,world-pictures,gbuffer-pictures');$plan+=(& $argo 'orig' 'Reference' 'test-freeze-ai');$plan+=(& $argo 'nat-fills' 'Native' 'test-freeze-ai,rt-fill-witness') }
    # grasssun (the grass black without the eclipse too, i144-t4u: whether D-0316's sun makes it so): grassargo's spot and sweep with rt-sun-masked (the sun's baked mask and the
    #   original's casters back, the sun at the shafts) and with no-rt-sun-shaft too (tranche 2's default).
    if($Part -eq 'grasssun'){ $plan+=(& $argo 'nat-masked' 'Native' 'test-freeze-ai,rt-sun-masked');$plan+=(& $argo 'nat-masked-authored' 'Native' 'test-freeze-ai,rt-sun-masked,no-rt-sun-shaft') }
    # grassprobe (« Next » 7: the grass's traced sun term 0.28 against 1.00 on the flagstones, i144-t4u's frame 12000): which casters stop it, grassargo's spot and sweep with the
    #   world pictures (the shadow mask's w): rt-sun-skip-near (the sun's ray from 0.5 m on: the clump's own cards passed) and rt-sun-skip-alpha (no alpha-tested slice, RT_RECORD_ALPHA, casts the sun; the opaque slices still do).
    #   gbuffer-pictures too: world-pictures alone stops at 8 sets (02_frame_lifecycle's picture_cap), before the sweep's frame 12000 (i144-t4y); the default first, the same build.
    if($Part -eq 'grassprobe'){ $plan+=(& $argo 'nat-ctl' 'Native' 'test-freeze-ai,world-pictures,gbuffer-pictures');$plan+=(& $argo 'nat-near' 'Native' 'test-freeze-ai,world-pictures,gbuffer-pictures,rt-sun-skip-near')
        $plan+=(& $argo 'nat-alpha' 'Native' 'test-freeze-ai,world-pictures,gbuffer-pictures,rt-sun-skip-alpha') }
    # grassfixed (« Next » 7, i144-t4z's frame pictures at three different views: pictures by frame number, the sweep by time): grassprobe's
    #   three runs with the sweep's first step alone (LookSweepAfter 1,300,40: after-1-1's view, the grass right of the bonfire, kept to the end).
    if($Part -eq 'grassfixed'){ foreach($v in @(@('nat-fix-ctl',''),@('nat-fix-near',',rt-sun-skip-near'),@('nat-fix-alpha',',rt-sun-skip-alpha'))){
        $x=(& $argo $v[0] 'Native' "test-freeze-ai,world-pictures,gbuffer-pictures$($v[1])");$x.args.LookSweepAfter='1,300,40';$plan+=$x } }
    # grasscaster (« Next » 7, i144-t5g's grassfixed views still differing run to run: the camera follows the animated Argo): one run, the
    #   sun ray's nearest caster coded per pixel in the mask's w (rt-sun-caster-witness: 255 lit, 0-126 an opaque slice, 127-253 an alpha-tested
    #   one, the distance in steps of 2/126 m), grassargo's spot and sweep, the world and G-buffer pictures; no second run to align with.
    if($Part -eq 'grasscaster'){ $plan+=(& $argo 'nat-caster' 'Native' 'test-freeze-ai,world-pictures,gbuffer-pictures,rt-sun-caster-witness') }
    # d0318 (the final review's H1, L9, M3): D-0318's composed default against the earlier default (its three ways back together) at
    #   the Cathedral, Firelink, the Archives, Lothric and the Road of Sacrifices (foliage), the hold stills for the sheets; the held Torch
    #   at the Irithyll Dungeon both ways (held's spot). d0318measure: measuring runs at Lothric and the Road, both ways (the PC entirely free).
    if($Part -eq 'd0318'){ foreach($place in 'cathedral','firelink','archives','lothric','road'){ $plan+=(& $play "$Prefix-$place-nat" 'Native' 'test-freeze-ai' $place '');$plan+=(& $play "$Prefix-$place-nat-old" 'Native' 'test-freeze-ai,no-rt-local-all,no-rt-flame-source,no-rt-sun-foliage' $place '') }
        foreach($v in @(@{tag='nat';marks='test-freeze-ai'},@{tag='nat-old';marks='test-freeze-ai,no-rt-local-all,no-rt-flame-source,no-rt-sun-foliage'})){
            $x=@{BootstrapMode='Native';EffectFlags=$v.marks;SaveCopy=$saves.dungeon.path;SaveCopySha256=$saves.dungeon.hash;Continue=$true;Casts=1;Seconds=420;HoldSeconds=40;HoldShotEvery=10;GraphicsLevels=(& $window 1920 1080)
                GiveItems=$true;GiveSeconds=10;GiveConfirms=1;CastPlan='1:k112;1:u83'}
            $plan+=@{run="$Prefix-held-torch-$($v.tag)";args=$x;tools=@{give=@('w23000000');effects=@('L23000000')}} } }
    if($Part -eq 'd0318measure'){ foreach($place in 'lothric','road'){ foreach($r in @(@{tag='default';marks='test-freeze-ai,rt-gpu-measure'},@{tag='old';marks='test-freeze-ai,rt-gpu-measure,no-rt-local-all,no-rt-flame-source,no-rt-sun-foliage'})){
            $plan+=@{run="$Prefix-gpu-$place-$($r.tag)";args=@{BootstrapMode='Native';EffectFlags=$r.marks;SaveCopy=$saves[$place].path;SaveCopySha256=$saves[$place].hash
                Continue=$true;Casts=0;Seconds=300;HoldSeconds=70;HoldShotEvery=30;Measure=$true;NoDebugLayer=$true;GraphicsLevels=(& $window 1920 1080)}} } } }
    # split (the final review's H1, option 1, D-0318's default since Thomas's answer of 2026-11-29; series i144-t5q ran it as
    #   rt-local-added-emitters alone, before it was the default): the default (the split) against no-rt-local-split (every added surface
    #   met by every light) at d0318's places and the held Torch. splitmeasure: both ways' cost at Lothric and the Road (the PC entirely free).
    if($Part -eq 'split'){ foreach($place in 'cathedral','firelink','archives','lothric','road'){ $plan+=(& $play "$Prefix-$place-nat-split" 'Native' 'test-freeze-ai' $place '');$plan+=(& $play "$Prefix-$place-nat-nosplit" 'Native' 'test-freeze-ai,no-rt-local-split' $place '') }
        foreach($v in @(@{tag='nat-split';marks='test-freeze-ai'},@{tag='nat-nosplit';marks='test-freeze-ai,no-rt-local-split'})){
            $x=@{BootstrapMode='Native';EffectFlags=$v.marks;SaveCopy=$saves.dungeon.path;SaveCopySha256=$saves.dungeon.hash;Continue=$true;Casts=1;Seconds=420;HoldSeconds=40;HoldShotEvery=10;GraphicsLevels=(& $window 1920 1080)
                GiveItems=$true;GiveSeconds=10;GiveConfirms=1;CastPlan='1:k112;1:u83'}
            $plan+=@{run="$Prefix-held-torch-$($v.tag)";args=$x;tools=@{give=@('w23000000');effects=@('L23000000')}} } }
    if($Part -eq 'splitmeasure'){ foreach($place in 'lothric','road'){ foreach($r in @(@{tag='split';marks='test-freeze-ai,rt-gpu-measure'},@{tag='nosplit';marks='test-freeze-ai,rt-gpu-measure,no-rt-local-split'})){
            $plan+=@{run="$Prefix-gpu-$place-$($r.tag)";args=@{BootstrapMode='Native';EffectFlags=$r.marks;SaveCopy=$saves[$place].path;SaveCopySha256=$saves[$place].hash
                Continue=$true;Casts=0;Seconds=300;HoldSeconds=70;HoldShotEvery=30;Measure=$true;NoDebugLayer=$true;GraphicsLevels=(& $window 1920 1080)}} } } }
    # lothric1 (« Next » 8, the Lothric pilot's first series, 2026-11-29: Thomas 2026-11-28 22:36, the real sources stacked until the free lights can go):
    #   Lothric Castle's bonfire hall (the save's back view, the usual hold): the default; the free lights cut (rt-no-light-free); then cut with the
    #   exposure at full strength (rt-auto-exposure-full), and on that each real-source lever alone: the sky's radiance x4 on the diffuse paths
    #   (rt-sky-diffuse-x4), the hits' emission x16 (rt-emissive-x16: the drawn flames and glowing surfaces lighting through the bounce), the local lights
    #   left (the torches, the candelabras, the bonfire, the windows' and fills' banks) x2 (rt-local-x2), the PT level (dlss-quality, rt-pt: its
    #   bounces); the PT level by default beside it; the original (Reference). Each lever a test tool already: no default changes.
    if($Part -eq 'lothric1'){ $cut='test-freeze-ai,rt-no-light-free';$full="$cut,rt-auto-exposure-full"
        foreach($v in @(@('nat','test-freeze-ai'),@('nat-free',$cut),@('nat-free-full',$full),@('nat-free-full-sky4',"$full,rt-sky-diffuse-x4"),@('nat-free-full-emis16',"$full,rt-emissive-x16"),
            @('nat-free-full-x2',"$full,rt-local-x2"),@('nat-pt','test-freeze-ai,dlss-quality,rt-pt'),@('nat-free-full-pt',"$full,dlss-quality,rt-pt"))){ $plan+=(& $play "$Prefix-lothric-$($v[0])" 'Native' $v[1] 'lothric' '') }
        $plan+=(& $play "$Prefix-lothric-orig" 'Reference' 'test-freeze-ai' 'lothric' '') }
    # lothric2 (« Next » 8, the Lothric pilot's second series, 2026-11-29): the hall has no opening on the sky (tranche 2's skyzones: 0 of its probes' rays
    #   compose the sky; the windows' bank lights change nothing, tranche 3), so the windows bring nothing; its real sources are the bonfire, four torches and
    #   two candelabras, at DS3's cut ranges (a torch 2 m). The lever left: those sources at a physical reach (rt-local-physical-10/-50: the inverse square windowed
    #   at a reach from their brightness, a torch 8 m, the bonfire 18 m, their intensity 1/10 or 1/50 of DS3's against the sun), and stronger (rt-local-x4); with
    #   the free lights cut and the exposure at full strength; the PT level's bounces on the physical reach; the default and the original as the same series'
    #   controls. Each lever a test tool already: no default changes.
    if($Part -eq 'lothric2'){ $cut='test-freeze-ai,rt-no-light-free';$full="$cut,rt-auto-exposure-full"
        foreach($v in @(@('nat','test-freeze-ai'),@('nat-free-full',$full),@('nat-free-full-phys10',"$full,rt-local-physical-10"),@('nat-free-full-phys50',"$full,rt-local-physical-50"),
            @('nat-free-full-x4',"$full,rt-local-x4"),@('nat-free-full-phys10-pt',"$full,rt-local-physical-10,dlss-quality,rt-pt"))){ $plan+=(& $play "$Prefix-lothric-$($v[0])" 'Native' $v[1] 'lothric' '') }
        $plan+=(& $play "$Prefix-lothric-orig" 'Reference' 'test-freeze-ai' 'lothric' '') }
    # cutfree (Thomas, 2026-11-28 20:08, his answer to the 16:20 choice: « 1 et 3 »: the free lights alone cut, a sheet of that case first; the named fills and the windows kept):
    #   four places (the Cathedral, Firelink, the Archives, Lothric) at the default rt level, the default, rt-no-light-free, and rt-no-light-free with rt-auto-exposure-full (the exposure at full strength: the interiors' physical lever, D-0280's half strength Thomas's, shown beside it).
    # pools (tranche 4's rest, 2026-11-29): which visible emitters' lights the added surfaces stop at Firelink's candle shelves and the Archives'
    #   right alcove (« Next » 8's left pools): the default (the split; the effect lights' boxes and places: i144-t4y's flame witness), then under the split
    #   one family more on the original's casters alone (rt-local-noadded-effect at both, -source and -atemitter at the Archives) and the effect lights the flame source left at
    #   the game's point (rt-local-noadded-unplaced, -unplaced; a default in series i144-p2 (build-p3), whose -placedonly runs were the split alone,
    #   until the final review's M3 put it back behind its test flag: its default is Thomas's). Diagnostics: no default changes.
    if($Part -eq 'pools'){ $plan+=(& $play "$Prefix-firelink-nat" 'Native' 'test-freeze-ai' 'firelink' '')
        foreach($v in 'effect'){ $plan+=(& $play "$Prefix-firelink-nat-$v" 'Native' "test-freeze-ai,rt-local-noadded-$v" 'firelink' '') }
        $plan+=(& $play "$Prefix-firelink-nat-unplaced" 'Native' 'test-freeze-ai,rt-local-noadded-unplaced' 'firelink' '')
        $plan+=(& $play "$Prefix-archives-nat" 'Native' 'test-freeze-ai' 'archives' '')
        foreach($v in 'effect','source','atemitter'){ $plan+=(& $play "$Prefix-archives-nat-$v" 'Native' "test-freeze-ai,rt-local-noadded-$v" 'archives' '') }
        $plan+=(& $play "$Prefix-archives-nat-unplaced" 'Native' 'test-freeze-ai,rt-local-noadded-unplaced' 'archives' '') }
    # d0319 (the unplaced rule, 2026-11-29): the default (D-0318's split) against rt-local-noadded-unplaced at the bonfires the pools' series read
    #   and the other places D-0318's series took (the Cathedral, Lothric), and the Smouldering Lake save (series i144-p2 ran it as the default
    #   against no-rt-local-unplaced, its runs -nat and -placedonly).
    if($Part -eq 'd0319'){ foreach($place in 'firelink','archives','cathedral','lothric','smouldering'){ $plan+=(& $play "$Prefix-$place-nat" 'Native' 'test-freeze-ai' $place '')
            $plan+=(& $play "$Prefix-$place-nat-unplaced" 'Native' 'test-freeze-ai,rt-local-noadded-unplaced' $place '') } }
    # walk (the unplaced rule's walking run, Thomas's condition for its default, 2026-11-29): the held Torch at the Irithyll Dungeon's bonfire as
    #   d0318's held runs (given, lit by F1), then walked after the cast (Run-AlphaCast -KeyStepsAfterCasts: Z, S, Q, D held and short Z taps, a shot
    #   every step and every 5 s of the waits; the end stands 10 s) and filmed (casts.mp4 through the steps): the default (D-0318's split) and the rule
    #   (rt-local-noadded-unplaced); Read-I144Walk.py reads the standing span. The key walk ends at the same place only some of the time (series i144-w1
    #   to w3): compare runs that end at the same view. walkorig: the same walk by the original renderer (Reference).
    if($Part -in 'walk','walkorig'){ $walks=if($Part -eq 'walk'){@(@{tag='nat';marks='test-freeze-ai'},@{tag='nat-unplaced';marks='test-freeze-ai,rt-local-noadded-unplaced'})}else{@(@{tag='orig';marks='test-freeze-ai';mode='Reference'})}
        foreach($v in $walks){
            $x=@{BootstrapMode=$(if($v.mode){$v.mode}else{'Native'});EffectFlags=$v.marks;SaveCopy=$saves.dungeon.path;SaveCopySha256=$saves.dungeon.hash;Continue=$true;Casts=1;Seconds=480;HoldSeconds=10;HoldShotEvery=5;GraphicsLevels=(& $window 1920 1080)
                GiveItems=$true;GiveSeconds=10;GiveConfirms=1;CastPlan='1:k112;1:u83';Video=$true;KeyStepsAfterCasts=$true
                KeySteps='w3;90,2500;w3;83,2500;w3;81,1500;w2;68,1500;w2;90,300;90,300;90,300;90,300;90,300;90,300;w3;83,4000;w3;90,4000;w10'}
            $plan+=@{run="$Prefix-walk-torch-$($v.tag)";args=$x;tools=@{give=@('w23000000');effects=@('L23000000')}} } }
    # embers (tranche 4's rest, the emissive triangles, 2026-11-29; the method of « Next » 8): the Smouldering Lake save's place (the Old King's Antechamber,
    #   the roots' glowing embers, the _em_Mask2 blends of I-0143 tranche 4, in the rays as emission), lit in the original by m38's warm free lights
    #   (« 動的_地底湖 », 245/115/65, strength 4 to 6, reach 20 to 30 m: the study's btl census). Whether the traced emission gives that light back: the
    #   default; the free lights cut (rt-no-light-free) with the exposure at full strength; on that the hits' emission x16 (rt-emissive-x16), the PT level
    #   (dlss-quality, rt-pt: its bounces meet the emitters); the PT level by default; the original. Each lever a test tool already: no default changes.
    if($Part -eq 'embers'){ $cut='test-freeze-ai,rt-no-light-free';$full="$cut,rt-auto-exposure-full"
        foreach($v in @(@('nat','test-freeze-ai'),@('nat-free-full',$full),@('nat-free-full-emis16',"$full,rt-emissive-x16"),@('nat-free-full-pt',"$full,dlss-quality,rt-pt"),
            @('nat-pt','test-freeze-ai,dlss-quality,rt-pt'))){ $plan+=(& $play "$Prefix-smouldering-$($v[0])" 'Native' $v[1] 'smouldering' '') }
        $plan+=(& $play "$Prefix-smouldering-orig" 'Reference' 'test-freeze-ai' 'smouldering' '') }
    if($Part -eq 'cutfree'){ foreach($place in 'cathedral','firelink','archives','lothric'){ $plan+=(& $play "$Prefix-$place-nat" 'Native' 'test-freeze-ai' $place '')
        $plan+=(& $play "$Prefix-$place-nat-free" 'Native' 'test-freeze-ai,rt-no-light-free' $place '');$plan+=(& $play "$Prefix-$place-nat-free-full" 'Native' 'test-freeze-ai,rt-no-light-free,rt-auto-exposure-full' $place '') } }
    # flame (tranche 4, Thomas 2026-11-28 15:31: « si tu corriges les sources lumineuses »): rt-flame-witness.flag's rows at the places whose
    #   pools the added surfaces put out (Firelink's bonfire, the Archives' and Irithyll's candles, the Cathedral, Lothric): each effect light's
    #   effect object, its head node's particle box against the light's point (no picture read; the default otherwise).
    if($Part -eq 'flame'){ foreach($place in 'firelink','archives','irithyll','cathedral','lothric'){ $x=(& $play "$Prefix-$place-nat-flame" 'Native' 'test-freeze-ai,rt-flame-witness' $place '');$x.args.HoldSeconds=20;$plan+=$x } }
    if($Part -eq 'skyzones'){   # the zones whose sky instances no live census has listed: rt-sky-witness, the back view, the usual hold; outdoor saves first
        foreach($z in 'dregheap','road','lothric','cathedral','ringed','farron','smouldering','garden','untended'){ $plan+=(& $play "$Prefix-$z-nat-skyw" 'Native' 'test-freeze-ai,rt-sky-witness' $z '') } }
    if($Part -eq 'veil'){
        $plan+=(& $play "$Prefix-peak-nat-nocache" 'Native' 'test-freeze-ai,no-rt-cache' 'peak' '')
        $plan+=(& $play "$Prefix-peak-nat-gimean" 'Native' 'test-freeze-ai,rt-gi-mean,world-pictures' 'peak' '')   # world-pictures: the accumulation is written only beside the world pictures
        $plan+=(& $play "$Prefix-peak-nat-nocache-sky2" 'Native' 'test-freeze-ai,no-rt-cache,rt-sky-diffuse-x2' 'peak' '')
        $plan+=(& $play "$Prefix-peak-nat-dlss" 'Native' 'test-freeze-ai,dlss-quality' 'peak' '')   # the same view under DLSS Quality with Ray Reconstruction (its default): the diffuse ambient's denoiser is then RR, not NRD
        $plan+=(& $play "$Prefix-peak-nat-dlss-baked" 'Native' 'test-freeze-ai,dlss-quality,rt-baked-ambient' 'peak' '') }   # its twin with the baked ambient: what the upscaler alone does to the far castle
    if($Part -eq 'veilgb'){ $plan+=(& $play "$Prefix-peak-nat-gb" 'Native' 'test-freeze-ai,world-pictures,gbuffer-pictures' 'peak' '') }
    # the cuts by the families each place's banks hold (light_family_table.h, distinct ids by map: m40 none named; m35 sources; m39 sources and fills;
    # m30_01 and m37 sources, fills and windows; m30_00 fills and windows) and the two run-time halves of the unplaced ones (free, at-emitter) everywhere.
    # familiesmore: the cuts the first families series (i144-t3i, the second step review's H1 and M2) left out, the same prefix to join its sheets.
    $familyCuts=[ordered]@{firelink=@('free','at-emitter');cathedral=@('free','at-emitter','source');dungeon=@('free','at-emitter','source','fill');lothric=@('free','at-emitter','source','fill','window')
        irithyll=@('free','at-emitter','source','fill','window');highwall=@('free','at-emitter','fill','window')}
    $familyFirst=@{firelink=@('free');cathedral=@('free','source');dungeon=@('free','fill');lothric=@('free','fill','window');irithyll=@('free','fill','window');highwall=@('free')}
    # familieswindows: the places of most of the lights named windows (the Grand Archives m34_01: windows and unnamed; the Ringed City m51_00:
    # windows and fills, no source under the place rule), by default and without each family their banks hold and both halves of the unplaced ones.
    # Each cut is measured against the scene with every bank light, the module's default (nothing cut without a flag).
    $famBase='test-freeze-ai'   # nothing cut by default (the final review's H1): each run's cut is its own flag
    # familieslothric: Lothric Castle again under the place rule (952b4794b: its « bonfire room » lights, sources before, now placed at run time),
    # by default and without each family its banks hold and both halves of the unplaced ones; a new prefix (its own sheets).
    if($Part -eq 'familieslothric'){ $plan+=(& $play "$Prefix-lothric-nat-fam-def" 'Native' $famBase 'lothric' '')
        foreach($c in 'free','at-emitter','source','fill','window'){ $plan+=(& $play "$Prefix-lothric-nat-fam-no$c" 'Native' "$famBase,rt-no-light-$c" 'lothric' '') } }
    if($Part -eq 'familiesdefault'){ foreach($place in 'irithyll','lothric'){ $plan+=(& $play "$Prefix-$place-nat-fam-shipped" 'Native' 'test-freeze-ai' $place '') } }
    if($Part -eq 'familieswindows'){ foreach($place in 'archives','ringed'){ $plan+=(& $play "$Prefix-$place-nat-fam-def" 'Native' $famBase $place '')
            $cuts=if($place -eq 'archives'){ @('window','free','at-emitter') }else{ @('window','fill','free','at-emitter') }
            foreach($c in $cuts){ $plan+=(& $play "$Prefix-$place-nat-fam-no$c" 'Native' "$famBase,rt-no-light-$c" $place '') } } }
    if($Part -in 'families','familiesmore'){
        foreach($place in $familyCuts.Keys){ if($Part -eq 'families'){ $plan+=(& $play "$Prefix-$place-nat-fam-def" 'Native' $famBase $place '') }
            foreach($c in $familyCuts[$place]){ if($Part -eq 'familiesmore' -and $familyFirst[$place] -contains $c){ continue }
                $plan+=(& $play "$Prefix-$place-nat-fam-no$c" 'Native' "$famBase,rt-no-light-$c" $place '') } } }
    if($Part -eq 'veilview'){ $plan+=(& $play "$Prefix-peak-nat-view" 'Native' 'test-freeze-ai,rt-view,world-pictures,gbuffer-pictures' 'peak' '') }
    if($Part -eq 'ariandel'){   # I-0140 e71's and I-0139 t3f's arguments (Eta's save copy, the travel to Sister Friede, the tour's flags, the teleport facing his chair), the same moment in each run
        $eta=$saves.firelink
        $tour='world-pictures,rt-scene,rt-fail-magenta'   # the flags the witnessed runs carried: i139-t3f-b22-friede-intro-nat's (e71's: pix-capture,rt-scene); the original carried none (i139-t3f-...-orig: EffectFlags '')
        foreach($v in @(@('nat','Native',$tour),@('nat-baked','Native',"$tour,rt-baked-ambient"),@('orig','Reference',''),@('orig-cut','Reference','no-chr-lantern'))){   # orig-cut (the final review's M2): the original without the player's own light, as the native runs (D-0311)
            $plan+=@{run="$Prefix-ariandel-$($v[0])";args=@{BootstrapMode=$v[1];EffectFlags=$v[2];SaveCopy=$eta.path;SaveCopySha256=$eta.hash;Continue=$true;BonfirePages=$true;TravelPress='923,191;400,412'
                ArriveSeconds=45;StaySeconds=5;Casts=0;Seconds=900;Teleport='-239.9 27.4 -230.1 6';TeleportWait=10;SetFlag='14500801 0;74500300 1;14505521 0';FlagShots=@(5);KeySteps='w8'
                HoldSeconds=30;HoldShotEvery=10;GraphicsLevels=(& $window 1920 1080)};tools=@{revive=@(14500800)}} } }   # 14500800: Sister Friede's defeat flag (Run-I139Boss's row b22; the tour's journals: test_revive cleared 1)
