[CmdletBinding()]
param([string]$Destination='D:\DS3-Backup',[switch]$NoEvidence,[switch]$Quiet)
# Thomas, 2026-10-23: a full copy of the project on the second SSD (the whole repository is too heavy for GitHub). Robocopy mirrors
# the `DS3 Decompilation` folder, `.git` and the worktrees included, to <Destination>\DS3 Decompilation, then the Evidence Store
# (`DS3_evidences`, outside Git, reached in the repository only through the `evidence` junctions) to <Destination>\DS3_evidences
# unless -NoEvidence. The source is only read: /MIR deletes only what the copy holds and the source no longer has. Junctions are
# not followed (/XJ), so the store is copied once and never through a worktree. Started by the desktop shortcut in a hidden
# window; the log goes to <Destination>\ds3-backup-logs (the last twenty of its own kept) and a message box says how it ended
# unless -Quiet. I-0155 (the public copy's security sweep): /MIR deletes in its destination, so each copy folder carries this
# script's marker (.ds3-backup-owner, its first line below), written through a temporary file and a rename before the folder's
# first copy and kept by the copy (/XF); a folder of the same name without a valid marker stops the run before anything is
# written (a stranger's, one the user made, or a copy made by this script before I-0155, renamed or deleted by hand first),
# unless it holds nothing but files of the marker's own names, empty or a beginning of its line (a run stopped while writing it).
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
# From a worktree (.claude\worktrees\<name>\tools) the copy is still of the main folder.
if($root -match '^(.*)\\\.claude\\worktrees\\[^\\]+$'){$root=$Matches[1]}
$evidence=Join-Path (Split-Path -Parent $root) 'DS3_evidences'
function Done([string]$text,[bool]$ok){
  if($log){try{Add-Content -LiteralPath $log -Value "`r`n$(Get-Date -Format s) $text"}catch{}}   # best effort: the message comes first
  Write-Output $text   # also with -Quiet (a refusal before the log has no other trace)
  if($mutex){try{$mutex.ReleaseMutex()}catch{}}
  if(-not $Quiet){Add-Type -AssemblyName System.Windows.Forms
    [void][System.Windows.Forms.MessageBox]::Show($text,'Sauvegarde DS3',0,$(if($ok){64}else{16}))}
  exit $(if($ok){0}else{1})}
