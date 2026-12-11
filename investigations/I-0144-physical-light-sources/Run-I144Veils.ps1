# I-0144 12.1 step 2 (m32's veils, ROADMAP 12.1 2): the King's two cutscenes at Firelink's m32 travel row held at ct1's ten points
# (p5 to p95, the holds of i144-ct1-*), the native borderless (D-0337) with its parts switched in each held frame, then the original
# with its glare switched. Separates what makes 32000010 cut 4's white veil natively and what the original's grey haze of 32000020
# cuts 1 to 4 is: the glare (2), DS3's composite fog in the traced fog's place (33554432), both (33554434), the traced GI's parts
# (28: sky misses, cache ambient, hits' local lights). Eta's save, the AI and the world frozen in the holds, the sky's clock held;
# offline, no measure, each run restored by hash (Run-AlphaCast). A base shot (0) closes each hold's variants (Compare-I141HoldVariants
# needs one after the last; i144-vl, the first series, held 17000 ms without it). One process: Run-I139Cutscenes twice (native, then the original).
# -Part native or original runs one half; -Flags adds native flags. -Series2 (2026-12-05) runs i144-vlx (both cutscenes natively
# without the auto exposure: is 32000010's white veil the exposure?) then i144-vlu (the original unframed, D-0337: clients that pair);
# it refuses every parameter it names itself (-Prefix, -Part, -Flags, -OrigFlags, -Scenes, -Variants, -OrigVariants, -HoldMs). -OrigFlags adds the original's flags (i144-vlf:
# reference-no-ffx-draw, the original without its effects: is 32000020's grey haze an effect?); -Scenes takes one cutscene or both.
# -Variants and -OrigVariants replace each half's hold variants ("bits:ms ..."; i144-vls, the third series: what lights 32000020 cut 3
# and 32000010 cut 4, natively 1 the fills and the cover, 32 the traced diffuse ambient, 64 the specular ambient, 96 both, 16 the hits'
# local lights; in the original 1, 32, 64, 96, the bits its share variant allows). The last variant must be 0, the closing base shot.
# -HoldMs is each hold's length (19500 by default). Before any launch (the step review's L2) both lists are checked as Run-AlphaCast
# checks them per run: the original's bits against a Reference run's mask, each list's time inside the hold (the shot at 2500 ms +
# 3000 + the variants' ms + 1000 a variant and one more); a parameter of a half that does not run is refused (L3).
param([Parameter(Mandatory)][string]$Build,[Parameter(Mandatory)][string]$Log,[ValidatePattern('^[a-z0-9-]+$')][string]$Prefix='i144-vl',
    [ValidateSet('native','original','all')][string]$Part='all',[ValidatePattern('^([a-z0-9-]+(,[a-z0-9-]+)*)?$')][string]$Flags='',[switch]$Series2,
    [ValidatePattern('^([a-z0-9-]+(,[a-z0-9-]+)*)?$')][string]$OrigFlags='',[ValidateSet('32000010','32000020')][string[]]$Scenes=@('32000010','32000020'),
    [ValidatePattern('^([0-9]+:[0-9]+ )*0:[0-9]+$')][string]$Variants='2:1500 33554432:1500 33554434:1500 28:1500 0:1500',
    [ValidatePattern('^([0-9]+:[0-9]+ )*0:[0-9]+$')][string]$OrigVariants='2:1500 0:1500',[ValidateRange(5000,30000)][int]$HoldMs=19500)
if($Series2){
    foreach($k in 'Prefix','Part','Flags','OrigFlags','Scenes','Variants','OrigVariants','HoldMs'){ if($PSBoundParameters.ContainsKey($k)){ throw "-Series2 names its own runs: -$k refused" } }
    & $PSCommandPath -Build $Build -Log $Log -Prefix i144-vlx -Part native -Flags no-auto-exposure
    & $PSCommandPath -Build $Build -Log $Log -Prefix i144-vlu -Part original
    return }
