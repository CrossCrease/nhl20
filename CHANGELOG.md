# Changelog

All notable changes to CrossCrease NHL 20 are documented here. The project uses
[semantic versioning](https://semver.org/).

## Unreleased

- Runtime (NHL 17 runtime, branch `nhl20-online`): signing in to Online Versus again after a lost
  connection or a server restart no longer hangs on CONNECTING (EAWebKit is reloaded fresh), and
  menu text no longer loses letters after quick text-texture updates.
- `tools/run_nhl20_online.ps1` also sends `demangler.ea.com` (peer address helper) to the
  CrossCrease server, and records a network capture when `NHL20_NET_CAPTURE` is set (tests).
- Project started: README, devlog. The CrossCrease launcher 0.16.0 (pre-release) installs NHL 20
  from your own .pkg files and starts it in the CrossCrease runtime.
- Online start scripts: `tools/run_nhl20_online.ps1` (from the NHL 17 runtime's online script;
  also sends the system HTTP library's requests to the CrossCrease server) and
  `tools/run_nhl20_game.ps1`. `tools/online_test.ps1` starts test player 1 or 2 against a local
  server and presses through the language and title screens until the player is signed in.
- First boot: NHL 20 (CUSA15447, 1.00) reaches the menus and plays a Play Now match on the
  released CrossCrease runtime 0.4.16. Developer tools: run_nhl20.ps1, control_nhl20.ps1, self2elf.py.
