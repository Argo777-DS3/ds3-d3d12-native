# I-0149 T7a's slots (the medium on the paths' specular legs, DESIGN-T7 §3, §9). 1920x1080 borderless on the ASUS (D-0337), the zones'
# saves, offline, restored by hash at every run (Run-R7aGi.ps1 through Run-ZoneWalk.ps1), a still camera aimed at (the thick-fog views drift or
# settle differently: the held blocks (L, T, U, E, Q, O, M, V) hold the follow camera's view, camera-hold.flag, its capture rows read and compared between a block's arms), world pictures. Views: `m30`
# (the High Wall's bonfire yard, outdoors: the mist by place, the sun) and `m40` (Firelink's bonfire view, no teleport, still). Arms (the
# PT level, the cover's fills traced, rt-path, one path, option b, the defaults):
#   pt      the integrator, DS3's forward fog on the specular legs (today)
#   ptmed   the integrator with the medium on its specular legs (rt-path-medium: fog_solve_medium's volumes, FogLeg)
#   ptwit   T7a's positive witness (ptmed with rt-path-medium-witness: each leg FogLeg fogs drawn as its difference against DS3's forward fog,
#           red the brighter, blue the darker, x 8, green the forward leg / 4; the integrator's other light out) with rt-gi-mean, whose sums
#           (world-<frame>-gi-mean.rgba32f, before RR and the composite) are its reading (Read-I149T7Witness.py); the screen mixes the other passes in
#   ptgpu, ptmedgpu  the cost pair (rt-gpu-measure)
#   basegpu  the default integrator's cost on -BaseBuild (the build before FogLeg), against ptgpu on -Build (DESIGN-T7 §9: FogLeg behind a
#            branch the default programmes do not take)
# Views in thick fog (lane A's saves, Run-I144Fog's table, by Run-R7aGi's -ExtraSaves): `road` (the Road of Sacrifices' bonfire, m33_00, the mist by
# place) and `farron` (Farron Keep's bonfire, m33_00), each the save's arrival view (the Road's camera drifts); by -Views, the teleported views
# (Run-R7aGi): `roadwoods` (Crucifixion Woods' bonfire start, the Road's save), `farronsw` (Farron's swamp), `roadtp` (the Road's start: still drifts),
# `woods` (the same bonfire start from its own save: `roadwoods` from the Road's save draws a black world from the teleport on, block T d10b).
# Blocks: P (pt then pp at m30, 300 s: the default library and its probe copy, path_ser's hang, a crash logged and the next arm run), F (ptwit, ptwitref, pteye, ptmed, ptref at m30: T7a against the reference arm and the eye arm, DESIGN-T7 §2.3 (a) and (b)), H (ptbaseg at m30 on -BaseBuild: T6 module, the night flags with gbuffer-pictures, SER), C (ptnc at m30: SER with the driver shader caches off, no-driver-shader-cache.flag, path_ser hang test), R (ptnr at m30: SER's dispatch, path_ser built without MaybeReorderThread, rt-ser-no-reorder.flag, path_ser hang test), B (psN at m30, 300 s: the hang's bisection, path_ser's reorder only at the sites N names, rt-ser-sites-N.flag: 1 the first leg, 2 the later legs, 4 the far side's probe, 8 the other sites, 16 a constant hint; by -Arms), S (pt, ptmed at both views: the first flag-on run, the D3D12 debug layer's rows and the pictures), W (ptwit at m30, road and farron: the
# witness), T (pt, ptmed, ptwit at woods and farronsw, ptwitref there for 480 s, the camera held, -NoSer: the medium's pictures in thick fog), G (the cost, the whole PC
# only: m30, -Measure, two repeats), D (basegpu, ptgpu: the default programmes' cost, the whole PC only, -BaseBuild required). Labels i149-t7<block lower><tag>r<repeat>-<arm>-<view> (-Tag: a later slot's runs, never an existing
# run's name). -Arms: some of the block's arms alone, in the block's order. -NoSer: no-rt-ser on every arm (the integrator's paths by the
# pixel shader, the same picture; not for the cost blocks, whose numbers are SER's).
# Blocks J (pt, ptmed at m30, two repeats: block S's bright blots counted), K (ptwit, ptwitref, ptwitrefsun at m30, two repeats, -NoSer: block F's red patch split into the taps' and the sun's shares), L (ptmed, ptwit at
# m37glass, the camera held: path_glass's FogLeg, GLASS lines with glass_frames since the hold; m45 dropped: no glass under its held view, its DIFFER 0.15;
# from lane B's fourth thread its held view aimed at the glass ($aims, keyed by view): not like its d4 to d11 runs, unaimed)
# and U (block K's arms at the Road's held view, two repeats, -NoSer).
# Block Q (lane B's fifth thread: the own cameras' premise and the sheet's floor, Analyse-T7Premise.py): pt alone, held, aimed and pinned as block E,
# two repeats at m30, the Road and m37glass (a same-arm pair: the run-to-run floor of block E's maps) and at m37glassoff (m37glass's teleport 3 cm
# along +x, the eye pinned to m37glass's: its own camera a few cm from m37glass's, the premise's test), -NoSer.
# Block O (T7b's sheet: ptmed, ptout, ptwitout, ptrefout at m30, the Road and m37glass, held, aimed and pinned), M (T7c: ptmed, ptlegs, the same
# views) and V (T7d: pt, ptmed, ptwater at farronsw, Farron's swamp from the farron save, held, not aimed), each -NoSer.
param([Parameter(Mandatory)][string]$Build,[string]$BaseBuild='',[string]$Blocks='S',[ValidatePattern('^[a-z0-9]*$')][string]$Tag='',[int]$Repeats=0,[string]$Views='',[int]$Seconds=0,[ValidatePattern('^[a-z0-9,]*$')][string]$Arms='',[switch]$NoSer,[switch]$DryRun)
$ErrorActionPreference='Stop'
# Held aims (camera-hold-aim.txt « x y z », the MSB frame, written beside the arm's module before its run and removed after it and at the slot's start:
# StartupTrace knows nothing of it): a held view whose capture is turned toward a point (camera_laws::AimHeldView). m37glass: the arrival view
# faces away from the hall's glass (block L d11, its capture's forward +x); the point between m37's lower window row m010060_3001 to _3003
# (715.3 to 696.3, -106.2, -1060.2 in its MSB, read 2026-12-08 with SoulsFormats) and its m010085 row (-98.0, -1064.1).
# « x y z ex ey ez »: the eye too (aims.json's eye), the held position pinned: block E e1's arms held positions millimetres apart (the
# per-call lerps), every pair APART at 1 m of depth. The eyes are captured positions (m37glass: E e1's pt; m30 and the Road: E e2c's pt on build-t7e3,
# unaimed, their point 50 m along that capture's forward). Every held block at a listed view is aimed (keyed by view): E and L at m37glass, E, T and U at the Road; a view's eye comes from a
# capture on the current build at that view (the module pins only within 5 cm of the captured position: eye_from, eye_refused).
$aims=@{};foreach($p in (Get-Content -LiteralPath "$PSScriptRoot/aims.json" -Raw | ConvertFrom-Json).psobject.Properties){$aims[$p.Name]=(& python -I -c "import sys;sys.path.insert(0,sys.argv[1]);import T7Hold as h;print(h.aim_for(sys.argv[2])['text'])" $PSScriptRoot $p.Name);if($LASTEXITCODE -or -not $aims[$p.Name]){throw "aims.json: the entry $($p.Name) does not validate"}}   # the point, then the eye when pinned, as T7Hold.aim_for gives them   # aims.json: the one table (T7Hold.aim_for)
$repo=Split-Path -Parent (Split-Path -Parent $PSScriptRoot)   # the checkout this runner lives in
$runner="$repo/investigations/I-0126-rt-gi/Run-R7aGi.ps1"
$art='C:/Users/User/Desktop/DS3_evidences/I-0149/artifacts'
$log="$art/runs-t7.log"
$ptPlain='test-no-ai,world-pictures,rt-scene,rt-fail-magenta,rt-pt,rt-fill-traced,rt-cover-shadowed,borderless'
$pt='rt-path,rt-path-single,rt-path-ds3-specular'
$armFlags=@{pt="$ptPlain,$pt";ptnc="$ptPlain,$pt,no-driver-shader-cache";ptnr="$ptPlain,$pt,rt-ser-no-reorder";ptbaseg="$ptPlain,$pt,gbuffer-pictures";ptmed="$ptPlain,$pt,rt-path-medium";ptwit="$ptPlain,$pt,rt-path-medium,rt-path-medium-witness,rt-gi-mean";ptref="$ptPlain,$pt,rt-path-medium,rt-path-medium-ref";ptwitref="$ptPlain,$pt,rt-path-medium,rt-path-medium-witness,rt-gi-mean,rt-path-medium-ref";ptwitrefsun="$ptPlain,$pt,rt-path-medium,rt-path-medium-witness,rt-gi-mean,rt-path-medium-ref,rt-path-medium-ref-sun";pteye="$ptPlain,$pt,rt-path-medium,rt-path-medium-witness,rt-gi-mean,rt-path-medium-eye";ptgpu="$ptPlain,$pt,rt-gpu-measure";ptmedgpu="$ptPlain,$pt,rt-path-medium,rt-gpu-measure";basegpu="$ptPlain,$pt,rt-gpu-measure"}
# T7b (DESIGN-T7 §4, rt-path-medium-out.flag: the outside part of each leg, kRtPathMediumOut 524288 in the state rows' flags; the arms' builds, -NoSer): ptout T7b's pictures,
# ptwitout its witness, ptrefout the reference with the outside part (its pair for the sheet).
$armFlags['ptout']="$ptPlain,$pt,rt-path-medium,rt-path-medium-out";$armFlags['ptwitout']="$ptPlain,$pt,rt-path-medium,rt-path-medium-witness,rt-gi-mean,rt-path-medium-out"
$armFlags['ptrefout']="$ptPlain,$pt,rt-path-medium,rt-path-medium-ref,rt-path-medium-out"
# T7c (DESIGN-T7 §5, rt-path-medium-legs.flag: the matter alone on the diffuse and later legs, kRtPathMediumLegs 1048576 in the state rows' flags; the arms' builds, -NoSer):
# ptlegs T7a with T7c. T7d (rt-path-medium-water.flag: the water's mirror's leg through FogLeg, rt_reflect_water_medium; no path flag, its frames native_rt_path_state's
# medium_water_frames): ptwater T7a with T7d.
$armFlags['ptlegs']="$ptPlain,$pt,rt-path-medium,rt-path-medium-legs";$armFlags['ptwater']="$ptPlain,$pt,rt-path-medium,rt-path-medium-water"
# basegpu runs -BaseBuild, a build before FogLeg and fog_solve_medium: its state rows have neither counter, so the medium's checks skip it.
$baseArm=@{basegpu=$true;ptbaseg=$true}
# Block B's arms (the RCA's lead 4): ps0 to ps31, the integrator with path_ser's sites library and the sites N (rt-ser-sites-N.flag), SER on.
$sitesArms=@(0..31 | ForEach-Object { "ps$_" });foreach($n in 0..31){$armFlags["ps$n"]="$ptPlain,$pt,rt-ser-sites-$n"}
# Block P's probe arm (Thomas 2026-12-07, « une sonde et un journal »): pp, the integrator with path_ser's probe library (rt-path-probe.flag: the
# default library with RtProbe, its words and the ring of the frames' inputs logged by ExitNative), SER on; block P runs pt (the default library, the
# arm that hung) then pp, a hang their answer.
$armFlags['pp']="$ptPlain,$pt,rt-path-probe"
# The integrator's row each arm must journal (native_rt_path: on, its flags) and the last two native_rt_path_state rows (on, no why, the
# same flags, frames growing, `missed` unchanged); the medium's arms also the flag's row (native_test_flag rt-path-medium.flag on) and,
# between the last two state rows, frames whose integrator read the volumes (native_rt_path_state's medium_frames) and fog_solve_medium's
# frames (native_rt_fog_state's path_frames) growing, and over the whole run (the counters are cumulative) no refused frame and
# medium_frames equal to frames; the plain arms none of either.
$pathFlags=@{pp=132;ptwitrefsun=132;pteye=132;ptref=132;ptwitref=132;pt=132;ptnc=132;ptnr=132;ptbaseg=132;ptmed=132;ptwit=132;ptgpu=132;ptmedgpu=132;basegpu=132}
foreach($n in 0..31){$pathFlags["ps$n"]=132}
$medium=@{pp=$false;ptwitrefsun=$true;pteye=$true;ptref=$true;ptwitref=$true;pt=$false;ptnc=$false;ptnr=$false;ptbaseg=$false;ptmed=$true;ptwit=$true;ptgpu=$false;ptmedgpu=$true;basegpu=$false}
# The witness's bit (kRtPathMediumWitness, 4096) joins the integrator's flags after native_rt_path's row (with rt-path-medium's, later at the
# start): the state rows carry it, the startup row not; the witness's arm also its flag's row (native_test_flag rt-path-medium-witness.flag on).
$stateFlags=@{ptwit=4228;ptref=8324;ptwitref=12420;pteye=20612;ptwitrefsun=45188;ptout=524420;ptwitout=528516;ptrefout=532612};$witness=@{ptwit=$true;ptwitref=$true;pteye=$true;ptwitrefsun=$true;ptwitout=$true}
foreach($a in 'ptout','ptwitout','ptrefout'){$pathFlags[$a]=132;$medium[$a]=$true};$outArm=@{ptout=$true;ptwitout=$true;ptrefout=$true}
foreach($a in 'ptlegs','ptwater'){$pathFlags[$a]=132;$medium[$a]=$true};$stateFlags['ptlegs']=1048708;$legsArm=@{ptlegs=$true};$waterArm=@{ptwater=$true}
# DESIGN-T7 §2.3 (a), the reference arm (rt-path-medium-ref.flag: FogLeg with K 32 and each tap's sun traced; kRtPathMediumRef 8192 joins the state rows' flags):
# ptref its pictures, ptwitref its witness (the sums against ptwit's at the same still view: T7a's error against the reference, Read-I149T7Witness.py --against).
$reference=@{ptref=$true;ptwitref=$true;ptwitrefsun=$true;ptrefout=$true}
# The reference's cross arm (rt-path-medium-ref-sun.flag, kRtPathMediumRefSun 32768 in the state rows' flags): ptwitrefsun, the reference's traced sun at T7a's
# K = 6; block K's three witnesses at m30 split T7a against the reference (the red patch on the wet floor, block F) into the taps' share and the sun's.
$referenceSun=@{ptwitrefsun=$true}
# DESIGN-T7 §2.3 (b), the eye arm (rt-path-medium-eye.flag with the witness, kRtPathMediumEye 16384): pteye, FogLeg along the eye's ray against FogEval at the pixel, its sums read as ptwit's.
$eyeArm=@{pteye=$true}
$extraSaves=@('road=eta-i139-z16-road-of-sacrifices-20261112-204340=0FE2C1D29E1A459BE101A4883F795AEFB03DEA713DCAE4C3797A85B375411C0D',
    'farron=eta-r11c-farron-20261110-083808=9AF97EA63860E873903168F4C8F462E86B8F14018545F83D2317E46FB4A46FF2',   # Run-I144Fog.ps1's hashes
    'm51=eta-r11c-ringed-20261110-094959=9CE91AB559A522F93581676FE550F9D1FDF325FFA386B8BA95BF14932A560C0C',   # m51glass: the Ringed City's save (Run-I149T4.ps1's)
    'woods=shebang-zones-iota-m33-20261018-165305=1908C700CD88E463531F4D7DC44E464B39A1ACB31DB7CB1850D3F436E57B79EC')   # woods: Crucifixion Woods' bonfire save (Run-I149T4.ps1's m33swamp)
