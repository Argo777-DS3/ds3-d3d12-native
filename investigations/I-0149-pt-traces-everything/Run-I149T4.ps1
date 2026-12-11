# I-0149 T4's slots (the dielectrics, DESIGN §5.1). The PT level with the integrator (rt-path.flag's conditions: the cover's fills traced
# and out of the raster), 1920x1080 borderless on the ASUS (D-0337), the zones' saves, held still, offline, restored by hash at every run
# (Run-R7aGi.ps1 through Run-ZoneWalk.ps1). Arms: `pt` the integrator as it now stands (one path, option b; T4a: the water's refraction t55
# traced), `ptnodiel` the same with rt-path-no-dielectric (DS3's t55: the way back, the « before »), `base` today's PT chain. Views: the
# High Wall's water (m30water, the m004003 water 31 m ahead; its teleport holds the player 60 s at the bonfire's picture, 440 m away: the
# water shows only after the hold's release, about 100 s into the world, so 210 s and gbuffer-pictures, whose cap of 16 pictures reaches
# serial 6300; block W's first slot, 120 s, ended at the release with the bonfire's room in every picture). Blocks:
#   W    the sheet: `base`, `ptnodiel`, `pt` at m30water, the 32-frame burst 600 frames after the hold's release (slot b: the 16 pictures of
#        gbuffer-pictures ended at serial 6000, before it, in all three arms).
#   W6   H6 (the noise under RR): the 32-frame burst 600 frames after the teleport's release (world-burst-after-release), `ptnodiel` and `pt`, interleaved, two repeats.
#   G    T4b's sheet: `base`, `ptnodiel`, `pt` at m51glass (the Ringed City's stained glass, its save by -ExtraSaves) and m37glass (m37's
#        glass), 150 s past a 30 s hold, three looks (not still: the teleport's facing is not chosen), world pictures.
#   GA   block G through Run-AlphaCast (G's first slot: Run-R7aGi's teleport at the load was undone by the save, the player back at
#        bonfire 9500, and its looks clicked a borderless window's title bar): the save continued, -Teleport once in the world (20 s
#        hold), then six turns round the player (-LookSweepAfter 6,-300,2: after-<i>-<s>.png); `base`, `ptnodiel`, `pt` at each view;
#        evidence/I-0066/artifacts/<label>.
#   C    T4c's sheet through Run-AlphaCast as GA: m40's crystal lizards (c3100_0000 to _0002, the MSB's), the teleport 6 m from the
#        pair toward the player start c0000_0023 (y 1 m above theirs: the hold's release drops the player), `base`, `ptnodiel`, `pt`;
#        chr-positions (slot b: no crystal row read in 240 s, crystal_copied 0: whether the lizards are there at all).
#   CG   T4c's cost (the whole PC only; step 3's review L5): block C's view and cast with rt-gpu-measure (the rt_path_crystal zone, its copies
#        and clears outside it: the frame's own GPU time beside), -Measure without the debug layer as WG, `ptnodielgpu` and `ptgpu`, two repeats.
#   CF   T4c's sheet at m45 (slot c: m40's lizards absent from the save, chr-positions without c3100): Sister Friede (c6020, the other model with
#        RecursiveCrystal, its `WPcry` materials), the chapel's c6020_0002 11.6 m from the player start c0000_0006 the teleport targets.
#   CR   T4c's sheet at the Road of Sacrifices' crystal lizard (slot c: CF's chr-positions had no c6020 at m45): m33_00's c3100_0000 (MSB
#        52.1 -260.5 -462.1, no player start within 75 m: the teleport 3 m beside it, 1 m up), the m33 save.
#   WF   T4a's sheet at Farron Keep's swamp (slot c: WA's six turns at m30water showed no water, the arrival's room underground): the m33
#        Farron save where it stands, no teleport, the six turns; WG there too.
#   WA   T4a's sheet through Run-AlphaCast as GA (slot c: W's burst, 600 frames after the release, still showed the arrival's bonfire room, the
#        water 31 m away out of view): m30water's teleport (20 s hold), then the six turns, `base`, `ptnodiel`, `pt`.
#   WS   T4a's sheet at visible water (slot c: no water in view at m30water, m33farron, m33lizard): the m33 save teleported to m33_00's
#        player starts over its water pieces (a Sonnet worker's MSB read); slot d: m33swamp is the save's own bonfire (no water in view),
#        m33lake's teleport undone at the release; m33ledge's and m33crab's 120 s runs closed inside the hold (their release unseen);
#        m33crab (a swamp crab's spot in Farron Keep) shows its water during the hold: the default view of WS, WH and WM until a WH
#        run's release row (logged after each run: the position at the release's instant only) shows whether the game keeps it there.
#        WH and WM keep the game open -BurstHold s after their turn (Run-AlphaCast's -HoldSeconds; without it the game closes about 10 s
#        after the teleport, inside its 20 s hold: slot d's WH, no burst): 20 s of hold + 600 + 32 frames at 21 a second (31 s) + a
#        margin; -Seconds 300 bounds the trace (slot d: the teleport about 4400 frames, 100 s, after the journal's first row), and a
#        -Seconds under 140 + -BurstHold is refused for WH and WM (the trace's bound would close the game inside the hold).
#   WH   H6, still (DESIGN §7): WS's views facing the water (-Turn 'view=units,...': one turn of that many units after the teleport, each
#        view's read from WS's sheet; a teleport keeps the save's facing; a view without its turn skipped), the 32-frame burst 600 frames after the teleport's release, `ptnodiel`, `pt` and `pthalf`
#        (rt-path-water-half, the positive control: the water layer's texels kept with probability ½ and weighted 2), two repeats.
#   WM   H6, moving: WH's facing, then a watcher (as I-0132's Run-GiMotion) turns the camera at a constant rate, -SweepUnits over
#        -SweepSeconds (-600 over 10 s, 2 units a frame at 30 frames a second, so that no frame gets none: Pilot-Game's sweep shares
#        whole units; about 14 degrees a second if the 1440 to 1500 units a turn read with `look` in i144-br4 hold for the sweep's single
#        units, not measured: WM's own shots tell),
#        started at the frame -LeadFrames (90) before the burst's first (the journal's world_burst_window row names it at the release;
#        the frames read from native_model_draw_submitted's serial, one row a world frame): 3 s at 30 frames a second, 4 s at 21, more
#        than Pilot-Game's start (a pwsh start, two Add-Type, the focus: about 1 s, not measured; the watcher logs the serial at the turn's
#        end, so the start is read back as that serial minus -SweepSeconds' frames), so the turn covers the burst from its first frame;
#        WM's facing is WH's -Turn set back by the turn's units at the burst's middle (lead + 16 frames at 30 a second, less 1 s of
#        start, in whole 20-unit `look` chunks), so that one -Turn serves both; unlock-30 caps every arm of WH and WM at 30 frames a second (WH's still bursts set --still at WM's cap). `ptnodiel`, `pt`, `pthalf`. Analyse-T4-H6.py
#        --moving reports each burst's motion (its first and last steps too) and frame rate, marks a burst not moving throughout INVALID,
#        and puts its frames side by side for the eye (the trail).
#   WG   the cost (the whole PC only): -Measure with the GPU zones (rt-gpu-measure: rt_path_water's own zone), `ptnodielgpu` and `ptgpu`,
#        two repeats.
# Labels i149-t4<block lower><tag>r<repeat>-<arm>-<view> (-Tag: a later slot's runs, never an existing run's name).
param([Parameter(Mandatory)][string]$Build,[string]$Blocks='W',[ValidatePattern('^[a-z0-9]*$')][string]$Tag='',[int]$Repeats=0,[string]$Views='',[int]$Seconds=0,
    [ValidatePattern('^([a-z0-9]+=-?[0-9]{1,4}(,[a-z0-9]+=-?[0-9]{1,4})*)?$')][string]$Turn='',[int]$SweepUnits=-600,[ValidateRange(5,60)][int]$SweepSeconds=10,[ValidateRange(60,300)][int]$LeadFrames=90,[ValidateRange(45,120)][int]$BurstHold=60)
