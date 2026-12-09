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
  input lag the way NHL 15 was checked.- Accepted the EA user agreement (owner's go-ahead). The game goes straight to the main menu
  (signed in as the local `shadPS4` user). Online Versus shows "Sign in required" (no online
  services yet); OK returns to the menu.
- **Play Now works on the released runtime 0.4.16:** team select (Montreal vs Pittsburgh),
  about 30 s of black loading screen, then the match runs (first period, clock counting).
  Not checked yet: speed, input lag, sound, a full match, saves.
- Pad pipe note: the first key after a screen change can be dropped or land on the old focus,
  as with NHL 15. Take a capture before pressing Cross on a menu.
- `tools/self2elf.py` (from NHL 15) turns the fake-signed eboot into an ELF for research
  (`artifacts/eboot.elf`, ignored). Online facts from it are in the private server notes only.