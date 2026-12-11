# I-0144 tranche 1, step 9 (D-0308, the traced occlusion by default at the RT level) and step 7's « Next » (1): at Thomas's two held
# witnesses, the native alone (the ASUS 1920x1080 window, offline, no measure, each run restored by hash; the world and the sky's
# clock frozen in the hold), one process a hold: the default's frame (variant 0) against the term not consumed (131072: the frame
# as before D-0308), then the hits' bits one by one with the term on (128 the fill lights out of the hits, 256 the sun out of the
# hits, 16 the hits' local lights, 4 the rays' sky misses, 8 the cache's ambient), one base shot between them.
# The same chain as Run-I144Shares.ps1 (its place rows, its stop rule: D-0116).
param([Parameter(Mandatory)][string]$Build,[Parameter(Mandatory)][string]$Log,[ValidateSet('balustrade','king','all')][string]$Part='all',
    [string]$Prefix='i144-t1j',[string[]]$Only=@())
$ErrorActionPreference='Stop'
$cast=Join-Path $PSScriptRoot '../I-0066-independent-native-startup/Run-AlphaCast.ps1'
$eta='C:\Users\User\.ds3-i0039-backups\shebang-zones-eta-m40-20261014-095203\DS30000.sl2';$etaHash='1E905EF8842655C605E175F574BCA5D2B46D1011E8E473142E1577A09FE24EB4'
$say={param($t) "$t" | Add-Content $Log}
$code=99
try{
    $gl='ScreenMode=WINDOW;Resolution-WindowScreenWidth=1920;Resolution-WindowScreenHeight=1080'
    # Run-AlphaCast's budget (a hold is 30 s at most): the shot 2.5 s + 3 s + the variants + 1 s each and one more: seven of 2 s fit
    # (27.5 s); the base is the hold's first picture and the variant-0 shot.
    $variants='131072:2000 0:2000 128:2000 256:2000 16:2000 4:2000 8:2000'
    $common=@{SaveCopy=$eta;SaveCopySha256=$etaHash;Continue=$true;BonfirePages=$true;ArriveSeconds=45;StaySeconds=5;Casts=0;Seconds=600
        BuildFolder=$Build;CutsceneHoldShotMs=2500;BootstrapMode='Native';GraphicsLevels=$gl;CutsceneHoldVariants=$variants}
    $plan=@()
    if($Part -ne 'king'){ $plan+=@{run="$Prefix-s2-nat";travel='743,191;400,379';cutscene='34010010';holds='30000 p95';flags='test-no-ai,hold-world-freeze,hold-sky-time'} }
    if($Part -ne 'balustrade'){ $plan+=@{run="$Prefix-s1-nat";travel='803,191;400,280';cutscene='32000010';holds='30000 p45';flags='test-no-ai,shaft-observe,hold-world-freeze,hold-sky-time'} }
    foreach($r in $plan){
        if($Only.Count -and $r.run -notin $Only){ continue }
        if(Get-Process DarkSoulsIII -ErrorAction SilentlyContinue){throw "DarkSoulsIII already runs before $($r.run)"}
        & $say "START $(Get-Date -Format HH:mm:ss) $($r.run) [$($r.flags)]"
        $a=$common.Clone();$a.RunName=$r.run;$a.EffectFlags=$r.flags;$a.TravelPress=$r.travel;$a.Cutscene=$r.cutscene;$a.CutsceneHolds=$r.holds
        $lines=@(& $cast @a *>&1 | ForEach-Object { & $say "$_"; "$_" })
        & $say "DONE $(Get-Date -Format HH:mm:ss) $($r.run)"
        if(-not ($lines -match '"faults":0,"crash_kind":"none"')){ throw "$($r.run): no clean summary row, the chain stops" }
        if(-not ($lines -match '^restoration ok: True')){ throw "$($r.run): the save's restoration not confirmed, the chain stops" } }
    $code=0
}catch{ & $say "THROW $_" }
finally{ & $say "END $(Get-Date -Format HH:mm:ss) EXIT $code"; Write-Output "EXIT $code" }
