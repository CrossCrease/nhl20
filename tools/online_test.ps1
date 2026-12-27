<#
.SYNOPSIS
    Starts NHL 20 test player 1 or 2 against a local CrossCrease Server 20 (developer testing).

.DESCRIPTION
    Player N uses runtime\ (player 1) or runtime-p<N>\, data folder data-p<N>\, online ID
    NHL20P<N> and local address 127.0.0.<N> (two clients on one PC must not share the game
    port). The connection files (server_connection.json, trust patch, CA certificate) and the
    test password come from online-test\ (ignored by Git). The start script keeps running until
    the game closes and then restores the player's emulator settings, so it is started in its
    own hidden PowerShell; this script prints the game's process ID and sets the window to
    1280x720.

.EXAMPLE
    powershell -File tools\online_test.ps1 -Player 1
#>
param(
    [ValidateRange(1, 2)][int]$Player = 1,
    [string]$ServerAddress = '127.0.0.1',
    # The local server's Blaze log. The game connects to Blaze (Util.PreAuth) only after the language
    # screen, so the start presses Cross until this log shows PreAuth from this player's address.
    # Empty or missing: no presses.
    [string]$BlazeLog = (Join-Path (Split-Path -Parent (Split-Path -Parent $PSScriptRoot)) 'crosscrease-server20\logs\blaze.log'),
    [switch]$NoLanguageSkip,
    # The computer plays every skater, so a test game needs no pad input while it is played (1.00 and
    # 1.20). -NoComputerPlays gives the pad back. Both players of a game must use the same choice: the
    # two games must compute the same match.
    [switch]$NoComputerPlays,
    # Start the shipped game (1.00) although an update folder (CUSA15447-UPDATE) is installed.
    [switch]$BaseOnly
)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$runtime = if ($Player -eq 1) { "$root\runtime" } else { "$root\runtime-p$Player" }
$data = "$root\data-p$Player"
$connection = "$root\online-test"
$password = (Get-Content "$connection\test-password.txt" -Raw).Trim()
$exe = "$runtime\shadPS4.exe"
$before = @(Get-Process shadPS4 -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq $exe } | ForEach-Object Id)
if ($before.Count) { throw "Player $Player is already running (pid $($before -join ', '))." }

$env:SHADPS4_LOCAL_IP = "127.0.0.$Player"
# Each test player gets its own CrossCrease ID file, never the shared one in %APPDATA% (on a
# developer PC that is the developer's real ID, and the friends panel would link it to NHL20P<N>).
$env:CROSSCREASE_ID_FILE = "$data\crosscrease-id.json"
$env:CROSSCREASE_SETTING_PASSWORD = $password
if (-not $env:NHL20_LOG_FILTER) { $env:NHL20_LOG_FILTER = '*:warning Lib.Http:Info Lib.Net:Info' }
$arguments = @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', "`"$PSScriptRoot\run_nhl20_online.ps1`"",
    '-Game', "`"$root\CUSA15447\eboot.bin`"", '-DataDirectory', "`"$data`"", '-ConnectionDirectory', "`"$connection`"",
    '-ServerAddress', $ServerAddress, '-OnlineId', "NHL20P$Player", '-RuntimeDirectory', "`"$runtime`"", '-AllowMultipleInstances')
if (-not $NoComputerPlays) { $arguments += '-ComputerPlays' }
if ($BaseOnly) { $arguments += '-BaseOnly' }
Start-Process powershell -ArgumentList $arguments -WindowStyle Hidden | Out-Null
Remove-Item Env:\CROSSCREASE_SETTING_PASSWORD, Env:\SHADPS4_LOCAL_IP, Env:\CROSSCREASE_ID_FILE, Env:\NHL20_LOG_FILTER -ErrorAction SilentlyContinue

$game = $null
for ($i = 0; $i -lt 150 -and -not $game; $i++) {
    Start-Sleep -Milliseconds 200
    $game = Get-Process shadPS4 -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq $exe -and $_.MainWindowHandle -ne [IntPtr]::Zero } | Select-Object -First 1
}
if (-not $game) { throw "Player $Player did not open a window; see $data\user\log\nhl20_log.txt." }
if (-not ('CrossCreaseNhl20Window' -as [type])) {
    Add-Type @'
using System; using System.Runtime.InteropServices;
public static class CrossCreaseNhl20Window {
    [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
    [DllImport("user32.dll")] public static extern bool SetWindowPos(IntPtr h, IntPtr a, int x, int y, int cx, int cy, uint f);
    [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out Rect r);
    [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h, out Rect r);
    public struct Rect { public int L, T, R, B; }
}
'@
}
[void][CrossCreaseNhl20Window]::SetProcessDPIAware()
$outer = New-Object CrossCreaseNhl20Window+Rect; $inner = New-Object CrossCreaseNhl20Window+Rect
[void][CrossCreaseNhl20Window]::GetWindowRect($game.MainWindowHandle, [ref]$outer)
[void][CrossCreaseNhl20Window]::GetClientRect($game.MainWindowHandle, [ref]$inner)
$extraW = ($outer.R - $outer.L) - ($inner.R - $inner.L); $extraH = ($outer.B - $outer.T) - ($inner.B - $inner.T)
[void][CrossCreaseNhl20Window]::SetWindowPos($game.MainWindowHandle, [IntPtr]::Zero, 40 + 660 * ($Player - 1), 60, 1280 + $extraW, 720 + $extraH, 0x14)
# NHL 20 (this Nordic edition) asks for the language on every start, before it connects to Blaze. Press Cross
# until the player's Blaze PreAuth reaches the server (the game is then at the title screen).
$atTitle = $false
if (-not $NoLanguageSkip -and $BlazeLog -and (Test-Path -LiteralPath $BlazeLog)) {
    $address = """remote_address"": ""127.0.0.$Player"""
    $skip = @(Get-Content -LiteralPath $BlazeLog).Count
    for ($i = 0; $i -lt 120 -and -not $atTitle; $i++) {
        & powershell -NoProfile -ExecutionPolicy Bypass -File "$PSScriptRoot\control_nhl20.ps1" -GameProcessId $game.Id -Keys Cross *> $null
        Start-Sleep -Milliseconds 1500
        $atTitle = [bool](Get-Content -LiteralPath $BlazeLog | Select-Object -Skip $skip |
        Where-Object { $_.Contains($address) -and $_.Contains('"component": 9, "command": 7,') })
    }
}
# Then press Cross at the title screen until the player's Blaze login (Authentication 1/10) arrives.
$signedIn = $false
if ($atTitle) {
    Start-Sleep -Seconds 3
    for ($i = 0; $i -lt 40 -and -not $signedIn; $i++) {
        & powershell -NoProfile -ExecutionPolicy Bypass -File "$PSScriptRoot\control_nhl20.ps1" -GameProcessId $game.Id -Keys Cross *> $null
        Start-Sleep -Milliseconds 2500
        $signedIn = [bool](Get-Content -LiteralPath $BlazeLog | Select-Object -Skip $skip |
            Where-Object { $_.Contains($address) -and $_.Contains('"component": 1, "command": 10,') })
    }
}
[pscustomobject]@{ Player = $Player; AtTitleScreen = $atTitle; SignedIn = $signedIn; ProcessId = $game.Id; OnlineId = "NHL20P$Player"; Log = "$data\user\log\nhl20_log.txt" }
