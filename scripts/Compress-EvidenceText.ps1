# Disk guard (Thomas, 2026-12-08, D-0345: « Et tu peux compresser les journaux »): NTFS-compresses the evidence store's text
# files (run journals and logs) in place with compact.exe. Transparent to every reader: same path, same name, same bytes read
# (unlike the 2026-11-17 gzip, which renamed the journals and broke builds); undone by `compact /u`. Only files with a text
# extension (.jsonl .json .txt .csv .log .tsv .h), of at least 64 KiB, not written for -MinAgeHours (24), not already compressed,
# under the store (C:/Users/User/Desktop/DS3_evidences) and D:/DS3_evidences; folders are not marked (files added later stay
# plain). Never while Dark Souls III or a compiler runs (checked before each batch). Without -Apply it only counts.
param([switch]$Apply,[int]$MinAgeHours=24,[int]$Batch=40)
$ErrorActionPreference='Stop'
[Diagnostics.Process]::GetCurrentProcess().PriorityClass='Idle'
$roots=@('C:\Users\User\Desktop\DS3_evidences','D:\DS3_evidences') | Where-Object { Test-Path -LiteralPath $_ }
$ext='.jsonl','.json','.txt','.csv','.log','.tsv','.h'
function Busy{ [bool](Get-Process DarkSoulsIII,cl,link -ErrorAction SilentlyContinue) }
if(Busy){throw 'Dark Souls III or a compiler is running: nothing done'}
$limit=(Get-Date).AddHours(-$MinAgeHours)
$opt=[IO.EnumerationOptions]::new();$opt.RecurseSubdirectories=$true;$opt.IgnoreInaccessible=$true;$opt.AttributesToSkip=[IO.FileAttributes]::ReparsePoint
$todo=[Collections.Generic.List[IO.FileInfo]]::new()
foreach($r in $roots){ foreach($f in [IO.DirectoryInfo]::new($r).EnumerateFiles('*',$opt)){
    if($ext -notcontains $f.Extension.ToLowerInvariant() -or $f.Length -lt 64KB -or $f.LastWriteTime -ge $limit){continue}
    if($f.Attributes -band [IO.FileAttributes]::Compressed){continue}
    $todo.Add($f) } }
$bytes=($todo | Measure-Object Length -Sum).Sum
$freeBefore=[IO.DriveInfo]::new('C:\').AvailableFreeSpace
if(-not $Apply){ Write-Output ("Dry run: {0} text files, {1:N1} GB to compress" -f $todo.Count,($bytes/1GB)); return }
$done=0;$failed=0;$stopped=$false
for($i=0;$i -lt $todo.Count;$i+=$Batch){
    if(Busy){$stopped=$true;break}
    $paths=@($todo[$i..([Math]::Min($i+$Batch,$todo.Count)-1)] | ForEach-Object { $_.FullName })
    & compact.exe /c /q /i @paths | Out-Null   # its exit code stays 0 when a file fails: each file is checked afterwards
    foreach($p in $paths){ $fi=[IO.FileInfo]::new($p); if($fi.Exists -and ($fi.Attributes -band [IO.FileAttributes]::Compressed)){$done++}else{$failed++} } }
$freeAfter=[IO.DriveInfo]::new('C:\').AvailableFreeSpace
Write-Output ("{0}: {1} of {2} text files ({3:N1} GB) compressed{4}; C: free {5:N1} -> {6:N1} GB" -f
    $(if($stopped){'Stopped (game or compiler started)'}else{'Done'}),$done,$todo.Count,($bytes/1GB),
    $(if($failed){", $failed not compressed (locked or vanished)"}else{''}),($freeBefore/1GB),($freeAfter/1GB))
