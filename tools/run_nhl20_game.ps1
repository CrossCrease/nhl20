param(
    [string]$Game = (Join-Path $PSScriptRoot '..\game\eboot.bin'),
    [ValidatePattern('^[a-zA-Z0-9_-]+$')][string]$Label = 'nhl20',
    [switch]$Validation,
    [switch]$FrameStats,
    [switch]$ProfileScopes,
    [switch]$DisableOverlays = $true,
    [ValidateSet(64, 128, 256, 512, 1024, 2048, 4096)][int]$BufferReadbackWindowKiB = 128,
    [string]$LogFilter = '',
    [string]$NetworkCaptureDirectory = '',
    [string]$NetworkHostOverridesJson = '',
    [string]$HttpHostOverridesJson = '',
    [string]$PatchFile = '',
    [string]$RuntimeDirectory = (Join-Path $PSScriptRoot '..\runtime'),
    # Per-player data folder (saves, settings, caches, logs) kept outside an installed runtime package.
    # shadPS4 uses <working directory>\user, so the game starts from this folder when it is set.
    [string]$DataDirectory = '',
    [switch]$AllowMultipleInstances,
    [switch]$BaseOnly,
    # Render resolution: 900p is NHL 20's own scene size (1600x900, scaled to 1920x1080); the others
    # apply patches\resolution\nhl20-resolution-<choice>.xml (see patches\README.md).
    [ValidateSet('720p', '900p', '1080p', '1440p')][string]$Resolution = '900p',
    # A window by default, for development; the start program players use defaults to borderless full screen.
    [ValidateSet('borderless', 'windowed')][string]$Display = 'windowed',
    # Experimental 120 Hz for offline play and real-time cutscenes.
    [ValidateSet(60, 120)][int]$FrameRate = 60,
    # Developer testing, NHL 20 1.00 only: the computer plays every skater, also the ones a player
    # would control, so a test game runs with no pad input (patches\test, see patches\README.md).
    [switch]$ComputerPlays
)
$ErrorActionPreference = 'Stop'
$runtimePath = (Resolve-Path -LiteralPath $RuntimeDirectory).Path
$gamePath = (Resolve-Path -LiteralPath $Game).Path
$exe = Join-Path $runtimePath 'shadPS4.exe'
if (-not (Test-Path -LiteralPath $exe)) { throw 'Build and package shadPS4.exe first.' }
if (Get-Process shadPS4 -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq $exe }) { throw "This runtime already has a running game: $runtimePath" }
if (-not $AllowMultipleInstances -and (Get-Process shadPS4 -ErrorAction SilentlyContinue)) { throw 'A shadPS4 instance is already running.' }
if ($DataDirectory) {
    $workingPath = [IO.Path]::GetFullPath($DataDirectory)
    $userPath = Join-Path $workingPath 'user'
    New-Item -ItemType Directory -Path $userPath -Force | Out-Null
    $defaults = Join-Path $runtimePath 'defaults\user'
    foreach ($name in 'config.json', 'users.json') {
        $target = Join-Path $userPath $name
        if (-not (Test-Path -LiteralPath $target)) { Copy-Item -LiteralPath (Join-Path $defaults $name) -Destination $target }
    }
    # shadPS4 asks a "Save Migration" question whenever it creates a player's home folder. With the
    # hidden launch window nobody can answer it, so create the (empty) folders it would create.
    $seededUsers = Get-Content -LiteralPath (Join-Path $userPath 'users.json') -Raw | ConvertFrom-Json
    foreach ($player in $seededUsers.Users.user) {
        $playerHome = Join-Path $userPath ('home\' + [string]$player.user_id)
        if (-not (Test-Path -LiteralPath $playerHome)) {
            foreach ($folder in 'savedata', 'trophy', 'inputs') { New-Item -ItemType Directory -Path (Join-Path $playerHome $folder) -Force | Out-Null }
        }
    }
    $artifacts = Join-Path $workingPath 'logs'
    # The base game cannot load a profile saved by the update, and its "Create New Profile" replaces
    # it. When an update exists, keep a copy of the saves before starting the base game (newest 5).
    $gameFolder = if (Test-Path -LiteralPath $gamePath -PathType Leaf) { Split-Path -Parent $gamePath } else { $gamePath }
    $saves = @(Get-ChildItem -Path (Join-Path $userPath 'home\*\savedata') -Directory -ErrorAction SilentlyContinue |
        Where-Object { Get-ChildItem -LiteralPath $_.FullName -Recurse -File -ErrorAction SilentlyContinue | Select-Object -First 1 })
    if ($BaseOnly -and $saves.Count -and ((Test-Path -LiteralPath "$gameFolder-UPDATE") -or (Test-Path -LiteralPath "$gameFolder-patch"))) {
        $backupRoot = Join-Path $workingPath 'save-backups'
        $backup = Join-Path $backupRoot ((Get-Date -Format 'yyyyMMdd-HHmmss') + '-before-base-game')
        foreach ($save in $saves) {
            $target = Join-Path $backup (Split-Path -Leaf $save.Parent.FullName)
            New-Item -ItemType Directory -Path $target -Force | Out-Null
            Copy-Item -LiteralPath $save.FullName -Destination $target -Recurse
        }
        Get-ChildItem -LiteralPath $backupRoot -Directory | Sort-Object Name -Descending | Select-Object -Skip 5 |
            Remove-Item -Recurse -Force
    }
} else {
    $workingPath = $runtimePath
    $userPath = Join-Path $runtimePath 'user'
    $artifacts = Join-Path $PSScriptRoot '..\artifacts'
}
New-Item -ItemType Directory -Path $artifacts -Force | Out-Null
$configPath = Join-Path $userPath 'config.json'
$config = Get-Content -LiteralPath $configPath -Raw | ConvertFrom-Json
# Precise readbacks, as the start program sets: Relaxed served the game stale GPU results (hair defects).
$config.GPU.readbacks_mode = 2
$config.GPU.readback_linear_images_enabled = $true
$config.GPU.vblank_frequency = $FrameRate
$config.GPU.full_screen = $Display -eq 'borderless'
$config.GPU.full_screen_mode = $(if ($Display -eq 'borderless') { 'Fullscreen (Borderless)' } else { 'Windowed' })
$config.Vulkan.vkvalidation_enabled = [bool]$Validation
$config.Vulkan.vkvalidation_sync_enabled = [bool]$Validation
if (-not $LogFilter -and $env:NHL20_LOG_FILTER) { $LogFilter = $env:NHL20_LOG_FILTER }
$config.Log.filter = if ($LogFilter) { $LogFilter } elseif ($ProfileScopes) { '*:warning Lib.VideoOut:info Render:info Render.Vulkan:info' } elseif ($FrameStats) { '*:warning Lib.VideoOut:info' } else { '*:warning' }
$config | ConvertTo-Json -Depth 20 | Set-Content -LiteralPath $configPath
$arguments = '--show-fps -g "' + $gamePath + '"'
if ($BaseOnly) { $arguments += ' --ignore-game-patch' }
# shadPS4 takes one patch file. NHL 20's own patches (patches\nhl20-*.xml) are combined with the
# requested patch file, for example the server trust patch. Never add NHL 17 patches here: the
# runtime matches patches only by game version and file name, and both games have a 01.00, so
# NHL 17's code patches would be written into NHL 20's code (they were until 2026-12-12).
$patchFiles = @(Get-ChildItem -Path (Join-Path $PSScriptRoot '..\patches') -Filter 'nhl20-*.xml' -File -ErrorAction SilentlyContinue |
    Sort-Object Name | ForEach-Object { $_.FullName })
if ($Resolution -ne '900p') {
    $resolutionPatch = Join-Path $PSScriptRoot "..\patches\resolution\nhl20-resolution-$Resolution.xml"
    if (-not (Test-Path -LiteralPath $resolutionPatch)) { throw "The resolution patch is missing: $resolutionPatch" }
    $patchFiles += (Resolve-Path -LiteralPath $resolutionPatch).Path
}
if ($ComputerPlays) {
    $computerPatch = Join-Path $PSScriptRoot '..\patches\test\nhl20-test-computer-plays.xml'
    if (-not (Test-Path -LiteralPath $computerPatch)) { throw "The computer-plays test patch is missing: $computerPatch" }
    $patchFiles += (Resolve-Path -LiteralPath $computerPatch).Path
}
if ($PatchFile) { $patchFiles += (Resolve-Path -LiteralPath $PatchFile).Path }
$resolvedPatchFile = ''
if ($patchFiles.Count -eq 1) {
    $resolvedPatchFile = $patchFiles[0]
} elseif ($patchFiles.Count -gt 1) {
    $combined = New-Object System.Xml.XmlDocument
    $combined.Load($patchFiles[0])
    foreach ($file in $patchFiles[1..($patchFiles.Count - 1)]) {
        $document = New-Object System.Xml.XmlDocument
        $document.Load($file)
        foreach ($metadata in $document.SelectNodes('/Patch/Metadata')) {
            [void]$combined.DocumentElement.AppendChild($combined.ImportNode($metadata, $true))
        }
    }
    $resolvedPatchFile = [IO.Path]::GetFullPath((Join-Path $artifacts "$Label.patch.xml"))
    $combined.Save($resolvedPatchFile)
}
if ($resolvedPatchFile) { $arguments += ' -p "' + $resolvedPatchFile + '"' }
$values = @{
    SDL_WINDOW_ACTIVATE_WHEN_SHOWN = $(if ($Display -eq 'borderless') { '1' } else { '0' })
    SDL_WINDOW_ACTIVATE_WHEN_RAISED = $(if ($Display -eq 'borderless') { '1' } else { '0' })
    SHADPS4_ENABLE_IPC = 'false'
    SHADPS4_PAD_PIPE = 'true'
    SHADPS4_BUFFER_READBACK_KIB = [string]$BufferReadbackWindowKiB
    SHADPS4_LOG_FRAME_STATS = $(if ($FrameStats -or $ProfileScopes) { '1' } else { $null })
    SHADPS4_PROFILE_SCOPES = $(if ($ProfileScopes) { '1' } else { $null })
    SHADPS4_NET_CAPTURE_DIR = $(if ($NetworkCaptureDirectory) {
        [IO.Path]::GetFullPath($NetworkCaptureDirectory)
    } else { $null })
    SHADPS4_HTTP_HOST_OVERRIDES_JSON = $(if ($HttpHostOverridesJson) {
        (Resolve-Path -LiteralPath $HttpHostOverridesJson).Path
    } else { $null })
    SHADPS4_NET_HOST_OVERRIDES_JSON = $(if ($NetworkHostOverridesJson) {
        (Resolve-Path -LiteralPath $NetworkHostOverridesJson).Path
    } else { $null })
}
if ($Validation) {
    $values.VK_LAYER_PATH = (Resolve-Path (Join-Path $PSScriptRoot '..\artifacts\vulkan-validation')).Path
}
if ($DisableOverlays) {
    $values.VK_LOADER_LAYERS_DISABLE = '~implicit~'
}
$original = @{}
try {
    foreach ($name in $values.Keys) {
        $original[$name] = [Environment]::GetEnvironmentVariable($name, 'Process')
        [Environment]::SetEnvironmentVariable($name, $values[$name], 'Process')
    }
    $process = Start-Process -FilePath $exe -ArgumentList $arguments -WorkingDirectory $workingPath `
        -WindowStyle Hidden -PassThru `
        -RedirectStandardOutput (Join-Path $artifacts "$Label.stdout.log") `
        -RedirectStandardError (Join-Path $artifacts "$Label.stderr.log")
    $process.Id | Set-Content -LiteralPath (Join-Path $artifacts "$Label.pid")
    [ordered]@{
        ProcessId = $process.Id
        StartedUtc = $process.StartTime.ToUniversalTime().ToString('o')
        Executable = [IO.Path]::GetFileName($exe)
        ExecutableSha256 = (Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash
        Validation = [bool]$Validation
        FrameStats = [bool]($FrameStats -or $ProfileScopes)
        ProfileScopes = [bool]$ProfileScopes
        ImplicitOverlaysDisabled = [bool]$DisableOverlays
        BufferReadbackWindowKiB = $BufferReadbackWindowKiB
        GpuReadbacksMode = $config.GPU.readbacks_mode
        LinearImageReadbacks = $config.GPU.readback_linear_images_enabled
        FastShaderMath = $config.GPU.fast_shader_math
        VblankFrequency = $config.GPU.vblank_frequency
        Resolution = $Resolution
        Display = $Display
        ComputerPlays = [bool]$ComputerPlays
        InternalWidth = $config.GPU.internal_screen_width
        InternalHeight = $config.GPU.internal_screen_height
        PresentMode = $config.GPU.present_mode
        PatchEnabled = [bool]$resolvedPatchFile
    } | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $artifacts "$Label.run.json")
    [pscustomobject]@{ ProcessId = $process.Id; Label = $Label; Validation = [bool]$Validation }
} finally {
    foreach ($name in $original.Keys) {
        [Environment]::SetEnvironmentVariable($name, $original[$name], 'Process')
    }
}