# LIVE-RUN-NOTES « Screens and capture »: borderless.flag with the full-screen mode at the ASUS's own 1920x1080 (the picture at 1920x1080).
$borderlessLevels='ScreenMode=FULLSCREEN;Resolution-FullScreenWidth=1920;Resolution-FullScreenHeight=1080'
$blockDef=@{
    S=@{arms='pt,ptmed';views='m30,m40';repeats=1;seconds=120;measure=$false}
    C=@{arms='ptnc';views='m30';repeats=1;seconds=120;measure=$false}   # path_ser's hang: SER with the driver's shader caches off (no-driver-shader-cache.flag), never -NoSer
    R=@{arms='ptnr';views='m30';repeats=1;seconds=120;measure=$false}   # path_ser's hang: SER's dispatch without the reorder (rt-ser-no-reorder.flag: path_ser's library built without MaybeReorderThread), never -NoSer
    H=@{arms='ptbaseg';views='m30';repeats=1;seconds=120;measure=$false}   # path_ser's hang: -BaseBuild (T6's module) with the night's flags, gbuffer-pictures included, SER
    B=@{arms=($sitesArms -join ',');views='m30';repeats=1;seconds=300;measure=$false}   # path_ser's hang's bisection: -Arms names the sites (ps15 the positive control: every site), never -NoSer
    P=@{arms='pt,pp';views='m30';repeats=1;seconds=300;measure=$false}   # path_ser's hang: the default library (pt) and its probe's copy (pp), a hang their answer, never -NoSer
    W=@{arms='ptwit';views='m30,road,farron';repeats=1;seconds=120;measure=$false}
    F=@{arms='ptwit,ptwitref,pteye,ptmed,ptref';views='m30';repeats=1;seconds=120;measure=$false}   # the reference arm (DESIGN-T7 §2.3 (a)) on a still view: the witnesses' sums and the pictures, T7a against it
    J=@{arms='pt,ptmed';views='m30';repeats=2;seconds=120;measure=$false}   # block S's bright blots (near flakes, RESULT-08-T7): their count in pt and ptmed's stills at m30, two repeats
    K=@{arms='ptwit,ptwitref,ptwitrefsun';views='m30';repeats=2;seconds=120;measure=$false;flags='world-pictures-game'}   # the red patch: T7a, the reference, its cross arm, two repeats (the run-to-run floor), -NoSer
    L=@{arms='ptmed,ptwit';views='m37glass';repeats=1;seconds=180;measure=$false;flags='camera-hold'}   # path_glass's FogLeg and its witness at the glass views, the camera held
    T=@{arms='pt,ptmed,ptwit,ptwitref';views='woods,farronsw';repeats=1;seconds=180;armSeconds=@{ptwitref=480};measure=$false;flags='camera-hold,world-pictures-game'}   # the medium's pictures in thick fog, the camera held (camera-hold.flag), at game times (Make-I149T7FogSheet.py); ptwitref the reference with the banks' sun, -NoSer
    # DESIGN-T7 §8's sheet (Make-I149T7Sheet8.py): today, T7a, the reference's pictures and the witness's fogged specular mask at each witness view, the
    # camera held (m37glass aimed at the glass, $aims), pictures at game times; ptref the reference at its own seconds (its clock about a third of the wall's), -NoSer
    E=@{arms='pt,ptmed,ptwit,ptref';views='m30,road,m37glass';repeats=1;seconds=180;armSeconds=@{ptref=480};measure=$false;flags='camera-hold,world-pictures-game'}
    Q=@{arms='pt';views='m30,road,m37glass,m37glassoff';repeats=2;seconds=180;measure=$false;flags='camera-hold,world-pictures-game'}   # the premise and the floor (above), -NoSer
    # T7b's sheet (DESIGN-T7 §8): T7a, T7b, its witness and the reference with the outside part, held, aimed and pinned as block E; ptrefout at its own seconds, -NoSer
    O=@{arms='ptmed,ptout,ptwitout,ptrefout';views='m30,road,m37glass';repeats=1;seconds=180;armSeconds=@{ptrefout=480};measure=$false;flags='camera-hold,world-pictures-game'}
    # T7c's pictures (DESIGN-T7 §5): T7a and T7a with T7c, held, aimed and pinned as block E, -NoSer
    M=@{arms='ptmed,ptlegs';views='m30,road,m37glass';repeats=1;seconds=180;measure=$false;flags='camera-hold,world-pictures-game'}
    # T7d's pictures (DESIGN-T7 §0): today, T7a, T7a with the water's mirror's leg, at farronsw (Farron's swamp, the farron save teleported: block T
    # d10's walk-4.png shows the swamp's water on screen's left, its native_rt_water frames growing; held, not aimed; m30water and m37's Anor Londo save
    # draw no water rows, the step reviews' M2 and H1), -NoSer; every arm must draw the water rows (native_rt_water's frames: a water model's plane
    # published, not proof that it is on screen: the sheet's reading checks the water in the pictures)
    V=@{arms='pt,ptmed,ptwater';views='farronsw';repeats=1;seconds=180;measure=$false;flags='camera-hold,world-pictures-game'}
    U=@{arms='ptwit,ptwitrefsun,ptwitref';views='road';repeats=2;seconds=180;measure=$false;flags='camera-hold,world-pictures-game'}   # block K at the Road's held view: T7a below the reference there (block T), the sun's and the taps' shares, two repeats, -NoSer
    G=@{arms='ptgpu,ptmedgpu';views='m30';repeats=2;seconds=180;measure=$true}
    D=@{arms='basegpu,ptgpu';views='m30';repeats=2;seconds=180;measure=$true}}