$log=$null;$mutex=$null
$dest=try{[IO.Path]::GetFullPath($Destination)}catch{Done "La destination « $Destination » n'est pas un chemin valide : rien n'est copié." $false}
if($dest -notmatch '^[A-Za-z]:\\'){Done "La destination $dest n'a pas de lettre de lecteur : rien n'est copié." $false}
if(-not (Test-Path -LiteralPath (Split-Path -Qualifier $dest))){Done "Le disque $(Split-Path -Qualifier $dest) est introuvable : rien n'est copié." $false}
foreach($s in @($root,$evidence,'D:\DS3_evidences')){if($dest.TrimEnd('\').StartsWith($s.TrimEnd('\'),[StringComparison]::OrdinalIgnoreCase) -or
  $s.TrimEnd('\').StartsWith($dest.TrimEnd('\'),[StringComparison]::OrdinalIgnoreCase)){Done "La destination $dest recouvre la source $s : rien n'est copié." $false}}
$free_mutex=try{$mutex=[Threading.Mutex]::new($false,'Global\DS3-Backup-Repo');$mutex.WaitOne(0)}
  catch [Threading.AbandonedMutexException]{$true}   # a killed run's: now ours
  catch{Done "Le verrou de la sauvegarde n'a pas pu être pris ($($_.Exception.Message)) : rien n'est copié." $false}
if(-not $free_mutex){Done 'Une sauvegarde tourne déjà.' $false}
$pairs=@(,@($root,(Join-Path $dest 'DS3 Decompilation')))
if(-not $NoEvidence -and (Test-Path -LiteralPath $evidence)){$pairs+=,@($evidence,(Join-Path $dest 'DS3_evidences'))}
# D-0345: the run folders made on D: are junctions in the store (skipped by /XJ): their D: folder is copied as its own pair,
# without the raw frames (disposable after 2 days). With the default destination D:\DS3-Backup this copy sits on the same disk as
# its source: it guards against a deletion, not against D: failing.
if(-not $NoEvidence -and (Test-Path -LiteralPath 'D:\DS3_evidences')){$pairs+=,@('D:\DS3_evidences',(Join-Path $dest 'DS3_evidences-D'),'raw')}
# The marker's check, for every folder this run mirrors into and its logs folder (old logs are deleted there), before anything is
# written at the destination.
$owner='.ds3-backup-owner';$ownerLine='DS3 Rekindled Backup-Repo.ps1: a mirror of this script (robocopy /MIR deletes here what its source lacks)'
$logs=Join-Path $dest 'ds3-backup-logs'
# A folder holding nothing but files named as the marker or its temporary file, each empty or a beginning of the marker's line
# (a run stopped between making the folder and finishing its marker), is this script's: nothing in it for /MIR to delete.
function Test-Owned([string]$folder){$mark=Join-Path $folder $owner
  if((Test-Path -LiteralPath $mark -PathType Leaf) -and (Get-Content -LiteralPath $mark -TotalCount 1) -ceq $ownerLine){return $true}
  foreach($entry in @(Get-ChildItem -LiteralPath $folder -Force)){
    if($entry.PSIsContainer -or $entry.Name -notin @($owner,"$owner.tmp")){return $false}
    $text=[IO.File]::ReadAllText($entry.FullName).TrimEnd("`r","`n");if(-not $ownerLine.StartsWith($text,[StringComparison]::Ordinal)){return $false}}
  return $true}
# The check again just before the marking, on the folder as it is: the window for someone else's folder narrowed, not closed
# (an empty folder made in it would be taken as this script's, as an empty folder of the same name before the run is).
function Write-Owner([string]$folder){$mark=Join-Path $folder $owner
  if(-not (Test-Owned $folder)){throw "$folder a changé depuis la vérification et n'est pas à cette sauvegarde ; relance pour le détail"}
  if((Test-Path -LiteralPath $mark -PathType Leaf) -and (Get-Content -LiteralPath $mark -TotalCount 1) -ceq $ownerLine){return}
  Set-Content -LiteralPath "$mark.tmp" -Value $ownerLine;Move-Item -LiteralPath "$mark.tmp" -Destination $mark -Force}
foreach($p in @($pairs)+,@($null,$logs)){if(Test-Path -LiteralPath $p[1]){
  $owned=try{Test-Owned $p[1]}catch{Done "$($p[1]) n'a pas pu être lu ($($_.Exception.Message)) : rien n'est copié." $false}
  if(-not $owned){
    Done "$($p[1]) existe sans un marqueur $owner valide de cette sauvegarde (le dossier d'un autre, ou une copie faite par ce script avant I-0155) : rien n'est copié, pour ne rien y effacer. Choisis une autre destination (-Destination), ou renomme ce dossier ; une ancienne copie faite par ce script peut aussi être supprimée." $false}}}
# The markers first, so that a run stopped midway leaves folders the next run recognises.
try{New-Item -ItemType Directory -Force -Path $logs | Out-Null;Write-Owner $logs
  foreach($p in $pairs){New-Item -ItemType Directory -Force -Path $p[1] | Out-Null;Write-Owner $p[1]}}
catch{Done "Le marqueur $owner n'a pas pu être écrit dans $dest ($($_.Exception.Message)) : rien n'est copié ; relance plus tard." $false}
try{   # any failure from here (a disk unplugged, a log held open) ends through Done, with its message
$log=Join-Path $logs "ds3-backup-$(Get-Date -Format yyyyMMdd-HHmmss).log"
Get-ChildItem -LiteralPath $logs -Filter 'ds3-backup-*.log' | Sort-Object Name -Descending | Select-Object -Skip 19 | Remove-Item -Force -ErrorAction Continue   # a locked old log never stops the copy
Set-Content -LiteralPath $log -Value "$(Get-Date -Format s) source $root -> $dest"
if(Get-Process git -ErrorAction SilentlyContinue){Add-Content -LiteralPath $log -Value 'Note: a git process was running at the start.'}
$codes=@()
foreach($p in $pairs){
  # /MIR the copy follows the source; /XJ junctions not followed; /COPY:DAT /DCOPY:DAT data, attributes, times; /R:2 /W:2 a
  # locked file is retried briefly then skipped (counted as failed in the log); /MT:8 eight copy threads; the file lists stay
  # out of the log (/NFL /NDL), the summary and the errors stay in it.
  $xf=@('/XF',$owner)+$(if($p.Count -gt 2){ @('*.rgba','*.rgba16f','*.rgba8','*.rgba32f','*.r11g11b10','*.r10g10b10a2','*.rg16f','*.r8','*.r16','*.r32','*.raw') }else{ @() })   # the marker never copied nor purged
  & robocopy $p[0] $p[1] /MIR /XJ /COPY:DAT /DCOPY:DAT /R:2 /W:2 /MT:8 /NP /NFL /NDL @xf "/UNILOG+:$log" | Out-Null
  $codes+=$LASTEXITCODE}
$failed=@($codes | Where-Object {$_ -ge 8}).Count
$size=[math]::Round(((Get-ChildItem -LiteralPath @($pairs | ForEach-Object { $_[1] }) -Recurse -File -Force -ErrorAction SilentlyContinue | Measure-Object Length -Sum).Sum)/1GB,1)
$free=[math]::Round((Get-PSDrive ($dest.Substring(0,1))).Free/1GB)
Set-Content -LiteralPath (Join-Path $logs 'ds3-last-backup.txt') -Value "$(Get-Date -Format s) robocopy $($codes -join ',') ; $size Go copiés ; $free Go libres"
}catch{Done ("La sauvegarde s'est arrêtée : $($_.Exception.Message)"+$(if($codes){" (codes robocopy $($codes -join ', '))"}else{''})+$(if($log -and (Test-Path -LiteralPath $log)){" ; voir $log."}else{'.'})) $false}
if($failed){Done "Sauvegarde incomplète (codes robocopy $($codes -join ', ')) : voir $log" $false}
Done "Sauvegarde terminée : $size Go dans $dest, $free Go libres sur le disque." $true
