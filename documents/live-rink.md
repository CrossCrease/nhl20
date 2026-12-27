# Live rink (NHL 20 1.00 and 1.20)

While a match runs, the runtime (`src/core/crosscrease_live.cpp`) reads the puck, the players, the
game clock, goals and the team stats from the game's memory. Every 500 ms it sends them to the
CrossCrease server as shadNet command 51 (CrossCreaseLive, JSON), on the player's existing signed-in
connection. No extra connection is opened.

The server keeps a report only from a signed-in player who is in a running Online Versus match. It
answers `live`, `busy` or not live, and the runtime then sends again after 0.5 s, 3 s or 5 s. Offline
matches are read but never shown.

## Addresses (NHL 20 1.00, CUSA15447)

Offsets are from the executable's load base (ELF vaddr). In a running game, base + offset; the
log line "Loading module eboot.bin to 0x…" (`Core.Linker:info`) gives the base.

| What | Offset | Notes |
| --- | --- | --- |
| Version check | 0x4e23e26 | the text `Game_Clock` |
| Rink half width | 0x6184450 | float 12.954 |
| Clock ticks | 0x623aea0 | int32, ticks left in the period, 30 per displayed second (34590 at 19:13 of a 20:00 period) |
| Period | 0x6182048 | int32 from 0; read 0, 1, 2 in periods 1-3 |
| Puck | 0x623ae90 | float x, y, z in metres; x across, z along the rink; y 0.0127 on the ice |
| Skater slots | 0x6228730 | 12 × 0x1870: home 0-5, away 6-11, slots 5 and 11 unused (all zero). A slot in use starts with a non-zero pointer. Byte +0x10 is 1 while the player is on the ice, 0 in the penalty box. Team int32 at +0x1c (0 home, 1 away), position float x, y, z at +0x160 |
| Home goalie | 0x62080a0 | float x, y, z |
| Away goalie | 0x620b3d0 | float x, y, z |
| Scoreboard binding vtable | 0x56ae620 | binding = [hash (FNV-1 of the name, high word 0), vtable, value record, 1 << 32 while live] |
| Value record vtable | 0x5795530 | at record - 0x20; the record holds the [home, away] int32 pair |
| Game variable vtable | 0x56ae3a8 | named variable object: +0x08 name (char*), +0x10 FNV-1 hash of the name (low 32 bits; the high half is not cleared), +0x60 value record header (record = header + 0x20) |

### Update 1.20 (build 3796729)

The runtime reads the game's version from the package and picks the row for it in `LAYOUTS`
(`src/core/crosscrease_live.cpp`). A version without a row, or one where the check text is not in its place, gets no
live rink and no F8 match recording, and the log says so. The layout of the records is the same in both versions;
only the places moved:

| What | 1.00 | 1.20 |
| --- | --- | --- |
| Version check (`Game_Clock`) | 0x4e23e26 | 0x4e67d9d |
| Rink half width | 0x6184450 | 0x6185890 |
| Clock ticks | 0x623aea0 | 0x623cc40 |
| Period | 0x6182048 | 0x6183488 |
| Puck | 0x623ae90 | 0x623cc30 |
| Skater slots | 0x6228730 | 0x622a4d0 |
| Home goalie | 0x62080a0 | 0x6209df0 |
| Away goalie | 0x620b3d0 | 0x620d120 |
| Scoreboard binding vtable | 0x56ae620 | 0x56aedd0 |
| Value record vtable | 0x5795530 | 0x5795e70 |
| Game variable vtable | 0x56ae3a8 | 0x56aeb58 |
| Event log pointer | 0x5fdfc68 | 0x5fdfdb8 |
| Event log vtable | 0x5630cf8 | 0x5630fe8 |

Found by matching the code that uses each address between the two executables (same instructions, other
operands). Everything below was found in 1.00; its addresses are 1.00's.

