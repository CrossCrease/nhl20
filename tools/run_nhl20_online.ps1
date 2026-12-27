# Starts NHL 20 connected to a CrossCrease server. This is what the CrossCrease launcher's Play button runs.
# The online connection files ship in the runtime package's online\ folder. Modelled on NHL 17's run_nhl17_server.ps1
# (crosscrease mode; kept in reference/nhl17/tools) for installed packages: the player's config is changed only for this session and
# restored when the game closes. With -BaseOnly (the game update turned off) the base game (1.00) starts
# online too; the server trust patch covers both versions.
param(
    [Parameter(Mandatory = $true)][string]$Game,
    [Parameter(Mandatory = $true)][string]$DataDirectory,
    [string]$ConnectionDirectory = '',
    [string]$ServerAddress = '',
    [ValidatePattern('^[a-zA-Z0-9_-]{3,16}$')][string]$OnlineId = 'NHL20Player',
    # The account password on the CrossCrease server. The launcher passes its Password setting in the
    # CROSSCREASE_SETTING_PASSWORD environment variable instead, so it never appears on a command line.
    # Without either, the shared developer password is sent, which only private test servers accept.
    [string]$Password = '',
    [string]$RuntimeDirectory = '',
    [switch]$BaseOnly,
    # Graphics options, passed to run_nhl20_game.ps1 (see there).
    [ValidateSet('720p', '900p', '1080p', '1440p')][string]$Resolution = '900p',
    # A window by default, for development; the start program players use defaults to borderless full screen.
    [ValidateSet('borderless', 'windowed')][string]$Display = 'windowed',
    [ValidateSet(60, 120)][int]$FrameRate = 60,
    # Developer testing: a second player on the same PC (needs its own runtime folder).
    [switch]$AllowMultipleInstances,
    # Developer testing: the computer plays every skater (run_nhl20_game.ps1 -ComputerPlays).
    [switch]$ComputerPlays
)
$ErrorActionPreference = 'Stop'

# The runtime is built for processors with AVX2 and ends without a word on others (NHL 20 reports #105,
# #106, #115 to #117: illegal instruction).
$processor = Add-Type -Name Processor -Namespace CrossCrease -PassThru -MemberDefinition '[DllImport("kernel32.dll")] public static extern bool IsProcessorFeaturePresent(uint feature);'
# A Windows too old to know the question answers no to SSSE3 (36) as well. Same check: tools\start\CrossCreaseNhl20.cs.
if ($processor::IsProcessorFeaturePresent(36) -and -not $processor::IsProcessorFeaturePresent(40)) {
    $text = "NHL 20 cannot run on this PC: its processor does not have AVX2.`n`nMost Intel processors since 2013 (Core 4th generation) and AMD processors since 2015 have it. Pentium and Celeron models often do not."
    [void](New-Object -ComObject WScript.Shell).Popup($text, 0, 'CrossCrease NHL 20', 0x10010)
    exit 1
}
if (-not $Password -and $env:CROSSCREASE_SETTING_PASSWORD) { $Password = $env:CROSSCREASE_SETTING_PASSWORD }
Remove-Item Env:\CROSSCREASE_SETTING_PASSWORD -ErrorAction SilentlyContinue
# Windows PowerShell 5.1 can leave $PSScriptRoot empty while parameter defaults are evaluated.
$scriptDirectory = Split-Path -Parent $MyInvocation.MyCommand.Path
if (-not $ConnectionDirectory) { $ConnectionDirectory = Join-Path $scriptDirectory '..\online' }
if (-not $RuntimeDirectory) { $RuntimeDirectory = Join-Path $scriptDirectory '..\runtime' }
$connectionPath = (Resolve-Path -LiteralPath $ConnectionDirectory).Path
$connection = Get-Content -LiteralPath (Join-Path $connectionPath 'server_connection.json') -Raw | ConvertFrom-Json
if (-not $ServerAddress -or $ServerAddress -eq 'default') { $ServerAddress = [string]$connection.server_address }
if ($ServerAddress -notmatch '^[a-zA-Z0-9.:-]+$') { throw "Invalid server address: $ServerAddress" }
$patchPath = Join-Path $connectionPath ([string]$connection.trust_patch_file)
if (-not (Test-Path -LiteralPath $patchPath)) { throw "The server trust patch is missing: $patchPath" }

