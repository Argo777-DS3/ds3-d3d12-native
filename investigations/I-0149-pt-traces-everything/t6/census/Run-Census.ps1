# I-0149 T6's file census (t6/CENSUS-TRANSLUCENT.md): every material's GX items and COLOR1 statistics from the unpacked game
# (D-0340's copy), written to evidence/I-0149/artifacts/t6/census/materials.tsv (the final review's L7: the script's own folder
# and the evidence path, no session scratchpad).
param([string]$Out='C:/Users/User/Desktop/DS3_evidences/I-0149/artifacts/t6/census/materials.tsv')
$souls='C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
Add-Type -Path $souls
Add-Type -TypeDefinition (Get-Content -Raw "$PSScriptRoot\Census.cs") -ReferencedAssemblies $souls,'System.Core','System.Drawing'
$root='C:\Users\User\Tools\DS3-Decompilation\game-unpacked'
[Census]::Run($root,"$root\mtd\allmaterialbnd.mtdbnd.dcx",$Out)