$ErrorActionPreference='Stop'
$repo=Split-Path -Parent (Split-Path -Parent $PSScriptRoot)   # the checkout this runner lives in
$runner="$repo/investigations/I-0126-rt-gi/Run-R7aGi.ps1"
$art='C:/Users/User/Desktop/DS3_evidences/I-0149/artifacts'
$log="$art/runs-t4.log"
$plain='test-no-ai,world-pictures,rt-scene,rt-fail-magenta,rt-pt,rt-fill-traced,rt-cover-shadowed,borderless'
$pt='rt-path,rt-path-single,rt-path-ds3-specular'
$armFlags=@{base='';pt=$pt;ptnodiel="$pt,rt-path-no-dielectric";pthalf="$pt,rt-path-water-half";ptgpu="$pt,rt-gpu-measure";ptnodielgpu="$pt,rt-path-no-dielectric,rt-gpu-measure"}
# LIVE-RUN-NOTES « Screens and capture »: borderless.flag with the full-screen mode at the ASUS's own 1920x1080 (the picture at 1920x1080).
$borderlessLevels='ScreenMode=FULLSCREEN;Resolution-FullScreenWidth=1920;Resolution-FullScreenHeight=1080'
$blockDef=@{
    W=@{arms='base,ptnodiel,pt';views='m30water';repeats=1;seconds=240;extra='world-burst,world-burst-after-release';measure=$false}
    W6=@{arms='ptnodiel,pt';views='m30water';repeats=2;seconds=240;extra='world-burst,world-burst-after-release';measure=$false}
    WG=@{arms='ptnodielgpu,ptgpu';views='m33farron';repeats=2;seconds=240;extra='';measure=$true;cast=$true}   # slot c: as WA (Run-R7aGi's still view faced away from the water)
    G=@{arms='base,ptnodiel,pt';views='m51glass,m37glass';repeats=1;seconds=180;extra='';measure=$false;looks=$true}
    GA=@{arms='base,ptnodiel,pt';views='m51glass,m37glass';repeats=1;seconds=240;extra='';measure=$false;cast=$true}
    C=@{arms='base,ptnodiel,pt';views='m40crystal';repeats=1;seconds=240;extra='chr-positions';measure=$false;cast=$true}
    CG=@{arms='ptnodielgpu,ptgpu';views='m45friede';repeats=2;seconds=240;extra='';measure=$true;cast=$true}
    WA=@{arms='base,ptnodiel,pt';views='m30water';repeats=1;seconds=240;extra='';measure=$false;cast=$true}
    CF=@{arms='base,ptnodiel,pt';views='m45friede';repeats=1;seconds=240;extra='chr-positions';measure=$false;cast=$true}
    WF=@{arms='base,ptnodiel,pt';views='m33farron';repeats=1;seconds=240;extra='';measure=$false;cast=$true}
    CR=@{arms='base,ptnodiel,pt';views='m33lizard';repeats=1;seconds=240;extra='chr-positions';measure=$false;cast=$true}
    WS=@{arms='base,ptnodiel,pt';views='m33crab';repeats=1;seconds=240;extra='';measure=$false;cast=$true}
    WH=@{arms='ptnodiel,pt,pthalf';views='m33crab';repeats=2;seconds=300;extra='world-burst,world-burst-after-release,unlock-30';measure=$false;cast=$true;sweep=$false;facing=$true}
    WM=@{arms='ptnodiel,pt,pthalf';views='m33crab';repeats=1;seconds=300;extra='world-burst,world-burst-after-release,unlock-30';measure=$false;cast=$true;sweep=$false;facing=$true;watch=$true}}
