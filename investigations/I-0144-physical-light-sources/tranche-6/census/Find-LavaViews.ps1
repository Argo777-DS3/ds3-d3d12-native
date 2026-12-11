# I-0144 12.1 suite 11: viewpoints on the m38 lava planes; adapted from tools/Find-IndoorPoints.ps1 (read-only, unpacked copy).
# Windows PowerShell 5.1: powershell.exe -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File Find-LavaViews.ps1 -OutDir <new folder> -Log <file>
param([Parameter(Mandatory)][string]$OutDir, [Parameter(Mandatory)][string]$Log, [string]$Area = 'm38_00_00_00',
    [string]$Root = 'C:\Users\User\Tools\DS3-Decompilation\game-unpacked')
$ErrorActionPreference = 'Stop'
[Threading.Thread]::CurrentThread.CurrentCulture = [Globalization.CultureInfo]::InvariantCulture
$souls = 'C:\Users\User\.codex\tools\SoulsFormats-1.0.1\lib\net462\SoulsFormats.dll'
$held = [IO.File]::Open($souls, 'Open', 'Read', 'Read')
try {
    $sha = [Security.Cryptography.SHA256]::Create()
    if ((-join ($sha.ComputeHash($held) | ForEach-Object { $_.ToString('X2') })) -cne '19706BA6528982B83C6B6DD0DBE0ABDDF0E73CD51404F44A9D92CD27DEAF6735') { throw 'SoulsFormats mismatch' }
    Add-Type -Path $souls
    Add-Type -TypeDefinition (Get-Content -Raw -LiteralPath (Join-Path $PSScriptRoot 'Find-LavaViews.cs')) -ReferencedAssemblies $souls, 'System.Numerics.Vectors', 'System.Core', 'System.Numerics'
} finally { $held.Dispose() }
[LavaViews]::Run((Join-Path $Root "map\mapstudio\$Area.msb.dcx"), (Join-Path $Root "map\$Area"), $Area, $OutDir, $Log)
