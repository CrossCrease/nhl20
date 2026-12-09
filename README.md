# CrossCrease NHL 20

CrossCrease NHL 20 brings **NHL 20 (PS4)** to PC through the CrossCrease launcher, with the goal of
playing it as well as CrossCrease NHL 17, online included.

> Status 2026-12-09: boots. The CrossCrease launcher (0.16.0 pre-release) installs NHL 20 from your
> own .pkg files, and the released runtime 0.4.16 runs it: menus and a Play Now match work. Speed, sound,
> saves and other modes are not checked yet; see [devlog.md](devlog.md).

## How it is built

NHL 20 runs on the **CrossCrease NHL 17 runtime**: the shadPS4-based emulator from
[CrossCrease/nhl17](https://github.com/CrossCrease/nhl17). Emulator fixes that NHL 20 needs go
into that runtime as general emulation fixes (no game-specific hacks), so all games share them.
This project holds what is specific to NHL 20: its start program, patches, packaging and
documentation.

You supply your own copy of the game. No game files, keys or other user data are part of this
project or its releases.

## Supported game

| Game | Platform | Title ID | Version |
| --- | --- | --- | --- |
| NHL 20 | PS4 | CUSA15447 (Europe) | 1.00 |

## Layout

```text
tools/        developer tools (run_nhl20.ps1, control_nhl20.ps1, self2elf.py)
devlog.md     runtime and emulation work log
CHANGELOG.md  changes per release
```

Ignored local folders: `CUSA*/` (the installed game), `runtime/` (local runtime copy), `data/`
(emulator data: saves, logs, shader cache) and `artifacts/` (research output).

## License

The runtime is shadPS4 (GPL-2.0-or-later); see the NHL 17 project for its license and
attribution. NHL is a trademark of the National Hockey League; NHL 20 is a game by EA Sports.
CrossCrease is not affiliated with either.
