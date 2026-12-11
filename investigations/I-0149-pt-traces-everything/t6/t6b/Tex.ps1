param($file)
$souls='C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
Add-Type -Path $souls
Add-Type -TypeDefinition (Get-Content -Raw "$PSScriptRoot\Tex.cs") -ReferencedAssemblies $souls,'System.Core','System.Drawing'
[Tex]::Run($file)
