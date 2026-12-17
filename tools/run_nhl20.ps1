<#
.SYNOPSIS
    Developer start script for NHL 20 on the CrossCrease runtime.

.DESCRIPTION
    Starts the runtime the way NHL 20 needs it and prints the process ID.

    NHL 20's eboot is position-independent (ET_SCE_DYNEXEC), so unlike NHL 15 it does not need
    the process mitigation policy "bottom-up ASLR always on + high entropy"; the runtime is still
    started with it, which is harmless and keeps both games' tools alike. The pad pipe is switched on so tools\control_nhl20.ps1 can drive the game while
    its window stays in the background. The window is set to 1280x720 client size.

    Paths default to this repository's ignored local folders: runtime-dev\ (or runtime\) for the
    emulator, data\ for the emulator's user folder, and CUSA15447\ for the installed game.

.EXAMPLE
    powershell -File tools\run_nhl20.ps1
    powershell -File tools\run_nhl20.ps1 -Runtime D:\rt\shadPS4.exe -FrameStats -TimeCalls
#>
param(
    [string]$Runtime = '',
    [string]$Data = '',
    [string]$Game = '',
    [switch]$FrameStats,
    [switch]$TimeCalls,
    [switch]$NoPadPipe,
    [int]$Width = 1280,
    [int]$Height = 720
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
if (-not $Runtime) {
    $Runtime = @("$root\runtime-dev\shadPS4.exe", "$root\runtime\runtime\shadPS4.exe", "$root\runtime\shadPS4.exe") |
        Where-Object { Test-Path $_ } | Select-Object -First 1
}
if (-not $Runtime -or -not (Test-Path $Runtime)) { throw 'No runtime found. Pass -Runtime <path to shadPS4.exe>.' }
if (-not $Data) { $Data = "$root\data" }
if (-not $Game) { $Game = "$root\CUSA15447\eboot.bin" }
if (-not (Test-Path $Game)) { throw "Game not found: $Game" }
New-Item -ItemType Directory -Force $Data | Out-Null

if (-not ('CrossCreaseNhl20Start' -as [type])) {
    Add-Type @'
using System; using System.Runtime.InteropServices; using System.Text;
public static class CrossCreaseNhl20Start {
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    struct STARTUPINFO { public int cb; public string r, d, t; public int x, y, xs, ys, xc, yc, fa, fl; public short sw, cb2; public IntPtr r2, i, o, e; }
    [StructLayout(LayoutKind.Sequential)] struct STARTUPINFOEX { public STARTUPINFO si; public IntPtr attr; }
    [StructLayout(LayoutKind.Sequential)] struct PROCESS_INFORMATION { public IntPtr hp, ht; public int pid, tid; }
    [DllImport("kernel32", SetLastError = true)] static extern bool InitializeProcThreadAttributeList(IntPtr l, int c, int f, ref IntPtr size);
    [DllImport("kernel32", SetLastError = true)] static extern bool UpdateProcThreadAttribute(IntPtr l, uint f, IntPtr attr, IntPtr val, IntPtr size, IntPtr p, IntPtr r);
    [DllImport("kernel32", SetLastError = true)] static extern bool CloseHandle(IntPtr h);
    [DllImport("kernel32", SetLastError = true, CharSet = CharSet.Unicode)]
    static extern bool CreateProcess(string app, StringBuilder cmd, IntPtr pa, IntPtr ta, bool inherit, uint flags, IntPtr env, string cwd, ref STARTUPINFOEX si, out PROCESS_INFORMATION pi);
    const int ProcThreadAttributeMitigationPolicy = 0x20007;
    const long BottomUpAslrAlwaysOn = 0x10000, HighEntropyAslrAlwaysOn = 0x100000;
    const uint ExtendedStartupInfoPresent = 0x80000, CreateNoWindow = 0x08000000;
    public static int Start(string exe, string args, string cwd) {
        IntPtr size = IntPtr.Zero;
        InitializeProcThreadAttributeList(IntPtr.Zero, 1, 0, ref size);
        IntPtr list = Marshal.AllocHGlobal(size);
        IntPtr policy = Marshal.AllocHGlobal(8);
        try {
            if (!InitializeProcThreadAttributeList(list, 1, 0, ref size)) throw new System.ComponentModel.Win32Exception();
            Marshal.WriteInt64(policy, BottomUpAslrAlwaysOn | HighEntropyAslrAlwaysOn);
            if (!UpdateProcThreadAttribute(list, 0, (IntPtr)ProcThreadAttributeMitigationPolicy, policy, (IntPtr)8, IntPtr.Zero, IntPtr.Zero))
                throw new System.ComponentModel.Win32Exception();
            var si = new STARTUPINFOEX(); si.si.cb = Marshal.SizeOf(typeof(STARTUPINFOEX)); si.attr = list;
            PROCESS_INFORMATION pi;
            if (!CreateProcess(exe, new StringBuilder("\"" + exe + "\" " + args), IntPtr.Zero, IntPtr.Zero, false, ExtendedStartupInfoPresent | CreateNoWindow, IntPtr.Zero, cwd, ref si, out pi))
                throw new System.ComponentModel.Win32Exception();
            CloseHandle(pi.ht); CloseHandle(pi.hp);
            return pi.pid;
        } finally { Marshal.FreeHGlobal(policy); Marshal.FreeHGlobal(list); }
    }
    [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
    [DllImport("user32.dll")] public static extern bool SetWindowPos(IntPtr h, IntPtr a, int x, int y, int cx, int cy, uint f);
    [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out Rect r);
    [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h, out Rect r);
    public struct Rect { public int L, T, R, B; }
}
'@
}

# The child inherits this script's environment.
if (-not $NoPadPipe) { $env:SHADPS4_PAD_PIPE = 'true' }
if ($FrameStats) { $env:SHADPS4_LOG_FRAME_STATS = '1' }
if ($TimeCalls) { $env:SHADPS4_LOG_TIME_CALLS = '1' }

$gameId = [CrossCreaseNhl20Start]::Start((Resolve-Path $Runtime).Path, "-g `"$((Resolve-Path $Game).Path)`"", (Resolve-Path $Data).Path)

# Size the window once it exists (client area = Width x Height).
[void][CrossCreaseNhl20Start]::SetProcessDPIAware()
for ($i = 0; $i -lt 100; $i++) {
    $process = Get-Process -Id $gameId -ErrorAction SilentlyContinue
    if (-not $process) { throw "The runtime exited during start-up. See $Data\user\log\nhl20_log.txt." }
    if ($process.MainWindowHandle -ne [IntPtr]::Zero) { break }
    Start-Sleep -Milliseconds 100
}
$window = (Get-Process -Id $gameId).MainWindowHandle
if ($window -ne [IntPtr]::Zero) {
    $outer = New-Object CrossCreaseNhl20Start+Rect; $inner = New-Object CrossCreaseNhl20Start+Rect
    [void][CrossCreaseNhl20Start]::GetWindowRect($window, [ref]$outer)
    [void][CrossCreaseNhl20Start]::GetClientRect($window, [ref]$inner)
    $extraW = ($outer.R - $outer.L) - ($inner.R - $inner.L); $extraH = ($outer.B - $outer.T) - ($inner.B - $inner.T)
    # SWP_NOZORDER | SWP_NOACTIVATE
    [void][CrossCreaseNhl20Start]::SetWindowPos($window, [IntPtr]::Zero, 80, 80, $Width + $extraW, $Height + $extraH, 0x14)
}
[pscustomobject]@{ ProcessId = $gameId; Runtime = $Runtime; Log = "$Data\user\log\nhl20_log.txt"; PadPipe = -not $NoPadPipe }

