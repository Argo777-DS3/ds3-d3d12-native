param([Parameter(Mandatory)][string]$Folder)
# D-0337 (Thomas, 2026-12-05: every native run in a borderless window, the original in its window measured on its client area):
# $true when a run folder's shots do not have the earlier window's layout (a 31-row title bar and an 8-column frame, the client at
# 8, 31): the run keeps client.json or client-start.json (Run-AlphaCast since D-0337), its alphacast-args.json says Borderless (the
# original unframed, which baseline.json does not show), or its baseline.json names the borderless flag or a screen mode other
# than WINDOW (a run that lost its client files: the game gone before the end, the window not found). A reader that crops the
# earlier layout refuses such a run; scripts/client_box.py is the same test for Python readers.
$ErrorActionPreference='Stop'
foreach($n in 'client.json','client-start.json'){ if(Test-Path -LiteralPath (Join-Path $Folder $n)){ return $true } }
$args0=Join-Path $Folder 'alphacast-args.json'
if((Test-Path -LiteralPath $args0) -and (Get-Content -LiteralPath $args0 -Raw | ConvertFrom-Json).Borderless -eq $true){ return $true }
$base=Join-Path $Folder 'baseline.json'
if(-not (Test-Path -LiteralPath $base)){ return $false }
$b=Get-Content -LiteralPath $base -Raw | ConvertFrom-Json
if(@(([string]$b.effect_flags) -split '[;,]' | ForEach-Object { $_.Trim() }) -contains 'borderless'){ return $true }
foreach($kv in (([string]$b.graphics_levels) -split '[;\s]+')){ if($kv -match '^ScreenMode=(.+)$' -and $Matches[1] -ne 'WINDOW'){ return $true } }
return $false
