# I-0149 T6's slots (translucency, DESIGN §5.2). 1920x1080 borderless on the ASUS (D-0337), the zones' saves, offline, restored by
# hash at every run (Run-R7aGi.ps1 through Run-ZoneWalk.ps1), a still camera, world pictures with the G-buffer's (gbuffer-pictures:
# GB1.y, the translucent pixels' mask). The census's witnesses (t6/CENSUS-TRANSLUCENT.md): `m40chair` (Firelink, the candles' wax,
# t 0.49: PathFarSide's solids) and `m30` (the High Wall's bonfire yard, the banners back-lit by the sun, t 0.1). Arms (the PT level,
# the cover's fills traced, rt-path, one path, option b, the defaults; T5's `pteff` flags, the effect cards on by default):
#   chain   today's PT chain without the integrator (DS3's terms: the sun pass's back-light, `pt`'s translucency, unshadowed)
#   pt0     the integrator before T6 (rt-path-no-translucency: t read as 0)
#   pt      the integrator with T6 (the default)
#   ptopen  T6 with the back-light's direct light unshadowed (rt-path-translucency-open: what its ray changes)
#   ptdiff  T6 with the lobe Lambertian (rt-path-translucency-diffuse: the proposal, D-0334)
#   ptds3   the control (rt-path-ds3-lobes: DS3's terms with t, unshadowed, its paths without transmission; H5 against `chain`)
#   ptphys, ptphys0  option a (rt-path-physical-specular: the local lights through the BSDF, no DS3 wrap), with T6 and without it:
#           the transmission apart from option b's wrapped diffuse (the final review's M2)
#   ptgpu0, ptgpu  the cost pair (rt-gpu-measure), before T6 and with it
# Blocks: S (chain, pt0, pt, ptopen at both views), S2 (ptdiff, ptds3, ptphys, ptphys0 at both views), G (the cost, the whole PC only: m30, -Measure,
# ptgpu0 and ptgpu, two repeats). Labels i149-t6<block lower><tag>r<repeat>-<arm>-<view> (-Tag: a later slot's runs, never an existing
# run's name). -Arms: some of the block's arms alone, in the block's order.
param([Parameter(Mandatory)][string]$Build,[string]$Blocks='S',[ValidatePattern('^[a-z0-9]*$')][string]$Tag='',[int]$Repeats=0,[string]$Views='',[int]$Seconds=0,[ValidatePattern('^[a-z0-9,]*$')][string]$Arms='',[switch]$DryRun)
$ErrorActionPreference='Stop'
$repo=Split-Path -Parent (Split-Path -Parent $PSScriptRoot)   # the checkout this runner lives in
$runner="$repo/investigations/I-0126-rt-gi/Run-R7aGi.ps1"
$art='C:/Users/User/Desktop/DS3_evidences/I-0149/artifacts'
$log="$art/runs-t6.log"
$ptPlain='test-no-ai,world-pictures,gbuffer-pictures,rt-scene,rt-fail-magenta,rt-pt,rt-fill-traced,rt-cover-shadowed,borderless'
$pt='rt-path,rt-path-single,rt-path-ds3-specular'
$ptPhys='rt-path,rt-path-single,rt-path-physical-specular'   # option a: never with rt-path-ds3-specular (refused together, the merged tree's final review H1)
$armFlags=@{chain="$ptPlain";pt0="$ptPlain,$pt,rt-path-no-translucency";pt="$ptPlain,$pt";ptopen="$ptPlain,$pt,rt-path-translucency-open"
    ptdiff="$ptPlain,$pt,rt-path-translucency-diffuse";ptds3="$ptPlain,$pt,rt-path-ds3-lobes"
    ptphys="$ptPlain,$ptPhys";ptphys0="$ptPlain,$ptPhys,rt-path-no-translucency"
    ptgpu0="$ptPlain,$pt,rt-path-no-translucency,rt-gpu-measure";ptgpu="$ptPlain,$pt,rt-gpu-measure"}
# The integrator's row each arm must journal (native_rt_path: on, its flags; path_flags_of in 20_startup_phases.inc): a refused or
# misread arm stops the slot instead of recording today's chain under its name (the merged tree's final review H1). chain: none.
# The last two native_rt_path_state rows too: on, no why, the same flags, frames growing between them, `missed` and the `left_*` counts
# unchanged (an integrator that stops or hands its frames to the chain late in the run; its step reviews' L1 and L2).
$pathFlags=@{pt0=644;pt=132;ptopen=1156;ptdiff=2180;ptds3=134;ptphys=4;ptphys0=516;ptgpu0=644;ptgpu=132}
# LIVE-RUN-NOTES « Screens and capture »: borderless.flag with the full-screen mode at the ASUS's own 1920x1080 (the picture at 1920x1080).
$borderlessLevels='ScreenMode=FULLSCREEN;Resolution-FullScreenWidth=1920;Resolution-FullScreenHeight=1080'
$blockDef=@{
    S=@{arms='chain,pt0,pt,ptopen';views='m40chair,m30';repeats=1;seconds=120;measure=$false}
    S2=@{arms='ptdiff,ptds3,ptphys,ptphys0';views='m40chair,m30';repeats=1;seconds=120;measure=$false}
    G=@{arms='ptgpu0,ptgpu';views='m30';repeats=2;seconds=180;measure=$true}}
