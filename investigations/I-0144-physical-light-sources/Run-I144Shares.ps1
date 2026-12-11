# I-0144 tranche 1, step 7: the shares by region at Thomas's two held witnesses, both modes (the ASUS 1920x1080 window, offline, no
# measure, each run restored by hash; the world and the sky's clock frozen in the hold). One slot, one process, nine runs:
#   the original with its SSAO as Thomas's options set it, with the SSAO option off (SSAO=DISABLE) and with its shadows off
#   (ShadowQuality=DISABLE), each with the shares switched live at the hold (reference-share-variant.flag: 3 the fill lights and the
#   glare, 32 the diffuse ambient, 64 the specular ambient, 99 all four); the native as main draws it with the same shares; the native
#   with rt-ao.flag and its terms switched live (131072 the term off, 0 both terms, 1048576 the fine term alone, 524288 the traced
#   alone, 1310720 the fine alone on the specular ambient too, 262144 both on the specular too).
# The King's hold (32000010 p45) has its native shares already (i141-t27sc-nat, I-0141 tranche 27): not run again.
param([Parameter(Mandatory)][string]$Build,[Parameter(Mandatory)][string]$Log,[ValidateSet('balustrade','king','all')][string]$Part='all',
    [string]$Prefix='i144-t1h',[string[]]$Only=@())   # -Only: the runs' names to take (a chain resumed after a stop)
$ErrorActionPreference='Stop'
$cast=Join-Path $PSScriptRoot '../I-0066-independent-native-startup/Run-AlphaCast.ps1'
$eta='C:\Users\User\.ds3-i0039-backups\shebang-zones-eta-m40-20261014-095203\DS30000.sl2';$etaHash='1E905EF8842655C605E175F574BCA5D2B46D1011E8E473142E1577A09FE24EB4'
$say={param($t) "$t" | Add-Content $Log}
$code=99
try{
    $gl='ScreenMode=WINDOW;Resolution-WindowScreenWidth=1920;Resolution-WindowScreenHeight=1080'
    $shares='3:1500 0:1500 32:1500 0:1500 64:1500 0:1500 99:1500 0:1500'
    $terms='131072:2500 0:2500 1048576:2500 524288:2500 1310720:2500 262144:2500'
    $common=@{SaveCopy=$eta;SaveCopySha256=$etaHash;Continue=$true;BonfirePages=$true;ArriveSeconds=45;StaySeconds=5;Casts=0;Seconds=600
        BuildFolder=$Build;CutsceneHoldShotMs=2500}
    $places=@()
    if($Part -ne 'king'){ $places+=@{tag='s2';travel='743,191;400,379';cutscene='34010010';holds='30000 p95';flags='test-no-ai,hold-world-freeze,hold-sky-time';nativeShares=$true} }
    if($Part -ne 'balustrade'){ $places+=@{tag='s1';travel='803,191;400,280';cutscene='32000010';holds='30000 p45';flags='test-no-ai,shaft-observe,hold-world-freeze,hold-sky-time';nativeShares=$false} }
    $plan=@()
    foreach($p in $places){
        $ref="$($p.flags),reference-share-variant"
        $plan+=@{run="$Prefix-$($p.tag)-orig";mode='Reference';flags=$ref;gl=$gl;variants=$shares;place=$p}
        $plan+=@{run="$Prefix-$($p.tag)-orig-noao";mode='Reference';flags=$ref;gl="$gl;SSAO=DISABLE";variants=$shares;place=$p}
        $plan+=@{run="$Prefix-$($p.tag)-orig-noshadow";mode='Reference';flags=$ref;gl="$gl;ShadowQuality=DISABLE";variants=$shares;place=$p}
        if($p.nativeShares){ $plan+=@{run="$Prefix-$($p.tag)-nat";mode='Native';flags="$($p.flags),no-rt-ao";gl=$gl;variants=$shares;place=$p} }
        $plan+=@{run="$Prefix-$($p.tag)-nat-ao";mode='Native';flags="$($p.flags),rt-ao";gl=$gl;variants=$terms;place=$p} }
    foreach($r in $plan){
        if($Only.Count -and $r.run -notin $Only){ continue }
        if(Get-Process DarkSoulsIII -ErrorAction SilentlyContinue){throw "DarkSoulsIII already runs before $($r.run)"}
        & $say "START $(Get-Date -Format HH:mm:ss) $($r.run) $($r.mode) [$($r.flags)] [$($r.gl)]"
        $a=$common.Clone();$a.RunName=$r.run;$a.BootstrapMode=$r.mode;$a.EffectFlags=$r.flags;$a.GraphicsLevels=$r.gl
        $a.TravelPress=$r.place.travel;$a.Cutscene=$r.place.cutscene;$a.CutsceneHolds=$r.place.holds;$a.CutsceneHoldVariants=$r.variants
        $lines=@(& $cast @a *>&1 | ForEach-Object { & $say "$_"; "$_" })
        & $say "DONE $(Get-Date -Format HH:mm:ss) $($r.run)"
        # D-0116: a fault is diagnosed before another run: the chain stops on a run without its clean summary row.
        if(-not ($lines -match '"faults":0,"crash_kind":"none"')){ throw "$($r.run): no clean summary row, the chain stops" }
        if(-not ($lines -match '^restoration ok: True')){ throw "$($r.run): the save's restoration not confirmed, the chain stops" } }
    $code=0
}catch{ & $say "THROW $_" }
finally{ & $say "END $(Get-Date -Format HH:mm:ss) EXIT $code"; Write-Output "EXIT $code" }
