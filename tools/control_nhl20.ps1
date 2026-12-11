<#
.SYNOPSIS
    Drives NHL 20 through the runtime's pad pipe while its window stays in the background.

.DESCRIPTION
    Needs a runtime started with SHADPS4_PAD_PIPE=true (tools\run_nhl20.ps1 does that).

    -Keys       Buttons pressed one after another: Cross, Circle, Square, Triangle, Up, Down,
                Left, Right, Options, Share, Touchpad, L1, R1, L2, R2, L3, R3.
    -Stick      Holds sticks for -HoldMs, for example 'lx=255' (left stick right), 'ly=0' (up),
                'lx=255,ly=0'. 128 is centre; values 0-255. Combine with -Hold to press buttons
                during the stick hold, for example -Stick ly=0 -Hold R2 to skate up with a pass.
    -KeyboardKeys  Keyboard keys tapped one after another (SDL names), for example F3, Escape.
    -Click      Left clicks at window positions 'x,y' (1280x720 window), for example '640,360'.
    -Type       Text typed into the focused overlay field (any characters, spaces too).
    -Screenshot Saves the game window to a PNG (PrintWindow, works in the background).
    -Wait       Seconds to wait before the screenshot.

.EXAMPLE
    powershell -File tools\control_nhl20.ps1 -Keys Cross,Cross
    powershell -File tools\control_nhl20.ps1 -Stick lx=255 -HoldMs 1500
    powershell -File tools\control_nhl20.ps1 -Screenshot shot.png
#>
param(
    [int]$GameProcessId = 0,
    [string[]]$Keys = @(),
    [string]$Stick = '',
    [string[]]$Hold = @(),
    [string[]]$KeyboardKeys = @(),
    [string[]]$Click = @(),
    [string]$Type = '',
    [ValidateRange(30, 20000)][int]$HoldMs = 150,
    [string]$Screenshot = '',
    [double]$Wait = 0
)
$ErrorActionPreference = 'Stop'
$games = if ($GameProcessId) { @(Get-Process -Id $GameProcessId) } else { @(Get-Process -Name shadPS4 -ErrorAction SilentlyContinue) }
if ($games.Count -ne 1) { throw 'Start the game first (tools\run_nhl20.ps1), or pass -GameProcessId when several runtimes are running.' }
$game = $games[0]

$buttons = @{ cross = 'cross'; circle = 'circle'; square = 'square'; triangle = 'triangle';
    up = 'up'; down = 'down'; left = 'left'; right = 'right'; options = 'options'; share = 'share';
    touchpad = 'touchpad'; l1 = 'l1'; r1 = 'r1'; l2 = 'l2'; r2 = 'r2'; l3 = 'l3'; r3 = 'r3' }
function Get-Button([string]$name) {
    $b = $buttons[$name.ToLowerInvariant()]
    if (-not $b) { throw "Unknown button '$name'. Use: $($buttons.Keys -join ', ')" }
    $b
}

if ($Keys.Count -gt 0 -or $Stick -or $Hold.Count -gt 0 -or $KeyboardKeys.Count -gt 0 -or $Click.Count -gt 0 -or $Type) {
    $pipe = New-Object System.IO.Pipes.NamedPipeClientStream('.', "shadps4-pad-$($game.Id)", [System.IO.Pipes.PipeDirection]::InOut)
    try { $pipe.Connect(2000) } catch { throw 'The pad pipe is not available. Start the game with tools\run_nhl20.ps1 (SHADPS4_PAD_PIPE=true).' }
    try {
        $writer = New-Object System.IO.StreamWriter($pipe); $writer.AutoFlush = $true
        $reader = New-Object System.IO.StreamReader($pipe)
        $send = { param([string]$line) $writer.WriteLine($line); $reply = $reader.ReadLine(); if ($reply -ne 'OK') { throw "Pad pipe rejected '$line': $reply" } }

        foreach ($key in $KeyboardKeys) {
            & $send "key $key 1"; Start-Sleep -Milliseconds 60; & $send "key $key 0"; Start-Sleep -Milliseconds 250
        }
        foreach ($at in $Click) {
            $x, $y = $at.Split(',')
            & $send "mouse $x $y 0 0"; Start-Sleep -Milliseconds 120
            & $send "mouse $x $y 1 1"; Start-Sleep -Milliseconds 80; & $send "mouse $x $y 1 0"; Start-Sleep -Milliseconds 300
        }
        foreach ($c in $Type.ToCharArray()) {
            & $send "text $c"; Start-Sleep -Milliseconds 40
        }
        foreach ($key in $Keys) {
            $b = Get-Button $key
            try { & $send "$b 1"; Start-Sleep -Milliseconds $HoldMs } finally { & $send "$b 0" }
            Start-Sleep -Milliseconds 250
        }

        if ($Stick -or $Hold.Count -gt 0) {
            $axes = @()
            foreach ($part in ($Stick -split ',' | Where-Object { $_ })) {
                $name, $value = $part.Split('=')
                if ($name -notin 'lx', 'ly', 'rx', 'ry') { throw "Unknown stick axis '$name' (lx, ly, rx, ry)." }
                $axes += $name
                & $send "$name $([int]$value)"
            }
            $held = @($Hold | ForEach-Object { Get-Button $_ })
            try {
                foreach ($b in $held) { & $send "$b 1" }
                Start-Sleep -Milliseconds $HoldMs
            } finally {
                foreach ($b in $held) { & $send "$b 0" }
                foreach ($a in $axes) { & $send "$a 128" }
            }
        }
    } finally { $pipe.Dispose() }
}

if ($Screenshot) {
    if ($Wait -gt 0) { Start-Sleep -Milliseconds ([int]($Wait * 1000)) }
    Add-Type -AssemblyName System.Drawing
    if (-not ('CrossCreaseNhl15Capture' -as [type])) {
        Add-Type @'
using System; using System.Runtime.InteropServices;
public static class CrossCreaseNhl15Capture {
    [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
    [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out Rect r);
    [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr dc, uint f);
    public struct Rect { public int L, T, R, B; }
}
'@
    }
    [void][CrossCreaseNhl15Capture]::SetProcessDPIAware()
    $window = $game.MainWindowHandle
    $rect = New-Object CrossCreaseNhl15Capture+Rect
    [void][CrossCreaseNhl15Capture]::GetWindowRect($window, [ref]$rect)
    $bitmap = New-Object System.Drawing.Bitmap ($rect.R - $rect.L), ($rect.B - $rect.T)
    $graphics = [System.Drawing.Graphics]::FromImage($bitmap)
    $dc = $graphics.GetHdc()
    # PW_RENDERFULLCONTENT captures the Vulkan surface.
    [void][CrossCreaseNhl15Capture]::PrintWindow($window, $dc, 2)
    $graphics.ReleaseHdc($dc); $graphics.Dispose()
    $path = [IO.Path]::GetFullPath($Screenshot)
    $bitmap.Save($path, [System.Drawing.Imaging.ImageFormat]::Png); $bitmap.Dispose()
}
[pscustomobject]@{ ProcessId = $game.Id; Keys = $Keys -join ','; Stick = $Stick; Hold = $Hold -join ','; Screenshot = $Screenshot }
