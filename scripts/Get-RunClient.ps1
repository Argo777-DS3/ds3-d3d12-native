param([Parameter(Mandatory)][string]$Run,[string]$Film='',[int]$PictureWidth=0,[int]$PictureHeight=0)
# D-0337 (Thomas, 2026-12-05: every native run in a borderless window, the original's window frame taken off by the runner since
# 03:43, an earlier original measured on its client area, D-0309): the game's client inside a run's shots (the screen Pilot-Game captures) or inside one of its films (-Film casts.mp4: the
# rectangle Run-AlphaCast's recorder grabbed, from <film>.clock.json), as {x, y, width, height, source}: the part of the client the
# picture holds (a 1920x1080 window's client on a 1920x1080 screen is cut by the screen's edge: 1912x1049 at 8, 31).
# -Run is a run folder (or a run name under evidence/I-0066/artifacts). From the run's client.json (Run-AlphaCast, Pilot-Game -Action
# client, read at the end), else its client-start.json (Run-AlphaCast -Borderless, read once the window is placed and unframed); a
# run holding both whose clients differ is refused (a frame put back by the game during the run); a run without either is an earlier windowed run: its client at 8, 31 of the shot (the 31-row title bar and 8-column frame
# of the ASUS window, D-0309), of the size its baseline.json's graphics levels name (Resolution-WindowScreenWidth and -Height,
# else Run-StartupTrace's default window, 1280x720: its -WindowWidth and -WindowHeight are not in baseline.json, so a run made with
# others, Run-ZoneWalk's or Run-R11cTour's, is taken at 1280x720 wrongly; Run-AlphaCast never passes them), cut by the picture's size, which -PictureWidth and -PictureHeight then give
# (source « legacy window »); a run whose baseline names a full screen or the borderless flag is refused there (its client is
# not at 8, 31). client_width and client_height are the whole client's size, picture or not.
# render_width and render_height are the size the game draws at (baseline.json's Resolution- levels of its screen mode, else
# 1280x720): a window taller than the screen allows is cut by Windows (OBSERVED 2026-12-05, i144-vl-*-orig's client.json: a
# 1920x1080 window on the 1920x1080 ASUS got a 1936x1100 frame, its client 1920x1061; whether the game then draws 1080 rows
# squeezed into it or 1061 rows is not measured), so the client may be smaller than the render; a legacy run's client is taken
# the same way (the window's frame at most 20 rows taller than the screen, the picture's height; INFERRED from that one
# observation: the limit depends on the desktop, so a run made with another screen attached may not have been cut).
# Pairing two runs: refuse two different render sizes and any client smaller than its render (a cut window: the squeeze above
# not measured), then take the region both pictures hold (Make-I138HoldPairs.ps1).
$ErrorActionPreference='Stop'
$repo=Split-Path -Parent $PSScriptRoot
$folder=if(Test-Path -LiteralPath $Run -PathType Container){$Run}else{"$repo/evidence/I-0066/artifacts/$Run"}
if(-not (Test-Path -LiteralPath $folder -PathType Container)){ throw "no run folder $Run" }
$json=Join-Path $folder 'client.json';$start=Join-Path $folder 'client-start.json'
$base=Join-Path $folder 'baseline.json'
if(Test-Path -LiteralPath $start){ $cs=Get-Content -LiteralPath $start -Raw | ConvertFrom-Json
    if(Test-Path -LiteralPath $json){ $ce=Get-Content -LiteralPath $json -Raw | ConvertFrom-Json
        foreach($f in 'x','y','width','height'){ if($cs.client.$f -ne $ce.client.$f){ throw "$Run's client changed during the run (start $($cs.client | ConvertTo-Json -Compress), end $($ce.client | ConvertTo-Json -Compress)): its shots do not share one crop" } } }
    else{ $json=$start } }
if((Test-Path -LiteralPath $json) -and -not (Test-Path -LiteralPath $base)){ throw "$Run has no baseline.json: its render size is not known" }
$lv=@{}; if(Test-Path -LiteralPath $base){ $b=Get-Content -LiteralPath $base -Raw | ConvertFrom-Json
    foreach($kv in (([string]$b.graphics_levels) -split '[;\s]+')){ if($kv -match '^\s*([^=]+?)\s*=\s*(.*?)\s*$'){ $lv[$Matches[1]]=$Matches[2] } } }
