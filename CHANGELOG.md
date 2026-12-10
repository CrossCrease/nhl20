# Changelog

All notable changes to CrossCrease NHL 20 are documented here. The project uses
[semantic versioning](https://semver.org/); the version source of truth is `tools/release/VERSION`.

The runtime branched from the CrossCrease NHL 17 runtime at its release 0.4.16. Earlier runtime
history is in the [NHL 17 changelog](https://github.com/CrossCrease/nhl17/blob/main/CHANGELOG.md).

## Unreleased

- **The runtime is part of this repository.** The NHL 20 runtime now lives here, separate from the
  NHL 17 runtime, so NHL 20 fixes no longer touch NHL 17. It starts from NHL 17 runtime 0.4.16
  plus the runtime changes below (until now on the NHL 17 repository's `nhl20-online` branch).
- Runtime: signing in to Online Versus again after a lost connection or a server restart no longer
  hangs on CONNECTING (EAWebKit is reloaded fresh), and menu text no longer loses letters after
  quick text-texture updates.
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

### Runtime details

- **System HTTP, non-blocking requests (NHL 20 online).** A non-blocking `sceHttpSendRequest` now
  returns EAGAIN until the response has arrived, as on the console, instead of 0 straight away.
  DirtySDK's `protohttpps4` (NHL 20's redirector, sign-in and telemetry requests) read the status
  code right after a 0, got EAGAIN and gave up. Blocking requests are unchanged.
- **System HTTP, redirect callback.** When a game registers a redirect callback
  (`sceHttpSetRedirectCallback`), 3xx responses are returned unchanged instead of being followed,
  because the runtime cannot run the callback. DirtySDK registers one and reads the `Location`
  header itself: NHL 20 takes its EA sign-in code from it.
- **Unloading and reloading game modules.** `sceKernelStopUnloadModule` now runs the module's
  stop entry, and loading the same module again gives the game a fresh copy (its data segment
  restored from the file and relocated again) before starting it, as on the console. Before, the
  unload did nothing and the reload returned the old, already-used module without starting it.
  NHL 20 loads and unloads `EAWebKit.prx` for every EA sign-in, so a second sign-in in one game
  session (after a lost connection or a server restart) hung on "CONNECTING".
- **Textures written while they upload.** The guest can write a texture's memory on its own
  threads while the GPU thread copies it. A write after the copy marked the texture changed and
  removed its write protection, and the end of the upload then marked it unchanged again: the
  texture kept the old bytes and later writes went unnoticed. A texture whose protection was
  removed during its upload is now uploaded again on its next use. NHL 20 menus lost letters this
  way (glyphs written into the text texture during its upload).
