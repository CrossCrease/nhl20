<!--
SPDX-FileCopyrightText: 2026 CrossCrease
SPDX-FileCopyrightText: 2024 shadPS4 Emulator Project
SPDX-License-Identifier: GPL-2.0-or-later
-->

# CrossCrease NHL 20

CrossCrease NHL 20 brings **NHL 20 (PS4)** to PC through the CrossCrease launcher, with the goal of
playing it as well as CrossCrease NHL 17, online included.

> Status 2026-12-10: in development, no release yet. NHL 20 (CUSA15447, 1.00) reaches the menus,
> plays offline matches and plays Online Versus against a CrossCrease server. The CrossCrease
> launcher (0.16.0 pre-release) installs NHL 20 from your own .pkg files. See [devlog.md](devlog.md).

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

### Inherited from the NHL 17 runtime

The runtime part started as a copy of the NHL 17 runtime, so it still carries NHL 17 files that
have not been checked for NHL 20: the `tools/*nhl17*` scripts, `tools/start/`,
`patches/nhl17-*.xml`, `tools/package_release.ps1` with `tools/release/`, `RELEASING.md`,
`ONLINE-MODES.md`, `ONLINE-RESEARCH.md` and `SERVER-CONNECTION.md`. They describe NHL 17, not
NHL 20. Treat them as reference only until they are replaced or removed.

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
