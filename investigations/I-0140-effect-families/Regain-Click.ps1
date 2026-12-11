# I-0140 tranche 44 (Thomas, 2026-11-25: back from the desktop, the click that gives the game its window back read as a game input):
# a companion of a Run-AlphaCast run. Once -AfterFile exists (the run's last still before its hold), then -DelaySeconds, -Cycles times: one left click on the desktop beside the game's window (the game left
# visible, as when Thomas goes to the desktop; a hidden process may not take the foreground by SetForegroundWindow, i140-t44w), -AwaySeconds, then one left click on the game window's client centre, which
# brings the window back; whole-screen stills (Pilot-Game's shot) -ShotsMs after the click (the stamina bar shows an attack). The
# click is sent only when the window under the point is DarkSoulsIII's. Started hidden by its caller; writes its own log.
param([int]$DelaySeconds=150,[int]$Cycles=3,[int]$AwaySeconds=4,[int]$BetweenSeconds=8,[Parameter(Mandatory)][string]$Log,
    [Parameter(Mandatory)][string]$ShotDir,[string]$ShotsMs='250,700,1500',   # a string, split here (one argument from any caller)
    [string]$AfterFile='',[int]$AfterFileWaitSeconds=420)   # the fourth step review's H1: the cycles start once the run writes this file (its steps done)
