# I-0149 T5's slots (the effects in the rays, DESIGN §6.1). 1920x1080 borderless on the ASUS (D-0337), the zones' saves, offline,
# restored by hash at every run (Run-R7aGi.ps1 through Run-ZoneWalk.ps1; block EW through Run-AlphaCast.ps1). Arms, each with and without
# the effect cards (nothing else changes; on by default since D-0341: the arms without them take no-rt-effects.flag, the others no
# flag of the cards, the default itself; T5b's final review M3): `rt` and `rteff` the RT level (no rt-pt: today's default chain), `pt` and
# `pteff` the PT level with the integrator (T4's `pt`: rt-path, one path, option b). Blocks:
#   E    the sheet: the High Wall's bonfire (m30, the save's own: its flames and sparks over the wet stones around it, GB1's gloss near
#        0.9, I-0119 R3c; T2's « bonfire in the puddle »), a still camera, world pictures; `rt`, `rteff`, `pt`, `pteff`.
#   EW   the water's mirror: m33crab (T4's WS view, Farron Keep's swamp in view during the teleport's hold) through Run-AlphaCast, no
#        cast, six turns round the player; the four arms.
#   EV, EWV  the witness (rt-effects-witness.flag): E's and EW's views with the specular rays drawing the cards' light alone (black where
#        no card): where the cards reach the rays, at both levels (`rtwit`, `ptwit`).
#   EGB  the flag off against `main` (the step review's M3: the rays' programmes now hold the cards' walk, the effect root two more
#        parameters): EG's view, `rtgpu` and `ptgpu` with -BaseBuild (main's module), in the same slot as EG.
#   EC   T5b's spell in the water (DESIGN §6.1 « T5b »): Iota in Farron Keep's swamp (m33pyro: EW's teleport, a copy of Iota's m33
#        save with Attunement, Intelligence and Faith 30, New-StatsCopy.py, the source only read), the Pyromancy Flame given (F7) and
#        put in the right hand (F1), then Fireball, Fire Orb and Firestorm attuned (F11) and cast in turn, shot at 0.4 to 3 s; the four
#        arms. The module's test files (test-tools.flag, test-attune.txt, test-give.txt, test-effect.txt) written beside it for each
#        run and removed after; a run refused when one is there already.
#   ECV  EC's casts with the witness (`rtwit`, `ptwit`).
#   EG   the cost (the whole PC only): E's view with the GPU zones (rt-gpu-measure; the card draws inside the effect stage's zone, the
#        cards' walk inside the reflections' and the paths'), -Measure, `rtgpu`, `rtgpueff`, `ptgpu`, `ptgpueff`, two repeats.
# Labels i149-t5<block lower><tag>r<repeat>-<arm>-<view> (-Tag: a later slot's runs, never an existing run's name). -Arms: some of the
# block's arms alone (a slot that runs again only the arms a fix concerned), in the block's order.
param([Parameter(Mandatory)][string]$Build,[string]$BaseBuild='',[string]$Blocks='E',[ValidatePattern('^[a-z0-9]*$')][string]$Tag='',[int]$Repeats=0,[string]$Views='',[int]$Seconds=0,[ValidatePattern('^[a-z,]*$')][string]$Arms='',[switch]$DryRun)
$ErrorActionPreference='Stop'
$repo=Split-Path -Parent (Split-Path -Parent $PSScriptRoot)   # the checkout this runner lives in
$runner="$repo/investigations/I-0126-rt-gi/Run-R7aGi.ps1"
$alphaCast="$repo/investigations/I-0066-independent-native-startup/Run-AlphaCast.ps1"
$art='C:/Users/User/Desktop/DS3_evidences/I-0149/artifacts'
$log="$art/runs-t5.log"
$rtPlain='test-no-ai,world-pictures,rt-scene,rt-fail-magenta,borderless'
$ptPlain='test-no-ai,world-pictures,rt-scene,rt-fail-magenta,rt-pt,rt-fill-traced,rt-cover-shadowed,borderless'
$pt='rt-path,rt-path-single,rt-path-ds3-specular'
$armFlags=@{rt="$rtPlain,no-rt-effects";rteff="$rtPlain";pt="$ptPlain,$pt,no-rt-effects";pteff="$ptPlain,$pt"
    rtwit="$rtPlain,rt-effects-witness";ptwit="$ptPlain,$pt,rt-effects-witness"
    rtgpu="$rtPlain,rt-gpu-measure,no-rt-effects";rtgpueff="$rtPlain,rt-gpu-measure";ptgpu="$ptPlain,$pt,rt-gpu-measure,no-rt-effects";ptgpueff="$ptPlain,$pt,rt-gpu-measure"}
