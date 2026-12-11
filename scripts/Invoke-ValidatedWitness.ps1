[CmdletBinding()]
param(
    # D-0314 (Thomas, 2026-11-27): the witnesses of the code Thomas validated in play, one entry per VALIDATED mark's key
    # (scripts/Test-ValidatedMarks.ps1 -List names the marks). Each entry runs its live witness (an announced run, WORKFLOW
    # « Live game rule »: offline, restored by hash) and prints the measured value to compare with the one the mark records.
    # -MeasureOnly <run name> measures a run already made, without launching the game.
    [Parameter(Mandatory)][string]$Key,
    [ValidatePattern('^[a-z0-9-]+$')][string]$RunName = '',
    [string]$BuildFolder = '',
    [ValidatePattern('^[a-z0-9-]*$')][string]$MeasureOnly = ''
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$artifacts = Join-Path $repo 'evidence/I-0066/artifacts'
$zoneWalk = Join-Path $repo 'investigations/I-0066-independent-native-startup/Run-ZoneWalk.ps1'

function Find-Ffmpeg {
    $ff = (Get-Command ffmpeg -ErrorAction SilentlyContinue).Source
    if (-not $ff) { $ff = Get-ChildItem "$env:LOCALAPPDATA/Microsoft/WinGet/Packages/Gyan.FFmpeg_*/ffmpeg-*/bin/ffmpeg.exe" -ErrorAction SilentlyContinue | Select-Object -First 1 -ExpandProperty FullName }
    if (-not $ff) { throw 'ffmpeg not found' }
    return $ff
}
# The mean luma (ffmpeg signalstats YAVG, 0-255, full range on the walk pictures) of a rectangle of a picture.
function Measure-CropLuma([string]$Picture, [int]$Width, [int]$Height, [int]$X, [int]$Y) {
    if (-not (Test-Path -LiteralPath $Picture)) { throw "missing picture $Picture" }
    $out = & (Find-Ffmpeg) -hide_banner -loglevel info -i $Picture -vf "crop=${Width}:${Height}:${X}:${Y},signalstats,metadata=print:key=lavfi.signalstats.YAVG" -f null - 2>&1
    $value = ($out | Select-String -Pattern 'YAVG=([0-9.]+)' | Select-Object -First 1).Matches.Groups[1].Value
    if (-not $value) { throw "no YAVG measured on $Picture" }
    return [math]::Round([double]$value, 1)
}

$witnesses = @{
    # I-0113 gap 2 (validated 2026-10-31), re-fixed by I-0140 tranche 45: Eta at Firelink Shrine (its hash-checked m40 save),
    # teleported beside the Shrine Handmaid's chair, six looks of -300; the chair's crop 70x150 at (483,420) of walk-5.png.
    # Reference values (evidence/I-0140/t44/chair-bisect-yavg.txt): the fix 39.1 (i140-chair7-e3b), the original's walk-6 43.2 (its
    # walk-5 41.9), white 79 to 86. The picture flags move the crop by about 1 (build-6: 45.0 without, 46.1 with). The band says
    # what « dark » is: 30 to 50, the white state 79 and over.
    'I-0113 gap 2' = @{
        Run = {
            param($Name, $Build)
            & $zoneWalk -RunName $Name -BootstrapMode Native -BuildFolder $Build `
                -TestSave 'C:\Users\User\.ds3-i0039-backups\shebang-zones-eta-m40-20261014-095203\DS30000.sl2' `
                -TestSaveSha256 '1E905EF8842655C605E175F574BCA5D2B46D1011E8E473142E1577A09FE24EB4' `
                -Seconds 110 -SettleSeconds 20 -Teleport '254.8 -54.5 604.7 90' `
                -Look '-300,0;-300,0;-300,0;-300,0;-300,0;-300,0' -Shots 1 -EffectFlags 'test-no-ai,rt-scene,world-pictures,gbuffer-pictures'
        }
        Measure = { param($Folder) Measure-CropLuma (Join-Path $Folder 'walk-5.png') 70 150 483 420 }
        Name = 'chair_yavg'; Mark = 39.1; Low = 30; High = 50
    }
}

if (-not $witnesses.ContainsKey($Key)) { throw "no witness for '$Key'; known: $($witnesses.Keys -join ', ')" }
$entry = $witnesses[$Key]
# The value against the entry's band: PASS inside it, FAIL (exit 1) outside, with the mark's own value beside it.
function Write-Verdict([string]$Folder) {
    $value = & $entry.Measure $Folder
    $inside = $value -ge $entry.Low -and $value -le $entry.High
    Write-Output ([string]::Format([cultureinfo]::InvariantCulture, "{0}={1} (mark {2}, band {3} to {4}): {5}", $entry.Name, $value, $entry.Mark, $entry.Low, $entry.High, $(if ($inside) { 'PASS' } else { 'FAIL' })))
    if (-not $inside) { exit 1 }
}
if ($MeasureOnly) { Write-Verdict (Join-Path $artifacts $MeasureOnly); exit 0 }
if (-not $RunName -or -not $BuildFolder) { throw '-RunName and -BuildFolder are needed to run a witness (or -MeasureOnly <run>)' }
& $entry.Run $RunName $BuildFolder
Write-Verdict (Join-Path $artifacts $RunName)
