[CmdletBinding()]
param(
    [string]$EffectsDir = 'C:\Users\User\.codex\I0033-assets\effects',   # <bank>\f<id>.fxr, extracted read-only
    [Parameter(Mandatory = $true)][string]$Out                              # a folder: writes fxr-models.tsv, fxr-lights.tsv, fxr-refs.tsv
)
# I-0145: every FXR's model draws (action 605) and effect lights (action 609), read with I-0068's FxrDump (raw dump).
# fxr-models.tsv: bank, fxr, model id (F1[1], the s<id>.flver of the bank's resource binder), blendMode (F1[6]: 1 Source,
# 2 Normal, 3 Multiply, 4 Add, 5 Subtract; 0 and 7 « seemingly identical to Add? » in the schema), bloomColor (F2[5..8]), rgbMultiplier (P2.0 as dumped).
# fxr-lights.tsv: bank, fxr, the 609 count, the first light's diffuseColor (P1.0) and radius (P1.2) as dumped.
# fxr-refs.tsv: bank, fxr, the FXR an action 132 (SFXReference, in a Proxy node 2001) draws inside it. Read-only.
$ErrorActionPreference = 'Stop'
$dumpCs = Join-Path (Split-Path -Parent $PSScriptRoot) 'I-0068-static-yebis-ffx-lights-spec\FxrDump.cs'
if (-not ('FxrDump' -as [type])) { Add-Type -Path $dumpCs }
function Get-Val([string]$v) { if ($v -match '^f(-?[\d.eE+-]+)\|') { return $Matches[1] }; if ($v -match '^i(-?\d+)$') { return $Matches[1] }; return $v }
$models = New-Object System.Collections.Generic.List[string]; $lights = New-Object System.Collections.Generic.List[string]; $refs = New-Object System.Collections.Generic.List[string]
$nFxr = 0; $errors = 0
foreach ($bankDir in Get-ChildItem -LiteralPath $EffectsDir -Directory) {
    $bank = $bankDir.Name -replace '^frpg_sfxbnd_', '' -replace '_effect$', ''
    foreach ($f in Get-ChildItem -LiteralPath $bankDir.FullName -Filter '*.fxr') {
        $nFxr++; $id = [int]($f.BaseName -replace '^f', '')
        try { $lines = [FxrDump]::Dump([IO.File]::ReadAllBytes($f.FullName)) -split "`r?`n" } catch { $errors++; continue }
        $n = $lines.Count; $lightCount = 0; $firstLight = $null
        for ($i = 0; $i -lt $n; $i++) {
            if ($lines[$i] -match '^\s*ACTION 132 ') {   # SFXReference (the Proxy node 2001's): F1[0] the FXR it draws
                if ($i + 1 -lt $n -and $lines[$i + 1].Trim() -match '^F1 \[(.*)\]$') { $refs.Add("$bank`t$id`t$(Get-Val (($Matches[1] -split ', ')[0]))") }
                continue }
            if ($lines[$i] -notmatch '^\s*ACTION (605|609) ') { continue }
            $t = [int]$Matches[1]; $f1 = @(); $f2 = @(); $p = @{}
            for ($j = $i + 1; $j -lt $n -and $lines[$j] -notmatch '^\s*(NODE|CONFIG|ACTION) '; $j++) {
                $l = $lines[$j].Trim()
                if ($l -match '^F1 \[(.*)\]$') { $f1 = $Matches[1] -split ', ' }
                elseif ($l -match '^F2 \[(.*)\]$') { $f2 = $Matches[1] -split ', ' }
                elseif ($l -match '^(P[12]\.\d+) (.*)$') { $p[$Matches[1]] = $Matches[2] }
            }
            if ($t -eq 605) {
                $bloom = if ($f2.Count -ge 9) { ($f2[5..8] | ForEach-Object { Get-Val $_ }) -join ',' } else { '' }
                $rgb = if ($p.ContainsKey('P2.0')) { $p['P2.0'] } else { 'one' }
                $models.Add("$bank`t$id`t$(Get-Val $f1[1])`t$(Get-Val $f1[6])`t$bloom`t$rgb")
            } else {
                $lightCount++
                if (-not $firstLight) { $firstLight = "$(if ($p.ContainsKey('P1.0')) { $p['P1.0'] } else { '' })`t$(if ($p.ContainsKey('P1.2')) { $p['P1.2'] } else { '' })" }
            }
        }
        if ($lightCount) { $lights.Add("$bank`t$id`t$lightCount`t$firstLight") }
    }
}
New-Item -ItemType Directory -Force -Path $Out | Out-Null
@("bank`tfxr`tmodel`tblend`tbloom`trgbMultiplier") + $models | Set-Content -LiteralPath (Join-Path $Out 'fxr-models.tsv') -Encoding utf8
@("bank`tfxr`tlights`tdiffuse`tradius") + $lights | Set-Content -LiteralPath (Join-Path $Out 'fxr-lights.tsv') -Encoding utf8
@("bank`tfxr`tref") + $refs | Set-Content -LiteralPath (Join-Path $Out 'fxr-refs.tsv') -Encoding utf8
"fxrs=$nFxr errors=$errors model_draws=$($models.Count) fxrs_with_lights=$($lights.Count) references=$($refs.Count) -> $Out"