# LIVE-RUN-NOTES « Screens and capture »: borderless.flag with the full-screen mode at the ASUS's own 1920x1080 (the picture at 1920x1080).
$borderlessLevels='ScreenMode=FULLSCREEN;Resolution-FullScreenWidth=1920;Resolution-FullScreenHeight=1080'
$blockDef=@{
    E=@{arms='rt,rteff,pt,pteff';views='m30';repeats=1;seconds=180;measure=$false}
    EW=@{arms='rt,rteff,pt,pteff';views='m33crab';repeats=1;seconds=240;measure=$false;cast=$true}
    EV=@{arms='rtwit,ptwit';views='m30';repeats=1;seconds=120;measure=$false}
    EWV=@{arms='rtwit,ptwit';views='m33crab';repeats=1;seconds=240;measure=$false;cast=$true}
    EC=@{arms='rt,rteff,pt,pteff';views='m33pyro';repeats=1;seconds=360;measure=$false;cast=$true}
    ECV=@{arms='rtwit,ptwit';views='m33pyro';repeats=1;seconds=360;measure=$false;cast=$true}
    EG=@{arms='rtgpu,rtgpueff,ptgpu,ptgpueff';views='m30';repeats=2;seconds=180;measure=$true}
    EGB=@{arms='rtgpu,ptgpu';views='m30';repeats=2;seconds=180;measure=$true;base=$true}}
$backups='C:\Users\User\.ds3-i0039-backups'
$castViews=@{m33crab=@{save="$backups\shebang-zones-iota-m33-20261018-165305\DS30000.sl2";hash='1908C700CD88E463531F4D7DC44E464B39A1ACB31DB7CB1850D3F436E57B79EC';tele='54.3 -278.5 -450.9 20'}   # T4's WS view
    # T5b (EC): Iota's m33 copy with the spells' stats (record.json beside it); Pyromancy Flame 13400000 (I-0144's held runs), the
    # pyromancies' first three of I-0140's list (Fireball, Fire Orb, Firestorm: its tranche 13's trial).
    m33pyro=@{save="$backups\iota-m33-pyro30-20261206\DS30000.sl2";hash='87BFADEB666F5899DA9B866615D9992D75A92DF6EABBFF0E97F330384791DAC2';tele='54.3 -278.5 -450.9 20'
        spells=@('g2400000','g2402000','g2403000');give=@('w13400000');effects=@('R13400000')}}
