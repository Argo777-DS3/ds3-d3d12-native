param($bnd,$flver,$mat)
$souls='C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
Add-Type -Path $souls
Add-Type -TypeDefinition (Get-Content -Raw "$PSScriptRoot\Dump.cs") -ReferencedAssemblies $souls,'System.Core','System.Drawing'
if($mat -eq ''){$mat=$null}
[Dump]::Run($bnd,$flver,$mat)
