param($dir,$out)
$souls='C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
Add-Type -Path $souls
Add-Type -TypeDefinition (Get-Content -Raw "$PSScriptRoot\Obj.cs") -ReferencedAssemblies $souls,'System.Core','System.Drawing'
[Obj]::Run($dir,$out)
