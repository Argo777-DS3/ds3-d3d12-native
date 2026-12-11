[CmdletBinding()]
param(
    [string[]]$Params = @('Magic', 'BehaviorParam_PC', 'Bullet', 'SpEffectParam', 'SpEffectVfxParam', 'EquipParamGoods'),
    [Parameter(Mandatory = $true)][string]$Out          # a folder: writes <Param>.tsv, one row per param row, one column per field
)
# I-0145: dumps params of the DS3 regulation by field name, read-only: Data0.bdt decrypted in memory with the public regulation
# key (as I-0067's Get-ParamRows.ps1), each param read by SoulsFormats with the Paramdex DS3 definition of its type; the row
# names from Paramdex's Names/<Param>.txt where present. Writes only under $Out.
$ErrorActionPreference = 'Stop'
$game = 'C:\Program Files (x86)\Steam\steamapps\common\DARK SOULS III\Game'
$souls = 'C:\Users\User\Tools\DS3-Decompilation\third-party\dsmapstudio-1.11.1\SoulsFormats.dll'   # DSMapStudio 1.11.1's: PARAM and PARAMDEF (the 1.0.1 package has neither)
$dex = 'C:\Users\User\Tools\DS3-Decompilation\third-party\dsmapstudio-1.11.1\Assets\Paramdex\DS3'
Add-Type -Path $souls
Add-Type -AssemblyName System.Text.Encoding.CodePages -ErrorAction SilentlyContinue
[Text.Encoding]::RegisterProvider([Text.CodePagesEncodingProvider]::Instance)
$regPath = Join-Path $game 'Data0.bdt'
$raw = [IO.File]::ReadAllBytes($regPath)
$aes = [Security.Cryptography.Aes]::Create(); $aes.Mode = 'CBC'; $aes.Padding = 'None'
$aes.Key = [Text.Encoding]::ASCII.GetBytes('ds3#jn/8_7(rsY9pg55GFN7VFL#+3n/)'); $aes.IV = $raw[0..15]
$reg = [SoulsFormats.BND4]::Read($aes.CreateDecryptor().TransformFinalBlock($raw, 16, $raw.Length - 16))
$defs = @{}
foreach ($x in Get-ChildItem -LiteralPath (Join-Path $dex 'Defs') -Filter '*.xml') { $d = [SoulsFormats.PARAMDEF]::XmlDeserialize($x.FullName, $false); $defs[$d.ParamType] = $d }
New-Item -ItemType Directory -Force -Path $Out | Out-Null
foreach ($name in $Params) {
    $pf = @($reg.Files | Where-Object { $_.Name -like "*\$name.param" }); if ($pf.Count -ne 1) { throw "$name.param count $($pf.Count)" }
    $p = [SoulsFormats.PARAM]::Read($pf[0].Bytes)
    if (-not $defs.ContainsKey($p.ParamType)) { throw "$name : no definition for $($p.ParamType)" }
    $def = $defs[$p.ParamType]; if ($p.DetectedSize -ne $def.GetRowSize()) { throw "$name : definition $($p.ParamType) does not fit (row $($p.DetectedSize), definition $($def.GetRowSize()), version $($p.ParamdefDataVersion)/$($def.DataVersion))" }; $p.ApplyParamdef($def)   # the Paramdex definitions carry data version 0, the regulation 3: the size is the check
    $names = @{}; $nf = Join-Path $dex "Names\$name.txt"
    if (Test-Path -LiteralPath $nf) { foreach ($l in Get-Content -LiteralPath $nf -Encoding utf8) { if ($l -match '^(-?\d+) (.*)$') { $names[[int]$Matches[1]] = $Matches[2] } } }
    $fields = @($p.Rows[0].Cells | ForEach-Object { $_.Def.InternalName })
    $lines = New-Object System.Collections.Generic.List[string]
    $lines.Add((@('id', 'name') + $fields) -join "`t")
    foreach ($r in $p.Rows) { $nm = if ($names.ContainsKey($r.ID)) { $names[$r.ID] } else { '' }
        $lines.Add((@("$($r.ID)", $nm) + @($r.Cells | ForEach-Object { "$($_.Value)" })) -join "`t") }
    $lines | Set-Content -LiteralPath (Join-Path $Out "$name.tsv") -Encoding utf8
    "$name ($($p.ParamType)): rows=$($p.Rows.Count) fields=$($fields.Count)"
}
"Data0.bdt SHA-256 $((Get-FileHash -LiteralPath $regPath -Algorithm SHA256).Hash); SoulsFormats.dll SHA-256 $((Get-FileHash -LiteralPath $souls -Algorithm SHA256).Hash)"
