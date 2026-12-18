<!--
SPDX-FileCopyrightText: 2026 CrossCrease
SPDX-FileCopyrightText: 2024 shadPS4 Emulator Project
SPDX-License-Identifier: GPL-2.0-or-later
-->

# CrossCrease NHL 20

CrossCrease NHL 20 brings **NHL 20 (PS4)** to PC through the CrossCrease launcher, with the goal of
playing it as well as CrossCrease NHL 17, online included.

> **CrossCrease NHL 20 0.2.5** is available through the launcher. Both players should update
> and use NHL 20 1.00 at 60 fps to test Online Versus across different CPUs. The opening
> faceoff fix passed local testing on CUSA15447. A full Zen 3 versus Zen 5 match is still
> needed. See [the changelog](CHANGELOG.md) and [development notes](devlog.md).

## Frame rate

The default is 60 fps. For offline play on a fast PC with a 120 Hz or faster display, choose **120 fps** in the launcher or pass `-FrameRate 120` to the start program or `run_nhl20_game.ps1`. This experimental mode targets 120 fps in play, menus and real-time cutscenes. In a 900p Play Now test on a Ryzen 7 9800X3D and RTX 5090, open play averaged about 120 fps for 48 seconds. The arena intro and some post-whistle scenes still fell below 50 fps. Use 60 fps online or if the game clock slows down.

## What this repository holds

This repository is the NHL 20 runtime and everything specific to NHL 20:

- **The runtime**: a fork of the [shadPS4](https://github.com/shadps4-emu/shadPS4) emulator,
  branched from the CrossCrease NHL 17 runtime ([CrossCrease/nhl17](https://github.com/CrossCrease/nhl17),
  release 0.4.16). Emulator fixes for NHL 20 are made here only, so they never change NHL 17.
- **NHL 20 tools**: start scripts, test and automation tools, and the work log.

This is **not** an official shadPS4 release. Please report problems to CrossCrease, not to the
shadPS4 project. The original shadPS4 README is kept in [README.shadPS4.md](README.shadPS4.md).

You supply your own copy of the game. No game files, keys or other user data are part of this
project or its releases.

## Supported game

| Game | Platform | Title ID | Version |
| --- | --- | --- | --- |
| NHL 20 | PS4 | CUSA15447 (Europe) | 1.00 |

## Layout

| Path | Contents |
| --- | --- |
| `src/`, `externals/`, `CMakeLists.txt` | The emulator source (shadPS4 plus CrossCrease changes). |
| `tools/build_windows.ps1` | Builds `build\shadPS4.exe`. |
| `tools/run_nhl20.ps1`, `tools/run_nhl20_game.ps1`, `tools/run_nhl20_online.ps1` | Start the game offline or connected to a CrossCrease server. |
| `tools/online_test.ps1`, `tools/control_nhl20.ps1`, `tools/self2elf.py` | Developer tools: start a test player, press pad buttons and take screenshots, decrypt executables. |
| `devlog.md` | Runtime, emulation and online work log. |
| `CHANGELOG.md`, `tools/release/VERSION` | Changes per release and the version. |

Ignored local folders: `CUSA*/` (the installed game), `runtime/` (local runtime copy), `data/`
(emulator data: saves, logs, shader cache), `build*/` and `artifacts/`.

### NHL 17 reference files

The runtime started as a copy of the NHL 17 runtime. The NHL 17 notes and scripts that came with it
(online mode notes, the server-connection toggle, the live-rink notes, the `*nhl17*` scripts and the
two-player launchers) are in [`reference/nhl17/`](reference/nhl17/README.md). They describe NHL 17,
not NHL 20: use them as reference only and check every value against NHL 20 itself. Everything
outside that folder is NHL 20's own (the start program in `tools/start/`, packaging in
`tools/package_release.ps1`, `tools/release/` and `RELEASING.md` were rewritten for NHL 20 and used
for its releases).

## Building

On Windows with Visual Studio Build Tools (C++), LLVM (`clang-cl`), CMake, Ninja and Python:

```powershell
git clone --recursive https://github.com/CrossCrease/nhl20.git
cd nhl20
powershell -NoProfile -ExecutionPolicy Bypass -File tools\build_windows.ps1
```

Copy the resulting `build\shadPS4.exe` and the Visual C++ runtime DLLs into `runtime\`, install the
game into `CUSA15447\`, then start it with `tools\run_nhl20.ps1` (offline) or
`tools\online_test.ps1` (local online test). For other platforms see the upstream build documents
in [documents/](documents/).

## Versioning

Semantic versioning. The version lives in `tools/release/VERSION`; changes are listed in
[CHANGELOG.md](CHANGELOG.md). Releases will be tagged `v<version>` once release packaging for
NHL 20 exists.

## License and attribution

The CrossCrease NHL 20 runtime is licensed under the **GNU General Public License v2.0 or later**,
like shadPS4; see [LICENSE](LICENSE) and [LICENSES/](LICENSES/). It is built on the work of the
shadPS4 team and contributors; full credits are in [README.shadPS4.md](README.shadPS4.md) and the
Git history. Bundled third-party components keep their own licenses (see `externals/` and
`REUSE.toml`).

NHL and the NHL Shield are trademarks of the National Hockey League. EA SPORTS and NHL 20 are
trademarks of Electronic Arts Inc. PlayStation is a trademark of Sony Interactive Entertainment.
CrossCrease is not affiliated with or endorsed by any of them.

## Discord Rich Presence

Discord Rich Presence shows NHL 20, the cover with a CrossCrease logo badge and elapsed play time when Discord Desktop is running and activity sharing is enabled. This is on by default for new and existing Windows installations. The old discord_rpc_enabled setting belonged to an inactive integration and has no effect on CrossCrease presence. With the game closed, set **General → crosscrease_discord_presence** in the game's user/config.json to false to disable it or true to enable it. Add the key if it is missing. You can also disable activity sharing in Discord. Restart the game after changing the setting. Outside matches, Discord shows 'Plays on CrossCrease' and any recognized screen or lobby. In a match, the first line shows the mode and optional opponent. The second shows the score (home first, with team abbreviations when available) and period. Online mode detection requires a compatible CrossCrease game server. To include a visible opponent’s username during one-on-one Online Versus, enable **General → crosscrease_discord_opponents** and restart the game. This is off by default. People who can see your Discord activity can see the details you share.

## Runtime log

Look in `user/log/nhl20_log.txt` for the CPU and GPU models. CrossCrease uses this name even with separate title logs enabled. A normal game session replaces startup output. Append mode keeps it and adds a hardware header for each launch. A failed hardware query reports `unavailable`.

CrossCrease replaces detected host paths and the remainder of that line with `<path>` before writing runtime and launch logs. This covers paths with spaces. The game can still report virtual paths such as `/app0/eboot.bin`. Older files and previous entries kept by append mode are unchanged. Review old logs before sharing them.
