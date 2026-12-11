# Make-I149T4Sheet.ps1 - before/after sheets of the I-0149 T4 (dielectrics) live runs.
# Reads  evidence/I-0066/artifacts/<Prefix>r<Repeat>-<arm>-<View>*/ : teleported.png and after-<i>-<s>.png
#        (i = look 1..6; s=2 the settled shot, s=1 when s=2 is missing).
# Writes <Out>/<Prefix>-<View>-sheet.png (one row per arm, columns teleported + looks 1..6, captions, headers;
#        a missing tile is dark grey with "absent") and, with -Crop 'x,y,w,h' and -Look k,
#        <Out>/<Prefix>-<View>-crop-<k>.png (the same region of look k from every arm, side by side, full size).
# Refuses (throws) when no arm folder exists; when a name matches several runs it takes the one with most after-*.png.
# Never launches the game and writes nothing outside -Out.
param(
    [Parameter(Mandatory)][string]$Prefix,
    [Parameter(Mandatory)][string]$View,
    [int]$Repeat = 1,
    [string[]]$Arms = @('base', 'ptnodiel', 'pt'),
    [Parameter(Mandatory)][string]$Out,
    [double]$Scale = 0.4,
    [hashtable]$Labels = @{ base = 'PT actuel'; ptnodiel = 'PT sans dielectriques (avant)'; pt = 'PT avec dielectriques (apres)' },
    [string]$Crop,
    [int]$Look = 0,
    [string]$Artifacts = (Join-Path $PSScriptRoot '../../evidence/I-0066/artifacts')
)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$Artifacts = [IO.Path]::GetFullPath($Artifacts)
New-Item -ItemType Directory -Force $Out | Out-Null

# Find each arm's folder.
$runs = foreach ($a in $Arms) {
    $stem = "${Prefix}r${Repeat}-${a}-${View}"
    $c = @(Get-ChildItem $Artifacts -Directory -ErrorAction SilentlyContinue |
        Where-Object { $_.Name -eq $stem -or $_.Name.StartsWith("$stem-") })
    $pick = $null
    if ($c.Count -gt 0) {
        $pick = $c | Sort-Object { @(Get-ChildItem $_.FullName -Filter 'after-*.png' -ErrorAction SilentlyContinue).Count } -Descending | Select-Object -First 1
        if ($c.Count -gt 1) { Write-Host "arm '$a': $($c.Count) runs match, picked $($pick.Name) (most after-*.png)" }
    }
    $files = @($null) * 7
    if ($pick) {
        $t = Join-Path $pick.FullName 'teleported.png'
        if (Test-Path $t) { $files[0] = $t }
        foreach ($i in 1..6) {
            foreach ($s in 2, 1) {
                $f = Join-Path $pick.FullName "after-$i-$s.png"
                if (Test-Path $f) { $files[$i] = $f; break }
            }
        }
    }
    [pscustomobject]@{ Arm = $a; Run = $(if ($pick) { $pick.Name } else { '(no folder)' }); Files = $files }
}
if (-not ($runs | Where-Object { $_.Run -ne '(no folder)' })) { throw "no run folder found for ${Prefix}r${Repeat}-<arm>-${View} in $Artifacts" }

function New-Caption($g, $text, $x, $y, $font, $brush) { $g.DrawString($text, $font, $brush, [single]$x, [single]$y) }

# Tile size from the first picture found.
$first = $runs.Files | Where-Object { $_ } | Select-Object -First 1
$sw = 1920; $sh = 1080
if ($first) { $im = [Drawing.Image]::FromFile($first); $sw = $im.Width; $sh = $im.Height; $im.Dispose() }
$tw = [int]($sw * $Scale); $th = [int]($sh * $Scale)
$capH = 24; $hdrH = 22; $pad = 4
$W = 7 * ($tw + $pad) + $pad; $H = $hdrH + $runs.Count * ($capH + $th + $pad) + $pad
$font = New-Object Drawing.Font('Consolas', 11); $white = [Drawing.Brushes]::White; $grey = New-Object Drawing.SolidBrush ([Drawing.Color]::FromArgb(60, 60, 60))
$bmp = New-Object Drawing.Bitmap $W, $H
$g = [Drawing.Graphics]::FromImage($bmp)
try {
    $g.Clear([Drawing.Color]::Black); $g.InterpolationMode = 'HighQualityBicubic'
    $names = 'teleported', 'look 1', 'look 2', 'look 3', 'look 4', 'look 5', 'look 6'
    foreach ($c in 0..6) { New-Caption $g $names[$c] ($pad + $c * ($tw + $pad)) 3 $font $white }
    $y = $hdrH
    foreach ($r in $runs) {
        $cap = if ($Labels.ContainsKey($r.Arm)) { $Labels[$r.Arm] } else { $r.Arm }
        New-Caption $g "$cap  [$($r.Run)]" $pad ($y + 4) $font $white
        $y += $capH
        foreach ($c in 0..6) {
            $x = $pad + $c * ($tw + $pad)
            if ($r.Files[$c]) {
                $im = [Drawing.Image]::FromFile($r.Files[$c])
                try { $g.DrawImage($im, $x, $y, $tw, $th) } finally { $im.Dispose() }
            } else {
                $g.FillRectangle($grey, $x, $y, $tw, $th); New-Caption $g 'absent' ($x + 8) ($y + 8) $font $white
            }
        }
        $y += $th + $pad
    }
    $sheet = Join-Path $Out "$Prefix-$View-sheet.png"; $bmp.Save($sheet, [Drawing.Imaging.ImageFormat]::Png); Write-Host "wrote $sheet ($W x $H)"
} finally { $g.Dispose(); $bmp.Dispose() }

if ($Crop -and $Look -ge 1 -and $Look -le 6) {
    $v = [int[]]($Crop -split ','); $cx, $cy, $cw, $ch = $v
    $bmp = New-Object Drawing.Bitmap ($runs.Count * ($cw + $pad) + $pad), ($capH + $ch + $pad)
    $g = [Drawing.Graphics]::FromImage($bmp)
    try {
        $g.Clear([Drawing.Color]::Black); $k = 0
        foreach ($r in $runs) {
            $x = $pad + $k * ($cw + $pad); $k++
            $cap = if ($Labels.ContainsKey($r.Arm)) { $Labels[$r.Arm] } else { $r.Arm }
            New-Caption $g "$cap (look $Look)" $x 4 $font $white
            if ($r.Files[$Look]) {
                $im = [Drawing.Image]::FromFile($r.Files[$Look])
                try { $g.DrawImage($im, [Drawing.Rectangle]::new($x, $capH, $cw, $ch), [Drawing.Rectangle]::new($cx, $cy, $cw, $ch), 'Pixel') } finally { $im.Dispose() }
            } else { $g.FillRectangle($grey, $x, $capH, $cw, $ch); New-Caption $g 'absent' ($x + 8) ($capH + 8) $font $white }
        }
        $cf = Join-Path $Out "$Prefix-$View-crop-$Look.png"; $bmp.Save($cf, [Drawing.Imaging.ImageFormat]::Png); Write-Host "wrote $cf"
    } finally { $g.Dispose(); $bmp.Dispose() }
}
