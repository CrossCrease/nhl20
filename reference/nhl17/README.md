# NHL 17 reference files (not NHL 20)

This runtime started as a copy of the CrossCrease NHL 17 runtime (release 0.4.16). These files came
along with it. They describe **NHL 17** (CUSA04326, versions 1.00/1.08) and were kept on purpose, as
reference for NHL 20 work. They are not NHL 20 documentation and not NHL 20 tools.

Owner rule (2026-12-10): another game's notes, scripts, addresses and fixes are reference material
only. Never apply them to NHL 20 as they are or cite them as NHL 20 evidence. Check every value
against NHL 20 1.00 itself and write down where it was found.

| File | What it is |
| --- | --- |
| `ONLINE-MODES.md` | NHL 17 menu paths and test notes for Online Team Play, EASHL and HUT (2026-11-09). |
| `ONLINE-RESEARCH.md` | NHL 17 online capture method and BlazeSDK 15.1.1.3.0 notes. |
| `SERVER-CONNECTION.md`, `SERVER-CONNECTION.example.json` | NHL 17's offline/CrossCrease server toggle for `run_nhl17_server.ps1`. NHL 20 uses `tools/run_nhl20_online.ps1` and `online/server_connection.json`. |
| `live-rink.md` | The NHL 17 live-rink sampler (`src/core/crosscrease_live.cpp`). It checks NHL 17's executable and stays off for NHL 20. |
| `tools/*nhl17*` | NHL 17 start, capture, control and inspection scripts. |
| `tools/player-launchers/`, `tools/build_player_launchers.ps1`, `tools/launch_multiplayer_player.ps1`, `tools/MultiplayerLauncher.cs` | NHL 17 two-player launchers (they start `run_nhl17_server.ps1`). |
| `tools/nvidia_power_profile.py` | NHL 17's NVIDIA application profile helper. |

The scripts were moved here unchanged on 2026-12-13. Their relative paths still assume the
`tools/` folder, so they do not run from here, and they must not be pointed at NHL 20: they carry
NHL 17 paths, title IDs, patches and online settings. The NHL 20 equivalents are
`tools/run_nhl20.ps1`, `tools/run_nhl20_game.ps1`, `tools/run_nhl20_online.ps1`,
`tools/control_nhl20.ps1` and `tools/online_test.ps1`.

The NHL 17 originals live on in [CrossCrease/nhl17](https://github.com/CrossCrease/nhl17).
