# I-0149 T3's slot (a short witness run, not a merge gate): the RT level's three sub-settings run, at High (today's frame) and at Low
# (every lever moved: one occlusion ray, the bounce and specular hits' local lights summed unshadowed, one cast light a pixel), without
# DLSS (the TAA: `shade`'s cast count) and with DLSS Quality and Ray Reconstruction (`pt` at the RT level: the shadows' level inert). The RT level (no rt-pt), 1920x1080 borderless on the ASUS (D-0337), the zones' saves, held still, offline,
# restored by hash at every run (Run-R7aGi.ps1 through Run-ZoneWalk.ps1). Views: the High Wall in the sun (m30, still) and the
# Shrine Handmaid's chair (m40chair: local lights). Blocks:
#   Q    arms `high`, `low`, `highrr`, `lowrr` at m30 and m40chair; `medium` at m40chair (the cast count 2).
# Labels i149-t3<block lower>r<repeat>-<arm>-<view>.
param([Parameter(Mandatory)][string]$Build,[string]$Blocks='Q',[int]$Repeats=0,[string]$Views='',[int]$Seconds=0)
$ErrorActionPreference='Stop'
$repo=Split-Path -Parent (Split-Path -Parent $PSScriptRoot)   # the checkout this runner lives in (the final review's L5)
$runner="$repo/investigations/I-0126-rt-gi/Run-R7aGi.ps1"
$art='C:/Users/User/Desktop/DS3_evidences/I-0149/artifacts'
$log="$art/runs-t3.log"
$plain='test-no-ai,world-pictures,rt-scene,rt-fail-magenta,borderless'
$low='rt-lighting-low,rt-shadows-low,rt-reflections-low'
$medium='rt-lighting-medium,rt-shadows-medium,rt-reflections-medium'
$armFlags=@{high='';low=$low;medium=$medium;highrr='dlss-quality';lowrr="dlss-quality,$low"}
# LIVE-RUN-NOTES « Screens and capture »: borderless.flag with the full-screen mode at the ASUS's own 1920x1080 (the picture at 1920x1080).
$borderlessLevels='ScreenMode=FULLSCREEN;Resolution-FullScreenWidth=1920;Resolution-FullScreenHeight=1080'
$blockDef=@{
    Q=@{arms='high,low,highrr,lowrr';views='m30,m40chair';repeats=1;seconds=120;more=@{m40chair='medium'}}}
try{
    foreach($block in @($Blocks -split ',')){
        if(-not $blockDef.ContainsKey($block)){"$block skipped: no such block" | Add-Content $log;continue}
        $d=$blockDef[$block];$n=if($Repeats -gt 0){$Repeats}else{$d.repeats};$s=if($Seconds -gt 0){$Seconds}else{$d.seconds}
        $v=if($Views){$Views}else{$d.views}
        "BLOCK $block $(Get-Date -Format HH:mm:ss) repeats $n views $v" | Add-Content $log
        foreach($r in 1..$n){
            foreach($view in @($v -split ',')){
                $arms=@($d.arms -split ',');if($d.more -and $d.more[$view]){$arms+=@($d.more[$view] -split ',')}
                foreach($arm in $arms){
                    $flags=$plain;if($armFlags[$arm]){$flags="$flags,$($armFlags[$arm])"}
                    "ARM $block r$r $view $arm $(Get-Date -Format HH:mm:ss) $flags" | Add-Content $log
                    $common=@{Prefix="i149-t3$($block.ToLower())r$r-$arm";BuildFolder=$Build;Zones=@($view);Sizes='1280x720';Modes='gi';Still=$true;Stay=20;Seconds=$s;Flags=$flags;Log=$log;GraphicsLevels=$borderlessLevels}
                    & $runner @common}}}}
}catch{"ERROR $_" | Add-Content $log}
finally{"SLOT END T3 $(Get-Date -Format HH:mm:ss)" | Add-Content $log}