$toolFiles=@('test-tools.flag','test-attune.txt','test-give.txt','test-effect.txt')
$formerScreen=$env:DS3_PILOT_SCREEN
try{
    # Every run this slot will make: none existing already, none twice (Run-AlphaCast refuses a name that exists, mid-slot), a known block.
    $planned=@{}
    foreach($block in @($Blocks -split ',')){$d=$blockDef[$block];if(-not $d){throw "no block $block"}
        $n=if($Repeats -gt 0){$Repeats}else{$d.repeats};$v=if($Views){$Views}else{$d.views}
        foreach($r in 1..$n){foreach($view in @($v -split ',')){if($d.cast -and -not $castViews[$view]){throw "$block`: no cast view $view"}
            foreach($arm in @($d.arms -split ',' | Where-Object { -not $Arms -or $_ -in @($Arms -split ',') })){if(-not $armFlags[$arm]){throw "no arm $arm"}
                $name="i149-t5$($block.ToLower())$($Tag)r$r-$arm-$view";if($planned.ContainsKey($name)){throw "run $name planned twice"};$planned[$name]=$true
                if(Get-ChildItem -LiteralPath "$repo/evidence/I-0066/artifacts" -Filter "$name*" -ErrorAction SilentlyContinue){throw "run $name exists: another -Tag"}}}}}
    if(-not (Test-Path -LiteralPath "$Build/game_bootstrap.dll")){throw "no module in $Build"}
    # A cast view's save at its hash and, for a view with spells, no test file beside the module already (checked before any run).
    $castUsed=@($planned.Keys | ForEach-Object { ($_ -split '-')[-1] } | Where-Object { $castViews[$_] } | Sort-Object -Unique)
    foreach($cvName in $castUsed){$cv=$castViews[$cvName];$got=$null;try{$got=(Get-FileHash -LiteralPath $cv.save -Algorithm SHA256 -ErrorAction Stop).Hash}catch{}
        if($got -ne $cv.hash){throw "$cvName`: $($cv.save) missing, unreadable or not at its hash"}
        if($cv.spells){foreach($f in $toolFiles){if(Test-Path -LiteralPath (Join-Path $Build $f)){throw "$cvName`: $f already beside the module"}}}}
    if(@($Blocks -split ',') -contains 'EGB' -and -not (Test-Path -LiteralPath "$BaseBuild/game_bootstrap.dll")){throw "EGB: no module in -BaseBuild '$BaseBuild'"}
    if($DryRun){"DRY RUN: $($planned.Keys.Count) runs: $(@($planned.Keys | Sort-Object) -join ' ')";return}
    foreach($block in @($Blocks -split ',')){
        $d=$blockDef[$block];$n=if($Repeats -gt 0){$Repeats}else{$d.repeats};$s=if($Seconds -gt 0){$Seconds}else{$d.seconds}
        $v=if($Views){$Views}else{$d.views}
        "BLOCK $block $(Get-Date -Format HH:mm:ss) repeats $n views $v" | Add-Content $log
        foreach($r in 1..$n){
            foreach($view in @($v -split ',')){
                foreach($arm in @($d.arms -split ',' | Where-Object { -not $Arms -or $_ -in @($Arms -split ',') })){
                    $flags=$armFlags[$arm];$name="i149-t5$($block.ToLower())$($Tag)r$r-$arm-$view"
                    "ARM $block r$r $view $arm $(Get-Date -Format HH:mm:ss) $flags" | Add-Content $log
                    if($d.cast){   # Run-AlphaCast's -Borderless sets the screen mode and the flag itself (`borderless` out of the flags)
                        $cv=$castViews[$view];$env:DS3_PILOT_SCREEN=(& "$repo/scripts/Get-Screens.ps1" -Key '1920x1080@60').device
                        # The PT level runs only where RR denoises: dlss-dlaa as Run-R7aGi adds it (T4's slot b).
                        $castFlags=@($flags -split ',' | Where-Object { $_ -and $_ -ne 'borderless' });if('rt-pt' -in $castFlags -and -not ($castFlags | Where-Object { $_ -like 'dlss-*' -or $_ -eq 'no-dlss' })){$castFlags+='dlss-dlaa'}
                        $cast=@{RunName=$name;BuildFolder=$Build;BootstrapMode='Native';EffectFlags=($castFlags -join ',');SaveCopy=$cv.save;SaveCopySha256=$cv.hash
                            Continue=$true;Casts=0;Seconds=$s;Borderless=$true;Teleport=$cv.tele;LookSweepAfter='6,-300,2'}
                        if($cv.spells -and @($toolFiles | Where-Object { Test-Path -LiteralPath (Join-Path $Build $_) })){"$name refused: a test file already beside the module" | Add-Content $log;continue}
                        # The test files written inside the try (the step review's L1): a failed write still removes the ones written, and
                        # a file the removal leaves is logged.
                        try{
                            # EC: the bonfire's menu closed first (the save loads seated: slot p1's casts never left it), the flame given and
                            # put in hand before cast 1, each spell attuned before its cast (no sweep).
                            if($cv.spells){
                                $files=@{'test-tools.flag'='test';'test-attune.txt'=($cv.spells -join "`n");'test-give.txt'=($cv.give -join "`n");'test-effect.txt'=($cv.effects -join "`n")}
                                foreach($f in $toolFiles){Set-Content -LiteralPath (Join-Path $Build $f) -Value $files[$f] -NoNewline -Encoding ascii}
                                $cast.Remove('LookSweepAfter');$cast.Casts=$cv.spells.Count;$cast.AttuneEach=$true;$cast.CastEvery=6;$cast.ShotsMs=@(400,900,1600,3000)
                                $cast.LeaveBonfire=$true;$cast.GiveItems=$true;$cast.GiveSeconds=10;$cast.GiveConfirms=$cv.give.Count;$cast.CastPlan=(@($cv.effects | ForEach-Object { '1:k112' }) -join ';')}
                            & $alphaCast @cast *>&1 | Select-Object -Last 3 | ForEach-Object { "$_" | Add-Content $log }}
                        catch{"$name failed: $_" | Add-Content $log}
                        finally{if($cv.spells){foreach($f in $toolFiles){$p=Join-Path $Build $f;Remove-Item -LiteralPath $p -Force -ErrorAction SilentlyContinue
                            if(Test-Path -LiteralPath $p){"$name`: $f still beside the module after the run" | Add-Content $log}}}}
                        "$(Get-Date -Format HH:mm:ss) $name done" | Add-Content $log;continue}
                    $common=@{Prefix="i149-t5$($block.ToLower())$($Tag)r$r-$arm";BuildFolder=$(if($d.base){$BaseBuild}else{$Build});Zones=@($view);Sizes='1280x720';Modes='gi';Still=$true;Stay=20;Seconds=$s;Flags=$flags;Log=$log;GraphicsLevels=$borderlessLevels}
                    if($d.measure){$common.Measure=$true}
                    & $runner @common}}}}
}catch{"ERROR $_" | Add-Content $log;throw}
finally{if($null -eq $formerScreen){Remove-Item Env:DS3_PILOT_SCREEN -ErrorAction SilentlyContinue}else{$env:DS3_PILOT_SCREEN=$formerScreen}
    if(-not $DryRun){"SLOT END T5 $(Get-Date -Format HH:mm:ss)" | Add-Content $log}}
