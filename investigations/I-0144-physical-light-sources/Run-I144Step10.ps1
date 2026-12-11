# I-0144 step 10 (2026-11-27): one process a slot, the ASUS in a 1920x1080 window with its caption in both modes (borderless.flag does nothing under ScreenMode=WINDOW; the stills' client area starts at (8, 31)),
# offline, no measure but the `measure` part, each run restored by hash. The same chain as Run-I144Shares.ps1 (its stop rule, D-0116; -Only to resume).
# Since D-0318 (2026-11-28) rt-local-all, rt-flame-source, rt-sun-foliage-pass and rt-sun-foliage-strong are the default and no longer
# flags: Run-StartupTrace.ps1 refuses them, so the parts naming them stop at the first run naming one, before its launch; their record is in the RESULT, a rerun
# compares the default with the ways back: the d0318 and d0318measure parts make no-rt-local-all, no-rt-flame-source and no-rt-sun-foliage as an A/B, the split and
# splitmeasure parts no-rt-local-split; held's torch nat-cast run and allcastsplit carry no-rt-local-all as rt-local-cast's base (not an
# A/B); no part makes rt-sun-foliage-half (the runner's foliage check takes it as asked).
# 2026-11-29 (the Lothric pilot's first step): the parts allcast, allcastmeasure, facing, diag, near, emit, emitmeasure, flamesrc, flamestop, cutfills, grassfoliage and grassstrong were removed (their flags retired or
# default since D-0318); their records stay in the RESULT and in Git history.
#   lantern: Thomas's test of 2026-11-26 (« cut it and compare »): the player's own light (FXR 300, ChrLanternSlot) with and
#     without no-chr-lantern.flag (D-0311: natively the light is removed by default, so the native « with » runs carry chr-lantern.flag), the character standing where the save left it (-Continue, the AI frozen, a shot every 10 s):
#     the Irithyll Dungeon bonfire (dark), the Archdragon Peak bonfire (the sun) in both modes, Firelink's bonfire natively.
#   front: lantern's pairs again at the dungeon and the peak with the camera turned half a turn first (-LookSweep 1,2000,3: the
#     light sits in front of the character, 4.1 m from the default camera where the player is nearer: its back shows nothing).
#   ambient (tranche 2 step 1, the ambient's witness): the same three places natively with rt-baked-ambient.flag (pass 0 reads the
#     G-buffer's baked GB4, the traced diffuse ambient not composed); their default twins are lantern's -nat runs.
#   fills (tranche 2 step 2): the same three places natively with rt-fill-witness.flag (every light set's lights 1 to 3 kept,
#     unshadowed, as the original draws them), alone and with rt-baked-ambient.flag: the frame with what D-0262 removed.
#   holds: 34010010's hold p95 (the balustrade): the original with the lightmaps' baked ambient switched off live (bit 8388608,
#     alone and with the four shares: 8388707), step 7's « Next » (3); D-0308's default natively under DLSS Quality and Ray
#     Reconstruction, the same with a forced HDR10 chain, and at the PT level (where the term must change nothing): each
#     against the term not consumed (131072), twice; and the baked-ambient witness live at the hold (16777216, and 16908288 with
#     the occlusion term not consumed).
#   sizes: D-0308's default at two other render sizes (1280x720 with the TAA, then DLSS Quality; 1600x900 with DLSS Quality), a
#     stay at Firelink's bonfire: no fault, the term's frames counted.
#   measure: three measuring runs at Firelink's bonfire with rt-gpu-measure (the GPU zones, rt_ao among them): the default, no-rt-ao,
#     DLSS Quality; the PC entirely free.
#   sky (tranche 2 step 3): the Peak and Firelink natively with rt-sky-diffuse-x2, -x4, -x8 (the sky's radiance on the diffuse paths), the dungeon
#     with -x8 alone (a closed place: no change expected); and Firelink's original in play (the back view the t2a series lacks).
#   skywitness (tranche 2 step 4, a diagnostic): the sky's witness on the GI's diffuse rays and the probes: Firelink, the Peak and the dungeon (a closed place: a control)
#     natively with rt-sky-witness.flag, the back view, the usual 40 s hold: the GI's hits bring no ambient; the misses' classes by channel (R the sky composed, G no
#     forward candidate, B a candidate without a usable opaque layer); the numbers in the journal's native_rt_sky_witness_probes rows and, once, the census row (native_rt_sky_census).
#   armour (the chest plate of request 2's relay, an R pilot's hypothesis): a copy of his armoured Alpha where its save left it, the camera turned half a turn,
#     with and without no-chr-lantern.flag, in both modes (the native « with » run carries chr-lantern.flag: D-0311's default removes the light).
#   held (Thomas's request, held light sources): Eta at the Irithyll Dungeon bonfire (dark) with a source in hand, natively (default, with rt-local-cast (since D-0318 with no-rt-local-all), at
#     the PT level) and in the original: the Torch, the Pyromancy Flame (left hand), the Moonlight Greatsword, the Dagger with Charcoal Pine
#     Resin's fire (SpEffect 2100; right hand). The module's test tools (I-0089 USAGE, Run-I140Spells' way): test-tools.flag, test-give.txt (F7)
#     and test-effect.txt (F1) are written beside the module in -Build before the run and removed after (try/finally), never passed as an effect
#     flag (Run-StartupTrace does not know test-tools). Run-AlphaCast: -GiveItems (F7, E for each item window, 10 s, given.png), then -Casts 1 with
#     -CastPlan 1:k112 (one F1 press a word of test-effect.txt, in order) and 1:u83 (the cast is a tap of S, the character turned toward the
#     camera: no attack, no spell), then the usual 40 s hold with a shot every 10 s (hold-1..4.png show the item in hand). The AI frozen.
#   sky2 (tranche 2 after the skinned domes' repair, 2026-11-27): the sky in the open air at three places, the Peak, the High Wall (the theta-m30 zone save: the bonfire under the
#     eclipse, i147-ab-highwall-a-4/hold-1.png) and the Undead Settlement's first bonfire (eta-r11c-us1, i132-r11c3-us1-travel/stay.png: the eclipse over the roofs; the Road of
#     Sacrifices' own saves load under the canopy and the rock, i139-t1-z16-road-of-sacrifices-nat/stay.png and kept.png, no sky in view), the back view, the usual 40 s hold:
#     natively (default), rt-baked-ambient, rt-sky-diffuse-x2, -x4 and rt-sky-witness; the original beside them (Reference).
#   ariandel (the contract's witness, Father Ariandel's limbs: dark natively, pale with an orange rim in the original; I-0140 e71, I-0139 t3f): Eta's save copy, the travel to Sister Friede (the Painted
#     World's chapel, tab 923 row 412), the flags of the tour (SetFlag 14500801 0;74500300 1;14505521 0), the teleport facing his chair (-239.9 27.4 -230.1, held 6 s), a wait, then the same 30 s hold
#     in each run (no cutscene plays: the intro 45000000 did not start in the tour's runs): natively, with rt-baked-ambient, and the original (three runs; the place is indoors, the sky witness was read tonight).
#     The boss is revived by the module's test tool, as in the tour's and e71's runs (test-tools.flag and test-revive.txt holding 14500800, Sister Friede's defeat flag of Run-I139Boss's row b22, beside the module, removed after; the journal's test_revive row with "cleared":1 is the stop rule):
#     tonight's first runs (i144-t2l-ariandel-*, 2026-11-27 20:04 to 20:22) lacked it and show the room after the fight (a bonfire and a blood pool, no chair).
#   skyzones (the sky instances of the zones no live census has listed): one native run a zone with test-freeze-ai,rt-sky-witness, the back view, the usual 40 s hold (the sky witness's stop rules): the Dreg Heap and the Road of Sacrifices
#     (outdoors, wholly or partly), then Lothric Castle, the Cathedral of the Deep, the Ringed City, Farron Keep, Smouldering Lake, the Consumed King's Garden and the Untended Graves (indoors or unlooked at: the census row lists the
#     scene's forward instances anyway). The saves are the $saves keys of the same names (zone, map and still in their comments). No save: m46, m47, m53, m54 (the tour has no zone there).
#   veil (the Peak's far castle flat under the traced diffuse ambient: which term lifts its recesses): the Peak natively, the back view, the usual hold: no-rt-cache (the GI's hits get no cache ambient;
#     the row native_rt_gi with "cache":false), rt-gi-mean with world-pictures (the flag only accumulates the GI's estimate into a side target; it changes nothing on screen, writes no journal row, and the
#     accumulation reaches disk as <picture>-gi-mean.rgba32f, sums in rgb and frames in a, only when the world pictures are written: SceneRenderer::RtGiMeanFrame, scene_pass_frame.cpp 1136), and no-rt-cache with rt-sky-diffuse-x2; then (step 8: the raw estimate is crisp, the denoised frame flat) the default and the baked witness under dlss-quality, where Ray Reconstruction denoises in NRD's place.
#   veilgb (tranche 3, the Peak's veil, RESULT « Next » 2): the Peak natively, the back view, the usual hold, with world-pictures and gbuffer-pictures: GB0 to GB4 as the
#     lighting read them beside each world picture (scene_pass_frame.cpp, the I-0113 witness), so the far castle's band is read in GB2 (the albedo) and GB4 (the lightmap).
#   families (tranche 3 step 1, STUDY §2.4, D-0307): each placed light's family in the collect (native_light_families, native_bank_light by the record id's table,
#     native_light_family_change): Firelink, the Cathedral of the Deep, Irithyll Dungeon, Lothric Castle, Irithyll and the High Wall natively by default, then without each
#     family its banks hold (rt-no-light-<family>: free everywhere, source, fill, window where the table names them). The back view, the usual hold.
#   familiesmore: the cuts the first families series (i144-t3i) left out (the second step review's H1 and M2), under the same prefix.
#   familieslothric: Lothric Castle again under the place rule (its bonfire room's lights now placed at run time).
#   familiesdefault: the default as it ships (no family cut without a flag) at Irithyll and Lothric Castle: the cut row empty.
#   familieswindows: the Grand Archives (m34_01) and the Ringed City (m51_00), the places of most of the lights named windows, by default and
#     without each family their banks hold.
#   veilview (tranche 3, the veil: whether the rays' scene holds the far castle's relief): the Peak natively, the back view, the usual hold, rt-view (the control view's
#     traced picture, classes and differences against the G-buffer, every 300th world frame) with world-pictures (GB0 to GB4 beside them: gbuffer-pictures).
#   sunshaft (obsolete since tranche 3: D-0316 made the sun at the shafts and every caster the default, so its runs without the flags already move the sun; kept for its records)
#   (the traced sun at the light shafts' direction: the flag rt-sun-shaft; with it the sun's baked mask GB1.z, made for the authored direction, is taken off by I-0141 tranche 32's
#     rt-sun-all-casters, which also puts every caster in the rays): the Peak and the High Wall natively, the back view with rt-sun-all-casters alone (the mask's removal at the authored
#     direction), rt-sun-shaft alone and both; the front view (-LookSweep 1,2000,3) by default and with both; the High Wall's original from the front (the Peak's is t2a's; the default back views are sky2's).
#   d0316 (tranche 3, D-0316's default: the sun's mask off with every caster traced, the sun at the shafts' direction, both now the native's default; rt-sun-masked
#     with no-rt-sun-shaft gives back tranche 2's default): the default's back view at the Peak, the High Wall, the Undead Settlement, Firelink and Irithyll of the Boreal
#     Valley, its front view at the Peak and the High Wall, tranche 2's default at the Peak and the High Wall (the same build), the original at Irithyll (the others' are earlier series').
#   d0316measure (the default's GPU cost against tranche 2's: rt-gpu-measure's native_rt_gpu rows): the Peak, both, measuring runs (the PC entirely free).
#   allcastsplit (the 4b sheets' light pools that go out, split): rt-local-cast alone (since D-0318 with no-rt-local-all; the unshadowed lights' rays, the original's casters) at the
#     Cathedral, Firelink and the Grand Archives, beside the default of the same build (build-t4b).
#   grass (« Next » 7: the High Wall's black grass, the Peak's dark cairns, objects without a lightmap): the default's back view at both with
#     world-pictures, gbuffer-pictures and rt-gi-mean (the G-buffer and the traced diffuse ambient's accumulation beside the stills).
# D-0343 split: the parts' plans are in I144Step10-Parts.ps1 and the runs with their checks in I144Step10-Runs.ps1, dot-sourced here (the same scope, unchanged).
param([Parameter(Mandatory)][string]$Build,[Parameter(Mandatory)][string]$Log,[ValidateSet('lantern','front','ambient','fills','holds','sizes','measure','sky','skywitness','armour','held','sky2','skyzones','veil','veilgb','families','familiesmore','familieswindows','familieslothric','familiesdefault','veilview','ariandel','sunshaft','d0316','d0316measure','allcastsplit','grass','grassargo','grasssun','flame','grassprobe','cutfree','grassfixed','grasscaster','d0318','d0318measure','split','splitmeasure','lothric1','lothric2','pools','embers','d0319','walk','walkorig')][string]$Part='lantern',
    [string]$Prefix='i144-t2a',[string[]]$Only=@(),[switch]$DryRun,   # -DryRun: the plan printed, nothing launched
    [string]$Cast='',   # the runner every run goes through, Run-AlphaCast.ps1 (its sibling by default)
    [string]$Screen='1920x1080@60')   # the ASUS, by its key (scripts/Get-Screens.ps1, as Invoke-StartCheck: the device names move)