# GA's views: the saves (Run-R7aGi's table and its m51 -ExtraSaves) and the teleports (the MSBs' player starts, T4b's MSB read).
$backups='C:\Users\User\.ds3-i0039-backups'
$castViews=@{m51glass=@{save="$backups\eta-r11c-ringed-20261110-094959\DS30000.sl2";hash='9CE91AB559A522F93581676FE550F9D1FDF325FFA386B8BA95BF14932A560C0C';tele='-393.0 -51.3 -253.7 20'}
    m37glass=@{save="$backups\shebang-zones-gamma-m37-anorlondo-20261026-123818\DS30000.sl2";hash='E96236897D815D1B1339FD49D3AA8D7308C185AA64AC9224A6F72A4638703411';tele='733.9 -120.6 -1078.7 20'}
    m30water=@{save="$backups\shebang-zones-theta-m30-20261014-095541\DS30000.sl2";hash='397FDB20DC014B708586ECD7C427BB90C15E9F37CA8B09964A4DF0471F667578';tele='-89.76 -48.58 425.36 20'}
    m33farron=@{save="$backups\shebang-zones-iota-m33-farron-20261018-165648\DS30000.sl2";hash='D64FF8EDE950C423E69A1BA2EA9DCB9AE9AD98D411F929EC5A52D2231BCB9EDA';tele=''}   # the save's own place, no teleport
    m33swamp=@{save="$backups\shebang-zones-iota-m33-20261018-165305\DS30000.sl2";hash='1908C700CD88E463531F4D7DC44E464B39A1ACB31DB7CB1850D3F436E57B79EC';tele='-69.0 -256.8 -489.9 20'}   # m33_00's c0000_0021, 4.8 m above m000012's water plane by the MSB read; slot d: the save's own bonfire, no water in view
    m33lake=@{save="$backups\shebang-zones-iota-m33-20261018-165305\DS30000.sl2";hash='1908C700CD88E463531F4D7DC44E464B39A1ACB31DB7CB1850D3F436E57B79EC';tele='-30.9 -278.3 -396.2 20'}   # m33_00's c0000_0001, 0.7 m above m000070's water plane (wadeable) by the MSB read; slot d: undone at the release
    m33ledge=@{save="$backups\shebang-zones-iota-m33-20261018-165305\DS30000.sl2";hash='1908C700CD88E463531F4D7DC44E464B39A1ACB31DB7CB1850D3F436E57B79EC';tele='154.8 -272.3 -305.2 20'}   # m33_00's c0000_0024, 6.7 m above m000078's water plane (slot d: its 120 s runs closed inside the hold, its release unseen; m33lake's teleport, in the water, was undone at the release; m33swamp is the save's own bonfire, no water in view)
    m33crab=@{save="$backups\shebang-zones-iota-m33-20261018-165305\DS30000.sl2";hash='1908C700CD88E463531F4D7DC44E464B39A1ACB31DB7CB1850D3F436E57B79EC';tele='54.3 -278.5 -450.9 20'}   # m33_00's crab c2140_0007 (MSB, y -279.5: it stands in the swamp's water), 1 m up, 11 m from CR's teleport that held (slot d: its water in view during the hold, its release unseen; m33ledge's teleport never released)
    m33lizard=@{save="$backups\shebang-zones-iota-m33-20261018-165305\DS30000.sl2";hash='1908C700CD88E463531F4D7DC44E464B39A1ACB31DB7CB1850D3F436E57B79EC';tele='55.0 -259.5 -462.1 20'}   # 3 m from m33_00's c3100_0000, 1 m up
    m45friede=@{save="$backups\shebang-zones-epsilon-m45-20261013-045053\DS30000.sl2";hash='8FA5E590599BC92D4CB9BD99E6949439531D1FE82396B53818252F98999A1D9C';tele='-155.9 36.7 -230.1 20'}
    m40crystal=@{save="$backups\shebang-zones-eta-m40-20261014-095203\DS30000.sl2";hash='1E905EF8842655C605E175F574BCA5D2B46D1011E8E473142E1577A09FE24EB4';tele='-13.4 -53.9 473.2 20'}}
