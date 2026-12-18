# Releasing CrossCrease NHL 20

CrossCrease players never build this project. The CrossCrease launcher downloads the NHL 20 runtime, which includes the online connection files, from this repository's GitHub releases, verifies it, and installs it per user. This document describes how those releases are produced.

## What gets published

`tools\package_release.ps1` produces `artifacts\release\<version>\`:

| File | Contents |
| --- | --- |
| `crosscrease-nhl20-runtime-<version>-windows-x64.zip` | `runtime\shadPS4.exe` and its Visual C++ runtime DLLs, `runtime\defaults\user\` (default `config.json` and `users.json`), `tools\crosscrease-nhl20.exe` (built from `tools\start\CrossCreaseNhl20.cs` by `tools\build_start_program.ps1`), `tools\run_nhl20_game.ps1`, `tools\run_nhl20_online.ps1`, NHL 20 game patches (`patches\nhl20-*.xml`, none yet) and the resolution choices' patches (`patches\resolution\nhl20-resolution-*.xml`, see `patches/README.md`), `LICENSE`, `LICENSES\`, a `README.txt` that names the exact source tag, and `online\`: the public client files from this repository's `online/` folder (`server_connection.json`, `requirements.json`, `README.md`, and `generated\` with the CrossCrease CA certificate, the 1.00 trust patch and the trust manifest). |
| `crosscrease-nhl20-feed.json` | The list the launcher reads: release version, minimum launcher version, and each package's version, size and SHA-256. |
| `SHA256SUMS.txt` | Checksum of the ZIP file. |

Packages are built from an allowlist. The script never includes game files, console firmware, `keys.json`, saves, caches, logs, or the developer's `runtime\user` folder. It refuses to package if any of the online files contains a PEM private key or if the trust manifest reports one.

Never package NHL 17 patches: the runtime applies a patch file's entries by game version (`AppVer`) and file name only, and NHL 17 and NHL 20 both have a `01.00`.

## Branches

`main` is always releasable: released work, fixes for the public alpha, and finished features. Releases are built and tagged from `main`. Unfinished features live on their own branch and are merged into `main` once finished and tested on 1.00; `main` is merged into each feature branch after every release or fix (merge, never rebase or force-push a published branch).

## Steps

1. Build the runtime: `powershell -NoProfile -ExecutionPolicy Bypass -File tools\build_windows.ps1`, then copy the resulting `shadPS4.exe` into `runtime\` as usual.
2. Set the version in `tools\release\VERSION` and add an entry to `CHANGELOG.md` (semantic versioning; use `-rc.1` etc. for prereleases). Its heading, `## <version> — <summary>`, is what players see: the feed lists the summaries of the last releases, and the launcher (0.12.0+) shows those newer than the player's runtime when it asks them to update before playing. Write the summary for players ("Fix for a freeze in matches"), not for developers.
3. If the default player configuration changed, update `tools\release\defaults\user\config.json` / `users.json`. They must not contain personal addresses, online IDs or credentials.
4. Package:

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File tools\package_release.ps1
   ```

   `online/server_connection.json` already names the public server, `nhl20.crosscrease.com`. Each CrossCrease game server has its own host name, `<game id>.crosscrease.com`, added as an explicit DNS record; the script warns when the name does not resolve.

   Options: `-ServerAddress <host>` sets the default server in `online\server_connection.json` (for test packages; the script warns when the default is loopback or private, or does not resolve), `-MinimumLauncher <version>` sets the oldest launcher that may install this release, and `-OnlineDirectory` / `-RuntimeDirectory` select other inputs.
5. Test it with the launcher before publishing: put the feed into `%LOCALAPPDATA%\CrossCrease\feeds.json` (see the launcher README), then download, play and update through the launcher.
   Release order when the launcher profile depends on a new runtime (`minimum_versions`): publish the NHL 20 release first, then the launcher. The feed's `minimum_launcher` makes older launchers ask for a launcher update before they install it.
6. Tag the source as `v<version>`, create the GitHub release `v<version>` in `CrossCrease/nhl20`, and upload all three files unchanged. Mark prereleases as prereleases, because the launcher's feed URL (`releases/latest/download/crosscrease-nhl20-feed.json`) only follows full releases.
7. Attach the current launcher if the README links to it from this release (`launcher\publish_to_games.ps1 -GameRepository CrossCrease/nhl20`). The NHL 17 release stays the launcher's main download.

The release tag must contain the exact source of the published `shadPS4.exe`. shadPS4 is GPL-2.0-or-later, and the runtime package's `README.txt` points players to that tag.

## How the installed runtime runs

The launcher's **Play** runs `tools\crosscrease-nhl20.exe play -Game <eboot.bin> -DataDirectory <data>` (with `-ServerAddress`, `-OnlineId`, and `-BaseOnly` unless the player starts the game update) from the installed package, with the data folder `%LOCALAPPDATA%\CrossCrease\games\nhl20`. shadPS4 keeps its `user` folder in its working directory, so the program starts the emulator from that data folder; saves, settings and shader caches survive runtime updates. On first start it copies the default `config.json` / `users.json` and creates the empty player home folders (otherwise shadPS4 asks a "Save Migration" question nobody can see). It points the game's redirector and system HTTP hosts at the server, signs in over TLS against the CrossCrease CA, applies the trust patch, changes the player's network configuration only for that session and restores it when the game closes, and writes `logs\online-<time>\launch.log`. `tools\run_nhl20_online.ps1` does the same for developers; keep the two in step. The program needs no PowerShell, so it also runs under Wine/Proton.

## CPU diagnostics packaging

The Windows start-program build needs LLVM clang in addition to the .NET Framework
compiler. Check that the archive includes tools/crosscrease-cpu.exe and tools/VERSION
beside the starter. Check the version matches the feed. Keep all submitted profiles
out of the release. Deploy the diagnostics API and verify the owner board before
opening a request. Without a matching request there should be no consent prompt.
