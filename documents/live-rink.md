# Live rink (NHL 20 1.00)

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
| Puck | 0x6183be0 | float x, y, z in metres; x across, z along the rink; y 0.0127 on the ice |
| Skater slots | 0x6228730 | 12 × 0x1870: away 0-5, home 6-11, slots 5 and 11 unused (all zero). A slot in use starts with a non-zero pointer. Team int32 at +0x1c (0 away, 1 home), position float x, y, z at +0xf80 |
| Home goalie | 0x62080a0 | float x, y, z |
| Away goalie | 0x620b3d0 | float x, y, z |
| Scoreboard binding vtable | 0x56ae620 | binding = [hash (FNV-1 of the name, high word 0), vtable, value record, 1 << 32 while live] |
| Value record vtable | 0x5795530 | at record - 0x20; the record holds the [home, away] int32 pair |

The skater slot also holds the team's own goal line (+0x28, float ±27.2) and its attack direction
(+0x38, ±1); both swap every period. The reader takes the end the home team defends
(`homeDefends`) from a home skater's +0x28. A first version guessed it from where the teams stood at a
faceoff; in a two-player Online Versus test (2026-12-13) that guessed +z while the home goalie stood
at z -26.5 and the home skaters' +0x28 read -27.2, so the guess was dropped.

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
  apart. Position at +0xf80; slots 5 and 11 stayed empty.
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

## Goals

A goal is reported when the game's own score (the Team_Score binding, [home, away]) goes up. The
goal is drawn in the net the other team defends (`homeDefends`), at the clock and period of that moment.
An earlier check for "puck inside the net" (past the goal line at ±27.13 m) missed a real goal in a
two-player test on 2026-12-14, so the score is the only source.
