# I-0139: one sheet a bonfire row of Run-I139Tour.ps1, the native's arrival and look sweep above the original's (the game's client
# area of each JPEG screen capture, 1280x720 at 8,31, halved): arrive, sweep-1-1 .. sweep-4-1. Writes <Out>/<label>.png; a row whose
# run lacks a picture is listed as such. ffmpeg 9 (WORKFLOW « Tools »); pictures are JPEG under a .png name (-c:v mjpeg).
# D-0337 (12.1 step 4): a run of the new layout (client.json, borderless or unframed: scripts/Test-NewLayout.ps1) is cropped by its own
# client (scripts/Get-RunClient.ps1, exact) and scaled to 640x360; a row whose two runs mix the layouts, whose clients differ in size, or
# whose client is smaller than its render (a cut window) is refused; a client off 16:9 is refused too (the 640x360 tiles would stretch it).
# I-0144 12.1 step 4 (the day state, day-ceremony.flag, native only): -DayPrefix names a native-only tour of the same rows (its runs
# <DayPrefix>-<label>-nat); its row is drawn above the two, under the same checks (all three runs one layout and size).
param([Parameter(Mandatory)][string]$Prefix,[Parameter(Mandatory)][string]$RowsFile,[Parameter(Mandatory)][string]$Out,[ValidatePattern('^[a-z0-9-]*$')][string]$DayPrefix='')
$ErrorActionPreference='Stop'
$repo=Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$ff=Get-ChildItem "$env:LOCALAPPDATA/Microsoft/WinGet/Packages" -Recurse -Filter ffmpeg.exe | Select-Object -First 1 -ExpandProperty FullName
if(-not $ff){ throw "Make-I139Pairs: no ffmpeg.exe under WinGet's packages" }   # the fifth step review's L2
New-Item -ItemType Directory -Force -Path $Out | Out-Null
$names=@('arrive','sweep-1-1','sweep-2-1','sweep-3-1','sweep-4-1')
# The fifth step review's L1: the rows file read as Run-I139Tour reads it (trimmed, blank lines and # comments skipped).
foreach($line in @(Get-Content -LiteralPath $RowsFile | ForEach-Object { $_.Trim() } | Where-Object { $_ -and -not $_.StartsWith('#') })){ $label=($line -split '=')[0]; if(-not $label){continue}
    Remove-Item -LiteralPath "$Out/$label.png" -ErrorAction SilentlyContinue   # the sixth step review's M1: no row, refused or missing, leaves an older sheet
    $inputs=@();$missing=@()
    # The third step review's M3: a missing run is listed as missing, a refused row is listed and the next row goes on (no throw).
    $arms=[ordered]@{};if($DayPrefix){$arms.day="$DayPrefix-$label-nat"};$arms.nat="$Prefix-$label-nat";$arms.orig="$Prefix-$label-orig"
    $gone=@($arms.Keys | Where-Object { -not (Test-Path -LiteralPath "$repo/evidence/I-0066/artifacts/$($arms[$_])" -PathType Container) })
    if($gone){"$label missing: the run folder of $($gone -join ', ')";continue}
    $crop=@{};$refused=''; foreach($m in @($arms.Keys)){ $rd=$arms[$m]
        try{ $isNew=& "$repo/scripts/Test-NewLayout.ps1" -Folder "$repo/evidence/I-0066/artifacts/$rd" }catch{ $refused="${rd}: $_";break }   # the fourth step review's M1: a reader's own refusal lists the row too
        if($isNew){
            if(-not (Test-Path -LiteralPath "$repo/evidence/I-0066/artifacts/$rd/client.json") -and -not (Test-Path -LiteralPath "$repo/evidence/I-0066/artifacts/$rd/client-start.json")){ $refused="${rd}: a borderless or unframed run without its client files (its client not known)";break }
            try{ $c=& "$repo/scripts/Get-RunClient.ps1" -Run $rd }catch{ $refused="${rd}: $_";break }
            if($c.width -lt $c.render_width -or $c.height -lt $c.render_height){ $refused="${rd}: its client $($c.width)x$($c.height) is cut (render $($c.render_width)x$($c.render_height))";break }
            if([math]::Abs($c.width*9-$c.height*16) -gt 16){ $refused="${rd}: its client $($c.width)x$($c.height) is not 16:9";break }
            $crop[$m]=@{new=$true;f="crop=$($c.width):$($c.height):$($c.x):$($c.y):exact=1";size="$($c.width)x$($c.height) render $($c.render_width)x$($c.render_height)"} }
        else{ $crop[$m]=@{new=$false;f='crop=1280:720:8:31';size='1280x720'} } }
    if($refused){"$label refused: $refused";continue}
    $keys=@($arms.Keys);$sizes=@($keys | ForEach-Object { "$($crop[$_].new) $($crop[$_].size)" } | Select-Object -Unique)
    if($sizes.Count -ne 1){ "$label refused: its runs' layouts, clients or render sizes differ ($(($keys | ForEach-Object { "$($_) $($crop[$_].size)" }) -join ', '))";continue }
    foreach($m in $keys){ foreach($n in $names){ $p="$repo/evidence/I-0066/artifacts/$($arms[$m])/$n.png"
        if(Test-Path -LiteralPath $p){$inputs+=@('-c:v','mjpeg','-i',$p)}else{$missing+="$m/$n"} } }
    if($missing){"$label missing: $($missing -join ', ')";continue}
    $tiles=5*$keys.Count;$f='';for($k=0;$k -lt $tiles;$k++){$f+="[$k]$($crop[$keys[[math]::Floor($k/5)]].f),scale=640:360[a$k];"}
    $f+=(0..($tiles-1) | ForEach-Object {"[a$_]"}) -join '';$f+="xstack=inputs=${tiles}:layout="+((0..($tiles-1) | ForEach-Object {"$(640*($_%5))_$(360*[math]::Floor($_/5))"}) -join '|')
    & $ff -loglevel error -y @inputs -filter_complex $f "$Out/$label.png"; if($LASTEXITCODE){"$label failed: ffmpeg exit $LASTEXITCODE"}else{"$label ok"} }
