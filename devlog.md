# CrossCrease NHL 20 devlog

## 2026-12-09

- Project started. The launcher (0.16.0 pre-release) has NHL 20 in place of NHL 15: **Set up**
  installs it from the owner's .pkg files, **Play** starts it in the CrossCrease runtime.
- Next: install through the launcher, note title ID and version, first boot on the runtime.
- Lessons from NHL 15 (see the nhl15 project): check whether the eboot loads at a fixed address,
  and whether the game reads the CPU clock itself (guest TSC). Both fixes are on the nhl17
  runtime branch `exec-load-address`, not released yet.

## 2026-12-09 — first boot

- Installed through the launcher 0.16.0 into `CUSA15447\` in this folder: NHL 20, Europe
  (EP0006-CUSA15447_00-NHLICEHOCKEY2020), version 1.00, no update installed.
- The eboot is position-independent (ELF type ET_SCE_DYNEXEC, 0xfe10), unlike NHL 15's
  fixed-address eboot, so NHL 15's load-address problem does not apply.
- Released runtime 0.4.16 (shadPS4 CrossCrease/v0.21.0): boots without any change. Reaches the
  language screen, then (English picked with the pad pipe) the EA user agreement. The log shows
  normal missing-file probes for `.lreq` Lua files, texture overlap warnings and stubbed
  HTTP/SSL calls; no crash.
- The runtime uses `data\user\` as its data folder only when that folder exists: copy
  `runtime\defaults\user` there first (the launcher does this itself).
- Tools: `tools\run_nhl20.ps1` (start at 1280x720 with the pad pipe) and
  `tools\control_nhl20.ps1` (pad pipe buttons, sticks, window capture), copied from NHL 15.
- Next: past the user agreement into the menus and a first match; check speed (sim pacing) and
  input lag the way NHL 15 was checked.
- Accepted the EA user agreement (owner's go-ahead). The game goes straight to the main menu
  (signed in as the local `shadPS4` user). Online Versus shows "Sign in required" (no online
  services yet); OK returns to the menu.
- **Play Now works on the released runtime 0.4.16:** team select (Montreal vs Pittsburgh),
  about 30 s of black loading screen, then the match runs (first period, clock counting).
  Not checked yet: speed, input lag, sound, a full match, saves.
- Pad pipe note: the first key after a screen change can be dropped or land on the old focus,
  as with NHL 15. Take a capture before pressing Cross on a menu.
- `tools/self2elf.py` (from NHL 15) turns the fake-signed eboot into an ELF for research
  (`artifacts/eboot.elf`, ignored). Online facts from it are in the private server notes only.

## 2026-12-10 — runtime: non-blocking system HTTP

- NHL 20's network layer (DirtySDK 15.1.5.0.1, user agent `ProtoHttp 1.3/DS 15.1.5.0.1`) makes
  its HTTPS requests through the PS4 system HTTP library in non-blocking mode. NHL 17 used
  DirtySDK's own TLS sockets for the same requests, so this path was new.
- Found with log filter `*:warning Lib.Http:Info Lib.Net:Info` (set through `NHL20_LOG_FILTER`,
  which `run_nhl20_game.ps1` now reads): every request was dispatched, then the game called
  `sceHttpsGetSslError`/`sceHttpGetLastErrno` and deleted it at once; the runtime later logged
  "worker finished but request was deleted ... would have been status=200".
- Cause: in non-blocking mode the runtime's `sceHttpSendRequest` returned 0 straight away while
  the request was still running. The game then read the status code, got EAGAIN and treated it
  as an error. On the console a non-blocking send keeps returning EAGAIN until the response
  headers are in, and the caller polls by calling it again.
- Fix (runtime branch `nhl20-online` in the `nhl17` repository): non-blocking
  `sceHttpSendRequest` returns EAGAIN while the request runs and 0 (or the transport error) once
  it has finished. Blocking requests are unchanged.
- The system HTTP library has its own host overrides (`SHADPS4_HTTP_HOST_OVERRIDES_JSON`),
  separate from the socket resolver overrides. `run_nhl20_online.ps1` now writes both, so all
  of the game's requests go to the CrossCrease server and none reach EA's hosts.
- `tools/online_test.ps1` starts test player 1 or 2 against a local server (developer testing).

## 2026-12-10 — language screen and two-player start

The Nordic copy asks for the language on every boot; `console_language` 18 did not skip it.
`tools/online_test.ps1` presses Cross every 1.5 s until the server sees the player's first
request, then every 2.5 s until signed in; both players can be started at the same time. The
runtime window title will read `CrossCrease20 | NHL 20 CUSA15447 01.00 | <runtime> | <fps> FPS`
(runtime branch `window-title`).

## 2026-12-10 — intermittent missing letters in menus

Reproduced on NHL 20 01.00: the Stats Central / Recent Games error dialog sometimes
omits portions of its message, error-code digits and button legend. At 15:56 UTC
player 1 rendered the whole error sentence and SELECT correctly, while player 2
omitted letters in the same sentence. Both runtimes have SHA-256
1ad6801b90e274d6661b676d7c29eee3d2a02de358d51fc5b29f7a539a61e9db.
The settings comparison differs only in console_language (18 / 1); both selected
English in the game. Both also log missing dumped system fonts; that warning
alone does not establish a cause, since the text can render fully. Player 2 logs
texture-overlap expansion at guest addresses 0x289590000 and 0x289998000,
R8G8B8A8Srgb to R8G8B8A8Unorm, one to two mip levels. These are leads, not proof
that the text atlas is affected. No rendering workaround has been applied.
Normal screenshots remain in the private server's ignored run/codex-versus folder.
Official portable RenderDoc 1.47 was downloaded to ignored artifacts; executable
signatures verified Valid. A command-only capture launcher is prepared, scoped
to this NHL 20 process and with no global Vulkan-layer registration.
