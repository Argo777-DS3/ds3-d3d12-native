# Disk guard (Thomas, 2026-12-08, D-0345): the leftover temporary files of the runs. From 2026-11-30 to 2026-12-08 each run left
# one %TEMP%\DL<hex>.tmp of 10 MiB filled with zeros (1,564 files, 15.3 GB, the count equal each day to the runs' folders);
# very likely the game's (DarkSoulsIII.exe imports GetTempFileNameW), kept when the runner stops its process: plausible, not proven.
# Deletes only a file of the user's TEMP folder named DL<hex>.tmp, exactly 10,485,760 bytes long and all zero bytes (read whole
# before deleting), and never while Dark Souls III runs. -SinceUtc keeps to the files created at or after that time (a run's own,
# Run-StartupTrace.ps1 once its game is gone); without it every such file older than -MinAgeMinutes (10) goes (Clear-DiskCache.ps1).
# Without -Apply it only counts. Writes one line: « <Deleted|Dry run, would delete> game temp files: <n>, <GB> GB ».
param([switch]$Apply,[Nullable[datetime]]$SinceUtc=$null,[int]$MinAgeMinutes=10)
$Folder=[IO.Path]::GetTempPath()   # the user's TEMP only
$ErrorActionPreference='Stop'
if(Get-Process DarkSoulsIII -ErrorAction SilentlyContinue){ Write-Output 'Game temp files: Dark Souls III runs, nothing done'; return }
$size=10485760; $limit=[DateTime]::UtcNow.AddMinutes(-$MinAgeMinutes); $zeros=[byte[]]::new($size)
$n=0;$bytes=0;$failed=0
foreach($f in [IO.DirectoryInfo]::new($Folder).EnumerateFiles('DL*.tmp',[IO.SearchOption]::TopDirectoryOnly)){
    if($f.Name -notmatch '^DL[0-9A-Fa-f]{1,8}\.tmp$' -or $f.Length -ne $size){continue}
    if($null -ne $SinceUtc){ if($f.CreationTimeUtc -lt ([datetime]$SinceUtc).ToUniversalTime()){continue} }
    elseif($f.LastWriteTimeUtc -ge $limit){continue}
    try{
        $data=[IO.File]::ReadAllBytes($f.FullName)
        if(-not [Linq.Enumerable]::SequenceEqual($data,$zeros)){continue}
    }catch{ $failed++; continue }
    if($Apply){ try{ [IO.File]::Delete($f.FullName) }catch{ $failed++; continue } }
    $n++; $bytes+=$size }
Write-Output ("{0} game temp files: {1}, {2:N1} GB{3}" -f $(if($Apply){'Deleted'}else{'Dry run, would delete'}),$n,($bytes/1GB),$(if($failed){"; $failed unreadable or locked, left"}else{''}))