$mode=if($lv.ContainsKey('ScreenMode')){$lv['ScreenMode']}else{'WINDOW'};$key=if($mode -eq 'WINDOW'){'Window'}else{'Full'}
$rw=if($lv.ContainsKey("Resolution-${key}ScreenWidth")){[int]$lv["Resolution-${key}ScreenWidth"]}else{1280}
$rh=if($lv.ContainsKey("Resolution-${key}ScreenHeight")){[int]$lv["Resolution-${key}ScreenHeight"]}else{720}
if(-not (Test-Path -LiteralPath $json)){
    if($Film){ throw "$Run has no client.json: its film's client is not known" }
    if($PictureWidth -le 8 -or $PictureHeight -le 31){ throw "$Run has no client.json: give -PictureWidth and -PictureHeight for the earlier window's crop" }
    if(-not (Test-Path -LiteralPath $base)){ throw "$Run has neither client.json nor baseline.json: its window is not known" }
    $args0=Join-Path $folder 'alphacast-args.json'
    if((Test-Path -LiteralPath $args0) -and (Get-Content -LiteralPath $args0 -Raw | ConvertFrom-Json).Borderless -eq $true){ throw "$Run ran with -Borderless without its client files: its client is not at 8, 31" }
    if(@(([string]$b.effect_flags) -split '[;,]' | ForEach-Object { $_.Trim() }) -contains 'borderless'){ throw "$Run ran borderless without a client.json: its client is not at 8, 31" }
    if($mode -ne 'WINDOW'){ throw "$Run ran in ScreenMode=$mode without a client.json: its client is not at 8, 31" }
    $cw=$rw;$ch=[Math]::Min($rh,$PictureHeight+20-39)
    return [pscustomobject][ordered]@{x=8;y=31;width=[Math]::Min($cw,$PictureWidth-8);height=[Math]::Min($ch,$PictureHeight-31);client_width=$cw;client_height=$ch;render_width=$rw;render_height=$rh;source='legacy window'} }
$c=Get-Content -LiteralPath $json -Raw | ConvertFrom-Json
if($Film){ $clock=Join-Path $folder "$([IO.Path]::GetFileNameWithoutExtension($Film)).clock.json"
    if(-not (Test-Path -LiteralPath $clock)){ throw "no $clock" }
    $f=Get-Content -LiteralPath $clock -Raw | ConvertFrom-Json
    if($null -eq $f.offset_x){ throw "$clock has no rectangle (a film before D-0337's recorder)" }
    $ox=[int]$f.offset_x;$oy=[int]$f.offset_y;$pw=[int]$f.width;$ph=[int]$f.height;$what="film $Film" }
else{ $ox=[int]$c.screen.x;$oy=[int]$c.screen.y;$pw=[int]$c.screen.width;$ph=[int]$c.screen.height;$what='shots' }
# The client in the picture's own coordinates, cut by the picture's edges.
$x0=[Math]::Max(0,[int]$c.client.x-$ox);$y0=[Math]::Max(0,[int]$c.client.y-$oy)
$x1=[Math]::Min($pw,[int]$c.client.x+[int]$c.client.width-$ox);$y1=[Math]::Min($ph,[int]$c.client.y+[int]$c.client.height-$oy)
if($x1 -le $x0 -or $y1 -le $y0){ throw "$Run's client lies outside its $what" }
# A client cut on its left or top would no longer start at its own top-left: pairs would not match.
if([int]$c.client.x -lt $ox -or [int]$c.client.y -lt $oy){ throw "$Run's client starts outside its $what (left or top cut)" }
[pscustomobject][ordered]@{x=$x0;y=$y0;width=$x1-$x0;height=$y1-$y0;client_width=[int]$c.client.width;client_height=[int]$c.client.height;render_width=$rw;render_height=$rh;source="$([IO.Path]::GetFileName($json)), $what"}