$ErrorActionPreference='Stop'
$cut=Join-Path $PSScriptRoot '../I-0139-game-tour/Run-I139Cutscenes.ps1'
$rows=@($Scenes | ForEach-Object { "c$_=803,280|$_" })
$holds="$HoldMs p5 p15 p25 p35 p45 p55 p65 p75 p85 p95"
if($Part -eq 'original'){ foreach($k in 'Flags','Variants'){ if($PSBoundParameters.ContainsKey($k)){ throw "-Part original: -$k is the native half's" } } }
if($Part -eq 'native'){ foreach($k in 'OrigFlags','OrigVariants'){ if($PSBoundParameters.ContainsKey($k)){ throw "-Part native: -$k is the original's half" } } }
$halves=@(); if($Part -ne 'original'){ $halves+=@{l=$Variants;ref=$false} }; if($Part -ne 'native'){ $halves+=@{l=$OrigVariants;ref=$true} }   # the third step review's M2: only the halves that run
foreach($v in $halves){ $e=@($v.l -split ' ' | ForEach-Object { ,[int[]]($_ -split ':') })
    if(-not $v.ref -and @($e | Where-Object { ($_[0] -band -bnot 58717695) -ne 0 }).Count){ throw "-Variants: bits not a native run's (Run-AlphaCast's mask 58717695): $($v.l)" }   # the fourth step review's L3
    if($v.ref -and @($e | Where-Object { ($_[0] -band -bnot 8391267) -ne 0 }).Count){ throw "-OrigVariants: bits not a Reference run's (1, 2, 32, 64, 512, 2048, 8388608): $($v.l)" }
    if($v.ref -and @($OrigFlags -split ',') -contains 'reference-stencil' -and @(@('cascade-observe','ffx-draw-observe') | Where-Object { @($OrigFlags -split ',') -contains $_ }).Count){ throw "-OrigFlags: reference-stencil refused beside cascade-observe or ffx-draw-observe (Run-AlphaCast's refusal)" }
    if($v.ref -and @($e | Where-Object { $_[0] -band 2048 }).Count -and @($OrigFlags -split ',') -notcontains 'reference-stencil'){ throw "-OrigVariants: bit 2048 needs -OrigFlags reference-stencil (Run-AlphaCast's own refusal, before the native half)" }
    $need=2500+3000+(($e | ForEach-Object { $_[1] } | Measure-Object -Sum).Sum)+1000*($e.Count+1)
    if($need -gt $HoldMs){ throw "the variants $($v.l) need about $need ms, the hold is $HoldMs (-HoldMs)" } }
$base='test-no-ai,hold-world-freeze,hold-sky-time'
try{
    "START $(Get-Date -Format HH:mm:ss) $Prefix part $Part flags [$Flags] original's [$OrigFlags] scenes $($Scenes -join ',') variants [$Variants] original's [$OrigVariants] hold $HoldMs ms" | Add-Content $Log
    if($Part -ne 'original'){
        $nf=if($Flags){"$base,$Flags"}else{$base}
        & $cut -Prefix $Prefix -BuildFolder $Build -Rows $rows -Log $Log -NoReference -EffectFlags $nf -Holds $holds -HoldVariants $Variants -Seconds 900 }
    if($Part -ne 'native' -and -not (Test-Path -LiteralPath (Join-Path $PSScriptRoot '../../evidence/I-0139/stop-tour.txt'))){
        & $cut -Prefix $Prefix -BuildFolder $Build -Rows $rows -Log $Log -NoNative -EffectFlags $(if($OrigFlags){"$base,reference-share-variant,$OrigFlags"}else{"$base,reference-share-variant"}) -Holds $holds -HoldVariants $OrigVariants -Seconds 900 }
}catch{ "ERROR $_" | Add-Content $Log }
finally{ "SERIES END $(Get-Date -Format HH:mm:ss)" | Add-Content $Log }