try{
    # Every run this slot will make: none existing already, none twice, a known block and arm.
    $planned=@{}
    foreach($block in @($Blocks -split ',')){$d=$blockDef[$block];if(-not $d){throw "no block $block"}
        $n=if($Repeats -gt 0){$Repeats}else{$d.repeats};$v=if($Views){$Views}else{$d.views}
        foreach($r in 1..$n){foreach($view in @($v -split ',')){
            foreach($arm in @($d.arms -split ',' | Where-Object { -not $Arms -or $_ -in @($Arms -split ',') })){if(-not $armFlags[$arm]){throw "no arm $arm"}
                $name="i149-t6$($block.ToLower())$($Tag)r$r-$arm-$view";if($planned.ContainsKey($name)){throw "run $name planned twice"};$planned[$name]=$true
                if(Get-ChildItem -LiteralPath "$repo/evidence/I-0066/artifacts" -Filter "$name*" -ErrorAction SilentlyContinue){throw "run $name exists: another -Tag"}}}}}
    if(-not $planned.Count){throw 'no run planned (-Arms outside the blocks?)'}
    # T6's step review L7: every -Arms name an arm of one of the blocks asked (a typo refused, not dropped)
    $known=@($Blocks -split ',' | ForEach-Object { $blockDef[$_].arms -split ',' })
    foreach($a in @($Arms -split ',' | Where-Object { $_ })){if($a -notin $known){throw "-Arms $a is no arm of $Blocks"}}
    if(-not (Test-Path -LiteralPath "$Build/game_bootstrap.dll")){throw "no module in $Build"}
    if($DryRun){"DRY RUN: $($planned.Keys.Count) runs: $(@($planned.Keys | Sort-Object) -join ' ')";return}
    foreach($block in @($Blocks -split ',')){
        $d=$blockDef[$block];$n=if($Repeats -gt 0){$Repeats}else{$d.repeats};$s=if($Seconds -gt 0){$Seconds}else{$d.seconds}
        $v=if($Views){$Views}else{$d.views}
        "BLOCK $block $(Get-Date -Format HH:mm:ss) repeats $n views $v" | Add-Content $log
        foreach($r in 1..$n){
            foreach($view in @($v -split ',')){
                foreach($arm in @($d.arms -split ',' | Where-Object { -not $Arms -or $_ -in @($Arms -split ',') })){
                    $flags=$armFlags[$arm]
                    "ARM $block r$r $view $arm $(Get-Date -Format HH:mm:ss) $flags" | Add-Content $log
                    $common=@{Prefix="i149-t6$($block.ToLower())$($Tag)r$r-$arm";BuildFolder=$Build;Zones=@($view);Sizes='1280x720';Modes='gi';Still=$true;Stay=20;Seconds=$s;Flags=$flags;Log=$log;GraphicsLevels=$borderlessLevels}
                    if($d.measure){$common.Measure=$true}
                    & $runner @common
                    if($pathFlags.ContainsKey($arm)){$folder="$repo/evidence/I-0066/artifacts/$($common.Prefix)-$view-gi"
                        $row=Get-Content -LiteralPath "$folder/startup.jsonl" -ErrorAction SilentlyContinue | Where-Object { $_ -match '"event":"native_rt_path"' } | Select-Object -First 1
                        $j=if($row){$row | ConvertFrom-Json}else{$null}
                        if(-not $j -or -not $j.on -or $j.flags -ne $pathFlags[$arm]){throw "arm $arm at $view journals $(if($row){$row}else{'no native_rt_path row'}): expected on, flags $($pathFlags[$arm])"}
                        $states=@(Get-Content -LiteralPath "$folder/startup.jsonl" | Where-Object { $_ -match '"event":"native_rt_path_state"' } | Select-Object -Last 2)
                        $k=@($states | ForEach-Object { $_ | ConvertFrom-Json })
                        $bad=$k.Count -lt 2
                        if(-not $bad){$p0=$k[0];$k1=$k[1]
                            $bad=-not $k1.on -or $k1.why -or $k1.flags -ne $pathFlags[$arm] -or $k1.frames -le $p0.frames -or $k1.missed -ne $p0.missed -or
                                $k1.left_no_rr -ne $p0.left_no_rr -or $k1.left_no_sun -ne $p0.left_no_sun -or $k1.left_gb1z -ne $p0.left_gb1z}
                        if($bad){throw "arm $arm at $view ends: $(if($states){($states -join ' | ').Substring(0,[Math]::Min(400,($states -join ' | ').Length))}else{'no native_rt_path_state row'})"}
                        "PATH $arm $view on flags $($j.flags), $($k[1].frames) frames" | Add-Content $log}}}}}
}catch{if(-not $DryRun){"ERROR $_" | Add-Content $log};throw}
finally{if(-not $DryRun){"SLOT END T6 $(Get-Date -Format HH:mm:ss)" | Add-Content $log}}
