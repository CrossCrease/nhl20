<!--
SPDX-FileCopyrightText: 2026 CrossCrease
SPDX-FileCopyrightText: 2024 shadPS4 Emulator Project
SPDX-License-Identifier: GPL-2.0-or-later
-->

# CrossCrease NHL 20

CrossCrease NHL 20 brings **NHL 20 (PS4)** to PC through the CrossCrease launcher, with the goal of
playing it as well as CrossCrease NHL 17, online included.

> **CrossCrease NHL 20 0.2.19** no longer freezes while it prepares its graphics at
> startup, needs 2.6 GB less memory and adds Unranked to the friends panel.
>
> If Online Versus keeps repeating the opening faceoff, first make sure both
> players have selected the same **Game Style**. If it still happens, follow
> [the F8 report instructions](#repeated-online-versus-faceoffs).
> The cause of the mixed-CPU loop is still under investigation.

## Frame rate

The default is 60 fps. For offline play on a fast PC with a 120 Hz or faster display, choose **120 fps** in the launcher or pass `-FrameRate 120` to the start program or `run_nhl20_game.ps1`. This experimental mode targets 120 fps in play, menus and real-time cutscenes. In a 900p Play Now test on a Ryzen 7 9800X3D and RTX 5090, open play averaged about 120 fps for 48 seconds. The arena intro and some post-whistle scenes still fell below 50 fps. Use 60 fps online or if the game clock slows down.

## Display mode

The game opens in borderless full screen. Choose **Windowed** under **Display mode** in the launcher, or pass `-Display windowed` to the start program, for a 1280x720 window (`window_width` and `window_height` in `config.json`). **F11** switches while you play. The PowerShell scripts default to `windowed`, for development.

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
| NHL 20 | PS4 | CUSA15447 (Europe) | 1.00 and update 1.20 |

## Layout

| Path | Contents |
| --- | --- |
| `src/`, `externals/`, `CMakeLists.txt` | The emulator source (shadPS4 plus CrossCrease changes). |
| `tools/build_windows.ps1` | Builds `build\shadPS4.exe`. |
| `tools/run_nhl20.ps1`, `tools/run_nhl20_game.ps1`, `tools/run_nhl20_online.ps1` | Start the game offline or connected to a CrossCrease server. |
| `tools/online_test.ps1`, `tools/control_nhl20.ps1`, `tools/self2elf.py` | Developer tools: start a test player (the computer plays every skater, for test games without pad input; `-NoComputerPlays` gives the pad back, `-BaseOnly` starts 1.00 with an update installed), press pad buttons and take screenshots, decrypt executables. |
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

## Startup recovery

Play checks `user/config.json` and `user/users.json` before applying session settings.
If either file cannot be parsed, is empty, or the profile list lacks a primary player,
the start program restores that file from the runtime defaults. It keeps the original
beside it as `<filename>.corrupt-<unique id>.bak` and records the recovery in `launch.log`.
Keep these backups private. Recovery resets preferences or profiles in the affected file.
It leaves save folders in place. Custom user IDs may need to be restored to see their saves.

## Runtime log

Look in `user/log/nhl20_log.txt` for the CPU and GPU models. CrossCrease uses this name even with separate title logs enabled. A normal game session replaces startup output. Append mode keeps it and adds a hardware header for each launch. A failed hardware query reports `unavailable`.

Look for the latest `Runtime:` line when diagnosing a hang. It gives UTC time, elapsed seconds, the NHL 20 build, game ID and version, CPU, selected Vulkan GPU and driver, window and readback settings, graphics memory usage and budget in bytes, and counters for texture cleanup and save mounts. These fields appear as each subsystem starts. Zero budget means no budget was reported. Mounts include reads and do not prove a save completed.

Startup summaries bypass log filters and the size cap. Progress samples are flushed about every 10 seconds until the log reaches its size limit. A forced close can lose the last interval. If an appended log was trimmed for a report, use the newest summary for current hardware.

When the runtime catches a crash, `user/log/crash.txt` also records a compact snapshot without hardware names. Windows adds the thread ID and, for assertions, stack offsets relative to the runtime executable when available. Resolve offsets against the exact build. An external termination can leave only the start program's exit marker. The launcher still lets you review the report and choose whether to include the log.

CrossCrease replaces detected host paths and the remainder of that line with `<path>` before writing runtime and launch logs. This covers paths with spaces. The game can still report virtual paths such as `/app0/eboot.bin`. Older files and previous entries kept by append mode are unchanged. Review old logs before sharing them.

## Online Versus routing

Version 0.2.16 requires a matching CrossCrease NHL 20 server and
updated runtimes on both sides. Launch online through CrossCrease. Each player
measures the available relay sites automatically. The server chooses a route
at matchmaking and keeps it for the match. If no route works, matchmaking
stops. Allow outbound UDP 32321 and 22000-22127 to the relay sites.

### Direct connections

One-on-one games start on the relay. While the game loads, both runtimes
measure the direct path to each other. When it works in both directions and
has lower latency than the relay, the game's packets go straight to the other
player. Otherwise nothing changes. If the direct path stops during a game, the
game goes back to the relay. This needs this version on both sides and a server
that supports it.

The relay hides your IP address from your opponent. A direct connection cannot:
for the measurement and a direct game, the opponent's program gets your public
IP address and the game's port. The game does not show it and the runtime does
not write it to the log, but someone with network tools can see it on their own
PC. The server's operator can turn direct connections off for everyone. Modes on
the dedicated game server never connect players directly.

## Repeated Online Versus faceoffs

**Select the same Game Style on both PCs** before starting another match.
Matching this setting alone stopped the loop in a test with one player
at 60 fps and the other at 120 fps.

If the problem continues, collect reports with both players using the
Windows launcher, NHL 20 1.00 and 60 fps for comparison. Press **F8**
once at the main menu on each PC. Dismiss the confirmation, then play one match.
If the faceoff repeats, let it happen twice and close NHL 20 normally. Choose **Yes**
after exit to run the CPU checks, then save the JSON. Share both reports privately
with CrossCrease support if you choose. Include the match time in UTC and whether
the match progressed. A successful match is useful as a control.

F8 records bounded numeric samples in the normal game log until exit. The local
report includes session time, game and runtime identifiers and checksums, selected
settings, patch coverage, CPU model where recognized, processor count, CPUID feature
bits, arithmetic results, clock and puck samples and hashes of simulation operations.
It excludes raw logs, names, account IDs, paths and game files. F8 never sends it.
Declining skips the JSON. The sampled log remains subject to normal log rotation.

For a CPU check without F8, extract the separate diagnostics ZIP from the release
and run CrossCrease-NHL20-Diagnostics.exe with its companion files. This reads the
last standard launcher session where available. Older versions lack match samples.
For analysis use Python 3 from this checkout:

```text
python tools/diagnostics/compare_faceoff.py first.json second.json
```

The clock is sampled independently on each PC (30 ticks per game second). Check
same-period increases and repeated returns to center ice. Each simulation sample
covers up to 32 reciprocal fallback calls, including relative sites, input and
output hashes, and MXCSR and x87 controls. Only compare equivalent builds. Clock
and math samples are asynchronous. Missing matches between hashes do not establish
desync. Inline replacements and unrelated operations are outside the trace.

F8 works with NHL 20 1.00 and with update 1.20; both players need the same game version. Where the sections below say
"1.00", the same recording is made on 1.20 (its addresses are in the version table of `src/core/crosscrease_live.cpp`). Any
other version leaves the match recording off and says so in the log.

### Expanded F8 reports in 0.2.7

On supported 1.00 layouts the first 7,200 in-match display frames include a
timestamp, local frame number, period and clock, last sampled SimThread math
counter, a counter of successful sceRandomGetRandomNumber calls since F8,
a valid-slot mask, an XXH3 position checksum and 15 XYZ triples in float32 hex
(puck, two goalie slots and 12 skater slots). A frame can be skipped if a read
fails or the clock changes while reading. Positions are sampled asynchronously.
A goalie slot can remain populated when a goalie has been pulled.

The local report also includes up to 12,288 successful in-match UDP sends and
non-peek receives of 8 to 65,535 bytes, including any unrelated guest UDP traffic.
Only time, frame number, direction, size and XXH3 checksum are recorded.
No packet contents, network addresses, random values or seeds are saved.
Use one match per launch. The capture can end before a long match finishes.

The comparison groups by local match, period, clock reset and clock reading.
It searches both directions within 50 ms of the relative time in each clock
reading, skipping the initial 20:00 hold. It flags a separation of at least
5 cm over three distinct positions or 100 ms. It reports gaps, the last sampled
math counter and nearby traffic at clock resets. Unmatched datagrams alone
do not establish packet loss. A displayed frame can differ from a simulation
step. The game's RNG state and exact first divergent simulation step remain unknown.

### Native sync records in 0.2.8

Press F8 before entering Online Versus. For the supported 1.00 executable, F8
also samples NHL 20's own outgoing sync queue and failure records. This is
read-only and uses the existing local report and save prompt. The earlier CPU
study never receives these data. Share both reports from one match privately.
The separate portable tool cannot reconstruct records missing from an old log.

The new fields are optional arrays of space-separated numeric rows in faceoff-1:

- `nativeSync` contains up to 512 rows. Fields are display frame, match number,
  attempt, clock ticks, sender index, packet number, game checksum (hex),
  animation timer, countdown (hex), then 41 XYZ triples as float32 hex. When
  history does not match the queued timer and checksum, the final field is
  `-` and the countdown placeholder is zero.
- `syncFailures` contains up to 32 rows. Fields are display frame, match number,
  mismatch count, limit, clock ticks, saved reason, then two sets of packet
  number, checksum and animation timer. Reason 2 means packet number, 3 means
  checksum and 4 means animation timer. Only the comparing peer may have this
  record. No user identifiers are exported from the comparison.

Run the paired analyzer above. It aligns by match, queue restart and index.
A packet number can wrap within one attempt. The analyzer compares packet
numbers and timers before attributing coordinate differences. It independently
reconstructs both checksums and reports contributing axes and float bits for
the first observed mismatch in each attempt. Vector 0 tracks the puck. Other
indices are native slots, not verified player identities. Displayed coordinates
may differ from the native inputs. See the December 19 investigation in
[devlog.md](devlog.md) for calculation details.

Capture runs within the existing 7,200-frame window. Missing data can result
from unsupported layouts, a late F8 press, dropped display frames, log rotation,
or the game clearing a record before the next sample. Check both reports and
the saved reasons before drawing conclusions.

### Puck-drop calls in 0.2.10

F8 also records two bounded windows on Windows for the first 20-minute period.
Let the game run through the retries or at least five seconds beyond puck drop
so the log can finish writing. The report stays local. Each window retains
the last 32,768 SimThread fallback calls up to the display sample at 35,910
ticks or a reset. The log contains numeric inputs and outputs, relative code
sites, reciprocal or reciprocal square root operation, floating-point controls
and game ticks. No game code or absolute addresses are included.

Run `python tools/diagnostics/compare_faceoff.py first.json second.json`
on two reports from the same match and build. Inspect both native comparisons
and the earliest differences in shared call sequences. Different scheduling
can change the order even on matching PCs. A different input directs the
investigation upstream. The trace cannot identify instructions outside the
instrumented fallback sites, including inline table lookups. Missing chunks
invalidate a window. Older reports still work without these comparisons.

### Puck-drop projections in 0.2.11

On the supported Windows NHL 20 1.00 layout, F8 also records the XYZ
target, starting point, motion vector and signed multiplier used by two
squared-distance calculations at 35,940 and 35,910 ticks. The first 8,192
eligible calls per window are linked to the existing math trace by ordinal.
The player identity of a loop slot is unknown. The report stays local.

The same paired comparison command checks each reconstructed float32
distance against all four recorded lanes before comparing components.
An incomplete window, a failed read or different slot order can prevent
attribution. A reset can precede the second tick. These are observations
at the sampled sites and cannot establish the initial cause by themselves.

### Movement targets in 0.2.15

Use the same paired F8 procedure below. A completed match without a reset
is useful too. Keep each pair together and note whether the faceoff loop
occurred. Reports stay local until you share them.

On Windows with CUSA15447 01.00 the opening trace now follows the target
point and reference, lateral adjustment when present, direction, distance
limits, projected position and final destination write. Each side retains
up to 16 writes in each of two opening windows. Only selected numeric
fields are saved. The trace adds work while recording.

The paired comparison joins the target producer by side, counter and
exact point and reference values. It links the final write to the heading
by counter and destination bits on that side. A mask marks the stages seen.
A missing stage, ambiguous match or incomplete group leaves a gap.
The comparison lists the first observed difference in calculation order
and replays selected operations with single-precision rounding. Other
branches can change the result. A mismatch alone cannot identify a CPU
fault or justify changing the game's synchronization decisions.

### Heading calculations in 0.2.14

For repeated Online Versus faceoffs, both players should use the same
Windows runtime, NHL 20 1.00 and 60 Hz. Each presses F8 once at the main
menu before playing one match. Let it finish or disconnect, exit normally
and choose Yes to save the report. Share the pair privately if you wish.

F8 traces one verified movement path near each goal on CUSA15447 01.00.
It keeps up to 16 completed calculations per side in each of the first
two opening windows. The trace includes the destination used in the
subtraction, current position, previous motion, scaling and correction,
movement limits, setter input, effective vector, absolute X/Z ratio and
stored heading. It adds work during recording. It does not collect raw
addresses, full register dumps or stack contents.

Run the paired comparison above. The analyzer links a calculation to a
step by counter, previous position and motion, and resulting heading.
Missing, ambiguous or incomplete sequences cannot establish agreement.
The first differing field only locates a difference within this path.
Other writers and the logic choosing the destination can be upstream.
An observed slot is not proof of a player's role.

### Movement direction in 0.2.13

Use the paired F8 procedure above. The Windows 1.00 trace now samples every
fourth fallback before the clock moves, every fallback until projection
starts and every sixteenth afterwards. Where the state layout matches,
each change includes two angle fields, movement heading and speed per side.
The comparator reports the first observed difference per field at aligned
step ends and the first moving sample on each side. It compares motion
to a sine and cosine reference using the stored heading and speed. Small
rounding differences are possible. A mismatch can also reflect a different
write path or a partial update. Missing direction samples count as unknown.
This investigation leaves gameplay and sync checks unchanged.

### Goal-area movement history in 0.2.12

On Windows with the supported NHL 20 1.00 layout, F8 follows the team slot
at index zero on each side during the two opening
windows. It checks each player object against the native 40-entry list
and saves the numeric index, XYZ position and XYZ motion, clock, game
counter, countdown and surrounding simulation math site offsets. The
last 1,024 changes per window are retained. The 0.2.12 capture samples every
16th fallback call before clock movement and after projection starts,
and every fallback between those boundaries. A change between observations
can include multiple writes. The reported sites bound an observation and
do not identify the instruction that wrote the value.

Compare both reports with the same command as above. Match identity,
slot mapping, timing and missing observations matter. The first team
slot is a goal-area candidate, not an independently verified player role.
Only share the local reports privately with support if you choose.

## Optional CPU requests (separate from F8)

CrossCrease NHL 20 for Windows can ask for a short CPU test after a clean exit from
a launcher game. The first study is limited to selected AMD Ryzen 5000 desktop CPUs.
A local model check comes first. Eligible PCs check the public list of open requests
over HTTPS. This check carries no profile or player ID. The server sees a network
connection as with any web request.

The default is **Ask before each new request**. No is the default button. Declining
skips this request on this PC. To disable requests or opt into automatic sharing for
this specific test, open the installed package's `tools/crosscrease-nhl20.exe`
directly and save your choice. Automatic sharing is off by default. Preferences and
the last answered request are stored per user under
`%LOCALAPPDATA%/CrossCrease/games/nhl20/diagnostics`. Changing your preference
affects future submissions. It does not recall a completed upload.

With permission the runtime sends the Ryzen model, CPUID signature (CPU type and
revision), runtime version, the two arithmetic tables, a count of inputs the tables
could not reproduce and the study ID. The helper does not read player files, memory
from other processes, accounts, logs or saves. The owner can download profiles for
offline comparison. Server records expire after 30 days. The study does not change
game math. Direct emulator and PowerShell launches and Wine skip the check.

### Developer workflow

`tools/build_start_program.ps1` uses the .NET Framework compiler and LLVM clang for
Windows x64. Keep the starter, `crosscrease-cpu.exe` and `VERSION` together in tools.
The normal release packager builds all three. No additional launcher install is needed.

Once the study service is deployed, sign into the development board. Open **CPU diagnostics**, select the 5600X
or the supported desktop group, and start a request. **Until stopped** is the default.
One, three and seven-day requests are also available. Server profiles still expire
after 30 days. A standing request can then collect a missing model from another PC.
The same installation skips a request it has already answered or declined.
Refresh for results. Download a JSON profile and run locally from the repository root:

```text
python tools/diagnostics/replay_cpu.py profile.json
python tools/diagnostics/replay_cpu.py profile.json --against second.json --bits 3f800000 40000000
```

Inputs and results are single-precision bit patterns in hex. Each pair shows VRCPPS
then VRSQRTPS. The default comparison uses this checkout's checked-in reference.
Only profiles with zero mismatches and a valid table checksum are accepted. Verify
the source independently, since the checksum is for data integrity and anyone can
submit during an open request. Keep player downloads outside the repository and
delete them after analysis. The tool replays individual lanes offline. It does not
inject a CPU into a game or establish the cause of an online desync.