$dataPath = [IO.Path]::GetFullPath($DataDirectory)
$userPath = Join-Path $dataPath 'user'
$session = Join-Path $dataPath ('logs\online-' + (Get-Date -Format 'yyyyMMdd-HHmmss'))
New-Item -ItemType Directory -Path $session -Force | Out-Null
$hostOverrides = Join-Path $session 'host_overrides.json'
[ordered]@{
    _pack = [string]$connection.pack
    _server = $ServerAddress
    $connection.redirector_hostname = $ServerAddress
} | ConvertTo-Json | Set-Content -LiteralPath $hostOverrides
# NHL 20 sends the redirector request (and EA telemetry) through the system HTTP library, which
# has its own host overrides. Point all of them at the server so nothing reaches EA's hosts.
$httpOverrides = Join-Path $session 'http_host_overrides.json'
[ordered]@{
    _pack = [string]$connection.pack
    # The game's redirector URL has port 42230 built in; NHL 20's server listens on its own port.
    $connection.redirector_hostname = $(if ($connection.redirector_tcp_port -and $ServerAddress -notmatch ':') { "${ServerAddress}:$($connection.redirector_tcp_port)" } else { $ServerAddress })
    'rl.data.ea.com' = $ServerAddress
    'pin-river.data.ea.com' = $ServerAddress
    # DirtySDK's NAT demangler (getPeerAddress), asked when a peer link does not come up at once.
    'demangler.ea.com' = $ServerAddress
} | ConvertTo-Json | Set-Content -LiteralPath $httpOverrides