$alphaCast="$repo/investigations/I-0066-independent-native-startup/Run-AlphaCast.ps1"
$turns=@{};foreach($t in @($Turn -split ',' | Where-Object { $_ })){$kv=$t -split '=';$turns[$kv[0]]=[int]$kv[1]   # each view's facing turn (WH, WM)
    if($turns[$kv[0]]%20){throw "-Turn $t`: a multiple of 20 (look keeps whole 20-unit chunks; WM's setback adds a multiple of 20)"}}
$formerScreen=$env:DS3_PILOT_SCREEN
try{
    # The step reviews' L3: every cast run this slot will make, with the main loop's skips (an unknown block, the -Tag rule, a view
    # without its view entry or its turn), none existing already and none twice (Run-AlphaCast refuses a name that exists, mid-slot).
    $planned=@{}
    foreach($block in @($Blocks -split ',')){$d=$blockDef[$block];if(-not $d -or -not $d.cast -or ($Tag -and $blockDef.ContainsKey("$block$Tag".ToUpper()))){continue}
        $n=if($Repeats -gt 0){$Repeats}else{$d.repeats};$v=if($Views){$Views}else{$d.views}
        $s=if($Seconds -gt 0){$Seconds}else{$d.seconds};if($d.facing -and $s -lt 140+$BurstHold){throw "$block`: -Seconds $s under 140 + -BurstHold ($(140+$BurstHold)): the trace would close the game inside the hold"}   # the seventh review's M2
        foreach($r in 1..$n){foreach($view in @($v -split ',')){if(-not $castViews[$view] -or ($d.facing -and -not $turns.ContainsKey($view))){continue}
            foreach($arm in @($d.arms -split ',')){$name="i149-t4$($block.ToLower())$($Tag)r$r-$arm-$view"
                if($planned.ContainsKey($name)){throw "run $name planned twice"};$planned[$name]=$true
                if(Test-Path -LiteralPath "$repo/evidence/I-0066/artifacts/$name"){throw "run $name exists: another -Tag"}}}}}
    foreach($block in @($Blocks -split ',')){
        if(-not $blockDef.ContainsKey($block)){"$block skipped: no such block" | Add-Content $log;continue}
        if($Tag -and $blockDef.ContainsKey("$block$Tag".ToUpper())){"$block skipped: -Tag $Tag makes block $("$block$Tag".ToUpper())'s names" | Add-Content $log;continue}   # the step review's L2
        $d=$blockDef[$block];$n=if($Repeats -gt 0){$Repeats}else{$d.repeats};$s=if($Seconds -gt 0){$Seconds}else{$d.seconds}
        $v=if($Views){$Views}else{$d.views}
        "BLOCK $block $(Get-Date -Format HH:mm:ss) repeats $n views $v" | Add-Content $log
        foreach($r in 1..$n){
            foreach($view in @($v -split ',')){
                foreach($arm in @($d.arms -split ',')){
                    $flags=$plain;if($d.extra){$flags="$flags,$($d.extra)"};if($armFlags[$arm]){$flags="$flags,$($armFlags[$arm])"}
                    "ARM $block r$r $view $arm $(Get-Date -Format HH:mm:ss) $flags" | Add-Content $log
                    if($d.cast){   # GA: Run-AlphaCast's -Borderless sets the screen mode and the flag itself (`borderless` out of the flags)
                        $cv=$castViews[$view];if(-not $cv){"$view skipped: no GA view" | Add-Content $log;continue}
                        if($d.facing -and -not $turns.ContainsKey($view)){"$view skipped: no -Turn for it (the facing read from WS's sheet)" | Add-Content $log;continue}
                        $env:DS3_PILOT_SCREEN=(& "$repo/scripts/Get-Screens.ps1" -Key '1920x1080@60').device
                        # The PT level runs only where RR denoises: dlss-dlaa as Run-R7aGi adds it (slot b's GA and C ran without it: the integrator's
                        # frames 0, left_no_rr 2441, every arm the raster's fallback).
                        $castFlags=@($flags -split ',' | Where-Object { $_ -and $_ -ne 'borderless' });if('rt-pt' -in $castFlags -and -not ($castFlags | Where-Object { $_ -like 'dlss-*' -or $_ -eq 'no-dlss' })){$castFlags+='dlss-dlaa'}
                        $cast=@{RunName="i149-t4$($block.ToLower())$($Tag)r$r-$arm-$view";BuildFolder=$Build;BootstrapMode='Native'
                            EffectFlags=($castFlags -join ',')
                            SaveCopy=$cv.save;SaveCopySha256=$cv.hash;Continue=$true;Casts=0;Seconds=$s;Borderless=$true;Teleport=$cv.tele}
                        if($d.sweep -ne $false){$cast.LookSweepAfter='6,-300,2'}   # WH, WM: no stepped sweep
                        $facing=if($d.facing){$turns[$view]}else{0}
                        if($d.watch){$facing+=[int]([math]::Round(-($SweepUnits/$SweepSeconds)*(($LeadFrames+16)/30.0-1.0)/20)*20)}   # WM: set back by the turn at the burst's middle (the fifth review's M2)
                        if($d.facing -and $facing -ne 0){$cast.LookSweepAfter="1,$facing,2"}   # one turn during the teleport's hold, before the release and the burst
                        if($d.facing){$cast.HoldSeconds=$BurstHold}   # the sixth review's H1: open through the release and the burst
                        $watcher=$null
                        if($d.watch){$trace="$repo/evidence/I-0066/artifacts/$($cast.RunName)/startup.jsonl";$inv="$repo/investigations/I-0066-independent-native-startup"
                            $watcher=Start-Job -ScriptBlock { param($trace,$inv,$lead,$units,$seconds,$limit,$screen)
                                $env:DS3_PILOT_SCREEN=$screen;$deadline=(Get-Date).AddSeconds($limit);$from=$null
                                # the row (written at the release) names the burst's first serial; the turn starts once the frames reach
                                # `from - lead` (native_model_draw_submitted's serial, one row a frame; the third review's M1), the lead above Pilot-Game's start
                                while((Get-Date) -lt $deadline -and $null -eq $from){if(Test-Path -LiteralPath $trace){$row=Select-String -LiteralPath $trace -Pattern '"world_burst_window"' -SimpleMatch | Select-Object -First 1
                                    if($row){$from=[long](($row.Line | ConvertFrom-Json).from)}};if($null -eq $from){Start-Sleep -Milliseconds 250}}
                                if($null -eq $from){return 'watcher: no burst window row'}
                                $seen=Get-Date;$now=0L
                                while((Get-Date) -lt $deadline -and $now -lt $from-$lead){$m=Get-Content -LiteralPath $trace -Tail 400 | Select-String -Pattern '"native_model_draw_submitted","serial":([0-9]+)' | Select-Object -Last 1
                                    if($m){$now=[long]$m.Matches[0].Groups[1].Value};if($now -lt $from-$lead){Start-Sleep -Milliseconds 50}}
                                if($now -lt $from-$lead){return "watcher: the frames did not reach $($from-$lead) (last $now)"}
                                "watcher: row at $($seen.ToString('HH:mm:ss.fff')) (burst from $from), turn from serial $now at $((Get-Date).ToString('HH:mm:ss.fff'))"
                                pwsh -NoProfile -File "$inv/Pilot-Game.ps1" -Action sweep -X $units -SweepSeconds $seconds 2>&1 | Select-Object -Last 2
                                $m=Get-Content -LiteralPath $trace -Tail 400 | Select-String -Pattern '"native_model_draw_submitted","serial":([0-9]+)' | Select-Object -Last 1
                                "watcher: turn ended $((Get-Date).ToString('HH:mm:ss.fff')) at serial $(if($m){$m.Matches[0].Groups[1].Value}else{'unread'}) (its start: that less $seconds s of frames)" } -ArgumentList $trace,$inv,$LeadFrames,$SweepUnits,$SweepSeconds,($s+120),$env:DS3_PILOT_SCREEN}
                        if($d.measure){$cast.Measure=$true;$cast.NoDebugLayer=$true}   # CG (the fixes' review M1): the cost as WG's, without the debug layer
                        try{& $alphaCast @cast *>&1 | Select-Object -Last 3 | ForEach-Object { "$_" | Add-Content $log }}
                        finally{if($watcher){Wait-Job $watcher -Timeout 120 | Out-Null;Receive-Job $watcher | ForEach-Object { "$_" | Add-Content $log }
                            if($watcher.State -eq 'Running'){"watcher: still running at the run's end, stopped" | Add-Content $log};Remove-Job $watcher -Force}}
                        $rel="$repo/evidence/I-0066/artifacts/$($cast.RunName)/startup.jsonl"   # where the game left the player (the sixth review's M1)
                        try{$row=if(Test-Path -LiteralPath $rel){Select-String -LiteralPath $rel -Pattern '"witness_teleport_released"' -SimpleMatch | Select-Object -First 1}
                            "release: $(if(-not $cv.tele){'no teleport'}elseif($row){$row.Line.Trim()}else{'no row'}); target $($cv.tele)" | Add-Content $log}
                        catch{"release: unread ($_)" | Add-Content $log}   # the seventh review's L2, L3: no cause named, never ends the slot
                        "$(Get-Date -Format HH:mm:ss) $($cast.RunName) done" | Add-Content $log;continue}
                    $common=@{Prefix="i149-t4$($block.ToLower())$($Tag)r$r-$arm";BuildFolder=$Build;Zones=@($view);Sizes='1280x720';Modes='gi';Still=$true;Stay=20;Seconds=$s;Flags=$flags;Log=$log;GraphicsLevels=$borderlessLevels}
                    if($d.measure){$common.Measure=$true}
                    if($d.looks){$common.Still=$false;$common.Remove('Stay')}   # T4b: three looks instead of a still camera
                    if($view -eq 'm51glass'){$common.ExtraSaves=@('m51=eta-r11c-ringed-20261110-094959=9CE91AB559A522F93581676FE550F9D1FDF325FFA386B8BA95BF14932A560C0C')}   # the Ringed City's save (Mausoleum Lookout)
                    & $runner @common}}}}
}catch{"ERROR $_" | Add-Content $log}
finally{if($null -eq $formerScreen){Remove-Item Env:DS3_PILOT_SCREEN -ErrorAction SilentlyContinue}else{$env:DS3_PILOT_SCREEN=$formerScreen}
    "SLOT END T4 $(Get-Date -Format HH:mm:ss)" | Add-Content $log}