$ErrorActionPreference='Stop'
$runner=if($Cast){ $Cast }else{ Join-Path $PSScriptRoot '../I-0066-independent-native-startup/Run-AlphaCast.ps1' }
if((Split-Path -Leaf $runner) -ne 'Run-AlphaCast.ps1' -or -not (Test-Path -LiteralPath $runner)){ throw "-Cast: not Run-AlphaCast.ps1: $runner" }
$backups='C:\Users\User\.ds3-i0039-backups'
$saves=@{
    firelink=@{path="$backups\shebang-zones-eta-m40-20261014-095203\DS30000.sl2";hash='1E905EF8842655C605E175F574BCA5D2B46D1011E8E473142E1577A09FE24EB4'}
    peak=@{path="$backups\shebang-zones-eta-m32-archdragon-20261027-172201\DS30000.sl2";hash='B202E7934D05649FD22CDE718B878384D0D4F755A7E2709510EF90447FC6519D'}
    dungeon=@{path="$backups\eta-r11c-irithylldungeon-20261110-091008\DS30000.sl2";hash='1D96229691AA325306763EE1A854D6012EDC7B5A27C29F0FCD0C2B062F8FD2CF'}
    armour=@{path="$backups\thomas-alpha-cape-20261111-124806\DS30000.sl2";hash='2713CD6BFEBC1D66B8A05D1BE99143923D831ABF88C4BF36074FA237963E2C6F'}   # a copy of Thomas's Alpha (I-0140 tranche 14's)
    highwall=@{path="$backups\shebang-zones-theta-m30-20261014-095541\DS30000.sl2";hash='397FDB20DC014B708586ECD7C427BB90C15E9F37CA8B09964A4DF0471F667578'}   # the High Wall's bonfire (m30), open air: i147-ab-highwall-a-4's save
    settlement=@{path="$backups\eta-r11c-us1-20261110-102254\DS30000.sl2";hash='C4AC28087475AE9B1FADE827012599504717E922354280C5BA48433AEB33795D'}   # the Undead Settlement's first bonfire (m31), open air: i132-r11c3-us1-travel's kept save
    # the skyzones part's saves (each hash read from the folder's record.json and recomputed equal; evidence/I-0144/artifacts/tranche-2/sky-domes/open-air-saves.tsv, REFERENCE.tsv)
    dregheap=@{path="$backups\shebang-zones-delta-m50-20261013-044839\DS30000.sl2";hash='CA2DC958DA179DAA5B9A7BFF45C63736B7D1E0CBB6D95035C900B03EA5FFC7DF'}   # The Dreg Heap (m50_00), outdoors: i66-native-1587-m50-tess-final/screen.jpg
    road=@{path="$backups\eta-i139-z16-road-of-sacrifices-20261112-204340\DS30000.sl2";hash='0FE2C1D29E1A459BE101A4883F795AEFB03DEA713DCAE4C3797A85B375411C0D'}   # Road of Sacrifices (m33_00) bonfire, partly outdoors (the table): i140-e19-ros-nat/ingame.png
    lothric=@{path="$backups\eta-i139-z46-lothric-castle-20261113-001820\DS30000.sl2";hash='B10EB2936BBA133C799B8903CCF2F121B6DF83E3707412DCEDED8EA8052C1634'}   # Lothric Castle (m30_01), indoors: i139-t1-z46-lothric-castle-nat/ingame.png
    cathedral=@{path="$backups\eta-i139-z24-cathedral-of-the-deep-20261112-213805\DS30000.sl2";hash='7E878DE29D0280167BE42A965EF3B652146F25FE679589E08139139C4195B992'}   # Cathedral of the Deep (m35_00): no still opened (the table); the tour run is i139-t1-z24-cathedral-of-the-deep-nat
    archives=@{path="$backups\eta-r11c-archives-20261110-092606\DS30000.sl2";hash='B72CEE5996714CC4074B5F9C982E738A74273B48FF0E15A3ABD9DDDFB55749BE'}   # the Grand Archives (m34_01) bonfire, indoors (hash from its record.json): the windows' place with the Ringed City
    ringed=@{path="$backups\eta-r11c-ringed-20261110-094959\DS30000.sl2";hash='9CE91AB559A522F93581676FE550F9D1FDF325FFA386B8BA95BF14932A560C0C'}   # The Ringed City (m51_00), Mausoleum Lookout, indoors (the Streets save is the same hall): i132-r11c1-ringed-taa-1600x900/start.png
    farron=@{path="$backups\eta-r11c-farron-20261110-083808\DS30000.sl2";hash='9AF97EA63860E873903168F4C8F462E86B8F14018545F83D2317E46FB4A46FF2'}   # Farron Keep (m33_00, the tour's Z20), a brick vault at its bonfire: i132-r11c1-farron-taa-1600x900/start.png
    smouldering=@{path="$backups\eta-r11c-smouldering-20261110-085415\DS30000.sl2";hash='6DE3B1EB2F7EEF1F0A9B7672B9D8355286B0D7E39956E7FEB662401458998CDC'}   # Smouldering Lake (m38_00, the tour's Z80), a cave under roots: i132-r11c1-smouldering-taa-1600x900/start.png
    garden=@{path="$backups\eta-r11c-garden-20261110-093401\DS30000.sl2";hash='4A221DBF429A3551340919CFC092613077996118A01C04BE9BF70244D400CA4D'}   # Consumed King's Garden (area code not read), indoors, a stone hall: i132-r11c1-garden-taa-1600x900/start.png
    untended=@{path="$backups\eta-i139-z04-untended-graves-20261112-202747\DS30000.sl2";hash='FE86C57D5762CEB9B657A9A8B5FCFCAB477919E1CB75051660E6C1343E6509D8'}   # Untended Graves (m40_00, the tour's Z04): no still opened; the tour run i139-t1-z04-untended-graves-nat
    irithyll=@{path="$backups\eta-i139-z34-irithyll-of-the-boreal-v-20261112-223239\DS30000.sl2";hash='2004DA0BA28F46233545FB4E596CBFD8C3C4E807EEB6C45D84DE7BCB06C55152'} }   # Irithyll of the Boreal Valley (m37_00, the tour's Z34): the moon's disc of step 8's sun-disc.md (i138-t7-default-z34-...-nat/arrive.png); hash read from record.json and recomputed equal
$say={param($t) "$t" | Add-Content $Log}
$code=99
$formerScreen=$env:DS3_PILOT_SCREEN
try{
    if(-not $DryRun){ $env:DS3_PILOT_SCREEN=(& (Join-Path $PSScriptRoot '../../scripts/Get-Screens.ps1') -Key $Screen).device   # refuses a screen not attached
        & $say "SCREEN $Screen $($env:DS3_PILOT_SCREEN)" }
    $window={param($w,$h) "ScreenMode=WINDOW;Resolution-WindowScreenWidth=$w;Resolution-WindowScreenHeight=$h"}
    $plan=@()
    . (Join-Path $PSScriptRoot 'I144Step10-Parts.ps1')   # D-0343 split: the parts' plans
    . (Join-Path $PSScriptRoot 'I144Step10-Runs.ps1')   # D-0343 split: the runs and each run's checks
    $code=0
}catch{ & $say "THROW $_" }
finally{ if($null -eq $formerScreen){ Remove-Item Env:DS3_PILOT_SCREEN -ErrorAction SilentlyContinue }else{ $env:DS3_PILOT_SCREEN=$formerScreen }
    & $say "END $(Get-Date -Format HH:mm:ss) EXIT $code"; Write-Output "EXIT $code" }