function Get-LastTwo([string]$Folder,[string]$Event){
    $rows=@(Get-Content -LiteralPath "$Folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match "`"event`":`"$Event`"" } | Select-Object -Last 2)
    ,@($rows | ForEach-Object { $_ | ConvertFrom-Json })}
try{
    # Every run this slot will make: none existing already, none twice, a known block and arm.
    $planned=@{};$heldViews=@{}
    foreach($block in @($Blocks -split ',')){$d=$blockDef[$block];if(-not $d){throw "no block $block"}
        $n=if($Repeats -gt 0){$Repeats}else{$d.repeats};$v=if($Views){$Views}else{$d.views}
        foreach($r in 1..$n){foreach($view in @($v -split ',')){
            foreach($arm in @($d.arms -split ',' | Where-Object { -not $Arms -or $_ -in @($Arms -split ',') })){if(-not $armFlags[$arm]){throw "no arm $arm"}
                $name="i149-t7$($block.ToLower())$($Tag)r$r-$arm-$view";if($planned.ContainsKey($name)){throw "run $name planned twice"};$planned[$name]=$true
                if(Get-ChildItem -LiteralPath "$repo/evidence/I-0066/artifacts" -Filter "$name-gi*" -ErrorAction SilentlyContinue){throw "run $name exists: another -Tag"}}}}}
    if(-not $planned.Count){throw 'no run planned (-Arms outside the blocks?)'}
    if($NoSer -and (@($Blocks -split ',') | Where-Object { $blockDef[$_].measure })){throw '-NoSer: not with a cost block (G, D)'}
    if($NoSer -and (@($Blocks -split ',') | Where-Object { $_ -in 'C','H','R','B','P' })){throw '-NoSer: not with block C, H, R, B or P (their runs are SER)'}
    if((@($Blocks -split ',') -contains 'B') -and -not $Arms){throw 'block B: -Arms names the sites (psN), 32 runs otherwise'}
    # The reference and eye arms are built into path_trace's and path_glass's arms builds alone (rt_reflect_path_*_arms, RT_PATH_MEDIUM_ARMS; the module refuses
    # their flags with SER on). A witness pair for --against (ptwit, ptwitref) must share the programme: ptwit in blocks F, K, T and U only under -NoSer (the step review's L4).
    if((@($Blocks -split ',') -contains 'E') -and -not $NoSer){throw 'block E: -NoSer, whatever -Arms (its four runs on one programme: the sheet pairs them; the second step review''s M3)'}
    if((@($Blocks -split ',') -contains 'O') -and -not $NoSer){throw 'block O: -NoSer (T7b and the reference are compiled in the arms'' builds, the pixel shader''s paths)'}
    foreach($nk in 'M','V'){if((@($Blocks -split ',') -contains $nk) -and -not $NoSer){throw "block ${nk}: -NoSer (T7c is compiled in the arms' builds; block V's arms on one programme)"}}
    if((@($Blocks -split ',') -contains 'Q') -and -not $NoSer){throw 'block Q: -NoSer (its pairs against block E''s pictures, on the pixel shader''s programme)'}
    foreach($fk in 'E','F','K','T','U'){if((@($Blocks -split ',') -contains $fk) -and -not $NoSer -and (-not $Arms -or 'ptwit' -in @($Arms -split ','))){throw "block ${fk}: ptwit only under -NoSer (its pair ptwitref runs on the pixel shader's programme)"}
    if((@($Blocks -split ',') -contains $fk) -and -not $NoSer -and (@($blockDef[$fk].arms -split ',' | Where-Object { (-not $Arms -or $_ -in @($Arms -split ',')) -and ($reference[$_] -or $eyeArm[$_]) }).Count)){throw "block ${fk}: -NoSer (its reference and eye arms run on the pixel shader's paths)"}}
    if((@($Blocks -split ',') -contains 'H') -and (-not $BaseBuild -or -not (Test-Path -LiteralPath "$BaseBuild/game_bootstrap.dll"))){throw "block H: no module in -BaseBuild '$BaseBuild'"}
    $known=@($Blocks -split ',' | ForEach-Object { $blockDef[$_].arms -split ',' })
    foreach($a in @($Arms -split ',' | Where-Object { $_ })){if($a -notin $known){throw "-Arms $a is no arm of $Blocks"}}
    if(-not (Test-Path -LiteralPath "$Build/game_bootstrap.dll")){throw "no module in $Build"}
    if(@($Blocks -split ',') -contains 'D'){if(-not $BaseBuild -or -not (Test-Path -LiteralPath "$BaseBuild/game_bootstrap.dll")){throw "block D: no module in -BaseBuild '$BaseBuild'"}
        if((Get-FileHash -LiteralPath "$BaseBuild/game_bootstrap.dll").Hash -eq (Get-FileHash -LiteralPath "$Build/game_bootstrap.dll").Hash){throw 'block D: -BaseBuild holds the same module as -Build'}}
    # aims.json checked before anything runs (the third step review's L2): at the script's start, where $aims is read (T7Hold.aim_for).
    if($DryRun){"DRY RUN: $($planned.Keys.Count) runs: $(@($planned.Keys | Sort-Object) -join ' ')";return}
    foreach($b in @($Build,$BaseBuild | Where-Object { $_ })){$stale="$b/camera-hold-aim.txt";if(Test-Path -LiteralPath $stale){Remove-Item -LiteralPath $stale;"removed a stale $stale" | Add-Content $log}}
    foreach($block in @($Blocks -split ',')){
        $d=$blockDef[$block];$n=if($Repeats -gt 0){$Repeats}else{$d.repeats};$s=if($Seconds -gt 0){$Seconds}else{$d.seconds}
        $v=if($Views){$Views}else{$d.views}
        "BLOCK $block $(Get-Date -Format HH:mm:ss) repeats $n views $v" | Add-Content $log
        foreach($r in 1..$n){
            foreach($view in @($v -split ',')){
                foreach($arm in @($d.arms -split ',' | Where-Object { -not $Arms -or $_ -in @($Arms -split ',') })){
                    $flags=$armFlags[$arm];if($d.flags){$flags+=",$($d.flags)"};if($NoSer){$flags+=',no-rt-ser'}   # -NoSer: SER off on every arm (2026-12-07: path_ser hangs the GPU today, RESULT-08-T7)
                    # An arm's own seconds (block T's ptwitref: the reference's game clock at about a third of the wall's, one picture after the hold
                    # in 180 s at farronsw, block T d10), unless -Seconds sets every run's.
                    $sa=if($Seconds -gt 0){$Seconds}elseif($d.armSeconds -and $d.armSeconds.ContainsKey($arm)){$d.armSeconds[$arm]}else{$s}
                    "ARM $block r$r $view $arm $(Get-Date -Format HH:mm:ss) $flags $sa s" | Add-Content $log
                    $common=@{Prefix="i149-t7$($block.ToLower())$($Tag)r$r-$arm";BuildFolder=$(if($baseArm[$arm]){$BaseBuild}else{$Build});Zones=@($view);Sizes='1280x720';Modes='gi';Still=$true;Stay=$(if($d.measure){20}else{[Math]::Min(600,[Math]::Max(20,$sa-100))});Seconds=$sa;Flags=$flags;Log=$log;GraphicsLevels=$borderlessLevels;ExtraSaves=$extraSaves}
                    # Run-R7aGi's -Seconds does not lengthen a still run (its -Stay does: the view's time after the settle): a block's seconds past 120 become stay
                    # (block B's 300 s: 200 s at the view; 120 s keeps the 20 s of before).
                    if($d.measure){$common.Measure=$true}
                    $aimFile="$($common.BuildFolder)/camera-hold-aim.txt"
                    if($d.flags -match 'camera-hold' -and $aims.ContainsKey($view)){Set-Content -LiteralPath $aimFile -Value $aims[$view] -NoNewline -Encoding ascii;"AIM $arm $view $($aims[$view])" | Add-Content $log}
                    try{& $runner @common}finally{if(Test-Path -LiteralPath $aimFile){Remove-Item -LiteralPath $aimFile}}
                    $folder="$repo/evidence/I-0066/artifacts/$($common.Prefix)-$view-gi"
                    # A run that ended in a crash fails its arm whatever its rows (block S's first slot: a GPU hang passed the rows' checks).
                    $exit=Get-Content -LiteralPath "$folder/controller.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"crash_kind"' } | Select-Object -Last 1
                    $crash=if($exit){($exit | ConvertFrom-Json).crash_kind}else{'no controller row'}
                    # Block C (its step review M1): the driver cache's row read before the crash check, so that a hang with the call refused is not read as
                    # a hang with the cache off.
                    $cacheNote=''
                    if($arm -eq 'ptnc'){$cache=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"no-driver-shader-cache.flag"' } | Select-Object -First 1
                        $cacheNote=if($cache){" (driver cache row: $cache)"}else{' (no driver cache row)'}
                        if(-not $cache -or -not ($cache | ConvertFrom-Json).on){throw "arm $arm at ${view}: the driver cache was not turned off, the run tells nothing$cacheNote; crash $crash"}}
                    if($arm -eq 'ptnr'){$order=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"rt-ser-no-reorder.flag"' } | Select-Object -First 1
                        if(-not $order){throw "arm $arm at ${view}: no rt-ser-no-reorder.flag row, the run tells nothing; crash $crash"}
                        # T7a's final review L2: the row accepted, SER and rt-path on (rt_path in the row since build-t7s10; older builds' rows lack it).
                        $oj=$order | ConvertFrom-Json
                        if(-not $oj.on -or -not $oj.rt_ser -or ($oj.PSObject.Properties['rt_path'] -and -not $oj.rt_path)){throw "arm $arm at ${view}: the reorder row is $order, expected on with rt_ser and rt_path: the run tells nothing; crash $crash"}
                        $make=Get-LastTwo $folder 'native_rt_path_state';$cacheNote=" (path_ser: $(if($make.Count){"made in $($make[-1].ser_make_ms) ms, $($make[-1].dispatches) dispatches"}else{'no state row'}))"}
                    if($arm -match '^ps(\d+)$'){$want=[int]$Matches[1];$sites=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"rt-ser-sites.flag"' } | Select-Object -First 1
                        $sj=if($sites){$sites | ConvertFrom-Json}else{$null}
                        if(-not $sj -or -not $sj.on -or $sj.sites -ne $want -or -not $sj.rt_ser -or ($sj.PSObject.Properties['rt_path'] -and -not $sj.rt_path)){throw "arm $arm at ${view}: the sites row is $(if($sites){$sites}else{'missing'}), expected on, sites $want, rt_ser and rt_path: the run tells nothing; crash $crash"}
                        $make=Get-LastTwo $folder 'native_rt_path_state';$cacheNote=" (sites $want; path_ser: $(if($make.Count){"made in $($make[-1].ser_make_ms) ms, $($make[-1].dispatches) dispatches"}else{'no state row'}))"
                        "SITES $arm $view crash $crash$cacheNote" | Add-Content $log}
                    if($block -eq 'P'){$make=Get-LastTwo $folder 'native_rt_path_state';$probeNote=''
                        if($arm -eq 'pp'){$probe=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"rt-path-probe.flag"' } | Select-Object -First 1
                            $pj=if($probe){$probe | ConvertFrom-Json}else{$null}
                            if(-not $pj -or -not $pj.on -or ($pj.PSObject.Properties['rt_ser'] -and -not $pj.rt_ser) -or ($pj.PSObject.Properties['rt_path'] -and -not $pj.rt_path)){throw "arm $arm at ${view}: the probe's row is $(if($probe){$probe}else{'missing'}), expected on with rt_ser and rt_path: the run tells nothing; crash $crash"}
                            $alive=Get-LastTwo $folder 'native_rt_path_probe';$loss=@(Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"event":"native_rt_path_probe_(loss|frame)"' })
                            $probeNote="; probe: $(if($alive.Count){"last alive row open $($alive[-1].open), done $($alive[-1].done) of $($alive[-1].pixels), unfinished $($alive[-1].unfinished), ages $($alive[-1].age_young) to $($alive[-1].age_old)"}else{'no alive row'}), $($loss.Count) loss rows"
                            # The step review's M1: a probe that never opened or whose words never landed tells nothing (a crash or a clean run alike).
                            if(-not $alive.Count -or -not $alive[-1].open -or -not ($alive[-1].done -gt 0)){"TELLS-NOTHING $arm $view crash ${crash}: the probe's words never landed$probeNote" | Add-Content $log
                                if($crash -eq 'none'){throw "arm $arm at ${view}: the probe's words never landed$probeNote"}}}
                        $cacheNote=" (path_ser: $(if($make.Count){"made in $($make[-1].ser_make_ms) ms, $($make[-1].dispatches) dispatches"}else{'no state row'})$probeNote)"
                        "PROBE $arm $view crash $crash$cacheNote" | Add-Content $log}
                    # The step review's H1: a hang is block B's or P's answer only where SER ran (a state row with path_ser made and dispatches), else it tells nothing.
                    if($crash -ne 'none' -and ($arm -like 'ps*' -or $block -eq 'P')){$ran=Get-LastTwo $folder 'native_rt_path_state'
                        if(-not $ran.Count -or $ran[-1].ser_refused -or -not ($ran[-1].dispatches -gt 0)){"TELLS-NOTHING $arm $view crash ${crash}: no state row with path_ser's dispatches" | Add-Content $log}
                        continue}   # a hang is the answer (its SITES or PROBE line), the next arm runs
                    if($crash -ne 'none'){throw "arm $arm at $view crashed: $crash$cacheNote"}
                    $row=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"event":"native_rt_path"' } | Select-Object -First 1
                    $j=if($row){$row | ConvertFrom-Json}else{$null}
                    if(-not $j -or -not $j.on -or $j.flags -ne $pathFlags[$arm]){throw "arm $arm at $view journals $(if($row){$row}else{'no native_rt_path row'}): expected on, flags $($pathFlags[$arm])"}
                    $k=Get-LastTwo $folder 'native_rt_path_state';$f=Get-LastTwo $folder 'native_rt_fog_state'
                    $bad=$k.Count -lt 2 -or (-not $baseArm[$arm] -and $f.Count -lt 2)
                    if(-not $bad){$p0=$k[0];$k1=$k[1]
                        $want=if($stateFlags[$arm]){$stateFlags[$arm]}else{$pathFlags[$arm]}
                        $bad=-not $k1.on -or $k1.why -or $k1.flags -ne $want -or $k1.frames -le $p0.frames -or $k1.missed -ne $p0.missed
                        if(-not $baseArm[$arm]){$bad=$bad -or $null -eq $k1.medium_frames -or $null -eq $f[1].path_frames}}
                    if(-not $bad -and -not $baseArm[$arm]){$grew=$k[1].medium_frames -gt $k[0].medium_frames -and $f[1].path_frames -gt $f[0].path_frames
                        $none=$k[1].medium_frames -eq 0 -and $f[1].path_frames -eq 0
                        $bad=if($medium[$arm]){-not $grew}else{-not $none}}
                    if($medium[$arm]){$flag=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"rt-path-medium.flag"' } | Select-Object -First 1
                        if(-not $flag -or -not ($flag | ConvertFrom-Json).on){$bad=$true}
                        # Every medium arm (the final review's M2): no frame refused the medium and every integrator frame read the volumes, or a
                        # block's pictures or costs would mix FogLeg's frames with DS3's leg.
                        if($k.Count -ge 2 -and ($k[1].medium_refused -ne 0 -or $k[1].medium_frames -ne $k[1].frames)){$bad=$true}}
                    # Block C (its step review M2): SER really ran (path_ser made, its dispatches growing), or a clean run would only be -NoSer's
                    if(($arm -in 'ptnc','ptbaseg','ptnr' -or $arm -like 'ps*' -or $block -eq 'P') -and ($k.Count -lt 2 -or $k[1].ser_refused -or -not ($k[1].dispatches -gt $k[0].dispatches))){$bad=$true}
                    # The reference with the banks' sun traced (its row's "banks":"traced", builds since lane B's third thread): a run of block F's reference, whose banks kept the matter's V, is not taken for it.
                    # D-0348 (lane A, main 846cba608): the reference's cell sun takes the fog's own card share, its row's "cell_sun":"fog"; a build before it is not taken.
                    if($reference[$arm]){$flag=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"rt-path-medium-ref.flag"' } | Select-Object -First 1
                        if(-not $flag -or -not ($flag | ConvertFrom-Json).on -or ($flag | ConvertFrom-Json).banks -ne 'traced' -or ($flag | ConvertFrom-Json).cell_sun -ne 'fog'){$bad=$true}}
                    if($eyeArm[$arm]){$flag=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"rt-path-medium-eye.flag"' } | Select-Object -First 1
                        if(-not $flag -or -not ($flag | ConvertFrom-Json).on){$bad=$true}}
                    if($outArm[$arm]){$flag=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"rt-path-medium-out.flag"' } | Select-Object -First 1
                        if(-not $flag -or -not ($flag | ConvertFrom-Json).on){$bad=$true}}
                    if($legsArm[$arm]){$flag=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"rt-path-medium-legs.flag"' } | Select-Object -First 1
                        if(-not $flag -or -not ($flag | ConvertFrom-Json).on){$bad=$true}
                        # its step review's L3: the matter's volume written (T7c reads fog_path.z, set only with the dust's or mist's bits), path_matter_frames growing
                        if($f.Count -lt 2 -or $null -eq $f[1].path_matter_frames -or -not ($f[1].path_matter_frames -gt $f[0].path_matter_frames)){$bad=$true}}
                    # T7d: the flag's row on and the water's mirror's frames read the medium (medium_water_frames growing between the last two state rows, none refused)
                    if($waterArm[$arm]){$flag=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"rt-path-medium-water.flag"' } | Select-Object -First 1
                        if(-not $flag -or -not ($flag | ConvertFrom-Json).on){$bad=$true}
                        if($k.Count -lt 2 -or $null -eq $k[1].medium_water_frames -or -not ($k[1].medium_water_frames -gt $k[0].medium_water_frames) -or $k[1].medium_water_refused -ne 0){$bad=$true}}
                    # Block V (its step review's M2): the traced water's mirror drawn after the hold and to its end: native_rt_water's frames grown over its periodic rows
                    # after the last camera_hold_capture (two at least; the start row, without frames, left out: L3), as block L's glass (the second step
                    # review's L2: the water rows already grow at the bonfire, before the teleport), grown between the last two, the last row on with no why (the third
                    # step review's M1: the pass turns itself off on a failure); a WATER line in the log. Whether the water is on screen
                    # is the sheet's reading (M1).
                    if($block -eq 'V'){$lines=@(Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue);$capAt=-1;$water=[Collections.Generic.List[int64]]::new();$waterOn=$false
                        for($i=0;$i -lt $lines.Count;$i++){if($lines[$i] -match '"event":"camera_hold_capture"'){$capAt=$i}}
                        if($capAt -ge 0){for($i=$capAt+1;$i -lt $lines.Count;$i++){if($lines[$i] -match '"event":"native_rt_water"' -and $lines[$i] -match '"frames":'){$wj=$lines[$i] | ConvertFrom-Json;if($null -ne $wj.frames){$water.Add([int64]$wj.frames);$waterOn=($wj.on -eq $true) -and -not $wj.why}}}}
                        $waterGrown=if($water.Count -ge 2){$water[$water.Count-1]-$water[0]}else{0};$waterLast=if($water.Count -ge 2){$water[$water.Count-1]-$water[$water.Count-2]}else{0}
                        if($waterGrown -le 0 -or $waterLast -le 0 -or -not $waterOn){$bad=$true}
                        "WATER $arm $view native_rt_water frames $(if($water.Count){$water[$water.Count-1]}else{'none'}), $waterGrown over the $($water.Count) rows after the last capture, $waterLast between the last two, the last row on $waterOn$(if($waterGrown -le 0 -or $waterLast -le 0 -or -not $waterOn){' NO-WATER'})" | Add-Content $log}
                    if($referenceSun[$arm]){$flag=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"rt-path-medium-ref-sun.flag"' } | Select-Object -First 1
                        if(-not $flag -or -not ($flag | ConvertFrom-Json).on){$bad=$true}}
                    # world-pictures-game (blocks K, T, U, E, Q, O, M, V): its row on, and at least three world_picture_time rows (T7Hold's MIN_PICTURES, the readers' own:
                    # the final review's L2) with the file the reader takes: a witness arm's sums (Analyse-T7K --game), another arm's display picture
                    # (Make-I149T7FogSheet.py; pt and ptmed write no sums); after the last capture and proven held when the camera is held (M1), with the
                    # sums no GI mean restart between the pictures (L3: T7Hold.py's check, as the readers).
                    if($d.flags -match 'world-pictures-game'){$flag=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"world-pictures-game.flag"' } | Select-Object -First 1
                        $gargs=@('-I',"$PSScriptRoot/T7Hold.py",'check','--folder',$folder,'--kind',$(if($witness[$arm]){'sums'}else{'display'}))
                        if($d.flags -match 'camera-hold' -and $aims.ContainsKey($view)){$gargs+=@('--aim',$aims[$view])}
                        if($d.flags -notmatch 'camera-hold'){$gargs+='--unheld'}
                        $gj=(& python @gargs) | ConvertFrom-Json
                        if(-not $flag -or -not ($flag | ConvertFrom-Json).on -or -not $gj -or $gj.refusal){$bad=$true}
                        "GAMETIME $arm $view flag $([bool]($flag -and ($flag | ConvertFrom-Json).on)), $(@($gj.pictures).Count) pictures with their game time and $(if($witness[$arm]){'sums'}else{'display'})$(if($d.flags -match 'camera-hold'){' (after the hold)'})$(if($gj.refusal){": $($gj.refusal)"})$(if($witness[$arm]){", GI mean restarts $(@($gj.restarts) -join ',')"})" | Add-Content $log}
                    # camera-hold (blocks L, T, U, E, Q, O, M, V): T7Hold.py's check (the one copy of the hold's reading, the final review's L4): its refusals (the hold
                    # asked and never captured, a re-arm after the last capture: a teleport, a new camera object or the clock gone back (L1), a witness
                    # teleport after it, a build without the armed row or the pictures' hold state), and the proof at each picture after the last capture
                    # (M1: the held calls grown up to each, the last within T7Hold's HOLD_GAP world frames of it; at least three pictures, L2), each world
                    # picture (world-<serial>.rgba) counted. The last capture's view against the block's first arm's at the same view, in pixels
                    # (T7Hold.held_apart, the rows alone: the readers' bar, T7Hold.pair_apart, adds the pictures' registration and is at least as strict):
                    # above 0.25 px APART, the arms' means compare (a shift of 0 to 2 px left U's means unchanged, the final review's
                    # measure; its stored test: Analyse-T7K.py --shift), not their per-pixel spreads or maps; above 2 px at 100 m of depth DIFFER fails the arm.
                    if($d.flags -match 'camera-hold'){$key="$block/$r/$view";$apart='first'
                        $hargs=@('-I',"$PSScriptRoot/T7Hold.py",'check','--folder',$folder,'--kind','rgba')
                        # The aim (the second step review's M2): the point written for this view required in the camera_hold row and the capture aimed;
                        # no file written: any aim refused (a stale one).
                        if($aims.ContainsKey($view)){$hargs+=@('--aim',$aims[$view])}
                        # The first arm of the slot at this block, repeat and view whose hold passed is the others' reference (an arm rerun alone has none:
                        # Analyse-T7K.py and the sheet compare the views of the runs they pair). A later check failing that arm ends the slot (the throw below).
                        if($heldViews.ContainsKey($key)){$hargs+=@('--against',$heldViews[$key].folder)}
                        $hj=(& python @hargs) | ConvertFrom-Json
                        if(-not $hj -or $hj.refusal){$bad=$true}
                        if($hj -and $null -ne $hj.far){$far=[double]$hj.far;$near=[double]$hj.near;if($hj.differ){$bad=$true}   # T7Hold's bars (the step review's L6)
                            $apart="$([Math]::Round($far,2)) px far, $([Math]::Round($near,2)) px at 1 m$(if($null -ne $hj.own){", own cameras at the capture $([Math]::Round([double]$hj.own,2)) px at 1 m (not a bar)"}), against $($heldViews[$key].arm)$(if($hj.differ){' DIFFER'}elseif($hj.apart){' APART by the rows (means only)'})"}
                        elseif(-not $bad){$heldViews[$key]=@{arm=$arm;folder=$folder}}
                        $pics=@($hj.pictures)
                        "HOLD $arm $view $(if(-not $hj){'no reading (T7Hold.py failed)'}else{"$(if($hj.refusal){"REFUSED $($hj.refusal); "})the last capture $($hj.capture) at serial $($hj.capture_serial) armed by $($hj.armed) ($($hj.objects) later ones armed by a camera object), $($pics.Count) pictures after it$(if($pics.Count){" from $($pics[0]) (held calls $(@($hj.calls) -join ' '), gaps $(@($hj.gaps) -join ' '))"}), its view apart $apart$(if($hj.aim){", aimed at $((@($hj.aim) | ForEach-Object { ([double]$_).ToString([Globalization.CultureInfo]::InvariantCulture) }) -join ' ')"})"})" | Add-Content $log}
                    # Block L: path_glass ran on the held frames: its glass_frames grown between the first state row after the last capture and the
                    # last one (in the journal's order: the state rows carry a call count, not a world frame; two rows at least), else the glass view
                    # tells nothing and the arm fails (the merge's final review M2, its fixes' step review H2: m37glass's count flat after its capture).
                    if($block -eq 'L' -or ($block -in 'E','Q','O','M' -and $view -like '*glass*')){$lines=@(Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue);$capAt=-1;$glass=[Collections.Generic.List[int64]]::new()
                        for($i=0;$i -lt $lines.Count;$i++){if($lines[$i] -match '"event":"camera_hold_capture"'){$capAt=$i}}
                        if($capAt -ge 0){for($i=$capAt+1;$i -lt $lines.Count;$i++){if($lines[$i] -match '"event":"native_rt_path_state"'){$glass.Add([int64]($lines[$i] | ConvertFrom-Json).glass_frames)}}}
                        $glassLast=if($glass.Count){$glass[$glass.Count-1]}else{$null}
                        $grown=if($glass.Count -ge 2){$glass[$glass.Count-1]-$glass[0]}else{0}
                        if($grown -le 0){$bad=$true}
                        "GLASS $arm $view glass_frames $(if($null -ne $glassLast){$glassLast}else{'none'}), $grown over the $($glass.Count) state rows after the last capture$(if($grown -le 0){' TELLS-NOTHING'})" | Add-Content $log}
                    if($witness[$arm]){$flag=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"flag":"rt-path-medium-witness.flag"' } | Select-Object -First 1
                        if(-not $flag -or -not ($flag | ConvertFrom-Json).on){$bad=$true}
                        if(-not (Get-ChildItem -LiteralPath $folder -Filter 'world-*-gi-mean.rgba32f' -ErrorAction SilentlyContinue)){$bad=$true}   # the witness's reading
                        # No frame refused the medium (its sums would hold the whole light: the fixes' step review M1, PathStore now skips them): checked
                        # above for every medium arm. The sums: the last sums file itself holds at least one picture step's frames without a restart
                        # (L4; the fourth review's M2: the state rows go on after the last picture, so the file's own counts are read: its alpha's
                        # median over a sparse sample, 300 or more: 300 frames summed since the last restart, a picture step's under the 300th-frame cadence).
                        $sums=Get-ChildItem -LiteralPath $folder -Filter 'world-*-gi-mean.rgba32f' -ErrorAction SilentlyContinue |
                            Sort-Object { [int64]($_.Name -replace '^world-(\d+)-.*$','$1') } | Select-Object -Last 1
                        if($sums){$bytes=[IO.File]::ReadAllBytes($sums.FullName);$n=[int64]($bytes.Length/16)
                            if($n -lt 1 -or $bytes.Length % 16){$bad=$true}
                            else{$step=[Math]::Max(1,[int64]($n/4001));$alphas=for($i=0;$i -lt $n;$i+=$step){[BitConverter]::ToSingle($bytes,[int]($i*16+12))}
                                $median=($alphas | Sort-Object)[[int]($alphas.Count/2)]
                                if(-not ($median -ge 300)){$bad=$true}
                                "SUMS $arm $view $($sums.Name): frames median $median over $($alphas.Count) pixels" | Add-Content $log}}}
                    if($bad){throw "arm $arm at $view ends: the path or fog state rows, the medium's (or the witness's) flag row$(if($block -eq 'V'){" or block V's water rows (its WATER line)"}) are not as the arm asks (medium $($medium[$arm]); last state row: frames $(if($k.Count){$k[-1].frames}), medium_frames $(if($k.Count){$k[-1].medium_frames}), refused $(if($k.Count){$k[-1].medium_refused}), missed $(if($k.Count){$k[-1].missed}))"}
                    "PATH $arm $view on flags $($j.flags), $($k[1].frames) frames at its last state row (call $($k[1].call), a row each 600 calls: not the run's total), medium_frames $($k[1].medium_frames) refused $($k[1].medium_refused), fog path_frames $(if($f.Count){$f[-1].path_frames})" | Add-Content $log}}}}
}catch{if(-not $DryRun){"ERROR $_" | Add-Content $log};throw}
finally{if(-not $DryRun){"SLOT END T7 $(Get-Date -Format HH:mm:ss)" | Add-Content $log}}