# run_nhl20_game.ps1 seeds missing defaults; do it first so there is a profile to back up.
$runtimePath = (Resolve-Path -LiteralPath $RuntimeDirectory).Path
New-Item -ItemType Directory -Path $userPath -Force | Out-Null
foreach ($name in 'config.json', 'users.json') {
    $target = Join-Path $userPath $name
    if (-not (Test-Path -LiteralPath $target)) { Copy-Item -LiteralPath (Join-Path $runtimePath "defaults\user\$name") -Destination $target }
}
$configPath = Join-Path $userPath 'config.json'
$usersPath = Join-Path $userPath 'users.json'
$configBackup = Join-Path $session 'config.before.json'
$usersBackup = Join-Path $session 'users.before.json'
Copy-Item -LiteralPath $configPath -Destination $configBackup
Copy-Item -LiteralPath $usersPath -Destination $usersBackup
try {
    $config = Get-Content -LiteralPath $configPath -Raw | ConvertFrom-Json
    $config.Network.connected_to_network = $true
    $config.Network.shad_net_enabled = $true
    # Sign-in is encrypted when the connection files name a TLS port and the CA certificate.
    $caCertificate = ''
    $identityPort = $connection.identity_tcp_port
    if ($connection.identity_tls_port) {
        $identityPort = $connection.identity_tls_port
        $caCertificate = (Resolve-Path -LiteralPath (Join-Path $connectionPath ([string]$connection.identity_ca_certificate_file))).Path
    }
    $config.Network.shadnet_server = "${ServerAddress}:$identityPort"
    $config.Network | Add-Member -NotePropertyName shadnet_ca_certificate -NotePropertyValue $caCertificate -Force
    # The WebAPI (which carries the player's token) uses HTTPS against the same CA when offered.
    if ($caCertificate -and $connection.psn_webapi_tls_port) {
        $config.Network.shadnet_webapi_server = "https://${ServerAddress}:$($connection.psn_webapi_tls_port)"
    } else {
        $config.Network.shadnet_webapi_server = "http://${ServerAddress}:$($connection.psn_webapi_http_port)"
    }
    $config | ConvertTo-Json -Depth 20 | Set-Content -LiteralPath $configPath
    $users = Get-Content -LiteralPath $usersPath -Raw | ConvertFrom-Json
    $user = $users.Users.user | Where-Object { $_.player_index -eq 1 } | Select-Object -First 1
    if (-not $user) { throw 'No primary emulator user exists.' }
    $user.shadnet_npid = $OnlineId
    # The emulator takes the password from SHADPS4_SHADNET_PASSWORD, so it is never written to users.json.
    $user.shadnet_password = ''
    $user.shadnet_token = ''
    $user.shadnet_email = ''
    $user.shadnet_enabled = $true
    $users | ConvertTo-Json -Depth 20 | Set-Content -LiteralPath $usersPath
    $env:SHADPS4_SHADNET_PASSWORD = $(if ($Password) { $Password } else { 'local-only' })
    $env:CROSSCREASE_NHL20_RELAY_ONLY = '1'
    $process = & (Join-Path $scriptDirectory 'run_nhl20_game.ps1') -Game $Game -RuntimeDirectory $runtimePath -DataDirectory $dataPath `
        -Label 'online' -NetworkHostOverridesJson $hostOverrides -HttpHostOverridesJson $httpOverrides -PatchFile $patchPath -BaseOnly:$BaseOnly `
        -Resolution $Resolution -FrameRate $FrameRate -Display $Display -AllowMultipleInstances:$AllowMultipleInstances -ComputerPlays:$ComputerPlays `
        -NetworkCaptureDirectory $(if ($env:NHL20_NET_CAPTURE) { Join-Path $session 'net' } else { '' })
    Remove-Item Env:\CROSSCREASE_NHL20_RELAY_ONLY -ErrorAction SilentlyContinue
    Remove-Item Env:\SHADPS4_SHADNET_PASSWORD -ErrorAction SilentlyContinue
    $Password = ''
    $gameProcess = Get-Process -Id $process.ProcessId -ErrorAction SilentlyContinue
    # Reading Handle keeps the process handle open, so the exit code stays readable after it ends.
    if ($gameProcess) { $null = $gameProcess.Handle }
    Wait-Process -Id $process.ProcessId
    # The emulator writes user\log\crash.txt itself when it catches a crash. For a crash it cannot
    # catch, write one from the exit code so the launcher can still offer to report it.
    if ($gameProcess) {
        $gameProcess.WaitForExit()
        $crashFile = Join-Path $userPath 'log\crash.txt'
        $caught = (Test-Path -LiteralPath $crashFile) -and ((Get-Item -LiteralPath $crashFile).LastWriteTime -ge $gameProcess.StartTime)
        if ($gameProcess.ExitCode -ne 0 -and -not $caught) {
            $lines = 'format=1', 'kind=exit', ('code=0x{0:x8}' -f $gameProcess.ExitCode), 'address=',
                ('time=' + [DateTime]::UtcNow.ToString('yyyy-MM-ddTHH:mm:ssZ')), 'log=nhl20_log.txt'
            New-Item -ItemType Directory -Path (Split-Path -Parent $crashFile) -Force | Out-Null
            [IO.File]::WriteAllText($crashFile, ($lines -join "`n") + "`n")
        }
    }
} finally {
    Remove-Item Env:\CROSSCREASE_NHL20_RELAY_ONLY -ErrorAction SilentlyContinue
    Remove-Item Env:\SHADPS4_SHADNET_PASSWORD -ErrorAction SilentlyContinue
    Copy-Item -LiteralPath $configBackup -Destination $configPath -Force
    Copy-Item -LiteralPath $usersBackup -Destination $usersPath -Force
}