The skater slot also holds the goal line its team attacks (+0x28, float ±27.2, the other team's goal)
and its attack direction (+0x38, ±1, the same sign); both swap every period. The reader takes the end
the home team defends (`homeDefends`) as the other end from a home skater's +0x28. A first version
guessed it from where the teams stood at a faceoff; in a two-player Online Versus test (2026-12-13)
that guessed +z while the home goalie stood at z -26.5, so the guess was dropped.

**Correction (2026-12-14): team 0 is home, team 1 away.** The first notes had it the other way round
and read +0x28 as a team's own goal line; the two mistakes cancelled out for `homeDefends`, but the
reader put the home goalie in one list with the away skaters (and the other way round), so the website
drew them in each other's colours. Evidence (Play Now, Kings at Penguins, 1.00): a penalty on the
away Kings (`Team_DelayedPenaltiesWaiting` [0, 1], #23 Brown shown going to the box) took a team-1 slot
off the ice; a penalty on the home Penguins took a team-0 slot off; on each penalty kill the team with
four skaters on the screen was the one with four slots on the ice; the player carrying the puck on the
screen (a white Kings jersey along the boards) was the team-1 slot nearest the puck; and team-1 skaters'
+0x28 and +0x38 point at the Penguins' goal (home goalie at z +26.7).

## Position correction (2026-12-19)

In CUSA15447 01.00 Play Now (Pittsburgh at Edmonton, CPU vs CPU), the old puck
at 0x6183be0 held at (-4.6, -21.4) m during a clear, then jumped 52.50 m.
The puck immediately before the clock at 0x623ae90 followed the entire play.
Its X/Z matched 0x621f230 within 1 mm in all 1,350 paired reads across two
windows. The largest step in the 500-read window containing the clear was 1.53 m.

The old skater field +0xf80 is partway along a trajectory. It can put a dot
several metres ahead of the skater. Use +0x160, which agrees with the start
of the trajectory tables and the separate positions at 0x621f290 (home)
and 0x621f370 (away), stride 0x20. Across both windows, all 12,955 pairs
where both positions were nonzero matched within 1 mm. An inactive slot
can retain coordinates, so keep checking the on-ice flag. A carried puck
can be a stick length from the skater. Keep its own coordinates on passes,
shots and loose plays. F8 position samples use the same corrected fields.

## How they were found (2026-12-13)

Play Now, Kings (away) at Penguins (home), CPU against CPU, 4-minute periods, base game 1.00.
ReadProcessMemory on the running emulator (scratch scripts, not kept).

- **Clock:** two snapshots paired with screenshots (19:12 and 18:40 shown). The ticks are int32
  34590 → 33630, and the displayed seconds are at 0x618203c.
- **Period:** int32 that was 0 in the first period, 1 in the second and 2 in the third. Of the 112
  candidates, 0x6182048 and 0x618204c both qualified; the reader uses the first.
- **Puck:** the moving triple at puck height (y 0.0127). It sat in the corner where the screenshot
  showed the puck, and the nearest skater was within 0.6 m whenever a player carried it.
- **Skaters:** the 12 slots were found from the 10 pointers to one shared game object, 0x1870
  apart. Originally used +0xf80 (corrected above on 2026-12-19); slots 5 and 11 stayed empty.
- **Home and away:** the shot counter (Team_TotalShots record) was watched for 160 s. Every home
  shot came right after a team-1 skater had the puck, and the away shot after a team-0 skater. So
  team 1 is home (unlike the slot order), and the reader maps it that way.
- **Goalies:** the two triples near ±26.6 m that swap ends every period. 0x62080a0 was in the net
  at -z in periods 1 and 3 and at +z in period 2, with the Penguins (home) defending there.
  0x620b3d0 is the Kings' goalie. Both have a copy 0x32e80 higher (0x623af20, 0x623db50).
- **Team stats:** the guest heap (0x7000000000-0x7100000000) was scanned for bindings of the
  scoreboard names.
  - Five stats are bound by name: Team_Score, Team_TotalShots, Team_Hits, Team_BlockedShots and
    Team_FaceoffsWon. They matched the pause screen (shots 7/6, hits 0/2, faceoffs 3/4 after the
    first period; score 2/0 after the second), home first.
  - Time on attack, passing, penalty minutes and power plays were never bound by name, in play or
    on the pause screen. Time on attack has a value record (243/461 seconds matched the screen), but
    nothing names it.
  - The reader still asks for all eleven names every minute, so any stat the game binds later is
    picked up.

## Team stats by name (2026-12-14)

The scoreboard binding only exists for stats the screen shows, so passing, time on attack, penalty
minutes and power plays were never found that way. Every team value is also a named **game
variable** (vtable 0x56ae3a8, see the table): the reader now scans the guest heap for variable objects
whose hash and name match, and reads their value records. A match has two sets of these objects; one
stays at zero. The live set is the one whose Team_Score record the scoreboard binds: for every stat the
reader takes the object nearest to that Team_Score object.

Checked against the pause screen (Play Now, 1st period, home first): shots 6/3, hits 3/1, time on
attack 153/73 s (2:33/1:13), pass completions/attempts 19/21 and 11/13 (90.5 % / 84.6 %), faceoffs 1/2.
Two penalties later: `Team_PenaltyMin` [0, 120] (seconds, a minor), `Team_PPChances` [1, 0],
`Team_SHGoals` present (0/0).

| Key | Variable | Notes |
| --- | --- | --- |
| score | Team_Score | |
| shots | Team_TotalShots | |
| hits | Team_Hits | |
| blocked | Team_BlockedShots | |
| passes, passesDone | Team_PassAttempts, Team_PassCompletions | |
| faceoffs | Team_FaceoffsWon | |
| attack | Team_TimeOfPosession | seconds (the game's spelling) |
| pim | Team_PenaltyMin | seconds, 120 a minor |
| ppGoals, ppChances | Team_PPGoals, Team_PPChances | |
| shGoals | Team_SHGoals | |
| delayed | Team_DelayedPenaltiesWaiting | penalties called on that team, not whistled yet |

**Delayed penalty:** `Team_DelayedPenaltiesWaiting` went [0, 0] → [0, 1] when the referee raised his
arm on the away team (watched at 10 Hz, screenshot taken on the change), and back to [0, 0] at the
whistle; then `Team_OnPowerPlay` [1, 0] and `Team_OnPenaltyKill` [0, 1]. `Game_DelayedPenaltyCount`
counts up only after the whistle, so it is not the delayed-penalty signal.

Other variables seen: Team_OnPowerPlay, Team_OnPenaltyKill, Team_GoaliePulled, Team_PPMin, Team_PenaltyNum,
Team_TimesShortHanded; Game_IsClockRunning, Game_IsIntermission, Game_IsPeriodOver, Game_IsGameOver,
Game_PenaltyTimeRemaining (single values in the first int).

## Dots where no player is (2026-12-14)

Recorded the 12 slots at 10 Hz over a period and a half:

- **Penalty box:** the penalized player keeps his slot, stands still at the box (x -13.4, z 4.0) and
  was still sent as a player for the whole penalty. Byte +0x10 of the slot is 0 exactly while he is in
  the box (the only field that told him apart from the players on the ice); the reader leaves such
  slots out.
- **End of a period:** the players stand frozen near the benches on an empty ice until the next
  period is set up. `Game_IsPeriodOver` and `Game_IsIntermission` both become 1 when the period ends
  (the intermission flag clears about 3 s earlier); while either is 1 the reader sends no players.
- **Pulled goalie:** during a delayed penalty on the away team `Team_GoaliePulled` went [1, 0] and the
  home goalie position (0x62080a0) skated from the net (z 26.7) toward the bench (6.2, 15.8), then
  back into the net at the whistle (about 2.5 s); the spare slots 5 and 11 stayed unused. The position
  follows the goalie to the bench and would stay there through a long pull late in a game, so the
  reader leaves that team's goalie out while `Team_GoaliePulled` is 1. Seen only in that short pull;
  a long pull at the end of a game has not been watched yet.
- **Replays and pauses:** the positions freeze while the game shows a replay or a pause screen; the
  dots stay where the players were, which is where play stopped. Left as is.
- **Mixed colours:** see the team correction above.

**Test of the finished reader (2026-12-14, Play Now LAK at PIT, CPU v CPU, offline, with
`CROSSCREASE_LIVE_DUMP=<file>` writing every report as a JSON line):** all 13 stats keys arrived and
matched the 1st intermission screen (home first: shots 9/10, hits 0/3, time on attack 142/149 s,
passes 25/30 and 20/21, faceoffs 7/8, PIM 360/120, PP goals/chances 0/1 and 1/2, SH goals 0/0);
`delayed` went [1, 0] while the arm was up and cleared at the whistle; a penalized player's team
dropped to 5 dots while he was in the box; at the end of the period both teams went to 0 dots, and
came back in period 2 with the ends switched (`homeDefends` -z to +z).

## Goals

A goal is reported when the game's own score (the Team_Score binding, [home, away]) goes up. The
goal is drawn in the net the other team defends (`homeDefends`), at the clock and period of that moment.
An earlier check for "puck inside the net" (past the goal line at ±27.13 m) missed a real goal in a
two-player test on 2026-12-14, so the score is the only source.

## Penalties, the penalty box, offside (2026-12-15)

The report follows the CrossCrease live rink standard (version 2), the same for every game:
`goalieFirst` (the first player of a team's list is its goalie unless `goaliePulled` is 1 for it),
`penalties` (every penalty of the match so far, sent whole each time) and `box` (who sits in the
penalty box and the seconds he has left).

- `penalties` entry: `[ms, period, ticks, team, number, name, reason, minutes]`; name and reason are
  null when not known.
- `box` entry: `[ms, ticks, [[team, number, seconds], ...]]`, sent when somebody comes or goes, when a
  period starts, or when the game's timer is more than a second off what a countdown with the game
  clock would show (the "Penalty Time Scaling" rule and video replays can do that).

**The event log.** The game writes everything that happens into a list, which its box score reads.
The pointer at `0x5fdfc68` leads to the log object (vtable `0x5630cf8`); the first event is at +0xa0. An
event: +0x08 next, +0x10 previous, +0x18 u16 type, +0x24 i16 period from 0, +0x28 i32 clock (seconds left,
as the clock shows them).

| Type | Event | Fields used |
| --- | --- | --- |
| 62 | penalty called | +0x32 u16 1 = the whistle comes later (delayed penalty), +0x34 u16 player, +0x38 u16 infraction, +0x3a u16 severity |
| 67 | penalty whistle | its clock and period are the penalty's when the call was delayed |

The reader does what the box score code does: it lists the 62 events; for a delayed one it takes the
clock of the next 67. Player = team * 20 + slot; his place in the `Player_*` variables is
1 + team * 40 + slot. Severity: 1 minor (2 min), 2 double minor (4), 4 major (5), 8 match
penalty (5), 0x10, 0x20 and 0x40 misconducts (10), 0x80 penalty shot (0). Source: the code that adds a
player's penalty minutes (1.00 `0x118390` with the table at `0x4b3b690`, 1.20 `0x118aa0` with the table at
`0x4b7c8f0`; the same values). Up to runtime 0.2.19 the reader took 2 for a major and 0x20 for a double
minor, a list carried over from NHL 17 without a check, so a double minor was sent as 5 minutes.

Infractions 1-27: abuse of official, attempt to injure, boarding, charging, checking from behind,
cross-checking, delay of game, diving, elbowing, fighting, instigator, game misconduct, goaltender
interference, high-sticking, holding, holding the stick, hooking, interference, misconduct,
obstruction (holding, hooking, tripping), roughing, slashing, spearing, tripping, unsportsmanlike.

Found by scanning a running match for records whose period, clock and type fit, then walking the list
back to its owner; checked against the box score ("Hooking, D. Kahun, 9:18"). A first version took the
infraction from the whistle event, where the next byte is another field: "Tripping" came out as unknown.

**Players.** `Player_PenaltySecondsRemaining`, `Player_JerseyNum` and `Player_LastName` are named
variables like the team's, but int32[81]: index 0 unused, 1-40 home, 41-80 away. The last name is an
FNV-1 hash; the text is found once per match in the game's table of hashed texts
(`[u32 hash, u32 unused, char* text]` on the heap; a text counts only when it gives the hash again).

**A power-play goal.** `Player_PenaltySecondsRemaining` keeps running to the end of the two minutes after a
power-play goal has let the player out (NHL 17 1.00, 2026-12-15: goal at 9:22, `Team_OnPowerPlay` 0, timer
until 8:43). So when `Team_PPGoals` goes up, the reader drops the other team's minor with the least time left.

**Offside.** `Team_IsOffside` is 1 for the team that is offside while the linesman waits (delayed
offside). `Team_OffsideNum` counts the whistles (seen going up on 2026-12-15). `Team_IcingNum` should do
the same for icing; it was not seen going up yet.

## 2026-12-15 - individual scoring (1.00)

Compared the 81 signed integers in Player_GoalsScored and Player_GoalsAssisted with
Team_Score in the offline named-variable recording (watch_vars.py, 20.07 and 90.31 s, home 0 to 2, slots 4 and 16 scored, slot 14 assisted on both).
Indices here are absolute, starting at 1. Reject a snapshot when team totals disagree.
The recordings establish counter changes only. Online reporting, player names and Action
Tracker video export still need verification. No video is present in the position stream.

In the 1.00 test profile, user/temp/<title ID>/replayPS4 contains Audio.replay and
RenderLowFidelity.replay. The offline CrossCrease inspector found 13783 complete render
records and 2 undecodable markers. Records start on 512-byte boundaries with RPLY,
an LZ4 frame and YLPR. Decoded records include SkaterHome_ and SkaterAway_ tables.
No decoded record started with a recognized MP4, WebM, RIFF or Ogg header. This is
evidence of game state, not a verified way to export video. Keep raw files local.

### 2026-12-15 - scoring verified in Play Now 1.00

CPU vs CPU, McCann (19), Malkin and Crosby, first period 18:56 (34080 ticks). The scorer and time matched the on-screen
Action Tracker. The assist names came from the live player arrays. Path to replay:
Pause > Game Stats > Action Tracker. Select the goal and press Cross.
Captured the rendered game client area with PrintWindow, flags 3, at 1280x720. Cropped
the video panel only. The runtime dump went through the title's server parser, snapshot,
website cleaner, recorder and score correction. The stored scorer matched. Both Chromium
and the Windows launcher played the reviewed silent clip through the local video endpoint.
This does not test online transport or automatic Action Tracker selection.

## 2026-12-15 - individual box score, Play Now 1.00

Read Player_SkaterIndex or Player_GoalieIndex from each of the 80 player slots.
Add one to a valid index to access the 71-entry Skater or 11-entry Goalie
array. Each side occupies 35 skater and five goalie indices. A negative index
has no record. Player_PlayedSeconds and Player_PenaltyMin use player slots.
The new runtime produced 36 skaters and two goalies. Verified the full rows
through the game server parser, snapshot, website cleaner and replay encoder.
In vars20b shots summed to 17 and 17, faceoffs won to 7 and 10,
plus/minus to +10 and -10. Two skaters had two penalty minutes apiece
against 240 seconds for their team. A separate run gave Gaudreau one goal
at 17:54 with Brodie and Giordano assisting. Verified the Action Tracker
screen, positive plus/minus and two goalie rows. No online test.

The Action Tracker clip still requires the game to display the event. No
automatic background renderer or automatic public client upload is enabled.

## 2026-12-15 - automatic local goal scene extraction, PS4 1.00

The replayPS4 RenderLowFidelity file contains LZ4 frames bracketed by RPLY
and YLPR. In decoded skater keyframes, the little-endian double at byte 6
is time in seconds. The MD@ model label ending in -Puck has XYZ floats 47
bytes after the beginning of that label. Compare X and Z in metres against
report decimetres using the approach to the net. The local research reader
checks the clock against a 30 Hz count across the entire scene. The raw
records are session data. They stay out of public archives and releases.

CUSA15447, offline report individual20. The 17:54 goal aligned at 142.347 s,
with 14 of 16 approach samples within 65 cm. An older 3:08 goal matched
with 15 samples. That file held no unique match for the three earlier report
events. Neighboring keyframe intervals contained 12 and 8 records despite
equal durations, so check the entire window before rejecting it.

An isolated second offline instance with the same teams had different
identifiers for all 135 common model names on its first keyframe. Its
Action Tracker read megabytes for an older event. A test substituting
records with adjusted times and model labels in the disposable receiver
failed on playback. Its simulation thread logged an access violation.
The record sizes, event metadata and session references differed. No
single cause is established. Never load a foreign scene into a live match.

## 2026-12-15 - replay model and pose mapping, PS4 1.00

Offline inspection of RenderLowFidelity records found a row directory at
the offset in the last four decoded bytes. Variable-length sizes describe
the rows. Changes use literal bytes and skip/copy runs against a keyframe.
Model labels have a session-dependent prefix. Match the suffix to the
receiving model and its exact XYZ to field 8 of a numbered pose (zero-based).
Retain receiver object references. Pose fields 10 and 11 are a count and
a variable array with a two-byte header and 18 bytes per entry. Players
also have a 48-byte field 12. The field meanings are still under study.

CUSA15447, Pittsburgh at Calgary. At the 17:54 goal the visiting goalie
used pose row 476 in one session and 480 in another. The first transfer
left four receiver entries instead of eight source entries and retained
the receiver trailer. A distorted goalie was visible in the native replay
window. Causality remains unproven. Transferring fields 3 through the end
together preserved those fields for 16 actors over 120 frames across the
two sessions in a decode/encode check. The native tracker can retain the
original compressed frames after the backing file changes. A clean
original replay is not evidence that a replacement played correctly.
Keep the experiment isolated from clients and production.

In a fresh test on the 17:58 shot, comparing the original compressed
frames with those cached by the native game confirmed that changing the
file did not immediately change playback. After eviction, the game read
replacement data and stopped advancing. The isolated receiver was closed.
Decoded keyframes 1319, 1329, 1339, 1349 and 1359 grew by 37, 128, 149,
240 and 202 bytes despite fitting the compressed slots. Reject growth
pending verification of the reader's actual allocation and index.
