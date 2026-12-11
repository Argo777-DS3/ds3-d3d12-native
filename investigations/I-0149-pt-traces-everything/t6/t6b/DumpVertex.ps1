param($List,$Out)
$fxc='C:\Program Files (x86)\Windows Kits\10\bin\10.0.28000.0\x64\fxc.exe'
$src='C:\Users\User\.codex\I0063-cache\programs'
foreach($n in Get-Content $List){ if(!$n){continue}; & $fxc /nologo /dumpbin /Fc (Join-Path $Out ($n+'.asm')) (Join-Path $src $n) *> $null }
'done' 