$ErrorActionPreference='Stop'
function Note($t){Add-Content -LiteralPath $Log -Value "$(Get-Date -Format HH:mm:ss.fff) $t"}
try{
New-Item -ItemType Directory -Force -Path ([IO.Path]::GetDirectoryName([IO.Path]::GetFullPath($Log))),$ShotDir|Out-Null   # the second and third step reviews' L7: every failure logged
$shots=@($ShotsMs -split ',' | ForEach-Object { [int]$_ })
$pilot=Join-Path (Split-Path -Parent $PSScriptRoot) 'I-0066-independent-native-startup/Pilot-Game.ps1'
Add-Type @'
using System;using System.Runtime.InteropServices;
public static class R{[DllImport("user32.dll")]public static extern void mouse_event(uint f,int dx,int dy,uint d,UIntPtr e);
[DllImport("user32.dll")]public static extern IntPtr GetForegroundWindow();
[DllImport("user32.dll")]public static extern bool SetForegroundWindow(IntPtr h);
[DllImport("user32.dll")]public static extern IntPtr FindWindow(string c,string n);
[DllImport("user32.dll")]public static extern uint GetWindowThreadProcessId(IntPtr h,out uint p);
[DllImport("user32.dll")]public static extern bool AttachThreadInput(uint a,uint b,bool f);
[DllImport("kernel32.dll")]public static extern uint GetCurrentThreadId();
[DllImport("user32.dll")]public static extern bool SetCursorPos(int x,int y);
[DllImport("user32.dll")]public static extern bool GetCursorPos(out PT p);
[StructLayout(LayoutKind.Sequential)]public struct PT{public int X,Y;}
[StructLayout(LayoutKind.Sequential)]public struct RC{public int L,T,R,B;}
[DllImport("user32.dll")]public static extern IntPtr WindowFromPoint(PT p);
[DllImport("user32.dll")]public static extern bool GetClientRect(IntPtr h,out RC r);
[DllImport("user32.dll")]public static extern bool ClientToScreen(IntPtr h,ref PT p);
[DllImport("user32.dll")]public static extern bool GetWindowRect(IntPtr h,out RC r);
[DllImport("user32.dll")]public static extern int GetSystemMetrics(int i);}
'@
function Owner([IntPtr]$h){$p=0;[void][R]::GetWindowThreadProcessId($h,[ref]$p);try{(Get-Process -Id $p).ProcessName}catch{'?'}}
function Game(){$g=Get-Process DarkSoulsIII -ErrorAction SilentlyContinue|Select-Object -First 1;if($g){$g.MainWindowHandle}else{[IntPtr]::Zero}}
# Away: the cursor on the primary screen's desktop right of the game's window (a third down), checked to be explorer's, then a click there.
function Click(){[R]::mouse_event(2,0,0,0,[UIntPtr]::Zero);Start-Sleep -Milliseconds 110;[R]::mouse_event(4,0,0,0,[UIntPtr]::Zero)}
function Away([IntPtr]$w){$r=New-Object R+RC;if(-not [R]::GetWindowRect($w,[ref]$r)){Note 'away: GetWindowRect failed';return $false}
    $cx=[R]::GetSystemMetrics(0);$cy=[R]::GetSystemMetrics(1);if($r.R -gt $cx-100){Note "away: no desktop right of the window ($($r.R) of $cx)";return $false}
    $p=New-Object R+PT;$p.X=[int](($r.R+$cx)/2);$p.Y=[int]($cy/3);$o=Owner ([R]::WindowFromPoint($p));if($o -ne 'explorer'){Note "away: $($p.X),$($p.Y) is $o's, not the desktop";return $false}
    if(-not [R]::SetCursorPos($p.X,$p.Y)){Note 'away: SetCursorPos failed';return $false};Start-Sleep -Milliseconds 150;Click
    Start-Sleep -Milliseconds 300;return (Owner ([R]::GetForegroundWindow())) -ne 'DarkSoulsIII'}
    Note "start delay=$DelaySeconds cycles=$Cycles after=$AfterFile"
    if($AfterFile){$t=0;while(-not (Test-Path -LiteralPath $AfterFile) -and $t -lt $AfterFileWaitSeconds){if(-not (Get-Process DarkSoulsIII -ErrorAction SilentlyContinue)){throw "game gone before $AfterFile"};Start-Sleep 1;$t++};if(-not (Test-Path -LiteralPath $AfterFile)){throw "no $AfterFile after $AfterFileWaitSeconds s"};Note "after-file seen at $t s"}
    Start-Sleep -Seconds $DelaySeconds
    $o=& $pilot -Action shot -Path (Join-Path $ShotDir 'warm-up.jpg') 2>&1;Note "warm-up shot $o"   # Pilot-Game's types compiled before the first timed still
    for($i=1;$i -le $Cycles;$i++){
        $w=Game;if($w -eq [IntPtr]::Zero){Note 'game gone';break}
        $ok=Away $w;Note "cycle $i away=$ok front=$(Owner ([R]::GetForegroundWindow()))";if(-not $ok){Start-Sleep -Seconds $BetweenSeconds;continue}
        Start-Sleep -Seconds $AwaySeconds
        $r=New-Object R+RC;$c=New-Object R+PT
        if(-not [R]::GetClientRect($w,[ref]$r) -or -not [R]::ClientToScreen($w,[ref]$c) -or $r.R -le 0 -or $r.B -le 0){Note "cycle $i the game's client area unread ($($r.R)x$($r.B)): no click";Start-Sleep -Seconds $BetweenSeconds;continue}   # the fifth step review's L1
        $at=New-Object R+PT;$at.X=$c.X+[int]($r.R/2);$at.Y=$c.Y+[int]($r.B/2)
        if((Owner ([R]::WindowFromPoint($at))) -ne 'DarkSoulsIII'){Note "cycle $i the point $($at.X),$($at.Y) is not the game's: no click";Start-Sleep -Seconds $BetweenSeconds;continue}
        if(-not [R]::SetCursorPos($at.X,$at.Y)){Note "cycle $i SetCursorPos failed";Start-Sleep -Seconds $BetweenSeconds;continue};Start-Sleep -Milliseconds 150
        $cur=New-Object R+PT;[void][R]::GetCursorPos([ref]$cur);if($cur.X -ne $at.X -or $cur.Y -ne $at.Y -or (Owner ([R]::WindowFromPoint($cur))) -ne 'DarkSoulsIII'){Note "cycle $i the cursor at $($cur.X),$($cur.Y), not the game's centre: no click";Start-Sleep -Seconds $BetweenSeconds;continue}   # the fourth step review's L6
        if((Owner ([R]::WindowFromPoint($at))) -ne 'DarkSoulsIII'){Note "cycle $i no click (covered)";Start-Sleep -Seconds $BetweenSeconds;continue}
        $before=Owner ([R]::GetForegroundWindow());if($before -eq 'DarkSoulsIII'){Note "cycle $i the game came back by itself: no click";Start-Sleep -Seconds $BetweenSeconds;continue}   # the final review's L2
        $t0=Get-Date;Click
        Note "cycle $i clicked $($at.X),$($at.Y) front before=$before tick=$([Environment]::TickCount64)"
        foreach($ms in $shots){$wait=$ms-[int]((Get-Date)-$t0).TotalMilliseconds;if($wait -gt 0){Start-Sleep -Milliseconds $wait}
            $at_ms=[int]((Get-Date)-$t0).TotalMilliseconds;$o=& $pilot -Action shot -Path (Join-Path $ShotDir "regain-$i-$ms.jpg") 2>&1;Note "shot $ms started at $at_ms ms, ended at $([int]((Get-Date)-$t0).TotalMilliseconds) ms $o"}
        Note "cycle $i after front=$(Owner ([R]::GetForegroundWindow()))";Start-Sleep -Seconds $BetweenSeconds}
}catch{try{Note "ERROR $_"}catch{}}
finally{try{Note 'done'}catch{}}
